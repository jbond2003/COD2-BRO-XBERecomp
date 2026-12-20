// script / EILEDORF mission section, agent 2 round 38: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_eilendorf_TanksPassedCorner (0073E360): calls the script interface's Scr_EndOn, the script interface's GScr_GetVehicleNode ("targetname", "pgm15"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, Scr_HashName ("tanks_passed_corner"), the script interface's Scr_QueueNotify, the script interface's GScr_GetVehicleNode ("targetname", "pgm18"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's GScr_Vehicle_SetSpeed, Scr_WaitTill, the script interface's GScr_Vehicle_SetSpeed (notify hashes 0xFFFFFFFF, 0x41000000, 0x40C00000); sets to 1 the bytes +0x34, +0x970 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_TanksPassedCorner(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073E360 push 0xFFFFFFFF
    Push(c, 0x3655A0u);  // 0073E362 push 0x3655A0
    c.eax = R32(c.fs_base);  // 0073E367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073E36D push eax
    W32(c.fs_base, c.esp);  // 0073E36E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0073E375 sub esp, 0x14
    Push(c, c.esi);  // 0073E378 push esi
    c.esi = R32(c.esp + 0x28u);  // 0073E379 mov esi, [esp+0x28]
    Push(c, c.edi);  // 0073E37D push edi
    Push(c, 0x6730AE8u);  // 0073E37E push 0x6730AE8
    Push(c, c.esi);  // 0073E383 push esi
    CallAt(c, R32(0x922188u), 0x0073E38A);  // 0073E384 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0073E38A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0073E38D push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0073E392 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073E39B);  // 0073E396 call 0x0011EB50
    Push(c, 0x81E02Cu);  // 0073E39B push 0x81E02C
    c.ecx = c.esp + 0x30u;  // 0073E3A0 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0x0u);  // 0073E3A4 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x0073E3B1);  // 0073E3AC call 0x0011EB50
    Push(c, 0x0u);  // 0073E3B1 push 0x00
    Push(c, 0x0u);  // 0073E3B3 push 0x00
    c.eax = c.esp + 0x10u;  // 0073E3B5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0073E3B9 push eax
    c.ecx = c.esp + 0x38u;  // 0073E3BA lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0073E3BE push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0073E3BF mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x0073E3CA);  // 0073E3C4 call [0x009221D0]
    c.edx = c.esp + 0x24u;  // 0073E3CA lea edx, [esp+0x24]
    Push(c, c.edx);  // 0073E3CE push edx
    Push(c, c.esi);  // 0073E3CF push esi
    W32(c.esp + 0x2Cu, c.eax);  // 0073E3D0 mov [esp+0x2C], eax
    CallAt(c, R32(0x922888u), 0x0073E3DA);  // 0073E3D4 call [0x00922888]
    c.esp = c.esp + 0x18u;  // 0073E3DA add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 0073E3DD lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0073E3E1 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0073E3EB);  // 0073E3E6 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0073E3EB lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073E3EF mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E3FC);  // 0073E3F7 call 0x0011D640
    c.eax = 0x1EAC1477u;  // 0073E3FC mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0073E401 push eax
    Push(c, c.ecx);  // 0073E402 push ecx
    c.eax = c.esp;  // 0073E403 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0073E405 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0073E409 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0073E410);  // 0073E40B call 0x0011E570
    c.edi = R32(0x922030u);  // 0073E410 mov edi, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0073E416 add esp, 0x08
    if (c.edi != 0) {  // 0073E41B jz 0x0073E422
        c.edi = c.edi + 0x4u;  // 0073E41D add edi, 0x04
        goto loc_0073E424;  // 0073E420 jmp 0x0073E424
    }
    c.edi = 0u;  // 0073E422 xor edi, edi
