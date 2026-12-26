// script / BUCHHOLZ mission section, agent 1 round 83: buchholz level script functions (one per code shape; the functions of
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

// BroLvl_buchholz_WaitNotifyLoop_7723D0 (007723D0): the texts death, stopthink, triggeredthink, novistarget, turret_fire; calls Scr_EndOnString, ScrField_triggeredthink_IsDefined, ScrField_Default_9A652FCD, ScrWait_NotifyName, ScrField_B527D7F6_IsDefined_BUCHHOLZ, BroLvl_buchholz_AlliesKeyCheck, ScrField_script_accuracy_IsDefined, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, ScrField_script_accuracy, Vec3_SetScaled, ScrField_Default_4D917BA7, Scr_Wait, Scr_HashName, BroLvl_buchholz_AlliesTeamOrigin, BroLvl_buchholz_TurretTagRandom, ScriptKeyTable_GetArray, PtrArray_RemoveValue, Scr_WaitFrames, PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_ArrayCopyLoopB, Scr_Free; the script interface's 0x9223C4, 0x922B20, 0x922268, 0x92222C, 0x922214, 0x9228CC, 0x922928, 0x92216C, 0x9221A4, 0x9228D0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitNotifyLoop_7723D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007723D0 push 0xFFFFFFFF
    Push(c, 0x3688E3u);  // 007723D2 push 0x3688E3
    c.eax = R32(c.fs_base);  // 007723D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007723DD push eax
    W32(c.fs_base, c.esp);  // 007723DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10Cu;  // 007723E5 sub esp, 0x10C
    Push(c, c.ebx);  // 007723EB push ebx
    Push(c, c.ebp);  // 007723EC push ebp
    Push(c, c.esi);  // 007723ED push esi
    Push(c, c.edi);  // 007723EE push edi
    c.edi = R32(c.esp + 0x12Cu);  // 007723EF mov edi, [esp+0x12C]
    Push(c, 0x831F60u);  // 007723F6 push 0x831F60
    Push(c, c.ecx);  // 007723FB push ecx
    c.eax = c.esp;  // 007723FC mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007723FE mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 00772402 mov [eax], edi
    CallAt(c, 0x0011D930, 0x00772409);  // 00772404 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00772409 add esp, 0x08
    Push(c, 0x7FDFA0u);  // 0077240C push 0x7FDFA0
    Push(c, c.ecx);  // 00772411 push ecx
    c.eax = c.esp;  // 00772412 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00772414 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 00772418 mov [eax], edi
    CallAt(c, 0x0011D930, 0x0077241F);  // 0077241A call 0x0011D930
    LoadSS(c, 0, R32(0x922EB8u));  // 0077241F movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 00772427 add esp, 0x04
    c.eax = c.esp;  // 0077242A mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0077242C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00772432 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00772438 movss [esp+0x2C], xmm0
    W32(c.eax, c.edi);  // 0077243E mov [eax], edi
    c.eax = c.esp + 0x23u;  // 00772440 lea eax, [esp+0x23]
    W32(c.esp + 0x30u, c.esp);  // 00772444 mov [esp+0x30], esp
    Push(c, c.eax);  // 00772448 push eax
    CallAt(c, 0x00129830, 0x0077244E);  // 00772449 call 0x00129830
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0077244E mov al, byte ptr [eax]
    c.ebx = 0u;  // 00772450 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 00772452 add esp, 0x08
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_00772487;  // 00772457 jz 0x00772487
    Push(c, c.ecx);  // 00772459 push ecx
    c.eax = c.esp;  // 0077245A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0077245C mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00772460 mov [eax], edi
    CallAt(c, 0x001297F0, 0x00772467);  // 00772462 call 0x001297F0
    c.ecx = R32(c.eax);  // 00772467 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00772469 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_00772487;  // 0077246F jnz 0x00772487
    Push(c, 0x7FE754u);  // 00772471 push 0x7FE754
    Push(c, c.ecx);  // 00772476 push ecx
    c.eax = c.esp;  // 00772477 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00772479 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0077247D mov [eax], edi
    CallAt(c, 0x0011E750, 0x00772484);  // 0077247F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00772484 add esp, 0x08
loc_00772487:
    W32(c.esp + 0x38u, c.ebx);  // 00772487 mov [esp+0x38], ebx
    CallAt(c, R32(0x9223C4u), 0x00772491);  // 0077248B call [0x009223C4]
    c.ebp = c.eax;  // 00772491 mov ebp, eax
    W32(c.esp + 0x48u, c.ebp);  // 00772493 mov [esp+0x48], ebp
loc_00772497:
    Push(c, c.ecx);  // 00772497 push ecx
    c.eax = c.esp;  // 00772498 mov eax, esp
    c.esi = c.esp + 0x23u;  // 0077249A lea esi, [esp+0x23]
    W32(c.eax, c.edi);  // 0077249E mov [eax], edi
    CallAt(c, 0x0076DC50, 0x007724A5);  // 007724A0 call 0x0076DC50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007724A5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007724A7 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 007724AC jz 0x00772DC4
    Push(c, c.ecx);  // 007724B2 push ecx
    c.ecx = R32(0x922E84u);  // 007724B3 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 007724B9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007724BB mov [esp+0x14], esp
    Push(c, c.ecx);  // 007724BF push ecx
    W32(c.eax, c.ecx);  // 007724C0 mov [eax], ecx
    c.eax = c.esp;  // 007724C2 mov eax, esp
    c.edx = c.esp + 0x4Eu;  // 007724C4 lea edx, [esp+0x4E]
    W32(c.esp + 0x18u, c.esp);  // 007724C8 mov [esp+0x18], esp
    Push(c, c.edx);  // 007724CC push edx
    W32(c.eax, c.edi);  // 007724CD mov [eax], edi
    CallAt(c, 0x0076F310, 0x007724D4);  // 007724CF call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007724D4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 007724D6 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 007724DB jz 0x00772DC4
    Push(c, c.ecx);  // 007724E1 push ecx
    c.eax = c.esp;  // 007724E2 mov eax, esp
    W32(c.eax, c.edi);  // 007724E4 mov [eax], edi
    c.eax = c.esp + 0x3Au;  // 007724E6 lea eax, [esp+0x3A]
    W32(c.esp + 0x14u, c.esp);  // 007724EA mov [esp+0x14], esp
    Push(c, c.eax);  // 007724EE push eax
    CallAt(c, 0x001927C0, 0x007724F4);  // 007724EF call 0x001927C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007724F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 007724F6 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772715;  // 007724FB jz 0x00772715
    Push(c, c.edi);  // 00772501 push edi
    CallAt(c, 0x0011DB20, 0x00772507);  // 00772502 call 0x0011DB20
    c.esi = c.eax;  // 00772507 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00772509 add esp, 0x04
    if (c.esi == c.ebx) {  // 0077250E jnz 0x00772515
        c.esi = 0x922E94u;  // 00772510 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 00772515 push 0xB527D7F6
    c.ecx = c.esi;  // 0077251A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00772521);  // 0077251C call 0x0011DB70
    if (c.eax == c.ebx) {  // 00772523 jnz 0x00772560
        W32(c.esp + 0xC0u, c.ebx);  // 00772525 mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 0077252C mov [esp+0xC4], ebx
        W32(c.esp + 0xC8u, c.ebx);  // 00772533 mov [esp+0xC8], ebx
        c.ecx = c.esp + 0xC0u;  // 0077253A lea ecx, [esp+0xC0]
        Push(c, c.ecx);  // 00772541 push ecx
        Push(c, 0xB527D7F6u);  // 00772542 push 0xB527D7F6
        c.ecx = c.esi;  // 00772547 mov ecx, esi
        W32(c.esp + 0x12Cu, c.ebx);  // 00772549 mov [esp+0x12C], ebx
        CallAt(c, 0x0045CC80, 0x00772555);  // 00772550 call 0x0045CC80
        W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 00772555 mov dword ptr [esp+0x124], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00772560 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00772565 jnbe 0x00772572
        Push(c, 0x4u);  // 00772567 push 0x04
        Push(c, 0x1u);  // 00772569 push 0x01
        c.ecx = c.esi;  // 0077256B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00772572);  // 0077256D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00772572 mov esi, [esi]
    c.edx = R32(c.esi);  // 00772574 mov edx, [esi]
    Push(c, c.edx);  // 00772576 push edx
    c.eax = c.esp + 0xFCu;  // 00772577 lea eax, [esp+0xFC]
    Push(c, c.eax);  // 0077257E push eax
    CallAt(c, R32(0x922B20u), 0x00772585);  // 0077257F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00772585 mov ecx, [eax]
    W32(c.esp + 0x8Cu, c.ecx);  // 00772587 mov [esp+0x8C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077258E mov edx, [eax+0x04]
    W32(c.esp + 0x90u, c.edx);  // 00772591 mov [esp+0x90], edx
    c.eax = R32(c.eax + 0x8u);  // 00772598 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x10Cu;  // 0077259B lea ecx, [esp+0x10C]
    Push(c, c.edi);  // 007725A2 push edi
    Push(c, c.ecx);  // 007725A3 push ecx
    W32(c.esp + 0x9Cu, c.eax);  // 007725A4 mov [esp+0x9C], eax
    CallAt(c, R32(0x922B20u), 0x007725B1);  // 007725AB call [0x00922B20]
    c.edx = R32(c.eax);  // 007725B1 mov edx, [eax]
    W32(c.esp + 0xC4u, c.edx);  // 007725B3 mov [esp+0xC4], edx
    c.ecx = R32(c.eax + 0x4u);  // 007725BA mov ecx, [eax+0x04]
    W32(c.esp + 0xC8u, c.ecx);  // 007725BD mov [esp+0xC8], ecx
    c.edx = R32(c.eax + 0x8u);  // 007725C4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 007725C7 lea eax, [esp+0x94]
    Push(c, c.eax);  // 007725CE push eax
    c.ecx = c.esp + 0xC8u;  // 007725CF lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 007725D6 push ecx
    W32(c.esp + 0xD4u, c.edx);  // 007725D7 mov [esp+0xD4], edx
    CallAt(c, R32(0x922268u), 0x007725E4);  // 007725DE call [0x00922268]
    c.esp = c.esp + 0x14u;  // 007725E4 add esp, 0x14
    c.eax = c.esp;  // 007725E7 mov eax, esp
    FstpF(c, c.esp + 0x68u);  // 007725E9 fstp [esp+0x68]
    W32(c.esp + 0x14u, c.esp);  // 007725ED mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 007725F1 mov [eax], edi
    CallAt(c, 0x00192770, 0x007725F8);  // 007725F3 call 0x00192770
    c.edx = R32(c.eax);  // 007725F8 mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 007725FA movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 00772600 mulss xmm0, [0x007FEC48]
    W32(c.esp + 0x14u, c.edx);  // 00772608 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0077260C movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00772612 mulss xmm1, xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00772616 movss [esp+0x78], xmm1
    c.eax = R32(c.esp + 0x78u);  // 0077261C mov eax, [esp+0x78]
    W32(c.esp + 0x14u, c.eax);  // 00772620 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00772624 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F008u));  // 0077262A mulss xmm0, [0x0083F008]
    W32(c.esp + 0x14u, c.eax);  // 00772632 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00772636 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 0077263C mulss xmm1, [0x0083ED2C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00772644 movss [esp+0x50], xmm0
    c.eax = R32(c.esp + 0x50u);  // 0077264A mov eax, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0077264E movss [esp+0x54], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 00772654 movss xmm1, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 0077265C add esp, 0x04
    W32(c.esp + 0x10u, c.eax);  // 0077265F mov [esp+0x10], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 00772668 jbe 0x00772671
        c.eax = 0x1u;  // 0077266A mov eax, 0x01
        goto loc_00772673;  // 0077266F jmp 0x00772673
    }
    c.eax = 0u;  // 00772671 xor eax, eax
loc_00772673:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00772673 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(0x83EAFCu)));  // 0077267E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00772682 jnp 0x00772687
        c.xmm[0] = c.xmm[1];  // 00772684 movaps xmm0, xmm1
    }
    c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00772687 cvttss2si esi, xmm0
    Push(c, c.esi);  // 0077268B push esi
    CallAt(c, R32(0x92222Cu), 0x00772692);  // 0077268C call [0x0092222C]
    c.ebp = R32(c.esp + 0x54u);  // 00772692 mov ebp, [esp+0x54]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772696 cvtsi2ss xmm0, eax
    W32(c.esp + 0x14u, c.ebp);  // 0077269A mov [esp+0x14], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0077269E addss xmm0, [esp+0x14]
    Push(c, c.esi);  // 007726A4 push esi
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007726A5 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x92222Cu), 0x007726B1);  // 007726AB call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007726B1 cvtsi2ss xmm0, eax
    W32(c.esp + 0x18u, c.ebp);  // 007726B5 mov [esp+0x18], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 007726B9 addss xmm0, [esp+0x18]
    Push(c, c.esi);  // 007726BF push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007726C0 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92222Cu), 0x007726CC);  // 007726C6 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 007726CC movss xmm1, dword ptr [esp+0x60]
    W32(c.esp + 0x1Cu, c.ebp);  // 007726D2 mov [esp+0x1C], ebp
    c.ebp = R32(c.esp + 0x54u);  // 007726D6 mov ebp, [esp+0x54]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007726DA cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 007726DE addss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 007726E4 addss xmm0, [0x007E5BF0]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 007726EC movss [esp+0x64], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 007726F2 movss xmm1, dword ptr [esp+0x38]
    c.ecx = R32(c.esp + 0x64u);  // 007726F8 mov ecx, [esp+0x64]
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 007726FC movss [esp+0x68], xmm1
    c.edx = R32(c.esp + 0x68u);  // 00772702 mov edx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00772706 movss [esp+0x6C], xmm0
    c.eax = R32(c.esp + 0x6Cu);  // 0077270C mov eax, [esp+0x6C]
    c.esp = c.esp + 0xCu;  // 00772710 add esp, 0x0C
    goto loc_0077273E;  // 00772713 jmp 0x0077273E
loc_00772715:
    c.xmm[0] = X86Xmm{};  // 00772715 xorps xmm0, xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00772718 movss [esp+0x68], xmm0
    c.ecx = R32(c.esp + 0x68u);  // 0077271E mov ecx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00772722 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00772728 movss xmm0, dword ptr [0x007E5BF0]
    c.edx = R32(c.esp + 0x6Cu);  // 00772730 mov edx, [esp+0x6C]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00772734 movss [esp+0x70], xmm0
    c.eax = R32(c.esp + 0x70u);  // 0077273A mov eax, [esp+0x70]
loc_0077273E:
    W32(c.esp + 0x20u, c.ecx);  // 0077273E mov [esp+0x20], ecx
    c.ecx = R32(0x922078u);  // 00772742 mov ecx, [0x00922078]
    W32(c.esp + 0x24u, c.edx);  // 00772748 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 0077274C mov [esp+0x28], eax
    c.edx = R32(c.ecx + 0x6ECu);  // 00772750 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 00772756 push edx
    CallAt(c, R32(0x922214u), 0x0077275D);  // 00772757 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0077275D add esp, 0x04
    if (c.eax == 0) goto loc_007728B5;  // 00772762 jz 0x007728B5
    Push(c, c.edi);  // 00772768 push edi
    CallAt(c, 0x0011DB20, 0x0077276E);  // 00772769 call 0x0011DB20
    c.esi = c.eax;  // 0077276E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00772770 add esp, 0x04
    if (c.esi == c.ebx) {  // 00772775 jnz 0x0077277C
        c.esi = 0x922E94u;  // 00772777 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 0077277C push 0xB527D7F6
    c.ecx = c.esi;  // 00772781 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00772788);  // 00772783 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_007727D0;  // 0077278A jnz 0x007727D0
    W32(c.esp + 0x9Cu, c.ebx);  // 0077278C mov [esp+0x9C], ebx
    W32(c.esp + 0xA0u, c.ebx);  // 00772793 mov [esp+0xA0], ebx
    W32(c.esp + 0xA4u, c.ebx);  // 0077279A mov [esp+0xA4], ebx
    c.eax = c.esp + 0x9Cu;  // 007727A1 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 007727A8 push eax
    Push(c, 0xB527D7F6u);  // 007727A9 push 0xB527D7F6
    c.ecx = c.esi;  // 007727AE mov ecx, esi
    W32(c.esp + 0x12Cu, 0x1u);  // 007727B0 mov dword ptr [esp+0x12C], 0x01
    CallAt(c, 0x0045CC80, 0x007727C0);  // 007727BB call 0x0045CC80
    W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 007727C0 mov dword ptr [esp+0x124], 0xFFFFFFFF
    goto loc_007727D0;  // 007727CB jmp 0x007727D0
loc_007727D0:
    c.esi = R32(c.eax);  // 007727D0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 007727D5 jnbe 0x007727E2
        Push(c, 0x4u);  // 007727D7 push 0x04
        Push(c, 0x1u);  // 007727D9 push 0x01
        c.ecx = c.esi;  // 007727DB mov ecx, esi
        CallAt(c, 0x00015A90, 0x007727E2);  // 007727DD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 007727E2 mov esi, [esi]
    c.eax = R32(0x922078u);  // 007727E4 mov eax, [0x00922078]
    c.esi = R32(c.esi);  // 007727E9 mov esi, [esi]
    if (c.esi != R32(c.eax + 0x6ECu)) goto loc_007728B5;  // 007727F1 jnz 0x007728B5
    c.eax = R32(c.eax + 0x928u);  // 007727F7 mov eax, [eax+0x928]
    if (c.eax == R32(0x922EC0u)) goto loc_007728B5;  // 00772803 jz 0x007728B5
    LoadSS(c, 0, R32(0x83EB24u));  // 00772809 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 00772811 push ecx
    c.eax = c.esp;  // 00772812 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00772814 movss [eax], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00772818 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0077281C mov eax, [esp+0x28]
    W32(c.esp + 0x14u, c.esp);  // 00772820 mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 00772824 sub esp, 0x0C
    c.ecx = c.esp;  // 00772827 mov ecx, esp
    W32(c.ecx, c.edx);  // 00772829 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 0077282B mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 0077282F mov [ecx+0x04], eax
    c.eax = c.esp + 0x120u;  // 00772832 lea eax, [esp+0x120]
    Push(c, c.eax);  // 00772839 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0077283A mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x00772842);  // 0077283D call 0x00182090
    c.ecx = R32(c.eax);  // 00772842 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00772844 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00772848 mov edx, [eax+0x04]
    c.ecx = R32(0x922078u);  // 0077284B mov ecx, [0x00922078]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 00772851 movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 00772857 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0077285B mov eax, [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0077285E movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 00772864 mov [esp+0x3C], eax
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x928u)));  // 00772868 cvtsi2ss xmm0, [ecx+0x928]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00772870 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 00772876 movss [esp+0x8C], xmm2
    c.edx = R32(c.esp + 0x8Cu);  // 0077287F mov edx, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00772886 movss [esp+0x90], xmm1
    c.eax = R32(c.esp + 0x90u);  // 0077288F mov eax, [esp+0x90]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00772896 movss [esp+0x94], xmm0
    c.ecx = R32(c.esp + 0x94u);  // 0077289F mov ecx, [esp+0x94]
    c.esp = c.esp + 0x14u;  // 007728A6 add esp, 0x14
    W32(c.esp + 0x20u, c.edx);  // 007728A9 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 007728AD mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 007728B1 mov [esp+0x28], ecx
