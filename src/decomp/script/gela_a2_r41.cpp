// script / GELA mission section, agent 2 round 41: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_gela_Event2LeftBunkerDrones (005CC960): calls Scr_Wait, the script interface's GScr_GetEntArray ("path_event02_left_bunker_drones"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_GELA ("drones_running"), Scr_Wait, Scr_GetEntArray ("pos_event02_mg_nest_fire"), DynArray_Resize ("artillery_generic"), the script interface's GScr_PlaySound, DynArray_Resize ("fire_fuel_win_50x0y_a"), DynArray_Resize4_PROLOGUE, the script interface's GScr_PlaySound, Scr_Wait, Scr_HashName ("event 2 mg B neutralized"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("stop event 2 bunker fire"), DynArray_Resize4_PROLOGUE, the script interface's GScr_FreeSound, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x40400000, 0x3DCCCCCD); threads of BroScr_DronePathSpawnLoopCall_6; in an SEH frame, its script strings released
void BroLvl_gela_Event2LeftBunkerDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CC960 push 0xFFFFFFFF
    Push(c, 0x34FF1Fu);  // 005CC962 push 0x34FF1F
    c.eax = R32(c.fs_base);  // 005CC967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CC96D push eax
    W32(c.fs_base, c.esp);  // 005CC96E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005CC975 sub esp, 0x38
    Push(c, c.ebx);  // 005CC978 push ebx
    Push(c, c.ebp);  // 005CC979 push ebp
    Push(c, c.esi);  // 005CC97A push esi
    Push(c, c.edi);  // 005CC97B push edi
    Push(c, 0x40400000u);  // 005CC97C push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005CC986);  // 005CC981 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CC986 add esp, 0x04
    Push(c, 0x80AA00u);  // 005CC989 push 0x80AA00
    c.ecx = c.esp + 0x18u;  // 005CC98E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CC997);  // 005CC992 call 0x0011EB50
    c.ebp = 0u;  // 005CC997 xor ebp, ebp
    Push(c, c.ebp);  // 005CC999 push ebp
    Push(c, c.ebp);  // 005CC99A push ebp
    Push(c, c.ebp);  // 005CC99B push ebp
    c.eax = c.esp + 0x20u;  // 005CC99C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005CC9A0 push 0xD786B4C
    Push(c, c.eax);  // 005CC9A5 push eax
    W32(c.esp + 0x64u, c.ebp);  // 005CC9A6 mov [esp+0x64], ebp
    CallAt(c, R32(0x9221C4u), 0x005CC9B0);  // 005CC9AA call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005CC9B0 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005CC9B3 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005CC9B6 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 005CC9BA mov [esp+0x20], eax
    W32(c.esp + 0x50u, c.edi);  // 005CC9BE mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x005CC9C7);  // 005CC9C2 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CC9C7 mov esi, [0x00921EBC]
    if (c.esi != c.ebp) {  // 005CC9CF jz 0x005CC9D6
        c.esi = c.esi + 0x4u;  // 005CC9D1 add esi, 0x04
        goto loc_005CC9D8;  // 005CC9D4 jmp 0x005CC9D8
    }
    c.esi = 0u;  // 005CC9D6 xor esi, esi
loc_005CC9D8:
    Push(c, 0x809394u);  // 005CC9D8 push 0x809394
    c.ecx = c.esp + 0x28u;  // 005CC9DD lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005CC9E6);  // 005CC9E1 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 005CC9E6 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.esp + 0x13u;  // 005CC9EE lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 005CC9F2 push ecx
    c.edx = c.esp + 0x1Cu;  // 005CC9F3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CC9F7 push edx
    c.ecx = c.esp + 0x1Cu;  // 005CC9F8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CC9FC push ecx
    c.edx = c.esp + 0x28u;  // 005CC9FD lea edx, [esp+0x28]
    Push(c, c.edx);  // 005CCA01 push edx
    Push(c, c.eax);  // 005CCA02 push eax
    c.eax = c.esp + 0x34u;  // 005CCA03 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005CCA07 push eax
    Push(c, c.ecx);  // 005CCA08 push ecx
    c.ecx = R32(c.esi);  // 005CCA09 mov ecx, [esi]
    c.eax = c.esp;  // 005CCA0B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005CCA0D mov [esp+0x44], esp
    Push(c, 0x172680u);  // 005CCA11 push 0x172680
    Push(c, c.ebp);  // 005CCA16 push ebp
    Push(c, c.ebp);  // 005CCA17 push ebp
    c.ebx = 0x1u;  // 005CCA18 mov ebx, 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005CCA1D movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005CCA23 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebp);  // 005CCA2B push ebp
    Push(c, c.ebp);  // 005CCA2C push ebp
    W32(c.esp + 0x80u, c.ebx);  // 005CCA2D mov [esp+0x80], ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 005CCA34 mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005CCA38 movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, 0xCu);  // 005CCA3E mov dword ptr [esp+0x4C], 0x0C
    W32(c.eax, c.ecx);  // 005CCA46 mov [eax], ecx
    CallAt(c, 0x00602510, 0x005CCA4D);  // 005CCA48 call 0x00602510
    c.esp = c.esp + 0x30u;  // 005CCA4D add esp, 0x30
    c.ecx = c.esp + 0x24u;  // 005CCA50 lea ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.edi);  // 005CCA54 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x005CCA5D);  // 005CCA58 call 0x0011D640
    Push(c, 0x40400000u);  // 005CCA5D push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005CCA67);  // 005CCA62 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CCA67 add esp, 0x04
    W32(c.esp + 0x30u, c.ebp);  // 005CCA6A mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 005CCA6E mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 005CCA72 mov [esp+0x38], ebp
    c.edi = 0u;  // 005CCA76 xor edi, edi
    W32(c.esp + 0x50u, 0x2u);  // 005CCA78 mov dword ptr [esp+0x50], 0x02
    W32(c.esp + 0x3Cu, c.ebp);  // 005CCA80 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 005CCA84 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.edi);  // 005CCA88 mov [esp+0x44], edi
    Push(c, 0x80A9E4u);  // 005CCA8C push 0x80A9E4
    c.ecx = c.esp + 0x18u;  // 005CCA91 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005CCA95 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x005CCA9F);  // 005CCA9A call 0x0011EB50
    Push(c, c.ebp);  // 005CCA9F push ebp
    c.edx = c.esp + 0x34u;  // 005CCAA0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 005CCAA4 push edx
    c.eax = 0xD786B4Cu;  // 005CCAA5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005CCAAA push eax
    c.eax = c.esp + 0x20u;  // 005CCAAB lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CCAAF push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 005CCAB0 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011F5D0, 0x005CCABA);  // 005CCAB5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CCABA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CCABD lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CCAC1 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CCACB);  // 005CCAC6 call 0x0011D640
    c.edx = R32(c.esp + 0x38u);  // 005CCACB mov edx, [esp+0x38]
    c.eax = 0u;  // 005CCACF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CCAD3 setnle al
    if (c.eax == c.ebp) goto loc_005CCBE5;  // 005CCAD8 jz 0x005CCBE5
    c.esi = c.ebx;  // 005CCADE mov esi, ebx
loc_005CCAE0:
    Push(c, 0x7F50F0u);  // 005CCAE0 push 0x7F50F0
    c.ecx = c.esp + 0x18u;  // 005CCAE5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CCAEE);  // 005CCAE9 call 0x0011EB50
    c.eax = R32(c.esp + 0x38u);  // 005CCAEE mov eax, [esp+0x38]
    c.ebp = c.esi - 0x1u;  // 005CCAF2 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 005CCAF7 mov byte ptr [esp+0x50], 0x05
    if (ua < ub) {  // 005CCAFC jnb 0x005CCB07
        c.ecx = R32(c.esp + 0x30u);  // 005CCAFE mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 005CCB02 lea eax, [edi+ecx*1]
        goto loc_005CCB1B;  // 005CCB05 jmp 0x005CCB1B
    }
    c.edx = c.esi + 0x3u;  // 005CCB07 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005CCB0A push edx
    Push(c, c.esi);  // 005CCB0B push esi
    c.ecx = c.esp + 0x38u;  // 005CCB0C lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005CCB15);  // 005CCB10 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 005CCB15 mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 005CCB19 add eax, edi
loc_005CCB1B:
    c.eax = R32(c.eax);  // 005CCB1B mov eax, [eax]
    Push(c, 0x0u);  // 005CCB1D push 0x00
    Push(c, 0x0u);  // 005CCB1F push 0x00
    Push(c, 0x0u);  // 005CCB21 push 0x00
    c.ecx = c.esp + 0x20u;  // 005CCB23 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CCB27 push ecx
    Push(c, c.eax);  // 005CCB28 push eax
    CallAt(c, R32(0x9221DCu), 0x005CCB2F);  // 005CCB29 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CCB2F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005CCB32 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CCB36 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CCB40);  // 005CCB3B call 0x0011D640
    Push(c, 0x80A9CCu);  // 005CCB40 push 0x80A9CC
    c.ecx = c.esp + 0x1Cu;  // 005CCB45 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CCB4E);  // 005CCB49 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x38u);
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 005CCB52 mov byte ptr [esp+0x50], 0x06
    if (ua < ub) {  // 005CCB57 jnb 0x005CCB62
        c.edx = R32(c.esp + 0x30u);  // 005CCB59 mov edx, [esp+0x30]
        c.eax = c.edi + c.edx * 1;  // 005CCB5D lea eax, [edi+edx*1]
        goto loc_005CCB77;  // 005CCB60 jmp 0x005CCB77
    }
    c.eax = c.esi + 0x3u;  // 005CCB62 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005CCB65 push eax
    Push(c, c.esi);  // 005CCB66 push esi
    c.ecx = c.esp + 0x38u;  // 005CCB67 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005CCB70);  // 005CCB6B call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 005CCB70 mov ecx, [esp+0x30]
    c.eax = c.edi + c.ecx * 1;  // 005CCB74 lea eax, [edi+ecx*1]
loc_005CCB77:
    c.ebx = R32(c.eax);  // 005CCB77 mov ebx, [eax]
    if (c.ebp < R32(c.esp + 0x44u)) {  // 005CCB7D jnb 0x005CCB88
        c.edx = R32(c.esp + 0x3Cu);  // 005CCB7F mov edx, [esp+0x3C]
        c.ebp = c.edi + c.edx * 1;  // 005CCB83 lea ebp, [edi+edx*1]
        goto loc_005CCB9D;  // 005CCB86 jmp 0x005CCB9D
    }
    c.eax = c.esi + 0x3u;  // 005CCB88 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005CCB8B push eax
    Push(c, c.esi);  // 005CCB8C push esi
    c.ecx = c.esp + 0x44u;  // 005CCB8D lea ecx, [esp+0x44]
    CallAt(c, 0x0045CAD0, 0x005CCB96);  // 005CCB91 call 0x0045CAD0
    c.ecx = R32(c.esp + 0x3Cu);  // 005CCB96 mov ecx, [esp+0x3C]
    c.ebp = c.edi + c.ecx * 1;  // 005CCB9A lea ebp, [edi+ecx*1]
loc_005CCB9D:
    Push(c, 0x0u);  // 005CCB9D push 0x00
    Push(c, 0x0u);  // 005CCB9F push 0x00
    Push(c, 0x0u);  // 005CCBA1 push 0x00
    c.edx = c.esp + 0x24u;  // 005CCBA3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005CCBA7 push edx
    Push(c, c.ebx);  // 005CCBA8 push ebx
    CallAt(c, R32(0x9221DCu), 0x005CCBAF);  // 005CCBA9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CCBAF add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005CCBB2 lea ecx, [esp+0x18]
    W32(c.ebp, c.eax);  // 005CCBB6 mov [ebp], eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CCBB9 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CCBC3);  // 005CCBBE call 0x0011D640
    c.edx = R32(c.esp + 0x38u);  // 005CCBC3 mov edx, [esp+0x38]
    c.esi = c.esi + 1u;  // 005CCBC7 inc esi
    c.ecx = 0u;  // 005CCBC8 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005CCBCA lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CCBCD add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 005CCBD2 setl cl
    c.eax = c.ecx;  // 005CCBD5 mov eax, ecx
    if (c.eax != 0) goto loc_005CCAE0;  // 005CCBD9 jnz 0x005CCAE0
    c.edi = R32(c.esp + 0x44u);  // 005CCBDF mov edi, [esp+0x44]
    c.ebp = 0u;  // 005CCBE3 xor ebp, ebp
loc_005CCBE5:
    Push(c, 0x3DCCCCCDu);  // 005CCBE5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005CCBEF);  // 005CCBEA call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005CCBEF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005CCBF4 add esp, 0x04
    if (c.eax != c.ebp) {  // 005CCBF9 jz 0x005CCC00
        c.esi = c.eax + 0x4u;  // 005CCBFB lea esi, [eax+0x04]
        goto loc_005CCC02;  // 005CCBFE jmp 0x005CCC02
    }
    c.esi = 0u;  // 005CCC00 xor esi, esi
loc_005CCC02:
    c.edx = c.esp + 0x2Cu;  // 005CCC02 lea edx, [esp+0x2C]
    Push(c, 0x80A9B0u);  // 005CCC06 push 0x80A9B0
    Push(c, c.edx);  // 005CCC0B push edx
    CallAt(c, 0x0011D890, 0x005CCC11);  // 005CCC0C call 0x0011D890
    c.eax = R32(c.eax);  // 005CCC11 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CCC13 mov ecx, [esi]
    Push(c, c.eax);  // 005CCC15 push eax
    Push(c, c.ecx);  // 005CCC16 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CCC1D);  // 005CCC17 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005CCC1D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005CCC22 add esp, 0x10
    if (c.eax != c.ebp) {  // 005CCC27 jz 0x005CCC2E
        c.ecx = c.eax + 0x4u;  // 005CCC29 lea ecx, [eax+0x04]
        goto loc_005CCC30;  // 005CCC2C jmp 0x005CCC30
    }
    c.ecx = 0u;  // 005CCC2E xor ecx, ecx
loc_005CCC30:
    Push(c, 0x80A994u);  // 005CCC30 push 0x80A994
    Push(c, c.ecx);  // 005CCC35 push ecx
    c.ecx = R32(c.ecx);  // 005CCC36 mov ecx, [ecx]
    c.eax = c.esp;  // 005CCC38 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005CCC3A mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005CCC3E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005CCC45);  // 005CCC40 call 0x0011E750
    c.eax = 0u;  // 005CCC45 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005CCC47 add esp, 0x08
    c.esi = 0u;  // 005CCC4A xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 005CCC4E setnle al
    if (c.eax == c.ebp) goto loc_005CCC8D;  // 005CCC53 jz 0x005CCC8D
loc_005CCC55:
    if (c.esi >= c.edi) {  // 005CCC57 jb 0x005CCC6E
        c.eax = c.esi + 0x1u;  // 005CCC59 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005CCC5C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005CCC5F push ecx
        Push(c, c.eax);  // 005CCC60 push eax
        c.ecx = c.esp + 0x44u;  // 005CCC61 lea ecx, [esp+0x44]
        CallAt(c, 0x0045CAD0, 0x005CCC6A);  // 005CCC65 call 0x0045CAD0
        c.edi = R32(c.esp + 0x44u);  // 005CCC6A mov edi, [esp+0x44]
    }
    c.edx = R32(c.esp + 0x3Cu);  // 005CCC6E mov edx, [esp+0x3C]
    c.eax = c.edx + c.esi * 4;  // 005CCC72 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005CCC75 mov eax, [eax]
    Push(c, c.eax);  // 005CCC77 push eax
    CallAt(c, R32(0x9221F4u), 0x005CCC7E);  // 005CCC78 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 005CCC7E add esp, 0x04
    c.esi = c.esi + 1u;  // 005CCC81 inc esi
    c.eax = 0u;  // 005CCC82 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005CCC86 setl al
    if (c.eax != c.ebp) goto loc_005CCC55;  // 005CCC8B jnz 0x005CCC55
loc_005CCC8D:
    c.eax = R32(c.esp + 0x3Cu);  // 005CCC8D mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 005CCC93 mov byte ptr [esp+0x50], 0x02
    if (ua != ub) {  // 005CCC98 jz 0x005CCCA3
        Push(c, c.eax);  // 005CCC9A push eax
        CallAt(c, 0x002F5E10, 0x005CCCA0);  // 005CCC9B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CCCA0 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 005CCCA3 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005CCCA9 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 005CCCB1 jz 0x005CCCBC
        Push(c, c.eax);  // 005CCCB3 push eax
        CallAt(c, 0x002F5E10, 0x005CCCB9);  // 005CCCB4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CCCB9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 005CCCBC mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 005CCCC0 pop edi
    c.esi = Pop(c);  // 005CCCC1 pop esi
    c.ebp = Pop(c);  // 005CCCC2 pop ebp
    W32(c.fs_base, c.ecx);  // 005CCCC3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CCCCA pop ebx
    c.esp = c.esp + 0x44u;  // 005CCCCB add esp, 0x44
    return Ret(c);  // 005CCCCE ret
}

// BroLvl_gela_Event6SideGuys (005CF8E0): calls Scr_WaitTill, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), the script interface's GScr_GetNode ("event6_side_guy1", "targetname", "node_event06_cover_1"), the script interface's GScr_SetGoalPosFromNode, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), the script interface's GScr_GetNode ("event6_side_guy2", "targetname", "node_event06_cover_2"), the script interface's GScr_SetGoalPosFromNode, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), the script interface's GScr_GetNode ("event6_side_guy3", "targetname", "node_event06_cover_3"), the script interface's GScr_SetGoalPosFromNode, Scr_StartThreadFunctor1; sets to 1 the bytes +0x0F, +0x0F, +0x0F of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event6SideGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CF8E0 push 0xFFFFFFFF
    Push(c, 0x3502BBu);  // 005CF8E2 push 0x3502BB
    c.eax = R32(c.fs_base);  // 005CF8E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CF8ED push eax
    W32(c.fs_base, c.esp);  // 005CF8EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005CF8F5 sub esp, 0x1C
    Push(c, c.ebx);  // 005CF8F8 push ebx
    Push(c, c.ebp);  // 005CF8F9 push ebp
    c.ebp = 0u;  // 005CF8FA xor ebp, ebp
    W32(c.esp + 0xCu, c.ebp);  // 005CF8FC mov [esp+0x0C], ebp
    c.eax = R32(0x921EBCu);  // 005CF900 mov eax, [0x00921EBC]
    ua = c.eax; ub = c.ebp;
    Push(c, c.edi);  // 005CF907 push edi
    if (ua != ub) {  // 005CF908 jz 0x005CF90F
        c.ecx = c.eax + 0x4u;  // 005CF90A lea ecx, [eax+0x04]
        goto loc_005CF911;  // 005CF90D jmp 0x005CF911
    }
    c.ecx = 0u;  // 005CF90F xor ecx, ecx