loc_0073E424:
    c.eax = c.esp + 0x2Cu;  // 0073E424 lea eax, [esp+0x2C]
    Push(c, 0x81E018u);  // 0073E428 push 0x81E018
    Push(c, c.eax);  // 0073E42D push eax
    CallAt(c, 0x0011D890, 0x0073E433);  // 0073E42E call 0x0011D890
    c.eax = R32(c.eax);  // 0073E433 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0073E435 mov ecx, [edi]
    Push(c, c.eax);  // 0073E437 push eax
    Push(c, c.ecx);  // 0073E438 push ecx
    CallAt(c, R32(0x9221A4u), 0x0073E43F);  // 0073E439 call [0x009221A4]
    c.ecx = R32(0x922030u);  // 0073E43F mov ecx, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0073E445 add esp, 0x10
    W8(c.ecx + 0x970u, uint8_t(0x1u));  // 0073E448 mov byte ptr [ecx+0x970], 0x01
    Push(c, 0x82DDA8u);  // 0073E44F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0073E454 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0073E45D);  // 0073E458 call 0x0011EB50
    Push(c, 0x81E010u);  // 0073E45D push 0x81E010
    c.ecx = c.esp + 0x10u;  // 0073E462 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x2u);  // 0073E466 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x0073E473);  // 0073E46E call 0x0011EB50
    Push(c, 0x0u);  // 0073E473 push 0x00
    Push(c, 0x0u);  // 0073E475 push 0x00
    c.edx = c.esp + 0x18u;  // 0073E477 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0073E47B push edx
    c.eax = c.esp + 0x18u;  // 0073E47C lea eax, [esp+0x18]
    Push(c, c.eax);  // 0073E480 push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 0073E481 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x0073E48C);  // 0073E486 call [0x009221D0]
    c.ecx = c.esp + 0x28u;  // 0073E48C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0073E490 push ecx
    Push(c, c.esi);  // 0073E491 push esi
    W32(c.esp + 0x30u, c.eax);  // 0073E492 mov [esp+0x30], eax
    CallAt(c, R32(0x922888u), 0x0073E49C);  // 0073E496 call [0x00922888]
    c.esp = c.esp + 0x18u;  // 0073E49C add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0073E49F lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0073E4A3 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x0073E4AD);  // 0073E4A8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0073E4AD lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073E4B1 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E4BE);  // 0073E4B9 call 0x0011D640
    c.eax = 0x1EAC1477u;  // 0073E4BE mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0073E4C3 push eax
    Push(c, c.ecx);  // 0073E4C4 push ecx
    c.eax = c.esp;  // 0073E4C5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0073E4C7 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0073E4CB mov [eax], esi
    CallAt(c, 0x0011E570, 0x0073E4D2);  // 0073E4CD call 0x0011E570
    c.edx = R32(0x922030u);  // 0073E4D2 mov edx, [0x00922030]
    Push(c, 0x41000000u);  // 0073E4D8 push 0x41000000
    Push(c, 0x0u);  // 0073E4DD push 0x00
    Push(c, c.esi);  // 0073E4DF push esi
    W32(c.edx + 0x9B4u, 0x1u);  // 0073E4E0 mov dword ptr [edx+0x9B4], 0x01
    CallAt(c, R32(0x922890u), 0x0073E4F0);  // 0073E4EA call [0x00922890]
    c.eax = R32(0x922030u);  // 0073E4F0 mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0073E4F5 add esp, 0x14
    if (c.eax != 0) {  // 0073E4FA jz 0x0073E501
        c.ecx = c.eax + 0x4u;  // 0073E4FC lea ecx, [eax+0x04]
        goto loc_0073E503;  // 0073E4FF jmp 0x0073E503
    }
    c.ecx = 0u;  // 0073E501 xor ecx, ecx
loc_0073E503:
    c.eax = 0x8B33DE19u;  // 0073E503 mov eax, 0x8B33DE19
    Push(c, c.eax);  // 0073E508 push eax
    Push(c, c.ecx);  // 0073E509 push ecx
    c.ecx = R32(c.ecx);  // 0073E50A mov ecx, [ecx]
    c.eax = c.esp;  // 0073E50C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0073E50E mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0073E512 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073E519);  // 0073E514 call 0x0011E570
    Push(c, 0x40C00000u);  // 0073E519 push 0x40C00000
    Push(c, 0x41000000u);  // 0073E51E push 0x41000000
    Push(c, c.esi);  // 0073E523 push esi
    CallAt(c, R32(0x922890u), 0x0073E52A);  // 0073E524 call [0x00922890]
    c.ecx = R32(c.esp + 0x30u);  // 0073E52A mov ecx, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 0073E52E add esp, 0x14
    c.edi = Pop(c);  // 0073E531 pop edi
    W32(c.fs_base, c.ecx);  // 0073E532 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073E539 pop esi
    c.esp = c.esp + 0x20u;  // 0073E53A add esp, 0x20
    return Ret(c);  // 0073E53D ret
}