loc_007728B5:
    Push(c, c.edi);  // 007728B5 push edi
    CallAt(c, 0x0011DB20, 0x007728BB);  // 007728B6 call 0x0011DB20
    c.esi = c.eax;  // 007728BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 007728BD add esp, 0x04
    if (c.esi == c.ebx) {  // 007728C2 jnz 0x007728C9
        c.esi = 0x922E94u;  // 007728C4 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 007728C9 push 0xB527D7F6
    c.ecx = c.esi;  // 007728CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007728D5);  // 007728D0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 007728D7 jnz 0x00772918
        W32(c.esp + 0xA8u, c.ebx);  // 007728D9 mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 007728E0 mov [esp+0xAC], ebx
        W32(c.esp + 0xB0u, c.ebx);  // 007728E7 mov [esp+0xB0], ebx
        c.edx = c.esp + 0xA8u;  // 007728EE lea edx, [esp+0xA8]
        Push(c, c.edx);  // 007728F5 push edx
        Push(c, 0xB527D7F6u);  // 007728F6 push 0xB527D7F6
        c.ecx = c.esi;  // 007728FB mov ecx, esi
        W32(c.esp + 0x12Cu, 0x2u);  // 007728FD mov dword ptr [esp+0x12C], 0x02
        CallAt(c, 0x0045CC80, 0x0077290D);  // 00772908 call 0x0045CC80
        W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 0077290D mov dword ptr [esp+0x124], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00772918 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 0077291D jnbe 0x0077292A
        Push(c, 0x4u);  // 0077291F push 0x04
        Push(c, 0x1u);  // 00772921 push 0x01
        c.ecx = c.esi;  // 00772923 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0077292A);  // 00772925 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0077292A mov esi, [esi]
    c.eax = R32(c.esi);  // 0077292C mov eax, [esi]
    c.ecx = c.esp + 0x20u;  // 0077292E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00772932 push ecx
    Push(c, c.eax);  // 00772933 push eax
    Push(c, c.edi);  // 00772934 push edi
    CallAt(c, R32(0x9228CCu), 0x0077293B);  // 00772935 call [0x009228CC]
    c.esp = c.esp + 0x8u;  // 0077293B add esp, 0x08
    c.eax = c.esp;  // 0077293E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00772940 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00772944 mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x0077294B);  // 00772946 call 0x0012DAB0
    Push(c, 0xCu);  // 0077294B push 0x0C
    W32(c.eax, c.ebx);  // 0077294D mov [eax], ebx
    CallAt(c, R32(0x922928u), 0x00772955);  // 0077294F call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00772955 add esp, 0x08
    if (c.eax != c.ebx) {  // 0077295A jz 0x0077296E
        W32(c.eax, 0x7F5BA0u);  // 0077295C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x772350u);  // 00772962 mov dword ptr [eax+0x04], 0x772350
        W32(c.eax + 0x8u, c.edi);  // 00772969 mov [eax+0x08], edi
        goto loc_00772970;  // 0077296C jmp 0x00772970
    }
    c.eax = 0u;  // 0077296E xor eax, eax
loc_00772970:
    Push(c, c.ebx);  // 00772970 push ebx
    Push(c, c.eax);  // 00772971 push eax
    Push(c, c.edi);  // 00772972 push edi
    Push(c, c.ebx);  // 00772973 push ebx
    Push(c, c.ebx);  // 00772974 push ebx
    Push(c, c.ebx);  // 00772975 push ebx
    CallAt(c, R32(0x92216Cu), 0x0077297C);  // 00772976 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077297C add esp, 0x18
loc_00772980:
    c.edx = R32(0x922E84u);  // 00772980 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00772986 push ecx
    c.eax = c.esp;  // 00772987 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00772989 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0077298D push ecx
    W32(c.eax, c.edx);  // 0077298E mov [eax], edx
    c.eax = c.esp;  // 00772990 mov eax, esp
    W32(c.eax, c.edi);  // 00772992 mov [eax], edi
    c.eax = c.esp + 0x4Bu;  // 00772994 lea eax, [esp+0x4B]
    W32(c.esp + 0x18u, c.esp);  // 00772998 mov [esp+0x18], esp
    Push(c, c.eax);  // 0077299C push eax
    CallAt(c, 0x0076F310, 0x007729A2);  // 0077299D call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007729A2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 007729A4 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_007729EA;  // 007729A9 jz 0x007729EA
    Push(c, c.ecx);  // 007729AB push ecx
    c.eax = c.esp;  // 007729AC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007729AE mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 007729B2 mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x007729B9);  // 007729B4 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 007729B9 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007729BB add esp, 0x04
    if (c.ecx != c.ebx) goto loc_007729EA;  // 007729C0 jnz 0x007729EA
    c.esi = c.ebp + 0x2710u;  // 007729C2 lea esi, [ebp+0x2710]
    CallAt(c, R32(0x9223C4u), 0x007729CE);  // 007729C8 call [0x009223C4]
    c.ecx = 0u;  // 007729CE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 007729D2 setl cl
    c.eax = c.ecx;  // 007729D5 mov eax, ecx
    if (c.eax == c.ebx) goto loc_007729EA;  // 007729D9 jz 0x007729EA
    Push(c, 0x3E4CCCCDu);  // 007729DB push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x007729E5);  // 007729E0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007729E5 add esp, 0x04
    goto loc_00772980;  // 007729E8 jmp 0x00772980
loc_007729EA:
    c.edx = c.esp + 0xE8u;  // 007729EA lea edx, [esp+0xE8]
    Push(c, 0x7FCEC8u);  // 007729F1 push 0x7FCEC8
    Push(c, c.edx);  // 007729F6 push edx
    CallAt(c, 0x0011D890, 0x007729FC);  // 007729F7 call 0x0011D890
    c.eax = R32(c.eax);  // 007729FC mov eax, [eax]
    Push(c, c.eax);  // 007729FE push eax
    Push(c, c.edi);  // 007729FF push edi
    CallAt(c, R32(0x9221A4u), 0x00772A06);  // 00772A00 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 00772A06 add esp, 0x0C
    c.eax = c.esp;  // 00772A09 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00772A0B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00772A0F mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x00772A16);  // 00772A11 call 0x0012DAB0
    W32(c.eax, c.ebx);  // 00772A16 mov [eax], ebx
    c.ecx = R32(0x922E84u);  // 00772A18 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772A1E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00772A20 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00772A24 push ecx
    W32(c.eax, c.ecx);  // 00772A25 mov [eax], ecx
    c.eax = c.esp;  // 00772A27 mov eax, esp
    c.edx = c.esp + 0x4Du;  // 00772A29 lea edx, [esp+0x4D]
    W32(c.esp + 0x18u, c.esp);  // 00772A2D mov [esp+0x18], esp
    Push(c, c.edx);  // 00772A31 push edx
    W32(c.eax, c.edi);  // 00772A32 mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772A39);  // 00772A34 call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772A39 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772A3B add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772A40 jz 0x00772DC4
    c.eax = R32(0x922078u);  // 00772A46 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x77Cu);  // 00772A4B mov eax, [eax+0x77C]
    if (c.eax == R32(0x922EC0u)) goto loc_00772AFA;  // 00772A57 jz 0x00772AFA
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 00772A5D imul eax, eax, 0x3E8
    c.esi = c.eax;  // 00772A63 mov esi, eax
    CallAt(c, R32(0x9223C4u), 0x00772A6B);  // 00772A65 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 00772A6B mov ecx, [0x00922EC0]
    c.eax = c.eax + c.esi;  // 00772A71 add eax, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772A75 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00772A79 jnz 0x00772A83
        LoadSS(c, 0, R32(0x922EACu));  // 00772A7B movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00772A83 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00772A89 mov ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.ecx);  // 00772A8D mov [esp+0x10], ecx
loc_00772A91:
    CallAt(c, R32(0x9223C4u), 0x00772A97);  // 00772A91 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00772A97 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772A9D cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00772AA4 jbe 0x00772AAD
        c.eax = 0x1u;  // 00772AA6 mov eax, 0x01
        goto loc_00772AAF;  // 00772AAB jmp 0x00772AAF
    }
    c.eax = 0u;  // 00772AAD xor eax, eax
loc_00772AAF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772AAF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00772ABA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00772AFA;  // 00772ABE jnp 0x00772AFA
    c.edx = R32(0x922E84u);  // 00772AC0 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00772AC6 push ecx
    c.eax = c.esp;  // 00772AC7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772AC9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772ACD push ecx
    W32(c.eax, c.edx);  // 00772ACE mov [eax], edx
    c.eax = c.esp;  // 00772AD0 mov eax, esp
    W32(c.eax, c.edi);  // 00772AD2 mov [eax], edi
    c.eax = c.esp + 0x4Fu;  // 00772AD4 lea eax, [esp+0x4F]
    W32(c.esp + 0x1Cu, c.esp);  // 00772AD8 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00772ADC push eax
    CallAt(c, 0x0076F310, 0x00772AE2);  // 00772ADD call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772AE2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772AE4 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772AFA;  // 00772AE9 jz 0x00772AFA
    Push(c, 0x3DCCCCCDu);  // 00772AEB push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00772AF5);  // 00772AF0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772AF5 add esp, 0x04
    goto loc_00772A91;  // 00772AF8 jmp 0x00772A91
loc_00772AFA:
    Push(c, c.ecx);  // 00772AFA push ecx
    c.ecx = R32(0x922E84u);  // 00772AFB mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772B01 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772B03 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772B07 push ecx
    W32(c.eax, c.ecx);  // 00772B08 mov [eax], ecx
    c.eax = c.esp;  // 00772B0A mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 00772B0C lea edx, [esp+0x4C]
    W32(c.esp + 0x1Cu, c.esp);  // 00772B10 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00772B14 push edx
    W32(c.eax, c.edi);  // 00772B15 mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772B1C);  // 00772B17 call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772B1C mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772B1E add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772B23 jz 0x00772DC4
    Push(c, c.ecx);  // 00772B29 push ecx
    c.eax = c.esp;  // 00772B2A mov eax, esp
    W32(c.eax, c.edi);  // 00772B2C mov [eax], edi
    c.eax = c.esp + 0x39u;  // 00772B2E lea eax, [esp+0x39]
    W32(c.esp + 0x18u, c.esp);  // 00772B32 mov [esp+0x18], esp
    Push(c, c.eax);  // 00772B36 push eax
    CallAt(c, 0x0076F640, 0x00772B3C);  // 00772B37 call 0x0076F640
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772B3C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00772B3E add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772B43 jnz 0x00772DC4
    Push(c, c.ecx);  // 00772B49 push ecx
    c.eax = c.esp;  // 00772B4A mov eax, esp
    c.ecx = c.esp + 0x46u;  // 00772B4C lea ecx, [esp+0x46]
    W32(c.esp + 0x18u, c.esp);  // 00772B50 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772B54 push ecx
    W32(c.eax, c.edi);  // 00772B55 mov [eax], edi
    CallAt(c, 0x0076F100, 0x00772B5C);  // 00772B57 call 0x0076F100
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772B5C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00772B5E add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772B63 jz 0x00772DC4
    c.edx = c.esp + 0xE4u;  // 00772B69 lea edx, [esp+0xE4]
    Push(c, 0x83AA04u);  // 00772B70 push 0x83AA04
    Push(c, c.edx);  // 00772B75 push edx
    CallAt(c, 0x0011D890, 0x00772B7B);  // 00772B76 call 0x0011D890
    c.eax = R32(c.eax);  // 00772B7B mov eax, [eax]
    Push(c, c.eax);  // 00772B7D push eax
    Push(c, c.edi);  // 00772B7E push edi
    CallAt(c, R32(0x9221A4u), 0x00772B85);  // 00772B7F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00772B85 add esp, 0x10
    CallAt(c, R32(0x9223C4u), 0x00772B8E);  // 00772B88 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 00772B8E mov ecx, [0x00922EC0]
    c.eax = c.eax + 0x3E8u;  // 00772B94 add eax, 0x3E8
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772B9B cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00772B9F jnz 0x00772BA9
        LoadSS(c, 0, R32(0x922EACu));  // 00772BA1 movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00772BA9 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00772BAF mov eax, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00772BB3 mov [esp+0x10], eax
loc_00772BB7:
    CallAt(c, R32(0x9223C4u), 0x00772BBD);  // 00772BB7 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00772BBD movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772BC3 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00772BCA jbe 0x00772BD3
        c.eax = 0x1u;  // 00772BCC mov eax, 0x01
        goto loc_00772BD5;  // 00772BD1 jmp 0x00772BD5
    }
    c.eax = 0u;  // 00772BD3 xor eax, eax
loc_00772BD5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772BD5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00772BE0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00772C20;  // 00772BE4 jnp 0x00772C20
    Push(c, c.ecx);  // 00772BE6 push ecx
    c.ecx = R32(0x922E84u);  // 00772BE7 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772BED mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772BEF mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772BF3 push ecx
    W32(c.eax, c.ecx);  // 00772BF4 mov [eax], ecx
    c.eax = c.esp;  // 00772BF6 mov eax, esp
    c.edx = c.esp + 0x3Fu;  // 00772BF8 lea edx, [esp+0x3F]
    W32(c.esp + 0x1Cu, c.esp);  // 00772BFC mov [esp+0x1C], esp
    Push(c, c.edx);  // 00772C00 push edx
    W32(c.eax, c.edi);  // 00772C01 mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772C08);  // 00772C03 call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772C08 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772C0A add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772C20;  // 00772C0F jz 0x00772C20
    Push(c, 0x3DCCCCCDu);  // 00772C11 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00772C1B);  // 00772C16 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772C1B add esp, 0x04
    goto loc_00772BB7;  // 00772C1E jmp 0x00772BB7
loc_00772C20:
    Push(c, c.ecx);  // 00772C20 push ecx
    c.ecx = R32(0x922E84u);  // 00772C21 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772C27 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772C29 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772C2D push ecx
    W32(c.eax, c.ecx);  // 00772C2E mov [eax], ecx
    c.eax = c.esp;  // 00772C30 mov eax, esp
    c.edx = c.esp + 0x3Bu;  // 00772C32 lea edx, [esp+0x3B]
    W32(c.esp + 0x1Cu, c.esp);  // 00772C36 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00772C3A push edx
    W32(c.eax, c.edi);  // 00772C3B mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772C42);  // 00772C3D call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772C42 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772C44 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772C49 jz 0x00772DC4
    c.xmm[0] = X86Xmm{};  // 00772C4F xorps xmm0, xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 00772C52 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 00772C5B movss [esp+0xDC], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00772C64 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.edi);  // 00772C6C push edi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 00772C6D movss [esp+0xE4], xmm0
    CallAt(c, 0x0011DB20, 0x00772C7B);  // 00772C76 call 0x0011DB20
    c.esi = c.eax;  // 00772C7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00772C7D add esp, 0x04
    if (c.esi == c.ebx) {  // 00772C82 jnz 0x00772C89
        c.esi = 0x922E94u;  // 00772C84 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 00772C89 push 0xB527D7F6
    c.ecx = c.esi;  // 00772C8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00772C95);  // 00772C90 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00772C97 jnz 0x00772CD8
        W32(c.esp + 0x90u, c.ebx);  // 00772C99 mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 00772CA0 mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 00772CA7 mov [esp+0x98], ebx
        c.eax = c.esp + 0x90u;  // 00772CAE lea eax, [esp+0x90]
        Push(c, c.eax);  // 00772CB5 push eax
        Push(c, 0xB527D7F6u);  // 00772CB6 push 0xB527D7F6
        c.ecx = c.esi;  // 00772CBB mov ecx, esi
        W32(c.esp + 0x12Cu, 0x3u);  // 00772CBD mov dword ptr [esp+0x12C], 0x03
        CallAt(c, 0x0045CC80, 0x00772CCD);  // 00772CC8 call 0x0045CC80
        W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 00772CCD mov dword ptr [esp+0x124], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00772CD8 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00772CDD jnbe 0x00772CEA
        Push(c, 0x4u);  // 00772CDF push 0x04
        Push(c, 0x1u);  // 00772CE1 push 0x01
        c.ecx = c.esi;  // 00772CE3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00772CEA);  // 00772CE5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00772CEA mov esi, [esi]
    c.eax = R32(c.esi);  // 00772CEC mov eax, [esi]
    c.ecx = c.esp + 0xD8u;  // 00772CEE lea ecx, [esp+0xD8]
    Push(c, c.ecx);  // 00772CF5 push ecx
    Push(c, c.eax);  // 00772CF6 push eax
    Push(c, c.edi);  // 00772CF7 push edi
    CallAt(c, R32(0x9228CCu), 0x00772CFE);  // 00772CF8 call [0x009228CC]
    Push(c, 0x7D0u);  // 00772CFE push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x00772D09);  // 00772D03 call [0x0092222C]
    c.esi = c.eax;  // 00772D09 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00772D0B add esp, 0x10
    c.esi = c.esi + 0x5DCu;  // 00772D0E add esi, 0x5DC
    CallAt(c, R32(0x9223C4u), 0x00772D1A);  // 00772D14 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 00772D1A mov ecx, [0x00922EC0]
    c.eax = c.eax + c.esi;  // 00772D20 add eax, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772D24 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00772D28 jnz 0x00772D32
        LoadSS(c, 0, R32(0x922EACu));  // 00772D2A movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00772D32 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 00772D38 mov edx, [esp+0x18]
    W32(c.esp + 0x10u, c.edx);  // 00772D3C mov [esp+0x10], edx
loc_00772D40:
    CallAt(c, R32(0x9223C4u), 0x00772D46);  // 00772D40 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00772D46 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772D4C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00772D53 jbe 0x00772D5C
        c.eax = 0x1u;  // 00772D55 mov eax, 0x01
        goto loc_00772D5E;  // 00772D5A jmp 0x00772D5E
    }
    c.eax = 0u;  // 00772D5C xor eax, eax
