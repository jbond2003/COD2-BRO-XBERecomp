// script / MONS1 mission section, agent 2 round 38: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_Event2Flybys_1 (006D2F60): calls ScrCall_ScrEnt_GetTargetname, Scr_Wait ("stuka1"), the script interface's GScr_PlaySound ("Mons1_event2_StukaBy_1"), ScrCall_ScrEnt_GetTargetname, Scr_Wait ("p47_4"), the script interface's GScr_PlaySound ("Mons1_event2_P47By_1"), ScrCall_ScrEnt_GetTargetname, Scr_Wait ("p47_5"), the script interface's GScr_PlaySound ("Mons1_event2_P47By_2"); in an SEH frame, its script strings released
void BroLvl_mons1_Event2Flybys_1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D2F60 push 0xFFFFFFFF
    Push(c, 0x35F7DEu);  // 006D2F62 push 0x35F7DE
    c.eax = R32(c.fs_base);  // 006D2F67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D2F6D push eax
    W32(c.fs_base, c.esp);  // 006D2F6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D2F75 sub esp, 0x08
    Push(c, c.ebx);  // 006D2F78 push ebx
    Push(c, c.esi);  // 006D2F79 push esi
    c.eax = c.esp + 0x8u;  // 006D2F7A lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D2F7E push eax
    c.ecx = c.esp + 0x24u;  // 006D2F7F lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x006D2F88);  // 006D2F83 call 0x00119EF0
    Push(c, 0x819A90u);  // 006D2F88 push 0x819A90
    Push(c, c.eax);  // 006D2F8D push eax
    W32(c.esp + 0x20u, 0x0u);  // 006D2F8E mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x006D2F9B);  // 006D2F96 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006D2F9B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006D2F9E add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006D2FA1 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D2FA5 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 006D2FA7 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D2FB0);  // 006D2FAB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006D2FB2 jz 0x006D2FF6
        Push(c, 0x40D00000u);  // 006D2FB4 push 0x40D00000
        CallAt(c, 0x0011E4F0, 0x006D2FBE);  // 006D2FB9 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006D2FBE add esp, 0x04
        Push(c, 0x819A78u);  // 006D2FC1 push 0x819A78
        c.ecx = c.esp + 0xCu;  // 006D2FC6 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x006D2FCF);  // 006D2FCA call 0x0011EB50
        c.edx = R32(c.esp + 0x20u);  // 006D2FCF mov edx, [esp+0x20]
        Push(c, 0x0u);  // 006D2FD3 push 0x00
        Push(c, 0x0u);  // 006D2FD5 push 0x00
        Push(c, 0x0u);  // 006D2FD7 push 0x00
        c.ecx = c.esp + 0x14u;  // 006D2FD9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006D2FDD push ecx
        Push(c, c.edx);  // 006D2FDE push edx
        W32(c.esp + 0x2Cu, 0x1u);  // 006D2FDF mov dword ptr [esp+0x2C], 0x01
        CallAt(c, R32(0x9221DCu), 0x006D2FED);  // 006D2FE7 call [0x009221DC]
        c.ecx = c.esp + 0x1Cu;  // 006D2FED lea ecx, [esp+0x1C]
        goto loc_006D30E0;  // 006D2FF1 jmp 0x006D30E0
    }
    c.eax = c.esp + 0x8u;  // 006D2FF6 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D2FFA push eax
    c.ecx = c.esp + 0x24u;  // 006D2FFB lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x006D3004);  // 006D2FFF call 0x00119EF0
    Push(c, 0x819A70u);  // 006D3004 push 0x819A70
    Push(c, c.eax);  // 006D3009 push eax
    W32(c.esp + 0x20u, 0x2u);  // 006D300A mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D7C0, 0x006D3017);  // 006D3012 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006D3017 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006D301A lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D301E mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 006D3020 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D3029);  // 006D3024 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006D302B jz 0x006D306C
        Push(c, 0x3FC00000u);  // 006D302D push 0x3FC00000
        CallAt(c, 0x0011E4F0, 0x006D3037);  // 006D3032 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006D3037 add esp, 0x04
        Push(c, 0x819A58u);  // 006D303A push 0x819A58
        c.ecx = c.esp + 0xCu;  // 006D303F lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x006D3048);  // 006D3043 call 0x0011EB50
        c.edx = R32(c.esp + 0x20u);  // 006D3048 mov edx, [esp+0x20]
        Push(c, 0x0u);  // 006D304C push 0x00
        Push(c, 0x0u);  // 006D304E push 0x00
        Push(c, 0x0u);  // 006D3050 push 0x00
        c.ecx = c.esp + 0x14u;  // 006D3052 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006D3056 push ecx
        Push(c, c.edx);  // 006D3057 push edx
        W32(c.esp + 0x2Cu, 0x3u);  // 006D3058 mov dword ptr [esp+0x2C], 0x03
        CallAt(c, R32(0x9221DCu), 0x006D3066);  // 006D3060 call [0x009221DC]
        c.ecx = c.esp + 0x1Cu;  // 006D3066 lea ecx, [esp+0x1C]
        goto loc_006D30E0;  // 006D306A jmp 0x006D30E0
    }
    c.eax = c.esp + 0x8u;  // 006D306C lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D3070 push eax
    c.ecx = c.esp + 0x24u;  // 006D3071 lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x006D307A);  // 006D3075 call 0x00119EF0
    Push(c, 0x819A50u);  // 006D307A push 0x819A50
    Push(c, c.eax);  // 006D307F push eax
    W32(c.esp + 0x20u, 0x4u);  // 006D3080 mov dword ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D7C0, 0x006D308D);  // 006D3088 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006D308D add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006D3090 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D3094 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 006D3096 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D309F);  // 006D309A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006D30EC;  // 006D30A1 jz 0x006D30EC
    Push(c, 0x40600000u);  // 006D30A3 push 0x40600000
    CallAt(c, 0x0011E4F0, 0x006D30AD);  // 006D30A8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D30AD add esp, 0x04
    Push(c, 0x819A38u);  // 006D30B0 push 0x819A38
    c.ecx = c.esp + 0x10u;  // 006D30B5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006D30BE);  // 006D30B9 call 0x0011EB50
    c.edx = R32(c.esp + 0x20u);  // 006D30BE mov edx, [esp+0x20]
    Push(c, 0x0u);  // 006D30C2 push 0x00
    Push(c, 0x0u);  // 006D30C4 push 0x00
    Push(c, 0x0u);  // 006D30C6 push 0x00
    c.ecx = c.esp + 0x18u;  // 006D30C8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006D30CC push ecx
    Push(c, c.edx);  // 006D30CD push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 006D30CE mov dword ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x9221DCu), 0x006D30DC);  // 006D30D6 call [0x009221DC]
    c.ecx = c.esp + 0x20u;  // 006D30DC lea ecx, [esp+0x20]
loc_006D30E0:
    c.esp = c.esp + 0x14u;  // 006D30E0 add esp, 0x14
    W32(c.esp + 0x18u, c.esi);  // 006D30E3 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D30EC);  // 006D30E7 call 0x0011D640
loc_006D30EC:
    c.ecx = R32(c.esp + 0x10u);  // 006D30EC mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006D30F0 pop esi
    c.ebx = Pop(c);  // 006D30F1 pop ebx
    W32(c.fs_base, c.ecx);  // 006D30F2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006D30F9 add esp, 0x14
    return Ret(c);  // 006D30FC ret
}

// BroLvl_mons1_Event2Flybys_1_6D32F0 (006D32F0): calls ScrCall_ScrEnt_GetTargetname, Scr_Wait ("stuka1"), the script interface's GScr_PlaySound ("Mons1_event2_StukaBy_2"), ScrCall_ScrEnt_GetTargetname, Scr_Wait ("p47_1"), the script interface's GScr_PlaySound ("Mons1_event2_P47By_3"), ScrCall_ScrEnt_GetTargetname, Scr_Wait ("p47_2"), the script interface's GScr_PlaySound ("P47_By_1"); in an SEH frame, its script strings released (the same code as BroLvl_mons1_Event2Flybys_1, 0x006D2F60, of MONS1)
void BroLvl_mons1_Event2Flybys_1_6D32F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D32F0 push 0xFFFFFFFF
    Push(c, 0x35F83Au);  // 006D32F2 push 0x35F83A
    c.eax = R32(c.fs_base);  // 006D32F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D32FD push eax
    W32(c.fs_base, c.esp);  // 006D32FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D3305 sub esp, 0x08
    Push(c, c.ebx);  // 006D3308 push ebx
    Push(c, c.esi);  // 006D3309 push esi
    c.eax = c.esp + 0x8u;  // 006D330A lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D330E push eax
    c.ecx = c.esp + 0x24u;  // 006D330F lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x006D3318);  // 006D3313 call 0x00119EF0
    Push(c, 0x819A90u);  // 006D3318 push 0x819A90
    Push(c, c.eax);  // 006D331D push eax
    W32(c.esp + 0x20u, 0x0u);  // 006D331E mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x006D332B);  // 006D3326 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006D332B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006D332E add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006D3331 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D3335 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 006D3337 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D3340);  // 006D333B call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006D3342 jz 0x006D3386
        Push(c, 0x40200000u);  // 006D3344 push 0x40200000
        CallAt(c, 0x0011E4F0, 0x006D334E);  // 006D3349 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006D334E add esp, 0x04
        Push(c, 0x819ACCu);  // 006D3351 push 0x819ACC
        c.ecx = c.esp + 0xCu;  // 006D3356 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x006D335F);  // 006D335A call 0x0011EB50
        c.edx = R32(c.esp + 0x20u);  // 006D335F mov edx, [esp+0x20]
        Push(c, 0x0u);  // 006D3363 push 0x00
        Push(c, 0x0u);  // 006D3365 push 0x00
        Push(c, 0x0u);  // 006D3367 push 0x00
        c.ecx = c.esp + 0x14u;  // 006D3369 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006D336D push ecx
        Push(c, c.edx);  // 006D336E push edx
        W32(c.esp + 0x2Cu, 0x1u);  // 006D336F mov dword ptr [esp+0x2C], 0x01
        CallAt(c, R32(0x9221DCu), 0x006D337D);  // 006D3377 call [0x009221DC]
        c.ecx = c.esp + 0x1Cu;  // 006D337D lea ecx, [esp+0x1C]
        goto loc_006D3470;  // 006D3381 jmp 0x006D3470
    }
    c.eax = c.esp + 0x8u;  // 006D3386 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D338A push eax
    c.ecx = c.esp + 0x24u;  // 006D338B lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x006D3394);  // 006D338F call 0x00119EF0
    Push(c, 0x819AC4u);  // 006D3394 push 0x819AC4
    Push(c, c.eax);  // 006D3399 push eax
    W32(c.esp + 0x20u, 0x2u);  // 006D339A mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D7C0, 0x006D33A7);  // 006D33A2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006D33A7 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006D33AA lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D33AE mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 006D33B0 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D33B9);  // 006D33B4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006D33BB jz 0x006D33FC
        Push(c, 0x40A00000u);  // 006D33BD push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x006D33C7);  // 006D33C2 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006D33C7 add esp, 0x04
        Push(c, 0x819AACu);  // 006D33CA push 0x819AAC
        c.ecx = c.esp + 0xCu;  // 006D33CF lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x006D33D8);  // 006D33D3 call 0x0011EB50
        c.edx = R32(c.esp + 0x20u);  // 006D33D8 mov edx, [esp+0x20]
        Push(c, 0x0u);  // 006D33DC push 0x00
        Push(c, 0x0u);  // 006D33DE push 0x00
        Push(c, 0x0u);  // 006D33E0 push 0x00
        c.ecx = c.esp + 0x14u;  // 006D33E2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006D33E6 push ecx
        Push(c, c.edx);  // 006D33E7 push edx
        W32(c.esp + 0x2Cu, 0x3u);  // 006D33E8 mov dword ptr [esp+0x2C], 0x03
        CallAt(c, R32(0x9221DCu), 0x006D33F6);  // 006D33F0 call [0x009221DC]
        c.ecx = c.esp + 0x1Cu;  // 006D33F6 lea ecx, [esp+0x1C]
        goto loc_006D3470;  // 006D33FA jmp 0x006D3470
    }
    c.eax = c.esp + 0x8u;  // 006D33FC lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D3400 push eax
    c.ecx = c.esp + 0x24u;  // 006D3401 lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x006D340A);  // 006D3405 call 0x00119EF0
    Push(c, 0x819AA4u);  // 006D340A push 0x819AA4
    Push(c, c.eax);  // 006D340F push eax
    W32(c.esp + 0x20u, 0x4u);  // 006D3410 mov dword ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D7C0, 0x006D341D);  // 006D3418 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006D341D add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006D3420 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D3424 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 006D3426 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D342F);  // 006D342A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006D347C;  // 006D3431 jz 0x006D347C
    Push(c, 0x40800000u);  // 006D3433 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006D343D);  // 006D3438 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D343D add esp, 0x04
    Push(c, 0x8141C0u);  // 006D3440 push 0x8141C0
    c.ecx = c.esp + 0x10u;  // 006D3445 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006D344E);  // 006D3449 call 0x0011EB50
    c.edx = R32(c.esp + 0x20u);  // 006D344E mov edx, [esp+0x20]
    Push(c, 0x0u);  // 006D3452 push 0x00
    Push(c, 0x0u);  // 006D3454 push 0x00
    Push(c, 0x0u);  // 006D3456 push 0x00
    c.ecx = c.esp + 0x18u;  // 006D3458 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006D345C push ecx
    Push(c, c.edx);  // 006D345D push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 006D345E mov dword ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x9221DCu), 0x006D346C);  // 006D3466 call [0x009221DC]
    c.ecx = c.esp + 0x20u;  // 006D346C lea ecx, [esp+0x20]
loc_006D3470:
    c.esp = c.esp + 0x14u;  // 006D3470 add esp, 0x14
    W32(c.esp + 0x18u, c.esi);  // 006D3473 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D347C);  // 006D3477 call 0x0011D640
loc_006D347C:
    c.ecx = R32(c.esp + 0x10u);  // 006D347C mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006D3480 pop esi
    c.ebx = Pop(c);  // 006D3481 pop ebx
    W32(c.fs_base, c.ecx);  // 006D3482 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006D3489 add esp, 0x14
    return Ret(c);  // 006D348C ret
}

// BroLvl_mons1_Player_Call24EBF0_WaitFrames (006D3979): calls the script interface's Player_Call24EBF0, Scr_WaitFrames, the script interface's Client_GetVelocity, the script interface's ScrEnt_GetAngles (4 times), the script interface's Player_Call24EBF0, Scr_WaitFrames
void BroLvl_mons1_Player_Call24EBF0_WaitFrames(X86Context& c) {
    float fa = 0, fb = 0;
    goto loc_006D3979;
loc_006D3966:
    c.ecx = R32(0x921FF8u);  // 006D3966 mov ecx, [0x00921FF8]
    c.edx = R32(0x921FF4u);  // 006D396C mov edx, [0x00921FF4]
    c.eax = R32(0x921FF0u);  // 006D3972 mov eax, [0x00921FF0]
    goto loc_006D3980;  // 006D3977 jmp 0x006D3980
loc_006D3979:
    c.esp = c.esp;  // 006D3979 lea esp, [esp]
loc_006D3980:
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 006D3980 movss xmm0, dword ptr [esp+0x04]
    W32(c.esp + 0xCu, c.edx);  // 006D3986 mov [esp+0x0C], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 006D398A addss xmm0, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006D3990 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 006D3996 mov edx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 006D399A mov [esp+0x08], eax
    W32(c.esp + 0x10u, c.ecx);  // 006D399E mov [esp+0x10], ecx
    W32(0x921FF0u, c.eax);  // 006D39A2 mov [0x00921FF0], eax
    W32(0x921FF8u, c.ecx);  // 006D39A7 mov [0x00921FF8], ecx
    c.ecx = R32(0x921FDCu);  // 006D39AD mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x8u;  // 006D39B3 lea eax, [esp+0x08]
    W32(0x921FF4u, c.edx);  // 006D39B7 mov [0x00921FF4], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 006D39BD mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 006D39C3 push eax
    Push(c, c.edx);  // 006D39C4 push edx
    CallAt(c, R32(0x9227FCu), 0x006D39CB);  // 006D39C5 call [0x009227FC]
    Push(c, 0x0u);  // 006D39CB push 0x00
    CallAt(c, 0x0011E540, 0x006D39D2);  // 006D39CD call 0x0011E540
    c.esp = c.esp + 0xCu;  // 006D39D2 add esp, 0x0C
    c.esi = c.esi - 1u;  // 006D39D5 dec esi
    if (c.esi != 0) goto loc_006D3966;  // 006D39D6 jnz 0x006D3966
    goto loc_006D39E0;  // 006D39D8 jmp 0x006D39E0
loc_006D39E0:
    c.eax = R32(0x921FDCu);  // 006D39E0 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x7F8u);  // 006D39E5 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006D39EB push eax
    c.ecx = c.esp + 0x48u;  // 006D39EC lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006D39F0 push ecx
    CallAt(c, R32(0x922800u), 0x006D39F7);  // 006D39F1 call [0x00922800]
    c.edx = R32(c.eax);  // 006D39F7 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 006D39F9 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 006D39FD mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 006D3A00 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 006D3A04 mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 006D3A07 mov eax, [0x00921FDC]
    W32(c.esp + 0x18u, c.edx);  // 006D3A0C mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 006D3A10 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 006D3A16 push ecx
    c.edx = c.esp + 0x5Cu;  // 006D3A17 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006D3A1B push edx
    CallAt(c, R32(0x922BA0u), 0x006D3A22);  // 006D3A1C call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3A22 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3A25 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3A27 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.edx);  // 006D3A2A mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006D3A2E movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x10u;  // 006D3A34 add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x14u, c.ecx);  // 006D3A3E mov [esp+0x14], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 006D3A42 mov [esp+0x1C], eax
    if (fa > fb) {  // 006D3A46 jbe 0x006D3A86
        c.ecx = R32(0x921FDCu);  // 006D3A48 mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0x7F8u);  // 006D3A4E mov edx, [ecx+0x7F8]
        Push(c, c.edx);  // 006D3A54 push edx
        c.eax = c.esp + 0x60u;  // 006D3A55 lea eax, [esp+0x60]
        Push(c, c.eax);  // 006D3A59 push eax
        CallAt(c, R32(0x922BA0u), 0x006D3A60);  // 006D3A5A call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 006D3A60 mov edx, [eax+0x04]
        c.ecx = R32(c.eax);  // 006D3A63 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 006D3A65 mov eax, [eax+0x08]
        LoadSS(c, 0, R32(0x83EDCCu));  // 006D3A68 movss xmm0, dword ptr [0x0083EDCC]
        c.esp = c.esp + 0x8u;  // 006D3A70 add esp, 0x08
        W32(c.esp + 0x24u, c.edx);  // 006D3A73 mov [esp+0x24], edx
        fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
        W32(c.esp + 0x20u, c.ecx);  // 006D3A7C mov [esp+0x20], ecx
        W32(c.esp + 0x28u, c.eax);  // 006D3A80 mov [esp+0x28], eax
        if (fa > fb) goto loc_006D3B01;  // 006D3A84 jnbe 0x006D3B01
    }
    c.ecx = R32(0x921FDCu);  // 006D3A86 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x7F8u);  // 006D3A8C mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006D3A92 push edx
    c.eax = c.esp + 0x6Cu;  // 006D3A93 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006D3A97 push eax
    CallAt(c, R32(0x922BA0u), 0x006D3A9E);  // 006D3A98 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3A9E mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3AA1 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3AA3 mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 006D3AA6 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 006D3AA9 add esp, 0x08
    W32(c.esp + 0x30u, c.edx);  // 006D3AAC mov [esp+0x30], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x30u);
    W32(c.esp + 0x2Cu, c.ecx);  // 006D3AB5 mov [esp+0x2C], ecx
    W32(c.esp + 0x34u, c.eax);  // 006D3AB9 mov [esp+0x34], eax
    if (!(fa > fb)) goto loc_006D3B22;  // 006D3ABD jbe 0x006D3B22
    c.ecx = R32(0x921FDCu);  // 006D3ABF mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x7F8u);  // 006D3AC5 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006D3ACB push edx
    c.eax = c.esp + 0x78u;  // 006D3ACC lea eax, [esp+0x78]
    Push(c, c.eax);  // 006D3AD0 push eax
    CallAt(c, R32(0x922BA0u), 0x006D3AD7);  // 006D3AD1 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3AD7 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3ADA mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3ADC mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x808750u));  // 006D3ADF movss xmm0, dword ptr [0x00808750]
    W32(c.esp + 0x44u, c.edx);  // 006D3AE7 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006D3AEB movss xmm1, dword ptr [esp+0x44]
    c.esp = c.esp + 0x8u;  // 006D3AF1 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x38u, c.ecx);  // 006D3AF7 mov [esp+0x38], ecx
    W32(c.esp + 0x40u, c.eax);  // 006D3AFB mov [esp+0x40], eax
    if (!(fa > fb)) goto loc_006D3B22;  // 006D3AFF jbe 0x006D3B22
loc_006D3B01:
    c.edx = R32(0x921FDCu);  // 006D3B01 mov edx, [0x00921FDC]
    c.ecx = c.esp + 0x8u;  // 006D3B07 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006D3B0B movss [esp+0x0C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 006D3B11 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 006D3B17 push ecx
    Push(c, c.eax);  // 006D3B18 push eax
    CallAt(c, R32(0x9227FCu), 0x006D3B1F);  // 006D3B19 call [0x009227FC]
    c.esp = c.esp + 0x8u;  // 006D3B1F add esp, 0x08
loc_006D3B22:
    Push(c, 0x0u);  // 006D3B22 push 0x00
    CallAt(c, 0x0011E540, 0x006D3B29);  // 006D3B24 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006D3B29 add esp, 0x04
    goto loc_006D39E0;  // 006D3B2C jmp 0x006D39E0
}