loc_005CF911:
    c.eax = 0xDDDFBE8Du;  // 005CF911 mov eax, 0xDDDFBE8D
    Push(c, c.eax);  // 005CF916 push eax
    Push(c, c.ecx);  // 005CF917 push ecx
    c.ecx = R32(c.ecx);  // 005CF918 mov ecx, [ecx]
    c.eax = c.esp;  // 005CF91A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CF91C mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005CF920 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CF927);  // 005CF922 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CF927 add esp, 0x08
    c.edx = c.esp + 0x14u;  // 005CF92A lea edx, [esp+0x14]
    Push(c, c.edx);  // 005CF92E push edx
    c.ecx = c.esp + 0x3Cu;  // 005CF92F lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A0D0, 0x005CF938);  // 005CF933 call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebp;
    c.ebx = 0x1u;  // 005CF93A mov ebx, 0x01
    W32(c.esp + 0x30u, c.ebp);  // 005CF93F mov [esp+0x30], ebp
    W32(c.esp + 0x10u, c.ebx);  // 005CF943 mov [esp+0x10], ebx
    if (ua != ub) {  // 005CF947 jz 0x005CF97B
        c.eax = c.esp + 0x18u;  // 005CF949 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005CF94D push eax
        c.ecx = c.esp + 0x3Cu;  // 005CF94E lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x005CF957);  // 005CF952 call 0x0011A0D0
        W32(c.esp + 0x30u, c.ebx);  // 005CF957 mov [esp+0x30], ebx
        Push(c, 0x80AFCCu);  // 005CF95B push 0x80AFCC
        c.ebx = 0x3u;  // 005CF960 mov ebx, 0x03
        Push(c, c.eax);  // 005CF965 push eax
        W32(c.esp + 0x18u, c.ebx);  // 005CF966 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x005CF96F);  // 005CF96A call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005CF96F add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 005CF974 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_005CF980;  // 005CF979 jnz 0x005CF980
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 005CF97B mov byte ptr [esp+0x0F], 0x00
loc_005CF980:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x30u, c.ebp);  // 005CF983 mov [esp+0x30], ebp
    if ((ua & ub) != 0) {  // 005CF987 jz 0x005CF999
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 005CF989 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x18u;  // 005CF98C lea ecx, [esp+0x18]
        W32(c.esp + 0x10u, c.ebx);  // 005CF990 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x005CF999);  // 005CF994 call 0x0011D640
    }
    c.edi = c.edi | 0xFFFFFFFFu;  // 005CF999 or edi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x30u, c.edi);  // 005CF99F mov [esp+0x30], edi
    if ((ua & ub) != 0) {  // 005CF9A3 jz 0x005CF9B1
        c.ecx = c.esp + 0x14u;  // 005CF9A5 lea ecx, [esp+0x14]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 005CF9A9 and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x005CF9B1);  // 005CF9AC call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 005CF9B1 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 005CF9B7 jz 0x005CFA47
        Push(c, 0x82DDA8u);  // 005CF9BD push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 005CF9C2 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005CF9CB);  // 005CF9C6 call 0x0011EB50
        Push(c, 0x80AFB4u);  // 005CF9CB push 0x80AFB4
        c.ecx = c.esp + 0x14u;  // 005CF9D0 lea ecx, [esp+0x14]
        W32(c.esp + 0x34u, 0x2u);  // 005CF9D4 mov dword ptr [esp+0x34], 0x02
        CallAt(c, 0x0011EB50, 0x005CF9E1);  // 005CF9DC call 0x0011EB50
        Push(c, c.ebp);  // 005CF9E1 push ebp
        Push(c, c.ebp);  // 005CF9E2 push ebp
        c.ecx = c.esp + 0x1Cu;  // 005CF9E3 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005CF9E7 push ecx
        c.edx = c.esp + 0x1Cu;  // 005CF9E8 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005CF9EC push edx
        W8(c.esp + 0x40u, uint8_t(0x3u));  // 005CF9ED mov byte ptr [esp+0x40], 0x03
        CallAt(c, R32(0x9221CCu), 0x005CF9F8);  // 005CF9F2 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005CF9F8 add esp, 0x10
        ua = c.eax; ub = c.edi;
        W32(c.esp + 0x18u, c.eax);  // 005CF9FD mov [esp+0x18], eax
        if (ua == ub) {  // 005CFA01 jnz 0x005CFA07
            W32(c.esp + 0x18u, c.ebp);  // 005CFA03 mov [esp+0x18], ebp
        }
        c.ecx = c.esp + 0x10u;  // 005CFA07 lea ecx, [esp+0x10]
        W8(c.esp + 0x30u, uint8_t(0x2u));  // 005CFA0B mov byte ptr [esp+0x30], 0x02
        CallAt(c, 0x0011D640, 0x005CFA15);  // 005CFA10 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 005CFA15 lea ecx, [esp+0x14]
        W32(c.esp + 0x30u, c.edi);  // 005CFA19 mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x005CFA22);  // 005CFA1D call 0x0011D640
        c.ecx = R32(c.esp + 0x38u);  // 005CFA22 mov ecx, [esp+0x38]
        c.eax = c.esp + 0x18u;  // 005CFA26 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005CFA2A push eax
        Push(c, c.ecx);  // 005CFA2B push ecx
        CallAt(c, R32(0x922688u), 0x005CFA32);  // 005CFA2C call [0x00922688]
        c.esp = c.esp + 0x8u;  // 005CFA32 add esp, 0x08
        c.ecx = R32(c.esp + 0x28u);  // 005CFA35 mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 005CFA39 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 005CFA40 pop edi
        c.ebp = Pop(c);  // 005CFA41 pop ebp
        c.ebx = Pop(c);  // 005CFA42 pop ebx
        c.esp = c.esp + 0x28u;  // 005CFA43 add esp, 0x28
        return Ret(c);  // 005CFA46 ret
    }
    c.edx = c.esp + 0x14u;  // 005CFA47 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005CFA4B push edx
    c.ecx = c.esp + 0x3Cu;  // 005CFA4C lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A0D0, 0x005CFA55);  // 005CFA50 call 0x0011A0D0
    c.ecx = R32(c.eax);  // 005CFA55 mov ecx, [eax]
    c.ebx = c.ebx | 0x4u;  // 005CFA57 or ebx, 0x04
    ua = c.ecx; ub = c.ebp;
    W32(c.esp + 0x30u, 0x4u);  // 005CFA5C mov dword ptr [esp+0x30], 0x04
    W32(c.esp + 0x10u, c.ebx);  // 005CFA64 mov [esp+0x10], ebx
    if (ua != ub) {  // 005CFA68 jz 0x005CFA9E
        c.eax = c.esp + 0x18u;  // 005CFA6A lea eax, [esp+0x18]
        Push(c, c.eax);  // 005CFA6E push eax
        c.ecx = c.esp + 0x3Cu;  // 005CFA6F lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x005CFA78);  // 005CFA73 call 0x0011A0D0
        Push(c, 0x80AFA0u);  // 005CFA78 push 0x80AFA0
        c.ebx = c.ebx | 0x8u;  // 005CFA7D or ebx, 0x08
        Push(c, c.eax);  // 005CFA80 push eax
        W32(c.esp + 0x38u, 0x5u);  // 005CFA81 mov dword ptr [esp+0x38], 0x05
        W32(c.esp + 0x18u, c.ebx);  // 005CFA89 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x005CFA92);  // 005CFA8D call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005CFA92 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 005CFA97 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_005CFAA3;  // 005CFA9C jnz 0x005CFAA3
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 005CFA9E mov byte ptr [esp+0x0F], 0x00
loc_005CFAA3:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x30u, 0x4u);  // 005CFAA6 mov dword ptr [esp+0x30], 0x04
    if ((ua & ub) != 0) {  // 005CFAAE jz 0x005CFAC0
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 005CFAB0 and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x18u;  // 005CFAB3 lea ecx, [esp+0x18]
        W32(c.esp + 0x10u, c.ebx);  // 005CFAB7 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x005CFAC0);  // 005CFABB call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x30u, c.edi);  // 005CFAC3 mov [esp+0x30], edi
    if ((ua & ub) != 0) {  // 005CFAC7 jz 0x005CFAD5
        c.ecx = c.esp + 0x14u;  // 005CFAC9 lea ecx, [esp+0x14]
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 005CFACD and ebx, 0xFFFFFFFB
        CallAt(c, 0x0011D640, 0x005CFAD5);  // 005CFAD0 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 005CFAD5 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 005CFADB jz 0x005CFB6B
        Push(c, 0x82DDA8u);  // 005CFAE1 push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 005CFAE6 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005CFAEF);  // 005CFAEA call 0x0011EB50
        c.ebx = 0x6u;  // 005CFAEF mov ebx, 0x06
        Push(c, 0x80AF88u);  // 005CFAF4 push 0x80AF88
        c.ecx = c.esp + 0x1Cu;  // 005CFAF9 lea ecx, [esp+0x1C]
        W32(c.esp + 0x34u, c.ebx);  // 005CFAFD mov [esp+0x34], ebx
        CallAt(c, 0x0011EB50, 0x005CFB06);  // 005CFB01 call 0x0011EB50
        Push(c, c.ebp);  // 005CFB06 push ebp
        Push(c, c.ebp);  // 005CFB07 push ebp
        c.ecx = c.esp + 0x1Cu;  // 005CFB08 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005CFB0C push ecx
        c.edx = c.esp + 0x24u;  // 005CFB0D lea edx, [esp+0x24]
        Push(c, c.edx);  // 005CFB11 push edx
        W8(c.esp + 0x40u, uint8_t(0x7u));  // 005CFB12 mov byte ptr [esp+0x40], 0x07
        CallAt(c, R32(0x9221CCu), 0x005CFB1D);  // 005CFB17 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005CFB1D add esp, 0x10
        ua = c.eax; ub = c.edi;
        W32(c.esp + 0x10u, c.eax);  // 005CFB22 mov [esp+0x10], eax
        if (ua == ub) {  // 005CFB26 jnz 0x005CFB2C
            W32(c.esp + 0x10u, c.ebp);  // 005CFB28 mov [esp+0x10], ebp
        }
        c.ecx = c.esp + 0x18u;  // 005CFB2C lea ecx, [esp+0x18]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005CFB30 mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x005CFB39);  // 005CFB34 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 005CFB39 lea ecx, [esp+0x14]
        W32(c.esp + 0x30u, c.edi);  // 005CFB3D mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x005CFB46);  // 005CFB41 call 0x0011D640
        c.ecx = R32(c.esp + 0x38u);  // 005CFB46 mov ecx, [esp+0x38]
        c.eax = c.esp + 0x10u;  // 005CFB4A lea eax, [esp+0x10]
        Push(c, c.eax);  // 005CFB4E push eax
        Push(c, c.ecx);  // 005CFB4F push ecx
        CallAt(c, R32(0x922688u), 0x005CFB56);  // 005CFB50 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 005CFB56 add esp, 0x08
        c.ecx = R32(c.esp + 0x28u);  // 005CFB59 mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 005CFB5D mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 005CFB64 pop edi
        c.ebp = Pop(c);  // 005CFB65 pop ebp
        c.ebx = Pop(c);  // 005CFB66 pop ebx
        c.esp = c.esp + 0x28u;  // 005CFB67 add esp, 0x28
        return Ret(c);  // 005CFB6A ret
    }
    c.edx = c.esp + 0x14u;  // 005CFB6B lea edx, [esp+0x14]
    Push(c, c.edx);  // 005CFB6F push edx
    c.ecx = c.esp + 0x3Cu;  // 005CFB70 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A0D0, 0x005CFB79);  // 005CFB74 call 0x0011A0D0
    c.ecx = R32(c.eax);  // 005CFB79 mov ecx, [eax]
    c.ebx = c.ebx | 0x10u;  // 005CFB7B or ebx, 0x10
    ua = c.ecx; ub = c.ebp;
    W32(c.esp + 0x30u, 0x8u);  // 005CFB80 mov dword ptr [esp+0x30], 0x08
    W32(c.esp + 0x10u, c.ebx);  // 005CFB88 mov [esp+0x10], ebx
    if (ua != ub) {  // 005CFB8C jz 0x005CFBC2
        c.eax = c.esp + 0x18u;  // 005CFB8E lea eax, [esp+0x18]
        Push(c, c.eax);  // 005CFB92 push eax
        c.ecx = c.esp + 0x3Cu;  // 005CFB93 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x005CFB9C);  // 005CFB97 call 0x0011A0D0
        Push(c, 0x80AF74u);  // 005CFB9C push 0x80AF74
        c.ebx = c.ebx | 0x20u;  // 005CFBA1 or ebx, 0x20
        Push(c, c.eax);  // 005CFBA4 push eax
        W32(c.esp + 0x38u, 0x9u);  // 005CFBA5 mov dword ptr [esp+0x38], 0x09
        W32(c.esp + 0x18u, c.ebx);  // 005CFBAD mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x005CFBB6);  // 005CFBB1 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005CFBB6 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 005CFBBB mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_005CFBC7;  // 005CFBC0 jnz 0x005CFBC7
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 005CFBC2 mov byte ptr [esp+0x0F], 0x00
loc_005CFBC7:
    ua = (c.ebx & 0xFF); ub = 0x20u;
    W32(c.esp + 0x30u, 0x8u);  // 005CFBCA mov dword ptr [esp+0x30], 0x08
    if ((ua & ub) != 0) {  // 005CFBD2 jz 0x005CFBE4
        c.ebx = c.ebx & 0xFFFFFFDFu;  // 005CFBD4 and ebx, 0xFFFFFFDF
        c.ecx = c.esp + 0x18u;  // 005CFBD7 lea ecx, [esp+0x18]
        W32(c.esp + 0x10u, c.ebx);  // 005CFBDB mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x005CFBE4);  // 005CFBDF call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.esp + 0x30u, c.edi);  // 005CFBE7 mov [esp+0x30], edi
    if ((ua & ub) != 0) {  // 005CFBEB jz 0x005CFBF6
        c.ecx = c.esp + 0x14u;  // 005CFBED lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x005CFBF6);  // 005CFBF1 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 005CFBF6 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) == 0) goto loc_005CFCA6;  // 005CFBFC jz 0x005CFCA6
    Push(c, 0x82DDA8u);  // 005CFC02 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 005CFC07 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005CFC10);  // 005CFC0B call 0x0011EB50
    c.ebx = 0xAu;  // 005CFC10 mov ebx, 0x0A
    Push(c, 0x80AF5Cu);  // 005CFC15 push 0x80AF5C
    c.ecx = c.esp + 0x20u;  // 005CFC1A lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.ebx);  // 005CFC1E mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x005CFC27);  // 005CFC22 call 0x0011EB50
    Push(c, c.ebp);  // 005CFC27 push ebp
    Push(c, c.ebp);  // 005CFC28 push ebp
    c.ecx = c.esp + 0x28u;  // 005CFC29 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005CFC2D push ecx
    c.edx = c.esp + 0x28u;  // 005CFC2E lea edx, [esp+0x28]
    Push(c, c.edx);  // 005CFC32 push edx
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 005CFC33 mov byte ptr [esp+0x40], 0x0B
    CallAt(c, R32(0x9221CCu), 0x005CFC3E);  // 005CFC38 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005CFC3E add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x24u, c.eax);  // 005CFC43 mov [esp+0x24], eax
    if (ua == ub) {  // 005CFC47 jnz 0x005CFC4D
        W32(c.esp + 0x24u, c.ebp);  // 005CFC49 mov [esp+0x24], ebp
    }
    c.ecx = c.esp + 0x1Cu;  // 005CFC4D lea ecx, [esp+0x1C]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005CFC51 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005CFC5A);  // 005CFC55 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005CFC5A lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.edi);  // 005CFC5E mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005CFC67);  // 005CFC62 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 005CFC67 mov ecx, [esp+0x38]
    c.eax = c.esp + 0x24u;  // 005CFC6B lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CFC6F push eax
    Push(c, c.ecx);  // 005CFC70 push ecx
    CallAt(c, R32(0x922688u), 0x005CFC77);  // 005CFC71 call [0x00922688]
    c.eax = R32(0x921EBCu);  // 005CFC77 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005CFC7C add esp, 0x08
    if (c.eax != c.ebp) {  // 005CFC81 jz 0x005CFC88
        c.eax = c.eax + 0x4u;  // 005CFC83 add eax, 0x04
        goto loc_005CFC8A;  // 005CFC86 jmp 0x005CFC8A
    }
    c.eax = 0u;  // 005CFC88 xor eax, eax
loc_005CFC8A:
    c.edx = R32(c.eax);  // 005CFC8A mov edx, [eax]
    Push(c, c.ecx);  // 005CFC8C push ecx
    c.ecx = c.esp;  // 005CFC8D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CFC8F mov [esp+0x1C], esp
    Push(c, 0x5C0450u);  // 005CFC93 push 0x5C0450
    Push(c, c.ebp);  // 005CFC98 push ebp
    Push(c, c.ebp);  // 005CFC99 push ebp
    Push(c, c.ebp);  // 005CFC9A push ebp
    Push(c, c.ebp);  // 005CFC9B push ebp
    W32(c.ecx, c.edx);  // 005CFC9C mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005CFCA3);  // 005CFC9E call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005CFCA3 add esp, 0x18
loc_005CFCA6:
    c.ecx = R32(c.esp + 0x28u);  // 005CFCA6 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005CFCAA pop edi
    c.ebp = Pop(c);  // 005CFCAB pop ebp
    W32(c.fs_base, c.ecx);  // 005CFCAC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CFCB3 pop ebx
    c.esp = c.esp + 0x28u;  // 005CFCB4 add esp, 0x28
    return Ret(c);  // 005CFCB7 ret
}

// BroLvl_gela_Event8TunnelRunBy (005D1490): calls BroLvl_gela_WaitTriggerOff ("trig_evnt08_before_tunnel"), Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, the script interface's GScr_SaveCheckpoint ("event08_town_entrance"), Scr_GetEntArray ("event8_tunnel_run_by_guys"), Scr_WaitFrames, DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0xDC2D68F1, 0x41A00000, 0x41100000); sets to 1 the bytes +0x89C, +0x34, +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event8TunnelRunBy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D1490 push 0xFFFFFFFF
    Push(c, 0x350535u);  // 005D1492 push 0x350535
    c.eax = R32(c.fs_base);  // 005D1497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D149D push eax
    W32(c.fs_base, c.esp);  // 005D149E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005D14A5 sub esp, 0x1C
    Push(c, c.ebx);  // 005D14A8 push ebx
    Push(c, c.ebp);  // 005D14A9 push ebp
    Push(c, c.esi);  // 005D14AA push esi
    Push(c, c.edi);  // 005D14AB push edi
    Push(c, c.ecx);  // 005D14AC push ecx
    c.ecx = c.esp;  // 005D14AD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D14AF mov [esp+0x14], esp
    Push(c, 0x80B2B8u);  // 005D14B3 push 0x80B2B8
    CallAt(c, 0x0011EB50, 0x005D14BD);  // 005D14B8 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D14C2);  // 005D14BD call 0x005BD600
    Push(c, 0x1u);  // 005D14C2 push 0x01
    CallAt(c, 0x0011E540, 0x005D14C9);  // 005D14C4 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005D14C9 mov eax, [0x00921EBC]
    c.ebp = 0u;  // 005D14CE xor ebp, ebp
    c.esp = c.esp + 0x8u;  // 005D14D0 add esp, 0x08
    if (c.eax != c.ebp) {  // 005D14D5 jz 0x005D14DC
        c.eax = c.eax + 0x4u;  // 005D14D7 add eax, 0x04
        goto loc_005D14DE;  // 005D14DA jmp 0x005D14DE
    }
    c.eax = 0u;  // 005D14DC xor eax, eax
loc_005D14DE:
    c.eax = R32(c.eax);  // 005D14DE mov eax, [eax]
    Push(c, 0xDC2D68F1u);  // 005D14E0 push 0xDC2D68F1
    Push(c, c.eax);  // 005D14E5 push eax
    CallAt(c, R32(0x9221A4u), 0x005D14EC);  // 005D14E6 call [0x009221A4]
    LoadSS(c, 0, R32(0x80B2B4u));  // 005D14EC movss xmm0, dword ptr [0x0080B2B4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005D14F4 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x80B2B0u));  // 005D14FA movss xmm0, dword ptr [0x0080B2B0]
    c.eax = c.esp + 0x1Cu;  // 005D1502 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D1506 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005D1507 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7E5BF4u));  // 005D150D movss xmm0, dword ptr [0x007E5BF4]
    Push(c, 0x1u);  // 005D1515 push 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D1517 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9222CCu), 0x005D1523);  // 005D151D call [0x009222CC]
    Push(c, 0x1u);  // 005D1523 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005D152B);  // 005D1525 call [0x009222D4]
    c.esp = c.esp + 0x14u;  // 005D152B add esp, 0x14
    Push(c, 0x80B298u);  // 005D152E push 0x80B298
    c.ecx = c.esp + 0x14u;  // 005D1533 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D153C);  // 005D1537 call 0x0011EB50
    c.eax = R32(c.eax);  // 005D153C mov eax, [eax]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x34u, c.ebp);  // 005D1540 mov [esp+0x34], ebp
    if (ua != ub) {  // 005D1544 jz 0x005D154B
        c.eax = c.eax + 0x6u;  // 005D1546 add eax, 0x06
        goto loc_005D154D;  // 005D1549 jmp 0x005D154D
    }
    c.eax = 0u;  // 005D154B xor eax, eax
loc_005D154D:
    Push(c, c.eax);  // 005D154D push eax
    CallAt(c, R32(0x922320u), 0x005D1554);  // 005D154E call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005D1554 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005D1557 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005D155B mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D1568);  // 005D1563 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005D1568 mov ecx, [0x00921EBC]
    W8(c.ecx + 0x89Cu, uint8_t(0x1u));  // 005D156E mov byte ptr [ecx+0x89C], 0x01
    W32(c.esp + 0x20u, c.ebp);  // 005D1575 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005D1579 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005D157D mov [esp+0x28], ebp
    Push(c, 0x80B27Cu);  // 005D1581 push 0x80B27C
    c.ecx = c.esp + 0x14u;  // 005D1586 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0x1u);  // 005D158A mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x005D1597);  // 005D1592 call 0x0011EB50
    Push(c, c.ebp);  // 005D1597 push ebp
    c.edx = c.esp + 0x24u;  // 005D1598 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D159C push edx
    c.eax = 0x2D36ED4Eu;  // 005D159D mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D15A2 push eax
    c.eax = c.esp + 0x1Cu;  // 005D15A3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D15A7 push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005D15A8 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x005D15B2);  // 005D15AD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D15B2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D15B5 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005D15B9 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x005D15C3);  // 005D15BE call 0x0011D640
    c.esi = 0u;  // 005D15C3 xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 005D15C5 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.ebp);  // 005D15C9 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005D15CD mov [esp+0x1C], ebp
    Push(c, 0x1u);  // 005D15D1 push 0x01
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005D15D3 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011E540, 0x005D15DD);  // 005D15D8 call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005D15DD mov ecx, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x89Cu)));  // 005D15E3 mov al, byte ptr [ecx+0x89C]
    c.esp = c.esp + 0x4u;  // 005D15E9 add esp, 0x04
    if ((c.eax & 0xFF) != 0x1u) goto loc_005D179D;  // 005D15EE jnz 0x005D179D
loc_005D15F4:
    c.ecx = R32(c.esp + 0x28u);  // 005D15F4 mov ecx, [esp+0x28]
    c.eax = 0u;  // 005D15F8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005D15FC setnle al
    if (c.eax == c.ebp) goto loc_005D1776;  // 005D1601 jz 0x005D1776
    c.esi = 0x1u;  // 005D1607 mov esi, 0x01
    c.esp = c.esp;  // 005D160C lea esp, [esp]
loc_005D1610:
    c.ebx = c.esi - 0x1u;  // 005D1610 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005D1615 jnb 0x005D1620
        c.edx = R32(c.esp + 0x20u);  // 005D1617 mov edx, [esp+0x20]
        c.eax = c.edx + c.ebp * 1;  // 005D161B lea eax, [edx+ebp*1]
        goto loc_005D1635;  // 005D161E jmp 0x005D1635
    }
    c.eax = c.esi + 0x3u;  // 005D1620 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005D1623 push eax
    Push(c, c.esi);  // 005D1624 push esi
    c.ecx = c.esp + 0x28u;  // 005D1625 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005D162E);  // 005D1629 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 005D162E mov ecx, [esp+0x20]
    c.eax = c.ecx + c.ebp * 1;  // 005D1632 lea eax, [ecx+ebp*1]
loc_005D1635:
    c.eax = R32(c.eax);  // 005D1635 mov eax, [eax]
    Push(c, 0x0u);  // 005D1637 push 0x00
    Push(c, c.eax);  // 005D1639 push eax
    CallAt(c, R32(0x922520u), 0x005D1640);  // 005D163A call [0x00922520]
    W32(c.esp + 0x18u, c.eax);  // 005D1640 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x24u);  // 005D1644 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D1648 add esp, 0x08
    if (c.ebx < c.eax) {  // 005D164D jnb 0x005D1658
        c.edx = R32(c.esp + 0x14u);  // 005D164F mov edx, [esp+0x14]
        c.edi = c.edx + c.ebp * 1;  // 005D1653 lea edi, [edx+ebp*1]
        goto loc_005D166D;  // 005D1656 jmp 0x005D166D
    }
    c.eax = c.esi + 0x3u;  // 005D1658 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005D165B push eax
    Push(c, c.esi);  // 005D165C push esi
    c.ecx = c.esp + 0x1Cu;  // 005D165D lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D1666);  // 005D1661 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 005D1666 mov ecx, [esp+0x14]
    c.edi = c.ecx + c.ebp * 1;  // 005D166A lea edi, [ecx+ebp*1]
loc_005D166D:
    c.edx = R32(c.esp + 0x10u);  // 005D166D mov edx, [esp+0x10]
    c.eax = c.edi;  // 005D1671 mov eax, edi
    W32(c.eax, c.edx);  // 005D1673 mov [eax], edx
    if (c.ebx >= R32(c.esp + 0x1Cu)) {  // 005D1679 jb 0x005D1690
        c.eax = c.esi + 0x3u;  // 005D167B lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D167E push eax
        Push(c, c.esi);  // 005D167F push esi
        c.ecx = c.esp + 0x1Cu;  // 005D1680 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D1689);  // 005D1684 call 0x00015A90
        c.ecx = R32(c.esp + 0x14u);  // 005D1689 mov ecx, [esp+0x14]
        c.edi = c.ecx + c.ebp * 1;  // 005D168D lea edi, [ecx+ebp*1]
    }
    Push(c, 0x7F6000u);  // 005D1690 push 0x7F6000
    Push(c, c.ecx);  // 005D1695 push ecx
    c.eax = c.edi;  // 005D1696 mov eax, edi
    c.edx = R32(c.eax);  // 005D1698 mov edx, [eax]
    c.ecx = c.esp;  // 005D169A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D169C mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 005D16A0 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x005D16A7);  // 005D16A2 call 0x0011E750
    c.eax = R32(c.esp + 0x24u);  // 005D16A7 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D16AB add esp, 0x08
    if (c.ebx >= c.eax) {  // 005D16B0 jb 0x005D16C7
        c.eax = c.esi + 0x3u;  // 005D16B2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D16B5 push eax
        Push(c, c.esi);  // 005D16B6 push esi
        c.ecx = c.esp + 0x1Cu;  // 005D16B7 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D16C0);  // 005D16BB call 0x00015A90
        c.ecx = R32(c.esp + 0x14u);  // 005D16C0 mov ecx, [esp+0x14]
        c.edi = c.ecx + c.ebp * 1;  // 005D16C4 lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 005D16C7 mov eax, edi
    c.edx = R32(c.eax);  // 005D16C9 mov edx, [eax]
    Push(c, 0x1u);  // 005D16CB push 0x01
    Push(c, c.edx);  // 005D16CD push edx
    CallAt(c, R32(0x922D14u), 0x005D16D4);  // 005D16CE call [0x00922D14]
    c.eax = R32(c.esp + 0x24u);  // 005D16D4 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D16D8 add esp, 0x08
    if (c.ebx >= c.eax) {  // 005D16DD jb 0x005D16F4
        c.eax = c.esi + 0x3u;  // 005D16DF lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D16E2 push eax
        Push(c, c.esi);  // 005D16E3 push esi
        c.ecx = c.esp + 0x1Cu;  // 005D16E4 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D16ED);  // 005D16E8 call 0x00015A90
        c.ecx = R32(c.esp + 0x14u);  // 005D16ED mov ecx, [esp+0x14]
        c.edi = c.ecx + c.ebp * 1;  // 005D16F1 lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 005D16F4 mov eax, edi
    c.edx = R32(c.eax);  // 005D16F6 mov edx, [eax]
    Push(c, 0x41A00000u);  // 005D16F8 push 0x41A00000
    Push(c, c.edx);  // 005D16FD push edx
    CallAt(c, R32(0x922DF4u), 0x005D1704);  // 005D16FE call [0x00922DF4]
    c.eax = R32(c.esp + 0x24u);  // 005D1704 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D1708 add esp, 0x08
    if (c.ebx >= c.eax) {  // 005D170D jb 0x005D1724
        c.eax = c.esi + 0x3u;  // 005D170F lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D1712 push eax
        Push(c, c.esi);  // 005D1713 push esi
        c.ecx = c.esp + 0x1Cu;  // 005D1714 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D171D);  // 005D1718 call 0x00015A90
        c.ecx = R32(c.esp + 0x14u);  // 005D171D mov ecx, [esp+0x14]
        c.edi = c.ecx + c.ebp * 1;  // 005D1721 lea edi, [ecx+ebp*1]
    }
    c.edi = R32(c.edi);  // 005D1724 mov edi, [edi]
    Push(c, 0xCu);  // 005D1726 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D172E);  // 005D1728 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D172E add esp, 0x04
    if (c.eax != 0) {  // 005D1733 jz 0x005D1747
        W32(c.eax, 0x7F5BA0u);  // 005D1735 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B7F70u);  // 005D173B mov dword ptr [eax+0x04], 0x5B7F70
        W32(c.eax + 0x8u, c.edi);  // 005D1742 mov [eax+0x08], edi
        goto loc_005D1749;  // 005D1745 jmp 0x005D1749
    }
    c.eax = 0u;  // 005D1747 xor eax, eax
loc_005D1749:
    Push(c, 0x0u);  // 005D1749 push 0x00
    Push(c, c.eax);  // 005D174B push eax
    Push(c, c.edi);  // 005D174C push edi
    Push(c, 0x0u);  // 005D174D push 0x00
    Push(c, 0x0u);  // 005D174F push 0x00
    Push(c, 0x0u);  // 005D1751 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D1759);  // 005D1753 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 005D1759 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 005D175D add esp, 0x18
    c.esi = c.esi + 1u;  // 005D1760 inc esi
    c.eax = 0u;  // 005D1761 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005D1763 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 005D1766 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005D176B setl al
    if (c.eax != 0) goto loc_005D1610;  // 005D1770 jnz 0x005D1610
loc_005D1776:
    Push(c, 0x41100000u);  // 005D1776 push 0x41100000
    CallAt(c, 0x0011E4F0, 0x005D1780);  // 005D177B call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005D1780 mov eax, [0x00921EBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x89Cu)));  // 005D1785 mov cl, byte ptr [eax+0x89C]
    c.esp = c.esp + 0x4u;  // 005D178B add esp, 0x04
    c.ebp = 0u;  // 005D178E xor ebp, ebp
    if ((c.ecx & 0xFF) == 0x1u) goto loc_005D15F4;  // 005D1793 jz 0x005D15F4
    c.esi = R32(c.esp + 0x14u);  // 005D1799 mov esi, [esp+0x14]
loc_005D179D:
    ua = c.esi; ub = c.ebp;
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005D179F mov byte ptr [esp+0x34], 0x01
    if (ua != ub) {  // 005D17A4 jz 0x005D17AF
        Push(c, c.esi);  // 005D17A6 push esi
        CallAt(c, 0x002F5E10, 0x005D17AC);  // 005D17A7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D17AC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 005D17AF mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005D17B5 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 005D17BD jz 0x005D17C8
        Push(c, c.eax);  // 005D17BF push eax
        CallAt(c, 0x002F5E10, 0x005D17C5);  // 005D17C0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D17C5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005D17C8 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005D17CC pop edi
    c.esi = Pop(c);  // 005D17CD pop esi
    c.ebp = Pop(c);  // 005D17CE pop ebp
    W32(c.fs_base, c.ecx);  // 005D17CF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D17D6 pop ebx
    c.esp = c.esp + 0x28u;  // 005D17D7 add esp, 0x28
    return Ret(c);  // 005D17DA ret
}

// BroLvl_gela_RandomBoneHits (005D2020): calls Scr_EndOnString ("death"), the script interface's GScr_IsSentient, the script interface's GScr_IsAlive, ScrField_C8CE86D6_GELA (2 times), the script interface's Scr_RandomFloat, Scr_Wait, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("Bip01 R Thigh"), DynArray_ReserveString_PROLOGUE ("Bip01 Head"), DynArray_ReserveString_PROLOGUE ("Bip01 L Thigh"), DynArray_ReserveString_PROLOGUE ("Bip01 Pelvis"), DynArray_ReserveString_PROLOGUE ("Bip01 R Forearm"), the script interface's Scr_RandomInt ("Bip01 L Clavicle"), the script interface's Scr_RandomInt, DynArray_ReserveString_PROLOGUE, the script interface's GScr_GetTagOrigin, Scr_StartThread_ent_vec_PROLOGUE, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_RandomBoneHits(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D2020 push 0xFFFFFFFF
    Push(c, 0x3505C5u);  // 005D2022 push 0x3505C5
    c.eax = R32(c.fs_base);  // 005D2027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D202D push eax
    W32(c.fs_base, c.esp);  // 005D202E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005D2035 sub esp, 0x28
    Push(c, c.ebx);  // 005D2038 push ebx
    c.ebx = R32(c.esp + 0x3Cu);  // 005D2039 mov ebx, [esp+0x3C]
    Push(c, c.ebp);  // 005D203D push ebp
    Push(c, c.esi);  // 005D203E push esi
    Push(c, c.edi);  // 005D203F push edi
    Push(c, 0x831F60u);  // 005D2040 push 0x831F60
    Push(c, c.ecx);  // 005D2045 push ecx
    c.eax = c.esp;  // 005D2046 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D2048 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 005D204C mov [eax], ebx
    CallAt(c, 0x0011D930, 0x005D2053);  // 005D204E call 0x0011D930
    Push(c, c.ebx);  // 005D2053 push ebx
    CallAt(c, R32(0x922220u), 0x005D205A);  // 005D2054 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 005D205A add esp, 0x0C
    if (c.eax == 0) goto loc_005D232D;  // 005D205F jz 0x005D232D
    Push(c, c.ebx);  // 005D2065 push ebx
    CallAt(c, R32(0x922210u), 0x005D206C);  // 005D2066 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005D206C add esp, 0x04
    if (c.eax == 0) goto loc_005D232D;  // 005D2071 jz 0x005D232D
    Push(c, c.ecx);  // 005D2077 push ecx
    c.eax = c.esp;  // 005D2078 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 005D207A mov [esp+0x4C], esp
    W32(c.eax, c.ebx);  // 005D207E mov [eax], ebx
    CallAt(c, 0x005C2760, 0x005D2085);  // 005D2080 call 0x005C2760
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 005D2085 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005D2087 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_005D232D;  // 005D208C jnz 0x005D232D
    Push(c, c.ecx);  // 005D2092 push ecx
    c.eax = c.esp;  // 005D2093 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 005D2095 mov [esp+0x4C], esp
    W32(c.eax, c.ebx);  // 005D2099 mov [eax], ebx
    CallAt(c, 0x005C2760, 0x005D20A0);  // 005D209B call 0x005C2760
    c.ecx = R32(c.esp + 0x54u);  // 005D20A0 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x4u;  // 005D20A4 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 005D20A7 mov byte ptr [eax], 0x01
    W32(c.esp + 0x48u, c.ecx);  // 005D20AA mov [esp+0x48], ecx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 005D20AE movss xmm0, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005D20BB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005D20BF jnp 0x005D20D3
        Push(c, c.ecx);  // 005D20C1 push ecx
        CallAt(c, R32(0x922230u), 0x005D20C8);  // 005D20C2 call [0x00922230]
        FstpF(c, c.esp);  // 005D20C8 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005D20D0);  // 005D20CB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005D20D0 add esp, 0x04
    }
    c.esi = 0u;  // 005D20D3 xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 005D20D5 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 005D20D9 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 005D20DD mov [esp+0x1C], esi
    Push(c, 0x4u);  // 005D20E1 push 0x04
    Push(c, 0x1u);  // 005D20E3 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 005D20E5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.esi);  // 005D20E9 mov [esp+0x48], esi
    CallAt(c, 0x0045C2E0, 0x005D20F2);  // 005D20ED call 0x0045C2E0
    c.edi = R32(c.esp + 0x14u);  // 005D20F2 mov edi, [esp+0x14]
    Push(c, 0x83C69Cu);  // 005D20F6 push 0x83C69C
    c.ecx = c.edi;  // 005D20FB mov ecx, edi
    CallAt(c, 0x0011DD20, 0x005D2102);  // 005D20FD call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 005D2107 jnbe 0x005D211A
        Push(c, 0x5u);  // 005D2109 push 0x05
        Push(c, 0x2u);  // 005D210B push 0x02
        c.ecx = c.esp + 0x1Cu;  // 005D210D lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D2116);  // 005D2111 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D2116 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x4u;  // 005D211A lea ecx, [edi+0x04]
    Push(c, 0x83C714u);  // 005D211D push 0x83C714
    CallAt(c, 0x0011DD20, 0x005D2127);  // 005D2122 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 005D212C jnbe 0x005D213F
        Push(c, 0x6u);  // 005D212E push 0x06
        Push(c, 0x3u);  // 005D2130 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 005D2132 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D213B);  // 005D2136 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D213B mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x8u;  // 005D213F lea ecx, [edi+0x08]
    Push(c, 0x83C6BCu);  // 005D2142 push 0x83C6BC
    CallAt(c, 0x0011DD20, 0x005D214C);  // 005D2147 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x3u) {  // 005D2151 jnbe 0x005D2164
        Push(c, 0x7u);  // 005D2153 push 0x07
        Push(c, 0x4u);  // 005D2155 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 005D2157 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D2160);  // 005D215B call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D2160 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0xCu;  // 005D2164 lea ecx, [edi+0x0C]
    Push(c, 0x832A30u);  // 005D2167 push 0x832A30
    CallAt(c, 0x0011DD20, 0x005D2171);  // 005D216C call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x4u) {  // 005D2176 jnbe 0x005D2189
        Push(c, 0x8u);  // 005D2178 push 0x08
        Push(c, 0x5u);  // 005D217A push 0x05
        c.ecx = c.esp + 0x1Cu;  // 005D217C lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D2185);  // 005D2180 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D2185 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x10u;  // 005D2189 lea ecx, [edi+0x10]
    Push(c, 0x83C6CCu);  // 005D218C push 0x83C6CC
    CallAt(c, 0x0011DD20, 0x005D2196);  // 005D2191 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x5u) {  // 005D219B jnbe 0x005D21AE
        Push(c, 0x9u);  // 005D219D push 0x09
        Push(c, 0x6u);  // 005D219F push 0x06
        c.ecx = c.esp + 0x1Cu;  // 005D21A1 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D21AA);  // 005D21A5 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D21AA mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x14u;  // 005D21AE lea ecx, [edi+0x14]
    Push(c, 0x7F9D10u);  // 005D21B1 push 0x7F9D10
    CallAt(c, 0x0011DD20, 0x005D21BB);  // 005D21B6 call 0x0011DD20
    Push(c, 0x5u);  // 005D21BB push 0x05
    CallAt(c, R32(0x92222Cu), 0x005D21C3);  // 005D21BD call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 005D21C3 add eax, 0x03
    c.ecx = 0u;  // 005D21C6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005D21C8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 005D21CD setnle cl
    c.eax = c.ecx;  // 005D21D0 mov eax, ecx
    if (c.eax == c.esi) goto loc_005D22AB;  // 005D21D4 jz 0x005D22AB
    c.ebx = c.ebx;  // 005D21DA lea ebx, [ebx]
loc_005D21E0:
    c.edx = R32(c.esp + 0x1Cu);  // 005D21E0 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 005D21E4 push edx
    CallAt(c, R32(0x92222Cu), 0x005D21EB);  // 005D21E5 call [0x0092222C]
    c.ebp = c.eax;  // 005D21EB mov ebp, eax
    c.eax = R32(c.esp + 0x20u);  // 005D21ED mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005D21F1 add esp, 0x04
    if (c.ebp >= c.eax) {  // 005D21F6 jb 0x005D220D
        c.eax = c.ebp + 0x4u;  // 005D21F8 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 005D21FB push eax
        c.ecx = c.ebp + 0x1u;  // 005D21FC lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 005D21FF push ecx
        c.ecx = c.esp + 0x1Cu;  // 005D2200 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D2209);  // 005D2204 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D2209 mov edi, [esp+0x14]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005D220D movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.ebp * 4;  // 005D2215 lea eax, [edi+ebp*4]
    Push(c, c.eax);  // 005D2218 push eax
    c.edx = c.esp + 0x24u;  // 005D2219 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D221D push edx
    Push(c, c.ebx);  // 005D221E push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D221F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D2225 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D222B movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x005D2237);  // 005D2231 call [0x0092261C]
    c.eax = R32(c.esp + 0x2Cu);  // 005D2237 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 005D223B mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 005D223F mov edx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 005D2243 add esp, 0x0C
    W32(c.esp + 0x2Cu, c.eax);  // 005D2246 mov [esp+0x2C], eax
    c.eax = c.esp + 0x2Cu;  // 005D224A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005D224E push eax
    Push(c, c.ecx);  // 005D224F push ecx
    c.eax = c.esp;  // 005D2250 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005D2252 mov [esp+0x50], esp
    Push(c, 0x5B80F0u);  // 005D2256 push 0x5B80F0
    Push(c, 0x0u);  // 005D225B push 0x00
    Push(c, 0x0u);  // 005D225D push 0x00
    Push(c, 0x0u);  // 005D225F push 0x00
    Push(c, 0x0u);  // 005D2261 push 0x00
    W32(c.esp + 0x4Cu, c.ecx);  // 005D2263 mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 005D2267 mov [esp+0x50], edx
    W32(c.eax, c.ebx);  // 005D226B mov [eax], ebx
    CallAt(c, 0x0045A540, 0x005D2272);  // 005D226D call 0x0045A540
    Push(c, 0x3E800000u);  // 005D2272 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x005D227D);  // 005D2277 call [0x00922230]
    FstpF(c, c.esp + 0x1Cu);  // 005D227D fstp [esp+0x1C]
    c.esp = c.esp + 0x1Cu;  // 005D2281 add esp, 0x1C
    CallAt(c, 0x0011E4F0, 0x005D2289);  // 005D2284 call 0x0011E4F0
    Push(c, 0x5u);  // 005D2289 push 0x05
    c.esi = c.esi + 1u;  // 005D228B inc esi
    CallAt(c, R32(0x92222Cu), 0x005D2292);  // 005D228C call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 005D2292 add eax, 0x03
    c.ecx = 0u;  // 005D2295 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005D2297 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D229C setl cl
    c.eax = c.ecx;  // 005D229F mov eax, ecx
    if (c.eax != 0) goto loc_005D21E0;  // 005D22A3 jnz 0x005D21E0
    c.esi = 0u;  // 005D22A9 xor esi, esi
loc_005D22AB:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 005D22AB mov al, byte ptr [esp+0x4C]
    if ((c.eax & 0xFF) != 0) {  // 005D22B1 jz 0x005D22FD
        c.edx = c.esp + 0x20u;  // 005D22B3 lea edx, [esp+0x20]
        Push(c, c.ebx);  // 005D22B7 push ebx
        Push(c, c.edx);  // 005D22B8 push edx
        CallAt(c, R32(0x922B20u), 0x005D22BF);  // 005D22B9 call [0x00922B20]
        c.ecx = R32(c.eax);  // 005D22BF mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 005D22C1 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 005D22C5 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 005D22C8 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 005D22CC mov eax, [eax+0x08]
        Push(c, c.ebx);  // 005D22CF push ebx
        W32(c.esp + 0x40u, c.eax);  // 005D22D0 mov [esp+0x40], eax
        CallAt(c, R32(0x922B90u), 0x005D22DA);  // 005D22D4 call [0x00922B90]
        c.eax = c.eax + 0x32u;  // 005D22DA add eax, 0x32
        W32(c.esp + 0x54u, c.eax);  // 005D22DD mov [esp+0x54], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005D22E1 fild [esp+0x54]
        c.ecx = c.esp + 0x38u;  // 005D22E5 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 005D22E9 push ecx
        FstpF(c, c.esp + 0x58u);  // 005D22EA fstp [esp+0x58]
        c.edx = R32(c.esp + 0x58u);  // 005D22EE mov edx, [esp+0x58]
        Push(c, c.edx);  // 005D22F2 push edx
        Push(c, c.ebx);  // 005D22F3 push ebx
        CallAt(c, R32(0x922558u), 0x005D22FA);  // 005D22F4 call [0x00922558]
        c.esp = c.esp + 0x18u;  // 005D22FA add esp, 0x18
    }
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005D22FF mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua == ub) goto loc_005D232D;  // 005D2307 jz 0x005D232D
    c.eax = R32(c.esp + 0x1Cu);  // 005D2309 mov eax, [esp+0x1C]
    c.ebx = c.edi + c.eax * 4;  // 005D230D lea ebx, [edi+eax*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 005D2312 mov esi, edi
    if (ua == ub) goto loc_005D2324;  // 005D2314 jz 0x005D2324
loc_005D2316:
    c.ecx = c.esi;  // 005D2316 mov ecx, esi
    CallAt(c, 0x0011D640, 0x005D231D);  // 005D2318 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 005D231D add esi, 0x04
    if (c.esi != c.ebx) goto loc_005D2316;  // 005D2322 jnz 0x005D2316
loc_005D2324:
    Push(c, c.edi);  // 005D2324 push edi
    CallAt(c, 0x002F5E10, 0x005D232A);  // 005D2325 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005D232A add esp, 0x04
loc_005D232D:
    c.ecx = R32(c.esp + 0x38u);  // 005D232D mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 005D2331 pop edi
    c.esi = Pop(c);  // 005D2332 pop esi
    c.ebp = Pop(c);  // 005D2333 pop ebp
    W32(c.fs_base, c.ecx);  // 005D2334 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D233B pop ebx
    c.esp = c.esp + 0x34u;  // 005D233C add esp, 0x34
    return Ret(c);  // 005D233F ret
}

// BroLvl_gela_GetEntArray_DynArray_Resize_ent_evnt01_mine_5D72F0 (005D72F0): calls the script interface's GScr_GetEntArray ("ent_evnt01_mine_"), DynArray_Resize, Scr_GetEntArray ("pos_evnt01_mine_"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, Scr_StartThread_ent_ptrvec_ORAN, DynArray_Resize, the script interface's Ent_SetFlag20000000, ScrWait_NotifyName ("stop water mines"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the bytes +0x3C, +0x3C, +0x3C of an object it holds (the level object for a notify); threads of BroLvl_gela_SuppressLines_2; in an SEH frame, its script strings released
void BroLvl_gela_GetEntArray_DynArray_Resize_ent_evnt01_mine_5D72F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D72F0 push 0xFFFFFFFF
    Push(c, 0x350B53u);  // 005D72F2 push 0x350B53
    c.eax = R32(c.fs_base);  // 005D72F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D72FD push eax
    W32(c.fs_base, c.esp);  // 005D72FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005D7305 sub esp, 0x24
    Push(c, c.ebx);  // 005D7308 push ebx
    Push(c, c.ebp);  // 005D7309 push ebp
    Push(c, c.esi);  // 005D730A push esi
    Push(c, c.edi);  // 005D730B push edi
    c.edi = 0u;  // 005D730C xor edi, edi
    c.ebp = 0u;  // 005D730E xor ebp, ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005D7310 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 005D7314 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.ebp);  // 005D7318 mov [esp+0x24], ebp
    W32(c.esp + 0x3Cu, c.edi);  // 005D731C mov [esp+0x3C], edi
    W32(c.esp + 0x28u, c.edi);  // 005D7320 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 005D7324 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 005D7328 mov [esp+0x30], edi
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005D732C mov byte ptr [esp+0x3C], 0x01
    c.esi = 0u;  // 005D7331 xor esi, esi
    goto loc_005D7340;  // 005D7333 jmp 0x005D7340
loc_005D7335:
    c.edi = 0u;  // 005D7335 xor edi, edi
    goto loc_005D7340;  // 005D7337 jmp 0x005D7340
loc_005D7340:
    Push(c, c.esi);  // 005D7340 push esi
    c.eax = c.esp + 0x14u;  // 005D7341 lea eax, [esp+0x14]
    Push(c, 0x80B7F0u);  // 005D7345 push 0x80B7F0
    Push(c, c.eax);  // 005D734A push eax
    CallAt(c, 0x0011A7D0, 0x005D7350);  // 005D734B call 0x0011A7D0
    Push(c, c.edi);  // 005D7350 push edi
    Push(c, c.edi);  // 005D7351 push edi
    Push(c, c.edi);  // 005D7352 push edi
    Push(c, 0xD786B4Cu);  // 005D7353 push 0xD786B4C
    Push(c, c.eax);  // 005D7358 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 005D7359 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x005D7364);  // 005D735E call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 005D7364 add esp, 0x20
    ua = c.esi; ub = c.ebp;
    c.ebx = c.eax;  // 005D7369 mov ebx, eax
    if (ua >= ub) {  // 005D736B jb 0x005D7382
        c.edx = c.esi + 0x4u;  // 005D736D lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D7370 push edx
        c.eax = c.esi + 0x1u;  // 005D7371 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D7374 push eax
        c.ecx = c.esp + 0x24u;  // 005D7375 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D737E);  // 005D7379 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D737E mov ebp, [esp+0x24]
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005D7382 mov ecx, [esp+0x1C]
    c.edi = c.ecx + c.esi * 4;  // 005D7386 lea edi, [ecx+esi*4]
    c.eax = c.edi;  // 005D7389 mov eax, edi
    c.ecx = c.esp + 0x10u;  // 005D738B lea ecx, [esp+0x10]
    W32(c.eax, c.ebx);  // 005D738F mov [eax], ebx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005D7391 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x005D739B);  // 005D7396 call 0x0011D640
    Push(c, c.esi);  // 005D739B push esi
    c.edx = c.esp + 0x18u;  // 005D739C lea edx, [esp+0x18]
    Push(c, 0x80B7DCu);  // 005D73A0 push 0x80B7DC
    Push(c, c.edx);  // 005D73A5 push edx
    CallAt(c, 0x0011A7D0, 0x005D73AB);  // 005D73A6 call 0x0011A7D0
    Push(c, 0x0u);  // 005D73AB push 0x00
    c.ecx = c.esp + 0x38u;  // 005D73AD lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005D73B1 push ecx
    c.ecx = 0xD786B4Cu;  // 005D73B2 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 005D73B7 push ecx
    Push(c, c.eax);  // 005D73B8 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 005D73B9 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011F5D0, 0x005D73C3);  // 005D73BE call 0x0011F5D0
    c.esp = c.esp + 0x1Cu;  // 005D73C3 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005D73C6 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005D73CA mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x005D73D4);  // 005D73CF call 0x0011D640
    if (c.esi >= c.ebp) {  // 005D73D6 jb 0x005D73F4
        c.edx = c.esi + 0x4u;  // 005D73D8 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D73DB push edx
        c.eax = c.esi + 0x1u;  // 005D73DC lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D73DF push eax
        c.ecx = c.esp + 0x24u;  // 005D73E0 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D73E9);  // 005D73E4 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 005D73E9 mov ecx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x24u);  // 005D73ED mov ebp, [esp+0x24]
        c.edi = c.ecx + c.esi * 4;  // 005D73F1 lea edi, [ecx+esi*4]
    }
    c.ebx = R32(c.edi);  // 005D73F4 mov ebx, [edi]
    Push(c, 0xCu);  // 005D73F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D73FE);  // 005D73F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D73FE add esp, 0x04
    if (c.eax != 0) {  // 005D7403 jz 0x005D7417
        W32(c.eax, 0x7F5BA0u);  // 005D7405 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C9280u);  // 005D740B mov dword ptr [eax+0x04], 0x5C9280
        W32(c.eax + 0x8u, c.ebx);  // 005D7412 mov [eax+0x08], ebx
        goto loc_005D7419;  // 005D7415 jmp 0x005D7419
    }
    c.eax = 0u;  // 005D7417 xor eax, eax
loc_005D7419:
    Push(c, 0x0u);  // 005D7419 push 0x00
    Push(c, c.eax);  // 005D741B push eax
    Push(c, c.ebx);  // 005D741C push ebx
    Push(c, 0x0u);  // 005D741D push 0x00
    Push(c, 0x0u);  // 005D741F push 0x00
    Push(c, 0x0u);  // 005D7421 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D7429);  // 005D7423 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D7429 add esp, 0x18
    if (c.esi >= c.ebp) {  // 005D742E jb 0x005D744C
        c.edx = c.esi + 0x4u;  // 005D7430 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D7433 push edx
        c.eax = c.esi + 0x1u;  // 005D7434 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D7437 push eax
        c.ecx = c.esp + 0x24u;  // 005D7438 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D7441);  // 005D743C call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 005D7441 mov ecx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x24u);  // 005D7445 mov ebp, [esp+0x24]
        c.edi = c.ecx + c.esi * 4;  // 005D7449 lea edi, [ecx+esi*4]
    }
    c.ebx = R32(c.edi);  // 005D744C mov ebx, [edi]
    Push(c, 0x10u);  // 005D744E push 0x10
    CallAt(c, R32(0x922928u), 0x005D7456);  // 005D7450 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7456 add esp, 0x04
    if (c.eax != 0) {  // 005D745B jz 0x005D7476
        c.edx = R32(c.esp + 0x44u);  // 005D745D mov edx, [esp+0x44]
        W32(c.eax, 0x7F4A28u);  // 005D7461 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5BEA60u);  // 005D7467 mov dword ptr [eax+0x04], 0x5BEA60
        W32(c.eax + 0x8u, c.ebx);  // 005D746E mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edx);  // 005D7471 mov [eax+0x0C], edx
        goto loc_005D7478;  // 005D7474 jmp 0x005D7478
    }
    c.eax = 0u;  // 005D7476 xor eax, eax
loc_005D7478:
    Push(c, 0x0u);  // 005D7478 push 0x00
    Push(c, c.eax);  // 005D747A push eax
    Push(c, c.ebx);  // 005D747B push ebx
    Push(c, 0x0u);  // 005D747C push 0x00
    Push(c, 0x0u);  // 005D747E push 0x00
    Push(c, 0x0u);  // 005D7480 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D7488);  // 005D7482 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D7488 add esp, 0x18
    if (c.esi >= c.ebp) {  // 005D748D jb 0x005D74AB
        c.eax = c.esi + 0x4u;  // 005D748F lea eax, [esi+0x04]
        Push(c, c.eax);  // 005D7492 push eax
        c.ecx = c.esi + 0x1u;  // 005D7493 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005D7496 push ecx
        c.ecx = c.esp + 0x24u;  // 005D7497 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D74A0);  // 005D749B call 0x00015A90
        c.edx = R32(c.esp + 0x1Cu);  // 005D74A0 mov edx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x24u);  // 005D74A4 mov ebp, [esp+0x24]
        c.edi = c.edx + c.esi * 4;  // 005D74A8 lea edi, [edx+esi*4]
    }
    c.eax = c.esp + 0x28u;  // 005D74AB lea eax, [esp+0x28]
    Push(c, c.eax);  // 005D74AF push eax
    Push(c, c.ecx);  // 005D74B0 push ecx
    c.ecx = R32(c.edi);  // 005D74B1 mov ecx, [edi]
    c.eax = c.esp;  // 005D74B3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D74B5 mov [esp+0x20], esp
    Push(c, 0x5C9490u);  // 005D74B9 push 0x5C9490
    Push(c, 0x0u);  // 005D74BE push 0x00
    Push(c, 0x0u);  // 005D74C0 push 0x00
    Push(c, 0x0u);  // 005D74C2 push 0x00
    Push(c, 0x0u);  // 005D74C4 push 0x00
    W32(c.eax, c.ecx);  // 005D74C6 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x005D74CD);  // 005D74C8 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 005D74CD add esp, 0x1C
    if (c.esi >= c.ebp) {  // 005D74D2 jb 0x005D74F0
        c.edx = c.esi + 0x4u;  // 005D74D4 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D74D7 push edx
        c.eax = c.esi + 0x1u;  // 005D74D8 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D74DB push eax
        c.ecx = c.esp + 0x24u;  // 005D74DC lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D74E5);  // 005D74E0 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 005D74E5 mov ecx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x24u);  // 005D74E9 mov ebp, [esp+0x24]
        c.edi = c.ecx + c.esi * 4;  // 005D74ED lea edi, [ecx+esi*4]
    }
    c.eax = R32(c.edi);  // 005D74F0 mov eax, [edi]
    Push(c, 0x0u);  // 005D74F2 push 0x00
    Push(c, 0x1u);  // 005D74F4 push 0x01
    Push(c, c.eax);  // 005D74F6 push eax
    CallAt(c, R32(0x9223A4u), 0x005D74FD);  // 005D74F7 call [0x009223A4]
    c.esp = c.esp + 0xCu;  // 005D74FD add esp, 0x0C
    c.esi = c.esi + 1u;  // 005D7500 inc esi
    c.eax = 0u;  // 005D7501 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xEu)) ? 1u : 0u);  // 005D7506 setl al
    if (c.eax != 0) goto loc_005D7335;  // 005D750B jnz 0x005D7335
    c.eax = R32(0x921EBCu);  // 005D7511 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D7518 jz 0x005D751F
        c.ecx = c.eax + 0x4u;  // 005D751A lea ecx, [eax+0x04]
        goto loc_005D7521;  // 005D751D jmp 0x005D7521
    }
    c.ecx = 0u;  // 005D751F xor ecx, ecx
loc_005D7521:
    c.edx = R32(c.ecx);  // 005D7521 mov edx, [ecx]
    Push(c, 0x80B7C8u);  // 005D7523 push 0x80B7C8
    Push(c, c.ecx);  // 005D7528 push ecx
    c.eax = c.esp;  // 005D7529 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D752B mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005D752F mov [eax], edx
    CallAt(c, 0x0011E750, 0x005D7536);  // 005D7531 call 0x0011E750
    c.eax = 0u;  // 005D7536 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005D7538 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 005D753D setnle al
    if (c.eax == 0) goto loc_005D75C9;  // 005D7542 jz 0x005D75C9
    c.ebx = 0u;  // 005D7548 xor ebx, ebx
    c.esi = 0x1u;  // 005D754A mov esi, 0x01
loc_005D7550:
    c.eax = c.esi - 0x1u;  // 005D7550 lea eax, [esi-0x01]
    if (c.eax < c.ebp) {  // 005D7555 jnb 0x005D7560
        c.eax = R32(c.esp + 0x1Cu);  // 005D7557 mov eax, [esp+0x1C]
        c.edi = c.ebx + c.eax * 1;  // 005D755B lea edi, [ebx+eax*1]
        goto loc_005D7579;  // 005D755E jmp 0x005D7579
    }
    c.ecx = c.esi + 0x3u;  // 005D7560 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D7563 push ecx
    Push(c, c.esi);  // 005D7564 push esi
    c.ecx = c.esp + 0x24u;  // 005D7565 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005D756E);  // 005D7569 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005D756E mov edx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x24u);  // 005D7572 mov ebp, [esp+0x24]
    c.edi = c.ebx + c.edx * 1;  // 005D7576 lea edi, [ebx+edx*1]
loc_005D7579:
    c.eax = c.edi;  // 005D7579 mov eax, edi
    c.eax = R32(c.eax);  // 005D757B mov eax, [eax]
    Push(c, c.eax);  // 005D757D push eax
    CallAt(c, R32(0x922210u), 0x005D7584);  // 005D757E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005D7584 add esp, 0x04
    if (c.eax != 0) {  // 005D7589 jz 0x005D75B7
        c.eax = c.esi - 0x1u;  // 005D758B lea eax, [esi-0x01]
        if (c.eax >= c.ebp) {  // 005D7590 jb 0x005D75AB
            c.eax = c.esi + 0x3u;  // 005D7592 lea eax, [esi+0x03]
            Push(c, c.eax);  // 005D7595 push eax
            Push(c, c.esi);  // 005D7596 push esi
            c.ecx = c.esp + 0x24u;  // 005D7597 lea ecx, [esp+0x24]
            CallAt(c, 0x00015A90, 0x005D75A0);  // 005D759B call 0x00015A90
            c.ecx = R32(c.esp + 0x1Cu);  // 005D75A0 mov ecx, [esp+0x1C]
            c.ebp = R32(c.esp + 0x24u);  // 005D75A4 mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ecx * 1;  // 005D75A8 lea edi, [ebx+ecx*1]
        }
        c.edi = R32(c.edi);  // 005D75AB mov edi, [edi]
        Push(c, c.edi);  // 005D75AD push edi
        CallAt(c, R32(0x922540u), 0x005D75B4);  // 005D75AE call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005D75B4 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 005D75B7 inc esi
    c.eax = 0u;  // 005D75B8 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 005D75BA add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 005D75BD lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebp)) ? 1u : 0u);  // 005D75C2 setl al
    if (c.eax != 0) goto loc_005D7550;  // 005D75C7 jnz 0x005D7550
loc_005D75C9:
    c.eax = R32(c.esp + 0x28u);  // 005D75C9 mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005D75CF mov byte ptr [esp+0x3C], 0x00
    if (ua != 0) {  // 005D75D4 jz 0x005D75DF
        Push(c, c.eax);  // 005D75D6 push eax
        CallAt(c, 0x002F5E10, 0x005D75DC);  // 005D75D7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D75DC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 005D75DF mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005D75E5 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != 0) {  // 005D75ED jz 0x005D75F8
        Push(c, c.eax);  // 005D75EF push eax
        CallAt(c, 0x002F5E10, 0x005D75F5);  // 005D75F0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D75F5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 005D75F8 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005D75FC pop edi
    c.esi = Pop(c);  // 005D75FD pop esi
    c.ebp = Pop(c);  // 005D75FE pop ebp
    W32(c.fs_base, c.ecx);  // 005D75FF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D7606 pop ebx
    c.esp = c.esp + 0x30u;  // 005D7607 add esp, 0x30
    return Ret(c);  // 005D760A ret
}

// BroLvl_gela_GetEntArray_DynArray_Resize_ent_evnt01_mine (005D7339): calls the script interface's GScr_GetEntArray ("ent_evnt01_mine_"), DynArray_Resize, Scr_GetEntArray ("pos_evnt01_mine_"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, Scr_StartThread_ent_ptrvec_ORAN, DynArray_Resize, the script interface's Ent_SetFlag20000000, ScrWait_NotifyName ("stop water mines"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the bytes +0x3C, +0x3C of an object it holds (the level object for a notify); threads of BroLvl_gela_SuppressLines_2; in an SEH frame, its script strings released
void BroLvl_gela_GetEntArray_DynArray_Resize_ent_evnt01_mine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_005D7339;
loc_005D7335:
    c.edi = 0u;  // 005D7335 xor edi, edi
    goto loc_005D7340;  // 005D7337 jmp 0x005D7340
loc_005D7339:
    c.esp = c.esp;  // 005D7339 lea esp, [esp]
loc_005D7340:
    Push(c, c.esi);  // 005D7340 push esi
    c.eax = c.esp + 0x14u;  // 005D7341 lea eax, [esp+0x14]
    Push(c, 0x80B7F0u);  // 005D7345 push 0x80B7F0
    Push(c, c.eax);  // 005D734A push eax
    CallAt(c, 0x0011A7D0, 0x005D7350);  // 005D734B call 0x0011A7D0
    Push(c, c.edi);  // 005D7350 push edi
    Push(c, c.edi);  // 005D7351 push edi
    Push(c, c.edi);  // 005D7352 push edi
    Push(c, 0xD786B4Cu);  // 005D7353 push 0xD786B4C
    Push(c, c.eax);  // 005D7358 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 005D7359 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x005D7364);  // 005D735E call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 005D7364 add esp, 0x20
    ua = c.esi; ub = c.ebp;
    c.ebx = c.eax;  // 005D7369 mov ebx, eax
    if (ua >= ub) {  // 005D736B jb 0x005D7382
        c.edx = c.esi + 0x4u;  // 005D736D lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D7370 push edx
        c.eax = c.esi + 0x1u;  // 005D7371 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D7374 push eax
        c.ecx = c.esp + 0x24u;  // 005D7375 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D737E);  // 005D7379 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D737E mov ebp, [esp+0x24]
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005D7382 mov ecx, [esp+0x1C]
    c.edi = c.ecx + c.esi * 4;  // 005D7386 lea edi, [ecx+esi*4]
    c.eax = c.edi;  // 005D7389 mov eax, edi
    c.ecx = c.esp + 0x10u;  // 005D738B lea ecx, [esp+0x10]
    W32(c.eax, c.ebx);  // 005D738F mov [eax], ebx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005D7391 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x005D739B);  // 005D7396 call 0x0011D640
    Push(c, c.esi);  // 005D739B push esi
    c.edx = c.esp + 0x18u;  // 005D739C lea edx, [esp+0x18]
    Push(c, 0x80B7DCu);  // 005D73A0 push 0x80B7DC
    Push(c, c.edx);  // 005D73A5 push edx
    CallAt(c, 0x0011A7D0, 0x005D73AB);  // 005D73A6 call 0x0011A7D0
    Push(c, 0x0u);  // 005D73AB push 0x00
    c.ecx = c.esp + 0x38u;  // 005D73AD lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005D73B1 push ecx
    c.ecx = 0xD786B4Cu;  // 005D73B2 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 005D73B7 push ecx
    Push(c, c.eax);  // 005D73B8 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 005D73B9 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011F5D0, 0x005D73C3);  // 005D73BE call 0x0011F5D0
    c.esp = c.esp + 0x1Cu;  // 005D73C3 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005D73C6 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005D73CA mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x005D73D4);  // 005D73CF call 0x0011D640
    if (c.esi >= c.ebp) {  // 005D73D6 jb 0x005D73F4
        c.edx = c.esi + 0x4u;  // 005D73D8 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D73DB push edx
        c.eax = c.esi + 0x1u;  // 005D73DC lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D73DF push eax
        c.ecx = c.esp + 0x24u;  // 005D73E0 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D73E9);  // 005D73E4 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 005D73E9 mov ecx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x24u);  // 005D73ED mov ebp, [esp+0x24]
        c.edi = c.ecx + c.esi * 4;  // 005D73F1 lea edi, [ecx+esi*4]
    }
    c.ebx = R32(c.edi);  // 005D73F4 mov ebx, [edi]
    Push(c, 0xCu);  // 005D73F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D73FE);  // 005D73F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D73FE add esp, 0x04
    if (c.eax != 0) {  // 005D7403 jz 0x005D7417
        W32(c.eax, 0x7F5BA0u);  // 005D7405 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C9280u);  // 005D740B mov dword ptr [eax+0x04], 0x5C9280
        W32(c.eax + 0x8u, c.ebx);  // 005D7412 mov [eax+0x08], ebx
        goto loc_005D7419;  // 005D7415 jmp 0x005D7419
    }
    c.eax = 0u;  // 005D7417 xor eax, eax
loc_005D7419:
    Push(c, 0x0u);  // 005D7419 push 0x00
    Push(c, c.eax);  // 005D741B push eax
    Push(c, c.ebx);  // 005D741C push ebx
    Push(c, 0x0u);  // 005D741D push 0x00
    Push(c, 0x0u);  // 005D741F push 0x00
    Push(c, 0x0u);  // 005D7421 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D7429);  // 005D7423 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D7429 add esp, 0x18
    if (c.esi >= c.ebp) {  // 005D742E jb 0x005D744C
        c.edx = c.esi + 0x4u;  // 005D7430 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D7433 push edx
        c.eax = c.esi + 0x1u;  // 005D7434 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D7437 push eax
        c.ecx = c.esp + 0x24u;  // 005D7438 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D7441);  // 005D743C call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 005D7441 mov ecx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x24u);  // 005D7445 mov ebp, [esp+0x24]
        c.edi = c.ecx + c.esi * 4;  // 005D7449 lea edi, [ecx+esi*4]
    }
    c.ebx = R32(c.edi);  // 005D744C mov ebx, [edi]
    Push(c, 0x10u);  // 005D744E push 0x10
    CallAt(c, R32(0x922928u), 0x005D7456);  // 005D7450 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7456 add esp, 0x04
    if (c.eax != 0) {  // 005D745B jz 0x005D7476
        c.edx = R32(c.esp + 0x44u);  // 005D745D mov edx, [esp+0x44]
        W32(c.eax, 0x7F4A28u);  // 005D7461 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5BEA60u);  // 005D7467 mov dword ptr [eax+0x04], 0x5BEA60
        W32(c.eax + 0x8u, c.ebx);  // 005D746E mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edx);  // 005D7471 mov [eax+0x0C], edx
        goto loc_005D7478;  // 005D7474 jmp 0x005D7478
    }
    c.eax = 0u;  // 005D7476 xor eax, eax
loc_005D7478:
    Push(c, 0x0u);  // 005D7478 push 0x00
    Push(c, c.eax);  // 005D747A push eax
    Push(c, c.ebx);  // 005D747B push ebx
    Push(c, 0x0u);  // 005D747C push 0x00
    Push(c, 0x0u);  // 005D747E push 0x00
    Push(c, 0x0u);  // 005D7480 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D7488);  // 005D7482 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D7488 add esp, 0x18
    if (c.esi >= c.ebp) {  // 005D748D jb 0x005D74AB
        c.eax = c.esi + 0x4u;  // 005D748F lea eax, [esi+0x04]
        Push(c, c.eax);  // 005D7492 push eax
        c.ecx = c.esi + 0x1u;  // 005D7493 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005D7496 push ecx
        c.ecx = c.esp + 0x24u;  // 005D7497 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D74A0);  // 005D749B call 0x00015A90
        c.edx = R32(c.esp + 0x1Cu);  // 005D74A0 mov edx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x24u);  // 005D74A4 mov ebp, [esp+0x24]
        c.edi = c.edx + c.esi * 4;  // 005D74A8 lea edi, [edx+esi*4]
    }
    c.eax = c.esp + 0x28u;  // 005D74AB lea eax, [esp+0x28]
    Push(c, c.eax);  // 005D74AF push eax
    Push(c, c.ecx);  // 005D74B0 push ecx
    c.ecx = R32(c.edi);  // 005D74B1 mov ecx, [edi]
    c.eax = c.esp;  // 005D74B3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D74B5 mov [esp+0x20], esp
    Push(c, 0x5C9490u);  // 005D74B9 push 0x5C9490
    Push(c, 0x0u);  // 005D74BE push 0x00
    Push(c, 0x0u);  // 005D74C0 push 0x00
    Push(c, 0x0u);  // 005D74C2 push 0x00
    Push(c, 0x0u);  // 005D74C4 push 0x00
    W32(c.eax, c.ecx);  // 005D74C6 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x005D74CD);  // 005D74C8 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 005D74CD add esp, 0x1C
    if (c.esi >= c.ebp) {  // 005D74D2 jb 0x005D74F0
        c.edx = c.esi + 0x4u;  // 005D74D4 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D74D7 push edx
        c.eax = c.esi + 0x1u;  // 005D74D8 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D74DB push eax
        c.ecx = c.esp + 0x24u;  // 005D74DC lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005D74E5);  // 005D74E0 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 005D74E5 mov ecx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x24u);  // 005D74E9 mov ebp, [esp+0x24]
        c.edi = c.ecx + c.esi * 4;  // 005D74ED lea edi, [ecx+esi*4]
    }
    c.eax = R32(c.edi);  // 005D74F0 mov eax, [edi]
    Push(c, 0x0u);  // 005D74F2 push 0x00
    Push(c, 0x1u);  // 005D74F4 push 0x01
    Push(c, c.eax);  // 005D74F6 push eax
    CallAt(c, R32(0x9223A4u), 0x005D74FD);  // 005D74F7 call [0x009223A4]
    c.esp = c.esp + 0xCu;  // 005D74FD add esp, 0x0C
    c.esi = c.esi + 1u;  // 005D7500 inc esi
    c.eax = 0u;  // 005D7501 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xEu)) ? 1u : 0u);  // 005D7506 setl al
    if (c.eax != 0) goto loc_005D7335;  // 005D750B jnz 0x005D7335
    c.eax = R32(0x921EBCu);  // 005D7511 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D7518 jz 0x005D751F
        c.ecx = c.eax + 0x4u;  // 005D751A lea ecx, [eax+0x04]
        goto loc_005D7521;  // 005D751D jmp 0x005D7521
    }
    c.ecx = 0u;  // 005D751F xor ecx, ecx
loc_005D7521:
    c.edx = R32(c.ecx);  // 005D7521 mov edx, [ecx]
    Push(c, 0x80B7C8u);  // 005D7523 push 0x80B7C8
    Push(c, c.ecx);  // 005D7528 push ecx
    c.eax = c.esp;  // 005D7529 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D752B mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005D752F mov [eax], edx
    CallAt(c, 0x0011E750, 0x005D7536);  // 005D7531 call 0x0011E750
    c.eax = 0u;  // 005D7536 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005D7538 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 005D753D setnle al
    if (c.eax == 0) goto loc_005D75C9;  // 005D7542 jz 0x005D75C9
    c.ebx = 0u;  // 005D7548 xor ebx, ebx
    c.esi = 0x1u;  // 005D754A mov esi, 0x01
loc_005D7550:
    c.eax = c.esi - 0x1u;  // 005D7550 lea eax, [esi-0x01]
    if (c.eax < c.ebp) {  // 005D7555 jnb 0x005D7560
        c.eax = R32(c.esp + 0x1Cu);  // 005D7557 mov eax, [esp+0x1C]
        c.edi = c.ebx + c.eax * 1;  // 005D755B lea edi, [ebx+eax*1]
        goto loc_005D7579;  // 005D755E jmp 0x005D7579
    }
    c.ecx = c.esi + 0x3u;  // 005D7560 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D7563 push ecx
    Push(c, c.esi);  // 005D7564 push esi
    c.ecx = c.esp + 0x24u;  // 005D7565 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005D756E);  // 005D7569 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005D756E mov edx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x24u);  // 005D7572 mov ebp, [esp+0x24]
    c.edi = c.ebx + c.edx * 1;  // 005D7576 lea edi, [ebx+edx*1]
loc_005D7579:
    c.eax = c.edi;  // 005D7579 mov eax, edi
    c.eax = R32(c.eax);  // 005D757B mov eax, [eax]
    Push(c, c.eax);  // 005D757D push eax
    CallAt(c, R32(0x922210u), 0x005D7584);  // 005D757E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005D7584 add esp, 0x04
    if (c.eax != 0) {  // 005D7589 jz 0x005D75B7
        c.eax = c.esi - 0x1u;  // 005D758B lea eax, [esi-0x01]
        if (c.eax >= c.ebp) {  // 005D7590 jb 0x005D75AB
            c.eax = c.esi + 0x3u;  // 005D7592 lea eax, [esi+0x03]
            Push(c, c.eax);  // 005D7595 push eax
            Push(c, c.esi);  // 005D7596 push esi
            c.ecx = c.esp + 0x24u;  // 005D7597 lea ecx, [esp+0x24]
            CallAt(c, 0x00015A90, 0x005D75A0);  // 005D759B call 0x00015A90
            c.ecx = R32(c.esp + 0x1Cu);  // 005D75A0 mov ecx, [esp+0x1C]
            c.ebp = R32(c.esp + 0x24u);  // 005D75A4 mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ecx * 1;  // 005D75A8 lea edi, [ebx+ecx*1]
        }
        c.edi = R32(c.edi);  // 005D75AB mov edi, [edi]
        Push(c, c.edi);  // 005D75AD push edi
        CallAt(c, R32(0x922540u), 0x005D75B4);  // 005D75AE call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005D75B4 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 005D75B7 inc esi
    c.eax = 0u;  // 005D75B8 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 005D75BA add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 005D75BD lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebp)) ? 1u : 0u);  // 005D75C2 setl al
    if (c.eax != 0) goto loc_005D7550;  // 005D75C7 jnz 0x005D7550
loc_005D75C9:
    c.eax = R32(c.esp + 0x28u);  // 005D75C9 mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005D75CF mov byte ptr [esp+0x3C], 0x00
    if (ua != 0) {  // 005D75D4 jz 0x005D75DF
        Push(c, c.eax);  // 005D75D6 push eax
        CallAt(c, 0x002F5E10, 0x005D75DC);  // 005D75D7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D75DC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 005D75DF mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005D75E5 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != 0) {  // 005D75ED jz 0x005D75F8
        Push(c, c.eax);  // 005D75EF push eax
        CallAt(c, 0x002F5E10, 0x005D75F5);  // 005D75F0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D75F5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 005D75F8 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005D75FC pop edi
    c.esi = Pop(c);  // 005D75FD pop esi
    c.ebp = Pop(c);  // 005D75FE pop ebp
    W32(c.fs_base, c.ecx);  // 005D75FF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D7606 pop ebx
    c.esp = c.esp + 0x30u;  // 005D7607 add esp, 0x30
    return Ret(c);  // 005D760A ret
}

// BroLvl_gela_Event2AssaultMgNest (005DEAC0): calls BroLvl_gela_WaitTriggerOff ("trig_evnt02_assault_mg_nest"), BroLvl_gela_SetFriendlyChain, DynArray_Resize, the script interface's Ent_SetSightFlags, DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_gela_WaitNotify_5BD690 ("trig_evnt02_mg_nest_start"), the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_DEN_Watchthatf"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt02_kcheck200"), the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_Nowyallmademema"), BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_gela_Event2MgNest1, BroLvl_gela_Event2MgNest2, BroLvl_gela_Event2Igc, BroLvl_gela_Event2MgNest3; in an SEH frame, its script strings released
void BroLvl_gela_Event2AssaultMgNest(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DEAC0 push 0xFFFFFFFF
    Push(c, 0x3512F4u);  // 005DEAC2 push 0x3512F4
    c.eax = R32(c.fs_base);  // 005DEAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DEACD push eax
    W32(c.fs_base, c.esp);  // 005DEACE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DEAD5 push ecx
    Push(c, c.esi);  // 005DEAD6 push esi
    Push(c, c.edi);  // 005DEAD7 push edi
    Push(c, c.ecx);  // 005DEAD8 push ecx
    c.ecx = c.esp;  // 005DEAD9 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DEADB mov [esp+0x0C], esp
    Push(c, 0x80C42Cu);  // 005DEADF push 0x80C42C
    CallAt(c, 0x0011EB50, 0x005DEAE9);  // 005DEAE4 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DEAEE);  // 005DEAE9 call 0x005BD600
    c.ecx = c.esp;  // 005DEAEE mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DEAF0 mov [esp+0x0C], esp
    Push(c, 0x80C428u);  // 005DEAF4 push 0x80C428
    CallAt(c, 0x0011EB50, 0x005DEAFE);  // 005DEAF9 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DEB03);  // 005DEAFE call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DEB03 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005DEB08 mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005DEB0E xor edx, edx
    c.esp = c.esp + 0x4u;  // 005DEB10 add esp, 0x04
    c.esi = 0u;  // 005DEB13 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005DEB17 setnle dl
    c.ecx = c.edx;  // 005DEB1A mov ecx, edx
    if (c.ecx == 0) goto loc_005DEB71;  // 005DEB1E jz 0x005DEB71
loc_005DEB20:
    c.edi = c.eax + 0x8ACu;  // 005DEB20 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005DEB29 jnb 0x005DEB32
        c.eax = R32(c.edi);  // 005DEB2B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005DEB2D lea eax, [eax+esi*4]
        goto loc_005DEB46;  // 005DEB30 jmp 0x005DEB46
    }
    c.eax = c.esi + 0x1u;  // 005DEB32 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DEB35 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DEB38 push ecx
    Push(c, c.eax);  // 005DEB39 push eax
    c.ecx = c.edi;  // 005DEB3A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005DEB41);  // 005DEB3C call 0x00015A90
    c.edx = R32(c.edi);  // 005DEB41 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005DEB43 lea eax, [edx+esi*4]
loc_005DEB46:
    c.eax = R32(c.eax);  // 005DEB46 mov eax, [eax]
    Push(c, 0x0u);  // 005DEB48 push 0x00
    Push(c, 0x1u);  // 005DEB4A push 0x01
    Push(c, 0x0u);  // 005DEB4C push 0x00
    Push(c, c.eax);  // 005DEB4E push eax
    CallAt(c, R32(0x9223A0u), 0x005DEB55);  // 005DEB4F call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005DEB55 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005DEB5A mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005DEB60 add esp, 0x10
    c.edx = 0u;  // 005DEB63 xor edx, edx
    c.esi = c.esi + 1u;  // 005DEB65 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005DEB68 setl dl
    c.ecx = c.edx;  // 005DEB6B mov ecx, edx
    if (c.ecx != 0) goto loc_005DEB20;  // 005DEB6F jnz 0x005DEB20
loc_005DEB71:
    c.ecx = R32(c.eax + 0x878u);  // 005DEB71 mov ecx, [eax+0x878]
    c.edx = 0u;  // 005DEB77 xor edx, edx
    c.esi = 0u;  // 005DEB79 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005DEB7D setnle dl
    c.ecx = c.edx;  // 005DEB80 mov ecx, edx
    if (c.ecx == 0) goto loc_005DEBE1;  // 005DEB84 jz 0x005DEBE1
    goto loc_005DEB90;  // 005DEB86 jmp 0x005DEB90
loc_005DEB90:
    c.edi = c.eax + 0x870u;  // 005DEB90 lea edi, [eax+0x870]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005DEB99 jnb 0x005DEBA2
        c.eax = R32(c.edi);  // 005DEB9B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005DEB9D lea eax, [eax+esi*4]
        goto loc_005DEBB6;  // 005DEBA0 jmp 0x005DEBB6
    }
    c.eax = c.esi + 0x1u;  // 005DEBA2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DEBA5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DEBA8 push ecx
    Push(c, c.eax);  // 005DEBA9 push eax
    c.ecx = c.edi;  // 005DEBAA mov ecx, edi
    CallAt(c, 0x00015A90, 0x005DEBB1);  // 005DEBAC call 0x00015A90
    c.edx = R32(c.edi);  // 005DEBB1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005DEBB3 lea eax, [edx+esi*4]
loc_005DEBB6:
    c.eax = R32(c.eax);  // 005DEBB6 mov eax, [eax]
    Push(c, 0x0u);  // 005DEBB8 push 0x00
    Push(c, 0x1u);  // 005DEBBA push 0x01
    Push(c, 0x0u);  // 005DEBBC push 0x00
    Push(c, c.eax);  // 005DEBBE push eax
    CallAt(c, R32(0x9223A0u), 0x005DEBC5);  // 005DEBBF call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005DEBC5 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005DEBCA mov ecx, [eax+0x878]
    c.esp = c.esp + 0x10u;  // 005DEBD0 add esp, 0x10
    c.edx = 0u;  // 005DEBD3 xor edx, edx
    c.esi = c.esi + 1u;  // 005DEBD5 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005DEBD8 setl dl
    c.ecx = c.edx;  // 005DEBDB mov ecx, edx
    if (c.ecx != 0) goto loc_005DEB90;  // 005DEBDF jnz 0x005DEB90
loc_005DEBE1:
    c.eax = 0x93C97595u;  // 005DEBE1 mov eax, 0x93C97595
    Push(c, c.eax);  // 005DEBE6 push eax
    Push(c, c.ecx);  // 005DEBE7 push ecx
    c.ecx = c.esp;  // 005DEBE8 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DEBEA mov [esp+0x10], esp
    Push(c, 0x80C40Cu);  // 005DEBEE push 0x80C40C
    CallAt(c, 0x0011EB50, 0x005DEBF8);  // 005DEBF3 call 0x0011EB50
    CallAt(c, 0x005BD690, 0x005DEBFD);  // 005DEBF8 call 0x005BD690
    c.esp = c.esp + 0x8u;  // 005DEBFD add esp, 0x08
    Push(c, 0x80C3F4u);  // 005DEC00 push 0x80C3F4
    c.ecx = c.esp + 0xCu;  // 005DEC05 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DEC0E);  // 005DEC09 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DEC0E mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005DEC13 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005DEC19 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005DEC1B push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005DEC20 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005DEC24 push ecx
    Push(c, c.eax);  // 005DEC25 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005DEC26 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005DEC34);  // 005DEC2E call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005DEC34 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005DEC37 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005DEC3A lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.edi);  // 005DEC3E mov [esp+0x14], edi
    CallAt(c, 0x0011D640, 0x005DEC47);  // 005DEC42 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DEC47 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005DEC4E jz 0x005DEC55
        c.eax = c.eax + 0x4u;  // 005DEC50 add eax, 0x04
        goto loc_005DEC57;  // 005DEC53 jmp 0x005DEC57
    }
    c.eax = 0u;  // 005DEC55 xor eax, eax
loc_005DEC57:
    c.esi = R32(c.eax);  // 005DEC57 mov esi, [eax]
    Push(c, 0xCu);  // 005DEC59 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DEC61);  // 005DEC5B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DEC61 add esp, 0x04
    if (c.eax != 0) {  // 005DEC66 jz 0x005DEC7A
        W32(c.eax, 0x7F5BA0u);  // 005DEC68 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CA700u);  // 005DEC6E mov dword ptr [eax+0x04], 0x5CA700
        W32(c.eax + 0x8u, c.esi);  // 005DEC75 mov [eax+0x08], esi
        goto loc_005DEC7C;  // 005DEC78 jmp 0x005DEC7C
    }
    c.eax = 0u;  // 005DEC7A xor eax, eax
loc_005DEC7C:
    Push(c, 0x0u);  // 005DEC7C push 0x00
    Push(c, c.eax);  // 005DEC7E push eax
    Push(c, c.esi);  // 005DEC7F push esi
    Push(c, 0x0u);  // 005DEC80 push 0x00
    Push(c, 0x0u);  // 005DEC82 push 0x00
    Push(c, 0x0u);  // 005DEC84 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DEC8C);  // 005DEC86 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DEC8C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DEC91 add esp, 0x18
    if (c.eax != 0) {  // 005DEC96 jz 0x005DEC9D
        c.eax = c.eax + 0x4u;  // 005DEC98 add eax, 0x04
        goto loc_005DEC9F;  // 005DEC9B jmp 0x005DEC9F
    }
    c.eax = 0u;  // 005DEC9D xor eax, eax
loc_005DEC9F:
    c.esi = R32(c.eax);  // 005DEC9F mov esi, [eax]
    Push(c, 0xCu);  // 005DECA1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DECA9);  // 005DECA3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DECA9 add esp, 0x04
    if (c.eax != 0) {  // 005DECAE jz 0x005DECC2
        W32(c.eax, 0x7F5BA0u);  // 005DECB0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CAC20u);  // 005DECB6 mov dword ptr [eax+0x04], 0x5CAC20
        W32(c.eax + 0x8u, c.esi);  // 005DECBD mov [eax+0x08], esi
        goto loc_005DECC4;  // 005DECC0 jmp 0x005DECC4
    }
    c.eax = 0u;  // 005DECC2 xor eax, eax
loc_005DECC4:
    Push(c, 0x0u);  // 005DECC4 push 0x00
    Push(c, c.eax);  // 005DECC6 push eax
    Push(c, c.esi);  // 005DECC7 push esi
    Push(c, 0x0u);  // 005DECC8 push 0x00
    Push(c, 0x0u);  // 005DECCA push 0x00
    Push(c, 0x0u);  // 005DECCC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DECD4);  // 005DECCE call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DECD4 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DECD9 add esp, 0x18
    if (c.eax != 0) {  // 005DECDE jz 0x005DECE5
        c.eax = c.eax + 0x4u;  // 005DECE0 add eax, 0x04
        goto loc_005DECE7;  // 005DECE3 jmp 0x005DECE7
    }
    c.eax = 0u;  // 005DECE5 xor eax, eax
loc_005DECE7:
    c.esi = R32(c.eax);  // 005DECE7 mov esi, [eax]
    Push(c, 0xCu);  // 005DECE9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DECF1);  // 005DECEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DECF1 add esp, 0x04
    if (c.eax != 0) {  // 005DECF6 jz 0x005DED0A
        W32(c.eax, 0x7F5BA0u);  // 005DECF8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CB0C0u);  // 005DECFE mov dword ptr [eax+0x04], 0x5CB0C0
        W32(c.eax + 0x8u, c.esi);  // 005DED05 mov [eax+0x08], esi
        goto loc_005DED0C;  // 005DED08 jmp 0x005DED0C
    }
    c.eax = 0u;  // 005DED0A xor eax, eax
loc_005DED0C:
    Push(c, 0x0u);  // 005DED0C push 0x00
    Push(c, c.eax);  // 005DED0E push eax
    Push(c, c.esi);  // 005DED0F push esi
    Push(c, 0x0u);  // 005DED10 push 0x00
    Push(c, 0x0u);  // 005DED12 push 0x00
    Push(c, 0x0u);  // 005DED14 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DED1C);  // 005DED16 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005DED1C add esp, 0x14
    c.ecx = c.esp;  // 005DED1F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DED21 mov [esp+0x0C], esp
    Push(c, 0x80C3DCu);  // 005DED25 push 0x80C3DC
    CallAt(c, 0x0011EB50, 0x005DED2F);  // 005DED2A call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005DED34);  // 005DED2F call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005DED34 add esp, 0x04
    Push(c, 0x800888u);  // 005DED37 push 0x800888
    c.ecx = c.esp + 0xCu;  // 005DED3C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DED45);  // 005DED40 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DED45 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005DED4B mov eax, [edx+0x8B8]
    Push(c, 0x0u);  // 005DED51 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005DED53 push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005DED58 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005DED5C push ecx
    Push(c, c.eax);  // 005DED5D push eax
    W32(c.esp + 0x24u, 0x1u);  // 005DED5E mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005DED6C);  // 005DED66 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DED6C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005DED6F lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.edi);  // 005DED73 mov [esp+0x14], edi
    CallAt(c, 0x0011D640, 0x005DED7C);  // 005DED77 call 0x0011D640
    Push(c, c.ecx);  // 005DED7C push ecx
    c.ecx = c.esp;  // 005DED7D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DED7F mov [esp+0x0C], esp
    Push(c, 0x80C428u);  // 005DED83 push 0x80C428
    CallAt(c, 0x0011EB50, 0x005DED8D);  // 005DED88 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DED92);  // 005DED8D call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DED92 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DED97 add esp, 0x04
    if (c.eax != 0) {  // 005DED9C jz 0x005DEDA3
        c.eax = c.eax + 0x4u;  // 005DED9E add eax, 0x04
        goto loc_005DEDA5;  // 005DEDA1 jmp 0x005DEDA5
    }
    c.eax = 0u;  // 005DEDA3 xor eax, eax
loc_005DEDA5:
    c.esi = R32(c.eax);  // 005DEDA5 mov esi, [eax]
    Push(c, 0xCu);  // 005DEDA7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DEDAF);  // 005DEDA9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DEDAF add esp, 0x04
    if (c.eax != 0) {  // 005DEDB4 jz 0x005DEDC8
        W32(c.eax, 0x7F5BA0u);  // 005DEDB6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D7680u);  // 005DEDBC mov dword ptr [eax+0x04], 0x5D7680
        W32(c.eax + 0x8u, c.esi);  // 005DEDC3 mov [eax+0x08], esi
        goto loc_005DEDCA;  // 005DEDC6 jmp 0x005DEDCA
    }
    c.eax = 0u;  // 005DEDC8 xor eax, eax
loc_005DEDCA:
    Push(c, 0x0u);  // 005DEDCA push 0x00
    Push(c, c.eax);  // 005DEDCC push eax
    Push(c, c.esi);  // 005DEDCD push esi
    Push(c, 0x0u);  // 005DEDCE push 0x00
    Push(c, 0x0u);  // 005DEDD0 push 0x00
    Push(c, 0x0u);  // 005DEDD2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DEDDA);  // 005DEDD4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 005DEDDA mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 005DEDDE add esp, 0x18
    c.edi = Pop(c);  // 005DEDE1 pop edi
    W32(c.fs_base, c.ecx);  // 005DEDE2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DEDE9 pop esi
    c.esp = c.esp + 0x10u;  // 005DEDEA add esp, 0x10
    return Ret(c);  // 005DEDED ret
}