// BroLvl_eilendorf_SetupFv1Triggers (00740BC0): calls Scr_WaitOnObject, the script interface's GScr_GetEntArray ("setup_fv1"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("leaving_fv1_bunker"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("spawn_fv1_guys"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("post_fv1_branch"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("going_for_fv2"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("leaving_fv2"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("chk3"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_eilendorf_SetupFv1Triggers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00740BC0 push 0xFFFFFFFF
    Push(c, 0x36591Cu);  // 00740BC2 push 0x36591C
    c.eax = R32(c.fs_base);  // 00740BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00740BCD push eax
    W32(c.fs_base, c.esp);  // 00740BCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00740BD5 sub esp, 0x08
    c.eax = R32(0x922030u);  // 00740BD8 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x900u);  // 00740BDD mov ecx, [eax+0x900]
    Push(c, c.esi);  // 00740BE3 push esi
    Push(c, c.ecx);  // 00740BE4 push ecx
    CallAt(c, 0x0011E780, 0x00740BEA);  // 00740BE5 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00740BEA add esp, 0x04
    Push(c, 0x81E774u);  // 00740BED push 0x81E774
    c.ecx = c.esp + 0x8u;  // 00740BF2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740BFB);  // 00740BF6 call 0x0011EB50
    Push(c, 0x0u);  // 00740BFB push 0x00
    Push(c, 0x0u);  // 00740BFD push 0x00
    Push(c, 0x0u);  // 00740BFF push 0x00
    c.edx = c.esp + 0x10u;  // 00740C01 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740C05 push 0xD786B4C
    Push(c, c.edx);  // 00740C0A push edx
    W32(c.esp + 0x28u, 0x0u);  // 00740C0B mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00740C19);  // 00740C13 call [0x009221C4]
    Push(c, c.eax);  // 00740C19 push eax
    CallAt(c, R32(0x922540u), 0x00740C20);  // 00740C1A call [0x00922540]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00740C20 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00740C23 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740C26 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740C2A mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740C33);  // 00740C2E call 0x0011D640
    Push(c, 0x81E760u);  // 00740C33 push 0x81E760
    c.ecx = c.esp + 0x8u;  // 00740C38 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740C41);  // 00740C3C call 0x0011EB50
    Push(c, 0x0u);  // 00740C41 push 0x00
    Push(c, 0x0u);  // 00740C43 push 0x00
    Push(c, 0x0u);  // 00740C45 push 0x00
    c.eax = c.esp + 0x10u;  // 00740C47 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740C4B push 0xD786B4C
    Push(c, c.eax);  // 00740C50 push eax
    W32(c.esp + 0x28u, 0x1u);  // 00740C51 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x00740C5F);  // 00740C59 call [0x009221C4]
    Push(c, c.eax);  // 00740C5F push eax
    CallAt(c, R32(0x922540u), 0x00740C66);  // 00740C60 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740C66 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740C69 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740C6D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740C76);  // 00740C71 call 0x0011D640
    Push(c, 0x81E750u);  // 00740C76 push 0x81E750
    c.ecx = c.esp + 0x8u;  // 00740C7B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740C84);  // 00740C7F call 0x0011EB50
    Push(c, 0x0u);  // 00740C84 push 0x00
    Push(c, 0x0u);  // 00740C86 push 0x00
    Push(c, 0x0u);  // 00740C88 push 0x00
    c.ecx = c.esp + 0x10u;  // 00740C8A lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740C8E push 0xD786B4C
    Push(c, c.ecx);  // 00740C93 push ecx
    W32(c.esp + 0x28u, 0x2u);  // 00740C94 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x00740CA2);  // 00740C9C call [0x009221C4]
    Push(c, c.eax);  // 00740CA2 push eax
    CallAt(c, R32(0x922540u), 0x00740CA9);  // 00740CA3 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740CA9 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740CAC lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740CB0 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740CB9);  // 00740CB4 call 0x0011D640
    Push(c, 0x81E740u);  // 00740CB9 push 0x81E740
    c.ecx = c.esp + 0x8u;  // 00740CBE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740CC7);  // 00740CC2 call 0x0011EB50
    Push(c, 0x0u);  // 00740CC7 push 0x00
    Push(c, 0x0u);  // 00740CC9 push 0x00
    Push(c, 0x0u);  // 00740CCB push 0x00
    c.edx = c.esp + 0x10u;  // 00740CCD lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740CD1 push 0xD786B4C
    Push(c, c.edx);  // 00740CD6 push edx
    W32(c.esp + 0x28u, 0x3u);  // 00740CD7 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221C4u), 0x00740CE5);  // 00740CDF call [0x009221C4]
    Push(c, c.eax);  // 00740CE5 push eax
    CallAt(c, R32(0x922540u), 0x00740CEC);  // 00740CE6 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740CEC add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740CEF lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740CF3 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740CFC);  // 00740CF7 call 0x0011D640
    Push(c, 0x81E730u);  // 00740CFC push 0x81E730
    c.ecx = c.esp + 0x8u;  // 00740D01 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740D0A);  // 00740D05 call 0x0011EB50
    Push(c, 0x0u);  // 00740D0A push 0x00
    Push(c, 0x0u);  // 00740D0C push 0x00
    Push(c, 0x0u);  // 00740D0E push 0x00
    c.eax = c.esp + 0x10u;  // 00740D10 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740D14 push 0xD786B4C
    Push(c, c.eax);  // 00740D19 push eax
    W32(c.esp + 0x28u, 0x4u);  // 00740D1A mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x9221C4u), 0x00740D28);  // 00740D22 call [0x009221C4]
    Push(c, c.eax);  // 00740D28 push eax
    CallAt(c, R32(0x922540u), 0x00740D2F);  // 00740D29 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740D2F add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740D32 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740D36 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740D3F);  // 00740D3A call 0x0011D640
    Push(c, 0x81E724u);  // 00740D3F push 0x81E724
    c.ecx = c.esp + 0x8u;  // 00740D44 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740D4D);  // 00740D48 call 0x0011EB50
    Push(c, 0x0u);  // 00740D4D push 0x00
    Push(c, 0x0u);  // 00740D4F push 0x00
    Push(c, 0x0u);  // 00740D51 push 0x00
    c.ecx = c.esp + 0x10u;  // 00740D53 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740D57 push 0xD786B4C
    Push(c, c.ecx);  // 00740D5C push ecx
    W32(c.esp + 0x28u, 0x5u);  // 00740D5D mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x9221C4u), 0x00740D6B);  // 00740D65 call [0x009221C4]
    Push(c, c.eax);  // 00740D6B push eax
    CallAt(c, R32(0x922540u), 0x00740D72);  // 00740D6C call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740D72 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740D75 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740D79 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740D82);  // 00740D7D call 0x0011D640
    Push(c, 0x800E5Cu);  // 00740D82 push 0x800E5C
    c.ecx = c.esp + 0xCu;  // 00740D87 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00740D90);  // 00740D8B call 0x0011EB50
    Push(c, 0x0u);  // 00740D90 push 0x00
    Push(c, 0x0u);  // 00740D92 push 0x00
    Push(c, 0x0u);  // 00740D94 push 0x00
    c.edx = c.esp + 0x14u;  // 00740D96 lea edx, [esp+0x14]
    Push(c, 0xEE2890D4u);  // 00740D9A push 0xEE2890D4
    Push(c, c.edx);  // 00740D9F push edx
    W32(c.esp + 0x28u, 0x6u);  // 00740DA0 mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x9221C4u), 0x00740DAE);  // 00740DA8 call [0x009221C4]
    Push(c, c.eax);  // 00740DAE push eax
    CallAt(c, R32(0x922540u), 0x00740DB5);  // 00740DAF call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740DB5 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00740DB8 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 00740DBC mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740DC5);  // 00740DC0 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00740DC5 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00740DC9 pop esi
    W32(c.fs_base, c.ecx);  // 00740DCA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00740DD1 add esp, 0x14
    return Ret(c);  // 00740DD4 ret
}