// BroLvl_mons1_Vehicle_GetSpeedMph_RandomFloat (006D49D0): calls the script interface's Vehicle_GetSpeedMph (6 times), the script interface's Scr_RandomFloat, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait
void BroLvl_mons1_Vehicle_GetSpeedMph_RandomFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x20u;  // 006D49D0 sub esp, 0x20
    c.eax = R32(0x921FDCu);  // 006D49D3 mov eax, [0x00921FDC]
    c.edx = R32(c.eax + 0x83Cu);  // 006D49D8 mov edx, [eax+0x83C]
    Push(c, c.ebx);  // 006D49DE push ebx
    c.ebx = 0x1u;  // 006D49DF mov ebx, 0x01
    c.edx = c.edx | c.ebx;  // 006D49E4 or edx, ebx
    W32(c.eax + 0x83Cu, c.edx);  // 006D49E6 mov [eax+0x83C], edx
    c.eax = R32(0x921FDCu);  // 006D49EC mov eax, [0x00921FDC]
    ua = uint32_t(R8(c.eax + 0x83Cu)); ub = (c.ebx & 0xFF);
    LoadSS(c, 0, R32(0x922EACu));  // 006D49F7 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006D49FF movss [esp+0x04], xmm0
    if ((ua & ub) == 0) goto loc_006D4B82;  // 006D4A05 jz 0x006D4B82
    Push(c, c.esi);  // 006D4A0B push esi
    c.esp = c.esp;  // 006D4A0C lea esp, [esp]
loc_006D4A10:
    c.eax = R32(c.eax + 0x9CCu);  // 006D4A10 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006D4A16 push eax
    CallAt(c, R32(0x9228A4u), 0x006D4A1D);  // 006D4A17 call [0x009228A4]
    x87_push(c, double(F(0x83ECE8u)));  // 006D4A1D fld [0x0083ECE8]
    c.esp = c.esp + 0x4u;  // 006D4A23 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006D4A26 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006D4A28 fstp st0
    if (da > db) {  // 006D4A2A jbe 0x006D4A34
        c.xmm[0] = X86Xmm{};  // 006D4A2C xorps xmm0, xmm0
        goto loc_006D4AFE;  // 006D4A2F jmp 0x006D4AFE
    }
    c.eax = R32(0x921FDCu);  // 006D4A34 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006D4A39 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006D4A3F push eax
    CallAt(c, R32(0x9228A4u), 0x006D4A46);  // 006D4A40 call [0x009228A4]
    x87_push(c, double(F(0x83ECE8u)));  // 006D4A46 fld [0x0083ECE8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 006D4A4C fxch st1
    c.esp = c.esp + 0x4u;  // 006D4A4E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006D4A51 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006D4A53 fstp st0
    if (!(da >= db)) goto loc_006D4A83;  // 006D4A55 jb 0x006D4A83
    c.ecx = R32(0x921FDCu);  // 006D4A57 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9CCu);  // 006D4A5D mov eax, [ecx+0x9CC]
    Push(c, c.eax);  // 006D4A63 push eax
    CallAt(c, R32(0x9228A4u), 0x006D4A6A);  // 006D4A64 call [0x009228A4]
    x87_push(c, double(F(0x83EF10u)));  // 006D4A6A fld [0x0083EF10]
    c.esp = c.esp + 0x4u;  // 006D4A70 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006D4A73 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006D4A75 fstp st0
    if (!(da > db)) goto loc_006D4A83;  // 006D4A77 jbe 0x006D4A83
    LoadSS(c, 0, R32(0x7FCA5Cu));  // 006D4A79 movss xmm0, dword ptr [0x007FCA5C]
    goto loc_006D4AFE;  // 006D4A81 jmp 0x006D4AFE
loc_006D4A83:
    c.edx = R32(0x921FDCu);  // 006D4A83 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 006D4A89 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 006D4A8F push eax
    CallAt(c, R32(0x9228A4u), 0x006D4A96);  // 006D4A90 call [0x009228A4]
    x87_push(c, double(F(0x83EF10u)));  // 006D4A96 fld [0x0083EF10]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 006D4A9C fxch st1
    c.esp = c.esp + 0x4u;  // 006D4A9E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006D4AA1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006D4AA3 fstp st0
    if (!(da >= db)) goto loc_006D4AD2;  // 006D4AA5 jb 0x006D4AD2
    c.eax = R32(0x921FDCu);  // 006D4AA7 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006D4AAC mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006D4AB2 push eax
    CallAt(c, R32(0x9228A4u), 0x006D4AB9);  // 006D4AB3 call [0x009228A4]
    x87_push(c, double(F(0x80E3B0u)));  // 006D4AB9 fld [0x0080E3B0]
    c.esp = c.esp + 0x4u;  // 006D4ABF add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006D4AC2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006D4AC4 fstp st0
    if (!(da > db)) goto loc_006D4AD2;  // 006D4AC6 jbe 0x006D4AD2
    LoadSS(c, 0, R32(0x83EBF8u));  // 006D4AC8 movss xmm0, dword ptr [0x0083EBF8]
    goto loc_006D4AFE;  // 006D4AD0 jmp 0x006D4AFE
loc_006D4AD2:
    c.ecx = R32(0x921FDCu);  // 006D4AD2 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9CCu);  // 006D4AD8 mov eax, [ecx+0x9CC]
    Push(c, c.eax);  // 006D4ADE push eax
    CallAt(c, R32(0x9228A4u), 0x006D4AE5);  // 006D4ADF call [0x009228A4]
    x87_push(c, double(F(0x80E3B0u)));  // 006D4AE5 fld [0x0080E3B0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 006D4AEB fxch st1
    c.esp = c.esp + 0x4u;  // 006D4AED add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006D4AF0 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006D4AF2 fstp st0
    if (!(da >= db)) goto loc_006D4B04;  // 006D4AF4 jb 0x006D4B04
    LoadSS(c, 0, R32(0x83ED2Cu));  // 006D4AF6 movss xmm0, dword ptr [0x0083ED2C]
loc_006D4AFE:
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006D4AFE movss [esp+0x08], xmm0
loc_006D4B04:
    Push(c, 0x3F800000u);  // 006D4B04 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x006D4B0F);  // 006D4B09 call [0x00922230]
    c.edx = R32(0x921FDCu);  // 006D4B0F mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x7F8u);  // 006D4B15 mov eax, [edx+0x7F8]
    { uint32_t ea = (uint32_t)(0x83EC44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D4B1B fmul [0x0083EC44]
    { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D4B21 fadd [0x0083EDC8]
    Push(c, c.eax);  // 006D4B27 push eax
    c.ecx = c.esp + 0x24u;  // 006D4B28 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006D4B2C push ecx
    FstpF(c, c.esp + 0x18u);  // 006D4B2D fstp [esp+0x18]
    CallAt(c, R32(0x922B20u), 0x006D4B37);  // 006D4B31 call [0x00922B20]
    c.edx = R32(c.eax);  // 006D4B37 mov edx, [eax]
    c.esi = R32(c.esp + 0x18u);  // 006D4B39 mov esi, [esp+0x18]
    W32(c.esp + 0x1Cu, c.edx);  // 006D4B3D mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006D4B41 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 006D4B44 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 006D4B48 mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 006D4B4B mov ecx, [esp+0x14]
    Push(c, 0x47C35000u);  // 006D4B4F push 0x47C35000
    c.eax = c.esp + 0x20u;  // 006D4B54 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006D4B58 push eax
    Push(c, c.esi);  // 006D4B59 push esi
    Push(c, c.ecx);  // 006D4B5A push ecx
    W32(c.esp + 0x34u, c.edx);  // 006D4B5B mov [esp+0x34], edx
    CallAt(c, R32(0x922444u), 0x006D4B65);  // 006D4B5F call [0x00922444]
    Push(c, c.esi);  // 006D4B65 push esi
    CallAt(c, 0x0011E4F0, 0x006D4B6B);  // 006D4B66 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006D4B6B mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x83Cu)));  // 006D4B70 mov cl, byte ptr [eax+0x83C]
    c.esp = c.esp + 0x20u;  // 006D4B76 add esp, 0x20
    if (((c.ebx & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_006D4A10;  // 006D4B7B jnz 0x006D4A10
    c.esi = Pop(c);  // 006D4B81 pop esi
loc_006D4B82:
    c.ebx = Pop(c);  // 006D4B82 pop ebx
    c.esp = c.esp + 0x20u;  // 006D4B83 add esp, 0x20
    return Ret(c);  // 006D4B86 ret
}

// BroLvl_mons1_EndOnString_ScrEnt_GetTarget_objective_12_complete (006D59C0): calls Scr_EndOnString ("objective 12 complete"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, Scr_Wait (2 times), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_RandomFloatRange (2 times), the script interface's GScr_MoveTo; in an SEH frame, its script strings released
void BroLvl_mons1_EndOnString_ScrEnt_GetTarget_objective_12_complete(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 006D59C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006D59C6 push 0xFFFFFFFF
    Push(c, 0x35FAEDu);  // 006D59C8 push 0x35FAED
    Push(c, c.eax);  // 006D59CD push eax
    c.eax = R32(0x921FDCu);  // 006D59CE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006D59D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 006D59DA sub esp, 0x58
    ua = c.eax;
    Push(c, c.esi);  // 006D59DF push esi
    if (ua != 0) {  // 006D59E0 jz 0x006D59E7
        c.ecx = c.eax + 0x4u;  // 006D59E2 lea ecx, [eax+0x04]
        goto loc_006D59E9;  // 006D59E5 jmp 0x006D59E9
    }
    c.ecx = 0u;  // 006D59E7 xor ecx, ecx
loc_006D59E9:
    Push(c, 0x8103F8u);  // 006D59E9 push 0x8103F8
    Push(c, c.ecx);  // 006D59EE push ecx
    c.ecx = R32(c.ecx);  // 006D59EF mov ecx, [ecx]
    c.eax = c.esp;  // 006D59F1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D59F3 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006D59F7 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006D59FE);  // 006D59F9 call 0x0011D930
    LoadSS(c, 0, R32(0x922EB8u));  // 006D59FE movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 006D5A06 add esp, 0x08
    c.edx = c.esp + 0x4u;  // 006D5A09 lea edx, [esp+0x04]
    Push(c, c.edx);  // 006D5A0D push edx
    c.ecx = c.esp + 0x70u;  // 006D5A0E lea ecx, [esp+0x70]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006D5A12 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006D5A18 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006D5A1E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006D5A24 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006D5A2A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006D5A30 movss [esp+0x20], xmm0
    CallAt(c, 0x00119E50, 0x006D5A3B);  // 006D5A36 call 0x00119E50
    Push(c, 0x0u);  // 006D5A3B push 0x00
    Push(c, 0x0u);  // 006D5A3D push 0x00
    Push(c, 0x0u);  // 006D5A3F push 0x00
    Push(c, 0xD786B4Cu);  // 006D5A41 push 0xD786B4C
    Push(c, c.eax);  // 006D5A46 push eax
    W32(c.esp + 0x78u, 0x0u);  // 006D5A47 mov dword ptr [esp+0x78], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D5A55);  // 006D5A4F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5A55 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006D5A58 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006D5A5C mov esi, eax
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 006D5A5E mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D5A6B);  // 006D5A66 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006D5A6B mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x980u)));  // 006D5A70 mov cl, byte ptr [eax+0x980]
    if ((c.ecx & 0xFF) != 0) goto loc_006D5AA0;  // 006D5A78 jnz 0x006D5AA0
    c.ebx = c.ebx;  // 006D5A7A lea ebx, [ebx]
loc_006D5A80:
    Push(c, 0x3DCCCCCDu);  // 006D5A80 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006D5A8A);  // 006D5A85 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 006D5A8A mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x980u)));  // 006D5A90 mov al, byte ptr [ecx+0x980]
    c.esp = c.esp + 0x4u;  // 006D5A96 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006D5A80;  // 006D5A9B jz 0x006D5A80
    c.ecx = c.ecx;  // 006D5A9D lea ecx, [ecx]
loc_006D5AA0:
    Push(c, 0x3F000000u);  // 006D5AA0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006D5AAA);  // 006D5AA5 call 0x0011E4F0
    c.edx = R32(0x921FFCu);  // 006D5AAA mov edx, [0x00921FFC]
    Push(c, c.edx);  // 006D5AB0 push edx
    c.eax = c.esp + 0x4Cu;  // 006D5AB1 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006D5AB5 push eax
    CallAt(c, R32(0x922B20u), 0x006D5ABC);  // 006D5AB6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D5ABC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006D5ABE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D5AC1 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 006D5AC4 add esp, 0x0C
    W32(c.esp + 0x20u, c.ecx);  // 006D5AC7 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 006D5ACB movss xmm0, dword ptr [esp+0x20]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x8u);
    W32(c.esp + 0x28u, c.eax);  // 006D5AD6 mov [esp+0x28], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 006D5ADA lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x24u, c.edx);  // 006D5ADE mov [esp+0x24], edx
    if (EvenParity(ua & ub)) goto loc_006D5B06;  // 006D5AE2 jp 0x006D5B06
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 006D5AE4 movss xmm0, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0xCu)));  // 006D5AEF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006D5B06;  // 006D5AF3 jp 0x006D5B06
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006D5AF5 movss xmm0, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0x10u)));  // 006D5B00 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006D5AA0;  // 006D5B04 jnp 0x006D5AA0
loc_006D5B06:
    c.ecx = R32(0x921FFCu);  // 006D5B06 mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 006D5B0C push ecx
    c.edx = c.esp + 0x54u;  // 006D5B0D lea edx, [esp+0x54]
    Push(c, c.edx);  // 006D5B11 push edx
    CallAt(c, R32(0x922B20u), 0x006D5B18);  // 006D5B12 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D5B18 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006D5B1A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D5B1D mov eax, [eax+0x08]
    Push(c, 0x44000000u);  // 006D5B20 push 0x44000000
    Push(c, 0xC4000000u);  // 006D5B25 push 0xC4000000
    W32(c.esp + 0x18u, c.ecx);  // 006D5B2A mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006D5B2E mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 006D5B32 mov [esp+0x20], eax
    CallAt(c, R32(0x922238u), 0x006D5B3C);  // 006D5B36 call [0x00922238]
    Push(c, 0x44000000u);  // 006D5B3C push 0x44000000
    FstpF(c, c.esp + 0x4Cu);  // 006D5B41 fstp [esp+0x4C]
    Push(c, 0xC4000000u);  // 006D5B45 push 0xC4000000
    CallAt(c, R32(0x922238u), 0x006D5B50);  // 006D5B4A call [0x00922238]
    x87_push(c, double(F(c.esp + 0x50u)));  // 006D5B50 fld [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D5B54 fadd [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006D5B58 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 006D5B5E addss xmm0, [0x007E5BF0]
    Push(c, 0x0u);  // 006D5B66 push 0x00
    FstpF(c, c.esp + 0x48u);  // 006D5B68 fstp [esp+0x48]
    c.ecx = R32(c.esp + 0x48u);  // 006D5B6C mov ecx, [esp+0x48]
    Push(c, 0x0u);  // 006D5B70 push 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D5B72 fadd [esp+0x2C]
    W32(c.esp + 0x34u, c.ecx);  // 006D5B76 mov [esp+0x34], ecx
    Push(c, 0x3E800000u);  // 006D5B7A push 0x3E800000
    c.ecx = c.esp + 0x38u;  // 006D5B7F lea ecx, [esp+0x38]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006D5B83 movss [esp+0x58], xmm0
    FstpF(c, c.esp + 0x54u);  // 006D5B89 fstp [esp+0x54]
    c.edx = R32(c.esp + 0x54u);  // 006D5B8D mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 006D5B91 mov eax, [esp+0x58]
    Push(c, c.ecx);  // 006D5B95 push ecx
    Push(c, c.esi);  // 006D5B96 push esi
    W32(c.esp + 0x44u, c.edx);  // 006D5B97 mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 006D5B9B mov [esp+0x48], eax
    CallAt(c, R32(0x922794u), 0x006D5BA5);  // 006D5B9F call [0x00922794]
    c.esp = c.esp + 0x2Cu;  // 006D5BA5 add esp, 0x2C
    goto loc_006D5AA0;  // 006D5BA8 jmp 0x006D5AA0
}

