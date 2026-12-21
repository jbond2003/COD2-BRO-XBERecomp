// script / PIANLUPO mission section, agent 2 round 45: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_pianlupo_Event2BombdropWave3 (00630C10): calls the script interface's Scr_SetObjectiveState ("done") (3 times), the script interface's GScr_GetEntArray ("ev2_plane_bombdrop_trig3"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev2_plane_bombdrop_trig3a"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev2_plane_bombdrop_trig3b"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_PIANLUPO, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_1a", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_1b", "stuka"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_PIANLUPO, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_2a", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_2b", "stuka"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_PIANLUPO, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_3a", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_3b", "stuka"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_PIANLUPO, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_5a", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_5b", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_5c", "stuka"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_PIANLUPO, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_7a", "stuka"), BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_7d", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_7d", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave2", "wave3_7f", "stuka"), Scr_Wait, the script interface's Scr_QueueNotify (5 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_SetObjectiveState ("done") (4 times) (notify hashes 0xFFFFFFFF, 0x40000000, 0x41600000, 0x41400000, 0x40800000, 0x41700000, 0x40A00000, 0x41C80000, 0xD52CC6B7, 0x9CB8657A, 0x96276247, 0x13571DD7, 0x930FA551); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event2BombdropWave3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00630C10 push 0xFFFFFFFF
    Push(c, 0x35606Bu);  // 00630C12 push 0x35606B
    c.eax = R32(c.fs_base);  // 00630C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00630C1D push eax
    W32(c.fs_base, c.esp);  // 00630C1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00630C25 sub esp, 0x18
    Push(c, c.esi);  // 00630C28 push esi
    Push(c, c.edi);  // 00630C29 push edi
    Push(c, 0x83AE34u);  // 00630C2A push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00630C2F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00630C38);  // 00630C33 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00630C38 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00630C3C push eax
    Push(c, 0x3u);  // 00630C3D push 0x03
    W32(c.esp + 0x30u, 0x0u);  // 00630C3F mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9222BCu), 0x00630C4D);  // 00630C47 call [0x009222BC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00630C4D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00630C50 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00630C53 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 00630C57 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00630C60);  // 00630C5B call 0x0011D640
    Push(c, 0x83AE34u);  // 00630C60 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00630C65 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00630C6E);  // 00630C69 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00630C6E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00630C72 push ecx
    Push(c, 0x4u);  // 00630C73 push 0x04
    W32(c.esp + 0x30u, 0x1u);  // 00630C75 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9222BCu), 0x00630C83);  // 00630C7D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00630C83 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00630C86 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 00630C8A mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00630C93);  // 00630C8E call 0x0011D640
    Push(c, 0x83AE34u);  // 00630C93 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00630C98 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00630CA1);  // 00630C9C call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00630CA1 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00630CA5 push edx
    Push(c, 0x5u);  // 00630CA6 push 0x05
    W32(c.esp + 0x30u, 0x2u);  // 00630CA8 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9222BCu), 0x00630CB6);  // 00630CB0 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00630CB6 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00630CB9 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 00630CBD mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00630CC6);  // 00630CC1 call 0x0011D640
    Push(c, 0x811380u);  // 00630CC6 push 0x811380
    c.ecx = c.esp + 0xCu;  // 00630CCB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00630CD4);  // 00630CCF call 0x0011EB50
    Push(c, 0x0u);  // 00630CD4 push 0x00
    Push(c, 0x0u);  // 00630CD6 push 0x00
    Push(c, 0x0u);  // 00630CD8 push 0x00
    c.eax = c.esp + 0x14u;  // 00630CDA lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00630CDE push 0xD786B4C
    Push(c, c.eax);  // 00630CE3 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 00630CE4 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00630CF2);  // 00630CEC call [0x009221C4]
    Push(c, 0xCu);  // 00630CF2 push 0x0C
    c.edi = c.eax;  // 00630CF4 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00630CFC);  // 00630CF6 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00630CFC add esp, 0x18
    if (c.eax != 0) {  // 00630D01 jz 0x00630D15
        W32(c.eax, 0x7F5BA0u);  // 00630D03 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61C530u);  // 00630D09 mov dword ptr [eax+0x04], 0x61C530
        W32(c.eax + 0x8u, c.edi);  // 00630D10 mov [eax+0x08], edi
        goto loc_00630D17;  // 00630D13 jmp 0x00630D17
    }
    c.eax = 0u;  // 00630D15 xor eax, eax
loc_00630D17:
    Push(c, 0x0u);  // 00630D17 push 0x00
    Push(c, c.eax);  // 00630D19 push eax
    Push(c, c.edi);  // 00630D1A push edi
    Push(c, 0x0u);  // 00630D1B push 0x00
    Push(c, 0x0u);  // 00630D1D push 0x00
    Push(c, 0x0u);  // 00630D1F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00630D27);  // 00630D21 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00630D27 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00630D2A lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 00630D2E mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00630D37);  // 00630D32 call 0x0011D640
    Push(c, 0x811364u);  // 00630D37 push 0x811364
    c.ecx = c.esp + 0xCu;  // 00630D3C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00630D45);  // 00630D40 call 0x0011EB50
    Push(c, 0x0u);  // 00630D45 push 0x00
    Push(c, 0x0u);  // 00630D47 push 0x00
    Push(c, 0x0u);  // 00630D49 push 0x00
    c.ecx = c.esp + 0x14u;  // 00630D4B lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00630D4F push 0xD786B4C
    Push(c, c.ecx);  // 00630D54 push ecx
    W32(c.esp + 0x3Cu, 0x4u);  // 00630D55 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221C4u), 0x00630D63);  // 00630D5D call [0x009221C4]
    Push(c, 0xCu);  // 00630D63 push 0x0C
    c.edi = c.eax;  // 00630D65 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00630D6D);  // 00630D67 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00630D6D add esp, 0x18
    if (c.eax != 0) {  // 00630D72 jz 0x00630D86
        W32(c.eax, 0x7F5BA0u);  // 00630D74 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61C530u);  // 00630D7A mov dword ptr [eax+0x04], 0x61C530
        W32(c.eax + 0x8u, c.edi);  // 00630D81 mov [eax+0x08], edi
        goto loc_00630D88;  // 00630D84 jmp 0x00630D88
    }
    c.eax = 0u;  // 00630D86 xor eax, eax
loc_00630D88:
    Push(c, 0x0u);  // 00630D88 push 0x00
    Push(c, c.eax);  // 00630D8A push eax
    Push(c, c.edi);  // 00630D8B push edi
    Push(c, 0x0u);  // 00630D8C push 0x00
    Push(c, 0x0u);  // 00630D8E push 0x00
    Push(c, 0x0u);  // 00630D90 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00630D98);  // 00630D92 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00630D98 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00630D9B lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 00630D9F mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00630DA8);  // 00630DA3 call 0x0011D640
    Push(c, 0x811348u);  // 00630DA8 push 0x811348
    c.ecx = c.esp + 0xCu;  // 00630DAD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00630DB6);  // 00630DB1 call 0x0011EB50
    Push(c, 0x0u);  // 00630DB6 push 0x00
    Push(c, 0x0u);  // 00630DB8 push 0x00
    Push(c, 0x0u);  // 00630DBA push 0x00
    c.edx = c.esp + 0x14u;  // 00630DBC lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00630DC0 push 0xD786B4C
    Push(c, c.edx);  // 00630DC5 push edx
    W32(c.esp + 0x3Cu, 0x5u);  // 00630DC6 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221C4u), 0x00630DD4);  // 00630DCE call [0x009221C4]
    Push(c, 0xCu);  // 00630DD4 push 0x0C
    c.edi = c.eax;  // 00630DD6 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00630DDE);  // 00630DD8 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00630DDE add esp, 0x18
    if (c.eax != 0) {  // 00630DE3 jz 0x00630DF7
        W32(c.eax, 0x7F5BA0u);  // 00630DE5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61C530u);  // 00630DEB mov dword ptr [eax+0x04], 0x61C530
        W32(c.eax + 0x8u, c.edi);  // 00630DF2 mov [eax+0x08], edi
        goto loc_00630DF9;  // 00630DF5 jmp 0x00630DF9
    }
    c.eax = 0u;  // 00630DF7 xor eax, eax
loc_00630DF9:
    Push(c, 0x0u);  // 00630DF9 push 0x00
    Push(c, c.eax);  // 00630DFB push eax
    Push(c, c.edi);  // 00630DFC push edi
    Push(c, 0x0u);  // 00630DFD push 0x00
    Push(c, 0x0u);  // 00630DFF push 0x00
    Push(c, 0x0u);  // 00630E01 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00630E09);  // 00630E03 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00630E09 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00630E0C lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 00630E10 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00630E19);  // 00630E14 call 0x0011D640
    Push(c, 0x82E058u);  // 00630E19 push 0x82E058
    CallAt(c, 0x006602B0, 0x00630E23);  // 00630E1E call 0x006602B0
    c.eax = R32(0x921F04u);  // 00630E23 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00630E28 add esp, 0x04
    if (c.eax != 0) {  // 00630E2D jz 0x00630E34
        c.edi = c.eax + 0x4u;  // 00630E2F lea edi, [eax+0x04]
        goto loc_00630E36;  // 00630E32 jmp 0x00630E36
    }
    c.edi = 0u;  // 00630E34 xor edi, edi
loc_00630E36:
    Push(c, c.ecx);  // 00630E36 push ecx
    W32(c.esp + 0xCu, c.esp);  // 00630E37 mov [esp+0x0C], esp
    c.eax = c.esp;  // 00630E3B mov eax, esp
    Push(c, c.ecx);  // 00630E3D push ecx
    c.ecx = c.esp;  // 00630E3E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00630E40 mov [esp+0x10], esp
    Push(c, 0x810828u);  // 00630E44 push 0x810828
    W32(c.eax, 0x1u);  // 00630E49 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00630E54);  // 00630E4F call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00630E54 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00630E59 push eax
    Push(c, c.ecx);  // 00630E5A push ecx
    W32(c.esp + 0x20u, c.esp);  // 00630E5B mov [esp+0x20], esp
    c.eax = c.esp;  // 00630E5F mov eax, esp
    Push(c, c.ecx);  // 00630E61 push ecx
    c.ecx = c.esp;  // 00630E62 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00630E64 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 00630E68 push 0x922E90
    W32(c.esp + 0x40u, 0x6u);  // 00630E6D mov dword ptr [esp+0x40], 0x06
    W32(c.eax, 0x3u);  // 00630E75 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x00630E80);  // 00630E7B call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 00630E80 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 00630E88 mov eax, 0x1770
    Push(c, c.eax);  // 00630E8D push eax
    Push(c, c.ecx);  // 00630E8E push ecx
    W32(c.esp + 0x30u, c.esp);  // 00630E8F mov [esp+0x30], esp
    c.eax = c.esp;  // 00630E93 mov eax, esp
    Push(c, c.ecx);  // 00630E95 push ecx
    c.ecx = c.esp;  // 00630E96 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00630E98 mov [esp+0x34], esp
    Push(c, 0x81133Cu);  // 00630E9C push 0x81133C
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 00630EA1 mov byte ptr [esp+0x4C], 0x07
    W32(c.eax, c.xmm[0].u[0]);  // 00630EA6 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00630EAF);  // 00630EAA call 0x0011EB50
    Push(c, c.ecx);  // 00630EAF push ecx
    c.ecx = c.esp;  // 00630EB0 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00630EB2 mov [esp+0x3C], esp
    Push(c, 0x7F4970u);  // 00630EB6 push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00630EBB mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x00630EC5);  // 00630EC0 call 0x0011EB50
    Push(c, c.ecx);  // 00630EC5 push ecx
    c.ecx = R32(c.edi);  // 00630EC6 mov ecx, [edi]
    c.eax = c.esp;  // 00630EC8 mov eax, esp
    c.edx = c.esp + 0x44u;  // 00630ECA lea edx, [esp+0x44]
    W32(c.esp + 0x40u, c.esp);  // 00630ECE mov [esp+0x40], esp
    Push(c, c.edx);  // 00630ED2 push edx
    W32(c.eax, c.ecx);  // 00630ED3 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 00630ED5 mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x00630EDE);  // 00630ED9 call 0x006397F0
    Push(c, 0x40000000u);  // 00630EDE push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00630EE8);  // 00630EE3 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00630EE8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00630EED add esp, 0x30
    if (c.eax != 0) {  // 00630EF2 jz 0x00630EF9
        c.edi = c.eax + 0x4u;  // 00630EF4 lea edi, [eax+0x04]
        goto loc_00630EFB;  // 00630EF7 jmp 0x00630EFB
    }
    c.edi = 0u;  // 00630EF9 xor edi, edi
loc_00630EFB:
    Push(c, c.ecx);  // 00630EFB push ecx
    W32(c.esp + 0x20u, c.esp);  // 00630EFC mov [esp+0x20], esp
    c.eax = c.esp;  // 00630F00 mov eax, esp
    Push(c, c.ecx);  // 00630F02 push ecx
    c.ecx = c.esp;  // 00630F03 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00630F05 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 00630F09 push 0x810828
    W32(c.eax, 0x1u);  // 00630F0E mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00630F19);  // 00630F14 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00630F19 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00630F1E push eax
    Push(c, c.ecx);  // 00630F1F push ecx
    W32(c.esp + 0x28u, c.esp);  // 00630F20 mov [esp+0x28], esp
    c.eax = c.esp;  // 00630F24 mov eax, esp
    Push(c, c.ecx);  // 00630F26 push ecx
    c.ecx = c.esp;  // 00630F27 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00630F29 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 00630F2D push 0x922E90
    W32(c.esp + 0x40u, 0x9u);  // 00630F32 mov dword ptr [esp+0x40], 0x09
    W32(c.eax, 0x4u);  // 00630F3A mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x00630F45);  // 00630F40 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 00630F45 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 00630F4D mov eax, 0x1770
    Push(c, c.eax);  // 00630F52 push eax
    Push(c, c.ecx);  // 00630F53 push ecx
    W32(c.esp + 0x30u, c.esp);  // 00630F54 mov [esp+0x30], esp
    c.eax = c.esp;  // 00630F58 mov eax, esp
    Push(c, c.ecx);  // 00630F5A push ecx
    c.ecx = c.esp;  // 00630F5B mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00630F5D mov [esp+0x34], esp
    Push(c, 0x811330u);  // 00630F61 push 0x811330
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 00630F66 mov byte ptr [esp+0x4C], 0x0A
    W32(c.eax, c.xmm[0].u[0]);  // 00630F6B movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00630F74);  // 00630F6F call 0x0011EB50
    Push(c, c.ecx);  // 00630F74 push ecx
    c.ecx = c.esp;  // 00630F75 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00630F77 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 00630F7B push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 00630F80 mov byte ptr [esp+0x50], 0x0B
    CallAt(c, 0x0011EB50, 0x00630F8A);  // 00630F85 call 0x0011EB50
    Push(c, c.ecx);  // 00630F8A push ecx
    c.ecx = R32(c.edi);  // 00630F8B mov ecx, [edi]
    c.eax = c.esp;  // 00630F8D mov eax, esp
    c.edx = c.esp + 0x30u;  // 00630F8F lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 00630F93 mov [esp+0x44], esp
    Push(c, c.edx);  // 00630F97 push edx
    W32(c.eax, c.ecx);  // 00630F98 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 00630F9A mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x00630FA3);  // 00630F9E call 0x006397F0
    Push(c, 0x41600000u);  // 00630FA3 push 0x41600000
    CallAt(c, 0x0011E4F0, 0x00630FAD);  // 00630FA8 call 0x0011E4F0
    Push(c, 0x8351BCu);  // 00630FAD push 0x8351BC
    CallAt(c, 0x006602B0, 0x00630FB7);  // 00630FB2 call 0x006602B0
    c.eax = R32(0x921F04u);  // 00630FB7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 00630FBC add esp, 0x34
    if (c.eax != 0) {  // 00630FC1 jz 0x00630FC8
        c.edi = c.eax + 0x4u;  // 00630FC3 lea edi, [eax+0x04]
        goto loc_00630FCA;  // 00630FC6 jmp 0x00630FCA
    }
    c.edi = 0u;  // 00630FC8 xor edi, edi
loc_00630FCA:
    Push(c, c.ecx);  // 00630FCA push ecx
    W32(c.esp + 0x20u, c.esp);  // 00630FCB mov [esp+0x20], esp
    c.eax = c.esp;  // 00630FCF mov eax, esp
    Push(c, c.ecx);  // 00630FD1 push ecx
    c.ecx = c.esp;  // 00630FD2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00630FD4 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 00630FD8 push 0x810828
    W32(c.eax, 0x1u);  // 00630FDD mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00630FE8);  // 00630FE3 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00630FE8 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00630FED push eax
    Push(c, c.ecx);  // 00630FEE push ecx
    W32(c.esp + 0x28u, c.esp);  // 00630FEF mov [esp+0x28], esp
    c.eax = c.esp;  // 00630FF3 mov eax, esp
    Push(c, c.ecx);  // 00630FF5 push ecx
    c.ecx = c.esp;  // 00630FF6 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00630FF8 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 00630FFC push 0x922E90
    W32(c.esp + 0x40u, 0xCu);  // 00631001 mov dword ptr [esp+0x40], 0x0C
    W32(c.eax, 0x3u);  // 00631009 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x00631014);  // 0063100F call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 00631014 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 0063101C mov eax, 0x1770
    Push(c, c.eax);  // 00631021 push eax
    Push(c, c.ecx);  // 00631022 push ecx
    W32(c.esp + 0x30u, c.esp);  // 00631023 mov [esp+0x30], esp
    c.eax = c.esp;  // 00631027 mov eax, esp
    Push(c, c.ecx);  // 00631029 push ecx
    c.ecx = c.esp;  // 0063102A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063102C mov [esp+0x34], esp
    Push(c, 0x811324u);  // 00631030 push 0x811324
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 00631035 mov byte ptr [esp+0x4C], 0x0D
    W32(c.eax, c.xmm[0].u[0]);  // 0063103A movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00631043);  // 0063103E call 0x0011EB50
    Push(c, c.ecx);  // 00631043 push ecx
    c.ecx = c.esp;  // 00631044 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00631046 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 0063104A push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0xEu));  // 0063104F mov byte ptr [esp+0x50], 0x0E
    CallAt(c, 0x0011EB50, 0x00631059);  // 00631054 call 0x0011EB50
    Push(c, c.ecx);  // 00631059 push ecx
    c.ecx = R32(c.edi);  // 0063105A mov ecx, [edi]
    c.eax = c.esp;  // 0063105C mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063105E lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 00631062 mov [esp+0x44], esp
    Push(c, c.edx);  // 00631066 push edx
    W32(c.eax, c.ecx);  // 00631067 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 00631069 mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x00631072);  // 0063106D call 0x006397F0
    Push(c, 0x40000000u);  // 00631072 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0063107C);  // 00631077 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063107C mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00631081 add esp, 0x30
    if (c.eax != 0) {  // 00631086 jz 0x0063108D
        c.edi = c.eax + 0x4u;  // 00631088 lea edi, [eax+0x04]
        goto loc_0063108F;  // 0063108B jmp 0x0063108F
    }
    c.edi = 0u;  // 0063108D xor edi, edi
loc_0063108F:
    Push(c, c.ecx);  // 0063108F push ecx
    W32(c.esp + 0x20u, c.esp);  // 00631090 mov [esp+0x20], esp
    c.eax = c.esp;  // 00631094 mov eax, esp
    Push(c, c.ecx);  // 00631096 push ecx
    c.ecx = c.esp;  // 00631097 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00631099 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 0063109D push 0x810828
    W32(c.eax, 0x1u);  // 006310A2 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006310AD);  // 006310A8 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006310AD mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006310B2 push eax
    Push(c, c.ecx);  // 006310B3 push ecx
    W32(c.esp + 0x28u, c.esp);  // 006310B4 mov [esp+0x28], esp
    c.eax = c.esp;  // 006310B8 mov eax, esp
    Push(c, c.ecx);  // 006310BA push ecx
    c.ecx = c.esp;  // 006310BB mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006310BD mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 006310C1 push 0x922E90
    W32(c.esp + 0x40u, 0xFu);  // 006310C6 mov dword ptr [esp+0x40], 0x0F
    W32(c.eax, 0x4u);  // 006310CE mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x006310D9);  // 006310D4 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 006310D9 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 006310E1 mov eax, 0x1770
    Push(c, c.eax);  // 006310E6 push eax
    Push(c, c.ecx);  // 006310E7 push ecx
    W32(c.esp + 0x30u, c.esp);  // 006310E8 mov [esp+0x30], esp
    c.eax = c.esp;  // 006310EC mov eax, esp
    Push(c, c.ecx);  // 006310EE push ecx
    c.ecx = c.esp;  // 006310EF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006310F1 mov [esp+0x34], esp
    Push(c, 0x811318u);  // 006310F5 push 0x811318
    W8(c.esp + 0x4Cu, uint8_t(0x10u));  // 006310FA mov byte ptr [esp+0x4C], 0x10
    W32(c.eax, c.xmm[0].u[0]);  // 006310FF movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00631108);  // 00631103 call 0x0011EB50
    Push(c, c.ecx);  // 00631108 push ecx
    c.ecx = c.esp;  // 00631109 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063110B mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 0063110F push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x11u));  // 00631114 mov byte ptr [esp+0x50], 0x11
    CallAt(c, 0x0011EB50, 0x0063111E);  // 00631119 call 0x0011EB50
    Push(c, c.ecx);  // 0063111E push ecx
    c.ecx = R32(c.edi);  // 0063111F mov ecx, [edi]
    c.eax = c.esp;  // 00631121 mov eax, esp
    c.edx = c.esp + 0x30u;  // 00631123 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 00631127 mov [esp+0x44], esp
    Push(c, c.edx);  // 0063112B push edx
    W32(c.eax, c.ecx);  // 0063112C mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 0063112E mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x00631137);  // 00631132 call 0x006397F0
    Push(c, 0x41400000u);  // 00631137 push 0x41400000
    CallAt(c, 0x0011E4F0, 0x00631141);  // 0063113C call 0x0011E4F0
    Push(c, 0x8398E0u);  // 00631141 push 0x8398E0
    CallAt(c, 0x006602B0, 0x0063114B);  // 00631146 call 0x006602B0
    c.eax = R32(0x921F04u);  // 0063114B mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 00631150 add esp, 0x34
    if (c.eax != 0) {  // 00631155 jz 0x0063115C
        c.edi = c.eax + 0x4u;  // 00631157 lea edi, [eax+0x04]
        goto loc_0063115E;  // 0063115A jmp 0x0063115E
    }
    c.edi = 0u;  // 0063115C xor edi, edi
loc_0063115E:
    Push(c, c.ecx);  // 0063115E push ecx
    W32(c.esp + 0x20u, c.esp);  // 0063115F mov [esp+0x20], esp
    c.eax = c.esp;  // 00631163 mov eax, esp
    Push(c, c.ecx);  // 00631165 push ecx
    c.ecx = c.esp;  // 00631166 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00631168 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 0063116C push 0x810828
    W32(c.eax, 0x1u);  // 00631171 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063117C);  // 00631177 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063117C mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00631181 push eax
    Push(c, c.ecx);  // 00631182 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00631183 mov [esp+0x28], esp
    c.eax = c.esp;  // 00631187 mov eax, esp
    Push(c, c.ecx);  // 00631189 push ecx
    c.ecx = c.esp;  // 0063118A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063118C mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 00631190 push 0x922E90
    W32(c.esp + 0x40u, 0x12u);  // 00631195 mov dword ptr [esp+0x40], 0x12
    W32(c.eax, 0x3u);  // 0063119D mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x006311A8);  // 006311A3 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ECD0u));  // 006311A8 movss xmm0, dword ptr [0x0083ECD0]
    c.eax = 0x1770u;  // 006311B0 mov eax, 0x1770
    Push(c, c.eax);  // 006311B5 push eax
    Push(c, c.ecx);  // 006311B6 push ecx
    W32(c.esp + 0x30u, c.esp);  // 006311B7 mov [esp+0x30], esp
    c.eax = c.esp;  // 006311BB mov eax, esp
    Push(c, c.ecx);  // 006311BD push ecx
    c.ecx = c.esp;  // 006311BE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006311C0 mov [esp+0x34], esp
    Push(c, 0x81130Cu);  // 006311C4 push 0x81130C
    W8(c.esp + 0x4Cu, uint8_t(0x13u));  // 006311C9 mov byte ptr [esp+0x4C], 0x13
    W32(c.eax, c.xmm[0].u[0]);  // 006311CE movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x006311D7);  // 006311D2 call 0x0011EB50
    Push(c, c.ecx);  // 006311D7 push ecx
    c.ecx = c.esp;  // 006311D8 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006311DA mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 006311DE push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x14u));  // 006311E3 mov byte ptr [esp+0x50], 0x14
    CallAt(c, 0x0011EB50, 0x006311ED);  // 006311E8 call 0x0011EB50
    Push(c, c.ecx);  // 006311ED push ecx
    c.ecx = R32(c.edi);  // 006311EE mov ecx, [edi]
    c.eax = c.esp;  // 006311F0 mov eax, esp
    c.edx = c.esp + 0x30u;  // 006311F2 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 006311F6 mov [esp+0x44], esp
    Push(c, c.edx);  // 006311FA push edx
    W32(c.eax, c.ecx);  // 006311FB mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 006311FD mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x00631206);  // 00631201 call 0x006397F0
    Push(c, 0x40800000u);  // 00631206 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00631210);  // 0063120B call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00631210 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00631215 add esp, 0x30
    if (c.eax != 0) {  // 0063121A jz 0x00631221
        c.edi = c.eax + 0x4u;  // 0063121C lea edi, [eax+0x04]
        goto loc_00631223;  // 0063121F jmp 0x00631223
    }
    c.edi = 0u;  // 00631221 xor edi, edi
loc_00631223:
    Push(c, c.ecx);  // 00631223 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00631224 mov [esp+0x20], esp
    c.eax = c.esp;  // 00631228 mov eax, esp
    Push(c, c.ecx);  // 0063122A push ecx
    c.ecx = c.esp;  // 0063122B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0063122D mov [esp+0x24], esp
    Push(c, 0x810828u);  // 00631231 push 0x810828
    W32(c.eax, 0x1u);  // 00631236 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00631241);  // 0063123C call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00631241 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00631246 push eax
    Push(c, c.ecx);  // 00631247 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00631248 mov [esp+0x28], esp
    c.eax = c.esp;  // 0063124C mov eax, esp
    Push(c, c.ecx);  // 0063124E push ecx
    c.ecx = c.esp;  // 0063124F mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00631251 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 00631255 push 0x922E90
    W32(c.esp + 0x40u, 0x15u);  // 0063125A mov dword ptr [esp+0x40], 0x15
    W32(c.eax, 0x4u);  // 00631262 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x0063126D);  // 00631268 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ECD0u));  // 0063126D movss xmm0, dword ptr [0x0083ECD0]
    c.eax = 0x1770u;  // 00631275 mov eax, 0x1770
    Push(c, c.eax);  // 0063127A push eax
    Push(c, c.ecx);  // 0063127B push ecx
    W32(c.esp + 0x30u, c.esp);  // 0063127C mov [esp+0x30], esp
    c.eax = c.esp;  // 00631280 mov eax, esp
    Push(c, c.ecx);  // 00631282 push ecx
    c.ecx = c.esp;  // 00631283 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00631285 mov [esp+0x34], esp
    Push(c, 0x811300u);  // 00631289 push 0x811300
    W8(c.esp + 0x4Cu, uint8_t(0x16u));  // 0063128E mov byte ptr [esp+0x4C], 0x16
    W32(c.eax, c.xmm[0].u[0]);  // 00631293 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063129C);  // 00631297 call 0x0011EB50
    Push(c, c.ecx);  // 0063129C push ecx
    c.ecx = c.esp;  // 0063129D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063129F mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 006312A3 push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x17u));  // 006312A8 mov byte ptr [esp+0x50], 0x17
    CallAt(c, 0x0011EB50, 0x006312B2);  // 006312AD call 0x0011EB50
    Push(c, c.ecx);  // 006312B2 push ecx
    c.ecx = R32(c.edi);  // 006312B3 mov ecx, [edi]
    c.eax = c.esp;  // 006312B5 mov eax, esp
    c.edx = c.esp + 0x30u;  // 006312B7 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 006312BB mov [esp+0x44], esp
    Push(c, c.edx);  // 006312BF push edx
    W32(c.eax, c.ecx);  // 006312C0 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 006312C2 mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x006312CB);  // 006312C6 call 0x006397F0
    Push(c, 0x41600000u);  // 006312CB push 0x41600000
    CallAt(c, 0x0011E4F0, 0x006312D5);  // 006312D0 call 0x0011E4F0
    Push(c, 0x83B5E0u);  // 006312D5 push 0x83B5E0
    CallAt(c, 0x006602B0, 0x006312DF);  // 006312DA call 0x006602B0
    c.eax = R32(0x921F04u);  // 006312DF mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 006312E4 add esp, 0x34
    if (c.eax != 0) {  // 006312E9 jz 0x006312F0
        c.edi = c.eax + 0x4u;  // 006312EB lea edi, [eax+0x04]
        goto loc_006312F2;  // 006312EE jmp 0x006312F2
    }
    c.edi = 0u;  // 006312F0 xor edi, edi
loc_006312F2:
    Push(c, c.ecx);  // 006312F2 push ecx
    W32(c.esp + 0x20u, c.esp);  // 006312F3 mov [esp+0x20], esp
    c.eax = c.esp;  // 006312F7 mov eax, esp
    Push(c, c.ecx);  // 006312F9 push ecx
    c.ecx = c.esp;  // 006312FA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006312FC mov [esp+0x24], esp
    Push(c, 0x810828u);  // 00631300 push 0x810828
    W32(c.eax, 0x1u);  // 00631305 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00631310);  // 0063130B call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00631310 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00631315 push eax
    Push(c, c.ecx);  // 00631316 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00631317 mov [esp+0x28], esp
    c.eax = c.esp;  // 0063131B mov eax, esp
    Push(c, c.ecx);  // 0063131D push ecx
    c.ecx = c.esp;  // 0063131E mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00631320 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 00631324 push 0x922E90
    W32(c.esp + 0x40u, 0x18u);  // 00631329 mov dword ptr [esp+0x40], 0x18
    W32(c.eax, 0x3u);  // 00631331 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x0063133C);  // 00631337 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 0063133C movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 00631344 mov eax, 0x1770
    Push(c, c.eax);  // 00631349 push eax
    Push(c, c.ecx);  // 0063134A push ecx
    W32(c.esp + 0x30u, c.esp);  // 0063134B mov [esp+0x30], esp
    c.eax = c.esp;  // 0063134F mov eax, esp
    Push(c, c.ecx);  // 00631351 push ecx
    c.ecx = c.esp;  // 00631352 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00631354 mov [esp+0x34], esp
    Push(c, 0x8112F4u);  // 00631358 push 0x8112F4
    W8(c.esp + 0x4Cu, uint8_t(0x19u));  // 0063135D mov byte ptr [esp+0x4C], 0x19
    W32(c.eax, c.xmm[0].u[0]);  // 00631362 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063136B);  // 00631366 call 0x0011EB50
    Push(c, c.ecx);  // 0063136B push ecx
    c.ecx = c.esp;  // 0063136C mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063136E mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 00631372 push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x1Au));  // 00631377 mov byte ptr [esp+0x50], 0x1A
    CallAt(c, 0x0011EB50, 0x00631381);  // 0063137C call 0x0011EB50
    Push(c, c.ecx);  // 00631381 push ecx
    c.ecx = R32(c.edi);  // 00631382 mov ecx, [edi]
    c.eax = c.esp;  // 00631384 mov eax, esp
    c.edx = c.esp + 0x30u;  // 00631386 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 0063138A mov [esp+0x44], esp
    Push(c, c.edx);  // 0063138E push edx
    W32(c.eax, c.ecx);  // 0063138F mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 00631391 mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x0063139A);  // 00631395 call 0x006397F0
    Push(c, 0x40800000u);  // 0063139A push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006313A4);  // 0063139F call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006313A4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 006313A9 add esp, 0x30
    if (c.eax != 0) {  // 006313AE jz 0x006313B5
        c.edi = c.eax + 0x4u;  // 006313B0 lea edi, [eax+0x04]
        goto loc_006313B7;  // 006313B3 jmp 0x006313B7
    }
    c.edi = 0u;  // 006313B5 xor edi, edi
loc_006313B7:
    Push(c, c.ecx);  // 006313B7 push ecx
    W32(c.esp + 0x20u, c.esp);  // 006313B8 mov [esp+0x20], esp
    c.eax = c.esp;  // 006313BC mov eax, esp
    Push(c, c.ecx);  // 006313BE push ecx
    c.ecx = c.esp;  // 006313BF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006313C1 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 006313C5 push 0x810828
    W32(c.eax, 0x1u);  // 006313CA mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006313D5);  // 006313D0 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006313D5 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006313DA push eax
    Push(c, c.ecx);  // 006313DB push ecx
    W32(c.esp + 0x28u, c.esp);  // 006313DC mov [esp+0x28], esp
    c.eax = c.esp;  // 006313E0 mov eax, esp
    Push(c, c.ecx);  // 006313E2 push ecx
    c.ecx = c.esp;  // 006313E3 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006313E5 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 006313E9 push 0x922E90
    W32(c.esp + 0x40u, 0x1Bu);  // 006313EE mov dword ptr [esp+0x40], 0x1B
    W32(c.eax, 0x4u);  // 006313F6 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x00631401);  // 006313FC call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 00631401 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 00631409 mov eax, 0x1770
    Push(c, c.eax);  // 0063140E push eax
    Push(c, c.ecx);  // 0063140F push ecx
    W32(c.esp + 0x30u, c.esp);  // 00631410 mov [esp+0x30], esp
    c.eax = c.esp;  // 00631414 mov eax, esp
    Push(c, c.ecx);  // 00631416 push ecx
    c.ecx = c.esp;  // 00631417 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00631419 mov [esp+0x34], esp
    Push(c, 0x8112E8u);  // 0063141D push 0x8112E8
    W8(c.esp + 0x4Cu, uint8_t(0x1Cu));  // 00631422 mov byte ptr [esp+0x4C], 0x1C
    W32(c.eax, c.xmm[0].u[0]);  // 00631427 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00631430);  // 0063142B call 0x0011EB50
    Push(c, c.ecx);  // 00631430 push ecx
    c.ecx = c.esp;  // 00631431 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00631433 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 00631437 push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x1Du));  // 0063143C mov byte ptr [esp+0x50], 0x1D
    CallAt(c, 0x0011EB50, 0x00631446);  // 00631441 call 0x0011EB50
    Push(c, c.ecx);  // 00631446 push ecx
    c.ecx = R32(c.edi);  // 00631447 mov ecx, [edi]
    c.eax = c.esp;  // 00631449 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063144B lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 0063144F mov [esp+0x44], esp
    Push(c, c.edx);  // 00631453 push edx
    W32(c.eax, c.ecx);  // 00631454 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 00631456 mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x0063145F);  // 0063145A call 0x006397F0
    Push(c, 0x40800000u);  // 0063145F push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00631469);  // 00631464 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00631469 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0063146E add esp, 0x30
    if (c.eax != 0) {  // 00631473 jz 0x0063147A
        c.edi = c.eax + 0x4u;  // 00631475 lea edi, [eax+0x04]
        goto loc_0063147C;  // 00631478 jmp 0x0063147C
    }
    c.edi = 0u;  // 0063147A xor edi, edi
loc_0063147C:
    Push(c, c.ecx);  // 0063147C push ecx
    W32(c.esp + 0x20u, c.esp);  // 0063147D mov [esp+0x20], esp
    c.eax = c.esp;  // 00631481 mov eax, esp
    Push(c, c.ecx);  // 00631483 push ecx
    c.ecx = c.esp;  // 00631484 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00631486 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 0063148A push 0x810828
    W32(c.eax, 0x1u);  // 0063148F mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063149A);  // 00631495 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063149A mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063149F push eax
    Push(c, c.ecx);  // 006314A0 push ecx
    W32(c.esp + 0x28u, c.esp);  // 006314A1 mov [esp+0x28], esp
    c.eax = c.esp;  // 006314A5 mov eax, esp
    Push(c, c.ecx);  // 006314A7 push ecx
    c.ecx = c.esp;  // 006314A8 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006314AA mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 006314AE push 0x922E90
    W32(c.esp + 0x40u, 0x1Eu);  // 006314B3 mov dword ptr [esp+0x40], 0x1E
    W32(c.eax, 0x5u);  // 006314BB mov dword ptr [eax], 0x05
    CallAt(c, 0x0011D5E0, 0x006314C6);  // 006314C1 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 006314C6 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 006314CE mov eax, 0x1770
    Push(c, c.eax);  // 006314D3 push eax
    Push(c, c.ecx);  // 006314D4 push ecx
    W32(c.esp + 0x30u, c.esp);  // 006314D5 mov [esp+0x30], esp
    c.eax = c.esp;  // 006314D9 mov eax, esp
    Push(c, c.ecx);  // 006314DB push ecx
    c.ecx = c.esp;  // 006314DC mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006314DE mov [esp+0x34], esp
    Push(c, 0x8112DCu);  // 006314E2 push 0x8112DC
    W8(c.esp + 0x4Cu, uint8_t(0x1Fu));  // 006314E7 mov byte ptr [esp+0x4C], 0x1F
    W32(c.eax, c.xmm[0].u[0]);  // 006314EC movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x006314F5);  // 006314F0 call 0x0011EB50
    Push(c, c.ecx);  // 006314F5 push ecx
    c.ecx = c.esp;  // 006314F6 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006314F8 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 006314FC push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x20u));  // 00631501 mov byte ptr [esp+0x50], 0x20
    CallAt(c, 0x0011EB50, 0x0063150B);  // 00631506 call 0x0011EB50
    Push(c, c.ecx);  // 0063150B push ecx
    c.ecx = R32(c.edi);  // 0063150C mov ecx, [edi]
    c.eax = c.esp;  // 0063150E mov eax, esp
    c.edx = c.esp + 0x30u;  // 00631510 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 00631514 mov [esp+0x44], esp
    Push(c, c.edx);  // 00631518 push edx
    W32(c.eax, c.ecx);  // 00631519 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 0063151B mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x00631524);  // 0063151F call 0x006397F0
    Push(c, 0x41700000u);  // 00631524 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0063152E);  // 00631529 call 0x0011E4F0
    Push(c, 0x8112D8u);  // 0063152E push 0x8112D8
    CallAt(c, 0x006602B0, 0x00631538);  // 00631533 call 0x006602B0
    c.eax = R32(0x921F04u);  // 00631538 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 0063153D add esp, 0x34
    if (c.eax != 0) {  // 00631542 jz 0x00631549
        c.edi = c.eax + 0x4u;  // 00631544 lea edi, [eax+0x04]
        goto loc_0063154B;  // 00631547 jmp 0x0063154B
    }
    c.edi = 0u;  // 00631549 xor edi, edi
loc_0063154B:
    Push(c, c.ecx);  // 0063154B push ecx
    W32(c.esp + 0x20u, c.esp);  // 0063154C mov [esp+0x20], esp
    c.eax = c.esp;  // 00631550 mov eax, esp
    Push(c, c.ecx);  // 00631552 push ecx
    c.ecx = c.esp;  // 00631553 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00631555 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 00631559 push 0x810828
    W32(c.eax, 0x1u);  // 0063155E mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00631569);  // 00631564 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00631569 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063156E push eax
    Push(c, c.ecx);  // 0063156F push ecx
    W32(c.esp + 0x28u, c.esp);  // 00631570 mov [esp+0x28], esp
    c.eax = c.esp;  // 00631574 mov eax, esp
    Push(c, c.ecx);  // 00631576 push ecx
    c.ecx = c.esp;  // 00631577 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00631579 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0063157D push 0x922E90
    W32(c.esp + 0x40u, 0x21u);  // 00631582 mov dword ptr [esp+0x40], 0x21
    W32(c.eax, 0x3u);  // 0063158A mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x00631595);  // 00631590 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB00u));  // 00631595 movss xmm0, dword ptr [0x0083EB00]
    c.eax = 0x1770u;  // 0063159D mov eax, 0x1770
    Push(c, c.eax);  // 006315A2 push eax
    Push(c, c.ecx);  // 006315A3 push ecx
    W32(c.esp + 0x30u, c.esp);  // 006315A4 mov [esp+0x30], esp
    c.eax = c.esp;  // 006315A8 mov eax, esp
    Push(c, c.ecx);  // 006315AA push ecx
    c.ecx = c.esp;  // 006315AB mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006315AD mov [esp+0x34], esp
    Push(c, 0x8112CCu);  // 006315B1 push 0x8112CC
    W8(c.esp + 0x4Cu, uint8_t(0x22u));  // 006315B6 mov byte ptr [esp+0x4C], 0x22
    W32(c.eax, c.xmm[0].u[0]);  // 006315BB movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x006315C4);  // 006315BF call 0x0011EB50
    Push(c, c.ecx);  // 006315C4 push ecx
    c.ecx = c.esp;  // 006315C5 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006315C7 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 006315CB push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x23u));  // 006315D0 mov byte ptr [esp+0x50], 0x23
    CallAt(c, 0x0011EB50, 0x006315DA);  // 006315D5 call 0x0011EB50
    Push(c, c.ecx);  // 006315DA push ecx
    c.ecx = R32(c.edi);  // 006315DB mov ecx, [edi]
    c.eax = c.esp;  // 006315DD mov eax, esp
    c.edx = c.esp + 0x30u;  // 006315DF lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 006315E3 mov [esp+0x44], esp
    Push(c, c.edx);  // 006315E7 push edx
    W32(c.eax, c.ecx);  // 006315E8 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 006315EA mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x006315F3);  // 006315EE call 0x006397F0
    c.eax = R32(0x921F04u);  // 006315F3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 006315F8 add esp, 0x2C
    if (c.eax != 0) {  // 006315FD jz 0x00631604
        c.edi = c.eax + 0x4u;  // 006315FF lea edi, [eax+0x04]
        goto loc_00631606;  // 00631602 jmp 0x00631606
    }
    c.edi = 0u;  // 00631604 xor edi, edi
loc_00631606:
    Push(c, c.ecx);  // 00631606 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00631607 mov [esp+0x20], esp
    c.eax = c.esp;  // 0063160B mov eax, esp
    Push(c, c.ecx);  // 0063160D push ecx
    c.ecx = c.esp;  // 0063160E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00631610 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 00631614 push 0x810828
    W32(c.eax, 0x1u);  // 00631619 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00631624);  // 0063161F call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00631624 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00631629 push eax
    Push(c, c.ecx);  // 0063162A push ecx
    W32(c.esp + 0x28u, c.esp);  // 0063162B mov [esp+0x28], esp
    c.eax = c.esp;  // 0063162F mov eax, esp
    Push(c, c.ecx);  // 00631631 push ecx
    c.ecx = c.esp;  // 00631632 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00631634 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 00631638 push 0x922E90
    W32(c.esp + 0x40u, 0x24u);  // 0063163D mov dword ptr [esp+0x40], 0x24
    W32(c.eax, 0x4u);  // 00631645 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x00631650);  // 0063164B call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB00u));  // 00631650 movss xmm0, dword ptr [0x0083EB00]
    c.eax = 0x1770u;  // 00631658 mov eax, 0x1770
    Push(c, c.eax);  // 0063165D push eax
    Push(c, c.ecx);  // 0063165E push ecx
    W32(c.esp + 0x30u, c.esp);  // 0063165F mov [esp+0x30], esp
    c.eax = c.esp;  // 00631663 mov eax, esp
    Push(c, c.ecx);  // 00631665 push ecx
    c.ecx = c.esp;  // 00631666 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00631668 mov [esp+0x34], esp
    Push(c, 0x8112C0u);  // 0063166C push 0x8112C0
    W8(c.esp + 0x4Cu, uint8_t(0x25u));  // 00631671 mov byte ptr [esp+0x4C], 0x25
    W32(c.eax, c.xmm[0].u[0]);  // 00631676 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063167F);  // 0063167A call 0x0011EB50
    Push(c, c.ecx);  // 0063167F push ecx
    c.ecx = c.esp;  // 00631680 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00631682 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 00631686 push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x26u));  // 0063168B mov byte ptr [esp+0x50], 0x26
    CallAt(c, 0x0011EB50, 0x00631695);  // 00631690 call 0x0011EB50
    Push(c, c.ecx);  // 00631695 push ecx
    c.ecx = R32(c.edi);  // 00631696 mov ecx, [edi]
    c.eax = c.esp;  // 00631698 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063169A lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 0063169E mov [esp+0x44], esp
    Push(c, c.edx);  // 006316A2 push edx
    W32(c.eax, c.ecx);  // 006316A3 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 006316A5 mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x006316AE);  // 006316A9 call 0x006397F0
    Push(c, 0x40A00000u);  // 006316AE push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006316B8);  // 006316B3 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006316B8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 006316BD add esp, 0x30
    if (c.eax != 0) {  // 006316C2 jz 0x006316C9
        c.edi = c.eax + 0x4u;  // 006316C4 lea edi, [eax+0x04]
        goto loc_006316CB;  // 006316C7 jmp 0x006316CB
    }
    c.edi = 0u;  // 006316C9 xor edi, edi
loc_006316CB:
    Push(c, c.ecx);  // 006316CB push ecx
    W32(c.esp + 0x20u, c.esp);  // 006316CC mov [esp+0x20], esp
    c.eax = c.esp;  // 006316D0 mov eax, esp
    Push(c, c.ecx);  // 006316D2 push ecx
    c.ecx = c.esp;  // 006316D3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006316D5 mov [esp+0x24], esp
    Push(c, 0x810828u);  // 006316D9 push 0x810828
    W32(c.eax, 0x1u);  // 006316DE mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006316E9);  // 006316E4 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006316E9 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006316EE push eax
    Push(c, c.ecx);  // 006316EF push ecx
    W32(c.esp + 0x28u, c.esp);  // 006316F0 mov [esp+0x28], esp
    c.eax = c.esp;  // 006316F4 mov eax, esp
    Push(c, c.ecx);  // 006316F6 push ecx
    c.ecx = c.esp;  // 006316F7 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006316F9 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 006316FD push 0x922E90
    W32(c.esp + 0x40u, 0x27u);  // 00631702 mov dword ptr [esp+0x40], 0x27
    W32(c.eax, 0x5u);  // 0063170A mov dword ptr [eax], 0x05
    CallAt(c, 0x0011D5E0, 0x00631715);  // 00631710 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB00u));  // 00631715 movss xmm0, dword ptr [0x0083EB00]
    c.eax = 0x1770u;  // 0063171D mov eax, 0x1770
    Push(c, c.eax);  // 00631722 push eax
    Push(c, c.ecx);  // 00631723 push ecx
    W32(c.esp + 0x30u, c.esp);  // 00631724 mov [esp+0x30], esp
    c.eax = c.esp;  // 00631728 mov eax, esp
    Push(c, c.ecx);  // 0063172A push ecx
    c.ecx = c.esp;  // 0063172B mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063172D mov [esp+0x34], esp
    Push(c, 0x8112C0u);  // 00631731 push 0x8112C0
    W8(c.esp + 0x4Cu, uint8_t(0x28u));  // 00631736 mov byte ptr [esp+0x4C], 0x28
    W32(c.eax, c.xmm[0].u[0]);  // 0063173B movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00631744);  // 0063173F call 0x0011EB50
    Push(c, c.ecx);  // 00631744 push ecx
    c.ecx = c.esp;  // 00631745 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00631747 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 0063174B push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x29u));  // 00631750 mov byte ptr [esp+0x50], 0x29
    CallAt(c, 0x0011EB50, 0x0063175A);  // 00631755 call 0x0011EB50
    Push(c, c.ecx);  // 0063175A push ecx
    c.ecx = R32(c.edi);  // 0063175B mov ecx, [edi]
    c.eax = c.esp;  // 0063175D mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063175F lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 00631763 mov [esp+0x44], esp
    Push(c, c.edx);  // 00631767 push edx
    W32(c.eax, c.ecx);  // 00631768 mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 0063176A mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x00631773);  // 0063176E call 0x006397F0
    Push(c, 0x40A00000u);  // 00631773 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063177D);  // 00631778 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063177D mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00631782 add esp, 0x30
    if (c.eax != 0) {  // 00631787 jz 0x0063178E
        c.edi = c.eax + 0x4u;  // 00631789 lea edi, [eax+0x04]
        goto loc_00631790;  // 0063178C jmp 0x00631790
    }
    c.edi = 0u;  // 0063178E xor edi, edi
loc_00631790:
    Push(c, c.ecx);  // 00631790 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00631791 mov [esp+0x20], esp
    c.eax = c.esp;  // 00631795 mov eax, esp
    Push(c, c.ecx);  // 00631797 push ecx
    c.ecx = c.esp;  // 00631798 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0063179A mov [esp+0x24], esp
    Push(c, 0x810828u);  // 0063179E push 0x810828
    W32(c.eax, 0x1u);  // 006317A3 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006317AE);  // 006317A9 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006317AE mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006317B3 push eax
    Push(c, c.ecx);  // 006317B4 push ecx
    W32(c.esp + 0x28u, c.esp);  // 006317B5 mov [esp+0x28], esp
    c.eax = c.esp;  // 006317B9 mov eax, esp
    Push(c, c.ecx);  // 006317BB push ecx
    c.ecx = c.esp;  // 006317BC mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006317BE mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 006317C2 push 0x922E90
    W32(c.esp + 0x40u, 0x2Au);  // 006317C7 mov dword ptr [esp+0x40], 0x2A
    W32(c.eax, 0x6u);  // 006317CF mov dword ptr [eax], 0x06
    CallAt(c, 0x0011D5E0, 0x006317DA);  // 006317D5 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB00u));  // 006317DA movss xmm0, dword ptr [0x0083EB00]
    c.eax = 0x1770u;  // 006317E2 mov eax, 0x1770
    Push(c, c.eax);  // 006317E7 push eax
    Push(c, c.ecx);  // 006317E8 push ecx
    W32(c.esp + 0x30u, c.esp);  // 006317E9 mov [esp+0x30], esp
    c.eax = c.esp;  // 006317ED mov eax, esp
    Push(c, c.ecx);  // 006317EF push ecx
    c.ecx = c.esp;  // 006317F0 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006317F2 mov [esp+0x34], esp
    Push(c, 0x8112B4u);  // 006317F6 push 0x8112B4
    W8(c.esp + 0x4Cu, uint8_t(0x2Bu));  // 006317FB mov byte ptr [esp+0x4C], 0x2B
    W32(c.eax, c.xmm[0].u[0]);  // 00631800 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00631809);  // 00631804 call 0x0011EB50
    Push(c, c.ecx);  // 00631809 push ecx
    c.ecx = c.esp;  // 0063180A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063180C mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 00631810 push 0x7F4970
    W8(c.esp + 0x50u, uint8_t(0x2Cu));  // 00631815 mov byte ptr [esp+0x50], 0x2C
    CallAt(c, 0x0011EB50, 0x0063181F);  // 0063181A call 0x0011EB50
    Push(c, c.ecx);  // 0063181F push ecx
    c.ecx = R32(c.edi);  // 00631820 mov ecx, [edi]
    c.eax = c.esp;  // 00631822 mov eax, esp
    c.edx = c.esp + 0x30u;  // 00631824 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 00631828 mov [esp+0x44], esp
    Push(c, c.edx);  // 0063182C push edx
    W32(c.eax, c.ecx);  // 0063182D mov [eax], ecx
    W32(c.esp + 0x54u, c.esi);  // 0063182F mov [esp+0x54], esi
    CallAt(c, 0x006397F0, 0x00631838);  // 00631833 call 0x006397F0
    Push(c, 0x41C80000u);  // 00631838 push 0x41C80000
    CallAt(c, 0x0011E4F0, 0x00631842);  // 0063183D call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00631842 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00631847 add esp, 0x30
    if (c.eax != 0) {  // 0063184C jz 0x00631853
        c.eax = c.eax + 0x4u;  // 0063184E add eax, 0x04
        goto loc_00631855;  // 00631851 jmp 0x00631855
    }
    c.eax = 0u;  // 00631853 xor eax, eax
loc_00631855:
    c.eax = R32(c.eax);  // 00631855 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00631857 push 0xD52CC6B7
    Push(c, c.eax);  // 0063185C push eax
    CallAt(c, R32(0x9221A4u), 0x00631863);  // 0063185D call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00631863 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00631868 add esp, 0x08
    if (c.eax != 0) {  // 0063186D jz 0x00631874
        c.eax = c.eax + 0x4u;  // 0063186F add eax, 0x04
        goto loc_00631876;  // 00631872 jmp 0x00631876
    }
    c.eax = 0u;  // 00631874 xor eax, eax
loc_00631876:
    c.eax = R32(c.eax);  // 00631876 mov eax, [eax]
    Push(c, 0x9CB8657Au);  // 00631878 push 0x9CB8657A
    Push(c, c.eax);  // 0063187D push eax
    CallAt(c, R32(0x9221A4u), 0x00631884);  // 0063187E call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00631884 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00631889 add esp, 0x08
    if (c.eax != 0) {  // 0063188E jz 0x00631895
        c.eax = c.eax + 0x4u;  // 00631890 add eax, 0x04
        goto loc_00631897;  // 00631893 jmp 0x00631897
    }
    c.eax = 0u;  // 00631895 xor eax, eax
loc_00631897:
    c.eax = R32(c.eax);  // 00631897 mov eax, [eax]
    Push(c, 0x96276247u);  // 00631899 push 0x96276247
    Push(c, c.eax);  // 0063189E push eax
    CallAt(c, R32(0x9221A4u), 0x006318A5);  // 0063189F call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006318A5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006318AA add esp, 0x08
    if (c.eax != 0) {  // 006318AF jz 0x006318B6
        c.eax = c.eax + 0x4u;  // 006318B1 add eax, 0x04
        goto loc_006318B8;  // 006318B4 jmp 0x006318B8
    }
    c.eax = 0u;  // 006318B6 xor eax, eax
loc_006318B8:
    c.eax = R32(c.eax);  // 006318B8 mov eax, [eax]
    Push(c, 0x13571DD7u);  // 006318BA push 0x13571DD7
    Push(c, c.eax);  // 006318BF push eax
    CallAt(c, R32(0x9221A4u), 0x006318C6);  // 006318C0 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006318C6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006318CB add esp, 0x08
    if (c.eax != 0) {  // 006318D0 jz 0x006318D7
        c.eax = c.eax + 0x4u;  // 006318D2 add eax, 0x04
        goto loc_006318D9;  // 006318D5 jmp 0x006318D9
    }
    c.eax = 0u;  // 006318D7 xor eax, eax
loc_006318D9:
    c.eax = R32(c.eax);  // 006318D9 mov eax, [eax]
    Push(c, 0x930FA551u);  // 006318DB push 0x930FA551
    Push(c, c.eax);  // 006318E0 push eax
    CallAt(c, R32(0x9221A4u), 0x006318E7);  // 006318E1 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006318E7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006318EC add esp, 0x08
    if (c.eax != 0) {  // 006318F1 jz 0x006318F8
        c.eax = c.eax + 0x4u;  // 006318F3 add eax, 0x04
        goto loc_006318FA;  // 006318F6 jmp 0x006318FA
    }
    c.eax = 0u;  // 006318F8 xor eax, eax
loc_006318FA:
    c.edi = R32(c.eax);  // 006318FA mov edi, [eax]
    Push(c, 0xCu);  // 006318FC push 0x0C
    CallAt(c, R32(0x922928u), 0x00631904);  // 006318FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00631904 add esp, 0x04
    if (c.eax != 0) {  // 00631909 jz 0x0063191D
        W32(c.eax, 0x7F5BA0u);  // 0063190B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6289B0u);  // 00631911 mov dword ptr [eax+0x04], 0x6289B0
        W32(c.eax + 0x8u, c.edi);  // 00631918 mov [eax+0x08], edi
        goto loc_0063191F;  // 0063191B jmp 0x0063191F
    }
    c.eax = 0u;  // 0063191D xor eax, eax
loc_0063191F:
    Push(c, 0x0u);  // 0063191F push 0x00
    Push(c, c.eax);  // 00631921 push eax
    Push(c, c.edi);  // 00631922 push edi
    Push(c, 0x0u);  // 00631923 push 0x00
    Push(c, 0x0u);  // 00631925 push 0x00
    Push(c, 0x0u);  // 00631927 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063192F);  // 00631929 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063192F mov eax, [0x00921F04]
    c.edi = R32(c.eax + 0x854u);  // 00631934 mov edi, [eax+0x854]
    Push(c, 0xCu);  // 0063193A push 0x0C
    CallAt(c, R32(0x922928u), 0x00631942);  // 0063193C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00631942 add esp, 0x1C
    if (c.eax != 0) {  // 00631947 jz 0x0063195B
        W32(c.eax, 0x7F5BA0u);  // 00631949 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6070B0u);  // 0063194F mov dword ptr [eax+0x04], 0x6070B0
        W32(c.eax + 0x8u, c.edi);  // 00631956 mov [eax+0x08], edi
        goto loc_0063195D;  // 00631959 jmp 0x0063195D
    }
    c.eax = 0u;  // 0063195B xor eax, eax
loc_0063195D:
    Push(c, 0x0u);  // 0063195D push 0x00
    Push(c, c.eax);  // 0063195F push eax
    Push(c, c.edi);  // 00631960 push edi
    Push(c, 0x0u);  // 00631961 push 0x00
    Push(c, 0x0u);  // 00631963 push 0x00
    Push(c, 0x0u);  // 00631965 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063196D);  // 00631967 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063196D add esp, 0x18
    Push(c, 0x83AE34u);  // 00631970 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00631975 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063197E);  // 00631979 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0063197E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00631982 push ecx
    Push(c, 0x3u);  // 00631983 push 0x03
    W32(c.esp + 0x30u, 0x2Du);  // 00631985 mov dword ptr [esp+0x30], 0x2D
    CallAt(c, R32(0x9222BCu), 0x00631993);  // 0063198D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00631993 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00631996 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 0063199A mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006319A3);  // 0063199E call 0x0011D640
    Push(c, 0x83AE34u);  // 006319A3 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 006319A8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006319B1);  // 006319AC call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 006319B1 lea edx, [esp+0x08]
    Push(c, c.edx);  // 006319B5 push edx
    Push(c, 0x4u);  // 006319B6 push 0x04
    W32(c.esp + 0x30u, 0x2Eu);  // 006319B8 mov dword ptr [esp+0x30], 0x2E
    CallAt(c, R32(0x9222BCu), 0x006319C6);  // 006319C0 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006319C6 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006319C9 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 006319CD mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006319D6);  // 006319D1 call 0x0011D640
    Push(c, 0x83AE34u);  // 006319D6 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 006319DB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006319E4);  // 006319DF call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 006319E4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006319E8 push eax
    Push(c, 0x5u);  // 006319E9 push 0x05
    W32(c.esp + 0x30u, 0x2Fu);  // 006319EB mov dword ptr [esp+0x30], 0x2F
    CallAt(c, R32(0x9222BCu), 0x006319F9);  // 006319F3 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006319F9 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006319FC lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 00631A00 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00631A09);  // 00631A04 call 0x0011D640
    Push(c, 0x83AE34u);  // 00631A09 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00631A0E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00631A17);  // 00631A12 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00631A17 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00631A1B push ecx
    Push(c, 0x6u);  // 00631A1C push 0x06
    W32(c.esp + 0x30u, 0x30u);  // 00631A1E mov dword ptr [esp+0x30], 0x30
    CallAt(c, R32(0x9222BCu), 0x00631A2C);  // 00631A26 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00631A2C add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00631A2F lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.esi);  // 00631A33 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00631A3C);  // 00631A37 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00631A3C mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00631A40 pop edi
    W32(c.fs_base, c.ecx);  // 00631A41 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00631A48 pop esi
    c.esp = c.esp + 0x24u;  // 00631A49 add esp, 0x24
    return Ret(c);  // 00631A4C ret
}

// BroLvl_pianlupo_VehicleThink (00638A00): calls Scr_EndOnString ("death"), Scr_EndOnString ("stop_vehicle_think"), ScrField_FD2768EA_IsSet_PIANLUPO, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_GetVehicleNodeArray ("targetname", "crashpath"), the script interface's ScrVehNode_GetOrigin, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetOrigin, the script interface's Scr_Distance, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTargetname ("target"), the script interface's GScr_GetVehicleNode, the script interface's BroLvl_prologue_VarsF_Set, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetSpeed ("wait_node"), Scr_HashName ("reached_specified_waitnode"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("Vehicle_go"), the script interface's GScr_Vehicle_SetSpeedMode2, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's ScrIface_Alloc ("stop2"), the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_SetSpeed, Scr_StartThread_ent_str_PROLOGUE ("PIA_E02L03_DEN_TakeOutThe"), Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("PIA_E02L04_DEN_TheyreGunn"), Scr_WaitTill, the script interface's GScr_Vehicle_SetSpeedMode2, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's ScrIface_Alloc ("stop3"), the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_SetSpeed, Scr_StartThread_ent_str_PROLOGUE ("PIA_E02L05_DEN_KeepFiring"), Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("PIA_E02L06_DEN_WeGottaPro"), Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("PIA_E02L07_DEN_TheresMore"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("PIA_E02L08_DEN_IDontSeeAn"), the script interface's GScr_Vehicle_SetSpeedMode2, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE ("drop_bombs"), Scr_HashName ("ruins bombs dropped"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE ("fire_guns"), ScrCall_ScrVehNode_GetScriptNoteworthy, Scr_Free ("stop_guns"), Scr_Free (notify hashes 0xFFFFFFFF, 0xFD2768EA, 0x80044F23, 0xE0854EEF, 0x40A00000, 0x41200000, 0x41C80000); sets to 1 the bytes +0xC8, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0xC0, +0x0C, +0xC0, +0xC0 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_TruckKillerWaves, BroLvl_piano_lupo_Event2BombdropWave2, BroLvl_piano_lupo_Event2BombdropWave3, BroScr_PlaneDropBombCall_2, BroScr_VehicleMg42Fire_2; in an SEH frame, its script strings released
void BroLvl_pianlupo_VehicleThink(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00638A00 push 0xFFFFFFFF
    Push(c, 0x35669Du);  // 00638A02 push 0x35669D
    c.eax = R32(c.fs_base);  // 00638A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00638A0D push eax
    W32(c.fs_base, c.esp);  // 00638A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA8u;  // 00638A15 sub esp, 0xA8
    Push(c, c.ebx);  // 00638A1B push ebx
    Push(c, c.ebp);  // 00638A1C push ebp
    c.ebx = 0u;  // 00638A1D xor ebx, ebx
    Push(c, c.esi);  // 00638A1F push esi
    Push(c, c.edi);  // 00638A20 push edi
    W32(c.esp + 0x40u, c.ebx);  // 00638A21 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 00638A25 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 00638A29 mov [esp+0x48], ebx
    W32(c.esp + 0xC0u, c.ebx);  // 00638A2D mov [esp+0xC0], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00638A34 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00638A38 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00638A3C mov [esp+0x24], ebx
    c.edi = R32(c.esp + 0xC8u);  // 00638A40 mov edi, [esp+0xC8]
    Push(c, 0x831F60u);  // 00638A47 push 0x831F60
    Push(c, c.ecx);  // 00638A4C push ecx
    c.eax = c.esp;  // 00638A4D mov eax, esp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00638A4F or ebp, 0xFFFFFFFF
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 00638A52 mov byte ptr [esp+0xC8], 0x01
    W32(c.esp + 0x1Cu, c.ebp);  // 00638A5A mov [esp+0x1C], ebp
    W32(c.esp + 0x54u, c.esp);  // 00638A5E mov [esp+0x54], esp
    W32(c.eax, c.edi);  // 00638A62 mov [eax], edi
    CallAt(c, 0x0011D930, 0x00638A69);  // 00638A64 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00638A69 add esp, 0x08
    Push(c, 0x81193Cu);  // 00638A6C push 0x81193C
    Push(c, c.ecx);  // 00638A71 push ecx
    c.eax = c.esp;  // 00638A72 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00638A74 mov [esp+0x54], esp
    W32(c.eax, c.edi);  // 00638A78 mov [eax], edi
    CallAt(c, 0x0011D930, 0x00638A7F);  // 00638A7A call 0x0011D930
    c.esp = c.esp + 0x4u;  // 00638A7F add esp, 0x04
    c.eax = c.esp;  // 00638A82 mov eax, esp
    c.esi = c.esp + 0x57u;  // 00638A84 lea esi, [esp+0x57]
    W32(c.esp + 0x50u, c.esp);  // 00638A88 mov [esp+0x50], esp
    W32(c.eax, c.edi);  // 00638A8C mov [eax], edi
    CallAt(c, 0x00612800, 0x00638A93);  // 00638A8E call 0x00612800
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00638A93 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00638A95 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 00638A9A jnz 0x00638AAE
        c.eax = R32(c.esp + 0x40u);  // 00638A9C mov eax, [esp+0x40]
        W32(c.esp + 0xC0u, c.ebp);  // 00638AA0 mov [esp+0xC0], ebp
        zf = c.eax == c.ebx;  // 00638AA7 cmp eax, ebx
        goto loc_006397CA;  // 00638AA9 jmp 0x006397CA
    }
    Push(c, 0xCu);  // 00638AAE push 0x0C
    CallAt(c, R32(0x922928u), 0x00638AB6);  // 00638AB0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00638AB6 add esp, 0x04
    if (c.eax != c.ebx) {  // 00638ABB jz 0x00638ACF
        W32(c.eax, 0x7F5BA0u);  // 00638ABD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x623BE0u);  // 00638AC3 mov dword ptr [eax+0x04], 0x623BE0
        W32(c.eax + 0x8u, c.edi);  // 00638ACA mov [eax+0x08], edi
        goto loc_00638AD1;  // 00638ACD jmp 0x00638AD1
    }
    c.eax = 0u;  // 00638ACF xor eax, eax
loc_00638AD1:
    Push(c, c.ebx);  // 00638AD1 push ebx
    Push(c, c.eax);  // 00638AD2 push eax
    Push(c, c.edi);  // 00638AD3 push edi
    Push(c, c.ebx);  // 00638AD4 push ebx
    Push(c, c.ebx);  // 00638AD5 push ebx
    Push(c, c.ebx);  // 00638AD6 push ebx
    CallAt(c, R32(0x92216Cu), 0x00638ADD);  // 00638AD7 call [0x0092216C]
    Push(c, c.edi);  // 00638ADD push edi
    CallAt(c, 0x0011DB20, 0x00638AE3);  // 00638ADE call 0x0011DB20
    c.esi = c.eax;  // 00638AE3 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00638AE5 add esp, 0x1C
    if (c.esi == c.ebx) {  // 00638AEA jnz 0x00638AF1
        c.esi = 0x922E94u;  // 00638AEC mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00638AF1 push 0xFD2768EA
    c.ecx = c.esi;  // 00638AF6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00638AFD);  // 00638AF8 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00638AFF jnz 0x00638B0E
        Push(c, c.ebp);  // 00638B01 push ebp
        Push(c, 0xFD2768EAu);  // 00638B02 push 0xFD2768EA
        c.ecx = c.esi;  // 00638B07 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00638B0E);  // 00638B09 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00638B0E mov esi, [eax]
    c.eax = R32(0x921F04u);  // 00638B10 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B0u);  // 00638B15 mov ecx, [eax+0x8B0]
    Push(c, c.ecx);  // 00638B1B push ecx
    W32(c.esp + 0x3Cu, c.esi);  // 00638B1C mov [esp+0x3C], esi
    W32(c.esp + 0x14u, c.esi);  // 00638B20 mov [esp+0x14], esi
    CallAt(c, R32(0x922214u), 0x00638B2A);  // 00638B24 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00638B2A add esp, 0x04
    if (c.eax == 0) goto loc_00638BA4;  // 00638B2F jz 0x00638BA4
    c.edx = R32(0x921F04u);  // 00638B31 mov edx, [0x00921F04]
    if (c.edi != R32(c.edx + 0x8B0u)) goto loc_00638BA4;  // 00638B3D jnz 0x00638BA4
    Push(c, 0x82DDA8u);  // 00638B3F push 0x82DDA8
    c.ecx = c.esp + 0x34u;  // 00638B44 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00638B4D);  // 00638B48 call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 00638B4D mov bl, 0x02
    Push(c, 0x7F81C0u);  // 00638B4F push 0x7F81C0
    c.ecx = c.esp + 0x2Cu;  // 00638B54 lea ecx, [esp+0x2C]
    W8(c.esp + 0xC4u, uint8_t((c.ebx & 0xFF)));  // 00638B58 mov byte ptr [esp+0xC4], bl
    CallAt(c, 0x0011EB50, 0x00638B64);  // 00638B5F call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 00638B64 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00638B68 push eax
    c.ecx = c.esp + 0x34u;  // 00638B69 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00638B6D push ecx
    c.edx = c.esp + 0x30u;  // 00638B6E lea edx, [esp+0x30]
    Push(c, c.edx);  // 00638B72 push edx
    W8(c.esp + 0xCCu, uint8_t(0x3u));  // 00638B73 mov byte ptr [esp+0xCC], 0x03
    CallAt(c, 0x0011F320, 0x00638B80);  // 00638B7B call 0x0011F320
    c.esp = c.esp + 0xCu;  // 00638B80 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 00638B83 lea ecx, [esp+0x28]
    W8(c.esp + 0xC0u, uint8_t((c.ebx & 0xFF)));  // 00638B87 mov byte ptr [esp+0xC0], bl
    CallAt(c, 0x0011D640, 0x00638B93);  // 00638B8E call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00638B93 lea ecx, [esp+0x30]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00638B97 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00638BA4);  // 00638B9F call 0x0011D640
loc_00638BA4:
    if (c.esi == c.ebp) goto loc_00638E3F;  // 00638BA6 jz 0x00638E3F
    c.esp = c.esp;  // 00638BAC lea esp, [esp]
loc_00638BB0:
    c.eax = R32(c.esp + 0x44u);  // 00638BB0 mov eax, [esp+0x44]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x80u);  // 00638BB6 mov dword ptr [esp+0x28], 0x80
    if (ua == 0) goto loc_00638D24;  // 00638BBE jz 0x00638D24
    c.edx = R32(c.esp + 0x48u);  // 00638BC4 mov edx, [esp+0x48]
    c.eax = 0u;  // 00638BC8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00638BCC setnle al
    if (c.eax == 0) goto loc_00638D24;  // 00638BD1 jz 0x00638D24
    c.edi = 0u;  // 00638BD7 xor edi, edi
    c.esi = 0x1u;  // 00638BD9 mov esi, 0x01
    c.edi = c.edi;  // 00638BDE mov edi, edi
loc_00638BE0:
    c.eax = R32(c.esp + 0x10u);  // 00638BE0 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00638BE4 push eax
    c.ecx = c.esp + 0xA4u;  // 00638BE5 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 00638BEC push ecx
    CallAt(c, R32(0x922AF0u), 0x00638BF3);  // 00638BED call [0x00922AF0]
    c.edx = R32(c.eax);  // 00638BF3 mov edx, [eax]
    W32(c.esp + 0x90u, c.edx);  // 00638BF5 mov [esp+0x90], edx
    c.ecx = R32(c.eax + 0x4u);  // 00638BFC mov ecx, [eax+0x04]
    W32(c.esp + 0x94u, c.ecx);  // 00638BFF mov [esp+0x94], ecx
    c.edx = R32(c.eax + 0x8u);  // 00638C06 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x50u);  // 00638C09 mov eax, [esp+0x50]
    c.ebx = c.esi - 0x1u;  // 00638C0D lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 00638C10 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x90u, c.edx);  // 00638C15 mov [esp+0x90], edx
    if (ua < ub) {  // 00638C1C jnb 0x00638C26
        c.eax = R32(c.esp + 0x40u);  // 00638C1E mov eax, [esp+0x40]
        c.eax = c.eax + c.edi;  // 00638C22 add eax, edi
        goto loc_00638C3B;  // 00638C24 jmp 0x00638C3B
    }
    c.ecx = c.esi + 0x3u;  // 00638C26 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00638C29 push ecx
    Push(c, c.esi);  // 00638C2A push esi
    c.ecx = c.esp + 0x48u;  // 00638C2B lea ecx, [esp+0x48]
    CallAt(c, 0x0045C4A0, 0x00638C34);  // 00638C2F call 0x0045C4A0
    c.edx = R32(c.esp + 0x40u);  // 00638C34 mov edx, [esp+0x40]
    c.eax = c.edi + c.edx * 1;  // 00638C38 lea eax, [edi+edx*1]
loc_00638C3B:
    c.eax = R32(c.eax);  // 00638C3B mov eax, [eax]
    Push(c, c.eax);  // 00638C3D push eax
    c.ecx = c.esp + 0xB0u;  // 00638C3E lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 00638C45 push ecx
    CallAt(c, R32(0x922AF0u), 0x00638C4C);  // 00638C46 call [0x00922AF0]
    c.edx = R32(c.eax);  // 00638C4C mov edx, [eax]
    W32(c.esp + 0x84u, c.edx);  // 00638C4E mov [esp+0x84], edx
    c.ecx = R32(c.eax + 0x4u);  // 00638C55 mov ecx, [eax+0x04]
    W32(c.esp + 0x88u, c.ecx);  // 00638C58 mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x8u);  // 00638C5F mov edx, [eax+0x08]
    c.eax = c.esp + 0x90u;  // 00638C62 lea eax, [esp+0x90]
    Push(c, c.eax);  // 00638C69 push eax
    c.ecx = c.esp + 0x88u;  // 00638C6A lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 00638C71 push ecx
    W32(c.esp + 0x94u, c.edx);  // 00638C72 mov [esp+0x94], edx
    CallAt(c, R32(0x922268u), 0x00638C7F);  // 00638C79 call [0x00922268]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x38u)));  // 00638C7F cvtsi2ss xmm0, [esp+0x38]
    FstpF(c, c.esp + 0x68u);  // 00638C85 fstp [esp+0x68]
    c.ebp = R32(c.esp + 0x68u);  // 00638C89 mov ebp, [esp+0x68]
    c.esp = c.esp + 0x10u;  // 00638C8D add esp, 0x10
    W32(c.esp + 0x34u, c.ebp);  // 00638C90 mov [esp+0x34], ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x34u)) {  // 00638C99 jbe 0x00638CA2
        c.eax = 0x1u;  // 00638C9B mov eax, 0x01
        goto loc_00638CA4;  // 00638CA0 jmp 0x00638CA4
    }
    c.eax = 0u;  // 00638CA2 xor eax, eax
loc_00638CA4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00638CA4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00638CAF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00638D0A;  // 00638CB3 jnp 0x00638D0A
    if (c.ebx < R32(c.esp + 0x48u)) {  // 00638CB9 jnb 0x00638CC4
        c.edx = R32(c.esp + 0x40u);  // 00638CBB mov edx, [esp+0x40]
        c.eax = c.edi + c.edx * 1;  // 00638CBF lea eax, [edi+edx*1]
        goto loc_00638CD9;  // 00638CC2 jmp 0x00638CD9
    }
    c.eax = c.esi + 0x3u;  // 00638CC4 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00638CC7 push eax
    Push(c, c.esi);  // 00638CC8 push esi
    c.ecx = c.esp + 0x48u;  // 00638CC9 lea ecx, [esp+0x48]
    CallAt(c, 0x0045C4A0, 0x00638CD2);  // 00638CCD call 0x0045C4A0
    c.ecx = R32(c.esp + 0x40u);  // 00638CD2 mov ecx, [esp+0x40]
    c.eax = c.edi + c.ecx * 1;  // 00638CD6 lea eax, [edi+ecx*1]
loc_00638CD9:
    c.edx = R32(c.eax);  // 00638CD9 mov edx, [eax]
    W32(c.esp + 0x34u, c.ebp);  // 00638CDB mov [esp+0x34], ebp
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00638CDF movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00638CEC lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x14u, c.edx);  // 00638CF0 mov [esp+0x14], edx
    if (EvenParity(ua & ub)) {  // 00638CF4 jnp 0x00638D00
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00638CF6 cvttss2si eax, xmm0
        W32(c.esp + 0x28u, c.eax);  // 00638CFA mov [esp+0x28], eax
        goto loc_00638D0A;  // 00638CFE jmp 0x00638D0A
    }
    c.ecx = R32(0x922EC0u);  // 00638D00 mov ecx, [0x00922EC0]
    W32(c.esp + 0x28u, c.ecx);  // 00638D06 mov [esp+0x28], ecx
loc_00638D0A:
    c.ebx = R32(c.esp + 0x48u);  // 00638D0A mov ebx, [esp+0x48]
    c.esi = c.esi + 1u;  // 00638D0E inc esi
    c.eax = 0u;  // 00638D0F xor eax, eax
    c.edi = c.edi + 0x4u;  // 00638D11 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00638D14 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 00638D19 setl al
    if (c.eax != 0) goto loc_00638BE0;  // 00638D1E jnz 0x00638BE0
loc_00638D24:
    if (R32(c.esp + 0x14u) != 0xFFFFFFFFu) {  // 00638D29 jz 0x00638DAE
        Push(c, 0x833AD0u);  // 00638D2F push 0x833AD0
        c.ecx = c.esp + 0x34u;  // 00638D34 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x00638D3D);  // 00638D38 call 0x0011EB50
        c.eax = c.esp + 0x54u;  // 00638D3D lea eax, [esp+0x54]
        Push(c, c.eax);  // 00638D41 push eax
        c.ecx = c.esp + 0x14u;  // 00638D42 lea ecx, [esp+0x14]
        W8(c.esp + 0xC4u, uint8_t(0x4u));  // 00638D46 mov byte ptr [esp+0xC4], 0x04
        CallAt(c, 0x00119B70, 0x00638D53);  // 00638D4E call 0x00119B70
        Push(c, 0x0u);  // 00638D53 push 0x00
        Push(c, 0x0u);  // 00638D55 push 0x00
        c.ecx = c.esp + 0x38u;  // 00638D57 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00638D5B push ecx
        Push(c, c.eax);  // 00638D5C push eax
        W8(c.esp + 0xD0u, uint8_t(0x5u));  // 00638D5D mov byte ptr [esp+0xD0], 0x05
        CallAt(c, R32(0x9221D0u), 0x00638D6B);  // 00638D65 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 00638D6B add esp, 0x10
        c.ecx = c.esp + 0x54u;  // 00638D6E lea ecx, [esp+0x54]
        c.esi = c.eax;  // 00638D72 mov esi, eax
        W8(c.esp + 0xC0u, uint8_t(0x4u));  // 00638D74 mov byte ptr [esp+0xC0], 0x04
        CallAt(c, 0x0011D640, 0x00638D81);  // 00638D7C call 0x0011D640
        c.ecx = c.esp + 0x30u;  // 00638D81 lea ecx, [esp+0x30]
        W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00638D85 mov byte ptr [esp+0xC0], 0x01
        CallAt(c, 0x0011D640, 0x00638D92);  // 00638D8D call 0x0011D640
        c.edx = R32(c.esp + 0x14u);  // 00638D92 mov edx, [esp+0x14]
        Push(c, c.edx);  // 00638D96 push edx
        Push(c, 0x80044F23u);  // 00638D97 push 0x80044F23
        Push(c, c.esi);  // 00638D9C push esi
        CallAt(c, R32(0x92298Cu), 0x00638DA3);  // 00638D9D call [0x0092298C]
        c.esp = c.esp + 0xCu;  // 00638DA3 add esp, 0x0C
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00638DA6 mov dword ptr [esp+0x14], 0xFFFFFFFF
    }
    c.eax = c.esp + 0x5Cu;  // 00638DAE lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00638DB2 push eax
    c.ecx = c.esp + 0x14u;  // 00638DB3 lea ecx, [esp+0x14]
    CallAt(c, 0x00119BE0, 0x00638DBC);  // 00638DB7 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x5Cu;  // 00638DBF lea ecx, [esp+0x5C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00638DC3 setnz bl
    CallAt(c, 0x0011D640, 0x00638DCB);  // 00638DC6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00638E3F;  // 00638DCD jz 0x00638E3F
    Push(c, 0x82DDA8u);  // 00638DCF push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 00638DD4 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00638DDD);  // 00638DD8 call 0x0011EB50
    c.ecx = c.esp + 0x3Cu;  // 00638DDD lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00638DE1 push ecx
    c.ecx = c.esp + 0x14u;  // 00638DE2 lea ecx, [esp+0x14]
    W8(c.esp + 0xC4u, uint8_t(0x6u));  // 00638DE6 mov byte ptr [esp+0xC4], 0x06
    CallAt(c, 0x00119BE0, 0x00638DF3);  // 00638DEE call 0x00119BE0
    Push(c, 0x0u);  // 00638DF3 push 0x00
    Push(c, 0x0u);  // 00638DF5 push 0x00
    c.edx = c.esp + 0x34u;  // 00638DF7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00638DFB push edx
    Push(c, c.eax);  // 00638DFC push eax
    W8(c.esp + 0xD0u, uint8_t(0x7u));  // 00638DFD mov byte ptr [esp+0xD0], 0x07
    CallAt(c, R32(0x9221D0u), 0x00638E0B);  // 00638E05 call [0x009221D0]
    c.esi = c.eax;  // 00638E0B mov esi, eax
    c.esp = c.esp + 0x10u;  // 00638E0D add esp, 0x10
    c.ecx = c.esp + 0x3Cu;  // 00638E10 lea ecx, [esp+0x3C]
    W32(c.esp + 0x10u, c.esi);  // 00638E14 mov [esp+0x10], esi
    W8(c.esp + 0xC0u, uint8_t(0x6u));  // 00638E18 mov byte ptr [esp+0xC0], 0x06
    CallAt(c, 0x0011D640, 0x00638E25);  // 00638E20 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00638E25 lea ecx, [esp+0x2C]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00638E29 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00638E36);  // 00638E31 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) goto loc_00638BB0;  // 00638E39 jnz 0x00638BB0
loc_00638E3F:
    c.esi = R32(c.esp + 0x38u);  // 00638E3F mov esi, [esp+0x38]
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.esi);  // 00638E46 mov [esp+0x10], esi
    if (ua == ub) goto loc_00638F16;  // 00638E4A jz 0x00638F16
    c.ebp = 0u;  // 00638E50 xor ebp, ebp
    c.edi = 0x1u;  // 00638E52 mov edi, 0x01
loc_00638E57:
    c.ecx = R32(c.esp + 0x24u);  // 00638E57 mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 00638E5B lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 00638E60 jnb 0x00638E6B
        c.ecx = R32(c.esp + 0x1Cu);  // 00638E62 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 00638E66 lea eax, [ecx+ebp*1]
        goto loc_00638E7F;  // 00638E69 jmp 0x00638E7F
    }
    c.edx = c.edi + 0x3u;  // 00638E6B lea edx, [edi+0x03]
    Push(c, c.edx);  // 00638E6E push edx
    Push(c, c.edi);  // 00638E6F push edi
    c.ecx = c.esp + 0x24u;  // 00638E70 lea ecx, [esp+0x24]
    CallAt(c, 0x0045C4A0, 0x00638E79);  // 00638E74 call 0x0045C4A0
    c.eax = R32(c.esp + 0x1Cu);  // 00638E79 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 00638E7D add eax, ebp
loc_00638E7F:
    c.ecx = c.esp + 0x38u;  // 00638E7F lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00638E83 push ecx
    c.ecx = c.esp + 0x14u;  // 00638E84 lea ecx, [esp+0x14]
    W32(c.eax, c.esi);  // 00638E88 mov [eax], esi
    c.edi = c.edi + 1u;  // 00638E8A inc edi
    c.ebp = c.ebp + 0x4u;  // 00638E8B add ebp, 0x04
    CallAt(c, 0x00119BE0, 0x00638E93);  // 00638E8E call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x38u;  // 00638E96 lea ecx, [esp+0x38]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00638E9A setnz bl
    CallAt(c, 0x0011D640, 0x00638EA2);  // 00638E9D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00638F16;  // 00638EA4 jz 0x00638F16
    Push(c, 0x82DDA8u);  // 00638EA6 push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 00638EAB lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00638EB4);  // 00638EAF call 0x0011EB50
    c.edx = c.esp + 0x3Cu;  // 00638EB4 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00638EB8 push edx
    c.ecx = c.esp + 0x14u;  // 00638EB9 lea ecx, [esp+0x14]
    W8(c.esp + 0xC4u, uint8_t(0x8u));  // 00638EBD mov byte ptr [esp+0xC4], 0x08
    CallAt(c, 0x00119BE0, 0x00638ECA);  // 00638EC5 call 0x00119BE0
    Push(c, 0x0u);  // 00638ECA push 0x00
    Push(c, 0x0u);  // 00638ECC push 0x00
    c.ecx = c.esp + 0x34u;  // 00638ECE lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00638ED2 push ecx
    Push(c, c.eax);  // 00638ED3 push eax
    W8(c.esp + 0xD0u, uint8_t(0x9u));  // 00638ED4 mov byte ptr [esp+0xD0], 0x09
    CallAt(c, R32(0x9221D0u), 0x00638EE2);  // 00638EDC call [0x009221D0]
    c.esi = c.eax;  // 00638EE2 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00638EE4 add esp, 0x10
    c.ecx = c.esp + 0x3Cu;  // 00638EE7 lea ecx, [esp+0x3C]
    W32(c.esp + 0x10u, c.esi);  // 00638EEB mov [esp+0x10], esi
    W8(c.esp + 0xC0u, uint8_t(0x8u));  // 00638EEF mov byte ptr [esp+0xC0], 0x08
    CallAt(c, 0x0011D640, 0x00638EFC);  // 00638EF7 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00638EFC lea ecx, [esp+0x2C]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00638F00 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00638F0D);  // 00638F08 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) goto loc_00638E57;  // 00638F10 jnz 0x00638E57
loc_00638F16:
    c.edx = R32(c.esp + 0x24u);  // 00638F16 mov edx, [esp+0x24]
    c.eax = 0u;  // 00638F1A xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00638F1E setnle al
    if (c.eax == 0) goto loc_006397A0;  // 00638F23 jz 0x006397A0
    W32(c.esp + 0x10u, 0x0u);  // 00638F29 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, 0x1u);  // 00638F31 mov dword ptr [esp+0x14], 0x01
loc_00638F39:
    c.eax = R32(c.esp + 0x14u);  // 00638F39 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x24u);  // 00638F3D mov edx, [esp+0x24]
    c.ebp = R32(c.esp + 0xC8u);  // 00638F41 mov ebp, [esp+0xC8]
    c.ecx = c.eax - 0x1u;  // 00638F48 lea ecx, [eax-0x01]
    if (c.ecx >= c.edx) {  // 00638F4D jb 0x00638F5D
        c.ecx = c.eax + 0x3u;  // 00638F4F lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00638F52 push ecx
        Push(c, c.eax);  // 00638F53 push eax
        c.ecx = c.esp + 0x24u;  // 00638F54 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C4A0, 0x00638F5D);  // 00638F58 call 0x0045C4A0
    }
    c.eax = R32(c.esp + 0x10u);  // 00638F5D mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x1Cu);  // 00638F61 mov edx, [esp+0x1C]
    c.ecx = c.esp + 0x38u;  // 00638F65 lea ecx, [esp+0x38]
    c.esi = c.eax + c.edx * 1;  // 00638F69 lea esi, [eax+edx*1]
    Push(c, c.ecx);  // 00638F6C push ecx
    c.ecx = c.esi;  // 00638F6D mov ecx, esi
    CallAt(c, 0x00119C90, 0x00638F74);  // 00638F6F call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x38u;  // 00638F77 lea ecx, [esp+0x38]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00638F7B setnz bl
    CallAt(c, 0x0011D640, 0x00638F83);  // 00638F7E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00639776;  // 00638F85 jz 0x00639776
    c.eax = R32(c.esp + 0x14u);  // 00638F8B mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x24u);  // 00638F8F mov edx, [esp+0x24]
    c.ecx = c.eax - 0x1u;  // 00638F93 lea ecx, [eax-0x01]
    if (c.ecx >= c.edx) {  // 00638F98 jb 0x00638FB3
        c.edx = c.eax + 0x3u;  // 00638F9A lea edx, [eax+0x03]
        Push(c, c.edx);  // 00638F9D push edx
        Push(c, c.eax);  // 00638F9E push eax
        c.ecx = c.esp + 0x24u;  // 00638F9F lea ecx, [esp+0x24]
        CallAt(c, 0x0045C4A0, 0x00638FA8);  // 00638FA3 call 0x0045C4A0
        c.eax = R32(c.esp + 0x1Cu);  // 00638FA8 mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x10u);  // 00638FAC mov ecx, [esp+0x10]
        c.esi = c.ecx + c.eax * 1;  // 00638FB0 lea esi, [ecx+eax*1]
    }
    Push(c, c.esi);  // 00638FB3 push esi
    Push(c, c.ebp);  // 00638FB4 push ebp
    CallAt(c, R32(0x922888u), 0x00638FBB);  // 00638FB5 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 00638FBB add esp, 0x08
    c.eax = 0x1EAC1477u;  // 00638FBE mov eax, 0x1EAC1477
    Push(c, c.eax);  // 00638FC3 push eax
    Push(c, c.ecx);  // 00638FC4 push ecx
    c.eax = c.esp;  // 00638FC5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00638FC7 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 00638FCB mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00638FD2);  // 00638FCD call 0x0011E570
    Push(c, c.ebp);  // 00638FD2 push ebp
    CallAt(c, R32(0x922214u), 0x00638FD9);  // 00638FD3 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00638FD9 add esp, 0x0C
    if (c.eax == 0) goto loc_006390A0;  // 00638FDE jz 0x006390A0
    Push(c, c.ebp);  // 00638FE4 push ebp
    CallAt(c, 0x0011DB20, 0x00638FEA);  // 00638FE5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00638FEA add esp, 0x04
    if (c.eax == 0) goto loc_006390A0;  // 00638FEF jz 0x006390A0
    Push(c, 0xE0854EEFu);  // 00638FF5 push 0xE0854EEF
    c.ecx = c.eax;  // 00638FFA mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00639001);  // 00638FFC call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00639003 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00639009 jz 0x0063900F
        c.eax = R32(c.eax);  // 0063900B mov eax, [eax]
        goto loc_00639011;  // 0063900D jmp 0x00639011
    }
    c.eax = c.ecx;  // 0063900F mov eax, ecx
loc_00639011:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00639013 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_006390A0;  // 00639018 jz 0x006390A0
    Push(c, c.ebp);  // 0063901E push ebp
    CallAt(c, 0x0011DB20, 0x00639024);  // 0063901F call 0x0011DB20
    c.edi = c.eax;  // 00639024 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00639026 add esp, 0x04
    if (c.edi == 0) {  // 0063902B jnz 0x00639032
        c.edi = 0x922E94u;  // 0063902D mov edi, 0x922E94
    }
    Push(c, 0xE0854EEFu);  // 00639032 push 0xE0854EEF
    c.ecx = c.edi;  // 00639037 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0063903E);  // 00639039 call 0x0011DB70
    if (c.eax == 0) {  // 00639040 jnz 0x00639054
        c.eax = R32(0x922EC0u);  // 00639042 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00639047 push eax
        Push(c, 0xE0854EEFu);  // 00639048 push 0xE0854EEF
        c.ecx = c.edi;  // 0063904D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00639054);  // 0063904F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00639054 mov eax, [eax]
    c.edx = 0u;  // 00639056 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0063905A setnle dl
    c.eax = c.edx;  // 0063905D mov eax, edx
    if (c.eax == 0) goto loc_006390A0;  // 00639061 jz 0x006390A0
    Push(c, c.ebp);  // 00639063 push ebp
    CallAt(c, 0x0011DB20, 0x00639069);  // 00639064 call 0x0011DB20
    c.esi = c.eax;  // 00639069 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0063906B add esp, 0x04
    if (c.esi == 0) {  // 00639070 jnz 0x00639077
        c.esi = 0x922E94u;  // 00639072 mov esi, 0x922E94
    }
    Push(c, 0xE0854EEFu);  // 00639077 push 0xE0854EEF
    c.ecx = c.esi;  // 0063907C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00639083);  // 0063907E call 0x0011DB70
    if (c.eax == 0) {  // 00639085 jnz 0x00639099
        c.eax = R32(0x922EC0u);  // 00639087 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0063908C push eax
        Push(c, 0xE0854EEFu);  // 0063908D push 0xE0854EEF
        c.ecx = c.esi;  // 00639092 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00639099);  // 00639094 call 0x0011EA10
    }
    W32(c.eax, R32(c.eax) - 1u);  // 00639099 dec [eax]
    goto loc_00639776;  // 0063909B jmp 0x00639776
loc_006390A0:
    c.edi = R32(c.esp + 0x14u);  // 006390A0 mov edi, [esp+0x14]
    c.ecx = R32(c.esp + 0x24u);  // 006390A4 mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 006390A8 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 006390AD jnb 0x006390B5
        c.ebp = R32(c.esp + 0x10u);  // 006390AF mov ebp, [esp+0x10]
        goto loc_006390CE;  // 006390B3 jmp 0x006390CE
    }
    c.eax = c.edi + 0x3u;  // 006390B5 lea eax, [edi+0x03]
    Push(c, c.eax);  // 006390B8 push eax
    Push(c, c.edi);  // 006390B9 push edi
    c.ecx = c.esp + 0x24u;  // 006390BA lea ecx, [esp+0x24]
    CallAt(c, 0x0045C4A0, 0x006390C3);  // 006390BE call 0x0045C4A0
    c.ecx = R32(c.esp + 0x1Cu);  // 006390C3 mov ecx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x10u);  // 006390C7 mov ebp, [esp+0x10]
    c.esi = c.ecx + c.ebp * 1;  // 006390CB lea esi, [ecx+ebp*1]
loc_006390CE:
    c.edx = c.esp + 0x3Cu;  // 006390CE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006390D2 push edx
    c.ecx = c.esi;  // 006390D3 mov ecx, esi
    CallAt(c, 0x00119C90, 0x006390DA);  // 006390D5 call 0x00119C90
    Push(c, 0x802168u);  // 006390DA push 0x802168
    Push(c, c.eax);  // 006390DF push eax
    W8(c.esp + 0xC8u, uint8_t(0xAu));  // 006390E0 mov byte ptr [esp+0xC8], 0x0A
    CallAt(c, 0x0011D7C0, 0x006390ED);  // 006390E8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006390ED add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 006390F0 lea ecx, [esp+0x3C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006390F4 mov bl, al
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 006390F6 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00639103);  // 006390FE call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00639174;  // 00639105 jz 0x00639174
    c.esi = R32(c.esp + 0xC8u);  // 00639107 mov esi, [esp+0xC8]
    Push(c, 0x40A00000u);  // 0063910E push 0x40A00000
    Push(c, 0x0u);  // 00639113 push 0x00
    Push(c, c.esi);  // 00639115 push esi
    CallAt(c, R32(0x922890u), 0x0063911C);  // 00639116 call [0x00922890]
    c.eax = c.esp + 0xA4u;  // 0063911C lea eax, [esp+0xA4]
    Push(c, 0x811920u);  // 00639123 push 0x811920
    Push(c, c.eax);  // 00639128 push eax
    CallAt(c, 0x0011D890, 0x0063912E);  // 00639129 call 0x0011D890
    c.eax = R32(c.eax);  // 0063912E mov eax, [eax]
    Push(c, c.eax);  // 00639130 push eax
    Push(c, c.esi);  // 00639131 push esi
    CallAt(c, R32(0x9221A4u), 0x00639138);  // 00639132 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00639138 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0063913D add esp, 0x1C
    if (c.eax != 0) {  // 00639142 jz 0x00639149
        c.ecx = c.eax + 0x4u;  // 00639144 lea ecx, [eax+0x04]
        goto loc_0063914B;  // 00639147 jmp 0x0063914B
    }
    c.ecx = 0u;  // 00639149 xor ecx, ecx
loc_0063914B:
    Push(c, 0x811914u);  // 0063914B push 0x811914
    Push(c, c.ecx);  // 00639150 push ecx
    c.ecx = R32(c.ecx);  // 00639151 mov ecx, [ecx]
    c.eax = c.esp;  // 00639153 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00639155 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00639159 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00639160);  // 0063915B call 0x0011E750
    Push(c, 0x41200000u);  // 00639160 push 0x41200000
    Push(c, c.esi);  // 00639165 push esi
    CallAt(c, R32(0x922894u), 0x0063916C);  // 00639166 call [0x00922894]
    c.esp = c.esp + 0x10u;  // 0063916C add esp, 0x10
    goto loc_00639776;  // 0063916F jmp 0x00639776
loc_00639174:
    c.ecx = R32(c.esp + 0x24u);  // 00639174 mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 00639178 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0063917D jb 0x00639194
        c.edx = c.edi + 0x3u;  // 0063917F lea edx, [edi+0x03]
        Push(c, c.edx);  // 00639182 push edx
        Push(c, c.edi);  // 00639183 push edi
        c.ecx = c.esp + 0x24u;  // 00639184 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C4A0, 0x0063918D);  // 00639188 call 0x0045C4A0
        c.eax = R32(c.esp + 0x1Cu);  // 0063918D mov eax, [esp+0x1C]
        c.esi = c.eax + c.ebp * 1;  // 00639191 lea esi, [eax+ebp*1]
    }
    c.ecx = c.esp + 0x5Cu;  // 00639194 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00639198 push ecx
    c.ecx = c.esi;  // 00639199 mov ecx, esi
    CallAt(c, 0x00119C90, 0x006391A0);  // 0063919B call 0x00119C90
    Push(c, 0x81190Cu);  // 006391A0 push 0x81190C
    Push(c, c.eax);  // 006391A5 push eax
    W8(c.esp + 0xC8u, uint8_t(0xBu));  // 006391A6 mov byte ptr [esp+0xC8], 0x0B
    CallAt(c, 0x0011D7C0, 0x006391B3);  // 006391AE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006391B3 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 006391B6 lea ecx, [esp+0x5C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006391BA mov bl, al
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 006391BC mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x006391C9);  // 006391C4 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00639319;  // 006391CB jz 0x00639319
    c.eax = R32(0x921F04u);  // 006391D1 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006391D8 jz 0x006391DF
        c.eax = c.eax + 0x4u;  // 006391DA add eax, 0x04
        goto loc_006391E1;  // 006391DD jmp 0x006391E1
    }
    c.eax = 0u;  // 006391DF xor eax, eax
loc_006391E1:
    c.esi = R32(c.eax);  // 006391E1 mov esi, [eax]
    Push(c, 0xCu);  // 006391E3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006391EB);  // 006391E5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006391EB add esp, 0x04
    if (c.eax != 0) {  // 006391F0 jz 0x00639204
        W32(c.eax, 0x7F5BA0u);  // 006391F2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x637DA0u);  // 006391F8 mov dword ptr [eax+0x04], 0x637DA0
        W32(c.eax + 0x8u, c.esi);  // 006391FF mov [eax+0x08], esi
        goto loc_00639206;  // 00639202 jmp 0x00639206
    }
    c.eax = 0u;  // 00639204 xor eax, eax
loc_00639206:
    Push(c, 0x0u);  // 00639206 push 0x00
    Push(c, c.eax);  // 00639208 push eax
    Push(c, c.esi);  // 00639209 push esi
    Push(c, 0x0u);  // 0063920A push 0x00
    Push(c, 0x0u);  // 0063920C push 0x00
    Push(c, 0x0u);  // 0063920E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00639216);  // 00639210 call [0x0092216C]
    c.esi = R32(c.esp + 0xE0u);  // 00639216 mov esi, [esp+0xE0]
    Push(c, 0x41C80000u);  // 0063921D push 0x41C80000
    Push(c, 0x0u);  // 00639222 push 0x00
    Push(c, c.esi);  // 00639224 push esi
    CallAt(c, R32(0x922890u), 0x0063922B);  // 00639225 call [0x00922890]
    c.esp = c.esp + 0x24u;  // 0063922B add esp, 0x24
    Push(c, 0x8118F0u);  // 0063922E push 0x8118F0
    c.ecx = c.esp + 0x58u;  // 00639233 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x0063923C);  // 00639237 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063923C mov edx, [0x00921F04]
    Push(c, c.eax);  // 00639242 push eax
    Push(c, c.ecx);  // 00639243 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00639244 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 0063924A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0063924C mov [esp+0x20], esp
    Push(c, 0x606840u);  // 00639250 push 0x606840
    Push(c, 0x0u);  // 00639255 push 0x00
    Push(c, 0x0u);  // 00639257 push 0x00
    Push(c, 0x0u);  // 00639259 push 0x00
    Push(c, 0x0u);  // 0063925B push 0x00
    W8(c.esp + 0xDCu, uint8_t(0xCu));  // 0063925D mov byte ptr [esp+0xDC], 0x0C
    W32(c.eax, c.ecx);  // 00639265 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0063926C);  // 00639267 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0063926C add esp, 0x1C
    c.ecx = c.esp + 0x54u;  // 0063926F lea ecx, [esp+0x54]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00639273 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00639280);  // 0063927B call 0x0011D640
    Push(c, 0x41200000u);  // 00639280 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0063928A);  // 00639285 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063928A add esp, 0x04
    Push(c, 0x8118D4u);  // 0063928D push 0x8118D4
    c.ecx = c.esp + 0x38u;  // 00639292 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0063929B);  // 00639296 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063929B mov edx, [0x00921F04]
    Push(c, c.eax);  // 006392A1 push eax
    Push(c, c.ecx);  // 006392A2 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 006392A3 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 006392A9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006392AB mov [esp+0x20], esp
    Push(c, 0x606840u);  // 006392AF push 0x606840
    Push(c, 0x0u);  // 006392B4 push 0x00
    Push(c, 0x0u);  // 006392B6 push 0x00
    Push(c, 0x0u);  // 006392B8 push 0x00
    Push(c, 0x0u);  // 006392BA push 0x00
    W8(c.esp + 0xDCu, uint8_t(0xDu));  // 006392BC mov byte ptr [esp+0xDC], 0x0D
    W32(c.eax, c.ecx);  // 006392C4 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006392CB);  // 006392C6 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006392CB add esp, 0x1C
    c.ecx = c.esp + 0x34u;  // 006392CE lea ecx, [esp+0x34]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 006392D2 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x006392DF);  // 006392DA call 0x0011D640
    c.eax = R32(0x921F04u);  // 006392DF mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006392E6 jz 0x006392ED
        c.eax = c.eax + 0x4u;  // 006392E8 add eax, 0x04
        goto loc_006392EF;  // 006392EB jmp 0x006392EF
    }
    c.eax = 0u;  // 006392ED xor eax, eax
loc_006392EF:
    c.edx = R32(c.eax);  // 006392EF mov edx, [eax]
    c.ecx = 0xD52CC6B7u;  // 006392F1 mov ecx, 0xD52CC6B7
    Push(c, c.ecx);  // 006392F6 push ecx
    Push(c, c.ecx);  // 006392F7 push ecx
    c.ecx = c.esp;  // 006392F8 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006392FA mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 006392FE mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00639305);  // 00639300 call 0x0011E570
    Push(c, 0x41200000u);  // 00639305 push 0x41200000
    Push(c, c.esi);  // 0063930A push esi
    CallAt(c, R32(0x922894u), 0x00639311);  // 0063930B call [0x00922894]
    c.esp = c.esp + 0x10u;  // 00639311 add esp, 0x10
    goto loc_00639776;  // 00639314 jmp 0x00639776
loc_00639319:
    c.ecx = R32(c.esp + 0x24u);  // 00639319 mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 0063931D lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 00639322 jb 0x00639339
        c.eax = c.edi + 0x3u;  // 00639324 lea eax, [edi+0x03]
        Push(c, c.eax);  // 00639327 push eax
        Push(c, c.edi);  // 00639328 push edi
        c.ecx = c.esp + 0x24u;  // 00639329 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C4A0, 0x00639332);  // 0063932D call 0x0045C4A0
        c.ecx = R32(c.esp + 0x1Cu);  // 00639332 mov ecx, [esp+0x1C]
        c.esi = c.ecx + c.ebp * 1;  // 00639336 lea esi, [ecx+ebp*1]
    }
    c.edx = c.esp + 0x58u;  // 00639339 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0063933D push edx
    c.ecx = c.esi;  // 0063933E mov ecx, esi
    CallAt(c, 0x00119C90, 0x00639345);  // 00639340 call 0x00119C90
    Push(c, 0x8118CCu);  // 00639345 push 0x8118CC
    Push(c, c.eax);  // 0063934A push eax
    W8(c.esp + 0xC8u, uint8_t(0xEu));  // 0063934B mov byte ptr [esp+0xC8], 0x0E
    CallAt(c, 0x0011D7C0, 0x00639358);  // 00639353 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639358 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 0063935B lea ecx, [esp+0x58]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0063935F mov bl, al
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00639361 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x0063936E);  // 00639369 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00639572;  // 00639370 jz 0x00639572
    c.eax = R32(0x921F04u);  // 00639376 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063937D jz 0x00639384
        c.eax = c.eax + 0x4u;  // 0063937F add eax, 0x04
        goto loc_00639386;  // 00639382 jmp 0x00639386
    }
    c.eax = 0u;  // 00639384 xor eax, eax
loc_00639386:
    c.esi = R32(c.eax);  // 00639386 mov esi, [eax]
    Push(c, 0xCu);  // 00639388 push 0x0C
    CallAt(c, R32(0x922928u), 0x00639390);  // 0063938A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00639390 add esp, 0x04
    if (c.eax != 0) {  // 00639395 jz 0x006393A9
        W32(c.eax, 0x7F5BA0u);  // 00639397 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x630C10u);  // 0063939D mov dword ptr [eax+0x04], 0x630C10
        W32(c.eax + 0x8u, c.esi);  // 006393A4 mov [eax+0x08], esi
        goto loc_006393AB;  // 006393A7 jmp 0x006393AB
    }
    c.eax = 0u;  // 006393A9 xor eax, eax
loc_006393AB:
    Push(c, 0x0u);  // 006393AB push 0x00
    Push(c, c.eax);  // 006393AD push eax
    Push(c, c.esi);  // 006393AE push esi
    Push(c, 0x0u);  // 006393AF push 0x00
    Push(c, 0x0u);  // 006393B1 push 0x00
    Push(c, 0x0u);  // 006393B3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006393BB);  // 006393B5 call [0x0092216C]
    c.esi = R32(c.esp + 0xE0u);  // 006393BB mov esi, [esp+0xE0]
    Push(c, 0x40A00000u);  // 006393C2 push 0x40A00000
    Push(c, 0x0u);  // 006393C7 push 0x00
    Push(c, c.esi);  // 006393C9 push esi
    CallAt(c, R32(0x922890u), 0x006393D0);  // 006393CA call [0x00922890]
    c.esp = c.esp + 0x24u;  // 006393D0 add esp, 0x24
    Push(c, 0x8118B0u);  // 006393D3 push 0x8118B0
    c.ecx = c.esp + 0x30u;  // 006393D8 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x006393E1);  // 006393DC call 0x0011EB50
    Push(c, c.eax);  // 006393E1 push eax
    Push(c, c.ecx);  // 006393E2 push ecx
    c.ecx = R32(0x921F04u);  // 006393E3 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 006393E9 mov edx, [ecx+0x960]
    c.eax = c.esp;  // 006393EF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006393F1 mov [esp+0x20], esp
    Push(c, 0x606840u);  // 006393F5 push 0x606840
    Push(c, 0x0u);  // 006393FA push 0x00
    Push(c, 0x0u);  // 006393FC push 0x00
    Push(c, 0x0u);  // 006393FE push 0x00
    Push(c, 0x0u);  // 00639400 push 0x00
    W8(c.esp + 0xDCu, uint8_t(0xFu));  // 00639402 mov byte ptr [esp+0xDC], 0x0F
    W32(c.eax, c.edx);  // 0063940A mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00639411);  // 0063940C call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00639411 add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 00639414 lea ecx, [esp+0x2C]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00639418 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00639425);  // 00639420 call 0x0011D640
    Push(c, 0x41200000u);  // 00639425 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0063942F);  // 0063942A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063942F add esp, 0x04
    Push(c, 0x811894u);  // 00639432 push 0x811894
    c.ecx = c.esp + 0x34u;  // 00639437 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00639440);  // 0063943B call 0x0011EB50
    Push(c, c.eax);  // 00639440 push eax
    Push(c, c.ecx);  // 00639441 push ecx
    c.ecx = R32(0x921F04u);  // 00639442 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00639448 mov edx, [ecx+0x960]
    c.eax = c.esp;  // 0063944E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00639450 mov [esp+0x20], esp
    Push(c, 0x606840u);  // 00639454 push 0x606840
    Push(c, 0x0u);  // 00639459 push 0x00
    Push(c, 0x0u);  // 0063945B push 0x00
    Push(c, 0x0u);  // 0063945D push 0x00
    Push(c, 0x0u);  // 0063945F push 0x00
    W8(c.esp + 0xDCu, uint8_t(0x10u));  // 00639461 mov byte ptr [esp+0xDC], 0x10
    W32(c.eax, c.edx);  // 00639469 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00639470);  // 0063946B call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00639470 add esp, 0x1C
    c.ecx = c.esp + 0x30u;  // 00639473 lea ecx, [esp+0x30]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00639477 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00639484);  // 0063947F call 0x0011D640
    Push(c, 0x41200000u);  // 00639484 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0063948E);  // 00639489 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063948E add esp, 0x04
    Push(c, 0x811878u);  // 00639491 push 0x811878
    c.ecx = c.esp + 0x2Cu;  // 00639496 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0063949F);  // 0063949A call 0x0011EB50
    Push(c, c.eax);  // 0063949F push eax
    Push(c, c.ecx);  // 006394A0 push ecx
    c.ecx = R32(0x921F04u);  // 006394A1 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 006394A7 mov edx, [ecx+0x960]
    c.eax = c.esp;  // 006394AD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006394AF mov [esp+0x20], esp
    Push(c, 0x606840u);  // 006394B3 push 0x606840
    Push(c, 0x0u);  // 006394B8 push 0x00
    Push(c, 0x0u);  // 006394BA push 0x00
    Push(c, 0x0u);  // 006394BC push 0x00
    Push(c, 0x0u);  // 006394BE push 0x00
    W8(c.esp + 0xDCu, uint8_t(0x11u));  // 006394C0 mov byte ptr [esp+0xDC], 0x11
    W32(c.eax, c.edx);  // 006394C8 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006394CF);  // 006394CA call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006394CF add esp, 0x1C
    c.ecx = c.esp + 0x28u;  // 006394D2 lea ecx, [esp+0x28]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 006394D6 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x006394E3);  // 006394DE call 0x0011D640
    c.eax = R32(0x921F04u);  // 006394E3 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006394EA jz 0x006394F1
        c.ecx = c.eax + 0x4u;  // 006394EC lea ecx, [eax+0x04]
        goto loc_006394F3;  // 006394EF jmp 0x006394F3
    }
    c.ecx = 0u;  // 006394F1 xor ecx, ecx
loc_006394F3:
    c.eax = 0xD52CC6B7u;  // 006394F3 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 006394F8 push eax
    Push(c, c.ecx);  // 006394F9 push ecx
    c.ecx = R32(c.ecx);  // 006394FA mov ecx, [ecx]
    c.eax = c.esp;  // 006394FC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006394FE mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00639502 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00639509);  // 00639504 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00639509 add esp, 0x08
    Push(c, 0x81185Cu);  // 0063950C push 0x81185C
    c.ecx = c.esp + 0x68u;  // 00639511 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0063951A);  // 00639515 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063951A mov edx, [0x00921F04]
    Push(c, c.eax);  // 00639520 push eax
    Push(c, c.ecx);  // 00639521 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00639522 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 00639528 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0063952A mov [esp+0x20], esp
    Push(c, 0x606840u);  // 0063952E push 0x606840
    Push(c, 0x0u);  // 00639533 push 0x00
    Push(c, 0x0u);  // 00639535 push 0x00
    Push(c, 0x0u);  // 00639537 push 0x00
    Push(c, 0x0u);  // 00639539 push 0x00
    W8(c.esp + 0xDCu, uint8_t(0x12u));  // 0063953B mov byte ptr [esp+0xDC], 0x12
    W32(c.eax, c.ecx);  // 00639543 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0063954A);  // 00639545 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0063954A add esp, 0x1C
    c.ecx = c.esp + 0x64u;  // 0063954D lea ecx, [esp+0x64]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00639551 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x0063955E);  // 00639559 call 0x0011D640
    Push(c, 0x41200000u);  // 0063955E push 0x41200000
    Push(c, c.esi);  // 00639563 push esi
    CallAt(c, R32(0x922894u), 0x0063956A);  // 00639564 call [0x00922894]
    c.esp = c.esp + 0x8u;  // 0063956A add esp, 0x08
    goto loc_00639776;  // 0063956D jmp 0x00639776
loc_00639572:
    c.ecx = R32(c.esp + 0x24u);  // 00639572 mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 00639576 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0063957B jb 0x00639592
        c.edx = c.edi + 0x3u;  // 0063957D lea edx, [edi+0x03]
        Push(c, c.edx);  // 00639580 push edx
        Push(c, c.edi);  // 00639581 push edi
        c.ecx = c.esp + 0x24u;  // 00639582 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C4A0, 0x0063958B);  // 00639586 call 0x0045C4A0
        c.eax = R32(c.esp + 0x1Cu);  // 0063958B mov eax, [esp+0x1C]
        c.esi = c.eax + c.ebp * 1;  // 0063958F lea esi, [eax+ebp*1]
    }
    c.ecx = c.esp + 0x74u;  // 00639592 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00639596 push ecx
    c.ecx = c.esi;  // 00639597 mov ecx, esi
    CallAt(c, 0x00119C90, 0x0063959E);  // 00639599 call 0x00119C90
    Push(c, 0x7FAACCu);  // 0063959E push 0x7FAACC
    Push(c, c.eax);  // 006395A3 push eax
    W8(c.esp + 0xC8u, uint8_t(0x13u));  // 006395A4 mov byte ptr [esp+0xC8], 0x13
    CallAt(c, 0x0011D7C0, 0x006395B1);  // 006395AC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006395B1 add esp, 0x08
    c.ecx = c.esp + 0x74u;  // 006395B4 lea ecx, [esp+0x74]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006395B8 mov bl, al
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 006395BA mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x006395C7);  // 006395C2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006396C2;  // 006395C9 jz 0x006396C2
    LoadSS(c, 0, R32(0x83EB24u));  // 006395CF movss xmm0, dword ptr [0x0083EB24]
    c.edi = R32(c.esp + 0xC8u);  // 006395D7 mov edi, [esp+0xC8]
    c.edx = c.esp + 0x60u;  // 006395DE lea edx, [esp+0x60]
    Push(c, c.edx);  // 006395E2 push edx
    c.eax = c.esp + 0x74u;  // 006395E3 lea eax, [esp+0x74]
    Push(c, c.eax);  // 006395E7 push eax
    c.ecx = c.esp + 0x20u;  // 006395E8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006395EC push ecx
    c.edx = c.esp + 0x74u;  // 006395ED lea edx, [esp+0x74]
    Push(c, c.edx);  // 006395F1 push edx
    c.eax = c.esp + 0x7Cu;  // 006395F2 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 006395F6 push eax
    Push(c, 0x922EBCu);  // 006395F7 push 0x922EBC
    Push(c, c.ecx);  // 006395FC push ecx
    c.eax = c.esp;  // 006395FD mov eax, esp
    W32(c.esp + 0xB8u, c.esp);  // 006395FF mov [esp+0xB8], esp
    Push(c, 0x171920u);  // 00639606 push 0x171920
    Push(c, 0x0u);  // 0063960B push 0x00
    Push(c, 0x0u);  // 0063960D push 0x00
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0063960F movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(0x83ED2Cu));  // 00639618 movss xmm0, dword ptr [0x0083ED2C]
    Push(c, 0x0u);  // 00639620 push 0x00
    Push(c, 0x0u);  // 00639622 push 0x00
    W32(c.esp + 0x90u, 0x32u);  // 00639624 mov dword ptr [esp+0x90], 0x32
    W32(c.esp + 0xA0u, 0x78u);  // 0063962F mov dword ptr [esp+0xA0], 0x78
    W32(c.esp + 0x48u, 0x1F4u);  // 0063963A mov dword ptr [esp+0x48], 0x1F4
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00639642 movss [esp+0x9C], xmm0
    W32(c.eax, c.edi);  // 0063964B mov [eax], edi
    CallAt(c, 0x0045B8F0, 0x00639652);  // 0063964D call 0x0045B8F0
    c.eax = R32(0x921F04u);  // 00639652 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00639657 add esp, 0x30
    if (c.eax != 0) {  // 0063965C jz 0x00639663
        c.esi = c.eax + 0x4u;  // 0063965E lea esi, [eax+0x04]
        goto loc_00639665;  // 00639661 jmp 0x00639665
    }
    c.esi = 0u;  // 00639663 xor esi, esi
loc_00639665:
    c.ecx = c.esp + 0x94u;  // 00639665 lea ecx, [esp+0x94]
    Push(c, 0x80EC9Cu);  // 0063966C push 0x80EC9C
    Push(c, c.ecx);  // 00639671 push ecx
    CallAt(c, 0x0011D890, 0x00639677);  // 00639672 call 0x0011D890
    c.eax = R32(c.eax);  // 00639677 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00639679 mov ecx, [esi]
    Push(c, c.eax);  // 0063967B push eax
    Push(c, c.ecx);  // 0063967C push ecx
    CallAt(c, R32(0x9221A4u), 0x00639683);  // 0063967D call [0x009221A4]
    Push(c, 0x10u);  // 00639683 push 0x10
    CallAt(c, R32(0x922928u), 0x0063968B);  // 00639685 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0063968B add esp, 0x14
    if (c.eax != 0) {  // 00639690 jz 0x006396A8
        W32(c.eax, 0x7F4ADCu);  // 00639692 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x134540u);  // 00639698 mov dword ptr [eax+0x04], 0x134540
        W32(c.eax + 0x8u, c.edi);  // 0063969F mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006396A2 mov byte ptr [eax+0x0C], 0x01
        goto loc_006396AA;  // 006396A6 jmp 0x006396AA
    }
    c.eax = 0u;  // 006396A8 xor eax, eax
loc_006396AA:
    Push(c, 0x0u);  // 006396AA push 0x00
    Push(c, c.eax);  // 006396AC push eax
    Push(c, c.edi);  // 006396AD push edi
    Push(c, 0x0u);  // 006396AE push 0x00
    Push(c, 0x0u);  // 006396B0 push 0x00
    Push(c, 0x0u);  // 006396B2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006396BA);  // 006396B4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006396BA add esp, 0x18
    goto loc_00639776;  // 006396BD jmp 0x00639776
loc_006396C2:
    c.ecx = R32(c.esp + 0x24u);  // 006396C2 mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 006396C6 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 006396CB jb 0x006396E2
        c.edx = c.edi + 0x3u;  // 006396CD lea edx, [edi+0x03]
        Push(c, c.edx);  // 006396D0 push edx
        Push(c, c.edi);  // 006396D1 push edi
        c.ecx = c.esp + 0x24u;  // 006396D2 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C4A0, 0x006396DB);  // 006396D6 call 0x0045C4A0
        c.eax = R32(c.esp + 0x1Cu);  // 006396DB mov eax, [esp+0x1C]
        c.esi = c.eax + c.ebp * 1;  // 006396DF lea esi, [eax+ebp*1]
    }
    c.ecx = c.esp + 0x78u;  // 006396E2 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 006396E6 push ecx
    c.ecx = c.esi;  // 006396E7 mov ecx, esi
    CallAt(c, 0x00119C90, 0x006396EE);  // 006396E9 call 0x00119C90
    Push(c, 0x811850u);  // 006396EE push 0x811850
    Push(c, c.eax);  // 006396F3 push eax
    W8(c.esp + 0xC8u, uint8_t(0x14u));  // 006396F4 mov byte ptr [esp+0xC8], 0x14
    CallAt(c, 0x0011D7C0, 0x00639701);  // 006396FC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639701 add esp, 0x08
    c.ecx = c.esp + 0x78u;  // 00639704 lea ecx, [esp+0x78]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00639708 mov bl, al
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 0063970A mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00639717);  // 00639712 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00639776;  // 00639719 jnz 0x00639776
    c.eax = R32(c.esp + 0x14u);  // 0063971B mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x24u);  // 0063971F mov edx, [esp+0x24]
    c.ecx = c.eax - 0x1u;  // 00639723 lea ecx, [eax-0x01]
    if (c.ecx >= c.edx) {  // 00639728 jb 0x00639743
        c.edx = c.eax + 0x3u;  // 0063972A lea edx, [eax+0x03]
        Push(c, c.edx);  // 0063972D push edx
        Push(c, c.eax);  // 0063972E push eax
        c.ecx = c.esp + 0x24u;  // 0063972F lea ecx, [esp+0x24]
        CallAt(c, 0x0045C4A0, 0x00639738);  // 00639733 call 0x0045C4A0
        c.eax = R32(c.esp + 0x1Cu);  // 00639738 mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x10u);  // 0063973C mov ecx, [esp+0x10]
        c.esi = c.ecx + c.eax * 1;  // 00639740 lea esi, [ecx+eax*1]
    }
    c.edx = c.esp + 0x4Cu;  // 00639743 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00639747 push edx
    c.ecx = c.esi;  // 00639748 mov ecx, esi
    CallAt(c, 0x00119C90, 0x0063974F);  // 0063974A call 0x00119C90
    Push(c, 0x811844u);  // 0063974F push 0x811844
    Push(c, c.eax);  // 00639754 push eax
    W8(c.esp + 0xC8u, uint8_t(0x15u));  // 00639755 mov byte ptr [esp+0xC8], 0x15
    CallAt(c, 0x0011D7C0, 0x00639762);  // 0063975D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639762 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 00639765 lea ecx, [esp+0x4C]
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 00639769 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00639776);  // 00639771 call 0x0011D640
loc_00639776:
    c.eax = R32(c.esp + 0x14u);  // 00639776 mov eax, [esp+0x14]
    c.esi = R32(c.esp + 0x10u);  // 0063977A mov esi, [esp+0x10]
    c.edx = R32(c.esp + 0x24u);  // 0063977E mov edx, [esp+0x24]
    c.eax = c.eax + 1u;  // 00639782 inc eax
    c.esi = c.esi + 0x4u;  // 00639783 add esi, 0x04
    W32(c.esp + 0x14u, c.eax);  // 00639786 mov [esp+0x14], eax
    c.eax = c.eax - 1u;  // 0063978A dec eax
    c.ecx = 0u;  // 0063978B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0063978F setl cl
    W32(c.esp + 0x10u, c.esi);  // 00639792 mov [esp+0x10], esi
    c.eax = c.ecx;  // 00639796 mov eax, ecx
    if (c.eax != 0) goto loc_00638F39;  // 0063979A jnz 0x00638F39
loc_006397A0:
    c.eax = R32(c.esp + 0x1Cu);  // 006397A0 mov eax, [esp+0x1C]
    ua = c.eax;
    W8(c.esp + 0xC0u, uint8_t(0x0u));  // 006397A6 mov byte ptr [esp+0xC0], 0x00
    if (ua != 0) {  // 006397AE jz 0x006397B9
        Push(c, c.eax);  // 006397B0 push eax
        CallAt(c, 0x002F5E10, 0x006397B6);  // 006397B1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006397B6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 006397B9 mov eax, [esp+0x40]
    W32(c.esp + 0xC0u, 0xFFFFFFFFu);  // 006397BD mov dword ptr [esp+0xC0], 0xFFFFFFFF
    zf = c.eax == 0;  // 006397C8 test eax, eax
loc_006397CA:
    if (!zf) {  // 006397CA jz 0x006397D5
        Push(c, c.eax);  // 006397CC push eax
        CallAt(c, 0x002F5E10, 0x006397D2);  // 006397CD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006397D2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xB8u);  // 006397D5 mov ecx, [esp+0xB8]
    c.edi = Pop(c);  // 006397DC pop edi
    c.esi = Pop(c);  // 006397DD pop esi
    c.ebp = Pop(c);  // 006397DE pop ebp
    W32(c.fs_base, c.ecx);  // 006397DF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006397E6 pop ebx
    c.esp = c.esp + 0xB4u;  // 006397E7 add esp, 0xB4
    return Ret(c);  // 006397ED ret
}

// Bro_pianlupo__event6_think (0063E4C0): calls the script interface's GScr_GetEntArray ("ev6_start_battle"), Scr_HashName ("piano_lupo::event6_think"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (3 times), the script interface's GScr_GetEntArray ("ev6_fence1_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_fence2_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("remove 6b planes"), the script interface's Scr_QueueNotify, Scr_HashName ("naval guy move up 7"), the script interface's Scr_QueueNotify, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("squad1 end", "ev6_squad1"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("squad2 end", "ev6_squad2"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SUP_03_KeepFiring"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_ManImgood"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_BLO_Nevermissa"), Scr_Wait, Scr_HashName ("squad1 end"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_MVT_01_GetTheLead"), BroLvl_piano_lupo_WaitLoop_621860, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("squad3 end", "ev6_squad3"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SUP_08_PourItOn"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Howdoyalikethat"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_HAW_Icoulduses"), Scr_Wait, Scr_HashName ("squad2 end"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("PIA_E07L03_HAW_ClearThose"), BroLvl_piano_lupo_WaitLoop_621860, BroLvl_piano_lupo_VehicleEventThread ("ev6_hano1", "ev6_halftrack1", "hanomag_ev6"), the script interface's GScr_Vehicle_Clear200, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlayLoopSound ("PIA_Hanomag_1"), Scr_WaitTill, the script interface's GScr_StopSound, BroLvl_piano_lupo_WaitLoop_621860, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("squad4 end", "ev6_squad4"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_SUP_10_StackEmLik"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_HAW_HaDidjasee"), Scr_Wait, Scr_HashName ("squad3 end"), the script interface's Scr_QueueNotify, Scr_HashName ("squad4 end"), the script interface's Scr_QueueNotify, BroLvl_piano_lupo_WaitLoop_621860, BroLvl_piano_lupo_VehicleEventThread ("ev6_hano2", "ev6_halftrack2", "hanomag_ev6"), the script interface's GScr_Vehicle_Clear200, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlayLoopSound ("PIA_Hanomag_2"), Scr_WaitTill, the script interface's GScr_StopSound, BroLvl_piano_lupo_WaitLoop_621860, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("PIA_E07L04_HAW_DontSlowDo"), the script interface's GScr_GetEntArray ("ev6_door_yeah"), the script interface's Ent_RotateYaw, the script interface's GScr_ConnectPaths, Scr_Wait, Scr_HashName ("event 6 fight over"), the script interface's Scr_QueueNotify, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, Scr_HashName ("naval guy move up 8"), the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_end_mortar_line1"), the script interface's GScr_GetEntArray ("ev6_end_mortar_line2"), the script interface's GScr_GetEntArray ("ev6_end_mortar_line3"), the script interface's GScr_GetEntArray ("ev6_end_mortar_line4"), Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE (2 times), a tail jump to 0x63F501, Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE, a tail jump to 0x63F585, Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_INA_03_Mortars"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_MVT_04_LetsGo"), Scr_WaitTill, a tail jump to 0x63F70D, the script interface's ScrIface_Alloc, a tail jump to 0x63F732, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_start_battle"), the script interface's ScrIface_Alloc, a tail jump to 0x63F796, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x60B1C519, 0xA7CCEF47, 0x5DC0477D, 0x41200000, 0x40A00000, 0x40400000, 0x40000000, 0x25635B90, 0x3DCCCCCD, 0x3F000000, 0xC2B40000, 0xD52CC6B7, 0x3F400000, 0x3F800000); threads of BroScr_SquadManagerSpawnSquad, BroScr_PathMoverFromTargetChain; in an SEH frame, its script strings released
void Bro_pianlupo__event6_think(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0063E4C0 push 0xFFFFFFFF
    Push(c, 0x356F91u);  // 0063E4C2 push 0x356F91
    c.eax = R32(c.fs_base);  // 0063E4C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063E4CD push eax
    W32(c.fs_base, c.esp);  // 0063E4CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0063E4D5 sub esp, 0x30
    Push(c, c.ebx);  // 0063E4D8 push ebx
    Push(c, c.ebp);  // 0063E4D9 push ebp
    Push(c, c.esi);  // 0063E4DA push esi
    Push(c, c.edi);  // 0063E4DB push edi
    Push(c, 0x810E98u);  // 0063E4DC push 0x810E98
    c.ecx = c.esp + 0x14u;  // 0063E4E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063E4EA);  // 0063E4E5 call 0x0011EB50
    Push(c, 0x0u);  // 0063E4EA push 0x00
    Push(c, 0x0u);  // 0063E4EC push 0x00
    Push(c, 0x0u);  // 0063E4EE push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063E4F0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063E4F4 push 0xD786B4C
    Push(c, c.eax);  // 0063E4F9 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 0063E4FA mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0063E508);  // 0063E502 call [0x009221C4]
    c.ecx = c.esp + 0x4Cu;  // 0063E508 lea ecx, [esp+0x4C]
    Push(c, 0x81204Cu);  // 0063E50C push 0x81204C
    Push(c, c.ecx);  // 0063E511 push ecx
    c.esi = c.eax;  // 0063E512 mov esi, eax
    CallAt(c, 0x0011D890, 0x0063E519);  // 0063E514 call 0x0011D890
    c.eax = R32(c.eax);  // 0063E519 mov eax, [eax]
    Push(c, c.eax);  // 0063E51B push eax
    Push(c, 0xE2A210CFu);  // 0063E51C push 0xE2A210CF
    Push(c, c.esi);  // 0063E521 push esi
    CallAt(c, R32(0x9221C0u), 0x0063E528);  // 0063E522 call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0063E528 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0063E52B add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0063E52E lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0063E532 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E53B);  // 0063E536 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0063E53B mov edx, [0x00921F04]
    W8(c.edx + 0x950u, uint8_t(0x0u));  // 0063E541 mov byte ptr [edx+0x950], 0x00
    c.eax = R32(0x921F04u);  // 0063E548 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063E54F jz 0x0063E556
        c.eax = c.eax + 0x4u;  // 0063E551 add eax, 0x04
        goto loc_0063E558;  // 0063E554 jmp 0x0063E558
    }
    c.eax = 0u;  // 0063E556 xor eax, eax
loc_0063E558:
    c.eax = R32(c.eax);  // 0063E558 mov eax, [eax]
    Push(c, 0x60B1C519u);  // 0063E55A push 0x60B1C519
    Push(c, c.eax);  // 0063E55F push eax
    CallAt(c, R32(0x9221A4u), 0x0063E566);  // 0063E560 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0063E566 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063E56B add esp, 0x08
    if (c.eax != 0) {  // 0063E570 jz 0x0063E577
        c.eax = c.eax + 0x4u;  // 0063E572 add eax, 0x04
        goto loc_0063E579;  // 0063E575 jmp 0x0063E579
    }
    c.eax = 0u;  // 0063E577 xor eax, eax
loc_0063E579:
    c.eax = R32(c.eax);  // 0063E579 mov eax, [eax]
    Push(c, 0xA7CCEF47u);  // 0063E57B push 0xA7CCEF47
    Push(c, c.eax);  // 0063E580 push eax
    CallAt(c, R32(0x9221A4u), 0x0063E587);  // 0063E581 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0063E587 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063E58C add esp, 0x08
    if (c.eax != 0) {  // 0063E591 jz 0x0063E598
        c.eax = c.eax + 0x4u;  // 0063E593 add eax, 0x04
        goto loc_0063E59A;  // 0063E596 jmp 0x0063E59A
    }
    c.eax = 0u;  // 0063E598 xor eax, eax
loc_0063E59A:
    c.eax = R32(c.eax);  // 0063E59A mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0063E59C push 0x5DC0477D
    Push(c, c.eax);  // 0063E5A1 push eax
    CallAt(c, R32(0x9221A4u), 0x0063E5A8);  // 0063E5A2 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0063E5A8 add esp, 0x08
    Push(c, 0x81203Cu);  // 0063E5AB push 0x81203C
    c.ecx = c.esp + 0x18u;  // 0063E5B0 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, 0x603F20u);  // 0063E5B4 mov dword ptr [esp+0x14], 0x603F20
    CallAt(c, 0x0011EB50, 0x0063E5C1);  // 0063E5BC call 0x0011EB50
    Push(c, 0x0u);  // 0063E5C1 push 0x00
    Push(c, 0x0u);  // 0063E5C3 push 0x00
    Push(c, 0x0u);  // 0063E5C5 push 0x00
    c.eax = c.esp + 0x20u;  // 0063E5C7 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063E5CB push 0xD786B4C
    Push(c, c.eax);  // 0063E5D0 push eax
    W32(c.esp + 0x5Cu, 0x1u);  // 0063E5D1 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0063E5DF);  // 0063E5D9 call [0x009221C4]
    Push(c, 0xCu);  // 0063E5DF push 0x0C
    c.edi = c.eax;  // 0063E5E1 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0063E5E9);  // 0063E5E3 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0063E5E9 add esp, 0x18
    ua = c.eax;
    c.ebx = 0x603E20u;  // 0063E5EE mov ebx, 0x603E20
    if (ua != 0) {  // 0063E5F3 jz 0x0063E603
        W32(c.eax, 0x7F5BA0u);  // 0063E5F5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0063E5FB mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0063E5FE mov [eax+0x08], edi
        goto loc_0063E605;  // 0063E601 jmp 0x0063E605
    }
    c.eax = 0u;  // 0063E603 xor eax, eax
loc_0063E605:
    Push(c, 0x0u);  // 0063E605 push 0x00
    Push(c, c.eax);  // 0063E607 push eax
    Push(c, c.edi);  // 0063E608 push edi
    Push(c, 0x0u);  // 0063E609 push 0x00
    Push(c, 0x0u);  // 0063E60B push 0x00
    Push(c, 0x0u);  // 0063E60D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063E615);  // 0063E60F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063E615 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0063E618 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063E61C mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E625);  // 0063E620 call 0x0011D640
    Push(c, 0x81202Cu);  // 0063E625 push 0x81202C
    c.ecx = c.esp + 0x18u;  // 0063E62A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063E633);  // 0063E62E call 0x0011EB50
    Push(c, 0x0u);  // 0063E633 push 0x00
    Push(c, 0x0u);  // 0063E635 push 0x00
    Push(c, 0x0u);  // 0063E637 push 0x00
    c.ecx = c.esp + 0x20u;  // 0063E639 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063E63D push 0xD786B4C
    Push(c, c.ecx);  // 0063E642 push ecx
    W32(c.esp + 0x5Cu, 0x2u);  // 0063E643 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0063E651);  // 0063E64B call [0x009221C4]
    Push(c, 0xCu);  // 0063E651 push 0x0C
    c.edi = c.eax;  // 0063E653 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0063E65B);  // 0063E655 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0063E65B add esp, 0x18
    if (c.eax != 0) {  // 0063E660 jz 0x0063E670
        W32(c.eax, 0x7F5BA0u);  // 0063E662 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0063E668 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0063E66B mov [eax+0x08], edi
        goto loc_0063E672;  // 0063E66E jmp 0x0063E672
    }
    c.eax = 0u;  // 0063E670 xor eax, eax
loc_0063E672:
    Push(c, 0x0u);  // 0063E672 push 0x00
    Push(c, c.eax);  // 0063E674 push eax
    Push(c, c.edi);  // 0063E675 push edi
    Push(c, 0x0u);  // 0063E676 push 0x00
    Push(c, 0x0u);  // 0063E678 push 0x00
    Push(c, 0x0u);  // 0063E67A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063E682);  // 0063E67C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063E682 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0063E685 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063E689 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E692);  // 0063E68D call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063E692 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063E699 jz 0x0063E6A0
        c.edi = c.eax + 0x4u;  // 0063E69B lea edi, [eax+0x04]
        goto loc_0063E6A2;  // 0063E69E jmp 0x0063E6A2
    }
    c.edi = 0u;  // 0063E6A0 xor edi, edi
loc_0063E6A2:
    c.edx = c.esp + 0x38u;  // 0063E6A2 lea edx, [esp+0x38]
    Push(c, 0x80DE9Cu);  // 0063E6A6 push 0x80DE9C
    Push(c, c.edx);  // 0063E6AB push edx
    CallAt(c, 0x0011D890, 0x0063E6B1);  // 0063E6AC call 0x0011D890
    c.eax = R32(c.eax);  // 0063E6B1 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063E6B3 mov ecx, [edi]
    Push(c, c.eax);  // 0063E6B5 push eax
    Push(c, c.ecx);  // 0063E6B6 push ecx
    CallAt(c, R32(0x9221A4u), 0x0063E6BD);  // 0063E6B7 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0063E6BD mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0063E6C2 add esp, 0x10
    if (c.eax != 0) {  // 0063E6C7 jz 0x0063E6CE
        c.edi = c.eax + 0x4u;  // 0063E6C9 lea edi, [eax+0x04]
        goto loc_0063E6D0;  // 0063E6CC jmp 0x0063E6D0
    }
    c.edi = 0u;  // 0063E6CE xor edi, edi
loc_0063E6D0:
    c.eax = c.esp + 0x38u;  // 0063E6D0 lea eax, [esp+0x38]
    Push(c, 0x80E1E0u);  // 0063E6D4 push 0x80E1E0
    Push(c, c.eax);  // 0063E6D9 push eax
    CallAt(c, 0x0011D890, 0x0063E6DF);  // 0063E6DA call 0x0011D890
    c.eax = R32(c.eax);  // 0063E6DF mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063E6E1 mov ecx, [edi]
    Push(c, c.eax);  // 0063E6E3 push eax
    Push(c, c.ecx);  // 0063E6E4 push ecx
    CallAt(c, R32(0x9221A4u), 0x0063E6EB);  // 0063E6E5 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0063E6EB mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0063E6F0 add esp, 0x10
    if (c.eax != 0) {  // 0063E6F5 jz 0x0063E6FC
        c.ebx = c.eax + 0x4u;  // 0063E6F7 lea ebx, [eax+0x04]
        goto loc_0063E6FE;  // 0063E6FA jmp 0x0063E6FE
    }
    c.ebx = 0u;  // 0063E6FC xor ebx, ebx
loc_0063E6FE:
    Push(c, 0x812020u);  // 0063E6FE push 0x812020
    c.ecx = c.esp + 0x2Cu;  // 0063E703 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0063E70C);  // 0063E707 call 0x0011EB50
    c.edi = c.eax;  // 0063E70C mov edi, eax
    c.ebp = 0x3u;  // 0063E70E mov ebp, 0x03
    Push(c, 0x812014u);  // 0063E713 push 0x812014
    c.ecx = c.esp + 0x28u;  // 0063E718 lea ecx, [esp+0x28]
    W32(c.esp + 0x4Cu, c.ebp);  // 0063E71C mov [esp+0x4C], ebp
    CallAt(c, 0x0011EB50, 0x0063E725);  // 0063E720 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 0063E725 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.esp + 0x10u;  // 0063E72D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0063E731 push ecx
    c.edx = c.esp + 0x18u;  // 0063E732 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0063E736 push edx
    Push(c, c.edi);  // 0063E737 push edi
    c.ecx = c.esp + 0x28u;  // 0063E738 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0063E73C push ecx
    c.edx = c.esp + 0x30u;  // 0063E73D lea edx, [esp+0x30]
    Push(c, c.edx);  // 0063E741 push edx
    Push(c, c.eax);  // 0063E742 push eax
    Push(c, c.ecx);  // 0063E743 push ecx
    c.ecx = R32(c.ebx);  // 0063E744 mov ecx, [ebx]
    c.eax = c.esp;  // 0063E746 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0063E748 mov [esp+0x54], esp
    Push(c, 0x14C5A0u);  // 0063E74C push 0x14C5A0
    Push(c, 0x0u);  // 0063E751 push 0x00
    Push(c, 0x0u);  // 0063E753 push 0x00
    Push(c, 0x0u);  // 0063E755 push 0x00
    Push(c, 0x0u);  // 0063E757 push 0x00
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 0063E759 mov byte ptr [esp+0x78], 0x04
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0063E75E movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, c.ebp);  // 0063E764 mov [esp+0x4C], ebp
    W32(c.esp + 0x50u, 0x1u);  // 0063E768 mov dword ptr [esp+0x50], 0x01
    W32(c.eax, c.ecx);  // 0063E770 mov [eax], ecx
    CallAt(c, 0x00660320, 0x0063E777);  // 0063E772 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0063E777 add esp, 0x30
    c.ecx = c.esp + 0x24u;  // 0063E77A lea ecx, [esp+0x24]
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0063E77E mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x0063E788);  // 0063E783 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0063E788 lea ecx, [esp+0x28]
    W32(c.esp + 0x48u, c.esi);  // 0063E78C mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E795);  // 0063E790 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063E795 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063E79C jz 0x0063E7A3
        c.ebp = c.eax + 0x4u;  // 0063E79E lea ebp, [eax+0x04]
        goto loc_0063E7A5;  // 0063E7A1 jmp 0x0063E7A5
    }
    c.ebp = 0u;  // 0063E7A3 xor ebp, ebp
loc_0063E7A5:
    Push(c, 0x812008u);  // 0063E7A5 push 0x812008
    c.ecx = c.esp + 0x18u;  // 0063E7AA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063E7B3);  // 0063E7AE call 0x0011EB50
    c.edi = c.eax;  // 0063E7B3 mov edi, eax
    c.ebx = 0x5u;  // 0063E7B5 mov ebx, 0x05
    Push(c, 0x811FFCu);  // 0063E7BA push 0x811FFC
    c.ecx = c.esp + 0x20u;  // 0063E7BF lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 0063E7C3 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0063E7CC);  // 0063E7C7 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 0063E7CC movss xmm0, dword ptr [0x0083EB24]
    c.edx = c.esp + 0x10u;  // 0063E7D4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0063E7D8 push edx
    c.ecx = c.esp + 0x2Cu;  // 0063E7D9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0063E7DD push ecx
    Push(c, c.edi);  // 0063E7DE push edi
    c.edx = c.esp + 0x30u;  // 0063E7DF lea edx, [esp+0x30]
    Push(c, c.edx);  // 0063E7E3 push edx
    c.edx = R32(c.ebp);  // 0063E7E4 mov edx, [ebp]
    c.ecx = c.esp + 0x30u;  // 0063E7E7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0063E7EB push ecx
    Push(c, c.eax);  // 0063E7EC push eax
    Push(c, c.ecx);  // 0063E7ED push ecx
    c.eax = c.esp;  // 0063E7EE mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0063E7F0 mov [esp+0x54], esp
    Push(c, 0x14C5A0u);  // 0063E7F4 push 0x14C5A0
    Push(c, 0x0u);  // 0063E7F9 push 0x00
    Push(c, 0x0u);  // 0063E7FB push 0x00
    Push(c, 0x0u);  // 0063E7FD push 0x00
    Push(c, 0x0u);  // 0063E7FF push 0x00
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0063E801 mov byte ptr [esp+0x78], 0x06
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0063E806 movss [esp+0x58], xmm0
    W32(c.esp + 0x54u, 0x3u);  // 0063E80C mov dword ptr [esp+0x54], 0x03
    W32(c.esp + 0x50u, 0x1u);  // 0063E814 mov dword ptr [esp+0x50], 0x01
    W32(c.eax, c.edx);  // 0063E81C mov [eax], edx
    CallAt(c, 0x00660320, 0x0063E823);  // 0063E81E call 0x00660320
    c.esp = c.esp + 0x30u;  // 0063E823 add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 0063E826 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0063E82A mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0063E833);  // 0063E82E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0063E833 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063E837 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E840);  // 0063E83B call 0x0011D640
    Push(c, 0x41200000u);  // 0063E840 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0063E84A);  // 0063E845 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063E84A add esp, 0x04
    Push(c, 0x811FE0u);  // 0063E84D push 0x811FE0
    c.ecx = c.esp + 0x18u;  // 0063E852 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063E85B);  // 0063E856 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063E85B mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0063E860 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0063E866 push 0x00
    Push(c, 0x0u);  // 0063E868 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063E86A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063E86E push ecx
    Push(c, c.eax);  // 0063E86F push eax
    W32(c.esp + 0x58u, 0x7u);  // 0063E870 mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x92220Cu), 0x0063E87E);  // 0063E878 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063E87E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063E881 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063E885 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E88E);  // 0063E889 call 0x0011D640
    Push(c, 0x40A00000u);  // 0063E88E push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063E898);  // 0063E893 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063E898 add esp, 0x04
    Push(c, 0x809020u);  // 0063E89B push 0x809020
    c.ecx = c.esp + 0x18u;  // 0063E8A0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063E8A9);  // 0063E8A4 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063E8A9 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0063E8AF mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0063E8B5 push 0x00
    Push(c, 0x0u);  // 0063E8B7 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063E8B9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063E8BD push ecx
    Push(c, c.eax);  // 0063E8BE push eax
    W32(c.esp + 0x58u, 0x8u);  // 0063E8BF mov dword ptr [esp+0x58], 0x08
    CallAt(c, R32(0x92220Cu), 0x0063E8CD);  // 0063E8C7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063E8CD add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063E8D0 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063E8D4 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E8DD);  // 0063E8D8 call 0x0011D640
    Push(c, 0x40400000u);  // 0063E8DD push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0063E8E7);  // 0063E8E2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063E8E7 add esp, 0x04
    Push(c, 0x80A6D8u);  // 0063E8EA push 0x80A6D8
    c.ecx = c.esp + 0x18u;  // 0063E8EF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063E8F8);  // 0063E8F3 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063E8F8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0063E8FE mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0063E904 push 0x00
    Push(c, 0x0u);  // 0063E906 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063E908 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063E90C push ecx
    Push(c, c.eax);  // 0063E90D push eax
    W32(c.esp + 0x58u, 0x9u);  // 0063E90E mov dword ptr [esp+0x58], 0x09
    CallAt(c, R32(0x92220Cu), 0x0063E91C);  // 0063E916 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063E91C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063E91F lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063E923 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E92C);  // 0063E927 call 0x0011D640
    Push(c, 0x40000000u);  // 0063E92C push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0063E936);  // 0063E931 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063E936 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0063E93B add esp, 0x04
    if (c.eax != 0) {  // 0063E940 jz 0x0063E947
        c.edi = c.eax + 0x4u;  // 0063E942 lea edi, [eax+0x04]
        goto loc_0063E949;  // 0063E945 jmp 0x0063E949
    }
    c.edi = 0u;  // 0063E947 xor edi, edi
loc_0063E949:
    c.edx = c.esp + 0x38u;  // 0063E949 lea edx, [esp+0x38]
    Push(c, 0x812020u);  // 0063E94D push 0x812020
    Push(c, c.edx);  // 0063E952 push edx
    CallAt(c, 0x0011D890, 0x0063E958);  // 0063E953 call 0x0011D890
    c.eax = R32(c.eax);  // 0063E958 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063E95A mov ecx, [edi]
    Push(c, c.eax);  // 0063E95C push eax
    Push(c, c.ecx);  // 0063E95D push ecx
    CallAt(c, R32(0x9221A4u), 0x0063E964);  // 0063E95E call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0063E964 add esp, 0x10
    Push(c, 0x7F5964u);  // 0063E967 push 0x7F5964
    c.ecx = c.esp + 0x18u;  // 0063E96C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063E975);  // 0063E970 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063E975 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 0063E97A mov eax, [eax+0x854]
    Push(c, 0x0u);  // 0063E980 push 0x00
    Push(c, 0x0u);  // 0063E982 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063E984 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063E988 push ecx
    Push(c, c.eax);  // 0063E989 push eax
    W32(c.esp + 0x58u, 0xAu);  // 0063E98A mov dword ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x92220Cu), 0x0063E998);  // 0063E992 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063E998 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063E99B lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063E99F mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063E9A8);  // 0063E9A3 call 0x0011D640
    Push(c, c.ecx);  // 0063E9A8 push ecx
    c.eax = c.esp;  // 0063E9A9 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063E9AB mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0063E9AF push ecx
    W32(c.eax, 0x1u);  // 0063E9B0 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 0063E9B6 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063E9B8 mov [esp+0x40], esp
    W32(c.eax, 0x4u);  // 0063E9BC mov dword ptr [eax], 0x04
    CallAt(c, 0x00621860, 0x0063E9C7);  // 0063E9C2 call 0x00621860
    c.ebp = R32(0x921F04u);  // 0063E9C7 mov ebp, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063E9CD add esp, 0x08
    if (c.ebp != 0) {  // 0063E9D2 jz 0x0063E9D9
        c.ebp = c.ebp + 0x4u;  // 0063E9D4 add ebp, 0x04
        goto loc_0063E9DB;  // 0063E9D7 jmp 0x0063E9DB
    }
    c.ebp = 0u;  // 0063E9D9 xor ebp, ebp
loc_0063E9DB:
    Push(c, 0x811FD4u);  // 0063E9DB push 0x811FD4
    c.ecx = c.esp + 0x18u;  // 0063E9E0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063E9E9);  // 0063E9E4 call 0x0011EB50
    c.edi = c.eax;  // 0063E9E9 mov edi, eax
    c.ebx = 0xBu;  // 0063E9EB mov ebx, 0x0B
    Push(c, 0x811FC8u);  // 0063E9F0 push 0x811FC8
    c.ecx = c.esp + 0x20u;  // 0063E9F5 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 0063E9F9 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0063EA02);  // 0063E9FD call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 0063EA02 movss xmm0, dword ptr [0x0083EB24]
    c.edx = c.esp + 0x10u;  // 0063EA0A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0063EA0E push edx
    c.ecx = c.esp + 0x2Cu;  // 0063EA0F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0063EA13 push ecx
    Push(c, c.edi);  // 0063EA14 push edi
    c.edx = c.esp + 0x30u;  // 0063EA15 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0063EA19 push edx
    c.edx = R32(c.ebp);  // 0063EA1A mov edx, [ebp]
    c.ecx = c.esp + 0x30u;  // 0063EA1D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0063EA21 push ecx
    Push(c, c.eax);  // 0063EA22 push eax
    Push(c, c.ecx);  // 0063EA23 push ecx
    c.eax = c.esp;  // 0063EA24 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0063EA26 mov [esp+0x54], esp
    Push(c, 0x14C5A0u);  // 0063EA2A push 0x14C5A0
    Push(c, 0x0u);  // 0063EA2F push 0x00
    Push(c, 0x0u);  // 0063EA31 push 0x00
    Push(c, 0x0u);  // 0063EA33 push 0x00
    Push(c, 0x0u);  // 0063EA35 push 0x00
    W8(c.esp + 0x78u, uint8_t(0xCu));  // 0063EA37 mov byte ptr [esp+0x78], 0x0C
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0063EA3C movss [esp+0x58], xmm0
    W32(c.esp + 0x54u, 0x3u);  // 0063EA42 mov dword ptr [esp+0x54], 0x03
    W32(c.esp + 0x50u, 0x1u);  // 0063EA4A mov dword ptr [esp+0x50], 0x01
    W32(c.eax, c.edx);  // 0063EA52 mov [eax], edx
    CallAt(c, 0x00660320, 0x0063EA59);  // 0063EA54 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0063EA59 add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 0063EA5C lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0063EA60 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0063EA69);  // 0063EA64 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0063EA69 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063EA6D mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063EA76);  // 0063EA71 call 0x0011D640
    Push(c, 0x40A00000u);  // 0063EA76 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063EA80);  // 0063EA7B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063EA80 add esp, 0x04
    Push(c, 0x8090B0u);  // 0063EA83 push 0x8090B0
    c.ecx = c.esp + 0x18u;  // 0063EA88 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063EA91);  // 0063EA8C call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063EA91 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0063EA96 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0063EA9C push 0x00
    Push(c, 0x0u);  // 0063EA9E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063EAA0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063EAA4 push ecx
    Push(c, c.eax);  // 0063EAA5 push eax
    W32(c.esp + 0x58u, 0xDu);  // 0063EAA6 mov dword ptr [esp+0x58], 0x0D
    CallAt(c, R32(0x92220Cu), 0x0063EAB4);  // 0063EAAE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063EAB4 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063EAB7 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063EABB mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063EAC4);  // 0063EABF call 0x0011D640
    Push(c, 0x40A00000u);  // 0063EAC4 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063EACE);  // 0063EAC9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063EACE add esp, 0x04
    Push(c, 0x811FB0u);  // 0063EAD1 push 0x811FB0
    c.ecx = c.esp + 0x18u;  // 0063EAD6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063EADF);  // 0063EADA call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063EADF mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0063EAE5 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0063EAEB push 0x00
    Push(c, 0x0u);  // 0063EAED push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063EAEF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063EAF3 push ecx
    Push(c, c.eax);  // 0063EAF4 push eax
    W32(c.esp + 0x58u, 0xEu);  // 0063EAF5 mov dword ptr [esp+0x58], 0x0E
    CallAt(c, R32(0x92220Cu), 0x0063EB03);  // 0063EAFD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063EB03 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063EB06 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063EB0A mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063EB13);  // 0063EB0E call 0x0011D640
    Push(c, 0x40A00000u);  // 0063EB13 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063EB1D);  // 0063EB18 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063EB1D add esp, 0x04
    Push(c, 0x811F98u);  // 0063EB20 push 0x811F98
    c.ecx = c.esp + 0x18u;  // 0063EB25 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063EB2E);  // 0063EB29 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063EB2E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0063EB34 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0063EB3A push 0x00
    Push(c, 0x0u);  // 0063EB3C push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063EB3E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063EB42 push ecx
    Push(c, c.eax);  // 0063EB43 push eax
    W32(c.esp + 0x58u, 0xFu);  // 0063EB44 mov dword ptr [esp+0x58], 0x0F
    CallAt(c, R32(0x92220Cu), 0x0063EB52);  // 0063EB4C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063EB52 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063EB55 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063EB59 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063EB62);  // 0063EB5D call 0x0011D640
    Push(c, 0x40A00000u);  // 0063EB62 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063EB6C);  // 0063EB67 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063EB6C mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0063EB71 add esp, 0x04
    if (c.eax != 0) {  // 0063EB76 jz 0x0063EB7D
        c.edi = c.eax + 0x4u;  // 0063EB78 lea edi, [eax+0x04]
        goto loc_0063EB7F;  // 0063EB7B jmp 0x0063EB7F
    }
    c.edi = 0u;  // 0063EB7D xor edi, edi
loc_0063EB7F:
    c.edx = c.esp + 0x38u;  // 0063EB7F lea edx, [esp+0x38]
    Push(c, 0x812008u);  // 0063EB83 push 0x812008
    Push(c, c.edx);  // 0063EB88 push edx
    CallAt(c, 0x0011D890, 0x0063EB8E);  // 0063EB89 call 0x0011D890
    c.eax = R32(c.eax);  // 0063EB8E mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063EB90 mov ecx, [edi]
    Push(c, c.eax);  // 0063EB92 push eax
    Push(c, c.ecx);  // 0063EB93 push ecx
    CallAt(c, R32(0x9221A4u), 0x0063EB9A);  // 0063EB94 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0063EB9A add esp, 0x10
    Push(c, 0x811F7Cu);  // 0063EB9D push 0x811F7C
    c.ecx = c.esp + 0x18u;  // 0063EBA2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063EBAB);  // 0063EBA6 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063EBAB mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0063EBB0 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0063EBB6 push 0x00
    Push(c, 0x0u);  // 0063EBB8 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063EBBA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063EBBE push ecx
    Push(c, c.eax);  // 0063EBBF push eax
    W32(c.esp + 0x58u, 0x10u);  // 0063EBC0 mov dword ptr [esp+0x58], 0x10
    CallAt(c, R32(0x92220Cu), 0x0063EBCE);  // 0063EBC8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063EBCE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063EBD1 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063EBD5 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063EBDE);  // 0063EBD9 call 0x0011D640
    Push(c, c.ecx);  // 0063EBDE push ecx
    c.eax = c.esp;  // 0063EBDF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063EBE1 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0063EBE5 push ecx
    W32(c.eax, 0x1u);  // 0063EBE6 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 0063EBEC mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063EBEE mov [esp+0x40], esp
    W32(c.eax, 0x3u);  // 0063EBF2 mov dword ptr [eax], 0x03
    CallAt(c, 0x00621860, 0x0063EBFD);  // 0063EBF8 call 0x00621860
    c.eax = R32(0x921F04u);  // 0063EBFD mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063EC02 add esp, 0x08
    if (c.eax != 0) {  // 0063EC07 jz 0x0063EC0E
        c.edi = c.eax + 0x4u;  // 0063EC09 lea edi, [eax+0x04]
        goto loc_0063EC10;  // 0063EC0C jmp 0x0063EC10
    }
    c.edi = 0u;  // 0063EC0E xor edi, edi
loc_0063EC10:
    Push(c, c.ecx);  // 0063EC10 push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 0063EC11 mov [esp+0x3C], esp
    c.eax = c.esp;  // 0063EC15 mov eax, esp
    Push(c, c.ecx);  // 0063EC17 push ecx
    c.ecx = c.esp;  // 0063EC18 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063EC1A mov [esp+0x40], esp
    Push(c, 0x8107D0u);  // 0063EC1E push 0x8107D0
    W32(c.eax, 0x6u);  // 0063EC23 mov dword ptr [eax], 0x06
    CallAt(c, 0x0011EB50, 0x0063EC2E);  // 0063EC29 call 0x0011EB50
    c.edx = R32(0x922EA4u);  // 0063EC2E mov edx, [0x00922EA4]
    c.eax = R32(0x922EBCu);  // 0063EC34 mov eax, [0x00922EBC]
    Push(c, c.edx);  // 0063EC39 push edx
    Push(c, c.eax);  // 0063EC3A push eax
    Push(c, c.ecx);  // 0063EC3B push ecx
    c.ecx = c.esp;  // 0063EC3C mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063EC3E mov [esp+0x48], esp
    Push(c, 0x922E90u);  // 0063EC42 push 0x922E90
    W32(c.esp + 0x60u, 0x11u);  // 0063EC47 mov dword ptr [esp+0x60], 0x11
    CallAt(c, 0x0011D5E0, 0x0063EC54);  // 0063EC4F call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063EC54 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063EC57 push ecx
    c.eax = c.esp;  // 0063EC58 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0063EC5A mov [esp+0x48], esp
    Push(c, c.ecx);  // 0063EC5E push ecx
    W32(c.eax, 0x3E8u);  // 0063EC5F mov dword ptr [eax], 0x3E8
    W32(c.esp + 0x4Cu, c.esp);  // 0063EC65 mov [esp+0x4C], esp
    c.eax = c.esp;  // 0063EC69 mov eax, esp
    Push(c, c.ecx);  // 0063EC6B push ecx
    c.ecx = c.esp;  // 0063EC6C mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0063EC6E mov [esp+0x50], esp
    Push(c, 0x811F6Cu);  // 0063EC72 push 0x811F6C
    W8(c.esp + 0x6Cu, uint8_t(0x12u));  // 0063EC77 mov byte ptr [esp+0x6C], 0x12
    W32(c.eax, c.xmm[0].u[0]);  // 0063EC7C movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063EC85);  // 0063EC80 call 0x0011EB50
    Push(c, c.ecx);  // 0063EC85 push ecx
    c.ecx = c.esp;  // 0063EC86 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0063EC88 mov [esp+0x50], esp
    Push(c, 0x8119C8u);  // 0063EC8C push 0x8119C8
    W8(c.esp + 0x70u, uint8_t(0x13u));  // 0063EC91 mov byte ptr [esp+0x70], 0x13
    CallAt(c, 0x0011EB50, 0x0063EC9B);  // 0063EC96 call 0x0011EB50
    Push(c, c.ecx);  // 0063EC9B push ecx
    c.ecx = R32(c.edi);  // 0063EC9C mov ecx, [edi]
    c.eax = c.esp;  // 0063EC9E mov eax, esp
    c.edx = c.esp + 0x50u;  // 0063ECA0 lea edx, [esp+0x50]
    W32(c.esp + 0x60u, c.esp);  // 0063ECA4 mov [esp+0x60], esp
    Push(c, c.edx);  // 0063ECA8 push edx
    W32(c.eax, c.ecx);  // 0063ECA9 mov [eax], ecx
    W32(c.esp + 0x74u, c.esi);  // 0063ECAB mov [esp+0x74], esi
    CallAt(c, 0x006397F0, 0x0063ECB4);  // 0063ECAF call 0x006397F0
    c.edi = R32(c.esp + 0x54u);  // 0063ECB4 mov edi, [esp+0x54]
    Push(c, c.edi);  // 0063ECB8 push edi
    CallAt(c, R32(0x9228B0u), 0x0063ECBF);  // 0063ECB9 call [0x009228B0]
    c.eax = R32(0x921F04u);  // 0063ECBF mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0063ECC4 add esp, 0x30
    if (c.eax != 0) {  // 0063ECC9 jz 0x0063ECD0
        c.eax = c.eax + 0x4u;  // 0063ECCB add eax, 0x04
        goto loc_0063ECD2;  // 0063ECCE jmp 0x0063ECD2
    }
    c.eax = 0u;  // 0063ECD0 xor eax, eax
loc_0063ECD2:
    c.ebp = R32(c.eax);  // 0063ECD2 mov ebp, [eax]
    Push(c, 0x10u);  // 0063ECD4 push 0x10
    CallAt(c, R32(0x922928u), 0x0063ECDC);  // 0063ECD6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063ECDC add esp, 0x04
    if (c.eax != 0) {  // 0063ECE1 jz 0x0063ECFC
        W32(c.eax, 0x7F4A1Cu);  // 0063ECE3 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x611270u);  // 0063ECE9 mov dword ptr [eax+0x04], 0x611270
        W32(c.eax + 0x8u, c.ebp);  // 0063ECF0 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0x2u);  // 0063ECF3 mov dword ptr [eax+0x0C], 0x02
        goto loc_0063ECFE;  // 0063ECFA jmp 0x0063ECFE
    }
    c.eax = 0u;  // 0063ECFC xor eax, eax
loc_0063ECFE:
    Push(c, 0x0u);  // 0063ECFE push 0x00
    Push(c, c.eax);  // 0063ED00 push eax
    Push(c, c.ebp);  // 0063ED01 push ebp
    Push(c, 0x0u);  // 0063ED02 push 0x00
    Push(c, 0x0u);  // 0063ED04 push 0x00
    Push(c, 0x0u);  // 0063ED06 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063ED0E);  // 0063ED08 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063ED0E add esp, 0x18
    Push(c, 0x811F5Cu);  // 0063ED11 push 0x811F5C
    c.ecx = c.esp + 0x18u;  // 0063ED16 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063ED1F);  // 0063ED1A call 0x0011EB50
    Push(c, 0x0u);  // 0063ED1F push 0x00
    Push(c, 0x0u);  // 0063ED21 push 0x00
    Push(c, 0x25635B90u);  // 0063ED23 push 0x25635B90
    c.eax = c.esp + 0x20u;  // 0063ED28 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0063ED2C push eax
    Push(c, c.edi);  // 0063ED2D push edi
    W32(c.esp + 0x5Cu, 0x14u);  // 0063ED2E mov dword ptr [esp+0x5C], 0x14
    CallAt(c, R32(0x9221E4u), 0x0063ED3C);  // 0063ED36 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0063ED3C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063ED3F lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0063ED43 mov ebp, eax
    W32(c.esp + 0x48u, c.esi);  // 0063ED45 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063ED4E);  // 0063ED49 call 0x0011D640
    c.eax = 0x25635B90u;  // 0063ED4E mov eax, 0x25635B90
    Push(c, c.eax);  // 0063ED53 push eax
    Push(c, c.ecx);  // 0063ED54 push ecx
    c.eax = c.esp;  // 0063ED55 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063ED57 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 0063ED5B mov [eax], edi
    CallAt(c, 0x0011E570, 0x0063ED62);  // 0063ED5D call 0x0011E570
    Push(c, c.ebp);  // 0063ED62 push ebp
    CallAt(c, R32(0x9221ECu), 0x0063ED69);  // 0063ED63 call [0x009221EC]
    c.esp = c.esp + 0x8u;  // 0063ED69 add esp, 0x08
    c.eax = c.esp;  // 0063ED6C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063ED6E mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0063ED72 push ecx
    W32(c.eax, 0x1u);  // 0063ED73 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 0063ED79 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063ED7B mov [esp+0x40], esp
    W32(c.eax, 0x4u);  // 0063ED7F mov dword ptr [eax], 0x04
    CallAt(c, 0x00621860, 0x0063ED8A);  // 0063ED85 call 0x00621860
    c.ebp = R32(0x921F04u);  // 0063ED8A mov ebp, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063ED90 add esp, 0x08
    if (c.ebp != 0) {  // 0063ED95 jz 0x0063ED9C
        c.ebp = c.ebp + 0x4u;  // 0063ED97 add ebp, 0x04
        goto loc_0063ED9E;  // 0063ED9A jmp 0x0063ED9E
    }
    c.ebp = 0u;  // 0063ED9C xor ebp, ebp
loc_0063ED9E:
    Push(c, 0x811F50u);  // 0063ED9E push 0x811F50
    c.ecx = c.esp + 0x18u;  // 0063EDA3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063EDAC);  // 0063EDA7 call 0x0011EB50
    c.edi = c.eax;  // 0063EDAC mov edi, eax
    c.ebx = 0x15u;  // 0063EDAE mov ebx, 0x15
    Push(c, 0x811F44u);  // 0063EDB3 push 0x811F44
    c.ecx = c.esp + 0x20u;  // 0063EDB8 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 0063EDBC mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0063EDC5);  // 0063EDC0 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 0063EDC5 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.esp + 0x10u;  // 0063EDCD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0063EDD1 push ecx
    c.edx = c.esp + 0x2Cu;  // 0063EDD2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0063EDD6 push edx
    Push(c, c.edi);  // 0063EDD7 push edi
    c.ecx = c.esp + 0x30u;  // 0063EDD8 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0063EDDC push ecx
    c.edx = c.esp + 0x30u;  // 0063EDDD lea edx, [esp+0x30]
    Push(c, c.edx);  // 0063EDE1 push edx
    Push(c, c.eax);  // 0063EDE2 push eax
    Push(c, c.ecx);  // 0063EDE3 push ecx
    c.ecx = R32(c.ebp);  // 0063EDE4 mov ecx, [ebp]
    c.eax = c.esp;  // 0063EDE7 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0063EDE9 mov [esp+0x54], esp
    Push(c, 0x14C5A0u);  // 0063EDED push 0x14C5A0
    Push(c, 0x0u);  // 0063EDF2 push 0x00
    Push(c, 0x0u);  // 0063EDF4 push 0x00
    Push(c, 0x0u);  // 0063EDF6 push 0x00
    Push(c, 0x0u);  // 0063EDF8 push 0x00
    W8(c.esp + 0x78u, uint8_t(0x16u));  // 0063EDFA mov byte ptr [esp+0x78], 0x16
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0063EDFF movss [esp+0x58], xmm0
    W32(c.esp + 0x54u, 0x3u);  // 0063EE05 mov dword ptr [esp+0x54], 0x03
    W32(c.esp + 0x50u, 0x1u);  // 0063EE0D mov dword ptr [esp+0x50], 0x01
    W32(c.eax, c.ecx);  // 0063EE15 mov [eax], ecx
    CallAt(c, 0x00660320, 0x0063EE1C);  // 0063EE17 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0063EE1C add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 0063EE1F lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0063EE23 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0063EE2C);  // 0063EE27 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0063EE2C lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063EE30 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063EE39);  // 0063EE34 call 0x0011D640
    Push(c, 0x41200000u);  // 0063EE39 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0063EE43);  // 0063EE3E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063EE43 add esp, 0x04
    Push(c, 0x811F28u);  // 0063EE46 push 0x811F28
    c.ecx = c.esp + 0x18u;  // 0063EE4B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063EE54);  // 0063EE4F call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063EE54 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0063EE5A mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0063EE60 push 0x00
    Push(c, 0x0u);  // 0063EE62 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063EE64 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063EE68 push ecx
    Push(c, c.eax);  // 0063EE69 push eax
    W32(c.esp + 0x58u, 0x17u);  // 0063EE6A mov dword ptr [esp+0x58], 0x17
    CallAt(c, R32(0x92220Cu), 0x0063EE78);  // 0063EE72 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063EE78 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063EE7B lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063EE7F mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063EE88);  // 0063EE83 call 0x0011D640
    Push(c, 0x40A00000u);  // 0063EE88 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063EE92);  // 0063EE8D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063EE92 add esp, 0x04
    Push(c, 0x811F10u);  // 0063EE95 push 0x811F10
    c.ecx = c.esp + 0x18u;  // 0063EE9A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063EEA3);  // 0063EE9E call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063EEA3 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0063EEA9 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0063EEAF push 0x00
    Push(c, 0x0u);  // 0063EEB1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063EEB3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063EEB7 push ecx
    Push(c, c.eax);  // 0063EEB8 push eax
    W32(c.esp + 0x58u, 0x18u);  // 0063EEB9 mov dword ptr [esp+0x58], 0x18
    CallAt(c, R32(0x92220Cu), 0x0063EEC7);  // 0063EEC1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063EEC7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063EECA lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063EECE mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063EED7);  // 0063EED2 call 0x0011D640
    Push(c, 0x40A00000u);  // 0063EED7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063EEE1);  // 0063EEDC call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063EEE1 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0063EEE6 add esp, 0x04
    if (c.eax != 0) {  // 0063EEEB jz 0x0063EEF2
        c.edi = c.eax + 0x4u;  // 0063EEED lea edi, [eax+0x04]
        goto loc_0063EEF4;  // 0063EEF0 jmp 0x0063EEF4
    }
    c.edi = 0u;  // 0063EEF2 xor edi, edi
loc_0063EEF4:
    c.edx = c.esp + 0x38u;  // 0063EEF4 lea edx, [esp+0x38]
    Push(c, 0x811FD4u);  // 0063EEF8 push 0x811FD4
    Push(c, c.edx);  // 0063EEFD push edx
    CallAt(c, 0x0011D890, 0x0063EF03);  // 0063EEFE call 0x0011D890
    c.eax = R32(c.eax);  // 0063EF03 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063EF05 mov ecx, [edi]
    Push(c, c.eax);  // 0063EF07 push eax
    Push(c, c.ecx);  // 0063EF08 push ecx
    CallAt(c, R32(0x9221A4u), 0x0063EF0F);  // 0063EF09 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0063EF0F mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0063EF14 add esp, 0x10
    if (c.eax != 0) {  // 0063EF19 jz 0x0063EF20
        c.edi = c.eax + 0x4u;  // 0063EF1B lea edi, [eax+0x04]
        goto loc_0063EF22;  // 0063EF1E jmp 0x0063EF22
    }
    c.edi = 0u;  // 0063EF20 xor edi, edi
loc_0063EF22:
    c.eax = c.esp + 0x38u;  // 0063EF22 lea eax, [esp+0x38]
    Push(c, 0x811F50u);  // 0063EF26 push 0x811F50
    Push(c, c.eax);  // 0063EF2B push eax
    CallAt(c, 0x0011D890, 0x0063EF31);  // 0063EF2C call 0x0011D890
    c.eax = R32(c.eax);  // 0063EF31 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063EF33 mov ecx, [edi]
    Push(c, c.eax);  // 0063EF35 push eax
    Push(c, c.ecx);  // 0063EF36 push ecx
    CallAt(c, R32(0x9221A4u), 0x0063EF3D);  // 0063EF37 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0063EF3D add esp, 0x0C
    c.eax = c.esp;  // 0063EF40 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063EF42 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0063EF46 push ecx
    W32(c.eax, 0x1u);  // 0063EF47 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 0063EF4D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063EF4F mov [esp+0x40], esp
    W32(c.eax, 0x3u);  // 0063EF53 mov dword ptr [eax], 0x03
    CallAt(c, 0x00621860, 0x0063EF5E);  // 0063EF59 call 0x00621860
    c.eax = R32(0x921F04u);  // 0063EF5E mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063EF63 add esp, 0x08
    if (c.eax != 0) {  // 0063EF68 jz 0x0063EF6F
        c.edi = c.eax + 0x4u;  // 0063EF6A lea edi, [eax+0x04]
        goto loc_0063EF71;  // 0063EF6D jmp 0x0063EF71
    }
    c.edi = 0u;  // 0063EF6F xor edi, edi
loc_0063EF71:
    Push(c, c.ecx);  // 0063EF71 push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 0063EF72 mov [esp+0x3C], esp
    c.eax = c.esp;  // 0063EF76 mov eax, esp
    Push(c, c.ecx);  // 0063EF78 push ecx
    c.ecx = c.esp;  // 0063EF79 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063EF7B mov [esp+0x40], esp
    Push(c, 0x8107C4u);  // 0063EF7F push 0x8107C4
    W32(c.eax, 0x6u);  // 0063EF84 mov dword ptr [eax], 0x06
    CallAt(c, 0x0011EB50, 0x0063EF8F);  // 0063EF8A call 0x0011EB50
    c.ecx = R32(0x922EA4u);  // 0063EF8F mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 0063EF95 mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 0063EF9B push ecx
    Push(c, c.edx);  // 0063EF9C push edx
    Push(c, c.ecx);  // 0063EF9D push ecx
    c.ecx = c.esp;  // 0063EF9E mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063EFA0 mov [esp+0x48], esp
    Push(c, 0x922E90u);  // 0063EFA4 push 0x922E90
    W32(c.esp + 0x60u, 0x19u);  // 0063EFA9 mov dword ptr [esp+0x60], 0x19
    CallAt(c, 0x0011D5E0, 0x0063EFB6);  // 0063EFB1 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063EFB6 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063EFB9 push ecx
    c.eax = c.esp;  // 0063EFBA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0063EFBC mov [esp+0x48], esp
    Push(c, c.ecx);  // 0063EFC0 push ecx
    W32(c.eax, 0x3E8u);  // 0063EFC1 mov dword ptr [eax], 0x3E8
    W32(c.esp + 0x4Cu, c.esp);  // 0063EFC7 mov [esp+0x4C], esp
    c.eax = c.esp;  // 0063EFCB mov eax, esp
    Push(c, c.ecx);  // 0063EFCD push ecx
    c.ecx = c.esp;  // 0063EFCE mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0063EFD0 mov [esp+0x50], esp
    Push(c, 0x811F00u);  // 0063EFD4 push 0x811F00
    W8(c.esp + 0x6Cu, uint8_t(0x1Au));  // 0063EFD9 mov byte ptr [esp+0x6C], 0x1A
    W32(c.eax, c.xmm[0].u[0]);  // 0063EFDE movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063EFE7);  // 0063EFE2 call 0x0011EB50
    Push(c, c.ecx);  // 0063EFE7 push ecx
    c.ecx = c.esp;  // 0063EFE8 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0063EFEA mov [esp+0x50], esp
    Push(c, 0x8119C8u);  // 0063EFEE push 0x8119C8
    W8(c.esp + 0x70u, uint8_t(0x1Bu));  // 0063EFF3 mov byte ptr [esp+0x70], 0x1B
    CallAt(c, 0x0011EB50, 0x0063EFFD);  // 0063EFF8 call 0x0011EB50
    Push(c, c.ecx);  // 0063EFFD push ecx
    c.ecx = R32(c.edi);  // 0063EFFE mov ecx, [edi]
    c.eax = c.esp;  // 0063F000 mov eax, esp
    c.edx = c.esp + 0x50u;  // 0063F002 lea edx, [esp+0x50]
    W32(c.esp + 0x60u, c.esp);  // 0063F006 mov [esp+0x60], esp
    Push(c, c.edx);  // 0063F00A push edx
    W32(c.eax, c.ecx);  // 0063F00B mov [eax], ecx
    W32(c.esp + 0x74u, c.esi);  // 0063F00D mov [esp+0x74], esi
    CallAt(c, 0x006397F0, 0x0063F016);  // 0063F011 call 0x006397F0
    c.edi = R32(c.esp + 0x54u);  // 0063F016 mov edi, [esp+0x54]
    Push(c, c.edi);  // 0063F01A push edi
    CallAt(c, R32(0x9228B0u), 0x0063F021);  // 0063F01B call [0x009228B0]
    c.eax = R32(0x921F04u);  // 0063F021 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0063F026 add esp, 0x30
    if (c.eax != 0) {  // 0063F02B jz 0x0063F032
        c.eax = c.eax + 0x4u;  // 0063F02D add eax, 0x04
        goto loc_0063F034;  // 0063F030 jmp 0x0063F034
    }
    c.eax = 0u;  // 0063F032 xor eax, eax
loc_0063F034:
    c.ebp = R32(c.eax);  // 0063F034 mov ebp, [eax]
    Push(c, 0x10u);  // 0063F036 push 0x10
    CallAt(c, R32(0x922928u), 0x0063F03E);  // 0063F038 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063F03E add esp, 0x04
    if (c.eax != 0) {  // 0063F043 jz 0x0063F05E
        W32(c.eax, 0x7F4A1Cu);  // 0063F045 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x611270u);  // 0063F04B mov dword ptr [eax+0x04], 0x611270
        W32(c.eax + 0x8u, c.ebp);  // 0063F052 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0x1u);  // 0063F055 mov dword ptr [eax+0x0C], 0x01
        goto loc_0063F060;  // 0063F05C jmp 0x0063F060
    }
    c.eax = 0u;  // 0063F05E xor eax, eax
loc_0063F060:
    Push(c, 0x0u);  // 0063F060 push 0x00
    Push(c, c.eax);  // 0063F062 push eax
    Push(c, c.ebp);  // 0063F063 push ebp
    Push(c, 0x0u);  // 0063F064 push 0x00
    Push(c, 0x0u);  // 0063F066 push 0x00
    Push(c, 0x0u);  // 0063F068 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063F070);  // 0063F06A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063F070 add esp, 0x18
    Push(c, 0x811EF0u);  // 0063F073 push 0x811EF0
    c.ecx = c.esp + 0x18u;  // 0063F078 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F081);  // 0063F07C call 0x0011EB50
    Push(c, 0x0u);  // 0063F081 push 0x00
    Push(c, 0x0u);  // 0063F083 push 0x00
    Push(c, 0x25635B90u);  // 0063F085 push 0x25635B90
    c.eax = c.esp + 0x20u;  // 0063F08A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0063F08E push eax
    Push(c, c.edi);  // 0063F08F push edi
    W32(c.esp + 0x5Cu, 0x1Cu);  // 0063F090 mov dword ptr [esp+0x5C], 0x1C
    CallAt(c, R32(0x9221E4u), 0x0063F09E);  // 0063F098 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0063F09E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063F0A1 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0063F0A5 mov ebp, eax
    W32(c.esp + 0x48u, c.esi);  // 0063F0A7 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F0B0);  // 0063F0AB call 0x0011D640
    c.eax = 0x25635B90u;  // 0063F0B0 mov eax, 0x25635B90
    Push(c, c.eax);  // 0063F0B5 push eax
    Push(c, c.ecx);  // 0063F0B6 push ecx
    c.eax = c.esp;  // 0063F0B7 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063F0B9 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 0063F0BD mov [eax], edi
    CallAt(c, 0x0011E570, 0x0063F0C4);  // 0063F0BF call 0x0011E570
    Push(c, c.ebp);  // 0063F0C4 push ebp
    CallAt(c, R32(0x9221ECu), 0x0063F0CB);  // 0063F0C5 call [0x009221EC]
    c.esp = c.esp + 0x8u;  // 0063F0CB add esp, 0x08
    c.eax = c.esp;  // 0063F0CE mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063F0D0 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0063F0D4 push ecx
    W32(c.eax, 0x1u);  // 0063F0D5 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 0063F0DB mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063F0DD mov [esp+0x40], esp
    W32(c.eax, 0x1u);  // 0063F0E1 mov dword ptr [eax], 0x01
    CallAt(c, 0x00621860, 0x0063F0EC);  // 0063F0E7 call 0x00621860
    c.eax = R32(0x921F04u);  // 0063F0EC mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063F0F1 add esp, 0x08
    if (c.eax != 0) {  // 0063F0F6 jz 0x0063F0FD
        c.eax = c.eax + 0x4u;  // 0063F0F8 add eax, 0x04
        goto loc_0063F0FF;  // 0063F0FB jmp 0x0063F0FF
    }
    c.eax = 0u;  // 0063F0FD xor eax, eax
loc_0063F0FF:
    c.edi = R32(c.eax);  // 0063F0FF mov edi, [eax]
    Push(c, 0xCu);  // 0063F101 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063F109);  // 0063F103 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063F109 add esp, 0x04
    if (c.eax != 0) {  // 0063F10E jz 0x0063F122
        W32(c.eax, 0x7F5BA0u);  // 0063F110 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61E6D0u);  // 0063F116 mov dword ptr [eax+0x04], 0x61E6D0
        W32(c.eax + 0x8u, c.edi);  // 0063F11D mov [eax+0x08], edi
        goto loc_0063F124;  // 0063F120 jmp 0x0063F124
    }
    c.eax = 0u;  // 0063F122 xor eax, eax
loc_0063F124:
    Push(c, 0x0u);  // 0063F124 push 0x00
    Push(c, c.eax);  // 0063F126 push eax
    Push(c, c.edi);  // 0063F127 push edi
    Push(c, 0x0u);  // 0063F128 push 0x00
    Push(c, 0x0u);  // 0063F12A push 0x00
    Push(c, 0x0u);  // 0063F12C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063F134);  // 0063F12E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063F134 add esp, 0x18
    Push(c, 0x811ED4u);  // 0063F137 push 0x811ED4
    c.ecx = c.esp + 0x18u;  // 0063F13C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F145);  // 0063F140 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0063F145 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 0063F14B mov eax, [ecx+0x880]
    Push(c, 0x0u);  // 0063F151 push 0x00
    Push(c, 0x0u);  // 0063F153 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0063F155 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0063F159 push edx
    Push(c, c.eax);  // 0063F15A push eax
    W32(c.esp + 0x58u, 0x1Du);  // 0063F15B mov dword ptr [esp+0x58], 0x1D
    CallAt(c, R32(0x92220Cu), 0x0063F169);  // 0063F163 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063F169 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063F16C lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063F170 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F179);  // 0063F174 call 0x0011D640
    Push(c, 0x811EC4u);  // 0063F179 push 0x811EC4
    c.ecx = c.esp + 0x18u;  // 0063F17E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F187);  // 0063F182 call 0x0011EB50
    Push(c, 0x0u);  // 0063F187 push 0x00
    Push(c, 0x0u);  // 0063F189 push 0x00
    Push(c, 0x0u);  // 0063F18B push 0x00
    c.eax = c.esp + 0x20u;  // 0063F18D lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063F191 push 0xD786B4C
    Push(c, c.eax);  // 0063F196 push eax
    W32(c.esp + 0x5Cu, 0x1Eu);  // 0063F197 mov dword ptr [esp+0x5C], 0x1E
    CallAt(c, R32(0x9221C4u), 0x0063F1A5);  // 0063F19F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063F1A5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063F1A8 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0063F1AC mov edi, eax
    W32(c.esp + 0x48u, c.esi);  // 0063F1AE mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F1B7);  // 0063F1B2 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0063F1B7 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0063F1BC push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 0063F1C1 push 0x3F000000
    Push(c, 0xC2B40000u);  // 0063F1C6 push 0xC2B40000
    Push(c, c.edi);  // 0063F1CB push edi
    CallAt(c, R32(0x9227B0u), 0x0063F1D2);  // 0063F1CC call [0x009227B0]
    Push(c, c.edi);  // 0063F1D2 push edi
    CallAt(c, R32(0x922574u), 0x0063F1D9);  // 0063F1D3 call [0x00922574]
    Push(c, 0x40000000u);  // 0063F1D9 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0063F1E3);  // 0063F1DE call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063F1E3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0063F1E8 add esp, 0x1C
    if (c.eax != 0) {  // 0063F1ED jz 0x0063F1F4
        c.edi = c.eax + 0x4u;  // 0063F1EF lea edi, [eax+0x04]
        goto loc_0063F1F6;  // 0063F1F2 jmp 0x0063F1F6
    }
    c.edi = 0u;  // 0063F1F4 xor edi, edi
loc_0063F1F6:
    c.ecx = c.esp + 0x38u;  // 0063F1F6 lea ecx, [esp+0x38]
    Push(c, 0x810F2Cu);  // 0063F1FA push 0x810F2C
    Push(c, c.ecx);  // 0063F1FF push ecx
    CallAt(c, 0x0011D890, 0x0063F205);  // 0063F200 call 0x0011D890
    c.eax = R32(c.eax);  // 0063F205 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063F207 mov ecx, [edi]
    Push(c, c.eax);  // 0063F209 push eax
    Push(c, c.ecx);  // 0063F20A push ecx
    CallAt(c, R32(0x9221A4u), 0x0063F211);  // 0063F20B call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0063F211 add esp, 0x0C
    c.ecx = c.esp;  // 0063F214 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063F216 mov [esp+0x3C], esp
    Push(c, 0x811EC0u);  // 0063F21A push 0x811EC0
    CallAt(c, 0x0011EB50, 0x0063F224);  // 0063F21F call 0x0011EB50
    c.edx = c.esp + 0x3Cu;  // 0063F224 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0063F228 push edx
    CallAt(c, 0x001AA3B0, 0x0063F22E);  // 0063F229 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0063F22E mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0063F234 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 0063F23A push eax
    Push(c, c.ecx);  // 0063F23B push ecx
    CallAt(c, R32(0x922618u), 0x0063F242);  // 0063F23C call [0x00922618]
    c.eax = R32(0x921F04u);  // 0063F242 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0063F247 add esp, 0x10
    if (c.eax != 0) {  // 0063F24C jz 0x0063F253
        c.edi = c.eax + 0x4u;  // 0063F24E lea edi, [eax+0x04]
        goto loc_0063F255;  // 0063F251 jmp 0x0063F255
    }
    c.edi = 0u;  // 0063F253 xor edi, edi
loc_0063F255:
    c.edx = c.esp + 0x38u;  // 0063F255 lea edx, [esp+0x38]
    Push(c, 0x80E1BCu);  // 0063F259 push 0x80E1BC
    Push(c, c.edx);  // 0063F25E push edx
    CallAt(c, 0x0011D890, 0x0063F264);  // 0063F25F call 0x0011D890
    c.eax = R32(c.eax);  // 0063F264 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063F266 mov ecx, [edi]
    Push(c, c.eax);  // 0063F268 push eax
    Push(c, c.ecx);  // 0063F269 push ecx
    CallAt(c, R32(0x9221A4u), 0x0063F270);  // 0063F26A call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0063F270 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0063F275 add esp, 0x10
    if (c.eax != 0) {  // 0063F27A jz 0x0063F281
        c.eax = c.eax + 0x4u;  // 0063F27C add eax, 0x04
        goto loc_0063F283;  // 0063F27F jmp 0x0063F283
    }
    c.eax = 0u;  // 0063F281 xor eax, eax
loc_0063F283:
    c.eax = R32(c.eax);  // 0063F283 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063F285 push 0xD52CC6B7
    Push(c, c.eax);  // 0063F28A push eax
    CallAt(c, R32(0x9221A4u), 0x0063F291);  // 0063F28B call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0063F291 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063F296 add esp, 0x08
    if (c.eax != 0) {  // 0063F29B jz 0x0063F2A2
        c.eax = c.eax + 0x4u;  // 0063F29D add eax, 0x04
        goto loc_0063F2A4;  // 0063F2A0 jmp 0x0063F2A4
    }
    c.eax = 0u;  // 0063F2A2 xor eax, eax
loc_0063F2A4:
    c.edi = R32(c.eax);  // 0063F2A4 mov edi, [eax]
    Push(c, 0xCu);  // 0063F2A6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063F2AE);  // 0063F2A8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063F2AE add esp, 0x04
    if (c.eax != 0) {  // 0063F2B3 jz 0x0063F2C7
        W32(c.eax, 0x7F5BA0u);  // 0063F2B5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608050u);  // 0063F2BB mov dword ptr [eax+0x04], 0x608050
        W32(c.eax + 0x8u, c.edi);  // 0063F2C2 mov [eax+0x08], edi
        goto loc_0063F2C9;  // 0063F2C5 jmp 0x0063F2C9
    }
    c.eax = 0u;  // 0063F2C7 xor eax, eax
loc_0063F2C9:
    Push(c, 0x0u);  // 0063F2C9 push 0x00
    Push(c, c.eax);  // 0063F2CB push eax
    Push(c, c.edi);  // 0063F2CC push edi
    Push(c, 0x0u);  // 0063F2CD push 0x00
    Push(c, 0x0u);  // 0063F2CF push 0x00
    Push(c, 0x0u);  // 0063F2D1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063F2D9);  // 0063F2D3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063F2D9 add esp, 0x18
    Push(c, 0x811EA8u);  // 0063F2DC push 0x811EA8
    c.ecx = c.esp + 0x18u;  // 0063F2E1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F2EA);  // 0063F2E5 call 0x0011EB50
    Push(c, 0x0u);  // 0063F2EA push 0x00
    Push(c, 0x0u);  // 0063F2EC push 0x00
    Push(c, 0x0u);  // 0063F2EE push 0x00
    c.eax = c.esp + 0x20u;  // 0063F2F0 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063F2F4 push 0xD786B4C
    Push(c, c.eax);  // 0063F2F9 push eax
    W32(c.esp + 0x5Cu, 0x1Fu);  // 0063F2FA mov dword ptr [esp+0x5C], 0x1F
    CallAt(c, R32(0x9221C4u), 0x0063F308);  // 0063F302 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063F308 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063F30B lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0063F30F mov [esp+0x10], eax
    W32(c.esp + 0x48u, c.esi);  // 0063F313 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F31C);  // 0063F317 call 0x0011D640
    Push(c, 0x811E90u);  // 0063F31C push 0x811E90
    c.ecx = c.esp + 0x18u;  // 0063F321 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F32A);  // 0063F325 call 0x0011EB50
    Push(c, 0x0u);  // 0063F32A push 0x00
    Push(c, 0x0u);  // 0063F32C push 0x00
    Push(c, 0x0u);  // 0063F32E push 0x00
    c.ecx = c.esp + 0x20u;  // 0063F330 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063F334 push 0xD786B4C
    Push(c, c.ecx);  // 0063F339 push ecx
    W32(c.esp + 0x5Cu, 0x20u);  // 0063F33A mov dword ptr [esp+0x5C], 0x20
    CallAt(c, R32(0x9221C4u), 0x0063F348);  // 0063F342 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063F348 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063F34B lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.eax);  // 0063F34F mov [esp+0x30], eax
    W32(c.esp + 0x48u, c.esi);  // 0063F353 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F35C);  // 0063F357 call 0x0011D640
    Push(c, 0x811E78u);  // 0063F35C push 0x811E78
    c.ecx = c.esp + 0x18u;  // 0063F361 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F36A);  // 0063F365 call 0x0011EB50
    Push(c, 0x0u);  // 0063F36A push 0x00
    Push(c, 0x0u);  // 0063F36C push 0x00
    Push(c, 0x0u);  // 0063F36E push 0x00
    c.edx = c.esp + 0x20u;  // 0063F370 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063F374 push 0xD786B4C
    Push(c, c.edx);  // 0063F379 push edx
    W32(c.esp + 0x5Cu, 0x21u);  // 0063F37A mov dword ptr [esp+0x5C], 0x21
    CallAt(c, R32(0x9221C4u), 0x0063F388);  // 0063F382 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063F388 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063F38B lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.eax);  // 0063F38F mov [esp+0x34], eax
    W32(c.esp + 0x48u, c.esi);  // 0063F393 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F39C);  // 0063F397 call 0x0011D640
    Push(c, 0x811E60u);  // 0063F39C push 0x811E60
    c.ecx = c.esp + 0x18u;  // 0063F3A1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F3AA);  // 0063F3A5 call 0x0011EB50
    Push(c, 0x0u);  // 0063F3AA push 0x00
    Push(c, 0x0u);  // 0063F3AC push 0x00
    Push(c, 0x0u);  // 0063F3AE push 0x00
    c.eax = c.esp + 0x20u;  // 0063F3B0 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063F3B4 push 0xD786B4C
    Push(c, c.eax);  // 0063F3B9 push eax
    W32(c.esp + 0x5Cu, 0x22u);  // 0063F3BA mov dword ptr [esp+0x5C], 0x22
    CallAt(c, R32(0x9221C4u), 0x0063F3C8);  // 0063F3C2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063F3C8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063F3CB lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.eax);  // 0063F3CF mov [esp+0x38], eax
    W32(c.esp + 0x48u, c.esi);  // 0063F3D3 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F3DC);  // 0063F3D7 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063F3DC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063F3E3 jz 0x0063F3EA
        c.ecx = c.eax + 0x4u;  // 0063F3E5 lea ecx, [eax+0x04]
        goto loc_0063F3EC;  // 0063F3E8 jmp 0x0063F3EC
    }
    c.ecx = 0u;  // 0063F3EA xor ecx, ecx
loc_0063F3EC:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0063F3EC movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x28u;  // 0063F3F4 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0063F3F8 push edx
    c.eax = c.esp + 0x28u;  // 0063F3F9 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0063F3FD push eax
    c.edx = c.esp + 0x28u;  // 0063F3FE lea edx, [esp+0x28]
    Push(c, c.edx);  // 0063F402 push edx
    c.eax = c.esp + 0x28u;  // 0063F403 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0063F407 push eax
    c.edx = c.esp + 0x24u;  // 0063F408 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0063F40C push edx
    c.eax = c.esp + 0x40u;  // 0063F40D lea eax, [esp+0x40]
    Push(c, c.eax);  // 0063F411 push eax
    c.edx = c.esp + 0x28u;  // 0063F412 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0063F416 push edx
    Push(c, c.ecx);  // 0063F417 push ecx
    c.ecx = R32(c.ecx);  // 0063F418 mov ecx, [ecx]
    c.eax = c.esp;  // 0063F41A mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0063F41C mov [esp+0x5C], esp
    Push(c, 0x174D40u);  // 0063F420 push 0x174D40
    Push(c, 0x0u);  // 0063F425 push 0x00
    Push(c, 0x0u);  // 0063F427 push 0x00
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0063F429 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0063F42F movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0063F437 push 0x00
    c.ebp = 0x1F4u;  // 0063F439 mov ebp, 0x1F4
    c.ebx = 0xC8u;  // 0063F43E mov ebx, 0xC8
    c.edi = 0xA0739854u;  // 0063F443 mov edi, 0xA0739854
    Push(c, 0x0u);  // 0063F448 push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0063F44A movss [esp+0x58], xmm0
    W32(c.esp + 0x54u, 0x32u);  // 0063F450 mov dword ptr [esp+0x54], 0x32
    W32(c.esp + 0x50u, c.ebp);  // 0063F458 mov [esp+0x50], ebp
    W32(c.esp + 0x48u, c.ebx);  // 0063F45C mov [esp+0x48], ebx
    W32(c.esp + 0x60u, c.edi);  // 0063F460 mov [esp+0x60], edi
    W32(c.eax, c.ecx);  // 0063F464 mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x0063F46B);  // 0063F466 call 0x0045AB20
    c.eax = R32(0x921F04u);  // 0063F46B mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 0063F470 add esp, 0x34
    if (c.eax != 0) {  // 0063F475 jz 0x0063F47C
        c.ecx = c.eax + 0x4u;  // 0063F477 lea ecx, [eax+0x04]
        goto loc_0063F47E;  // 0063F47A jmp 0x0063F47E
    }
    c.ecx = 0u;  // 0063F47C xor ecx, ecx
loc_0063F47E:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0063F47E movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x2Cu;  // 0063F486 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0063F48A push edx
    c.eax = c.esp + 0x2Cu;  // 0063F48B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0063F48F push eax
    c.edx = c.esp + 0x2Cu;  // 0063F490 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0063F494 push edx
    c.eax = c.esp + 0x2Cu;  // 0063F495 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0063F499 push eax
    c.edx = c.esp + 0x2Cu;  // 0063F49A lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0063F49E push edx
    c.eax = c.esp + 0x28u;  // 0063F49F lea eax, [esp+0x28]
    Push(c, c.eax);  // 0063F4A3 push eax
    c.edx = c.esp + 0x48u;  // 0063F4A4 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0063F4A8 push edx
    Push(c, c.ecx);  // 0063F4A9 push ecx
    c.ecx = R32(c.ecx);  // 0063F4AA mov ecx, [ecx]
    c.eax = c.esp;  // 0063F4AC mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0063F4AE mov [esp+0x5C], esp
    Push(c, 0x174D40u);  // 0063F4B2 push 0x174D40
    Push(c, 0x0u);  // 0063F4B7 push 0x00
    Push(c, 0x0u);  // 0063F4B9 push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0063F4BB movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0063F4C1 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0063F4C9 push 0x00
    Push(c, 0x0u);  // 0063F4CB push 0x00
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0063F4CD movss [esp+0x5C], xmm0
    W32(c.esp + 0x58u, 0x32u);  // 0063F4D3 mov dword ptr [esp+0x58], 0x32
    W32(c.esp + 0x54u, c.ebp);  // 0063F4DB mov [esp+0x54], ebp
    W32(c.esp + 0x50u, c.ebx);  // 0063F4DF mov [esp+0x50], ebx
    W32(c.esp + 0x48u, c.edi);  // 0063F4E3 mov [esp+0x48], edi
    W32(c.eax, c.ecx);  // 0063F4E7 mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x0063F4EE);  // 0063F4E9 call 0x0045AB20
    c.eax = R32(0x921F04u);  // 0063F4EE mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 0063F4F3 add esp, 0x34
    if (c.eax != 0) {  // 0063F4F8 jz 0x0063F4FF
        c.ecx = c.eax + 0x4u;  // 0063F4FA lea ecx, [eax+0x04]
        goto loc_0063F501;  // 0063F4FD jmp 0x0063F501
    }
    c.ecx = 0u;  // 0063F4FF xor ecx, ecx
loc_0063F501:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0063F501 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x30u;  // 0063F509 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0063F50D push edx
    c.eax = c.esp + 0x30u;  // 0063F50E lea eax, [esp+0x30]
    Push(c, c.eax);  // 0063F512 push eax
    c.edx = c.esp + 0x30u;  // 0063F513 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0063F517 push edx
    c.eax = c.esp + 0x30u;  // 0063F518 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0063F51C push eax
    c.edx = c.esp + 0x30u;  // 0063F51D lea edx, [esp+0x30]
    Push(c, c.edx);  // 0063F521 push edx
    c.eax = c.esp + 0x30u;  // 0063F522 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0063F526 push eax
    c.edx = c.esp + 0x4Cu;  // 0063F527 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0063F52B push edx
    Push(c, c.ecx);  // 0063F52C push ecx
    c.ecx = R32(c.ecx);  // 0063F52D mov ecx, [ecx]
    c.eax = c.esp;  // 0063F52F mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0063F531 mov [esp+0x5C], esp
    Push(c, 0x174D40u);  // 0063F535 push 0x174D40
    Push(c, 0x0u);  // 0063F53A push 0x00
    Push(c, 0x0u);  // 0063F53C push 0x00
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0063F53E movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0063F544 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0063F54C push 0x00
    Push(c, 0x0u);  // 0063F54E push 0x00
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0063F550 movss [esp+0x60], xmm0
    W32(c.esp + 0x5Cu, 0x32u);  // 0063F556 mov dword ptr [esp+0x5C], 0x32
    W32(c.esp + 0x58u, c.ebp);  // 0063F55E mov [esp+0x58], ebp
    W32(c.esp + 0x54u, c.ebx);  // 0063F562 mov [esp+0x54], ebx
    W32(c.esp + 0x50u, c.edi);  // 0063F566 mov [esp+0x50], edi
    W32(c.eax, c.ecx);  // 0063F56A mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x0063F571);  // 0063F56C call 0x0045AB20
    c.ecx = R32(0x921F04u);  // 0063F571 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 0063F577 add esp, 0x34
    if (c.ecx != 0) {  // 0063F57C jz 0x0063F583
        c.ecx = c.ecx + 0x4u;  // 0063F57E add ecx, 0x04
        goto loc_0063F585;  // 0063F581 jmp 0x0063F585
    }
    c.ecx = 0u;  // 0063F583 xor ecx, ecx
loc_0063F585:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0063F585 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x34u;  // 0063F58D lea edx, [esp+0x34]
    Push(c, c.edx);  // 0063F591 push edx
    c.eax = c.esp + 0x34u;  // 0063F592 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0063F596 push eax
    c.edx = c.esp + 0x34u;  // 0063F597 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0063F59B push edx
    c.eax = c.esp + 0x34u;  // 0063F59C lea eax, [esp+0x34]
    Push(c, c.eax);  // 0063F5A0 push eax
    c.edx = c.esp + 0x34u;  // 0063F5A1 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0063F5A5 push edx
    c.eax = c.esp + 0x34u;  // 0063F5A6 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0063F5AA push eax
    c.edx = c.esp + 0x50u;  // 0063F5AB lea edx, [esp+0x50]
    Push(c, c.edx);  // 0063F5AF push edx
    Push(c, c.ecx);  // 0063F5B0 push ecx
    c.ecx = R32(c.ecx);  // 0063F5B1 mov ecx, [ecx]
    c.eax = c.esp;  // 0063F5B3 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0063F5B5 mov [esp+0x5C], esp
    Push(c, 0x174D40u);  // 0063F5B9 push 0x174D40
    Push(c, 0x0u);  // 0063F5BE push 0x00
    Push(c, 0x0u);  // 0063F5C0 push 0x00
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0063F5C2 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0063F5C8 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0063F5D0 push 0x00
    Push(c, 0x0u);  // 0063F5D2 push 0x00
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0063F5D4 movss [esp+0x64], xmm0
    W32(c.esp + 0x60u, 0x32u);  // 0063F5DA mov dword ptr [esp+0x60], 0x32
    W32(c.esp + 0x5Cu, c.ebp);  // 0063F5E2 mov [esp+0x5C], ebp
    W32(c.esp + 0x58u, c.ebx);  // 0063F5E6 mov [esp+0x58], ebx
    W32(c.esp + 0x54u, c.edi);  // 0063F5EA mov [esp+0x54], edi
    W32(c.eax, c.ecx);  // 0063F5EE mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x0063F5F5);  // 0063F5F0 call 0x0045AB20
    Push(c, 0x3F400000u);  // 0063F5F5 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0063F5FF);  // 0063F5FA call 0x0011E4F0
    c.esp = c.esp + 0x38u;  // 0063F5FF add esp, 0x38
    Push(c, 0x7F59B4u);  // 0063F602 push 0x7F59B4
    c.ecx = c.esp + 0x18u;  // 0063F607 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F610);  // 0063F60B call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063F610 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0063F616 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0063F61C push 0x00
    Push(c, 0x0u);  // 0063F61E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063F620 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063F624 push ecx
    Push(c, c.eax);  // 0063F625 push eax
    W32(c.esp + 0x58u, 0x23u);  // 0063F626 mov dword ptr [esp+0x58], 0x23
    CallAt(c, R32(0x92220Cu), 0x0063F634);  // 0063F62E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063F634 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063F637 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063F63B mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F644);  // 0063F63F call 0x0011D640
    Push(c, 0x3F400000u);  // 0063F644 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0063F64E);  // 0063F649 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063F64E add esp, 0x04
    Push(c, 0x811E44u);  // 0063F651 push 0x811E44
    c.ecx = c.esp + 0x18u;  // 0063F656 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F65F);  // 0063F65A call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063F65F mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0063F665 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0063F66B push 0x00
    Push(c, 0x0u);  // 0063F66D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063F66F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063F673 push ecx
    Push(c, c.eax);  // 0063F674 push eax
    W32(c.esp + 0x58u, 0x24u);  // 0063F675 mov dword ptr [esp+0x58], 0x24
    CallAt(c, R32(0x92220Cu), 0x0063F683);  // 0063F67D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063F683 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063F686 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063F68A mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F693);  // 0063F68E call 0x0011D640
    Push(c, 0x3F800000u);  // 0063F693 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0063F69D);  // 0063F698 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063F69D add esp, 0x04
    Push(c, 0x7F5914u);  // 0063F6A0 push 0x7F5914
    c.ecx = c.esp + 0x18u;  // 0063F6A5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063F6AE);  // 0063F6A9 call 0x0011EB50
    W32(c.esp + 0x48u, 0x25u);  // 0063F6AE mov dword ptr [esp+0x48], 0x25
    c.edx = R32(0x921F04u);  // 0063F6B6 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0063F6BC mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0063F6C2 push 0x00
    Push(c, 0x0u);  // 0063F6C4 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063F6C6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063F6CA push ecx
    Push(c, c.eax);  // 0063F6CB push eax
    CallAt(c, R32(0x92220Cu), 0x0063F6D2);  // 0063F6CC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063F6D2 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0063F6D5 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0063F6D9 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F6E2);  // 0063F6DD call 0x0011D640
    c.edx = R32(c.esp + 0x10u);  // 0063F6E2 mov edx, [esp+0x10]
    c.eax = 0x596979D8u;  // 0063F6E6 mov eax, 0x596979D8
    Push(c, c.eax);  // 0063F6EB push eax
    Push(c, c.ecx);  // 0063F6EC push ecx
    c.eax = c.esp;  // 0063F6ED mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0063F6EF mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 0063F6F3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0063F6FA);  // 0063F6F5 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0063F6FA mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063F6FF add esp, 0x08
    if (c.eax != 0) {  // 0063F704 jz 0x0063F70B
        c.eax = c.eax + 0x4u;  // 0063F706 add eax, 0x04
        goto loc_0063F70D;  // 0063F709 jmp 0x0063F70D
    }
    c.eax = 0u;  // 0063F70B xor eax, eax
loc_0063F70D:
    c.edi = R32(c.eax);  // 0063F70D mov edi, [eax]
    Push(c, 0xCu);  // 0063F70F push 0x0C
    CallAt(c, R32(0x922928u), 0x0063F717);  // 0063F711 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063F717 add esp, 0x04
    if (c.eax != 0) {  // 0063F71C jz 0x0063F730
        W32(c.eax, 0x7F5BA0u);  // 0063F71E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632BA0u);  // 0063F724 mov dword ptr [eax+0x04], 0x632BA0
        W32(c.eax + 0x8u, c.edi);  // 0063F72B mov [eax+0x08], edi
        goto loc_0063F732;  // 0063F72E jmp 0x0063F732
    }
    c.eax = 0u;  // 0063F730 xor eax, eax
loc_0063F732:
    Push(c, 0x0u);  // 0063F732 push 0x00
    Push(c, c.eax);  // 0063F734 push eax
    Push(c, c.edi);  // 0063F735 push edi
    Push(c, 0x0u);  // 0063F736 push 0x00
    Push(c, 0x0u);  // 0063F738 push 0x00
    Push(c, 0x0u);  // 0063F73A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063F742);  // 0063F73C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063F742 add esp, 0x18
    Push(c, 0x810E98u);  // 0063F745 push 0x810E98
    c.ecx = c.esp + 0x1Cu;  // 0063F74A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0063F753);  // 0063F74E call 0x0011EB50
    Push(c, 0x0u);  // 0063F753 push 0x00
    Push(c, 0x0u);  // 0063F755 push 0x00
    Push(c, 0x0u);  // 0063F757 push 0x00
    c.eax = c.esp + 0x24u;  // 0063F759 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0063F75D push 0xD786B4C
    Push(c, c.eax);  // 0063F762 push eax
    W32(c.esp + 0x5Cu, 0x26u);  // 0063F763 mov dword ptr [esp+0x5C], 0x26
    CallAt(c, R32(0x9221C4u), 0x0063F771);  // 0063F76B call [0x009221C4]
    Push(c, 0xCu);  // 0063F771 push 0x0C
    c.edi = c.eax;  // 0063F773 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0063F77B);  // 0063F775 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0063F77B add esp, 0x18
    if (c.eax != 0) {  // 0063F780 jz 0x0063F794
        W32(c.eax, 0x7F5BA0u);  // 0063F782 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0063F788 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.edi);  // 0063F78F mov [eax+0x08], edi
        goto loc_0063F796;  // 0063F792 jmp 0x0063F796
    }
    c.eax = 0u;  // 0063F794 xor eax, eax
loc_0063F796:
    Push(c, 0x0u);  // 0063F796 push 0x00
    Push(c, c.eax);  // 0063F798 push eax
    Push(c, c.edi);  // 0063F799 push edi
    Push(c, 0x0u);  // 0063F79A push 0x00
    Push(c, 0x0u);  // 0063F79C push 0x00
    Push(c, 0x0u);  // 0063F79E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063F7A6);  // 0063F7A0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063F7A6 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0063F7A9 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 0063F7AD mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0063F7B6);  // 0063F7B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0063F7B6 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 0063F7BA pop edi
    c.esi = Pop(c);  // 0063F7BB pop esi
    c.ebp = Pop(c);  // 0063F7BC pop ebp
    W32(c.fs_base, c.ecx);  // 0063F7BD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063F7C4 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0063F7C5 add esp, 0x3C
    return Ret(c);  // 0063F7C8 ret
}

// BroLvl_pianlupo_ConvoyArtillery (00649760): calls Scr_GetEntArray ("convoy_artillery"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's GScr_GetNode ("targetname", "jesse892"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "jesse892"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrEnt_GetOrigin, ScrCall_ScrEnt_GetOrigin, the script interface's GScr_GetNode ("targetname", "jesse892"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, Scr_StartThread_ent_arrent_str_arr_i_i_i_PIANLUPO ("start_artillery"), BroLvl_piano_lupo_VehicleEventThread ("convoy1", "convoy1", "opel"), BroLvl_piano_lupo_VehicleEventThread ("convoy2", "convoy2", "m13"), the script interface's ScrEnt_SetTargetname ("fall_in_water"), BroLvl_piano_lupo_VehicleEventThread ("convoy3", "convoy3", "m13"), BroLvl_piano_lupo_VehicleEventThread ("convoy4", "convoy4", "opel"), BroLvl_piano_lupo_VehicleEventThread ("convoy5", "convoy5", "m13"), the script interface's GScr_PlayLoopSound ("Convoy_L"), Scr_WaitTill, the script interface's GScr_PlayLoopSound ("Convoy_R"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("lock_player_convoy"), ScrWait_NotifyName ("trigger"), the script interface's ScrActor_SetFloat_130c (4 times), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev4_scene_anim_place1"), the script interface's GScr_GetEntArray ("ev4_scene_anim_place2"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_HashName ("start_artillery"), the script interface's Scr_QueueNotify, Scr_HashName ("objective 8 complete"), the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("opel") (2 times), Scr_StartThread_ent_str_PROLOGUE ("m13") (3 times), a tail jump to 0x64A770, ScrWait_NotifyName ("artillery event over"), a tail jump to 0x64A798, Scr_HashName ("objective 9 complete"), the script interface's Scr_QueueNotify, the script interface's GScr_Unlink, the script interface's GScr_SetGoalEntity (4 times), Scr_Wait, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's GScr_GetAI ("axis"), a tail jump to 0x64A8EC, DynArray_Resize, the script interface's GScr_Delete, a tail jump to 0x64A918, the script interface's ScrIface_Alloc, a tail jump to 0x64A93D, the script interface's Scr_CreateThread, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x25635B90, 0x3F800000, 0x3DCCCCCD, 0x40000000); threads of BroScr_LetterboxFadeOn, BroLvl_piano_lupo_TruckDeath; in an SEH frame, its script strings released
void BroLvl_pianlupo_ConvoyArtillery(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 00649760 push 0xFFFFFFFF
    Push(c, 0x3577FFu);  // 00649762 push 0x3577FF
    c.eax = R32(c.fs_base);  // 00649767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064976D push eax
    W32(c.fs_base, c.esp);  // 0064976E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 00649775 sub esp, 0x74
    Push(c, c.ebx);  // 00649778 push ebx
    Push(c, c.ebp);  // 00649779 push ebp
    Push(c, c.esi);  // 0064977A push esi
    Push(c, c.edi);  // 0064977B push edi
    c.edi = 0u;  // 0064977C xor edi, edi
    W32(c.esp + 0x60u, c.edi);  // 0064977E mov [esp+0x60], edi
    W32(c.esp + 0x64u, c.edi);  // 00649782 mov [esp+0x64], edi
    W32(c.esp + 0x68u, c.edi);  // 00649786 mov [esp+0x68], edi
    W32(c.esp + 0x8Cu, c.edi);  // 0064978A mov [esp+0x8C], edi
    W32(c.esp + 0x3Cu, c.edi);  // 00649791 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 00649795 mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.edi);  // 00649799 mov [esp+0x44], edi
    c.ebx = 0x1u;  // 0064979D mov ebx, 0x01
    Push(c, 0x8129BCu);  // 006497A2 push 0x8129BC
    c.ecx = c.esp + 0x14u;  // 006497A7 lea ecx, [esp+0x14]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 006497AB mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011EB50, 0x006497B7);  // 006497B2 call 0x0011EB50
    Push(c, c.edi);  // 006497B7 push edi
    c.ecx = c.esp + 0x40u;  // 006497B8 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006497BC push ecx
    c.eax = 0xD786B4Cu;  // 006497BD mov eax, 0xD786B4C
    Push(c, c.eax);  // 006497C2 push eax
    c.edx = c.esp + 0x1Cu;  // 006497C3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006497C7 push edx
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 006497C8 mov byte ptr [esp+0x9C], 0x02
    CallAt(c, 0x0011F5D0, 0x006497D5);  // 006497D0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006497D5 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006497D8 lea ecx, [esp+0x10]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 006497DC mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x006497E8);  // 006497E3 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006497E8 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 006497ED mov ecx, [eax+0x880]
    Push(c, c.ecx);  // 006497F3 push ecx
    c.edx = c.esp + 0x70u;  // 006497F4 lea edx, [esp+0x70]
    Push(c, c.edx);  // 006497F8 push edx
    CallAt(c, R32(0x922B20u), 0x006497FF);  // 006497F9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006497FF mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00649801 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00649805 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 00649808 mov ecx, [0x00921F18]
    W32(c.esp + 0x54u, c.edx);  // 0064980E mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00649812 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00649815 push ecx
    c.edx = c.esp + 0x84u;  // 00649816 lea edx, [esp+0x84]
    Push(c, c.edx);  // 0064981D push edx
    W32(c.esp + 0x60u, c.eax);  // 0064981E mov [esp+0x60], eax
    CallAt(c, R32(0x922B20u), 0x00649828);  // 00649822 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00649828 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0064982A mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064982E mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 00649831 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 00649835 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 00649838 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064983C push ecx
    c.edx = c.esp + 0x68u;  // 0064983D lea edx, [esp+0x68]
    Push(c, c.edx);  // 00649841 push edx
    W32(c.esp + 0x74u, c.eax);  // 00649842 mov [esp+0x74], eax
    CallAt(c, R32(0x922268u), 0x0064984C);  // 00649846 call [0x00922268]
    c.eax = R32(0x921F04u);  // 0064984C mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 00649851 mov ecx, [eax+0x854]
    Push(c, c.ecx);  // 00649857 push ecx
    c.edx = c.esp + 0x94u;  // 00649858 lea edx, [esp+0x94]
    FstpF(c, c.esp + 0x38u);  // 0064985F fstp [esp+0x38]
    Push(c, c.edx);  // 00649863 push edx
    CallAt(c, R32(0x922B20u), 0x0064986A);  // 00649864 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064986A mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 0064986C mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 00649870 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 00649873 mov ecx, [0x00921F18]
    W32(c.esp + 0x78u, c.edx);  // 00649879 mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 0064987D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00649880 push ecx
    c.edx = c.esp + 0x90u;  // 00649881 lea edx, [esp+0x90]
    Push(c, c.edx);  // 00649888 push edx
    W32(c.esp + 0x84u, c.eax);  // 00649889 mov [esp+0x84], eax
    CallAt(c, R32(0x922B20u), 0x00649896);  // 00649890 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00649896 mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 00649898 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064989C mov edx, [eax+0x04]
    W32(c.esp + 0x74u, c.edx);  // 0064989F mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 006498A3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x7Cu;  // 006498A6 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 006498AA push ecx
    c.edx = c.esp + 0x74u;  // 006498AB lea edx, [esp+0x74]
    Push(c, c.edx);  // 006498AF push edx
    W32(c.esp + 0x80u, c.eax);  // 006498B0 mov [esp+0x80], eax
    CallAt(c, R32(0x922268u), 0x006498BD);  // 006498B7 call [0x00922268]
    c.eax = R32(0x921F04u);  // 006498BD mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x960u);  // 006498C2 mov ecx, [eax+0x960]
    Push(c, c.ecx);  // 006498C8 push ecx
    c.edx = c.esp + 0xACu;  // 006498C9 lea edx, [esp+0xAC]
    FstpF(c, c.esp + 0x4Cu);  // 006498D0 fstp [esp+0x4C]
    Push(c, c.edx);  // 006498D4 push edx
    CallAt(c, R32(0x922B20u), 0x006498DB);  // 006498D5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006498DB mov ecx, [eax]
    W32(c.esp + 0x8Cu, c.ecx);  // 006498DD mov [esp+0x8C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006498E4 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 006498E7 mov ecx, [0x00921F18]
    W32(c.esp + 0x90u, c.edx);  // 006498ED mov [esp+0x90], edx
    c.eax = R32(c.eax + 0x8u);  // 006498F4 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006498F7 push ecx
    c.edx = c.esp + 0xA8u;  // 006498F8 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 006498FF push edx
    W32(c.esp + 0x9Cu, c.eax);  // 00649900 mov [esp+0x9C], eax
    CallAt(c, R32(0x922B20u), 0x0064990D);  // 00649907 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064990D mov ecx, [eax]
    W32(c.esp + 0x88u, c.ecx);  // 0064990F mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x4u);  // 00649916 mov edx, [eax+0x04]
    c.esp = c.esp + 0x40u;  // 00649919 add esp, 0x40
    W32(c.esp + 0x4Cu, c.edx);  // 0064991C mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00649920 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00649923 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00649927 push ecx
    c.edx = c.esp + 0x4Cu;  // 00649928 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0064992C push edx
    W32(c.esp + 0x58u, c.eax);  // 0064992D mov [esp+0x58], eax
    CallAt(c, R32(0x922268u), 0x00649937);  // 00649931 call [0x00922268]
    c.ecx = R32(c.esp + 0x24u);  // 00649937 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0064993B add esp, 0x08
    W32(c.esp + 0x1Cu, c.ecx);  // 0064993E mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00649942 movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0064994F lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    FstpF(c, c.esp + 0x20u);  // 00649953 fstp [esp+0x20]
    if (EvenParity(ua & ub)) {  // 00649957 jnp 0x00649984
        W32(c.esp + 0x1Cu, c.ecx);  // 00649959 mov [esp+0x1C], ecx
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0064995D movss xmm0, dword ptr [esp+0x1C]
        c.eax = c.ebx;  // 0064996A mov eax, ebx
        if (!(c.xmm[0].f[0] > F(0x80E5ECu))) c.eax = c.edi;  // comiss xmm0, [0x0080E5EC]; cmovbe eax, edi (below or equal, or unordered)
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0064996F cvtsi2ss xmm0, eax
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0064997A lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00649A4E;  // 0064997E jnp 0x00649A4E
    }
    Push(c, 0x82DDA8u);  // 00649984 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00649989 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00649992);  // 0064998D call 0x0011EB50
    Push(c, 0x8129B0u);  // 00649992 push 0x8129B0
    c.ecx = c.esp + 0x14u;  // 00649997 lea ecx, [esp+0x14]
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 0064999B mov byte ptr [esp+0x90], 0x03
    CallAt(c, 0x0011EB50, 0x006499A8);  // 006499A3 call 0x0011EB50
    Push(c, c.edi);  // 006499A8 push edi
    Push(c, c.edi);  // 006499A9 push edi
    c.eax = c.esp + 0x1Cu;  // 006499AA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006499AE push eax
    c.ecx = c.esp + 0x1Cu;  // 006499AF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006499B3 push ecx
    W8(c.esp + 0x9Cu, uint8_t(0x4u));  // 006499B4 mov byte ptr [esp+0x9C], 0x04
    CallAt(c, R32(0x9221CCu), 0x006499C2);  // 006499BC call [0x009221CC]
    c.esi = c.eax;  // 006499C2 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006499C4 add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 006499C7 cmp esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 006499CA lea ecx, [esp+0x10]
    if (zf) c.esi = c.edi;  // 006499CE cmovz esi, edi
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 006499D1 mov byte ptr [esp+0x8C], 0x03
    CallAt(c, 0x0011D640, 0x006499DE);  // 006499D9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006499DE lea ecx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 006499E2 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x006499EE);  // 006499E9 call 0x0011D640
    c.edx = c.esp + 0x78u;  // 006499EE lea edx, [esp+0x78]
    Push(c, c.esi);  // 006499F2 push esi
    Push(c, c.edx);  // 006499F3 push edx
    CallAt(c, R32(0x922AC0u), 0x006499FA);  // 006499F4 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 006499FA mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 006499FC mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00649A00 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 00649A03 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 00649A07 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 00649A0A lea ecx, [esp+0x74]
    Push(c, c.esi);  // 00649A0E push esi
    Push(c, c.ecx);  // 00649A0F push ecx
    W32(c.esp + 0x6Cu, c.eax);  // 00649A10 mov [esp+0x6C], eax
    CallAt(c, R32(0x922AB8u), 0x00649A1A);  // 00649A14 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00649A1A mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 00649A1C mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 00649A20 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 00649A23 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00649A27 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00649A2A mov eax, [0x00921F04]
    Push(c, c.ebx);  // 00649A2F push ebx
    W32(c.esp + 0x64u, c.edx);  // 00649A30 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x880u);  // 00649A34 mov eax, [eax+0x880]
    c.ecx = c.esp + 0x68u;  // 00649A3A lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00649A3E push ecx
    c.edx = c.esp + 0x60u;  // 00649A3F lea edx, [esp+0x60]
    Push(c, c.edx);  // 00649A43 push edx
    Push(c, c.eax);  // 00649A44 push eax
    CallAt(c, R32(0x9226F8u), 0x00649A4B);  // 00649A45 call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 00649A4B add esp, 0x20
loc_00649A4E:
    c.ecx = R32(c.esp + 0x18u);  // 00649A4E mov ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.ecx);  // 00649A52 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00649A56 movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00649A63 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00649A67 jnp 0x00649A94
        W32(c.esp + 0x1Cu, c.ecx);  // 00649A69 mov [esp+0x1C], ecx
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00649A6D movss xmm0, dword ptr [esp+0x1C]
        c.eax = c.ebx;  // 00649A7A mov eax, ebx
        if (!(c.xmm[0].f[0] > F(0x80E5ECu))) c.eax = c.edi;  // comiss xmm0, [0x0080E5EC]; cmovbe eax, edi (below or equal, or unordered)
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00649A7F cvtsi2ss xmm0, eax
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00649A8A lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00649B5E;  // 00649A8E jnp 0x00649B5E
    }
    Push(c, 0x82DDA8u);  // 00649A94 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00649A99 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00649AA2);  // 00649A9D call 0x0011EB50
    Push(c, 0x8129B0u);  // 00649AA2 push 0x8129B0
    c.ecx = c.esp + 0x18u;  // 00649AA7 lea ecx, [esp+0x18]
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 00649AAB mov byte ptr [esp+0x90], 0x05
    CallAt(c, 0x0011EB50, 0x00649AB8);  // 00649AB3 call 0x0011EB50
    Push(c, c.edi);  // 00649AB8 push edi
    Push(c, c.edi);  // 00649AB9 push edi
    c.eax = c.esp + 0x18u;  // 00649ABA lea eax, [esp+0x18]
    Push(c, c.eax);  // 00649ABE push eax
    c.ecx = c.esp + 0x20u;  // 00649ABF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00649AC3 push ecx
    W8(c.esp + 0x9Cu, uint8_t(0x6u));  // 00649AC4 mov byte ptr [esp+0x9C], 0x06
    CallAt(c, R32(0x9221CCu), 0x00649AD2);  // 00649ACC call [0x009221CC]
    c.esi = c.eax;  // 00649AD2 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00649AD4 add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 00649AD7 cmp esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00649ADA lea ecx, [esp+0x14]
    if (zf) c.esi = c.edi;  // 00649ADE cmovz esi, edi
    W8(c.esp + 0x8Cu, uint8_t(0x5u));  // 00649AE1 mov byte ptr [esp+0x8C], 0x05
    CallAt(c, 0x0011D640, 0x00649AEE);  // 00649AE9 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00649AEE lea ecx, [esp+0x10]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 00649AF2 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x00649AFE);  // 00649AF9 call 0x0011D640
    c.edx = c.esp + 0x78u;  // 00649AFE lea edx, [esp+0x78]
    Push(c, c.esi);  // 00649B02 push esi
    Push(c, c.edx);  // 00649B03 push edx
    CallAt(c, R32(0x922AC0u), 0x00649B0A);  // 00649B04 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00649B0A mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 00649B0C mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00649B10 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 00649B13 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 00649B17 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 00649B1A lea ecx, [esp+0x74]
    Push(c, c.esi);  // 00649B1E push esi
    Push(c, c.ecx);  // 00649B1F push ecx
    W32(c.esp + 0x6Cu, c.eax);  // 00649B20 mov [esp+0x6C], eax
    CallAt(c, R32(0x922AB8u), 0x00649B2A);  // 00649B24 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00649B2A mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 00649B2C mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 00649B30 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 00649B33 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00649B37 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00649B3A mov eax, [0x00921F04]
    Push(c, c.ebx);  // 00649B3F push ebx
    W32(c.esp + 0x64u, c.edx);  // 00649B40 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x854u);  // 00649B44 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x68u;  // 00649B4A lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00649B4E push ecx
    c.edx = c.esp + 0x60u;  // 00649B4F lea edx, [esp+0x60]
    Push(c, c.edx);  // 00649B53 push edx
    Push(c, c.eax);  // 00649B54 push eax
    CallAt(c, R32(0x9226F8u), 0x00649B5B);  // 00649B55 call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 00649B5B add esp, 0x20
loc_00649B5E:
    c.ecx = R32(c.esp + 0x20u);  // 00649B5E mov ecx, [esp+0x20]
    W32(c.esp + 0x20u, c.ecx);  // 00649B62 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00649B66 movss xmm0, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00649B73 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00649C0D;  // 00649B77 jnp 0x00649C0D
    W32(c.esp + 0x20u, c.ecx);  // 00649B7D mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00649B81 movss xmm0, dword ptr [esp+0x20]
    c.eax = c.ebx;  // 00649B8E mov eax, ebx
    if (!(c.xmm[0].f[0] > F(0x80E5ECu))) c.eax = c.edi;  // comiss xmm0, [0x0080E5EC]; cmovbe eax, edi (below or equal, or unordered)
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00649B93 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00649B9E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00649C0D;  // 00649BA2 jp 0x00649C0D
    c.eax = R32(0x921F04u);  // 00649BA4 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x960u);  // 00649BA9 mov ecx, [eax+0x960]
    Push(c, c.ecx);  // 00649BAF push ecx
    c.edx = c.esp + 0x7Cu;  // 00649BB0 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 00649BB4 push edx
    CallAt(c, R32(0x922B20u), 0x00649BBB);  // 00649BB5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00649BBB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00649BBD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00649BC0 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.eax);  // 00649BC3 mov [esp+0x64], eax
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00649BC7 movss xmm0, dword ptr [esp+0x64]
    c.esp = c.esp + 0x8u;  // 00649BCD add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x83F094u);
    W32(c.esp + 0x54u, c.ecx);  // 00649BD7 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 00649BDB mov [esp+0x58], edx
    if (!(fa > fb)) goto loc_00649CD8;  // 00649BDF jbe 0x00649CD8
    c.ecx = c.esp + 0x78u;  // 00649BE5 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 00649BE9 push ecx
    c.ecx = R32(0x921F04u);  // 00649BEA mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x960u;  // 00649BF0 add ecx, 0x960
    CallAt(c, 0x00119DA0, 0x00649BFB);  // 00649BF6 call 0x00119DA0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00649BFB movss xmm0, dword ptr [0x0083EC9C]
    if (!(c.xmm[0].f[0] > F(c.eax + 0x8u))) goto loc_00649CD8;  // 00649C07 jbe 0x00649CD8
loc_00649C0D:
    Push(c, 0x82DDA8u);  // 00649C0D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00649C12 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00649C1B);  // 00649C16 call 0x0011EB50
    Push(c, 0x8129B0u);  // 00649C1B push 0x8129B0
    c.ecx = c.esp + 0x18u;  // 00649C20 lea ecx, [esp+0x18]
    W8(c.esp + 0x90u, uint8_t(0x7u));  // 00649C24 mov byte ptr [esp+0x90], 0x07
    CallAt(c, 0x0011EB50, 0x00649C31);  // 00649C2C call 0x0011EB50
    Push(c, c.edi);  // 00649C31 push edi
    Push(c, c.edi);  // 00649C32 push edi
    c.edx = c.esp + 0x18u;  // 00649C33 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00649C37 push edx
    c.eax = c.esp + 0x20u;  // 00649C38 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00649C3C push eax
    W8(c.esp + 0x9Cu, uint8_t(0x8u));  // 00649C3D mov byte ptr [esp+0x9C], 0x08
    CallAt(c, R32(0x9221CCu), 0x00649C4B);  // 00649C45 call [0x009221CC]
    c.esi = c.eax;  // 00649C4B mov esi, eax
    c.esp = c.esp + 0x10u;  // 00649C4D add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 00649C50 cmp esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00649C53 lea ecx, [esp+0x14]
    if (zf) c.esi = c.edi;  // 00649C57 cmovz esi, edi
    W8(c.esp + 0x8Cu, uint8_t(0x7u));  // 00649C5A mov byte ptr [esp+0x8C], 0x07
    CallAt(c, 0x0011D640, 0x00649C67);  // 00649C62 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00649C67 lea ecx, [esp+0x10]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 00649C6B mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x00649C77);  // 00649C72 call 0x0011D640
    c.ecx = c.esp + 0x78u;  // 00649C77 lea ecx, [esp+0x78]
    Push(c, c.esi);  // 00649C7B push esi
    Push(c, c.ecx);  // 00649C7C push ecx
    CallAt(c, R32(0x922AC0u), 0x00649C83);  // 00649C7D call [0x00922AC0]
    c.edx = R32(c.eax);  // 00649C83 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 00649C85 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00649C89 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 00649C8C mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 00649C90 mov edx, [eax+0x08]
    c.eax = c.esp + 0x74u;  // 00649C93 lea eax, [esp+0x74]
    Push(c, c.esi);  // 00649C97 push esi
    Push(c, c.eax);  // 00649C98 push eax
    W32(c.esp + 0x6Cu, c.edx);  // 00649C99 mov [esp+0x6C], edx
    CallAt(c, R32(0x922AB8u), 0x00649CA3);  // 00649C9D call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00649CA3 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 00649CA5 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00649CA9 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00649CAC mov ecx, [0x00921F04]
    W32(c.esp + 0x5Cu, c.edx);  // 00649CB2 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 00649CB6 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 00649CB9 push ebx
    W32(c.esp + 0x64u, c.eax);  // 00649CBA mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0x960u);  // 00649CBE mov eax, [ecx+0x960]
    c.edx = c.esp + 0x68u;  // 00649CC4 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00649CC8 push edx
    c.ecx = c.esp + 0x60u;  // 00649CC9 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00649CCD push ecx
    Push(c, c.eax);  // 00649CCE push eax
    CallAt(c, R32(0x9226F8u), 0x00649CD5);  // 00649CCF call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 00649CD5 add esp, 0x20
loc_00649CD8:
    c.eax = R32(0x921F04u);  // 00649CD8 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 00649CDF jz 0x00649CE6
        c.esi = c.eax + 0x4u;  // 00649CE1 lea esi, [eax+0x04]
        goto loc_00649CE8;  // 00649CE4 jmp 0x00649CE8
    }
    c.esi = 0u;  // 00649CE6 xor esi, esi
loc_00649CE8:
    W32(c.esp + 0x54u, c.edi);  // 00649CE8 mov [esp+0x54], edi
    W32(c.esp + 0x58u, c.edi);  // 00649CEC mov [esp+0x58], edi
    W32(c.esp + 0x5Cu, c.edi);  // 00649CF0 mov [esp+0x5C], edi
    Push(c, 0x8129A0u);  // 00649CF4 push 0x8129A0
    c.ecx = c.esp + 0x18u;  // 00649CF9 lea ecx, [esp+0x18]
    W8(c.esp + 0x90u, uint8_t(0x9u));  // 00649CFD mov byte ptr [esp+0x90], 0x09
    CallAt(c, 0x0011EB50, 0x00649D0A);  // 00649D05 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 00649D0A lea edx, [esp+0x20]
    Push(c, c.edx);  // 00649D0E push edx
    c.ecx = c.esp + 0x20u;  // 00649D0F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00649D13 push ecx
    c.edx = c.esp + 0x20u;  // 00649D14 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00649D18 push edx
    c.ecx = c.esp + 0x60u;  // 00649D19 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00649D1D push ecx
    Push(c, c.eax);  // 00649D1E push eax
    c.edx = c.esp + 0x50u;  // 00649D1F lea edx, [esp+0x50]
    Push(c, c.edx);  // 00649D23 push edx
    Push(c, c.ecx);  // 00649D24 push ecx
    c.ecx = R32(c.esi);  // 00649D25 mov ecx, [esi]
    c.eax = c.esp;  // 00649D27 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00649D29 mov [esp+0x44], esp
    Push(c, 0x648F50u);  // 00649D2D push 0x648F50
    Push(c, c.edi);  // 00649D32 push edi
    Push(c, c.edi);  // 00649D33 push edi
    Push(c, c.edi);  // 00649D34 push edi
    Push(c, c.edi);  // 00649D35 push edi
    W8(c.esp + 0xBCu, uint8_t(0xAu));  // 00649D36 mov byte ptr [esp+0xBC], 0x0A
    W32(c.esp + 0x50u, c.ebx);  // 00649D3E mov [esp+0x50], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 00649D42 mov [esp+0x4C], ebx
    W32(c.esp + 0x48u, 0x3u);  // 00649D46 mov dword ptr [esp+0x48], 0x03
    W32(c.eax, c.ecx);  // 00649D4E mov [eax], ecx
    CallAt(c, 0x00660F00, 0x00649D55);  // 00649D50 call 0x00660F00
    c.esp = c.esp + 0x30u;  // 00649D55 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 00649D58 lea ecx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t(0x9u));  // 00649D5C mov byte ptr [esp+0x8C], 0x09
    CallAt(c, 0x0011D640, 0x00649D69);  // 00649D64 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00649D69 mov eax, [0x00921F04]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 00649D70 mov byte ptr [esp+0x8C], bl
    if (ua != ub) {  // 00649D77 jz 0x00649D7E
        c.esi = c.eax + 0x4u;  // 00649D79 lea esi, [eax+0x04]
        goto loc_00649D80;  // 00649D7C jmp 0x00649D80
    }
    c.esi = 0u;  // 00649D7E xor esi, esi
loc_00649D80:
    Push(c, c.ecx);  // 00649D80 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00649D81 mov [esp+0x2C], esp
    c.eax = c.esp;  // 00649D85 mov eax, esp
    Push(c, c.ecx);  // 00649D87 push ecx
    c.ecx = c.esp;  // 00649D88 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00649D8A mov [esp+0x30], esp
    Push(c, 0x7FA470u);  // 00649D8E push 0x7FA470
    W32(c.eax, 0x3u);  // 00649D93 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x00649D9E);  // 00649D99 call 0x0011EB50
    c.edx = R32(0x922EA4u);  // 00649D9E mov edx, [0x00922EA4]
    c.eax = R32(0x922EBCu);  // 00649DA4 mov eax, [0x00922EBC]
    Push(c, c.edx);  // 00649DA9 push edx
    Push(c, c.eax);  // 00649DAA push eax
    Push(c, c.ecx);  // 00649DAB push ecx
    c.ecx = c.esp;  // 00649DAC mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00649DAE mov [esp+0x38], esp
    Push(c, 0x922E90u);  // 00649DB2 push 0x922E90
    W8(c.esp + 0xA4u, uint8_t(0xBu));  // 00649DB7 mov byte ptr [esp+0xA4], 0x0B
    CallAt(c, 0x0011D5E0, 0x00649DC4);  // 00649DBF call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 00649DC4 xorps xmm0, xmm0
    Push(c, c.ecx);  // 00649DC7 push ecx
    c.eax = c.esp;  // 00649DC8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00649DCA mov [esp+0x38], esp
    Push(c, c.ecx);  // 00649DCE push ecx
    W32(c.eax, 0x12Cu);  // 00649DCF mov dword ptr [eax], 0x12C
    W32(c.esp + 0x3Cu, c.esp);  // 00649DD5 mov [esp+0x3C], esp
    c.eax = c.esp;  // 00649DD9 mov eax, esp
    Push(c, c.ecx);  // 00649DDB push ecx
    c.ecx = c.esp;  // 00649DDC mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00649DDE mov [esp+0x40], esp
    Push(c, 0x7FA470u);  // 00649DE2 push 0x7FA470
    W8(c.esp + 0xB0u, uint8_t(0xCu));  // 00649DE7 mov byte ptr [esp+0xB0], 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 00649DEF movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00649DF8);  // 00649DF3 call 0x0011EB50
    Push(c, c.ecx);  // 00649DF8 push ecx
    c.ecx = c.esp;  // 00649DF9 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00649DFB mov [esp+0x40], esp
    Push(c, 0x80E9E0u);  // 00649DFF push 0x80E9E0
    W8(c.esp + 0xB4u, uint8_t(0xDu));  // 00649E04 mov byte ptr [esp+0xB4], 0x0D
    CallAt(c, 0x0011EB50, 0x00649E11);  // 00649E0C call 0x0011EB50
    Push(c, c.ecx);  // 00649E11 push ecx
    c.ecx = R32(c.esi);  // 00649E12 mov ecx, [esi]
    c.eax = c.esp;  // 00649E14 mov eax, esp
    c.edx = c.esp + 0x38u;  // 00649E16 lea edx, [esp+0x38]
    W32(c.esp + 0x50u, c.esp);  // 00649E1A mov [esp+0x50], esp
    Push(c, c.edx);  // 00649E1E push edx
    W32(c.eax, c.ecx);  // 00649E1F mov [eax], ecx
    W8(c.esp + 0xB8u, uint8_t((c.ebx & 0xFF)));  // 00649E21 mov byte ptr [esp+0xB8], bl
    CallAt(c, 0x006397F0, 0x00649E2D);  // 00649E28 call 0x006397F0
    c.eax = R32(0x921F04u);  // 00649E2D mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 00649E32 add esp, 0x2C
    if (c.eax != c.edi) {  // 00649E37 jz 0x00649E3E
        c.esi = c.eax + 0x4u;  // 00649E39 lea esi, [eax+0x04]
        goto loc_00649E40;  // 00649E3C jmp 0x00649E40
    }
    c.esi = 0u;  // 00649E3E xor esi, esi
loc_00649E40:
    Push(c, c.ecx);  // 00649E40 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00649E41 mov [esp+0x2C], esp
    c.eax = c.esp;  // 00649E45 mov eax, esp
    Push(c, c.ecx);  // 00649E47 push ecx
    c.ecx = c.esp;  // 00649E48 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00649E4A mov [esp+0x30], esp
    Push(c, 0x7FA264u);  // 00649E4E push 0x7FA264
    W32(c.eax, 0x3u);  // 00649E53 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x00649E5E);  // 00649E59 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00649E5E mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 00649E63 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 00649E69 push eax
    Push(c, c.ecx);  // 00649E6A push ecx
    Push(c, c.ecx);  // 00649E6B push ecx
    c.ecx = c.esp;  // 00649E6C mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00649E6E mov [esp+0x38], esp
    Push(c, 0x922E90u);  // 00649E72 push 0x922E90
    W8(c.esp + 0xA4u, uint8_t(0xEu));  // 00649E77 mov byte ptr [esp+0xA4], 0x0E
    CallAt(c, 0x0011D5E0, 0x00649E84);  // 00649E7F call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 00649E84 xorps xmm0, xmm0
    Push(c, c.ecx);  // 00649E87 push ecx
    c.eax = c.esp;  // 00649E88 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00649E8A mov [esp+0x38], esp
    Push(c, c.ecx);  // 00649E8E push ecx
    W32(c.eax, 0x1F4u);  // 00649E8F mov dword ptr [eax], 0x1F4
    W32(c.esp + 0x3Cu, c.esp);  // 00649E95 mov [esp+0x3C], esp
    c.eax = c.esp;  // 00649E99 mov eax, esp
    Push(c, c.ecx);  // 00649E9B push ecx
    c.ecx = c.esp;  // 00649E9C mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00649E9E mov [esp+0x40], esp
    Push(c, 0x7FA264u);  // 00649EA2 push 0x7FA264
    W8(c.esp + 0xB0u, uint8_t(0xFu));  // 00649EA7 mov byte ptr [esp+0xB0], 0x0F
    W32(c.eax, c.xmm[0].u[0]);  // 00649EAF movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00649EB8);  // 00649EB3 call 0x0011EB50
    Push(c, c.ecx);  // 00649EB8 push ecx
    c.ecx = c.esp;  // 00649EB9 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00649EBB mov [esp+0x40], esp
    Push(c, 0x80E9E8u);  // 00649EBF push 0x80E9E8
    W8(c.esp + 0xB4u, uint8_t(0x10u));  // 00649EC4 mov byte ptr [esp+0xB4], 0x10
    CallAt(c, 0x0011EB50, 0x00649ED1);  // 00649ECC call 0x0011EB50
    c.edx = R32(c.esi);  // 00649ED1 mov edx, [esi]
    Push(c, c.ecx);  // 00649ED3 push ecx
    c.eax = c.esp;  // 00649ED4 mov eax, esp
    W32(c.eax, c.edx);  // 00649ED6 mov [eax], edx
    c.eax = c.esp + 0x44u;  // 00649ED8 lea eax, [esp+0x44]
    W32(c.esp + 0x50u, c.esp);  // 00649EDC mov [esp+0x50], esp
    Push(c, c.eax);  // 00649EE0 push eax
    W8(c.esp + 0xB8u, uint8_t((c.ebx & 0xFF)));  // 00649EE1 mov byte ptr [esp+0xB8], bl
    CallAt(c, 0x006397F0, 0x00649EED);  // 00649EE8 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 00649EED add esp, 0x2C
    Push(c, 0x80E834u);  // 00649EF0 push 0x80E834
    c.ecx = c.esp + 0x18u;  // 00649EF5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00649EFE);  // 00649EF9 call 0x0011EB50
    Push(c, c.ecx);  // 00649EFE push ecx
    c.edx = c.esp + 0x18u;  // 00649EFF lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00649F03 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00649F05 mov [esp+0x2C], esp
    Push(c, c.edx);  // 00649F09 push edx
    W8(c.esp + 0x94u, uint8_t(0x11u));  // 00649F0A mov byte ptr [esp+0x94], 0x11
    CallAt(c, 0x0011D5E0, 0x00649F17);  // 00649F12 call 0x0011D5E0
    c.eax = R32(c.esp + 0x20u);  // 00649F17 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00649F1B push eax
    CallAt(c, R32(0x922B54u), 0x00649F22);  // 00649F1C call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00649F22 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00649F25 lea ecx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 00649F29 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x00649F35);  // 00649F30 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00649F35 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 00649F3C jz 0x00649F43
        c.esi = c.eax + 0x4u;  // 00649F3E lea esi, [eax+0x04]
        goto loc_00649F45;  // 00649F41 jmp 0x00649F45
    }
    c.esi = 0u;  // 00649F43 xor esi, esi
loc_00649F45:
    Push(c, c.ecx);  // 00649F45 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00649F46 mov [esp+0x2C], esp
    c.eax = c.esp;  // 00649F4A mov eax, esp
    Push(c, c.ecx);  // 00649F4C push ecx
    c.ecx = c.esp;  // 00649F4D mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00649F4F mov [esp+0x30], esp
    Push(c, 0x7FA63Cu);  // 00649F53 push 0x7FA63C
    W32(c.eax, 0x3u);  // 00649F58 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x00649F63);  // 00649F5E call 0x0011EB50
    c.ecx = R32(0x922EA4u);  // 00649F63 mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 00649F69 mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 00649F6F push ecx
    Push(c, c.edx);  // 00649F70 push edx
    Push(c, c.ecx);  // 00649F71 push ecx
    c.ecx = c.esp;  // 00649F72 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00649F74 mov [esp+0x38], esp
    Push(c, 0x922E90u);  // 00649F78 push 0x922E90
    W8(c.esp + 0xA4u, uint8_t(0x12u));  // 00649F7D mov byte ptr [esp+0xA4], 0x12
    CallAt(c, 0x0011D5E0, 0x00649F8A);  // 00649F85 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 00649F8A xorps xmm0, xmm0
    Push(c, c.ecx);  // 00649F8D push ecx
    c.eax = c.esp;  // 00649F8E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00649F90 mov [esp+0x38], esp
    Push(c, c.ecx);  // 00649F94 push ecx
    W32(c.eax, 0x1F4u);  // 00649F95 mov dword ptr [eax], 0x1F4
    W32(c.esp + 0x3Cu, c.esp);  // 00649F9B mov [esp+0x3C], esp
    c.eax = c.esp;  // 00649F9F mov eax, esp
    Push(c, c.ecx);  // 00649FA1 push ecx
    c.ecx = c.esp;  // 00649FA2 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00649FA4 mov [esp+0x40], esp
    Push(c, 0x7FA63Cu);  // 00649FA8 push 0x7FA63C
    W8(c.esp + 0xB0u, uint8_t(0x13u));  // 00649FAD mov byte ptr [esp+0xB0], 0x13
    W32(c.eax, c.xmm[0].u[0]);  // 00649FB5 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00649FBE);  // 00649FB9 call 0x0011EB50
    Push(c, c.ecx);  // 00649FBE push ecx
    c.ecx = c.esp;  // 00649FBF mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00649FC1 mov [esp+0x3C], esp
    Push(c, 0x80E9E8u);  // 00649FC5 push 0x80E9E8
    W8(c.esp + 0xB4u, uint8_t(0x14u));  // 00649FCA mov byte ptr [esp+0xB4], 0x14
    CallAt(c, 0x0011EB50, 0x00649FD7);  // 00649FD2 call 0x0011EB50
    Push(c, c.ecx);  // 00649FD7 push ecx
    c.ecx = R32(c.esi);  // 00649FD8 mov ecx, [esi]
    c.eax = c.esp;  // 00649FDA mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 00649FDC lea edx, [esp+0x4C]
    W32(c.esp + 0x50u, c.esp);  // 00649FE0 mov [esp+0x50], esp
    Push(c, c.edx);  // 00649FE4 push edx
    W32(c.eax, c.ecx);  // 00649FE5 mov [eax], ecx
    W8(c.esp + 0xB8u, uint8_t((c.ebx & 0xFF)));  // 00649FE7 mov byte ptr [esp+0xB8], bl
    CallAt(c, 0x006397F0, 0x00649FF3);  // 00649FEE call 0x006397F0
    c.eax = R32(0x921F04u);  // 00649FF3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 00649FF8 add esp, 0x2C
    if (c.eax != c.edi) {  // 00649FFD jz 0x0064A004
        c.esi = c.eax + 0x4u;  // 00649FFF lea esi, [eax+0x04]
        goto loc_0064A006;  // 0064A002 jmp 0x0064A006
    }
    c.esi = 0u;  // 0064A004 xor esi, esi
loc_0064A006:
    Push(c, c.ecx);  // 0064A006 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0064A007 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0064A00B mov eax, esp
    Push(c, c.ecx);  // 0064A00D push ecx
    c.ecx = c.esp;  // 0064A00E mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064A010 mov [esp+0x30], esp
    Push(c, 0x7F91ACu);  // 0064A014 push 0x7F91AC
    W32(c.eax, 0x3u);  // 0064A019 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0064A024);  // 0064A01F call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064A024 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064A029 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064A02F push eax
    Push(c, c.ecx);  // 0064A030 push ecx
    Push(c, c.ecx);  // 0064A031 push ecx
    c.ecx = c.esp;  // 0064A032 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A034 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 0064A038 push 0x922E90
    W8(c.esp + 0xA4u, uint8_t(0x15u));  // 0064A03D mov byte ptr [esp+0xA4], 0x15
    CallAt(c, 0x0011D5E0, 0x0064A04A);  // 0064A045 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0064A04A xorps xmm0, xmm0
    Push(c, c.ecx);  // 0064A04D push ecx
    c.eax = c.esp;  // 0064A04E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0064A050 mov [esp+0x30], esp
    Push(c, c.ecx);  // 0064A054 push ecx
    W32(c.eax, 0x12Cu);  // 0064A055 mov dword ptr [eax], 0x12C
    W32(c.esp + 0x34u, c.esp);  // 0064A05B mov [esp+0x34], esp
    c.eax = c.esp;  // 0064A05F mov eax, esp
    Push(c, c.ecx);  // 0064A061 push ecx
    c.ecx = c.esp;  // 0064A062 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0064A064 mov [esp+0x38], esp
    Push(c, 0x7F91ACu);  // 0064A068 push 0x7F91AC
    W8(c.esp + 0xB0u, uint8_t(0x16u));  // 0064A06D mov byte ptr [esp+0xB0], 0x16
    W32(c.eax, c.xmm[0].u[0]);  // 0064A075 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0064A07E);  // 0064A079 call 0x0011EB50
    Push(c, c.ecx);  // 0064A07E push ecx
    c.ecx = c.esp;  // 0064A07F mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0064A081 mov [esp+0x38], esp
    Push(c, 0x80E9E0u);  // 0064A085 push 0x80E9E0
    W8(c.esp + 0xB4u, uint8_t(0x17u));  // 0064A08A mov byte ptr [esp+0xB4], 0x17
    CallAt(c, 0x0011EB50, 0x0064A097);  // 0064A092 call 0x0011EB50
    c.edx = R32(c.esi);  // 0064A097 mov edx, [esi]
    Push(c, c.ecx);  // 0064A099 push ecx
    c.eax = c.esp;  // 0064A09A mov eax, esp
    W32(c.eax, c.edx);  // 0064A09C mov [eax], edx
    c.eax = c.esp + 0x40u;  // 0064A09E lea eax, [esp+0x40]
    W32(c.esp + 0x50u, c.esp);  // 0064A0A2 mov [esp+0x50], esp
    Push(c, c.eax);  // 0064A0A6 push eax
    W8(c.esp + 0xB8u, uint8_t((c.ebx & 0xFF)));  // 0064A0A7 mov byte ptr [esp+0xB8], bl
    CallAt(c, 0x006397F0, 0x0064A0B3);  // 0064A0AE call 0x006397F0
    c.esi = R32(0x921F04u);  // 0064A0B3 mov esi, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0064A0B9 add esp, 0x2C
    if (c.esi != c.edi) {  // 0064A0BE jz 0x0064A0C5
        c.esi = c.esi + 0x4u;  // 0064A0C0 add esi, 0x04
        goto loc_0064A0C7;  // 0064A0C3 jmp 0x0064A0C7
    }
    c.esi = 0u;  // 0064A0C5 xor esi, esi
loc_0064A0C7:
    Push(c, c.ecx);  // 0064A0C7 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0064A0C8 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0064A0CC mov eax, esp
    Push(c, c.ecx);  // 0064A0CE push ecx
    c.ecx = c.esp;  // 0064A0CF mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064A0D1 mov [esp+0x30], esp
    Push(c, 0x811B80u);  // 0064A0D5 push 0x811B80
    W32(c.eax, 0x3u);  // 0064A0DA mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0064A0E5);  // 0064A0E0 call 0x0011EB50
    c.ecx = R32(0x922EA4u);  // 0064A0E5 mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 0064A0EB mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 0064A0F1 push ecx
    Push(c, c.edx);  // 0064A0F2 push edx
    Push(c, c.ecx);  // 0064A0F3 push ecx
    c.ecx = c.esp;  // 0064A0F4 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A0F6 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 0064A0FA push 0x922E90
    W8(c.esp + 0xA4u, uint8_t(0x18u));  // 0064A0FF mov byte ptr [esp+0xA4], 0x18
    CallAt(c, 0x0011D5E0, 0x0064A10C);  // 0064A107 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0064A10C xorps xmm0, xmm0
    Push(c, c.ecx);  // 0064A10F push ecx
    c.eax = c.esp;  // 0064A110 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064A112 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0064A116 push ecx
    W32(c.eax, 0x1F4u);  // 0064A117 mov dword ptr [eax], 0x1F4
    W32(c.esp + 0x30u, c.esp);  // 0064A11D mov [esp+0x30], esp
    c.eax = c.esp;  // 0064A121 mov eax, esp
    Push(c, c.ecx);  // 0064A123 push ecx
    c.ecx = c.esp;  // 0064A124 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A126 mov [esp+0x34], esp
    Push(c, 0x811B80u);  // 0064A12A push 0x811B80
    W8(c.esp + 0xB0u, uint8_t(0x19u));  // 0064A12F mov byte ptr [esp+0xB0], 0x19
    W32(c.eax, c.xmm[0].u[0]);  // 0064A137 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0064A140);  // 0064A13B call 0x0011EB50
    Push(c, c.ecx);  // 0064A140 push ecx
    c.ecx = c.esp;  // 0064A141 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0064A143 mov [esp+0x50], esp
    Push(c, 0x80E9E8u);  // 0064A147 push 0x80E9E8
    W8(c.esp + 0xB4u, uint8_t(0x1Au));  // 0064A14C mov byte ptr [esp+0xB4], 0x1A
    CallAt(c, 0x0011EB50, 0x0064A159);  // 0064A154 call 0x0011EB50
    Push(c, c.ecx);  // 0064A159 push ecx
    c.ecx = R32(c.esi);  // 0064A15A mov ecx, [esi]
    c.eax = c.esp;  // 0064A15C mov eax, esp
    c.edx = c.esp + 0x50u;  // 0064A15E lea edx, [esp+0x50]
    W32(c.esp + 0x54u, c.esp);  // 0064A162 mov [esp+0x54], esp
    Push(c, c.edx);  // 0064A166 push edx
    W32(c.eax, c.ecx);  // 0064A167 mov [eax], ecx
    W8(c.esp + 0xB8u, uint8_t((c.ebx & 0xFF)));  // 0064A169 mov byte ptr [esp+0xB8], bl
    CallAt(c, 0x006397F0, 0x0064A175);  // 0064A170 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0064A175 add esp, 0x2C
    Push(c, 0x812994u);  // 0064A178 push 0x812994
    c.ecx = c.esp + 0x18u;  // 0064A17D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064A186);  // 0064A181 call 0x0011EB50
    c.esi = R32(c.esp + 0x10u);  // 0064A186 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0064A18A push edi
    Push(c, c.edi);  // 0064A18B push edi
    Push(c, 0x25635B90u);  // 0064A18C push 0x25635B90
    c.eax = c.esp + 0x20u;  // 0064A191 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0064A195 push eax
    Push(c, c.esi);  // 0064A196 push esi
    W8(c.esp + 0xA0u, uint8_t(0x1Bu));  // 0064A197 mov byte ptr [esp+0xA0], 0x1B
    CallAt(c, R32(0x9221E4u), 0x0064A1A5);  // 0064A19F call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0064A1A5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0064A1A8 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0064A1AC mov ebp, eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A1AE mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A1BA);  // 0064A1B5 call 0x0011D640
    c.eax = 0x25635B90u;  // 0064A1BA mov eax, 0x25635B90
    Push(c, c.eax);  // 0064A1BF push eax
    Push(c, c.ecx);  // 0064A1C0 push ecx
    c.eax = c.esp;  // 0064A1C1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A1C3 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0064A1C7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0064A1CE);  // 0064A1C9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064A1CE add esp, 0x08
    Push(c, 0x812988u);  // 0064A1D1 push 0x812988
    c.ecx = c.esp + 0x18u;  // 0064A1D6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064A1DF);  // 0064A1DA call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 0064A1DF mov esi, [esp+0x18]
    Push(c, c.edi);  // 0064A1E3 push edi
    Push(c, c.edi);  // 0064A1E4 push edi
    Push(c, 0x25635B90u);  // 0064A1E5 push 0x25635B90
    c.ecx = c.esp + 0x20u;  // 0064A1EA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0064A1EE push ecx
    Push(c, c.esi);  // 0064A1EF push esi
    W8(c.esp + 0xA0u, uint8_t(0x1Cu));  // 0064A1F0 mov byte ptr [esp+0xA0], 0x1C
    CallAt(c, R32(0x9221E4u), 0x0064A1FE);  // 0064A1F8 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0064A1FE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0064A201 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 0064A205 mov [esp+0x20], eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A209 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A215);  // 0064A210 call 0x0011D640
    c.eax = 0x25635B90u;  // 0064A215 mov eax, 0x25635B90
    Push(c, c.eax);  // 0064A21A push eax
    Push(c, c.ecx);  // 0064A21B push ecx
    c.eax = c.esp;  // 0064A21C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A21E mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0064A222 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0064A229);  // 0064A224 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0064A229 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064A22E add esp, 0x08
    if (c.eax != c.edi) {  // 0064A233 jz 0x0064A23A
        c.eax = c.eax + 0x4u;  // 0064A235 add eax, 0x04
        goto loc_0064A23C;  // 0064A238 jmp 0x0064A23C
    }
    c.eax = 0u;  // 0064A23A xor eax, eax
loc_0064A23C:
    c.esi = R32(c.eax);  // 0064A23C mov esi, [eax]
    Push(c, 0x14u);  // 0064A23E push 0x14
    CallAt(c, R32(0x922928u), 0x0064A246);  // 0064A240 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064A246 add esp, 0x04
    if (c.eax != c.edi) {  // 0064A24B jz 0x0064A269
        c.edx = R32(c.esp + 0x20u);  // 0064A24D mov edx, [esp+0x20]
        W32(c.eax, 0x7FFB9Cu);  // 0064A251 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x60D210u);  // 0064A257 mov dword ptr [eax+0x04], 0x60D210
        W32(c.eax + 0x8u, c.esi);  // 0064A25E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0064A261 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 0064A264 mov [eax+0x10], edx
        goto loc_0064A26B;  // 0064A267 jmp 0x0064A26B
    }
    c.eax = 0u;  // 0064A269 xor eax, eax
loc_0064A26B:
    Push(c, c.edi);  // 0064A26B push edi
    Push(c, c.eax);  // 0064A26C push eax
    Push(c, c.esi);  // 0064A26D push esi
    Push(c, c.edi);  // 0064A26E push edi
    Push(c, c.edi);  // 0064A26F push edi
    Push(c, c.edi);  // 0064A270 push edi
    CallAt(c, R32(0x92216Cu), 0x0064A277);  // 0064A271 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064A277 add esp, 0x18
    Push(c, 0x812868u);  // 0064A27A push 0x812868
    c.ecx = c.esp + 0x18u;  // 0064A27F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064A288);  // 0064A283 call 0x0011EB50
    Push(c, c.edi);  // 0064A288 push edi
    Push(c, c.edi);  // 0064A289 push edi
    Push(c, c.edi);  // 0064A28A push edi
    c.eax = c.esp + 0x20u;  // 0064A28B lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0064A28F push 0xD786B4C
    Push(c, c.eax);  // 0064A294 push eax
    W8(c.esp + 0xA0u, uint8_t(0x1Du));  // 0064A295 mov byte ptr [esp+0xA0], 0x1D
    CallAt(c, R32(0x9221C4u), 0x0064A2A3);  // 0064A29D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064A2A3 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0064A2A6 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0064A2AA mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A2AC mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A2B8);  // 0064A2B3 call 0x0011D640
    Push(c, 0x83AA58u);  // 0064A2B8 push 0x83AA58
    Push(c, c.ecx);  // 0064A2BD push ecx
    c.eax = c.esp;  // 0064A2BE mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A2C0 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0064A2C4 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0064A2CB);  // 0064A2C6 call 0x0011E750
    c.ecx = R32(0x921F04u);  // 0064A2CB mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0064A2D1 mov edx, [ecx+0x880]
    Push(c, 0x3F800000u);  // 0064A2D7 push 0x3F800000
    Push(c, c.edx);  // 0064A2DC push edx
    CallAt(c, R32(0x922D54u), 0x0064A2E3);  // 0064A2DD call [0x00922D54]
    c.eax = R32(0x921F04u);  // 0064A2E3 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 0064A2E8 mov ecx, [eax+0x854]
    Push(c, 0x3F800000u);  // 0064A2EE push 0x3F800000
    Push(c, c.ecx);  // 0064A2F3 push ecx
    CallAt(c, R32(0x922D54u), 0x0064A2FA);  // 0064A2F4 call [0x00922D54]
    c.edx = R32(0x921F04u);  // 0064A2FA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0064A300 mov eax, [edx+0x960]
    Push(c, 0x3F800000u);  // 0064A306 push 0x3F800000
    Push(c, c.eax);  // 0064A30B push eax
    CallAt(c, R32(0x922D54u), 0x0064A312);  // 0064A30C call [0x00922D54]
    c.ecx = R32(0x921F04u);  // 0064A312 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x8B8u);  // 0064A318 mov edx, [ecx+0x8B8]
    Push(c, 0x3F800000u);  // 0064A31E push 0x3F800000
    Push(c, c.edx);  // 0064A323 push edx
    CallAt(c, R32(0x922D54u), 0x0064A32A);  // 0064A324 call [0x00922D54]
    c.esp = c.esp + 0x28u;  // 0064A32A add esp, 0x28
    Push(c, 0x83AB88u);  // 0064A32D push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0064A332 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064A33B);  // 0064A336 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0064A33B mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064A340 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 0064A346 push ecx
    c.edx = c.esp + 0x7Cu;  // 0064A347 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0064A34B push edx
    W8(c.esp + 0x94u, uint8_t(0x1Eu));  // 0064A34C mov byte ptr [esp+0x94], 0x1E
    CallAt(c, R32(0x922B20u), 0x0064A35A);  // 0064A354 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064A35A mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0064A35C mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064A360 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0064A363 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0064A367 mov eax, [eax+0x08]
    Push(c, c.edi);  // 0064A36A push edi
    c.ecx = c.esp + 0x60u;  // 0064A36B lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0064A36F push ecx
    c.edx = c.esp + 0x24u;  // 0064A370 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0064A374 push edx
    W32(c.esp + 0x70u, c.eax);  // 0064A375 mov [esp+0x70], eax
    CallAt(c, R32(0x9222F0u), 0x0064A37F);  // 0064A379 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0064A37F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0064A382 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0064A386 mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A388 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A394);  // 0064A38F call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064A394 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 0064A399 mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 0064A39F push esi
    Push(c, c.eax);  // 0064A3A0 push eax
    CallAt(c, R32(0x9224FCu), 0x0064A3A7);  // 0064A3A1 call [0x009224FC]
    c.ecx = R32(0x921F04u);  // 0064A3A7 mov ecx, [0x00921F04]
    W8(c.ecx + 0x8F0u, uint8_t((c.ebx & 0xFF)));  // 0064A3AD mov byte ptr [ecx+0x8F0], bl
    c.eax = R32(0x921F04u);  // 0064A3B3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064A3B8 add esp, 0x08
    if (c.eax != c.edi) {  // 0064A3BD jz 0x0064A3C4
        c.eax = c.eax + 0x4u;  // 0064A3BF add eax, 0x04
        goto loc_0064A3C6;  // 0064A3C2 jmp 0x0064A3C6
    }
    c.eax = 0u;  // 0064A3C4 xor eax, eax
loc_0064A3C6:
    LoadSS(c, 0, R32(0x83EB20u));  // 0064A3C6 movss xmm0, dword ptr [0x0083EB20]
    c.ebp = R32(c.eax);  // 0064A3CE mov ebp, [eax]
    Push(c, 0x14u);  // 0064A3D0 push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0064A3D2 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x0064A3DE);  // 0064A3D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064A3DE add esp, 0x04
    if (c.eax != c.edi) {  // 0064A3E3 jz 0x0064A401
        c.edx = R32(c.esp + 0x20u);  // 0064A3E5 mov edx, [esp+0x20]
        W32(c.eax, 0x7F4BE4u);  // 0064A3E9 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0064A3EF mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.ebp);  // 0064A3F6 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.edx);  // 0064A3F9 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0064A3FC mov byte ptr [eax+0x10], bl
        goto loc_0064A403;  // 0064A3FF jmp 0x0064A403
    }
    c.eax = 0u;  // 0064A401 xor eax, eax
loc_0064A403:
    Push(c, c.edi);  // 0064A403 push edi
    Push(c, c.eax);  // 0064A404 push eax
    Push(c, c.ebp);  // 0064A405 push ebp
    Push(c, c.edi);  // 0064A406 push edi
    Push(c, c.edi);  // 0064A407 push edi
    Push(c, c.edi);  // 0064A408 push edi
    CallAt(c, R32(0x92216Cu), 0x0064A40F);  // 0064A409 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064A40F mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064A414 add esp, 0x18
    if (c.eax != c.edi) {  // 0064A419 jz 0x0064A420
        c.eax = c.eax + 0x4u;  // 0064A41B add eax, 0x04
        goto loc_0064A422;  // 0064A41E jmp 0x0064A422
    }
    c.eax = 0u;  // 0064A420 xor eax, eax
loc_0064A422:
    c.ebp = R32(c.eax);  // 0064A422 mov ebp, [eax]
    Push(c, 0xCu);  // 0064A424 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064A42C);  // 0064A426 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064A42C add esp, 0x04
    if (c.eax != c.edi) {  // 0064A431 jz 0x0064A445
        W32(c.eax, 0x7F5BA0u);  // 0064A433 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60C1F0u);  // 0064A439 mov dword ptr [eax+0x04], 0x60C1F0
        W32(c.eax + 0x8u, c.ebp);  // 0064A440 mov [eax+0x08], ebp
        goto loc_0064A447;  // 0064A443 jmp 0x0064A447
    }
    c.eax = 0u;  // 0064A445 xor eax, eax
loc_0064A447:
    Push(c, c.edi);  // 0064A447 push edi
    Push(c, c.eax);  // 0064A448 push eax
    Push(c, c.ebp);  // 0064A449 push ebp
    Push(c, c.edi);  // 0064A44A push edi
    Push(c, c.edi);  // 0064A44B push edi
    Push(c, c.edi);  // 0064A44C push edi
    CallAt(c, R32(0x92216Cu), 0x0064A453);  // 0064A44D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064A453 add esp, 0x18
    Push(c, 0x812970u);  // 0064A456 push 0x812970
    c.ecx = c.esp + 0x18u;  // 0064A45B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064A464);  // 0064A45F call 0x0011EB50
    Push(c, c.edi);  // 0064A464 push edi
    Push(c, c.edi);  // 0064A465 push edi
    Push(c, c.edi);  // 0064A466 push edi
    c.eax = c.esp + 0x20u;  // 0064A467 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0064A46B push 0xD786B4C
    Push(c, c.eax);  // 0064A470 push eax
    W8(c.esp + 0xA0u, uint8_t(0x1Fu));  // 0064A471 mov byte ptr [esp+0xA0], 0x1F
    CallAt(c, R32(0x9221C4u), 0x0064A47F);  // 0064A479 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064A47F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0064A482 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0064A486 mov ebp, eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A488 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A494);  // 0064A48F call 0x0011D640
    Push(c, 0x812958u);  // 0064A494 push 0x812958
    c.ecx = c.esp + 0x18u;  // 0064A499 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064A4A2);  // 0064A49D call 0x0011EB50
    Push(c, c.edi);  // 0064A4A2 push edi
    Push(c, c.edi);  // 0064A4A3 push edi
    Push(c, c.edi);  // 0064A4A4 push edi
    c.ecx = c.esp + 0x20u;  // 0064A4A5 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0064A4A9 push 0xD786B4C
    Push(c, c.ecx);  // 0064A4AE push ecx
    W8(c.esp + 0xA0u, uint8_t(0x20u));  // 0064A4AF mov byte ptr [esp+0xA0], 0x20
    CallAt(c, R32(0x9221C4u), 0x0064A4BD);  // 0064A4B7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064A4BD add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0064A4C0 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 0064A4C4 mov [esp+0x20], eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A4C8 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A4D4);  // 0064A4CF call 0x0011D640
    c.edx = c.esp + 0x78u;  // 0064A4D4 lea edx, [esp+0x78]
    Push(c, c.ebp);  // 0064A4D8 push ebp
    Push(c, c.edx);  // 0064A4D9 push edx
    CallAt(c, R32(0x922B20u), 0x0064A4E0);  // 0064A4DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064A4E0 mov ecx, [eax]
    Push(c, 0x3DCCCCCDu);  // 0064A4E2 push 0x3DCCCCCD
    W32(c.esp + 0x60u, c.ecx);  // 0064A4E7 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064A4EB mov edx, [eax+0x04]
    Push(c, 0x3DCCCCCDu);  // 0064A4EE push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 0064A4F3 push 0x3F800000
    c.ecx = c.esp + 0x68u;  // 0064A4F8 lea ecx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.edx);  // 0064A4FC mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 0064A500 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0064A503 push ecx
    Push(c, c.esi);  // 0064A504 push esi
    W32(c.esp + 0x78u, c.eax);  // 0064A505 mov [esp+0x78], eax
    CallAt(c, R32(0x922794u), 0x0064A50F);  // 0064A509 call [0x00922794]
    c.eax = R32(0x921F04u);  // 0064A50F mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0064A514 add esp, 0x1C
    if (c.eax != c.edi) {  // 0064A519 jz 0x0064A520
        c.ebp = c.eax + 0x4u;  // 0064A51B lea ebp, [eax+0x04]
        goto loc_0064A522;  // 0064A51E jmp 0x0064A522
    }
    c.ebp = 0u;  // 0064A520 xor ebp, ebp
loc_0064A522:
    c.edx = c.esp + 0x2Cu;  // 0064A522 lea edx, [esp+0x2C]
    Push(c, 0x8129A0u);  // 0064A526 push 0x8129A0
    Push(c, c.edx);  // 0064A52B push edx
    CallAt(c, 0x0011D890, 0x0064A531);  // 0064A52C call 0x0011D890
    c.eax = R32(c.eax);  // 0064A531 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 0064A533 mov ecx, [ebp]
    Push(c, c.eax);  // 0064A536 push eax
    Push(c, c.ecx);  // 0064A537 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064A53E);  // 0064A538 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064A53E mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064A543 add esp, 0x10
    if (c.eax != c.edi) {  // 0064A548 jz 0x0064A54F
        c.ebp = c.eax + 0x4u;  // 0064A54A lea ebp, [eax+0x04]
        goto loc_0064A551;  // 0064A54D jmp 0x0064A551
    }
    c.ebp = 0u;  // 0064A54F xor ebp, ebp
loc_0064A551:
    c.eax = c.esp + 0x2Cu;  // 0064A551 lea eax, [esp+0x2C]
    Push(c, 0x812940u);  // 0064A555 push 0x812940
    Push(c, c.eax);  // 0064A55A push eax
    CallAt(c, 0x0011D890, 0x0064A560);  // 0064A55B call 0x0011D890
    c.eax = R32(c.eax);  // 0064A560 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 0064A562 mov ecx, [ebp]
    Push(c, c.eax);  // 0064A565 push eax
    Push(c, c.ecx);  // 0064A566 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064A56D);  // 0064A567 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064A56D mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064A572 add esp, 0x10
    if (c.eax != c.edi) {  // 0064A577 jz 0x0064A57E
        c.ecx = c.eax + 0x4u;  // 0064A579 lea ecx, [eax+0x04]
        goto loc_0064A580;  // 0064A57C jmp 0x0064A580
    }
    c.ecx = 0u;  // 0064A57E xor ecx, ecx
loc_0064A580:
    c.eax = 0xCA17A090u;  // 0064A580 mov eax, 0xCA17A090
    Push(c, c.eax);  // 0064A585 push eax
    Push(c, c.ecx);  // 0064A586 push ecx
    c.ecx = R32(c.ecx);  // 0064A587 mov ecx, [ecx]
    c.eax = c.esp;  // 0064A589 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A58B mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0064A58F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0064A596);  // 0064A591 call 0x0011E570
    c.edx = R32(c.esp + 0x28u);  // 0064A596 mov edx, [esp+0x28]
    Push(c, c.edx);  // 0064A59A push edx
    c.eax = c.esp + 0x84u;  // 0064A59B lea eax, [esp+0x84]
    Push(c, c.eax);  // 0064A5A2 push eax
    CallAt(c, R32(0x922B20u), 0x0064A5A9);  // 0064A5A3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064A5A9 mov ecx, [eax]
    Push(c, 0x3DCCCCCDu);  // 0064A5AB push 0x3DCCCCCD
    W32(c.esp + 0x68u, c.ecx);  // 0064A5B0 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064A5B4 mov edx, [eax+0x04]
    Push(c, 0x3DCCCCCDu);  // 0064A5B7 push 0x3DCCCCCD
    Push(c, 0x40000000u);  // 0064A5BC push 0x40000000
    c.ecx = c.esp + 0x70u;  // 0064A5C1 lea ecx, [esp+0x70]
    W32(c.esp + 0x74u, c.edx);  // 0064A5C5 mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 0064A5C9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0064A5CC push ecx
    Push(c, c.esi);  // 0064A5CD push esi
    W32(c.esp + 0x80u, c.eax);  // 0064A5CE mov [esp+0x80], eax
    CallAt(c, R32(0x922794u), 0x0064A5DB);  // 0064A5D5 call [0x00922794]
    c.eax = R32(0x921F04u);  // 0064A5DB mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 0064A5E0 add esp, 0x24
    if (c.eax != c.edi) {  // 0064A5E5 jz 0x0064A5EC
        c.ecx = c.eax + 0x4u;  // 0064A5E7 lea ecx, [eax+0x04]
        goto loc_0064A5EE;  // 0064A5EA jmp 0x0064A5EE
    }
    c.ecx = 0u;  // 0064A5EC xor ecx, ecx
loc_0064A5EE:
    c.edx = R32(c.ecx);  // 0064A5EE mov edx, [ecx]
    c.eax = 0xCE166F92u;  // 0064A5F0 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0064A5F5 push eax
    Push(c, c.ecx);  // 0064A5F6 push ecx
    c.eax = c.esp;  // 0064A5F7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A5F9 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0064A5FD mov [eax], edx
    CallAt(c, 0x0011E570, 0x0064A604);  // 0064A5FF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064A604 add esp, 0x08
    Push(c, 0x80E9E0u);  // 0064A607 push 0x80E9E0
    c.ecx = c.esp + 0x24u;  // 0064A60C lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0064A615);  // 0064A610 call 0x0011EB50
    Push(c, c.eax);  // 0064A615 push eax
    Push(c, c.ecx);  // 0064A616 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0064A617 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 0064A61B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A61D mov [esp+0x34], esp
    Push(c, 0x60D230u);  // 0064A621 push 0x60D230
    Push(c, c.edi);  // 0064A626 push edi
    Push(c, c.edi);  // 0064A627 push edi
    Push(c, c.edi);  // 0064A628 push edi
    Push(c, c.edi);  // 0064A629 push edi
    W8(c.esp + 0xA8u, uint8_t(0x21u));  // 0064A62A mov byte ptr [esp+0xA8], 0x21
    W32(c.eax, c.ecx);  // 0064A632 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0064A639);  // 0064A634 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0064A639 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0064A63C lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A640 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A64C);  // 0064A647 call 0x0011D640
    Push(c, 0x80E9E0u);  // 0064A64C push 0x80E9E0
    c.ecx = c.esp + 0x24u;  // 0064A651 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0064A65A);  // 0064A655 call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 0064A65A mov edx, [esp+0x18]
    Push(c, c.eax);  // 0064A65E push eax
    Push(c, c.ecx);  // 0064A65F push ecx
    c.eax = c.esp;  // 0064A660 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A662 mov [esp+0x34], esp
    Push(c, 0x60D230u);  // 0064A666 push 0x60D230
    Push(c, c.edi);  // 0064A66B push edi
    Push(c, c.edi);  // 0064A66C push edi
    Push(c, c.edi);  // 0064A66D push edi
    Push(c, c.edi);  // 0064A66E push edi
    W8(c.esp + 0xA8u, uint8_t(0x22u));  // 0064A66F mov byte ptr [esp+0xA8], 0x22
    W32(c.eax, c.edx);  // 0064A677 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0064A67E);  // 0064A679 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0064A67E add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0064A681 lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A685 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A691);  // 0064A68C call 0x0011D640
    Push(c, 0x80E9E8u);  // 0064A691 push 0x80E9E8
    c.ecx = c.esp + 0x24u;  // 0064A696 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0064A69F);  // 0064A69A call 0x0011EB50
    Push(c, c.eax);  // 0064A69F push eax
    Push(c, c.ecx);  // 0064A6A0 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0064A6A1 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0064A6A5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A6A7 mov [esp+0x34], esp
    Push(c, 0x60D230u);  // 0064A6AB push 0x60D230
    Push(c, c.edi);  // 0064A6B0 push edi
    Push(c, c.edi);  // 0064A6B1 push edi
    Push(c, c.edi);  // 0064A6B2 push edi
    Push(c, c.edi);  // 0064A6B3 push edi
    W8(c.esp + 0xA8u, uint8_t(0x23u));  // 0064A6B4 mov byte ptr [esp+0xA8], 0x23
    W32(c.eax, c.ecx);  // 0064A6BC mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0064A6C3);  // 0064A6BE call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0064A6C3 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0064A6C6 lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A6CA mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A6D6);  // 0064A6D1 call 0x0011D640
    Push(c, 0x80E9E8u);  // 0064A6D6 push 0x80E9E8
    c.ecx = c.esp + 0x24u;  // 0064A6DB lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0064A6E4);  // 0064A6DF call 0x0011EB50
    Push(c, c.eax);  // 0064A6E4 push eax
    Push(c, c.ecx);  // 0064A6E5 push ecx
    W8(c.esp + 0x94u, uint8_t(0x24u));  // 0064A6E6 mov byte ptr [esp+0x94], 0x24
    W32(c.esp + 0x34u, c.esp);  // 0064A6EE mov [esp+0x34], esp
    c.eax = c.esp;  // 0064A6F2 mov eax, esp
    c.edx = R32(c.esp + 0x2Cu);  // 0064A6F4 mov edx, [esp+0x2C]
    Push(c, 0x60D230u);  // 0064A6F8 push 0x60D230
    Push(c, c.edi);  // 0064A6FD push edi
    Push(c, c.edi);  // 0064A6FE push edi
    Push(c, c.edi);  // 0064A6FF push edi
    Push(c, c.edi);  // 0064A700 push edi
    W32(c.eax, c.edx);  // 0064A701 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0064A708);  // 0064A703 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0064A708 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0064A70B lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A70F mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A71B);  // 0064A716 call 0x0011D640
    Push(c, 0x80E9E8u);  // 0064A71B push 0x80E9E8
    c.ecx = c.esp + 0x28u;  // 0064A720 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0064A729);  // 0064A724 call 0x0011EB50
    Push(c, c.eax);  // 0064A729 push eax
    Push(c, c.ecx);  // 0064A72A push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0064A72B mov ecx, [esp+0x30]
    c.eax = c.esp;  // 0064A72F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A731 mov [esp+0x34], esp
    Push(c, 0x60D230u);  // 0064A735 push 0x60D230
    Push(c, c.edi);  // 0064A73A push edi
    Push(c, c.edi);  // 0064A73B push edi
    Push(c, c.edi);  // 0064A73C push edi
    Push(c, c.edi);  // 0064A73D push edi
    W8(c.esp + 0xA8u, uint8_t(0x25u));  // 0064A73E mov byte ptr [esp+0xA8], 0x25
    W32(c.eax, c.ecx);  // 0064A746 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0064A74D);  // 0064A748 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0064A74D add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 0064A750 lea ecx, [esp+0x24]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A754 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x0064A760);  // 0064A75B call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064A760 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 0064A767 jz 0x0064A76E
        c.ecx = c.eax + 0x4u;  // 0064A769 lea ecx, [eax+0x04]
        goto loc_0064A770;  // 0064A76C jmp 0x0064A770
    }
    c.ecx = 0u;  // 0064A76E xor ecx, ecx
loc_0064A770:
    c.edx = R32(c.ecx);  // 0064A770 mov edx, [ecx]
    Push(c, 0x80E3B4u);  // 0064A772 push 0x80E3B4
    Push(c, c.ecx);  // 0064A777 push ecx
    c.eax = c.esp;  // 0064A778 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064A77A mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0064A77E mov [eax], edx
    CallAt(c, 0x0011E750, 0x0064A785);  // 0064A780 call 0x0011E750
    c.eax = R32(0x921F04u);  // 0064A785 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064A78A add esp, 0x08
    if (c.eax != c.edi) {  // 0064A78F jz 0x0064A796
        c.esi = c.eax + 0x4u;  // 0064A791 lea esi, [eax+0x04]
        goto loc_0064A798;  // 0064A794 jmp 0x0064A798
    }
    c.esi = 0u;  // 0064A796 xor esi, esi
loc_0064A798:
    c.eax = c.esp + 0x2Cu;  // 0064A798 lea eax, [esp+0x2C]
    Push(c, 0x812928u);  // 0064A79C push 0x812928
    Push(c, c.eax);  // 0064A7A1 push eax
    CallAt(c, 0x0011D890, 0x0064A7A7);  // 0064A7A2 call 0x0011D890
    c.eax = R32(c.eax);  // 0064A7A7 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064A7A9 mov ecx, [esi]
    Push(c, c.eax);  // 0064A7AB push eax
    Push(c, c.ecx);  // 0064A7AC push ecx
    CallAt(c, R32(0x9221A4u), 0x0064A7B3);  // 0064A7AD call [0x009221A4]
    c.ecx = R32(0x921F04u);  // 0064A7B3 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0064A7B9 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 0064A7BF push eax
    CallAt(c, R32(0x92250Cu), 0x0064A7C6);  // 0064A7C0 call [0x0092250C]
    c.eax = R32(0x921F04u);  // 0064A7C6 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064A7CB mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 0064A7D1 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0064A7D7 push ecx
    Push(c, c.eax);  // 0064A7D8 push eax
    CallAt(c, R32(0x92268Cu), 0x0064A7DF);  // 0064A7D9 call [0x0092268C]
    c.eax = R32(0x921F04u);  // 0064A7DF mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064A7E4 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8B8u);  // 0064A7EA mov eax, [eax+0x8B8]
    Push(c, c.ecx);  // 0064A7F0 push ecx
    Push(c, c.eax);  // 0064A7F1 push eax
    CallAt(c, R32(0x92268Cu), 0x0064A7F8);  // 0064A7F2 call [0x0092268C]
    c.eax = R32(0x921F04u);  // 0064A7F8 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064A7FD mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 0064A803 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 0064A809 push ecx
    Push(c, c.eax);  // 0064A80A push eax
    CallAt(c, R32(0x92268Cu), 0x0064A811);  // 0064A80B call [0x0092268C]
    c.eax = R32(0x921F04u);  // 0064A811 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064A816 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 0064A81C mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0064A822 push ecx
    Push(c, c.eax);  // 0064A823 push eax
    CallAt(c, R32(0x92268Cu), 0x0064A82A);  // 0064A824 call [0x0092268C]
    Push(c, 0x40000000u);  // 0064A82A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0064A834);  // 0064A82F call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 0064A834 add esp, 0x34
    c.ecx = c.esp;  // 0064A837 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064A839 mov [esp+0x30], esp
    Push(c, 0x8327F0u);  // 0064A83D push 0x8327F0
    CallAt(c, 0x0011EB50, 0x0064A847);  // 0064A842 call 0x0011EB50
    c.edx = c.esp + 0x30u;  // 0064A847 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0064A84B push edx
    CallAt(c, 0x001AA3B0, 0x0064A851);  // 0064A84C call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0064A851 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0064A857 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 0064A85D push eax
    Push(c, c.ecx);  // 0064A85E push ecx
    CallAt(c, R32(0x922618u), 0x0064A865);  // 0064A85F call [0x00922618]
    c.esp = c.esp + 0x10u;  // 0064A865 add esp, 0x10
    W32(c.esp + 0x30u, c.edi);  // 0064A868 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0064A86C mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 0064A870 mov [esp+0x38], edi
    Push(c, 0x83208Cu);  // 0064A874 push 0x83208C
    c.ecx = c.esp + 0x20u;  // 0064A879 lea ecx, [esp+0x20]
    W8(c.esp + 0x90u, uint8_t(0x26u));  // 0064A87D mov byte ptr [esp+0x90], 0x26
    CallAt(c, 0x0011EB50, 0x0064A88A);  // 0064A885 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0064A88A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0064A88E push edx
    c.eax = c.esp + 0x34u;  // 0064A88F lea eax, [esp+0x34]
    Push(c, c.eax);  // 0064A893 push eax
    W8(c.esp + 0x94u, uint8_t(0x27u));  // 0064A894 mov byte ptr [esp+0x94], 0x27
    CallAt(c, R32(0x9223D0u), 0x0064A8A2);  // 0064A89C call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0064A8A2 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0064A8A5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t(0x26u));  // 0064A8A9 mov byte ptr [esp+0x8C], 0x26
    CallAt(c, 0x0011D640, 0x0064A8B6);  // 0064A8B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0064A8B6 mov ecx, [esp+0x38]
    c.eax = 0u;  // 0064A8BA xor eax, eax
    c.esi = 0u;  // 0064A8BC xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0064A8C0 setnle al
    if (c.eax == c.edi) goto loc_0064A908;  // 0064A8C5 jz 0x0064A908
loc_0064A8C7:
    if (c.esi < c.ecx) {  // 0064A8C9 jnb 0x0064A8D4
        c.ecx = R32(c.esp + 0x30u);  // 0064A8CB mov ecx, [esp+0x30]
        c.eax = c.ecx + c.esi * 4;  // 0064A8CF lea eax, [ecx+esi*4]
        goto loc_0064A8EC;  // 0064A8D2 jmp 0x0064A8EC
    }
    c.eax = c.esi + 0x1u;  // 0064A8D4 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0064A8D7 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0064A8DA push edx
    Push(c, c.eax);  // 0064A8DB push eax
    c.ecx = c.esp + 0x38u;  // 0064A8DC lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0064A8E5);  // 0064A8E0 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 0064A8E5 mov eax, [esp+0x30]
    c.eax = c.eax + c.esi * 4;  // 0064A8E9 lea eax, [eax+esi*4]
loc_0064A8EC:
    c.eax = R32(c.eax);  // 0064A8EC mov eax, [eax]
    Push(c, c.eax);  // 0064A8EE push eax
    CallAt(c, R32(0x922540u), 0x0064A8F5);  // 0064A8EF call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 0064A8F5 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 0064A8F9 add esp, 0x04
    c.esi = c.esi + 1u;  // 0064A8FC inc esi
    c.eax = 0u;  // 0064A8FD xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0064A901 setl al
    if (c.eax != c.edi) goto loc_0064A8C7;  // 0064A906 jnz 0x0064A8C7
loc_0064A908:
    c.eax = R32(0x921F04u);  // 0064A908 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 0064A90F jz 0x0064A916
        c.eax = c.eax + 0x4u;  // 0064A911 add eax, 0x04
        goto loc_0064A918;  // 0064A914 jmp 0x0064A918
    }
    c.eax = 0u;  // 0064A916 xor eax, eax
loc_0064A918:
    c.esi = R32(c.eax);  // 0064A918 mov esi, [eax]
    Push(c, 0xCu);  // 0064A91A push 0x0C
    CallAt(c, R32(0x922928u), 0x0064A922);  // 0064A91C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064A922 add esp, 0x04
    if (c.eax != c.edi) {  // 0064A927 jz 0x0064A93B
        W32(c.eax, 0x7F5BA0u);  // 0064A929 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x611C50u);  // 0064A92F mov dword ptr [eax+0x04], 0x611C50
        W32(c.eax + 0x8u, c.esi);  // 0064A936 mov [eax+0x08], esi
        goto loc_0064A93D;  // 0064A939 jmp 0x0064A93D
    }
    c.eax = 0u;  // 0064A93B xor eax, eax
loc_0064A93D:
    Push(c, c.edi);  // 0064A93D push edi
    Push(c, c.eax);  // 0064A93E push eax
    Push(c, c.esi);  // 0064A93F push esi
    Push(c, c.edi);  // 0064A940 push edi
    Push(c, c.edi);  // 0064A941 push edi
    Push(c, c.edi);  // 0064A942 push edi
    CallAt(c, R32(0x92216Cu), 0x0064A949);  // 0064A943 call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 0064A949 mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0064A94D add esp, 0x18
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0064A952 mov byte ptr [esp+0x8C], bl
    if (ua != ub) {  // 0064A959 jz 0x0064A964
        Push(c, c.eax);  // 0064A95B push eax
        CallAt(c, 0x002F5E10, 0x0064A961);  // 0064A95C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0064A961 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 0064A964 mov eax, [esp+0x3C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x8Cu, uint8_t(0x0u));  // 0064A96A mov byte ptr [esp+0x8C], 0x00
    if (ua != ub) {  // 0064A972 jz 0x0064A97D
        Push(c, c.eax);  // 0064A974 push eax
        CallAt(c, 0x002F5E10, 0x0064A97A);  // 0064A975 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0064A97A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x84u);  // 0064A97D mov ecx, [esp+0x84]
    c.edi = Pop(c);  // 0064A984 pop edi
    c.esi = Pop(c);  // 0064A985 pop esi
    c.ebp = Pop(c);  // 0064A986 pop ebp
    W32(c.fs_base, c.ecx);  // 0064A987 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0064A98E pop ebx
    c.esp = c.esp + 0x80u;  // 0064A98F add esp, 0x80
    return Ret(c);  // 0064A995 ret
}

// BroLvl_pianlupo_Event6MoveIntoCaves (006547C0): calls BroScr_MusicStopThenPlay, the script interface's GScr_SetCvar ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev6_skipto_playerstart"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_start_trig"), Scr_HashName ("piano_lupo::event6_move_into_caves"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev6_micq"), Scr_HashName ("piano_lupo::event6_move_into_caves_queue"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_navmed_move2"), the script interface's Ent_UseBy, Scr_Wait, the script interface's GScr_GetEntArray ("ev6_navmed_move3"), the script interface's Ent_UseBy, Scr_Wait, Scr_HashName ("naval guy move up 4"), the script interface's Scr_QueueNotify, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, Scr_WaitFrames, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start1"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start2"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start3"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start4"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start5"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "ev6_naval_goal3"), the script interface's GScr_SetGoalPosFromNode (notify hashes 0xFFFFFFFF, 0x1955BF52, 0xD52CC6B7, 0x5DC0477D, 0xFC720CDE, 0xE2A210CF, 0x3DCCCCCD); sets to 1 the byte +0x260 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn, BroLvl_piano_lupo_Event6WoundedSets, BroLvl_piano_lupo_Event6FlakPuffs, BroLvl_piano_lupo_Event6CavePuffs, BroLvl_piano_lupo_Event6CampAi, Bro_piano_lupo__event6_tree_fall; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event6MoveIntoCaves(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006547C0 push 0xFFFFFFFF
    Push(c, 0x357FCAu);  // 006547C2 push 0x357FCA
    c.eax = R32(c.fs_base);  // 006547C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006547CD push eax
    W32(c.fs_base, c.esp);  // 006547CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006547D5 sub esp, 0x44
    c.eax = R32(0x921F04u);  // 006547D8 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 006547DD push ebx
    Push(c, c.ebp);  // 006547DE push ebp
    Push(c, c.esi);  // 006547DF push esi
    Push(c, c.edi);  // 006547E0 push edi
    Push(c, 0x80DE50u);  // 006547E1 push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 006547E6 lea ecx, [esp+0x14]
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 006547EA mov byte ptr [eax+0x260], 0x01
    CallAt(c, 0x0011EB50, 0x006547F6);  // 006547F1 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006547F6 lea ecx, [esp+0x10]
    c.ebx = 0u;  // 006547FA xor ebx, ebx
    Push(c, c.ecx);  // 006547FC push ecx
    W32(c.esp + 0x60u, c.ebx);  // 006547FD mov [esp+0x60], ebx
    CallAt(c, 0x00182650, 0x00654806);  // 00654801 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 00654806 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00654809 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0065480C lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edi);  // 00654810 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00654819);  // 00654814 call 0x0011D640
    Push(c, 0x83C354u);  // 00654819 push 0x83C354
    Push(c, 0x83C34Cu);  // 0065481E push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00654829);  // 00654823 call [0x009222E4]
    c.edx = R32(0x921F04u);  // 00654829 mov edx, [0x00921F04]
    W8(c.edx + 0x8F0u, uint8_t((c.ebx & 0xFF)));  // 0065482F mov byte ptr [edx+0x8F0], bl
    c.eax = R32(0x921F04u);  // 00654835 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x5u);  // 0065483A mov dword ptr [eax+0x864], 0x05
    c.ecx = R32(0x921F04u);  // 00654844 mov ecx, [0x00921F04]
    W32(c.ecx + 0x938u, c.ebx);  // 0065484A mov [ecx+0x938], ebx
    c.edx = R32(0x921F04u);  // 00654850 mov edx, [0x00921F04]
    W32(c.edx + 0x85Cu, c.ebx);  // 00654856 mov [edx+0x85C], ebx
    c.eax = R32(0x921F04u);  // 0065485C mov eax, [0x00921F04]
    W32(c.eax + 0x91Cu, c.ebx);  // 00654861 mov [eax+0x91C], ebx
    c.eax = R32(0x921F04u);  // 00654867 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065486C add esp, 0x08
    if (c.eax != c.ebx) {  // 00654871 jz 0x00654878
        c.eax = c.eax + 0x4u;  // 00654873 add eax, 0x04
        goto loc_0065487A;  // 00654876 jmp 0x0065487A
    }
    c.eax = 0u;  // 00654878 xor eax, eax
loc_0065487A:
    LoadSS(c, 0, R32(0x83EB20u));  // 0065487A movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00654882 mov esi, [eax]
    Push(c, 0x14u);  // 00654884 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00654886 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00654892);  // 0065488C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654892 add esp, 0x04
    if (c.eax != c.ebx) {  // 00654897 jz 0x006548B6
        c.ecx = R32(c.esp + 0x10u);  // 00654899 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0065489D mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 006548A3 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 006548AA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006548AD mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 006548B0 mov byte ptr [eax+0x10], 0x00
        goto loc_006548B8;  // 006548B4 jmp 0x006548B8
    }
    c.eax = 0u;  // 006548B6 xor eax, eax
loc_006548B8:
    Push(c, c.ebx);  // 006548B8 push ebx
    Push(c, c.eax);  // 006548B9 push eax
    Push(c, c.esi);  // 006548BA push esi
    Push(c, c.ebx);  // 006548BB push ebx
    Push(c, c.ebx);  // 006548BC push ebx
    Push(c, c.ebx);  // 006548BD push ebx
    CallAt(c, R32(0x92216Cu), 0x006548C4);  // 006548BE call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006548C4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006548C9 add esp, 0x18
    if (c.eax != c.ebx) {  // 006548CE jz 0x006548D5
        c.eax = c.eax + 0x4u;  // 006548D0 add eax, 0x04
        goto loc_006548D7;  // 006548D3 jmp 0x006548D7
    }
    c.eax = 0u;  // 006548D5 xor eax, eax
loc_006548D7:
    c.eax = R32(c.eax);  // 006548D7 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 006548D9 push 0x1955BF52
    Push(c, c.eax);  // 006548DE push eax
    CallAt(c, R32(0x9221A4u), 0x006548E5);  // 006548DF call [0x009221A4]
    Push(c, c.ebx);  // 006548E5 push ebx
    CallAt(c, 0x0011E540, 0x006548EB);  // 006548E6 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006548EB mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006548F0 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006548F5 jz 0x006548FC
        c.eax = c.eax + 0x4u;  // 006548F7 add eax, 0x04
        goto loc_006548FE;  // 006548FA jmp 0x006548FE
    }
    c.eax = 0u;  // 006548FC xor eax, eax
loc_006548FE:
    c.eax = R32(c.eax);  // 006548FE mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00654900 push 0xD52CC6B7
    Push(c, c.eax);  // 00654905 push eax
    CallAt(c, R32(0x9221A4u), 0x0065490C);  // 00654906 call [0x009221A4]
    Push(c, c.ebx);  // 0065490C push ebx
    CallAt(c, 0x0011E540, 0x00654912);  // 0065490D call 0x0011E540
    c.eax = R32(0x921F04u);  // 00654912 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00654917 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0065491C jz 0x00654923
        c.eax = c.eax + 0x4u;  // 0065491E add eax, 0x04
        goto loc_00654925;  // 00654921 jmp 0x00654925
    }
    c.eax = 0u;  // 00654923 xor eax, eax
loc_00654925:
    c.eax = R32(c.eax);  // 00654925 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00654927 push 0xD52CC6B7
    Push(c, c.eax);  // 0065492C push eax
    CallAt(c, R32(0x9221A4u), 0x00654933);  // 0065492D call [0x009221A4]
    Push(c, c.ebx);  // 00654933 push ebx
    CallAt(c, 0x0011E540, 0x00654939);  // 00654934 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00654939 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065493E add esp, 0x0C
    if (c.eax != c.ebx) {  // 00654943 jz 0x0065494A
        c.eax = c.eax + 0x4u;  // 00654945 add eax, 0x04
        goto loc_0065494C;  // 00654948 jmp 0x0065494C
    }
    c.eax = 0u;  // 0065494A xor eax, eax
loc_0065494C:
    c.eax = R32(c.eax);  // 0065494C mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0065494E push 0xD52CC6B7
    Push(c, c.eax);  // 00654953 push eax
    CallAt(c, R32(0x9221A4u), 0x0065495A);  // 00654954 call [0x009221A4]
    Push(c, c.ebx);  // 0065495A push ebx
    CallAt(c, 0x0011E540, 0x00654960);  // 0065495B call 0x0011E540
    c.eax = R32(0x921F04u);  // 00654960 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00654965 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0065496A jz 0x00654971
        c.eax = c.eax + 0x4u;  // 0065496C add eax, 0x04
        goto loc_00654973;  // 0065496F jmp 0x00654973
    }
    c.eax = 0u;  // 00654971 xor eax, eax
loc_00654973:
    c.eax = R32(c.eax);  // 00654973 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00654975 push 0xD52CC6B7
    Push(c, c.eax);  // 0065497A push eax
    CallAt(c, R32(0x9221A4u), 0x00654981);  // 0065497B call [0x009221A4]
    Push(c, c.ebx);  // 00654981 push ebx
    CallAt(c, 0x0011E540, 0x00654987);  // 00654982 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00654987 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065498C add esp, 0x0C
    if (c.eax != c.ebx) {  // 00654991 jz 0x00654998
        c.eax = c.eax + 0x4u;  // 00654993 add eax, 0x04
        goto loc_0065499A;  // 00654996 jmp 0x0065499A
    }
    c.eax = 0u;  // 00654998 xor eax, eax
loc_0065499A:
    c.eax = R32(c.eax);  // 0065499A mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0065499C push 0x5DC0477D
    Push(c, c.eax);  // 006549A1 push eax
    CallAt(c, R32(0x9221A4u), 0x006549A8);  // 006549A2 call [0x009221A4]
    Push(c, c.ebx);  // 006549A8 push ebx
    CallAt(c, 0x0011E540, 0x006549AE);  // 006549A9 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006549AE mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006549B3 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006549B8 jz 0x006549BF
        c.eax = c.eax + 0x4u;  // 006549BA add eax, 0x04
        goto loc_006549C1;  // 006549BD jmp 0x006549C1
    }
    c.eax = 0u;  // 006549BF xor eax, eax
loc_006549C1:
    c.eax = R32(c.eax);  // 006549C1 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006549C3 push 0xD52CC6B7
    Push(c, c.eax);  // 006549C8 push eax
    CallAt(c, R32(0x9221A4u), 0x006549CF);  // 006549C9 call [0x009221A4]
    Push(c, c.ebx);  // 006549CF push ebx
    CallAt(c, 0x0011E540, 0x006549D5);  // 006549D0 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006549D5 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006549DA add esp, 0x0C
    if (c.eax != c.ebx) {  // 006549DF jz 0x006549E6
        c.eax = c.eax + 0x4u;  // 006549E1 add eax, 0x04
        goto loc_006549E8;  // 006549E4 jmp 0x006549E8
    }
    c.eax = 0u;  // 006549E6 xor eax, eax
loc_006549E8:
    c.eax = R32(c.eax);  // 006549E8 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 006549EA push 0x5DC0477D
    Push(c, c.eax);  // 006549EF push eax
    CallAt(c, R32(0x9221A4u), 0x006549F6);  // 006549F0 call [0x009221A4]
    Push(c, c.ebx);  // 006549F6 push ebx
    CallAt(c, 0x0011E540, 0x006549FC);  // 006549F7 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006549FC mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00654A01 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00654A06 jz 0x00654A0D
        c.eax = c.eax + 0x4u;  // 00654A08 add eax, 0x04
        goto loc_00654A0F;  // 00654A0B jmp 0x00654A0F
    }
    c.eax = 0u;  // 00654A0D xor eax, eax
loc_00654A0F:
    c.eax = R32(c.eax);  // 00654A0F mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00654A11 push 0xD52CC6B7
    Push(c, c.eax);  // 00654A16 push eax
    CallAt(c, R32(0x9221A4u), 0x00654A1D);  // 00654A17 call [0x009221A4]
    Push(c, c.ebx);  // 00654A1D push ebx
    CallAt(c, 0x0011E540, 0x00654A23);  // 00654A1E call 0x0011E540
    c.eax = R32(0x921F04u);  // 00654A23 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00654A28 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00654A2D jz 0x00654A34
        c.eax = c.eax + 0x4u;  // 00654A2F add eax, 0x04
        goto loc_00654A36;  // 00654A32 jmp 0x00654A36
    }
    c.eax = 0u;  // 00654A34 xor eax, eax
loc_00654A36:
    c.eax = R32(c.eax);  // 00654A36 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00654A38 push 0x5DC0477D
    Push(c, c.eax);  // 00654A3D push eax
    CallAt(c, R32(0x9221A4u), 0x00654A44);  // 00654A3E call [0x009221A4]
    Push(c, c.ebx);  // 00654A44 push ebx
    CallAt(c, 0x0011E540, 0x00654A4A);  // 00654A45 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00654A4A mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00654A4F add esp, 0x0C
    if (c.eax != c.ebx) {  // 00654A54 jz 0x00654A5B
        c.eax = c.eax + 0x4u;  // 00654A56 add eax, 0x04
        goto loc_00654A5D;  // 00654A59 jmp 0x00654A5D
    }
    c.eax = 0u;  // 00654A5B xor eax, eax
loc_00654A5D:
    c.eax = R32(c.eax);  // 00654A5D mov eax, [eax]
    Push(c, 0xFC720CDEu);  // 00654A5F push 0xFC720CDE
    Push(c, c.eax);  // 00654A64 push eax
    CallAt(c, R32(0x9221A4u), 0x00654A6B);  // 00654A65 call [0x009221A4]
    Push(c, c.ebx);  // 00654A6B push ebx
    CallAt(c, 0x0011E540, 0x00654A71);  // 00654A6C call 0x0011E540
    c.eax = R32(0x921F04u);  // 00654A71 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00654A76 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00654A7B jz 0x00654A82
        c.eax = c.eax + 0x4u;  // 00654A7D add eax, 0x04
        goto loc_00654A84;  // 00654A80 jmp 0x00654A84
    }
    c.eax = 0u;  // 00654A82 xor eax, eax
loc_00654A84:
    c.eax = R32(c.eax);  // 00654A84 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00654A86 push 0xD52CC6B7
    Push(c, c.eax);  // 00654A8B push eax
    CallAt(c, R32(0x9221A4u), 0x00654A92);  // 00654A8C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00654A92 add esp, 0x08
    Push(c, 0x812D28u);  // 00654A95 push 0x812D28
    c.ecx = c.esp + 0x14u;  // 00654A9A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654AA3);  // 00654A9E call 0x0011EB50
    Push(c, c.ebx);  // 00654AA3 push ebx
    Push(c, c.ebx);  // 00654AA4 push ebx
    Push(c, c.ebx);  // 00654AA5 push ebx
    c.edx = c.esp + 0x1Cu;  // 00654AA6 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00654AAA push 0xD786B4C
    Push(c, c.edx);  // 00654AAF push edx
    W32(c.esp + 0x70u, 0x1u);  // 00654AB0 mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221C4u), 0x00654ABE);  // 00654AB8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00654ABE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00654AC1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00654AC5 mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 00654AC7 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00654AD0);  // 00654ACB call 0x0011D640
    c.eax = c.esp + 0x24u;  // 00654AD0 lea eax, [esp+0x24]
    Push(c, c.esi);  // 00654AD4 push esi
    Push(c, c.eax);  // 00654AD5 push eax
    CallAt(c, R32(0x922B20u), 0x00654ADC);  // 00654AD6 call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 00654ADC mov ecx, [eax+0x08]
    c.edx = R32(0x921F04u);  // 00654ADF mov edx, [0x00921F04]
    c.ebx = R32(c.eax);  // 00654AE5 mov ebx, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 00654AE7 mov ebp, [eax+0x04]
    c.esi = R32(c.edx + 0x7F8u);  // 00654AEA mov esi, [edx+0x7F8]
    Push(c, 0x18u);  // 00654AF0 push 0x18
    W32(c.esp + 0x44u, c.ecx);  // 00654AF2 mov [esp+0x44], ecx
    CallAt(c, R32(0x922928u), 0x00654AFC);  // 00654AF6 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00654AFC add esp, 0x0C
    if (c.eax != 0) {  // 00654B01 jz 0x00654B24
        c.edx = R32(c.esp + 0x38u);  // 00654B03 mov edx, [esp+0x38]
        c.ecx = c.eax + 0xCu;  // 00654B07 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00654B0A mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 00654B10 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 00654B17 mov [eax+0x08], esi
        W32(c.ecx, c.ebx);  // 00654B1A mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebp);  // 00654B1C mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.edx);  // 00654B1F mov [ecx+0x08], edx
        goto loc_00654B26;  // 00654B22 jmp 0x00654B26
    }
    c.eax = 0u;  // 00654B24 xor eax, eax
loc_00654B26:
    Push(c, 0x0u);  // 00654B26 push 0x00
    Push(c, c.eax);  // 00654B28 push eax
    Push(c, c.esi);  // 00654B29 push esi
    Push(c, 0x0u);  // 00654B2A push 0x00
    Push(c, 0x0u);  // 00654B2C push 0x00
    Push(c, 0x0u);  // 00654B2E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654B36);  // 00654B30 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00654B36 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00654B3B add esp, 0x18
    if (c.eax != 0) {  // 00654B40 jz 0x00654B47
        c.ecx = c.eax + 0x4u;  // 00654B42 lea ecx, [eax+0x04]
        goto loc_00654B49;  // 00654B45 jmp 0x00654B49
    }
    c.ecx = 0u;  // 00654B47 xor ecx, ecx
loc_00654B49:
    c.eax = 0x15A0EF0u;  // 00654B49 mov eax, 0x15A0EF0
    Push(c, c.eax);  // 00654B4E push eax
    Push(c, c.ecx);  // 00654B4F push ecx
    c.ecx = R32(c.ecx);  // 00654B50 mov ecx, [ecx]
    c.eax = c.esp;  // 00654B52 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00654B54 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00654B58 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00654B5F);  // 00654B5A call 0x0011E570
    c.eax = R32(0x921F04u);  // 00654B5F mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00654B64 add esp, 0x08
    if (c.eax != 0) {  // 00654B69 jz 0x00654B70
        c.eax = c.eax + 0x4u;  // 00654B6B add eax, 0x04
        goto loc_00654B72;  // 00654B6E jmp 0x00654B72
    }
    c.eax = 0u;  // 00654B70 xor eax, eax
loc_00654B72:
    c.esi = R32(c.eax);  // 00654B72 mov esi, [eax]
    Push(c, 0xCu);  // 00654B74 push 0x0C
    CallAt(c, R32(0x922928u), 0x00654B7C);  // 00654B76 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654B7C add esp, 0x04
    if (c.eax != 0) {  // 00654B81 jz 0x00654B95
        W32(c.eax, 0x7F5BA0u);  // 00654B83 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64D510u);  // 00654B89 mov dword ptr [eax+0x04], 0x64D510
        W32(c.eax + 0x8u, c.esi);  // 00654B90 mov [eax+0x08], esi
        goto loc_00654B97;  // 00654B93 jmp 0x00654B97
    }
    c.eax = 0u;  // 00654B95 xor eax, eax
loc_00654B97:
    Push(c, 0x0u);  // 00654B97 push 0x00
    Push(c, c.eax);  // 00654B99 push eax
    Push(c, c.esi);  // 00654B9A push esi
    Push(c, 0x0u);  // 00654B9B push 0x00
    Push(c, 0x0u);  // 00654B9D push 0x00
    Push(c, 0x0u);  // 00654B9F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654BA7);  // 00654BA1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00654BA7 add esp, 0x18
    Push(c, 0x811D8Cu);  // 00654BAA push 0x811D8C
    c.ecx = c.esp + 0x14u;  // 00654BAF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654BB8);  // 00654BB3 call 0x0011EB50
    Push(c, 0x0u);  // 00654BB8 push 0x00
    Push(c, 0x0u);  // 00654BBA push 0x00
    Push(c, 0x0u);  // 00654BBC push 0x00
    c.edx = c.esp + 0x1Cu;  // 00654BBE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00654BC2 push 0xD786B4C
    Push(c, c.edx);  // 00654BC7 push edx
    W32(c.esp + 0x70u, 0x2u);  // 00654BC8 mov dword ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221C4u), 0x00654BD6);  // 00654BD0 call [0x009221C4]
    c.esi = c.eax;  // 00654BD6 mov esi, eax
    c.eax = c.esp + 0x34u;  // 00654BD8 lea eax, [esp+0x34]
    Push(c, 0x812D40u);  // 00654BDC push 0x812D40
    Push(c, c.eax);  // 00654BE1 push eax
    CallAt(c, 0x0011D890, 0x00654BE7);  // 00654BE2 call 0x0011D890
    c.eax = R32(c.eax);  // 00654BE7 mov eax, [eax]
    Push(c, c.eax);  // 00654BE9 push eax
    Push(c, 0xE2A210CFu);  // 00654BEA push 0xE2A210CF
    Push(c, c.esi);  // 00654BEF push esi
    CallAt(c, R32(0x9221C0u), 0x00654BF6);  // 00654BF0 call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00654BF6 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00654BF9 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edi);  // 00654BFD mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00654C06);  // 00654C01 call 0x0011D640
    Push(c, 0x8128D0u);  // 00654C06 push 0x8128D0
    c.ecx = c.esp + 0x14u;  // 00654C0B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654C14);  // 00654C0F call 0x0011EB50
    Push(c, 0x0u);  // 00654C14 push 0x00
    Push(c, 0x0u);  // 00654C16 push 0x00
    Push(c, 0x0u);  // 00654C18 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00654C1A lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00654C1E push 0xD786B4C
    Push(c, c.ecx);  // 00654C23 push ecx
    W32(c.esp + 0x70u, 0x3u);  // 00654C24 mov dword ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221C4u), 0x00654C32);  // 00654C2C call [0x009221C4]
    c.edx = c.esp + 0x34u;  // 00654C32 lea edx, [esp+0x34]
    Push(c, 0x8128A4u);  // 00654C36 push 0x8128A4
    Push(c, c.edx);  // 00654C3B push edx
    c.esi = c.eax;  // 00654C3C mov esi, eax
    CallAt(c, 0x0011D890, 0x00654C43);  // 00654C3E call 0x0011D890
    c.eax = R32(c.eax);  // 00654C43 mov eax, [eax]
    Push(c, c.eax);  // 00654C45 push eax
    Push(c, 0xE2A210CFu);  // 00654C46 push 0xE2A210CF
    Push(c, c.esi);  // 00654C4B push esi
    CallAt(c, R32(0x9221C0u), 0x00654C52);  // 00654C4C call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00654C52 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00654C55 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edi);  // 00654C59 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00654C62);  // 00654C5D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00654C62 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00654C69 jz 0x00654C70
        c.eax = c.eax + 0x4u;  // 00654C6B add eax, 0x04
        goto loc_00654C72;  // 00654C6E jmp 0x00654C72
    }
    c.eax = 0u;  // 00654C70 xor eax, eax
loc_00654C72:
    c.esi = R32(c.eax);  // 00654C72 mov esi, [eax]
    Push(c, 0xCu);  // 00654C74 push 0x0C
    CallAt(c, R32(0x922928u), 0x00654C7C);  // 00654C76 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654C7C add esp, 0x04
    if (c.eax != 0) {  // 00654C81 jz 0x00654C95
        W32(c.eax, 0x7F5BA0u);  // 00654C83 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x644AD0u);  // 00654C89 mov dword ptr [eax+0x04], 0x644AD0
        W32(c.eax + 0x8u, c.esi);  // 00654C90 mov [eax+0x08], esi
        goto loc_00654C97;  // 00654C93 jmp 0x00654C97
    }
    c.eax = 0u;  // 00654C95 xor eax, eax
loc_00654C97:
    Push(c, 0x0u);  // 00654C97 push 0x00
    Push(c, c.eax);  // 00654C99 push eax
    Push(c, c.esi);  // 00654C9A push esi
    Push(c, 0x0u);  // 00654C9B push 0x00
    Push(c, 0x0u);  // 00654C9D push 0x00
    Push(c, 0x0u);  // 00654C9F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654CA7);  // 00654CA1 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00654CA7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00654CAC add esp, 0x18
    if (c.eax != 0) {  // 00654CB1 jz 0x00654CB8
        c.eax = c.eax + 0x4u;  // 00654CB3 add eax, 0x04
        goto loc_00654CBA;  // 00654CB6 jmp 0x00654CBA
    }
    c.eax = 0u;  // 00654CB8 xor eax, eax
loc_00654CBA:
    c.esi = R32(c.eax);  // 00654CBA mov esi, [eax]
    Push(c, 0x10u);  // 00654CBC push 0x10
    CallAt(c, R32(0x922928u), 0x00654CC4);  // 00654CBE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654CC4 add esp, 0x04
    if (c.eax != 0) {  // 00654CC9 jz 0x00654CE4
        W32(c.eax, 0x7F4A1Cu);  // 00654CCB mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x62D360u);  // 00654CD1 mov dword ptr [eax+0x04], 0x62D360
        W32(c.eax + 0x8u, c.esi);  // 00654CD8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 00654CDB mov dword ptr [eax+0x0C], 0x01
        goto loc_00654CE6;  // 00654CE2 jmp 0x00654CE6
    }
    c.eax = 0u;  // 00654CE4 xor eax, eax
loc_00654CE6:
    Push(c, 0x0u);  // 00654CE6 push 0x00
    Push(c, c.eax);  // 00654CE8 push eax
    Push(c, c.esi);  // 00654CE9 push esi
    Push(c, 0x0u);  // 00654CEA push 0x00
    Push(c, 0x0u);  // 00654CEC push 0x00
    Push(c, 0x0u);  // 00654CEE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654CF6);  // 00654CF0 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00654CF6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00654CFB add esp, 0x18
    if (c.eax != 0) {  // 00654D00 jz 0x00654D07
        c.eax = c.eax + 0x4u;  // 00654D02 add eax, 0x04
        goto loc_00654D09;  // 00654D05 jmp 0x00654D09
    }
    c.eax = 0u;  // 00654D07 xor eax, eax
loc_00654D09:
    c.esi = R32(c.eax);  // 00654D09 mov esi, [eax]
    Push(c, 0xCu);  // 00654D0B push 0x0C
    CallAt(c, R32(0x922928u), 0x00654D13);  // 00654D0D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654D13 add esp, 0x04
    if (c.eax != 0) {  // 00654D18 jz 0x00654D2C
        W32(c.eax, 0x7F5BA0u);  // 00654D1A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62C100u);  // 00654D20 mov dword ptr [eax+0x04], 0x62C100
        W32(c.eax + 0x8u, c.esi);  // 00654D27 mov [eax+0x08], esi
        goto loc_00654D2E;  // 00654D2A jmp 0x00654D2E
    }
    c.eax = 0u;  // 00654D2C xor eax, eax
loc_00654D2E:
    Push(c, 0x0u);  // 00654D2E push 0x00
    Push(c, c.eax);  // 00654D30 push eax
    Push(c, c.esi);  // 00654D31 push esi
    Push(c, 0x0u);  // 00654D32 push 0x00
    Push(c, 0x0u);  // 00654D34 push 0x00
    Push(c, 0x0u);  // 00654D36 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654D3E);  // 00654D38 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00654D3E mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00654D43 add esp, 0x18
    if (c.eax != 0) {  // 00654D48 jz 0x00654D4F
        c.eax = c.eax + 0x4u;  // 00654D4A add eax, 0x04
        goto loc_00654D51;  // 00654D4D jmp 0x00654D51
    }
    c.eax = 0u;  // 00654D4F xor eax, eax
loc_00654D51:
    c.esi = R32(c.eax);  // 00654D51 mov esi, [eax]
    Push(c, 0xCu);  // 00654D53 push 0x0C
    CallAt(c, R32(0x922928u), 0x00654D5B);  // 00654D55 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654D5B add esp, 0x04
    if (c.eax != 0) {  // 00654D60 jz 0x00654D74
        W32(c.eax, 0x7F5BA0u);  // 00654D62 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6106D0u);  // 00654D68 mov dword ptr [eax+0x04], 0x6106D0
        W32(c.eax + 0x8u, c.esi);  // 00654D6F mov [eax+0x08], esi
        goto loc_00654D76;  // 00654D72 jmp 0x00654D76
    }
    c.eax = 0u;  // 00654D74 xor eax, eax
loc_00654D76:
    Push(c, 0x0u);  // 00654D76 push 0x00
    Push(c, c.eax);  // 00654D78 push eax
    Push(c, c.esi);  // 00654D79 push esi
    Push(c, 0x0u);  // 00654D7A push 0x00
    Push(c, 0x0u);  // 00654D7C push 0x00
    Push(c, 0x0u);  // 00654D7E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654D86);  // 00654D80 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00654D86 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00654D8B add esp, 0x18
    if (c.eax != 0) {  // 00654D90 jz 0x00654D97
        c.ecx = c.eax + 0x4u;  // 00654D92 lea ecx, [eax+0x04]
        goto loc_00654D99;  // 00654D95 jmp 0x00654D99
    }
    c.ecx = 0u;  // 00654D97 xor ecx, ecx
loc_00654D99:
    Push(c, c.ecx);  // 00654D99 push ecx
    c.ecx = R32(c.ecx);  // 00654D9A mov ecx, [ecx]
    c.eax = c.esp;  // 00654D9C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00654D9E mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00654DA2 mov [eax], ecx
    CallAt(c, 0x00612FA0, 0x00654DA9);  // 00654DA4 call 0x00612FA0
    c.eax = R32(0x921F04u);  // 00654DA9 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00654DAE add esp, 0x04
    if (c.eax != 0) {  // 00654DB3 jz 0x00654DBA
        c.eax = c.eax + 0x4u;  // 00654DB5 add eax, 0x04
        goto loc_00654DBC;  // 00654DB8 jmp 0x00654DBC
    }
    c.eax = 0u;  // 00654DBA xor eax, eax
loc_00654DBC:
    c.esi = R32(c.eax);  // 00654DBC mov esi, [eax]
    Push(c, 0xCu);  // 00654DBE push 0x0C
    CallAt(c, R32(0x922928u), 0x00654DC6);  // 00654DC0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654DC6 add esp, 0x04
    if (c.eax != 0) {  // 00654DCB jz 0x00654DDF
        W32(c.eax, 0x7F5BA0u);  // 00654DCD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605D20u);  // 00654DD3 mov dword ptr [eax+0x04], 0x605D20
        W32(c.eax + 0x8u, c.esi);  // 00654DDA mov [eax+0x08], esi
        goto loc_00654DE1;  // 00654DDD jmp 0x00654DE1
    }
    c.eax = 0u;  // 00654DDF xor eax, eax
loc_00654DE1:
    Push(c, 0x0u);  // 00654DE1 push 0x00
    Push(c, c.eax);  // 00654DE3 push eax
    Push(c, c.esi);  // 00654DE4 push esi
    Push(c, 0x0u);  // 00654DE5 push 0x00
    Push(c, 0x0u);  // 00654DE7 push 0x00
    Push(c, 0x0u);  // 00654DE9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654DF1);  // 00654DEB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00654DF1 add esp, 0x18
    Push(c, 0x80E2A0u);  // 00654DF4 push 0x80E2A0
    c.ecx = c.esp + 0x14u;  // 00654DF9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654E02);  // 00654DFD call 0x0011EB50
    Push(c, 0x0u);  // 00654E02 push 0x00
    Push(c, 0x0u);  // 00654E04 push 0x00
    Push(c, 0x0u);  // 00654E06 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00654E08 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00654E0C push 0xD786B4C
    Push(c, c.edx);  // 00654E11 push edx
    W32(c.esp + 0x70u, 0x4u);  // 00654E12 mov dword ptr [esp+0x70], 0x04
    CallAt(c, R32(0x9221C4u), 0x00654E20);  // 00654E1A call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00654E20 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00654E26 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00654E2C push ecx
    Push(c, c.eax);  // 00654E2D push eax
    CallAt(c, R32(0x92252Cu), 0x00654E34);  // 00654E2E call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00654E34 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00654E37 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edi);  // 00654E3B mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00654E44);  // 00654E3F call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00654E44 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00654E4E);  // 00654E49 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00654E4E add esp, 0x04
    Push(c, 0x80E27Cu);  // 00654E51 push 0x80E27C
    c.ecx = c.esp + 0x14u;  // 00654E56 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654E5F);  // 00654E5A call 0x0011EB50
    Push(c, 0x0u);  // 00654E5F push 0x00
    Push(c, 0x0u);  // 00654E61 push 0x00
    Push(c, 0x0u);  // 00654E63 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00654E65 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00654E69 push 0xD786B4C
    Push(c, c.edx);  // 00654E6E push edx
    W32(c.esp + 0x70u, 0x5u);  // 00654E6F mov dword ptr [esp+0x70], 0x05
    CallAt(c, R32(0x9221C4u), 0x00654E7D);  // 00654E77 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00654E7D mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00654E83 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00654E89 push ecx
    Push(c, c.eax);  // 00654E8A push eax
    CallAt(c, R32(0x92252Cu), 0x00654E91);  // 00654E8B call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00654E91 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00654E94 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edi);  // 00654E98 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00654EA1);  // 00654E9C call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00654EA1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00654EAB);  // 00654EA6 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 00654EAB mov esi, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00654EB1 add esp, 0x04
    if (c.esi != 0) {  // 00654EB6 jz 0x00654EBD
        c.esi = c.esi + 0x4u;  // 00654EB8 add esi, 0x04
        goto loc_00654EBF;  // 00654EBB jmp 0x00654EBF
    }
    c.esi = 0u;  // 00654EBD xor esi, esi
loc_00654EBF:
    c.edx = c.esp + 0x20u;  // 00654EBF lea edx, [esp+0x20]
    Push(c, 0x80E258u);  // 00654EC3 push 0x80E258
    Push(c, c.edx);  // 00654EC8 push edx
    CallAt(c, 0x0011D890, 0x00654ECE);  // 00654EC9 call 0x0011D890
    c.eax = R32(c.eax);  // 00654ECE mov eax, [eax]
    c.ecx = R32(c.esi);  // 00654ED0 mov ecx, [esi]
    Push(c, c.eax);  // 00654ED2 push eax
    Push(c, c.ecx);  // 00654ED3 push ecx
    CallAt(c, R32(0x9221A4u), 0x00654EDA);  // 00654ED4 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 00654EDA add esp, 0x0C
    c.ecx = c.esp;  // 00654EDD mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00654EDF mov [esp+0x24], esp
    Push(c, 0x812698u);  // 00654EE3 push 0x812698
    CallAt(c, 0x0011EB50, 0x00654EED);  // 00654EE8 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 00654EED lea eax, [esp+0x24]
    Push(c, c.eax);  // 00654EF1 push eax
    CallAt(c, 0x001AA3B0, 0x00654EF7);  // 00654EF2 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 00654EF7 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00654EFD mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00654F03 push eax
    Push(c, c.ecx);  // 00654F04 push ecx
    CallAt(c, R32(0x922618u), 0x00654F0B);  // 00654F05 call [0x00922618]
    Push(c, 0x0u);  // 00654F0B push 0x00
    CallAt(c, 0x0011E540, 0x00654F12);  // 00654F0D call 0x0011E540
    c.edx = R32(0x921F04u);  // 00654F12 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00654F18 mov eax, [edx+0x880]
    Push(c, c.eax);  // 00654F1E push eax
    CallAt(c, R32(0x92250Cu), 0x00654F25);  // 00654F1F call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 00654F25 add esp, 0x18
    Push(c, 0x812D14u);  // 00654F28 push 0x812D14
    c.ecx = c.esp + 0x14u;  // 00654F2D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654F36);  // 00654F31 call 0x0011EB50
    Push(c, 0x0u);  // 00654F36 push 0x00
    Push(c, 0x0u);  // 00654F38 push 0x00
    Push(c, 0x0u);  // 00654F3A push 0x00
    c.eax = c.esp + 0x1Cu;  // 00654F3C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00654F40 push 0xD786B4C
    Push(c, c.eax);  // 00654F45 push eax
    W32(c.esp + 0x70u, 0x6u);  // 00654F46 mov dword ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221C4u), 0x00654F54);  // 00654F4E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00654F54 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00654F57 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00654F5B mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 00654F5D mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00654F66);  // 00654F61 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00654F66 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00654F6B mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00654F71 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 00654F77 push ecx
    Push(c, c.eax);  // 00654F78 push eax
    CallAt(c, R32(0x92268Cu), 0x00654F7F);  // 00654F79 call [0x0092268C]
    c.ecx = c.esp + 0x44u;  // 00654F7F lea ecx, [esp+0x44]
    Push(c, c.esi);  // 00654F83 push esi
    Push(c, c.ecx);  // 00654F84 push ecx
    CallAt(c, R32(0x922BA0u), 0x00654F8B);  // 00654F85 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00654F8B mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00654F8D mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00654F91 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00654F94 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00654F98 mov edx, [eax+0x08]
    c.eax = c.esp + 0x58u;  // 00654F9B lea eax, [esp+0x58]
    Push(c, c.esi);  // 00654F9F push esi
    Push(c, c.eax);  // 00654FA0 push eax
    W32(c.esp + 0x44u, c.edx);  // 00654FA1 mov [esp+0x44], edx
    CallAt(c, R32(0x922B20u), 0x00654FAB);  // 00654FA5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00654FAB mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00654FAD mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00654FB1 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00654FB4 mov ecx, [0x00921F04]
    W32(c.esp + 0x4Cu, c.edx);  // 00654FBA mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00654FBE mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00654FC1 push 0x01
    W32(c.esp + 0x54u, c.eax);  // 00654FC3 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x880u);  // 00654FC7 mov eax, [ecx+0x880]
    c.edx = c.esp + 0x40u;  // 00654FCD lea edx, [esp+0x40]
    Push(c, c.edx);  // 00654FD1 push edx
    c.ecx = c.esp + 0x50u;  // 00654FD2 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00654FD6 push ecx
    Push(c, c.eax);  // 00654FD7 push eax
    CallAt(c, R32(0x9226F8u), 0x00654FDE);  // 00654FD8 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00654FDE mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00654FE4 mov eax, [edx+0x854]
    Push(c, c.eax);  // 00654FEA push eax
    CallAt(c, R32(0x92250Cu), 0x00654FF1);  // 00654FEB call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00654FF1 add esp, 0x2C
    Push(c, 0x812D00u);  // 00654FF4 push 0x812D00
    c.ecx = c.esp + 0x14u;  // 00654FF9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655002);  // 00654FFD call 0x0011EB50
    Push(c, 0x0u);  // 00655002 push 0x00
    Push(c, 0x0u);  // 00655004 push 0x00
    Push(c, 0x0u);  // 00655006 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00655008 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065500C push 0xD786B4C
    Push(c, c.eax);  // 00655011 push eax
    W32(c.esp + 0x70u, 0x7u);  // 00655012 mov dword ptr [esp+0x70], 0x07
    CallAt(c, R32(0x9221C4u), 0x00655020);  // 0065501A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00655020 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00655023 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00655027 mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 00655029 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00655032);  // 0065502D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00655032 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00655037 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 0065503D mov eax, [eax+0x854]
    Push(c, c.ecx);  // 00655043 push ecx
    Push(c, c.eax);  // 00655044 push eax
    CallAt(c, R32(0x92268Cu), 0x0065504B);  // 00655045 call [0x0092268C]
    c.ecx = c.esp + 0x50u;  // 0065504B lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0065504F push esi
    Push(c, c.ecx);  // 00655050 push ecx
    CallAt(c, R32(0x922BA0u), 0x00655057);  // 00655051 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00655057 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00655059 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0065505D mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00655060 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00655064 mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 00655067 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 0065506B push esi
    Push(c, c.eax);  // 0065506C push eax
    W32(c.esp + 0x50u, c.edx);  // 0065506D mov [esp+0x50], edx
    CallAt(c, R32(0x922B20u), 0x00655077);  // 00655071 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00655077 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00655079 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0065507D mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00655080 mov ecx, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 00655086 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0065508A mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0065508D push 0x01
    W32(c.esp + 0x48u, c.eax);  // 0065508F mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x854u);  // 00655093 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x4Cu;  // 00655099 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0065509D push edx
    c.ecx = c.esp + 0x44u;  // 0065509E lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006550A2 push ecx
    Push(c, c.eax);  // 006550A3 push eax
    CallAt(c, R32(0x9226F8u), 0x006550AA);  // 006550A4 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 006550AA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 006550B0 mov eax, [edx+0x960]
    Push(c, c.eax);  // 006550B6 push eax
    CallAt(c, R32(0x92250Cu), 0x006550BD);  // 006550B7 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 006550BD add esp, 0x2C
    Push(c, 0x812CECu);  // 006550C0 push 0x812CEC
    c.ecx = c.esp + 0x14u;  // 006550C5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006550CE);  // 006550C9 call 0x0011EB50
    Push(c, 0x0u);  // 006550CE push 0x00
    Push(c, 0x0u);  // 006550D0 push 0x00
    Push(c, 0x0u);  // 006550D2 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006550D4 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006550D8 push 0xD786B4C
    Push(c, c.eax);  // 006550DD push eax
    W32(c.esp + 0x70u, 0x8u);  // 006550DE mov dword ptr [esp+0x70], 0x08
    CallAt(c, R32(0x9221C4u), 0x006550EC);  // 006550E6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006550EC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006550EF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006550F3 mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 006550F5 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006550FE);  // 006550F9 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006550FE mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00655103 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 00655109 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 0065510F push ecx
    Push(c, c.eax);  // 00655110 push eax
    CallAt(c, R32(0x92268Cu), 0x00655117);  // 00655111 call [0x0092268C]
    c.ecx = c.esp + 0x50u;  // 00655117 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0065511B push esi
    Push(c, c.ecx);  // 0065511C push ecx
    CallAt(c, R32(0x922BA0u), 0x00655123);  // 0065511D call [0x00922BA0]
    c.edx = R32(c.eax);  // 00655123 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00655125 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00655129 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0065512C mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00655130 mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 00655133 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 00655137 push esi
    Push(c, c.eax);  // 00655138 push eax
    W32(c.esp + 0x50u, c.edx);  // 00655139 mov [esp+0x50], edx
    CallAt(c, R32(0x922B20u), 0x00655143);  // 0065513D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00655143 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00655145 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00655149 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0065514C mov ecx, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 00655152 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00655156 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00655159 push 0x01
    W32(c.esp + 0x48u, c.eax);  // 0065515B mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x960u);  // 0065515F mov eax, [ecx+0x960]
    c.edx = c.esp + 0x4Cu;  // 00655165 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00655169 push edx
    c.ecx = c.esp + 0x44u;  // 0065516A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0065516E push ecx
    Push(c, c.eax);  // 0065516F push eax
    CallAt(c, R32(0x9226F8u), 0x00655176);  // 00655170 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00655176 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 0065517C mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00655182 push eax
    CallAt(c, R32(0x92250Cu), 0x00655189);  // 00655183 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00655189 add esp, 0x2C
    Push(c, 0x812CD8u);  // 0065518C push 0x812CD8
    c.ecx = c.esp + 0x14u;  // 00655191 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065519A);  // 00655195 call 0x0011EB50
    Push(c, 0x0u);  // 0065519A push 0x00
    Push(c, 0x0u);  // 0065519C push 0x00
    Push(c, 0x0u);  // 0065519E push 0x00
    c.eax = c.esp + 0x1Cu;  // 006551A0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006551A4 push 0xD786B4C
    Push(c, c.eax);  // 006551A9 push eax
    W32(c.esp + 0x70u, 0x9u);  // 006551AA mov dword ptr [esp+0x70], 0x09
    CallAt(c, R32(0x9221C4u), 0x006551B8);  // 006551B2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006551B8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006551BB lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006551BF mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 006551C1 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006551CA);  // 006551C5 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006551CA mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006551CF mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8B8u);  // 006551D5 mov eax, [eax+0x8B8]
    Push(c, c.ecx);  // 006551DB push ecx
    Push(c, c.eax);  // 006551DC push eax
    CallAt(c, R32(0x92268Cu), 0x006551E3);  // 006551DD call [0x0092268C]
    c.ecx = c.esp + 0x50u;  // 006551E3 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 006551E7 push esi
    Push(c, c.ecx);  // 006551E8 push ecx
    CallAt(c, R32(0x922BA0u), 0x006551EF);  // 006551E9 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006551EF mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 006551F1 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 006551F5 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006551F8 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 006551FC mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 006551FF lea eax, [esp+0x4C]
    Push(c, c.esi);  // 00655203 push esi
    Push(c, c.eax);  // 00655204 push eax
    W32(c.esp + 0x50u, c.edx);  // 00655205 mov [esp+0x50], edx
    CallAt(c, R32(0x922B20u), 0x0065520F);  // 00655209 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0065520F mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00655211 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00655215 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00655218 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0065521C mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0065521F mov [esp+0x44], eax
    c.ecx = R32(0x921F04u);  // 00655223 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x8B8u);  // 00655229 mov eax, [ecx+0x8B8]
    Push(c, 0x1u);  // 0065522F push 0x01
    c.edx = c.esp + 0x4Cu;  // 00655231 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00655235 push edx
    c.ecx = c.esp + 0x44u;  // 00655236 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0065523A push ecx
    Push(c, c.eax);  // 0065523B push eax
    CallAt(c, R32(0x9226F8u), 0x00655242);  // 0065523C call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00655242 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00655248 mov eax, [edx+0x95C]
    Push(c, c.eax);  // 0065524E push eax
    CallAt(c, R32(0x92250Cu), 0x00655255);  // 0065524F call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00655255 add esp, 0x2C
    Push(c, 0x812CC4u);  // 00655258 push 0x812CC4
    c.ecx = c.esp + 0x14u;  // 0065525D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655266);  // 00655261 call 0x0011EB50
    Push(c, 0x0u);  // 00655266 push 0x00
    Push(c, 0x0u);  // 00655268 push 0x00
    Push(c, 0x0u);  // 0065526A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065526C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655270 push 0xD786B4C
    Push(c, c.eax);  // 00655275 push eax
    W32(c.esp + 0x70u, 0xAu);  // 00655276 mov dword ptr [esp+0x70], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00655284);  // 0065527E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00655284 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00655287 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0065528B mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 0065528D mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00655296);  // 00655291 call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 00655296 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0065529A push esi
    Push(c, c.ecx);  // 0065529B push ecx
    CallAt(c, R32(0x922BA0u), 0x006552A2);  // 0065529C call [0x00922BA0]
    c.edx = R32(c.eax);  // 006552A2 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 006552A4 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 006552A8 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 006552AB mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006552AF mov edx, [eax+0x08]
    c.eax = c.esp + 0x44u;  // 006552B2 lea eax, [esp+0x44]
    Push(c, c.esi);  // 006552B6 push esi
    Push(c, c.eax);  // 006552B7 push eax
    W32(c.esp + 0x48u, c.edx);  // 006552B8 mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x006552C2);  // 006552BC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006552C2 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 006552C4 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006552C8 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006552CB mov ecx, [0x00921F04]
    W32(c.esp + 0x38u, c.edx);  // 006552D1 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 006552D5 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006552D8 push 0x01
    W32(c.esp + 0x40u, c.eax);  // 006552DA mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0x95Cu);  // 006552DE mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x44u;  // 006552E4 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006552E8 push edx
    c.ecx = c.esp + 0x3Cu;  // 006552E9 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006552ED push ecx
    Push(c, c.eax);  // 006552EE push eax
    CallAt(c, R32(0x9226F8u), 0x006552F5);  // 006552EF call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 006552F5 add esp, 0x20
    Push(c, 0x82DDA8u);  // 006552F8 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006552FD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00655306);  // 00655301 call 0x0011EB50
    c.ebx = 0xBu;  // 00655306 mov ebx, 0x0B
    Push(c, 0x80E26Cu);  // 0065530B push 0x80E26C
    c.ecx = c.esp + 0x18u;  // 00655310 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebx);  // 00655314 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x0065531D);  // 00655318 call 0x0011EB50
    Push(c, 0x0u);  // 0065531D push 0x00
    Push(c, 0x0u);  // 0065531F push 0x00
    c.edx = c.esp + 0x20u;  // 00655321 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00655325 push edx
    c.eax = c.esp + 0x20u;  // 00655326 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0065532A push eax
    W8(c.esp + 0x6Cu, uint8_t(0xCu));  // 0065532B mov byte ptr [esp+0x6C], 0x0C
    CallAt(c, R32(0x9221CCu), 0x00655336);  // 00655330 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00655336 add esp, 0x10
    W32(c.esp + 0x1Cu, c.eax);  // 00655339 mov [esp+0x1C], eax
    if (c.eax == c.edi) {  // 0065533F jnz 0x00655349
        W32(c.esp + 0x1Cu, 0x0u);  // 00655341 mov dword ptr [esp+0x1C], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 00655349 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0065534D mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00655356);  // 00655351 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00655356 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.edi);  // 0065535A mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00655363);  // 0065535E call 0x0011D640
    c.edx = R32(0x921F04u);  // 00655363 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00655369 mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x1Cu;  // 0065536F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00655373 push ecx
    Push(c, c.eax);  // 00655374 push eax
    CallAt(c, R32(0x922688u), 0x0065537B);  // 00655375 call [0x00922688]
    c.ecx = R32(0x921F04u);  // 0065537B mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00655381 add esp, 0x08
    c.edi = Pop(c);  // 00655384 pop edi
    c.esi = Pop(c);  // 00655385 pop esi
    W8(c.ecx + 0x260u, uint8_t(0x0u));  // 00655386 mov byte ptr [ecx+0x260], 0x00
    c.ecx = R32(c.esp + 0x4Cu);  // 0065538D mov ecx, [esp+0x4C]
    c.ebp = Pop(c);  // 00655391 pop ebp
    W32(c.fs_base, c.ecx);  // 00655392 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00655399 pop ebx
    c.esp = c.esp + 0x50u;  // 0065539A add esp, 0x50
    return Ret(c);  // 0065539D ret
}

// LevelScript_pianlupo_InternalMain (0065D3E0): calls the script interface's GameApi_SetFloat897954, the script interface's GameApi_SetFloat897958, the script interface's GameApi_SetFloat89795C, the script interface's GameApi_SetGlobal897960, the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's cdOcean_SetBaseHeight, the script interface's cdOcean_SetWaveSetVec04, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's GScr_SetCvar ("r_zfar"), StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, StringMap_Index_PROLOGUE_461120 ("artillery_water"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE ("artillery_dirt"), HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt_mini"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("dust_ceiling_arti_lg"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("dust_ceiling_arti_sm"), HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("piano_lupo_veh_0"), DynArray_ReserveString_PROLOGUE ("piano_lupo_veh_1"), DynArray_ReserveString_PROLOGUE ("piano_lupo_veh_2"), DynArray_ReserveString_PROLOGUE ("piano_lupo_veh_3"), DynArray_ReserveString_PROLOGUE ("piano_lupo_veh_4"), DynArray_ReserveString_PROLOGUE ("piano_lupo_veh_5"), DynArray_ReserveString_PROLOGUE ("piano_lupo_veh_6"), StringMap_Index_PROLOGUE_461120 ("piano_lupo_veh_7", "river_loop"), BroLvl_pianlupo_RegisterAllAnims, Bro__load_gmi__main, BroScr_PlayLevelMusic ("BG_Piano_Intro"), the script interface's GScr_GetCvarInt ("create_spline_files"), Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, Scr_Wait, the script interface's GScr_Unlink, DynArray_ReserveString_PROLOGUE, a tail jump to 0x65F0C1 ("ev2_running_drones2"), DynArray_AssignString_KASSPASS ("piano_lupo"), Array_ReleaseStrings, Scr_Free, a tail jump to 0x65F161, the script interface's ScrIface_Alloc, a tail jump to 0x65F19A, the script interface's Scr_CreateThread, the script interface's GScr_SetCvar ("r_znear"), the script interface's GScr_GetCvarInt ("artist"), the script interface's GScr_GetEntArray ("delaney"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("bloomfield"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("redshirt"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("hawkins"), the script interface's GScr_Delete, BroScr_Nop, a tail jump to 0x65F349, BroLvl_pianlupo_SetupSquad, a tail jump to 0x65F36C, BroLvl_pianlupo_InitDebugCvars, a tail jump to 0x65F38F, the script interface's ScrIface_Alloc, a tail jump to 0x65F3B4, the script interface's Scr_CreateThread, the script interface's GScr_GetCvarInt ("debug_vehicles"), a tail jump to 0x65F3E2, Scr_StartThreadFunctor1, the script interface's GScr_GetCvarInt ("debug_axis"), a tail jump to 0x65F420, Scr_StartThreadFunctor1, a tail jump to 0x65F4A4, ScrCall_GScr_GetCvar ("checkpoint"), BroLvl_pianlupo_StartFromCheckpointCvar, a tail jump to 0x65F4A4, a tail jump to 0x65F491, BroLvl_pianlupo_HandleSkipto, Scr_StartThreadFunctor1, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree; sets to 1 the bytes +0x840, +0x54, +0x10 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn, BroLvl_piano_lupo_StartLocation; in an SEH frame, its script strings released
void LevelScript_pianlupo_InternalMain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0065D3E0 push ebp
    c.ebp = c.esp;  // 0065D3E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0065D3E3 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0065D3E6 push 0xFFFFFFFF
    Push(c, 0x358668u);  // 0065D3E8 push 0x358668
    c.eax = R32(c.fs_base);  // 0065D3ED mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065D3F3 push eax
    W32(c.fs_base, c.esp);  // 0065D3F4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0065D3FB sub esp, 0x34
    Push(c, c.ebx);  // 0065D3FE push ebx
    Push(c, c.ebp);  // 0065D3FF push ebp
    Push(c, c.esi);  // 0065D400 push esi
    Push(c, c.edi);  // 0065D401 push edi
    Push(c, 0x3F800000u);  // 0065D402 push 0x3F800000
    CallAt(c, R32(0x922A14u), 0x0065D40D);  // 0065D407 call [0x00922A14]
    Push(c, 0x3F8CCCCDu);  // 0065D40D push 0x3F8CCCCD
    CallAt(c, R32(0x922A18u), 0x0065D418);  // 0065D412 call [0x00922A18]
    Push(c, 0x3F8A3D71u);  // 0065D418 push 0x3F8A3D71
    CallAt(c, R32(0x922A1Cu), 0x0065D423);  // 0065D41D call [0x00922A1C]
    Push(c, 0x4u);  // 0065D423 push 0x04
    CallAt(c, R32(0x922A20u), 0x0065D42B);  // 0065D425 call [0x00922A20]
    Push(c, 0x45FA0000u);  // 0065D42B push 0x45FA0000
    Push(c, 0x44160000u);  // 0065D430 push 0x44160000
    CallAt(c, R32(0x922A08u), 0x0065D43B);  // 0065D435 call [0x00922A08]
    Push(c, 0x3F178D50u);  // 0065D43B push 0x3F178D50
    Push(c, 0x3F05A1CBu);  // 0065D440 push 0x3F05A1CB
    Push(c, 0x3EEF1AA0u);  // 0065D445 push 0x3EEF1AA0
    CallAt(c, R32(0x922A10u), 0x0065D450);  // 0065D44A call [0x00922A10]
    Push(c, 0xC4280000u);  // 0065D450 push 0xC4280000
    c.ebp = 0u;  // 0065D455 xor ebp, ebp
    Push(c, c.ebp);  // 0065D457 push ebp
    CallAt(c, R32(0x922E30u), 0x0065D45E);  // 0065D458 call [0x00922E30]
    Push(c, 0x3F800000u);  // 0065D45E push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 0065D463 push 0x3DCCCCCD
    Push(c, c.ebp);  // 0065D468 push ebp
    CallAt(c, R32(0x922E34u), 0x0065D46F);  // 0065D469 call [0x00922E34]
    Push(c, 0xBE19999Au);  // 0065D46F push 0xBE19999A
    Push(c, 0x3D3851ECu);  // 0065D474 push 0x3D3851EC
    Push(c, c.ebp);  // 0065D479 push ebp
    Push(c, c.ebp);  // 0065D47A push ebp
    CallAt(c, R32(0x922E3Cu), 0x0065D481);  // 0065D47B call [0x00922E3C]
    c.esp = c.esp + 0x48u;  // 0065D481 add esp, 0x48
    Push(c, 0x43C8196Fu);  // 0065D484 push 0x43C8196F
    Push(c, 0x43C81991u);  // 0065D489 push 0x43C81991
    Push(c, c.ebp);  // 0065D48E push ebp
    Push(c, c.ebp);  // 0065D48F push ebp
    CallAt(c, R32(0x922E38u), 0x0065D496);  // 0065D490 call [0x00922E38]
    Push(c, 0xBE4CCCCDu);  // 0065D496 push 0xBE4CCCCD
    Push(c, 0xBD3851ECu);  // 0065D49B push 0xBD3851EC
    Push(c, 0x1u);  // 0065D4A0 push 0x01
    Push(c, c.ebp);  // 0065D4A2 push ebp
    CallAt(c, R32(0x922E3Cu), 0x0065D4A9);  // 0065D4A3 call [0x00922E3C]
    Push(c, 0x43C80000u);  // 0065D4A9 push 0x43C80000
    Push(c, 0x43C80000u);  // 0065D4AE push 0x43C80000
    Push(c, 0x1u);  // 0065D4B3 push 0x01
    Push(c, c.ebp);  // 0065D4B5 push ebp
    CallAt(c, R32(0x922E38u), 0x0065D4BC);  // 0065D4B6 call [0x00922E38]
    Push(c, 0xBE4CCCCDu);  // 0065D4BC push 0xBE4CCCCD
    Push(c, 0x3CCCCCCDu);  // 0065D4C1 push 0x3CCCCCCD
    Push(c, 0x2u);  // 0065D4C6 push 0x02
    Push(c, c.ebp);  // 0065D4C8 push ebp
    CallAt(c, R32(0x922E3Cu), 0x0065D4CF);  // 0065D4C9 call [0x00922E3C]
    c.esp = c.esp + 0x40u;  // 0065D4CF add esp, 0x40
    Push(c, 0x43C80000u);  // 0065D4D2 push 0x43C80000
    Push(c, 0x43C80000u);  // 0065D4D7 push 0x43C80000
    Push(c, 0x2u);  // 0065D4DC push 0x02
    Push(c, c.ebp);  // 0065D4DE push ebp
    CallAt(c, R32(0x922E38u), 0x0065D4E5);  // 0065D4DF call [0x00922E38]
    Push(c, 0x45D5C000u);  // 0065D4E5 push 0x45D5C000
    Push(c, 0x44E10000u);  // 0065D4EA push 0x44E10000
    Push(c, c.ebp);  // 0065D4EF push ebp
    Push(c, c.ebp);  // 0065D4F0 push ebp
    CallAt(c, R32(0x922E40u), 0x0065D4F7);  // 0065D4F1 call [0x00922E40]
    Push(c, 0x43960015u);  // 0065D4F7 push 0x43960015
    Push(c, c.ebp);  // 0065D4FC push ebp
    Push(c, c.ebp);  // 0065D4FD push ebp
    CallAt(c, R32(0x922E44u), 0x0065D504);  // 0065D4FE call [0x00922E44]
    Push(c, 0x463D6400u);  // 0065D504 push 0x463D6400
    Push(c, c.ebp);  // 0065D509 push ebp
    Push(c, c.ebp);  // 0065D50A push ebp
    CallAt(c, R32(0x922E48u), 0x0065D511);  // 0065D50B call [0x00922E48]
    Push(c, 0x43968000u);  // 0065D511 push 0x43968000
    Push(c, c.ebp);  // 0065D516 push ebp
    Push(c, c.ebp);  // 0065D517 push ebp
    CallAt(c, R32(0x922E4Cu), 0x0065D51E);  // 0065D518 call [0x00922E4C]
    c.esp = c.esp + 0x44u;  // 0065D51E add esp, 0x44
    Push(c, 0x403FFFC1u);  // 0065D521 push 0x403FFFC1
    Push(c, c.ebp);  // 0065D526 push ebp
    Push(c, c.ebp);  // 0065D527 push ebp
    CallAt(c, R32(0x922E50u), 0x0065D52E);  // 0065D528 call [0x00922E50]
    Push(c, c.ebp);  // 0065D52E push ebp
    Push(c, c.ebp);  // 0065D52F push ebp
    Push(c, c.ebp);  // 0065D530 push ebp
    CallAt(c, R32(0x922E54u), 0x0065D537);  // 0065D531 call [0x00922E54]
    Push(c, 0x3E19999Au);  // 0065D537 push 0x3E19999A
    Push(c, c.ebp);  // 0065D53C push ebp
    Push(c, c.ebp);  // 0065D53D push ebp
    CallAt(c, R32(0x922E58u), 0x0065D544);  // 0065D53E call [0x00922E58]
    Push(c, 0x45D48000u);  // 0065D544 push 0x45D48000
    Push(c, 0xC5598000u);  // 0065D549 push 0xC5598000
    Push(c, 0x1u);  // 0065D54E push 0x01
    Push(c, c.ebp);  // 0065D550 push ebp
    CallAt(c, R32(0x922E40u), 0x0065D557);  // 0065D551 call [0x00922E40]
    Push(c, 0x41F00010u);  // 0065D557 push 0x41F00010
    Push(c, 0x1u);  // 0065D55C push 0x01
    Push(c, c.ebp);  // 0065D55E push ebp
    CallAt(c, R32(0x922E44u), 0x0065D565);  // 0065D55F call [0x00922E44]
    c.esp = c.esp + 0x40u;  // 0065D565 add esp, 0x40
    Push(c, 0x46ED8200u);  // 0065D568 push 0x46ED8200
    Push(c, 0x1u);  // 0065D56D push 0x01
    Push(c, c.ebp);  // 0065D56F push ebp
    CallAt(c, R32(0x922E48u), 0x0065D576);  // 0065D570 call [0x00922E48]
    Push(c, 0x43161988u);  // 0065D576 push 0x43161988
    Push(c, 0x1u);  // 0065D57B push 0x01
    Push(c, c.ebp);  // 0065D57D push ebp
    CallAt(c, R32(0x922E4Cu), 0x0065D584);  // 0065D57E call [0x00922E4C]
    Push(c, 0x40BE6654u);  // 0065D584 push 0x40BE6654
    Push(c, 0x1u);  // 0065D589 push 0x01
    Push(c, c.ebp);  // 0065D58B push ebp
    CallAt(c, R32(0x922E50u), 0x0065D592);  // 0065D58C call [0x00922E50]
    Push(c, c.ebp);  // 0065D592 push ebp
    Push(c, 0x1u);  // 0065D593 push 0x01
    Push(c, c.ebp);  // 0065D595 push ebp
    CallAt(c, R32(0x922E54u), 0x0065D59C);  // 0065D596 call [0x00922E54]
    Push(c, 0x3E99999Au);  // 0065D59C push 0x3E99999A
    Push(c, 0x1u);  // 0065D5A1 push 0x01
    Push(c, c.ebp);  // 0065D5A3 push ebp
    CallAt(c, R32(0x922E58u), 0x0065D5AA);  // 0065D5A4 call [0x00922E58]
    Push(c, c.ebp);  // 0065D5AA push ebp
    Push(c, c.ebp);  // 0065D5AB push ebp
    Push(c, 0x2u);  // 0065D5AC push 0x02
    Push(c, c.ebp);  // 0065D5AE push ebp
    CallAt(c, R32(0x922E40u), 0x0065D5B5);  // 0065D5AF call [0x00922E40]
    c.esp = c.esp + 0x4Cu;  // 0065D5B5 add esp, 0x4C
    Push(c, c.ebp);  // 0065D5B8 push ebp
    Push(c, 0x2u);  // 0065D5B9 push 0x02
    Push(c, c.ebp);  // 0065D5BB push ebp
    CallAt(c, R32(0x922E44u), 0x0065D5C2);  // 0065D5BC call [0x00922E44]
    Push(c, 0x3F800000u);  // 0065D5C2 push 0x3F800000
    Push(c, 0x2u);  // 0065D5C7 push 0x02
    Push(c, c.ebp);  // 0065D5C9 push ebp
    CallAt(c, R32(0x922E48u), 0x0065D5D0);  // 0065D5CA call [0x00922E48]
    Push(c, 0x3F800000u);  // 0065D5D0 push 0x3F800000
    Push(c, 0x2u);  // 0065D5D5 push 0x02
    Push(c, c.ebp);  // 0065D5D7 push ebp
    CallAt(c, R32(0x922E4Cu), 0x0065D5DE);  // 0065D5D8 call [0x00922E4C]
    Push(c, c.ebp);  // 0065D5DE push ebp
    Push(c, 0x2u);  // 0065D5DF push 0x02
    Push(c, c.ebp);  // 0065D5E1 push ebp
    CallAt(c, R32(0x922E50u), 0x0065D5E8);  // 0065D5E2 call [0x00922E50]
    Push(c, c.ebp);  // 0065D5E8 push ebp
    Push(c, 0x2u);  // 0065D5E9 push 0x02
    Push(c, c.ebp);  // 0065D5EB push ebp
    CallAt(c, R32(0x922E54u), 0x0065D5F2);  // 0065D5EC call [0x00922E54]
    Push(c, c.ebp);  // 0065D5F2 push ebp
    Push(c, 0x2u);  // 0065D5F3 push 0x02
    Push(c, c.ebp);  // 0065D5F5 push ebp
    CallAt(c, R32(0x922E58u), 0x0065D5FC);  // 0065D5F6 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 0065D5FC add esp, 0x48
    Push(c, c.ebp);  // 0065D5FF push ebp
    Push(c, c.ebp);  // 0065D600 push ebp
    c.ebx = 0x3u;  // 0065D601 mov ebx, 0x03
    Push(c, c.ebx);  // 0065D606 push ebx
    Push(c, c.ebp);  // 0065D607 push ebp
    CallAt(c, R32(0x922E40u), 0x0065D60E);  // 0065D608 call [0x00922E40]
    Push(c, c.ebp);  // 0065D60E push ebp
    Push(c, c.ebx);  // 0065D60F push ebx
    Push(c, c.ebp);  // 0065D610 push ebp
    CallAt(c, R32(0x922E44u), 0x0065D617);  // 0065D611 call [0x00922E44]
    Push(c, 0x3F800000u);  // 0065D617 push 0x3F800000
    Push(c, c.ebx);  // 0065D61C push ebx
    Push(c, c.ebp);  // 0065D61D push ebp
    CallAt(c, R32(0x922E48u), 0x0065D624);  // 0065D61E call [0x00922E48]
    Push(c, 0x3F800000u);  // 0065D624 push 0x3F800000
    Push(c, c.ebx);  // 0065D629 push ebx
    Push(c, c.ebp);  // 0065D62A push ebp
    CallAt(c, R32(0x922E4Cu), 0x0065D631);  // 0065D62B call [0x00922E4C]
    Push(c, c.ebp);  // 0065D631 push ebp
    Push(c, c.ebx);  // 0065D632 push ebx
    Push(c, c.ebp);  // 0065D633 push ebp
    CallAt(c, R32(0x922E50u), 0x0065D63A);  // 0065D634 call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 0065D63A add esp, 0x40
    Push(c, c.ebp);  // 0065D63D push ebp
    Push(c, c.ebx);  // 0065D63E push ebx
    Push(c, c.ebp);  // 0065D63F push ebp
    CallAt(c, R32(0x922E54u), 0x0065D646);  // 0065D640 call [0x00922E54]
    Push(c, c.ebp);  // 0065D646 push ebp
    Push(c, c.ebx);  // 0065D647 push ebx
    Push(c, c.ebp);  // 0065D648 push ebp
    CallAt(c, R32(0x922E58u), 0x0065D64F);  // 0065D649 call [0x00922E58]
    Push(c, 0x8132C4u);  // 0065D64F push 0x8132C4
    Push(c, 0x83C34Cu);  // 0065D654 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x0065D65F);  // 0065D659 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 0065D65F mov eax, [0x00921F04]
    W8(c.eax + 0x8F1u, uint8_t(0x0u));  // 0065D664 mov byte ptr [eax+0x8F1], 0x00
    c.ecx = R32(0x921F04u);  // 0065D66B mov ecx, [0x00921F04]
    W8(c.ecx + 0x8E8u, uint8_t(0x0u));  // 0065D671 mov byte ptr [ecx+0x8E8], 0x00
    c.edx = R32(0x921F04u);  // 0065D678 mov edx, [0x00921F04]
    W8(c.edx + 0x890u, uint8_t(0x0u));  // 0065D67E mov byte ptr [edx+0x890], 0x00
    c.eax = R32(0x921F04u);  // 0065D685 mov eax, [0x00921F04]
    W32(c.eax + 0x844u, c.ebp);  // 0065D68A mov [eax+0x844], ebp
    c.ecx = R32(0x921F04u);  // 0065D690 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 0065D696 add esp, 0x20
    W8(c.ecx + 0x840u, uint8_t(0x1u));  // 0065D699 mov byte ptr [ecx+0x840], 0x01
    c.ecx = R32(0x921F04u);  // 0065D6A0 mov ecx, [0x00921F04]
    Push(c, 0x7F7C7Cu);  // 0065D6A6 push 0x7F7C7C
    c.edx = c.esp + 0x18u;  // 0065D6AB lea edx, [esp+0x18]
    c.edi = 0x6C6A45C5u;  // 0065D6AF mov edi, 0x6C6A45C5
    Push(c, c.edx);  // 0065D6B4 push edx
    c.ecx = c.ecx + 0x488u;  // 0065D6B5 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.edi);  // 0065D6BB mov [esp+0x1C], edi
    CallAt(c, 0x00461120, 0x0065D6C4);  // 0065D6BF call 0x00461120
    c.ecx = c.eax;  // 0065D6C4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065D6CB);  // 0065D6C6 call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065D6CB mov esi, [0x00921F04]
    c.eax = c.esp + 0x14u;  // 0065D6D1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0065D6D5 push eax
    c.ecx = c.esp + 0x20u;  // 0065D6D6 lea ecx, [esp+0x20]
    c.esi = c.esi + 0x65Cu;  // 0065D6DA add esi, 0x65C
    Push(c, c.ecx);  // 0065D6E0 push ecx
    c.ecx = c.esi;  // 0065D6E1 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 0065D6E3 mov [esp+0x1C], edi
    CallAt(c, 0x004B19E0, 0x0065D6EC);  // 0065D6E7 call 0x004B19E0
    c.eax = R32(c.esi + 0x8u);  // 0065D6EC mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065D6EF mov ecx, [esp+0x1C]
    if (c.ecx == c.eax) {  // 0065D6F5 jnz 0x0065D724
        LoadSS(c, 0, R32(0x922EACu));  // 0065D6F7 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065D6FF lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065D703 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065D704 lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065D708 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065D70E mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065D712 push ecx
        c.ecx = c.esi;  // 0065D713 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0065D715 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.edx);  // 0065D719 mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065D722);  // 0065D71D call 0x004B2620
        c.ecx = R32(c.eax);  // 0065D722 mov ecx, [eax]
    }
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0065D724 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 0065D72C movss [ecx+0x0C], xmm0
    c.esi = R32(0x921F04u);  // 0065D731 mov esi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065D737 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065D73B push edx
    c.eax = c.esp + 0x18u;  // 0065D73C lea eax, [esp+0x18]
    c.esi = c.esi + 0x690u;  // 0065D740 add esi, 0x690
    Push(c, c.eax);  // 0065D746 push eax
    c.ecx = c.esi;  // 0065D747 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 0065D749 mov [esp+0x24], edi
    CallAt(c, 0x004B19E0, 0x0065D752);  // 0065D74D call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 0065D752 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065D755 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065D75B jnz 0x0065D78A
        LoadSS(c, 0, R32(0x922EACu));  // 0065D75D movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065D765 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065D76B mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065D76F lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065D773 push edx
        c.eax = c.esp + 0x2Cu;  // 0065D774 lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065D778 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065D77C push eax
        c.ecx = c.esi;  // 0065D77D mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0065D77F mov [esp+0x1C], edi
        CallAt(c, 0x004B2620, 0x0065D788);  // 0065D783 call 0x004B2620
        c.eax = R32(c.eax);  // 0065D788 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83F194u));  // 0065D78A movss xmm0, dword ptr [0x0083F194]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065D792 movss [eax+0x0C], xmm0
    c.esi = R32(0x921F04u);  // 0065D797 mov esi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065D79D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065D7A1 push ecx
    c.edx = c.esp + 0x18u;  // 0065D7A2 lea edx, [esp+0x18]
    c.esi = c.esi + 0x7A0u;  // 0065D7A6 add esi, 0x7A0
    Push(c, c.edx);  // 0065D7AC push edx
    c.ecx = c.esi;  // 0065D7AD mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 0065D7AF mov [esp+0x24], edi
    CallAt(c, 0x004B19E0, 0x0065D7B8);  // 0065D7B3 call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 0065D7B8 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065D7BB mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065D7C1 jnz 0x0065D7F0
        LoadSS(c, 0, R32(0x922EACu));  // 0065D7C3 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065D7CB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065D7CF push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065D7D0 movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065D7D6 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065D7DA lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065D7DE push edx
        c.ecx = c.esi;  // 0065D7DF mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0065D7E1 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.eax);  // 0065D7E5 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065D7EE);  // 0065D7E9 call 0x004B2620
        c.eax = R32(c.eax);  // 0065D7EE mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83EBECu));  // 0065D7F0 movss xmm0, dword ptr [0x0083EBEC]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065D7F8 movss [eax+0x0C], xmm0
    c.esi = R32(0x921F04u);  // 0065D7FD mov esi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065D803 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065D807 push eax
    c.ecx = c.esp + 0x18u;  // 0065D808 lea ecx, [esp+0x18]
    c.esi = c.esi + 0x51Cu;  // 0065D80C add esi, 0x51C
    Push(c, c.ecx);  // 0065D812 push ecx
    c.ecx = c.esi;  // 0065D813 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 0065D815 mov [esp+0x24], edi
    CallAt(c, 0x004B19E0, 0x0065D81E);  // 0065D819 call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 0065D81E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065D821 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065D827 jnz 0x0065D856
        LoadSS(c, 0, R32(0x922EACu));  // 0065D829 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065D831 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065D835 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065D836 lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065D83A movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065D840 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065D844 push ecx
        c.ecx = c.esi;  // 0065D845 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0065D847 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.edx);  // 0065D84B mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065D854);  // 0065D84F call 0x004B2620
        c.eax = R32(c.eax);  // 0065D854 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x80E5ECu));  // 0065D856 movss xmm0, dword ptr [0x0080E5EC]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065D85E movss [eax+0x0C], xmm0
    c.ecx = R32(0x921F04u);  // 0065D863 mov ecx, [0x00921F04]
    Push(c, 0x7F7ABCu);  // 0065D869 push 0x7F7ABC
    c.edx = c.esp + 0x20u;  // 0065D86E lea edx, [esp+0x20]
    c.edi = 0x8C7CA2FFu;  // 0065D872 mov edi, 0x8C7CA2FF
    Push(c, c.edx);  // 0065D877 push edx
    c.ecx = c.ecx + 0x488u;  // 0065D878 add ecx, 0x488
    W32(c.esp + 0x24u, c.edi);  // 0065D87E mov [esp+0x24], edi
    CallAt(c, 0x00461120, 0x0065D887);  // 0065D882 call 0x00461120
    c.ecx = c.eax;  // 0065D887 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065D88E);  // 0065D889 call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065D88E mov esi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065D894 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065D898 push eax
    c.ecx = c.esp + 0x18u;  // 0065D899 lea ecx, [esp+0x18]
    c.esi = c.esi + 0x690u;  // 0065D89D add esi, 0x690
    Push(c, c.ecx);  // 0065D8A3 push ecx
    c.ecx = c.esi;  // 0065D8A4 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 0065D8A6 mov [esp+0x24], edi
    CallAt(c, 0x004B19E0, 0x0065D8AF);  // 0065D8AA call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 0065D8AF mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065D8B2 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065D8B8 jnz 0x0065D8E7
        LoadSS(c, 0, R32(0x922EACu));  // 0065D8BA movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065D8C2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065D8C6 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065D8C7 lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065D8CB movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065D8D1 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065D8D5 push ecx
        c.ecx = c.esi;  // 0065D8D6 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0065D8D8 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.edx);  // 0065D8DC mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065D8E5);  // 0065D8E0 call 0x004B2620
        c.eax = R32(c.eax);  // 0065D8E5 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83F194u));  // 0065D8E7 movss xmm0, dword ptr [0x0083F194]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065D8EF movss [eax+0x0C], xmm0
    c.esi = R32(0x921F04u);  // 0065D8F4 mov esi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065D8FA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065D8FE push edx
    c.eax = c.esp + 0x18u;  // 0065D8FF lea eax, [esp+0x18]
    c.esi = c.esi + 0x7A0u;  // 0065D903 add esi, 0x7A0
    Push(c, c.eax);  // 0065D909 push eax
    c.ecx = c.esi;  // 0065D90A mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 0065D90C mov [esp+0x24], edi
    CallAt(c, 0x004B19E0, 0x0065D915);  // 0065D910 call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 0065D915 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065D918 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065D91E jnz 0x0065D94D
        LoadSS(c, 0, R32(0x922EACu));  // 0065D920 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065D928 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065D92E mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065D932 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065D936 push edx
        c.eax = c.esp + 0x2Cu;  // 0065D937 lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065D93B mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065D93F push eax
        c.ecx = c.esi;  // 0065D940 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0065D942 mov [esp+0x1C], edi
        CallAt(c, 0x004B2620, 0x0065D94B);  // 0065D946 call 0x004B2620
        c.eax = R32(c.eax);  // 0065D94B mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83EBECu));  // 0065D94D movss xmm0, dword ptr [0x0083EBEC]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065D955 movss [eax+0x0C], xmm0
    c.esi = R32(0x921F04u);  // 0065D95A mov esi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065D960 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065D964 push ecx
    c.edx = c.esp + 0x18u;  // 0065D965 lea edx, [esp+0x18]
    c.esi = c.esi + 0x65Cu;  // 0065D969 add esi, 0x65C
    Push(c, c.edx);  // 0065D96F push edx
    c.ecx = c.esi;  // 0065D970 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 0065D972 mov [esp+0x24], edi
    CallAt(c, 0x004B19E0, 0x0065D97B);  // 0065D976 call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 0065D97B mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065D97E mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065D984 jnz 0x0065D9B3
        LoadSS(c, 0, R32(0x922EACu));  // 0065D986 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065D98E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065D992 push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065D993 movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065D999 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065D99D lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065D9A1 push edx
        c.ecx = c.esi;  // 0065D9A2 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0065D9A4 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.eax);  // 0065D9A8 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065D9B1);  // 0065D9AC call 0x004B2620
        c.eax = R32(c.eax);  // 0065D9B1 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0065D9B3 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065D9BB movss [eax+0x0C], xmm0
    c.ecx = R32(0x921F04u);  // 0065D9C0 mov ecx, [0x00921F04]
    Push(c, 0x7F7C7Cu);  // 0065D9C6 push 0x7F7C7C
    c.ecx = c.ecx + 0x264u;  // 0065D9CB add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x0065D9D6);  // 0065D9D1 call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065D9D6 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065D9DC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065D9E0 push eax
    c.ecx = c.esp + 0x18u;  // 0065D9E1 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x2E8u;  // 0065D9E5 add edi, 0x2E8
    Push(c, c.ecx);  // 0065D9EB push ecx
    c.esi = 0xD5FD3C13u;  // 0065D9EC mov esi, 0xD5FD3C13
    c.ecx = c.edi;  // 0065D9F1 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065D9F3 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065D9FC);  // 0065D9F7 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065D9FC mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065D9FF mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DA05 jnz 0x0065DA28
        c.edx = R32(0x922EC0u);  // 0065DA07 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065DA0D lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065DA11 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065DA12 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065DA16 push ecx
        c.ecx = c.edi;  // 0065DA17 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065DA19 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065DA1D mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065DA26);  // 0065DA21 call 0x004608A0
        c.eax = R32(c.eax);  // 0065DA26 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 0065DA28 mov [eax+0x0C], ebp
    c.edi = R32(0x921F04u);  // 0065DA2B mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065DA31 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065DA35 push edx
    c.eax = c.esp + 0x18u;  // 0065DA36 lea eax, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 0065DA3A add edi, 0x208
    Push(c, c.eax);  // 0065DA40 push eax
    c.ecx = c.edi;  // 0065DA41 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DA43 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065DA4C);  // 0065DA47 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065DA4C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DA4F mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DA55 jnz 0x0065DA78
        c.ecx = R32(0x922EC0u);  // 0065DA57 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 0065DA5D lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0065DA61 push edx
        c.eax = c.esp + 0x2Cu;  // 0065DA62 lea eax, [esp+0x2C]
        W32(c.esp + 0x24u, c.ecx);  // 0065DA66 mov [esp+0x24], ecx
        Push(c, c.eax);  // 0065DA6A push eax
        c.ecx = c.edi;  // 0065DA6B mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065DA6D mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x0065DA76);  // 0065DA71 call 0x004608A0
        c.eax = R32(c.eax);  // 0065DA76 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 0065DA78 mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921F04u);  // 0065DA7F mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065DA85 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065DA89 push ecx
    c.edx = c.esp + 0x18u;  // 0065DA8A lea edx, [esp+0x18]
    c.edi = c.edi + 0x71Cu;  // 0065DA8E add edi, 0x71C
    Push(c, c.edx);  // 0065DA94 push edx
    c.ecx = c.edi;  // 0065DA95 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DA97 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065DAA0);  // 0065DA9B call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065DAA0 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DAA3 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DAA9 jnz 0x0065DACB
        c.eax = R32(0x922EC0u);  // 0065DAAB mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 0065DAB0 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0065DAB4 push ecx
        c.edx = c.esp + 0x2Cu;  // 0065DAB5 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065DAB9 push edx
        c.ecx = c.edi;  // 0065DABA mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065DABC mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.eax);  // 0065DAC0 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0065DAC9);  // 0065DAC4 call 0x004608A0
        c.eax = R32(c.eax);  // 0065DAC9 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 0065DACB mov [eax+0x0C], ebp
    c.ecx = R32(0x921F04u);  // 0065DACE mov ecx, [0x00921F04]
    Push(c, 0x7F7C7Cu);  // 0065DAD4 push 0x7F7C7C
    c.eax = c.esp + 0x20u;  // 0065DAD9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0065DADD push eax
    c.ecx = c.ecx + 0x488u;  // 0065DADE add ecx, 0x488
    W32(c.esp + 0x24u, c.esi);  // 0065DAE4 mov [esp+0x24], esi
    CallAt(c, 0x00461120, 0x0065DAED);  // 0065DAE8 call 0x00461120
    c.ecx = c.eax;  // 0065DAED mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065DAF4);  // 0065DAEF call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065DAF4 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065DAFA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065DAFE push ecx
    c.edx = c.esp + 0x18u;  // 0065DAFF lea edx, [esp+0x18]
    c.edi = c.edi + 0x65Cu;  // 0065DB03 add edi, 0x65C
    Push(c, c.edx);  // 0065DB09 push edx
    c.ecx = c.edi;  // 0065DB0A mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DB0C mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065DB15);  // 0065DB10 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065DB15 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DB18 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DB1E jnz 0x0065DB4D
        LoadSS(c, 0, R32(0x922EACu));  // 0065DB20 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065DB28 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065DB2C push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065DB2D movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065DB33 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065DB37 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065DB3B push edx
        c.ecx = c.edi;  // 0065DB3C mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065DB3E mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065DB42 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065DB4B);  // 0065DB46 call 0x004B2620
        c.eax = R32(c.eax);  // 0065DB4B mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83ED04u));  // 0065DB4D movss xmm0, dword ptr [0x0083ED04]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065DB55 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065DB5A mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065DB60 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065DB64 push eax
    c.ecx = c.esp + 0x18u;  // 0065DB65 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x690u;  // 0065DB69 add edi, 0x690
    Push(c, c.ecx);  // 0065DB6F push ecx
    c.ecx = c.edi;  // 0065DB70 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DB72 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065DB7B);  // 0065DB76 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065DB7B mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DB7E mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DB84 jnz 0x0065DBB3
        LoadSS(c, 0, R32(0x922EACu));  // 0065DB86 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065DB8E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065DB92 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065DB93 lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065DB97 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065DB9D mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065DBA1 push ecx
        c.ecx = c.edi;  // 0065DBA2 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065DBA4 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065DBA8 mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065DBB1);  // 0065DBAC call 0x004B2620
        c.eax = R32(c.eax);  // 0065DBB1 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83EB5Cu));  // 0065DBB3 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065DBBB movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065DBC0 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065DBC6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065DBCA push edx
    c.eax = c.esp + 0x18u;  // 0065DBCB lea eax, [esp+0x18]
    c.edi = c.edi + 0x7A0u;  // 0065DBCF add edi, 0x7A0
    Push(c, c.eax);  // 0065DBD5 push eax
    c.ecx = c.edi;  // 0065DBD6 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DBD8 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065DBE1);  // 0065DBDC call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065DBE1 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DBE4 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DBEA jnz 0x0065DC19
        LoadSS(c, 0, R32(0x922EACu));  // 0065DBEC movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065DBF4 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065DBFA mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065DBFE lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065DC02 push edx
        c.eax = c.esp + 0x2Cu;  // 0065DC03 lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065DC07 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065DC0B push eax
        c.ecx = c.edi;  // 0065DC0C mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065DC0E mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065DC17);  // 0065DC12 call 0x004B2620
        c.eax = R32(c.eax);  // 0065DC17 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0065DC19 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065DC21 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065DC26 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065DC2C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065DC30 push ecx
    c.edx = c.esp + 0x18u;  // 0065DC31 lea edx, [esp+0x18]
    c.edi = c.edi + 0x2E8u;  // 0065DC35 add edi, 0x2E8
    c.esi = 0x5ADF6764u;  // 0065DC3B mov esi, 0x5ADF6764
    Push(c, c.edx);  // 0065DC40 push edx
    c.ecx = c.edi;  // 0065DC41 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DC43 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065DC4C);  // 0065DC47 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065DC4C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DC4F mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DC55 jnz 0x0065DC77
        c.eax = R32(0x922EC0u);  // 0065DC57 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 0065DC5C lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0065DC60 push ecx
        c.edx = c.esp + 0x2Cu;  // 0065DC61 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065DC65 push edx
        c.ecx = c.edi;  // 0065DC66 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065DC68 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.eax);  // 0065DC6C mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0065DC75);  // 0065DC70 call 0x004608A0
        c.eax = R32(c.eax);  // 0065DC75 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 0065DC77 mov dword ptr [eax+0x0C], 0x02
    c.edi = R32(0x921F04u);  // 0065DC7E mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065DC84 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065DC88 push eax
    c.ecx = c.esp + 0x18u;  // 0065DC89 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 0065DC8D add edi, 0x208
    Push(c, c.ecx);  // 0065DC93 push ecx
    c.ecx = c.edi;  // 0065DC94 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DC96 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065DC9F);  // 0065DC9A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065DC9F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DCA2 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DCA8 jnz 0x0065DCCB
        c.edx = R32(0x922EC0u);  // 0065DCAA mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065DCB0 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065DCB4 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065DCB5 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065DCB9 push ecx
        c.ecx = c.edi;  // 0065DCBA mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065DCBC mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065DCC0 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065DCC9);  // 0065DCC4 call 0x004608A0
        c.eax = R32(c.eax);  // 0065DCC9 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x4u);  // 0065DCCB mov dword ptr [eax+0x0C], 0x04
    c.edi = R32(0x921F04u);  // 0065DCD2 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065DCD8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065DCDC push edx
    c.eax = c.esp + 0x18u;  // 0065DCDD lea eax, [esp+0x18]
    c.edi = c.edi + 0x71Cu;  // 0065DCE1 add edi, 0x71C
    Push(c, c.eax);  // 0065DCE7 push eax
    c.ecx = c.edi;  // 0065DCE8 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DCEA mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065DCF3);  // 0065DCEE call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065DCF3 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DCF6 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DCFC jnz 0x0065DD1F
        c.ecx = R32(0x922EC0u);  // 0065DCFE mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 0065DD04 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0065DD08 push edx
        c.eax = c.esp + 0x2Cu;  // 0065DD09 lea eax, [esp+0x2C]
        W32(c.esp + 0x24u, c.ecx);  // 0065DD0D mov [esp+0x24], ecx
        Push(c, c.eax);  // 0065DD11 push eax
        c.ecx = c.edi;  // 0065DD12 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065DD14 mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x0065DD1D);  // 0065DD18 call 0x004608A0
        c.eax = R32(c.eax);  // 0065DD1D mov eax, [eax]
    }
    Push(c, 0x7F7C7Cu);  // 0065DD1F push 0x7F7C7C
    c.ecx = c.esp + 0x20u;  // 0065DD24 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0065DD28 push ecx
    W32(c.eax + 0xCu, c.ebp);  // 0065DD29 mov [eax+0x0C], ebp
    c.ecx = R32(0x921F04u);  // 0065DD2C mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x488u;  // 0065DD32 add ecx, 0x488
    W32(c.esp + 0x24u, c.esi);  // 0065DD38 mov [esp+0x24], esi
    CallAt(c, 0x00461120, 0x0065DD41);  // 0065DD3C call 0x00461120
    c.ecx = c.eax;  // 0065DD41 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065DD48);  // 0065DD43 call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065DD48 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065DD4E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065DD52 push edx
    c.eax = c.esp + 0x18u;  // 0065DD53 lea eax, [esp+0x18]
    c.edi = c.edi + 0x65Cu;  // 0065DD57 add edi, 0x65C
    Push(c, c.eax);  // 0065DD5D push eax
    c.ecx = c.edi;  // 0065DD5E mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DD60 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065DD69);  // 0065DD64 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065DD69 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DD6C mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DD72 jnz 0x0065DDA1
        LoadSS(c, 0, R32(0x922EACu));  // 0065DD74 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065DD7C movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065DD82 mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065DD86 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065DD8A push edx
        c.eax = c.esp + 0x2Cu;  // 0065DD8B lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065DD8F mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065DD93 push eax
        c.ecx = c.edi;  // 0065DD94 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065DD96 mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065DD9F);  // 0065DD9A call 0x004B2620
        c.eax = R32(c.eax);  // 0065DD9F mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065DDA1 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065DDA4 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065DDA9 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065DDAF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065DDB3 push ecx
    c.edx = c.esp + 0x18u;  // 0065DDB4 lea edx, [esp+0x18]
    c.edi = c.edi + 0x690u;  // 0065DDB8 add edi, 0x690
    Push(c, c.edx);  // 0065DDBE push edx
    c.ecx = c.edi;  // 0065DDBF mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DDC1 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065DDCA);  // 0065DDC5 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065DDCA mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DDCD mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DDD3 jnz 0x0065DE02
        LoadSS(c, 0, R32(0x922EACu));  // 0065DDD5 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065DDDD lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065DDE1 push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065DDE2 movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065DDE8 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065DDEC lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065DDF0 push edx
        c.ecx = c.edi;  // 0065DDF1 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065DDF3 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065DDF7 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065DE00);  // 0065DDFB call 0x004B2620
        c.eax = R32(c.eax);  // 0065DE00 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065DE02 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065DE05 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065DE0A mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065DE10 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065DE14 push eax
    c.ecx = c.esp + 0x18u;  // 0065DE15 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x7A0u;  // 0065DE19 add edi, 0x7A0
    Push(c, c.ecx);  // 0065DE1F push ecx
    c.ecx = c.edi;  // 0065DE20 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DE22 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065DE2B);  // 0065DE26 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065DE2B mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DE2E mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DE34 jnz 0x0065DE63
        LoadSS(c, 0, R32(0x922EACu));  // 0065DE36 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065DE3E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065DE42 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065DE43 lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065DE47 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065DE4D mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065DE51 push ecx
        c.ecx = c.edi;  // 0065DE52 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065DE54 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065DE58 mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065DE61);  // 0065DE5C call 0x004B2620
        c.eax = R32(c.eax);  // 0065DE61 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065DE63 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065DE66 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065DE6B mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065DE71 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065DE75 push edx
    c.eax = c.esp + 0x18u;  // 0065DE76 lea eax, [esp+0x18]
    c.edi = c.edi + 0x51Cu;  // 0065DE7A add edi, 0x51C
    Push(c, c.eax);  // 0065DE80 push eax
    c.ecx = c.edi;  // 0065DE81 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DE83 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065DE8C);  // 0065DE87 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065DE8C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DE8F mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DE95 jnz 0x0065DEC4
        LoadSS(c, 0, R32(0x922EACu));  // 0065DE97 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065DE9F movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065DEA5 mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065DEA9 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065DEAD push edx
        c.eax = c.esp + 0x2Cu;  // 0065DEAE lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065DEB2 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065DEB6 push eax
        c.ecx = c.edi;  // 0065DEB7 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065DEB9 mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065DEC2);  // 0065DEBD call 0x004B2620
        c.eax = R32(c.eax);  // 0065DEC2 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x80E5ECu));  // 0065DEC4 movss xmm0, dword ptr [0x0080E5EC]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065DECC movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065DED1 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065DED7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065DEDB push ecx
    c.edx = c.esp + 0x18u;  // 0065DEDC lea edx, [esp+0x18]
    c.edi = c.edi + 0x3E0u;  // 0065DEE0 add edi, 0x3E0
    Push(c, c.edx);  // 0065DEE6 push edx
    c.ecx = c.edi;  // 0065DEE7 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DEE9 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065DEF2);  // 0065DEED call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065DEF2 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DEF5 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DEFB jnz 0x0065DF2A
        LoadSS(c, 0, R32(0x922EACu));  // 0065DEFD movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065DF05 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065DF09 push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065DF0A movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065DF10 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065DF14 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065DF18 push edx
        c.ecx = c.edi;  // 0065DF19 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065DF1B mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065DF1F mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065DF28);  // 0065DF23 call 0x004B2620
        c.eax = R32(c.eax);  // 0065DF28 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83EC44u));  // 0065DF2A movss xmm0, dword ptr [0x0083EC44]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065DF32 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065DF37 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065DF3D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065DF41 push eax
    c.ecx = c.esp + 0x18u;  // 0065DF42 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x2E8u;  // 0065DF46 add edi, 0x2E8
    Push(c, c.ecx);  // 0065DF4C push ecx
    c.esi = 0x5856A267u;  // 0065DF4D mov esi, 0x5856A267
    c.ecx = c.edi;  // 0065DF52 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DF54 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065DF5D);  // 0065DF58 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065DF5D mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DF60 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DF66 jnz 0x0065DF89
        c.edx = R32(0x922EC0u);  // 0065DF68 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065DF6E lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065DF72 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065DF73 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065DF77 push ecx
        c.ecx = c.edi;  // 0065DF78 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065DF7A mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065DF7E mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065DF87);  // 0065DF82 call 0x004608A0
        c.eax = R32(c.eax);  // 0065DF87 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 0065DF89 mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921F04u);  // 0065DF90 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065DF96 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065DF9A push edx
    c.eax = c.esp + 0x18u;  // 0065DF9B lea eax, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 0065DF9F add edi, 0x208
    Push(c, c.eax);  // 0065DFA5 push eax
    c.ecx = c.edi;  // 0065DFA6 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DFA8 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065DFB1);  // 0065DFAC call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065DFB1 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065DFB4 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065DFBA jnz 0x0065DFDD
        c.ecx = R32(0x922EC0u);  // 0065DFBC mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 0065DFC2 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0065DFC6 push edx
        c.eax = c.esp + 0x2Cu;  // 0065DFC7 lea eax, [esp+0x2C]
        W32(c.esp + 0x24u, c.ecx);  // 0065DFCB mov [esp+0x24], ecx
        Push(c, c.eax);  // 0065DFCF push eax
        c.ecx = c.edi;  // 0065DFD0 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065DFD2 mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x0065DFDB);  // 0065DFD6 call 0x004608A0
        c.eax = R32(c.eax);  // 0065DFDB mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0065DFDD mov [eax+0x0C], ebx
    c.edi = R32(0x921F04u);  // 0065DFE0 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065DFE6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065DFEA push ecx
    c.edx = c.esp + 0x18u;  // 0065DFEB lea edx, [esp+0x18]
    c.edi = c.edi + 0x71Cu;  // 0065DFEF add edi, 0x71C
    Push(c, c.edx);  // 0065DFF5 push edx
    c.ecx = c.edi;  // 0065DFF6 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065DFF8 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E001);  // 0065DFFC call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E001 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E004 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E00A jnz 0x0065E02C
        c.eax = R32(0x922EC0u);  // 0065E00C mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 0065E011 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0065E015 push ecx
        c.edx = c.esp + 0x2Cu;  // 0065E016 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065E01A push edx
        c.ecx = c.edi;  // 0065E01B mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E01D mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.eax);  // 0065E021 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0065E02A);  // 0065E025 call 0x004608A0
        c.eax = R32(c.eax);  // 0065E02A mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 0065E02C mov [eax+0x0C], ebp
    c.ecx = R32(0x921F04u);  // 0065E02F mov ecx, [0x00921F04]
    Push(c, 0x7F7C7Cu);  // 0065E035 push 0x7F7C7C
    c.eax = c.esp + 0x20u;  // 0065E03A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0065E03E push eax
    c.ecx = c.ecx + 0x488u;  // 0065E03F add ecx, 0x488
    W32(c.esp + 0x24u, c.esi);  // 0065E045 mov [esp+0x24], esi
    CallAt(c, 0x00461120, 0x0065E04E);  // 0065E049 call 0x00461120
    c.ecx = c.eax;  // 0065E04E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065E055);  // 0065E050 call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065E055 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065E05B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065E05F push ecx
    c.edx = c.esp + 0x18u;  // 0065E060 lea edx, [esp+0x18]
    c.edi = c.edi + 0x65Cu;  // 0065E064 add edi, 0x65C
    Push(c, c.edx);  // 0065E06A push edx
    c.ecx = c.edi;  // 0065E06B mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E06D mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E076);  // 0065E071 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E076 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E079 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E07F jnz 0x0065E0AE
        LoadSS(c, 0, R32(0x922EACu));  // 0065E081 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065E089 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065E08D push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E08E movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065E094 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065E098 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065E09C push edx
        c.ecx = c.edi;  // 0065E09D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E09F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065E0A3 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065E0AC);  // 0065E0A7 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E0AC mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E0AE xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E0B1 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E0B6 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E0BC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E0C0 push eax
    c.ecx = c.esp + 0x18u;  // 0065E0C1 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x690u;  // 0065E0C5 add edi, 0x690
    Push(c, c.ecx);  // 0065E0CB push ecx
    c.ecx = c.edi;  // 0065E0CC mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E0CE mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E0D7);  // 0065E0D2 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E0D7 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E0DA mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E0E0 jnz 0x0065E10F
        LoadSS(c, 0, R32(0x922EACu));  // 0065E0E2 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065E0EA lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065E0EE push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E0EF lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E0F3 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065E0F9 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065E0FD push ecx
        c.ecx = c.edi;  // 0065E0FE mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E100 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065E104 mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065E10D);  // 0065E108 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E10D mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E10F xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E112 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E117 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E11D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E121 push edx
    c.eax = c.esp + 0x18u;  // 0065E122 lea eax, [esp+0x18]
    c.edi = c.edi + 0x7A0u;  // 0065E126 add edi, 0x7A0
    Push(c, c.eax);  // 0065E12C push eax
    c.ecx = c.edi;  // 0065E12D mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E12F mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E138);  // 0065E133 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E138 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E13B mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E141 jnz 0x0065E170
        LoadSS(c, 0, R32(0x922EACu));  // 0065E143 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065E14B movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065E151 mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065E155 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065E159 push edx
        c.eax = c.esp + 0x2Cu;  // 0065E15A lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065E15E mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065E162 push eax
        c.ecx = c.edi;  // 0065E163 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E165 mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065E16E);  // 0065E169 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E16E mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E170 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E173 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E178 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065E17E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065E182 push ecx
    c.edx = c.esp + 0x18u;  // 0065E183 lea edx, [esp+0x18]
    c.edi = c.edi + 0x51Cu;  // 0065E187 add edi, 0x51C
    Push(c, c.edx);  // 0065E18D push edx
    c.ecx = c.edi;  // 0065E18E mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E190 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E199);  // 0065E194 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E199 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E19C mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E1A2 jnz 0x0065E1D1
        LoadSS(c, 0, R32(0x922EACu));  // 0065E1A4 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065E1AC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065E1B0 push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E1B1 movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065E1B7 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065E1BB lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065E1BF push edx
        c.ecx = c.edi;  // 0065E1C0 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E1C2 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065E1C6 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065E1CF);  // 0065E1CA call 0x004B2620
        c.eax = R32(c.eax);  // 0065E1CF mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x7C4DA0u));  // 0065E1D1 movss xmm0, dword ptr [0x007C4DA0]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E1D9 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E1DE mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E1E4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E1E8 push eax
    c.ecx = c.esp + 0x18u;  // 0065E1E9 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x3E0u;  // 0065E1ED add edi, 0x3E0
    Push(c, c.ecx);  // 0065E1F3 push ecx
    c.ecx = c.edi;  // 0065E1F4 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E1F6 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E1FF);  // 0065E1FA call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E1FF mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E202 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E208 jnz 0x0065E237
        LoadSS(c, 0, R32(0x922EACu));  // 0065E20A movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065E212 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065E216 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E217 lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E21B movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065E221 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065E225 push ecx
        c.ecx = c.edi;  // 0065E226 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E228 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065E22C mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065E235);  // 0065E230 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E235 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83EBA4u));  // 0065E237 movss xmm0, dword ptr [0x0083EBA4]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E23F movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E244 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E24A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E24E push edx
    c.eax = c.esp + 0x18u;  // 0065E24F lea eax, [esp+0x18]
    c.edi = c.edi + 0x2E8u;  // 0065E253 add edi, 0x2E8
    c.esi = 0xC90EB997u;  // 0065E259 mov esi, 0xC90EB997
    Push(c, c.eax);  // 0065E25E push eax
    c.ecx = c.edi;  // 0065E25F mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E261 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E26A);  // 0065E265 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E26A mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E26D mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E273 jnz 0x0065E296
        c.ecx = R32(0x922EC0u);  // 0065E275 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 0065E27B lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0065E27F push edx
        c.eax = c.esp + 0x2Cu;  // 0065E280 lea eax, [esp+0x2C]
        W32(c.esp + 0x24u, c.ecx);  // 0065E284 mov [esp+0x24], ecx
        Push(c, c.eax);  // 0065E288 push eax
        c.ecx = c.edi;  // 0065E289 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E28B mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x0065E294);  // 0065E28F call 0x004608A0
        c.eax = R32(c.eax);  // 0065E294 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 0065E296 mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921F04u);  // 0065E29D mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065E2A3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065E2A7 push ecx
    c.edx = c.esp + 0x18u;  // 0065E2A8 lea edx, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 0065E2AC add edi, 0x208
    Push(c, c.edx);  // 0065E2B2 push edx
    c.ecx = c.edi;  // 0065E2B3 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E2B5 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E2BE);  // 0065E2B9 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E2BE mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E2C1 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E2C7 jnz 0x0065E2E9
        c.eax = R32(0x922EC0u);  // 0065E2C9 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 0065E2CE lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0065E2D2 push ecx
        c.edx = c.esp + 0x2Cu;  // 0065E2D3 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065E2D7 push edx
        c.ecx = c.edi;  // 0065E2D8 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E2DA mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.eax);  // 0065E2DE mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0065E2E7);  // 0065E2E2 call 0x004608A0
        c.eax = R32(c.eax);  // 0065E2E7 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0065E2E9 mov [eax+0x0C], ebx
    c.edi = R32(0x921F04u);  // 0065E2EC mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E2F2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E2F6 push eax
    c.ecx = c.esp + 0x18u;  // 0065E2F7 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x71Cu;  // 0065E2FB add edi, 0x71C
    Push(c, c.ecx);  // 0065E301 push ecx
    c.ecx = c.edi;  // 0065E302 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E304 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E30D);  // 0065E308 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E30D mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E310 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E316 jnz 0x0065E339
        c.edx = R32(0x922EC0u);  // 0065E318 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065E31E lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065E322 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E323 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065E327 push ecx
        c.ecx = c.edi;  // 0065E328 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E32A mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065E32E mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065E337);  // 0065E332 call 0x004608A0
        c.eax = R32(c.eax);  // 0065E337 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 0065E339 mov [eax+0x0C], ebp
    c.ecx = R32(0x921F04u);  // 0065E33C mov ecx, [0x00921F04]
    Push(c, 0x7F7C7Cu);  // 0065E342 push 0x7F7C7C
    c.edx = c.esp + 0x20u;  // 0065E347 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0065E34B push edx
    c.ecx = c.ecx + 0x488u;  // 0065E34C add ecx, 0x488
    W32(c.esp + 0x24u, c.esi);  // 0065E352 mov [esp+0x24], esi
    CallAt(c, 0x00461120, 0x0065E35B);  // 0065E356 call 0x00461120
    c.ecx = c.eax;  // 0065E35B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065E362);  // 0065E35D call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065E362 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E368 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E36C push eax
    c.ecx = c.esp + 0x18u;  // 0065E36D lea ecx, [esp+0x18]
    c.edi = c.edi + 0x65Cu;  // 0065E371 add edi, 0x65C
    Push(c, c.ecx);  // 0065E377 push ecx
    c.ecx = c.edi;  // 0065E378 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E37A mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E383);  // 0065E37E call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E383 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E386 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E38C jnz 0x0065E3BB
        LoadSS(c, 0, R32(0x922EACu));  // 0065E38E movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065E396 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065E39A push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E39B lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E39F movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065E3A5 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065E3A9 push ecx
        c.ecx = c.edi;  // 0065E3AA mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E3AC mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065E3B0 mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065E3B9);  // 0065E3B4 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E3B9 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E3BB xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E3BE movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E3C3 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E3C9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E3CD push edx
    c.eax = c.esp + 0x18u;  // 0065E3CE lea eax, [esp+0x18]
    c.edi = c.edi + 0x690u;  // 0065E3D2 add edi, 0x690
    Push(c, c.eax);  // 0065E3D8 push eax
    c.ecx = c.edi;  // 0065E3D9 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E3DB mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E3E4);  // 0065E3DF call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E3E4 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E3E7 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E3ED jnz 0x0065E41C
        LoadSS(c, 0, R32(0x922EACu));  // 0065E3EF movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065E3F7 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065E3FD mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065E401 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065E405 push edx
        c.eax = c.esp + 0x2Cu;  // 0065E406 lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065E40A mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065E40E push eax
        c.ecx = c.edi;  // 0065E40F mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E411 mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065E41A);  // 0065E415 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E41A mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E41C xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E41F movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E424 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065E42A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065E42E push ecx
    c.edx = c.esp + 0x18u;  // 0065E42F lea edx, [esp+0x18]
    c.edi = c.edi + 0x7A0u;  // 0065E433 add edi, 0x7A0
    Push(c, c.edx);  // 0065E439 push edx
    c.ecx = c.edi;  // 0065E43A mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E43C mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E445);  // 0065E440 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E445 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E448 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E44E jnz 0x0065E47D
        LoadSS(c, 0, R32(0x922EACu));  // 0065E450 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065E458 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065E45C push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E45D movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065E463 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065E467 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065E46B push edx
        c.ecx = c.edi;  // 0065E46C mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E46E mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065E472 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065E47B);  // 0065E476 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E47B mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E47D xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E480 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E485 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E48B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E48F push eax
    c.ecx = c.esp + 0x18u;  // 0065E490 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x51Cu;  // 0065E494 add edi, 0x51C
    Push(c, c.ecx);  // 0065E49A push ecx
    c.ecx = c.edi;  // 0065E49B mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E49D mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E4A6);  // 0065E4A1 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E4A6 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E4A9 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E4AF jnz 0x0065E4DE
        LoadSS(c, 0, R32(0x922EACu));  // 0065E4B1 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065E4B9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065E4BD push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E4BE lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E4C2 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065E4C8 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065E4CC push ecx
        c.ecx = c.edi;  // 0065E4CD mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E4CF mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065E4D3 mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065E4DC);  // 0065E4D7 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E4DC mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83F010u));  // 0065E4DE movss xmm0, dword ptr [0x0083F010]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E4E6 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E4EB mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E4F1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E4F5 push edx
    c.eax = c.esp + 0x18u;  // 0065E4F6 lea eax, [esp+0x18]
    c.edi = c.edi + 0x3E0u;  // 0065E4FA add edi, 0x3E0
    Push(c, c.eax);  // 0065E500 push eax
    c.ecx = c.edi;  // 0065E501 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E503 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E50C);  // 0065E507 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E50C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E50F mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E515 jnz 0x0065E544
        LoadSS(c, 0, R32(0x922EACu));  // 0065E517 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065E51F movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065E525 mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065E529 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065E52D push edx
        c.eax = c.esp + 0x2Cu;  // 0065E52E lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065E532 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065E536 push eax
        c.ecx = c.edi;  // 0065E537 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E539 mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065E542);  // 0065E53D call 0x004B2620
        c.eax = R32(c.eax);  // 0065E542 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83EBA4u));  // 0065E544 movss xmm0, dword ptr [0x0083EBA4]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E54C movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E551 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065E557 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065E55B push ecx
    c.edx = c.esp + 0x18u;  // 0065E55C lea edx, [esp+0x18]
    c.edi = c.edi + 0x2E8u;  // 0065E560 add edi, 0x2E8
    c.esi = 0x1518D2F9u;  // 0065E566 mov esi, 0x1518D2F9
    Push(c, c.edx);  // 0065E56B push edx
    c.ecx = c.edi;  // 0065E56C mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E56E mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E577);  // 0065E572 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E577 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E57A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E580 jnz 0x0065E5A2
        c.eax = R32(0x922EC0u);  // 0065E582 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 0065E587 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0065E58B push ecx
        c.edx = c.esp + 0x2Cu;  // 0065E58C lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065E590 push edx
        c.ecx = c.edi;  // 0065E591 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E593 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.eax);  // 0065E597 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0065E5A0);  // 0065E59B call 0x004608A0
        c.eax = R32(c.eax);  // 0065E5A0 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 0065E5A2 mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921F04u);  // 0065E5A9 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E5AF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E5B3 push eax
    c.ecx = c.esp + 0x18u;  // 0065E5B4 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 0065E5B8 add edi, 0x208
    Push(c, c.ecx);  // 0065E5BE push ecx
    c.ecx = c.edi;  // 0065E5BF mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E5C1 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E5CA);  // 0065E5C5 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E5CA mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E5CD mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E5D3 jnz 0x0065E5F6
        c.edx = R32(0x922EC0u);  // 0065E5D5 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065E5DB lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065E5DF push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E5E0 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065E5E4 push ecx
        c.ecx = c.edi;  // 0065E5E5 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E5E7 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065E5EB mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065E5F4);  // 0065E5EF call 0x004608A0
        c.eax = R32(c.eax);  // 0065E5F4 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0065E5F6 mov [eax+0x0C], ebx
    c.edi = R32(0x921F04u);  // 0065E5F9 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E5FF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E603 push edx
    c.eax = c.esp + 0x18u;  // 0065E604 lea eax, [esp+0x18]
    c.edi = c.edi + 0x71Cu;  // 0065E608 add edi, 0x71C
    Push(c, c.eax);  // 0065E60E push eax
    c.ecx = c.edi;  // 0065E60F mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E611 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E61A);  // 0065E615 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E61A mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E61D mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E623 jnz 0x0065E646
        c.ecx = R32(0x922EC0u);  // 0065E625 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 0065E62B lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0065E62F push edx
        c.eax = c.esp + 0x2Cu;  // 0065E630 lea eax, [esp+0x2C]
        W32(c.esp + 0x24u, c.ecx);  // 0065E634 mov [esp+0x24], ecx
        Push(c, c.eax);  // 0065E638 push eax
        c.ecx = c.edi;  // 0065E639 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E63B mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x0065E644);  // 0065E63F call 0x004608A0
        c.eax = R32(c.eax);  // 0065E644 mov eax, [eax]
    }
    Push(c, 0x81348Cu);  // 0065E646 push 0x81348C
    c.ecx = c.esp + 0x20u;  // 0065E64B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0065E64F push ecx
    W32(c.eax + 0xCu, c.ebp);  // 0065E650 mov [eax+0x0C], ebp
    c.ecx = R32(0x921F04u);  // 0065E653 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x488u;  // 0065E659 add ecx, 0x488
    W32(c.esp + 0x24u, c.esi);  // 0065E65F mov [esp+0x24], esi
    CallAt(c, 0x00461120, 0x0065E668);  // 0065E663 call 0x00461120
    c.ecx = c.eax;  // 0065E668 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065E66F);  // 0065E66A call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065E66F mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E675 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E679 push edx
    c.eax = c.esp + 0x18u;  // 0065E67A lea eax, [esp+0x18]
    c.edi = c.edi + 0x65Cu;  // 0065E67E add edi, 0x65C
    Push(c, c.eax);  // 0065E684 push eax
    c.ecx = c.edi;  // 0065E685 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E687 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E690);  // 0065E68B call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E690 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E693 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E699 jnz 0x0065E6C8
        LoadSS(c, 0, R32(0x922EACu));  // 0065E69B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065E6A3 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065E6A9 mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065E6AD lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065E6B1 push edx
        c.eax = c.esp + 0x2Cu;  // 0065E6B2 lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065E6B6 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065E6BA push eax
        c.ecx = c.edi;  // 0065E6BB mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E6BD mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065E6C6);  // 0065E6C1 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E6C6 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E6C8 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E6CB movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E6D0 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065E6D6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065E6DA push ecx
    c.edx = c.esp + 0x18u;  // 0065E6DB lea edx, [esp+0x18]
    c.edi = c.edi + 0x690u;  // 0065E6DF add edi, 0x690
    Push(c, c.edx);  // 0065E6E5 push edx
    c.ecx = c.edi;  // 0065E6E6 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E6E8 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E6F1);  // 0065E6EC call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E6F1 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E6F4 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E6FA jnz 0x0065E729
        LoadSS(c, 0, R32(0x922EACu));  // 0065E6FC movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065E704 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065E708 push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E709 movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065E70F mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065E713 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065E717 push edx
        c.ecx = c.edi;  // 0065E718 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E71A mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065E71E mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065E727);  // 0065E722 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E727 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E729 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E72C movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E731 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E737 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E73B push eax
    c.ecx = c.esp + 0x18u;  // 0065E73C lea ecx, [esp+0x18]
    c.edi = c.edi + 0x7A0u;  // 0065E740 add edi, 0x7A0
    Push(c, c.ecx);  // 0065E746 push ecx
    c.ecx = c.edi;  // 0065E747 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E749 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E752);  // 0065E74D call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E752 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E755 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E75B jnz 0x0065E78A
        LoadSS(c, 0, R32(0x922EACu));  // 0065E75D movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065E765 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065E769 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E76A lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E76E movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065E774 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065E778 push ecx
        c.ecx = c.edi;  // 0065E779 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E77B mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065E77F mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065E788);  // 0065E783 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E788 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E78A xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E78D movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E792 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E798 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E79C push edx
    c.eax = c.esp + 0x18u;  // 0065E79D lea eax, [esp+0x18]
    c.edi = c.edi + 0x51Cu;  // 0065E7A1 add edi, 0x51C
    Push(c, c.eax);  // 0065E7A7 push eax
    c.ecx = c.edi;  // 0065E7A8 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E7AA mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E7B3);  // 0065E7AE call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E7B3 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E7B6 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E7BC jnz 0x0065E7EB
        LoadSS(c, 0, R32(0x922EACu));  // 0065E7BE movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065E7C6 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065E7CC mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065E7D0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065E7D4 push edx
        c.eax = c.esp + 0x2Cu;  // 0065E7D5 lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065E7D9 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065E7DD push eax
        c.ecx = c.edi;  // 0065E7DE mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E7E0 mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065E7E9);  // 0065E7E4 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E7E9 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x80E5ECu));  // 0065E7EB movss xmm0, dword ptr [0x0080E5EC]
    Push(c, 0x7F7C7Cu);  // 0065E7F3 push 0x7F7C7C
    c.ecx = c.esp + 0x20u;  // 0065E7F8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0065E7FC push ecx
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E7FD movss [eax+0x0C], xmm0
    c.ecx = R32(0x921F04u);  // 0065E802 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x488u;  // 0065E808 add ecx, 0x488
    W32(c.esp + 0x24u, 0xA0739854u);  // 0065E80E mov dword ptr [esp+0x24], 0xA0739854
    CallAt(c, 0x00461120, 0x0065E81B);  // 0065E816 call 0x00461120
    c.ecx = c.eax;  // 0065E81B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065E822);  // 0065E81D call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065E822 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E828 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E82C push edx
    c.eax = c.esp + 0x18u;  // 0065E82D lea eax, [esp+0x18]
    c.edi = c.edi + 0x2E8u;  // 0065E831 add edi, 0x2E8
    c.esi = 0xA76E94F8u;  // 0065E837 mov esi, 0xA76E94F8
    Push(c, c.eax);  // 0065E83C push eax
    c.ecx = c.edi;  // 0065E83D mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E83F mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E848);  // 0065E843 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E848 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E84B mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E851 jnz 0x0065E874
        c.ecx = R32(0x922EC0u);  // 0065E853 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 0065E859 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0065E85D push edx
        c.eax = c.esp + 0x2Cu;  // 0065E85E lea eax, [esp+0x2C]
        W32(c.esp + 0x24u, c.ecx);  // 0065E862 mov [esp+0x24], ecx
        Push(c, c.eax);  // 0065E866 push eax
        c.ecx = c.edi;  // 0065E867 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E869 mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x0065E872);  // 0065E86D call 0x004608A0
        c.eax = R32(c.eax);  // 0065E872 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 0065E874 mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921F04u);  // 0065E87B mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065E881 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065E885 push ecx
    c.edx = c.esp + 0x18u;  // 0065E886 lea edx, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 0065E88A add edi, 0x208
    Push(c, c.edx);  // 0065E890 push edx
    c.ecx = c.edi;  // 0065E891 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E893 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E89C);  // 0065E897 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E89C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E89F mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E8A5 jnz 0x0065E8C7
        c.eax = R32(0x922EC0u);  // 0065E8A7 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 0065E8AC lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0065E8B0 push ecx
        c.edx = c.esp + 0x2Cu;  // 0065E8B1 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065E8B5 push edx
        c.ecx = c.edi;  // 0065E8B6 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E8B8 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.eax);  // 0065E8BC mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0065E8C5);  // 0065E8C0 call 0x004608A0
        c.eax = R32(c.eax);  // 0065E8C5 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0065E8C7 mov [eax+0x0C], ebx
    c.edi = R32(0x921F04u);  // 0065E8CA mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E8D0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E8D4 push eax
    c.ecx = c.esp + 0x18u;  // 0065E8D5 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x71Cu;  // 0065E8D9 add edi, 0x71C
    Push(c, c.ecx);  // 0065E8DF push ecx
    c.ecx = c.edi;  // 0065E8E0 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E8E2 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065E8EB);  // 0065E8E6 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065E8EB mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E8EE mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E8F4 jnz 0x0065E917
        c.edx = R32(0x922EC0u);  // 0065E8F6 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065E8FC lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065E900 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E901 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065E905 push ecx
        c.ecx = c.edi;  // 0065E906 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065E908 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065E90C mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065E915);  // 0065E910 call 0x004608A0
        c.eax = R32(c.eax);  // 0065E915 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 0065E917 mov [eax+0x0C], ebp
    c.ecx = R32(0x921F04u);  // 0065E91A mov ecx, [0x00921F04]
    Push(c, 0x813474u);  // 0065E920 push 0x813474
    c.edx = c.esp + 0x20u;  // 0065E925 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0065E929 push edx
    c.ecx = c.ecx + 0x488u;  // 0065E92A add ecx, 0x488
    W32(c.esp + 0x24u, c.esi);  // 0065E930 mov [esp+0x24], esi
    CallAt(c, 0x00461120, 0x0065E939);  // 0065E934 call 0x00461120
    c.ecx = c.eax;  // 0065E939 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065E940);  // 0065E93B call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065E940 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065E946 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065E94A push eax
    c.ecx = c.esp + 0x18u;  // 0065E94B lea ecx, [esp+0x18]
    c.edi = c.edi + 0x65Cu;  // 0065E94F add edi, 0x65C
    Push(c, c.ecx);  // 0065E955 push ecx
    c.ecx = c.edi;  // 0065E956 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E958 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E961);  // 0065E95C call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E961 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E964 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E96A jnz 0x0065E999
        LoadSS(c, 0, R32(0x922EACu));  // 0065E96C movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065E974 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065E978 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065E979 lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065E97D movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065E983 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065E987 push ecx
        c.ecx = c.edi;  // 0065E988 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E98A mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065E98E mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065E997);  // 0065E992 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E997 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E999 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E99C movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065E9A1 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065E9A7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065E9AB push edx
    c.eax = c.esp + 0x18u;  // 0065E9AC lea eax, [esp+0x18]
    c.edi = c.edi + 0x690u;  // 0065E9B0 add edi, 0x690
    Push(c, c.eax);  // 0065E9B6 push eax
    c.ecx = c.edi;  // 0065E9B7 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065E9B9 mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065E9C2);  // 0065E9BD call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065E9C2 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065E9C5 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065E9CB jnz 0x0065E9FA
        LoadSS(c, 0, R32(0x922EACu));  // 0065E9CD movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065E9D5 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065E9DB mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065E9DF lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065E9E3 push edx
        c.eax = c.esp + 0x2Cu;  // 0065E9E4 lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065E9E8 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065E9EC push eax
        c.ecx = c.edi;  // 0065E9ED mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065E9EF mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065E9F8);  // 0065E9F3 call 0x004B2620
        c.eax = R32(c.eax);  // 0065E9F8 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065E9FA xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065E9FD movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065EA02 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065EA08 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065EA0C push ecx
    c.edx = c.esp + 0x18u;  // 0065EA0D lea edx, [esp+0x18]
    c.edi = c.edi + 0x7A0u;  // 0065EA11 add edi, 0x7A0
    Push(c, c.edx);  // 0065EA17 push edx
    c.ecx = c.edi;  // 0065EA18 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065EA1A mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065EA23);  // 0065EA1E call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065EA23 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065EA26 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065EA2C jnz 0x0065EA5B
        LoadSS(c, 0, R32(0x922EACu));  // 0065EA2E movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065EA36 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065EA3A push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065EA3B movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065EA41 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065EA45 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065EA49 push edx
        c.ecx = c.edi;  // 0065EA4A mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065EA4C mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065EA50 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065EA59);  // 0065EA54 call 0x004B2620
        c.eax = R32(c.eax);  // 0065EA59 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065EA5B xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065EA5E movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065EA63 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065EA69 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065EA6D push eax
    c.ecx = c.esp + 0x18u;  // 0065EA6E lea ecx, [esp+0x18]
    c.edi = c.edi + 0x430u;  // 0065EA72 add edi, 0x430
    Push(c, c.ecx);  // 0065EA78 push ecx
    c.ecx = c.edi;  // 0065EA79 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065EA7B mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065EA84);  // 0065EA7F call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065EA84 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065EA87 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065EA8D jnz 0x0065EAB0
        c.edx = R32(0x922EC0u);  // 0065EA8F mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065EA95 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065EA99 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065EA9A lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065EA9E push ecx
        c.ecx = c.edi;  // 0065EA9F mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065EAA1 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065EAA5 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065EAAE);  // 0065EAA9 call 0x004608A0
        c.eax = R32(c.eax);  // 0065EAAE mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 0065EAB0 mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921F04u);  // 0065EAB7 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065EABD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065EAC1 push edx
    c.eax = c.esp + 0x18u;  // 0065EAC2 lea eax, [esp+0x18]
    c.edi = c.edi + 0x2E8u;  // 0065EAC6 add edi, 0x2E8
    c.esi = 0xA76E94FBu;  // 0065EACC mov esi, 0xA76E94FB
    Push(c, c.eax);  // 0065EAD1 push eax
    c.ecx = c.edi;  // 0065EAD2 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065EAD4 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065EADD);  // 0065EAD8 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065EADD mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065EAE0 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065EAE6 jnz 0x0065EB09
        c.ecx = R32(0x922EC0u);  // 0065EAE8 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 0065EAEE lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0065EAF2 push edx
        c.eax = c.esp + 0x2Cu;  // 0065EAF3 lea eax, [esp+0x2C]
        W32(c.esp + 0x24u, c.ecx);  // 0065EAF7 mov [esp+0x24], ecx
        Push(c, c.eax);  // 0065EAFB push eax
        c.ecx = c.edi;  // 0065EAFC mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065EAFE mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x0065EB07);  // 0065EB02 call 0x004608A0
        c.eax = R32(c.eax);  // 0065EB07 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 0065EB09 mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921F04u);  // 0065EB10 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065EB16 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065EB1A push ecx
    c.edx = c.esp + 0x18u;  // 0065EB1B lea edx, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 0065EB1F add edi, 0x208
    Push(c, c.edx);  // 0065EB25 push edx
    c.ecx = c.edi;  // 0065EB26 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065EB28 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065EB31);  // 0065EB2C call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065EB31 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065EB34 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065EB3A jnz 0x0065EB5C
        c.eax = R32(0x922EC0u);  // 0065EB3C mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 0065EB41 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0065EB45 push ecx
        c.edx = c.esp + 0x2Cu;  // 0065EB46 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065EB4A push edx
        c.ecx = c.edi;  // 0065EB4B mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065EB4D mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.eax);  // 0065EB51 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0065EB5A);  // 0065EB55 call 0x004608A0
        c.eax = R32(c.eax);  // 0065EB5A mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0065EB5C mov [eax+0x0C], ebx
    c.edi = R32(0x921F04u);  // 0065EB5F mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065EB65 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065EB69 push eax
    c.ecx = c.esp + 0x18u;  // 0065EB6A lea ecx, [esp+0x18]
    c.edi = c.edi + 0x71Cu;  // 0065EB6E add edi, 0x71C
    Push(c, c.ecx);  // 0065EB74 push ecx
    c.ecx = c.edi;  // 0065EB75 mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065EB77 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065EB80);  // 0065EB7B call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065EB80 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065EB83 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065EB89 jnz 0x0065EBAC
        c.edx = R32(0x922EC0u);  // 0065EB8B mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065EB91 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065EB95 push eax
        c.ecx = c.esp + 0x2Cu;  // 0065EB96 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065EB9A push ecx
        c.ecx = c.edi;  // 0065EB9B mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065EB9D mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065EBA1 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065EBAA);  // 0065EBA5 call 0x004608A0
        c.eax = R32(c.eax);  // 0065EBAA mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 0065EBAC mov [eax+0x0C], ebp
    c.ecx = R32(0x921F04u);  // 0065EBAF mov ecx, [0x00921F04]
    Push(c, 0x81345Cu);  // 0065EBB5 push 0x81345C
    c.edx = c.esp + 0x20u;  // 0065EBBA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0065EBBE push edx
    c.ecx = c.ecx + 0x488u;  // 0065EBBF add ecx, 0x488
    W32(c.esp + 0x24u, c.esi);  // 0065EBC5 mov [esp+0x24], esi
    CallAt(c, 0x00461120, 0x0065EBCE);  // 0065EBC9 call 0x00461120
    c.ecx = c.eax;  // 0065EBCE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065EBD5);  // 0065EBD0 call 0x0011DD20
    c.edi = R32(0x921F04u);  // 0065EBD5 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065EBDB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065EBDF push eax
    c.ecx = c.esp + 0x18u;  // 0065EBE0 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x65Cu;  // 0065EBE4 add edi, 0x65C
    Push(c, c.ecx);  // 0065EBEA push ecx
    c.ecx = c.edi;  // 0065EBEB mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065EBED mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065EBF6);  // 0065EBF1 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065EBF6 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065EBF9 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065EBFF jnz 0x0065EC2E
        LoadSS(c, 0, R32(0x922EACu));  // 0065EC01 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 0065EC09 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065EC0D push eax
        c.ecx = c.esp + 0x2Cu;  // 0065EC0E lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065EC12 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0065EC18 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0065EC1C push ecx
        c.ecx = c.edi;  // 0065EC1D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065EC1F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 0065EC23 mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x0065EC2C);  // 0065EC27 call 0x004B2620
        c.eax = R32(c.eax);  // 0065EC2C mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065EC2E xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065EC31 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065EC36 mov edi, [0x00921F04]
    c.edx = c.esp + 0x1Cu;  // 0065EC3C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065EC40 push edx
    c.eax = c.esp + 0x18u;  // 0065EC41 lea eax, [esp+0x18]
    c.edi = c.edi + 0x690u;  // 0065EC45 add edi, 0x690
    Push(c, c.eax);  // 0065EC4B push eax
    c.ecx = c.edi;  // 0065EC4C mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065EC4E mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065EC57);  // 0065EC52 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065EC57 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065EC5A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065EC60 jnz 0x0065EC8F
        LoadSS(c, 0, R32(0x922EACu));  // 0065EC62 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065EC6A movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0065EC70 mov ecx, [esp+0x1C]
        c.edx = c.esp + 0x14u;  // 0065EC74 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065EC78 push edx
        c.eax = c.esp + 0x2Cu;  // 0065EC79 lea eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0065EC7D mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0065EC81 push eax
        c.ecx = c.edi;  // 0065EC82 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065EC84 mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x0065EC8D);  // 0065EC88 call 0x004B2620
        c.eax = R32(c.eax);  // 0065EC8D mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065EC8F xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065EC92 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065EC97 mov edi, [0x00921F04]
    c.ecx = c.esp + 0x1Cu;  // 0065EC9D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065ECA1 push ecx
    c.edx = c.esp + 0x18u;  // 0065ECA2 lea edx, [esp+0x18]
    c.edi = c.edi + 0x7A0u;  // 0065ECA6 add edi, 0x7A0
    Push(c, c.edx);  // 0065ECAC push edx
    c.ecx = c.edi;  // 0065ECAD mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065ECAF mov [esp+0x24], esi
    CallAt(c, 0x004B19E0, 0x0065ECB8);  // 0065ECB3 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 0065ECB8 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065ECBB mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065ECC1 jnz 0x0065ECF0
        LoadSS(c, 0, R32(0x922EACu));  // 0065ECC3 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x14u;  // 0065ECCB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065ECCF push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065ECD0 movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0065ECD6 mov eax, [esp+0x20]
        c.edx = c.esp + 0x2Cu;  // 0065ECDA lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0065ECDE push edx
        c.ecx = c.edi;  // 0065ECDF mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0065ECE1 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 0065ECE5 mov [esp+0x20], eax
        CallAt(c, 0x004B2620, 0x0065ECEE);  // 0065ECE9 call 0x004B2620
        c.eax = R32(c.eax);  // 0065ECEE mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 0065ECF0 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0065ECF3 movss [eax+0x0C], xmm0
    c.edi = R32(0x921F04u);  // 0065ECF8 mov edi, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065ECFE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065ED02 push eax
    c.ecx = c.esp + 0x18u;  // 0065ED03 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x430u;  // 0065ED07 add edi, 0x430
    Push(c, c.ecx);  // 0065ED0D push ecx
    c.ecx = c.edi;  // 0065ED0E mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 0065ED10 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x0065ED19);  // 0065ED14 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065ED19 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0065ED1C mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0065ED22 jnz 0x0065ED45
        c.edx = R32(0x922EC0u);  // 0065ED24 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0065ED2A lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065ED2E push eax
        c.ecx = c.esp + 0x2Cu;  // 0065ED2F lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0065ED33 push ecx
        c.ecx = c.edi;  // 0065ED34 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 0065ED36 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 0065ED3A mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0065ED43);  // 0065ED3E call 0x004608A0
        c.eax = R32(c.eax);  // 0065ED43 mov eax, [eax]
    }
    c.edi = 0x1u;  // 0065ED45 mov edi, 0x01
    W32(c.eax + 0xCu, c.edi);  // 0065ED4A mov [eax+0x0C], edi
    c.edx = R32(0x921F04u);  // 0065ED4D mov edx, [0x00921F04]
    W8(c.edx + 0x920u, uint8_t(0x0u));  // 0065ED53 mov byte ptr [edx+0x920], 0x00
    c.esi = R32(0x921F04u);  // 0065ED5A mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065ED60 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065ED66 add esi, 0x97C
    if (c.eax <= c.ebp) {  // 0065ED6E jnbe 0x0065ED7A
        Push(c, 0x4u);  // 0065ED70 push 0x04
        Push(c, c.edi);  // 0065ED72 push edi
        c.ecx = c.esi;  // 0065ED73 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065ED7A);  // 0065ED75 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0065ED7A mov ecx, [esi]
    Push(c, 0x813448u);  // 0065ED7C push 0x813448
    CallAt(c, 0x0011DD20, 0x0065ED86);  // 0065ED81 call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065ED86 mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065ED8C mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065ED92 add esi, 0x97C
    ua = c.eax; ub = c.edi;
    c.ebp = 0x5u;  // 0065ED9A mov ebp, 0x05
    if (ua <= ub) {  // 0065ED9F jnbe 0x0065EDAB
        Push(c, c.ebp);  // 0065EDA1 push ebp
        Push(c, 0x2u);  // 0065EDA2 push 0x02
        c.ecx = c.esi;  // 0065EDA4 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065EDAB);  // 0065EDA6 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0065EDAB mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 0065EDAD add ecx, 0x04
    Push(c, 0x813434u);  // 0065EDB0 push 0x813434
    CallAt(c, 0x0011DD20, 0x0065EDBA);  // 0065EDB5 call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065EDBA mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065EDC0 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065EDC6 add esi, 0x97C
    ua = c.eax; ub = 0x2u;
    c.ebx = 0x6u;  // 0065EDCF mov ebx, 0x06
    if (ua <= ub) {  // 0065EDD4 jnbe 0x0065EDE0
        Push(c, c.ebx);  // 0065EDD6 push ebx
        Push(c, 0x3u);  // 0065EDD7 push 0x03
        c.ecx = c.esi;  // 0065EDD9 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065EDE0);  // 0065EDDB call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0065EDE0 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0065EDE2 add ecx, 0x08
    Push(c, 0x813420u);  // 0065EDE5 push 0x813420
    CallAt(c, 0x0011DD20, 0x0065EDEF);  // 0065EDEA call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065EDEF mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065EDF5 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065EDFB add esi, 0x97C
    ua = c.eax; ub = 0x3u;
    c.edi = 0x7u;  // 0065EE04 mov edi, 0x07
    if (ua <= ub) {  // 0065EE09 jnbe 0x0065EE15
        Push(c, c.edi);  // 0065EE0B push edi
        Push(c, 0x4u);  // 0065EE0C push 0x04
        c.ecx = c.esi;  // 0065EE0E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065EE15);  // 0065EE10 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0065EE15 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0065EE17 add ecx, 0x0C
    Push(c, 0x81340Cu);  // 0065EE1A push 0x81340C
    CallAt(c, 0x0011DD20, 0x0065EE24);  // 0065EE1F call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065EE24 mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065EE2A mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065EE30 add esi, 0x97C
    if (c.eax <= 0x4u) {  // 0065EE39 jnbe 0x0065EE45
        Push(c, 0x8u);  // 0065EE3B push 0x08
        Push(c, c.ebp);  // 0065EE3D push ebp
        c.ecx = c.esi;  // 0065EE3E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065EE45);  // 0065EE40 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0065EE45 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0065EE47 add ecx, 0x10
    Push(c, 0x8133F8u);  // 0065EE4A push 0x8133F8
    CallAt(c, 0x0011DD20, 0x0065EE54);  // 0065EE4F call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065EE54 mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065EE5A mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065EE60 add esi, 0x97C
    if (c.eax <= c.ebp) {  // 0065EE68 jnbe 0x0065EE74
        Push(c, 0x9u);  // 0065EE6A push 0x09
        Push(c, c.ebx);  // 0065EE6C push ebx
        c.ecx = c.esi;  // 0065EE6D mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065EE74);  // 0065EE6F call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0065EE74 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0065EE76 add ecx, 0x14
    Push(c, 0x8133E4u);  // 0065EE79 push 0x8133E4
    CallAt(c, 0x0011DD20, 0x0065EE83);  // 0065EE7E call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065EE83 mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065EE89 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065EE8F add esi, 0x97C
    if (c.eax <= c.ebx) {  // 0065EE97 jnbe 0x0065EEA3
        Push(c, 0xAu);  // 0065EE99 push 0x0A
        Push(c, c.edi);  // 0065EE9B push edi
        c.ecx = c.esi;  // 0065EE9C mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065EEA3);  // 0065EE9E call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0065EEA3 mov ecx, [esi]
    c.ecx = c.ecx + 0x18u;  // 0065EEA5 add ecx, 0x18
    Push(c, 0x8133D0u);  // 0065EEA8 push 0x8133D0
    CallAt(c, 0x0011DD20, 0x0065EEB2);  // 0065EEAD call 0x0011DD20
    c.esi = R32(0x921F04u);  // 0065EEB2 mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065EEB8 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065EEBE add esi, 0x97C
    if (c.eax <= c.edi) {  // 0065EEC6 jnbe 0x0065EED3
        Push(c, 0xBu);  // 0065EEC8 push 0x0B
        Push(c, 0x8u);  // 0065EECA push 0x08
        c.ecx = c.esi;  // 0065EECC mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065EED3);  // 0065EECE call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0065EED3 mov ecx, [esi]
    c.ecx = c.ecx + 0x1Cu;  // 0065EED5 add ecx, 0x1C
    Push(c, 0x8133BCu);  // 0065EED8 push 0x8133BC
    CallAt(c, 0x0011DD20, 0x0065EEE2);  // 0065EEDD call 0x0011DD20
    c.eax = R32(0x921F04u);  // 0065EEE2 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x0u);  // 0065EEE7 mov dword ptr [eax+0x864], 0x00
    c.ecx = R32(0x921F04u);  // 0065EEF1 mov ecx, [0x00921F04]
    W8(c.ecx + 0x76Cu, uint8_t(0x0u));  // 0065EEF7 mov byte ptr [ecx+0x76C], 0x00
    c.edx = R32(0x921F04u);  // 0065EEFE mov edx, [0x00921F04]
    W8(c.edx + 0x8F0u, uint8_t(0x0u));  // 0065EF04 mov byte ptr [edx+0x8F0], 0x00
    c.ecx = R32(0x921F04u);  // 0065EF0B mov ecx, [0x00921F04]
    Push(c, 0x8133B0u);  // 0065EF11 push 0x8133B0
    c.eax = c.esp + 0x20u;  // 0065EF16 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0065EF1A push eax
    c.ecx = c.ecx + 0x8F4u;  // 0065EF1B add ecx, 0x8F4
    W32(c.esp + 0x24u, 0xA1C99B39u);  // 0065EF21 mov dword ptr [esp+0x24], 0xA1C99B39
    CallAt(c, 0x00461120, 0x0065EF2E);  // 0065EF29 call 0x00461120
    c.ecx = c.eax;  // 0065EF2E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065EF35);  // 0065EF30 call 0x0011DD20
    c.eax = R32(0x921F04u);  // 0065EF35 mov eax, [0x00921F04]
    W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) & 0xFFFFFFFBu);  // 0065EF3A and dword ptr [eax+0x83C], 0xFFFFFFFB
    CallAt(c, 0x0065A030, 0x0065EF46);  // 0065EF41 call 0x0065A030
    CallAt(c, 0x00148D10, 0x0065EF4B);  // 0065EF46 call 0x00148D10
    c.ecx = R32(0x921F04u);  // 0065EF4B mov ecx, [0x00921F04]
    Push(c, c.ecx);  // 0065EF51 push ecx
    W32(c.ecx + 0x188u, 0x1u);  // 0065EF52 mov dword ptr [ecx+0x188], 0x01
    c.ecx = c.esp;  // 0065EF5C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0065EF5E mov [esp+0x20], esp
    Push(c, 0x8133A0u);  // 0065EF62 push 0x8133A0
    CallAt(c, 0x0011EB50, 0x0065EF6C);  // 0065EF67 call 0x0011EB50
    CallAt(c, 0x00182670, 0x0065EF71);  // 0065EF6C call 0x00182670
    Push(c, 0x802344u);  // 0065EF71 push 0x802344
    CallAt(c, R32(0x9222DCu), 0x0065EF7C);  // 0065EF76 call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 0065EF7C add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_0065F151;  // 0065EF81 jle 0x0065F151
    Push(c, 0x40A00000u);  // 0065EF87 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0065EF91);  // 0065EF8C call 0x0011E4F0
    c.ebx = 0u;  // 0065EF91 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0065EF93 add esp, 0x04
    W32(c.esp + 0x28u, c.ebx);  // 0065EF96 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0065EF9A mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0065EF9E mov [esp+0x30], ebx
    Push(c, 0x83AB88u);  // 0065EFA2 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0065EFA7 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 0065EFAB mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0065EFB4);  // 0065EFAF call 0x0011EB50
    c.edx = R32(0x921F18u);  // 0065EFB4 mov edx, [0x00921F18]
    Push(c, c.edx);  // 0065EFBA push edx
    c.eax = c.esp + 0x38u;  // 0065EFBB lea eax, [esp+0x38]
    Push(c, c.eax);  // 0065EFBF push eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0065EFC0 mov byte ptr [esp+0x54], 0x01
    CallAt(c, R32(0x922B20u), 0x0065EFCB);  // 0065EFC5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0065EFCB mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0065EFCD mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0065EFD1 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0065EFD4 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0065EFD8 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0065EFDB push ebx
    c.ecx = c.esp + 0x28u;  // 0065EFDC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0065EFE0 push ecx
    c.edx = c.esp + 0x24u;  // 0065EFE1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0065EFE5 push edx
    W32(c.esp + 0x38u, c.eax);  // 0065EFE6 mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x0065EFF0);  // 0065EFEA call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0065EFF0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0065EFF3 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0065EFF7 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0065EFF9 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0065F002);  // 0065EFFD call 0x0011D640
    c.eax = R32(0x921F18u);  // 0065F002 mov eax, [0x00921F18]
    Push(c, c.esi);  // 0065F007 push esi
    Push(c, c.eax);  // 0065F008 push eax
    CallAt(c, R32(0x9224FCu), 0x0065F00F);  // 0065F009 call [0x009224FC]
    LoadSS(c, 0, R32(0x81339Cu));  // 0065F00F movss xmm0, dword ptr [0x0081339C]
    Push(c, c.ecx);  // 0065F017 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0065F018 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x813398u));  // 0065F01E movss xmm0, dword ptr [0x00813398]
    c.edx = R32(c.esp + 0x28u);  // 0065F026 mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0065F02A movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x813394u));  // 0065F030 movss xmm0, dword ptr [0x00813394]
    c.eax = R32(c.esp + 0x2Cu);  // 0065F038 mov eax, [esp+0x2C]
    c.ecx = c.esp;  // 0065F03C mov ecx, esp
    W32(c.ecx, c.edx);  // 0065F03E mov [ecx], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0065F040 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0065F046 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 0065F04A mov [ecx+0x04], eax
    Push(c, c.esi);  // 0065F04D push esi
    W32(c.ecx + 0x8u, c.edx);  // 0065F04E mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0065F057);  // 0065F051 call [0x00922B24]
    c.eax = c.esp + 0x44u;  // 0065F057 lea eax, [esp+0x44]
    Push(c, c.esi);  // 0065F05B push esi
    Push(c, c.eax);  // 0065F05C push eax
    CallAt(c, R32(0x922B20u), 0x0065F063);  // 0065F05D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0065F063 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0065F065 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0065F068 mov eax, [eax+0x08]
    Push(c, c.eax);  // 0065F06B push eax
    Push(c, c.edx);  // 0065F06C push edx
    Push(c, c.ecx);  // 0065F06D push ecx
    CallAt(c, R32(0x92249Cu), 0x0065F074);  // 0065F06E call [0x0092249C]
    Push(c, c.eax);  // 0065F074 push eax
    CallAt(c, 0x0011E780, 0x0065F07A);  // 0065F075 call 0x0011E780
    Push(c, 0x40400000u);  // 0065F07A push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0065F084);  // 0065F07F call 0x0011E4F0
    c.ecx = R32(0x921F18u);  // 0065F084 mov ecx, [0x00921F18]
    Push(c, c.ecx);  // 0065F08A push ecx
    CallAt(c, R32(0x92250Cu), 0x0065F091);  // 0065F08B call [0x0092250C]
    c.esp = c.esp + 0x30u;  // 0065F091 add esp, 0x30
    Push(c, 0x4u);  // 0065F094 push 0x04
    Push(c, 0x1u);  // 0065F096 push 0x01
    c.ecx = c.esp + 0x30u;  // 0065F098 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C2E0, 0x0065F0A1);  // 0065F09C call 0x0045C2E0
    c.esi = R32(c.esp + 0x28u);  // 0065F0A1 mov esi, [esp+0x28]
    Push(c, 0x81112Cu);  // 0065F0A5 push 0x81112C
    c.ecx = c.esi;  // 0065F0AA mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0065F0B1);  // 0065F0AC call 0x0011DD20
    c.eax = R32(0x921F04u);  // 0065F0B1 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0065F0B8 jz 0x0065F0BF
        c.edi = c.eax + 0x4u;  // 0065F0BA lea edi, [eax+0x04]
        goto loc_0065F0C1;  // 0065F0BD jmp 0x0065F0C1
    }
    c.edi = 0u;  // 0065F0BF xor edi, edi
loc_0065F0C1:
    Push(c, c.ecx);  // 0065F0C1 push ecx
    c.ecx = c.esp;  // 0065F0C2 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0065F0C4 mov [esp+0x20], esp
    Push(c, 0x82BC28u);  // 0065F0C8 push 0x82BC28
    CallAt(c, 0x0011EB50, 0x0065F0D2);  // 0065F0CD call 0x0011EB50
    c.esp = c.esp - 0xCu;  // 0065F0D2 sub esp, 0x0C
    c.ecx = c.esp;  // 0065F0D5 mov ecx, esp
    c.edx = c.esp + 0x38u;  // 0065F0D7 lea edx, [esp+0x38]
    W32(c.esp + 0x24u, c.esp);  // 0065F0DB mov [esp+0x24], esp
    Push(c, c.edx);  // 0065F0DF push edx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0065F0E0 mov byte ptr [esp+0x60], 0x02
    W32(c.ecx, c.ebx);  // 0065F0E5 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0065F0E7 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0065F0EA mov [ecx+0x08], ebx
    CallAt(c, 0x0052D4A0, 0x0065F0F2);  // 0065F0ED call 0x0052D4A0
    Push(c, c.ecx);  // 0065F0F2 push ecx
    c.ecx = R32(c.edi);  // 0065F0F3 mov ecx, [edi]
    c.eax = c.esp;  // 0065F0F5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0065F0F7 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0065F0FB mov [eax], ecx
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 0065F0FD mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x00135FB0, 0x0065F107);  // 0065F102 call 0x00135FB0
    c.esp = c.esp + 0x14u;  // 0065F107 add esp, 0x14
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0065F10C mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua == ub) goto loc_0065F510;  // 0065F114 jz 0x0065F510
    c.edx = R32(c.esp + 0x30u);  // 0065F11A mov edx, [esp+0x30]
    c.ebx = c.esi + c.edx * 4;  // 0065F11E lea ebx, [esi+edx*4]
    ua = c.esi; ub = c.ebx;
    c.edi = c.esi;  // 0065F123 mov edi, esi
    if (ua == ub) goto loc_0065F135;  // 0065F125 jz 0x0065F135
loc_0065F127:
    c.ecx = c.edi;  // 0065F127 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0065F12E);  // 0065F129 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0065F12E add edi, 0x04
    if (c.edi != c.ebx) goto loc_0065F127;  // 0065F133 jnz 0x0065F127
loc_0065F135:
    Push(c, c.esi);  // 0065F135 push esi
    CallAt(c, 0x002F5E10, 0x0065F13B);  // 0065F136 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0065F13B add esp, 0x04
    c.ecx = R32(c.esp + 0x44u);  // 0065F13E mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0065F142 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0065F149 pop edi
    c.esi = Pop(c);  // 0065F14A pop esi
    c.ebp = Pop(c);  // 0065F14B pop ebp
    c.ebx = Pop(c);  // 0065F14C pop ebx
    c.esp = c.ebp;  // 0065F14D mov esp, ebp
    c.ebp = Pop(c);  // 0065F14F pop ebp
    return Ret(c);  // 0065F150 ret
loc_0065F151:
    c.eax = R32(0x921F04u);  // 0065F151 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065F158 jz 0x0065F15F
        c.eax = c.eax + 0x4u;  // 0065F15A add eax, 0x04
        goto loc_0065F161;  // 0065F15D jmp 0x0065F161
    }
    c.eax = 0u;  // 0065F15F xor eax, eax
loc_0065F161:
    c.xmm[0] = X86Xmm{};  // 0065F161 xorps xmm0, xmm0
    c.esi = R32(c.eax);  // 0065F164 mov esi, [eax]
    Push(c, 0x14u);  // 0065F166 push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0065F168 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x0065F174);  // 0065F16E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065F174 add esp, 0x04
    if (c.eax != 0) {  // 0065F179 jz 0x0065F198
        c.ecx = R32(c.esp + 0x1Cu);  // 0065F17B mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4BE4u);  // 0065F17F mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0065F185 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0065F18C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0065F18F mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0065F192 mov byte ptr [eax+0x10], 0x01
        goto loc_0065F19A;  // 0065F196 jmp 0x0065F19A
    }
    c.eax = 0u;  // 0065F198 xor eax, eax
loc_0065F19A:
    Push(c, 0x0u);  // 0065F19A push 0x00
    Push(c, c.eax);  // 0065F19C push eax
    Push(c, c.esi);  // 0065F19D push esi
    Push(c, 0x0u);  // 0065F19E push 0x00
    Push(c, 0x0u);  // 0065F1A0 push 0x00
    Push(c, 0x0u);  // 0065F1A2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065F1AA);  // 0065F1A4 call [0x0092216C]
    Push(c, 0x813390u);  // 0065F1AA push 0x813390
    Push(c, 0x83C35Cu);  // 0065F1AF push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x0065F1BA);  // 0065F1B4 call [0x009222E4]
    Push(c, 0x7F4CC4u);  // 0065F1BA push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x0065F1C5);  // 0065F1BF call [0x009222DC]
    c.esp = c.esp + 0x24u;  // 0065F1C5 add esp, 0x24
    if (int32_t(c.eax) > 0) {  // 0065F1CA jle 0x0065F2FE
        Push(c, 0x7F5FB4u);  // 0065F1D0 push 0x7F5FB4
        c.ecx = c.esp + 0x18u;  // 0065F1D5 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0065F1DE);  // 0065F1D9 call 0x0011EB50
        Push(c, 0x0u);  // 0065F1DE push 0x00
        Push(c, 0x0u);  // 0065F1E0 push 0x00
        Push(c, 0x0u);  // 0065F1E2 push 0x00
        c.edx = c.esp + 0x20u;  // 0065F1E4 lea edx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 0065F1E8 push 0xD786B4C
        Push(c, c.edx);  // 0065F1ED push edx
        W32(c.esp + 0x60u, 0x3u);  // 0065F1EE mov dword ptr [esp+0x60], 0x03
        CallAt(c, R32(0x9221C4u), 0x0065F1FC);  // 0065F1F6 call [0x009221C4]
        c.edi = c.edi | 0xFFFFFFFFu;  // 0065F1FC or edi, 0xFFFFFFFF
        c.esp = c.esp + 0x14u;  // 0065F1FF add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0065F202 lea ecx, [esp+0x14]
        c.esi = c.eax;  // 0065F206 mov esi, eax
        W32(c.esp + 0x4Cu, c.edi);  // 0065F208 mov [esp+0x4C], edi
        CallAt(c, 0x0011D640, 0x0065F211);  // 0065F20C call 0x0011D640
        Push(c, c.esi);  // 0065F211 push esi
        CallAt(c, R32(0x922540u), 0x0065F218);  // 0065F212 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0065F218 add esp, 0x04
        Push(c, 0x7F602Cu);  // 0065F21B push 0x7F602C
        c.ecx = c.esp + 0x18u;  // 0065F220 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0065F229);  // 0065F224 call 0x0011EB50
        Push(c, 0x0u);  // 0065F229 push 0x00
        Push(c, 0x0u);  // 0065F22B push 0x00
        Push(c, 0x0u);  // 0065F22D push 0x00
        c.eax = c.esp + 0x20u;  // 0065F22F lea eax, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 0065F233 push 0xD786B4C
        Push(c, c.eax);  // 0065F238 push eax
        W32(c.esp + 0x60u, 0x4u);  // 0065F239 mov dword ptr [esp+0x60], 0x04
        CallAt(c, R32(0x9221C4u), 0x0065F247);  // 0065F241 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0065F247 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0065F24A lea ecx, [esp+0x14]
        c.esi = c.eax;  // 0065F24E mov esi, eax
        W32(c.esp + 0x4Cu, c.edi);  // 0065F250 mov [esp+0x4C], edi
        CallAt(c, 0x0011D640, 0x0065F259);  // 0065F254 call 0x0011D640
        Push(c, c.esi);  // 0065F259 push esi
        CallAt(c, R32(0x922540u), 0x0065F260);  // 0065F25A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0065F260 add esp, 0x04
        Push(c, 0x80C900u);  // 0065F263 push 0x80C900
        c.ecx = c.esp + 0x18u;  // 0065F268 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0065F271);  // 0065F26C call 0x0011EB50
        Push(c, 0x0u);  // 0065F271 push 0x00
        Push(c, 0x0u);  // 0065F273 push 0x00
        Push(c, 0x0u);  // 0065F275 push 0x00
        c.ecx = c.esp + 0x20u;  // 0065F277 lea ecx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 0065F27B push 0xD786B4C
        Push(c, c.ecx);  // 0065F280 push ecx
        W32(c.esp + 0x60u, c.ebp);  // 0065F281 mov [esp+0x60], ebp
        CallAt(c, R32(0x9221C4u), 0x0065F28B);  // 0065F285 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0065F28B add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0065F28E lea ecx, [esp+0x14]
        c.esi = c.eax;  // 0065F292 mov esi, eax
        W32(c.esp + 0x4Cu, c.edi);  // 0065F294 mov [esp+0x4C], edi
        CallAt(c, 0x0011D640, 0x0065F29D);  // 0065F298 call 0x0011D640
        Push(c, c.esi);  // 0065F29D push esi
        CallAt(c, R32(0x922540u), 0x0065F2A4);  // 0065F29E call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0065F2A4 add esp, 0x04
        Push(c, 0x7F96D8u);  // 0065F2A7 push 0x7F96D8
        c.ecx = c.esp + 0x18u;  // 0065F2AC lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0065F2B5);  // 0065F2B0 call 0x0011EB50
        Push(c, 0x0u);  // 0065F2B5 push 0x00
        Push(c, 0x0u);  // 0065F2B7 push 0x00
        Push(c, 0x0u);  // 0065F2B9 push 0x00
        c.edx = c.esp + 0x20u;  // 0065F2BB lea edx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 0065F2BF push 0xD786B4C
        Push(c, c.edx);  // 0065F2C4 push edx
        W32(c.esp + 0x60u, c.ebx);  // 0065F2C5 mov [esp+0x60], ebx
        CallAt(c, R32(0x9221C4u), 0x0065F2CF);  // 0065F2C9 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0065F2CF add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0065F2D2 lea ecx, [esp+0x14]
        c.esi = c.eax;  // 0065F2D6 mov esi, eax
        W32(c.esp + 0x4Cu, c.edi);  // 0065F2D8 mov [esp+0x4C], edi
        CallAt(c, 0x0011D640, 0x0065F2E1);  // 0065F2DC call 0x0011D640
        Push(c, c.esi);  // 0065F2E1 push esi
        CallAt(c, R32(0x922540u), 0x0065F2E8);  // 0065F2E2 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0065F2E8 add esp, 0x04
        c.ecx = R32(c.esp + 0x44u);  // 0065F2EB mov ecx, [esp+0x44]
        W32(c.fs_base, c.ecx);  // 0065F2EF mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0065F2F6 pop edi
        c.esi = Pop(c);  // 0065F2F7 pop esi
        c.ebp = Pop(c);  // 0065F2F8 pop ebp
        c.ebx = Pop(c);  // 0065F2F9 pop ebx
        c.esp = c.ebp;  // 0065F2FA mov esp, ebp
        c.ebp = Pop(c);  // 0065F2FC pop ebp
        return Ret(c);  // 0065F2FD ret
    }
    c.ebp = 0u;  // 0065F2FE xor ebp, ebp
    W32(c.esp + 0x28u, c.ebp);  // 0065F300 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0065F304 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0065F308 mov [esp+0x30], ebp
    W32(c.esp + 0x4Cu, c.edi);  // 0065F30C mov [esp+0x4C], edi
    CallAt(c, 0x0011FF70, 0x0065F315);  // 0065F310 call 0x0011FF70
    c.eax = R32(0x921F04u);  // 0065F315 mov eax, [0x00921F04]
    W8(c.eax + 0x995u, uint8_t(0x0u));  // 0065F31A mov byte ptr [eax+0x995], 0x00
    c.ecx = R32(0x921F04u);  // 0065F321 mov ecx, [0x00921F04]
    W32(c.ecx + 0x974u, c.ebp);  // 0065F327 mov [ecx+0x974], ebp
    c.edx = R32(0x921F04u);  // 0065F32D mov edx, [0x00921F04]
    W32(c.edx + 0x944u, c.ebp);  // 0065F333 mov [edx+0x944], ebp
    c.eax = R32(0x921F04u);  // 0065F339 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065F340 jz 0x0065F347
        c.ecx = c.eax + 0x4u;  // 0065F342 lea ecx, [eax+0x04]
        goto loc_0065F349;  // 0065F345 jmp 0x0065F349
    }
    c.ecx = 0u;  // 0065F347 xor ecx, ecx
loc_0065F349:
    Push(c, c.ecx);  // 0065F349 push ecx
    c.ecx = R32(c.ecx);  // 0065F34A mov ecx, [ecx]
    c.eax = c.esp;  // 0065F34C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0065F34E mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0065F352 mov [eax], ecx
    CallAt(c, 0x00627B70, 0x0065F359);  // 0065F354 call 0x00627B70
    c.eax = R32(0x921F04u);  // 0065F359 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0065F35E add esp, 0x04
    if (c.eax != c.ebp) {  // 0065F363 jz 0x0065F36A
        c.ecx = c.eax + 0x4u;  // 0065F365 lea ecx, [eax+0x04]
        goto loc_0065F36C;  // 0065F368 jmp 0x0065F36C
    }
    c.ecx = 0u;  // 0065F36A xor ecx, ecx
loc_0065F36C:
    c.edx = R32(c.ecx);  // 0065F36C mov edx, [ecx]
    Push(c, c.ecx);  // 0065F36E push ecx
    c.eax = c.esp;  // 0065F36F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0065F371 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0065F375 mov [eax], edx
    CallAt(c, 0x00606620, 0x0065F37C);  // 0065F377 call 0x00606620
    c.eax = R32(0x921F04u);  // 0065F37C mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0065F381 add esp, 0x04
    if (c.eax != c.ebp) {  // 0065F386 jz 0x0065F38D
        c.eax = c.eax + 0x4u;  // 0065F388 add eax, 0x04
        goto loc_0065F38F;  // 0065F38B jmp 0x0065F38F
    }
    c.eax = 0u;  // 0065F38D xor eax, eax
loc_0065F38F:
    c.esi = R32(c.eax);  // 0065F38F mov esi, [eax]
    Push(c, 0xCu);  // 0065F391 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065F399);  // 0065F393 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065F399 add esp, 0x04
    if (c.eax != c.ebp) {  // 0065F39E jz 0x0065F3B2
        W32(c.eax, 0x7F5BA0u);  // 0065F3A0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x624D10u);  // 0065F3A6 mov dword ptr [eax+0x04], 0x624D10
        W32(c.eax + 0x8u, c.esi);  // 0065F3AD mov [eax+0x08], esi
        goto loc_0065F3B4;  // 0065F3B0 jmp 0x0065F3B4
    }
    c.eax = 0u;  // 0065F3B2 xor eax, eax
loc_0065F3B4:
    Push(c, c.ebp);  // 0065F3B4 push ebp
    Push(c, c.eax);  // 0065F3B5 push eax
    Push(c, c.esi);  // 0065F3B6 push esi
    Push(c, c.ebp);  // 0065F3B7 push ebp
    Push(c, c.ebp);  // 0065F3B8 push ebp
    Push(c, c.ebp);  // 0065F3B9 push ebp
    CallAt(c, R32(0x92216Cu), 0x0065F3C0);  // 0065F3BA call [0x0092216C]
    Push(c, 0x813380u);  // 0065F3C0 push 0x813380
    CallAt(c, R32(0x9222DCu), 0x0065F3CB);  // 0065F3C5 call [0x009222DC]
    c.esp = c.esp + 0x1Cu;  // 0065F3CB add esp, 0x1C
    if (int32_t(c.eax) <= 0) goto loc_0065F3FE;  // 0065F3D0 jle 0x0065F3FE
    c.eax = R32(0x921F04u);  // 0065F3D2 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065F3D9 jz 0x0065F3E0
        c.eax = c.eax + 0x4u;  // 0065F3DB add eax, 0x04
        goto loc_0065F3E2;  // 0065F3DE jmp 0x0065F3E2
    }
    c.eax = 0u;  // 0065F3E0 xor eax, eax
loc_0065F3E2:
    c.eax = R32(c.eax);  // 0065F3E2 mov eax, [eax]
    Push(c, c.ecx);  // 0065F3E4 push ecx
    c.ecx = c.esp;  // 0065F3E5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0065F3E7 mov [esp+0x20], esp
    Push(c, 0x624D90u);  // 0065F3EB push 0x624D90
    Push(c, c.ebp);  // 0065F3F0 push ebp
    Push(c, c.ebp);  // 0065F3F1 push ebp
    Push(c, c.ebp);  // 0065F3F2 push ebp
    Push(c, c.ebp);  // 0065F3F3 push ebp
    W32(c.ecx, c.eax);  // 0065F3F4 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0065F3FB);  // 0065F3F6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0065F3FB add esp, 0x18
loc_0065F3FE:
    Push(c, 0x813374u);  // 0065F3FE push 0x813374
    CallAt(c, R32(0x9222DCu), 0x0065F409);  // 0065F403 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 0065F409 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_0065F43E;  // 0065F40E jle 0x0065F43E
    c.eax = R32(0x921F04u);  // 0065F410 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065F417 jz 0x0065F41E
        c.eax = c.eax + 0x4u;  // 0065F419 add eax, 0x04
        goto loc_0065F420;  // 0065F41C jmp 0x0065F420
    }
    c.eax = 0u;  // 0065F41E xor eax, eax
loc_0065F420:
    c.edx = R32(c.eax);  // 0065F420 mov edx, [eax]
    Push(c, c.ecx);  // 0065F422 push ecx
    c.ecx = c.esp;  // 0065F423 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0065F425 mov [esp+0x20], esp
    Push(c, 0x624E10u);  // 0065F429 push 0x624E10
    Push(c, c.ebp);  // 0065F42E push ebp
    Push(c, c.ebp);  // 0065F42F push ebp
    Push(c, c.ebp);  // 0065F430 push ebp
    Push(c, c.ebp);  // 0065F431 push ebp
    W32(c.ecx, c.edx);  // 0065F432 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0065F439);  // 0065F434 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0065F439 add esp, 0x18
    goto loc_0065F4A4;  // 0065F43C jmp 0x0065F4A4
loc_0065F43E:
    c.eax = c.esp + 0x1Cu;  // 0065F43E lea eax, [esp+0x1C]
    Push(c, 0x8353B8u);  // 0065F442 push 0x8353B8
    Push(c, c.eax);  // 0065F447 push eax
    CallAt(c, 0x0011A6B0, 0x0065F44D);  // 0065F448 call 0x0011A6B0
    Push(c, 0x82E098u);  // 0065F44D push 0x82E098
    Push(c, c.eax);  // 0065F452 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 0065F453 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, 0x0011D7C0, 0x0065F45D);  // 0065F458 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065F45D add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065F460 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0065F462 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 0065F464 sbb bl, bl (the carry of neg bl: it was not 0)
    c.ecx = c.esp + 0x1Cu;  // 0065F466 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0065F46A inc bl
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 0065F46C mov byte ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011D640, 0x0065F476);  // 0065F471 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065F478 jz 0x0065F481
        CallAt(c, 0x0065C520, 0x0065F47F);  // 0065F47A call 0x0065C520
        goto loc_0065F4A4;  // 0065F47F jmp 0x0065F4A4
    }
    c.eax = R32(0x921F04u);  // 0065F481 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065F488 jz 0x0065F48F
        c.eax = c.eax + 0x4u;  // 0065F48A add eax, 0x04
        goto loc_0065F491;  // 0065F48D jmp 0x0065F491
    }
    c.eax = 0u;  // 0065F48F xor eax, eax
loc_0065F491:
    c.edx = R32(c.eax);  // 0065F491 mov edx, [eax]
    Push(c, c.ecx);  // 0065F493 push ecx
    c.ecx = c.esp;  // 0065F494 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0065F496 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0065F49A mov [ecx], edx
    CallAt(c, 0x0065C800, 0x0065F4A1);  // 0065F49C call 0x0065C800
    c.esp = c.esp + 0x4u;  // 0065F4A1 add esp, 0x04
loc_0065F4A4:
    c.ecx = R32(0x921F04u);  // 0065F4A4 mov ecx, [0x00921F04]
    if (uint32_t(R8(c.ecx + 0x9B0u)) == 0x1u) goto loc_0065F510;  // 0065F4B1 jz 0x0065F510
    if (uint32_t(R8(c.ecx + 0x848u)) == 0x1u) goto loc_0065F510;  // 0065F4BA jz 0x0065F510
    Push(c, c.ecx);  // 0065F4BC push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 0065F4BD mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 0065F4C0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0065F4C2 mov [esp+0x20], esp
    Push(c, 0x65CE10u);  // 0065F4C6 push 0x65CE10
    Push(c, c.ebp);  // 0065F4CB push ebp
    Push(c, c.ebp);  // 0065F4CC push ebp
    Push(c, c.ebp);  // 0065F4CD push ebp
    Push(c, c.ebp);  // 0065F4CE push ebp
    W32(c.eax, c.ecx);  // 0065F4CF mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0065F4D6);  // 0065F4D1 call 0x0011A910
    c.ecx = R32(0x921F04u);  // 0065F4D6 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065F4DC add esp, 0x18
    c.edx = c.esp + 0x1Cu;  // 0065F4DF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065F4E3 push edx
    c.ecx = c.ecx + 0x238u;  // 0065F4E4 add ecx, 0x238
    W32(c.esp + 0x20u, 0x3498D0u);  // 0065F4EA mov dword ptr [esp+0x20], 0x3498D0
    CallAt(c, 0x00461120, 0x0065F4F7);  // 0065F4F2 call 0x00461120
    c.ecx = R32(0x921F04u);  // 0065F4F7 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x948u);  // 0065F4FD mov ecx, [ecx+0x948]
    Push(c, c.eax);  // 0065F503 push eax
    Push(c, c.ecx);  // 0065F504 push ecx
    CallAt(c, R32(0x9225F0u), 0x0065F50B);  // 0065F505 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0065F50B add esp, 0x08
    c.edi = c.edi;  // 0065F50E mov edi, edi
loc_0065F510:
    c.ecx = R32(c.esp + 0x44u);  // 0065F510 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0065F514 pop edi
    W32(c.fs_base, c.ecx);  // 0065F515 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0065F51C pop esi
    c.ebp = Pop(c);  // 0065F51D pop ebp
    c.ebx = Pop(c);  // 0065F51E pop ebx
    c.esp = c.ebp;  // 0065F51F mov esp, ebp
    c.ebp = Pop(c);  // 0065F521 pop ebp
    return Ret(c);  // 0065F522 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00630C10) { decomp::BroLvl_pianlupo_Event2BombdropWave3(ctx); }
DECOMP_FUNC(00638A00) { decomp::BroLvl_pianlupo_VehicleThink(ctx); }
DECOMP_FUNC(0063E4C0) { decomp::Bro_pianlupo__event6_think(ctx); }
DECOMP_FUNC(00649760) { decomp::BroLvl_pianlupo_ConvoyArtillery(ctx); }
DECOMP_FUNC(006547C0) { decomp::BroLvl_pianlupo_Event6MoveIntoCaves(ctx); }
DECOMP_FUNC(0065D3E0) { decomp::LevelScript_pianlupo_InternalMain(ctx); }