loc_00772D5E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772D5E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00772D69 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00772DA9;  // 00772D6D jnp 0x00772DA9
    Push(c, c.ecx);  // 00772D6F push ecx
    c.ecx = R32(0x922E84u);  // 00772D70 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772D76 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772D78 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772D7C push ecx
    W32(c.eax, c.ecx);  // 00772D7D mov [eax], ecx
    c.eax = c.esp;  // 00772D7F mov eax, esp
    c.edx = c.esp + 0x47u;  // 00772D81 lea edx, [esp+0x47]
    W32(c.esp + 0x1Cu, c.esp);  // 00772D85 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00772D89 push edx
    W32(c.eax, c.edi);  // 00772D8A mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772D91);  // 00772D8C call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772D91 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772D93 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DA9;  // 00772D98 jz 0x00772DA9
    Push(c, 0x3E99999Au);  // 00772D9A push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00772DA4);  // 00772D9F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772DA4 add esp, 0x04
    goto loc_00772D40;  // 00772DA7 jmp 0x00772D40
loc_00772DA9:
    c.eax = R32(c.esp + 0x38u);  // 00772DA9 mov eax, [esp+0x38]
    c.eax = c.eax + 1u;  // 00772DAD inc eax
    c.ecx = 0u;  // 00772DAE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 00772DB3 setnle cl
    W32(c.esp + 0x38u, c.eax);  // 00772DB6 mov [esp+0x38], eax
    c.eax = c.ecx;  // 00772DBA mov eax, ecx
    if (c.eax == c.ebx) goto loc_00772497;  // 00772DBE jz 0x00772497
loc_00772DC4:
    Push(c, c.ecx);  // 00772DC4 push ecx
    c.eax = c.esp;  // 00772DC5 mov eax, esp
    c.esi = c.esp + 0x44u;  // 00772DC7 lea esi, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 00772DCB mov [esp+0x3C], ebx
    W32(c.esp + 0x18u, c.esp);  // 00772DCF mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00772DD3 mov [eax], edi
    CallAt(c, 0x0076DC50, 0x00772DDA);  // 00772DD5 call 0x0076DC50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772DDA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00772DDC add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00772DE1 jz 0x00772FDB
        c.edx = R32(0x922E84u);  // 00772DE7 mov edx, [0x00922E84]
        Push(c, c.ecx);  // 00772DED push ecx
        c.eax = c.esp;  // 00772DEE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00772DF0 mov [esp+0x18], esp
        Push(c, c.ecx);  // 00772DF4 push ecx
        W32(c.eax, c.edx);  // 00772DF5 mov [eax], edx
        c.eax = c.esp;  // 00772DF7 mov eax, esp
        W32(c.eax, c.edi);  // 00772DF9 mov [eax], edi
        c.eax = c.esp + 0x49u;  // 00772DFB lea eax, [esp+0x49]
        W32(c.esp + 0x1Cu, c.esp);  // 00772DFF mov [esp+0x1C], esp
        Push(c, c.eax);  // 00772E03 push eax
        CallAt(c, 0x0076F310, 0x00772E09);  // 00772E04 call 0x0076F310
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772E09 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 00772E0B add esp, 0x0C
        if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 00772E10 jnz 0x00772F04
            Push(c, c.edi);  // 00772E16 push edi
            CallAt(c, 0x0011DB20, 0x00772E1C);  // 00772E17 call 0x0011DB20
            c.esi = c.eax;  // 00772E1C mov esi, eax
            c.esp = c.esp + 0x4u;  // 00772E1E add esp, 0x04
            if (c.esi == c.ebx) {  // 00772E23 jnz 0x00772E2A
                c.esi = 0x922E94u;  // 00772E25 mov esi, 0x922E94
            }
            Push(c, 0xB527D7F6u);  // 00772E2A push 0xB527D7F6
            c.ecx = c.esi;  // 00772E2F mov ecx, esi
            CallAt(c, 0x0011DB70, 0x00772E36);  // 00772E31 call 0x0011DB70
            if (c.eax == c.ebx) {  // 00772E38 jnz 0x00772E80
                W32(c.esp + 0xCCu, c.ebx);  // 00772E3A mov [esp+0xCC], ebx
                W32(c.esp + 0xD0u, c.ebx);  // 00772E41 mov [esp+0xD0], ebx
                W32(c.esp + 0xD4u, c.ebx);  // 00772E48 mov [esp+0xD4], ebx
                c.ecx = c.esp + 0xCCu;  // 00772E4F lea ecx, [esp+0xCC]
                Push(c, c.ecx);  // 00772E56 push ecx
                Push(c, 0xB527D7F6u);  // 00772E57 push 0xB527D7F6
                c.ecx = c.esi;  // 00772E5C mov ecx, esi
                W32(c.esp + 0x12Cu, 0x4u);  // 00772E5E mov dword ptr [esp+0x12C], 0x04
                CallAt(c, 0x0045CC80, 0x00772E6E);  // 00772E69 call 0x0045CC80
                W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 00772E6E mov dword ptr [esp+0x124], 0xFFFFFFFF
                c.esp = c.esp;  // 00772E79 lea esp, [esp]
            }
            c.esi = R32(c.eax);  // 00772E80 mov esi, [eax]
            if (R32(c.esi + 0x8u) <= c.ebx) {  // 00772E85 jnbe 0x00772E92
                Push(c, 0x4u);  // 00772E87 push 0x04
                Push(c, 0x1u);  // 00772E89 push 0x01
                c.ecx = c.esi;  // 00772E8B mov ecx, esi
                CallAt(c, 0x00015A90, 0x00772E92);  // 00772E8D call 0x00015A90
            }
            c.esi = R32(c.esi);  // 00772E92 mov esi, [esi]
            c.ebp = R32(c.esi);  // 00772E94 mov ebp, [esi]
            Push(c, c.ecx);  // 00772E96 push ecx
            c.eax = c.esp;  // 00772E97 mov eax, esp
            c.esi = c.esp + 0x38u;  // 00772E99 lea esi, [esp+0x38]
            W32(c.eax, c.edi);  // 00772E9D mov [eax], edi
            CallAt(c, 0x0076DC50, 0x00772EA4);  // 00772E9F call 0x0076DC50
            SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772EA4 mov cl, byte ptr [eax]
            c.esp = c.esp + 0x4u;  // 00772EA6 add esp, 0x04
            if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00772EAB jz 0x00772ED9
                Push(c, c.ecx);  // 00772EAD push ecx
                c.eax = c.esp;  // 00772EAE mov eax, esp
                Push(c, c.edi);  // 00772EB0 push edi
                W32(c.eax, c.ebp);  // 00772EB1 mov [eax], ebp
                CallAt(c, 0x0011DB20, 0x00772EB8);  // 00772EB3 call 0x0011DB20
                c.esp = c.esp + 0x4u;  // 00772EB8 add esp, 0x04
                if (c.eax == c.ebx) {  // 00772EBD jnz 0x00772EC4
                    c.eax = 0x922E94u;  // 00772EBF mov eax, 0x922E94
                }
                Push(c, 0xB527D7F6u);  // 00772EC4 push 0xB527D7F6
                c.ecx = c.eax;  // 00772EC9 mov ecx, eax
                CallAt(c, 0x0045CD50, 0x00772ED0);  // 00772ECB call 0x0045CD50
                Push(c, c.eax);  // 00772ED0 push eax
                CallAt(c, 0x0019BA60, 0x00772ED6);  // 00772ED1 call 0x0019BA60
                c.esp = c.esp + 0x8u;  // 00772ED6 add esp, 0x08
            }
            Push(c, 0xD76D0BDu);  // 00772ED9 push 0xD76D0BD
            Push(c, c.edi);  // 00772EDE push edi
            CallAt(c, R32(0x9221A4u), 0x00772EE5);  // 00772EDF call [0x009221A4]
            Push(c, c.ebx);  // 00772EE5 push ebx
            CallAt(c, 0x0011E540, 0x00772EEB);  // 00772EE6 call 0x0011E540
            c.ebp = R32(c.esp + 0x54u);  // 00772EEB mov ebp, [esp+0x54]
            c.esp = c.esp + 0xCu;  // 00772EEF add esp, 0x0C
            Push(c, 0x3E99999Au);  // 00772EF2 push 0x3E99999A
            CallAt(c, 0x0011E4F0, 0x00772EFC);  // 00772EF7 call 0x0011E4F0
            c.esp = c.esp + 0x4u;  // 00772EFC add esp, 0x04
            goto loc_00772497;  // 00772EFF jmp 0x00772497
        }
        c.esi = c.ebp + 0x2710u;  // 00772F04 lea esi, [ebp+0x2710]
        CallAt(c, R32(0x9223C4u), 0x00772F10);  // 00772F0A call [0x009223C4]
        c.edx = 0u;  // 00772F10 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00772F14 setnle dl
        c.eax = c.edx;  // 00772F17 mov eax, edx
        if (c.eax == c.ebx) goto loc_00772FE5;  // 00772F1B jz 0x00772FE5
        Push(c, 0xD76D0BDu);  // 00772F21 push 0xD76D0BD
        Push(c, c.edi);  // 00772F26 push edi
        CallAt(c, R32(0x9221A4u), 0x00772F2D);  // 00772F27 call [0x009221A4]
        Push(c, 0x64u);  // 00772F2D push 0x64
        CallAt(c, R32(0x92222Cu), 0x00772F35);  // 00772F2F call [0x0092222C]
        c.esp = c.esp + 0xCu;  // 00772F35 add esp, 0x0C
        if (int32_t(c.eax) <= int32_t(0x4Bu)) goto loc_00772FE5;  // 00772F3B jle 0x00772FE5
        Push(c, c.ebx);  // 00772F41 push ebx
        CallAt(c, 0x0011E540, 0x00772F47);  // 00772F42 call 0x0011E540
        Push(c, c.edi);  // 00772F47 push edi
        CallAt(c, 0x0011DB20, 0x00772F4D);  // 00772F48 call 0x0011DB20
        c.esp = c.esp + 0x8u;  // 00772F4D add esp, 0x08
        if (c.eax == c.ebx) {  // 00772F52 jnz 0x00772F59
            c.eax = 0x922E94u;  // 00772F54 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 00772F59 push 0xB527D7F6
        c.ecx = c.eax;  // 00772F5E mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00772F65);  // 00772F60 call 0x0045CD50
        c.esp = c.esp - 0xCu;  // 00772F65 sub esp, 0x0C
        c.ecx = c.esp;  // 00772F68 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00772F6A mov [esp+0x20], esp
        Push(c, c.eax);  // 00772F6E push eax
        W32(c.ecx, c.ebx);  // 00772F6F mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 00772F71 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 00772F74 mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x00772F7C);  // 00772F77 call 0x0045C270
        c.eax = c.esp + 0xF8u;  // 00772F7C lea eax, [esp+0xF8]
        Push(c, c.eax);  // 00772F83 push eax
        CallAt(c, 0x0076D540, 0x00772F89);  // 00772F84 call 0x0076D540
        c.esp = c.esp + 0x10u;  // 00772F89 add esp, 0x10
        Push(c, c.eax);  // 00772F8C push eax
        Push(c, c.edi);  // 00772F8D push edi
        W32(c.esp + 0x12Cu, 0x5u);  // 00772F8E mov dword ptr [esp+0x12C], 0x05
        CallAt(c, 0x0011DB20, 0x00772F9E);  // 00772F99 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00772F9E add esp, 0x04
        if (c.eax == c.ebx) {  // 00772FA3 jnz 0x00772FAA
            c.eax = 0x922E94u;  // 00772FA5 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 00772FAA push 0xB527D7F6
        c.ecx = c.eax;  // 00772FAF mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00772FB6);  // 00772FB1 call 0x0045CD50
        c.ecx = c.eax;  // 00772FB6 mov ecx, eax
        CallAt(c, 0x0045C270, 0x00772FBD);  // 00772FB8 call 0x0045C270
        c.eax = R32(c.esp + 0xECu);  // 00772FBD mov eax, [esp+0xEC]
        ua = c.eax; ub = c.ebx;
        W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 00772FC6 mov dword ptr [esp+0x124], 0xFFFFFFFF
        if (ua == ub) goto loc_00772FE5;  // 00772FD1 jz 0x00772FE5
        Push(c, c.eax);  // 00772FD3 push eax
        CallAt(c, 0x002F5E10, 0x00772FD9);  // 00772FD4 call 0x002F5E10
        goto loc_00772FE2;  // 00772FD9 jmp 0x00772FE2
    }
    Push(c, c.edi);  // 00772FDB push edi
    CallAt(c, R32(0x9228D0u), 0x00772FE2);  // 00772FDC call [0x009228D0]
loc_00772FE2:
    c.esp = c.esp + 0x4u;  // 00772FE2 add esp, 0x04
loc_00772FE5:
    Push(c, 0x3E99999Au);  // 00772FE5 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00772FEF);  // 00772FEA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772FEF add esp, 0x04
    goto loc_00772497;  // 00772FF2 jmp 0x00772497
}

// BroLvl_buchholz_WaitLoop_7772D0 (007772D0): the texts targetname, sherman, ShermanTank, v_sherman_snow, sherman_special, v_sherman_buchholz, panzeriv, panzerIV, v_panzeriv_europesnow, no_turret, player_panzeriv; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScriptString_Equals, BroLvl_buchholz_ShermanVsPanzer, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, Scr_AddThreadImport, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt, BroLvl_buchholz_GetEntKeyB527D7F6, ScriptKeyTable_Find, KeyTable_Set, Anim_HasFloat_807116C4, Anim_GetFloat_807116C4, Scr_StartThread_ent_str_f_ORAN_4B0950; the script interface's 0x9221D0, 0x9222FC, 0x922210, 0x9221A4, 0x922B94, 0x92287C, 0x922880, 0x9228C0; a loop; an SEH frame
void BroLvl_buchholz_WaitLoop_7772D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007772D0 push 0xFFFFFFFF
    Push(c, 0x368ACCu);  // 007772D2 push 0x368ACC
    c.eax = R32(c.fs_base);  // 007772D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007772DD push eax
    W32(c.fs_base, c.esp);  // 007772DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x80u;  // 007772E5 sub esp, 0x80
    Push(c, c.ebx);  // 007772EB push ebx
    Push(c, c.ebp);  // 007772EC push ebp
    Push(c, c.esi);  // 007772ED push esi
    Push(c, c.edi);  // 007772EE push edi
    c.ecx = R32(c.esp + 0xB0u);  // 007772EF mov ecx, [esp+0xB0]
    W32(c.esp + 0x18u, c.ecx);  // 007772F6 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 007772FA movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00777307 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x98u, 0x3u);  // 0077730B mov dword ptr [esp+0x98], 0x03
    if (EvenParity(ua & ub)) {  // 00777316 jnp 0x00777321
        Push(c, c.ecx);  // 00777318 push ecx
        CallAt(c, 0x0011E4F0, 0x0077731E);  // 00777319 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0077731E add esp, 0x04
    }
    c.eax = R32(c.esp + 0xBCu);  // 00777321 mov eax, [esp+0xBC]
    if (c.eax == R32(0x922EC0u)) {  // 0077732E jnz 0x0077733B
        W32(c.esp + 0xBCu, 0x1u);  // 00777330 mov dword ptr [esp+0xBC], 0x01
    }
    c.ecx = R32(c.esp + 0xC0u);  // 0077733B mov ecx, [esp+0xC0]
    W32(c.esp + 0x18u, c.ecx);  // 00777342 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00777346 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00777353 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00777357 jp 0x0077736A
        LoadSS(c, 0, R32(0x83EBA8u));  // 00777359 movss xmm0, dword ptr [0x0083EBA8]
        W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 00777361 movss [esp+0xC0], xmm0
    }
    Push(c, 0x82DDA8u);  // 0077736A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0077736F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00777378);  // 00777373 call 0x0011EB50
    Push(c, 0x0u);  // 00777378 push 0x00
    Push(c, 0x0u);  // 0077737A push 0x00
    c.edx = c.esp + 0x20u;  // 0077737C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00777380 push edx
    c.eax = c.esp + 0xB8u;  // 00777381 lea eax, [esp+0xB8]
    Push(c, c.eax);  // 00777388 push eax
    W8(c.esp + 0xA8u, uint8_t(0x4u));  // 00777389 mov byte ptr [esp+0xA8], 0x04
    CallAt(c, R32(0x9221D0u), 0x00777397);  // 00777391 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00777397 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0077739A lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 0077739E mov [esp+0x14], eax
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 007773A2 mov byte ptr [esp+0x98], 0x03
    CallAt(c, 0x0011D640, 0x007773AF);  // 007773AA call 0x0011D640
    c.edx = R32(c.esp + 0xBCu);  // 007773AF mov edx, [esp+0xBC]
    c.ecx = R32(0x922EC0u);  // 007773B6 mov ecx, [0x00922EC0]
    c.eax = 0u;  // 007773BC xor eax, eax
    c.esi = 0u;  // 007773BE xor esi, esi
    c.ebp = 0u;  // 007773C0 xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 007773C4 setnle al
    W32(c.esp + 0x18u, c.ecx);  // 007773C7 mov [esp+0x18], ecx
    if (c.eax == 0) goto loc_00777A2E;  // 007773CD jz 0x00777A2E
    SetLow8(c.ebx, 0xCu);  // 007773D3 mov bl, 0x0C
    goto loc_007773E0;  // 007773D5 jmp 0x007773E0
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