// BroLvl_mons1_StukaBombDrop_2 (006DC3C0): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("stuka_bomb"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, ScrWait_NotifyName ("movedone"), the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_mons1_StukaBombDrop_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DC3C0 push 0xFFFFFFFF
    Push(c, 0x35FFF4u);  // 006DC3C2 push 0x35FFF4
    c.eax = R32(c.fs_base);  // 006DC3C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DC3CD push eax
    W32(c.fs_base, c.esp);  // 006DC3CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006DC3D5 sub esp, 0x34
    Push(c, c.esi);  // 006DC3D8 push esi
    Push(c, c.edi);  // 006DC3D9 push edi
    Push(c, 0x83AB98u);  // 006DC3DA push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 006DC3DF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DC3E8);  // 006DC3E3 call 0x0011EB50
    c.eax = R32(c.esp + 0x4Cu);  // 006DC3E8 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 006DC3EC push eax
    c.ecx = c.esp + 0x28u;  // 006DC3ED lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006DC3F1 push ecx
    W32(c.esp + 0x4Cu, 0x0u);  // 006DC3F2 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x922B20u), 0x006DC400);  // 006DC3FA call [0x00922B20]
    c.edx = R32(c.eax);  // 006DC400 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 006DC402 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DC406 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 006DC409 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DC40D mov edx, [eax+0x08]
    Push(c, 0x0u);  // 006DC410 push 0x00
    c.eax = c.esp + 0x18u;  // 006DC412 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006DC416 push eax
    c.ecx = c.esp + 0x18u;  // 006DC417 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006DC41B push ecx
    W32(c.esp + 0x28u, c.edx);  // 006DC41C mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x006DC426);  // 006DC420 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006DC426 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006DC429 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006DC42D mov esi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006DC42F mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DC43C);  // 006DC437 call 0x0011D640
    Push(c, 0x7F766Cu);  // 006DC43C push 0x7F766C
    c.ecx = c.esp + 0xCu;  // 006DC441 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DC44A);  // 006DC445 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DC44A mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA54u);  // 006DC450 mov eax, [edx+0xA54]
    Push(c, c.eax);  // 006DC456 push eax
    c.eax = c.esp + 0xCu;  // 006DC457 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006DC45B push eax
    Push(c, c.esi);  // 006DC45C push esi
    W32(c.esp + 0x50u, 0x1u);  // 006DC45D mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x922548u), 0x006DC46B);  // 006DC465 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006DC46B add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006DC46E lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006DC472 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DC47F);  // 006DC47A call 0x0011D640
    c.edi = R32(c.esp + 0x50u);  // 006DC47F mov edi, [esp+0x50]
    c.ecx = c.esp + 0x24u;  // 006DC483 lea ecx, [esp+0x24]
    Push(c, c.edi);  // 006DC487 push edi
    Push(c, c.ecx);  // 006DC488 push ecx
    CallAt(c, R32(0x922B20u), 0x006DC48F);  // 006DC489 call [0x00922B20]
    c.edx = R32(c.eax);  // 006DC48F mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 006DC491 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DC495 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 006DC498 push 0x00
    W32(c.esp + 0x1Cu, c.ecx);  // 006DC49A mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DC49E mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x60u);  // 006DC4A1 mov eax, [esp+0x60]
    Push(c, 0x0u);  // 006DC4A5 push 0x00
    Push(c, c.eax);  // 006DC4A7 push eax
    c.ecx = c.esp + 0x20u;  // 006DC4A8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006DC4AC push ecx
    Push(c, c.esi);  // 006DC4AD push esi
    W32(c.esp + 0x30u, c.edx);  // 006DC4AE mov [esp+0x30], edx
    CallAt(c, R32(0x922794u), 0x006DC4B8);  // 006DC4B2 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 006DC4B8 add esp, 0x1C
    Push(c, 0x83AC7Cu);  // 006DC4BB push 0x83AC7C
    Push(c, c.ecx);  // 006DC4C0 push ecx
    c.eax = c.esp;  // 006DC4C1 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 006DC4C3 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 006DC4C7 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006DC4CE);  // 006DC4C9 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006DC4CE add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 006DC4D1 push 0x7F7C7C
    c.ecx = c.esp + 0x58u;  // 006DC4D6 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x006DC4DF);  // 006DC4DA call 0x0011EB50
    Push(c, 0x0u);  // 006DC4DF push 0x00
    Push(c, 0x0u);  // 006DC4E1 push 0x00
    W32(c.esp + 0x4Cu, 0x2u);  // 006DC4E3 mov dword ptr [esp+0x4C], 0x02
    Push(c, 0x0u);  // 006DC4EB push 0x00
    c.edx = c.esp + 0x60u;  // 006DC4ED lea edx, [esp+0x60]
    Push(c, c.edx);  // 006DC4F1 push edx
    Push(c, c.edi);  // 006DC4F2 push edi
    CallAt(c, R32(0x9221DCu), 0x006DC4F9);  // 006DC4F3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006DC4F9 add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 006DC4FC lea ecx, [esp+0x54]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006DC500 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DC50D);  // 006DC508 call 0x0011D640
    c.eax = R32(0x921FFCu);  // 006DC50D mov eax, [0x00921FFC]
    Push(c, c.eax);  // 006DC512 push eax
    c.ecx = c.esp + 0x34u;  // 006DC513 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006DC517 push ecx
    CallAt(c, R32(0x922B20u), 0x006DC51E);  // 006DC518 call [0x00922B20]
    c.edx = R32(c.eax);  // 006DC51E mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 006DC520 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DC524 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 006DC527 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DC52B mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 006DC52E push 0x44834000
    c.eax = c.esp + 0x24u;  // 006DC533 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006DC537 push eax
    Push(c, 0x3F99999Au);  // 006DC538 push 0x3F99999A
    Push(c, 0x3E99999Au);  // 006DC53D push 0x3E99999A
    W32(c.esp + 0x38u, c.edx);  // 006DC542 mov [esp+0x38], edx
    CallAt(c, R32(0x922444u), 0x006DC54C);  // 006DC546 call [0x00922444]
    Push(c, c.esi);  // 006DC54C push esi
    CallAt(c, R32(0x922540u), 0x006DC553);  // 006DC54D call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 006DC553 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x1Cu;  // 006DC557 add esp, 0x1C
    c.edi = Pop(c);  // 006DC55A pop edi
    W32(c.fs_base, c.ecx);  // 006DC55B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DC562 pop esi
    c.esp = c.esp + 0x40u;  // 006DC563 add esp, 0x40
    return Ret(c);  // 006DC566 ret
}

// BroLvl_mons1_MillTankDeath (006E3690): calls the script interface's GScr_GetEntArray ("mill_tank1"), the script interface's GScr_Vehicle_Clear200, the script interface's GScr_Vehicle_Kill, the script interface's GScr_UseAnimTree ("mons1_vehicle"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_SetModel ("v_panzerIV_d1"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x54E3B2B6, 0x8D03CFDD); in an SEH frame, its script strings released
void BroLvl_mons1_MillTankDeath(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E3690 push 0xFFFFFFFF
    Push(c, 0x36074Du);  // 006E3692 push 0x36074D
    c.eax = R32(c.fs_base);  // 006E3697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E369D push eax
    W32(c.fs_base, c.esp);  // 006E369E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006E36A5 sub esp, 0x38
    Push(c, c.esi);  // 006E36A8 push esi
    Push(c, c.edi);  // 006E36A9 push edi
    Push(c, 0x81A744u);  // 006E36AA push 0x81A744
    c.ecx = c.esp + 0xCu;  // 006E36AF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006E36B8);  // 006E36B3 call 0x0011EB50
    Push(c, 0x0u);  // 006E36B8 push 0x00
    Push(c, 0x0u);  // 006E36BA push 0x00
    Push(c, 0x0u);  // 006E36BC push 0x00
    c.eax = c.esp + 0x14u;  // 006E36BE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006E36C2 push 0xD786B4C
    Push(c, c.eax);  // 006E36C7 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 006E36C8 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006E36D6);  // 006E36D0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006E36D6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006E36D9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006E36DC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006E36E0 mov esi, eax
    W32(c.esp + 0x48u, c.edi);  // 006E36E2 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006E36EB);  // 006E36E6 call 0x0011D640
    Push(c, c.esi);  // 006E36EB push esi
    CallAt(c, R32(0x922214u), 0x006E36F2);  // 006E36EC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E36F2 add esp, 0x04
    if (c.eax == 0) goto loc_006E384D;  // 006E36F7 jz 0x006E384D
    Push(c, c.esi);  // 006E36FD push esi
    CallAt(c, R32(0x9228B0u), 0x006E3704);  // 006E36FE call [0x009228B0]
    Push(c, c.esi);  // 006E3704 push esi
    CallAt(c, R32(0x92289Cu), 0x006E370B);  // 006E3705 call [0x0092289C]
    c.esp = c.esp + 0x8u;  // 006E370B add esp, 0x08
    Push(c, 0x81A284u);  // 006E370E push 0x81A284
    c.ecx = c.esp + 0xCu;  // 006E3713 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006E371C);  // 006E3717 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 006E371C lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006E3720 push ecx
    Push(c, c.esi);  // 006E3721 push esi
    W32(c.esp + 0x50u, 0x1u);  // 006E3722 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9225F0u), 0x006E3730);  // 006E372A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006E3730 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006E3733 lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, c.edi);  // 006E3737 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006E3740);  // 006E373B call 0x0011D640
    c.edx = c.esp + 0x28u;  // 006E3740 lea edx, [esp+0x28]
    Push(c, c.esi);  // 006E3744 push esi
    Push(c, c.edx);  // 006E3745 push edx
    CallAt(c, R32(0x922BA0u), 0x006E374C);  // 006E3746 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006E374C mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 006E374E mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E3752 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 006E3755 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 006E3759 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 006E375C lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 006E3760 push esi
    Push(c, c.ecx);  // 006E3761 push ecx
    W32(c.esp + 0x28u, c.eax);  // 006E3762 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x006E376C);  // 006E3766 call [0x00922B20]
    c.edx = R32(c.eax);  // 006E376C mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 006E376E mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006E3772 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 006E3775 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 006E3779 mov edx, [eax+0x08]
    c.eax = R32(0x8CB708u);  // 006E377C mov eax, [0x008CB708]
    Push(c, c.eax);  // 006E3781 push eax
    c.ecx = c.esp + 0x24u;  // 006E3782 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006E3786 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006E3787 mov [esp+0x3C], edx
    c.edx = c.esp + 0x34u;  // 006E378B lea edx, [esp+0x34]
    Push(c, c.edx);  // 006E378F push edx
    Push(c, 0x54E3B2B6u);  // 006E3790 push 0x54E3B2B6
    Push(c, c.esi);  // 006E3795 push esi
    CallAt(c, R32(0x9224C0u), 0x006E379C);  // 006E3796 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006E379C add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 006E379F mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 006E37A4 push eax
    Push(c, c.ecx);  // 006E37A5 push ecx
    c.eax = c.esp;  // 006E37A6 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006E37A8 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006E37AC mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E37B3);  // 006E37AE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E37B3 add esp, 0x08
    Push(c, 0x80E0D0u);  // 006E37B6 push 0x80E0D0
    c.ecx = c.esp + 0xCu;  // 006E37BB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006E37C4);  // 006E37BF call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E37C4 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA10u);  // 006E37C9 mov eax, [eax+0xA10]
    Push(c, c.eax);  // 006E37CF push eax
    c.ecx = c.esp + 0xCu;  // 006E37D0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006E37D4 push ecx
    Push(c, c.esi);  // 006E37D5 push esi
    W32(c.esp + 0x54u, 0x2u);  // 006E37D6 mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x922548u), 0x006E37E4);  // 006E37DE call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E37E4 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006E37E7 lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, c.edi);  // 006E37EB mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006E37F4);  // 006E37EF call 0x0011D640
    Push(c, 0x7F4E40u);  // 006E37F4 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 006E37F9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006E3802);  // 006E37FD call 0x0011EB50
    Push(c, 0x0u);  // 006E3802 push 0x00
    Push(c, 0x0u);  // 006E3804 push 0x00
    W32(c.esp + 0x50u, 0x3u);  // 006E3806 mov dword ptr [esp+0x50], 0x03
    Push(c, 0x0u);  // 006E380E push 0x00
    c.edx = c.esp + 0x18u;  // 006E3810 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006E3814 push edx
    Push(c, c.esi);  // 006E3815 push esi
    CallAt(c, R32(0x9221DCu), 0x006E381C);  // 006E3816 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E381C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006E381F lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 006E3823 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006E382C);  // 006E3827 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006E382C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006E3833 jz 0x006E383A
        c.eax = c.eax + 0x4u;  // 006E3835 add eax, 0x04
        goto loc_006E383C;  // 006E3838 jmp 0x006E383C
    }
    c.eax = 0u;  // 006E383A xor eax, eax
loc_006E383C:
    c.eax = R32(c.eax);  // 006E383C mov eax, [eax]
    Push(c, 0x8D03CFDDu);  // 006E383E push 0x8D03CFDD
    Push(c, c.eax);  // 006E3843 push eax
    CallAt(c, R32(0x9221A4u), 0x006E384A);  // 006E3844 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006E384A add esp, 0x08
loc_006E384D:
    c.ecx = R32(c.esp + 0x40u);  // 006E384D mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006E3851 pop edi
    W32(c.fs_base, c.ecx);  // 006E3852 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E3859 pop esi
    c.esp = c.esp + 0x44u;  // 006E385A add esp, 0x44
    return Ret(c);  // 006E385D ret
}

// BroLvl_mons1_PlayerGetWeaponSlotWeapon_PlayerGetWeaponSlotAmmo_primary (006E3BC9): calls the script interface's GScr_PlayerGetWeaponSlotWeapon ("primary"), the script interface's GScr_PlayerGetWeaponSlotWeapon ("primaryb"), the script interface's GScr_PlayerGetWeaponSlotAmmo ("bazooka", "primary"), a tail jump to 0x6E3B42, the script interface's GScr_PlayerGetWeaponSlotAmmo ("bazooka", "primaryb"), the script interface's Scr_Spawn ("weapon_bazooka"), the script interface's ScrEnt_SetAngles, Scr_Wait (2 times); sets to 1 the byte +0x58 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_PlayerGetWeaponSlotWeapon_PlayerGetWeaponSlotAmmo_primary(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_006E3BC9;
loc_006E3A52:
    Push(c, 0x836830u);  // 006E3A52 push 0x836830
    c.ecx = c.esp + 0x1Cu;  // 006E3A57 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E3A60);  // 006E3A5B call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006E3A60 mov eax, [0x00921FFC]
    c.ecx = c.esp + 0x14u;  // 006E3A65 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E3A69 push ecx
    c.edx = c.esp + 0x1Cu;  // 006E3A6A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006E3A6E push edx
    Push(c, c.eax);  // 006E3A6F push eax
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 006E3A70 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x922860u), 0x006E3A7B);  // 006E3A75 call [0x00922860]
    c.esp = c.esp + 0xCu;  // 006E3A7B add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006E3A7E lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3A82 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006E3A8B);  // 006E3A86 call 0x0011D640
    Push(c, 0x836824u);  // 006E3A8B push 0x836824
    c.ecx = c.esp + 0x20u;  // 006E3A90 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E3A99);  // 006E3A94 call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006E3A99 mov eax, [0x00921FFC]
    c.ecx = c.esp + 0x10u;  // 006E3A9E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E3AA2 push ecx
    c.edx = c.esp + 0x20u;  // 006E3AA3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006E3AA7 push edx
    Push(c, c.eax);  // 006E3AA8 push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 006E3AA9 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x922860u), 0x006E3AB4);  // 006E3AAE call [0x00922860]
    c.esp = c.esp + 0xCu;  // 006E3AB4 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 006E3AB7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3ABB mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006E3AC4);  // 006E3ABF call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E3AC4 lea ecx, [esp+0x14]
    Push(c, 0x81A91Cu);  // 006E3AC8 push 0x81A91C
    Push(c, c.ecx);  // 006E3ACD push ecx
    CallAt(c, 0x0011D7C0, 0x006E3AD3);  // 006E3ACE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E3AD3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006E3AD8 jz 0x006E3B04
        Push(c, 0x836830u);  // 006E3ADA push 0x836830
        c.ecx = c.esp + 0x24u;  // 006E3ADF lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x006E3AE8);  // 006E3AE3 call 0x0011EB50
        c.eax = R32(0x921FFCu);  // 006E3AE8 mov eax, [0x00921FFC]
        c.edx = c.esp + 0x20u;  // 006E3AED lea edx, [esp+0x20]
        Push(c, c.edx);  // 006E3AF1 push edx
        Push(c, c.eax);  // 006E3AF2 push eax
        W8(c.esp + 0x60u, uint8_t(0x7u));  // 006E3AF3 mov byte ptr [esp+0x60], 0x07
        CallAt(c, R32(0x922868u), 0x006E3AFE);  // 006E3AF8 call [0x00922868]
        c.ecx = c.esp + 0x28u;  // 006E3AFE lea ecx, [esp+0x28]
        goto loc_006E3B42;  // 006E3B02 jmp 0x006E3B42
    }
    c.ecx = c.esp + 0x10u;  // 006E3B04 lea ecx, [esp+0x10]
    Push(c, 0x81A91Cu);  // 006E3B08 push 0x81A91C
    Push(c, c.ecx);  // 006E3B0D push ecx
    CallAt(c, 0x0011D7C0, 0x006E3B13);  // 006E3B0E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E3B13 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006E3B62;  // 006E3B18 jz 0x006E3B62
    Push(c, 0x836824u);  // 006E3B1A push 0x836824
    c.ecx = c.esp + 0x28u;  // 006E3B1F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3B28);  // 006E3B23 call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006E3B28 mov eax, [0x00921FFC]
    c.edx = c.esp + 0x24u;  // 006E3B2D lea edx, [esp+0x24]
    Push(c, c.edx);  // 006E3B31 push edx
    Push(c, c.eax);  // 006E3B32 push eax
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 006E3B33 mov byte ptr [esp+0x60], 0x08
    CallAt(c, R32(0x922868u), 0x006E3B3E);  // 006E3B38 call [0x00922868]
    c.ecx = c.esp + 0x2Cu;  // 006E3B3E lea ecx, [esp+0x2C]
loc_006E3B42:
    c.esp = c.esp + 0x8u;  // 006E3B42 add esp, 0x08
    ua = c.eax; ub = 0x1u;
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3B48 mov byte ptr [esp+0x58], bl
    W8(c.esp + 0x60u, uint8_t((int32_t(ua) < int32_t(ub)) ? 1u : 0u));  // 006E3B4C setl byte ptr [esp+0x60]
    CallAt(c, 0x0011D640, 0x006E3B56);  // 006E3B51 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x60u)));  // 006E3B56 mov al, byte ptr [esp+0x60]
    if ((c.eax & 0xFF) == 0) goto loc_006E3BE8;  // 006E3B5C jz 0x006E3BE8
loc_006E3B62:
    Push(c, 0x81ABECu);  // 006E3B62 push 0x81ABEC
    c.ecx = c.esp + 0x2Cu;  // 006E3B67 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006E3B70);  // 006E3B6B call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E3B70 mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006E3B75 push 0x00
    c.eax = c.eax + 0x89Cu;  // 006E3B77 add eax, 0x89C
    Push(c, 0x1u);  // 006E3B7C push 0x01
    Push(c, c.eax);  // 006E3B7E push eax
    c.ecx = c.esp + 0x34u;  // 006E3B7F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006E3B83 push ecx
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 006E3B84 mov byte ptr [esp+0x68], 0x09
    CallAt(c, R32(0x9222F4u), 0x006E3B8F);  // 006E3B89 call [0x009222F4]
    c.esp = c.esp + 0x10u;  // 006E3B8F add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 006E3B92 lea ecx, [esp+0x28]
    c.esi = c.eax;  // 006E3B96 mov esi, eax
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3B98 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006E3BA1);  // 006E3B9C call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 006E3BA1 mov eax, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 006E3BA5 sub esp, 0x0C
    c.edx = c.esp;  // 006E3BA8 mov edx, esp
    W32(c.edx, c.edi);  // 006E3BAA mov [edx], edi
    W32(c.edx + 0x4u, c.ebp);  // 006E3BAC mov [edx+0x04], ebp
    Push(c, c.esi);  // 006E3BAF push esi
    W32(c.edx + 0x8u, c.eax);  // 006E3BB0 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006E3BB9);  // 006E3BB3 call [0x00922BA4]
    Push(c, c.esi);  // 006E3BB9 push esi
    CallAt(c, R32(0x922214u), 0x006E3BC0);  // 006E3BBA call [0x00922214]
    c.esp = c.esp + 0x14u;  // 006E3BC0 add esp, 0x14
    if (c.eax == 0) goto loc_006E3BE8;  // 006E3BC5 jz 0x006E3BE8
    goto loc_006E3BD0;  // 006E3BC7 jmp 0x006E3BD0
