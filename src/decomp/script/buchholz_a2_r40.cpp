// script / BUCHHOLZ mission section, agent 2 round 40: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_buchholz_EndOn_IsSentient_ground (00766FC0): calls the script interface's Scr_EndOn, the script interface's GScr_IsSentient, the script interface's GScr_IsAlive, BroLvl_buchholz_EntFlagC8CE86D6, ScrField_C8CE86D6_BUCHHOLZ (2 times), the script interface's Scr_RandomFloat, Scr_Wait, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("ground"), DynArray_ReserveString_PROLOGUE ("flesh small"), DynArray_ReserveString_PROLOGUE ("bullet_mega_flesh"), DynArray_ReserveString_PROLOGUE ("bip01 l thigh"), DynArray_ReserveString_PROLOGUE ("bip01 head"), DynArray_ReserveString_PROLOGUE ("bip01 l calf"), DynArray_ReserveString_PROLOGUE ("bip01 pelvis"), DynArray_ReserveString_PROLOGUE ("tag_breastpocket_right"), the script interface's ScrEnt_GetHealth ("bip01 l clavicle"), ScrCall_ScrEnt_GetOrigin, the script interface's GScr_DoDamage, ScrStringVector_Free_PROLOGUE (3 times); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_EndOn_IsSentient_ground(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00766FC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00766FC6 push 0xFFFFFFFF
    Push(c, 0x367F2Eu);  // 00766FC8 push 0x367F2E
    Push(c, c.eax);  // 00766FCD push eax
    W32(c.fs_base, c.esp);  // 00766FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00766FD5 sub esp, 0x38
    Push(c, c.ebx);  // 00766FD8 push ebx
    Push(c, c.esi);  // 00766FD9 push esi
    Push(c, c.edi);  // 00766FDA push edi
    c.edi = R32(c.esp + 0x54u);  // 00766FDB mov edi, [esp+0x54]
    Push(c, 0x6730AE8u);  // 00766FDF push 0x6730AE8
    Push(c, c.edi);  // 00766FE4 push edi
    CallAt(c, R32(0x922188u), 0x00766FEB);  // 00766FE5 call [0x00922188]
    Push(c, c.edi);  // 00766FEB push edi
    CallAt(c, R32(0x922220u), 0x00766FF2);  // 00766FEC call [0x00922220]
    c.esp = c.esp + 0xCu;  // 00766FF2 add esp, 0x0C
    if (c.eax == 0) goto loc_0076725A;  // 00766FF7 jz 0x0076725A
    Push(c, c.edi);  // 00766FFD push edi
    CallAt(c, R32(0x922210u), 0x00767004);  // 00766FFE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00767004 add esp, 0x04
    if (c.eax == 0) goto loc_0076725A;  // 00767009 jz 0x0076725A
    Push(c, c.ecx);  // 0076700F push ecx
    c.eax = c.esp;  // 00767010 mov eax, esp
    c.esi = c.esp + 0x13u;  // 00767012 lea esi, [esp+0x13]
    W32(c.esp + 0x14u, c.esp);  // 00767016 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0076701A mov [eax], edi
    CallAt(c, 0x007634D0, 0x00767021);  // 0076701C call 0x007634D0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00767021 mov al, byte ptr [eax]
    c.ebx = 0u;  // 00767023 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00767025 add esp, 0x04
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 0076702A jz 0x00767047
        Push(c, c.ecx);  // 0076702C push ecx
        c.eax = c.esp;  // 0076702D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0076702F mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 00767033 mov [eax], edi
        CallAt(c, 0x00763480, 0x0076703A);  // 00767035 call 0x00763480
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076703A mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0076703C add esp, 0x04
        if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0076725A;  // 00767041 jnz 0x0076725A
    }
    Push(c, c.ecx);  // 00767047 push ecx
    c.eax = c.esp;  // 00767048 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0076704A mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0076704E mov [eax], edi
    CallAt(c, 0x00763480, 0x00767055);  // 00767050 call 0x00763480
    c.ecx = R32(c.esp + 0x60u);  // 00767055 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x4u;  // 00767059 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 0076705C mov byte ptr [eax], 0x01
    W32(c.esp + 0x10u, c.ecx);  // 0076705F mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00767063 movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00767070 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00767074 jnp 0x00767088
        Push(c, c.ecx);  // 00767076 push ecx
        CallAt(c, R32(0x922230u), 0x0076707D);  // 00767077 call [0x00922230]
        FstpF(c, c.esp);  // 0076707D fstp [esp]
        CallAt(c, 0x0011E4F0, 0x00767085);  // 00767080 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00767085 add esp, 0x04
    }
    W32(c.esp + 0x20u, c.ebx);  // 00767088 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0076708C mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00767090 mov [esp+0x28], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 00767094 mov [esp+0x4C], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00767098 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0076709C mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 007670A0 mov [esp+0x1C], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 007670A4 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 007670A8 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 007670AC mov [esp+0x34], ebx
    Push(c, 0x4u);  // 007670B0 push 0x04
    Push(c, 0x1u);  // 007670B2 push 0x01
    c.ecx = c.esp + 0x28u;  // 007670B4 lea ecx, [esp+0x28]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 007670B8 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0045C2E0, 0x007670C2);  // 007670BD call 0x0045C2E0
    c.esi = R32(c.esp + 0x20u);  // 007670C2 mov esi, [esp+0x20]
    Push(c, 0x820878u);  // 007670C6 push 0x820878
    c.ecx = c.esi;  // 007670CB mov ecx, esi
    CallAt(c, 0x0011DD20, 0x007670D2);  // 007670CD call 0x0011DD20
    if (R32(c.esp + 0x28u) > 0x1u) {  // 007670D7 jbe 0x007670DE
        c.ecx = c.esi + 0x4u;  // 007670D9 lea ecx, [esi+0x04]
        goto loc_007670F2;  // 007670DC jmp 0x007670F2
    }
    Push(c, 0x5u);  // 007670DE push 0x05
    Push(c, 0x2u);  // 007670E0 push 0x02
    c.ecx = c.esp + 0x28u;  // 007670E2 lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x007670EB);  // 007670E6 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x20u);  // 007670EB mov ecx, [esp+0x20]
    c.ecx = c.ecx + 0x4u;  // 007670EF add ecx, 0x04
loc_007670F2:
    Push(c, 0x82086Cu);  // 007670F2 push 0x82086C
    CallAt(c, 0x0011DD20, 0x007670FC);  // 007670F7 call 0x0011DD20
    Push(c, 0x4u);  // 007670FC push 0x04
    Push(c, 0x1u);  // 007670FE push 0x01
    c.ecx = c.esp + 0x34u;  // 00767100 lea ecx, [esp+0x34]
    CallAt(c, 0x0045C2E0, 0x00767109);  // 00767104 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x2Cu);  // 00767109 mov ecx, [esp+0x2C]
    Push(c, 0x820858u);  // 0076710D push 0x820858
    CallAt(c, 0x0011DD20, 0x00767117);  // 00767112 call 0x0011DD20
    Push(c, 0x4u);  // 00767117 push 0x04
    Push(c, 0x1u);  // 00767119 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 0076711B lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C2E0, 0x00767124);  // 0076711F call 0x0045C2E0
    c.esi = R32(c.esp + 0x14u);  // 00767124 mov esi, [esp+0x14]
    Push(c, 0x820848u);  // 00767128 push 0x820848
    c.ecx = c.esi;  // 0076712D mov ecx, esi
    CallAt(c, 0x0011DD20, 0x00767134);  // 0076712F call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 00767139 jnbe 0x0076714C
        Push(c, 0x5u);  // 0076713B push 0x05
        Push(c, 0x2u);  // 0076713D push 0x02
        c.ecx = c.esp + 0x1Cu;  // 0076713F lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00767148);  // 00767143 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00767148 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x4u;  // 0076714C lea ecx, [esi+0x04]
    Push(c, 0x82083Cu);  // 0076714F push 0x82083C
    CallAt(c, 0x0011DD20, 0x00767159);  // 00767154 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 0076715E jnbe 0x00767171
        Push(c, 0x6u);  // 00767160 push 0x06
        Push(c, 0x3u);  // 00767162 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 00767164 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0076716D);  // 00767168 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0076716D mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x8u;  // 00767171 lea ecx, [esi+0x08]
    Push(c, 0x82082Cu);  // 00767174 push 0x82082C
    CallAt(c, 0x0011DD20, 0x0076717E);  // 00767179 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x3u) {  // 00767183 jnbe 0x00767196
        Push(c, 0x7u);  // 00767185 push 0x07
        Push(c, 0x4u);  // 00767187 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 00767189 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00767192);  // 0076718D call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00767192 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0xCu;  // 00767196 lea ecx, [esi+0x0C]
    Push(c, 0x82081Cu);  // 00767199 push 0x82081C
    CallAt(c, 0x0011DD20, 0x007671A3);  // 0076719E call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x4u) {  // 007671A8 jnbe 0x007671BB
        Push(c, 0x8u);  // 007671AA push 0x08
        Push(c, 0x5u);  // 007671AC push 0x05
        c.ecx = c.esp + 0x1Cu;  // 007671AE lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x007671B7);  // 007671B2 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 007671B7 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x10u;  // 007671BB lea ecx, [esi+0x10]
    Push(c, 0x820804u);  // 007671BE push 0x820804
    CallAt(c, 0x0011DD20, 0x007671C8);  // 007671C3 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) > 0x5u) {  // 007671CD jbe 0x007671D4
        c.ecx = c.esi + 0x14u;  // 007671CF lea ecx, [esi+0x14]
        goto loc_007671E8;  // 007671D2 jmp 0x007671E8
    }
    Push(c, 0x9u);  // 007671D4 push 0x09
    Push(c, 0x6u);  // 007671D6 push 0x06
    c.ecx = c.esp + 0x1Cu;  // 007671D8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C2E0, 0x007671E1);  // 007671DC call 0x0045C2E0
    c.ecx = R32(c.esp + 0x14u);  // 007671E1 mov ecx, [esp+0x14]
    c.ecx = c.ecx + 0x14u;  // 007671E5 add ecx, 0x14
loc_007671E8:
    Push(c, 0x8207F0u);  // 007671E8 push 0x8207F0
    CallAt(c, 0x0011DD20, 0x007671F2);  // 007671ED call 0x0011DD20
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x58u)));  // 007671F2 mov al, byte ptr [esp+0x58]
    if ((c.eax & 0xFF) != uint32_t(R8(0x922ED0u))) {  // 007671FC jz 0x0076722E
        Push(c, c.edi);  // 007671FE push edi
        CallAt(c, R32(0x922B90u), 0x00767205);  // 007671FF call [0x00922B90]
        c.esp = c.esp + 0x4u;  // 00767205 add esp, 0x04
        c.ecx = c.esp + 0x38u;  // 00767208 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0076720C push ecx
        c.ecx = c.esp + 0x58u;  // 0076720D lea ecx, [esp+0x58]
        c.esi = c.eax + 0x32u;  // 00767211 lea esi, [eax+0x32]
        CallAt(c, 0x00119DA0, 0x00767219);  // 00767214 call 0x00119DA0
        Push(c, c.eax);  // 00767219 push eax
        Push(c, c.ecx);  // 0076721A push ecx
        c.xmm[0].f[0] = float(int32_t(c.esi));  // 0076721B cvtsi2ss xmm0, esi
        W32(c.esp, c.xmm[0].u[0]);  // 0076721F movss [esp], xmm0
        Push(c, c.edi);  // 00767224 push edi
        CallAt(c, R32(0x922558u), 0x0076722B);  // 00767225 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0076722B add esp, 0x0C
    }
    c.ecx = c.esp + 0x2Cu;  // 0076722E lea ecx, [esp+0x2C]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00767232 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0045C9C0, 0x0076723C);  // 00767237 call 0x0045C9C0
    c.ecx = c.esp + 0x14u;  // 0076723C lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00767240 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0045C9C0, 0x00767249);  // 00767244 call 0x0045C9C0
    c.ecx = c.esp + 0x20u;  // 00767249 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0076724D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0045C9C0, 0x0076725A);  // 00767255 call 0x0045C9C0
loc_0076725A:
    c.ecx = R32(c.esp + 0x44u);  // 0076725A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0076725E pop edi
    c.esi = Pop(c);  // 0076725F pop esi
    W32(c.fs_base, c.ecx);  // 00767260 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00767267 pop ebx
    c.esp = c.esp + 0x44u;  // 00767268 add esp, 0x44
    return Ret(c);  // 0076726B ret
}