// BroLvl_gela_Event2BunkerExit (005DF190): calls BroLvl_gela_WaitTriggerOff ("trig_evnt02_bunker_exit"), DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_gela_KickDoor ("nod_door_event03_1", "door_event03_1"), Scr_WaitFrames, DynArray_Resize, ScrField_h602384d4, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_TAC_05_FireAndMan"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_gela_Event3TrenchAPosCheck; in an SEH frame, its script strings released
void BroLvl_gela_Event2BunkerExit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DF190 push 0xFFFFFFFF
    Push(c, 0x351338u);  // 005DF192 push 0x351338
    c.eax = R32(c.fs_base);  // 005DF197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DF19D push eax
    W32(c.fs_base, c.esp);  // 005DF19E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005DF1A5 sub esp, 0x14
    Push(c, c.esi);  // 005DF1A8 push esi
    Push(c, c.edi);  // 005DF1A9 push edi
    Push(c, c.ecx);  // 005DF1AA push ecx
    c.ecx = c.esp;  // 005DF1AB mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DF1AD mov [esp+0x0C], esp
    Push(c, 0x80C4E0u);  // 005DF1B1 push 0x80C4E0
    CallAt(c, 0x0011EB50, 0x005DF1BB);  // 005DF1B6 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DF1C0);  // 005DF1BB call 0x005BD600
    c.ecx = R32(0x921EBCu);  // 005DF1C0 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005DF1C6 mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005DF1CC xor edx, edx
    c.esp = c.esp + 0x4u;  // 005DF1CE add esp, 0x04
    c.esi = 0u;  // 005DF1D1 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005DF1D5 setnle dl
    c.eax = c.edx;  // 005DF1D8 mov eax, edx
    if (c.eax == 0) goto loc_005DF237;  // 005DF1DC jz 0x005DF237
    c.edi = c.edi;  // 005DF1DE mov edi, edi
loc_005DF1E0:
    c.eax = R32(c.ecx + 0x8B4u);  // 005DF1E0 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005DF1E8 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005DF1EE jnb 0x005DF1F7
        c.eax = R32(c.edi);  // 005DF1F0 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005DF1F2 lea eax, [eax+esi*4]
        goto loc_005DF20B;  // 005DF1F5 jmp 0x005DF20B
    }
    c.eax = c.esi + 0x1u;  // 005DF1F7 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DF1FA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DF1FD push ecx
    Push(c, c.eax);  // 005DF1FE push eax
    c.ecx = c.edi;  // 005DF1FF mov ecx, edi
    CallAt(c, 0x00015A90, 0x005DF206);  // 005DF201 call 0x00015A90
    c.edx = R32(c.edi);  // 005DF206 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005DF208 lea eax, [edx+esi*4]
loc_005DF20B:
    c.eax = R32(c.eax);  // 005DF20B mov eax, [eax]
    Push(c, 0x0u);  // 005DF20D push 0x00
    Push(c, 0x1u);  // 005DF20F push 0x01
    Push(c, 0x1u);  // 005DF211 push 0x01
    Push(c, c.eax);  // 005DF213 push eax
    CallAt(c, R32(0x9223A0u), 0x005DF21A);  // 005DF214 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005DF21A mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005DF220 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005DF226 add esp, 0x10
    c.edx = 0u;  // 005DF229 xor edx, edx
    c.esi = c.esi + 1u;  // 005DF22B inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005DF22E setl dl
    c.eax = c.edx;  // 005DF231 mov eax, edx
    if (c.eax != 0) goto loc_005DF1E0;  // 005DF235 jnz 0x005DF1E0