// BroLvl_buchholz_WaitTillLoop_777AB0 (00777AB0): a piece of FUN_007772d0 (+0x7E0); the texts train_cars, engine, boxcara, fuelcar, openboxcara, boxcarb, boxcarc, boxcard, openboxcarb, boxcare, boxcarf, train_x, BUC_Train_Explo_L, BUC_Train_Explo_R; calls ScriptString_FromText, BroLvl_buchholz_CopyEntArrayByName, DynArray_Resize, ScrField_hce29c482, ScriptString_Copy, ScriptString_Release, BroLvl_prologue_DynArray_At_Resize, ScrObj_SetString_C44, ScrHandle_GetString2B48, Scr_WaitTill, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, Scr_WaitFrames, Scr_Free; the script interface's 0x922188, 0x922C44, 0x9221C4, 0x922214, 0x9224FC, 0x922928, 0x922170, 0x922A30, 0x9221E4, 0x92216C, 0x92255C; a loop; an SEH frame
void BroLvl_buchholz_WaitTillLoop_777AB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00777AB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00777AB6 push 0xFFFFFFFF
    Push(c, 0x368B4Eu);  // 00777AB8 push 0x368B4E
    Push(c, c.eax);  // 00777ABD push eax
    c.eax = R32(0x922078u);  // 00777ABE mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 00777AC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 00777ACA sub esp, 0x50
    Push(c, c.ebx);  // 00777ACD push ebx
    Push(c, c.ebp);  // 00777ACE push ebp
    Push(c, c.esi);  // 00777ACF push esi
    c.esi = 0u;  // 00777AD0 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 00777AD4 push edi
    if (ua != ub) {  // 00777AD5 jz 0x00777ADC
        c.eax = c.eax + 0x4u;  // 00777AD7 add eax, 0x04
        goto loc_00777ADE;  // 00777ADA jmp 0x00777ADE
    }
    c.eax = 0u;  // 00777ADC xor eax, eax
loc_00777ADE:
    c.eax = R32(c.eax);  // 00777ADE mov eax, [eax]
    Push(c, 0x281EA37Bu);  // 00777AE0 push 0x281EA37B
    Push(c, c.eax);  // 00777AE5 push eax
    CallAt(c, R32(0x922188u), 0x00777AEC);  // 00777AE6 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 00777AEC add esp, 0x04
    c.ecx = c.esp;  // 00777AEF mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 00777AF1 mov [esp+0x50], esp
    Push(c, 0x820E38u);  // 00777AF5 push 0x820E38
    CallAt(c, 0x0011EB50, 0x00777AFF);  // 00777AFA call 0x0011EB50
    c.eax = c.esp + 0x58u;  // 00777AFF lea eax, [esp+0x58]
    Push(c, c.eax);  // 00777B03 push eax
    CallAt(c, 0x0076F8C0, 0x00777B09);  // 00777B04 call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 00777B09 add esp, 0x08
    c.ecx = R32(c.esp + 0x5Cu);  // 00777B0C mov ecx, [esp+0x5C]
    c.eax = 0u;  // 00777B10 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 00777B14 setnle al
    W32(c.esp + 0x68u, c.esi);  // 00777B17 mov [esp+0x68], esi
    W32(c.esp + 0x38u, c.esi);  // 00777B1B mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 00777B1F mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 00777B23 mov [esp+0x40], esi
    W32(c.esp + 0x4Cu, c.ecx);  // 00777B27 mov [esp+0x4C], ecx
    if (c.eax == c.esi) goto loc_00778206;  // 00777B2D jz 0x00778206
    c.edi = 0u;  // 00777B33 xor edi, edi
    c.esi = 0x1u;  // 00777B35 mov esi, 0x01
    goto loc_00777B40;  // 00777B3A jmp 0x00777B40
loc_00777B3C:
    c.ecx = R32(c.esp + 0x5Cu);  // 00777B3C mov ecx, [esp+0x5C]
loc_00777B40:
    c.ebp = c.esi - 0x1u;  // 00777B40 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00777B45 jnb 0x00777B50
        c.ecx = R32(c.esp + 0x54u);  // 00777B47 mov ecx, [esp+0x54]
        c.eax = c.edi + c.ecx * 1;  // 00777B4B lea eax, [edi+ecx*1]
        goto loc_00777B64;  // 00777B4E jmp 0x00777B64
    }
    c.edx = c.esi + 0x3u;  // 00777B50 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00777B53 push edx
    Push(c, c.esi);  // 00777B54 push esi
    c.ecx = c.esp + 0x5Cu;  // 00777B55 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777B5E);  // 00777B59 call 0x00015A90
    c.eax = R32(c.esp + 0x54u);  // 00777B5E mov eax, [esp+0x54]
    c.eax = c.eax + c.edi;  // 00777B62 add eax, edi
loc_00777B64:
    c.edx = R32(c.eax);  // 00777B64 mov edx, [eax]
    Push(c, c.ecx);  // 00777B66 push ecx
    c.ecx = c.esp;  // 00777B67 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777B69 mov [esp+0x54], esp
    W32(c.ecx, c.edx);  // 00777B6D mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00777B74);  // 00777B6F call 0x0018F890
    c.ecx = R32(c.eax);  // 00777B74 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777B76 add esp, 0x04
    if (c.ecx != 0) goto loc_00777C1C;  // 00777B7B jnz 0x00777C1C
    Push(c, 0x821120u);  // 00777B81 push 0x821120
    c.ecx = c.esp + 0x14u;  // 00777B86 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00777B8F);  // 00777B8A call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x5Cu);
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00777B93 mov byte ptr [esp+0x68], 0x01
    if (ua < ub) {  // 00777B98 jnb 0x00777BA3
        c.eax = R32(c.esp + 0x54u);  // 00777B9A mov eax, [esp+0x54]
        c.ebx = c.edi + c.eax * 1;  // 00777B9E lea ebx, [edi+eax*1]
        goto loc_00777BB8;  // 00777BA1 jmp 0x00777BB8
    }
    c.ecx = c.esi + 0x3u;  // 00777BA3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00777BA6 push ecx
    Push(c, c.esi);  // 00777BA7 push esi
    c.ecx = c.esp + 0x5Cu;  // 00777BA8 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777BB1);  // 00777BAC call 0x00015A90
    c.edx = R32(c.esp + 0x54u);  // 00777BB1 mov edx, [esp+0x54]
    c.ebx = c.edi + c.edx * 1;  // 00777BB5 lea ebx, [edi+edx*1]
loc_00777BB8:
    Push(c, c.ecx);  // 00777BB8 push ecx
    c.eax = c.esp + 0x14u;  // 00777BB9 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00777BBD mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777BBF mov [esp+0x54], esp
    Push(c, c.eax);  // 00777BC3 push eax
    CallAt(c, 0x0011D5E0, 0x00777BC9);  // 00777BC4 call 0x0011D5E0
    c.ecx = R32(c.ebx);  // 00777BC9 mov ecx, [ebx]
    Push(c, c.ecx);  // 00777BCB push ecx
    CallAt(c, R32(0x922C44u), 0x00777BD2);  // 00777BCC call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00777BD2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00777BD5 lea ecx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00777BD9 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x00777BE3);  // 00777BDE call 0x0011D640
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 00777BE7 jnb 0x00777BFB
        c.edx = R32(c.esp + 0x54u);  // 00777BE9 mov edx, [esp+0x54]
        c.eax = c.edi + c.edx * 1;  // 00777BED lea eax, [edi+edx*1]
        c.edx = R32(c.eax);  // 00777BF0 mov edx, [eax]
        W32(c.esp + 0x38u, c.edx);  // 00777BF2 mov [esp+0x38], edx
        goto loc_007780A1;  // 00777BF6 jmp 0x007780A1
    }
    c.eax = c.esi + 0x3u;  // 00777BFB lea eax, [esi+0x03]
    Push(c, c.eax);  // 00777BFE push eax
    Push(c, c.esi);  // 00777BFF push esi
    c.ecx = c.esp + 0x5Cu;  // 00777C00 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777C09);  // 00777C04 call 0x00015A90
    c.ecx = R32(c.esp + 0x54u);  // 00777C09 mov ecx, [esp+0x54]
    c.edx = R32(c.edi + c.ecx * 1);  // 00777C0D mov edx, [edi+ecx*1]
    c.eax = c.edi + c.ecx * 1;  // 00777C10 lea eax, [edi+ecx*1]
    W32(c.esp + 0x38u, c.edx);  // 00777C13 mov [esp+0x38], edx
    goto loc_007780A1;  // 00777C17 jmp 0x007780A1
loc_00777C1C:
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 00777C20 jnb 0x00777C2A
        c.eax = R32(c.esp + 0x54u);  // 00777C22 mov eax, [esp+0x54]
        c.eax = c.eax + c.edi;  // 00777C26 add eax, edi
        goto loc_00777C3F;  // 00777C28 jmp 0x00777C3F
    }
    c.ecx = c.esi + 0x3u;  // 00777C2A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00777C2D push ecx
    Push(c, c.esi);  // 00777C2E push esi
    c.ecx = c.esp + 0x5Cu;  // 00777C2F lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777C38);  // 00777C33 call 0x00015A90
    c.edx = R32(c.esp + 0x54u);  // 00777C38 mov edx, [esp+0x54]
    c.eax = c.edi + c.edx * 1;  // 00777C3C lea eax, [edi+edx*1]
loc_00777C3F:
    c.eax = R32(c.eax);  // 00777C3F mov eax, [eax]
    Push(c, c.ecx);  // 00777C41 push ecx
    c.ecx = c.esp;  // 00777C42 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777C44 mov [esp+0x54], esp
    W32(c.ecx, c.eax);  // 00777C48 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00777C4F);  // 00777C4A call 0x0018F890
    c.ecx = R32(c.eax);  // 00777C4F mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777C51 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_00777CC0;  // 00777C57 jnz 0x00777CC0
    Push(c, 0x821118u);  // 00777C59 push 0x821118
    c.ecx = c.esp + 0x18u;  // 00777C5E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00777C67);  // 00777C62 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x5Cu);
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00777C6B mov byte ptr [esp+0x68], 0x02
    if (ua < ub) {  // 00777C70 jnb 0x00777C7B
        c.ecx = R32(c.esp + 0x54u);  // 00777C72 mov ecx, [esp+0x54]
        c.ebx = c.edi + c.ecx * 1;  // 00777C76 lea ebx, [edi+ecx*1]
        goto loc_00777C90;  // 00777C79 jmp 0x00777C90
    }
    c.edx = c.esi + 0x3u;  // 00777C7B lea edx, [esi+0x03]
    Push(c, c.edx);  // 00777C7E push edx
    Push(c, c.esi);  // 00777C7F push esi
    c.ecx = c.esp + 0x5Cu;  // 00777C80 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777C89);  // 00777C84 call 0x00015A90
    c.eax = R32(c.esp + 0x54u);  // 00777C89 mov eax, [esp+0x54]
    c.ebx = c.edi + c.eax * 1;  // 00777C8D lea ebx, [edi+eax*1]
loc_00777C90:
    Push(c, c.ecx);  // 00777C90 push ecx
    c.edx = c.esp + 0x18u;  // 00777C91 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00777C95 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777C97 mov [esp+0x54], esp
    Push(c, c.edx);  // 00777C9B push edx
    CallAt(c, 0x0011D5E0, 0x00777CA1);  // 00777C9C call 0x0011D5E0
    c.eax = R32(c.ebx);  // 00777CA1 mov eax, [ebx]
    Push(c, c.eax);  // 00777CA3 push eax
    CallAt(c, R32(0x922C44u), 0x00777CAA);  // 00777CA4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00777CAA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00777CAD lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00777CB1 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x00777CBB);  // 00777CB6 call 0x0011D640
    goto loc_007780A1;  // 00777CBB jmp 0x007780A1
loc_00777CC0:
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 00777CC4 jnb 0x00777CCF
        c.ecx = R32(c.esp + 0x54u);  // 00777CC6 mov ecx, [esp+0x54]
        c.eax = c.edi + c.ecx * 1;  // 00777CCA lea eax, [edi+ecx*1]
        goto loc_00777CE3;  // 00777CCD jmp 0x00777CE3
    }
    c.edx = c.esi + 0x3u;  // 00777CCF lea edx, [esi+0x03]
    Push(c, c.edx);  // 00777CD2 push edx
    Push(c, c.esi);  // 00777CD3 push esi
    c.ecx = c.esp + 0x5Cu;  // 00777CD4 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777CDD);  // 00777CD8 call 0x00015A90
    c.eax = R32(c.esp + 0x54u);  // 00777CDD mov eax, [esp+0x54]
    c.eax = c.eax + c.edi;  // 00777CE1 add eax, edi
loc_00777CE3:
    c.edx = R32(c.eax);  // 00777CE3 mov edx, [eax]
    Push(c, c.ecx);  // 00777CE5 push ecx
    c.ecx = c.esp;  // 00777CE6 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777CE8 mov [esp+0x54], esp
    W32(c.ecx, c.edx);  // 00777CEC mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00777CF3);  // 00777CEE call 0x0018F890
    c.ecx = R32(c.eax);  // 00777CF3 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777CF5 add esp, 0x04
    if (c.ecx != 0x2u) goto loc_00777D9C;  // 00777CFB jnz 0x00777D9C
    Push(c, 0x821110u);  // 00777D01 push 0x821110
    c.ecx = c.esp + 0x1Cu;  // 00777D06 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00777D0F);  // 00777D0A call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x5Cu);
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00777D13 mov byte ptr [esp+0x68], 0x03
    if (ua < ub) {  // 00777D18 jnb 0x00777D23
        c.eax = R32(c.esp + 0x54u);  // 00777D1A mov eax, [esp+0x54]
        c.ebx = c.edi + c.eax * 1;  // 00777D1E lea ebx, [edi+eax*1]
        goto loc_00777D38;  // 00777D21 jmp 0x00777D38
    }
    c.ecx = c.esi + 0x3u;  // 00777D23 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00777D26 push ecx
    Push(c, c.esi);  // 00777D27 push esi
    c.ecx = c.esp + 0x5Cu;  // 00777D28 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777D31);  // 00777D2C call 0x00015A90
    c.edx = R32(c.esp + 0x54u);  // 00777D31 mov edx, [esp+0x54]
    c.ebx = c.edi + c.edx * 1;  // 00777D35 lea ebx, [edi+edx*1]
loc_00777D38:
    Push(c, c.ecx);  // 00777D38 push ecx
    c.eax = c.esp + 0x1Cu;  // 00777D39 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 00777D3D mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777D3F mov [esp+0x54], esp
    Push(c, c.eax);  // 00777D43 push eax
    CallAt(c, 0x0011D5E0, 0x00777D49);  // 00777D44 call 0x0011D5E0
    c.ecx = R32(c.ebx);  // 00777D49 mov ecx, [ebx]
    Push(c, c.ecx);  // 00777D4B push ecx
    CallAt(c, R32(0x922C44u), 0x00777D52);  // 00777D4C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00777D52 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00777D55 lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00777D59 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x00777D63);  // 00777D5E call 0x0011D640
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 00777D67 jnb 0x00777D7B
        c.edx = R32(c.esp + 0x54u);  // 00777D69 mov edx, [esp+0x54]
        c.eax = c.edi + c.edx * 1;  // 00777D6D lea eax, [edi+edx*1]
        c.edx = R32(c.eax);  // 00777D70 mov edx, [eax]
        W32(c.esp + 0x40u, c.edx);  // 00777D72 mov [esp+0x40], edx
        goto loc_007780A1;  // 00777D76 jmp 0x007780A1
    }
    c.eax = c.esi + 0x3u;  // 00777D7B lea eax, [esi+0x03]
    Push(c, c.eax);  // 00777D7E push eax
    Push(c, c.esi);  // 00777D7F push esi
    c.ecx = c.esp + 0x5Cu;  // 00777D80 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777D89);  // 00777D84 call 0x00015A90
    c.ecx = R32(c.esp + 0x54u);  // 00777D89 mov ecx, [esp+0x54]
    c.edx = R32(c.edi + c.ecx * 1);  // 00777D8D mov edx, [edi+ecx*1]
    c.eax = c.edi + c.ecx * 1;  // 00777D90 lea eax, [edi+ecx*1]
    W32(c.esp + 0x40u, c.edx);  // 00777D93 mov [esp+0x40], edx
    goto loc_007780A1;  // 00777D97 jmp 0x007780A1
loc_00777D9C:
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 00777DA0 jnb 0x00777DAA
        c.eax = R32(c.esp + 0x54u);  // 00777DA2 mov eax, [esp+0x54]
        c.eax = c.eax + c.edi;  // 00777DA6 add eax, edi
        goto loc_00777DBF;  // 00777DA8 jmp 0x00777DBF
    }
    c.ecx = c.esi + 0x3u;  // 00777DAA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00777DAD push ecx
    Push(c, c.esi);  // 00777DAE push esi
    c.ecx = c.esp + 0x5Cu;  // 00777DAF lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777DB8);  // 00777DB3 call 0x00015A90
    c.edx = R32(c.esp + 0x54u);  // 00777DB8 mov edx, [esp+0x54]
    c.eax = c.edi + c.edx * 1;  // 00777DBC lea eax, [edi+edx*1]