// BroLvl_eiledorf_IsAlive_GetOrigin_default (007450E0): calls the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's Client_ViewKick, the script interface's GScr_ShellShock ("default"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000; threads of BroScr_ShellShockWait; in an SEH frame, its script strings released
void BroLvl_eiledorf_IsAlive_GetOrigin_default(X86Context& c) {
    c.eax = R32(c.fs_base);  // 007450E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007450E6 push 0xFFFFFFFF
    Push(c, 0x365F14u);  // 007450E8 push 0x365F14
    Push(c, c.eax);  // 007450ED push eax
    c.eax = R32(0x922044u);  // 007450EE mov eax, [0x00922044]
    W32(c.fs_base, c.esp);  // 007450F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 007450FA sub esp, 0x20
    Push(c, c.esi);  // 007450FD push esi
    Push(c, c.eax);  // 007450FE push eax
    CallAt(c, R32(0x922210u), 0x00745105);  // 007450FF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00745105 add esp, 0x04
    if (c.eax == 0) goto loc_007452B8;  // 0074510A jz 0x007452B8
    c.ecx = R32(0x922044u);  // 00745110 mov ecx, [0x00922044]
    Push(c, c.ecx);  // 00745116 push ecx
    c.edx = c.esp + 0x1Cu;  // 00745117 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0074511B push edx
    CallAt(c, R32(0x922B20u), 0x00745122);  // 0074511C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00745122 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00745124 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00745128 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0074512B mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0074512F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x14u;  // 00745132 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00745136 push ecx
    c.edx = c.esp + 0x44u;  // 00745137 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0074513B push edx
    W32(c.esp + 0x24u, c.eax);  // 0074513C mov [esp+0x24], eax
    CallAt(c, R32(0x922268u), 0x00745146);  // 00745140 call [0x00922268]
    c.eax = R32(c.esp + 0x54u);  // 00745146 mov eax, [esp+0x54]
    FstpF(c, c.esp + 0x14u);  // 0074514A fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0074514E mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00745152 mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00745156 movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0x10u;  // 0074515C add esp, 0x10
    W32(c.esp + 0x4u, c.ecx);  // 0074515F mov [esp+0x04], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x4u)) {  // 00745168 jbe 0x00745171
        c.eax = 0x1u;  // 0074516A mov eax, 0x01
        goto loc_00745173;  // 0074516F jmp 0x00745173
    }
    c.eax = 0u;  // 00745171 xor eax, eax