loc_005DF237:
    c.xmm[0] = X86Xmm{};  // 005DF237 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005DF23A movss xmm1, dword ptr [0x0083EFCC]
    c.eax = 0u;  // 005DF242 xor eax, eax
    Push(c, c.eax);  // 005DF244 push eax
    Push(c, c.ecx);  // 005DF245 push ecx
    c.eax = c.esp;  // 005DF246 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005DF248 mov [esp+0x10], esp
    c.esp = c.esp - 0xCu;  // 005DF24C sub esp, 0x0C
    W8(c.eax, uint8_t(0x1u));  // 005DF24F mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 005DF252 mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005DF254 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 005DF25A mov ecx, [esp+0x24]
    W32(c.eax, c.ecx);  // 005DF25E mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 005DF260 movss [esp+0x28], xmm1
    c.edx = R32(c.esp + 0x28u);  // 005DF266 mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005DF26A movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 005DF270 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005DF274 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005DF275 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005DF278 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005DF27B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005DF27D mov [esp+0x20], esp
    Push(c, 0x80C4CCu);  // 005DF281 push 0x80C4CC
    CallAt(c, 0x0011EB50, 0x005DF28B);  // 005DF286 call 0x0011EB50
    Push(c, c.ecx);  // 005DF28B push ecx
    c.ecx = c.esp;  // 005DF28C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005DF28E mov [esp+0x28], esp
    Push(c, 0x80BBB8u);  // 005DF292 push 0x80BBB8
    W32(c.esp + 0x44u, 0x0u);  // 005DF297 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x005DF2A4);  // 005DF29F call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DF2A4 mov edx, [0x00921EBC]
    Push(c, c.ecx);  // 005DF2AA push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005DF2AB mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005DF2B1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005DF2B3 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005DF2B7 mov [eax], ecx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005DF2B9 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x005DDBD0, 0x005DF2C6);  // 005DF2C1 call 0x005DDBD0
    Push(c, 0x0u);  // 005DF2C6 push 0x00
    CallAt(c, 0x0011E540, 0x005DF2CD);  // 005DF2C8 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005DF2CD mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005DF2D2 mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005DF2D8 xor edx, edx
    c.esp = c.esp + 0x24u;  // 005DF2DA add esp, 0x24
    c.esi = 0u;  // 005DF2DD xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005DF2E1 setnle dl
    c.ecx = c.edx;  // 005DF2E4 mov ecx, edx
    if (c.ecx == 0) goto loc_005DF345;  // 005DF2E8 jz 0x005DF345
    c.ebx = c.ebx;  // 005DF2EA lea ebx, [ebx]
loc_005DF2F0:
    c.edi = c.eax + 0x8ACu;  // 005DF2F0 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005DF2F9 jnb 0x005DF302
        c.eax = R32(c.edi);  // 005DF2FB mov eax, [edi]
        c.ecx = c.eax + c.esi * 4;  // 005DF2FD lea ecx, [eax+esi*4]
        goto loc_005DF316;  // 005DF300 jmp 0x005DF316
    }
    c.eax = c.esi + 0x1u;  // 005DF302 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DF305 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DF308 push ecx
    Push(c, c.eax);  // 005DF309 push eax
    c.ecx = c.edi;  // 005DF30A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005DF311);  // 005DF30C call 0x00015A90
    c.edx = R32(c.edi);  // 005DF311 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 005DF313 lea ecx, [edx+esi*4]
loc_005DF316:
    Push(c, c.ecx);  // 005DF316 push ecx
    c.ecx = R32(c.ecx);  // 005DF317 mov ecx, [ecx]
    c.eax = c.esp;  // 005DF319 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005DF31B mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005DF31F mov [eax], ecx
    CallAt(c, 0x0018EEE0, 0x005DF326);  // 005DF321 call 0x0018EEE0
    W8(c.eax, uint8_t(0x0u));  // 005DF326 mov byte ptr [eax], 0x00
    c.eax = R32(0x921EBCu);  // 005DF329 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005DF32E mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005DF334 add esp, 0x04
    c.edx = 0u;  // 005DF337 xor edx, edx
    c.esi = c.esi + 1u;  // 005DF339 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005DF33C setl dl
    c.ecx = c.edx;  // 005DF33F mov ecx, edx
    if (c.ecx != 0) goto loc_005DF2F0;  // 005DF343 jnz 0x005DF2F0
loc_005DF345:
    Push(c, 0x80C4B0u);  // 005DF345 push 0x80C4B0
    c.ecx = c.esp + 0xCu;  // 005DF34A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DF353);  // 005DF34E call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DF353 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005DF358 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005DF35E push 0x00
    Push(c, 0x9BCFE79Fu);  // 005DF360 push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005DF365 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005DF369 push ecx
    Push(c, c.eax);  // 005DF36A push eax
    W32(c.esp + 0x34u, 0x1u);  // 005DF36B mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x92220Cu), 0x005DF379);  // 005DF373 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DF379 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005DF37C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005DF380 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DF38D);  // 005DF388 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DF38D mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005DF394 jz 0x005DF39B
        c.eax = c.eax + 0x4u;  // 005DF396 add eax, 0x04
        goto loc_005DF39D;  // 005DF399 jmp 0x005DF39D
    }
    c.eax = 0u;  // 005DF39B xor eax, eax
loc_005DF39D:
    c.esi = R32(c.eax);  // 005DF39D mov esi, [eax]
    Push(c, 0xCu);  // 005DF39F push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF3A7);  // 005DF3A1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF3A7 add esp, 0x04
    if (c.eax != 0) {  // 005DF3AC jz 0x005DF3C0
        W32(c.eax, 0x7F5BA0u);  // 005DF3AE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BF370u);  // 005DF3B4 mov dword ptr [eax+0x04], 0x5BF370
        W32(c.eax + 0x8u, c.esi);  // 005DF3BB mov [eax+0x08], esi
        goto loc_005DF3C2;  // 005DF3BE jmp 0x005DF3C2
    }
    c.eax = 0u;  // 005DF3C0 xor eax, eax
loc_005DF3C2:
    Push(c, 0x0u);  // 005DF3C2 push 0x00
    Push(c, c.eax);  // 005DF3C4 push eax
    Push(c, c.esi);  // 005DF3C5 push esi
    Push(c, 0x0u);  // 005DF3C6 push 0x00
    Push(c, 0x0u);  // 005DF3C8 push 0x00
    Push(c, 0x0u);  // 005DF3CA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF3D2);  // 005DF3CC call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005DF3D2 add esp, 0x14
    c.ecx = c.esp;  // 005DF3D5 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DF3D7 mov [esp+0x10], esp
    Push(c, 0x80C4ACu);  // 005DF3DB push 0x80C4AC
    CallAt(c, 0x0011EB50, 0x005DF3E5);  // 005DF3E0 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DF3EA);  // 005DF3E5 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DF3EA mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DF3EF add esp, 0x04
    if (c.eax != 0) {  // 005DF3F4 jz 0x005DF3FB
        c.eax = c.eax + 0x4u;  // 005DF3F6 add eax, 0x04
        goto loc_005DF3FD;  // 005DF3F9 jmp 0x005DF3FD
    }
    c.eax = 0u;  // 005DF3FB xor eax, eax
loc_005DF3FD:
    c.esi = R32(c.eax);  // 005DF3FD mov esi, [eax]
    Push(c, 0xCu);  // 005DF3FF push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF407);  // 005DF401 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF407 add esp, 0x04
    if (c.eax != 0) {  // 005DF40C jz 0x005DF420
        W32(c.eax, 0x7F5BA0u);  // 005DF40E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D5D80u);  // 005DF414 mov dword ptr [eax+0x04], 0x5D5D80
        W32(c.eax + 0x8u, c.esi);  // 005DF41B mov [eax+0x08], esi
        goto loc_005DF422;  // 005DF41E jmp 0x005DF422
    }
    c.eax = 0u;  // 005DF420 xor eax, eax
loc_005DF422:
    Push(c, 0x0u);  // 005DF422 push 0x00
    Push(c, c.eax);  // 005DF424 push eax
    Push(c, c.esi);  // 005DF425 push esi
    Push(c, 0x0u);  // 005DF426 push 0x00
    Push(c, 0x0u);  // 005DF428 push 0x00
    Push(c, 0x0u);  // 005DF42A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF432);  // 005DF42C call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DF432 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DF437 add esp, 0x18
    if (c.eax != 0) {  // 005DF43C jz 0x005DF443
        c.eax = c.eax + 0x4u;  // 005DF43E add eax, 0x04
        goto loc_005DF445;  // 005DF441 jmp 0x005DF445
    }
    c.eax = 0u;  // 005DF443 xor eax, eax
loc_005DF445:
    c.esi = R32(c.eax);  // 005DF445 mov esi, [eax]
    Push(c, 0xCu);  // 005DF447 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF44F);  // 005DF449 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF44F add esp, 0x04
    if (c.eax != 0) {  // 005DF454 jz 0x005DF468
        W32(c.eax, 0x7F5BA0u);  // 005DF456 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D99C0u);  // 005DF45C mov dword ptr [eax+0x04], 0x5D99C0
        W32(c.eax + 0x8u, c.esi);  // 005DF463 mov [eax+0x08], esi
        goto loc_005DF46A;  // 005DF466 jmp 0x005DF46A
    }
    c.eax = 0u;  // 005DF468 xor eax, eax
loc_005DF46A:
    Push(c, 0x0u);  // 005DF46A push 0x00
    Push(c, c.eax);  // 005DF46C push eax
    Push(c, c.esi);  // 005DF46D push esi
    Push(c, 0x0u);  // 005DF46E push 0x00
    Push(c, 0x0u);  // 005DF470 push 0x00
    Push(c, 0x0u);  // 005DF472 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF47A);  // 005DF474 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005DF47A mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005DF47E add esp, 0x18
    c.edi = Pop(c);  // 005DF481 pop edi
    W32(c.fs_base, c.ecx);  // 005DF482 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DF489 pop esi
    c.esp = c.esp + 0x20u;  // 005DF48A add esp, 0x20
    return Ret(c);  // 005DF48D ret
}

// BroLvl_gela_IntroGunnerDie_2 (005DF6A0): calls Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, ScrField_deathanim, Scr_Wait, the script interface's GScr_PlaySound ("GEL_Event1_Gunner_Die"), the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3F000000); threads of BroLvl_gela_Event3TrenchBCharge; in an SEH frame, its script strings released
void BroLvl_gela_IntroGunnerDie_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DF6A0 push 0xFFFFFFFF
    Push(c, 0x35136Cu);  // 005DF6A2 push 0x35136C
    c.eax = R32(c.fs_base);  // 005DF6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DF6AD push eax
    W32(c.fs_base, c.esp);  // 005DF6AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005DF6B5 sub esp, 0x10
    Push(c, c.esi);  // 005DF6B8 push esi
    c.esi = R32(0x921EBCu);  // 005DF6B9 mov esi, [0x00921EBC]
    Push(c, c.edi);  // 005DF6BF push edi
    c.eax = c.esp + 0x8u;  // 005DF6C0 lea eax, [esp+0x08]
    Push(c, 0x7F64F4u);  // 005DF6C4 push 0x7F64F4
    Push(c, c.eax);  // 005DF6C9 push eax
    c.esi = c.esi + 0x8A4u;  // 005DF6CA add esi, 0x8A4
    CallAt(c, 0x0011D890, 0x005DF6D5);  // 005DF6D0 call 0x0011D890
    c.eax = R32(c.eax);  // 005DF6D5 mov eax, [eax]
    c.esi = R32(c.esi);  // 005DF6D7 mov esi, [esi]
    Push(c, c.eax);  // 005DF6D9 push eax
    Push(c, c.esi);  // 005DF6DA push esi
    CallAt(c, R32(0x9221A4u), 0x005DF6E1);  // 005DF6DB call [0x009221A4]
    c.ecx = R32(0x921EBCu);  // 005DF6E1 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8A4u);  // 005DF6E7 mov edx, [ecx+0x8A4]
    c.esp = c.esp + 0xCu;  // 005DF6ED add esp, 0x0C
    c.eax = c.esp;  // 005DF6F0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005DF6F2 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 005DF6F6 mov [eax], edx
    CallAt(c, 0x001A3ED0, 0x005DF6FD);  // 005DF6F8 call 0x001A3ED0
    c.ecx = R32(0x8CE7CCu);  // 005DF6FD mov ecx, [0x008CE7CC]
    Push(c, 0x3F000000u);  // 005DF703 push 0x3F000000
    W32(c.eax, c.ecx);  // 005DF708 mov [eax], ecx
    CallAt(c, 0x0011E4F0, 0x005DF70F);  // 005DF70A call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005DF70F add esp, 0x08
    Push(c, 0x80C594u);  // 005DF712 push 0x80C594
    c.ecx = c.esp + 0xCu;  // 005DF717 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DF720);  // 005DF71B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DF720 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8A4u);  // 005DF726 mov eax, [edx+0x8A4]
    Push(c, 0x0u);  // 005DF72C push 0x00
    Push(c, 0x0u);  // 005DF72E push 0x00
    Push(c, 0x0u);  // 005DF730 push 0x00
    c.ecx = c.esp + 0x14u;  // 005DF732 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005DF736 push ecx
    Push(c, c.eax);  // 005DF737 push eax
    W32(c.esp + 0x34u, 0x0u);  // 005DF738 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221DCu), 0x005DF746);  // 005DF740 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005DF746 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005DF749 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005DF74D mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DF75A);  // 005DF755 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005DF75A xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005DF75D mov edx, [0x00921EBC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005DF763 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005DF769 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005DF76F movss [esp+0x14], xmm0
    c.eax = R32(c.edx + 0x8A4u);  // 005DF775 mov eax, [edx+0x8A4]
    Push(c, c.eax);  // 005DF77B push eax
    CallAt(c, R32(0x922B90u), 0x005DF782);  // 005DF77C call [0x00922B90]
    c.ecx = R32(0x921EBCu);  // 005DF782 mov ecx, [0x00921EBC]
    c.eax = c.eax + 0x64u;  // 005DF788 add eax, 0x64
    W32(c.esp + 0xCu, c.eax);  // 005DF78B mov [esp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005DF78F fild [esp+0x0C]
    c.eax = R32(c.ecx + 0x8A4u);  // 005DF793 mov eax, [ecx+0x8A4]
    c.edx = c.esp + 0x10u;  // 005DF799 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005DF79D push edx
    FstpF(c, c.esp + 0x10u);  // 005DF79E fstp [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 005DF7A2 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 005DF7A6 push ecx
    Push(c, c.eax);  // 005DF7A7 push eax
    CallAt(c, R32(0x922558u), 0x005DF7AE);  // 005DF7A8 call [0x00922558]
    c.edx = R32(0x921EBCu);  // 005DF7AE mov edx, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005DF7B4 add esp, 0x10
    c.eax = 0x6730AE8u;  // 005DF7B7 mov eax, 0x6730AE8
    Push(c, c.eax);  // 005DF7BC push eax
    Push(c, c.ecx);  // 005DF7BD push ecx
    c.ecx = R32(c.edx + 0x8A4u);  // 005DF7BE mov ecx, [edx+0x8A4]
    c.eax = c.esp;  // 005DF7C4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005DF7C6 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005DF7CA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DF7D1);  // 005DF7CC call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005DF7D1 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005DF7D6 add esp, 0x08
    if (c.eax != 0) {  // 005DF7DB jz 0x005DF7E2
        c.eax = c.eax + 0x4u;  // 005DF7DD add eax, 0x04
        goto loc_005DF7E4;  // 005DF7E0 jmp 0x005DF7E4
    }
    c.eax = 0u;  // 005DF7E2 xor eax, eax
loc_005DF7E4:
    c.esi = R32(c.eax);  // 005DF7E4 mov esi, [eax]
    Push(c, 0xCu);  // 005DF7E6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF7EE);  // 005DF7E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF7EE add esp, 0x04
    if (c.eax != 0) {  // 005DF7F3 jz 0x005DF807
        W32(c.eax, 0x7F5BA0u);  // 005DF7F5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DA160u);  // 005DF7FB mov dword ptr [eax+0x04], 0x5DA160
        W32(c.eax + 0x8u, c.esi);  // 005DF802 mov [eax+0x08], esi
        goto loc_005DF809;  // 005DF805 jmp 0x005DF809
    }
    c.eax = 0u;  // 005DF807 xor eax, eax
loc_005DF809:
    Push(c, 0x0u);  // 005DF809 push 0x00
    Push(c, c.eax);  // 005DF80B push eax
    Push(c, c.esi);  // 005DF80C push esi
    Push(c, 0x0u);  // 005DF80D push 0x00
    Push(c, 0x0u);  // 005DF80F push 0x00
    Push(c, 0x0u);  // 005DF811 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF819);  // 005DF813 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DF819 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DF81E add esp, 0x18
    if (c.eax != 0) {  // 005DF823 jz 0x005DF82A
        c.eax = c.eax + 0x4u;  // 005DF825 add eax, 0x04
        goto loc_005DF82C;  // 005DF828 jmp 0x005DF82C
    }
    c.eax = 0u;  // 005DF82A xor eax, eax
loc_005DF82C:
    c.esi = R32(c.eax);  // 005DF82C mov esi, [eax]
    Push(c, 0xCu);  // 005DF82E push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF836);  // 005DF830 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF836 add esp, 0x04
    if (c.eax != 0) {  // 005DF83B jz 0x005DF84F
        W32(c.eax, 0x7F5BA0u);  // 005DF83D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BF760u);  // 005DF843 mov dword ptr [eax+0x04], 0x5BF760
        W32(c.eax + 0x8u, c.esi);  // 005DF84A mov [eax+0x08], esi
        goto loc_005DF851;  // 005DF84D jmp 0x005DF851
    }
    c.eax = 0u;  // 005DF84F xor eax, eax
loc_005DF851:
    Push(c, 0x0u);  // 005DF851 push 0x00
    Push(c, c.eax);  // 005DF853 push eax
    Push(c, c.esi);  // 005DF854 push esi
    Push(c, 0x0u);  // 005DF855 push 0x00
    Push(c, 0x0u);  // 005DF857 push 0x00
    Push(c, 0x0u);  // 005DF859 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF861);  // 005DF85B call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005DF861 add esp, 0x14
    c.ecx = c.esp;  // 005DF864 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DF866 mov [esp+0x0C], esp
    Push(c, 0x80C590u);  // 005DF86A push 0x80C590
    CallAt(c, 0x0011EB50, 0x005DF874);  // 005DF86F call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DF879);  // 005DF874 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DF879 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DF87E add esp, 0x04
    if (c.eax != 0) {  // 005DF883 jz 0x005DF88A
        c.eax = c.eax + 0x4u;  // 005DF885 add eax, 0x04
        goto loc_005DF88C;  // 005DF888 jmp 0x005DF88C
    }
    c.eax = 0u;  // 005DF88A xor eax, eax
loc_005DF88C:
    LoadSS(c, 0, R32(0x83EB24u));  // 005DF88C movss xmm0, dword ptr [0x0083EB24]
    c.esi = R32(c.eax);  // 005DF894 mov esi, [eax]
    Push(c, 0x10u);  // 005DF896 push 0x10
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005DF898 movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x005DF8A4);  // 005DF89E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF8A4 add esp, 0x04
    if (c.eax != 0) {  // 005DF8A9 jz 0x005DF8C4
        c.edx = R32(c.esp + 0x8u);  // 005DF8AB mov edx, [esp+0x08]
        W32(c.eax, 0x7F4A70u);  // 005DF8AF mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x5D5DD0u);  // 005DF8B5 mov dword ptr [eax+0x04], 0x5D5DD0
        W32(c.eax + 0x8u, c.esi);  // 005DF8BC mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005DF8BF mov [eax+0x0C], edx
        goto loc_005DF8C6;  // 005DF8C2 jmp 0x005DF8C6
    }
    c.eax = 0u;  // 005DF8C4 xor eax, eax
loc_005DF8C6:
    Push(c, 0x0u);  // 005DF8C6 push 0x00
    Push(c, c.eax);  // 005DF8C8 push eax
    Push(c, c.esi);  // 005DF8C9 push esi
    Push(c, 0x0u);  // 005DF8CA push 0x00
    Push(c, 0x0u);  // 005DF8CC push 0x00
    Push(c, 0x0u);  // 005DF8CE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF8D6);  // 005DF8D0 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DF8D6 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005DF8DB mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x18u;  // 005DF8E1 add esp, 0x18
    c.esi = 0u;  // 005DF8E4 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_005DF938;  // 005DF8E8 jle 0x005DF938
    c.ebx = c.ebx;  // 005DF8EA lea ebx, [ebx]
loc_005DF8F0:
    c.edi = c.eax + 0x8ACu;  // 005DF8F0 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005DF8F9 jnb 0x005DF902
        c.eax = R32(c.edi);  // 005DF8FB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005DF8FD lea eax, [eax+esi*4]
        goto loc_005DF916;  // 005DF900 jmp 0x005DF916
    }
    c.eax = c.esi + 0x1u;  // 005DF902 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DF905 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DF908 push ecx
    Push(c, c.eax);  // 005DF909 push eax
    c.ecx = c.edi;  // 005DF90A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005DF911);  // 005DF90C call 0x00015A90
    c.edx = R32(c.edi);  // 005DF911 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005DF913 lea eax, [edx+esi*4]
loc_005DF916:
    c.eax = R32(c.eax);  // 005DF916 mov eax, [eax]
    Push(c, 0x0u);  // 005DF918 push 0x00
    Push(c, 0x1u);  // 005DF91A push 0x01
    Push(c, 0x1u);  // 005DF91C push 0x01
    Push(c, c.eax);  // 005DF91E push eax
    CallAt(c, R32(0x9223A0u), 0x005DF925);  // 005DF91F call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005DF925 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005DF92A mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005DF930 add esp, 0x10
    c.esi = c.esi + 1u;  // 005DF933 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_005DF8F0;  // 005DF936 jl 0x005DF8F0
loc_005DF938:
    c.esi = R32(c.eax + 0x4u);  // 005DF938 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005DF93B push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF943);  // 005DF93D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF943 add esp, 0x04
    if (c.eax != 0) {  // 005DF948 jz 0x005DF95C
        W32(c.eax, 0x7F5BA0u);  // 005DF94A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CCE80u);  // 005DF950 mov dword ptr [eax+0x04], 0x5CCE80
        W32(c.eax + 0x8u, c.esi);  // 005DF957 mov [eax+0x08], esi
        goto loc_005DF95E;  // 005DF95A jmp 0x005DF95E
    }
    c.eax = 0u;  // 005DF95C xor eax, eax
loc_005DF95E:
    Push(c, 0x0u);  // 005DF95E push 0x00
    Push(c, c.eax);  // 005DF960 push eax
    Push(c, c.esi);  // 005DF961 push esi
    Push(c, 0x0u);  // 005DF962 push 0x00
    Push(c, 0x0u);  // 005DF964 push 0x00
    Push(c, 0x0u);  // 005DF966 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF96E);  // 005DF968 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DF96E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DF973 add esp, 0x18
    if (c.eax != 0) {  // 005DF978 jz 0x005DF97F
        c.eax = c.eax + 0x4u;  // 005DF97A add eax, 0x04
        goto loc_005DF981;  // 005DF97D jmp 0x005DF981
    }
    c.eax = 0u;  // 005DF97F xor eax, eax
loc_005DF981:
    c.esi = R32(c.eax);  // 005DF981 mov esi, [eax]
    Push(c, 0xCu);  // 005DF983 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF98B);  // 005DF985 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF98B add esp, 0x04
    if (c.eax != 0) {  // 005DF990 jz 0x005DF9A4
        W32(c.eax, 0x7F5BA0u);  // 005DF992 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C33A0u);  // 005DF998 mov dword ptr [eax+0x04], 0x5C33A0
        W32(c.eax + 0x8u, c.esi);  // 005DF99F mov [eax+0x08], esi
        goto loc_005DF9A6;  // 005DF9A2 jmp 0x005DF9A6
    }
    c.eax = 0u;  // 005DF9A4 xor eax, eax
loc_005DF9A6:
    Push(c, 0x0u);  // 005DF9A6 push 0x00
    Push(c, c.eax);  // 005DF9A8 push eax
    Push(c, c.esi);  // 005DF9A9 push esi
    Push(c, 0x0u);  // 005DF9AA push 0x00
    Push(c, 0x0u);  // 005DF9AC push 0x00
    Push(c, 0x0u);  // 005DF9AE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF9B6);  // 005DF9B0 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DF9B6 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DF9BB add esp, 0x18
    if (c.eax != 0) {  // 005DF9C0 jz 0x005DF9C7
        c.eax = c.eax + 0x4u;  // 005DF9C2 add eax, 0x04
        goto loc_005DF9C9;  // 005DF9C5 jmp 0x005DF9C9
    }
    c.eax = 0u;  // 005DF9C7 xor eax, eax
loc_005DF9C9:
    c.esi = R32(c.eax);  // 005DF9C9 mov esi, [eax]
    Push(c, 0xCu);  // 005DF9CB push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF9D3);  // 005DF9CD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF9D3 add esp, 0x04
    if (c.eax != 0) {  // 005DF9D8 jz 0x005DF9EC
        W32(c.eax, 0x7F5BA0u);  // 005DF9DA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C3350u);  // 005DF9E0 mov dword ptr [eax+0x04], 0x5C3350
        W32(c.eax + 0x8u, c.esi);  // 005DF9E7 mov [eax+0x08], esi
        goto loc_005DF9EE;  // 005DF9EA jmp 0x005DF9EE
    }
    c.eax = 0u;  // 005DF9EC xor eax, eax
loc_005DF9EE:
    Push(c, 0x0u);  // 005DF9EE push 0x00
    Push(c, c.eax);  // 005DF9F0 push eax
    Push(c, c.esi);  // 005DF9F1 push esi
    Push(c, 0x0u);  // 005DF9F2 push 0x00
    Push(c, 0x0u);  // 005DF9F4 push 0x00
    Push(c, 0x0u);  // 005DF9F6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF9FE);  // 005DF9F8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 005DF9FE mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005DFA02 add esp, 0x18
    c.edi = Pop(c);  // 005DFA05 pop edi
    W32(c.fs_base, c.ecx);  // 005DFA06 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DFA0D pop esi
    c.esp = c.esp + 0x1Cu;  // 005DFA0E add esp, 0x1C
    return Ret(c);  // 005DFA11 ret
}

// BroLvl_gela_CheckpointCellarExit (005E43C0): calls the script interface's GScr_SetCvarInt ("r_zfar"), the script interface's GScr_GetEntArray ("pos_checkpoint_cellar_exit"), Scr_WaitFrames, BroLvl_gela_PositionArray, Scr_WaitFrames, the script interface's GScr_Delete (2 times), Scr_WaitFrames, Scr_GetEntArray ("clear_squad_array"), Scr_WaitFrames, DynArray_Resize (3 times), BroLvl_gela_SetFriendlyChain, the script interface's GScr_GetEntArray ("event10_huge_mortar_top"), the script interface's GScr_GetEntArray ("event10_huge_mortar_bottom"), the script interface's GScr_Delete (2 times), Scr_GetEntArray ("ent_event10_mortar_box"), DynArray_Resize, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("event10_huge_mortar_explode"), the script interface's GScr_Delete, the script interface's GScr_ActorTryTeleport, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; threads of BroLvl_gela_Event10CellarExit; in an SEH frame, its script strings released
void BroLvl_gela_CheckpointCellarExit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E43C0 push 0xFFFFFFFF
    Push(c, 0x3516A8u);  // 005E43C2 push 0x3516A8
    c.eax = R32(c.fs_base);  // 005E43C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E43CD push eax
    W32(c.fs_base, c.esp);  // 005E43CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 005E43D5 sub esp, 0x30
    Push(c, c.ebx);  // 005E43D8 push ebx
    Push(c, c.ebp);  // 005E43D9 push ebp
    Push(c, c.esi);  // 005E43DA push esi
    Push(c, c.edi);  // 005E43DB push edi
    Push(c, 0x2000u);  // 005E43DC push 0x2000
    Push(c, 0x83C34Cu);  // 005E43E1 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005E43EC);  // 005E43E6 call [0x009222E8]
    c.esp = c.esp + 0x8u;  // 005E43EC add esp, 0x08
    Push(c, 0x80C8BCu);  // 005E43EF push 0x80C8BC
    c.ecx = c.esp + 0x14u;  // 005E43F4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E43FD);  // 005E43F8 call 0x0011EB50
    c.ebx = 0u;  // 005E43FD xor ebx, ebx
    Push(c, c.ebx);  // 005E43FF push ebx
    Push(c, c.ebx);  // 005E4400 push ebx
    Push(c, c.ebx);  // 005E4401 push ebx
    c.eax = c.esp + 0x1Cu;  // 005E4402 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E4406 push 0xD786B4C
    Push(c, c.eax);  // 005E440B push eax
    W32(c.esp + 0x5Cu, c.ebx);  // 005E440C mov [esp+0x5C], ebx
    CallAt(c, R32(0x9221C4u), 0x005E4416);  // 005E4410 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005E4416 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005E4419 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E441C lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005E4420 mov esi, eax
    W32(c.esp + 0x48u, c.ebp);  // 005E4422 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x005E442B);  // 005E4426 call 0x0011D640
    Push(c, c.ebx);  // 005E442B push ebx
    CallAt(c, 0x0011E540, 0x005E4431);  // 005E442C call 0x0011E540
    LoadSS(c, 0, R32(0x922EACu));  // 005E4431 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x4u;  // 005E4439 add esp, 0x04
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005E443C movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 005E4442 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E4446 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005E4447 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 005E444D mov edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005E4451 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 005E4457 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 005E445B push edx
    Push(c, c.eax);  // 005E445C push eax
    Push(c, c.ecx);  // 005E445D push ecx
    c.eax = c.esp;  // 005E445E mov eax, esp
    W32(c.eax, c.esi);  // 005E4460 mov [eax], esi
    CallAt(c, 0x005C7440, 0x005E4467);  // 005E4462 call 0x005C7440
    Push(c, c.ebx);  // 005E4467 push ebx
    CallAt(c, 0x0011E540, 0x005E446D);  // 005E4468 call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005E446D mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005E4473 mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 005E4479 push eax
    CallAt(c, R32(0x922540u), 0x005E4480);  // 005E447A call [0x00922540]
    c.edx = R32(0x921EBCu);  // 005E4480 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8A4u);  // 005E4486 mov eax, [edx+0x8A4]
    Push(c, c.eax);  // 005E448C push eax
    CallAt(c, R32(0x922540u), 0x005E4493);  // 005E448D call [0x00922540]
    Push(c, c.ebx);  // 005E4493 push ebx
    CallAt(c, 0x0011E540, 0x005E4499);  // 005E4494 call 0x0011E540
    c.esp = c.esp + 0x20u;  // 005E4499 add esp, 0x20
    Push(c, 0x80A2ECu);  // 005E449C push 0x80A2EC
    c.ecx = c.esp + 0x14u;  // 005E44A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E44AA);  // 005E44A5 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005E44AA mov ecx, [0x00921EBC]
    Push(c, c.ebx);  // 005E44B0 push ebx
    c.ecx = c.ecx + 0x8ACu;  // 005E44B1 add ecx, 0x8AC
    Push(c, c.ecx);  // 005E44B7 push ecx
    c.eax = 0x2D36ED4Eu;  // 005E44B8 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E44BD push eax
    c.edx = c.esp + 0x1Cu;  // 005E44BE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E44C2 push edx
    W32(c.esp + 0x58u, 0x1u);  // 005E44C3 mov dword ptr [esp+0x58], 0x01
    CallAt(c, 0x0011F5D0, 0x005E44D0);  // 005E44CB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E44D0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E44D3 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebp);  // 005E44D7 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x005E44E0);  // 005E44DB call 0x0011D640
    Push(c, c.ebx);  // 005E44E0 push ebx
    CallAt(c, 0x0011E540, 0x005E44E6);  // 005E44E1 call 0x0011E540
    c.esi = R32(0x921EBCu);  // 005E44E6 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005E44EC mov eax, [esi+0x8B4]
    c.esp = c.esp + 0x4u;  // 005E44F2 add esp, 0x04
    c.esi = c.esi + 0x8ACu;  // 005E44F5 add esi, 0x8AC
    if (c.eax <= c.ebx) {  // 005E44FD jnbe 0x005E450A
        Push(c, 0x4u);  // 005E44FF push 0x04
        Push(c, 0x1u);  // 005E4501 push 0x01
        c.ecx = c.esi;  // 005E4503 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005E450A);  // 005E4505 call 0x00015A90
    }
    c.eax = R32(0x921EBCu);  // 005E450A mov eax, [0x00921EBC]
    c.esi = R32(c.esi);  // 005E450F mov esi, [esi]
    c.ecx = R32(c.eax + 0x864u);  // 005E4511 mov ecx, [eax+0x864]
    W32(c.esi, c.ecx);  // 005E4517 mov [esi], ecx
    c.esi = R32(0x921EBCu);  // 005E4519 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005E451F mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005E4525 add esi, 0x8AC
    ua = c.eax; ub = 0x1u;
    c.edi = 0x2u;  // 005E452E mov edi, 0x02
    if (ua <= ub) {  // 005E4533 jnbe 0x005E453F
        Push(c, 0x5u);  // 005E4535 push 0x05
        Push(c, c.edi);  // 005E4537 push edi
        c.ecx = c.esi;  // 005E4538 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005E453F);  // 005E453A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005E453F mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005E4541 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x848u);  // 005E4547 mov ecx, [edx+0x848]
    c.eax = c.eax + 0x4u;  // 005E454D add eax, 0x04
    W32(c.eax, c.ecx);  // 005E4550 mov [eax], ecx
    c.esi = R32(0x921EBCu);  // 005E4552 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005E4558 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005E455E add esi, 0x8AC
    if (c.eax <= c.edi) {  // 005E4566 jnbe 0x005E4573
        Push(c, 0x6u);  // 005E4568 push 0x06
        Push(c, 0x3u);  // 005E456A push 0x03
        c.ecx = c.esi;  // 005E456C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005E4573);  // 005E456E call 0x00015A90
    }
    c.edx = R32(0x921EBCu);  // 005E4573 mov edx, [0x00921EBC]
    c.eax = R32(c.esi);  // 005E4579 mov eax, [esi]
    c.ecx = R32(c.edx + 0x840u);  // 005E457B mov ecx, [edx+0x840]
    Push(c, c.ecx);  // 005E4581 push ecx
    c.eax = c.eax + 0x8u;  // 005E4582 add eax, 0x08
    W32(c.eax, c.ecx);  // 005E4585 mov [eax], ecx
    c.ecx = c.esp;  // 005E4587 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E4589 mov [esp+0x1C], esp
    Push(c, 0x80C8B4u);  // 005E458D push 0x80C8B4
    CallAt(c, 0x0011EB50, 0x005E4597);  // 005E4592 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005E459C);  // 005E4597 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005E459C add esp, 0x04
    Push(c, 0x80B508u);  // 005E459F push 0x80B508
    c.ecx = c.esp + 0x14u;  // 005E45A4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E45AD);  // 005E45A8 call 0x0011EB50
    Push(c, c.ebx);  // 005E45AD push ebx
    Push(c, c.ebx);  // 005E45AE push ebx
    Push(c, c.ebx);  // 005E45AF push ebx
    c.edx = c.esp + 0x1Cu;  // 005E45B0 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E45B4 push 0xD786B4C
    Push(c, c.edx);  // 005E45B9 push edx
    W32(c.esp + 0x5Cu, c.edi);  // 005E45BA mov [esp+0x5C], edi
    CallAt(c, R32(0x9221C4u), 0x005E45C4);  // 005E45BE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E45C4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E45C7 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005E45CB mov esi, eax
    W32(c.esp + 0x48u, c.ebp);  // 005E45CD mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x005E45D6);  // 005E45D1 call 0x0011D640
    Push(c, 0x80B4ECu);  // 005E45D6 push 0x80B4EC
    c.ecx = c.esp + 0x14u;  // 005E45DB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E45E4);  // 005E45DF call 0x0011EB50
    Push(c, c.ebx);  // 005E45E4 push ebx
    Push(c, c.ebx);  // 005E45E5 push ebx
    Push(c, c.ebx);  // 005E45E6 push ebx
    c.eax = c.esp + 0x1Cu;  // 005E45E7 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E45EB push 0xD786B4C
    Push(c, c.eax);  // 005E45F0 push eax
    W32(c.esp + 0x5Cu, 0x3u);  // 005E45F1 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221C4u), 0x005E45FF);  // 005E45F9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E45FF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E4602 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005E4606 mov edi, eax
    W32(c.esp + 0x48u, c.ebp);  // 005E4608 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x005E4611);  // 005E460C call 0x0011D640
    Push(c, c.esi);  // 005E4611 push esi
    CallAt(c, R32(0x922540u), 0x005E4618);  // 005E4612 call [0x00922540]
    Push(c, c.edi);  // 005E4618 push edi
    CallAt(c, R32(0x922540u), 0x005E461F);  // 005E4619 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 005E461F add esp, 0x08
    W32(c.esp + 0x1Cu, c.ebx);  // 005E4622 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005E4626 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005E462A mov [esp+0x24], ebx
    Push(c, 0x80B4A0u);  // 005E462E push 0x80B4A0
    c.ecx = c.esp + 0x14u;  // 005E4633 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, 0x4u);  // 005E4637 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EB50, 0x005E4644);  // 005E463F call 0x0011EB50
    Push(c, c.ebx);  // 005E4644 push ebx
    c.ecx = c.esp + 0x20u;  // 005E4645 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E4649 push ecx
    c.eax = 0xD786B4Cu;  // 005E464A mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E464F push eax
    c.edx = c.esp + 0x1Cu;  // 005E4650 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E4654 push edx
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 005E4655 mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011F5D0, 0x005E465F);  // 005E465A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E465F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E4662 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 005E4666 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x005E4670);  // 005E466B call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005E4670 mov eax, [esp+0x24]
    c.ecx = 0u;  // 005E4674 xor ecx, ecx
    c.esi = 0u;  // 005E4676 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 005E467A setnle cl
    if (c.ecx == c.ebx) goto loc_005E46C2;  // 005E467F jz 0x005E46C2
loc_005E4681:
    if (c.esi < c.eax) {  // 005E4683 jnb 0x005E468E
        c.eax = R32(c.esp + 0x1Cu);  // 005E4685 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 005E4689 lea eax, [eax+esi*4]
        goto loc_005E46A6;  // 005E468C jmp 0x005E46A6
    }
    c.eax = c.esi + 0x1u;  // 005E468E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005E4691 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005E4694 push ecx
    Push(c, c.eax);  // 005E4695 push eax
    c.ecx = c.esp + 0x24u;  // 005E4696 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005E469F);  // 005E469A call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005E469F mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 005E46A3 lea eax, [edx+esi*4]