loc_00777DBF:
    c.eax = R32(c.eax);  // 00777DBF mov eax, [eax]
    Push(c, c.ecx);  // 00777DC1 push ecx
    c.ecx = c.esp;  // 00777DC2 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777DC4 mov [esp+0x54], esp
    W32(c.ecx, c.eax);  // 00777DC8 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00777DCF);  // 00777DCA call 0x0018F890
    c.ecx = R32(c.eax);  // 00777DCF mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777DD1 add esp, 0x04
    if (c.ecx != 0x3u) goto loc_00777E40;  // 00777DD7 jnz 0x00777E40
    Push(c, 0x821104u);  // 00777DD9 push 0x821104
    c.ecx = c.esp + 0x20u;  // 00777DDE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00777DE7);  // 00777DE2 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x5Cu);
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00777DEB mov byte ptr [esp+0x68], 0x04
    if (ua < ub) {  // 00777DF0 jnb 0x00777DFB
        c.ecx = R32(c.esp + 0x54u);  // 00777DF2 mov ecx, [esp+0x54]
        c.ebx = c.edi + c.ecx * 1;  // 00777DF6 lea ebx, [edi+ecx*1]
        goto loc_00777E10;  // 00777DF9 jmp 0x00777E10
    }
    c.edx = c.esi + 0x3u;  // 00777DFB lea edx, [esi+0x03]
    Push(c, c.edx);  // 00777DFE push edx
    Push(c, c.esi);  // 00777DFF push esi
    c.ecx = c.esp + 0x5Cu;  // 00777E00 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777E09);  // 00777E04 call 0x00015A90
    c.eax = R32(c.esp + 0x54u);  // 00777E09 mov eax, [esp+0x54]
    c.ebx = c.edi + c.eax * 1;  // 00777E0D lea ebx, [edi+eax*1]
loc_00777E10:
    Push(c, c.ecx);  // 00777E10 push ecx
    c.edx = c.esp + 0x20u;  // 00777E11 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00777E15 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777E17 mov [esp+0x54], esp
    Push(c, c.edx);  // 00777E1B push edx
    CallAt(c, 0x0011D5E0, 0x00777E21);  // 00777E1C call 0x0011D5E0
    c.eax = R32(c.ebx);  // 00777E21 mov eax, [ebx]
    Push(c, c.eax);  // 00777E23 push eax
    CallAt(c, R32(0x922C44u), 0x00777E2A);  // 00777E24 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00777E2A add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00777E2D lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00777E31 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x00777E3B);  // 00777E36 call 0x0011D640
    goto loc_007780A1;  // 00777E3B jmp 0x007780A1
loc_00777E40:
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 00777E44 jnb 0x00777E4F
        c.ecx = R32(c.esp + 0x54u);  // 00777E46 mov ecx, [esp+0x54]
        c.eax = c.edi + c.ecx * 1;  // 00777E4A lea eax, [edi+ecx*1]
        goto loc_00777E63;  // 00777E4D jmp 0x00777E63
    }
    c.edx = c.esi + 0x3u;  // 00777E4F lea edx, [esi+0x03]
    Push(c, c.edx);  // 00777E52 push edx
    Push(c, c.esi);  // 00777E53 push esi
    c.ecx = c.esp + 0x5Cu;  // 00777E54 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00777E5D);  // 00777E58 call 0x00015A90
    c.eax = R32(c.esp + 0x54u);  // 00777E5D mov eax, [esp+0x54]
    c.eax = c.eax + c.edi;  // 00777E61 add eax, edi
loc_00777E63:
    c.edx = R32(c.eax);  // 00777E63 mov edx, [eax]
    Push(c, c.ecx);  // 00777E65 push ecx
    c.ecx = c.esp;  // 00777E66 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777E68 mov [esp+0x54], esp
    W32(c.ecx, c.edx);  // 00777E6C mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00777E73);  // 00777E6E call 0x0018F890
    c.ecx = R32(c.eax);  // 00777E73 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777E75 add esp, 0x04
    if (c.ecx == 0x4u) {  // 00777E7B jnz 0x00777EB9
        Push(c, 0x8210FCu);  // 00777E7D push 0x8210FC
        c.ecx = c.esp + 0x24u;  // 00777E82 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x00777E8B);  // 00777E86 call 0x0011EB50
        c.eax = c.esp + 0x20u;  // 00777E8B lea eax, [esp+0x20]
        Push(c, c.eax);  // 00777E8F push eax
        Push(c, c.ebp);  // 00777E90 push ebp
        c.ecx = c.esp + 0x5Cu;  // 00777E91 lea ecx, [esp+0x5C]
        W8(c.esp + 0x70u, uint8_t(0x5u));  // 00777E95 mov byte ptr [esp+0x70], 0x05
        CallAt(c, 0x0045CB70, 0x00777E9F);  // 00777E9A call 0x0045CB70
        c.ecx = c.eax;  // 00777E9F mov ecx, eax
        CallAt(c, 0x0011A140, 0x00777EA6);  // 00777EA1 call 0x0011A140
        c.ecx = c.esp + 0x20u;  // 00777EA6 lea ecx, [esp+0x20]
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 00777EAA mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x00777EB4);  // 00777EAF call 0x0011D640
        goto loc_007780A1;  // 00777EB4 jmp 0x007780A1
    }
    Push(c, c.ebp);  // 00777EB9 push ebp
    c.ecx = c.esp + 0x58u;  // 00777EBA lea ecx, [esp+0x58]
    CallAt(c, 0x0045CB70, 0x00777EC3);  // 00777EBE call 0x0045CB70
    c.edx = R32(c.eax);  // 00777EC3 mov edx, [eax]
    Push(c, c.ecx);  // 00777EC5 push ecx
    c.ecx = c.esp;  // 00777EC6 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777EC8 mov [esp+0x54], esp
    W32(c.ecx, c.edx);  // 00777ECC mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00777ED3);  // 00777ECE call 0x0018F890
    c.ecx = R32(c.eax);  // 00777ED3 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777ED5 add esp, 0x04
    if (c.ecx == 0x5u) {  // 00777EDB jnz 0x00777F19
        Push(c, 0x8210F4u);  // 00777EDD push 0x8210F4
        c.ecx = c.esp + 0x28u;  // 00777EE2 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x00777EEB);  // 00777EE6 call 0x0011EB50
        c.eax = c.esp + 0x24u;  // 00777EEB lea eax, [esp+0x24]
        Push(c, c.eax);  // 00777EEF push eax
        Push(c, c.ebp);  // 00777EF0 push ebp
        c.ecx = c.esp + 0x5Cu;  // 00777EF1 lea ecx, [esp+0x5C]
        W8(c.esp + 0x70u, uint8_t(0x6u));  // 00777EF5 mov byte ptr [esp+0x70], 0x06
        CallAt(c, 0x0045CB70, 0x00777EFF);  // 00777EFA call 0x0045CB70
        c.ecx = c.eax;  // 00777EFF mov ecx, eax
        CallAt(c, 0x0011A140, 0x00777F06);  // 00777F01 call 0x0011A140
        c.ecx = c.esp + 0x24u;  // 00777F06 lea ecx, [esp+0x24]
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 00777F0A mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x00777F14);  // 00777F0F call 0x0011D640
        goto loc_007780A1;  // 00777F14 jmp 0x007780A1
    }
    Push(c, c.ebp);  // 00777F19 push ebp
    c.ecx = c.esp + 0x58u;  // 00777F1A lea ecx, [esp+0x58]
    CallAt(c, 0x0045CB70, 0x00777F23);  // 00777F1E call 0x0045CB70
    c.edx = R32(c.eax);  // 00777F23 mov edx, [eax]
    Push(c, c.ecx);  // 00777F25 push ecx
    c.ecx = c.esp;  // 00777F26 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777F28 mov [esp+0x54], esp
    W32(c.ecx, c.edx);  // 00777F2C mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00777F33);  // 00777F2E call 0x0018F890
    c.ecx = R32(c.eax);  // 00777F33 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777F35 add esp, 0x04
    if (c.ecx == 0x6u) {  // 00777F3B jnz 0x00777F79
        Push(c, 0x8210ECu);  // 00777F3D push 0x8210EC
        c.ecx = c.esp + 0x2Cu;  // 00777F42 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x00777F4B);  // 00777F46 call 0x0011EB50
        c.eax = c.esp + 0x28u;  // 00777F4B lea eax, [esp+0x28]
        Push(c, c.eax);  // 00777F4F push eax
        Push(c, c.ebp);  // 00777F50 push ebp
        c.ecx = c.esp + 0x5Cu;  // 00777F51 lea ecx, [esp+0x5C]
        W8(c.esp + 0x70u, uint8_t(0x7u));  // 00777F55 mov byte ptr [esp+0x70], 0x07
        CallAt(c, 0x0045CB70, 0x00777F5F);  // 00777F5A call 0x0045CB70
        c.ecx = c.eax;  // 00777F5F mov ecx, eax
        CallAt(c, 0x0011A140, 0x00777F66);  // 00777F61 call 0x0011A140
        c.ecx = c.esp + 0x28u;  // 00777F66 lea ecx, [esp+0x28]
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 00777F6A mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x00777F74);  // 00777F6F call 0x0011D640
        goto loc_007780A1;  // 00777F74 jmp 0x007780A1
    }
    Push(c, c.ebp);  // 00777F79 push ebp
    c.ecx = c.esp + 0x58u;  // 00777F7A lea ecx, [esp+0x58]
    CallAt(c, 0x0045CB70, 0x00777F83);  // 00777F7E call 0x0045CB70
    c.edx = R32(c.eax);  // 00777F83 mov edx, [eax]
    Push(c, c.ecx);  // 00777F85 push ecx
    c.ecx = c.esp;  // 00777F86 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777F88 mov [esp+0x54], esp
    W32(c.ecx, c.edx);  // 00777F8C mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00777F93);  // 00777F8E call 0x0018F890
    c.ecx = R32(c.eax);  // 00777F93 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777F95 add esp, 0x04
    if (c.ecx == 0x7u) {  // 00777F9B jnz 0x00777FD9
        Push(c, 0x8210E0u);  // 00777F9D push 0x8210E0
        c.ecx = c.esp + 0x30u;  // 00777FA2 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x00777FAB);  // 00777FA6 call 0x0011EB50
        c.eax = c.esp + 0x2Cu;  // 00777FAB lea eax, [esp+0x2C]
        Push(c, c.eax);  // 00777FAF push eax
        Push(c, c.ebp);  // 00777FB0 push ebp
        c.ecx = c.esp + 0x5Cu;  // 00777FB1 lea ecx, [esp+0x5C]
        W8(c.esp + 0x70u, uint8_t(0x8u));  // 00777FB5 mov byte ptr [esp+0x70], 0x08
        CallAt(c, 0x0045CB70, 0x00777FBF);  // 00777FBA call 0x0045CB70
        c.ecx = c.eax;  // 00777FBF mov ecx, eax
        CallAt(c, 0x0011A140, 0x00777FC6);  // 00777FC1 call 0x0011A140
        c.ecx = c.esp + 0x2Cu;  // 00777FC6 lea ecx, [esp+0x2C]
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 00777FCA mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x00777FD4);  // 00777FCF call 0x0011D640
        goto loc_007780A1;  // 00777FD4 jmp 0x007780A1
    }
    Push(c, c.ebp);  // 00777FD9 push ebp
    c.ecx = c.esp + 0x58u;  // 00777FDA lea ecx, [esp+0x58]
    CallAt(c, 0x0045CB70, 0x00777FE3);  // 00777FDE call 0x0045CB70
    c.edx = R32(c.eax);  // 00777FE3 mov edx, [eax]
    Push(c, c.ecx);  // 00777FE5 push ecx
    c.ecx = c.esp;  // 00777FE6 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00777FE8 mov [esp+0x54], esp
    W32(c.ecx, c.edx);  // 00777FEC mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00777FF3);  // 00777FEE call 0x0018F890
    c.ecx = R32(c.eax);  // 00777FF3 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00777FF5 add esp, 0x04
    if (c.ecx == 0x8u) {  // 00777FFB jnz 0x00778036
        Push(c, 0x8210D8u);  // 00777FFD push 0x8210D8
        c.ecx = c.esp + 0x34u;  // 00778002 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0077800B);  // 00778006 call 0x0011EB50
        c.eax = c.esp + 0x30u;  // 0077800B lea eax, [esp+0x30]
        Push(c, c.eax);  // 0077800F push eax
        Push(c, c.ebp);  // 00778010 push ebp
        c.ecx = c.esp + 0x5Cu;  // 00778011 lea ecx, [esp+0x5C]
        W8(c.esp + 0x70u, uint8_t(0x9u));  // 00778015 mov byte ptr [esp+0x70], 0x09
        CallAt(c, 0x0045CB70, 0x0077801F);  // 0077801A call 0x0045CB70
        c.ecx = c.eax;  // 0077801F mov ecx, eax
        CallAt(c, 0x0011A140, 0x00778026);  // 00778021 call 0x0011A140
        c.ecx = c.esp + 0x30u;  // 00778026 lea ecx, [esp+0x30]
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 0077802A mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x00778034);  // 0077802F call 0x0011D640
        goto loc_007780A1;  // 00778034 jmp 0x007780A1
    }
    Push(c, c.ebp);  // 00778036 push ebp
    c.ecx = c.esp + 0x58u;  // 00778037 lea ecx, [esp+0x58]
    CallAt(c, 0x0045CB70, 0x00778040);  // 0077803B call 0x0045CB70
    c.edx = R32(c.eax);  // 00778040 mov edx, [eax]
    Push(c, c.ecx);  // 00778042 push ecx
    c.ecx = c.esp;  // 00778043 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00778045 mov [esp+0x54], esp
    W32(c.ecx, c.edx);  // 00778049 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00778050);  // 0077804B call 0x0018F890
    c.ecx = R32(c.eax);  // 00778050 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00778052 add esp, 0x04
    if (c.ecx != 0x9u) goto loc_007780A1;  // 00778058 jnz 0x007780A1
    Push(c, 0x8210D0u);  // 0077805A push 0x8210D0
    c.ecx = c.esp + 0x38u;  // 0077805F lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00778068);  // 00778063 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 00778068 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0077806C push eax
    Push(c, c.ebp);  // 0077806D push ebp
    c.ecx = c.esp + 0x5Cu;  // 0077806E lea ecx, [esp+0x5C]
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 00778072 mov byte ptr [esp+0x70], 0x0A
    CallAt(c, 0x0045CB70, 0x0077807C);  // 00778077 call 0x0045CB70
    c.ecx = c.eax;  // 0077807C mov ecx, eax
    CallAt(c, 0x0011A140, 0x00778083);  // 0077807E call 0x0011A140
    c.ecx = c.esp + 0x34u;  // 00778083 lea ecx, [esp+0x34]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00778087 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x00778091);  // 0077808C call 0x0011D640
    Push(c, c.ebp);  // 00778091 push ebp
    c.ecx = c.esp + 0x58u;  // 00778092 lea ecx, [esp+0x58]
    CallAt(c, 0x0045CB70, 0x0077809B);  // 00778096 call 0x0045CB70
    c.ecx = R32(c.eax);  // 0077809B mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0077809D mov [esp+0x3C], ecx
loc_007780A1:
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 007780A5 jnb 0x007780B0
        c.edx = R32(c.esp + 0x54u);  // 007780A7 mov edx, [esp+0x54]
        c.ecx = c.edi + c.edx * 1;  // 007780AB lea ecx, [edi+edx*1]
        goto loc_007780C4;  // 007780AE jmp 0x007780C4
    }
    c.eax = c.esi + 0x3u;  // 007780B0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 007780B3 push eax
    Push(c, c.esi);  // 007780B4 push esi
    c.ecx = c.esp + 0x5Cu;  // 007780B5 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x007780BE);  // 007780B9 call 0x00015A90
    c.ecx = R32(c.esp + 0x54u);  // 007780BE mov ecx, [esp+0x54]
    c.ecx = c.ecx + c.edi;  // 007780C2 add ecx, edi
loc_007780C4:
    c.edx = c.esp + 0x44u;  // 007780C4 lea edx, [esp+0x44]
    Push(c, c.edx);  // 007780C8 push edx
    CallAt(c, 0x00119E50, 0x007780CE);  // 007780C9 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x44u;  // 007780D1 lea ecx, [esp+0x44]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 007780D5 setnz bl
    CallAt(c, 0x0011D640, 0x007780DD);  // 007780D8 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0077817B;  // 007780DF jz 0x0077817B
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 007780E9 jnb 0x007780F4
        c.eax = R32(c.esp + 0x54u);  // 007780EB mov eax, [esp+0x54]
        c.ecx = c.edi + c.eax * 1;  // 007780EF lea ecx, [edi+eax*1]
        goto loc_00778109;  // 007780F2 jmp 0x00778109
    }
    c.ecx = c.esi + 0x3u;  // 007780F4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007780F7 push ecx
    Push(c, c.esi);  // 007780F8 push esi
    c.ecx = c.esp + 0x5Cu;  // 007780F9 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00778102);  // 007780FD call 0x00015A90
    c.edx = R32(c.esp + 0x54u);  // 00778102 mov edx, [esp+0x54]
    c.ecx = c.edi + c.edx * 1;  // 00778106 lea ecx, [edi+edx*1]
loc_00778109:
    c.eax = c.esp + 0x48u;  // 00778109 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0077810D push eax
    CallAt(c, 0x00119E50, 0x00778113);  // 0077810E call 0x00119E50
    Push(c, 0x1u);  // 00778113 push 0x01
    Push(c, 0x0u);  // 00778115 push 0x00
    Push(c, 0x0u);  // 00778117 push 0x00
    Push(c, 0xD786B4Cu);  // 00778119 push 0xD786B4C
    Push(c, c.eax);  // 0077811E push eax
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 0077811F mov byte ptr [esp+0x7C], 0x0B
    CallAt(c, R32(0x9221C4u), 0x0077812A);  // 00778124 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0077812A add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 0077812D lea ecx, [esp+0x48]
    c.ebx = c.eax;  // 00778131 mov ebx, eax
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00778133 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x0077813D);  // 00778138 call 0x0011D640
    Push(c, c.ebx);  // 0077813D push ebx
    CallAt(c, R32(0x922214u), 0x00778144);  // 0077813E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00778144 add esp, 0x04
    if (c.eax == 0) goto loc_0077817B;  // 00778149 jz 0x0077817B
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 0077814F jnb 0x0077815A
        c.ecx = R32(c.esp + 0x54u);  // 00778151 mov ecx, [esp+0x54]
        c.eax = c.edi + c.ecx * 1;  // 00778155 lea eax, [edi+ecx*1]
        goto loc_0077816E;  // 00778158 jmp 0x0077816E
    }
    c.edx = c.esi + 0x3u;  // 0077815A lea edx, [esi+0x03]
    Push(c, c.edx);  // 0077815D push edx
    Push(c, c.esi);  // 0077815E push esi
    c.ecx = c.esp + 0x5Cu;  // 0077815F lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x00778168);  // 00778163 call 0x00015A90
    c.eax = R32(c.esp + 0x54u);  // 00778168 mov eax, [esp+0x54]
    c.eax = c.eax + c.edi;  // 0077816C add eax, edi