// BroLvl_buchholz_Ev3BarnExploder (00768E70): calls the script interface's Scr_QueueNotify (2 times), BroLvl_buchholz_GetEntArrayFirst ("ev3_barn_exploder"), the script interface's GScr_ConnectPaths, BroScr_Exploder, the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("BUC_E03L01_SMI_Incoming"), Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BUC_E03L02_SMI_GetOutOfTh"), Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_PlaySoundWithNotify ("BUC_E03L03_BLO_WeGottaFin"), Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BUC_E03L05_KEL_StopStopHo") (notify hashes 0xFFFFFFFF, 0xB1280D1F, 0x7CFBE451, 0xF7458E42, 0x40000000, 0xDAA5B575, 0x3F800000, 0x44FA0000, 0x43C00000); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev3BarnExploder(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00768E70 push 0xFFFFFFFF
    Push(c, 0x3680C8u);  // 00768E72 push 0x3680C8
    c.eax = R32(c.fs_base);  // 00768E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00768E7D push eax
    W32(c.fs_base, c.esp);  // 00768E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00768E85 sub esp, 0x20
    c.eax = R32(0x922078u);  // 00768E88 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x918u);  // 00768E8D mov eax, [eax+0x918]
    Push(c, c.esi);  // 00768E93 push esi
    Push(c, 0xB1280D1Fu);  // 00768E94 push 0xB1280D1F
    Push(c, c.eax);  // 00768E99 push eax
    CallAt(c, R32(0x9221A4u), 0x00768EA0);  // 00768E9A call [0x009221A4]
    c.ecx = R32(0x922078u);  // 00768EA0 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x878u);  // 00768EA6 mov eax, [ecx+0x878]
    Push(c, 0xB1280D1Fu);  // 00768EAC push 0xB1280D1F
    Push(c, c.eax);  // 00768EB1 push eax
    CallAt(c, R32(0x9221A4u), 0x00768EB8);  // 00768EB2 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 00768EB8 add esp, 0x0C
    c.ecx = c.esp;  // 00768EBB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00768EBD mov [esp+0x08], esp
    Push(c, 0x820AA8u);  // 00768EC1 push 0x820AA8
    CallAt(c, 0x0011EB50, 0x00768ECB);  // 00768EC6 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00768ECB lea edx, [esp+0x08]
    Push(c, c.edx);  // 00768ECF push edx
    CallAt(c, 0x00764E40, 0x00768ED5);  // 00768ED0 call 0x00764E40
    c.eax = R32(c.eax);  // 00768ED5 mov eax, [eax]
    Push(c, c.eax);  // 00768ED7 push eax
    CallAt(c, R32(0x922574u), 0x00768EDE);  // 00768ED8 call [0x00922574]
    c.eax = R32(0x922078u);  // 00768EDE mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 00768EE3 add esp, 0x0C
    if (c.eax != 0) {  // 00768EE8 jz 0x00768EEF
        c.ecx = c.eax + 0x4u;  // 00768EEA lea ecx, [eax+0x04]
        goto loc_00768EF1;  // 00768EED jmp 0x00768EF1
    }
    c.ecx = 0u;  // 00768EEF xor ecx, ecx
loc_00768EF1:
    Push(c, c.ecx);  // 00768EF1 push ecx
    c.eax = c.esp;  // 00768EF2 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00768EF4 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00768EF8 push ecx
    W32(c.eax, 0x3u);  // 00768EF9 mov dword ptr [eax], 0x03
    c.ecx = R32(c.ecx);  // 00768EFF mov ecx, [ecx]
    c.eax = c.esp;  // 00768F01 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00768F03 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00768F07 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x00768F0E);  // 00768F09 call 0x001A9BF0
    c.edx = R32(0x922078u);  // 00768F0E mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00768F14 mov eax, [edx+0x918]
    Push(c, 0x7CFBE451u);  // 00768F1A push 0x7CFBE451
    Push(c, c.eax);  // 00768F1F push eax
    CallAt(c, R32(0x9221A4u), 0x00768F26);  // 00768F20 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00768F26 add esp, 0x10
    Push(c, 0x820A90u);  // 00768F29 push 0x820A90
    c.ecx = c.esp + 0x8u;  // 00768F2E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00768F37);  // 00768F32 call 0x0011EB50
    c.eax = R32(0x922078u);  // 00768F37 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x8D0u);  // 00768F3C mov eax, [eax+0x8D0]
    Push(c, 0x0u);  // 00768F42 push 0x00
    Push(c, 0xF7458E42u);  // 00768F44 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 00768F49 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00768F4D push ecx
    Push(c, c.eax);  // 00768F4E push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 00768F4F mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x92220Cu), 0x00768F5D);  // 00768F57 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00768F5D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00768F60 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00768F63 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00768F67 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00768F70);  // 00768F6B call 0x0011D640
    c.edx = R32(0x922078u);  // 00768F70 mov edx, [0x00922078]
    c.eax = 0xF7458E42u;  // 00768F76 mov eax, 0xF7458E42
    Push(c, c.eax);  // 00768F7B push eax
    Push(c, c.ecx);  // 00768F7C push ecx
    c.ecx = R32(c.edx + 0x8D0u);  // 00768F7D mov ecx, [edx+0x8D0]
    c.eax = c.esp;  // 00768F83 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00768F85 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00768F89 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00768F90);  // 00768F8B call 0x0011E570
    Push(c, 0x40000000u);  // 00768F90 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00768F9A);  // 00768F95 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00768F9A add esp, 0x0C
    Push(c, 0x820A74u);  // 00768F9D push 0x820A74
    c.ecx = c.esp + 0x8u;  // 00768FA2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00768FAB);  // 00768FA6 call 0x0011EB50
    c.edx = R32(0x922078u);  // 00768FAB mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x8D0u);  // 00768FB1 mov eax, [edx+0x8D0]
    Push(c, 0x0u);  // 00768FB7 push 0x00
    Push(c, 0xF7458E42u);  // 00768FB9 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 00768FBE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00768FC2 push ecx
    Push(c, c.eax);  // 00768FC3 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 00768FC4 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x92220Cu), 0x00768FD2);  // 00768FCC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00768FD2 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00768FD5 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00768FD9 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00768FE2);  // 00768FDD call 0x0011D640
    c.edx = R32(0x922078u);  // 00768FE2 mov edx, [0x00922078]
    c.eax = 0xF7458E42u;  // 00768FE8 mov eax, 0xF7458E42
    Push(c, c.eax);  // 00768FED push eax
    Push(c, c.ecx);  // 00768FEE push ecx
    c.ecx = R32(c.edx + 0x8D0u);  // 00768FEF mov ecx, [edx+0x8D0]
    c.eax = c.esp;  // 00768FF5 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00768FF7 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00768FFB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00769002);  // 00768FFD call 0x0011E570
    c.eax = R32(0x922078u);  // 00769002 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00769007 add esp, 0x08
    if (c.eax != 0) {  // 0076900C jz 0x00769013
        c.eax = c.eax + 0x4u;  // 0076900E add eax, 0x04
        goto loc_00769015;  // 00769011 jmp 0x00769015
    }
    c.eax = 0u;  // 00769013 xor eax, eax
loc_00769015:
    c.eax = R32(c.eax);  // 00769015 mov eax, [eax]
    Push(c, 0xDAA5B575u);  // 00769017 push 0xDAA5B575
    Push(c, c.eax);  // 0076901C push eax
    CallAt(c, R32(0x9221A4u), 0x00769023);  // 0076901D call [0x009221A4]
    c.edx = R32(0x922078u);  // 00769023 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00769029 mov eax, [edx+0x918]
    Push(c, c.eax);  // 0076902F push eax
    c.ecx = c.esp + 0x24u;  // 00769030 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00769034 push ecx
    CallAt(c, R32(0x922B20u), 0x0076903B);  // 00769035 call [0x00922B20]
    c.edx = R32(c.eax);  // 0076903B mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0076903D mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00769041 mov ecx, [eax+0x04]
    Push(c, 0x3F800000u);  // 00769044 push 0x3F800000
    W32(c.esp + 0x24u, c.ecx);  // 00769049 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0076904D mov edx, [eax+0x08]
    Push(c, 0x44FA0000u);  // 00769050 push 0x44FA0000
    c.eax = c.esp + 0x24u;  // 00769055 lea eax, [esp+0x24]
    Push(c, 0x43C00000u);  // 00769059 push 0x43C00000
    Push(c, c.eax);  // 0076905E push eax
    W32(c.esp + 0x34u, c.edx);  // 0076905F mov [esp+0x34], edx
    CallAt(c, R32(0x922428u), 0x00769069);  // 00769063 call [0x00922428]
    c.esp = c.esp + 0x20u;  // 00769069 add esp, 0x20
    Push(c, 0x820A58u);  // 0076906C push 0x820A58
    c.ecx = c.esp + 0x8u;  // 00769071 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0076907A);  // 00769075 call 0x0011EB50
    c.ecx = R32(0x922078u);  // 0076907A mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x874u);  // 00769080 mov eax, [ecx+0x874]
    Push(c, 0x0u);  // 00769086 push 0x00
    Push(c, 0xF7458E42u);  // 00769088 push 0xF7458E42
    c.edx = c.esp + 0xCu;  // 0076908D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00769091 push edx
    Push(c, c.eax);  // 00769092 push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 00769093 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x92220Cu), 0x007690A1);  // 0076909B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 007690A1 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 007690A4 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 007690A8 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007690B1);  // 007690AC call 0x0011D640
    c.eax = 0xF7458E42u;  // 007690B1 mov eax, 0xF7458E42
    Push(c, c.eax);  // 007690B6 push eax
    Push(c, c.ecx);  // 007690B7 push ecx
    c.ecx = R32(0x922078u);  // 007690B8 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x874u);  // 007690BE mov edx, [ecx+0x874]
    c.eax = c.esp;  // 007690C4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007690C6 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007690CA mov [eax], edx
    CallAt(c, 0x0011E570, 0x007690D1);  // 007690CC call 0x0011E570
    Push(c, 0x3F800000u);  // 007690D1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007690DB);  // 007690D6 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 007690DB add esp, 0x0C
    Push(c, 0x820A3Cu);  // 007690DE push 0x820A3C
    c.ecx = c.esp + 0xCu;  // 007690E3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007690EC);  // 007690E7 call 0x0011EB50
    c.eax = R32(0x922078u);  // 007690EC mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x868u);  // 007690F1 mov eax, [eax+0x868]
    Push(c, 0x0u);  // 007690F7 push 0x00
    Push(c, 0xF7458E42u);  // 007690F9 push 0xF7458E42
    c.ecx = c.esp + 0x10u;  // 007690FE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00769102 push ecx
    Push(c, c.eax);  // 00769103 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 00769104 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x92220Cu), 0x00769112);  // 0076910C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00769112 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00769115 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.esi);  // 00769119 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00769122);  // 0076911D call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00769122 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 00769126 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076912D pop esi
    c.esp = c.esp + 0x2Cu;  // 0076912E add esp, 0x2C
    return Ret(c);  // 00769131 ret
}