loc_005E46A6:
    c.eax = R32(c.eax);  // 005E46A6 mov eax, [eax]
    Push(c, c.eax);  // 005E46A8 push eax
    CallAt(c, R32(0x922540u), 0x005E46AF);  // 005E46A9 call [0x00922540]
    c.eax = R32(c.esp + 0x28u);  // 005E46AF mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005E46B3 add esp, 0x04
    c.esi = c.esi + 1u;  // 005E46B6 inc esi
    c.ecx = 0u;  // 005E46B7 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005E46BB setl cl
    if (c.ecx != c.ebx) goto loc_005E4681;  // 005E46C0 jnz 0x005E4681
loc_005E46C2:
    Push(c, 0x80B520u);  // 005E46C2 push 0x80B520
    c.ecx = c.esp + 0x14u;  // 005E46C7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E46D0);  // 005E46CB call 0x0011EB50
    Push(c, c.ebx);  // 005E46D0 push ebx
    Push(c, c.ebx);  // 005E46D1 push ebx
    Push(c, c.ebx);  // 005E46D2 push ebx
    c.eax = c.esp + 0x1Cu;  // 005E46D3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E46D7 push 0xD786B4C
    Push(c, c.eax);  // 005E46DC push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 005E46DD mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221C4u), 0x005E46E8);  // 005E46E2 call [0x009221C4]
    Push(c, c.eax);  // 005E46E8 push eax
    CallAt(c, R32(0x922540u), 0x005E46EF);  // 005E46E9 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005E46EF add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005E46F2 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 005E46F6 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x005E4700);  // 005E46FB call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005E4700 xorps xmm0, xmm0
    c.ecx = R32(0x921EBCu);  // 005E4703 mov ecx, [0x00921EBC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E4709 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005E470F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005E4715 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x80C8B0u));  // 005E471B movss xmm0, dword ptr [0x0080C8B0]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005E4723 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x80C8ACu));  // 005E4729 movss xmm0, dword ptr [0x0080C8AC]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E4731 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80A2C4u));  // 005E4737 movss xmm0, dword ptr [0x0080A2C4]
    Push(c, 0x1u);  // 005E473F push 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E4741 movss [esp+0x40], xmm0
    c.eax = R32(c.ecx + 0x864u);  // 005E4747 mov eax, [ecx+0x864]
    c.edx = c.esp + 0x2Cu;  // 005E474D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005E4751 push edx
    c.ecx = c.esp + 0x3Cu;  // 005E4752 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005E4756 push ecx
    Push(c, c.eax);  // 005E4757 push eax
    CallAt(c, R32(0x9226F8u), 0x005E475E);  // 005E4758 call [0x009226F8]
    c.edx = R32(0x921EBCu);  // 005E475E mov edx, [0x00921EBC]
    W8(c.edx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 005E4764 mov byte ptr [edx+0x260], bl
    c.eax = R32(0x921EBCu);  // 005E476A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005E476F add esp, 0x10
    if (c.eax != c.ebx) {  // 005E4774 jz 0x005E477B
        c.eax = c.eax + 0x4u;  // 005E4776 add eax, 0x04
        goto loc_005E477D;  // 005E4779 jmp 0x005E477D
    }
    c.eax = 0u;  // 005E477B xor eax, eax
loc_005E477D:
    c.esi = R32(c.eax);  // 005E477D mov esi, [eax]
    Push(c, 0xCu);  // 005E477F push 0x0C
    CallAt(c, R32(0x922928u), 0x005E4787);  // 005E4781 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E4787 add esp, 0x04
    if (c.eax != c.ebx) {  // 005E478C jz 0x005E47A0
        W32(c.eax, 0x7F5BA0u);  // 005E478E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E0B20u);  // 005E4794 mov dword ptr [eax+0x04], 0x5E0B20
        W32(c.eax + 0x8u, c.esi);  // 005E479B mov [eax+0x08], esi
        goto loc_005E47A2;  // 005E479E jmp 0x005E47A2
    }
    c.eax = 0u;  // 005E47A0 xor eax, eax
loc_005E47A2:
    Push(c, c.ebx);  // 005E47A2 push ebx
    Push(c, c.eax);  // 005E47A3 push eax
    Push(c, c.esi);  // 005E47A4 push esi
    Push(c, c.ebx);  // 005E47A5 push ebx
    Push(c, c.ebx);  // 005E47A6 push ebx
    Push(c, c.ebx);  // 005E47A7 push ebx
    CallAt(c, R32(0x92216Cu), 0x005E47AE);  // 005E47A8 call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 005E47AE mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005E47B2 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x48u, c.ebp);  // 005E47B7 mov [esp+0x48], ebp
    if (ua != ub) {  // 005E47BB jz 0x005E47C6
        Push(c, c.eax);  // 005E47BD push eax
        CallAt(c, 0x002F5E10, 0x005E47C3);  // 005E47BE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E47C3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 005E47C6 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 005E47CA pop edi
    c.esi = Pop(c);  // 005E47CB pop esi
    c.ebp = Pop(c);  // 005E47CC pop ebp
    W32(c.fs_base, c.ecx);  // 005E47CD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E47D4 pop ebx
    c.esp = c.esp + 0x3Cu;  // 005E47D5 add esp, 0x3C
    return Ret(c);  // 005E47D8 ret
}

// BroLvl_gela_Event8TankBlownFriend (005E5760): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's GScr_SpawnVehicle ("m1340", "event8_tank_blown_friend", "v_m13"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's ScrEnt_SetHealth, the script interface's GScr_GetEntArray ("e08_tank_mg_target"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event8_tank_blown2"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed, Scr_GetEntArray ("event8_ital2_targets1"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_Delete, Scr_Free; sets to 1 the bytes +0x50, +0x4C of an object it holds (the level object for a notify); threads of BroScr_TankGunHull_5, BroLvl_gela_TankMg34Turret; in an SEH frame, its script strings released
void BroLvl_gela_Event8TankBlownFriend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E5760 push 0xFFFFFFFF
    Push(c, 0x35184Au);  // 005E5762 push 0x35184A
    c.eax = R32(c.fs_base);  // 005E5767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E576D push eax
    W32(c.fs_base, c.esp);  // 005E576E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005E5775 sub esp, 0x34
    Push(c, c.ebx);  // 005E5778 push ebx
    Push(c, c.ebp);  // 005E5779 push ebp
    Push(c, c.esi);  // 005E577A push esi
    Push(c, c.edi);  // 005E577B push edi
    Push(c, c.ecx);  // 005E577C push ecx
    c.ecx = c.esp;  // 005E577D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005E577F mov [esp+0x20], esp
    Push(c, 0x808F34u);  // 005E5783 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005E578D);  // 005E5788 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E5792);  // 005E578D call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E5792 add esp, 0x04
    Push(c, 0x7FECD8u);  // 005E5795 push 0x7FECD8
    c.ecx = c.esp + 0x1Cu;  // 005E579A lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 005E579E mov esi, eax
    CallAt(c, 0x0011EB50, 0x005E57A5);  // 005E57A0 call 0x0011EB50
    c.ebx = 0u;  // 005E57A5 xor ebx, ebx
    Push(c, 0x80CA64u);  // 005E57A7 push 0x80CA64
    c.ecx = c.esp + 0x18u;  // 005E57AC lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 005E57B0 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x005E57B9);  // 005E57B4 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E57B9 push 0x7FECC0
    c.ecx = c.esp + 0x14u;  // 005E57BE lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005E57C2 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011EB50, 0x005E57CC);  // 005E57C7 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E57CC xorps xmm0, xmm0
    Push(c, c.esi);  // 005E57CF push esi
    c.eax = c.esp + 0x30u;  // 005E57D0 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005E57D4 push eax
    c.ecx = c.esp + 0x40u;  // 005E57D5 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E57D9 push ecx
    c.edx = c.esp + 0x24u;  // 005E57DA lea edx, [esp+0x24]
    Push(c, c.edx);  // 005E57DE push edx
    c.eax = c.esp + 0x24u;  // 005E57DF lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E57E3 push eax
    c.ecx = c.esp + 0x24u;  // 005E57E4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E57E8 push ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005E57E9 mov byte ptr [esp+0x64], 0x02
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005E57EE movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005E57F4 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005E57FA movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E5800 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E5806 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005E580C movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E5818);  // 005E5812 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E5818 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005E581B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005E581F mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005E5821 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005E582B);  // 005E5826 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E582B lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E582F mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E5838);  // 005E5833 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005E5838 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 005E583B lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edi);  // 005E583F mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x005E5848);  // 005E5843 call 0x0011D640
    Push(c, 0x7F7820u);  // 005E5848 push 0x7F7820
    c.ecx = c.esp + 0x1Cu;  // 005E584D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005E5856);  // 005E5851 call 0x0011EB50
    Push(c, c.eax);  // 005E5856 push eax
    Push(c, c.ecx);  // 005E5857 push ecx
    c.eax = c.esp;  // 005E5858 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E585A mov [esp+0x1C], esp
    Push(c, 0x168350u);  // 005E585E push 0x168350
    Push(c, c.ebx);  // 005E5863 push ebx
    Push(c, c.ebx);  // 005E5864 push ebx
    Push(c, c.ebx);  // 005E5865 push ebx
    Push(c, c.ebx);  // 005E5866 push ebx
    W32(c.esp + 0x68u, 0x3u);  // 005E5867 mov dword ptr [esp+0x68], 0x03
    W32(c.eax, c.esi);  // 005E586F mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x005E5876);  // 005E5871 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E5876 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 005E5879 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edi);  // 005E587D mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x005E5886);  // 005E5881 call 0x0011D640
    Push(c, 0xBB8u);  // 005E5886 push 0xBB8
    Push(c, c.esi);  // 005E588B push esi
    CallAt(c, R32(0x922B94u), 0x005E5892);  // 005E588C call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 005E5892 add esp, 0x08
    Push(c, 0x80CA50u);  // 005E5895 push 0x80CA50
    c.ecx = c.esp + 0x1Cu;  // 005E589A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005E58A3);  // 005E589E call 0x0011EB50
    Push(c, c.ebx);  // 005E58A3 push ebx
    Push(c, c.ebx);  // 005E58A4 push ebx
    Push(c, c.ebx);  // 005E58A5 push ebx
    c.edx = c.esp + 0x24u;  // 005E58A6 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005E58AA push 0xD786B4C
    Push(c, c.edx);  // 005E58AF push edx
    W32(c.esp + 0x60u, 0x4u);  // 005E58B0 mov dword ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9221C4u), 0x005E58BE);  // 005E58B8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E58BE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005E58C1 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 005E58C5 mov ebp, eax
    W32(c.esp + 0x4Cu, c.edi);  // 005E58C7 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x005E58D0);  // 005E58CB call 0x0011D640
    Push(c, 0x10u);  // 005E58D0 push 0x10
    CallAt(c, R32(0x922928u), 0x005E58D8);  // 005E58D2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E58D8 add esp, 0x04
    if (c.eax != c.ebx) {  // 005E58DD jz 0x005E58F4
        W32(c.eax, 0x7F4A28u);  // 005E58DF mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5D1BE0u);  // 005E58E5 mov dword ptr [eax+0x04], 0x5D1BE0
        W32(c.eax + 0x8u, c.esi);  // 005E58EC mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 005E58EF mov [eax+0x0C], ebp
        goto loc_005E58F6;  // 005E58F2 jmp 0x005E58F6
    }
    c.eax = 0u;  // 005E58F4 xor eax, eax
loc_005E58F6:
    Push(c, c.ebx);  // 005E58F6 push ebx
    Push(c, c.eax);  // 005E58F7 push eax
    Push(c, c.esi);  // 005E58F8 push esi
    Push(c, c.ebx);  // 005E58F9 push ebx
    Push(c, c.ebx);  // 005E58FA push ebx
    Push(c, c.ebx);  // 005E58FB push ebx
    CallAt(c, R32(0x92216Cu), 0x005E5902);  // 005E58FC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E5902 add esp, 0x18
    Push(c, 0x82DDA8u);  // 005E5905 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005E590A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E5913);  // 005E590E call 0x0011EB50
    Push(c, 0x80CA3Cu);  // 005E5913 push 0x80CA3C
    c.ecx = c.esp + 0x1Cu;  // 005E5918 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x5u);  // 005E591C mov dword ptr [esp+0x50], 0x05
    CallAt(c, 0x0011EB50, 0x005E5929);  // 005E5924 call 0x0011EB50
    Push(c, c.ebx);  // 005E5929 push ebx
    Push(c, c.ebx);  // 005E592A push ebx
    c.eax = c.esp + 0x1Cu;  // 005E592B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E592F push eax
    c.ecx = c.esp + 0x24u;  // 005E5930 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E5934 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 005E5935 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221D0u), 0x005E5940);  // 005E593A call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005E5940 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005E5943 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 005E5947 mov [esp+0x1C], eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005E594B mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x005E5955);  // 005E5950 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E5955 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.edi);  // 005E5959 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x005E5962);  // 005E595D call 0x0011D640
    c.edx = c.esp + 0x1Cu;  // 005E5962 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E5966 push edx
    Push(c, c.esi);  // 005E5967 push esi
    CallAt(c, R32(0x92287Cu), 0x005E596E);  // 005E5968 call [0x0092287C]
    Push(c, c.esi);  // 005E596E push esi
    CallAt(c, R32(0x922880u), 0x005E5975);  // 005E596F call [0x00922880]
    Push(c, 0x461C4000u);  // 005E5975 push 0x461C4000
    Push(c, 0x40400000u);  // 005E597A push 0x40400000
    Push(c, c.esi);  // 005E597F push esi
    CallAt(c, R32(0x922890u), 0x005E5986);  // 005E5980 call [0x00922890]
    c.esp = c.esp + 0x18u;  // 005E5986 add esp, 0x18
    W32(c.esp + 0x20u, c.ebx);  // 005E5989 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005E598D mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005E5991 mov [esp+0x28], ebx
    Push(c, 0x80C9A4u);  // 005E5995 push 0x80C9A4
    c.ecx = c.esp + 0x1Cu;  // 005E599A lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x7u);  // 005E599E mov dword ptr [esp+0x50], 0x07
    CallAt(c, 0x0011EB50, 0x005E59AB);  // 005E59A6 call 0x0011EB50
    Push(c, c.ebx);  // 005E59AB push ebx
    c.ecx = c.esp + 0x24u;  // 005E59AC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E59B0 push ecx
    c.eax = 0xD786B4Cu;  // 005E59B1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E59B6 push eax
    c.edx = c.esp + 0x24u;  // 005E59B7 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005E59BB push edx
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 005E59BC mov byte ptr [esp+0x5C], 0x08
    CallAt(c, 0x0011F5D0, 0x005E59C6);  // 005E59C1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E59C6 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005E59C9 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 005E59CD mov byte ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011D640, 0x005E59D7);  // 005E59D2 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 005E59D7 sub esp, 0x0C
    c.ecx = c.esp;  // 005E59DA mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 005E59DC lea eax, [esp+0x2C]
    W32(c.esp + 0x24u, c.esp);  // 005E59E0 mov [esp+0x24], esp
    Push(c, c.eax);  // 005E59E4 push eax
    W32(c.ecx, c.ebx);  // 005E59E5 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005E59E7 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005E59EA mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005E59F2);  // 005E59ED call 0x0045C270
    Push(c, c.ecx);  // 005E59F2 push ecx
    c.eax = c.esp;  // 005E59F3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005E59F5 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005E59F9 mov [eax], esi
    CallAt(c, 0x005E1DD0, 0x005E5A00);  // 005E59FB call 0x005E1DD0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005E5A00 movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005E5A08 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005E5A0E movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 005E5A16 push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005E5A18 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x005E5A24);  // 005E5A1E call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E5A24 add esp, 0x14
    if (c.eax != c.ebx) {  // 005E5A29 jz 0x005E5A4B
        c.ecx = R32(c.esp + 0x18u);  // 005E5A2B mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 005E5A2F mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 005E5A33 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x5DD460u);  // 005E5A39 mov dword ptr [eax+0x04], 0x5DD460
        W32(c.eax + 0x8u, c.esi);  // 005E5A40 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005E5A43 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005E5A46 mov [eax+0x10], edx
        goto loc_005E5A4D;  // 005E5A49 jmp 0x005E5A4D
    }
    c.eax = 0u;  // 005E5A4B xor eax, eax
loc_005E5A4D:
    Push(c, c.ebx);  // 005E5A4D push ebx
    Push(c, c.eax);  // 005E5A4E push eax
    Push(c, c.esi);  // 005E5A4F push esi
    Push(c, c.ebx);  // 005E5A50 push ebx
    Push(c, c.ebx);  // 005E5A51 push ebx
    Push(c, c.ebx);  // 005E5A52 push ebx
    CallAt(c, R32(0x92216Cu), 0x005E5A59);  // 005E5A53 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E5A59 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E5A5E add esp, 0x18
    if (c.eax != c.ebx) {  // 005E5A63 jz 0x005E5A6A
        c.ecx = c.eax + 0x4u;  // 005E5A65 lea ecx, [eax+0x04]
        goto loc_005E5A6C;  // 005E5A68 jmp 0x005E5A6C
    }
    c.ecx = 0u;  // 005E5A6A xor ecx, ecx
loc_005E5A6C:
    c.eax = 0xDC2D68F1u;  // 005E5A6C mov eax, 0xDC2D68F1
    Push(c, c.eax);  // 005E5A71 push eax
    Push(c, c.ecx);  // 005E5A72 push ecx
    c.ecx = R32(c.ecx);  // 005E5A73 mov ecx, [ecx]
    c.eax = c.esp;  // 005E5A75 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005E5A77 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005E5A7B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E5A82);  // 005E5A7D call 0x0011E570
    Push(c, c.esi);  // 005E5A82 push esi
    CallAt(c, R32(0x922540u), 0x005E5A89);  // 005E5A83 call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 005E5A89 mov eax, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 005E5A8D add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, c.edi);  // 005E5A92 mov [esp+0x4C], edi
    if (ua != ub) {  // 005E5A96 jz 0x005E5AA1
        Push(c, c.eax);  // 005E5A98 push eax
        CallAt(c, 0x002F5E10, 0x005E5A9E);  // 005E5A99 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E5A9E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 005E5AA1 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 005E5AA5 pop edi
    c.esi = Pop(c);  // 005E5AA6 pop esi
    c.ebp = Pop(c);  // 005E5AA7 pop ebp
    W32(c.fs_base, c.ecx);  // 005E5AA8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E5AAF pop ebx
    c.esp = c.esp + 0x40u;  // 005E5AB0 add esp, 0x40
    return Ret(c);  // 005E5AB3 ret
}

// BroLvl_gela_Event11UseBomb (005E6DE0): calls the script interface's GScr_GetEntArray ("event11_bomb"), the script interface's GScr_GetEntArray ("event11_use_bomb"), the script interface's GScr_SetEntFlag400 (2 times), BroScr_TriggerOff, Scr_WaitTill, Scr_WaitFrames, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_TriggerOn, the script interface's Ent_ClearFlag400 (2 times), the script interface's GScr_GetEntArray ("event11_use_bomb"), Scr_WaitTill, the script interface's GScr_Delete, the script interface's Ent_SetRefFlagEF, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, BroLvl_gela_Event11TankBomb (notify hashes 0xFFFFFFFF, 0x1A5BCF25); threads of BroLvl_gela_ObjectiveThread, BroLvl_gela_Event11ArmorLines_2; in an SEH frame, its script strings released
void BroLvl_gela_Event11UseBomb(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E6DE0 push 0xFFFFFFFF
    Push(c, 0x351A0Cu);  // 005E6DE2 push 0x351A0C
    c.eax = R32(c.fs_base);  // 005E6DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E6DED push eax
    W32(c.fs_base, c.esp);  // 005E6DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005E6DF5 sub esp, 0x0C
    Push(c, c.ebp);  // 005E6DF8 push ebp
    Push(c, c.esi);  // 005E6DF9 push esi
    Push(c, c.edi);  // 005E6DFA push edi
    Push(c, 0x80C894u);  // 005E6DFB push 0x80C894
    c.ecx = c.esp + 0x10u;  // 005E6E00 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E6E09);  // 005E6E04 call 0x0011EB50
    Push(c, 0x0u);  // 005E6E09 push 0x00
    Push(c, 0x0u);  // 005E6E0B push 0x00
    Push(c, 0x0u);  // 005E6E0D push 0x00
    c.eax = c.esp + 0x18u;  // 005E6E0F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005E6E13 push 0xD786B4C
    Push(c, c.eax);  // 005E6E18 push eax
    W32(c.esp + 0x34u, 0x0u);  // 005E6E19 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x005E6E27);  // 005E6E21 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005E6E27 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005E6E2A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005E6E2D lea ecx, [esp+0x0C]
    c.ebp = c.eax;  // 005E6E31 mov ebp, eax
    W32(c.esp + 0x20u, c.edi);  // 005E6E33 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005E6E3C);  // 005E6E37 call 0x0011D640
    Push(c, 0x80CB70u);  // 005E6E3C push 0x80CB70
    c.ecx = c.esp + 0x10u;  // 005E6E41 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E6E4A);  // 005E6E45 call 0x0011EB50
    Push(c, 0x0u);  // 005E6E4A push 0x00
    Push(c, 0x0u);  // 005E6E4C push 0x00
    Push(c, 0x0u);  // 005E6E4E push 0x00
    c.ecx = c.esp + 0x18u;  // 005E6E50 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005E6E54 push 0xD786B4C
    Push(c, c.ecx);  // 005E6E59 push ecx
    W32(c.esp + 0x34u, 0x1u);  // 005E6E5A mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x005E6E68);  // 005E6E62 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E6E68 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005E6E6B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005E6E6F mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 005E6E71 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005E6E7A);  // 005E6E75 call 0x0011D640
    Push(c, 0x0u);  // 005E6E7A push 0x00
    c.ecx = c.esp + 0x14u;  // 005E6E7C lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x005E6E85);  // 005E6E80 call 0x0011D5D0
    Push(c, c.ebp);  // 005E6E85 push ebp
    W32(c.esp + 0x24u, 0x2u);  // 005E6E86 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922568u), 0x005E6E94);  // 005E6E8E call [0x00922568]
    Push(c, c.esi);  // 005E6E94 push esi
    CallAt(c, R32(0x922568u), 0x005E6E9B);  // 005E6E95 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 005E6E9B add esp, 0x04
    c.eax = c.esp;  // 005E6E9E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005E6EA0 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005E6EA4 mov [eax], esi
    CallAt(c, 0x0019B830, 0x005E6EAB);  // 005E6EA6 call 0x0019B830
    c.eax = R32(0x921EBCu);  // 005E6EAB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E6EB0 add esp, 0x04
    if (c.eax != 0) {  // 005E6EB5 jz 0x005E6EBC
        c.ecx = c.eax + 0x4u;  // 005E6EB7 lea ecx, [eax+0x04]
        goto loc_005E6EBE;  // 005E6EBA jmp 0x005E6EBE
    }
    c.ecx = 0u;  // 005E6EBC xor ecx, ecx
loc_005E6EBE:
    c.edx = R32(c.ecx);  // 005E6EBE mov edx, [ecx]
    c.eax = 0x57D4C598u;  // 005E6EC0 mov eax, 0x57D4C598
    Push(c, c.eax);  // 005E6EC5 push eax
    Push(c, c.ecx);  // 005E6EC6 push ecx
    c.eax = c.esp;  // 005E6EC7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E6EC9 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005E6ECD mov [eax], edx
    CallAt(c, 0x0011E570, 0x005E6ED4);  // 005E6ECF call 0x0011E570
    Push(c, 0x1u);  // 005E6ED4 push 0x01
    CallAt(c, 0x0011E540, 0x005E6EDB);  // 005E6ED6 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005E6EDB mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005E6EE0 add esp, 0x0C
    if (c.eax != 0) {  // 005E6EE5 jz 0x005E6EEC
        c.ecx = c.eax + 0x4u;  // 005E6EE7 lea ecx, [eax+0x04]
        goto loc_005E6EEE;  // 005E6EEA jmp 0x005E6EEE
    }
    c.ecx = 0u;  // 005E6EEC xor ecx, ecx
loc_005E6EEE:
    c.eax = 0x390D0932u;  // 005E6EEE mov eax, 0x390D0932
    Push(c, c.eax);  // 005E6EF3 push eax
    Push(c, c.ecx);  // 005E6EF4 push ecx
    c.ecx = R32(c.ecx);  // 005E6EF5 mov ecx, [ecx]
    c.eax = c.esp;  // 005E6EF7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E6EF9 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005E6EFD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E6F04);  // 005E6EFF call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005E6F04 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E6F09 add esp, 0x08
    if (c.eax != 0) {  // 005E6F0E jz 0x005E6F15
        c.eax = c.eax + 0x4u;  // 005E6F10 add eax, 0x04
        goto loc_005E6F17;  // 005E6F13 jmp 0x005E6F17
    }
    c.eax = 0u;  // 005E6F15 xor eax, eax
loc_005E6F17:
    c.edi = R32(c.eax);  // 005E6F17 mov edi, [eax]
    Push(c, 0x10u);  // 005E6F19 push 0x10
    CallAt(c, R32(0x922928u), 0x005E6F21);  // 005E6F1B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E6F21 add esp, 0x04
    if (c.eax != 0) {  // 005E6F26 jz 0x005E6F41
        W32(c.eax, 0x7F4A1Cu);  // 005E6F28 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005E6F2E mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.edi);  // 005E6F35 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0xFu);  // 005E6F38 mov dword ptr [eax+0x0C], 0x0F
        goto loc_005E6F43;  // 005E6F3F jmp 0x005E6F43
    }
    c.eax = 0u;  // 005E6F41 xor eax, eax
loc_005E6F43:
    Push(c, 0x0u);  // 005E6F43 push 0x00
    Push(c, c.eax);  // 005E6F45 push eax
    Push(c, c.edi);  // 005E6F46 push edi
    Push(c, 0x0u);  // 005E6F47 push 0x00
    Push(c, 0x0u);  // 005E6F49 push 0x00
    Push(c, 0x0u);  // 005E6F4B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6F53);  // 005E6F4D call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E6F53 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E6F58 add esp, 0x18
    if (c.eax != 0) {  // 005E6F5D jz 0x005E6F64
        c.eax = c.eax + 0x4u;  // 005E6F5F add eax, 0x04
        goto loc_005E6F66;  // 005E6F62 jmp 0x005E6F66
    }
    c.eax = 0u;  // 005E6F64 xor eax, eax
loc_005E6F66:
    c.edi = R32(c.eax);  // 005E6F66 mov edi, [eax]
    Push(c, 0xCu);  // 005E6F68 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E6F70);  // 005E6F6A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E6F70 add esp, 0x04
    if (c.eax != 0) {  // 005E6F75 jz 0x005E6F89
        W32(c.eax, 0x7F5BA0u);  // 005E6F77 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BA480u);  // 005E6F7D mov dword ptr [eax+0x04], 0x5BA480
        W32(c.eax + 0x8u, c.edi);  // 005E6F84 mov [eax+0x08], edi
        goto loc_005E6F8B;  // 005E6F87 jmp 0x005E6F8B
    }
    c.eax = 0u;  // 005E6F89 xor eax, eax
loc_005E6F8B:
    Push(c, 0x0u);  // 005E6F8B push 0x00
    Push(c, c.eax);  // 005E6F8D push eax
    Push(c, c.edi);  // 005E6F8E push edi
    Push(c, 0x0u);  // 005E6F8F push 0x00
    Push(c, 0x0u);  // 005E6F91 push 0x00
    Push(c, 0x0u);  // 005E6F93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6F9B);  // 005E6F95 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005E6F9B add esp, 0x14
    c.eax = c.esp;  // 005E6F9E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005E6FA0 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005E6FA4 mov [eax], esi
    CallAt(c, 0x0019B940, 0x005E6FAB);  // 005E6FA6 call 0x0019B940
    Push(c, c.ebp);  // 005E6FAB push ebp
    CallAt(c, R32(0x922564u), 0x005E6FB2);  // 005E6FAC call [0x00922564]
    Push(c, c.esi);  // 005E6FB2 push esi
    CallAt(c, R32(0x922564u), 0x005E6FB9);  // 005E6FB3 call [0x00922564]
    c.esp = c.esp + 0xCu;  // 005E6FB9 add esp, 0x0C
    Push(c, 0x80CB70u);  // 005E6FBC push 0x80CB70
    c.ecx = c.esp + 0x10u;  // 005E6FC1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E6FCA);  // 005E6FC5 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005E6FCA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005E6FCF push eax
    Push(c, c.ecx);  // 005E6FD0 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 005E6FD1 mov [esp+0x1C], esp
    c.edi = c.esp;  // 005E6FD5 mov edi, esp
    Push(c, 0x0u);  // 005E6FD7 push 0x00
    Push(c, 0x0u);  // 005E6FD9 push 0x00
    Push(c, 0x0u);  // 005E6FDB push 0x00
    c.edx = c.esp + 0x20u;  // 005E6FDD lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005E6FE1 push 0xD786B4C
    Push(c, c.edx);  // 005E6FE6 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 005E6FE7 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x005E6FF2);  // 005E6FEC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E6FF2 add esp, 0x14
    W32(c.edi, c.eax);  // 005E6FF5 mov [edi], eax
    CallAt(c, 0x0011E570, 0x005E6FFC);  // 005E6FF7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005E6FFC add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005E6FFF lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 005E7003 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x005E700D);  // 005E7008 call 0x0011D640
    Push(c, c.esi);  // 005E700D push esi
    CallAt(c, R32(0x922540u), 0x005E7014);  // 005E700E call [0x00922540]
    Push(c, 0x0u);  // 005E7014 push 0x00
    Push(c, c.ebp);  // 005E7016 push ebp
    CallAt(c, R32(0x922544u), 0x005E701D);  // 005E7017 call [0x00922544]
    Push(c, 0xCu);  // 005E701D push 0x0C
    CallAt(c, R32(0x922928u), 0x005E7025);  // 005E701F call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005E7025 add esp, 0x10
    if (c.eax != 0) {  // 005E702A jz 0x005E703E
        W32(c.eax, 0x7F5BA0u);  // 005E702C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BA640u);  // 005E7032 mov dword ptr [eax+0x04], 0x5BA640
        W32(c.eax + 0x8u, c.ebp);  // 005E7039 mov [eax+0x08], ebp
        goto loc_005E7040;  // 005E703C jmp 0x005E7040
    }
    c.eax = 0u;  // 005E703E xor eax, eax
loc_005E7040:
    Push(c, 0x0u);  // 005E7040 push 0x00
    Push(c, c.eax);  // 005E7042 push eax
    Push(c, c.ebp);  // 005E7043 push ebp
    Push(c, 0x0u);  // 005E7044 push 0x00
    Push(c, 0x0u);  // 005E7046 push 0x00
    Push(c, 0x0u);  // 005E7048 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E7050);  // 005E704A call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E7050 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E7055 add esp, 0x18
    if (c.eax != 0) {  // 005E705A jz 0x005E7061
        c.eax = c.eax + 0x4u;  // 005E705C add eax, 0x04
        goto loc_005E7063;  // 005E705F jmp 0x005E7063
    }
    c.eax = 0u;  // 005E7061 xor eax, eax
loc_005E7063:
    c.esi = R32(c.eax);  // 005E7063 mov esi, [eax]
    Push(c, 0x10u);  // 005E7065 push 0x10
    CallAt(c, R32(0x922928u), 0x005E706D);  // 005E7067 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E706D add esp, 0x04
    if (c.eax != 0) {  // 005E7072 jz 0x005E708D
        W32(c.eax, 0x7F4A1Cu);  // 005E7074 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005E707A mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.esi);  // 005E7081 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x10u);  // 005E7084 mov dword ptr [eax+0x0C], 0x10
        goto loc_005E708F;  // 005E708B jmp 0x005E708F
    }
    c.eax = 0u;  // 005E708D xor eax, eax
loc_005E708F:
    Push(c, 0x0u);  // 005E708F push 0x00
    Push(c, c.eax);  // 005E7091 push eax
    Push(c, c.esi);  // 005E7092 push esi
    Push(c, 0x0u);  // 005E7093 push 0x00
    Push(c, 0x0u);  // 005E7095 push 0x00
    Push(c, 0x0u);  // 005E7097 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E709F);  // 005E7099 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E709F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E70A4 add esp, 0x18
    if (c.eax != 0) {  // 005E70A9 jz 0x005E70B0
        c.eax = c.eax + 0x4u;  // 005E70AB add eax, 0x04
        goto loc_005E70B2;  // 005E70AE jmp 0x005E70B2
    }
    c.eax = 0u;  // 005E70B0 xor eax, eax
loc_005E70B2:
    c.eax = R32(c.eax);  // 005E70B2 mov eax, [eax]
    Push(c, 0x1A5BCF25u);  // 005E70B4 push 0x1A5BCF25
    Push(c, c.eax);  // 005E70B9 push eax
    CallAt(c, R32(0x9221A4u), 0x005E70C0);  // 005E70BA call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005E70C0 add esp, 0x08
    CallAt(c, 0x005E1AC0, 0x005E70C8);  // 005E70C3 call 0x005E1AC0
    c.ecx = c.esp + 0x10u;  // 005E70C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005E70CC mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E70D9);  // 005E70D4 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005E70D9 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005E70DD pop edi
    c.esi = Pop(c);  // 005E70DE pop esi
    W32(c.fs_base, c.ecx);  // 005E70DF mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005E70E6 pop ebp
    c.esp = c.esp + 0x18u;  // 005E70E7 add esp, 0x18
    return Ret(c);  // 005E70EA ret
}

// BroLvl_gela_Event0Cruisers_Event3MgHideTrigger_5C9AF0_event_2_mg_B_neutralized (005E9C80): calls BroLvl_gela_Event0Cruisers, BroLvl_gela_Event3MgHideTrigger_5C9AF0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_Event3MgHideTrigger_5C9DA0, Scr_Wait, Scr_HashName ("event 2 mg B neutralized"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("event 2 mg C neutralized"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("event 2 mg D neutralized"), the script interface's Scr_QueueNotify, Scr_GetEntArray ("ent_event02_bwire_d"), DynArray_Resize, the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ent_event02_wpn_bazooka"), the script interface's Ent_ClearFlag400, the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active") (2 times), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_ToggleRing, PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_Event2BeforeIgc, BroLvl_gela_Event2Kcheck240, Scr_Free (notify hashes 0xFFFFFFFF, 0x3E800000, 0xFD19C74A, 0xFF49FCFD); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event0Cruisers_Event3MgHideTrigger_5C9AF0_event_2_mg_B_neutralized(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005E9C80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005E9C86 push 0xFFFFFFFF
    Push(c, 0x351C8Bu);  // 005E9C88 push 0x351C8B
    Push(c, c.eax);  // 005E9C8D push eax
    c.eax = R32(0x921EBCu);  // 005E9C8E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005E9C93 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005E9C9A sub esp, 0x2C
    Push(c, c.ebx);  // 005E9C9D push ebx
    c.ebx = 0u;  // 005E9C9E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 005E9CA2 push esi
    if (ua != ub) {  // 005E9CA3 jz 0x005E9CAA
        c.ecx = c.eax + 0x4u;  // 005E9CA5 lea ecx, [eax+0x04]
        goto loc_005E9CAC;  // 005E9CA8 jmp 0x005E9CAC
    }
    c.ecx = 0u;  // 005E9CAA xor ecx, ecx
loc_005E9CAC:
    Push(c, c.ecx);  // 005E9CAC push ecx
    c.ecx = R32(c.ecx);  // 005E9CAD mov ecx, [ecx]
    c.eax = c.esp;  // 005E9CAF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005E9CB1 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005E9CB5 mov [eax], ecx
    CallAt(c, 0x005E9170, 0x005E9CBC);  // 005E9CB7 call 0x005E9170
    c.esp = c.esp + 0x4u;  // 005E9CBC add esp, 0x04
    CallAt(c, 0x005C9AF0, 0x005E9CC4);  // 005E9CBF call 0x005C9AF0
    c.eax = R32(0x921EBCu);  // 005E9CC4 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E9CCB jz 0x005E9CD2
        c.eax = c.eax + 0x4u;  // 005E9CCD add eax, 0x04
        goto loc_005E9CD4;  // 005E9CD0 jmp 0x005E9CD4
    }
    c.eax = 0u;  // 005E9CD2 xor eax, eax
loc_005E9CD4:
    c.esi = R32(c.eax);  // 005E9CD4 mov esi, [eax]
    Push(c, 0xCu);  // 005E9CD6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E9CDE);  // 005E9CD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E9CDE add esp, 0x04
    if (c.eax != c.ebx) {  // 005E9CE3 jz 0x005E9CF7
        W32(c.eax, 0x7F5BA0u);  // 005E9CE5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D7610u);  // 005E9CEB mov dword ptr [eax+0x04], 0x5D7610
        W32(c.eax + 0x8u, c.esi);  // 005E9CF2 mov [eax+0x08], esi
        goto loc_005E9CF9;  // 005E9CF5 jmp 0x005E9CF9
    }
    c.eax = 0u;  // 005E9CF7 xor eax, eax
loc_005E9CF9:
    Push(c, c.ebx);  // 005E9CF9 push ebx
    Push(c, c.eax);  // 005E9CFA push eax
    Push(c, c.esi);  // 005E9CFB push esi
    Push(c, c.ebx);  // 005E9CFC push ebx
    Push(c, c.ebx);  // 005E9CFD push ebx
    Push(c, c.ebx);  // 005E9CFE push ebx
    CallAt(c, R32(0x92216Cu), 0x005E9D05);  // 005E9CFF call [0x0092216C]
    CallAt(c, 0x005C9DA0, 0x005E9D0A);  // 005E9D05 call 0x005C9DA0
    Push(c, 0x3E800000u);  // 005E9D0A push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005E9D14);  // 005E9D0F call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E9D14 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005E9D19 add esp, 0x1C
    if (c.eax != c.ebx) {  // 005E9D1E jz 0x005E9D25
        c.esi = c.eax + 0x4u;  // 005E9D20 lea esi, [eax+0x04]
        goto loc_005E9D27;  // 005E9D23 jmp 0x005E9D27
    }
    c.esi = 0u;  // 005E9D25 xor esi, esi