loc_0077816E:
    c.eax = R32(c.eax);  // 0077816E mov eax, [eax]
    Push(c, c.eax);  // 00778170 push eax
    Push(c, c.ebx);  // 00778171 push ebx
    CallAt(c, R32(0x9224FCu), 0x00778178);  // 00778172 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00778178 add esp, 0x08
loc_0077817B:
    c.eax = R32(0x922078u);  // 0077817B mov eax, [0x00922078]
    if (c.eax != 0) {  // 00778182 jz 0x00778189
        c.ebx = c.eax + 0x4u;  // 00778184 lea ebx, [eax+0x04]
        goto loc_0077818B;  // 00778187 jmp 0x0077818B
    }
    c.ebx = 0u;  // 00778189 xor ebx, ebx
loc_0077818B:
    if (c.ebp < R32(c.esp + 0x5Cu)) {  // 0077818F jnb 0x0077819A
        c.ecx = R32(c.esp + 0x54u);  // 00778191 mov ecx, [esp+0x54]
        c.eax = c.edi + c.ecx * 1;  // 00778195 lea eax, [edi+ecx*1]
        goto loc_007781AE;  // 00778198 jmp 0x007781AE
    }
    c.edx = c.esi + 0x3u;  // 0077819A lea edx, [esi+0x03]
    Push(c, c.edx);  // 0077819D push edx
    Push(c, c.esi);  // 0077819E push esi
    c.ecx = c.esp + 0x5Cu;  // 0077819F lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x007781A8);  // 007781A3 call 0x00015A90
    c.eax = R32(c.esp + 0x54u);  // 007781A8 mov eax, [esp+0x54]
    c.eax = c.eax + c.edi;  // 007781AC add eax, edi
loc_007781AE:
    c.ebp = R32(c.eax);  // 007781AE mov ebp, [eax]
    c.ebx = R32(c.ebx);  // 007781B0 mov ebx, [ebx]
    Push(c, 0xCu);  // 007781B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x007781BA);  // 007781B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007781BA add esp, 0x04
    if (c.eax != 0) {  // 007781BF jz 0x007781D3
        W32(c.eax, 0x7F5BA0u);  // 007781C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x760AB0u);  // 007781C7 mov dword ptr [eax+0x04], 0x760AB0
        W32(c.eax + 0x8u, c.ebp);  // 007781CE mov [eax+0x08], ebp
        goto loc_007781D5;  // 007781D1 jmp 0x007781D5
    }
    c.eax = 0u;  // 007781D3 xor eax, eax
loc_007781D5:
    Push(c, c.eax);  // 007781D5 push eax
    Push(c, 0xF95C2FCFu);  // 007781D6 push 0xF95C2FCF
    Push(c, c.ebx);  // 007781DB push ebx
    Push(c, c.ebp);  // 007781DC push ebp
    Push(c, 0x0u);  // 007781DD push 0x00
    Push(c, 0x0u);  // 007781DF push 0x00
    Push(c, 0x0u);  // 007781E1 push 0x00
    CallAt(c, R32(0x922170u), 0x007781E9);  // 007781E3 call [0x00922170]
    c.edx = R32(c.esp + 0x68u);  // 007781E9 mov edx, [esp+0x68]
    c.esp = c.esp + 0x1Cu;  // 007781ED add esp, 0x1C
    c.esi = c.esi + 1u;  // 007781F0 inc esi
    c.eax = 0u;  // 007781F1 xor eax, eax
    c.edi = c.edi + 0x4u;  // 007781F3 add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 007781F6 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 007781FB setl al
    if (c.eax != 0) goto loc_00777B3C;  // 00778200 jnz 0x00777B3C
loc_00778206:
    Push(c, 0x8210C8u);  // 00778206 push 0x8210C8
    c.ecx = c.esp + 0x38u;  // 0077820B lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00778214);  // 0077820F call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 00778214 mov eax, [esp+0x34]
    ua = c.eax;
    W8(c.esp + 0x68u, uint8_t(0xCu));  // 0077821A mov byte ptr [esp+0x68], 0x0C
    if (ua != 0) {  // 0077821F jz 0x00778226
        c.eax = c.eax + 0x6u;  // 00778221 add eax, 0x06
        goto loc_00778228;  // 00778224 jmp 0x00778228
    }
    c.eax = 0u;  // 00778226 xor eax, eax
loc_00778228:
    Push(c, 0x0u);  // 00778228 push 0x00
    Push(c, 0x0u);  // 0077822A push 0x00
    Push(c, 0x0u);  // 0077822C push 0x00
    Push(c, 0x5B1AF321u);  // 0077822E push 0x5B1AF321
    Push(c, c.eax);  // 00778233 push eax
    CallAt(c, R32(0x922A30u), 0x0077823A);  // 00778234 call [0x00922A30]
    c.edi = c.eax;  // 0077823A mov edi, eax
    c.esp = c.esp + 0x14u;  // 0077823C add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 0077823F lea ecx, [esp+0x34]
    W32(c.esp + 0x4Cu, c.edi);  // 00778243 mov [esp+0x4C], edi
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00778247 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x00778251);  // 0077824C call 0x0011D640
    c.eax = R32(0x922078u);  // 00778251 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00778258 jz 0x0077825F
        c.ecx = c.eax + 0x4u;  // 0077825A lea ecx, [eax+0x04]
        goto loc_00778261;  // 0077825D jmp 0x00778261
    }
    c.ecx = 0u;  // 0077825F xor ecx, ecx
loc_00778261:
    c.edx = R32(c.ecx);  // 00778261 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 00778263 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00778268 push eax
    Push(c, c.ecx);  // 00778269 push ecx
    c.eax = c.esp;  // 0077826A mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0077826C mov [esp+0x58], esp
    W32(c.eax, c.edx);  // 00778270 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00778277);  // 00778272 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00778277 add esp, 0x08
    Push(c, 0x8210B4u);  // 0077827A push 0x8210B4
    c.ecx = c.esp + 0x38u;  // 0077827F lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00778288);  // 00778283 call 0x0011EB50
    c.esi = R32(c.esp + 0x38u);  // 00778288 mov esi, [esp+0x38]
    Push(c, 0x0u);  // 0077828C push 0x00
    Push(c, 0x0u);  // 0077828E push 0x00
    Push(c, 0x25635B90u);  // 00778290 push 0x25635B90
    c.eax = c.esp + 0x40u;  // 00778295 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00778299 push eax
    Push(c, c.esi);  // 0077829A push esi
    W8(c.esp + 0x7Cu, uint8_t(0xDu));  // 0077829B mov byte ptr [esp+0x7C], 0x0D
    CallAt(c, R32(0x9221E4u), 0x007782A6);  // 007782A0 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 007782A6 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 007782A9 lea ecx, [esp+0x34]
    c.ebx = c.eax;  // 007782AD mov ebx, eax
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 007782AF mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x007782B9);  // 007782B4 call 0x0011D640
    c.eax = 0x25635B90u;  // 007782B9 mov eax, 0x25635B90
    Push(c, c.eax);  // 007782BE push eax
    Push(c, c.ecx);  // 007782BF push ecx
    c.eax = c.esp;  // 007782C0 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 007782C2 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 007782C6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007782CD);  // 007782C8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007782CD add esp, 0x08
    Push(c, 0x8210A0u);  // 007782D0 push 0x8210A0
    c.ecx = c.esp + 0x3Cu;  // 007782D5 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x007782DE);  // 007782D9 call 0x0011EB50
    c.esi = R32(c.esp + 0x3Cu);  // 007782DE mov esi, [esp+0x3C]
    Push(c, 0x0u);  // 007782E2 push 0x00
    Push(c, 0x0u);  // 007782E4 push 0x00
    Push(c, 0x25635B90u);  // 007782E6 push 0x25635B90
    c.ecx = c.esp + 0x44u;  // 007782EB lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 007782EF push ecx
    Push(c, c.esi);  // 007782F0 push esi
    W8(c.esp + 0x7Cu, uint8_t(0xEu));  // 007782F1 mov byte ptr [esp+0x7C], 0x0E
    CallAt(c, R32(0x9221E4u), 0x007782FC);  // 007782F6 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 007782FC add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 007782FF lea ecx, [esp+0x38]
    c.ebp = c.eax;  // 00778303 mov ebp, eax
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00778305 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x0077830F);  // 0077830A call 0x0011D640
    c.eax = 0x25635B90u;  // 0077830F mov eax, 0x25635B90
    Push(c, c.eax);  // 00778314 push eax
    Push(c, c.ecx);  // 00778315 push ecx
    c.eax = c.esp;  // 00778316 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 00778318 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 0077831C mov [eax], esi
    CallAt(c, 0x0011E570, 0x00778323);  // 0077831E call 0x0011E570
    c.eax = R32(0x922078u);  // 00778323 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00778328 add esp, 0x08
    if (c.eax != 0) {  // 0077832D jz 0x00778334
        c.eax = c.eax + 0x4u;  // 0077832F add eax, 0x04
        goto loc_00778336;  // 00778332 jmp 0x00778336
    }
    c.eax = 0u;  // 00778334 xor eax, eax
loc_00778336:
    c.esi = R32(c.eax);  // 00778336 mov esi, [eax]
    Push(c, 0x18u);  // 00778338 push 0x18
    CallAt(c, R32(0x922928u), 0x00778340);  // 0077833A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00778340 add esp, 0x04
    if (c.eax != 0) {  // 00778345 jz 0x00778362
        W32(c.eax, 0x820590u);  // 00778347 mov dword ptr [eax], 0x820590
        W32(c.eax + 0x4u, 0x76BD10u);  // 0077834D mov dword ptr [eax+0x04], 0x76BD10
        W32(c.eax + 0x8u, c.esi);  // 00778354 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00778357 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebp);  // 0077835A mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.ebx);  // 0077835D mov [eax+0x14], ebx
        goto loc_00778364;  // 00778360 jmp 0x00778364
    }
    c.eax = 0u;  // 00778362 xor eax, eax
loc_00778364:
    Push(c, 0x0u);  // 00778364 push 0x00
    Push(c, c.eax);  // 00778366 push eax
    Push(c, c.esi);  // 00778367 push esi
    Push(c, 0x0u);  // 00778368 push 0x00
    Push(c, 0x0u);  // 0077836A push 0x00
    Push(c, 0x0u);  // 0077836C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00778374);  // 0077836E call [0x0092216C]
    c.esi = R32(c.esp + 0x58u);  // 00778374 mov esi, [esp+0x58]
    Push(c, 0x1u);  // 00778378 push 0x01
    Push(c, c.esi);  // 0077837A push esi
    CallAt(c, R32(0x92255Cu), 0x00778381);  // 0077837B call [0x0092255C]
    c.edx = R32(0x922EC0u);  // 00778381 mov edx, [0x00922EC0]
    c.esp = c.esp + 0x20u;  // 00778387 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0077838A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0077838E push ecx
    W32(c.esp + 0x44u, c.edx);  // 0077838F mov [esp+0x44], edx
    c.edx = c.esp + 0x44u;  // 00778393 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00778397 push edx
    c.eax = 0xCE270885u;  // 00778398 mov eax, 0xCE270885
    Push(c, c.eax);  // 0077839D push eax
    Push(c, c.ecx);  // 0077839E push ecx
    c.eax = c.esp;  // 0077839F mov eax, esp
    W32(c.esp + 0x20u, 0x0u);  // 007783A1 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0x60u, c.esp);  // 007783A9 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 007783AD mov [eax], esi
    CallAt(c, 0x0045CF40, 0x007783B4);  // 007783AF call 0x0045CF40
    c.eax = R32(0x922078u);  // 007783B4 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x6ECu);  // 007783B9 mov ecx, [eax+0x6EC]
    c.edx = R32(c.esp + 0x20u);  // 007783BF mov edx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 007783C3 add esp, 0x10
    if (c.edx == c.ecx) goto loc_00778406;  // 007783C8 jz 0x00778406
    c.edi = 0xCE270885u;  // 007783CA mov edi, 0xCE270885
loc_007783D0:
    c.eax = c.esp + 0x10u;  // 007783D0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007783D4 push eax
    c.ecx = c.esp + 0x44u;  // 007783D5 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 007783D9 push ecx
    Push(c, c.edi);  // 007783DA push edi
    Push(c, c.ecx);  // 007783DB push ecx
    c.eax = c.esp;  // 007783DC mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 007783DE mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 007783E2 mov [eax], esi
    CallAt(c, 0x0045CF40, 0x007783E9);  // 007783E4 call 0x0045CF40
    Push(c, 0x0u);  // 007783E9 push 0x00
    CallAt(c, 0x0011E540, 0x007783F0);  // 007783EB call 0x0011E540
    c.eax = R32(0x922078u);  // 007783F0 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x6ECu);  // 007783F5 mov ecx, [eax+0x6EC]
    c.edx = R32(c.esp + 0x24u);  // 007783FB mov edx, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 007783FF add esp, 0x14
    if (c.edx != c.ecx) goto loc_007783D0;  // 00778404 jnz 0x007783D0
loc_00778406:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x934u)));  // 00778406 mov cl, byte ptr [eax+0x934]
    if ((c.ecx & 0xFF) == 0) goto loc_00778449;  // 0077840E jz 0x00778449
    c.edi = R32(c.eax + 0x4u);  // 00778410 mov edi, [eax+0x04]
    Push(c, 0xCu);  // 00778413 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077841B);  // 00778415 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077841B add esp, 0x04
    if (c.eax != 0) {  // 00778420 jz 0x00778434
        W32(c.eax, 0x7F5BA0u);  // 00778422 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76BDB0u);  // 00778428 mov dword ptr [eax+0x04], 0x76BDB0
        W32(c.eax + 0x8u, c.edi);  // 0077842F mov [eax+0x08], edi
        goto loc_00778436;  // 00778432 jmp 0x00778436
    }
    c.eax = 0u;  // 00778434 xor eax, eax
loc_00778436:
    Push(c, 0x0u);  // 00778436 push 0x00
    Push(c, c.eax);  // 00778438 push eax
    Push(c, c.edi);  // 00778439 push edi
    Push(c, 0x0u);  // 0077843A push 0x00
    Push(c, 0x0u);  // 0077843C push 0x00
    Push(c, 0x0u);  // 0077843E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00778446);  // 00778440 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00778446 add esp, 0x18
loc_00778449:
    Push(c, 0x18u);  // 00778449 push 0x18
    CallAt(c, R32(0x922928u), 0x00778451);  // 0077844B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00778451 add esp, 0x04
    if (c.eax != 0) {  // 00778456 jz 0x00778477
        c.edx = R32(c.esp + 0x4Cu);  // 00778458 mov edx, [esp+0x4C]
        W32(c.eax, 0x820590u);  // 0077845C mov dword ptr [eax], 0x820590
        W32(c.eax + 0x4u, 0x771290u);  // 00778462 mov dword ptr [eax+0x04], 0x771290
        W32(c.eax + 0x8u, c.esi);  // 00778469 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0077846C mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ebx);  // 0077846F mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebp);  // 00778472 mov [eax+0x14], ebp
        goto loc_00778479;  // 00778475 jmp 0x00778479
    }
    c.eax = 0u;  // 00778477 xor eax, eax
loc_00778479:
    Push(c, 0x0u);  // 00778479 push 0x00
    Push(c, c.eax);  // 0077847B push eax
    Push(c, c.esi);  // 0077847C push esi
    Push(c, 0x0u);  // 0077847D push 0x00
    Push(c, 0x0u);  // 0077847F push 0x00
    Push(c, 0x0u);  // 00778481 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00778489);  // 00778483 call [0x0092216C]
    c.eax = R32(0x922078u);  // 00778489 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0077848E add esp, 0x18
    if (c.eax != 0) {  // 00778493 jz 0x0077849A
        c.eax = c.eax + 0x4u;  // 00778495 add eax, 0x04
        goto loc_0077849C;  // 00778498 jmp 0x0077849C
    }
    c.eax = 0u;  // 0077849A xor eax, eax
loc_0077849C:
    c.esi = R32(c.eax);  // 0077849C mov esi, [eax]
    Push(c, 0xCu);  // 0077849E push 0x0C
    CallAt(c, R32(0x922928u), 0x007784A6);  // 007784A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007784A6 add esp, 0x04
    if (c.eax != 0) {  // 007784AB jz 0x007784BF
        W32(c.eax, 0x7F5BA0u);  // 007784AD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x760E50u);  // 007784B3 mov dword ptr [eax+0x04], 0x760E50
        W32(c.eax + 0x8u, c.esi);  // 007784BA mov [eax+0x08], esi
        goto loc_007784C1;  // 007784BD jmp 0x007784C1
    }
    c.eax = 0u;  // 007784BF xor eax, eax
loc_007784C1:
    Push(c, 0x0u);  // 007784C1 push 0x00
    Push(c, c.eax);  // 007784C3 push eax
    Push(c, c.esi);  // 007784C4 push esi
    Push(c, 0x0u);  // 007784C5 push 0x00
    Push(c, 0x0u);  // 007784C7 push 0x00
    Push(c, 0x0u);  // 007784C9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007784D1);  // 007784CB call [0x0092216C]
    c.eax = R32(0x922078u);  // 007784D1 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 007784D6 add esp, 0x18
    if (c.eax != 0) {  // 007784DB jz 0x007784E2
        c.eax = c.eax + 0x4u;  // 007784DD add eax, 0x04
        goto loc_007784E4;  // 007784E0 jmp 0x007784E4
    }
    c.eax = 0u;  // 007784E2 xor eax, eax