// BroLvl_buchholz_EndOn_TriggerOnLoop_ev3_cover1_damage (00773360): calls the script interface's Scr_EndOn, BroLvl_buchholz_TriggerOnLoop ("ev3_cover1_damage"), BroLvl_buchholz_TriggerOnLoop ("ev3_cover2_damage"), BroLvl_buchholz_GetEntArrayFirst ("ev3_org_cover1"), BroLvl_buchholz_GetEntArrayFirst ("ev3_org_cover2"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, BroLvl_buchholz_TriggerOnLoop ("ev3_cover1_damage"), Scr_Wait, BroLvl_buchholz_TriggerOnLoop ("ev3_cover1_damage"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, BroLvl_buchholz_TriggerOnLoop ("ev3_cover2_damage"), Scr_Wait, BroLvl_buchholz_TriggerOnLoop ("ev3_cover2_damage"), Scr_Wait; sets to 1 the byte +0x10 of an object it holds (the level object for a notify)
void BroLvl_buchholz_EndOn_TriggerOnLoop_ev3_cover1_damage(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(0x922078u);  // 00773360 mov eax, [0x00922078]
    c.esp = c.esp - 0x6Cu;  // 00773365 sub esp, 0x6C
    ua = c.eax;
    Push(c, c.ebx);  // 0077336A push ebx
    Push(c, c.esi);  // 0077336B push esi
    Push(c, c.edi);  // 0077336C push edi
    if (ua != 0) {  // 0077336D jz 0x00773374
        c.eax = c.eax + 0x4u;  // 0077336F add eax, 0x04
        goto loc_00773376;  // 00773372 jmp 0x00773376
    }
    c.eax = 0u;  // 00773374 xor eax, eax
loc_00773376:
    c.eax = R32(c.eax);  // 00773376 mov eax, [eax]
    Push(c, 0xCE651527u);  // 00773378 push 0xCE651527
    Push(c, c.eax);  // 0077337D push eax
    CallAt(c, R32(0x922188u), 0x00773384);  // 0077337E call [0x00922188]
    c.esp = c.esp + 0x4u;  // 00773384 add esp, 0x04
    W32(c.esp + 0x18u, c.esp);  // 00773387 mov [esp+0x18], esp
    c.eax = c.esp;  // 0077338B mov eax, esp
    Push(c, c.ecx);  // 0077338D push ecx
    c.ecx = c.esp;  // 0077338E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00773390 mov [esp+0x1C], esp
    Push(c, 0x820F40u);  // 00773394 push 0x820F40
    W8(c.eax, uint8_t(0x0u));  // 00773399 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x007733A1);  // 0077339C call 0x0011EB50
    CallAt(c, 0x00771610, 0x007733A6);  // 007733A1 call 0x00771610
    c.esp = c.esp + 0x4u;  // 007733A6 add esp, 0x04
    W32(c.esp + 0x18u, c.esp);  // 007733A9 mov [esp+0x18], esp
    c.eax = c.esp;  // 007733AD mov eax, esp
    Push(c, c.ecx);  // 007733AF push ecx
    c.ecx = c.esp;  // 007733B0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007733B2 mov [esp+0x1C], esp
    Push(c, 0x820F2Cu);  // 007733B6 push 0x820F2C
    W8(c.eax, uint8_t(0x0u));  // 007733BB mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x007733C3);  // 007733BE call 0x0011EB50
    CallAt(c, 0x00771610, 0x007733C8);  // 007733C3 call 0x00771610
    c.esp = c.esp + 0x4u;  // 007733C8 add esp, 0x04
    c.ecx = c.esp;  // 007733CB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007733CD mov [esp+0x18], esp
    Push(c, 0x820F1Cu);  // 007733D1 push 0x820F1C
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 007733D6 mov byte ptr [esp+0x14], 0x00
    SetLow8(c.ebx, 0u);  // 007733DB xor bl, bl
    CallAt(c, 0x0011EB50, 0x007733E2);  // 007733DD call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 007733E2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007733E6 push eax
    CallAt(c, 0x00764E40, 0x007733EC);  // 007733E7 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 007733EC add esp, 0x04
    c.ecx = c.esp;  // 007733EF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007733F1 mov [esp+0x18], esp
    Push(c, 0x820F0Cu);  // 007733F5 push 0x820F0C
    CallAt(c, 0x0011EB50, 0x007733FF);  // 007733FA call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 007733FF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00773403 push ecx
    CallAt(c, 0x00764E40, 0x00773409);  // 00773404 call 0x00764E40
    c.esi = R32(c.esp + 0x18u);  // 00773409 mov esi, [esp+0x18]
    c.edi = R32(c.esp + 0x1Cu);  // 0077340D mov edi, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 00773411 add esp, 0x08
loc_00773414:
    c.edx = c.esp + 0x48u;  // 00773414 lea edx, [esp+0x48]
    Push(c, c.esi);  // 00773418 push esi
    Push(c, c.edx);  // 00773419 push edx
    CallAt(c, R32(0x922B20u), 0x00773420);  // 0077341A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00773420 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00773422 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00773426 mov edx, [eax+0x04]
    c.ecx = R32(0x92208Cu);  // 00773429 mov ecx, [0x0092208C]
    W32(c.esp + 0x24u, c.edx);  // 0077342F mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00773433 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00773436 push ecx
    c.edx = c.esp + 0x60u;  // 00773437 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0077343B push edx
    W32(c.esp + 0x30u, c.eax);  // 0077343C mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x00773446);  // 00773440 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00773446 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00773448 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077344C mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0077344F mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00773453 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 00773456 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0077345A push ecx
    c.edx = c.esp + 0x38u;  // 0077345B lea edx, [esp+0x38]
    Push(c, c.edx);  // 0077345F push edx
    W32(c.esp + 0x44u, c.eax);  // 00773460 mov [esp+0x44], eax
    CallAt(c, R32(0x922268u), 0x0077346A);  // 00773464 call [0x00922268]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 0077346A mov al, byte ptr [esp+0x24]
    x87_push(c, double(F(0x83EB90u)));  // 0077346E fld [0x0083EB90]
    c.esp = c.esp + 0x18u;  // 00773474 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00773477 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00773479 fstp st0
    if (da > db) {  // 0077347B jbe 0x007734BB
        if ((c.eax & 0xFF) != 0) goto loc_007734BF;  // 0077347F jnz 0x007734BF
        Push(c, c.ecx);  // 00773481 push ecx
        W32(c.esp + 0x18u, c.esp);  // 00773482 mov [esp+0x18], esp
        c.eax = c.esp;  // 00773486 mov eax, esp
        Push(c, c.ecx);  // 00773488 push ecx
        c.ecx = c.esp;  // 00773489 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0077348B mov [esp+0x1C], esp
        Push(c, 0x820F40u);  // 0077348F push 0x820F40
        W8(c.eax, uint8_t(0x1u));  // 00773494 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0077349C);  // 00773497 call 0x0011EB50
        CallAt(c, 0x00771610, 0x007734A1);  // 0077349C call 0x00771610
        c.esp = c.esp + 0x8u;  // 007734A1 add esp, 0x08
        Push(c, 0x3E800000u);  // 007734A4 push 0x3E800000
        W8(c.esp + 0x10u, uint8_t(0x1u));  // 007734A9 mov byte ptr [esp+0x10], 0x01
        CallAt(c, 0x0011E4F0, 0x007734B3);  // 007734AE call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 007734B3 add esp, 0x04
        goto loc_00773414;  // 007734B6 jmp 0x00773414
    }
    if ((c.eax & 0xFF) == 0) goto loc_007734E7;  // 007734BD jz 0x007734E7
loc_007734BF:
    Push(c, c.ecx);  // 007734BF push ecx
    W32(c.esp + 0x18u, c.esp);  // 007734C0 mov [esp+0x18], esp
    c.eax = c.esp;  // 007734C4 mov eax, esp
    Push(c, c.ecx);  // 007734C6 push ecx
    c.ecx = c.esp;  // 007734C7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007734C9 mov [esp+0x1C], esp
    Push(c, 0x820F40u);  // 007734CD push 0x820F40
    W8(c.eax, uint8_t(0x0u));  // 007734D2 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x007734DA);  // 007734D5 call 0x0011EB50
    CallAt(c, 0x00771610, 0x007734DF);  // 007734DA call 0x00771610
    c.esp = c.esp + 0x8u;  // 007734DF add esp, 0x08
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 007734E2 mov byte ptr [esp+0x0C], 0x00
loc_007734E7:
    c.eax = c.esp + 0x60u;  // 007734E7 lea eax, [esp+0x60]
    Push(c, c.edi);  // 007734EB push edi
    Push(c, c.eax);  // 007734EC push eax
    CallAt(c, R32(0x922B20u), 0x007734F3);  // 007734ED call [0x00922B20]
    c.ecx = R32(c.eax);  // 007734F3 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 007734F5 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 007734F9 mov edx, [eax+0x04]
    c.ecx = R32(0x92208Cu);  // 007734FC mov ecx, [0x0092208C]
    W32(c.esp + 0x3Cu, c.edx);  // 00773502 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00773506 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00773509 push ecx
    c.edx = c.esp + 0x78u;  // 0077350A lea edx, [esp+0x78]
    Push(c, c.edx);  // 0077350E push edx
    W32(c.esp + 0x48u, c.eax);  // 0077350F mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x00773519);  // 00773513 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00773519 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0077351B mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077351F mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00773522 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00773526 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00773529 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0077352D push ecx
    c.edx = c.esp + 0x50u;  // 0077352E lea edx, [esp+0x50]
    Push(c, c.edx);  // 00773532 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 00773533 mov [esp+0x5C], eax
    CallAt(c, R32(0x922268u), 0x0077353D);  // 00773537 call [0x00922268]
    x87_push(c, double(F(0x83EB90u)));  // 0077353D fld [0x0083EB90]
    c.esp = c.esp + 0x18u;  // 00773543 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00773546 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00773548 fstp st0
    if (da > db) {  // 0077354A jbe 0x00773587
        if ((c.ebx & 0xFF) != 0) goto loc_0077358B;  // 0077354E jnz 0x0077358B
        Push(c, c.ecx);  // 00773550 push ecx
        W32(c.esp + 0x18u, c.esp);  // 00773551 mov [esp+0x18], esp
        c.eax = c.esp;  // 00773555 mov eax, esp
        Push(c, c.ecx);  // 00773557 push ecx
        c.ecx = c.esp;  // 00773558 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0077355A mov [esp+0x1C], esp
        Push(c, 0x820F2Cu);  // 0077355E push 0x820F2C
        W8(c.eax, uint8_t(0x1u));  // 00773563 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0077356B);  // 00773566 call 0x0011EB50
        CallAt(c, 0x00771610, 0x00773570);  // 0077356B call 0x00771610
        c.esp = c.esp + 0x8u;  // 00773570 add esp, 0x08
        Push(c, 0x3E800000u);  // 00773573 push 0x3E800000
        SetLow8(c.ebx, 0x1u);  // 00773578 mov bl, 0x01
        CallAt(c, 0x0011E4F0, 0x0077357F);  // 0077357A call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0077357F add esp, 0x04
        goto loc_00773414;  // 00773582 jmp 0x00773414
    }
    if ((c.ebx & 0xFF) == 0) goto loc_007735B0;  // 00773589 jz 0x007735B0
loc_0077358B:
    Push(c, c.ecx);  // 0077358B push ecx
    W32(c.esp + 0x18u, c.esp);  // 0077358C mov [esp+0x18], esp
    c.eax = c.esp;  // 00773590 mov eax, esp
    Push(c, c.ecx);  // 00773592 push ecx
    c.ecx = c.esp;  // 00773593 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00773595 mov [esp+0x1C], esp
    Push(c, 0x820F2Cu);  // 00773599 push 0x820F2C
    W8(c.eax, uint8_t(0x0u));  // 0077359E mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x007735A6);  // 007735A1 call 0x0011EB50
    CallAt(c, 0x00771610, 0x007735AB);  // 007735A6 call 0x00771610
    c.esp = c.esp + 0x8u;  // 007735AB add esp, 0x08
    SetLow8(c.ebx, 0u);  // 007735AE xor bl, bl
loc_007735B0:
    Push(c, 0x3E800000u);  // 007735B0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007735BA);  // 007735B5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007735BA add esp, 0x04
    goto loc_00773414;  // 007735BD jmp 0x00773414
}