loc_005E9D27:
    c.edx = c.esp + 0xCu;  // 005E9D27 lea edx, [esp+0x0C]
    Push(c, 0x80A9B0u);  // 005E9D2B push 0x80A9B0
    Push(c, c.edx);  // 005E9D30 push edx
    CallAt(c, 0x0011D890, 0x005E9D36);  // 005E9D31 call 0x0011D890
    c.eax = R32(c.eax);  // 005E9D36 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005E9D38 mov ecx, [esi]
    Push(c, c.eax);  // 005E9D3A push eax
    Push(c, c.ecx);  // 005E9D3B push ecx
    CallAt(c, R32(0x9221A4u), 0x005E9D42);  // 005E9D3C call [0x009221A4]
    Push(c, 0x3E800000u);  // 005E9D42 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005E9D4C);  // 005E9D47 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E9D4C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005E9D51 add esp, 0x14
    if (c.eax != c.ebx) {  // 005E9D56 jz 0x005E9D5D
        c.esi = c.eax + 0x4u;  // 005E9D58 lea esi, [eax+0x04]
        goto loc_005E9D5F;  // 005E9D5B jmp 0x005E9D5F
    }
    c.esi = 0u;  // 005E9D5D xor esi, esi
loc_005E9D5F:
    c.eax = c.esp + 0xCu;  // 005E9D5F lea eax, [esp+0x0C]
    Push(c, 0x80A63Cu);  // 005E9D63 push 0x80A63C
    Push(c, c.eax);  // 005E9D68 push eax
    CallAt(c, 0x0011D890, 0x005E9D6E);  // 005E9D69 call 0x0011D890
    c.eax = R32(c.eax);  // 005E9D6E mov eax, [eax]
    c.ecx = R32(c.esi);  // 005E9D70 mov ecx, [esi]
    Push(c, c.eax);  // 005E9D72 push eax
    Push(c, c.ecx);  // 005E9D73 push ecx
    CallAt(c, R32(0x9221A4u), 0x005E9D7A);  // 005E9D74 call [0x009221A4]
    Push(c, 0x3E800000u);  // 005E9D7A push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005E9D84);  // 005E9D7F call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E9D84 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005E9D89 add esp, 0x14
    if (c.eax != c.ebx) {  // 005E9D8E jz 0x005E9D95
        c.esi = c.eax + 0x4u;  // 005E9D90 lea esi, [eax+0x04]
        goto loc_005E9D97;  // 005E9D93 jmp 0x005E9D97
    }
    c.esi = 0u;  // 005E9D95 xor esi, esi
loc_005E9D97:
    c.ecx = c.esp + 0xCu;  // 005E9D97 lea ecx, [esp+0x0C]
    Push(c, 0x80BA28u);  // 005E9D9B push 0x80BA28
    Push(c, c.ecx);  // 005E9DA0 push ecx
    CallAt(c, 0x0011D890, 0x005E9DA6);  // 005E9DA1 call 0x0011D890
    c.eax = R32(c.eax);  // 005E9DA6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005E9DA8 mov ecx, [esi]
    Push(c, c.eax);  // 005E9DAA push eax
    Push(c, c.ecx);  // 005E9DAB push ecx
    CallAt(c, R32(0x9221A4u), 0x005E9DB2);  // 005E9DAC call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005E9DB2 add esp, 0x10
    W32(c.esp + 0x10u, c.ebx);  // 005E9DB5 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005E9DB9 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005E9DBD mov [esp+0x18], ebx
    Push(c, 0x80CD2Cu);  // 005E9DC1 push 0x80CD2C
    c.ecx = c.esp + 0xCu;  // 005E9DC6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 005E9DCA mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005E9DD3);  // 005E9DCE call 0x0011EB50
    Push(c, c.ebx);  // 005E9DD3 push ebx
    c.edx = c.esp + 0x14u;  // 005E9DD4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005E9DD8 push edx
    c.eax = 0x2D36ED4Eu;  // 005E9DD9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E9DDE push eax
    c.eax = c.esp + 0x14u;  // 005E9DDF lea eax, [esp+0x14]
    Push(c, c.eax);  // 005E9DE3 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005E9DE4 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x005E9DEE);  // 005E9DE9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E9DEE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005E9DF1 lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005E9DF5 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005E9DFE);  // 005E9DF9 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 005E9DFE mov eax, [esp+0x18]
    c.ecx = 0u;  // 005E9E02 xor ecx, ecx
    c.esi = 0u;  // 005E9E04 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 005E9E08 setnle cl
    if (c.ecx == c.ebx) goto loc_005E9E51;  // 005E9E0D jz 0x005E9E51
loc_005E9E10:
    if (c.esi < c.eax) {  // 005E9E12 jnb 0x005E9E1D
        c.ecx = R32(c.esp + 0x10u);  // 005E9E14 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 005E9E18 lea eax, [ecx+esi*4]
        goto loc_005E9E35;  // 005E9E1B jmp 0x005E9E35
    }
    c.eax = c.esi + 0x1u;  // 005E9E1D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005E9E20 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005E9E23 push edx
    Push(c, c.eax);  // 005E9E24 push eax
    c.ecx = c.esp + 0x18u;  // 005E9E25 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005E9E2E);  // 005E9E29 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 005E9E2E mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 005E9E32 lea eax, [eax+esi*4]
loc_005E9E35:
    c.eax = R32(c.eax);  // 005E9E35 mov eax, [eax]
    Push(c, c.eax);  // 005E9E37 push eax
    CallAt(c, R32(0x922568u), 0x005E9E3E);  // 005E9E38 call [0x00922568]
    c.eax = R32(c.esp + 0x1Cu);  // 005E9E3E mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005E9E42 add esp, 0x04
    c.esi = c.esi + 1u;  // 005E9E45 inc esi
    c.ecx = 0u;  // 005E9E46 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005E9E4A setl cl
    if (c.ecx != c.ebx) goto loc_005E9E10;  // 005E9E4F jnz 0x005E9E10
loc_005E9E51:
    c.ecx = R32(0x921EBCu);  // 005E9E51 mov ecx, [0x00921EBC]
    W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 005E9E57 mov byte ptr [ecx+0x260], bl
    Push(c, 0x808E80u);  // 005E9E5D push 0x808E80
    c.ecx = c.esp + 0xCu;  // 005E9E62 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E9E6B);  // 005E9E66 call 0x0011EB50
    Push(c, c.ebx);  // 005E9E6B push ebx
    Push(c, c.ebx);  // 005E9E6C push ebx
    Push(c, c.ebx);  // 005E9E6D push ebx
    c.edx = c.esp + 0x14u;  // 005E9E6E lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005E9E72 push 0xD786B4C
    Push(c, c.edx);  // 005E9E77 push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 005E9E78 mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x005E9E83);  // 005E9E7D call [0x009221C4]
    Push(c, c.eax);  // 005E9E83 push eax
    CallAt(c, R32(0x922564u), 0x005E9E8A);  // 005E9E84 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 005E9E8A add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 005E9E8D lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005E9E91 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005E9E9A);  // 005E9E95 call 0x0011D640
    Push(c, 0x83AECCu);  // 005E9E9A push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 005E9E9F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E9EA8);  // 005E9EA3 call 0x0011EB50
    LoadSS(c, 0, R32(0x808C84u));  // 005E9EA8 movss xmm0, dword ptr [0x00808C84]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005E9EB0 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 005E9EB6 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x808C80u));  // 005E9EBA movss xmm0, dword ptr [0x00808C80]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005E9EC2 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 005E9EC8 mov ecx, [esp+0x20]
    LoadSS(c, 0, R32(0x7FF588u));  // 005E9ECC movss xmm0, dword ptr [0x007FF588]
    W32(c.esp + 0x28u, c.eax);  // 005E9ED4 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 005E9ED8 lea eax, [esp+0x28]
    Push(c, c.eax);  // 005E9EDC push eax
    W32(c.esp + 0x30u, c.ecx);  // 005E9EDD mov [esp+0x30], ecx
    Push(c, 0xFD19C74Au);  // 005E9EE1 push 0xFD19C74A
    c.ecx = c.esp + 0x10u;  // 005E9EE6 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005E9EEA movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 005E9EF0 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 005E9EF4 push ecx
    Push(c, 0x1u);  // 005E9EF5 push 0x01
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 005E9EF7 mov byte ptr [esp+0x4C], 0x03
    W32(c.esp + 0x40u, c.edx);  // 005E9EFC mov [esp+0x40], edx
    CallAt(c, R32(0x9222B4u), 0x005E9F06);  // 005E9F00 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 005E9F06 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005E9F09 lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005E9F0D mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005E9F16);  // 005E9F11 call 0x0011D640
    Push(c, 0x83AECCu);  // 005E9F16 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 005E9F1B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E9F24);  // 005E9F1F call 0x0011EB50
    LoadSS(c, 0, R32(0x808C7Cu));  // 005E9F24 movss xmm0, dword ptr [0x00808C7C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005E9F2C movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 005E9F32 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x808C78u));  // 005E9F36 movss xmm0, dword ptr [0x00808C78]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005E9F3E movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 005E9F44 mov eax, [esp+0x20]
    LoadSS(c, 0, R32(0x808C74u));  // 005E9F48 movss xmm0, dword ptr [0x00808C74]
    W32(c.esp + 0x28u, c.edx);  // 005E9F50 mov [esp+0x28], edx
    c.edx = c.esp + 0x28u;  // 005E9F54 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005E9F58 push edx
    W32(c.esp + 0x30u, c.eax);  // 005E9F59 mov [esp+0x30], eax
    Push(c, 0xFF49FCFDu);  // 005E9F5D push 0xFF49FCFD
    c.eax = c.esp + 0x10u;  // 005E9F62 lea eax, [esp+0x10]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005E9F66 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 005E9F6C mov ecx, [esp+0x2C]
    Push(c, c.eax);  // 005E9F70 push eax
    Push(c, 0x2u);  // 005E9F71 push 0x02
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 005E9F73 mov byte ptr [esp+0x4C], 0x04
    W32(c.esp + 0x40u, c.ecx);  // 005E9F78 mov [esp+0x40], ecx
    CallAt(c, R32(0x9222B4u), 0x005E9F82);  // 005E9F7C call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 005E9F82 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005E9F85 lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005E9F89 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005E9F92);  // 005E9F8D call 0x0011D640
    Push(c, 0x2u);  // 005E9F92 push 0x02
    CallAt(c, R32(0x9222D0u), 0x005E9F9A);  // 005E9F94 call [0x009222D0]
    Push(c, 0x2u);  // 005E9F9A push 0x02
    CallAt(c, R32(0x9222D4u), 0x005E9FA2);  // 005E9F9C call [0x009222D4]
    Push(c, c.ecx);  // 005E9FA2 push ecx
    c.ecx = c.esp;  // 005E9FA3 mov ecx, esp
    c.edx = c.esp + 0x1Cu;  // 005E9FA5 lea edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.esp);  // 005E9FA9 mov [esp+0x18], esp
    Push(c, c.edx);  // 005E9FAD push edx
    W32(c.ecx, c.ebx);  // 005E9FAE mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005E9FB0 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005E9FB3 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005E9FBB);  // 005E9FB6 call 0x0045C270
    CallAt(c, 0x005D8410, 0x005E9FC0);  // 005E9FBB call 0x005D8410
    c.esp = c.esp + 0xCu;  // 005E9FC0 add esp, 0x0C
    CallAt(c, 0x005D8DB0, 0x005E9FC8);  // 005E9FC3 call 0x005D8DB0
    c.eax = R32(c.esp + 0x10u);  // 005E9FC8 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005E9FCE mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 005E9FD6 jz 0x005E9FE1
        Push(c, c.eax);  // 005E9FD8 push eax
        CallAt(c, 0x002F5E10, 0x005E9FDE);  // 005E9FD9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E9FDE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 005E9FE1 mov ecx, [esp+0x34]
    c.esi = Pop(c);  // 005E9FE5 pop esi
    W32(c.fs_base, c.ecx);  // 005E9FE6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E9FED pop ebx
    c.esp = c.esp + 0x38u;  // 005E9FEE add esp, 0x38
    return Ret(c);  // 005E9FF1 ret
}

// BroLvl_gela_Event2Start (005EA000): calls BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone02"), the script interface's GScr_GetEntArray ("trig_evnt02_start"), BroLvl_gela_WaitTriggerOff ("trig_evnt02_start"), ScrCall_GScr_GetCvar ("checkpoint"), the script interface's GScr_PlaySoundWithNotify ("event00_igc_end", "GEL_E01L07_HAW_AlrightGet"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ent_event02_wpn_bazooka"), the script interface's GScr_SetEntFlag400, Scr_GetEntArray ("ent_event02_bwire_d"), DynArray_Resize, the script interface's GScr_SetEntFlag400, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_Event2AssaultMgNest, BroLvl_gela_Event2IgcStart, PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_Event2BeforeIgc, BroLvl_gela_Event2Kcheck240, Scr_Free (notify hashes 0xFFFFFFFF, 0xDEA493B5); threads of BroLvl_gela_Event0Cruisers, BroLvl_gela_Event1DukwLanding, BroLvl_gela_Event2LeftBunkerDrones; in an SEH frame, its script strings released
void BroLvl_gela_Event2Start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005EA000 push 0xFFFFFFFF
    Push(c, 0x351CC5u);  // 005EA002 push 0x351CC5
    c.eax = R32(c.fs_base);  // 005EA007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EA00D push eax
    W32(c.fs_base, c.esp);  // 005EA00E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005EA015 sub esp, 0x10
    c.eax = R32(0x921EBCu);  // 005EA018 mov eax, [0x00921EBC]
    Push(c, c.ebx);  // 005EA01D push ebx
    Push(c, c.ebp);  // 005EA01E push ebp
    Push(c, c.esi);  // 005EA01F push esi
    Push(c, c.edi);  // 005EA020 push edi
    Push(c, c.ecx);  // 005EA021 push ecx
    c.ecx = c.esp;  // 005EA022 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005EA024 mov [esp+0x14], esp
    Push(c, 0x80B920u);  // 005EA028 push 0x80B920
    W8(c.eax + 0x8D0u, uint8_t(0x0u));  // 005EA02D mov byte ptr [eax+0x8D0], 0x00
    CallAt(c, 0x0011EB50, 0x005EA039);  // 005EA034 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005EA03E);  // 005EA039 call 0x005BD7B0
    c.esp = c.esp + 0x4u;  // 005EA03E add esp, 0x04
    Push(c, 0x80CD5Cu);  // 005EA041 push 0x80CD5C
    c.ecx = c.esp + 0x14u;  // 005EA046 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EA04F);  // 005EA04A call 0x0011EB50
    c.edi = 0u;  // 005EA04F xor edi, edi
    Push(c, c.edi);  // 005EA051 push edi
    Push(c, c.edi);  // 005EA052 push edi
    Push(c, c.edi);  // 005EA053 push edi
    c.ecx = c.esp + 0x1Cu;  // 005EA054 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005EA058 push 0xD786B4C
    Push(c, c.ecx);  // 005EA05D push ecx
    W32(c.esp + 0x3Cu, c.edi);  // 005EA05E mov [esp+0x3C], edi
    CallAt(c, R32(0x9221C4u), 0x005EA068);  // 005EA062 call [0x009221C4]
    Push(c, c.eax);  // 005EA068 push eax
    CallAt(c, R32(0x922214u), 0x005EA06F);  // 005EA069 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 005EA06F add esp, 0x18
    SetLow8(c.ebx, (c.eax != 0) ? 1u : 0u);  // 005EA074 setnz bl
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005EA077 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 005EA07A lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 005EA07E mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005EA087);  // 005EA082 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005EA375;  // 005EA089 jz 0x005EA375
    Push(c, c.ecx);  // 005EA08F push ecx
    c.ecx = c.esp;  // 005EA090 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005EA092 mov [esp+0x14], esp
    Push(c, 0x80CD5Cu);  // 005EA096 push 0x80CD5C
    CallAt(c, 0x0011EB50, 0x005EA0A0);  // 005EA09B call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005EA0A5);  // 005EA0A0 call 0x005BD600
    c.edx = c.esp + 0x14u;  // 005EA0A5 lea edx, [esp+0x14]
    Push(c, 0x8353B8u);  // 005EA0A9 push 0x8353B8
    Push(c, c.edx);  // 005EA0AE push edx
    CallAt(c, 0x0011A6B0, 0x005EA0B4);  // 005EA0AF call 0x0011A6B0
    Push(c, 0x80C3CCu);  // 005EA0B4 push 0x80C3CC
    Push(c, c.eax);  // 005EA0B9 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 005EA0BA mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D7C0, 0x005EA0C7);  // 005EA0C2 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 005EA0C7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005EA0CA lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005EA0CE mov bl, al
    W32(c.esp + 0x28u, c.ebp);  // 005EA0D0 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005EA0D9);  // 005EA0D4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005EA0DB jz 0x005EA11C
        Push(c, 0x80CD40u);  // 005EA0DD push 0x80CD40
        c.ecx = c.esp + 0x14u;  // 005EA0E2 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x005EA0EB);  // 005EA0E6 call 0x0011EB50
        c.eax = R32(0x921EBCu);  // 005EA0EB mov eax, [0x00921EBC]
        c.eax = R32(c.eax + 0x864u);  // 005EA0F0 mov eax, [eax+0x864]
        Push(c, c.edi);  // 005EA0F6 push edi
        Push(c, c.edi);  // 005EA0F7 push edi
        c.ecx = c.esp + 0x18u;  // 005EA0F8 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005EA0FC push ecx
        Push(c, c.eax);  // 005EA0FD push eax
        W32(c.esp + 0x38u, 0x2u);  // 005EA0FE mov dword ptr [esp+0x38], 0x02
        CallAt(c, R32(0x92220Cu), 0x005EA10C);  // 005EA106 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 005EA10C add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 005EA10F lea ecx, [esp+0x10]
        W32(c.esp + 0x28u, c.ebp);  // 005EA113 mov [esp+0x28], ebp
        CallAt(c, 0x0011D640, 0x005EA11C);  // 005EA117 call 0x0011D640
    }
    c.eax = R32(0x921EBCu);  // 005EA11C mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005EA123 jz 0x005EA12A
        c.eax = c.eax + 0x4u;  // 005EA125 add eax, 0x04
        goto loc_005EA12C;  // 005EA128 jmp 0x005EA12C
    }
    c.eax = 0u;  // 005EA12A xor eax, eax
loc_005EA12C:
    c.eax = R32(c.eax);  // 005EA12C mov eax, [eax]
    Push(c, 0xDEA493B5u);  // 005EA12E push 0xDEA493B5
    Push(c, c.eax);  // 005EA133 push eax
    CallAt(c, R32(0x9221A4u), 0x005EA13A);  // 005EA134 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005EA13A add esp, 0x08
    W32(c.esp + 0x14u, c.edi);  // 005EA13D mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 005EA141 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005EA145 mov [esp+0x1C], edi
    c.ebx = 0x3u;  // 005EA149 mov ebx, 0x03
    Push(c, 0x808E80u);  // 005EA14E push 0x808E80
    c.ecx = c.esp + 0x14u;  // 005EA153 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 005EA157 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005EA160);  // 005EA15B call 0x0011EB50
    Push(c, c.edi);  // 005EA160 push edi
    Push(c, c.edi);  // 005EA161 push edi
    Push(c, c.edi);  // 005EA162 push edi
    c.edx = c.esp + 0x1Cu;  // 005EA163 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005EA167 push 0xD786B4C
    Push(c, c.edx);  // 005EA16C push edx
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005EA16D mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221C4u), 0x005EA178);  // 005EA172 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005EA178 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005EA17B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005EA17F mov esi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005EA181 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005EA18A);  // 005EA185 call 0x0011D640
    Push(c, c.esi);  // 005EA18A push esi
    CallAt(c, R32(0x922568u), 0x005EA191);  // 005EA18B call [0x00922568]
    c.esp = c.esp + 0x4u;  // 005EA191 add esp, 0x04
    Push(c, 0x80CD2Cu);  // 005EA194 push 0x80CD2C
    c.ecx = c.esp + 0x14u;  // 005EA199 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EA1A2);  // 005EA19D call 0x0011EB50
    Push(c, c.edi);  // 005EA1A2 push edi
    c.ecx = c.esp + 0x18u;  // 005EA1A3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EA1A7 push ecx
    c.eax = 0x2D36ED4Eu;  // 005EA1A8 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005EA1AD push eax
    c.edx = c.esp + 0x1Cu;  // 005EA1AE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EA1B2 push edx
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 005EA1B3 mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011F5D0, 0x005EA1BD);  // 005EA1B8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005EA1BD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005EA1C0 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005EA1C4 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005EA1CD);  // 005EA1C8 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 005EA1CD mov eax, [esp+0x1C]
    c.ecx = 0u;  // 005EA1D1 xor ecx, ecx
    c.esi = 0u;  // 005EA1D3 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 005EA1D7 setnle cl
    if (c.ecx == c.edi) goto loc_005EA221;  // 005EA1DC jz 0x005EA221
    c.edi = c.edi;  // 005EA1DE mov edi, edi
loc_005EA1E0:
    if (c.esi < c.eax) {  // 005EA1E2 jnb 0x005EA1ED
        c.eax = R32(c.esp + 0x14u);  // 005EA1E4 mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 005EA1E8 lea eax, [eax+esi*4]
        goto loc_005EA205;  // 005EA1EB jmp 0x005EA205
    }
    c.eax = c.esi + 0x1u;  // 005EA1ED lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EA1F0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EA1F3 push ecx
    Push(c, c.eax);  // 005EA1F4 push eax
    c.ecx = c.esp + 0x1Cu;  // 005EA1F5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005EA1FE);  // 005EA1F9 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005EA1FE mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 005EA202 lea eax, [edx+esi*4]
loc_005EA205:
    c.eax = R32(c.eax);  // 005EA205 mov eax, [eax]
    Push(c, c.eax);  // 005EA207 push eax
    CallAt(c, R32(0x922568u), 0x005EA20E);  // 005EA208 call [0x00922568]
    c.eax = R32(c.esp + 0x20u);  // 005EA20E mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005EA212 add esp, 0x04
    c.esi = c.esi + 1u;  // 005EA215 inc esi
    c.ecx = 0u;  // 005EA216 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005EA21A setl cl
    if (c.ecx != c.edi) goto loc_005EA1E0;  // 005EA21F jnz 0x005EA1E0
loc_005EA221:
    c.eax = R32(0x921EBCu);  // 005EA221 mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005EA228 jz 0x005EA22F
        c.eax = c.eax + 0x4u;  // 005EA22A add eax, 0x04
        goto loc_005EA231;  // 005EA22D jmp 0x005EA231
    }
    c.eax = 0u;  // 005EA22F xor eax, eax
loc_005EA231:
    c.esi = R32(c.eax);  // 005EA231 mov esi, [eax]
    Push(c, 0xCu);  // 005EA233 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EA23B);  // 005EA235 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EA23B add esp, 0x04
    if (c.eax != c.edi) {  // 005EA240 jz 0x005EA254
        W32(c.eax, 0x7F5BA0u);  // 005EA242 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BD480u);  // 005EA248 mov dword ptr [eax+0x04], 0x5BD480
        W32(c.eax + 0x8u, c.esi);  // 005EA24F mov [eax+0x08], esi
        goto loc_005EA256;  // 005EA252 jmp 0x005EA256
    }
    c.eax = 0u;  // 005EA254 xor eax, eax
loc_005EA256:
    Push(c, c.edi);  // 005EA256 push edi
    Push(c, c.eax);  // 005EA257 push eax
    Push(c, c.esi);  // 005EA258 push esi
    Push(c, c.edi);  // 005EA259 push edi
    Push(c, c.edi);  // 005EA25A push edi
    Push(c, c.edi);  // 005EA25B push edi
    CallAt(c, R32(0x92216Cu), 0x005EA262);  // 005EA25C call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005EA262 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005EA267 add esp, 0x18
    if (c.eax != c.edi) {  // 005EA26C jz 0x005EA273
        c.eax = c.eax + 0x4u;  // 005EA26E add eax, 0x04
        goto loc_005EA275;  // 005EA271 jmp 0x005EA275
    }
    c.eax = 0u;  // 005EA273 xor eax, eax
loc_005EA275:
    c.esi = R32(c.eax);  // 005EA275 mov esi, [eax]
    Push(c, 0xCu);  // 005EA277 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EA27F);  // 005EA279 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EA27F add esp, 0x04
    if (c.eax != c.edi) {  // 005EA284 jz 0x005EA298
        W32(c.eax, 0x7F5BA0u);  // 005EA286 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E9170u);  // 005EA28C mov dword ptr [eax+0x04], 0x5E9170
        W32(c.eax + 0x8u, c.esi);  // 005EA293 mov [eax+0x08], esi
        goto loc_005EA29A;  // 005EA296 jmp 0x005EA29A
    }
    c.eax = 0u;  // 005EA298 xor eax, eax
loc_005EA29A:
    Push(c, c.edi);  // 005EA29A push edi
    Push(c, c.eax);  // 005EA29B push eax
    Push(c, c.esi);  // 005EA29C push esi
    Push(c, c.edi);  // 005EA29D push edi
    Push(c, c.edi);  // 005EA29E push edi
    Push(c, c.edi);  // 005EA29F push edi
    CallAt(c, R32(0x92216Cu), 0x005EA2A6);  // 005EA2A0 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005EA2A6 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005EA2AB add esp, 0x18
    if (c.eax != c.edi) {  // 005EA2B0 jz 0x005EA2B7
        c.eax = c.eax + 0x4u;  // 005EA2B2 add eax, 0x04
        goto loc_005EA2B9;  // 005EA2B5 jmp 0x005EA2B9
    }
    c.eax = 0u;  // 005EA2B7 xor eax, eax
loc_005EA2B9:
    c.esi = R32(c.eax);  // 005EA2B9 mov esi, [eax]
    Push(c, 0xCu);  // 005EA2BB push 0x0C
    CallAt(c, R32(0x922928u), 0x005EA2C3);  // 005EA2BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EA2C3 add esp, 0x04
    if (c.eax != c.edi) {  // 005EA2C8 jz 0x005EA2DC
        W32(c.eax, 0x7F5BA0u);  // 005EA2CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C9EB0u);  // 005EA2D0 mov dword ptr [eax+0x04], 0x5C9EB0
        W32(c.eax + 0x8u, c.esi);  // 005EA2D7 mov [eax+0x08], esi
        goto loc_005EA2DE;  // 005EA2DA jmp 0x005EA2DE
    }
    c.eax = 0u;  // 005EA2DC xor eax, eax
loc_005EA2DE:
    Push(c, c.edi);  // 005EA2DE push edi
    Push(c, c.eax);  // 005EA2DF push eax
    Push(c, c.esi);  // 005EA2E0 push esi
    Push(c, c.edi);  // 005EA2E1 push edi
    Push(c, c.edi);  // 005EA2E2 push edi
    Push(c, c.edi);  // 005EA2E3 push edi
    CallAt(c, R32(0x92216Cu), 0x005EA2EA);  // 005EA2E4 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005EA2EA mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005EA2EF add esp, 0x18
    if (c.eax != c.edi) {  // 005EA2F4 jz 0x005EA2FB
        c.eax = c.eax + 0x4u;  // 005EA2F6 add eax, 0x04
        goto loc_005EA2FD;  // 005EA2F9 jmp 0x005EA2FD
    }
    c.eax = 0u;  // 005EA2FB xor eax, eax
loc_005EA2FD:
    c.esi = R32(c.eax);  // 005EA2FD mov esi, [eax]
    Push(c, 0xCu);  // 005EA2FF push 0x0C
    CallAt(c, R32(0x922928u), 0x005EA307);  // 005EA301 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EA307 add esp, 0x04
    if (c.eax != c.edi) {  // 005EA30C jz 0x005EA320
        W32(c.eax, 0x7F5BA0u);  // 005EA30E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CC960u);  // 005EA314 mov dword ptr [eax+0x04], 0x5CC960
        W32(c.eax + 0x8u, c.esi);  // 005EA31B mov [eax+0x08], esi
        goto loc_005EA322;  // 005EA31E jmp 0x005EA322
    }
    c.eax = 0u;  // 005EA320 xor eax, eax
loc_005EA322:
    Push(c, c.edi);  // 005EA322 push edi
    Push(c, c.eax);  // 005EA323 push eax
    Push(c, c.esi);  // 005EA324 push esi
    Push(c, c.edi);  // 005EA325 push edi
    Push(c, c.edi);  // 005EA326 push edi
    Push(c, c.edi);  // 005EA327 push edi
    CallAt(c, R32(0x92216Cu), 0x005EA32E);  // 005EA328 call [0x0092216C]
    CallAt(c, 0x005DEAC0, 0x005EA333);  // 005EA32E call 0x005DEAC0
    CallAt(c, 0x005E47E0, 0x005EA338);  // 005EA333 call 0x005E47E0
    c.esp = c.esp + 0xCu;  // 005EA338 add esp, 0x0C
    c.ecx = c.esp;  // 005EA33B mov ecx, esp
    c.eax = c.esp + 0x20u;  // 005EA33D lea eax, [esp+0x20]
    W32(c.esp + 0x1Cu, c.esp);  // 005EA341 mov [esp+0x1C], esp
    Push(c, c.eax);  // 005EA345 push eax
    W32(c.ecx, c.edi);  // 005EA346 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 005EA348 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 005EA34B mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x005EA353);  // 005EA34E call 0x0045C270
    CallAt(c, 0x005D8410, 0x005EA358);  // 005EA353 call 0x005D8410
    c.esp = c.esp + 0xCu;  // 005EA358 add esp, 0x0C
    CallAt(c, 0x005D8DB0, 0x005EA360);  // 005EA35B call 0x005D8DB0
    c.eax = R32(c.esp + 0x14u);  // 005EA360 mov eax, [esp+0x14]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x28u, c.ebp);  // 005EA366 mov [esp+0x28], ebp
    if (ua == ub) goto loc_005EA375;  // 005EA36A jz 0x005EA375
    Push(c, c.eax);  // 005EA36C push eax
    CallAt(c, 0x002F5E10, 0x005EA372);  // 005EA36D call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005EA372 add esp, 0x04
loc_005EA375:
    c.ecx = R32(c.esp + 0x20u);  // 005EA375 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005EA379 pop edi
    c.esi = Pop(c);  // 005EA37A pop esi
    c.ebp = Pop(c);  // 005EA37B pop ebp
    W32(c.fs_base, c.ecx);  // 005EA37C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005EA383 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EA384 add esp, 0x1C
    return Ret(c);  // 005EA387 ret
}

// BroLvl_gela_Event3BunkerA (005EA390): calls the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_Char_lod1", "gela_zone04"), the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL02_HAW_AlrightLet"), Scr_WaitTill, BroLvl_gela_KickDoor ("nod_event03_bunker_A_prone", "nod_door_event03_0", "door_event03_0"), Scr_WaitTill, DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_gela_CeilingDust ("nod_event03_ceiling_dust_A"), Scr_Wait, the script interface's GScr_GetEntArray ("ent_evnt03_enemy"), the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_ENE_03_EnemySpott"), BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt03_kcheck300"), DynArray_Resize, ScrField_h602384d4, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_07_MoveUp"), BroLvl_gela_Event3BunkerAPosCheck, BroLvl_gela_Event2BunkerExit; in an SEH frame, its script strings released
void BroLvl_gela_Event3BunkerA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005EA390 push 0xFFFFFFFF
    Push(c, 0x351D0Fu);  // 005EA392 push 0x351D0F
    c.eax = R32(c.fs_base);  // 005EA397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EA39D push eax
    W32(c.fs_base, c.esp);  // 005EA39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005EA3A5 sub esp, 0x1C
    LoadSS(c, 0, R32(0x7F66E4u));  // 005EA3A8 movss xmm0, dword ptr [0x007F66E4]
    Push(c, c.ebp);  // 005EA3B0 push ebp
    Push(c, c.esi);  // 005EA3B1 push esi
    Push(c, c.edi);  // 005EA3B2 push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005EA3B3 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7F4DC0u));  // 005EA3B9 movss xmm0, dword ptr [0x007F4DC0]
    c.eax = c.esp + 0x1Cu;  // 005EA3C1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EA3C5 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005EA3C6 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x80CE28u));  // 005EA3CC movss xmm0, dword ptr [0x0080CE28]
    Push(c, 0x1u);  // 005EA3D4 push 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EA3D6 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9222CCu), 0x005EA3E2);  // 005EA3DC call [0x009222CC]
    Push(c, 0x1u);  // 005EA3E2 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005EA3EA);  // 005EA3E4 call [0x009222D4]
    c.esp = c.esp + 0x8u;  // 005EA3EA add esp, 0x08
    c.ecx = c.esp;  // 005EA3ED mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005EA3EF mov [esp+0x10], esp
    Push(c, 0x80C8F0u);  // 005EA3F3 push 0x80C8F0
    CallAt(c, 0x0011EB50, 0x005EA3FD);  // 005EA3F8 call 0x0011EB50
    Push(c, c.ecx);  // 005EA3FD push ecx
    c.ecx = c.esp;  // 005EA3FE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA400 mov [esp+0x1C], esp
    Push(c, 0x80BBACu);  // 005EA404 push 0x80BBAC
    W32(c.esp + 0x3Cu, 0x0u);  // 005EA409 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011EB50, 0x005EA416);  // 005EA411 call 0x0011EB50
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005EA416 or ebp, 0xFFFFFFFF
    W32(c.esp + 0x38u, c.ebp);  // 005EA419 mov [esp+0x38], ebp
    CallAt(c, 0x005BD8D0, 0x005EA422);  // 005EA41D call 0x005BD8D0
    c.esp = c.esp + 0x8u;  // 005EA422 add esp, 0x08
    Push(c, 0x80CE0Cu);  // 005EA425 push 0x80CE0C
    c.ecx = c.esp + 0x10u;  // 005EA42A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EA433);  // 005EA42E call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EA433 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005EA439 mov eax, [ecx+0x864]
    Push(c, 0x0u);  // 005EA43F push 0x00
    Push(c, 0x9BCFE79Fu);  // 005EA441 push 0x9BCFE79F
    c.edx = c.esp + 0x14u;  // 005EA446 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EA44A push edx
    Push(c, c.eax);  // 005EA44B push eax
    W32(c.esp + 0x40u, 0x1u);  // 005EA44C mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x92220Cu), 0x005EA45A);  // 005EA454 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005EA45A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005EA45D lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebp);  // 005EA461 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EA46A);  // 005EA465 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005EA46A mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005EA46F push eax
    Push(c, c.ecx);  // 005EA470 push ecx
    c.ecx = R32(0x921EBCu);  // 005EA471 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005EA477 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005EA47D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA47F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005EA483 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005EA48A);  // 005EA485 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005EA48A add esp, 0x08
    c.eax = 0u;  // 005EA48D xor eax, eax
    Push(c, c.eax);  // 005EA48F push eax
    Push(c, c.ecx);  // 005EA490 push ecx
    c.ecx = c.esp;  // 005EA491 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA493 mov [esp+0x1C], esp
    Push(c, 0x80CDF0u);  // 005EA497 push 0x80CDF0
    CallAt(c, 0x0011EB50, 0x005EA4A1);  // 005EA49C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005EA4A1 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005EA4A4 movss xmm1, dword ptr [0x0083EFCC]
    Push(c, c.ecx);  // 005EA4AC push ecx
    c.eax = c.esp;  // 005EA4AD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005EA4AF mov [esp+0x18], esp
    W8(c.eax, uint8_t(0x0u));  // 005EA4B3 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 005EA4B6 sub esp, 0x0C
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005EA4B9 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 005EA4BF mov ecx, [esp+0x34]
    c.eax = c.esp;  // 005EA4C3 mov eax, esp
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 005EA4C5 movss [esp+0x38], xmm1
    c.edx = R32(c.esp + 0x38u);  // 005EA4CB mov edx, [esp+0x38]
    W32(c.esp + 0x48u, 0x2u);  // 005EA4CF mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005EA4D7 movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 005EA4DD mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 005EA4DF mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005EA4E3 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005EA4E4 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005EA4E7 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005EA4EA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EA4EC mov [esp+0x28], esp
    Push(c, 0x80CDDCu);  // 005EA4F0 push 0x80CDDC
    CallAt(c, 0x0011EB50, 0x005EA4FA);  // 005EA4F5 call 0x0011EB50
    Push(c, c.ecx);  // 005EA4FA push ecx
    c.ecx = c.esp;  // 005EA4FB mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005EA4FD mov [esp+0x38], esp
    Push(c, 0x80BB4Cu);  // 005EA501 push 0x80BB4C
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005EA506 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x005EA510);  // 005EA50B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005EA510 mov edx, [0x00921EBC]
    Push(c, c.ecx);  // 005EA516 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005EA517 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005EA51D mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005EA51F mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 005EA523 mov [eax], ecx
    W32(c.esp + 0x54u, c.ebp);  // 005EA525 mov [esp+0x54], ebp
    CallAt(c, 0x005D5F20, 0x005EA52E);  // 005EA529 call 0x005D5F20
    c.edx = R32(0x921EBCu);  // 005EA52E mov edx, [0x00921EBC]
    c.esp = c.esp + 0x24u;  // 005EA534 add esp, 0x24
    c.eax = 0x113DAC43u;  // 005EA537 mov eax, 0x113DAC43
    Push(c, c.eax);  // 005EA53C push eax
    Push(c, c.ecx);  // 005EA53D push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005EA53E mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005EA544 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EA546 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005EA54A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005EA551);  // 005EA54C call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005EA551 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005EA556 mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005EA55C xor edx, edx
    c.esp = c.esp + 0x8u;  // 005EA55E add esp, 0x08
    c.esi = 0u;  // 005EA561 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005EA565 setnle dl
    c.ecx = c.edx;  // 005EA568 mov ecx, edx
    if (c.ecx == 0) goto loc_005EA5C1;  // 005EA56C jz 0x005EA5C1
    c.edi = c.edi;  // 005EA56E mov edi, edi
loc_005EA570:
    c.edi = c.eax + 0x8ACu;  // 005EA570 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005EA579 jnb 0x005EA582
        c.eax = R32(c.edi);  // 005EA57B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005EA57D lea eax, [eax+esi*4]
        goto loc_005EA596;  // 005EA580 jmp 0x005EA596
    }
    c.eax = c.esi + 0x1u;  // 005EA582 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EA585 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EA588 push ecx
    Push(c, c.eax);  // 005EA589 push eax
    c.ecx = c.edi;  // 005EA58A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EA591);  // 005EA58C call 0x00015A90
    c.edx = R32(c.edi);  // 005EA591 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005EA593 lea eax, [edx+esi*4]