loc_006E3BC9:
    c.esp = c.esp;  // 006E3BC9 lea esp, [esp]
loc_006E3BD0:
    Push(c, 0x3E800000u);  // 006E3BD0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006E3BDA);  // 006E3BD5 call 0x0011E4F0
    Push(c, c.esi);  // 006E3BDA push esi
    CallAt(c, R32(0x922214u), 0x006E3BE1);  // 006E3BDB call [0x00922214]
    c.esp = c.esp + 0x8u;  // 006E3BE1 add esp, 0x08
    if (c.eax != 0) goto loc_006E3BD0;  // 006E3BE6 jnz 0x006E3BD0
loc_006E3BE8:
    Push(c, 0x3F800000u);  // 006E3BE8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006E3BF2);  // 006E3BED call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 006E3BF2 mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x970u)));  // 006E3BF8 mov al, byte ptr [ecx+0x970]
    c.esp = c.esp + 0x4u;  // 006E3BFE add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006E3A52;  // 006E3C03 jz 0x006E3A52
    c.ecx = c.esp + 0x10u;  // 006E3C09 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 006E3C0D mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x006E3C17);  // 006E3C12 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E3C17 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006E3C1B mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E3C28);  // 006E3C23 call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 006E3C28 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 006E3C2C pop edi
    c.esi = Pop(c);  // 006E3C2D pop esi
    c.ebp = Pop(c);  // 006E3C2E pop ebp
    W32(c.fs_base, c.ecx);  // 006E3C2F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E3C36 pop ebx
    c.esp = c.esp + 0x4Cu;  // 006E3C37 add esp, 0x4C
    return Ret(c);  // 006E3C3A ret
}

// BroLvl_mons1_SniperAreaMood (006EB620): calls Scr_GetEntArray ("mood_mist"), DynArray_Resize ("event3_sniper_areaDust"), the script interface's GScr_PlaySound, ScrWait_NotifyName ("kill_mood_fx"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_SniperAreaMood(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EB620 push 0xFFFFFFFF
    Push(c, 0x360EB3u);  // 006EB622 push 0x360EB3
    c.eax = R32(c.fs_base);  // 006EB627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EB62D push eax
    W32(c.fs_base, c.esp);  // 006EB62E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006EB635 sub esp, 0x14
    Push(c, c.ebx);  // 006EB638 push ebx
    c.ebx = 0u;  // 006EB639 xor ebx, ebx
    Push(c, c.esi);  // 006EB63B push esi
    W32(c.esp + 0x10u, c.ebx);  // 006EB63C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006EB640 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006EB644 mov [esp+0x18], ebx
    Push(c, 0x81B024u);  // 006EB648 push 0x81B024
    c.ecx = c.esp + 0xCu;  // 006EB64D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 006EB651 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x006EB65A);  // 006EB655 call 0x0011EB50
    Push(c, c.ebx);  // 006EB65A push ebx
    c.ecx = c.esp + 0x14u;  // 006EB65B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006EB65F push ecx
    c.eax = 0xD786B4Cu;  // 006EB660 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006EB665 push eax
    c.edx = c.esp + 0x14u;  // 006EB666 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006EB66A push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006EB66B mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x006EB675);  // 006EB670 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EB675 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006EB678 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006EB67C mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006EB685);  // 006EB680 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 006EB685 mov edx, [esp+0x18]
    c.eax = 0u;  // 006EB689 xor eax, eax
    c.esi = 0u;  // 006EB68B xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EB68F setnle al
    if (c.eax == c.ebx) goto loc_006EB70B;  // 006EB694 jz 0x006EB70B
    goto loc_006EB6A0;  // 006EB696 jmp 0x006EB6A0
loc_006EB6A0:
    Push(c, 0x81B00Cu);  // 006EB6A0 push 0x81B00C
    c.ecx = c.esp + 0xCu;  // 006EB6A5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006EB6AE);  // 006EB6A9 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 006EB6B2 mov byte ptr [esp+0x24], 0x02
    if (ua < ub) {  // 006EB6B7 jnb 0x006EB6C2
        c.eax = R32(c.esp + 0x10u);  // 006EB6B9 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 006EB6BD lea eax, [eax+esi*4]
        goto loc_006EB6DA;  // 006EB6C0 jmp 0x006EB6DA
    }
    c.eax = c.esi + 0x1u;  // 006EB6C2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006EB6C5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006EB6C8 push ecx
    Push(c, c.eax);  // 006EB6C9 push eax
    c.ecx = c.esp + 0x18u;  // 006EB6CA lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006EB6D3);  // 006EB6CE call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006EB6D3 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006EB6D7 lea eax, [edx+esi*4]
loc_006EB6DA:
    c.eax = R32(c.eax);  // 006EB6DA mov eax, [eax]
    Push(c, c.ebx);  // 006EB6DC push ebx
    Push(c, c.ebx);  // 006EB6DD push ebx
    Push(c, c.ebx);  // 006EB6DE push ebx
    c.ecx = c.esp + 0x14u;  // 006EB6DF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006EB6E3 push ecx
    Push(c, c.eax);  // 006EB6E4 push eax
    CallAt(c, R32(0x9221DCu), 0x006EB6EB);  // 006EB6E5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006EB6EB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006EB6EE lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006EB6F2 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006EB6FB);  // 006EB6F6 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 006EB6FB mov edx, [esp+0x18]
    c.esi = c.esi + 1u;  // 006EB6FF inc esi
    c.eax = 0u;  // 006EB700 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006EB704 setl al
    if (c.eax != c.ebx) goto loc_006EB6A0;  // 006EB709 jnz 0x006EB6A0
loc_006EB70B:
    c.eax = R32(0x921FDCu);  // 006EB70B mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EB712 jz 0x006EB719
        c.ecx = c.eax + 0x4u;  // 006EB714 lea ecx, [eax+0x04]
        goto loc_006EB71B;  // 006EB717 jmp 0x006EB71B
    }
    c.ecx = 0u;  // 006EB719 xor ecx, ecx
loc_006EB71B:
    c.edx = R32(c.ecx);  // 006EB71B mov edx, [ecx]
    Push(c, 0x81AFFCu);  // 006EB71D push 0x81AFFC
    Push(c, c.ecx);  // 006EB722 push ecx
    c.eax = c.esp;  // 006EB723 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EB725 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006EB729 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006EB730);  // 006EB72B call 0x0011E750
    c.ecx = R32(c.esp + 0x20u);  // 006EB730 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006EB734 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EB736 add esp, 0x08
    c.esi = 0u;  // 006EB739 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EB73D setnle al
    if (c.eax == c.ebx) goto loc_006EB785;  // 006EB742 jz 0x006EB785
loc_006EB744:
    if (c.esi < c.ecx) {  // 006EB746 jnb 0x006EB751
        c.eax = R32(c.esp + 0x10u);  // 006EB748 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 006EB74C lea eax, [eax+esi*4]
        goto loc_006EB769;  // 006EB74F jmp 0x006EB769
    }
    c.eax = c.esi + 0x1u;  // 006EB751 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006EB754 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006EB757 push ecx
    Push(c, c.eax);  // 006EB758 push eax
    c.ecx = c.esp + 0x18u;  // 006EB759 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006EB762);  // 006EB75D call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006EB762 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006EB766 lea eax, [edx+esi*4]
loc_006EB769:
    c.eax = R32(c.eax);  // 006EB769 mov eax, [eax]
    Push(c, c.eax);  // 006EB76B push eax
    CallAt(c, R32(0x922540u), 0x006EB772);  // 006EB76C call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 006EB772 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006EB776 add esp, 0x04
    c.esi = c.esi + 1u;  // 006EB779 inc esi
    c.eax = 0u;  // 006EB77A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006EB77E setl al
    if (c.eax != c.ebx) goto loc_006EB744;  // 006EB783 jnz 0x006EB744
loc_006EB785:
    c.eax = R32(c.esp + 0x10u);  // 006EB785 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006EB78B mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 006EB793 jz 0x006EB79E
        Push(c, c.eax);  // 006EB795 push eax
        CallAt(c, 0x002F5E10, 0x006EB79B);  // 006EB796 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EB79B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006EB79E mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 006EB7A2 pop esi
    W32(c.fs_base, c.ecx);  // 006EB7A3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EB7AA pop ebx
    c.esp = c.esp + 0x20u;  // 006EB7AB add esp, 0x20
    return Ret(c);  // 006EB7AE ret
}

// BroLvl_mons1_RandomFloatRange__ftol (006ED8D0): calls the script interface's Scr_RandomFloatRange, _ftol, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_RandomFloatRange__ftol(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006ED8D0 push 0xFFFFFFFF
    Push(c, 0x36107Du);  // 006ED8D2 push 0x36107D
    c.eax = R32(c.fs_base);  // 006ED8D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006ED8DD push eax
    W32(c.fs_base, c.esp);  // 006ED8DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006ED8E5 sub esp, 0x08
    Push(c, c.ebx);  // 006ED8E8 push ebx
    Push(c, c.ebp);  // 006ED8E9 push ebp
    Push(c, c.esi);  // 006ED8EA push esi
    c.eax = R32(0x922EC0u);  // 006ED8EB mov eax, [0x00922EC0]
    W32(c.esp + 0xCu, c.eax);  // 006ED8F0 mov [esp+0x0C], eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 006ED8F4 mov al, byte ptr [esp+0x34]
    c.esi = 0u;  // 006ED8F8 xor esi, esi
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x1Cu, c.esi);  // 006ED8FC mov [esp+0x1C], esi
    if (ua == 0) goto loc_006ED995;  // 006ED900 jz 0x006ED995
    c.ecx = R32(c.esp + 0x38u);  // 006ED906 mov ecx, [esp+0x38]
    LoadSS(c, 2, R32(0x922EACu));  // 006ED90A movss xmm2, dword ptr [0x00922EAC]
    W32(c.esp + 0x10u, c.ecx);  // 006ED912 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 006ED916 movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = X86Xmm{};  // 006ED91F xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(fa, fb));  // 006ED922 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006ED949;  // 006ED926 jnp 0x006ED949
    W32(c.esp + 0x10u, c.ecx);  // 006ED928 mov [esp+0x10], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 006ED931 jbe 0x006ED93A
        c.eax = 0x1u;  // 006ED933 mov eax, 0x01
        goto loc_006ED93C;  // 006ED938 jmp 0x006ED93C
    }
    c.eax = 0u;  // 006ED93A xor eax, eax
loc_006ED93C:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006ED93C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006ED943 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006ED94F;  // 006ED947 jnp 0x006ED94F
loc_006ED949:
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006ED949 movss [esp+0x38], xmm0
loc_006ED94F:
    c.ecx = R32(c.esp + 0x3Cu);  // 006ED94F mov ecx, [esp+0x3C]
    W32(c.esp + 0x10u, c.ecx);  // 006ED953 mov [esp+0x10], ecx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 006ED957 movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 006ED960 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006ED987;  // 006ED964 jnp 0x006ED987
    W32(c.esp + 0x10u, c.ecx);  // 006ED966 mov [esp+0x10], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 006ED96F jbe 0x006ED978
        c.eax = 0x1u;  // 006ED971 mov eax, 0x01
        goto loc_006ED97A;  // 006ED976 jmp 0x006ED97A
    }
    c.eax = 0u;  // 006ED978 xor eax, eax
loc_006ED97A:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006ED97A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006ED981 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006ED995;  // 006ED985 jnp 0x006ED995
loc_006ED987:
    LoadSS(c, 0, R32(0x83EAF4u));  // 006ED987 movss xmm0, dword ptr [0x0083EAF4]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006ED98F movss [esp+0x3C], xmm0
loc_006ED995:
    c.ebx = R32(c.esp + 0x30u);  // 006ED995 mov ebx, [esp+0x30]
    c.ebp = R32(c.esp + 0x28u);  // 006ED999 mov ebp, [esp+0x28]
    c.eax = 0u;  // 006ED99D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.esi)) ? 1u : 0u);  // 006ED9A1 setnle al
    if (c.eax == c.esi) goto loc_006EDA58;  // 006ED9A6 jz 0x006EDA58
    Push(c, c.edi);  // 006ED9AC push edi
    c.ecx = c.ecx;  // 006ED9AD lea ecx, [ecx]
loc_006ED9B0:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x38u)));  // 006ED9B0 mov al, byte ptr [esp+0x38]
    if ((c.eax & 0xFF) != 0) {  // 006ED9B6 jz 0x006ED9D4
        c.ecx = R32(c.esp + 0x40u);  // 006ED9B8 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 006ED9BC mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 006ED9C0 push ecx
        Push(c, c.edx);  // 006ED9C1 push edx
        CallAt(c, R32(0x922238u), 0x006ED9C8);  // 006ED9C2 call [0x00922238]
        c.esp = c.esp + 0x8u;  // 006ED9C8 add esp, 0x08
        CallAt(c, 0x001F0BF4, 0x006ED9D0);  // 006ED9CB call 0x001F0BF4
        W32(c.esp + 0x10u, c.eax);  // 006ED9D0 mov [esp+0x10], eax
    }
    if (c.esi >= c.ebx) {  // 006ED9D6 jb 0x006ED9F1
        c.eax = c.esi + 0x1u;  // 006ED9D8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006ED9DB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006ED9DE push ecx
        Push(c, c.eax);  // 006ED9DF push eax
        c.ecx = c.esp + 0x34u;  // 006ED9E0 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006ED9E9);  // 006ED9E4 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 006ED9E9 mov ebp, [esp+0x2C]
        c.ebx = R32(c.esp + 0x34u);  // 006ED9ED mov ebx, [esp+0x34]
    }
    c.edi = R32(c.ebp + c.esi * 4);  // 006ED9F1 mov edi, [ebp+esi*4]
    Push(c, 0xCu);  // 006ED9F5 push 0x0C
    CallAt(c, R32(0x922928u), 0x006ED9FD);  // 006ED9F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006ED9FD add esp, 0x04
    if (c.eax != 0) {  // 006EDA02 jz 0x006EDA16
        W32(c.eax, 0x7F5BA0u);  // 006EDA04 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E5A70u);  // 006EDA0A mov dword ptr [eax+0x04], 0x6E5A70
        W32(c.eax + 0x8u, c.edi);  // 006EDA11 mov [eax+0x08], edi
        goto loc_006EDA18;  // 006EDA14 jmp 0x006EDA18
    }
    c.eax = 0u;  // 006EDA16 xor eax, eax
loc_006EDA18:
    Push(c, 0x0u);  // 006EDA18 push 0x00
    Push(c, c.eax);  // 006EDA1A push eax
    Push(c, c.edi);  // 006EDA1B push edi
    Push(c, 0x0u);  // 006EDA1C push 0x00
    Push(c, 0x0u);  // 006EDA1E push 0x00
    Push(c, 0x0u);  // 006EDA20 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006EDA28);  // 006EDA22 call [0x0092216C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x50u)));  // 006EDA28 mov al, byte ptr [esp+0x50]
    c.esp = c.esp + 0x18u;  // 006EDA2C add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 006EDA31 jz 0x006EDA47
        c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 006EDA33 cvtsi2ss xmm0, [esp+0x10]
        Push(c, c.ecx);  // 006EDA39 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 006EDA3A movss [esp], xmm0
        CallAt(c, 0x0011E4F0, 0x006EDA44);  // 006EDA3F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006EDA44 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 006EDA47 inc esi
    c.eax = 0u;  // 006EDA48 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 006EDA4C setl al
    if (c.eax != 0) goto loc_006ED9B0;  // 006EDA51 jnz 0x006ED9B0
    c.edi = Pop(c);  // 006EDA57 pop edi
loc_006EDA58:
    ua = c.ebp;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EDA5A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 006EDA62 jz 0x006EDA6D
        Push(c, c.ebp);  // 006EDA64 push ebp
        CallAt(c, 0x002F5E10, 0x006EDA6A);  // 006EDA65 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EDA6A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 006EDA6D mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 006EDA71 pop esi
    c.ebp = Pop(c);  // 006EDA72 pop ebp
    c.ebx = Pop(c);  // 006EDA73 pop ebx
    W32(c.fs_base, c.ecx);  // 006EDA74 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006EDA7B add esp, 0x14
    return Ret(c);  // 006EDA7E ret
}

// BroLvl_mons1_MortarRunMood (006F3ED0): calls Scr_GetEntArray ("mortarRun_mood_mist"), DynArray_Resize ("event3_sniper_areaDust"), the script interface's GScr_PlaySound, ScrWait_NotifyName ("kill_mortarRun_mood_fx"), Scr_StartThread_ent_ptrvec_ORAN, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_MortarRunMood(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F3ED0 push 0xFFFFFFFF
    Push(c, 0x3617EBu);  // 006F3ED2 push 0x3617EB
    c.eax = R32(c.fs_base);  // 006F3ED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F3EDD push eax
    W32(c.fs_base, c.esp);  // 006F3EDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006F3EE5 sub esp, 0x14
    Push(c, c.ebx);  // 006F3EE8 push ebx
    c.ebx = 0u;  // 006F3EE9 xor ebx, ebx
    Push(c, c.esi);  // 006F3EEB push esi
    W32(c.esp + 0x10u, c.ebx);  // 006F3EEC mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006F3EF0 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006F3EF4 mov [esp+0x18], ebx
    Push(c, 0x81B3ECu);  // 006F3EF8 push 0x81B3EC
    c.ecx = c.esp + 0xCu;  // 006F3EFD lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 006F3F01 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x006F3F0A);  // 006F3F05 call 0x0011EB50
    Push(c, c.ebx);  // 006F3F0A push ebx
    c.ecx = c.esp + 0x14u;  // 006F3F0B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F3F0F push ecx
    c.eax = 0xD786B4Cu;  // 006F3F10 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006F3F15 push eax
    c.edx = c.esp + 0x14u;  // 006F3F16 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006F3F1A push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006F3F1B mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x006F3F25);  // 006F3F20 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006F3F25 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006F3F28 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006F3F2C mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006F3F35);  // 006F3F30 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 006F3F35 mov edx, [esp+0x18]
    c.eax = 0u;  // 006F3F39 xor eax, eax
    c.esi = 0u;  // 006F3F3B xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006F3F3F setnle al
    if (c.eax == c.ebx) goto loc_006F3FBB;  // 006F3F44 jz 0x006F3FBB
    goto loc_006F3F50;  // 006F3F46 jmp 0x006F3F50