// BroLvl_buchholz_WaitTill_StartThread_ent_str_f_PROLOGUE_ev3_mg42_defenders (0077E3D0): calls Scr_WaitTill (2 times), Scr_StartThread_ent_str_f_PROLOGUE ("ev3_mg42_defenders"), BroLvl_buchholz_SpawnedEntsLoop ("ev3_mg42_guy"), Scr_StartThread_ent_str_f_PROLOGUE ("ev3_mg42_guy"), Scr_Wait, the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_buchholz_GetEntArrayFirst ("sherman2b"), the script interface's Ent_SwapModels, BroLvl_buchholz_GetEntArrayFirst ("ev3_tank_nopass"), the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_AddObjective, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("BUC_E04L01_KEL_AllClearMo") (notify hashes 0xFFFFFFFF, 0x40400000, 0x49070191, 0xAA24D8BA, 0xF7458E42); threads of BroLvl_buchholz_Ev3FollowTank; in an SEH frame, its script strings released
void BroLvl_buchholz_WaitTill_StartThread_ent_str_f_PROLOGUE_ev3_mg42_defenders(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0077E3D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077E3D6 push 0xFFFFFFFF
    Push(c, 0x368E94u);  // 0077E3D8 push 0x368E94
    Push(c, c.eax);  // 0077E3DD push eax
    c.eax = R32(0x922078u);  // 0077E3DE mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 0077E3E3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x990u)));  // 0077E3EA mov cl, byte ptr [eax+0x990]
    c.esp = c.esp - 0x10u;  // 0077E3F0 sub esp, 0x10
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 0077E3F5 push esi
    if (ua != 0) goto loc_0077E440;  // 0077E3F6 jnz 0x0077E440
    c.eax = R32(c.eax + 0x4u);  // 0077E3F8 mov eax, [eax+0x04]
    c.ecx = 0xEF373E06u;  // 0077E3FB mov ecx, 0xEF373E06
    Push(c, c.ecx);  // 0077E400 push ecx
    Push(c, c.ecx);  // 0077E401 push ecx
    c.ecx = c.esp;  // 0077E402 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077E404 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0077E408 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0077E40F);  // 0077E40A call 0x0011E570
    c.eax = R32(0x922078u);  // 0077E40F mov eax, [0x00922078]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x991u)));  // 0077E414 mov cl, byte ptr [eax+0x991]
    c.esp = c.esp + 0x8u;  // 0077E41A add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0077E440;  // 0077E41F jnz 0x0077E440
    c.edx = R32(c.eax + 0x4u);  // 0077E421 mov edx, [eax+0x04]
    c.ecx = 0xDDC1C407u;  // 0077E424 mov ecx, 0xDDC1C407
    Push(c, c.ecx);  // 0077E429 push ecx
    Push(c, c.ecx);  // 0077E42A push ecx
    c.ecx = c.esp;  // 0077E42B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077E42D mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 0077E431 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x0077E438);  // 0077E433 call 0x0011E570
    c.eax = R32(0x922078u);  // 0077E438 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0077E43D add esp, 0x08
loc_0077E440:
    if (c.eax != 0) {  // 0077E442 jz 0x0077E449
        c.esi = c.eax + 0x4u;  // 0077E444 lea esi, [eax+0x04]
        goto loc_0077E44B;  // 0077E447 jmp 0x0077E44B
    }
    c.esi = 0u;  // 0077E449 xor esi, esi
loc_0077E44B:
    Push(c, 0x8216C8u);  // 0077E44B push 0x8216C8
    c.ecx = c.esp + 0x10u;  // 0077E450 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0077E459);  // 0077E454 call 0x0011EB50
    c.edx = R32(c.esi);  // 0077E459 mov edx, [esi]
    c.xmm[0] = X86Xmm{};  // 0077E45B xorps xmm0, xmm0
    c.ecx = c.esp + 0x8u;  // 0077E45E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077E462 push ecx
    Push(c, c.eax);  // 0077E463 push eax
    Push(c, c.ecx);  // 0077E464 push ecx
    c.eax = c.esp;  // 0077E465 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077E467 mov [esp+0x1C], esp
    Push(c, 0x77DE70u);  // 0077E46B push 0x77DE70
    Push(c, 0x0u);  // 0077E470 push 0x00
    Push(c, 0x0u);  // 0077E472 push 0x00
    Push(c, 0x0u);  // 0077E474 push 0x00
    Push(c, 0x0u);  // 0077E476 push 0x00
    W32(c.esp + 0x3Cu, 0x0u);  // 0077E478 mov dword ptr [esp+0x3C], 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0077E480 movss [esp+0x28], xmm0
    W32(c.eax, c.edx);  // 0077E486 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x0077E48D);  // 0077E488 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0077E48D add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 0077E490 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0077E494 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077E4A1);  // 0077E49C call 0x0011D640
    Push(c, c.ecx);  // 0077E4A1 push ecx
    c.ecx = c.esp;  // 0077E4A2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077E4A4 mov [esp+0x14], esp
    Push(c, 0x8216B8u);  // 0077E4A8 push 0x8216B8
    CallAt(c, 0x0011EB50, 0x0077E4B2);  // 0077E4AD call 0x0011EB50
    CallAt(c, 0x0076DCC0, 0x0077E4B7);  // 0077E4B2 call 0x0076DCC0
    c.eax = R32(0x922078u);  // 0077E4B7 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 0077E4BC add esp, 0x04
    if (c.eax != 0) {  // 0077E4C1 jz 0x0077E4C8
        c.esi = c.eax + 0x4u;  // 0077E4C3 lea esi, [eax+0x04]
        goto loc_0077E4CA;  // 0077E4C6 jmp 0x0077E4CA
    }
    c.esi = 0u;  // 0077E4C8 xor esi, esi
loc_0077E4CA:
    Push(c, 0x8216B8u);  // 0077E4CA push 0x8216B8
    c.ecx = c.esp + 0xCu;  // 0077E4CF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0077E4D8);  // 0077E4D3 call 0x0011EB50
    c.edx = R32(c.esi);  // 0077E4D8 mov edx, [esi]
    c.xmm[0] = X86Xmm{};  // 0077E4DA xorps xmm0, xmm0
    c.ecx = c.esp + 0xCu;  // 0077E4DD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0077E4E1 push ecx
    Push(c, c.eax);  // 0077E4E2 push eax
    Push(c, c.ecx);  // 0077E4E3 push ecx
    c.eax = c.esp;  // 0077E4E4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077E4E6 mov [esp+0x1C], esp
    Push(c, 0x77DE70u);  // 0077E4EA push 0x77DE70
    Push(c, 0x0u);  // 0077E4EF push 0x00
    Push(c, 0x0u);  // 0077E4F1 push 0x00
    Push(c, 0x0u);  // 0077E4F3 push 0x00
    Push(c, 0x0u);  // 0077E4F5 push 0x00
    W32(c.esp + 0x3Cu, 0x1u);  // 0077E4F7 mov dword ptr [esp+0x3C], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0077E4FF movss [esp+0x2C], xmm0
    W32(c.eax, c.edx);  // 0077E505 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x0077E50C);  // 0077E507 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0077E50C add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 0077E50F lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0077E513 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077E520);  // 0077E51B call 0x0011D640
    Push(c, 0x40400000u);  // 0077E520 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0077E52A);  // 0077E525 call 0x0011E4F0
    c.eax = R32(0x922078u);  // 0077E52A mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 0077E52F mov eax, [eax+0x878]
    Push(c, 0x49070191u);  // 0077E535 push 0x49070191
    Push(c, c.eax);  // 0077E53A push eax
    CallAt(c, R32(0x9221A4u), 0x0077E541);  // 0077E53B call [0x009221A4]
    c.ecx = R32(0x922078u);  // 0077E541 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x878u);  // 0077E547 mov eax, [ecx+0x878]
    Push(c, c.eax);  // 0077E54D push eax
    CallAt(c, 0x0011DB20, 0x0077E553);  // 0077E54E call 0x0011DB20
    c.esi = c.eax;  // 0077E553 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0077E555 add esp, 0x10
    if (c.esi == 0) {  // 0077E55A jnz 0x0077E561
        c.esi = 0x922E94u;  // 0077E55C mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 0077E561 push 0xAA24D8BA
    c.ecx = c.esi;  // 0077E566 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0077E56D);  // 0077E568 call 0x0011DB70
    if (c.eax == 0) {  // 0077E56F jnz 0x0077E583
        c.eax = R32(0x922EC0u);  // 0077E571 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0077E576 push eax
        Push(c, 0xAA24D8BAu);  // 0077E577 push 0xAA24D8BA
        c.ecx = c.esi;  // 0077E57C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0077E583);  // 0077E57E call 0x0011EA10
    }
    Push(c, c.ecx);  // 0077E583 push ecx
    c.ecx = c.esp;  // 0077E584 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077E586 mov [esp+0x14], esp
    Push(c, 0x820A10u);  // 0077E58A push 0x820A10
    W32(c.eax, 0x3u);  // 0077E58F mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0077E59A);  // 0077E595 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0077E59A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077E59E push edx
    CallAt(c, 0x00764E40, 0x0077E5A4);  // 0077E59F call 0x00764E40
    c.eax = R32(c.eax);  // 0077E5A4 mov eax, [eax]
    c.ecx = R32(0x922078u);  // 0077E5A6 mov ecx, [0x00922078]
    c.ecx = R32(c.ecx + 0x878u);  // 0077E5AC mov ecx, [ecx+0x878]
    Push(c, c.eax);  // 0077E5B2 push eax
    Push(c, c.ecx);  // 0077E5B3 push ecx
    CallAt(c, R32(0x9223B0u), 0x0077E5BA);  // 0077E5B4 call [0x009223B0]
    c.esp = c.esp + 0xCu;  // 0077E5BA add esp, 0x0C
    c.ecx = c.esp;  // 0077E5BD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077E5BF mov [esp+0x14], esp
    Push(c, 0x8216A8u);  // 0077E5C3 push 0x8216A8
    CallAt(c, 0x0011EB50, 0x0077E5CD);  // 0077E5C8 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0077E5CD lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077E5D1 push edx
    CallAt(c, 0x00764E40, 0x0077E5D7);  // 0077E5D2 call 0x00764E40
    c.eax = R32(c.eax);  // 0077E5D7 mov eax, [eax]
    Push(c, c.eax);  // 0077E5D9 push eax
    CallAt(c, R32(0x922540u), 0x0077E5E0);  // 0077E5DA call [0x00922540]
    c.eax = R32(0x922078u);  // 0077E5E0 mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0077E5E5 add esp, 0x0C
    if (c.eax != 0) {  // 0077E5EA jz 0x0077E5F1
        c.eax = c.eax + 0x4u;  // 0077E5EC add eax, 0x04
        goto loc_0077E5F3;  // 0077E5EF jmp 0x0077E5F3
    }
    c.eax = 0u;  // 0077E5F1 xor eax, eax
loc_0077E5F3:
    c.esi = R32(c.eax);  // 0077E5F3 mov esi, [eax]
    Push(c, 0xCu);  // 0077E5F5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077E5FD);  // 0077E5F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077E5FD add esp, 0x04
    if (c.eax != 0) {  // 0077E602 jz 0x0077E616
        W32(c.eax, 0x7F5BA0u);  // 0077E604 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76C1B0u);  // 0077E60A mov dword ptr [eax+0x04], 0x76C1B0
        W32(c.eax + 0x8u, c.esi);  // 0077E611 mov [eax+0x08], esi
        goto loc_0077E618;  // 0077E614 jmp 0x0077E618
    }
    c.eax = 0u;  // 0077E616 xor eax, eax
loc_0077E618:
    Push(c, 0x0u);  // 0077E618 push 0x00
    Push(c, c.eax);  // 0077E61A push eax
    Push(c, c.esi);  // 0077E61B push esi
    Push(c, 0x0u);  // 0077E61C push 0x00
    Push(c, 0x0u);  // 0077E61E push 0x00
    Push(c, 0x0u);  // 0077E620 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077E628);  // 0077E622 call [0x0092216C]
    c.edx = R32(0x922EC4u);  // 0077E628 mov edx, [0x00922EC4]
    c.esp = c.esp + 0xCu;  // 0077E62E add esp, 0x0C
    c.ecx = c.esp;  // 0077E631 mov ecx, esp
    W32(c.ecx, c.edx);  // 0077E633 mov [ecx], edx
    c.edx = R32(0x922EC8u);  // 0077E635 mov edx, [0x00922EC8]
    W32(c.ecx + 0x4u, c.edx);  // 0077E63B mov [ecx+0x04], edx
    c.edx = R32(0x922ECCu);  // 0077E63E mov edx, [0x00922ECC]
    c.eax = 0x4u;  // 0077E644 mov eax, 0x04
    Push(c, c.eax);  // 0077E649 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0077E64A mov [ecx+0x08], edx
    CallAt(c, 0x007748B0, 0x0077E652);  // 0077E64D call 0x007748B0
    c.eax = R32(0x922078u);  // 0077E652 mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 0077E657 add esp, 0x10
    if (c.eax != 0) {  // 0077E65C jz 0x0077E663
        c.eax = c.eax + 0x4u;  // 0077E65E add eax, 0x04
        goto loc_0077E665;  // 0077E661 jmp 0x0077E665
    }
    c.eax = 0u;  // 0077E663 xor eax, eax
loc_0077E665:
    c.esi = R32(c.eax);  // 0077E665 mov esi, [eax]
    Push(c, 0xCu);  // 0077E667 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077E66F);  // 0077E669 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077E66F add esp, 0x04
    if (c.eax != 0) {  // 0077E674 jz 0x0077E688
        W32(c.eax, 0x7F5BA0u);  // 0077E676 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x760FB0u);  // 0077E67C mov dword ptr [eax+0x04], 0x760FB0
        W32(c.eax + 0x8u, c.esi);  // 0077E683 mov [eax+0x08], esi
        goto loc_0077E68A;  // 0077E686 jmp 0x0077E68A
    }
    c.eax = 0u;  // 0077E688 xor eax, eax
loc_0077E68A:
    Push(c, 0x0u);  // 0077E68A push 0x00
    Push(c, c.eax);  // 0077E68C push eax
    Push(c, c.esi);  // 0077E68D push esi
    Push(c, 0x0u);  // 0077E68E push 0x00
    Push(c, 0x0u);  // 0077E690 push 0x00
    Push(c, 0x0u);  // 0077E692 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077E69A);  // 0077E694 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077E69A add esp, 0x18
    Push(c, 0x82168Cu);  // 0077E69D push 0x82168C
    c.ecx = c.esp + 0x8u;  // 0077E6A2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0077E6AB);  // 0077E6A6 call 0x0011EB50
    c.ecx = R32(0x92208Cu);  // 0077E6AB mov ecx, [0x0092208C]
    Push(c, 0x0u);  // 0077E6B1 push 0x00
    Push(c, 0xF7458E42u);  // 0077E6B3 push 0xF7458E42
    c.eax = c.esp + 0xCu;  // 0077E6B8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0077E6BC push eax
    Push(c, c.ecx);  // 0077E6BD push ecx
    W32(c.esp + 0x2Cu, 0x2u);  // 0077E6BE mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x92220Cu), 0x0077E6CC);  // 0077E6C6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0077E6CC add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0077E6CF lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0077E6D3 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077E6E0);  // 0077E6DB call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0077E6E0 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0077E6E4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077E6EB pop esi
    c.esp = c.esp + 0x1Cu;  // 0077E6EC add esp, 0x1C
    return Ret(c);  // 0077E6EF ret
}

// BroLvl_buchholz_Event1Mg42Guy (0077F780): calls BroLvl_buchholz_HashMapFindOrInsertC, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_SetSightFlags (5 times), ScrField_Default_2F68C7A5, the script interface's ScrSentient_SetInt_30, BroLvl_buchholz_HashString ("ev1_mg42_guy"), BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev1_mg42_guy"), Scr_Free, BroLvl_buchholz_SpawnScriptOrigin, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, BroLvl_buchholz_Ev1IgcSound_WaitTill_7681A0, the script interface's G_CreateCodNote ("event1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_KellyToIgcNode; threads of BroLvl_buchholz_SetCutsceneModels; in an SEH frame, its script strings released
void BroLvl_buchholz_Event1Mg42Guy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0077F780 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077F786 push 0xFFFFFFFF
    Push(c, 0x368F83u);  // 0077F788 push 0x368F83
    Push(c, c.eax);  // 0077F78D push eax
    W32(c.fs_base, c.esp);  // 0077F78E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0077F795 sub esp, 0x18
    Push(c, c.esi);  // 0077F798 push esi
    Push(c, c.edi);  // 0077F799 push edi
    c.eax = 0xAB284542u;  // 0077F79A mov eax, 0xAB284542
    Push(c, 0x76BB40u);  // 0077F79F push 0x76BB40
    c.ecx = 0xCD170A73u;  // 0077F7A4 mov ecx, 0xCD170A73
    Push(c, c.eax);  // 0077F7A9 push eax
    Push(c, c.ecx);  // 0077F7AA push ecx
    CallAt(c, 0x0077CCD0, 0x0077F7B0);  // 0077F7AB call 0x0077CCD0
    c.eax = R32(0x922078u);  // 0077F7B0 mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0077F7B5 add esp, 0x0C
    if (c.eax != 0) {  // 0077F7BA jz 0x0077F7C1
        c.eax = c.eax + 0x4u;  // 0077F7BC add eax, 0x04
        goto loc_0077F7C3;  // 0077F7BF jmp 0x0077F7C3
    }
    c.eax = 0u;  // 0077F7C1 xor eax, eax
loc_0077F7C3:
    c.esi = R32(c.eax);  // 0077F7C3 mov esi, [eax]
    Push(c, 0xCu);  // 0077F7C5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077F7CD);  // 0077F7C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077F7CD add esp, 0x04
    if (c.eax != 0) {  // 0077F7D2 jz 0x0077F7E6
        W32(c.eax, 0x7F5BA0u);  // 0077F7D4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7603C0u);  // 0077F7DA mov dword ptr [eax+0x04], 0x7603C0
        W32(c.eax + 0x8u, c.esi);  // 0077F7E1 mov [eax+0x08], esi
        goto loc_0077F7E8;  // 0077F7E4 jmp 0x0077F7E8
    }
    c.eax = 0u;  // 0077F7E6 xor eax, eax
loc_0077F7E8:
    Push(c, 0x0u);  // 0077F7E8 push 0x00
    Push(c, c.eax);  // 0077F7EA push eax
    Push(c, c.esi);  // 0077F7EB push esi
    Push(c, 0x0u);  // 0077F7EC push 0x00
    Push(c, 0x0u);  // 0077F7EE push 0x00
    Push(c, 0x0u);  // 0077F7F0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077F7F8);  // 0077F7F2 call [0x0092216C]
    c.eax = R32(0x922078u);  // 0077F7F8 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x870u);  // 0077F7FD mov eax, [eax+0x870]
    Push(c, 0x0u);  // 0077F803 push 0x00
    Push(c, 0x1u);  // 0077F805 push 0x01
    Push(c, 0x1u);  // 0077F807 push 0x01
    Push(c, c.eax);  // 0077F809 push eax
    CallAt(c, R32(0x9223A0u), 0x0077F810);  // 0077F80A call [0x009223A0]
    c.ecx = R32(0x922078u);  // 0077F810 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x874u);  // 0077F816 mov eax, [ecx+0x874]
    Push(c, 0x0u);  // 0077F81C push 0x00
    Push(c, 0x1u);  // 0077F81E push 0x01
    Push(c, 0x1u);  // 0077F820 push 0x01
    Push(c, c.eax);  // 0077F822 push eax
    CallAt(c, R32(0x9223A0u), 0x0077F829);  // 0077F823 call [0x009223A0]
    c.edx = R32(0x922078u);  // 0077F829 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 0077F82F mov eax, [edx+0x868]
    Push(c, 0x0u);  // 0077F835 push 0x00
    Push(c, 0x1u);  // 0077F837 push 0x01
    Push(c, 0x1u);  // 0077F839 push 0x01
    Push(c, c.eax);  // 0077F83B push eax
    CallAt(c, R32(0x9223A0u), 0x0077F842);  // 0077F83C call [0x009223A0]
    c.eax = R32(0x922078u);  // 0077F842 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x8D0u);  // 0077F847 mov eax, [eax+0x8D0]
    c.esp = c.esp + 0x48u;  // 0077F84D add esp, 0x48
    Push(c, 0x0u);  // 0077F850 push 0x00
    Push(c, 0x1u);  // 0077F852 push 0x01
    Push(c, 0x1u);  // 0077F854 push 0x01
    Push(c, c.eax);  // 0077F856 push eax
    CallAt(c, R32(0x9223A0u), 0x0077F85D);  // 0077F857 call [0x009223A0]
    c.ecx = R32(0x922078u);  // 0077F85D mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x930u);  // 0077F863 mov eax, [ecx+0x930]
    Push(c, 0x0u);  // 0077F869 push 0x00
    Push(c, 0x1u);  // 0077F86B push 0x01
    Push(c, 0x1u);  // 0077F86D push 0x01
    Push(c, c.eax);  // 0077F86F push eax
    CallAt(c, R32(0x9223A0u), 0x0077F876);  // 0077F870 call [0x009223A0]
    c.edx = R32(0x922078u);  // 0077F876 mov edx, [0x00922078]
    c.ecx = R32(c.edx + 0x878u);  // 0077F87C mov ecx, [edx+0x878]
    c.esp = c.esp + 0x1Cu;  // 0077F882 add esp, 0x1C
    c.eax = c.esp;  // 0077F885 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0077F887 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0077F88B mov [eax], ecx
    CallAt(c, 0x00134E60, 0x0077F892);  // 0077F88D call 0x00134E60
    c.edx = R32(0x92208Cu);  // 0077F892 mov edx, [0x0092208C]
    Push(c, 0x1u);  // 0077F898 push 0x01
    Push(c, c.edx);  // 0077F89A push edx
    CallAt(c, R32(0x922E0Cu), 0x0077F8A1);  // 0077F89B call [0x00922E0C]
    c.esp = c.esp + 0xCu;  // 0077F8A1 add esp, 0x0C
    Push(c, 0x760A70u);  // 0077F8A4 push 0x760A70
    c.eax = 0xF909E6E7u;  // 0077F8A9 mov eax, 0xF909E6E7
    Push(c, c.eax);  // 0077F8AE push eax
    Push(c, c.ecx);  // 0077F8AF push ecx
    c.ecx = c.esp;  // 0077F8B0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077F8B2 mov [esp+0x1C], esp
    Push(c, 0x820BE4u);  // 0077F8B6 push 0x820BE4
    CallAt(c, 0x0011EB50, 0x0077F8C0);  // 0077F8BB call 0x0011EB50
    CallAt(c, 0x0077D1F0, 0x0077F8C5);  // 0077F8C0 call 0x0077D1F0
    c.esp = c.esp + 0x8u;  // 0077F8C5 add esp, 0x08
    W32(c.esp + 0x14u, c.esp);  // 0077F8C8 mov [esp+0x14], esp
    c.eax = c.esp;  // 0077F8CC mov eax, esp
    Push(c, c.ecx);  // 0077F8CE push ecx
    c.ecx = c.esp;  // 0077F8CF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0077F8D1 mov [esp+0x18], esp
    Push(c, 0x820BE4u);  // 0077F8D5 push 0x820BE4
    W32(c.eax, 0x28u);  // 0077F8DA mov dword ptr [eax], 0x28
    CallAt(c, 0x0011EB50, 0x0077F8E5);  // 0077F8E0 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0077F8E5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0077F8E9 push eax
    CallAt(c, 0x0077F700, 0x0077F8EF);  // 0077F8EA call 0x0077F700
    c.eax = R32(c.esp + 0x20u);  // 0077F8EF mov eax, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0077F8F3 add esp, 0x0C
    if (c.eax != 0) {  // 0077F8F8 jz 0x0077F903
        Push(c, c.eax);  // 0077F8FA push eax
        CallAt(c, 0x002F5E10, 0x0077F900);  // 0077F8FB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077F900 add esp, 0x04
    }
    c.eax = R32(0x922078u);  // 0077F903 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077F90A jz 0x0077F911
        c.ecx = c.eax + 0x4u;  // 0077F90C lea ecx, [eax+0x04]
        goto loc_0077F913;  // 0077F90F jmp 0x0077F913
    }
    c.ecx = 0u;  // 0077F911 xor ecx, ecx