loc_005EA596:
    c.eax = R32(c.eax);  // 005EA596 mov eax, [eax]
    Push(c, 0x0u);  // 005EA598 push 0x00
    Push(c, 0x1u);  // 005EA59A push 0x01
    Push(c, 0x0u);  // 005EA59C push 0x00
    Push(c, c.eax);  // 005EA59E push eax
    CallAt(c, R32(0x9223A0u), 0x005EA5A5);  // 005EA59F call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005EA5A5 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005EA5AA mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005EA5B0 add esp, 0x10
    c.edx = 0u;  // 005EA5B3 xor edx, edx
    c.esi = c.esi + 1u;  // 005EA5B5 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005EA5B8 setl dl
    c.ecx = c.edx;  // 005EA5BB mov ecx, edx
    if (c.ecx != 0) goto loc_005EA570;  // 005EA5BF jnz 0x005EA570
loc_005EA5C1:
    Push(c, 0x80CDC0u);  // 005EA5C1 push 0x80CDC0
    c.ecx = c.esp + 0x10u;  // 005EA5C6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EA5CF);  // 005EA5CA call 0x0011EB50
    c.eax = R32(0x922EB4u);  // 005EA5CF mov eax, [0x00922EB4]
    Push(c, c.eax);  // 005EA5D4 push eax
    Push(c, c.ecx);  // 005EA5D5 push ecx
    c.edx = c.esp + 0x14u;  // 005EA5D6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005EA5DA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005EA5DC mov [esp+0x20], esp
    Push(c, c.edx);  // 005EA5E0 push edx
    W32(c.esp + 0x3Cu, 0x4u);  // 005EA5E1 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D5E0, 0x005EA5EE);  // 005EA5E9 call 0x0011D5E0
    CallAt(c, 0x005E88E0, 0x005EA5F3);  // 005EA5EE call 0x005E88E0
    c.esp = c.esp + 0x8u;  // 005EA5F3 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005EA5F6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebp);  // 005EA5FA mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EA603);  // 005EA5FE call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 005EA603 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005EA60D);  // 005EA608 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005EA60D add esp, 0x04
    Push(c, 0x80CDACu);  // 005EA610 push 0x80CDAC
    c.ecx = c.esp + 0x10u;  // 005EA615 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EA61E);  // 005EA619 call 0x0011EB50
    Push(c, 0x0u);  // 005EA61E push 0x00
    Push(c, 0x0u);  // 005EA620 push 0x00
    Push(c, 0x0u);  // 005EA622 push 0x00
    c.eax = c.esp + 0x18u;  // 005EA624 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005EA628 push 0xD786B4C
    Push(c, c.eax);  // 005EA62D push eax
    W32(c.esp + 0x44u, 0x5u);  // 005EA62E mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221C4u), 0x005EA63C);  // 005EA636 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005EA63C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005EA63F lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebp);  // 005EA643 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EA64C);  // 005EA647 call 0x0011D640
    Push(c, 0x80CD90u);  // 005EA64C push 0x80CD90
    c.ecx = c.esp + 0x10u;  // 005EA651 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EA65A);  // 005EA655 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EA65A mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x848u);  // 005EA660 mov eax, [ecx+0x848]
    Push(c, 0x0u);  // 005EA666 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005EA668 push 0x9BCFE79F
    c.edx = c.esp + 0x14u;  // 005EA66D lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EA671 push edx
    Push(c, c.eax);  // 005EA672 push eax
    W32(c.esp + 0x40u, 0x6u);  // 005EA673 mov dword ptr [esp+0x40], 0x06
    CallAt(c, R32(0x92220Cu), 0x005EA681);  // 005EA67B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005EA681 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005EA684 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebp);  // 005EA688 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EA691);  // 005EA68C call 0x0011D640
    Push(c, c.ecx);  // 005EA691 push ecx
    c.ecx = c.esp;  // 005EA692 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA694 mov [esp+0x1C], esp
    Push(c, 0x80CD78u);  // 005EA698 push 0x80CD78
    CallAt(c, 0x0011EB50, 0x005EA6A2);  // 005EA69D call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005EA6A7);  // 005EA6A2 call 0x005C30F0
    c.ecx = R32(0x921EBCu);  // 005EA6A7 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EA6AD mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005EA6B3 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005EA6B5 add esp, 0x04
    c.esi = 0u;  // 005EA6B8 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005EA6BC setnle dl
    c.eax = c.edx;  // 005EA6BF mov eax, edx
    if (c.eax == 0) goto loc_005EA72B;  // 005EA6C3 jz 0x005EA72B
    goto loc_005EA6D0;  // 005EA6C5 jmp 0x005EA6D0
loc_005EA6D0:
    c.eax = R32(c.ecx + 0x8B4u);  // 005EA6D0 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005EA6D8 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005EA6DE jnb 0x005EA6E7
        c.eax = R32(c.edi);  // 005EA6E0 mov eax, [edi]
        c.ecx = c.eax + c.esi * 4;  // 005EA6E2 lea ecx, [eax+esi*4]
        goto loc_005EA6FB;  // 005EA6E5 jmp 0x005EA6FB
    }
    c.eax = c.esi + 0x1u;  // 005EA6E7 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EA6EA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EA6ED push ecx
    Push(c, c.eax);  // 005EA6EE push eax
    c.ecx = c.edi;  // 005EA6EF mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EA6F6);  // 005EA6F1 call 0x00015A90
    c.edx = R32(c.edi);  // 005EA6F6 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 005EA6F8 lea ecx, [edx+esi*4]
loc_005EA6FB:
    Push(c, c.ecx);  // 005EA6FB push ecx
    c.ecx = R32(c.ecx);  // 005EA6FC mov ecx, [ecx]
    c.eax = c.esp;  // 005EA6FE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA700 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005EA704 mov [eax], ecx
    CallAt(c, 0x0018EEE0, 0x005EA70B);  // 005EA706 call 0x0018EEE0
    W8(c.eax, uint8_t(0x1u));  // 005EA70B mov byte ptr [eax], 0x01
    c.ecx = R32(0x921EBCu);  // 005EA70E mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EA714 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x4u;  // 005EA71A add esp, 0x04
    c.edx = 0u;  // 005EA71D xor edx, edx
    c.esi = c.esi + 1u;  // 005EA71F inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005EA722 setl dl
    c.eax = c.edx;  // 005EA725 mov eax, edx
    if (c.eax != 0) goto loc_005EA6D0;  // 005EA729 jnz 0x005EA6D0
loc_005EA72B:
    LoadSS(c, 0, R32(0x80CD74u));  // 005EA72B movss xmm0, dword ptr [0x0080CD74]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005EA733 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x80CD70u));  // 005EA739 movss xmm0, dword ptr [0x0080CD70]
    c.eax = c.esp + 0x1Cu;  // 005EA741 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EA745 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005EA746 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005EA74C movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x1u);  // 005EA754 push 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EA756 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9222CCu), 0x005EA762);  // 005EA75C call [0x009222CC]
    Push(c, 0x1u);  // 005EA762 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005EA76A);  // 005EA764 call [0x009222D4]
    c.esp = c.esp + 0xCu;  // 005EA76A add esp, 0x0C
    Push(c, 0x809448u);  // 005EA76D push 0x809448
    c.ecx = c.esp + 0x14u;  // 005EA772 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EA77B);  // 005EA776 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EA77B mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005EA781 mov eax, [ecx+0x864]
    Push(c, 0x0u);  // 005EA787 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005EA789 push 0x9BCFE79F
    c.edx = c.esp + 0x18u;  // 005EA78E lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EA792 push edx
    Push(c, c.eax);  // 005EA793 push eax
    W32(c.esp + 0x40u, 0x7u);  // 005EA794 mov dword ptr [esp+0x40], 0x07
    CallAt(c, R32(0x92220Cu), 0x005EA7A2);  // 005EA79C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005EA7A2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005EA7A5 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 005EA7A9 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EA7B2);  // 005EA7AD call 0x0011D640
    CallAt(c, 0x005D96E0, 0x005EA7B7);  // 005EA7B2 call 0x005D96E0
    CallAt(c, 0x005DF190, 0x005EA7BC);  // 005EA7B7 call 0x005DF190
    c.ecx = R32(c.esp + 0x28u);  // 005EA7BC mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005EA7C0 pop edi
    c.esi = Pop(c);  // 005EA7C1 pop esi
    W32(c.fs_base, c.ecx);  // 005EA7C2 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005EA7C9 pop ebp
    c.esp = c.esp + 0x28u;  // 005EA7CA add esp, 0x28
    return Ret(c);  // 005EA7CD ret
}

// BroLvl_gela_DukwPropBoat (005F22C0): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles1"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_dukw_prop_covered"), the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, ScrWait_NotifyName ("movedone"), Scr_HashName ("reached_end_node"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySound ("artillery_water"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's GScr_UseAnimTree ("gela_dukw_prop"), the script interface's GScr_SetFlaggedAnimKnobAll, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's Scr_QueueNotify, ScrWait_NotifyName ("movedone"), the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x3F800000, 0xADC1542D, 0x41200000); threads of BroLvl_gela_DukwGunnerDrone, BroLvl_gela_DukwProp, BroLvl_gela_DroneMuzzleUntilEnd; in an SEH frame, its script strings released
void BroLvl_gela_DukwPropBoat(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F22C0 push 0xFFFFFFFF
    Push(c, 0x35228Bu);  // 005F22C2 push 0x35228B
    c.eax = R32(c.fs_base);  // 005F22C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F22CD push eax
    W32(c.fs_base, c.esp);  // 005F22CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005F22D5 sub esp, 0x34
    Push(c, c.ebx);  // 005F22D8 push ebx
    Push(c, c.esi);  // 005F22D9 push esi
    Push(c, c.edi);  // 005F22DA push edi
    Push(c, c.ecx);  // 005F22DB push ecx
    c.ecx = c.esp;  // 005F22DC mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005F22DE mov [esp+0x10], esp
    Push(c, 0x808F48u);  // 005F22E2 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005F22EC);  // 005F22E7 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005F22F1);  // 005F22EC call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005F22F1 add esp, 0x04
    Push(c, 0x83AB98u);  // 005F22F4 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 005F22F9 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005F22FD mov edi, eax
    CallAt(c, 0x0011EB50, 0x005F2304);  // 005F22FF call 0x0011EB50
    c.eax = R32(c.esp + 0x50u);  // 005F2304 mov eax, [esp+0x50]
    Push(c, c.eax);  // 005F2308 push eax
    c.ecx = c.esp + 0x2Cu;  // 005F2309 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F230D push ecx
    W32(c.esp + 0x50u, 0x0u);  // 005F230E mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x922B20u), 0x005F231C);  // 005F2316 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F231C mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 005F231E mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F2322 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 005F2325 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F2329 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005F232C push 0x00
    c.eax = c.esp + 0x28u;  // 005F232E lea eax, [esp+0x28]
    Push(c, c.eax);  // 005F2332 push eax
    c.ecx = c.esp + 0x1Cu;  // 005F2333 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F2337 push ecx
    W32(c.esp + 0x38u, c.edx);  // 005F2338 mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x005F2342);  // 005F233C call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005F2342 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005F2345 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005F2348 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005F234C mov esi, eax
    W32(c.esp + 0x48u, c.ebx);  // 005F234E mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x005F2357);  // 005F2352 call 0x0011D640
    Push(c, 0x80A378u);  // 005F2357 push 0x80A378
    c.ecx = c.esp + 0x10u;  // 005F235C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F2365);  // 005F2360 call 0x0011EB50
    Push(c, c.edi);  // 005F2365 push edi
    c.edx = c.esp + 0x10u;  // 005F2366 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005F236A push edx
    Push(c, c.esi);  // 005F236B push esi
    W32(c.esp + 0x54u, 0x1u);  // 005F236C mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x922548u), 0x005F237A);  // 005F2374 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F237A add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 005F237D lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.ebx);  // 005F2381 mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x005F238A);  // 005F2385 call 0x0011D640
    c.ecx = R32(c.esp + 0x5Cu);  // 005F238A mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005F238E mov edx, [esp+0x60]
    c.esp = c.esp - 0xCu;  // 005F2392 sub esp, 0x0C
    c.eax = c.esp;  // 005F2395 mov eax, esp
    W32(c.eax, c.ecx);  // 005F2397 mov [eax], ecx
    c.ecx = R32(c.esp + 0x70u);  // 005F2399 mov ecx, [esp+0x70]
    W32(c.eax + 0x4u, c.edx);  // 005F239D mov [eax+0x04], edx
    Push(c, c.esi);  // 005F23A0 push esi
    W32(c.eax + 0x8u, c.ecx);  // 005F23A1 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x005F23AA);  // 005F23A4 call [0x00922BA4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x78u)));  // 005F23AA mov al, byte ptr [esp+0x78]
    c.esp = c.esp + 0x10u;  // 005F23AE add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_005F23EB;  // 005F23B3 jz 0x005F23EB
    Push(c, 0xCu);  // 005F23B5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F23BD);  // 005F23B7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F23BD add esp, 0x04
    if (c.eax != 0) {  // 005F23C2 jz 0x005F23D6
        W32(c.eax, 0x7F5BA0u);  // 005F23C4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1AC0u);  // 005F23CA mov dword ptr [eax+0x04], 0x5F1AC0
        W32(c.eax + 0x8u, c.esi);  // 005F23D1 mov [eax+0x08], esi
        goto loc_005F23D8;  // 005F23D4 jmp 0x005F23D8
    }
    c.eax = 0u;  // 005F23D6 xor eax, eax
loc_005F23D8:
    Push(c, 0x0u);  // 005F23D8 push 0x00
    Push(c, c.eax);  // 005F23DA push eax
    Push(c, c.esi);  // 005F23DB push esi
    Push(c, 0x0u);  // 005F23DC push 0x00
    Push(c, 0x0u);  // 005F23DE push 0x00
    Push(c, 0x0u);  // 005F23E0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F23E8);  // 005F23E2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F23E8 add esp, 0x18
loc_005F23EB:
    Push(c, 0xCu);  // 005F23EB push 0x0C
    CallAt(c, R32(0x922928u), 0x005F23F3);  // 005F23ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F23F3 add esp, 0x04
    if (c.eax != 0) {  // 005F23F8 jz 0x005F240C
        W32(c.eax, 0x7F5BA0u);  // 005F23FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D63A0u);  // 005F2400 mov dword ptr [eax+0x04], 0x5D63A0
        W32(c.eax + 0x8u, c.esi);  // 005F2407 mov [eax+0x08], esi
        goto loc_005F240E;  // 005F240A jmp 0x005F240E
    }
    c.eax = 0u;  // 005F240C xor eax, eax
loc_005F240E:
    Push(c, 0x0u);  // 005F240E push 0x00
    Push(c, c.eax);  // 005F2410 push eax
    Push(c, c.esi);  // 005F2411 push esi
    Push(c, 0x0u);  // 005F2412 push 0x00
    Push(c, 0x0u);  // 005F2414 push 0x00
    Push(c, 0x0u);  // 005F2416 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F241E);  // 005F2418 call [0x0092216C]
    Push(c, 0xCu);  // 005F241E push 0x0C
    CallAt(c, R32(0x922928u), 0x005F2426);  // 005F2420 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F2426 add esp, 0x1C
    if (c.eax != 0) {  // 005F242B jz 0x005F243F
        W32(c.eax, 0x7F5BA0u);  // 005F242D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F2433 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.esi);  // 005F243A mov [eax+0x08], esi
        goto loc_005F2441;  // 005F243D jmp 0x005F2441
    }
    c.eax = 0u;  // 005F243F xor eax, eax
loc_005F2441:
    Push(c, 0x0u);  // 005F2441 push 0x00
    Push(c, c.eax);  // 005F2443 push eax
    Push(c, c.esi);  // 005F2444 push esi
    Push(c, 0x0u);  // 005F2445 push 0x00
    Push(c, 0x0u);  // 005F2447 push 0x00
    Push(c, 0x0u);  // 005F2449 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2451);  // 005F244B call [0x0092216C]
    c.edi = R32(c.esp + 0x6Cu);  // 005F2451 mov edi, [esp+0x6C]
    c.edx = c.esp + 0x40u;  // 005F2455 lea edx, [esp+0x40]
    Push(c, c.edi);  // 005F2459 push edi
    Push(c, c.edx);  // 005F245A push edx
    CallAt(c, R32(0x922B20u), 0x005F2461);  // 005F245B call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F2461 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005F2463 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F2467 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x78u);  // 005F246A mov ecx, [esp+0x78]
    Push(c, 0x0u);  // 005F246E push 0x00
    Push(c, 0x0u);  // 005F2470 push 0x00
    W32(c.esp + 0x48u, c.edx);  // 005F2472 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005F2476 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005F2479 push ecx
    c.edx = c.esp + 0x48u;  // 005F247A lea edx, [esp+0x48]
    Push(c, c.edx);  // 005F247E push edx
    Push(c, c.esi);  // 005F247F push esi
    W32(c.esp + 0x58u, c.eax);  // 005F2480 mov [esp+0x58], eax
    CallAt(c, R32(0x922794u), 0x005F248A);  // 005F2484 call [0x00922794]
    c.esp = c.esp + 0x34u;  // 005F248A add esp, 0x34
    Push(c, 0x83AC7Cu);  // 005F248D push 0x83AC7C
    Push(c, c.ecx);  // 005F2492 push ecx
    c.eax = c.esp;  // 005F2493 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 005F2495 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 005F2499 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005F24A0);  // 005F249B call 0x0011E750
    c.eax = c.esp + 0x70u;  // 005F24A0 lea eax, [esp+0x70]
    Push(c, 0x83ABFCu);  // 005F24A4 push 0x83ABFC
    Push(c, c.eax);  // 005F24A9 push eax
    CallAt(c, 0x0011D890, 0x005F24AF);  // 005F24AA call 0x0011D890
    c.eax = R32(c.eax);  // 005F24AF mov eax, [eax]
    Push(c, c.eax);  // 005F24B1 push eax
    Push(c, c.esi);  // 005F24B2 push esi
    CallAt(c, R32(0x9221A4u), 0x005F24B9);  // 005F24B3 call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 005F24B9 add esp, 0x18
    Push(c, 0x7F7ABCu);  // 005F24BC push 0x7F7ABC
    c.ecx = c.esp + 0x6Cu;  // 005F24C1 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x005F24CA);  // 005F24C5 call 0x0011EB50
    Push(c, 0x0u);  // 005F24CA push 0x00
    Push(c, 0x0u);  // 005F24CC push 0x00
    Push(c, 0x0u);  // 005F24CE push 0x00
    c.ecx = c.esp + 0x74u;  // 005F24D0 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 005F24D4 push ecx
    Push(c, c.esi);  // 005F24D5 push esi
    W32(c.esp + 0x5Cu, 0x2u);  // 005F24D6 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221DCu), 0x005F24E4);  // 005F24DE call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005F24E4 add esp, 0x14
    c.ecx = c.esp + 0x68u;  // 005F24E7 lea ecx, [esp+0x68]
    W32(c.esp + 0x48u, c.ebx);  // 005F24EB mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x005F24F4);  // 005F24EF call 0x0011D640
    Push(c, 0x7F4E40u);  // 005F24F4 push 0x7F4E40
    c.ecx = c.esp + 0x6Cu;  // 005F24F9 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x005F2502);  // 005F24FD call 0x0011EB50
    Push(c, 0x0u);  // 005F2502 push 0x00
    Push(c, 0x0u);  // 005F2504 push 0x00
    Push(c, 0x0u);  // 005F2506 push 0x00
    c.edx = c.esp + 0x74u;  // 005F2508 lea edx, [esp+0x74]
    Push(c, c.edx);  // 005F250C push edx
    Push(c, c.esi);  // 005F250D push esi
    W32(c.esp + 0x5Cu, 0x3u);  // 005F250E mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221DCu), 0x005F251C);  // 005F2516 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005F251C add esp, 0x14
    c.ecx = c.esp + 0x68u;  // 005F251F lea ecx, [esp+0x68]
    W32(c.esp + 0x48u, c.ebx);  // 005F2523 mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x005F252C);  // 005F2527 call 0x0011D640
    Push(c, 0x808B8Cu);  // 005F252C push 0x808B8C
    c.ecx = c.esp + 0x6Cu;  // 005F2531 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x005F253A);  // 005F2535 call 0x0011EB50
    c.eax = c.esp + 0x68u;  // 005F253A lea eax, [esp+0x68]
    W32(c.esp + 0x48u, 0x4u);  // 005F253E mov dword ptr [esp+0x48], 0x04
    Push(c, c.eax);  // 005F2546 push eax
    Push(c, c.esi);  // 005F2547 push esi
    CallAt(c, R32(0x9225F0u), 0x005F254E);  // 005F2548 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005F254E add esp, 0x08
    c.ecx = c.esp + 0x68u;  // 005F2551 lea ecx, [esp+0x68]
    W32(c.esp + 0x48u, c.ebx);  // 005F2555 mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x005F255E);  // 005F2559 call 0x0011D640
    c.ecx = R32(0x8C95F0u);  // 005F255E mov ecx, [0x008C95F0]
    c.edx = R32(0x8C95FCu);  // 005F2564 mov edx, [0x008C95FC]
    Push(c, 0x1u);  // 005F256A push 0x01
    Push(c, 0x3F800000u);  // 005F256C push 0x3F800000
    Push(c, 0x3F800000u);  // 005F2571 push 0x3F800000
    Push(c, 0x3F800000u);  // 005F2576 push 0x3F800000
    Push(c, c.ecx);  // 005F257B push ecx
    Push(c, c.edx);  // 005F257C push edx
    Push(c, 0xADC1542Du);  // 005F257D push 0xADC1542D
    Push(c, c.esi);  // 005F2582 push esi
    CallAt(c, R32(0x9225E4u), 0x005F2589);  // 005F2583 call [0x009225E4]
    c.eax = c.esp + 0x54u;  // 005F2589 lea eax, [esp+0x54]
    Push(c, c.edi);  // 005F258D push edi
    Push(c, c.eax);  // 005F258E push eax
    CallAt(c, R32(0x922B20u), 0x005F2595);  // 005F258F call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F2595 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 005F2597 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F259B mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005F259E push 0x00
    Push(c, 0x0u);  // 005F25A0 push 0x00
    W32(c.esp + 0x44u, c.edx);  // 005F25A2 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005F25A6 mov eax, [eax+0x08]
    Push(c, 0x41200000u);  // 005F25A9 push 0x41200000
    c.ecx = c.esp + 0x44u;  // 005F25AE lea ecx, [esp+0x44]
    W32(c.esp + 0x4Cu, c.eax);  // 005F25B2 mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 005F25B6 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBE8u);  // 005F25BC subss xmm0, [0x0083EBE8]
    Push(c, c.ecx);  // 005F25C4 push ecx
    Push(c, c.esi);  // 005F25C5 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F25C6 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x005F25D2);  // 005F25CC call [0x00922794]
    Push(c, 0x3829ABu);  // 005F25D2 push 0x3829AB
    Push(c, c.esi);  // 005F25D7 push esi
    CallAt(c, R32(0x9221A4u), 0x005F25DE);  // 005F25D8 call [0x009221A4]
    c.esp = c.esp + 0x44u;  // 005F25DE add esp, 0x44
    Push(c, 0x83AC7Cu);  // 005F25E1 push 0x83AC7C
    Push(c, c.ecx);  // 005F25E6 push ecx
    c.eax = c.esp;  // 005F25E7 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 005F25E9 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 005F25ED mov [eax], esi
    CallAt(c, 0x0011E750, 0x005F25F4);  // 005F25EF call 0x0011E750
    Push(c, c.esi);  // 005F25F4 push esi
    CallAt(c, R32(0x922540u), 0x005F25FB);  // 005F25F5 call [0x00922540]
    c.ecx = R32(c.esp + 0x4Cu);  // 005F25FB mov ecx, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 005F25FF add esp, 0x0C
    c.edi = Pop(c);  // 005F2602 pop edi
    c.esi = Pop(c);  // 005F2603 pop esi
    W32(c.fs_base, c.ecx);  // 005F2604 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F260B pop ebx
    c.esp = c.esp + 0x40u;  // 005F260C add esp, 0x40
    return Ret(c);  // 005F260F ret
}

// BroLvl_gela_HigginsPropBoat (005F2610): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles1"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_higgins_lcvp_intro"), the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, ScrWait_NotifyName ("movedone"), Scr_HashName ("reached_end_node"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySound ("artillery_water"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's Scr_QueueNotify, the script interface's GScr_UseAnimTree ("gela_dukw_prop"), the script interface's GScr_SetFlaggedAnimKnobAll, ScrWait_NotifyName ("movedone"), the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x41200000, 0x3F800000, 0xADC1542D); threads of BroLvl_gela_DukwGunnerDrone_2, BroLvl_gela_DukwProp_2, BroLvl_gela_DroneMuzzleUntilEnd; in an SEH frame, its script strings released
void BroLvl_gela_HigginsPropBoat(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F2610 push 0xFFFFFFFF
    Push(c, 0x3522BDu);  // 005F2612 push 0x3522BD
    c.eax = R32(c.fs_base);  // 005F2617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F261D push eax
    W32(c.fs_base, c.esp);  // 005F261E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005F2625 sub esp, 0x28
    Push(c, c.ebx);  // 005F2628 push ebx
    Push(c, c.esi);  // 005F2629 push esi
    Push(c, c.edi);  // 005F262A push edi
    Push(c, c.ecx);  // 005F262B push ecx
    c.ecx = c.esp;  // 005F262C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005F262E mov [esp+0x10], esp
    Push(c, 0x808F48u);  // 005F2632 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005F263C);  // 005F2637 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005F2641);  // 005F263C call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005F2641 add esp, 0x04
    Push(c, 0x83AB98u);  // 005F2644 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 005F2649 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005F264D mov edi, eax
    CallAt(c, 0x0011EB50, 0x005F2654);  // 005F264F call 0x0011EB50
    c.eax = R32(c.esp + 0x44u);  // 005F2654 mov eax, [esp+0x44]
    Push(c, c.eax);  // 005F2658 push eax
    c.ecx = c.esp + 0x2Cu;  // 005F2659 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F265D push ecx
    W32(c.esp + 0x44u, 0x0u);  // 005F265E mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922B20u), 0x005F266C);  // 005F2666 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F266C mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 005F266E mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F2672 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 005F2675 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F2679 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005F267C push 0x00
    c.eax = c.esp + 0x28u;  // 005F267E lea eax, [esp+0x28]
    Push(c, c.eax);  // 005F2682 push eax
    c.ecx = c.esp + 0x1Cu;  // 005F2683 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F2687 push ecx
    W32(c.esp + 0x38u, c.edx);  // 005F2688 mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x005F2692);  // 005F268C call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005F2692 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005F2695 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005F2698 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005F269C mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 005F269E mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005F26A7);  // 005F26A2 call 0x0011D640
    Push(c, 0x80A38Cu);  // 005F26A7 push 0x80A38C
    c.ecx = c.esp + 0x10u;  // 005F26AC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F26B5);  // 005F26B0 call 0x0011EB50
    Push(c, c.edi);  // 005F26B5 push edi
    c.edx = c.esp + 0x10u;  // 005F26B6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005F26BA push edx
    Push(c, c.esi);  // 005F26BB push esi
    W32(c.esp + 0x48u, 0x1u);  // 005F26BC mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x922548u), 0x005F26CA);  // 005F26C4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F26CA add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 005F26CD lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebx);  // 005F26D1 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005F26DA);  // 005F26D5 call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 005F26DA mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 005F26DE mov edx, [esp+0x54]
    c.esp = c.esp - 0xCu;  // 005F26E2 sub esp, 0x0C
    c.eax = c.esp;  // 005F26E5 mov eax, esp
    W32(c.eax, c.ecx);  // 005F26E7 mov [eax], ecx
    c.ecx = R32(c.esp + 0x64u);  // 005F26E9 mov ecx, [esp+0x64]
    W32(c.eax + 0x4u, c.edx);  // 005F26ED mov [eax+0x04], edx
    Push(c, c.esi);  // 005F26F0 push esi
    W32(c.eax + 0x8u, c.ecx);  // 005F26F1 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x005F26FA);  // 005F26F4 call [0x00922BA4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x6Cu)));  // 005F26FA mov al, byte ptr [esp+0x6C]
    c.esp = c.esp + 0x10u;  // 005F26FE add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_005F273B;  // 005F2703 jz 0x005F273B
    Push(c, 0xCu);  // 005F2705 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F270D);  // 005F2707 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F270D add esp, 0x04
    if (c.eax != 0) {  // 005F2712 jz 0x005F2726
        W32(c.eax, 0x7F5BA0u);  // 005F2714 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1CA0u);  // 005F271A mov dword ptr [eax+0x04], 0x5F1CA0
        W32(c.eax + 0x8u, c.esi);  // 005F2721 mov [eax+0x08], esi
        goto loc_005F2728;  // 005F2724 jmp 0x005F2728
    }
    c.eax = 0u;  // 005F2726 xor eax, eax
loc_005F2728:
    Push(c, 0x0u);  // 005F2728 push 0x00
    Push(c, c.eax);  // 005F272A push eax
    Push(c, c.esi);  // 005F272B push esi
    Push(c, 0x0u);  // 005F272C push 0x00
    Push(c, 0x0u);  // 005F272E push 0x00
    Push(c, 0x0u);  // 005F2730 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2738);  // 005F2732 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F2738 add esp, 0x18
loc_005F273B:
    Push(c, 0xCu);  // 005F273B push 0x0C
    CallAt(c, R32(0x922928u), 0x005F2743);  // 005F273D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F2743 add esp, 0x04
    if (c.eax != 0) {  // 005F2748 jz 0x005F275C
        W32(c.eax, 0x7F5BA0u);  // 005F274A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D64E0u);  // 005F2750 mov dword ptr [eax+0x04], 0x5D64E0
        W32(c.eax + 0x8u, c.esi);  // 005F2757 mov [eax+0x08], esi
        goto loc_005F275E;  // 005F275A jmp 0x005F275E
    }
    c.eax = 0u;  // 005F275C xor eax, eax
loc_005F275E:
    Push(c, 0x0u);  // 005F275E push 0x00
    Push(c, c.eax);  // 005F2760 push eax
    Push(c, c.esi);  // 005F2761 push esi
    Push(c, 0x0u);  // 005F2762 push 0x00
    Push(c, 0x0u);  // 005F2764 push 0x00
    Push(c, 0x0u);  // 005F2766 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F276E);  // 005F2768 call [0x0092216C]
    Push(c, 0xCu);  // 005F276E push 0x0C
    CallAt(c, R32(0x922928u), 0x005F2776);  // 005F2770 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F2776 add esp, 0x1C
    if (c.eax != 0) {  // 005F277B jz 0x005F278F
        W32(c.eax, 0x7F5BA0u);  // 005F277D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F2783 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.esi);  // 005F278A mov [eax+0x08], esi
        goto loc_005F2791;  // 005F278D jmp 0x005F2791
    }
    c.eax = 0u;  // 005F278F xor eax, eax
loc_005F2791:
    Push(c, 0x0u);  // 005F2791 push 0x00
    Push(c, c.eax);  // 005F2793 push eax
    Push(c, c.esi);  // 005F2794 push esi
    Push(c, 0x0u);  // 005F2795 push 0x00
    Push(c, 0x0u);  // 005F2797 push 0x00
    Push(c, 0x0u);  // 005F2799 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F27A1);  // 005F279B call [0x0092216C]
    c.edi = R32(c.esp + 0x60u);  // 005F27A1 mov edi, [esp+0x60]
    c.edx = c.esp + 0x40u;  // 005F27A5 lea edx, [esp+0x40]
    Push(c, c.edi);  // 005F27A9 push edi
    Push(c, c.edx);  // 005F27AA push edx
    CallAt(c, R32(0x922B20u), 0x005F27B1);  // 005F27AB call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F27B1 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005F27B3 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F27B7 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x6Cu);  // 005F27BA mov ecx, [esp+0x6C]
    Push(c, 0x0u);  // 005F27BE push 0x00
    Push(c, 0x0u);  // 005F27C0 push 0x00
    W32(c.esp + 0x48u, c.edx);  // 005F27C2 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005F27C6 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005F27C9 push ecx
    c.edx = c.esp + 0x48u;  // 005F27CA lea edx, [esp+0x48]
    Push(c, c.edx);  // 005F27CE push edx
    Push(c, c.esi);  // 005F27CF push esi
    W32(c.esp + 0x58u, c.eax);  // 005F27D0 mov [esp+0x58], eax
    CallAt(c, R32(0x922794u), 0x005F27DA);  // 005F27D4 call [0x00922794]
    c.esp = c.esp + 0x34u;  // 005F27DA add esp, 0x34
    Push(c, 0x83AC7Cu);  // 005F27DD push 0x83AC7C
    Push(c, c.ecx);  // 005F27E2 push ecx
    c.eax = c.esp;  // 005F27E3 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005F27E5 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005F27E9 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005F27F0);  // 005F27EB call 0x0011E750
    c.eax = c.esp + 0x64u;  // 005F27F0 lea eax, [esp+0x64]
    Push(c, 0x83ABFCu);  // 005F27F4 push 0x83ABFC
    Push(c, c.eax);  // 005F27F9 push eax
    CallAt(c, 0x0011D890, 0x005F27FF);  // 005F27FA call 0x0011D890
    c.eax = R32(c.eax);  // 005F27FF mov eax, [eax]
    Push(c, c.eax);  // 005F2801 push eax
    Push(c, c.esi);  // 005F2802 push esi
    CallAt(c, R32(0x9221A4u), 0x005F2809);  // 005F2803 call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 005F2809 add esp, 0x18
    Push(c, 0x7F7ABCu);  // 005F280C push 0x7F7ABC
    c.ecx = c.esp + 0x60u;  // 005F2811 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x005F281A);  // 005F2815 call 0x0011EB50
    Push(c, 0x0u);  // 005F281A push 0x00
    Push(c, 0x0u);  // 005F281C push 0x00
    Push(c, 0x0u);  // 005F281E push 0x00
    c.ecx = c.esp + 0x68u;  // 005F2820 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005F2824 push ecx
    Push(c, c.esi);  // 005F2825 push esi
    W32(c.esp + 0x50u, 0x2u);  // 005F2826 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221DCu), 0x005F2834);  // 005F282E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005F2834 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 005F2837 lea ecx, [esp+0x5C]
    W32(c.esp + 0x3Cu, c.ebx);  // 005F283B mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005F2844);  // 005F283F call 0x0011D640
    Push(c, 0x7F4E40u);  // 005F2844 push 0x7F4E40
    c.ecx = c.esp + 0x60u;  // 005F2849 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x005F2852);  // 005F284D call 0x0011EB50
    Push(c, 0x0u);  // 005F2852 push 0x00
    Push(c, 0x0u);  // 005F2854 push 0x00
    Push(c, 0x0u);  // 005F2856 push 0x00
    c.edx = c.esp + 0x68u;  // 005F2858 lea edx, [esp+0x68]
    Push(c, c.edx);  // 005F285C push edx
    Push(c, c.esi);  // 005F285D push esi
    W32(c.esp + 0x50u, 0x3u);  // 005F285E mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221DCu), 0x005F286C);  // 005F2866 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005F286C add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 005F286F lea ecx, [esp+0x5C]
    W32(c.esp + 0x3Cu, c.ebx);  // 005F2873 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005F287C);  // 005F2877 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 005F287C lea eax, [esp+0x28]
    Push(c, c.edi);  // 005F2880 push edi
    Push(c, c.eax);  // 005F2881 push eax
    CallAt(c, R32(0x922B20u), 0x005F2888);  // 005F2882 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F2888 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 005F288A mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F288E mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005F2891 push 0x00
    Push(c, 0x0u);  // 005F2893 push 0x00
    W32(c.esp + 0x24u, c.edx);  // 005F2895 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 005F2899 mov eax, [eax+0x08]
    Push(c, 0x41200000u);  // 005F289C push 0x41200000
    c.ecx = c.esp + 0x24u;  // 005F28A1 lea ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.eax);  // 005F28A5 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 005F28A9 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x808C10u);  // 005F28AF subss xmm0, [0x00808C10]
    Push(c, c.ecx);  // 005F28B7 push ecx
    Push(c, c.esi);  // 005F28B8 push esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F28B9 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922794u), 0x005F28C5);  // 005F28BF call [0x00922794]
    Push(c, 0x3829ABu);  // 005F28C5 push 0x3829AB
    Push(c, c.esi);  // 005F28CA push esi
    CallAt(c, R32(0x9221A4u), 0x005F28D1);  // 005F28CB call [0x009221A4]
    c.esp = c.esp + 0x24u;  // 005F28D1 add esp, 0x24
    Push(c, 0x808B8Cu);  // 005F28D4 push 0x808B8C
    c.ecx = c.esp + 0x50u;  // 005F28D9 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x005F28E2);  // 005F28DD call 0x0011EB50
    c.edx = c.esp + 0x4Cu;  // 005F28E2 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005F28E6 push edx
    Push(c, c.esi);  // 005F28E7 push esi
    W32(c.esp + 0x44u, 0x4u);  // 005F28E8 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9225F0u), 0x005F28F6);  // 005F28F0 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005F28F6 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 005F28F9 lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.ebx);  // 005F28FD mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005F2906);  // 005F2901 call 0x0011D640
    c.eax = R32(0x8C95F0u);  // 005F2906 mov eax, [0x008C95F0]
    c.ecx = R32(0x8C95E4u);  // 005F290B mov ecx, [0x008C95E4]
    Push(c, 0x1u);  // 005F2911 push 0x01
    Push(c, 0x3F800000u);  // 005F2913 push 0x3F800000
    Push(c, 0x3F800000u);  // 005F2918 push 0x3F800000
    Push(c, 0x3F800000u);  // 005F291D push 0x3F800000
    Push(c, c.eax);  // 005F2922 push eax
    Push(c, c.ecx);  // 005F2923 push ecx
    Push(c, 0xADC1542Du);  // 005F2924 push 0xADC1542D
    Push(c, c.esi);  // 005F2929 push esi
    CallAt(c, R32(0x9225E4u), 0x005F2930);  // 005F292A call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 005F2930 add esp, 0x20
    Push(c, 0x83AC7Cu);  // 005F2933 push 0x83AC7C
    Push(c, c.ecx);  // 005F2938 push ecx
    c.eax = c.esp;  // 005F2939 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005F293B mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005F293F mov [eax], esi
    CallAt(c, 0x0011E750, 0x005F2946);  // 005F2941 call 0x0011E750
    Push(c, c.esi);  // 005F2946 push esi
    CallAt(c, R32(0x922540u), 0x005F294D);  // 005F2947 call [0x00922540]
    c.ecx = R32(c.esp + 0x40u);  // 005F294D mov ecx, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 005F2951 add esp, 0x0C
    c.edi = Pop(c);  // 005F2954 pop edi
    c.esi = Pop(c);  // 005F2955 pop esi
    W32(c.fs_base, c.ecx);  // 005F2956 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F295D pop ebx
    c.esp = c.esp + 0x34u;  // 005F295E add esp, 0x34
    return Ret(c);  // 005F2961 ret
}