loc_006F3F50:
    Push(c, 0x81B00Cu);  // 006F3F50 push 0x81B00C
    c.ecx = c.esp + 0xCu;  // 006F3F55 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F3F5E);  // 006F3F59 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 006F3F62 mov byte ptr [esp+0x24], 0x02
    if (ua < ub) {  // 006F3F67 jnb 0x006F3F72
        c.eax = R32(c.esp + 0x10u);  // 006F3F69 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 006F3F6D lea eax, [eax+esi*4]
        goto loc_006F3F8A;  // 006F3F70 jmp 0x006F3F8A
    }
    c.eax = c.esi + 0x1u;  // 006F3F72 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006F3F75 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006F3F78 push ecx
    Push(c, c.eax);  // 006F3F79 push eax
    c.ecx = c.esp + 0x18u;  // 006F3F7A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006F3F83);  // 006F3F7E call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006F3F83 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006F3F87 lea eax, [edx+esi*4]
loc_006F3F8A:
    c.eax = R32(c.eax);  // 006F3F8A mov eax, [eax]
    Push(c, c.ebx);  // 006F3F8C push ebx
    Push(c, c.ebx);  // 006F3F8D push ebx
    Push(c, c.ebx);  // 006F3F8E push ebx
    c.ecx = c.esp + 0x14u;  // 006F3F8F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F3F93 push ecx
    Push(c, c.eax);  // 006F3F94 push eax
    CallAt(c, R32(0x9221DCu), 0x006F3F9B);  // 006F3F95 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006F3F9B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F3F9E lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006F3FA2 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006F3FAB);  // 006F3FA6 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 006F3FAB mov edx, [esp+0x18]
    c.esi = c.esi + 1u;  // 006F3FAF inc esi
    c.eax = 0u;  // 006F3FB0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006F3FB4 setl al
    if (c.eax != c.ebx) goto loc_006F3F50;  // 006F3FB9 jnz 0x006F3F50
loc_006F3FBB:
    c.eax = R32(0x921FDCu);  // 006F3FBB mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006F3FC2 jz 0x006F3FC9
        c.ecx = c.eax + 0x4u;  // 006F3FC4 lea ecx, [eax+0x04]
        goto loc_006F3FCB;  // 006F3FC7 jmp 0x006F3FCB
    }
    c.ecx = 0u;  // 006F3FC9 xor ecx, ecx
loc_006F3FCB:
    c.edx = R32(c.ecx);  // 006F3FCB mov edx, [ecx]
    Push(c, 0x81B3D4u);  // 006F3FCD push 0x81B3D4
    Push(c, c.ecx);  // 006F3FD2 push ecx
    c.eax = c.esp;  // 006F3FD3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F3FD5 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006F3FD9 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006F3FE0);  // 006F3FDB call 0x0011E750
    c.eax = R32(0x921FDCu);  // 006F3FE0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006F3FE5 add esp, 0x08
    if (c.eax != c.ebx) {  // 006F3FEA jz 0x006F3FF1
        c.ecx = c.eax + 0x4u;  // 006F3FEC lea ecx, [eax+0x04]
        goto loc_006F3FF3;  // 006F3FEF jmp 0x006F3FF3
    }
    c.ecx = 0u;  // 006F3FF1 xor ecx, ecx
loc_006F3FF3:
    c.eax = c.esp + 0x10u;  // 006F3FF3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006F3FF7 push eax
    Push(c, c.ecx);  // 006F3FF8 push ecx
    c.ecx = R32(c.ecx);  // 006F3FF9 mov ecx, [ecx]
    c.eax = c.esp;  // 006F3FFB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F3FFD mov [esp+0x14], esp
    Push(c, 0x6EECE0u);  // 006F4001 push 0x6EECE0
    Push(c, c.ebx);  // 006F4006 push ebx
    Push(c, c.ebx);  // 006F4007 push ebx
    Push(c, c.ebx);  // 006F4008 push ebx
    Push(c, c.ebx);  // 006F4009 push ebx
    W32(c.eax, c.ecx);  // 006F400A mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006F4011);  // 006F400C call 0x004B1850
    c.eax = R32(c.esp + 0x2Cu);  // 006F4011 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 006F4015 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006F401A mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 006F4022 jz 0x006F402D
        Push(c, c.eax);  // 006F4024 push eax
        CallAt(c, 0x002F5E10, 0x006F402A);  // 006F4025 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F402A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006F402D mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 006F4031 pop esi
    W32(c.fs_base, c.ecx);  // 006F4032 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F4039 pop ebx
    c.esp = c.esp + 0x20u;  // 006F403A add esp, 0x20
    return Ret(c);  // 006F403D ret
}

// BroLvl_mons1_Event6MillDrones (006F43C0): calls Scr_WaitOnObject ("event6_mill_drones1", "event4_drones"), Scr_GetEntArray, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE, Scr_Free; sets to 1 the bytes +0x3C, +0x3B, +0x38 of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAllCall_6, BroScr_NotifyEntsByTargetname; in an SEH frame, its script strings released
void BroLvl_mons1_Event6MillDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F43C0 push 0xFFFFFFFF
    Push(c, 0x361857u);  // 006F43C2 push 0x361857
    c.eax = R32(c.fs_base);  // 006F43C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F43CD push eax
    W32(c.fs_base, c.esp);  // 006F43CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006F43D5 sub esp, 0x28
    Push(c, c.ebx);  // 006F43D8 push ebx
    c.ebx = 0u;  // 006F43D9 xor ebx, ebx
    Push(c, c.esi);  // 006F43DB push esi
    W32(c.esp + 0x24u, c.ebx);  // 006F43DC mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006F43E0 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006F43E4 mov [esp+0x2C], ebx
    Push(c, 0x81B4DCu);  // 006F43E8 push 0x81B4DC
    c.ecx = c.esp + 0x10u;  // 006F43ED lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 006F43F1 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x006F43FA);  // 006F43F5 call 0x0011EB50
    Push(c, 0x81B4CCu);  // 006F43FA push 0x81B4CC
    c.ecx = c.esp + 0x14u;  // 006F43FF lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006F4403 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x006F440D);  // 006F4408 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F440D mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA10u);  // 006F4412 mov ecx, [eax+0xA10]
    Push(c, c.ecx);  // 006F4418 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006F4419 mov byte ptr [esp+0x3C], 0x02
    c.esi = 0x3DDAC04Du;  // 006F441E mov esi, 0x3DDAC04D
    CallAt(c, 0x0011E780, 0x006F4428);  // 006F4423 call 0x0011E780
    Push(c, c.ebx);  // 006F4428 push ebx
    c.edx = c.esp + 0x2Cu;  // 006F4429 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006F442D push edx
    c.eax = 0xD786B4Cu;  // 006F442E mov eax, 0xD786B4C
    Push(c, c.eax);  // 006F4433 push eax
    c.eax = c.esp + 0x1Cu;  // 006F4434 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F4438 push eax
    CallAt(c, 0x0011F5D0, 0x006F443E);  // 006F4439 call 0x0011F5D0
    c.eax = R32(0x921FDCu);  // 006F443E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F4443 add esp, 0x14
    if (c.eax != c.ebx) {  // 006F4448 jz 0x006F444F
        c.ecx = c.eax + 0x4u;  // 006F444A lea ecx, [eax+0x04]
        goto loc_006F4451;  // 006F444D jmp 0x006F4451
    }
    c.ecx = 0u;  // 006F444F xor ecx, ecx
loc_006F4451:
    LoadSS(c, 0, R32(0x83EB5Cu));  // 006F4451 movss xmm0, dword ptr [0x0083EB5C]
    c.edx = c.esp + 0xBu;  // 006F4459 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 006F445D push edx
    c.eax = c.esp + 0x18u;  // 006F445E lea eax, [esp+0x18]
    Push(c, c.eax);  // 006F4462 push eax
    c.edx = c.esp + 0x20u;  // 006F4463 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006F4467 push edx
    c.eax = c.esp + 0x28u;  // 006F4468 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006F446C push eax
    c.edx = c.esp + 0x20u;  // 006F446D lea edx, [esp+0x20]
    Push(c, c.edx);  // 006F4471 push edx
    c.eax = c.esp + 0x38u;  // 006F4472 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006F4476 push eax
    Push(c, c.ecx);  // 006F4477 push ecx
    c.ecx = R32(c.ecx);  // 006F4478 mov ecx, [ecx]
    c.eax = c.esp;  // 006F447A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006F447C mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 006F4480 push 0x173710
    Push(c, c.ebx);  // 006F4485 push ebx
    Push(c, c.ebx);  // 006F4486 push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006F4487 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 006F448D movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 006F4495 push ebx
    Push(c, c.ebx);  // 006F4496 push ebx
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 006F4497 mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006F449C movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.ebx);  // 006F44A2 mov [esp+0x4C], ebx
    W32(c.eax, c.ecx);  // 006F44A6 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006F44AD);  // 006F44A8 call 0x0045DDC0
    c.eax = R32(0x921FDCu);  // 006F44AD mov eax, [0x00921FDC]
    c.esp = c.esp + 0x30u;  // 006F44B2 add esp, 0x30
    if (c.eax != c.ebx) {  // 006F44B7 jz 0x006F44BE
        c.ecx = c.eax + 0x4u;  // 006F44B9 lea ecx, [eax+0x04]
        goto loc_006F44C0;  // 006F44BC jmp 0x006F44C0
    }
    c.ecx = 0u;  // 006F44BE xor ecx, ecx
loc_006F44C0:
    c.edx = R32(c.ecx);  // 006F44C0 mov edx, [ecx]
    Push(c, c.esi);  // 006F44C2 push esi
    Push(c, c.ecx);  // 006F44C3 push ecx
    c.eax = c.esp;  // 006F44C4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F44C6 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 006F44CA mov [eax], edx
    CallAt(c, 0x0011E570, 0x006F44D1);  // 006F44CC call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006F44D1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006F44D6 add esp, 0x08
    if (c.eax != c.ebx) {  // 006F44DB jz 0x006F44E2
        c.ecx = c.eax + 0x4u;  // 006F44DD lea ecx, [eax+0x04]
        goto loc_006F44E4;  // 006F44E0 jmp 0x006F44E4
    }
    c.ecx = 0u;  // 006F44E2 xor ecx, ecx
loc_006F44E4:
    c.eax = c.esp + 0xCu;  // 006F44E4 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006F44E8 push eax
    Push(c, c.ecx);  // 006F44E9 push ecx
    c.ecx = R32(c.ecx);  // 006F44EA mov ecx, [ecx]
    c.eax = c.esp;  // 006F44EC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F44EE mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 006F44F2 push 0x135ED0
    Push(c, c.ebx);  // 006F44F7 push ebx
    Push(c, c.ebx);  // 006F44F8 push ebx
    Push(c, c.ebx);  // 006F44F9 push ebx
    Push(c, c.ebx);  // 006F44FA push ebx
    W32(c.eax, c.ecx);  // 006F44FB mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006F4502);  // 006F44FD call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006F4502 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006F4505 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006F4509 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x006F4513);  // 006F450E call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006F4513 lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006F4517 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006F4520);  // 006F451B call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006F4520 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006F4526 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 006F452E jz 0x006F4539
        Push(c, c.eax);  // 006F4530 push eax
        CallAt(c, 0x002F5E10, 0x006F4536);  // 006F4531 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F4536 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 006F4539 mov ecx, [esp+0x30]
    c.esi = Pop(c);  // 006F453D pop esi
    W32(c.fs_base, c.ecx);  // 006F453E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F4545 pop ebx
    c.esp = c.esp + 0x34u;  // 006F4546 add esp, 0x34
    return Ret(c);  // 006F4549 ret
}

// BroLvl_mons1_GetAngles_Ent_PlaySoundWithNotify_mf_20_mortar_w_effect (006FD305): calls the script interface's ScrEnt_GetAngles ("mf_20_mortar_w.effect"), the script interface's Ent_PlaySoundWithNotify, Scr_Wait, Mission_Call15C390Then16FA40, Scr_Wait (2 times), DynArray_Resize, the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the byte +0xA0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_GetAngles_Ent_PlaySoundWithNotify_mf_20_mortar_w_effect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 006FD305 lea esp, [esp]
    c.esp = c.esp;  // 006FD30C lea esp, [esp]
loc_006FD310:
    Push(c, 0x81BD10u);  // 006FD310 push 0x81BD10
    c.ecx = c.esp + 0x14u;  // 006FD315 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FD31E);  // 006FD319 call 0x0011EB50
    c.eax = c.esp + 0x80u;  // 006FD31E lea eax, [esp+0x80]
    Push(c, c.edi);  // 006FD325 push edi
    Push(c, c.eax);  // 006FD326 push eax
    W8(c.esp + 0xA8u, uint8_t(0x8u));  // 006FD327 mov byte ptr [esp+0xA8], 0x08
    CallAt(c, R32(0x922BA0u), 0x006FD335);  // 006FD32F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006FD335 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006FD337 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006FD33A mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006FD33D push 0x00
    W32(c.esp + 0x54u, c.ecx);  // 006FD33F mov [esp+0x54], ecx
    Push(c, 0x0u);  // 006FD343 push 0x00
    c.ecx = c.esp + 0x58u;  // 006FD345 lea ecx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.edx);  // 006FD349 mov [esp+0x5C], edx
    Push(c, c.ecx);  // 006FD34D push ecx
    c.edx = c.esp + 0x24u;  // 006FD34E lea edx, [esp+0x24]
    Push(c, c.edx);  // 006FD352 push edx
    Push(c, c.edi);  // 006FD353 push edi
    W32(c.esp + 0x6Cu, c.eax);  // 006FD354 mov [esp+0x6C], eax
    CallAt(c, R32(0x9221E0u), 0x006FD35E);  // 006FD358 call [0x009221E0]
    c.esp = c.esp + 0x1Cu;  // 006FD35E add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006FD361 lea ecx, [esp+0x10]
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 006FD365 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x006FD372);  // 006FD36D call 0x0011D640
    Push(c, 0x3E800000u);  // 006FD372 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006FD37C);  // 006FD377 call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EBF4u));  // 006FD37C movss xmm0, dword ptr [0x0083EBF4]
    c.esp = c.esp + 0x4u;  // 006FD384 add esp, 0x04
    Push(c, c.ebp);  // 006FD387 push ebp
    Push(c, c.ecx);  // 006FD388 push ecx
    c.eax = c.esp;  // 006FD389 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD38B movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 006FD38F movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x30u, c.esp);  // 006FD397 mov [esp+0x30], esp
    Push(c, c.ecx);  // 006FD39B push ecx
    c.eax = c.esp;  // 006FD39C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD39E movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 006FD3A2 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x34u, c.esp);  // 006FD3AA mov [esp+0x34], esp
    Push(c, c.ecx);  // 006FD3AE push ecx
    c.eax = c.esp;  // 006FD3AF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD3B1 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 006FD3B5 movss xmm0, dword ptr [0x0083EBC4]
    W32(c.esp + 0x38u, c.esp);  // 006FD3BD mov [esp+0x38], esp
    Push(c, c.ecx);  // 006FD3C1 push ecx
    c.eax = c.esp;  // 006FD3C2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD3C4 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EE38u));  // 006FD3C8 movss xmm0, dword ptr [0x0083EE38]
    W32(c.esp + 0x3Cu, c.esp);  // 006FD3D0 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 006FD3D4 push ecx
    c.eax = c.esp;  // 006FD3D5 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD3D7 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECF4u));  // 006FD3DB movss xmm0, dword ptr [0x0083ECF4]
    W32(c.esp + 0x40u, c.esp);  // 006FD3E3 mov [esp+0x40], esp
    Push(c, c.ecx);  // 006FD3E7 push ecx
    c.eax = c.esp;  // 006FD3E8 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006FD3EA mov [esp+0x44], esp
    Push(c, c.ecx);  // 006FD3EE push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006FD3EF movss [eax], xmm0
    c.eax = c.esp;  // 006FD3F3 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006FD3F5 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006FD3F9 mov [eax], esi
    CallAt(c, 0x001705A0, 0x006FD400);  // 006FD3FB call 0x001705A0
    Push(c, 0x0u);  // 006FD400 push 0x00
    CallAt(c, 0x0011E4F0, 0x006FD407);  // 006FD402 call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 006FD407 add esp, 0x24
    c.ebx = c.ebx - 1u;  // 006FD40A dec ebx
    if (c.ebx != 0) goto loc_006FD310;  // 006FD40B jnz 0x006FD310
    c.ebx = R32(c.esp + 0x20u);  // 006FD411 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x18u);  // 006FD415 mov ebp, [esp+0x18]
    c.edi = R32(c.esp + 0x38u);  // 006FD419 mov edi, [esp+0x38]
    if (int32_t(c.edi) <= 0) goto loc_006FD481;  // 006FD41F jle 0x006FD481
    Push(c, 0x40000000u);  // 006FD421 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006FD42B);  // 006FD426 call 0x0011E4F0
    c.eax = 0u;  // 006FD42B xor eax, eax
    c.esp = c.esp + 0x4u;  // 006FD42D add esp, 0x04
    c.esi = 0u;  // 006FD430 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 006FD434 setnle al
    if (c.eax == 0) goto loc_006FD481;  // 006FD439 jz 0x006FD481
    goto loc_006FD440;  // 006FD43B jmp 0x006FD440
loc_006FD440:
    if (c.esi < c.edi) {  // 006FD442 jnb 0x006FD44D
        c.eax = R32(c.esp + 0x30u);  // 006FD444 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 006FD448 lea eax, [eax+esi*4]
        goto loc_006FD469;  // 006FD44B jmp 0x006FD469
    }
    c.eax = c.esi + 0x1u;  // 006FD44D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006FD450 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006FD453 push ecx
    Push(c, c.eax);  // 006FD454 push eax
    c.ecx = c.esp + 0x38u;  // 006FD455 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006FD45E);  // 006FD459 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 006FD45E mov edx, [esp+0x30]
    c.edi = R32(c.esp + 0x38u);  // 006FD462 mov edi, [esp+0x38]
    c.eax = c.edx + c.esi * 4;  // 006FD466 lea eax, [edx+esi*4]
loc_006FD469:
    c.eax = R32(c.eax);  // 006FD469 mov eax, [eax]
    Push(c, c.eax);  // 006FD46B push eax
    CallAt(c, R32(0x922540u), 0x006FD472);  // 006FD46C call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006FD472 add esp, 0x04
    c.esi = c.esi + 1u;  // 006FD475 inc esi
    c.eax = 0u;  // 006FD476 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006FD47A setl al
    if (c.eax != 0) goto loc_006FD440;  // 006FD47F jnz 0x006FD440
loc_006FD481:
    c.eax = R32(c.esp + 0x30u);  // 006FD481 mov eax, [esp+0x30]
    ua = c.eax;
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 006FD487 mov byte ptr [esp+0xA0], 0x00
    if (ua != 0) {  // 006FD48F jz 0x006FD49A
        Push(c, c.eax);  // 006FD491 push eax
        CallAt(c, 0x002F5E10, 0x006FD497);  // 006FD492 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FD497 add esp, 0x04
    }
    ua = c.ebp;
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 006FD49C mov dword ptr [esp+0xA0], 0xFFFFFFFF
    if (ua == 0) goto loc_006FD4CA;  // 006FD4A7 jz 0x006FD4CA
    c.edi = c.ebp + c.ebx * 4;  // 006FD4A9 lea edi, [ebp+ebx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 006FD4AF mov esi, ebp
    if (ua == ub) goto loc_006FD4C1;  // 006FD4B1 jz 0x006FD4C1