loc_0077F913:
    LoadSS(c, 0, R32(0x83EB24u));  // 0077F913 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 0077F91B push ecx
    c.eax = c.esp;  // 0077F91C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0077F91E mov [esp+0x14], esp
    Push(c, c.ecx);  // 0077F922 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077F923 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0077F927 mov ecx, [ecx]
    c.eax = c.esp;  // 0077F929 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077F92B mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0077F92F mov [eax], ecx
    CallAt(c, 0x00765510, 0x0077F936);  // 0077F931 call 0x00765510
    c.edx = R32(0x92208Cu);  // 0077F936 mov edx, [0x0092208C]
    Push(c, 0x0u);  // 0077F93C push 0x00
    Push(c, c.edx);  // 0077F93E push edx
    CallAt(c, R32(0x922820u), 0x0077F945);  // 0077F93F call [0x00922820]
    c.eax = R32(0x92208Cu);  // 0077F945 mov eax, [0x0092208C]
    Push(c, 0x1u);  // 0077F94A push 0x01
    Push(c, c.eax);  // 0077F94C push eax
    CallAt(c, R32(0x922824u), 0x0077F953);  // 0077F94D call [0x00922824]
    c.ecx = R32(0x92208Cu);  // 0077F953 mov ecx, [0x0092208C]
    Push(c, 0x0u);  // 0077F959 push 0x00
    Push(c, c.ecx);  // 0077F95B push ecx
    CallAt(c, R32(0x922828u), 0x0077F962);  // 0077F95C call [0x00922828]
    c.eax = R32(0x922EC0u);  // 0077F962 mov eax, [0x00922EC0]
    c.edx = c.esp + 0x30u;  // 0077F967 lea edx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.eax);  // 0077F96B mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 0077F96F mov [esp+0x30], eax
    Push(c, c.edx);  // 0077F973 push edx
    c.eax = c.esp + 0x30u;  // 0077F974 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0077F978 push eax
    CallAt(c, 0x007681A0, 0x0077F97E);  // 0077F979 call 0x007681A0
    c.esp = c.esp + 0x28u;  // 0077F97E add esp, 0x28
    Push(c, 0x7FC0E4u);  // 0077F981 push 0x7FC0E4
    c.ecx = c.esp + 0xCu;  // 0077F986 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0077F98F);  // 0077F98A call 0x0011EB50
    c.eax = R32(c.esp + 0x8u);  // 0077F98F mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 0077F995 mov dword ptr [esp+0x28], 0x00
    if (ua != 0) {  // 0077F99D jz 0x0077F9A4
        c.eax = c.eax + 0x6u;  // 0077F99F add eax, 0x06
        goto loc_0077F9A6;  // 0077F9A2 jmp 0x0077F9A6
    }
    c.eax = 0u;  // 0077F9A4 xor eax, eax
loc_0077F9A6:
    Push(c, 0x1u);  // 0077F9A6 push 0x01
    Push(c, 0x3F000000u);  // 0077F9A8 push 0x3F000000
    Push(c, 0x0u);  // 0077F9AD push 0x00
    Push(c, 0x5B1AF321u);  // 0077F9AF push 0x5B1AF321
    Push(c, c.eax);  // 0077F9B4 push eax
    CallAt(c, R32(0x922A30u), 0x0077F9BB);  // 0077F9B5 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0077F9BB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0077F9BE lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0077F9C2 mov edi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0077F9C4 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077F9D1);  // 0077F9CC call 0x0011D640
    c.eax = R32(0x922078u);  // 0077F9D1 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077F9D8 jz 0x0077F9DF
        c.eax = c.eax + 0x4u;  // 0077F9DA add eax, 0x04
        goto loc_0077F9E1;  // 0077F9DD jmp 0x0077F9E1
    }
    c.eax = 0u;  // 0077F9DF xor eax, eax
loc_0077F9E1:
    c.esi = R32(c.eax);  // 0077F9E1 mov esi, [eax]
    Push(c, 0x18u);  // 0077F9E3 push 0x18
    CallAt(c, R32(0x922928u), 0x0077F9EB);  // 0077F9E5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077F9EB add esp, 0x04
    if (c.eax != 0) {  // 0077F9F0 jz 0x0077FA15
        c.ecx = R32(c.esp + 0xCu);  // 0077F9F2 mov ecx, [esp+0x0C]
        c.edx = R32(c.esp + 0x10u);  // 0077F9F6 mov edx, [esp+0x10]
        W32(c.eax, 0x820584u);  // 0077F9FA mov dword ptr [eax], 0x820584
        W32(c.eax + 0x4u, 0x767F30u);  // 0077FA00 mov dword ptr [eax+0x04], 0x767F30
        W32(c.eax + 0x8u, c.esi);  // 0077FA07 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0077FA0A mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 0077FA0D mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 0077FA10 mov [eax+0x14], edx
        goto loc_0077FA17;  // 0077FA13 jmp 0x0077FA17
    }
    c.eax = 0u;  // 0077FA15 xor eax, eax
loc_0077FA17:
    Push(c, 0x0u);  // 0077FA17 push 0x00
    Push(c, c.eax);  // 0077FA19 push eax
    Push(c, c.esi);  // 0077FA1A push esi
    Push(c, 0x0u);  // 0077FA1B push 0x00
    Push(c, 0x0u);  // 0077FA1D push 0x00
    Push(c, 0x0u);  // 0077FA1F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077FA27);  // 0077FA21 call [0x0092216C]
    c.eax = R32(0x922078u);  // 0077FA27 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0077FA2C add esp, 0x18
    if (c.eax != 0) {  // 0077FA31 jz 0x0077FA38
        c.eax = c.eax + 0x4u;  // 0077FA33 add eax, 0x04
        goto loc_0077FA3A;  // 0077FA36 jmp 0x0077FA3A
    }
    c.eax = 0u;  // 0077FA38 xor eax, eax