loc_00745173:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00745173 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0074517E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007452B8;  // 00745182 jnp 0x007452B8
    c.edx = R32(0x922044u);  // 00745188 mov edx, [0x00922044]
    Push(c, 0x0u);  // 0074518E push 0x00
    Push(c, c.edx);  // 00745190 push edx
    CallAt(c, R32(0x922820u), 0x00745197);  // 00745191 call [0x00922820]
    c.eax = R32(0x922044u);  // 00745197 mov eax, [0x00922044]
    Push(c, 0x0u);  // 0074519C push 0x00
    Push(c, c.eax);  // 0074519E push eax
    CallAt(c, R32(0x922824u), 0x007451A5);  // 0074519F call [0x00922824]
    c.ecx = R32(0x922044u);  // 007451A5 mov ecx, [0x00922044]
    Push(c, 0x1u);  // 007451AB push 0x01
    Push(c, c.ecx);  // 007451AD push ecx
    CallAt(c, R32(0x922828u), 0x007451B4);  // 007451AE call [0x00922828]
    Push(c, 0x3E19999Au);  // 007451B4 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x007451BE);  // 007451B9 call 0x0011E4F0
    c.edx = R32(c.esp + 0x50u);  // 007451BE mov edx, [esp+0x50]
    Push(c, c.edx);  // 007451C2 push edx
    c.eax = c.esp + 0x38u;  // 007451C3 lea eax, [esp+0x38]
    Push(c, c.eax);  // 007451C7 push eax
    CallAt(c, R32(0x922B20u), 0x007451CE);  // 007451C8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007451CE mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 007451D0 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 007451D4 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x30u;  // 007451D7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 007451DB push ecx
    W32(c.esp + 0x38u, c.edx);  // 007451DC mov [esp+0x38], edx
    c.edx = R32(0x922044u);  // 007451E0 mov edx, [0x00922044]
    c.eax = R32(c.eax + 0x8u);  // 007451E6 mov eax, [eax+0x08]
    Push(c, 0x7Fu);  // 007451E9 push 0x7F
    Push(c, c.edx);  // 007451EB push edx
    W32(c.esp + 0x44u, c.eax);  // 007451EC mov [esp+0x44], eax
    CallAt(c, R32(0x92262Cu), 0x007451F6);  // 007451F0 call [0x0092262C]
    c.esp = c.esp + 0x30u;  // 007451F6 add esp, 0x30
    Push(c, 0x831F70u);  // 007451F9 push 0x831F70
    c.ecx = c.esp + 0x8u;  // 007451FE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00745207);  // 00745202 call 0x0011EB50
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00745207 fild [esp+0x48]
    c.edx = R32(0x922044u);  // 0074520B mov edx, [0x00922044]
    c.ecx = c.esp + 0x4u;  // 00745211 lea ecx, [esp+0x04]
    FstpF(c, c.esp + 0x8u);  // 00745215 fstp [esp+0x08]
    c.eax = R32(c.esp + 0x8u);  // 00745219 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0074521D push eax
    Push(c, c.ecx);  // 0074521E push ecx
    Push(c, c.edx);  // 0074521F push edx
    W32(c.esp + 0x38u, 0x0u);  // 00745220 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922624u), 0x0074522E);  // 00745228 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 0074522E add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00745231 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00745235 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00745242);  // 0074523D call 0x0011D640
    c.eax = R32(0x922030u);  // 00745242 mov eax, [0x00922030]
    if (c.eax != 0) {  // 00745249 jz 0x00745250
        c.eax = c.eax + 0x4u;  // 0074524B add eax, 0x04
        goto loc_00745252;  // 0074524E jmp 0x00745252
    }
    c.eax = 0u;  // 00745250 xor eax, eax