loc_007784E4:
    c.esi = R32(c.eax);  // 007784E4 mov esi, [eax]
    Push(c, 0xCu);  // 007784E6 push 0x0C
    CallAt(c, R32(0x922928u), 0x007784EE);  // 007784E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007784EE add esp, 0x04
    if (c.eax != 0) {  // 007784F3 jz 0x00778507
        W32(c.eax, 0x7F5BA0u);  // 007784F5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x774A60u);  // 007784FB mov dword ptr [eax+0x04], 0x774A60
        W32(c.eax + 0x8u, c.esi);  // 00778502 mov [eax+0x08], esi
        goto loc_00778509;  // 00778505 jmp 0x00778509
    }
    c.eax = 0u;  // 00778507 xor eax, eax
loc_00778509:
    Push(c, 0x0u);  // 00778509 push 0x00
    Push(c, c.eax);  // 0077850B push eax
    Push(c, c.esi);  // 0077850C push esi
    Push(c, 0x0u);  // 0077850D push 0x00
    Push(c, 0x0u);  // 0077850F push 0x00
    Push(c, 0x0u);  // 00778511 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00778519);  // 00778513 call [0x0092216C]
    c.eax = R32(0x922078u);  // 00778519 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0077851E add esp, 0x18
    if (c.eax != 0) {  // 00778523 jz 0x0077852A
        c.eax = c.eax + 0x4u;  // 00778525 add eax, 0x04
        goto loc_0077852C;  // 00778528 jmp 0x0077852C
    }
    c.eax = 0u;  // 0077852A xor eax, eax
loc_0077852C:
    c.esi = R32(c.eax);  // 0077852C mov esi, [eax]
    Push(c, 0xCu);  // 0077852E push 0x0C
    CallAt(c, R32(0x922928u), 0x00778536);  // 00778530 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00778536 add esp, 0x04
    if (c.eax != 0) {  // 0077853B jz 0x0077854F
        W32(c.eax, 0x7F5BA0u);  // 0077853D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76AD00u);  // 00778543 mov dword ptr [eax+0x04], 0x76AD00
        W32(c.eax + 0x8u, c.esi);  // 0077854A mov [eax+0x08], esi
        goto loc_00778551;  // 0077854D jmp 0x00778551
    }
    c.eax = 0u;  // 0077854F xor eax, eax
loc_00778551:
    Push(c, 0x0u);  // 00778551 push 0x00
    Push(c, c.eax);  // 00778553 push eax
    Push(c, c.esi);  // 00778554 push esi
    Push(c, 0x0u);  // 00778555 push 0x00
    Push(c, 0x0u);  // 00778557 push 0x00
    Push(c, 0x0u);  // 00778559 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00778561);  // 0077855B call [0x0092216C]
    c.eax = R32(c.esp + 0x6Cu);  // 00778561 mov eax, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 00778565 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 0077856A mov dword ptr [esp+0x68], 0xFFFFFFFF
    if (ua != 0) {  // 00778572 jz 0x0077857D
        Push(c, c.eax);  // 00778574 push eax
        CallAt(c, 0x002F5E10, 0x0077857A);  // 00778575 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077857A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x60u);  // 0077857D mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 00778581 pop edi
    c.esi = Pop(c);  // 00778582 pop esi
    c.ebp = Pop(c);  // 00778583 pop ebp
    W32(c.fs_base, c.ecx);  // 00778584 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077858B pop ebx
    c.esp = c.esp + 0x5Cu;  // 0077858C add esp, 0x5C
    return Ret(c);  // 0077858F ret
}

// BroLvl_buchholz_LevelScript_buchholz_InternalMain_WaitTill_7897C0 (007897C0): the texts enemy_radar, artist, r_znear, cg_alttankcam, buch_tank, buch_foot, targetname, sherman1_path, sherman2_path, Bg_buch_snow; calls Bro__load_gmi__main, BroLvl_buchholz_InitLevelHashTables, BroLvl_buchholz_StartFromSkiptoCvar, HashMap_Index_BUCHHOLZ_14, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_buchholz_GetCvar_HashScriptString_checkpoint, BroLvl_buchholz_HandleSkipto, Scr_AddThreadImport, Scr_StartThread_ent_ent_ent_TUNISIA, BroLvl_buchholz_Event1Mg42Guy, BroLvl_buchholz_SetupEvent2Barn3, BroScr_PlayLevelMusic; the script interface's 0x9222E4, 0x9222DC, 0x922928, 0x92216C, 0x922A08, 0x922A10, 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x922360, 0x92231C, 0x922318, 0x9221D0; an SEH frame
void BroLvl_buchholz_LevelScript_buchholz_InternalMain_WaitTill_7897C0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 007897C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007897C6 push 0xFFFFFFFF
    Push(c, 0x3695F5u);  // 007897C8 push 0x3695F5
    Push(c, c.eax);  // 007897CD push eax
    c.eax = R32(0x922078u);  // 007897CE mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 007897D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 007897DA sub esp, 0x18
    Push(c, c.ebp);  // 007897DD push ebp
    W8(c.eax + 0x934u, uint8_t(0x0u));  // 007897DE mov byte ptr [eax+0x934], 0x00
    c.ecx = R32(0x922078u);  // 007897E5 mov ecx, [0x00922078]
    Push(c, c.esi);  // 007897EB push esi
    c.ebp = 0x5u;  // 007897EC mov ebp, 0x05
    W32(c.ecx + 0xF8u, c.ebp);  // 007897F1 mov [ecx+0xF8], ebp
    c.edx = R32(0x922078u);  // 007897F7 mov edx, [0x00922078]
    Push(c, 0x82E058u);  // 007897FD push 0x82E058
    Push(c, 0x83B5B0u);  // 00789802 push 0x83B5B0
    W32(c.edx + 0x158u, c.ebp);  // 00789807 mov [edx+0x158], ebp
    CallAt(c, R32(0x9222E4u), 0x00789813);  // 0078980D call [0x009222E4]
    Push(c, 0x7F4CC4u);  // 00789813 push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x0078981E);  // 00789818 call [0x009222DC]
    c.esp = c.esp + 0xCu;  // 0078981E add esp, 0x0C
    if (int32_t(c.eax) <= 0) goto loc_007898CA;  // 00789823 jle 0x007898CA
    c.eax = R32(0x922078u);  // 00789829 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00789830 jz 0x00789837
        c.eax = c.eax + 0x4u;  // 00789832 add eax, 0x04
        goto loc_00789839;  // 00789835 jmp 0x00789839
    }
    c.eax = 0u;  // 00789837 xor eax, eax
loc_00789839:
    c.esi = R32(c.eax);  // 00789839 mov esi, [eax]
    Push(c, 0xCu);  // 0078983B push 0x0C
    CallAt(c, R32(0x922928u), 0x00789843);  // 0078983D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00789843 add esp, 0x04
    if (c.eax != 0) {  // 00789848 jz 0x0078985C
        W32(c.eax, 0x7F5BA0u);  // 0078984A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77C090u);  // 00789850 mov dword ptr [eax+0x04], 0x77C090
        W32(c.eax + 0x8u, c.esi);  // 00789857 mov [eax+0x08], esi
        goto loc_0078985E;  // 0078985A jmp 0x0078985E
    }
    c.eax = 0u;  // 0078985C xor eax, eax
loc_0078985E:
    Push(c, 0x0u);  // 0078985E push 0x00
    Push(c, c.eax);  // 00789860 push eax
    Push(c, c.esi);  // 00789861 push esi
    Push(c, 0x0u);  // 00789862 push 0x00
    Push(c, 0x0u);  // 00789864 push 0x00
    Push(c, 0x0u);  // 00789866 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078986E);  // 00789868 call [0x0092216C]
    c.eax = R32(0x922078u);  // 0078986E mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00789873 add esp, 0x18
    if (c.eax != 0) {  // 00789878 jz 0x0078987F
        c.eax = c.eax + 0x4u;  // 0078987A add eax, 0x04
        goto loc_00789881;  // 0078987D jmp 0x00789881
    }
    c.eax = 0u;  // 0078987F xor eax, eax
loc_00789881:
    c.esi = R32(c.eax);  // 00789881 mov esi, [eax]
    Push(c, 0xCu);  // 00789883 push 0x0C
    CallAt(c, R32(0x922928u), 0x0078988B);  // 00789885 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078988B add esp, 0x04
    if (c.eax != 0) {  // 00789890 jz 0x007898A4
        W32(c.eax, 0x7F5BA0u);  // 00789892 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x766080u);  // 00789898 mov dword ptr [eax+0x04], 0x766080
        W32(c.eax + 0x8u, c.esi);  // 0078989F mov [eax+0x08], esi
        goto loc_007898A6;  // 007898A2 jmp 0x007898A6
    }
    c.eax = 0u;  // 007898A4 xor eax, eax
loc_007898A6:
    Push(c, 0x0u);  // 007898A6 push 0x00
    Push(c, c.eax);  // 007898A8 push eax
    Push(c, c.esi);  // 007898A9 push esi
    Push(c, 0x0u);  // 007898AA push 0x00
    Push(c, 0x0u);  // 007898AC push 0x00
    Push(c, 0x0u);  // 007898AE push 0x00
    CallAt(c, R32(0x92216Cu), 0x007898B6);  // 007898B0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007898B6 add esp, 0x18
    c.ecx = R32(c.esp + 0x20u);  // 007898B9 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 007898BD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007898C4 pop esi
    c.ebp = Pop(c);  // 007898C5 pop ebp
    c.esp = c.esp + 0x24u;  // 007898C6 add esp, 0x24
    return Ret(c);  // 007898C9 ret
loc_007898CA:
    CallAt(c, 0x00148D10, 0x007898CF);  // 007898CA call 0x00148D10
    Push(c, 0x453B8000u);  // 007898CF push 0x453B8000
    Push(c, 0x42C80000u);  // 007898D4 push 0x42C80000
    CallAt(c, R32(0x922A08u), 0x007898DF);  // 007898D9 call [0x00922A08]
    Push(c, 0x3F0F9DB2u);  // 007898DF push 0x3F0F9DB2
    Push(c, 0x3F0D9168u);  // 007898E4 push 0x3F0D9168
    Push(c, 0x3F0872B0u);  // 007898E9 push 0x3F0872B0
    CallAt(c, R32(0x922A10u), 0x007898F4);  // 007898EE call [0x00922A10]
    Push(c, 0x839098u);  // 007898F4 push 0x839098
    Push(c, 0x83C35Cu);  // 007898F9 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x00789904);  // 007898FE call [0x009222E4]
    Push(c, 0x3E99999Au);  // 00789904 push 0x3E99999A
    CallAt(c, R32(0x922A14u), 0x0078990F);  // 00789909 call [0x00922A14]
    Push(c, 0x3F8CCCCDu);  // 0078990F push 0x3F8CCCCD
    CallAt(c, R32(0x922A18u), 0x0078991A);  // 00789914 call [0x00922A18]
    Push(c, 0x3F8CCCCDu);  // 0078991A push 0x3F8CCCCD
    CallAt(c, R32(0x922A1Cu), 0x00789925);  // 0078991F call [0x00922A1C]
    Push(c, 0x6u);  // 00789925 push 0x06
    CallAt(c, R32(0x922A20u), 0x0078992D);  // 00789927 call [0x00922A20]
    Push(c, 0x82E058u);  // 0078992D push 0x82E058
    Push(c, 0x7FF7C0u);  // 00789932 push 0x7FF7C0
    CallAt(c, R32(0x9222E4u), 0x0078993D);  // 00789937 call [0x009222E4]
    c.esp = c.esp + 0x34u;  // 0078993D add esp, 0x34
    CallAt(c, 0x0077B680, 0x00789945);  // 00789940 call 0x0077B680
    c.eax = R32(0x922078u);  // 00789945 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0078994C jz 0x00789953
        c.eax = c.eax + 0x4u;  // 0078994E add eax, 0x04
        goto loc_00789955;  // 00789951 jmp 0x00789955
    }
    c.eax = 0u;  // 00789953 xor eax, eax
loc_00789955:
    c.esi = R32(c.eax);  // 00789955 mov esi, [eax]
    Push(c, 0xCu);  // 00789957 push 0x0C
    CallAt(c, R32(0x922928u), 0x0078995F);  // 00789959 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078995F add esp, 0x04
    if (c.eax != 0) {  // 00789964 jz 0x00789978
        W32(c.eax, 0x7F5BA0u);  // 00789966 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77C090u);  // 0078996C mov dword ptr [eax+0x04], 0x77C090
        W32(c.eax + 0x8u, c.esi);  // 00789973 mov [eax+0x08], esi
        goto loc_0078997A;  // 00789976 jmp 0x0078997A
    }
    c.eax = 0u;  // 00789978 xor eax, eax
loc_0078997A:
    Push(c, 0x0u);  // 0078997A push 0x00
    Push(c, c.eax);  // 0078997C push eax
    Push(c, c.esi);  // 0078997D push esi
    Push(c, 0x0u);  // 0078997E push 0x00
    Push(c, 0x0u);  // 00789980 push 0x00
    Push(c, 0x0u);  // 00789982 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078998A);  // 00789984 call [0x0092216C]
    c.eax = R32(0x922078u);  // 0078998A mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0078998F add esp, 0x18
    W32(c.eax + 0xF8u, c.ebp);  // 00789992 mov [eax+0xF8], ebp
    CallAt(c, 0x007601B0, 0x0078999D);  // 00789998 call 0x007601B0
    c.eax = R32(0x922078u);  // 0078999D mov eax, [0x00922078]
    if (c.eax != 0) {  // 007899A4 jz 0x007899AB
        c.eax = c.eax + 0x4u;  // 007899A6 add eax, 0x04
        goto loc_007899AD;  // 007899A9 jmp 0x007899AD
    }
    c.eax = 0u;  // 007899AB xor eax, eax
loc_007899AD:
    c.esi = R32(c.eax);  // 007899AD mov esi, [eax]
    Push(c, 0xCu);  // 007899AF push 0x0C
    CallAt(c, R32(0x922928u), 0x007899B7);  // 007899B1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007899B7 add esp, 0x04
    if (c.eax != 0) {  // 007899BC jz 0x007899D0
        W32(c.eax, 0x7F5BA0u);  // 007899BE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x766170u);  // 007899C4 mov dword ptr [eax+0x04], 0x766170
        W32(c.eax + 0x8u, c.esi);  // 007899CB mov [eax+0x08], esi
        goto loc_007899D2;  // 007899CE jmp 0x007899D2
    }
    c.eax = 0u;  // 007899D0 xor eax, eax