loc_0077FA3A:
    c.eax = R32(c.eax);  // 0077FA3A mov eax, [eax]
    Push(c, c.ecx);  // 0077FA3C push ecx
    c.ecx = c.esp;  // 0077FA3D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077FA3F mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0077FA43 mov [ecx], eax
    CallAt(c, 0x00767E00, 0x0077FA4A);  // 0077FA45 call 0x00767E00
    c.ecx = R32(c.esp + 0x24u);  // 0077FA4A mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0077FA4E add esp, 0x04
    c.edi = Pop(c);  // 0077FA51 pop edi
    W32(c.fs_base, c.ecx);  // 0077FA52 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077FA59 pop esi
    c.esp = c.esp + 0x24u;  // 0077FA5A add esp, 0x24
    return Ret(c);  // 0077FA5D ret
}

// BroLvl_buchholz_Event7Start (00783210): calls Nop_00123660, BroLvl_buchholz_GetEntArrayFirst ("event7_start"), Scr_WaitTill, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("allies"), BroLvl_buchholz_GetEntArrayFirst ("event7_flak1"), the script interface's ScrEnt_SetHealth, BroLvl_buchholz_FlakGunCrew, Scr_StartThread_ent_ent_vec_LIBEATOR, BroLvl_buchholz_SpawnPathFollowersCall_1 ("event7_axis_group1"), Scr_Free, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xAA24D8BA, 0x80FD56D5); sets to 1 the byte +0x10 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_Event7Start(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00783210 push 0xFFFFFFFF
    Push(c, 0x369229u);  // 00783212 push 0x369229
    c.eax = R32(c.fs_base);  // 00783217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078321D push eax
    W32(c.fs_base, c.esp);  // 0078321E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00783225 sub esp, 0x14
    Push(c, c.esi);  // 00783228 push esi
    Push(c, c.edi);  // 00783229 push edi
    CallAt(c, 0x00123660, 0x0078322F);  // 0078322A call 0x00123660
    Push(c, c.ecx);  // 0078322F push ecx
    c.ecx = c.esp;  // 00783230 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00783232 mov [esp+0x0C], esp
    Push(c, 0x821CA8u);  // 00783236 push 0x821CA8
    CallAt(c, 0x0011EB50, 0x00783240);  // 0078323B call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00783240 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00783244 push eax
    CallAt(c, 0x00764E40, 0x0078324A);  // 00783245 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0078324A add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0078324D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00783252 push eax
    Push(c, c.ecx);  // 00783253 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00783254 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 00783258 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0078325A mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0078325E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00783265);  // 00783260 call 0x0011E570
    c.edx = R32(0x922078u);  // 00783265 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 0078326B mov eax, [edx+0x878]
    Push(c, 0x1388u);  // 00783271 push 0x1388
    Push(c, c.eax);  // 00783276 push eax
    CallAt(c, R32(0x922B94u), 0x0078327D);  // 00783277 call [0x00922B94]
    c.ecx = R32(0x922078u);  // 0078327D mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x878u);  // 00783283 mov eax, [ecx+0x878]
    Push(c, c.eax);  // 00783289 push eax
    CallAt(c, 0x0011DB20, 0x0078328F);  // 0078328A call 0x0011DB20
    c.esi = c.eax;  // 0078328F mov esi, eax
    c.esp = c.esp + 0x14u;  // 00783291 add esp, 0x14
    if (c.esi == 0) {  // 00783296 jnz 0x0078329D
        c.esi = 0x922E94u;  // 00783298 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 0078329D push 0xAA24D8BA
    c.ecx = c.esi;  // 007832A2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007832A9);  // 007832A4 call 0x0011DB70
    if (c.eax == 0) {  // 007832AB jnz 0x007832BF
        c.eax = R32(0x922EC0u);  // 007832AD mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007832B2 push eax
        Push(c, 0xAA24D8BAu);  // 007832B3 push 0xAA24D8BA
        c.ecx = c.esi;  // 007832B8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007832BF);  // 007832BA call 0x0011EA10
    }
    W32(c.eax, 0xAu);  // 007832BF mov dword ptr [eax], 0x0A
    c.edx = R32(0x922078u);  // 007832C5 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 007832CB mov eax, [edx+0x878]
    Push(c, 0x80FD56D5u);  // 007832D1 push 0x80FD56D5
    Push(c, c.eax);  // 007832D6 push eax
    CallAt(c, R32(0x9221A4u), 0x007832DD);  // 007832D7 call [0x009221A4]
    c.eax = R32(0x922078u);  // 007832DD mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 007832E2 mov esi, [eax+0x878]
    Push(c, 0x14u);  // 007832E8 push 0x14
    c.edi = c.eax + 0x6ECu;  // 007832EA lea edi, [eax+0x6EC]
    CallAt(c, R32(0x922928u), 0x007832F6);  // 007832F0 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007832F6 add esp, 0x0C
    if (c.eax != 0) {  // 007832FB jz 0x00783318
        W32(c.eax, 0x802434u);  // 007832FD mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x769810u);  // 00783303 mov dword ptr [eax+0x04], 0x769810
        W32(c.eax + 0x8u, c.esi);  // 0078330A mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0078330D mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0078330F mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00783312 mov byte ptr [eax+0x10], 0x01
        goto loc_0078331A;  // 00783316 jmp 0x0078331A
    }
    c.eax = 0u;  // 00783318 xor eax, eax
loc_0078331A:
    Push(c, 0x0u);  // 0078331A push 0x00
    Push(c, c.eax);  // 0078331C push eax
    Push(c, c.esi);  // 0078331D push esi
    Push(c, 0x0u);  // 0078331E push 0x00
    Push(c, 0x0u);  // 00783320 push 0x00
    Push(c, 0x0u);  // 00783322 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078332A);  // 00783324 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078332A add esp, 0x18
    Push(c, 0x832084u);  // 0078332D push 0x832084
    c.ecx = c.esp + 0xCu;  // 00783332 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0078333B);  // 00783336 call 0x0011EB50
    c.edx = R32(0x922078u);  // 0078333B mov edx, [0x00922078]
    Push(c, c.eax);  // 00783341 push eax
    Push(c, c.ecx);  // 00783342 push ecx
    c.ecx = R32(c.edx + 0x878u);  // 00783343 mov ecx, [edx+0x878]
    c.eax = c.esp;  // 00783349 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0078334B mov [esp+0x14], esp
    Push(c, 0x774440u);  // 0078334F push 0x774440
    Push(c, 0x0u);  // 00783354 push 0x00
    Push(c, 0x0u);  // 00783356 push 0x00
    Push(c, 0x0u);  // 00783358 push 0x00
    Push(c, 0x0u);  // 0078335A push 0x00
    W32(c.esp + 0x40u, 0x0u);  // 0078335C mov dword ptr [esp+0x40], 0x00
    W32(c.eax, c.ecx);  // 00783364 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0078336B);  // 00783366 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0078336B add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 0078336E lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00783372 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0078337F);  // 0078337A call 0x0011D640
    Push(c, c.ecx);  // 0078337F push ecx
    c.ecx = c.esp;  // 00783380 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00783382 mov [esp+0x10], esp
    Push(c, 0x7FE6ACu);  // 00783386 push 0x7FE6AC
    CallAt(c, 0x0011EB50, 0x00783390);  // 0078338B call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00783390 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00783394 push edx
    CallAt(c, 0x00764E40, 0x0078339A);  // 00783395 call 0x00764E40
    c.esi = R32(c.esp + 0x10u);  // 0078339A mov esi, [esp+0x10]
    Push(c, 0x7D0u);  // 0078339E push 0x7D0
    Push(c, c.esi);  // 007833A3 push esi
    CallAt(c, R32(0x922B94u), 0x007833AA);  // 007833A4 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 007833AA add esp, 0x0C
    c.eax = c.esp;  // 007833AD mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 007833AF mov byte ptr [eax], 0x00
    c.eax = R32(0x922E88u);  // 007833B2 mov eax, [0x00922E88]
    W32(c.esp + 0x10u, c.esp);  // 007833B7 mov [esp+0x10], esp
    Push(c, c.eax);  // 007833BB push eax
    Push(c, c.ecx);  // 007833BC push ecx
    c.eax = c.esp;  // 007833BD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007833BF mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 007833C3 mov [eax], esi
    CallAt(c, 0x00779540, 0x007833CA);  // 007833C5 call 0x00779540
    c.edx = R32(0x922078u);  // 007833CA mov edx, [0x00922078]
    c.xmm[0] = X86Xmm{};  // 007833D0 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 007833D3 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 007833D6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007833DA push ecx
    c.edx = c.edx + 0x6ECu;  // 007833DB add edx, 0x6EC
    Push(c, c.edx);  // 007833E1 push edx
    Push(c, c.ecx);  // 007833E2 push ecx
    c.eax = c.esp;  // 007833E3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007833E5 mov [esp+0x18], esp
    Push(c, 0x77A050u);  // 007833E9 push 0x77A050
    Push(c, 0x0u);  // 007833EE push 0x00
    Push(c, 0x0u);  // 007833F0 push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007833F2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007833F8 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EC84u));  // 007833FE movss xmm0, dword ptr [0x0083EC84]
    Push(c, 0x0u);  // 00783406 push 0x00
    Push(c, 0x0u);  // 00783408 push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0078340A movss [esp+0x38], xmm0
    W32(c.eax, c.esi);  // 00783410 mov [eax], esi
    CallAt(c, 0x005B4860, 0x00783417);  // 00783412 call 0x005B4860
    c.esp = c.esp + 0x1Cu;  // 00783417 add esp, 0x1C
    W32(c.esp + 0x10u, c.esp);  // 0078341A mov [esp+0x10], esp
    c.eax = c.esp;  // 0078341E mov eax, esp
    Push(c, c.ecx);  // 00783420 push ecx
    W32(c.eax, 0x20u);  // 00783421 mov dword ptr [eax], 0x20
    c.ecx = c.esp;  // 00783427 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00783429 mov [esp+0x14], esp
    Push(c, 0x821C94u);  // 0078342D push 0x821C94
    CallAt(c, 0x0011EB50, 0x00783437);  // 00783432 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 00783437 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0078343B push eax
    CallAt(c, 0x0077F700, 0x00783441);  // 0078343C call 0x0077F700
    c.eax = R32(c.esp + 0x1Cu);  // 00783441 mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 00783445 add esp, 0x0C
    if (c.eax != 0) {  // 0078344A jz 0x00783455
        Push(c, c.eax);  // 0078344C push eax
        CallAt(c, 0x002F5E10, 0x00783452);  // 0078344D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00783452 add esp, 0x04
    }
    c.eax = R32(0x922078u);  // 00783455 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0078345C jz 0x00783463
        c.eax = c.eax + 0x4u;  // 0078345E add eax, 0x04
        goto loc_00783465;  // 00783461 jmp 0x00783465
    }
    c.eax = 0u;  // 00783463 xor eax, eax
loc_00783465:
    c.esi = R32(c.eax);  // 00783465 mov esi, [eax]
    Push(c, 0xCu);  // 00783467 push 0x0C
    CallAt(c, R32(0x922928u), 0x0078346F);  // 00783469 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078346F add esp, 0x04
    if (c.eax != 0) {  // 00783474 jz 0x00783488
        W32(c.eax, 0x7F5BA0u);  // 00783476 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x782C10u);  // 0078347C mov dword ptr [eax+0x04], 0x782C10
        W32(c.eax + 0x8u, c.esi);  // 00783483 mov [eax+0x08], esi
        goto loc_0078348A;  // 00783486 jmp 0x0078348A
    }
    c.eax = 0u;  // 00783488 xor eax, eax
loc_0078348A:
    Push(c, 0x0u);  // 0078348A push 0x00
    Push(c, c.eax);  // 0078348C push eax
    Push(c, c.esi);  // 0078348D push esi
    Push(c, 0x0u);  // 0078348E push 0x00
    Push(c, 0x0u);  // 00783490 push 0x00
    Push(c, 0x0u);  // 00783492 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078349A);  // 00783494 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 0078349A mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0078349E add esp, 0x18
    c.edi = Pop(c);  // 007834A1 pop edi
    W32(c.fs_base, c.ecx);  // 007834A2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007834A9 pop esi
    c.esp = c.esp + 0x20u;  // 007834AA add esp, 0x20
    return Ret(c);  // 007834AD ret
}