loc_00745252:
    c.esi = R32(c.eax);  // 00745252 mov esi, [eax]
    Push(c, 0x10u);  // 00745254 push 0x10
    CallAt(c, R32(0x922928u), 0x0074525C);  // 00745256 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074525C add esp, 0x04
    if (c.eax != 0) {  // 00745261 jz 0x0074527C
        c.ecx = R32(c.esp + 0x48u);  // 00745263 mov ecx, [esp+0x48]
        W32(c.eax, 0x7F4A1Cu);  // 00745267 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x133DB0u);  // 0074526D mov dword ptr [eax+0x04], 0x133DB0
        W32(c.eax + 0x8u, c.esi);  // 00745274 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00745277 mov [eax+0x0C], ecx
        goto loc_0074527E;  // 0074527A jmp 0x0074527E
    }
    c.eax = 0u;  // 0074527C xor eax, eax
loc_0074527E:
    Push(c, 0x0u);  // 0074527E push 0x00
    Push(c, c.eax);  // 00745280 push eax
    Push(c, c.esi);  // 00745281 push esi
    Push(c, 0x0u);  // 00745282 push 0x00
    Push(c, 0x0u);  // 00745284 push 0x00
    Push(c, 0x0u);  // 00745286 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074528E);  // 00745288 call [0x0092216C]
    Push(c, 0x3FC00000u);  // 0074528E push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00745298);  // 00745293 call 0x0011E4F0
    c.edx = R32(0x922044u);  // 00745298 mov edx, [0x00922044]
    Push(c, 0x1u);  // 0074529E push 0x01
    Push(c, c.edx);  // 007452A0 push edx
    CallAt(c, R32(0x922820u), 0x007452A7);  // 007452A1 call [0x00922820]
    c.eax = R32(0x922044u);  // 007452A7 mov eax, [0x00922044]
    Push(c, 0x1u);  // 007452AC push 0x01
    Push(c, c.eax);  // 007452AE push eax
    CallAt(c, R32(0x922824u), 0x007452B5);  // 007452AF call [0x00922824]
    c.esp = c.esp + 0x2Cu;  // 007452B5 add esp, 0x2C
loc_007452B8:
    c.ecx = R32(c.esp + 0x24u);  // 007452B8 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 007452BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007452C3 pop esi
    c.esp = c.esp + 0x2Cu;  // 007452C4 add esp, 0x2C
    return Ret(c);  // 007452C7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073E360) { decomp::BroLvl_eilendorf_TanksPassedCorner(ctx); }
DECOMP_FUNC(00740BC0) { decomp::BroLvl_eilendorf_SetupFv1Triggers(ctx); }
DECOMP_FUNC(007450E0) { decomp::BroLvl_eiledorf_IsAlive_GetOrigin_default(ctx); }