// BroLvl_gela_GetOrigin_Spawn_script_model (005F5800): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_SetTargetname ("wounded_drones"), HashMap_Index_PROLOGUE_4642B0, the script interface's Scr_RandomInt, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, the script interface's GScr_SetModel, the script interface's GScr_UseAnimTree ("gela_wounded"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, HashMap_Index_PROLOGUE_4642B0, the script interface's Scr_RandomInt, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, the script interface's GScr_SetModel, the script interface's ScrEnt_SetTargetname ("wounded_drones"), the script interface's GScr_UseAnimTree ("gela_wounded"), Scr_Wait, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_gela_GetOrigin_Spawn_script_model(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005F5800 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005F5806 push 0xFFFFFFFF
    Push(c, 0x352570u);  // 005F5808 push 0x352570
    Push(c, c.eax);  // 005F580D push eax
    W32(c.fs_base, c.esp);  // 005F580E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005F5815 sub esp, 0x24
    Push(c, c.ebx);  // 005F5818 push ebx
    Push(c, c.ebp);  // 005F5819 push ebp
    Push(c, c.esi);  // 005F581A push esi
    Push(c, c.edi);  // 005F581B push edi
    c.edi = R32(c.esp + 0x48u);  // 005F581C mov edi, [esp+0x48]
    if (c.edi == 0x1u) goto loc_005F5BD3;  // 005F5823 jz 0x005F5BD3
    Push(c, 0x83AB98u);  // 005F5829 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 005F582E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F5837);  // 005F5832 call 0x0011EB50
    c.ebx = R32(c.esp + 0x44u);  // 005F5837 mov ebx, [esp+0x44]
    c.eax = c.esp + 0x28u;  // 005F583B lea eax, [esp+0x28]
    Push(c, c.ebx);  // 005F583F push ebx
    Push(c, c.eax);  // 005F5840 push eax
    W32(c.esp + 0x44u, 0x0u);  // 005F5841 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922B20u), 0x005F584F);  // 005F5849 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F584F mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 005F5851 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F5855 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 005F5858 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 005F585C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005F585F push 0x00
    c.ecx = c.esp + 0x28u;  // 005F5861 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F5865 push ecx
    c.edx = c.esp + 0x20u;  // 005F5866 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F586A push edx
    W32(c.esp + 0x38u, c.eax);  // 005F586B mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x005F5875);  // 005F586F call [0x009222F0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005F5875 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005F5878 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F587B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005F587F mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 005F5881 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005F588A);  // 005F5885 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 005F588A lea eax, [esp+0x28]
    Push(c, c.ebx);  // 005F588E push ebx
    Push(c, c.eax);  // 005F588F push eax
    CallAt(c, R32(0x922BA0u), 0x005F5896);  // 005F5890 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005F5896 mov edx, [eax]
    Push(c, c.ecx);  // 005F5898 push ecx
    c.ecx = c.esp;  // 005F5899 mov ecx, esp
    W32(c.ecx, c.edx);  // 005F589B mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005F589D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005F58A0 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005F58A3 mov [ecx+0x04], edx
    Push(c, c.esi);  // 005F58A6 push esi
    W32(c.ecx + 0x8u, c.eax);  // 005F58A7 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005F58B0);  // 005F58AA call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005F58B0 add esp, 0x10
    Push(c, 0x7F60ECu);  // 005F58B3 push 0x7F60EC
    c.ecx = c.esp + 0x14u;  // 005F58B8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F58C1);  // 005F58BC call 0x0011EB50
    Push(c, c.ecx);  // 005F58C1 push ecx
    c.edx = c.esp + 0x14u;  // 005F58C2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005F58C6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F58C8 mov [esp+0x1C], esp
    Push(c, c.edx);  // 005F58CC push edx
    W32(c.esp + 0x44u, 0x1u);  // 005F58CD mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D5E0, 0x005F58DA);  // 005F58D5 call 0x0011D5E0
    Push(c, c.esi);  // 005F58DA push esi
    CallAt(c, R32(0x922B54u), 0x005F58E1);  // 005F58DB call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005F58E1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F58E4 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005F58E8 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005F58F1);  // 005F58EC call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005F58F1 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005F58F7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F58FB push eax
    c.ecx = c.ecx + 0x814u;  // 005F58FC add ecx, 0x814
    W32(c.esp + 0x14u, 0x658F810Au);  // 005F5902 mov dword ptr [esp+0x14], 0x658F810A
    CallAt(c, 0x004642B0, 0x005F590F);  // 005F590A call 0x004642B0
    c.eax = R32(c.eax + 0xCu);  // 005F590F mov eax, [eax+0x0C]
    Push(c, c.eax);  // 005F5912 push eax
    CallAt(c, R32(0x92222Cu), 0x005F5919);  // 005F5913 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005F5919 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005F591C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F5920 push ecx
    c.ecx = R32(0x921EBCu);  // 005F5921 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005F5927 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F592B push edx
    c.ecx = c.ecx + 0x814u;  // 005F592C add ecx, 0x814
    W32(c.esp + 0x18u, c.eax);  // 005F5932 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, 0x658F810Au);  // 005F5936 mov dword ptr [esp+0x1C], 0x658F810A
    CallAt(c, 0x004642B0, 0x005F5943);  // 005F593E call 0x004642B0
    c.ecx = c.eax;  // 005F5943 mov ecx, eax
    CallAt(c, 0x00461230, 0x005F594A);  // 005F5945 call 0x00461230
    Push(c, 0x0u);  // 005F594A push 0x00
    Push(c, c.eax);  // 005F594C push eax
    Push(c, c.esi);  // 005F594D push esi
    CallAt(c, R32(0x922548u), 0x005F5954);  // 005F594E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F5954 add esp, 0x0C
    Push(c, 0x808B68u);  // 005F5957 push 0x808B68
    c.ecx = c.esp + 0x14u;  // 005F595C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F5965);  // 005F5960 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005F5965 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F5969 push eax
    Push(c, c.esi);  // 005F596A push esi
    W32(c.esp + 0x44u, 0x2u);  // 005F596B mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9225F0u), 0x005F5979);  // 005F5973 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005F5979 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F597C lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005F5980 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005F5989);  // 005F5984 call 0x0011D640
    c.eax = 0u;  // 005F5989 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 005F598E setl al
    if (c.eax != 0) {  // 005F5993 jz 0x005F5B30
        Push(c, 0x83AB98u);  // 005F5999 push 0x83AB98
        c.ecx = c.esp + 0x14u;  // 005F599E lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x005F59A7);  // 005F59A2 call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 005F59A7 lea ecx, [esp+0x28]
        Push(c, c.ebx);  // 005F59AB push ebx
        Push(c, c.ecx);  // 005F59AC push ecx
        W32(c.esp + 0x44u, 0x3u);  // 005F59AD mov dword ptr [esp+0x44], 0x03
        CallAt(c, R32(0x922B20u), 0x005F59BB);  // 005F59B5 call [0x00922B20]
        c.edx = R32(c.eax);  // 005F59BB mov edx, [eax]
        W32(c.esp + 0x24u, c.edx);  // 005F59BD mov [esp+0x24], edx
        c.ecx = R32(c.eax + 0x4u);  // 005F59C1 mov ecx, [eax+0x04]
        W32(c.esp + 0x28u, c.ecx);  // 005F59C4 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x8u);  // 005F59C8 mov edx, [eax+0x08]
        Push(c, 0x0u);  // 005F59CB push 0x00
        c.eax = c.esp + 0x28u;  // 005F59CD lea eax, [esp+0x28]
        Push(c, c.eax);  // 005F59D1 push eax
        c.ecx = c.esp + 0x20u;  // 005F59D2 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005F59D6 push ecx
        W32(c.esp + 0x38u, c.edx);  // 005F59D7 mov [esp+0x38], edx
        CallAt(c, R32(0x9222F0u), 0x005F59E1);  // 005F59DB call [0x009222F0]
        c.edi = c.eax;  // 005F59E1 mov edi, eax
        c.esp = c.esp + 0x14u;  // 005F59E3 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 005F59E6 lea ecx, [esp+0x10]
        W32(c.esp + 0x18u, c.edi);  // 005F59EA mov [esp+0x18], edi
        W32(c.esp + 0x3Cu, c.ebp);  // 005F59EE mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x005F59F7);  // 005F59F2 call 0x0011D640
        c.edx = c.esp + 0x28u;  // 005F59F7 lea edx, [esp+0x28]
        Push(c, c.ebx);  // 005F59FB push ebx
        Push(c, c.edx);  // 005F59FC push edx
        CallAt(c, R32(0x922BA0u), 0x005F5A03);  // 005F59FD call [0x00922BA0]
        c.edx = R32(c.eax);  // 005F5A03 mov edx, [eax]
        Push(c, c.ecx);  // 005F5A05 push ecx
        c.ecx = c.esp;  // 005F5A06 mov ecx, esp
        W32(c.ecx, c.edx);  // 005F5A08 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 005F5A0A mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 005F5A0D mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 005F5A10 mov [ecx+0x04], edx
        Push(c, c.edi);  // 005F5A13 push edi
        W32(c.ecx + 0x8u, c.eax);  // 005F5A14 mov [ecx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x005F5A1D);  // 005F5A17 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 005F5A1D add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 005F5A20 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005F5A24 push ecx
        c.ecx = R32(0x921EBCu);  // 005F5A25 mov ecx, [0x00921EBC]
        c.ecx = c.ecx + 0x814u;  // 005F5A2B add ecx, 0x814
        W32(c.esp + 0x18u, 0x658F810Au);  // 005F5A31 mov dword ptr [esp+0x18], 0x658F810A
        CallAt(c, 0x004642B0, 0x005F5A3E);  // 005F5A39 call 0x004642B0
        c.eax = R32(c.eax + 0xCu);  // 005F5A3E mov eax, [eax+0x0C]
        Push(c, c.eax);  // 005F5A41 push eax
        CallAt(c, R32(0x92222Cu), 0x005F5A48);  // 005F5A42 call [0x0092222C]
        c.ecx = R32(0x921EBCu);  // 005F5A48 mov ecx, [0x00921EBC]
        c.esp = c.esp + 0x4u;  // 005F5A4E add esp, 0x04
        c.edx = c.esp + 0x10u;  // 005F5A51 lea edx, [esp+0x10]
        W32(c.esp + 0x10u, c.eax);  // 005F5A55 mov [esp+0x10], eax
        Push(c, c.edx);  // 005F5A59 push edx
        c.eax = c.esp + 0x18u;  // 005F5A5A lea eax, [esp+0x18]
        Push(c, c.eax);  // 005F5A5E push eax
        c.ecx = c.ecx + 0x814u;  // 005F5A5F add ecx, 0x814
        W32(c.esp + 0x1Cu, 0x658F810Au);  // 005F5A65 mov dword ptr [esp+0x1C], 0x658F810A
        CallAt(c, 0x004642B0, 0x005F5A72);  // 005F5A6D call 0x004642B0
        c.ecx = c.eax;  // 005F5A72 mov ecx, eax
        CallAt(c, 0x00461230, 0x005F5A79);  // 005F5A74 call 0x00461230
        Push(c, 0x0u);  // 005F5A79 push 0x00
        Push(c, c.eax);  // 005F5A7B push eax
        Push(c, c.edi);  // 005F5A7C push edi
        CallAt(c, R32(0x922548u), 0x005F5A83);  // 005F5A7D call [0x00922548]
        c.esp = c.esp + 0xCu;  // 005F5A83 add esp, 0x0C
        Push(c, 0x7F60ECu);  // 005F5A86 push 0x7F60EC
        c.ecx = c.esp + 0x14u;  // 005F5A8B lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x005F5A94);  // 005F5A8F call 0x0011EB50
        Push(c, c.ecx);  // 005F5A94 push ecx
        c.edx = c.esp + 0x14u;  // 005F5A95 lea edx, [esp+0x14]
        c.ecx = c.esp;  // 005F5A99 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 005F5A9B mov [esp+0x18], esp
        Push(c, c.edx);  // 005F5A9F push edx
        W32(c.esp + 0x44u, 0x4u);  // 005F5AA0 mov dword ptr [esp+0x44], 0x04
        CallAt(c, 0x0011D5E0, 0x005F5AAD);  // 005F5AA8 call 0x0011D5E0
        Push(c, c.edi);  // 005F5AAD push edi
        CallAt(c, R32(0x922B54u), 0x005F5AB4);  // 005F5AAE call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 005F5AB4 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 005F5AB7 lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebp);  // 005F5ABB mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x005F5AC4);  // 005F5ABF call 0x0011D640
        Push(c, 0x808B68u);  // 005F5AC4 push 0x808B68
        c.ecx = c.esp + 0x14u;  // 005F5AC9 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x005F5AD2);  // 005F5ACD call 0x0011EB50
        c.eax = c.esp + 0x10u;  // 005F5AD2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005F5AD6 push eax
        Push(c, c.edi);  // 005F5AD7 push edi
        W32(c.esp + 0x44u, 0x5u);  // 005F5AD8 mov dword ptr [esp+0x44], 0x05
        CallAt(c, R32(0x9225F0u), 0x005F5AE6);  // 005F5AE0 call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 005F5AE6 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 005F5AE9 lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebp);  // 005F5AED mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x005F5AF6);  // 005F5AF1 call 0x0011D640
        Push(c, 0x3F000000u);  // 005F5AF6 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x005F5B00);  // 005F5AFB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005F5B00 add esp, 0x04
        c.ecx = c.esp + 0x48u;  // 005F5B03 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 005F5B07 push ecx
        c.edx = c.esp + 0x1Cu;  // 005F5B08 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005F5B0C push edx
        Push(c, c.ecx);  // 005F5B0D push ecx
        c.eax = c.esp;  // 005F5B0E mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 005F5B10 mov [esp+0x20], esp
        Push(c, 0x5C4E30u);  // 005F5B14 push 0x5C4E30
        Push(c, 0x0u);  // 005F5B19 push 0x00
        Push(c, 0x0u);  // 005F5B1B push 0x00
        Push(c, 0x0u);  // 005F5B1D push 0x00
        Push(c, 0x0u);  // 005F5B1F push 0x00
        W32(c.eax, c.esi);  // 005F5B21 mov [eax], esi
        CallAt(c, 0x0045AD90, 0x005F5B28);  // 005F5B23 call 0x0045AD90
        c.esp = c.esp + 0x20u;  // 005F5B28 add esp, 0x20
        goto loc_005F5BBF;  // 005F5B2B jmp 0x005F5BBF
    }
    ua = c.edi; ub = 0x3u;
    c.ebp = R32(0x922EB4u);  // 005F5B33 mov ebp, [0x00922EB4]
    if (ua == ub) {  // 005F5B39 jnz 0x005F5B42
        c.ebp = 0x2CD39B10u;  // 005F5B3B mov ebp, 0x2CD39B10
        goto loc_005F5B7C;  // 005F5B40 jmp 0x005F5B7C
    }
    if (c.edi == 0x4u) {  // 005F5B45 jnz 0x005F5B4E
        c.ebp = 0x2CD39B17u;  // 005F5B47 mov ebp, 0x2CD39B17
        goto loc_005F5B7C;  // 005F5B4C jmp 0x005F5B7C
    }
    if (c.edi == 0x5u) {  // 005F5B51 jnz 0x005F5B5A
        c.ebp = 0x2CD39B16u;  // 005F5B53 mov ebp, 0x2CD39B16
        goto loc_005F5B7C;  // 005F5B58 jmp 0x005F5B7C
    }
    if (c.edi == 0x6u) {  // 005F5B5D jnz 0x005F5B66
        c.ebp = 0x2CD39B15u;  // 005F5B5F mov ebp, 0x2CD39B15
        goto loc_005F5B7C;  // 005F5B64 jmp 0x005F5B7C
    }
    if (c.edi == 0x7u) {  // 005F5B69 jnz 0x005F5B72
        c.ebp = 0x2CD39B14u;  // 005F5B6B mov ebp, 0x2CD39B14
        goto loc_005F5B7C;  // 005F5B70 jmp 0x005F5B7C
    }
    if (c.edi != 0x8u) goto loc_005F5B7C;  // 005F5B75 jnz 0x005F5B7C
    c.ebp = 0x2CD39B1Bu;  // 005F5B77 mov ebp, 0x2CD39B1B
loc_005F5B7C:
    Push(c, 0x3F000000u);  // 005F5B7C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005F5B86);  // 005F5B81 call 0x0011E4F0
    Push(c, 0x10u);  // 005F5B86 push 0x10
    CallAt(c, R32(0x922928u), 0x005F5B8E);  // 005F5B88 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005F5B8E add esp, 0x08
    if (c.eax != 0) {  // 005F5B93 jz 0x005F5BAA
        W32(c.eax, 0x7F4B00u);  // 005F5B95 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x5C5070u);  // 005F5B9B mov dword ptr [eax+0x04], 0x5C5070
        W32(c.eax + 0x8u, c.esi);  // 005F5BA2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 005F5BA5 mov [eax+0x0C], ebp
        goto loc_005F5BAC;  // 005F5BA8 jmp 0x005F5BAC
    }
    c.eax = 0u;  // 005F5BAA xor eax, eax
loc_005F5BAC:
    Push(c, 0x0u);  // 005F5BAC push 0x00
    Push(c, c.eax);  // 005F5BAE push eax
    Push(c, c.esi);  // 005F5BAF push esi
    Push(c, 0x0u);  // 005F5BB0 push 0x00
    Push(c, 0x0u);  // 005F5BB2 push 0x00
    Push(c, 0x0u);  // 005F5BB4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F5BBC);  // 005F5BB6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F5BBC add esp, 0x18
loc_005F5BBF:
    Push(c, 0x3DCCCCCDu);  // 005F5BBF push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005F5BC9);  // 005F5BC4 call 0x0011E4F0
    Push(c, c.ebx);  // 005F5BC9 push ebx
    CallAt(c, R32(0x922540u), 0x005F5BD0);  // 005F5BCA call [0x00922540]
    c.esp = c.esp + 0x8u;  // 005F5BD0 add esp, 0x08
loc_005F5BD3:
    c.ecx = R32(c.esp + 0x34u);  // 005F5BD3 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005F5BD7 pop edi
    c.esi = Pop(c);  // 005F5BD8 pop esi
    c.ebp = Pop(c);  // 005F5BD9 pop ebp
    W32(c.fs_base, c.ecx);  // 005F5BDA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F5BE1 pop ebx
    c.esp = c.esp + 0x30u;  // 005F5BE2 add esp, 0x30
    return Ret(c);  // 005F5BE5 ret
}

// BroLvl_gela_UseAnimTree_RandomInt_gela_drone (005F6960): calls the script interface's GScr_UseAnimTree ("gela_drone"), the script interface's Scr_RandomInt, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, BroLvl_gela_DroneMuzzleFlash, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_gela_UseAnimTree_RandomInt_gela_drone(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005F6960 push 0xFFFFFFFF
    Push(c, 0x352613u);  // 005F6962 push 0x352613
    c.eax = R32(c.fs_base);  // 005F6967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F696D push eax
    W32(c.fs_base, c.esp);  // 005F696E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xC8u;  // 005F6975 sub esp, 0xC8
    Push(c, c.ebx);  // 005F697B push ebx
    Push(c, c.ebp);  // 005F697C push ebp
    Push(c, c.esi);  // 005F697D push esi
    Push(c, c.edi);  // 005F697E push edi
    Push(c, 0x808BA8u);  // 005F697F push 0x808BA8
    c.ecx = c.esp + 0x18u;  // 005F6984 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F698D);  // 005F6988 call 0x0011EB50
    c.edi = R32(c.esp + 0xE8u);  // 005F698D mov edi, [esp+0xE8]
    c.eax = c.esp + 0x14u;  // 005F6994 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F6998 push eax
    Push(c, c.edi);  // 005F6999 push edi
    W32(c.esp + 0xE8u, 0x0u);  // 005F699A mov dword ptr [esp+0xE8], 0x00
    CallAt(c, R32(0x9225F0u), 0x005F69AB);  // 005F69A5 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005F69AB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005F69AE lea ecx, [esp+0x14]
    W32(c.esp + 0xE0u, 0xFFFFFFFFu);  // 005F69B2 mov dword ptr [esp+0xE0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F69C2);  // 005F69BD call 0x0011D640
    c.esi = R32(c.esp + 0xECu);  // 005F69C2 mov esi, [esp+0xEC]
    c.ebp = 0x79A7FE81u;  // 005F69C9 mov ebp, 0x79A7FE81
    c.edi = c.edi;  // 005F69CE mov edi, edi
loc_005F69D0:
    Push(c, 0x2u);  // 005F69D0 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005F69D8);  // 005F69D2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005F69D8 add esp, 0x04
    ua = c.eax;
    c.edx = c.esp + 0x10u;  // 005F69DD lea edx, [esp+0x10]
    if (ua != 0) {  // 005F69E1 jz 0x005F6A80
        c.ecx = c.esp + 0x14u;  // 005F69E7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005F69EB push ecx
        c.ecx = R32(0x921EBCu);  // 005F69EC mov ecx, [0x00921EBC]
        Push(c, c.edx);  // 005F69F2 push edx
        c.ecx = c.ecx + 0x744u;  // 005F69F3 add ecx, 0x744
        W32(c.esp + 0x1Cu, 0x89F1E110u);  // 005F69F9 mov dword ptr [esp+0x1C], 0x89F1E110
        W32(c.esp + 0x18u, 0x4AFD3C91u);  // 005F6A01 mov dword ptr [esp+0x18], 0x4AFD3C91
        CallAt(c, 0x00464380, 0x005F6A0E);  // 005F6A09 call 0x00464380
        c.ecx = c.eax;  // 005F6A0E mov ecx, eax
        CallAt(c, 0x004612F0, 0x005F6A15);  // 005F6A10 call 0x004612F0
        c.ebx = c.eax;  // 005F6A15 mov ebx, eax
        c.eax = R32(c.ebx + 0x8u);  // 005F6A17 mov eax, [ebx+0x08]
        if (int32_t(c.eax) == 0) {  // 005F6A1C jnbe 0x005F6A29
            Push(c, 0x4u);  // 005F6A1E push 0x04
            Push(c, 0x1u);  // 005F6A20 push 0x01
            c.ecx = c.ebx;  // 005F6A22 mov ecx, ebx
            CallAt(c, 0x0045D480, 0x005F6A29);  // 005F6A24 call 0x0045D480
        }
        c.ebx = R32(c.ebx);  // 005F6A29 mov ebx, [ebx]
        c.ebx = R32(c.ebx);  // 005F6A2B mov ebx, [ebx]
        c.eax = c.esp + 0x78u;  // 005F6A2D lea eax, [esp+0x78]
        Push(c, c.esi);  // 005F6A31 push esi
        Push(c, c.eax);  // 005F6A32 push eax
        CallAt(c, R32(0x922BA0u), 0x005F6A39);  // 005F6A33 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 005F6A39 mov ecx, [eax]
        W32(c.esp + 0x5Cu, c.ecx);  // 005F6A3B mov [esp+0x5C], ecx
        c.edx = R32(c.eax + 0x4u);  // 005F6A3F mov edx, [eax+0x04]
        W32(c.esp + 0x60u, c.edx);  // 005F6A42 mov [esp+0x60], edx
        c.eax = R32(c.eax + 0x8u);  // 005F6A46 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x98u;  // 005F6A49 lea ecx, [esp+0x98]
        Push(c, c.esi);  // 005F6A50 push esi
        Push(c, c.ecx);  // 005F6A51 push ecx
        W32(c.esp + 0x6Cu, c.eax);  // 005F6A52 mov [esp+0x6C], eax
        CallAt(c, R32(0x922B20u), 0x005F6A5C);  // 005F6A56 call [0x00922B20]
        c.edx = R32(c.eax);  // 005F6A5C mov edx, [eax]
        W32(c.esp + 0x40u, c.edx);  // 005F6A5E mov [esp+0x40], edx
        c.ecx = R32(c.eax + 0x4u);  // 005F6A62 mov ecx, [eax+0x04]
        W32(c.esp + 0x44u, c.ecx);  // 005F6A65 mov [esp+0x44], ecx
        c.edx = R32(c.eax + 0x8u);  // 005F6A69 mov edx, [eax+0x08]
        Push(c, c.ebx);  // 005F6A6C push ebx
        c.eax = c.esp + 0x68u;  // 005F6A6D lea eax, [esp+0x68]
        Push(c, c.eax);  // 005F6A71 push eax
        c.ecx = c.esp + 0x48u;  // 005F6A72 lea ecx, [esp+0x48]
        W32(c.esp + 0x50u, c.edx);  // 005F6A76 mov [esp+0x50], edx
        Push(c, c.ecx);  // 005F6A7A push ecx
        goto loc_005F6CAF;  // 005F6A7B jmp 0x005F6CAF
    }
    c.ecx = R32(0x921EBCu);  // 005F6A80 mov ecx, [0x00921EBC]
    Push(c, c.edx);  // 005F6A86 push edx
    c.eax = c.esp + 0x18u;  // 005F6A87 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F6A8B push eax
    c.ecx = c.ecx + 0x744u;  // 005F6A8C add ecx, 0x744
    W32(c.esp + 0x18u, 0x89F1E110u);  // 005F6A92 mov dword ptr [esp+0x18], 0x89F1E110
    W32(c.esp + 0x1Cu, c.ebp);  // 005F6A9A mov [esp+0x1C], ebp
    CallAt(c, 0x00464380, 0x005F6AA3);  // 005F6A9E call 0x00464380
    c.ecx = c.eax;  // 005F6AA3 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F6AAA);  // 005F6AA5 call 0x004612F0
    c.ebx = c.eax;  // 005F6AAA mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 005F6AAC mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 005F6AB1 jnbe 0x005F6ABE
        Push(c, 0x4u);  // 005F6AB3 push 0x04
        Push(c, 0x1u);  // 005F6AB5 push 0x01
        c.ecx = c.ebx;  // 005F6AB7 mov ecx, ebx
        CallAt(c, 0x0045D480, 0x005F6ABE);  // 005F6AB9 call 0x0045D480
    }
    c.eax = R32(c.ebx);  // 005F6ABE mov eax, [ebx]
    c.ebx = R32(c.eax);  // 005F6AC0 mov ebx, [eax]
    c.ecx = c.esp + 0xC0u;  // 005F6AC2 lea ecx, [esp+0xC0]
    Push(c, c.esi);  // 005F6AC9 push esi
    Push(c, c.ecx);  // 005F6ACA push ecx
    CallAt(c, R32(0x922BA0u), 0x005F6AD1);  // 005F6ACB call [0x00922BA0]
    c.edx = R32(c.eax);  // 005F6AD1 mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 005F6AD3 mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F6AD7 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 005F6ADA mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F6ADE mov edx, [eax+0x08]
    c.eax = c.esp + 0xB0u;  // 005F6AE1 lea eax, [esp+0xB0]
    Push(c, c.esi);  // 005F6AE8 push esi
    Push(c, c.eax);  // 005F6AE9 push eax
    W32(c.esp + 0x78u, c.edx);  // 005F6AEA mov [esp+0x78], edx
    CallAt(c, R32(0x922B20u), 0x005F6AF4);  // 005F6AEE call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F6AF4 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 005F6AF6 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F6AFA mov edx, [eax+0x04]
    Push(c, c.ebx);  // 005F6AFD push ebx
    W32(c.esp + 0x60u, c.edx);  // 005F6AFE mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 005F6B02 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 005F6B05 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 005F6B09 push ecx
    c.edx = c.esp + 0x60u;  // 005F6B0A lea edx, [esp+0x60]
    Push(c, c.edx);  // 005F6B0E push edx
    Push(c, 0x54E3B2B6u);  // 005F6B0F push 0x54E3B2B6
    Push(c, c.edi);  // 005F6B14 push edi
    W32(c.esp + 0x74u, c.eax);  // 005F6B15 mov [esp+0x74], eax
    CallAt(c, R32(0x9224C0u), 0x005F6B1F);  // 005F6B19 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005F6B1F add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 005F6B22 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F6B27 push eax
    Push(c, c.ecx);  // 005F6B28 push ecx
    c.eax = c.esp;  // 005F6B29 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F6B2B mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005F6B2F mov [eax], edi
    CallAt(c, 0x0011E570, 0x005F6B36);  // 005F6B31 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005F6B36 add esp, 0x04
    c.eax = c.esp;  // 005F6B39 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6B3B mov [esp+0x14], esp
    Push(c, c.ecx);  // 005F6B3F push ecx
    W32(c.eax, c.esi);  // 005F6B40 mov [eax], esi
    c.eax = c.esp;  // 005F6B42 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F6B44 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005F6B48 mov [eax], edi
    CallAt(c, 0x005F00C0, 0x005F6B4F);  // 005F6B4A call 0x005F00C0
    c.esp = c.esp + 0x8u;  // 005F6B4F add esp, 0x08
    c.eax = c.esp + 0x10u;  // 005F6B52 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F6B56 push eax
    c.ecx = c.esp + 0x18u;  // 005F6B57 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F6B5B push ecx
    c.ecx = R32(0x921EBCu);  // 005F6B5C mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005F6B62 add ecx, 0x744
    W32(c.esp + 0x18u, 0x997D4288u);  // 005F6B68 mov dword ptr [esp+0x18], 0x997D4288
    W32(c.esp + 0x1Cu, c.ebp);  // 005F6B70 mov [esp+0x1C], ebp
    CallAt(c, 0x00464380, 0x005F6B79);  // 005F6B74 call 0x00464380
    c.ecx = c.eax;  // 005F6B79 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F6B80);  // 005F6B7B call 0x004612F0
    c.ebx = c.eax;  // 005F6B80 mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 005F6B82 mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 005F6B87 jnbe 0x005F6B94
        Push(c, 0x4u);  // 005F6B89 push 0x04
        Push(c, 0x1u);  // 005F6B8B push 0x01
        c.ecx = c.ebx;  // 005F6B8D mov ecx, ebx
        CallAt(c, 0x0045D480, 0x005F6B94);  // 005F6B8F call 0x0045D480
    }
    c.ebx = R32(c.ebx);  // 005F6B94 mov ebx, [ebx]
    c.ebx = R32(c.ebx);  // 005F6B96 mov ebx, [ebx]
    c.edx = c.esp + 0x84u;  // 005F6B98 lea edx, [esp+0x84]
    Push(c, c.esi);  // 005F6B9F push esi
    Push(c, c.edx);  // 005F6BA0 push edx
    CallAt(c, R32(0x922BA0u), 0x005F6BA7);  // 005F6BA1 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005F6BA7 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 005F6BA9 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F6BAD mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 005F6BB0 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 005F6BB4 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xA4u;  // 005F6BB7 lea ecx, [esp+0xA4]
    Push(c, c.esi);  // 005F6BBE push esi
    Push(c, c.ecx);  // 005F6BBF push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 005F6BC0 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x005F6BCA);  // 005F6BC4 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F6BCA mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 005F6BCC mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F6BD0 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 005F6BD3 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F6BD7 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 005F6BDA push ebx
    c.eax = c.esp + 0x38u;  // 005F6BDB lea eax, [esp+0x38]
    Push(c, c.eax);  // 005F6BDF push eax
    c.ecx = c.esp + 0x54u;  // 005F6BE0 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005F6BE4 push ecx
    Push(c, 0x54E3B2B6u);  // 005F6BE5 push 0x54E3B2B6
    Push(c, c.edi);  // 005F6BEA push edi
    W32(c.esp + 0x68u, c.edx);  // 005F6BEB mov [esp+0x68], edx
    CallAt(c, R32(0x9224C0u), 0x005F6BF5);  // 005F6BEF call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005F6BF5 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 005F6BF8 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F6BFD push eax
    Push(c, c.ecx);  // 005F6BFE push ecx
    c.eax = c.esp;  // 005F6BFF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F6C01 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005F6C05 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005F6C0C);  // 005F6C07 call 0x0011E570
    c.ecx = R32(0x921EBCu);  // 005F6C0C mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005F6C12 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 005F6C15 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005F6C19 push edx
    c.eax = c.esp + 0x18u;  // 005F6C1A lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F6C1E push eax
    c.ecx = c.ecx + 0x744u;  // 005F6C1F add ecx, 0x744
    W32(c.esp + 0x18u, 0xD0B88900u);  // 005F6C25 mov dword ptr [esp+0x18], 0xD0B88900
    W32(c.esp + 0x1Cu, c.ebp);  // 005F6C2D mov [esp+0x1C], ebp
    CallAt(c, 0x00464380, 0x005F6C36);  // 005F6C31 call 0x00464380
    c.ecx = c.eax;  // 005F6C36 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F6C3D);  // 005F6C38 call 0x004612F0
    c.ebx = c.eax;  // 005F6C3D mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 005F6C3F mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 005F6C44 jnbe 0x005F6C51
        Push(c, 0x4u);  // 005F6C46 push 0x04
        Push(c, 0x1u);  // 005F6C48 push 0x01
        c.ecx = c.ebx;  // 005F6C4A mov ecx, ebx
        CallAt(c, 0x0045D480, 0x005F6C51);  // 005F6C4C call 0x0045D480
    }
    c.ebx = R32(c.ebx);  // 005F6C51 mov ebx, [ebx]
    c.ebx = R32(c.ebx);  // 005F6C53 mov ebx, [ebx]
    c.ecx = c.esp + 0xB4u;  // 005F6C55 lea ecx, [esp+0xB4]
    Push(c, c.esi);  // 005F6C5C push esi
    Push(c, c.ecx);  // 005F6C5D push ecx
    CallAt(c, R32(0x922BA0u), 0x005F6C64);  // 005F6C5E call [0x00922BA0]
    c.edx = R32(c.eax);  // 005F6C64 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 005F6C66 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F6C6A mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 005F6C6D mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F6C71 mov edx, [eax+0x08]
    c.eax = c.esp + 0xD4u;  // 005F6C74 lea eax, [esp+0xD4]
    Push(c, c.esi);  // 005F6C7B push esi
    Push(c, c.eax);  // 005F6C7C push eax
    W32(c.esp + 0x30u, c.edx);  // 005F6C7D mov [esp+0x30], edx
    CallAt(c, R32(0x922B20u), 0x005F6C87);  // 005F6C81 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F6C87 mov ecx, [eax]
    W32(c.esp + 0x7Cu, c.ecx);  // 005F6C89 mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F6C8D mov edx, [eax+0x04]
    Push(c, c.ebx);  // 005F6C90 push ebx
    W32(c.esp + 0x84u, c.edx);  // 005F6C91 mov [esp+0x84], edx
    c.eax = R32(c.eax + 0x8u);  // 005F6C98 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 005F6C9B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F6C9F push ecx
    c.edx = c.esp + 0x84u;  // 005F6CA0 lea edx, [esp+0x84]
    W32(c.esp + 0x8Cu, c.eax);  // 005F6CA7 mov [esp+0x8C], eax
    Push(c, c.edx);  // 005F6CAE push edx
loc_005F6CAF:
    Push(c, 0x54E3B2B6u);  // 005F6CAF push 0x54E3B2B6
    Push(c, c.edi);  // 005F6CB4 push edi
    CallAt(c, R32(0x9224C0u), 0x005F6CBB);  // 005F6CB5 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005F6CBB add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 005F6CBE mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F6CC3 push eax
    Push(c, c.ecx);  // 005F6CC4 push ecx
    c.eax = c.esp;  // 005F6CC5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F6CC7 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005F6CCB mov [eax], edi
    CallAt(c, 0x0011E570, 0x005F6CD2);  // 005F6CCD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F6CD2 add esp, 0x08
    goto loc_005F69D0;  // 005F6CD5 jmp 0x005F69D0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005CC960) { decomp::BroLvl_gela_Event2LeftBunkerDrones(ctx); }
DECOMP_FUNC(005CF8E0) { decomp::BroLvl_gela_Event6SideGuys(ctx); }
DECOMP_FUNC(005D1490) { decomp::BroLvl_gela_Event8TunnelRunBy(ctx); }
DECOMP_FUNC(005D2020) { decomp::BroLvl_gela_RandomBoneHits(ctx); }
DECOMP_FUNC(005D72F0) { decomp::BroLvl_gela_GetEntArray_DynArray_Resize_ent_evnt01_mine_5D72F0(ctx); }
DECOMP_FUNC(005D7339) { decomp::BroLvl_gela_GetEntArray_DynArray_Resize_ent_evnt01_mine(ctx); }
DECOMP_FUNC(005DEAC0) { decomp::BroLvl_gela_Event2AssaultMgNest(ctx); }
DECOMP_FUNC(005DF190) { decomp::BroLvl_gela_Event2BunkerExit(ctx); }
DECOMP_FUNC(005DF6A0) { decomp::BroLvl_gela_IntroGunnerDie_2(ctx); }
DECOMP_FUNC(005E43C0) { decomp::BroLvl_gela_CheckpointCellarExit(ctx); }
DECOMP_FUNC(005E5760) { decomp::BroLvl_gela_Event8TankBlownFriend(ctx); }
DECOMP_FUNC(005E6DE0) { decomp::BroLvl_gela_Event11UseBomb(ctx); }
DECOMP_FUNC(005E9C80) { decomp::BroLvl_gela_Event0Cruisers_Event3MgHideTrigger_5C9AF0_event_2_mg_B_neutralized(ctx); }
DECOMP_FUNC(005EA000) { decomp::BroLvl_gela_Event2Start(ctx); }
DECOMP_FUNC(005EA390) { decomp::BroLvl_gela_Event3BunkerA(ctx); }
DECOMP_FUNC(005F22C0) { decomp::BroLvl_gela_DukwPropBoat(ctx); }
DECOMP_FUNC(005F2610) { decomp::BroLvl_gela_HigginsPropBoat(ctx); }
DECOMP_FUNC(005F5800) { decomp::BroLvl_gela_GetOrigin_Spawn_script_model(ctx); }
DECOMP_FUNC(005F6960) { decomp::BroLvl_gela_UseAnimTree_RandomInt_gela_drone(ctx); }