// BroLvl_buchholz_BuchFootTank (00786690): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Sound_UnloadBankByName ("buch_foot"), Scr_WaitTill, the script interface's Sound_LoadBankByName ("buch_tank"), Scr_WaitTill, the script interface's GScr_GetVehicleNode ("targetname", "barnes359"), BroLvl_buchholz_SpawnSherman, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_OpenBarnDoorsForTank, BroLvl_buchholz_Ev5BarnDoor2RightThread, 0x774C30, BroLvl_buchholz_AddObjectiveC, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_buchholz_Event7Start; in an SEH frame, its script strings released
void BroLvl_buchholz_BuchFootTank(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00786690 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00786696 push 0xFFFFFFFF
    Push(c, 0x3693EDu);  // 00786698 push 0x3693ED
    Push(c, c.eax);  // 0078669D push eax
    c.eax = R32(0x922078u);  // 0078669E mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 007866A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 007866AA sub esp, 0x14
    ua = c.eax;
    Push(c, c.esi);  // 007866AF push esi
    if (ua != 0) {  // 007866B0 jz 0x007866B7
        c.eax = c.eax + 0x4u;  // 007866B2 add eax, 0x04
        goto loc_007866B9;  // 007866B5 jmp 0x007866B9
    }
    c.eax = 0u;  // 007866B7 xor eax, eax
loc_007866B9:
    c.esi = R32(c.eax);  // 007866B9 mov esi, [eax]
    Push(c, 0xCu);  // 007866BB push 0x0C
    CallAt(c, R32(0x922928u), 0x007866C3);  // 007866BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007866C3 add esp, 0x04
    if (c.eax != 0) {  // 007866C8 jz 0x007866DC
        W32(c.eax, 0x7F5BA0u);  // 007866CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x771E50u);  // 007866D0 mov dword ptr [eax+0x04], 0x771E50
        W32(c.eax + 0x8u, c.esi);  // 007866D7 mov [eax+0x08], esi
        goto loc_007866DE;  // 007866DA jmp 0x007866DE
    }
    c.eax = 0u;  // 007866DC xor eax, eax
loc_007866DE:
    Push(c, 0x0u);  // 007866DE push 0x00
    Push(c, c.eax);  // 007866E0 push eax
    Push(c, c.esi);  // 007866E1 push esi
    Push(c, 0x0u);  // 007866E2 push 0x00
    Push(c, 0x0u);  // 007866E4 push 0x00
    Push(c, 0x0u);  // 007866E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007866EE);  // 007866E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007866EE add esp, 0x18
    Push(c, 0x821CE8u);  // 007866F1 push 0x821CE8
    c.ecx = c.esp + 0x8u;  // 007866F6 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007866FF);  // 007866FA call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007866FF lea eax, [esp+0x04]
    Push(c, c.eax);  // 00786703 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00786704 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92231Cu), 0x00786712);  // 0078670C call [0x0092231C]
    c.esp = c.esp + 0x4u;  // 00786712 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00786715 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00786719 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00786726);  // 00786721 call 0x0011D640
    c.ecx = R32(0x922078u);  // 00786726 mov ecx, [0x00922078]
    if (c.ecx != 0) {  // 0078672E jz 0x00786735
        c.ecx = c.ecx + 0x4u;  // 00786730 add ecx, 0x04
        goto loc_00786737;  // 00786733 jmp 0x00786737
    }
    c.ecx = 0u;  // 00786735 xor ecx, ecx
loc_00786737:
    c.eax = 0x64C42077u;  // 00786737 mov eax, 0x64C42077
    Push(c, c.eax);  // 0078673C push eax
    Push(c, c.ecx);  // 0078673D push ecx
    c.ecx = R32(c.ecx);  // 0078673E mov ecx, [ecx]
    c.eax = c.esp;  // 00786740 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00786742 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00786746 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0078674D);  // 00786748 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0078674D add esp, 0x08
    Push(c, 0x821CDCu);  // 00786750 push 0x821CDC
    c.ecx = c.esp + 0x8u;  // 00786755 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0078675E);  // 00786759 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0078675E lea edx, [esp+0x04]
    Push(c, c.edx);  // 00786762 push edx
    W32(c.esp + 0x24u, 0x1u);  // 00786763 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922318u), 0x00786771);  // 0078676B call [0x00922318]
    c.esp = c.esp + 0x4u;  // 00786771 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00786774 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00786778 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00786785);  // 00786780 call 0x0011D640
    c.eax = R32(0x922078u);  // 00786785 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0078678C jz 0x00786793
        c.ecx = c.eax + 0x4u;  // 0078678E lea ecx, [eax+0x04]
        goto loc_00786795;  // 00786791 jmp 0x00786795
    }
    c.ecx = 0u;  // 00786793 xor ecx, ecx
loc_00786795:
    c.eax = 0x1ECF9D8Bu;  // 00786795 mov eax, 0x1ECF9D8B
    Push(c, c.eax);  // 0078679A push eax
    Push(c, c.ecx);  // 0078679B push ecx
    c.ecx = R32(c.ecx);  // 0078679C mov ecx, [ecx]
    c.eax = c.esp;  // 0078679E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007867A0 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 007867A4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007867AB);  // 007867A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007867AB add esp, 0x08
    Push(c, 0x82DDA8u);  // 007867AE push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 007867B3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007867BC);  // 007867B7 call 0x0011EB50
    Push(c, 0x821F80u);  // 007867BC push 0x821F80
    c.ecx = c.esp + 0x8u;  // 007867C1 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0x2u);  // 007867C5 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x007867D2);  // 007867CD call 0x0011EB50
    Push(c, 0x0u);  // 007867D2 push 0x00
    Push(c, 0x0u);  // 007867D4 push 0x00
    c.edx = c.esp + 0x10u;  // 007867D6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007867DA push edx
    c.eax = c.esp + 0x10u;  // 007867DB lea eax, [esp+0x10]
    Push(c, c.eax);  // 007867DF push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 007867E0 mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221D0u), 0x007867EB);  // 007867E5 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 007867EB add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 007867EE lea ecx, [esp+0x04]
    c.esi = c.eax;  // 007867F2 mov esi, eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 007867F4 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x007867FE);  // 007867F9 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 007867FE lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00786802 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0078680F);  // 0078680A call 0x0011D640
    c.eax = R32(0x922078u);  // 0078680F mov eax, [0x00922078]
    if (c.eax != 0) {  // 00786816 jz 0x0078681D
        c.ecx = c.eax + 0x4u;  // 00786818 lea ecx, [eax+0x04]
        goto loc_0078681F;  // 0078681B jmp 0x0078681F
    }
    c.ecx = 0u;  // 0078681D xor ecx, ecx
loc_0078681F:
    Push(c, c.ecx);  // 0078681F push ecx
    c.eax = c.esp;  // 00786820 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00786822 mov byte ptr [eax], 0x00
    W32(c.esp + 0xCu, c.esp);  // 00786825 mov [esp+0x0C], esp
    c.eax = c.eax | 0xFFFFFFFFu;  // 00786829 or eax, 0xFFFFFFFF
    Push(c, c.esi);  // 0078682C push esi
    Push(c, c.eax);  // 0078682D push eax
    Push(c, c.ecx);  // 0078682E push ecx
    c.ecx = R32(c.ecx);  // 0078682F mov ecx, [ecx]
    c.eax = c.esp;  // 00786831 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00786833 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00786837 mov [eax], ecx
    CallAt(c, 0x00785C20, 0x0078683E);  // 00786839 call 0x00785C20
    c.eax = R32(0x922078u);  // 0078683E mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 00786843 add esp, 0x10
    if (c.eax != 0) {  // 00786848 jz 0x0078684F
        c.ecx = c.eax + 0x4u;  // 0078684A lea ecx, [eax+0x04]
        goto loc_00786851;  // 0078684D jmp 0x00786851
    }
    c.ecx = 0u;  // 0078684F xor ecx, ecx
loc_00786851:
    c.edx = R32(c.ecx);  // 00786851 mov edx, [ecx]
    c.eax = 0x4E286D9u;  // 00786853 mov eax, 0x4E286D9
    Push(c, c.eax);  // 00786858 push eax
    Push(c, c.ecx);  // 00786859 push ecx
    c.eax = c.esp;  // 0078685A mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0078685C mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00786860 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00786867);  // 00786862 call 0x0011E570
    c.eax = R32(0x922078u);  // 00786867 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 0078686C mov esi, [eax+0x878]
    Push(c, 0x10u);  // 00786872 push 0x10
    CallAt(c, R32(0x922928u), 0x0078687A);  // 00786874 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078687A add esp, 0x0C
    if (c.eax != 0) {  // 0078687F jz 0x0078689A
        W32(c.eax, 0x7F4B00u);  // 00786881 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 00786887 mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 0078688E mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 00786891 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_0078689C;  // 00786898 jmp 0x0078689C
    }
    c.eax = 0u;  // 0078689A xor eax, eax
loc_0078689C:
    Push(c, 0x0u);  // 0078689C push 0x00
    Push(c, c.eax);  // 0078689E push eax
    Push(c, c.esi);  // 0078689F push esi
    Push(c, 0x0u);  // 007868A0 push 0x00
    Push(c, 0x0u);  // 007868A2 push 0x00
    Push(c, 0x0u);  // 007868A4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007868AC);  // 007868A6 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007868AC add esp, 0x14
    c.eax = c.esp;  // 007868AF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007868B1 mov [esp+0x0C], esp
    W8(c.eax, uint8_t(0x0u));  // 007868B5 mov byte ptr [eax], 0x00
    CallAt(c, 0x00769390, 0x007868BD);  // 007868B8 call 0x00769390
    c.eax = c.esp;  // 007868BD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007868BF mov [esp+0x0C], esp
    W8(c.eax, uint8_t(0x0u));  // 007868C3 mov byte ptr [eax], 0x00
    CallAt(c, 0x007696E0, 0x007868CB);  // 007868C6 call 0x007696E0
    c.eax = R32(0x922078u);  // 007868CB mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 007868D0 add esp, 0x04
    if (c.eax != 0) {  // 007868D5 jz 0x007868DC
        c.ecx = c.eax + 0x4u;  // 007868D7 lea ecx, [eax+0x04]
        goto loc_007868DE;  // 007868DA jmp 0x007868DE
    }
    c.ecx = 0u;  // 007868DC xor ecx, ecx
loc_007868DE:
    Push(c, c.ecx);  // 007868DE push ecx
    c.ecx = R32(c.ecx);  // 007868DF mov ecx, [ecx]
    c.eax = c.esp;  // 007868E1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007868E3 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007868E7 mov [eax], ecx
    CallAt(c, 0x00774C30, 0x007868EE);  // 007868E9 call 0x00774C30
    LoadSS(c, 0, R32(0x7D17B4u));  // 007868EE movss xmm0, dword ptr [0x007D17B4]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 007868F6 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x82101Cu));  // 007868FC movss xmm0, dword ptr [0x0082101C]
    c.eax = R32(c.esp + 0x10u);  // 00786904 mov eax, [esp+0x10]
    c.esp = c.esp - 0x8u;  // 00786908 sub esp, 0x08
    c.edx = c.esp;  // 0078690B mov edx, esp
    W32(c.edx, c.eax);  // 0078690D mov [edx], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0078690F movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00786915 mov ecx, [esp+0x1C]
    c.xmm[0] = X86Xmm{};  // 00786919 xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0078691C movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 00786922 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 00786926 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 00786927 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0078692A mov [edx+0x08], eax
    c.eax = c.esp;  // 0078692D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0078692F mov [esp+0x18], esp
    Push(c, c.ecx);  // 00786933 push ecx
    W8(c.eax, uint8_t(0x1u));  // 00786934 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00786937 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00786939 mov [esp+0x1C], esp
    W32(c.eax, 0x8u);  // 0078693D mov dword ptr [eax], 0x08
    CallAt(c, 0x007792A0, 0x00786948);  // 00786943 call 0x007792A0
    c.eax = R32(0x922078u);  // 00786948 mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 0078694D add esp, 0x14
    if (c.eax != 0) {  // 00786952 jz 0x00786959
        c.eax = c.eax + 0x4u;  // 00786954 add eax, 0x04
        goto loc_0078695B;  // 00786957 jmp 0x0078695B
    }
    c.eax = 0u;  // 00786959 xor eax, eax
loc_0078695B:
    c.esi = R32(c.eax);  // 0078695B mov esi, [eax]
    Push(c, 0xCu);  // 0078695D push 0x0C
    CallAt(c, R32(0x922928u), 0x00786965);  // 0078695F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00786965 add esp, 0x04
    if (c.eax != 0) {  // 0078696A jz 0x0078697E
        W32(c.eax, 0x7F5BA0u);  // 0078696C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x783210u);  // 00786972 mov dword ptr [eax+0x04], 0x783210
        W32(c.eax + 0x8u, c.esi);  // 00786979 mov [eax+0x08], esi
        goto loc_00786980;  // 0078697C jmp 0x00786980
    }
    c.eax = 0u;  // 0078697E xor eax, eax
loc_00786980:
    Push(c, 0x0u);  // 00786980 push 0x00
    Push(c, c.eax);  // 00786982 push eax
    Push(c, c.esi);  // 00786983 push esi
    Push(c, 0x0u);  // 00786984 push 0x00
    Push(c, 0x0u);  // 00786986 push 0x00
    Push(c, 0x0u);  // 00786988 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00786990);  // 0078698A call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 00786990 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00786994 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00786997 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078699E pop esi
    c.esp = c.esp + 0x20u;  // 0078699F add esp, 0x20
    return Ret(c);  // 007869A2 ret
}