loc_007899D2:
    Push(c, 0x0u);  // 007899D2 push 0x00
    Push(c, c.eax);  // 007899D4 push eax
    Push(c, c.esi);  // 007899D5 push esi
    Push(c, 0x0u);  // 007899D6 push 0x00
    Push(c, 0x0u);  // 007899D8 push 0x00
    Push(c, 0x0u);  // 007899DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x007899E2);  // 007899DC call [0x0092216C]
    c.ecx = R32(0x922078u);  // 007899E2 mov ecx, [0x00922078]
    W8(c.ecx + 0x5Cu, uint8_t(0x1u));  // 007899E8 mov byte ptr [ecx+0x5C], 0x01
    c.edx = R32(0x922078u);  // 007899EC mov edx, [0x00922078]
    W32(c.edx + 0x18Cu, 0x767270u);  // 007899F2 mov dword ptr [edx+0x18C], 0x767270
    c.ecx = R32(0x922078u);  // 007899FC mov ecx, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00789A02 add esp, 0x18
    c.eax = c.esp + 0x10u;  // 00789A05 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00789A09 push eax
    c.ecx = c.ecx + 0x8D8u;  // 00789A0A add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x0u);  // 00789A10 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0078D440, 0x00789A1D);  // 00789A18 call 0x0078D440
    c.ecx = c.esp + 0x10u;  // 00789A1D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00789A21 push ecx
    W32(c.eax, 0x7CB1C0B6u);  // 00789A22 mov dword ptr [eax], 0x7CB1C0B6
    c.ecx = R32(0x922078u);  // 00789A28 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8D8u;  // 00789A2E add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x1u);  // 00789A34 mov dword ptr [esp+0x14], 0x01
    CallAt(c, 0x0078D440, 0x00789A41);  // 00789A3C call 0x0078D440
    W32(c.eax, 0x972E045Bu);  // 00789A41 mov dword ptr [eax], 0x972E045B
    c.ecx = R32(0x922078u);  // 00789A47 mov ecx, [0x00922078]
    c.edx = c.esp + 0x10u;  // 00789A4D lea edx, [esp+0x10]
    Push(c, c.edx);  // 00789A51 push edx
    c.ecx = c.ecx + 0x8D8u;  // 00789A52 add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x2u);  // 00789A58 mov dword ptr [esp+0x14], 0x02
    CallAt(c, 0x0078D440, 0x00789A65);  // 00789A60 call 0x0078D440
    W32(c.eax, 0x1720CD98u);  // 00789A65 mov dword ptr [eax], 0x1720CD98
    c.ecx = R32(0x922078u);  // 00789A6B mov ecx, [0x00922078]
    c.eax = c.esp + 0x10u;  // 00789A71 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00789A75 push eax
    c.ecx = c.ecx + 0x8D8u;  // 00789A76 add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x3u);  // 00789A7C mov dword ptr [esp+0x14], 0x03
    CallAt(c, 0x0078D440, 0x00789A89);  // 00789A84 call 0x0078D440
    c.ecx = c.esp + 0x10u;  // 00789A89 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00789A8D push ecx
    W32(c.eax, 0x1720CD9Bu);  // 00789A8E mov dword ptr [eax], 0x1720CD9B
    c.ecx = R32(0x922078u);  // 00789A94 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8D8u;  // 00789A9A add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x4u);  // 00789AA0 mov dword ptr [esp+0x14], 0x04
    CallAt(c, 0x0078D440, 0x00789AAD);  // 00789AA8 call 0x0078D440
    W32(c.eax, 0xADCC91C3u);  // 00789AAD mov dword ptr [eax], 0xADCC91C3
    c.ecx = R32(0x922078u);  // 00789AB3 mov ecx, [0x00922078]
    c.edx = c.esp + 0x10u;  // 00789AB9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00789ABD push edx
    c.ecx = c.ecx + 0x8D8u;  // 00789ABE add ecx, 0x8D8
    W32(c.esp + 0x14u, c.ebp);  // 00789AC4 mov [esp+0x14], ebp
    CallAt(c, 0x0078D440, 0x00789ACD);  // 00789AC8 call 0x0078D440
    W32(c.eax, 0xBACF9A34u);  // 00789ACD mov dword ptr [eax], 0xBACF9A34
    c.ecx = R32(0x922078u);  // 00789AD3 mov ecx, [0x00922078]
    c.eax = c.esp + 0x10u;  // 00789AD9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00789ADD push eax
    c.ecx = c.ecx + 0x8D8u;  // 00789ADE add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x6u);  // 00789AE4 mov dword ptr [esp+0x14], 0x06
    CallAt(c, 0x0078D440, 0x00789AF1);  // 00789AEC call 0x0078D440
    c.ecx = c.esp + 0x10u;  // 00789AF1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00789AF5 push ecx
    W32(c.eax, 0x1946148Eu);  // 00789AF6 mov dword ptr [eax], 0x1946148E
    c.ecx = R32(0x922078u);  // 00789AFC mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8D8u;  // 00789B02 add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x7u);  // 00789B08 mov dword ptr [esp+0x14], 0x07
    CallAt(c, 0x0078D440, 0x00789B15);  // 00789B10 call 0x0078D440
    W32(c.eax, 0xE6C45D5Eu);  // 00789B15 mov dword ptr [eax], 0xE6C45D5E
    c.ecx = R32(0x922078u);  // 00789B1B mov ecx, [0x00922078]
    c.edx = c.esp + 0x10u;  // 00789B21 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00789B25 push edx
    c.ecx = c.ecx + 0x8D8u;  // 00789B26 add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x8u);  // 00789B2C mov dword ptr [esp+0x14], 0x08
    CallAt(c, 0x0078D440, 0x00789B39);  // 00789B34 call 0x0078D440
    W32(c.eax, 0xC3600AFEu);  // 00789B39 mov dword ptr [eax], 0xC3600AFE
    c.ecx = R32(0x922078u);  // 00789B3F mov ecx, [0x00922078]
    c.eax = c.esp + 0x10u;  // 00789B45 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00789B49 push eax
    c.ecx = c.ecx + 0x8D8u;  // 00789B4A add ecx, 0x8D8
    W32(c.esp + 0x14u, 0x9u);  // 00789B50 mov dword ptr [esp+0x14], 0x09
    CallAt(c, 0x0078D440, 0x00789B5D);  // 00789B58 call 0x0078D440
    c.ecx = c.esp + 0x10u;  // 00789B5D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00789B61 push ecx
    W32(c.eax, 0x632B743Bu);  // 00789B62 mov dword ptr [eax], 0x632B743B
    c.ecx = R32(0x922078u);  // 00789B68 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8D8u;  // 00789B6E add ecx, 0x8D8
    W32(c.esp + 0x14u, 0xAu);  // 00789B74 mov dword ptr [esp+0x14], 0x0A
    CallAt(c, 0x0078D440, 0x00789B81);  // 00789B7C call 0x0078D440
    W32(c.eax, 0x27D08309u);  // 00789B81 mov dword ptr [eax], 0x27D08309
    c.eax = R32(0x922078u);  // 00789B87 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00789B8E jz 0x00789B95
        c.eax = c.eax + 0x4u;  // 00789B90 add eax, 0x04
        goto loc_00789B97;  // 00789B93 jmp 0x00789B97
    }
    c.eax = 0u;  // 00789B95 xor eax, eax
loc_00789B97:
    c.esi = R32(c.eax);  // 00789B97 mov esi, [eax]
    Push(c, 0xCu);  // 00789B99 push 0x0C
    CallAt(c, R32(0x922928u), 0x00789BA1);  // 00789B9B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00789BA1 add esp, 0x04
    if (c.eax != 0) {  // 00789BA6 jz 0x00789BBA
        W32(c.eax, 0x7F5BA0u);  // 00789BA8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x765F90u);  // 00789BAE mov dword ptr [eax+0x04], 0x765F90
        W32(c.eax + 0x8u, c.esi);  // 00789BB5 mov [eax+0x08], esi
        goto loc_00789BBC;  // 00789BB8 jmp 0x00789BBC
    }
    c.eax = 0u;  // 00789BBA xor eax, eax
loc_00789BBC:
    Push(c, 0x0u);  // 00789BBC push 0x00
    Push(c, c.eax);  // 00789BBE push eax
    Push(c, c.esi);  // 00789BBF push esi
    Push(c, 0x0u);  // 00789BC0 push 0x00
    Push(c, 0x0u);  // 00789BC2 push 0x00
    Push(c, 0x0u);  // 00789BC4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00789BCC);  // 00789BC6 call [0x0092216C]
    Push(c, 0x0u);  // 00789BCC push 0x00
    CallAt(c, R32(0x922360u), 0x00789BD4);  // 00789BCE call [0x00922360]
    c.esp = c.esp + 0x1Cu;  // 00789BD4 add esp, 0x1C
    Push(c, 0x821CDCu);  // 00789BD7 push 0x821CDC
    c.ecx = c.esp + 0x10u;  // 00789BDC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00789BE5);  // 00789BE0 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00789BE5 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00789BE9 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 00789BEA mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x92231Cu), 0x00789BF8);  // 00789BF2 call [0x0092231C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00789BF8 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00789BFB add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00789BFE lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.esi);  // 00789C02 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00789C0B);  // 00789C06 call 0x0011D640
    c.eax = R32(0x922078u);  // 00789C0B mov eax, [0x00922078]
    if (c.eax != 0) {  // 00789C12 jz 0x00789C19
        c.ecx = c.eax + 0x4u;  // 00789C14 lea ecx, [eax+0x04]
        goto loc_00789C1B;  // 00789C17 jmp 0x00789C1B
    }
    c.ecx = 0u;  // 00789C19 xor ecx, ecx
loc_00789C1B:
    c.eax = 0x64C42077u;  // 00789C1B mov eax, 0x64C42077
    Push(c, c.eax);  // 00789C20 push eax
    Push(c, c.ecx);  // 00789C21 push ecx
    c.ecx = R32(c.ecx);  // 00789C22 mov ecx, [ecx]
    c.eax = c.esp;  // 00789C24 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00789C26 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00789C2A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00789C31);  // 00789C2C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00789C31 add esp, 0x08
    Push(c, 0x821CE8u);  // 00789C34 push 0x821CE8
    c.ecx = c.esp + 0x10u;  // 00789C39 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00789C42);  // 00789C3D call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00789C42 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00789C46 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00789C47 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x922318u), 0x00789C55);  // 00789C4F call [0x00922318]
    c.esp = c.esp + 0x4u;  // 00789C55 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00789C58 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.esi);  // 00789C5C mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00789C65);  // 00789C60 call 0x0011D640
    c.eax = R32(0x922078u);  // 00789C65 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00789C6C jz 0x00789C73
        c.ecx = c.eax + 0x4u;  // 00789C6E lea ecx, [eax+0x04]
        goto loc_00789C75;  // 00789C71 jmp 0x00789C75
    }
    c.ecx = 0u;  // 00789C73 xor ecx, ecx
loc_00789C75:
    c.eax = 0x1ECF9D8Bu;  // 00789C75 mov eax, 0x1ECF9D8B
    Push(c, c.eax);  // 00789C7A push eax
    Push(c, c.ecx);  // 00789C7B push ecx
    c.ecx = R32(c.ecx);  // 00789C7C mov ecx, [ecx]
    c.eax = c.esp;  // 00789C7E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00789C80 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00789C84 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00789C8B);  // 00789C86 call 0x0011E570
    c.edx = c.esp + 0x13u;  // 00789C8B lea edx, [esp+0x13]
    Push(c, c.edx);  // 00789C8F push edx
    CallAt(c, 0x00789290, 0x00789C95);  // 00789C90 call 0x00789290
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00789C95 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00789C97 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 00789C9C jnz 0x00789CAB
        c.eax = c.esp + 0xBu;  // 00789C9E lea eax, [esp+0x0B]
        Push(c, c.eax);  // 00789CA2 push eax
        CallAt(c, 0x007893E0, 0x00789CA8);  // 00789CA3 call 0x007893E0
        c.esp = c.esp + 0x4u;  // 00789CA8 add esp, 0x04
    }
    c.ecx = R32(0x922078u);  // 00789CAB mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x86Cu);  // 00789CB1 mov eax, [ecx+0x86C]
    if (c.eax != 0) goto loc_00789E89;  // 00789CB9 jnz 0x00789E89
    c.eax = R32(c.ecx + 0x960u);  // 00789CBF mov eax, [ecx+0x960]
    if (c.eax != 0) goto loc_00789E89;  // 00789CC7 jnz 0x00789E89
    Push(c, c.ecx);  // 00789CCD push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 00789CCE mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 00789CD1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00789CD3 mov [esp+0x20], esp
    Push(c, 0x760120u);  // 00789CD7 push 0x760120
    Push(c, 0x0u);  // 00789CDC push 0x00
    Push(c, 0x0u);  // 00789CDE push 0x00
    Push(c, 0x0u);  // 00789CE0 push 0x00
    Push(c, 0x0u);  // 00789CE2 push 0x00
    W32(c.eax, c.ecx);  // 00789CE4 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00789CEB);  // 00789CE6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00789CEB add esp, 0x18
    Push(c, 0x82DDA8u);  // 00789CEE push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00789CF3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00789CFC);  // 00789CF7 call 0x0011EB50
    Push(c, 0x8221BCu);  // 00789CFC push 0x8221BC
    c.ecx = c.esp + 0x10u;  // 00789D01 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0x2u);  // 00789D05 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x00789D12);  // 00789D0D call 0x0011EB50
    Push(c, 0x0u);  // 00789D12 push 0x00
    Push(c, 0x0u);  // 00789D14 push 0x00
    c.edx = c.esp + 0x18u;  // 00789D16 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00789D1A push edx
    c.eax = c.esp + 0x18u;  // 00789D1B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00789D1F push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00789D20 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221D0u), 0x00789D2B);  // 00789D25 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00789D2B add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00789D2E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 00789D32 mov [esp+0x1C], eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00789D36 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x00789D40);  // 00789D3B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00789D40 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00789D44 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00789D4D);  // 00789D48 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00789D4D push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00789D52 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00789D5B);  // 00789D56 call 0x0011EB50
    Push(c, 0x8221ACu);  // 00789D5B push 0x8221AC
    c.ecx = c.esp + 0x18u;  // 00789D60 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x4u);  // 00789D64 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x00789D71);  // 00789D6C call 0x0011EB50
    Push(c, 0x0u);  // 00789D71 push 0x00
    Push(c, 0x0u);  // 00789D73 push 0x00
    c.ecx = c.esp + 0x20u;  // 00789D75 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00789D79 push ecx
    c.edx = c.esp + 0x20u;  // 00789D7A lea edx, [esp+0x20]
    Push(c, c.edx);  // 00789D7E push edx
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 00789D7F mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221D0u), 0x00789D8A);  // 00789D84 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00789D8A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00789D8D lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00789D91 mov [esp+0x10], eax
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 00789D95 mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D640, 0x00789D9F);  // 00789D9A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00789D9F lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00789DA3 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00789DAC);  // 00789DA7 call 0x0011D640
    c.eax = R32(0x922078u);  // 00789DAC mov eax, [0x00922078]
    if (c.eax != 0) {  // 00789DB3 jz 0x00789DBA
        c.ecx = c.eax + 0x4u;  // 00789DB5 lea ecx, [eax+0x04]
        goto loc_00789DBC;  // 00789DB8 jmp 0x00789DBC
    }
    c.ecx = 0u;  // 00789DBA xor ecx, ecx
loc_00789DBC:
    c.eax = c.esp + 0x10u;  // 00789DBC lea eax, [esp+0x10]
    Push(c, c.eax);  // 00789DC0 push eax
    c.edx = c.esp + 0x20u;  // 00789DC1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00789DC5 push edx
    Push(c, c.ecx);  // 00789DC6 push ecx
    c.ecx = R32(c.ecx);  // 00789DC7 mov ecx, [ecx]
    c.eax = c.esp;  // 00789DC9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00789DCB mov [esp+0x18], esp
    Push(c, 0x787AC0u);  // 00789DCF push 0x787AC0
    Push(c, 0x0u);  // 00789DD4 push 0x00
    Push(c, 0x0u);  // 00789DD6 push 0x00
    Push(c, 0x0u);  // 00789DD8 push 0x00
    Push(c, 0x0u);  // 00789DDA push 0x00
    W32(c.eax, c.ecx);  // 00789DDC mov [eax], ecx
    CallAt(c, 0x004E9590, 0x00789DE3);  // 00789DDE call 0x004E9590
    c.eax = R32(0x922078u);  // 00789DE3 mov eax, [0x00922078]
    c.esp = c.esp + 0x20u;  // 00789DE8 add esp, 0x20
    if (c.eax != 0) {  // 00789DED jz 0x00789DF4
        c.ecx = c.eax + 0x4u;  // 00789DEF lea ecx, [eax+0x04]
        goto loc_00789DF6;  // 00789DF2 jmp 0x00789DF6
    }
    c.ecx = 0u;  // 00789DF4 xor ecx, ecx
loc_00789DF6:
    c.edx = R32(c.ecx);  // 00789DF6 mov edx, [ecx]
    c.eax = 0x4E286D9u;  // 00789DF8 mov eax, 0x4E286D9
    Push(c, c.eax);  // 00789DFD push eax
    Push(c, c.ecx);  // 00789DFE push ecx
    c.eax = c.esp;  // 00789DFF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00789E01 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00789E05 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00789E0C);  // 00789E07 call 0x0011E570
    c.eax = R32(0x922078u);  // 00789E0C mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00789E11 add esp, 0x08
    if (c.eax != 0) {  // 00789E16 jz 0x00789E1D
        c.ecx = c.eax + 0x4u;  // 00789E18 lea ecx, [eax+0x04]
        goto loc_00789E1F;  // 00789E1B jmp 0x00789E1F
    }
    c.ecx = 0u;  // 00789E1D xor ecx, ecx
loc_00789E1F:
    Push(c, c.ecx);  // 00789E1F push ecx
    c.ecx = R32(c.ecx);  // 00789E20 mov ecx, [ecx]
    c.eax = c.esp;  // 00789E22 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00789E24 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00789E28 mov [eax], ecx
    CallAt(c, 0x0077F780, 0x00789E2F);  // 00789E2A call 0x0077F780
    c.eax = R32(0x922078u);  // 00789E2F mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00789E34 add esp, 0x04
    if (c.eax != 0) {  // 00789E39 jz 0x00789E63
        c.edx = R32(c.eax + 0x4u);  // 00789E3B mov edx, [eax+0x04]
        Push(c, c.ecx);  // 00789E3E push ecx
        c.eax = c.eax + 0x4u;  // 00789E3F add eax, 0x04
        c.ecx = c.esp;  // 00789E42 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00789E44 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 00789E48 mov [ecx], edx
        CallAt(c, 0x00783BE0, 0x00789E4F);  // 00789E4A call 0x00783BE0
        c.esp = c.esp + 0x4u;  // 00789E4F add esp, 0x04
        c.ecx = R32(c.esp + 0x20u);  // 00789E52 mov ecx, [esp+0x20]
        W32(c.fs_base, c.ecx);  // 00789E56 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00789E5D pop esi
        c.ebp = Pop(c);  // 00789E5E pop ebp
        c.esp = c.esp + 0x24u;  // 00789E5F add esp, 0x24
        return Ret(c);  // 00789E62 ret
    }
    Push(c, c.ecx);  // 00789E63 push ecx
    c.eax = 0u;  // 00789E64 xor eax, eax
    c.edx = R32(c.eax);  // 00789E66 mov edx, [eax]
    c.ecx = c.esp;  // 00789E68 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00789E6A mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00789E6E mov [ecx], edx
    CallAt(c, 0x00783BE0, 0x00789E75);  // 00789E70 call 0x00783BE0
    c.esp = c.esp + 0x4u;  // 00789E75 add esp, 0x04
    c.ecx = R32(c.esp + 0x20u);  // 00789E78 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 00789E7C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00789E83 pop esi
    c.ebp = Pop(c);  // 00789E84 pop ebp
    c.esp = c.esp + 0x24u;  // 00789E85 add esp, 0x24
    return Ret(c);  // 00789E88 ret
loc_00789E89:
    Push(c, c.ecx);  // 00789E89 push ecx
    c.ecx = c.esp;  // 00789E8A mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00789E8C mov [esp+0x20], esp
    Push(c, 0x8205D4u);  // 00789E90 push 0x8205D4
    CallAt(c, 0x0011EB50, 0x00789E9A);  // 00789E95 call 0x0011EB50
    CallAt(c, 0x00182670, 0x00789E9F);  // 00789E9A call 0x00182670
    c.ecx = R32(c.esp + 0x24u);  // 00789E9F mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00789EA3 add esp, 0x04
    c.esi = Pop(c);  // 00789EA6 pop esi
    W32(c.fs_base, c.ecx);  // 00789EA7 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00789EAE pop ebp
    c.esp = c.esp + 0x24u;  // 00789EAF add esp, 0x24
    return Ret(c);  // 00789EB2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007723D0) { decomp::BroLvl_buchholz_WaitNotifyLoop_7723D0(ctx); }
DECOMP_FUNC(007772D0) { decomp::BroLvl_buchholz_WaitLoop_7772D0(ctx); }
DECOMP_FUNC(00777AB0) { decomp::BroLvl_buchholz_WaitTillLoop_777AB0(ctx); }
DECOMP_FUNC(007897C0) { decomp::BroLvl_buchholz_LevelScript_buchholz_InternalMain_WaitTill_7897C0(ctx); }