loc_006FD4B3:
    c.ecx = c.esi;  // 006FD4B3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x006FD4BA);  // 006FD4B5 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 006FD4BA add esi, 0x04
    if (c.esi != c.edi) goto loc_006FD4B3;  // 006FD4BF jnz 0x006FD4B3
loc_006FD4C1:
    Push(c, c.ebp);  // 006FD4C1 push ebp
    CallAt(c, 0x002F5E10, 0x006FD4C7);  // 006FD4C2 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006FD4C7 add esp, 0x04
loc_006FD4CA:
    c.ecx = R32(c.esp + 0x98u);  // 006FD4CA mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 006FD4D1 pop edi
    c.esi = Pop(c);  // 006FD4D2 pop esi
    c.ebp = Pop(c);  // 006FD4D3 pop ebp
    W32(c.fs_base, c.ecx);  // 006FD4D4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FD4DB pop ebx
    c.esp = c.esp + 0x94u;  // 006FD4DC add esp, 0x94
    return Ret(c);  // 006FD4E2 ret
}

// BroLvl_mons1_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini_6FFCC0 (006FFCC0): calls the script interface's Scr_EndOn, StringMap_Index_PROLOGUE_461120 ("tracer_flak_distant"), DynArray_Reserve12_PROLOGUE, the script interface's ScrIface_Alloc, AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO_Ctor, the script interface's Scr_CreateThread, Scr_WaitFrames, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); threads of BroScr_SpawnLoopSoundOrigin; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini, 0x00642F10, of PIANLUPO)
void BroLvl_mons1_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini_6FFCC0(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FFCC0 push 0xFFFFFFFF
    Push(c, 0x3623BAu);  // 006FFCC2 push 0x3623BA
    c.eax = R32(c.fs_base);  // 006FFCC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FFCCD push eax
    W32(c.fs_base, c.esp);  // 006FFCCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006FFCD5 sub esp, 0x14
    Push(c, c.ebx);  // 006FFCD8 push ebx
    Push(c, c.ebp);  // 006FFCD9 push ebp
    Push(c, c.esi);  // 006FFCDA push esi
    Push(c, c.edi);  // 006FFCDB push edi
    c.eax = R32(c.esp + 0x3Cu);  // 006FFCDC mov eax, [esp+0x3C]
    c.esi = 0u;  // 006FFCE0 xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x2Cu, c.esi);  // 006FFCE4 mov [esp+0x2C], esi
    if (ua == ub) {  // 006FFCE8 jnz 0x006FFCF5
        c.eax = R32(c.esp + 0x38u);  // 006FFCEA mov eax, [esp+0x38]
        zf = c.eax == c.esi;  // 006FFCEE cmp eax, esi
        goto loc_006FFE31;  // 006FFCF0 jmp 0x006FFE31
    }
    c.eax = R32(0x921FDCu);  // 006FFCF5 mov eax, [0x00921FDC]
    if (c.eax != c.esi) {  // 006FFCFC jz 0x006FFD03
        c.eax = c.eax + 0x4u;  // 006FFCFE add eax, 0x04
        goto loc_006FFD05;  // 006FFD01 jmp 0x006FFD05
    }
    c.eax = 0u;  // 006FFD03 xor eax, eax
loc_006FFD05:
    c.ecx = R32(c.esp + 0x5Cu);  // 006FFD05 mov ecx, [esp+0x5C]
    c.eax = R32(c.eax);  // 006FFD09 mov eax, [eax]
    Push(c, c.ecx);  // 006FFD0B push ecx
    Push(c, c.eax);  // 006FFD0C push eax
    CallAt(c, R32(0x922188u), 0x006FFD13);  // 006FFD0D call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006FFD13 add esp, 0x08
    W32(c.esp + 0x18u, c.esi);  // 006FFD16 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 006FFD1A mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 006FFD1E mov [esp+0x20], esi
    c.ecx = R32(0x921FDCu);  // 006FFD22 mov ecx, [0x00921FDC]
    Push(c, 0x7F7E30u);  // 006FFD28 push 0x7F7E30
    c.edx = c.esp + 0x14u;  // 006FFD2D lea edx, [esp+0x14]
    c.edi = 0x856FEC1Cu;  // 006FFD31 mov edi, 0x856FEC1C
    Push(c, c.edx);  // 006FFD36 push edx
    c.ecx = c.ecx + 0x57Cu;  // 006FFD37 add ecx, 0x57C
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006FFD3D mov byte ptr [esp+0x34], 0x01
    W32(c.esp + 0x18u, c.edi);  // 006FFD42 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006FFD4B);  // 006FFD46 call 0x00461120
    c.ecx = c.eax;  // 006FFD4B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FFD52);  // 006FFD4D call 0x0011DD20
    c.edx = R32(c.esp + 0x40u);  // 006FFD52 mov edx, [esp+0x40]
    c.eax = 0u;  // 006FFD56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.esi)) ? 1u : 0u);  // 006FFD5A setnle al
    if (c.eax == c.esi) goto loc_006FFE2B;  // 006FFD5F jz 0x006FFE2B
    W32(c.esp + 0x10u, c.edi);  // 006FFD65 mov [esp+0x10], edi
    c.ebp = 0u;  // 006FFD69 xor ebp, ebp
    goto loc_006FFD70;  // 006FFD6B jmp 0x006FFD70
loc_006FFD70:
    c.eax = R32(0x921FDCu);  // 006FFD70 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FFD77 jz 0x006FFD7E
        c.ebx = c.eax + 0x4u;  // 006FFD79 lea ebx, [eax+0x04]
        goto loc_006FFD80;  // 006FFD7C jmp 0x006FFD80
    }
    c.ebx = 0u;  // 006FFD7E xor ebx, ebx
loc_006FFD80:
    if (c.esi < R32(c.esp + 0x40u)) {  // 006FFD84 jnb 0x006FFD8F
        c.eax = R32(c.esp + 0x38u);  // 006FFD86 mov eax, [esp+0x38]
        c.edi = c.eax + c.ebp * 1;  // 006FFD8A lea edi, [eax+ebp*1]
        goto loc_006FFDA7;  // 006FFD8D jmp 0x006FFDA7
    }
    c.eax = c.esi + 0x1u;  // 006FFD8F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006FFD92 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006FFD95 push ecx
    Push(c, c.eax);  // 006FFD96 push eax
    c.ecx = c.esp + 0x40u;  // 006FFD97 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CDE0, 0x006FFDA0);  // 006FFD9B call 0x0045CDE0
    c.edx = R32(c.esp + 0x38u);  // 006FFDA0 mov edx, [esp+0x38]
    c.edi = c.edx + c.ebp * 1;  // 006FFDA4 lea edi, [edx+ebp*1]
loc_006FFDA7:
    c.ebx = R32(c.ebx);  // 006FFDA7 mov ebx, [ebx]
    Push(c, 0x38u);  // 006FFDA9 push 0x38
    W32(c.esp + 0x18u, c.ebx);  // 006FFDAB mov [esp+0x18], ebx
    CallAt(c, R32(0x922928u), 0x006FFDB5);  // 006FFDAF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FFDB5 add esp, 0x04
    if (c.eax != 0) {  // 006FFDBA jz 0x006FFDF8
        c.ecx = c.esp + 0x5Cu;  // 006FFDBC lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006FFDC0 push ecx
        c.edx = c.esp + 0x5Cu;  // 006FFDC1 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 006FFDC5 push edx
        c.ecx = c.esp + 0x5Cu;  // 006FFDC6 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006FFDCA push ecx
        c.edx = c.esp + 0x5Cu;  // 006FFDCB lea edx, [esp+0x5C]
        Push(c, c.edx);  // 006FFDCF push edx
        c.ecx = c.esp + 0x5Cu;  // 006FFDD0 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006FFDD4 push ecx
        c.edx = c.esp + 0x5Cu;  // 006FFDD5 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 006FFDD9 push edx
        c.ecx = c.esp + 0x5Cu;  // 006FFDDA lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006FFDDE push ecx
        Push(c, c.edi);  // 006FFDDF push edi
        c.edx = c.esp + 0x30u;  // 006FFDE0 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006FFDE4 push edx
        c.ecx = c.esp + 0x38u;  // 006FFDE5 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 006FFDE9 push ecx
        Push(c, 0x1653B0u);  // 006FFDEA push 0x1653B0
        c.ecx = c.eax;  // 006FFDEF mov ecx, eax
        CallAt(c, 0x0065FFC0, 0x006FFDF6);  // 006FFDF1 call 0x0065FFC0
        goto loc_006FFDFA;  // 006FFDF6 jmp 0x006FFDFA
    }
    c.eax = 0u;  // 006FFDF8 xor eax, eax
loc_006FFDFA:
    Push(c, 0x0u);  // 006FFDFA push 0x00
    Push(c, c.eax);  // 006FFDFC push eax
    Push(c, c.ebx);  // 006FFDFD push ebx
    Push(c, 0x0u);  // 006FFDFE push 0x00
    Push(c, 0x0u);  // 006FFE00 push 0x00
    Push(c, 0x0u);  // 006FFE02 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FFE0A);  // 006FFE04 call [0x0092216C]
    Push(c, 0x0u);  // 006FFE0A push 0x00
    CallAt(c, 0x0011E540, 0x006FFE11);  // 006FFE0C call 0x0011E540
    c.edx = R32(c.esp + 0x5Cu);  // 006FFE11 mov edx, [esp+0x5C]
    c.esp = c.esp + 0x1Cu;  // 006FFE15 add esp, 0x1C
    c.esi = c.esi + 1u;  // 006FFE18 inc esi
    c.eax = 0u;  // 006FFE19 xor eax, eax
    c.ebp = c.ebp + 0xCu;  // 006FFE1B add ebp, 0x0C
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006FFE20 setl al
    if (c.eax != 0) goto loc_006FFD70;  // 006FFE25 jnz 0x006FFD70
loc_006FFE2B:
    c.eax = R32(c.esp + 0x38u);  // 006FFE2B mov eax, [esp+0x38]
    zf = c.eax == 0;  // 006FFE2F test eax, eax
loc_006FFE31:
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006FFE31 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (!zf) {  // 006FFE39 jz 0x006FFE44
        Push(c, c.eax);  // 006FFE3B push eax
        CallAt(c, 0x002F5E10, 0x006FFE41);  // 006FFE3C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FFE41 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006FFE44 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006FFE48 pop edi
    c.esi = Pop(c);  // 006FFE49 pop esi
    c.ebp = Pop(c);  // 006FFE4A pop ebp
    W32(c.fs_base, c.ecx);  // 006FFE4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FFE52 pop ebx
    c.esp = c.esp + 0x20u;  // 006FFE53 add esp, 0x20
    return Ret(c);  // 006FFE56 ret
}

// BroLvl_mons1_GetEntArray_StringMap_Index_PROLOGUE_461120_flak_burst (00705B10): calls the script interface's GScr_GetEntArray (2 times), StringMap_Index_PROLOGUE_461120 ("flak_burst"), ScrCall_ScrEnt_GetOrigin (2 times), Scr_StartThread_ent_hash_vec_vec_hash_f_f_PROLOGUE, Scr_WaitTill, Scr_Wait, the script interface's GScr_Delete (2 times); in an SEH frame, its script strings released
void BroLvl_mons1_GetEntArray_StringMap_Index_PROLOGUE_461120_flak_burst(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00705B10 push 0xFFFFFFFF
    Push(c, 0x362712u);  // 00705B12 push 0x362712
    c.eax = R32(c.fs_base);  // 00705B17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00705B1D push eax
    W32(c.fs_base, c.esp);  // 00705B1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00705B25 sub esp, 0x2C
    Push(c, c.ebp);  // 00705B28 push ebp
    Push(c, c.esi);  // 00705B29 push esi
    Push(c, c.edi);  // 00705B2A push edi
    c.eax = R32(c.esp + 0x4Cu);  // 00705B2B mov eax, [esp+0x4C]
    ua = c.eax;
    W32(c.esp + 0x40u, 0x1u);  // 00705B31 mov dword ptr [esp+0x40], 0x01
    if (ua == 0) goto loc_00705C97;  // 00705B39 jz 0x00705C97
    c.eax = R32(c.esp + 0x50u);  // 00705B3F mov eax, [esp+0x50]
    if (c.eax == 0) goto loc_00705C97;  // 00705B45 jz 0x00705C97
    LoadSS(c, 0, R32(0x7C6490u));  // 00705B4B movss xmm0, dword ptr [0x007C6490]
    Push(c, 0x0u);  // 00705B53 push 0x00
    Push(c, 0x0u);  // 00705B55 push 0x00
    Push(c, 0x0u);  // 00705B57 push 0x00
    c.eax = c.esp + 0x58u;  // 00705B59 lea eax, [esp+0x58]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00705B5D movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EBC0u));  // 00705B63 movss xmm0, dword ptr [0x0083EBC0]
    Push(c, 0xD786B4Cu);  // 00705B6B push 0xD786B4C
    Push(c, c.eax);  // 00705B70 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00705B71 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9221C4u), 0x00705B7D);  // 00705B77 call [0x009221C4]
    Push(c, 0x0u);  // 00705B7D push 0x00
    Push(c, 0x0u);  // 00705B7F push 0x00
    Push(c, 0x0u);  // 00705B81 push 0x00
    c.ecx = c.esp + 0x70u;  // 00705B83 lea ecx, [esp+0x70]
    c.edi = c.eax;  // 00705B87 mov edi, eax
    Push(c, 0xD786B4Cu);  // 00705B89 push 0xD786B4C
    Push(c, c.ecx);  // 00705B8E push ecx
    W32(c.esp + 0x44u, c.edi);  // 00705B8F mov [esp+0x44], edi
    CallAt(c, R32(0x9221C4u), 0x00705B99);  // 00705B93 call [0x009221C4]
    c.ebp = c.eax;  // 00705B99 mov ebp, eax
    Push(c, c.edi);  // 00705B9B push edi
    W32(c.esp + 0x44u, c.ebp);  // 00705B9C mov [esp+0x44], ebp
    CallAt(c, R32(0x922214u), 0x00705BA6);  // 00705BA0 call [0x00922214]
    c.esp = c.esp + 0x2Cu;  // 00705BA6 add esp, 0x2C
    if (c.eax == 0) goto loc_00705C97;  // 00705BAB jz 0x00705C97
    Push(c, c.ebp);  // 00705BB1 push ebp
    CallAt(c, R32(0x922214u), 0x00705BB8);  // 00705BB2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00705BB8 add esp, 0x04
    if (c.eax == 0) goto loc_00705C97;  // 00705BBD jz 0x00705C97
    c.ecx = R32(0x921FDCu);  // 00705BC3 mov ecx, [0x00921FDC]
    Push(c, 0x7F5DC0u);  // 00705BC9 push 0x7F5DC0
    c.edx = c.esp + 0x10u;  // 00705BCE lea edx, [esp+0x10]
    Push(c, c.edx);  // 00705BD2 push edx
    c.ecx = c.ecx + 0x57Cu;  // 00705BD3 add ecx, 0x57C
    W32(c.esp + 0x14u, 0x32BC4Bu);  // 00705BD9 mov dword ptr [esp+0x14], 0x32BC4B
    CallAt(c, 0x00461120, 0x00705BE6);  // 00705BE1 call 0x00461120
    c.ecx = c.eax;  // 00705BE6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00705BED);  // 00705BE8 call 0x0011DD20
    c.eax = R32(0x921FDCu);  // 00705BED mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00705BF4 jz 0x00705BFB
        c.esi = c.eax + 0x4u;  // 00705BF6 lea esi, [eax+0x04]
        goto loc_00705BFD;  // 00705BF9 jmp 0x00705BFD
    }
    c.esi = 0u;  // 00705BFB xor esi, esi
loc_00705BFD:
    c.eax = c.esp + 0x10u;  // 00705BFD lea eax, [esp+0x10]
    Push(c, c.eax);  // 00705C01 push eax
    c.ecx = c.esp + 0x18u;  // 00705C02 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00705C06 push ecx
    c.edx = c.esp + 0x5Cu;  // 00705C07 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00705C0B push edx
    c.eax = c.esp + 0x2Cu;  // 00705C0C lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00705C10 push eax
    c.ecx = c.esp + 0x28u;  // 00705C11 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0x32BC4Bu);  // 00705C15 mov dword ptr [esp+0x1C], 0x32BC4B
    CallAt(c, 0x00119DA0, 0x00705C22);  // 00705C1D call 0x00119DA0
    Push(c, c.eax);  // 00705C22 push eax
    c.ecx = c.esp + 0x3Cu;  // 00705C23 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00705C27 push ecx
    c.ecx = c.esp + 0x30u;  // 00705C28 lea ecx, [esp+0x30]
    CallAt(c, 0x00119DA0, 0x00705C31);  // 00705C2C call 0x00119DA0
    Push(c, c.eax);  // 00705C31 push eax
    c.edx = c.esp + 0x20u;  // 00705C32 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00705C36 push edx
    Push(c, c.ecx);  // 00705C37 push ecx
    c.ecx = R32(c.esi);  // 00705C38 mov ecx, [esi]
    c.eax = c.esp;  // 00705C3A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00705C3C mov [esp+0x38], esp
    Push(c, 0x6FFE60u);  // 00705C40 push 0x6FFE60
    Push(c, 0x0u);  // 00705C45 push 0x00
    Push(c, 0x0u);  // 00705C47 push 0x00
    Push(c, 0x0u);  // 00705C49 push 0x00
    Push(c, 0x0u);  // 00705C4B push 0x00
    W32(c.eax, c.ecx);  // 00705C4D mov [eax], ecx
    CallAt(c, 0x0045B9E0, 0x00705C54);  // 00705C4F call 0x0045B9E0
    c.eax = R32(0x921FDCu);  // 00705C54 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x30u;  // 00705C59 add esp, 0x30
    if (c.eax != 0) {  // 00705C5E jz 0x00705C65
        c.ecx = c.eax + 0x4u;  // 00705C60 lea ecx, [eax+0x04]
        goto loc_00705C67;  // 00705C63 jmp 0x00705C67
    }
    c.ecx = 0u;  // 00705C65 xor ecx, ecx
loc_00705C67:
    c.edx = R32(c.esp + 0x54u);  // 00705C67 mov edx, [esp+0x54]
    Push(c, c.edx);  // 00705C6B push edx
    Push(c, c.ecx);  // 00705C6C push ecx
    c.ecx = R32(c.ecx);  // 00705C6D mov ecx, [ecx]
    c.eax = c.esp;  // 00705C6F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00705C71 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00705C75 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00705C7C);  // 00705C77 call 0x0011E570
    Push(c, 0x3E800000u);  // 00705C7C push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00705C86);  // 00705C81 call 0x0011E4F0
    Push(c, c.edi);  // 00705C86 push edi
    CallAt(c, R32(0x922540u), 0x00705C8D);  // 00705C87 call [0x00922540]
    Push(c, c.ebp);  // 00705C8D push ebp
    CallAt(c, R32(0x922540u), 0x00705C94);  // 00705C8E call [0x00922540]
    c.esp = c.esp + 0x14u;  // 00705C94 add esp, 0x14
loc_00705C97:
    c.ecx = c.esp + 0x4Cu;  // 00705C97 lea ecx, [esp+0x4C]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00705C9B mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x00705CA5);  // 00705CA0 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 00705CA5 lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00705CA9 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00705CB6);  // 00705CB1 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00705CB6 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00705CBA pop edi
    c.esi = Pop(c);  // 00705CBB pop esi
    W32(c.fs_base, c.ecx);  // 00705CBC mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00705CC3 pop ebp
    c.esp = c.esp + 0x38u;  // 00705CC4 add esp, 0x38
    return Ret(c);  // 00705CC7 ret
}

// BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_tag_driver_708500 (00708500): calls ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the bytes +0x78, +0x74 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_ScrEnt_GetAnimname_HashScriptString_tag_driver, 0x0064C310, of PIANLUPO)
void BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_tag_driver_708500(X86Context& c) {
    Push(c, c.ebp);  // 00708500 push ebp
    c.ebp = c.esp;  // 00708501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00708503 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 00708506 push 0xFFFFFFFF
    Push(c, 0x362992u);  // 00708508 push 0x362992
    c.eax = R32(c.fs_base);  // 0070850D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00708513 push eax
    W32(c.fs_base, c.esp);  // 00708514 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0070851B sub esp, 0x60
    Push(c, c.ebx);  // 0070851E push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0070851F mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00708522 push esi
    Push(c, c.edi);  // 00708523 push edi
    c.edi = R32(c.ebp + 0xCu);  // 00708524 mov edi, [ebp+0x0C]
    W32(c.esp + 0x18u, 0x671D0A9Bu);  // 00708527 mov dword ptr [esp+0x18], 0x671D0A9B
loc_00708530:
    Push(c, 0x7F5C28u);  // 00708530 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 00708535 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0070853E);  // 00708539 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0070853E push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00708543 lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, 0x0u);  // 00708547 mov dword ptr [esp+0x78], 0x00
    CallAt(c, 0x0011EB50, 0x00708554);  // 0070854F call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00708554 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00708558 push eax
    c.ecx = c.ebp + 0x8u;  // 00708559 lea ecx, [ebp+0x08]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0070855C mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011A170, 0x00708566);  // 00708561 call 0x0011A170
    Push(c, c.eax);  // 00708566 push eax
    c.ecx = c.esp + 0x24u;  // 00708567 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0070856B push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 0070856C mov byte ptr [esp+0x7C], 0x02
    CallAt(c, 0x0011D8B0, 0x00708576);  // 00708571 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708576 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0070857C add esp, 0x08
    Push(c, c.eax);  // 0070857F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00708580 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0070858B);  // 00708586 call 0x004641E0
    c.esi = c.eax;  // 0070858B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0070858D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00708591 push edx
    c.eax = c.esp + 0x10u;  // 00708592 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00708596 push eax
    c.ecx = c.esi;  // 00708597 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070859E);  // 00708599 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0070859E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 007085A1 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 007085A7 jnz 0x007085D0
        c.ecx = c.esp + 0x28u;  // 007085A9 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 007085AD push ecx
        c.edx = c.esp + 0x34u;  // 007085AE lea edx, [esp+0x34]
        Push(c, c.edx);  // 007085B2 push edx
        c.ecx = c.esi;  // 007085B3 mov ecx, esi
        W32(c.esp + 0x30u, 0x671D0A9Bu);  // 007085B5 mov dword ptr [esp+0x30], 0x671D0A9B
        W32(c.esp + 0x34u, 0x0u);  // 007085BD mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x007085CA);  // 007085C5 call 0x004608A0
        c.eax = R32(c.eax);  // 007085CA mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 007085CC mov [esp+0x0C], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 007085D0 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 007085D3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 007085DB lea eax, [esp+0x14]
    Push(c, c.eax);  // 007085DF push eax
    c.ecx = c.esp + 0x3Cu;  // 007085E0 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 007085E4 push ecx
    Push(c, c.edi);  // 007085E5 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007085E6 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 007085EC movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 007085F2 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x007085FE);  // 007085F8 call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 007085FE mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00708602 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 00708606 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 0070860E mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 00708612 mov [esp+0x5C], edx
    c.edx = c.esp + 0x1Cu;  // 00708616 lea edx, [esp+0x1C]
    W32(c.esp + 0x60u, c.eax);  // 0070861A mov [esp+0x60], eax
    Push(c, c.edx);  // 0070861E push edx
    c.eax = c.esp + 0x54u;  // 0070861F lea eax, [esp+0x54]
    Push(c, c.eax);  // 00708623 push eax
    Push(c, c.edi);  // 00708624 push edi
    W32(c.esp + 0x70u, c.ecx);  // 00708625 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00708629 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0070862F movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00708635 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x00708641);  // 0070863B call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 00708641 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 00708645 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 00708649 mov eax, [esp+0x64]
    Push(c, c.esi);  // 0070864D push esi
    W32(c.esp + 0x78u, c.ecx);  // 0070864E mov [esp+0x78], ecx
    c.ecx = c.esp + 0x6Cu;  // 00708652 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00708656 push ecx
    W32(c.esp + 0x80u, c.edx);  // 00708657 mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 0070865E lea edx, [esp+0x7C]
    Push(c, c.edx);  // 00708662 push edx
    Push(c, 0x54E3B2B6u);  // 00708663 push 0x54E3B2B6
    Push(c, c.ebx);  // 00708668 push ebx
    W32(c.esp + 0x90u, c.eax);  // 00708669 mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x00708676);  // 00708670 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00708676 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 00708679 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 0070867D mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D640, 0x00708687);  // 00708682 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00708687 lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0070868B mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x00708695);  // 00708690 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00708695 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 00708699 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007086A6);  // 007086A1 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 007086A6 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 007086AB push eax
    Push(c, c.ecx);  // 007086AC push ecx
    c.eax = c.esp;  // 007086AD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007086AF mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 007086B3 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x007086BA);  // 007086B5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007086BA add esp, 0x08
    goto loc_00708530;  // 007086BD jmp 0x00708530
}

// BroLvl_mons1_EndOn_ScrEnt_GetTarget_targetname (0070F2C0): calls the script interface's Scr_EndOn, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x7C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_EndOn_ScrEnt_GetTarget_targetname(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0070F2C0 push ebp
    c.ebp = c.esp;  // 0070F2C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070F2C3 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0070F2C6 push 0xFFFFFFFF
    Push(c, 0x362A2Au);  // 0070F2C8 push 0x362A2A
    c.eax = R32(c.fs_base);  // 0070F2CD mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0070F2D3 push eax
    W32(c.fs_base, c.esp);  // 0070F2D4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0070F2DB sub esp, 0x58
    c.eax = R32(0x921FDCu);  // 0070F2DE mov eax, [0x00921FDC]
    ua = c.eax;
    Push(c, c.ebx);  // 0070F2E5 push ebx
    Push(c, c.esi);  // 0070F2E6 push esi
    Push(c, c.edi);  // 0070F2E7 push edi
    if (ua != 0) {  // 0070F2E8 jz 0x0070F2EF
        c.eax = c.eax + 0x4u;  // 0070F2EA add eax, 0x04
        goto loc_0070F2F1;  // 0070F2ED jmp 0x0070F2F1
    }
    c.eax = 0u;  // 0070F2EF xor eax, eax
loc_0070F2F1:
    c.ecx = R32(c.ebp + 0xCu);  // 0070F2F1 mov ecx, [ebp+0x0C]
    c.eax = R32(c.eax);  // 0070F2F4 mov eax, [eax]
    Push(c, c.ecx);  // 0070F2F6 push ecx
    Push(c, c.eax);  // 0070F2F7 push eax
    CallAt(c, R32(0x922188u), 0x0070F2FE);  // 0070F2F8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0070F2FE add esp, 0x08
    Push(c, 0x82DDA8u);  // 0070F301 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0070F306 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0070F30F);  // 0070F30A call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0070F30F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070F313 push edx
    c.ecx = c.ebp + 0x8u;  // 0070F314 lea ecx, [ebp+0x08]
    W32(c.esp + 0x70u, 0x0u);  // 0070F317 mov dword ptr [esp+0x70], 0x00
    CallAt(c, 0x00119E50, 0x0070F324);  // 0070F31F call 0x00119E50
    Push(c, 0x0u);  // 0070F324 push 0x00
    Push(c, 0x0u);  // 0070F326 push 0x00
    c.ecx = c.esp + 0x18u;  // 0070F328 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070F32C push ecx
    Push(c, c.eax);  // 0070F32D push eax
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0070F32E mov byte ptr [esp+0x7C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0070F339);  // 0070F333 call [0x009221CC]
    c.esi = c.eax;  // 0070F339 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0070F33B add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0070F341 jnz 0x0070F345
        c.esi = 0u;  // 0070F343 xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 0070F345 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 0070F349 mov byte ptr [esp+0x6C], 0x00
    CallAt(c, 0x0011D640, 0x0070F353);  // 0070F34E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0070F353 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0070F357 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0070F364);  // 0070F35F call 0x0011D640
    c.ebx = R32(c.ebp + 0x8u);  // 0070F364 mov ebx, [ebp+0x08]
    W32(c.esp + 0x18u, 0x5E5A79B1u);  // 0070F367 mov dword ptr [esp+0x18], 0x5E5A79B1
    W32(c.esp + 0x14u, 0xC51654C0u);  // 0070F36F mov dword ptr [esp+0x14], 0xC51654C0
    goto loc_0070F380;  // 0070F377 jmp 0x0070F380
loc_0070F380:
    c.ecx = R32(0x921FDCu);  // 0070F380 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 0070F386 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070F38A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070F38B add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0070F396);  // 0070F391 call 0x004641E0
    c.edi = c.eax;  // 0070F396 mov edi, eax
    c.eax = c.esp + 0x18u;  // 0070F398 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070F39C push eax
    c.ecx = c.esp + 0x14u;  // 0070F39D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070F3A1 push ecx
    c.ecx = c.edi;  // 0070F3A2 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0070F3A9);  // 0070F3A4 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0070F3A9 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0070F3AC mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0070F3B2 jnz 0x0070F3DB
        c.edx = c.esp + 0x20u;  // 0070F3B4 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0070F3B8 push edx
        c.eax = c.esp + 0x2Cu;  // 0070F3B9 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0070F3BD push eax
        c.ecx = c.edi;  // 0070F3BE mov ecx, edi
        W32(c.esp + 0x28u, 0x5E5A79B1u);  // 0070F3C0 mov dword ptr [esp+0x28], 0x5E5A79B1
        W32(c.esp + 0x2Cu, 0x0u);  // 0070F3C8 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x0070F3D5);  // 0070F3D0 call 0x004608A0
        c.eax = R32(c.eax);  // 0070F3D5 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0070F3D7 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0070F3DB mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x48u;  // 0070F3DE lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0070F3E2 push esi
    Push(c, c.ecx);  // 0070F3E3 push ecx
    CallAt(c, R32(0x922AC0u), 0x0070F3EA);  // 0070F3E4 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0070F3EA mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0070F3EC mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0070F3F0 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0070F3F3 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0070F3F7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 0070F3FA lea eax, [esp+0x5C]
    Push(c, c.esi);  // 0070F3FE push esi
    Push(c, c.eax);  // 0070F3FF push eax
    W32(c.esp + 0x48u, c.edx);  // 0070F400 mov [esp+0x48], edx
    CallAt(c, R32(0x922AB8u), 0x0070F40A);  // 0070F404 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0070F40A mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0070F40C mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0070F410 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0070F413 push edi
    W32(c.esp + 0x54u, c.edx);  // 0070F414 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0070F418 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 0070F41B lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0070F41F push ecx
    c.edx = c.esp + 0x54u;  // 0070F420 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0070F424 push edx
    Push(c, 0x54E3B2B6u);  // 0070F425 push 0x54E3B2B6
    Push(c, c.ebx);  // 0070F42A push ebx
    W32(c.esp + 0x68u, c.eax);  // 0070F42B mov [esp+0x68], eax
    CallAt(c, R32(0x9224C0u), 0x0070F435);  // 0070F42F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0070F435 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0070F438 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0070F43D push eax
    Push(c, c.ecx);  // 0070F43E push ecx
    c.eax = c.esp;  // 0070F43F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0070F441 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0070F445 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0070F44C);  // 0070F447 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0070F44C add esp, 0x08
    goto loc_0070F380;  // 0070F44F jmp 0x0070F380
}