// BroLvl_buchholz_Barnes359Zone6 (007873A0): calls the script interface's GScr_GetVehicleNode ("targetname", "barnes359"), BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_FindZone ("buchholz_zone05"), Scr_WaitOnObject, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_FindZone ("buchholz_zone06"), Scr_WaitOnObject, 0x774C30; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Ev4FinalTriggers; in an SEH frame, its script strings released
void BroLvl_buchholz_Barnes359Zone6(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007873A0 push 0xFFFFFFFF
    Push(c, 0x369485u);  // 007873A2 push 0x369485
    c.eax = R32(c.fs_base);  // 007873A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007873AD push eax
    W32(c.fs_base, c.esp);  // 007873AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 007873B5 sub esp, 0x24
    Push(c, c.ebx);  // 007873B8 push ebx
    Push(c, c.esi);  // 007873B9 push esi
    Push(c, 0x82DDA8u);  // 007873BA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 007873BF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007873C8);  // 007873C3 call 0x0011EB50
    c.ebx = 0u;  // 007873C8 xor ebx, ebx
    Push(c, 0x821F80u);  // 007873CA push 0x821F80
    c.ecx = c.esp + 0xCu;  // 007873CF lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.ebx);  // 007873D3 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x007873DC);  // 007873D7 call 0x0011EB50
    Push(c, c.ebx);  // 007873DC push ebx
    Push(c, c.ebx);  // 007873DD push ebx
    c.eax = c.esp + 0x14u;  // 007873DE lea eax, [esp+0x14]
    Push(c, c.eax);  // 007873E2 push eax
    c.ecx = c.esp + 0x14u;  // 007873E3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007873E7 push ecx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 007873E8 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221D0u), 0x007873F3);  // 007873ED call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 007873F3 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007873F6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 007873FA mov esi, eax
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007873FC mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00787405);  // 00787400 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00787405 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00787409 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00787416);  // 00787411 call 0x0011D640
    c.eax = R32(0x922078u);  // 00787416 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 0078741D jz 0x00787424
        c.ecx = c.eax + 0x4u;  // 0078741F lea ecx, [eax+0x04]
        goto loc_00787426;  // 00787422 jmp 0x00787426
    }
    c.ecx = 0u;  // 00787424 xor ecx, ecx
loc_00787426:
    Push(c, c.ecx);  // 00787426 push ecx
    c.eax = c.esp;  // 00787427 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00787429 mov byte ptr [eax], bl
    c.edx = R32(c.ecx);  // 0078742B mov edx, [ecx]
    W32(c.esp + 0x10u, c.esp);  // 0078742D mov [esp+0x10], esp
    c.eax = c.eax | 0xFFFFFFFFu;  // 00787431 or eax, 0xFFFFFFFF
    Push(c, c.esi);  // 00787434 push esi
    Push(c, c.eax);  // 00787435 push eax
    Push(c, c.ecx);  // 00787436 push ecx
    c.eax = c.esp;  // 00787437 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00787439 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0078743D mov [eax], edx
    CallAt(c, 0x00785C20, 0x00787444);  // 0078743F call 0x00785C20
    c.eax = R32(0x922078u);  // 00787444 mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 00787449 add esp, 0x10
    if (c.eax != c.ebx) {  // 0078744E jz 0x00787455
        c.ecx = c.eax + 0x4u;  // 00787450 lea ecx, [eax+0x04]
        goto loc_00787457;  // 00787453 jmp 0x00787457
    }
    c.ecx = 0u;  // 00787455 xor ecx, ecx
loc_00787457:
    c.eax = 0x4E286D9u;  // 00787457 mov eax, 0x4E286D9
    Push(c, c.eax);  // 0078745C push eax
    Push(c, c.ecx);  // 0078745D push ecx
    c.ecx = R32(c.ecx);  // 0078745E mov ecx, [ecx]
    c.eax = c.esp;  // 00787460 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00787462 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00787466 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0078746D);  // 00787468 call 0x0011E570
    c.edx = R32(0x922078u);  // 0078746D mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00787473 mov eax, [edx+0x878]
    Push(c, c.eax);  // 00787479 push eax
    CallAt(c, 0x0011DB20, 0x0078747F);  // 0078747A call 0x0011DB20
    c.esi = c.eax;  // 0078747F mov esi, eax
    c.esp = c.esp + 0xCu;  // 00787481 add esp, 0x0C
    if (c.esi == c.ebx) {  // 00787486 jnz 0x0078748D
        c.esi = 0x922E94u;  // 00787488 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 0078748D push 0xAA24D8BA
    c.ecx = c.esi;  // 00787492 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00787499);  // 00787494 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0078749B jnz 0x007874AF
        c.eax = R32(0x922EC0u);  // 0078749D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007874A2 push eax
        Push(c, 0xAA24D8BAu);  // 007874A3 push 0xAA24D8BA
        c.ecx = c.esi;  // 007874A8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007874AF);  // 007874AA call 0x0011EA10
    }
    W32(c.eax, 0xAu);  // 007874AF mov dword ptr [eax], 0x0A
    c.eax = R32(0x922078u);  // 007874B5 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 007874BA mov eax, [eax+0x878]
    Push(c, c.eax);  // 007874C0 push eax
    CallAt(c, R32(0x922880u), 0x007874C7);  // 007874C1 call [0x00922880]
    c.ecx = R32(0x922078u);  // 007874C7 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x878u);  // 007874CD mov esi, [ecx+0x878]
    Push(c, 0x10u);  // 007874D3 push 0x10
    CallAt(c, R32(0x922928u), 0x007874DB);  // 007874D5 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 007874DB add esp, 0x08
    if (c.eax != c.ebx) {  // 007874E0 jz 0x007874FB
        W32(c.eax, 0x7F4B00u);  // 007874E2 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 007874E8 mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 007874EF mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 007874F2 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_007874FD;  // 007874F9 jmp 0x007874FD
    }
    c.eax = 0u;  // 007874FB xor eax, eax
loc_007874FD:
    Push(c, c.ebx);  // 007874FD push ebx
    Push(c, c.eax);  // 007874FE push eax
    Push(c, c.esi);  // 007874FF push esi
    Push(c, c.ebx);  // 00787500 push ebx
    Push(c, c.ebx);  // 00787501 push ebx
    Push(c, c.ebx);  // 00787502 push ebx
    CallAt(c, R32(0x92216Cu), 0x00787509);  // 00787503 call [0x0092216C]
    LoadSS(c, 0, R32(0x821FB0u));  // 00787509 movss xmm0, dword ptr [0x00821FB0]
    c.eax = R32(0x922078u);  // 00787511 mov eax, [0x00922078]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00787516 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F7C00u));  // 0078751C movss xmm0, dword ptr [0x007F7C00]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00787524 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0078752A movss xmm0, dword ptr [0x0083ECD8]
    c.esp = c.esp + 0x18u;  // 00787532 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00787537 movss [esp+0x28], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0078753D movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 00787543 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00787546 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0078754C movss [esp+0x1C], xmm0
    if (ua != ub) {  // 00787552 jz 0x00787559
        c.ecx = c.eax + 0x4u;  // 00787554 lea ecx, [eax+0x04]
        goto loc_0078755B;  // 00787557 jmp 0x0078755B
    }
    c.ecx = 0u;  // 00787559 xor ecx, ecx
loc_0078755B:
    c.esp = c.esp - 0xCu;  // 0078755B sub esp, 0x0C
    c.eax = c.esp;  // 0078755E mov eax, esp
    W32(c.eax, c.ebx);  // 00787560 mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 00787562 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebx);  // 00787565 mov [eax+0x08], ebx
    c.edx = 0u;  // 00787568 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0078756A mov dl, byte ptr [0x00922ED0]
    W32(c.esp + 0x18u, c.esp);  // 00787570 mov [esp+0x18], esp
    Push(c, c.edx);  // 00787574 push edx
    c.edx = R32(c.esp + 0x24u);  // 00787575 mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 00787579 sub esp, 0x0C
    c.eax = c.esp;  // 0078757C mov eax, esp
    W32(c.eax, c.edx);  // 0078757E mov [eax], edx
    c.edx = R32(c.esp + 0x34u);  // 00787580 mov edx, [esp+0x34]
    W32(c.eax + 0x4u, c.edx);  // 00787584 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00787587 mov edx, [esp+0x38]
    W32(c.eax + 0x8u, c.edx);  // 0078758B mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0078758E mov edx, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 00787592 sub esp, 0x0C
    c.eax = c.esp;  // 00787595 mov eax, esp
    W32(c.eax, c.edx);  // 00787597 mov [eax], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00787599 mov edx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 0078759D mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x50u);  // 007875A0 mov edx, [esp+0x50]
    Push(c, c.ecx);  // 007875A4 push ecx
    c.ecx = R32(c.ecx);  // 007875A5 mov ecx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 007875A7 mov [eax+0x08], edx
    c.eax = c.esp;  // 007875AA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 007875AC mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 007875B0 mov [eax], ecx
    CallAt(c, 0x00769CD0, 0x007875B7);  // 007875B2 call 0x00769CD0
    c.esp = c.esp + 0x2Cu;  // 007875B7 add esp, 0x2C
    Push(c, 0x820ED8u);  // 007875BA push 0x820ED8
    c.ecx = c.esp + 0x10u;  // 007875BF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007875C8);  // 007875C3 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 007875C8 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007875CC push edx
    W32(c.esp + 0x38u, 0x2u);  // 007875CD mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x922494u), 0x007875DB);  // 007875D5 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007875DB add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 007875DE lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 007875E2 mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007875E4 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007875F1);  // 007875EC call 0x0011D640
    Push(c, c.esi);  // 007875F1 push esi
    CallAt(c, 0x0011E780, 0x007875F7);  // 007875F2 call 0x0011E780
    c.eax = R32(0x922078u);  // 007875F7 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 007875FC add esp, 0x04
    if (c.eax != c.ebx) {  // 00787601 jz 0x00787608
        c.eax = c.eax + 0x4u;  // 00787603 add eax, 0x04
        goto loc_0078760A;  // 00787606 jmp 0x0078760A
    }
    c.eax = 0u;  // 00787608 xor eax, eax
loc_0078760A:
    c.esi = R32(c.eax);  // 0078760A mov esi, [eax]
    Push(c, 0xCu);  // 0078760C push 0x0C
    CallAt(c, R32(0x922928u), 0x00787614);  // 0078760E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00787614 add esp, 0x04
    if (c.eax != c.ebx) {  // 00787619 jz 0x0078762D
        W32(c.eax, 0x7F5BA0u);  // 0078761B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x771D50u);  // 00787621 mov dword ptr [eax+0x04], 0x771D50
        W32(c.eax + 0x8u, c.esi);  // 00787628 mov [eax+0x08], esi
        goto loc_0078762F;  // 0078762B jmp 0x0078762F
    }
    c.eax = 0u;  // 0078762D xor eax, eax
loc_0078762F:
    Push(c, c.ebx);  // 0078762F push ebx
    Push(c, c.eax);  // 00787630 push eax
    Push(c, c.esi);  // 00787631 push esi
    Push(c, c.ebx);  // 00787632 push ebx
    Push(c, c.ebx);  // 00787633 push ebx
    Push(c, c.ebx);  // 00787634 push ebx
    CallAt(c, R32(0x92216Cu), 0x0078763B);  // 00787635 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078763B add esp, 0x18
    Push(c, 0x821FB4u);  // 0078763E push 0x821FB4
    c.ecx = c.esp + 0x14u;  // 00787643 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0078764C);  // 00787647 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0078764C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00787650 push eax
    W32(c.esp + 0x38u, 0x3u);  // 00787651 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x922494u), 0x0078765F);  // 00787659 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0078765F add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00787662 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00787666 mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00787668 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00787675);  // 00787670 call 0x0011D640
    Push(c, c.esi);  // 00787675 push esi
    CallAt(c, 0x0011E780, 0x0078767B);  // 00787676 call 0x0011E780
    c.eax = R32(0x922078u);  // 0078767B mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00787680 add esp, 0x04
    if (c.eax != c.ebx) {  // 00787685 jz 0x0078768C
        c.eax = c.eax + 0x4u;  // 00787687 add eax, 0x04
        goto loc_0078768E;  // 0078768A jmp 0x0078768E
    }
    c.eax = 0u;  // 0078768C xor eax, eax
loc_0078768E:
    c.edx = R32(c.eax);  // 0078768E mov edx, [eax]
    Push(c, c.ecx);  // 00787690 push ecx
    c.ecx = c.esp;  // 00787691 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00787693 mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 00787697 mov [ecx], edx
    CallAt(c, 0x00774C30, 0x0078769E);  // 00787699 call 0x00774C30
    c.ecx = R32(c.esp + 0x30u);  // 0078769E mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 007876A2 add esp, 0x04
    c.esi = Pop(c);  // 007876A5 pop esi
    W32(c.fs_base, c.ecx);  // 007876A6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007876AD pop ebx
    c.esp = c.esp + 0x30u;  // 007876AE add esp, 0x30
    return Ret(c);  // 007876B1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00766FC0) { decomp::BroLvl_buchholz_EndOn_IsSentient_ground(ctx); }
DECOMP_FUNC(00768E70) { decomp::BroLvl_buchholz_Ev3BarnExploder(ctx); }
DECOMP_FUNC(00773360) { decomp::BroLvl_buchholz_EndOn_TriggerOnLoop_ev3_cover1_damage(ctx); }
DECOMP_FUNC(0077E3D0) { decomp::BroLvl_buchholz_WaitTill_StartThread_ent_str_f_PROLOGUE_ev3_mg42_defenders(ctx); }
DECOMP_FUNC(0077F780) { decomp::BroLvl_buchholz_Event1Mg42Guy(ctx); }
DECOMP_FUNC(00783210) { decomp::BroLvl_buchholz_Event7Start(ctx); }
DECOMP_FUNC(00786690) { decomp::BroLvl_buchholz_BuchFootTank(ctx); }
DECOMP_FUNC(007873A0) { decomp::BroLvl_buchholz_Barnes359Zone6(ctx); }