// BroLvl_mons1_EndOnString_ScrIface_Jump9E8_death (0071A450): calls Scr_EndOnString ("death"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTill
void BroLvl_mons1_EndOnString_ScrIface_Jump9E8_death(X86Context& c) {
    Push(c, c.ebp);  // 0071A450 push ebp
    c.ebp = c.esp;  // 0071A451 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0071A453 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x1Cu;  // 0071A456 sub esp, 0x1C
    Push(c, c.ebx);  // 0071A459 push ebx
    Push(c, c.esi);  // 0071A45A push esi
    Push(c, c.edi);  // 0071A45B push edi
    c.edi = R32(c.ebp + 0x8u);  // 0071A45C mov edi, [ebp+0x08]
    Push(c, 0x831F60u);  // 0071A45F push 0x831F60
    Push(c, c.ecx);  // 0071A464 push ecx
    c.eax = c.esp;  // 0071A465 mov eax, esp
    W32(c.eax, c.edi);  // 0071A467 mov [eax], edi
    CallAt(c, 0x0011D930, 0x0071A46E);  // 0071A469 call 0x0011D930
    Push(c, c.edi);  // 0071A46E push edi
    CallAt(c, 0x0011DB20, 0x0071A474);  // 0071A46F call 0x0011DB20
    c.esi = c.eax;  // 0071A474 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0071A476 add esp, 0x0C
    if (c.esi == 0) {  // 0071A47B jnz 0x0071A482
        c.esi = 0x922E94u;  // 0071A47D mov esi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 0071A482 push 0x4FCF92F3
    c.ecx = c.esi;  // 0071A487 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071A48E);  // 0071A489 call 0x0011DB70
    if (c.eax == 0) {  // 0071A490 jnz 0x0071A49F
        Push(c, c.eax);  // 0071A492 push eax
        Push(c, 0x4FCF92F3u);  // 0071A493 push 0x4FCF92F3
        c.ecx = c.esi;  // 0071A498 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071A49F);  // 0071A49A call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0071A49F mov eax, [eax]
    Push(c, c.eax);  // 0071A4A1 push eax
    CallAt(c, R32(0x9221A0u), 0x0071A4A8);  // 0071A4A2 call [0x009221A0]
    Push(c, c.edi);  // 0071A4A8 push edi
    CallAt(c, 0x0011DB20, 0x0071A4AE);  // 0071A4A9 call 0x0011DB20
    c.esi = c.eax;  // 0071A4AE mov esi, eax
    c.esp = c.esp + 0x8u;  // 0071A4B0 add esp, 0x08
    if (c.esi == 0) {  // 0071A4B5 jnz 0x0071A4BC
        c.esi = 0x922E94u;  // 0071A4B7 mov esi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 0071A4BC push 0xB8B83CDC
    c.ecx = c.esi;  // 0071A4C1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071A4C8);  // 0071A4C3 call 0x0011DB70
    if (c.eax == 0) {  // 0071A4CA jnz 0x0071A4D9
        Push(c, c.eax);  // 0071A4CC push eax
        Push(c, 0xB8B83CDCu);  // 0071A4CD push 0xB8B83CDC
        c.ecx = c.esi;  // 0071A4D2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071A4D9);  // 0071A4D4 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0071A4D9 mov eax, [eax]
    Push(c, c.eax);  // 0071A4DB push eax
    CallAt(c, R32(0x9221A0u), 0x0071A4E2);  // 0071A4DC call [0x009221A0]
    Push(c, c.edi);  // 0071A4E2 push edi
    CallAt(c, 0x0011DB20, 0x0071A4E8);  // 0071A4E3 call 0x0011DB20
    c.esi = c.eax;  // 0071A4E8 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0071A4EA add esp, 0x08
    if (c.esi == 0) {  // 0071A4EF jnz 0x0071A4F6
        c.esi = 0x922E94u;  // 0071A4F1 mov esi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 0071A4F6 push 0x4FCF92F3
    c.ecx = c.esi;  // 0071A4FB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071A502);  // 0071A4FD call 0x0011DB70
    c.ebx = c.eax;  // 0071A502 mov ebx, eax
    if (c.ebx == 0) {  // 0071A506 jnz 0x0071A517
        Push(c, c.eax);  // 0071A508 push eax
        Push(c, 0x4FCF92F3u);  // 0071A509 push 0x4FCF92F3
        c.ecx = c.esi;  // 0071A50E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071A515);  // 0071A510 call 0x0011EA10
        c.ebx = c.eax;  // 0071A515 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0071A51D);  // 0071A517 call [0x0092219C]
    Push(c, c.edi);  // 0071A51D push edi
    W32(c.ebx, c.eax);  // 0071A51E mov [ebx], eax
    CallAt(c, 0x0011DB20, 0x0071A525);  // 0071A520 call 0x0011DB20
    c.esi = c.eax;  // 0071A525 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0071A527 add esp, 0x04
    if (c.esi == 0) {  // 0071A52C jnz 0x0071A533
        c.esi = 0x922E94u;  // 0071A52E mov esi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 0071A533 push 0xB8B83CDC
    c.ecx = c.esi;  // 0071A538 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071A53F);  // 0071A53A call 0x0011DB70
    c.ebx = c.eax;  // 0071A53F mov ebx, eax
    if (c.ebx == 0) {  // 0071A543 jnz 0x0071A554
        Push(c, c.eax);  // 0071A545 push eax
        Push(c, 0xB8B83CDCu);  // 0071A546 push 0xB8B83CDC
        c.ecx = c.esi;  // 0071A54B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071A552);  // 0071A54D call 0x0011EA10
        c.ebx = c.eax;  // 0071A552 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0071A55A);  // 0071A554 call [0x0092219C]
    W32(c.ebx, c.eax);  // 0071A55A mov [ebx], eax
    W32(c.esp + 0x14u, 0x351DE5u);  // 0071A55C mov dword ptr [esp+0x14], 0x351DE5
    W32(c.esp + 0x10u, 0x778D80Bu);  // 0071A564 mov dword ptr [esp+0x10], 0x778D80B
    c.ebx = 0x83C3B286u;  // 0071A56C mov ebx, 0x83C3B286
loc_0071A571:
    c.ecx = R32(0x921FDCu);  // 0071A571 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x10u;  // 0071A577 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071A57B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0071A57C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0071A587);  // 0071A582 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0071A587 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071A58B push ecx
    c.esi = c.eax;  // 0071A58C mov esi, eax
    c.edx = c.esp + 0x10u;  // 0071A58E lea edx, [esp+0x10]
    Push(c, c.edx);  // 0071A592 push edx
    c.ecx = c.esi;  // 0071A593 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0071A59A);  // 0071A595 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0071A59A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0071A59D mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0071A5A3 jnz 0x0071A5CC
        c.eax = c.esp + 0x18u;  // 0071A5A5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0071A5A9 push eax
        c.ecx = c.esp + 0x24u;  // 0071A5AA lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0071A5AE push ecx
        c.ecx = c.esi;  // 0071A5AF mov ecx, esi
        W32(c.esp + 0x20u, 0x351DE5u);  // 0071A5B1 mov dword ptr [esp+0x20], 0x351DE5
        W32(c.esp + 0x24u, 0x0u);  // 0071A5B9 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0071A5C6);  // 0071A5C1 call 0x004608A0
        c.eax = R32(c.eax);  // 0071A5C6 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0071A5C8 mov [esp+0x0C], eax
    }
    c.edx = R32(0x8CB810u);  // 0071A5CC mov edx, [0x008CB810]
    c.eax = R32(c.eax + 0xCu);  // 0071A5D2 mov eax, [eax+0x0C]
    Push(c, 0x1u);  // 0071A5D5 push 0x01
    Push(c, 0x3F800000u);  // 0071A5D7 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0071A5DC push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 0071A5E1 push 0x3F800000
    Push(c, c.edx);  // 0071A5E6 push edx
    Push(c, c.eax);  // 0071A5E7 push eax
    Push(c, 0x83C3B286u);  // 0071A5E8 push 0x83C3B286
    Push(c, c.edi);  // 0071A5ED push edi
    CallAt(c, R32(0x9225E4u), 0x0071A5F4);  // 0071A5EE call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 0071A5F4 add esp, 0x20
    Push(c, c.ebx);  // 0071A5F7 push ebx
    Push(c, c.ecx);  // 0071A5F8 push ecx
    c.eax = c.esp;  // 0071A5F9 mov eax, esp
    W32(c.eax, c.edi);  // 0071A5FB mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071A602);  // 0071A5FD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0071A602 add esp, 0x08
    goto loc_0071A571;  // 0071A605 jmp 0x0071A571
}

// BroLvl_mons1_EndOn_EntFlagD4D42A1D (0071D910): calls the script interface's Scr_EndOn (3 times), BroLvl_mons1_EntFlagD4D42A1D, ScrField_D4D42A1D_MONS1, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, BroLvl_mons1_MuzzleFlashShot, Scr_Wait, the script interface's ScrEnt_SetHealth, 0x70F030, Scr_WaitTillTimeout, the script interface's GScr_IsAlive (notify hashes 0xA79D83C5, 0xBC55CF1E, 0x3F800000, 0x3FC00000)
void BroLvl_mons1_EndOn_EntFlagD4D42A1D(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 0071D910 sub esp, 0x1C
    Push(c, c.ebx);  // 0071D913 push ebx
    Push(c, c.ebp);  // 0071D914 push ebp
    Push(c, c.esi);  // 0071D915 push esi
    Push(c, c.edi);  // 0071D916 push edi
    c.edi = R32(c.esp + 0x30u);  // 0071D917 mov edi, [esp+0x30]
    Push(c, 0x6730AE8u);  // 0071D91B push 0x6730AE8
    Push(c, c.edi);  // 0071D920 push edi
    CallAt(c, R32(0x922188u), 0x0071D927);  // 0071D921 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 0071D927 push 0xA79D83C5
    Push(c, c.edi);  // 0071D92C push edi
    CallAt(c, R32(0x922188u), 0x0071D933);  // 0071D92D call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 0071D933 push 0xBC55CF1E
    Push(c, c.edi);  // 0071D938 push edi
    CallAt(c, R32(0x922188u), 0x0071D93F);  // 0071D939 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 0071D93F add esp, 0x14
    c.eax = c.esp;  // 0071D942 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0071D944 mov [esp+0x34], esp
    c.esi = c.esp + 0x34u;  // 0071D948 lea esi, [esp+0x34]
    W32(c.eax, c.edi);  // 0071D94C mov [eax], edi
    CallAt(c, 0x006DFFE0, 0x0071D953);  // 0071D94E call 0x006DFFE0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0071D953 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0071D955 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0071D982;  // 0071D95A jz 0x0071D982
    Push(c, c.ecx);  // 0071D95C push ecx
    c.eax = c.esp;  // 0071D95D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0071D95F mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0071D963 mov [eax], edi
    CallAt(c, 0x006DFF90, 0x0071D96A);  // 0071D965 call 0x006DFF90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071D96A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0071D96C add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0071D982;  // 0071D971 jz 0x0071D982
    Push(c, 0xA79D83C5u);  // 0071D973 push 0xA79D83C5
    Push(c, c.edi);  // 0071D978 push edi
    CallAt(c, R32(0x9221A4u), 0x0071D97F);  // 0071D979 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0071D97F add esp, 0x08
loc_0071D982:
    c.xmm[0] = X86Xmm{};  // 0071D982 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83ECD8u));  // 0071D985 movss xmm1, dword ptr [0x0083ECD8]
    c.esi = R32(c.esp + 0x34u);  // 0071D98D mov esi, [esp+0x34]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0071D991 movss [esp+0x14], xmm0
    c.ebp = R32(c.esp + 0x14u);  // 0071D997 mov ebp, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0071D99B movss [esp+0x18], xmm0
    c.ebx = R32(c.esp + 0x18u);  // 0071D9A1 mov ebx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0071D9A5 movss [esp+0x1C], xmm1
    goto loc_0071D9B0;  // 0071D9AB jmp 0x0071D9B0
loc_0071D9AD:
    c.xmm[0] = X86Xmm{};  // 0071D9AD xorps xmm0, xmm0
loc_0071D9B0:
    c.eax = c.esp + 0x20u;  // 0071D9B0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071D9B4 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071D9B5 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071D9BB movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0071D9C1 movss xmm0, dword ptr [0x0083ECD8]
    Push(c, c.esi);  // 0071D9C9 push esi
    Push(c, c.edi);  // 0071D9CA push edi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071D9CB movss [esp+0x34], xmm0
    CallAt(c, R32(0x9228CCu), 0x0071D9D7);  // 0071D9D1 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 0071D9D7 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 0071D9DA mov eax, 0x3D70A110
    Push(c, c.eax);  // 0071D9DF push eax
    Push(c, c.ecx);  // 0071D9E0 push ecx
    c.eax = c.esp;  // 0071D9E1 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0071D9E3 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0071D9E7 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071D9EE);  // 0071D9E9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0071D9EE add esp, 0x08
loc_0071D9F1:
    c.edx = R32(c.esp + 0x1Cu);  // 0071D9F1 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 0071D9F5 sub esp, 0x0C
    c.ecx = c.esp;  // 0071D9F8 mov ecx, esp
    W32(c.ecx, c.ebp);  // 0071D9FA mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebx);  // 0071D9FC mov [ecx+0x04], ebx
    Push(c, c.ecx);  // 0071D9FF push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0071DA00 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 0071DA03 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0071DA05 mov [esp+0x44], esp
    Push(c, 0x922E90u);  // 0071DA09 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0071DA13);  // 0071DA0E call 0x0011D5E0
    Push(c, c.ecx);  // 0071DA13 push ecx
    c.eax = c.esp;  // 0071DA14 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0071DA16 mov [esp+0x48], esp
    Push(c, c.ecx);  // 0071DA1A push ecx
    W32(c.eax, c.esi);  // 0071DA1B mov [eax], esi
    c.eax = c.esp;  // 0071DA1D mov eax, esp
    W32(c.eax, c.edi);  // 0071DA1F mov [eax], edi
    c.eax = c.esp + 0x48u;  // 0071DA21 lea eax, [esp+0x48]
    W32(c.esp + 0x4Cu, c.esp);  // 0071DA25 mov [esp+0x4C], esp
    Push(c, c.eax);  // 0071DA29 push eax
    CallAt(c, 0x006DB030, 0x0071DA2F);  // 0071DA2A call 0x006DB030
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071DA2F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 0071DA31 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 0071DA36 jnz 0x0071DA47
        Push(c, 0x3F800000u);  // 0071DA38 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0071DA42);  // 0071DA3D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0071DA42 add esp, 0x04
        goto loc_0071D9F1;  // 0071DA45 jmp 0x0071D9F1
    }
    Push(c, 0x1u);  // 0071DA47 push 0x01
    Push(c, c.esi);  // 0071DA49 push esi
    CallAt(c, R32(0x922B94u), 0x0071DA50);  // 0071DA4A call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 0071DA50 add esp, 0x04
    c.eax = c.esp;  // 0071DA53 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0071DA55 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0071DA59 push ecx
    W32(c.eax, c.esi);  // 0071DA5A mov [eax], esi
    c.eax = c.esp;  // 0071DA5C mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 0071DA5E lea ecx, [esp+0x3C]
    W32(c.esp + 0x18u, c.esp);  // 0071DA62 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0071DA66 push ecx
    W32(c.eax, c.edi);  // 0071DA67 mov [eax], edi
    CallAt(c, 0x0070F030, 0x0071DA6E);  // 0071DA69 call 0x0070F030
    c.esp = c.esp + 0xCu;  // 0071DA6E add esp, 0x0C
    Push(c, 0x3FC00000u);  // 0071DA71 push 0x3FC00000
    c.eax = 0x6EE43305u;  // 0071DA76 mov eax, 0x6EE43305
    Push(c, c.eax);  // 0071DA7B push eax
    Push(c, c.ecx);  // 0071DA7C push ecx
    c.eax = c.esp;  // 0071DA7D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0071DA7F mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 0071DA83 mov [eax], edi
    CallAt(c, 0x0011E5E0, 0x0071DA8A);  // 0071DA85 call 0x0011E5E0
    Push(c, c.esi);  // 0071DA8A push esi
    CallAt(c, R32(0x922210u), 0x0071DA91);  // 0071DA8B call [0x00922210]
    c.esp = c.esp + 0x10u;  // 0071DA91 add esp, 0x10
    if (c.eax != 0) goto loc_0071D9AD;  // 0071DA96 jnz 0x0071D9AD
    c.edi = Pop(c);  // 0071DA9C pop edi
    c.esi = Pop(c);  // 0071DA9D pop esi
    c.ebp = Pop(c);  // 0071DA9E pop ebp
    c.ebx = Pop(c);  // 0071DA9F pop ebx
    c.esp = c.esp + 0x1Cu;  // 0071DAA0 add esp, 0x1C
    return Ret(c);  // 0071DAA3 ret
}

// BroLvl_mons1_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_mount_done (00722880): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrSentient_SetFloat_18, BroLvl_mons1_JeepMountGuys, Scr_HashName ("mount_done"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xC54429A9, 0x54E3B2B6, 0x40800000); in an SEH frame, its script strings released
void BroLvl_mons1_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_mount_done(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00722880 push 0xFFFFFFFF
    Push(c, 0x363D77u);  // 00722882 push 0x363D77
    c.eax = R32(c.fs_base);  // 00722887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072288D push eax
    W32(c.fs_base, c.esp);  // 0072288E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00722895 sub esp, 0x38
    Push(c, c.esi);  // 00722898 push esi
    Push(c, c.edi);  // 00722899 push edi
    c.eax = R32(0x921FDCu);  // 0072289A mov eax, [0x00921FDC]
    W32(c.eax + 0x934u, R32(c.eax + 0x934u) + 1u);  // 0072289F inc [eax+0x934]
    c.ecx = R32(0x921FDCu);  // 007228A5 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x8u;  // 007228AB lea eax, [esp+0x08]
    c.edi = 0x7E3EFF51u;  // 007228AF mov edi, 0x7E3EFF51
    Push(c, c.eax);  // 007228B4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 007228B5 add ecx, 0x19C
    W32(c.esp + 0x4Cu, 0x0u);  // 007228BB mov dword ptr [esp+0x4C], 0x00
    W32(c.esp + 0x14u, c.edi);  // 007228C3 mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0xC54429A9u);  // 007228C7 mov dword ptr [esp+0x0C], 0xC54429A9
    CallAt(c, 0x004641E0, 0x007228D4);  // 007228CF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 007228D4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007228D8 push ecx
    c.esi = c.eax;  // 007228D9 mov esi, eax
    c.edx = c.esp + 0xCu;  // 007228DB lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007228DF push edx
    c.ecx = c.esi;  // 007228E0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x007228E7);  // 007228E2 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 007228E7 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 007228EA mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 007228F0 jnz 0x00722911
        c.eax = c.esp + 0x10u;  // 007228F2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 007228F6 push eax
        c.ecx = c.esp + 0xCu;  // 007228F7 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 007228FB push ecx
        c.ecx = c.esi;  // 007228FC mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 007228FE mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00722902 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0072290F);  // 0072290A call 0x004608A0
        c.eax = R32(c.eax);  // 0072290F mov eax, [eax]
    }
    c.esi = R32(c.esp + 0x54u);  // 00722911 mov esi, [esp+0x54]
    c.edi = R32(c.eax + 0xCu);  // 00722915 mov edi, [eax+0x0C]
    c.edx = c.esp + 0x10u;  // 00722918 lea edx, [esp+0x10]
    Push(c, c.esi);  // 0072291C push esi
    Push(c, c.edx);  // 0072291D push edx
    CallAt(c, R32(0x922BA0u), 0x00722924);  // 0072291E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00722924 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00722926 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072292A mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0072292D mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00722931 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 00722934 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00722938 push esi
    Push(c, c.ecx);  // 00722939 push ecx
    W32(c.esp + 0x34u, c.eax);  // 0072293A mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x00722944);  // 0072293E call [0x00922B20]
    c.edx = R32(c.eax);  // 00722944 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00722946 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0072294A mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0072294D mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00722951 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00722954 push edi
    c.eax = c.esp + 0x30u;  // 00722955 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00722959 push eax
    c.ecx = c.esp + 0x40u;  // 0072295A lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0072295E push ecx
    Push(c, 0x54E3B2B6u);  // 0072295F push 0x54E3B2B6
    Push(c, c.esi);  // 00722964 push esi
    W32(c.esp + 0x54u, c.edx);  // 00722965 mov [esp+0x54], edx
    CallAt(c, R32(0x9224C0u), 0x0072296F);  // 00722969 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0072296F add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 00722972 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00722977 push eax
    Push(c, c.ecx);  // 00722978 push ecx
    c.eax = c.esp;  // 00722979 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0072297B mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 0072297F mov [eax], esi
    CallAt(c, 0x0011E570, 0x00722986);  // 00722981 call 0x0011E570
    Push(c, 0x40800000u);  // 00722986 push 0x40800000
    Push(c, c.esi);  // 0072298B push esi
    CallAt(c, R32(0x922DF4u), 0x00722992);  // 0072298C call [0x00922DF4]
    c.esp = c.esp + 0xCu;  // 00722992 add esp, 0x0C
    c.edx = c.esp + 0x60u;  // 00722995 lea edx, [esp+0x60]
    c.ecx = c.esp;  // 00722999 mov ecx, esp
    W32(c.esp + 0x58u, c.esp);  // 0072299B mov [esp+0x58], esp
    Push(c, c.edx);  // 0072299F push edx
    CallAt(c, 0x0011D5E0, 0x007229A5);  // 007229A0 call 0x0011D5E0
    Push(c, c.ecx);  // 007229A5 push ecx
    c.ecx = R32(c.esp + 0x60u);  // 007229A6 mov ecx, [esp+0x60]
    c.eax = c.esp;  // 007229AA mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 007229AC mov [esp+0x5C], esp
    Push(c, c.ecx);  // 007229B0 push ecx
    W32(c.eax, c.ecx);  // 007229B1 mov [eax], ecx
    c.eax = c.esp;  // 007229B3 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 007229B5 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 007229B9 mov [eax], esi
    CallAt(c, 0x00721D30, 0x007229C0);  // 007229BB call 0x00721D30
    c.eax = R32(0x921FDCu);  // 007229C0 mov eax, [0x00921FDC]
    c.edx = R32(c.eax + 0x934u);  // 007229C5 mov edx, [eax+0x934]
    c.esp = c.esp + 0xCu;  // 007229CB add esp, 0x0C
    c.edx = c.edx - 1u;  // 007229CE dec edx
    W32(c.eax + 0x934u, c.edx);  // 007229CF mov [eax+0x934], edx
    c.eax = R32(0x921FDCu);  // 007229D5 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x934u);  // 007229DA mov ecx, [eax+0x934]
    if (c.ecx == 0) {  // 007229E2 jnz 0x00722A05
        c.edx = c.esp + 0x54u;  // 007229E4 lea edx, [esp+0x54]
        Push(c, 0x81CB44u);  // 007229E8 push 0x81CB44
        Push(c, c.edx);  // 007229ED push edx
        c.esi = c.eax + 0x4u;  // 007229EE lea esi, [eax+0x04]
        CallAt(c, 0x0011D890, 0x007229F6);  // 007229F1 call 0x0011D890
        c.eax = R32(c.eax);  // 007229F6 mov eax, [eax]
        c.esi = R32(c.esi);  // 007229F8 mov esi, [esi]
        Push(c, c.eax);  // 007229FA push eax
        Push(c, c.esi);  // 007229FB push esi
        CallAt(c, R32(0x9221A4u), 0x00722A02);  // 007229FC call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 00722A02 add esp, 0x10
    }
    c.ecx = c.esp + 0x5Cu;  // 00722A05 lea ecx, [esp+0x5C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00722A09 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00722A16);  // 00722A11 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 00722A16 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00722A1A pop edi
    W32(c.fs_base, c.ecx);  // 00722A1B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00722A22 pop esi
    c.esp = c.esp + 0x44u;  // 00722A23 add esp, 0x44
    return Ret(c);  // 00722A26 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D2F60) { decomp::BroLvl_mons1_Event2Flybys_1(ctx); }
DECOMP_FUNC(006D32F0) { decomp::BroLvl_mons1_Event2Flybys_1_6D32F0(ctx); }
DECOMP_FUNC(006D3979) { decomp::BroLvl_mons1_Player_Call24EBF0_WaitFrames(ctx); }
DECOMP_FUNC(006D49D0) { decomp::BroLvl_mons1_Vehicle_GetSpeedMph_RandomFloat(ctx); }
DECOMP_FUNC(006D59C0) { decomp::BroLvl_mons1_EndOnString_ScrEnt_GetTarget_objective_12_complete(ctx); }
DECOMP_FUNC(006DC3C0) { decomp::BroLvl_mons1_StukaBombDrop_2(ctx); }
DECOMP_FUNC(006E3690) { decomp::BroLvl_mons1_MillTankDeath(ctx); }
DECOMP_FUNC(006E3BC9) { decomp::BroLvl_mons1_PlayerGetWeaponSlotWeapon_PlayerGetWeaponSlotAmmo_primary(ctx); }
DECOMP_FUNC(006EB620) { decomp::BroLvl_mons1_SniperAreaMood(ctx); }
DECOMP_FUNC(006ED8D0) { decomp::BroLvl_mons1_RandomFloatRange__ftol(ctx); }
DECOMP_FUNC(006F3ED0) { decomp::BroLvl_mons1_MortarRunMood(ctx); }
DECOMP_FUNC(006F43C0) { decomp::BroLvl_mons1_Event6MillDrones(ctx); }
DECOMP_FUNC(006FD305) { decomp::BroLvl_mons1_GetAngles_Ent_PlaySoundWithNotify_mf_20_mortar_w_effect(ctx); }
DECOMP_FUNC(006FFCC0) { decomp::BroLvl_mons1_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini_6FFCC0(ctx); }
DECOMP_FUNC(00705B10) { decomp::BroLvl_mons1_GetEntArray_StringMap_Index_PROLOGUE_461120_flak_burst(ctx); }
DECOMP_FUNC(00708500) { decomp::BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_tag_driver_708500(ctx); }
DECOMP_FUNC(0070F2C0) { decomp::BroLvl_mons1_EndOn_ScrEnt_GetTarget_targetname(ctx); }
DECOMP_FUNC(0071A450) { decomp::BroLvl_mons1_EndOnString_ScrIface_Jump9E8_death(ctx); }
DECOMP_FUNC(0071D910) { decomp::BroLvl_mons1_EndOn_EntFlagD4D42A1D(ctx); }
DECOMP_FUNC(00722880) { decomp::BroLvl_mons1_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_mount_done(ctx); }
