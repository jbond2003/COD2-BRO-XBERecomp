// script / MONS1 mission section, agent 2 round 45: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_SetupJeepDrones (007073E0): calls Scr_WaitFrames, BroLvl_mons1_JeepArrayKeys ("jeep"), the script interface's GScr_GetEntArray ("jeep1_driver"), the script interface's GScr_GetEntArray ("drone_jeep1_passenger"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("jeep1_front_passenger"), the script interface's ScrEnt_SetAnimname ("jeep1_front_passenger"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("jeep1_gunner"), ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_GetEntArray ("jeep2_driver"), the script interface's GScr_GetEntArray ("jeep2_passenger"), ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_GetEntArray ("drone_jeep3_driver"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_SetTargetname ("drone_jeep3_driver"), the script interface's ScrEnt_SetAnimname ("drone_jeep3_driver"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8 ("jeep4_driver"), ScriptKeyTable_GetString, the script interface's GScr_GetEntArray ("jeep3_passenger"), ScrIface_Jump9E8 ("jeep4_passenger"), ScriptKeyTable_GetString, the script interface's GScr_GetEntArray ("drone_jeep3_gunner"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_SetTargetname ("kozwalski"), the script interface's ScrEnt_SetAnimname ("kowalski"), the script interface's GScr_GetEntArray ("drone_jeep4_driver"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("drone_jeep4_driver"), the script interface's ScrEnt_SetAnimname ("drone_jeep4_driver"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("drone_jeep4_passenger"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("drone_jeep4_passenger"), the script interface's ScrEnt_SetAnimname ("drone_jeep4_passenger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("jeep4_passenger"), the script interface's GScr_GetEntArray ("drone_jeep4_gunner"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("drone_jeep4_gunner"), the script interface's ScrEnt_SetAnimname ("drone_jeep4_gunner"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("jeep4_gunner"), ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize; threads of BroLvl_mons1_CheckpointRail; in an SEH frame, its script strings released
void BroLvl_mons1_SetupJeepDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007073E0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x922EC0u);  // 007073E6 mov ecx, [0x00922EC0]
    Push(c, 0xFFFFFFFFu);  // 007073EC push 0xFFFFFFFF
    Push(c, 0x362944u);  // 007073EE push 0x362944
    Push(c, c.eax);  // 007073F3 push eax
    c.eax = R32(0x921FDCu);  // 007073F4 mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 007073F9 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x874u);  // 00707400 mov eax, [eax+0x874]
    c.esp = c.esp - 0x20u;  // 00707406 sub esp, 0x20
    ua = c.eax; ub = c.ecx;
    Push(c, c.ebx);  // 0070740B push ebx
    Push(c, c.ebp);  // 0070740C push ebp
    Push(c, c.esi);  // 0070740D push esi
    Push(c, c.edi);  // 0070740E push edi
    if (ua != ub) goto loc_00707431;  // 0070740F jnz 0x00707431
loc_00707411:
    Push(c, 0x0u);  // 00707411 push 0x00
    CallAt(c, 0x0011E540, 0x00707418);  // 00707413 call 0x0011E540
    c.ecx = R32(0x921FDCu);  // 00707418 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x874u);  // 0070741E mov eax, [ecx+0x874]
    c.ecx = R32(0x922EC0u);  // 00707424 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 0070742A add esp, 0x04
    if (c.eax == c.ecx) goto loc_00707411;  // 0070742F jz 0x00707411
loc_00707431:
    Push(c, c.ecx);  // 00707431 push ecx
    c.ecx = c.esp;  // 00707432 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707434 mov [esp+0x18], esp
    Push(c, 0x7F82A4u);  // 00707438 push 0x7F82A4
    CallAt(c, 0x0011EB50, 0x00707442);  // 0070743D call 0x0011EB50
    CallAt(c, 0x006E6320, 0x00707447);  // 00707442 call 0x006E6320
    c.esp = c.esp + 0x4u;  // 00707447 add esp, 0x04
    Push(c, 0x81A9ECu);  // 0070744A push 0x81A9EC
    c.ecx = c.esp + 0x14u;  // 0070744F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707458);  // 00707453 call 0x0011EB50
    Push(c, 0x0u);  // 00707458 push 0x00
    Push(c, 0x0u);  // 0070745A push 0x00
    Push(c, 0x0u);  // 0070745C push 0x00
    c.edx = c.esp + 0x1Cu;  // 0070745E lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00707462 push 0xD786B4C
    Push(c, c.edx);  // 00707467 push edx
    W32(c.esp + 0x4Cu, 0x0u);  // 00707468 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00707476);  // 00707470 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00707476 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00707479 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0070747C lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00707480 mov ebx, eax
    W32(c.esp + 0x38u, c.esi);  // 00707482 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0070748B);  // 00707486 call 0x0011D640
    Push(c, 0x81C42Cu);  // 0070748B push 0x81C42C
    c.ecx = c.esp + 0x14u;  // 00707490 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707499);  // 00707494 call 0x0011EB50
    Push(c, 0x0u);  // 00707499 push 0x00
    Push(c, 0x0u);  // 0070749B push 0x00
    Push(c, 0x0u);  // 0070749D push 0x00
    c.eax = c.esp + 0x1Cu;  // 0070749F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007074A3 push 0xD786B4C
    Push(c, c.eax);  // 007074A8 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 007074A9 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x007074B7);  // 007074B1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007074B7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007074BA lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 007074BE mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 007074C0 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x007074C9);  // 007074C4 call 0x0011D640
    Push(c, 0x83AB98u);  // 007074C9 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 007074CE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007074D7);  // 007074D2 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 007074D7 lea ecx, [esp+0x24]
    Push(c, c.ebp);  // 007074DB push ebp
    Push(c, c.ecx);  // 007074DC push ecx
    W32(c.esp + 0x40u, 0x2u);  // 007074DD mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x922B20u), 0x007074EB);  // 007074E5 call [0x00922B20]
    c.edx = R32(c.eax);  // 007074EB mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 007074ED mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 007074F1 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 007074F4 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 007074F8 mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 007074FB mov eax, [0x00921FDC]
    W32(c.esp + 0x28u, c.edx);  // 00707500 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x940u);  // 00707504 mov eax, [eax+0x940]
    Push(c, c.eax);  // 0070750A push eax
    c.ecx = c.esp + 0x24u;  // 0070750B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0070750F push ecx
    c.edx = c.esp + 0x20u;  // 00707510 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00707514 push edx
    CallAt(c, R32(0x9222F0u), 0x0070751B);  // 00707515 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0070751B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0070751E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00707522 mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 00707524 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0070752D);  // 00707528 call 0x0011D640
    Push(c, 0x81BE44u);  // 0070752D push 0x81BE44
    c.ecx = c.esp + 0x14u;  // 00707532 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0070753B);  // 00707536 call 0x0011EB50
    Push(c, c.ecx);  // 0070753B push ecx
    c.eax = c.esp + 0x14u;  // 0070753C lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00707540 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707542 mov [esp+0x18], esp
    Push(c, c.eax);  // 00707546 push eax
    W32(c.esp + 0x40u, 0x3u);  // 00707547 mov dword ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D5E0, 0x00707554);  // 0070754F call 0x0011D5E0
    Push(c, c.edi);  // 00707554 push edi
    CallAt(c, R32(0x922B54u), 0x0070755B);  // 00707555 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0070755B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0070755E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707562 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0070756B);  // 00707566 call 0x0011D640
    Push(c, 0x81BE44u);  // 0070756B push 0x81BE44
    c.ecx = c.esp + 0x14u;  // 00707570 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707579);  // 00707574 call 0x0011EB50
    Push(c, c.ecx);  // 00707579 push ecx
    c.edx = c.esp + 0x14u;  // 0070757A lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0070757E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707580 mov [esp+0x18], esp
    Push(c, c.edx);  // 00707584 push edx
    W32(c.esp + 0x40u, 0x4u);  // 00707585 mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D5E0, 0x00707592);  // 0070758D call 0x0011D5E0
    Push(c, c.edi);  // 00707592 push edi
    CallAt(c, R32(0x922C44u), 0x00707599);  // 00707593 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00707599 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0070759C lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 007075A0 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x007075A9);  // 007075A4 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 007075A9 mov eax, [0x00921FDC]
    c.ecx = c.esp + 0x24u;  // 007075AE lea ecx, [esp+0x24]
    Push(c, c.ebp);  // 007075B2 push ebp
    Push(c, c.ecx);  // 007075B3 push ecx
    W32(c.eax + 0xA90u, c.edi);  // 007075B4 mov [eax+0xA90], edi
    CallAt(c, R32(0x922BA0u), 0x007075C0);  // 007075BA call [0x00922BA0]
    Push(c, c.ecx);  // 007075C0 push ecx
    c.ecx = R32(c.eax);  // 007075C1 mov ecx, [eax]
    c.edx = c.esp;  // 007075C3 mov edx, esp
    W32(c.edx, c.ecx);  // 007075C5 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 007075C7 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007075CA mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 007075CD mov [edx+0x04], ecx
    Push(c, c.edi);  // 007075D0 push edi
    W32(c.edx + 0x8u, c.eax);  // 007075D1 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x007075DA);  // 007075D4 call [0x00922BA4]
    Push(c, 0x10u);  // 007075DA push 0x10
    CallAt(c, R32(0x922928u), 0x007075E2);  // 007075DC call [0x00922928]
    c.esp = c.esp + 0x14u;  // 007075E2 add esp, 0x14
    if (c.eax != 0) {  // 007075E7 jz 0x007075FF
        W32(c.eax, 0x7F4ADCu);  // 007075E9 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x706C40u);  // 007075EF mov dword ptr [eax+0x04], 0x706C40
        W32(c.eax + 0x8u, c.edi);  // 007075F6 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 007075F9 mov byte ptr [eax+0x0C], 0x00
        goto loc_00707601;  // 007075FD jmp 0x00707601
    }
    c.eax = 0u;  // 007075FF xor eax, eax
loc_00707601:
    Push(c, 0x0u);  // 00707601 push 0x00
    Push(c, c.eax);  // 00707603 push eax
    Push(c, c.edi);  // 00707604 push edi
    Push(c, 0x0u);  // 00707605 push 0x00
    Push(c, 0x0u);  // 00707607 push 0x00
    Push(c, 0x0u);  // 00707609 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00707611);  // 0070760B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00707611 add esp, 0x18
    Push(c, 0x81A9C4u);  // 00707614 push 0x81A9C4
    c.ecx = c.esp + 0x14u;  // 00707619 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707622);  // 0070761D call 0x0011EB50
    Push(c, 0x0u);  // 00707622 push 0x00
    Push(c, 0x0u);  // 00707624 push 0x00
    Push(c, 0x0u);  // 00707626 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00707628 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0070762C push 0xD786B4C
    Push(c, c.ecx);  // 00707631 push ecx
    W32(c.esp + 0x4Cu, 0x5u);  // 00707632 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221C4u), 0x00707640);  // 0070763A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00707640 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707643 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00707647 mov [esp+0x14], eax
    W32(c.esp + 0x38u, c.esi);  // 0070764B mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707654);  // 0070764F call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00707654 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 0070765A mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 00707660 push eax
    CallAt(c, 0x0011DB20, 0x00707666);  // 00707661 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00707666 add esp, 0x04
    if (c.eax == 0) {  // 0070766B jnz 0x00707672
        c.eax = 0x922E94u;  // 0070766D mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00707672 push 0x2D315AF3
    c.ecx = c.eax;  // 00707677 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0070767E);  // 00707679 call 0x0045CD50
    c.ebp = c.eax;  // 0070767E mov ebp, eax
    c.eax = R32(c.ebp + 0x8u);  // 00707680 mov eax, [ebp+0x08]
    if (int32_t(c.eax) == 0) {  // 00707685 jnbe 0x00707692
        Push(c, 0x4u);  // 00707687 push 0x04
        Push(c, 0x1u);  // 00707689 push 0x01
        c.ecx = c.ebp;  // 0070768B mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00707692);  // 0070768D call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 00707692 mov ebp, [ebp]
    W32(c.ebp, c.ebx);  // 00707695 mov [ebp], ebx
    c.eax = R32(0x921FDCu);  // 00707698 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 0070769D mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 007076A3 push eax
    CallAt(c, 0x0011DB20, 0x007076A9);  // 007076A4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007076A9 add esp, 0x04
    if (c.eax == 0) {  // 007076AE jnz 0x007076B5
        c.eax = 0x922E94u;  // 007076B0 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007076B5 push 0x2D315AF3
    c.ecx = c.eax;  // 007076BA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007076C1);  // 007076BC call 0x0045CD50
    c.ebp = c.eax;  // 007076C1 mov ebp, eax
    if (R32(c.ebp + 0x8u) <= 0x1u) {  // 007076C7 jnbe 0x007076D4
        Push(c, 0x5u);  // 007076C9 push 0x05
        Push(c, 0x2u);  // 007076CB push 0x02
        c.ecx = c.ebp;  // 007076CD mov ecx, ebp
        CallAt(c, 0x00015A90, 0x007076D4);  // 007076CF call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 007076D4 mov eax, [ebp]
    c.eax = c.eax + 0x4u;  // 007076D7 add eax, 0x04
    W32(c.eax, c.edi);  // 007076DA mov [eax], edi
    c.ecx = R32(0x921FDCu);  // 007076DC mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 007076E2 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 007076E8 push eax
    CallAt(c, 0x0011DB20, 0x007076EE);  // 007076E9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007076EE add esp, 0x04
    if (c.eax == 0) {  // 007076F3 jnz 0x007076FA
        c.eax = 0x922E94u;  // 007076F5 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007076FA push 0x2D315AF3
    c.ecx = c.eax;  // 007076FF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00707706);  // 00707701 call 0x0045CD50
    c.edi = c.eax;  // 00707706 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x2u) {  // 0070770C jnbe 0x00707719
        Push(c, 0x6u);  // 0070770E push 0x06
        Push(c, 0x3u);  // 00707710 push 0x03
        c.ecx = c.edi;  // 00707712 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00707719);  // 00707714 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00707719 mov eax, [edi]
    c.edx = R32(c.esp + 0x14u);  // 0070771B mov edx, [esp+0x14]
    c.eax = c.eax + 0x8u;  // 0070771F add eax, 0x08
    Push(c, 0x81AA18u);  // 00707722 push 0x81AA18
    c.ecx = c.esp + 0x14u;  // 00707727 lea ecx, [esp+0x14]
    W32(c.eax, c.edx);  // 0070772B mov [eax], edx
    CallAt(c, 0x0011EB50, 0x00707732);  // 0070772D call 0x0011EB50
    Push(c, 0x0u);  // 00707732 push 0x00
    Push(c, 0x0u);  // 00707734 push 0x00
    Push(c, 0x0u);  // 00707736 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00707738 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0070773C push 0xD786B4C
    Push(c, c.eax);  // 00707741 push eax
    W32(c.esp + 0x4Cu, 0x6u);  // 00707742 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x9221C4u), 0x00707750);  // 0070774A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00707750 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707753 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00707757 mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 00707759 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707762);  // 0070775D call 0x0011D640
    Push(c, 0x81A9DCu);  // 00707762 push 0x81A9DC
    c.ecx = c.esp + 0x14u;  // 00707767 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707770);  // 0070776B call 0x0011EB50
    Push(c, 0x0u);  // 00707770 push 0x00
    Push(c, 0x0u);  // 00707772 push 0x00
    Push(c, 0x0u);  // 00707774 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00707776 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0070777A push 0xD786B4C
    Push(c, c.ecx);  // 0070777F push ecx
    W32(c.esp + 0x4Cu, 0x7u);  // 00707780 mov dword ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x9221C4u), 0x0070778E);  // 00707788 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0070778E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707791 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00707795 mov ebx, eax
    W32(c.esp + 0x38u, c.esi);  // 00707797 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x007077A0);  // 0070779B call 0x0011D640
    c.edx = R32(0x921FDCu);  // 007077A0 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 007077A6 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 007077AC push eax
    CallAt(c, 0x0011DB20, 0x007077B2);  // 007077AD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007077B2 add esp, 0x04
    if (c.eax == 0) {  // 007077B7 jnz 0x007077BE
        c.eax = 0x922E94u;  // 007077B9 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007077BE push 0x2D315AF3
    c.ecx = c.eax;  // 007077C3 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007077CA);  // 007077C5 call 0x0045CD50
    c.edi = c.eax;  // 007077CA mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007077CC mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 007077D1 jnbe 0x007077DE
        Push(c, 0x4u);  // 007077D3 push 0x04
        Push(c, 0x1u);  // 007077D5 push 0x01
        c.ecx = c.edi;  // 007077D7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x007077DE);  // 007077D9 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 007077DE mov edi, [edi]
    W32(c.edi, c.ebp);  // 007077E0 mov [edi], ebp
    c.eax = R32(0x921FDCu);  // 007077E2 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 007077E7 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 007077ED push eax
    CallAt(c, 0x0011DB20, 0x007077F3);  // 007077EE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007077F3 add esp, 0x04
    if (c.eax == 0) {  // 007077F8 jnz 0x007077FF
        c.eax = 0x922E94u;  // 007077FA mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007077FF push 0x2D315AF3
    c.ecx = c.eax;  // 00707804 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0070780B);  // 00707806 call 0x0045CD50
    c.edi = c.eax;  // 0070780B mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x1u) {  // 00707811 jnbe 0x0070781E
        Push(c, 0x5u);  // 00707813 push 0x05
        Push(c, 0x2u);  // 00707815 push 0x02
        c.ecx = c.edi;  // 00707817 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0070781E);  // 00707819 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0070781E mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 00707820 add eax, 0x04
    Push(c, 0x81C418u);  // 00707823 push 0x81C418
    c.ecx = c.esp + 0x14u;  // 00707828 lea ecx, [esp+0x14]
    W32(c.eax, c.ebx);  // 0070782C mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x00707833);  // 0070782E call 0x0011EB50
    Push(c, 0x0u);  // 00707833 push 0x00
    Push(c, 0x0u);  // 00707835 push 0x00
    Push(c, 0x0u);  // 00707837 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00707839 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0070783D push 0xD786B4C
    Push(c, c.ecx);  // 00707842 push ecx
    W32(c.esp + 0x4Cu, 0x8u);  // 00707843 mov dword ptr [esp+0x4C], 0x08
    CallAt(c, R32(0x9221C4u), 0x00707851);  // 0070784B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00707851 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707854 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00707858 mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 0070785A mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707863);  // 0070785E call 0x0011D640
    Push(c, 0x83AB98u);  // 00707863 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00707868 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707871);  // 0070786C call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00707871 lea edx, [esp+0x24]
    Push(c, c.ebp);  // 00707875 push ebp
    Push(c, c.edx);  // 00707876 push edx
    W32(c.esp + 0x40u, 0x9u);  // 00707877 mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x922B20u), 0x00707885);  // 0070787F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00707885 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00707887 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0070788B mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0070788E mov ecx, [0x00921FDC]
    W32(c.esp + 0x24u, c.edx);  // 00707894 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00707898 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 0070789B mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x940u);  // 0070789F mov eax, [ecx+0x940]
    Push(c, c.eax);  // 007078A5 push eax
    c.edx = c.esp + 0x24u;  // 007078A6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007078AA push edx
    c.eax = c.esp + 0x20u;  // 007078AB lea eax, [esp+0x20]
    Push(c, c.eax);  // 007078AF push eax
    CallAt(c, R32(0x9222F0u), 0x007078B6);  // 007078B0 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 007078B6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007078B9 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 007078BD mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 007078BF mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x007078C8);  // 007078C3 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 007078C8 lea ecx, [esp+0x24]
    Push(c, c.ebp);  // 007078CC push ebp
    Push(c, c.ecx);  // 007078CD push ecx
    CallAt(c, R32(0x922BA0u), 0x007078D4);  // 007078CE call [0x00922BA0]
    Push(c, c.ecx);  // 007078D4 push ecx
    c.ecx = R32(c.eax);  // 007078D5 mov ecx, [eax]
    c.edx = c.esp;  // 007078D7 mov edx, esp
    W32(c.edx, c.ecx);  // 007078D9 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 007078DB mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007078DE mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 007078E1 mov [edx+0x04], ecx
    Push(c, c.edi);  // 007078E4 push edi
    W32(c.edx + 0x8u, c.eax);  // 007078E5 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x007078EE);  // 007078E8 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 007078EE add esp, 0x10
    Push(c, 0x81C418u);  // 007078F1 push 0x81C418
    c.ecx = c.esp + 0x14u;  // 007078F6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007078FF);  // 007078FA call 0x0011EB50
    Push(c, c.ecx);  // 007078FF push ecx
    c.edx = c.esp + 0x14u;  // 00707900 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00707904 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707906 mov [esp+0x18], esp
    Push(c, c.edx);  // 0070790A push edx
    W32(c.esp + 0x40u, 0xAu);  // 0070790B mov dword ptr [esp+0x40], 0x0A
    CallAt(c, 0x0011D5E0, 0x00707918);  // 00707913 call 0x0011D5E0
    Push(c, c.edi);  // 00707918 push edi
    CallAt(c, R32(0x922B54u), 0x0070791F);  // 00707919 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0070791F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707922 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707926 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0070792F);  // 0070792A call 0x0011D640
    Push(c, 0x81C418u);  // 0070792F push 0x81C418
    c.ecx = c.esp + 0x14u;  // 00707934 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0070793D);  // 00707938 call 0x0011EB50
    Push(c, c.ecx);  // 0070793D push ecx
    c.eax = c.esp + 0x14u;  // 0070793E lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00707942 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707944 mov [esp+0x18], esp
    Push(c, c.eax);  // 00707948 push eax
    W32(c.esp + 0x40u, 0xBu);  // 00707949 mov dword ptr [esp+0x40], 0x0B
    CallAt(c, 0x0011D5E0, 0x00707956);  // 00707951 call 0x0011D5E0
    Push(c, c.edi);  // 00707956 push edi
    CallAt(c, R32(0x922C44u), 0x0070795D);  // 00707957 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0070795D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707960 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707964 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0070796D);  // 00707968 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0070796D mov ecx, [0x00921FDC]
    Push(c, 0x10u);  // 00707973 push 0x10
    W32(c.ecx + 0x9B8u, c.edi);  // 00707975 mov [ecx+0x9B8], edi
    CallAt(c, R32(0x922928u), 0x00707981);  // 0070797B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00707981 add esp, 0x04
    if (c.eax != 0) {  // 00707986 jz 0x0070799E
        W32(c.eax, 0x7F4ADCu);  // 00707988 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x706C40u);  // 0070798E mov dword ptr [eax+0x04], 0x706C40
        W32(c.eax + 0x8u, c.edi);  // 00707995 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00707998 mov byte ptr [eax+0x0C], 0x00
        goto loc_007079A0;  // 0070799C jmp 0x007079A0
    }
    c.eax = 0u;  // 0070799E xor eax, eax
loc_007079A0:
    Push(c, 0x0u);  // 007079A0 push 0x00
    Push(c, c.eax);  // 007079A2 push eax
    Push(c, c.edi);  // 007079A3 push edi
    Push(c, 0x0u);  // 007079A4 push 0x00
    Push(c, 0x0u);  // 007079A6 push 0x00
    Push(c, 0x0u);  // 007079A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007079B0);  // 007079AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007079B0 add esp, 0x18
    Push(c, 0x81C408u);  // 007079B3 push 0x81C408
    Push(c, c.edi);  // 007079B8 push edi
    CallAt(c, 0x0011DB20, 0x007079BE);  // 007079B9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007079BE add esp, 0x04
    if (c.eax == 0) {  // 007079C3 jnz 0x007079CA
        c.eax = 0x922E94u;  // 007079C5 mov eax, 0x922E94
    }
    Push(c, 0x6DCBAFF1u);  // 007079CA push 0x6DCBAFF1
    c.ecx = c.eax;  // 007079CF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007079D6);  // 007079D1 call 0x00458DA0
    c.ecx = c.eax;  // 007079D6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007079DD);  // 007079D8 call 0x0011DD20
    Push(c, 0x81A9ACu);  // 007079DD push 0x81A9AC
    c.ecx = c.esp + 0x14u;  // 007079E2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007079EB);  // 007079E6 call 0x0011EB50
    Push(c, 0x0u);  // 007079EB push 0x00
    Push(c, 0x0u);  // 007079ED push 0x00
    Push(c, 0x0u);  // 007079EF push 0x00
    c.edx = c.esp + 0x1Cu;  // 007079F1 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007079F5 push 0xD786B4C
    Push(c, c.edx);  // 007079FA push edx
    W32(c.esp + 0x4Cu, 0xCu);  // 007079FB mov dword ptr [esp+0x4C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00707A09);  // 00707A03 call [0x009221C4]
    c.ebx = c.eax;  // 00707A09 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00707A0B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707A0E lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.ebx);  // 00707A12 mov [esp+0x14], ebx
    W32(c.esp + 0x38u, c.esi);  // 00707A16 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707A1F);  // 00707A1A call 0x0011D640
    Push(c, 0x81C3F8u);  // 00707A1F push 0x81C3F8
    Push(c, c.ebx);  // 00707A24 push ebx
    CallAt(c, 0x0011DB20, 0x00707A2A);  // 00707A25 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00707A2A add esp, 0x04
    if (c.eax == 0) {  // 00707A2F jnz 0x00707A36
        c.eax = 0x922E94u;  // 00707A31 mov eax, 0x922E94
    }
    Push(c, 0x6DCBAFF1u);  // 00707A36 push 0x6DCBAFF1
    c.ecx = c.eax;  // 00707A3B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00707A42);  // 00707A3D call 0x00458DA0
    c.ecx = c.eax;  // 00707A42 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00707A49);  // 00707A44 call 0x0011DD20
    Push(c, 0x81C3E4u);  // 00707A49 push 0x81C3E4
    c.ecx = c.esp + 0x14u;  // 00707A4E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707A57);  // 00707A52 call 0x0011EB50
    Push(c, 0x0u);  // 00707A57 push 0x00
    Push(c, 0x0u);  // 00707A59 push 0x00
    Push(c, 0x0u);  // 00707A5B push 0x00
    c.eax = c.esp + 0x1Cu;  // 00707A5D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00707A61 push 0xD786B4C
    Push(c, c.eax);  // 00707A66 push eax
    W32(c.esp + 0x4Cu, 0xDu);  // 00707A67 mov dword ptr [esp+0x4C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00707A75);  // 00707A6F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00707A75 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707A78 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00707A7C mov ebx, eax
    W32(c.esp + 0x38u, c.esi);  // 00707A7E mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707A87);  // 00707A82 call 0x0011D640
    Push(c, 0x83AB98u);  // 00707A87 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00707A8C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707A95);  // 00707A90 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 00707A95 lea ecx, [esp+0x24]
    Push(c, c.ebx);  // 00707A99 push ebx
    Push(c, c.ecx);  // 00707A9A push ecx
    W32(c.esp + 0x40u, 0xEu);  // 00707A9B mov dword ptr [esp+0x40], 0x0E
    CallAt(c, R32(0x922B20u), 0x00707AA9);  // 00707AA3 call [0x00922B20]
    c.edx = R32(c.eax);  // 00707AA9 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00707AAB mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00707AAF mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00707AB2 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00707AB6 mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 00707AB9 mov eax, [0x00921FDC]
    W32(c.esp + 0x28u, c.edx);  // 00707ABE mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x940u);  // 00707AC2 mov eax, [eax+0x940]
    Push(c, c.eax);  // 00707AC8 push eax
    c.ecx = c.esp + 0x24u;  // 00707AC9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00707ACD push ecx
    c.edx = c.esp + 0x20u;  // 00707ACE lea edx, [esp+0x20]
    Push(c, c.edx);  // 00707AD2 push edx
    CallAt(c, R32(0x9222F0u), 0x00707AD9);  // 00707AD3 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00707AD9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707ADC lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00707AE0 mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 00707AE2 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707AEB);  // 00707AE6 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 00707AEB lea eax, [esp+0x24]
    Push(c, c.ebx);  // 00707AEF push ebx
    Push(c, c.eax);  // 00707AF0 push eax
    CallAt(c, R32(0x922BA0u), 0x00707AF7);  // 00707AF1 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00707AF7 mov edx, [eax]
    Push(c, c.ecx);  // 00707AF9 push ecx
    c.ecx = c.esp;  // 00707AFA mov ecx, esp
    W32(c.ecx, c.edx);  // 00707AFC mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00707AFE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00707B01 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00707B04 mov [ecx+0x04], edx
    Push(c, c.ebp);  // 00707B07 push ebp
    W32(c.ecx + 0x8u, c.eax);  // 00707B08 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00707B11);  // 00707B0B call [0x00922BA4]
    Push(c, 0x10u);  // 00707B11 push 0x10
    CallAt(c, R32(0x922928u), 0x00707B19);  // 00707B13 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00707B19 add esp, 0x14
    if (c.eax != 0) {  // 00707B1E jz 0x00707B36
        W32(c.eax, 0x7F4ADCu);  // 00707B20 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x706C40u);  // 00707B26 mov dword ptr [eax+0x04], 0x706C40
        W32(c.eax + 0x8u, c.ebp);  // 00707B2D mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00707B30 mov byte ptr [eax+0x0C], 0x00
        goto loc_00707B38;  // 00707B34 jmp 0x00707B38
    }
    c.eax = 0u;  // 00707B36 xor eax, eax
loc_00707B38:
    Push(c, 0x0u);  // 00707B38 push 0x00
    Push(c, c.eax);  // 00707B3A push eax
    Push(c, c.ebp);  // 00707B3B push ebp
    Push(c, 0x0u);  // 00707B3C push 0x00
    Push(c, 0x0u);  // 00707B3E push 0x00
    Push(c, 0x0u);  // 00707B40 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00707B48);  // 00707B42 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 00707B48 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x88Cu);  // 00707B4E mov eax, [ecx+0x88C]
    Push(c, c.eax);  // 00707B54 push eax
    CallAt(c, 0x0011DB20, 0x00707B5A);  // 00707B55 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 00707B5A add esp, 0x1C
    if (c.eax == 0) {  // 00707B5F jnz 0x00707B66
        c.eax = 0x922E94u;  // 00707B61 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00707B66 push 0x2D315AF3
    c.ecx = c.eax;  // 00707B6B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00707B72);  // 00707B6D call 0x0045CD50
    c.ebx = c.eax;  // 00707B72 mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 00707B74 mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 00707B79 jnbe 0x00707B86
        Push(c, 0x4u);  // 00707B7B push 0x04
        Push(c, 0x1u);  // 00707B7D push 0x01
        c.ecx = c.ebx;  // 00707B7F mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00707B86);  // 00707B81 call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 00707B86 mov ebx, [ebx]
    W32(c.ebx, c.edi);  // 00707B88 mov [ebx], edi
    c.edx = R32(0x921FDCu);  // 00707B8A mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x88Cu);  // 00707B90 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 00707B96 push eax
    CallAt(c, 0x0011DB20, 0x00707B9C);  // 00707B97 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00707B9C add esp, 0x04
    if (c.eax == 0) {  // 00707BA1 jnz 0x00707BA8
        c.eax = 0x922E94u;  // 00707BA3 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00707BA8 push 0x2D315AF3
    c.ecx = c.eax;  // 00707BAD mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00707BB4);  // 00707BAF call 0x0045CD50
    c.edi = c.eax;  // 00707BB4 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x1u) {  // 00707BBA jnbe 0x00707BC7
        Push(c, 0x5u);  // 00707BBC push 0x05
        Push(c, 0x2u);  // 00707BBE push 0x02
        c.ecx = c.edi;  // 00707BC0 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00707BC7);  // 00707BC2 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00707BC7 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 00707BC9 mov ecx, [esp+0x14]
    c.eax = c.eax + 0x4u;  // 00707BCD add eax, 0x04
    W32(c.eax, c.ecx);  // 00707BD0 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00707BD2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x88Cu);  // 00707BD8 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 00707BDE push eax
    CallAt(c, 0x0011DB20, 0x00707BE4);  // 00707BDF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00707BE4 add esp, 0x04
    if (c.eax == 0) {  // 00707BE9 jnz 0x00707BF0
        c.eax = 0x922E94u;  // 00707BEB mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00707BF0 push 0x2D315AF3
    c.ecx = c.eax;  // 00707BF5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00707BFC);  // 00707BF7 call 0x0045CD50
    c.edi = c.eax;  // 00707BFC mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x2u) {  // 00707C02 jnbe 0x00707C0F
        Push(c, 0x6u);  // 00707C04 push 0x06
        Push(c, 0x3u);  // 00707C06 push 0x03
        c.ecx = c.edi;  // 00707C08 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00707C0F);  // 00707C0A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00707C0F mov eax, [edi]
    c.eax = c.eax + 0x8u;  // 00707C11 add eax, 0x08
    Push(c, 0x81C3D8u);  // 00707C14 push 0x81C3D8
    c.ecx = c.esp + 0x14u;  // 00707C19 lea ecx, [esp+0x14]
    W32(c.eax, c.ebp);  // 00707C1D mov [eax], ebp
    CallAt(c, 0x0011EB50, 0x00707C24);  // 00707C1F call 0x0011EB50
    Push(c, c.ecx);  // 00707C24 push ecx
    c.eax = c.esp + 0x14u;  // 00707C25 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00707C29 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707C2B mov [esp+0x18], esp
    Push(c, c.eax);  // 00707C2F push eax
    W32(c.esp + 0x40u, 0xFu);  // 00707C30 mov dword ptr [esp+0x40], 0x0F
    CallAt(c, 0x0011D5E0, 0x00707C3D);  // 00707C38 call 0x0011D5E0
    Push(c, c.ebp);  // 00707C3D push ebp
    CallAt(c, R32(0x922B54u), 0x00707C44);  // 00707C3E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00707C44 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707C47 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707C4B mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707C54);  // 00707C4F call 0x0011D640
    Push(c, 0x81C3CCu);  // 00707C54 push 0x81C3CC
    c.ecx = c.esp + 0x14u;  // 00707C59 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707C62);  // 00707C5D call 0x0011EB50
    Push(c, c.ecx);  // 00707C62 push ecx
    c.edx = c.esp + 0x14u;  // 00707C63 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00707C67 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707C69 mov [esp+0x18], esp
    Push(c, c.edx);  // 00707C6D push edx
    W32(c.esp + 0x40u, 0x10u);  // 00707C6E mov dword ptr [esp+0x40], 0x10
    CallAt(c, 0x0011D5E0, 0x00707C7B);  // 00707C76 call 0x0011D5E0
    Push(c, c.ebp);  // 00707C7B push ebp
    CallAt(c, R32(0x922C44u), 0x00707C82);  // 00707C7C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00707C82 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707C85 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707C89 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707C92);  // 00707C8D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00707C92 mov eax, [0x00921FDC]
    Push(c, 0x81C3B8u);  // 00707C97 push 0x81C3B8
    c.ecx = c.esp + 0x14u;  // 00707C9C lea ecx, [esp+0x14]
    W32(c.eax + 0x884u, c.ebp);  // 00707CA0 mov [eax+0x884], ebp
    CallAt(c, 0x0011EB50, 0x00707CAB);  // 00707CA6 call 0x0011EB50
    Push(c, 0x0u);  // 00707CAB push 0x00
    Push(c, 0x0u);  // 00707CAD push 0x00
    Push(c, 0x0u);  // 00707CAF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00707CB1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00707CB5 push 0xD786B4C
    Push(c, c.ecx);  // 00707CBA push ecx
    W32(c.esp + 0x4Cu, 0x11u);  // 00707CBB mov dword ptr [esp+0x4C], 0x11
    CallAt(c, R32(0x9221C4u), 0x00707CC9);  // 00707CC3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00707CC9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707CCC lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00707CD0 mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 00707CD2 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707CDB);  // 00707CD6 call 0x0011D640
    Push(c, 0x83AB98u);  // 00707CDB push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00707CE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707CE9);  // 00707CE4 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00707CE9 lea edx, [esp+0x24]
    Push(c, c.edi);  // 00707CED push edi
    Push(c, c.edx);  // 00707CEE push edx
    W32(c.esp + 0x40u, 0x12u);  // 00707CEF mov dword ptr [esp+0x40], 0x12
    CallAt(c, R32(0x922B20u), 0x00707CFD);  // 00707CF7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00707CFD mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00707CFF mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00707D03 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 00707D06 mov ecx, [0x00921FDC]
    W32(c.esp + 0x24u, c.edx);  // 00707D0C mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00707D10 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 00707D13 mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x940u);  // 00707D17 mov eax, [ecx+0x940]
    Push(c, c.eax);  // 00707D1D push eax
    c.edx = c.esp + 0x24u;  // 00707D1E lea edx, [esp+0x24]
    Push(c, c.edx);  // 00707D22 push edx
    c.eax = c.esp + 0x20u;  // 00707D23 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00707D27 push eax
    CallAt(c, R32(0x9222F0u), 0x00707D2E);  // 00707D28 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00707D2E add esp, 0x14
    c.ebx = c.eax;  // 00707D31 mov ebx, eax
    c.ecx = c.esp + 0x10u;  // 00707D33 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707D37 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707D40);  // 00707D3B call 0x0011D640
    Push(c, 0x81C3B8u);  // 00707D40 push 0x81C3B8
    c.ecx = c.esp + 0x14u;  // 00707D45 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707D4E);  // 00707D49 call 0x0011EB50
    Push(c, c.ecx);  // 00707D4E push ecx
    c.edx = c.esp + 0x14u;  // 00707D4F lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00707D53 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707D55 mov [esp+0x18], esp
    Push(c, c.edx);  // 00707D59 push edx
    W32(c.esp + 0x40u, 0x13u);  // 00707D5A mov dword ptr [esp+0x40], 0x13
    CallAt(c, 0x0011D5E0, 0x00707D67);  // 00707D62 call 0x0011D5E0
    Push(c, c.ebx);  // 00707D67 push ebx
    CallAt(c, R32(0x922B54u), 0x00707D6E);  // 00707D68 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00707D6E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707D71 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707D75 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707D7E);  // 00707D79 call 0x0011D640
    Push(c, 0x81C3B8u);  // 00707D7E push 0x81C3B8
    c.ecx = c.esp + 0x14u;  // 00707D83 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707D8C);  // 00707D87 call 0x0011EB50
    Push(c, c.ecx);  // 00707D8C push ecx
    c.eax = c.esp + 0x14u;  // 00707D8D lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00707D91 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707D93 mov [esp+0x18], esp
    Push(c, c.eax);  // 00707D97 push eax
    W32(c.esp + 0x40u, 0x14u);  // 00707D98 mov dword ptr [esp+0x40], 0x14
    CallAt(c, 0x0011D5E0, 0x00707DA5);  // 00707DA0 call 0x0011D5E0
    Push(c, c.ebx);  // 00707DA5 push ebx
    CallAt(c, R32(0x922C44u), 0x00707DAC);  // 00707DA6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00707DAC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707DAF lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707DB3 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707DBC);  // 00707DB7 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00707DBC mov ecx, [0x00921FDC]
    Push(c, 0x10u);  // 00707DC2 push 0x10
    W32(c.ecx + 0x9D4u, c.ebx);  // 00707DC4 mov [ecx+0x9D4], ebx
    CallAt(c, R32(0x922928u), 0x00707DD0);  // 00707DCA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00707DD0 add esp, 0x04
    if (c.eax != 0) {  // 00707DD5 jz 0x00707DED
        W32(c.eax, 0x7F4ADCu);  // 00707DD7 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x706C40u);  // 00707DDD mov dword ptr [eax+0x04], 0x706C40
        W32(c.eax + 0x8u, c.ebx);  // 00707DE4 mov [eax+0x08], ebx
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00707DE7 mov byte ptr [eax+0x0C], 0x00
        goto loc_00707DEF;  // 00707DEB jmp 0x00707DEF
    }
    c.eax = 0u;  // 00707DED xor eax, eax
loc_00707DEF:
    Push(c, 0x0u);  // 00707DEF push 0x00
    Push(c, c.eax);  // 00707DF1 push eax
    Push(c, c.ebx);  // 00707DF2 push ebx
    Push(c, 0x0u);  // 00707DF3 push 0x00
    Push(c, 0x0u);  // 00707DF5 push 0x00
    Push(c, 0x0u);  // 00707DF7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00707DFF);  // 00707DF9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00707DFF add esp, 0x18
    Push(c, 0x81C3A0u);  // 00707E02 push 0x81C3A0
    c.ecx = c.esp + 0x14u;  // 00707E07 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707E10);  // 00707E0B call 0x0011EB50
    Push(c, 0x0u);  // 00707E10 push 0x00
    Push(c, 0x0u);  // 00707E12 push 0x00
    Push(c, 0x0u);  // 00707E14 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00707E16 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00707E1A push 0xD786B4C
    Push(c, c.edx);  // 00707E1F push edx
    W32(c.esp + 0x4Cu, 0x15u);  // 00707E20 mov dword ptr [esp+0x4C], 0x15
    CallAt(c, R32(0x9221C4u), 0x00707E2E);  // 00707E28 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00707E2E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707E31 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00707E35 mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 00707E37 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707E40);  // 00707E3B call 0x0011D640
    Push(c, 0x83AB98u);  // 00707E40 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00707E45 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707E4E);  // 00707E49 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 00707E4E lea eax, [esp+0x24]
    Push(c, c.edi);  // 00707E52 push edi
    Push(c, c.eax);  // 00707E53 push eax
    W32(c.esp + 0x40u, 0x16u);  // 00707E54 mov dword ptr [esp+0x40], 0x16
    CallAt(c, R32(0x922B20u), 0x00707E62);  // 00707E5C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00707E62 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00707E64 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00707E68 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 00707E6B mov ecx, [0x00921FDC]
    W32(c.esp + 0x24u, c.edx);  // 00707E71 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00707E75 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 00707E78 mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x940u);  // 00707E7C mov eax, [ecx+0x940]
    Push(c, c.eax);  // 00707E82 push eax
    c.edx = c.esp + 0x24u;  // 00707E83 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00707E87 push edx
    c.eax = c.esp + 0x20u;  // 00707E88 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00707E8C push eax
    CallAt(c, R32(0x9222F0u), 0x00707E93);  // 00707E8D call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00707E93 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707E96 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00707E9A mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 00707E9C mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707EA5);  // 00707EA0 call 0x0011D640
    Push(c, 0x81C3A0u);  // 00707EA5 push 0x81C3A0
    c.ecx = c.esp + 0x14u;  // 00707EAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707EB3);  // 00707EAE call 0x0011EB50
    Push(c, c.ecx);  // 00707EB3 push ecx
    c.edx = c.esp + 0x14u;  // 00707EB4 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00707EB8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707EBA mov [esp+0x18], esp
    Push(c, c.edx);  // 00707EBE push edx
    W32(c.esp + 0x40u, 0x17u);  // 00707EBF mov dword ptr [esp+0x40], 0x17
    CallAt(c, 0x0011D5E0, 0x00707ECC);  // 00707EC7 call 0x0011D5E0
    Push(c, c.edi);  // 00707ECC push edi
    CallAt(c, R32(0x922B54u), 0x00707ED3);  // 00707ECD call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00707ED3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707ED6 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707EDA mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707EE3);  // 00707EDE call 0x0011D640
    Push(c, 0x81C3A0u);  // 00707EE3 push 0x81C3A0
    c.ecx = c.esp + 0x14u;  // 00707EE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707EF1);  // 00707EEC call 0x0011EB50
    Push(c, c.ecx);  // 00707EF1 push ecx
    c.eax = c.esp + 0x14u;  // 00707EF2 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00707EF6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707EF8 mov [esp+0x18], esp
    Push(c, c.eax);  // 00707EFC push eax
    W32(c.esp + 0x40u, 0x18u);  // 00707EFD mov dword ptr [esp+0x40], 0x18
    CallAt(c, 0x0011D5E0, 0x00707F0A);  // 00707F05 call 0x0011D5E0
    Push(c, c.edi);  // 00707F0A push edi
    CallAt(c, R32(0x922C44u), 0x00707F11);  // 00707F0B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00707F11 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707F14 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707F18 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707F21);  // 00707F1C call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00707F21 mov ecx, [0x00921FDC]
    Push(c, 0x10u);  // 00707F27 push 0x10
    W32(c.ecx + 0x918u, c.edi);  // 00707F29 mov [ecx+0x918], edi
    CallAt(c, R32(0x922928u), 0x00707F35);  // 00707F2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00707F35 add esp, 0x04
    if (c.eax != 0) {  // 00707F3A jz 0x00707F52
        W32(c.eax, 0x7F4ADCu);  // 00707F3C mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x706C40u);  // 00707F42 mov dword ptr [eax+0x04], 0x706C40
        W32(c.eax + 0x8u, c.edi);  // 00707F49 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00707F4C mov byte ptr [eax+0x0C], 0x00
        goto loc_00707F54;  // 00707F50 jmp 0x00707F54
    }
    c.eax = 0u;  // 00707F52 xor eax, eax
loc_00707F54:
    Push(c, 0x0u);  // 00707F54 push 0x00
    Push(c, c.eax);  // 00707F56 push eax
    Push(c, c.edi);  // 00707F57 push edi
    Push(c, 0x0u);  // 00707F58 push 0x00
    Push(c, 0x0u);  // 00707F5A push 0x00
    Push(c, 0x0u);  // 00707F5C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00707F64);  // 00707F5E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00707F64 add esp, 0x18
    Push(c, 0x81C3F8u);  // 00707F67 push 0x81C3F8
    c.ecx = c.esp + 0x14u;  // 00707F6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707F75);  // 00707F70 call 0x0011EB50
    Push(c, c.ecx);  // 00707F75 push ecx
    c.edx = c.esp + 0x14u;  // 00707F76 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00707F7A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00707F7C mov [esp+0x18], esp
    Push(c, c.edx);  // 00707F80 push edx
    W32(c.esp + 0x40u, 0x19u);  // 00707F81 mov dword ptr [esp+0x40], 0x19
    CallAt(c, 0x0011D5E0, 0x00707F8E);  // 00707F89 call 0x0011D5E0
    Push(c, c.edi);  // 00707F8E push edi
    CallAt(c, R32(0x922C44u), 0x00707F95);  // 00707F8F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00707F95 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00707F98 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00707F9C mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707FA5);  // 00707FA0 call 0x0011D640
    Push(c, 0x81C38Cu);  // 00707FA5 push 0x81C38C
    c.ecx = c.esp + 0x14u;  // 00707FAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707FB3);  // 00707FAE call 0x0011EB50
    Push(c, 0x0u);  // 00707FB3 push 0x00
    Push(c, 0x0u);  // 00707FB5 push 0x00
    Push(c, 0x0u);  // 00707FB7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00707FB9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00707FBD push 0xD786B4C
    Push(c, c.eax);  // 00707FC2 push eax
    W32(c.esp + 0x4Cu, 0x1Au);  // 00707FC3 mov dword ptr [esp+0x4C], 0x1A
    CallAt(c, R32(0x9221C4u), 0x00707FD1);  // 00707FCB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00707FD1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00707FD4 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00707FD8 mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 00707FDA mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00707FE3);  // 00707FDE call 0x0011D640
    Push(c, 0x83AB98u);  // 00707FE3 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00707FE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00707FF1);  // 00707FEC call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 00707FF1 lea ecx, [esp+0x24]
    Push(c, c.ebp);  // 00707FF5 push ebp
    Push(c, c.ecx);  // 00707FF6 push ecx
    W32(c.esp + 0x40u, 0x1Bu);  // 00707FF7 mov dword ptr [esp+0x40], 0x1B
    CallAt(c, R32(0x922B20u), 0x00708005);  // 00707FFF call [0x00922B20]
    c.edx = R32(c.eax);  // 00708005 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00708007 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0070800B mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0070800E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00708012 mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 00708015 mov eax, [0x00921FDC]
    W32(c.esp + 0x28u, c.edx);  // 0070801A mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x940u);  // 0070801E mov eax, [eax+0x940]
    Push(c, c.eax);  // 00708024 push eax
    c.ecx = c.esp + 0x24u;  // 00708025 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00708029 push ecx
    c.edx = c.esp + 0x20u;  // 0070802A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0070802E push edx
    CallAt(c, R32(0x9222F0u), 0x00708035);  // 0070802F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00708035 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00708038 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0070803C mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 0070803E mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00708047);  // 00708042 call 0x0011D640
    Push(c, 0x81C38Cu);  // 00708047 push 0x81C38C
    c.ecx = c.esp + 0x14u;  // 0070804C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00708055);  // 00708050 call 0x0011EB50
    Push(c, c.ecx);  // 00708055 push ecx
    c.eax = c.esp + 0x14u;  // 00708056 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0070805A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0070805C mov [esp+0x18], esp
    Push(c, c.eax);  // 00708060 push eax
    W32(c.esp + 0x40u, 0x1Cu);  // 00708061 mov dword ptr [esp+0x40], 0x1C
    CallAt(c, 0x0011D5E0, 0x0070806E);  // 00708069 call 0x0011D5E0
    Push(c, c.ebp);  // 0070806E push ebp
    CallAt(c, R32(0x922B54u), 0x00708075);  // 0070806F call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00708075 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00708078 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 0070807C mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00708085);  // 00708080 call 0x0011D640
    Push(c, 0x81C38Cu);  // 00708085 push 0x81C38C
    c.ecx = c.esp + 0x14u;  // 0070808A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00708093);  // 0070808E call 0x0011EB50
    Push(c, c.ecx);  // 00708093 push ecx
    c.edx = c.esp + 0x14u;  // 00708094 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00708098 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0070809A mov [esp+0x18], esp
    Push(c, c.edx);  // 0070809E push edx
    W32(c.esp + 0x40u, 0x1Du);  // 0070809F mov dword ptr [esp+0x40], 0x1D
    CallAt(c, 0x0011D5E0, 0x007080AC);  // 007080A7 call 0x0011D5E0
    Push(c, c.ebp);  // 007080AC push ebp
    CallAt(c, R32(0x922C44u), 0x007080B3);  // 007080AD call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007080B3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 007080B6 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 007080BA mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x007080C3);  // 007080BE call 0x0011D640
    c.eax = R32(0x921FDCu);  // 007080C3 mov eax, [0x00921FDC]
    Push(c, 0x10u);  // 007080C8 push 0x10
    W32(c.eax + 0xA80u, c.ebp);  // 007080CA mov [eax+0xA80], ebp
    CallAt(c, R32(0x922928u), 0x007080D6);  // 007080D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007080D6 add esp, 0x04
    if (c.eax != 0) {  // 007080DB jz 0x007080F3
        W32(c.eax, 0x7F4ADCu);  // 007080DD mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x706C40u);  // 007080E3 mov dword ptr [eax+0x04], 0x706C40
        W32(c.eax + 0x8u, c.ebp);  // 007080EA mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 007080ED mov byte ptr [eax+0x0C], 0x00
        goto loc_007080F5;  // 007080F1 jmp 0x007080F5
    }
    c.eax = 0u;  // 007080F3 xor eax, eax
loc_007080F5:
    Push(c, 0x0u);  // 007080F5 push 0x00
    Push(c, c.eax);  // 007080F7 push eax
    Push(c, c.ebp);  // 007080F8 push ebp
    Push(c, 0x0u);  // 007080F9 push 0x00
    Push(c, 0x0u);  // 007080FB push 0x00
    Push(c, 0x0u);  // 007080FD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00708105);  // 007080FF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00708105 add esp, 0x18
    Push(c, 0x81C37Cu);  // 00708108 push 0x81C37C
    c.ecx = c.esp + 0x14u;  // 0070810D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00708116);  // 00708111 call 0x0011EB50
    Push(c, c.ecx);  // 00708116 push ecx
    c.edx = c.esp + 0x14u;  // 00708117 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0070811B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0070811D mov [esp+0x18], esp
    Push(c, c.edx);  // 00708121 push edx
    W32(c.esp + 0x40u, 0x1Eu);  // 00708122 mov dword ptr [esp+0x40], 0x1E
    CallAt(c, 0x0011D5E0, 0x0070812F);  // 0070812A call 0x0011D5E0
    Push(c, c.ebp);  // 0070812F push ebp
    CallAt(c, R32(0x922C44u), 0x00708136);  // 00708130 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00708136 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00708139 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 0070813D mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00708146);  // 00708141 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00708146 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA8Cu);  // 0070814B mov eax, [eax+0xA8C]
    Push(c, c.eax);  // 00708151 push eax
    CallAt(c, 0x0011DB20, 0x00708157);  // 00708152 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00708157 add esp, 0x04
    if (c.eax == 0) {  // 0070815C jnz 0x00708163
        c.eax = 0x922E94u;  // 0070815E mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00708163 push 0x2D315AF3
    c.ecx = c.eax;  // 00708168 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0070816F);  // 0070816A call 0x0045CD50
    c.esi = c.eax;  // 0070816F mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00708171 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00708176 jnbe 0x00708183
        Push(c, 0x4u);  // 00708178 push 0x04
        Push(c, 0x1u);  // 0070817A push 0x01
        c.ecx = c.esi;  // 0070817C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00708183);  // 0070817E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00708183 mov esi, [esi]
    W32(c.esi, c.ebx);  // 00708185 mov [esi], ebx
    c.ecx = R32(0x921FDCu);  // 00708187 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA8Cu);  // 0070818D mov eax, [ecx+0xA8C]
    Push(c, c.eax);  // 00708193 push eax
    CallAt(c, 0x0011DB20, 0x00708199);  // 00708194 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00708199 add esp, 0x04
    if (c.eax == 0) {  // 0070819E jnz 0x007081A5
        c.eax = 0x922E94u;  // 007081A0 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007081A5 push 0x2D315AF3
    c.ecx = c.eax;  // 007081AA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007081B1);  // 007081AC call 0x0045CD50
    c.esi = c.eax;  // 007081B1 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 007081B7 jnbe 0x007081C4
        Push(c, 0x5u);  // 007081B9 push 0x05
        Push(c, 0x2u);  // 007081BB push 0x02
        c.ecx = c.esi;  // 007081BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x007081C4);  // 007081BF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 007081C4 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 007081C6 add eax, 0x04
    W32(c.eax, c.edi);  // 007081C9 mov [eax], edi
    c.edx = R32(0x921FDCu);  // 007081CB mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA8Cu);  // 007081D1 mov eax, [edx+0xA8C]
    Push(c, c.eax);  // 007081D7 push eax
    CallAt(c, 0x0011DB20, 0x007081DD);  // 007081D8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007081DD add esp, 0x04
    if (c.eax == 0) {  // 007081E2 jnz 0x007081E9
        c.eax = 0x922E94u;  // 007081E4 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007081E9 push 0x2D315AF3
    c.ecx = c.eax;  // 007081EE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007081F5);  // 007081F0 call 0x0045CD50
    c.esi = c.eax;  // 007081F5 mov esi, eax
    if (R32(c.esi + 0x8u) > 0x2u) {  // 007081FB jbe 0x00708217
        c.esi = R32(c.esi);  // 007081FD mov esi, [esi]
        c.esi = c.esi + 0x8u;  // 007081FF add esi, 0x08
        W32(c.esi, c.ebp);  // 00708202 mov [esi], ebp
        c.ecx = R32(c.esp + 0x30u);  // 00708204 mov ecx, [esp+0x30]
        W32(c.fs_base, c.ecx);  // 00708208 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0070820F pop edi
        c.esi = Pop(c);  // 00708210 pop esi
        c.ebp = Pop(c);  // 00708211 pop ebp
        c.ebx = Pop(c);  // 00708212 pop ebx
        c.esp = c.esp + 0x2Cu;  // 00708213 add esp, 0x2C
        return Ret(c);  // 00708216 ret
    }
    Push(c, 0x6u);  // 00708217 push 0x06
    Push(c, 0x3u);  // 00708219 push 0x03
    c.ecx = c.esi;  // 0070821B mov ecx, esi
    CallAt(c, 0x00015A90, 0x00708222);  // 0070821D call 0x00015A90
    c.eax = R32(c.esi);  // 00708222 mov eax, [esi]
    c.ecx = R32(c.esp + 0x30u);  // 00708224 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00708228 pop edi
    c.eax = c.eax + 0x8u;  // 00708229 add eax, 0x08
    c.esi = Pop(c);  // 0070822C pop esi
    W32(c.eax, c.ebp);  // 0070822D mov [eax], ebp
    c.ebp = Pop(c);  // 0070822F pop ebp
    W32(c.fs_base, c.ecx);  // 00708230 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00708237 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00708238 add esp, 0x2C
    return Ret(c);  // 0070823B ret
}

// BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_tag_passenger (00711569): calls ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname ("tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, HashMap_Index_PROLOGUE_4641E0 ("tag_passenger", "tag_passenger"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_PlaySoundWithNotify ("MON_E03L07_OCO_PoorBastar"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's GScr_Unlink, Scr_WaitTill, Scr_HashName ("smith death complete"), the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, BroLvl_mons1_JeepCrashSmithDeath, a tail jump to 0x7130ED, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScrIface_GetVec3_620, ScrIface_GetVec3_61C, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_GetAnimLength, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname ("tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_StartThread_ent_ent_f_f_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_GetAnimLength, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname ("tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_StartThread_ent_ent_f_f_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x71291D, the script interface's GScr_GetAnimLength, a tail jump to 0x712978, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x712960, ScrCall_ScrEnt_GetAnimname ("tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_StartThread_ent_ent_f_f_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, HashMap_Index_PROLOGUE_4641E0 ("tag_passenger", "tag_passenger"), HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrIface_Jump9E8 ("MON_E04L01_HAW_AmbushBack"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlaySoundWithNotify, Scr_WaitTill, Scr_StartThread_ent_ent_f_f_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, BroLvl_mons1_CallSlot922414, the script interface's ScrEnt_SetOrigin (notify hashes 0xA7D36D69, 0x54E3B2B6, 0xFFFFFFFF, 0xF1198F58, 0xF895A04C, 0xAA0EB349, 0x2066E3C6, 0x2D315AF3, 0xC17829FB, 0xC31A6BE8, 0xA9B0C699, 0x634D660C, 0xC31A13E8, 0xA9B0C687, 0x6342660C, 0x1B5047FB, 0xAD46D412, 0x6A08E477, 0x52DBE3EE, 0xC54429A9, 0x37F34A02); sets to 1 the byte +0x94C of an object it holds (the level object for a notify); threads of BroLvl_mons1_JeepCrashSmithDeath; in an SEH frame, its script strings released
void BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_tag_passenger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00711569 lea esp, [esp]
loc_00711570:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x6Cu)));  // 00711570 cvtsi2ss xmm0, [esp+0x6C]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00711576 movss xmm1, dword ptr [esp+0x18]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0071157F jbe 0x00711588
        c.eax = 0x1u;  // 00711581 mov eax, 0x01
        goto loc_0071158A;  // 00711586 jmp 0x0071158A
    }
    c.eax = 0u;  // 00711588 xor eax, eax
loc_0071158A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0071158A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00711595 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, 0x7F5C18u);  // 00711599 push 0x7F5C18
    if (EvenParity(ua & ub)) {  // 0071159E jnp 0x0071176E
        c.ecx = c.esp + 0x90u;  // 007115A4 lea ecx, [esp+0x90]
        CallAt(c, 0x0011EB50, 0x007115B0);  // 007115AB call 0x0011EB50
        Push(c, 0x7F5C18u);  // 007115B0 push 0x7F5C18
        c.ecx = c.esp + 0x18u;  // 007115B5 lea ecx, [esp+0x18]
        W32(c.esp + 0x1A8u, 0x2Au);  // 007115B9 mov dword ptr [esp+0x1A8], 0x2A
        CallAt(c, 0x0011EB50, 0x007115C9);  // 007115C4 call 0x0011EB50
        c.eax = c.esp + 0x84u;  // 007115C9 lea eax, [esp+0x84]
        Push(c, c.eax);  // 007115D0 push eax
        c.ecx = c.esp + 0x1B0u;  // 007115D1 lea ecx, [esp+0x1B0]
        W8(c.esp + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 007115D8 mov byte ptr [esp+0x1A8], bl
        CallAt(c, 0x0011A170, 0x007115E4);  // 007115DF call 0x0011A170
        Push(c, c.eax);  // 007115E4 push eax
        c.ecx = c.esp + 0x3Cu;  // 007115E5 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 007115E9 push ecx
        W8(c.esp + 0x1ACu, uint8_t(0x2Cu));  // 007115EA mov byte ptr [esp+0x1AC], 0x2C
        W32(c.esp + 0x24u, 0xA7D36D69u);  // 007115F2 mov dword ptr [esp+0x24], 0xA7D36D69
        CallAt(c, 0x0011D8B0, 0x007115FF);  // 007115FA call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 007115FF mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00711605 add esp, 0x08
        Push(c, c.eax);  // 00711608 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00711609 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x00711614);  // 0071160F call 0x004641E0
        c.ebp = c.eax;  // 00711614 mov ebp, eax
        c.edx = c.esp + 0x1Cu;  // 00711616 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0071161A push edx
        c.eax = c.esp + 0x14u;  // 0071161B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0071161F push eax
        c.ecx = c.ebp;  // 00711620 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x00711627);  // 00711622 call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 00711627 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x10u);  // 0071162A mov eax, [esp+0x10]
        if (c.eax == c.ecx) {  // 00711630 jnz 0x00711662
            c.ecx = c.esp + 0x90u;  // 00711632 lea ecx, [esp+0x90]
            Push(c, c.ecx);  // 00711639 push ecx
            c.edx = c.esp + 0x64u;  // 0071163A lea edx, [esp+0x64]
            Push(c, c.edx);  // 0071163E push edx
            c.ecx = c.ebp;  // 0071163F mov ecx, ebp
            W32(c.esp + 0x98u, 0xA7D36D69u);  // 00711641 mov dword ptr [esp+0x98], 0xA7D36D69
            W32(c.esp + 0x9Cu, 0x0u);  // 0071164C mov dword ptr [esp+0x9C], 0x00
            CallAt(c, 0x004608A0, 0x0071165C);  // 00711657 call 0x004608A0
            c.eax = R32(c.eax);  // 0071165C mov eax, [eax]
            W32(c.esp + 0x10u, c.eax);  // 0071165E mov [esp+0x10], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 00711662 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00711665 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x8Cu;  // 0071166D lea eax, [esp+0x8C]
        Push(c, c.eax);  // 00711674 push eax
        c.ecx = c.esp + 0x30u;  // 00711675 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00711679 push ecx
        Push(c, c.esi);  // 0071167A push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071167B movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00711681 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00711687 movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x00711693);  // 0071168D call [0x00922620]
        c.edx = R32(c.esp + 0x38u);  // 00711693 mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x3Cu);  // 00711697 mov eax, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 0071169B movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x40u);  // 007116A3 mov ecx, [esp+0x40]
        W32(c.esp + 0x4Cu, c.edx);  // 007116A7 mov [esp+0x4C], edx
        c.edx = c.esp + 0x20u;  // 007116AB lea edx, [esp+0x20]
        W32(c.esp + 0x50u, c.eax);  // 007116AF mov [esp+0x50], eax
        Push(c, c.edx);  // 007116B3 push edx
        c.eax = c.esp + 0x30u;  // 007116B4 lea eax, [esp+0x30]
        Push(c, c.eax);  // 007116B8 push eax
        Push(c, c.esi);  // 007116B9 push esi
        W32(c.esp + 0x60u, c.ecx);  // 007116BA mov [esp+0x60], ecx
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007116BE movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007116C4 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007116CA movss [esp+0x40], xmm0
        CallAt(c, R32(0x92261Cu), 0x007116D6);  // 007116D0 call [0x0092261C]
        c.ecx = R32(c.esp + 0x38u);  // 007116D6 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 007116DA mov edx, [esp+0x3C]
        c.eax = R32(c.esp + 0x40u);  // 007116DE mov eax, [esp+0x40]
        Push(c, c.ebp);  // 007116E2 push ebp
        W32(c.esp + 0x70u, c.ecx);  // 007116E3 mov [esp+0x70], ecx
        c.ecx = c.esp + 0x5Cu;  // 007116E7 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 007116EB push ecx
        W32(c.esp + 0x78u, c.edx);  // 007116EC mov [esp+0x78], edx
        c.edx = c.esp + 0x74u;  // 007116F0 lea edx, [esp+0x74]
        Push(c, c.edx);  // 007116F4 push edx
        Push(c, 0x54E3B2B6u);  // 007116F5 push 0x54E3B2B6
        Push(c, c.edi);  // 007116FA push edi
        W32(c.esp + 0x88u, c.eax);  // 007116FB mov [esp+0x88], eax
        CallAt(c, R32(0x9224C0u), 0x00711708);  // 00711702 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00711708 add esp, 0x2C
        c.ecx = c.esp + 0x84u;  // 0071170B lea ecx, [esp+0x84]
        W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 00711712 mov byte ptr [esp+0x1A4], bl
        CallAt(c, 0x0011D640, 0x0071171E);  // 00711719 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0071171E lea ecx, [esp+0x14]
        W8(c.esp + 0x1A4u, uint8_t(0x2Au));  // 00711722 mov byte ptr [esp+0x1A4], 0x2A
        CallAt(c, 0x0011D640, 0x0071172F);  // 0071172A call 0x0011D640
        c.ecx = c.esp + 0x8Cu;  // 0071172F lea ecx, [esp+0x8C]
        W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 00711736 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00711746);  // 00711741 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 00711746 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0071174B push eax
        Push(c, c.ecx);  // 0071174C push ecx
        c.eax = c.esp;  // 0071174D mov eax, esp
        W32(c.esp + 0xC0u, c.esp);  // 0071174F mov [esp+0xC0], esp
        W32(c.eax, c.edi);  // 00711756 mov [eax], edi
        CallAt(c, 0x0011E570, 0x0071175D);  // 00711758 call 0x0011E570
        c.eax = R32(c.esp + 0x74u);  // 0071175D mov eax, [esp+0x74]
        c.esp = c.esp + 0x8u;  // 00711761 add esp, 0x08
        c.eax = c.eax + 1u;  // 00711764 inc eax
        W32(c.esp + 0x6Cu, c.eax);  // 00711765 mov [esp+0x6C], eax
        goto loc_00711570;  // 00711769 jmp 0x00711570
    }
    c.ecx = c.esp + 0x18u;  // 0071176E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00711777);  // 00711772 call 0x0011EB50
    Push(c, 0x7F5C18u);  // 00711777 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 0071177C lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, 0x2Du);  // 00711780 mov dword ptr [esp+0x1A8], 0x2D
    CallAt(c, 0x0011EB50, 0x00711790);  // 0071178B call 0x0011EB50
    c.eax = c.esp + 0x84u;  // 00711790 lea eax, [esp+0x84]
    SetLow8(c.ebx, 0x2Eu);  // 00711797 mov bl, 0x2E
    Push(c, c.eax);  // 00711799 push eax
    c.ecx = c.esp + 0x1B0u;  // 0071179A lea ecx, [esp+0x1B0]
    W8(c.esp + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 007117A1 mov byte ptr [esp+0x1A8], bl
    CallAt(c, 0x0011A170, 0x007117AD);  // 007117A8 call 0x0011A170
    Push(c, c.eax);  // 007117AD push eax
    c.ecx = c.esp + 0x3Cu;  // 007117AE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 007117B2 push ecx
    W8(c.esp + 0x1ACu, uint8_t(0x2Fu));  // 007117B3 mov byte ptr [esp+0x1AC], 0x2F
    W32(c.esp + 0x20u, 0xF1198F58u);  // 007117BB mov dword ptr [esp+0x20], 0xF1198F58
    CallAt(c, 0x0011D8B0, 0x007117C8);  // 007117C3 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 007117C8 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007117CE add esp, 0x08
    Push(c, c.eax);  // 007117D1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 007117D2 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x007117DD);  // 007117D8 call 0x004641E0
    c.ebp = c.eax;  // 007117DD mov ebp, eax
    c.edx = c.esp + 0x18u;  // 007117DF lea edx, [esp+0x18]
    Push(c, c.edx);  // 007117E3 push edx
    c.eax = c.esp + 0x20u;  // 007117E4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007117E8 push eax
    c.ecx = c.ebp;  // 007117E9 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x007117F0);  // 007117EB call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 007117F0 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 007117F3 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 007117F9 jnz 0x00711827
        c.ecx = c.esp + 0x90u;  // 007117FB lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 00711802 push ecx
        c.edx = c.esp + 0x64u;  // 00711803 lea edx, [esp+0x64]
        Push(c, c.edx);  // 00711807 push edx
        c.ecx = c.ebp;  // 00711808 mov ecx, ebp
        W32(c.esp + 0x98u, 0xF1198F58u);  // 0071180A mov dword ptr [esp+0x98], 0xF1198F58
        W32(c.esp + 0x9Cu, 0x0u);  // 00711815 mov dword ptr [esp+0x9C], 0x00
        CallAt(c, 0x004608A0, 0x00711825);  // 00711820 call 0x004608A0
        c.eax = R32(c.eax);  // 00711825 mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 00711827 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071182A movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 00711832 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00711836 push eax
    c.ecx = c.esp + 0x30u;  // 00711837 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0071183B push ecx
    Push(c, c.esi);  // 0071183C push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071183D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00711843 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00711849 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x00711855);  // 0071184F call [0x00922620]
    c.edx = R32(c.esp + 0x38u);  // 00711855 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00711859 mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071185D movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x40u);  // 00711865 mov ecx, [esp+0x40]
    W32(c.esp + 0x4Cu, c.edx);  // 00711869 mov [esp+0x4C], edx
    c.edx = c.esp + 0x1Cu;  // 0071186D lea edx, [esp+0x1C]
    W32(c.esp + 0x50u, c.eax);  // 00711871 mov [esp+0x50], eax
    Push(c, c.edx);  // 00711875 push edx
    c.eax = c.esp + 0x30u;  // 00711876 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0071187A push eax
    Push(c, c.esi);  // 0071187B push esi
    W32(c.esp + 0x60u, c.ecx);  // 0071187C mov [esp+0x60], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00711880 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00711886 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0071188C movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x00711898);  // 00711892 call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 00711898 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0071189C mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 007118A0 mov eax, [esp+0x40]
    Push(c, c.ebp);  // 007118A4 push ebp
    W32(c.esp + 0x70u, c.ecx);  // 007118A5 mov [esp+0x70], ecx
    c.ecx = c.esp + 0x5Cu;  // 007118A9 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 007118AD push ecx
    W32(c.esp + 0x78u, c.edx);  // 007118AE mov [esp+0x78], edx
    c.edx = c.esp + 0x74u;  // 007118B2 lea edx, [esp+0x74]
    Push(c, c.edx);  // 007118B6 push edx
    Push(c, 0x54E3B2B6u);  // 007118B7 push 0x54E3B2B6
    Push(c, c.edi);  // 007118BC push edi
    W32(c.esp + 0x88u, c.eax);  // 007118BD mov [esp+0x88], eax
    CallAt(c, R32(0x9224C0u), 0x007118CA);  // 007118C4 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 007118CA add esp, 0x2C
    c.ecx = c.esp + 0x84u;  // 007118CD lea ecx, [esp+0x84]
    W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 007118D4 mov byte ptr [esp+0x1A4], bl
    CallAt(c, 0x0011D640, 0x007118E0);  // 007118DB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007118E0 lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t(0x2Du));  // 007118E4 mov byte ptr [esp+0x1A4], 0x2D
    CallAt(c, 0x0011D640, 0x007118F1);  // 007118EC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007118F1 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 007118F5 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00711905);  // 00711900 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00711905 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0071190A push eax
    Push(c, c.ecx);  // 0071190B push ecx
    c.eax = c.esp;  // 0071190C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0071190E mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00711912 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00711919);  // 00711914 call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 00711919 mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 0071191F push 0x18
    CallAt(c, R32(0x922928u), 0x00711927);  // 00711921 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00711927 add esp, 0x0C
    if (c.eax != 0) {  // 0071192C jz 0x0071194D
        W32(c.eax, 0x7FFBE4u);  // 0071192E mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x70F6C0u);  // 00711934 mov dword ptr [eax+0x04], 0x70F6C0
        W32(c.eax + 0x8u, c.edi);  // 0071193B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0071193E mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x17u);  // 00711941 mov dword ptr [eax+0x10], 0x17
        W32(c.eax + 0x14u, c.ebp);  // 00711948 mov [eax+0x14], ebp
        goto loc_0071194F;  // 0071194B jmp 0x0071194F
    }
    c.eax = 0u;  // 0071194D xor eax, eax
loc_0071194F:
    Push(c, 0x0u);  // 0071194F push 0x00
    Push(c, c.eax);  // 00711951 push eax
    Push(c, c.edi);  // 00711952 push edi
    Push(c, 0x0u);  // 00711953 push 0x00
    Push(c, 0x0u);  // 00711955 push 0x00
    Push(c, 0x0u);  // 00711957 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071195F);  // 00711959 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071195F add esp, 0x18
    Push(c, c.edi);  // 00711962 push edi
    CallAt(c, 0x0011DB20, 0x00711968);  // 00711963 call 0x0011DB20
    c.ebp = c.eax;  // 00711968 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0071196A add esp, 0x04
    if (c.ebp == 0) {  // 0071196F jnz 0x00711976
        c.ebp = 0x922E94u;  // 00711971 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00711976 push 0xF895A04C
    c.ecx = c.ebp;  // 0071197B mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00711982);  // 0071197D call 0x0011DB70
    if (c.eax == 0) {  // 00711984 jnz 0x00711998
        c.eax = R32(0x922EC0u);  // 00711986 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0071198B push eax
        Push(c, 0xF895A04Cu);  // 0071198C push 0xF895A04C
        c.ecx = c.ebp;  // 00711991 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00711998);  // 00711993 call 0x0011EA10
    }
    if (R32(c.eax) != 0x1Fu) goto loc_00711D1F;  // 0071199B jnz 0x00711D1F
    Push(c, 0x7F5C18u);  // 007119A1 push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 007119A6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007119AF);  // 007119AA call 0x0011EB50
    c.ebx = 0x30u;  // 007119AF mov ebx, 0x30
    Push(c, 0x7F5C18u);  // 007119B4 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 007119B9 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, c.ebx);  // 007119BD mov [esp+0x1A8], ebx
    CallAt(c, 0x0011EB50, 0x007119C9);  // 007119C4 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 007119C9 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 007119CF lea eax, [esp+0x18]
    Push(c, c.eax);  // 007119D3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 007119D4 add ecx, 0x19C
    W8(c.esp + 0x1A8u, uint8_t(0x31u));  // 007119DA mov byte ptr [esp+0x1A8], 0x31
    W32(c.esp + 0x20u, 0xAA0EB349u);  // 007119E2 mov dword ptr [esp+0x20], 0xAA0EB349
    W32(c.esp + 0x1Cu, 0x2066E3C6u);  // 007119EA mov dword ptr [esp+0x1C], 0x2066E3C6
    CallAt(c, 0x004641E0, 0x007119F7);  // 007119F2 call 0x004641E0
    c.ecx = c.esp + 0x1Cu;  // 007119F7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007119FB push ecx
    c.ebp = c.eax;  // 007119FC mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 007119FE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00711A02 push edx
    c.ecx = c.ebp;  // 00711A03 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00711A0A);  // 00711A05 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00711A0A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 00711A0D mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 00711A13 jnz 0x00711A41
        c.eax = c.esp + 0x90u;  // 00711A15 lea eax, [esp+0x90]
        Push(c, c.eax);  // 00711A1C push eax
        c.ecx = c.esp + 0x64u;  // 00711A1D lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 00711A21 push ecx
        c.ecx = c.ebp;  // 00711A22 mov ecx, ebp
        W32(c.esp + 0x98u, 0xAA0EB349u);  // 00711A24 mov dword ptr [esp+0x98], 0xAA0EB349
        W32(c.esp + 0x9Cu, 0x0u);  // 00711A2F mov dword ptr [esp+0x9C], 0x00
        CallAt(c, 0x004608A0, 0x00711A3F);  // 00711A3A call 0x004608A0
        c.eax = R32(c.eax);  // 00711A3F mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 00711A41 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00711A44 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 00711A4C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00711A50 push edx
    c.eax = c.esp + 0x30u;  // 00711A51 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00711A55 push eax
    Push(c, c.esi);  // 00711A56 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00711A57 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00711A5D movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00711A63 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x00711A6F);  // 00711A69 call [0x00922620]
    c.ecx = R32(c.esp + 0x38u);  // 00711A6F mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00711A73 mov edx, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00711A77 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x40u);  // 00711A7F mov eax, [esp+0x40]
    W32(c.esp + 0x4Cu, c.ecx);  // 00711A83 mov [esp+0x4C], ecx
    c.ecx = c.esp + 0x1Cu;  // 00711A87 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.edx);  // 00711A8B mov [esp+0x50], edx
    Push(c, c.ecx);  // 00711A8F push ecx
    c.edx = c.esp + 0x30u;  // 00711A90 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00711A94 push edx
    Push(c, c.esi);  // 00711A95 push esi
    W32(c.esp + 0x60u, c.eax);  // 00711A96 mov [esp+0x60], eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00711A9A movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00711AA0 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00711AA6 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x00711AB2);  // 00711AAC call [0x0092261C]
    c.eax = R32(c.esp + 0x38u);  // 00711AB2 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00711AB6 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00711ABA mov edx, [esp+0x40]
    Push(c, c.ebp);  // 00711ABE push ebp
    W32(c.esp + 0x70u, c.eax);  // 00711ABF mov [esp+0x70], eax
    c.eax = c.esp + 0x5Cu;  // 00711AC3 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00711AC7 push eax
    W32(c.esp + 0x78u, c.ecx);  // 00711AC8 mov [esp+0x78], ecx
    c.ecx = c.esp + 0x74u;  // 00711ACC lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00711AD0 push ecx
    Push(c, 0x54E3B2B6u);  // 00711AD1 push 0x54E3B2B6
    Push(c, c.edi);  // 00711AD6 push edi
    W32(c.esp + 0x88u, c.edx);  // 00711AD7 mov [esp+0x88], edx
    CallAt(c, R32(0x9224C0u), 0x00711AE4);  // 00711ADE call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00711AE4 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 00711AE7 lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 00711AEB mov byte ptr [esp+0x1A4], bl
    CallAt(c, 0x0011D640, 0x00711AF7);  // 00711AF2 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 00711AF7 or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00711AFA lea ecx, [esp+0x14]
    W32(c.esp + 0x1A4u, c.esi);  // 00711AFE mov [esp+0x1A4], esi
    CallAt(c, 0x0011D640, 0x00711B0A);  // 00711B05 call 0x0011D640
    Push(c, 0x81C5E8u);  // 00711B0A push 0x81C5E8
    c.ecx = c.esp + 0x14u;  // 00711B0F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00711B18);  // 00711B13 call 0x0011EB50
    Push(c, 0x0u);  // 00711B18 push 0x00
    Push(c, 0x0u);  // 00711B1A push 0x00
    c.edx = c.esp + 0x18u;  // 00711B1C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00711B20 push edx
    Push(c, c.edi);  // 00711B21 push edi
    W32(c.esp + 0x1B4u, 0x32u);  // 00711B22 mov dword ptr [esp+0x1B4], 0x32
    CallAt(c, R32(0x92220Cu), 0x00711B33);  // 00711B2D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00711B33 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00711B36 lea ecx, [esp+0x10]
    W32(c.esp + 0x1A4u, c.esi);  // 00711B3A mov [esp+0x1A4], esi
    CallAt(c, 0x0011D640, 0x00711B46);  // 00711B41 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00711B46 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 00711B4B mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 00711B51 push eax
    CallAt(c, 0x0011DB20, 0x00711B57);  // 00711B52 call 0x0011DB20
    c.esi = c.eax;  // 00711B57 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00711B59 add esp, 0x04
    if (c.esi == 0) {  // 00711B5E jnz 0x00711B65
        c.esi = 0x922E94u;  // 00711B60 mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00711B65 push 0x2D315AF3
    c.ecx = c.esi;  // 00711B6A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00711B71);  // 00711B6C call 0x0011DB70
    c.ebx = 0u;  // 00711B71 xor ebx, ebx
    if (c.eax == c.ebx) {  // 00711B75 jnz 0x00711BB0
        W32(c.esp + 0x40u, c.ebx);  // 00711B77 mov [esp+0x40], ebx
        W32(c.esp + 0x44u, c.ebx);  // 00711B7B mov [esp+0x44], ebx
        W32(c.esp + 0x48u, c.ebx);  // 00711B7F mov [esp+0x48], ebx
        c.ecx = c.esp + 0x40u;  // 00711B83 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00711B87 push ecx
        Push(c, 0x2D315AF3u);  // 00711B88 push 0x2D315AF3
        c.ecx = c.esi;  // 00711B8D mov ecx, esi
        W32(c.esp + 0x1ACu, 0x33u);  // 00711B8F mov dword ptr [esp+0x1AC], 0x33
        CallAt(c, 0x0045CC80, 0x00711B9F);  // 00711B9A call 0x0045CC80
        W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 00711B9F mov dword ptr [esp+0x1A4], 0xFFFFFFFF
        c.ebx = c.ebx;  // 00711BAA lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 00711BB0 mov esi, [eax]
    c.eax = R32(c.esi + 0x8u);  // 00711BB2 mov eax, [esi+0x08]
    c.ebp = 0x1u;  // 00711BB5 mov ebp, 0x01
    if (c.eax <= c.ebp) {  // 00711BBC jnbe 0x00711BC9
        Push(c, 0x5u);  // 00711BBE push 0x05
        Push(c, 0x2u);  // 00711BC0 push 0x02
        c.ecx = c.esi;  // 00711BC2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00711BC9);  // 00711BC4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00711BC9 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00711BCB add eax, 0x04
    c.eax = R32(c.eax);  // 00711BCE mov eax, [eax]
    Push(c, c.eax);  // 00711BD0 push eax
    CallAt(c, R32(0x92250Cu), 0x00711BD7);  // 00711BD1 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 00711BD7 add esp, 0x04
    c.eax = 0x54E3B2B6u;  // 00711BDA mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00711BDF push eax
    Push(c, c.ecx);  // 00711BE0 push ecx
    c.eax = c.esp;  // 00711BE1 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00711BE3 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00711BE7 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00711BEE);  // 00711BE9 call 0x0011E570
    c.esi = R32(0x921FDCu);  // 00711BEE mov esi, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00711BF4 add esp, 0x08
    if (c.esi != c.ebx) {  // 00711BF9 jz 0x00711C00
        c.esi = c.esi + 0x4u;  // 00711BFB add esi, 0x04
        goto loc_00711C02;  // 00711BFE jmp 0x00711C02
    }
    c.esi = 0u;  // 00711C00 xor esi, esi
loc_00711C02:
    c.edx = c.esp + 0x38u;  // 00711C02 lea edx, [esp+0x38]
    Push(c, 0x81C5D0u);  // 00711C06 push 0x81C5D0
    Push(c, c.edx);  // 00711C0B push edx
    CallAt(c, 0x0011D890, 0x00711C11);  // 00711C0C call 0x0011D890
    c.eax = R32(c.eax);  // 00711C11 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00711C13 mov ecx, [esi]
    Push(c, c.eax);  // 00711C15 push eax
    Push(c, c.ecx);  // 00711C16 push ecx
    CallAt(c, R32(0x9221A4u), 0x00711C1D);  // 00711C17 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 00711C1D mov eax, [0x00921FDC]
    Push(c, c.edi);  // 00711C22 push edi
    W8(c.eax + 0x94Cu, uint8_t(0x1u));  // 00711C23 mov byte ptr [eax+0x94C], 0x01
    CallAt(c, 0x0011DB20, 0x00711C2F);  // 00711C2A call 0x0011DB20
    c.esi = c.eax;  // 00711C2F mov esi, eax
    c.esp = c.esp + 0x14u;  // 00711C31 add esp, 0x14
    if (c.esi == c.ebx) {  // 00711C36 jnz 0x00711C3D
        c.esi = 0x922E94u;  // 00711C38 mov esi, 0x922E94
    }
    Push(c, 0xC17829FBu);  // 00711C3D push 0xC17829FB
    c.ecx = c.esi;  // 00711C42 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00711C49);  // 00711C44 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00711C4B jnz 0x00711C5A
        Push(c, c.ebx);  // 00711C4D push ebx
        Push(c, 0xC17829FBu);  // 00711C4E push 0xC17829FB
        c.ecx = c.esi;  // 00711C53 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00711C5A);  // 00711C55 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00711C5A mov eax, [eax]
    Push(c, c.eax);  // 00711C5C push eax
    CallAt(c, R32(0x9221A0u), 0x00711C63);  // 00711C5D call [0x009221A0]
    c.ecx = R32(0x922EC0u);  // 00711C63 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00711C69 add esp, 0x04
    Push(c, c.ecx);  // 00711C6C push ecx
    Push(c, c.ecx);  // 00711C6D push ecx
    c.eax = c.esp;  // 00711C6E mov eax, esp
    W32(c.eax, 0x3Du);  // 00711C70 mov dword ptr [eax], 0x3D
    c.edx = R32(0x921FDCu);  // 00711C76 mov edx, [0x00921FDC]
    W32(c.esp + 0x40u, c.esp);  // 00711C7C mov [esp+0x40], esp
    Push(c, c.ecx);  // 00711C80 push ecx
    c.ecx = R32(c.edx + 0x9CCu);  // 00711C81 mov ecx, [edx+0x9CC]
    c.eax = c.esp;  // 00711C87 mov eax, esp
    W32(c.eax, c.ecx);  // 00711C89 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00711C8B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 00711C91 mov eax, [edx+0x9CC]
    W32(c.esp + 0x44u, c.esp);  // 00711C97 mov [esp+0x44], esp
    Push(c, c.eax);  // 00711C9B push eax
    CallAt(c, 0x0011DB20, 0x00711CA1);  // 00711C9C call 0x0011DB20
    c.esi = c.eax;  // 00711CA1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00711CA3 add esp, 0x04
    if (c.esi == c.ebx) {  // 00711CA8 jnz 0x00711CAF
        c.esi = 0x922E94u;  // 00711CAA mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00711CAF push 0x2D315AF3
    c.ecx = c.esi;  // 00711CB4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00711CBB);  // 00711CB6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00711CBD jnz 0x00711CF2
        W32(c.esp + 0x4Cu, c.ebx);  // 00711CBF mov [esp+0x4C], ebx
        W32(c.esp + 0x50u, c.ebx);  // 00711CC3 mov [esp+0x50], ebx
        W32(c.esp + 0x54u, c.ebx);  // 00711CC7 mov [esp+0x54], ebx
        c.eax = c.esp + 0x4Cu;  // 00711CCB lea eax, [esp+0x4C]
        Push(c, c.eax);  // 00711CCF push eax
        Push(c, 0x2D315AF3u);  // 00711CD0 push 0x2D315AF3
        c.ecx = c.esi;  // 00711CD5 mov ecx, esi
        W32(c.esp + 0x1B8u, 0x34u);  // 00711CD7 mov dword ptr [esp+0x1B8], 0x34
        CallAt(c, 0x0045CC80, 0x00711CE7);  // 00711CE2 call 0x0045CC80
        W32(c.esp + 0x1B0u, 0xFFFFFFFFu);  // 00711CE7 mov dword ptr [esp+0x1B0], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00711CF2 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 00711CF7 jnbe 0x00711D04
        Push(c, 0x5u);  // 00711CF9 push 0x05
        Push(c, 0x2u);  // 00711CFB push 0x02
        c.ecx = c.esi;  // 00711CFD mov ecx, esi
        CallAt(c, 0x00015A90, 0x00711D04);  // 00711CFF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00711D04 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00711D06 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 00711D09 push ecx
    c.eax = c.eax + 0x4u;  // 00711D0A add eax, 0x04
    c.ecx = c.esp;  // 00711D0D mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00711D0F mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 00711D13 mov [ecx], edx
    CallAt(c, 0x0070F6C0, 0x00711D1A);  // 00711D15 call 0x0070F6C0
    goto loc_007130ED;  // 00711D1A jmp 0x007130ED
loc_00711D1F:
    Push(c, c.edi);  // 00711D1F push edi
    CallAt(c, 0x0011DB20, 0x00711D25);  // 00711D20 call 0x0011DB20
    c.ebp = c.eax;  // 00711D25 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00711D27 add esp, 0x04
    if (c.ebp == 0) {  // 00711D2C jnz 0x00711D33
        c.ebp = 0x922E94u;  // 00711D2E mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00711D33 push 0xF895A04C
    c.ecx = c.ebp;  // 00711D38 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00711D3F);  // 00711D3A call 0x0011DB70
    if (c.eax == 0) {  // 00711D41 jnz 0x00711D55
        c.eax = R32(0x922EC0u);  // 00711D43 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00711D48 push eax
        Push(c, 0xF895A04Cu);  // 00711D49 push 0xF895A04C
        c.ecx = c.ebp;  // 00711D4E mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00711D55);  // 00711D50 call 0x0011EA10
    }
    if (R32(c.eax) != 0x28u) goto loc_00712210;  // 00711D58 jnz 0x00712210
    Push(c, 0x7F5C18u);  // 00711D5E push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 00711D63 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00711D6C);  // 00711D67 call 0x0011EB50
    Push(c, 0x7F5C18u);  // 00711D6C push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 00711D71 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, 0x35u);  // 00711D75 mov dword ptr [esp+0x1A8], 0x35
    CallAt(c, 0x0011EB50, 0x00711D85);  // 00711D80 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00711D85 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00711D89 push eax
    c.ecx = c.esp + 0x1B0u;  // 00711D8A lea ecx, [esp+0x1B0]
    W8(c.esp + 0x1A8u, uint8_t(0x36u));  // 00711D91 mov byte ptr [esp+0x1A8], 0x36
    CallAt(c, 0x0011A170, 0x00711D9E);  // 00711D99 call 0x0011A170
    c.ecx = c.esp + 0x18u;  // 00711D9E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00711DA2 push ecx
    Push(c, c.eax);  // 00711DA3 push eax
    c.edx = c.esp + 0x40u;  // 00711DA4 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00711DA8 push edx
    W8(c.esp + 0x1B0u, uint8_t(0x37u));  // 00711DA9 mov byte ptr [esp+0x1B0], 0x37
    W32(c.esp + 0x24u, 0xC31A6BE8u);  // 00711DB1 mov dword ptr [esp+0x24], 0xC31A6BE8
    CallAt(c, 0x0011D8B0, 0x00711DBE);  // 00711DB9 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00711DBE mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00711DC4 add esp, 0x08
    Push(c, c.eax);  // 00711DC7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00711DC8 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00711DD3);  // 00711DCE call 0x004641E0
    c.ecx = c.eax;  // 00711DD3 mov ecx, eax
    CallAt(c, 0x00461030, 0x00711DDA);  // 00711DD5 call 0x00461030
    c.ebp = R32(c.eax);  // 00711DDA mov ebp, [eax]
    c.eax = c.esp + 0x14u;  // 00711DDC lea eax, [esp+0x14]
    Push(c, c.eax);  // 00711DE0 push eax
    c.ecx = c.esp + 0x1B4u;  // 00711DE1 lea ecx, [esp+0x1B4]
    Push(c, c.ecx);  // 00711DE8 push ecx
    c.edx = c.esp + 0x48u;  // 00711DE9 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00711DED push edx
    CallAt(c, 0x0011A500, 0x00711DF3);  // 00711DEE call 0x0011A500
    c.ebx = c.eax;  // 00711DF3 mov ebx, eax
    c.eax = c.esp + 0x1Cu;  // 00711DF5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00711DF9 push eax
    c.ecx = c.esp + 0x1C0u;  // 00711DFA lea ecx, [esp+0x1C0]
    Push(c, c.ecx);  // 00711E01 push ecx
    c.edx = c.esp + 0x68u;  // 00711E02 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00711E06 push edx
    CallAt(c, 0x0011A4A0, 0x00711E0C);  // 00711E07 call 0x0011A4A0
    Push(c, c.ebp);  // 00711E0C push ebp
    Push(c, c.ebx);  // 00711E0D push ebx
    Push(c, c.eax);  // 00711E0E push eax
    Push(c, 0x54E3B2B6u);  // 00711E0F push 0x54E3B2B6
    Push(c, c.edi);  // 00711E14 push edi
    CallAt(c, R32(0x9224C0u), 0x00711E1B);  // 00711E15 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00711E1B add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 00711E1E lea ecx, [esp+0x1C]
    W8(c.esp + 0x1A4u, uint8_t(0x36u));  // 00711E22 mov byte ptr [esp+0x1A4], 0x36
    CallAt(c, 0x0011D640, 0x00711E2F);  // 00711E2A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00711E2F lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t(0x35u));  // 00711E33 mov byte ptr [esp+0x1A4], 0x35
    CallAt(c, 0x0011D640, 0x00711E40);  // 00711E3B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00711E40 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 00711E44 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00711E54);  // 00711E4F call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00711E54 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00711E59 push eax
    Push(c, c.ecx);  // 00711E5A push ecx
    c.eax = c.esp;  // 00711E5B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00711E5D mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00711E61 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00711E68);  // 00711E63 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 00711E68 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00711E6D add esp, 0x08
    if (c.eax != 0) {  // 00711E72 jz 0x00711E79
        c.eax = c.eax + 0x4u;  // 00711E74 add eax, 0x04
        goto loc_00711E7B;  // 00711E77 jmp 0x00711E7B
    }
    c.eax = 0u;  // 00711E79 xor eax, eax
loc_00711E7B:
    c.ecx = R32(0x8CBCF0u);  // 00711E7B mov ecx, [0x008CBCF0]
    c.eax = R32(c.eax);  // 00711E81 mov eax, [eax]
    Push(c, c.ecx);  // 00711E83 push ecx
    Push(c, c.eax);  // 00711E84 push eax
    CallAt(c, R32(0x9225CCu), 0x00711E8B);  // 00711E85 call [0x009225CC]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x1C0u)));  // 00711E8B cvtsi2ss xmm0, [esp+0x1C0]
    FstpF(c, c.esp + 0x88u);  // 00711E94 fstp [esp+0x88]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x88u);  // 00711E9B divss xmm0, [esp+0x88]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00711EA4 movss [esp+0x84], xmm0
    c.edx = R32(c.esp + 0x84u);  // 00711EAD mov edx, [esp+0x84]
    c.esp = c.esp + 0x8u;  // 00711EB4 add esp, 0x08
    c.ebx = 0u;  // 00711EB7 xor ebx, ebx
    W32(c.esp + 0x18u, c.edx);  // 00711EB9 mov [esp+0x18], edx
    c.ecx = c.ecx;  // 00711EBD lea ecx, [ecx]
loc_00711EC0:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00711EC0 movss xmm1, dword ptr [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00711EC6 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00711ECD jbe 0x00711ED6
        c.eax = 0x1u;  // 00711ECF mov eax, 0x01
        goto loc_00711ED8;  // 00711ED4 jmp 0x00711ED8
    }
    c.eax = 0u;  // 00711ED6 xor eax, eax
loc_00711ED8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00711ED8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00711EE3 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x14u;  // 00711EE7 lea ecx, [esp+0x14]
    Push(c, 0x7F5C18u);  // 00711EEB push 0x7F5C18
    if (EvenParity(ua & ub)) {  // 00711EF0 jnp 0x0071206A
        CallAt(c, 0x0011EB50, 0x00711EFB);  // 00711EF6 call 0x0011EB50
        Push(c, 0x7F5C18u);  // 00711EFB push 0x7F5C18
        c.ecx = c.esp + 0x14u;  // 00711F00 lea ecx, [esp+0x14]
        W32(c.esp + 0x1A8u, 0x38u);  // 00711F04 mov dword ptr [esp+0x1A8], 0x38
        CallAt(c, 0x0011EB50, 0x00711F14);  // 00711F0F call 0x0011EB50
        c.eax = c.esp + 0x84u;  // 00711F14 lea eax, [esp+0x84]
        Push(c, c.eax);  // 00711F1B push eax
        c.ecx = c.esp + 0x1B0u;  // 00711F1C lea ecx, [esp+0x1B0]
        W8(c.esp + 0x1A8u, uint8_t(0x39u));  // 00711F23 mov byte ptr [esp+0x1A8], 0x39
        CallAt(c, 0x0011A170, 0x00711F30);  // 00711F2B call 0x0011A170
        c.ecx = c.esp + 0x1Cu;  // 00711F30 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00711F34 push ecx
        Push(c, c.eax);  // 00711F35 push eax
        c.edx = c.esp + 0x40u;  // 00711F36 lea edx, [esp+0x40]
        Push(c, c.edx);  // 00711F3A push edx
        W8(c.esp + 0x1B0u, uint8_t(0x3Au));  // 00711F3B mov byte ptr [esp+0x1B0], 0x3A
        W32(c.esp + 0x28u, 0xA9B0C699u);  // 00711F43 mov dword ptr [esp+0x28], 0xA9B0C699
        CallAt(c, 0x0011D8B0, 0x00711F50);  // 00711F4B call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 00711F50 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00711F56 add esp, 0x08
        Push(c, c.eax);  // 00711F59 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00711F5A add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x00711F65);  // 00711F60 call 0x004641E0
        c.ecx = c.eax;  // 00711F65 mov ecx, eax
        CallAt(c, 0x00461030, 0x00711F6C);  // 00711F67 call 0x00461030
        c.ebp = R32(c.eax);  // 00711F6C mov ebp, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 00711F6E movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x14u;  // 00711F76 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00711F7A push eax
        c.ecx = c.esp + 0x30u;  // 00711F7B lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00711F7F push ecx
        Push(c, c.esi);  // 00711F80 push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00711F81 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00711F87 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00711F8D movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x00711F99);  // 00711F93 call [0x00922620]
        c.edx = R32(c.esp + 0x38u);  // 00711F99 mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x3Cu);  // 00711F9D mov eax, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00711FA1 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x40u);  // 00711FA9 mov ecx, [esp+0x40]
        W32(c.esp + 0x4Cu, c.edx);  // 00711FAD mov [esp+0x4C], edx
        c.edx = c.esp + 0x1Cu;  // 00711FB1 lea edx, [esp+0x1C]
        W32(c.esp + 0x50u, c.eax);  // 00711FB5 mov [esp+0x50], eax
        Push(c, c.edx);  // 00711FB9 push edx
        c.eax = c.esp + 0x30u;  // 00711FBA lea eax, [esp+0x30]
        Push(c, c.eax);  // 00711FBE push eax
        Push(c, c.esi);  // 00711FBF push esi
        W32(c.esp + 0x60u, c.ecx);  // 00711FC0 mov [esp+0x60], ecx
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00711FC4 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00711FCA movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00711FD0 movss [esp+0x40], xmm0
        CallAt(c, R32(0x92261Cu), 0x00711FDC);  // 00711FD6 call [0x0092261C]
        c.ecx = R32(c.esp + 0x38u);  // 00711FDC mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00711FE0 mov edx, [esp+0x3C]
        c.eax = R32(c.esp + 0x40u);  // 00711FE4 mov eax, [esp+0x40]
        Push(c, c.ebp);  // 00711FE8 push ebp
        W32(c.esp + 0x70u, c.ecx);  // 00711FE9 mov [esp+0x70], ecx
        c.ecx = c.esp + 0x5Cu;  // 00711FED lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00711FF1 push ecx
        W32(c.esp + 0x78u, c.edx);  // 00711FF2 mov [esp+0x78], edx
        c.edx = c.esp + 0x74u;  // 00711FF6 lea edx, [esp+0x74]
        Push(c, c.edx);  // 00711FFA push edx
        Push(c, 0x54E3B2B6u);  // 00711FFB push 0x54E3B2B6
        Push(c, c.edi);  // 00712000 push edi
        W32(c.esp + 0x88u, c.eax);  // 00712001 mov [esp+0x88], eax
        CallAt(c, R32(0x9224C0u), 0x0071200E);  // 00712008 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0071200E add esp, 0x2C
        c.ecx = c.esp + 0x84u;  // 00712011 lea ecx, [esp+0x84]
        W8(c.esp + 0x1A4u, uint8_t(0x39u));  // 00712018 mov byte ptr [esp+0x1A4], 0x39
        CallAt(c, 0x0011D640, 0x00712025);  // 00712020 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00712025 lea ecx, [esp+0x10]
        W8(c.esp + 0x1A4u, uint8_t(0x38u));  // 00712029 mov byte ptr [esp+0x1A4], 0x38
        CallAt(c, 0x0011D640, 0x00712036);  // 00712031 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00712036 lea ecx, [esp+0x14]
        W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 0071203A mov dword ptr [esp+0x1A4], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0071204A);  // 00712045 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0071204A mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0071204F push eax
        Push(c, c.ecx);  // 00712050 push ecx
        c.eax = c.esp;  // 00712051 mov eax, esp
        W32(c.esp + 0xC0u, c.esp);  // 00712053 mov [esp+0xC0], esp
        W32(c.eax, c.edi);  // 0071205A mov [eax], edi
        CallAt(c, 0x0011E570, 0x00712061);  // 0071205C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00712061 add esp, 0x08
        c.ebx = c.ebx + 1u;  // 00712064 inc ebx
        goto loc_00711EC0;  // 00712065 jmp 0x00711EC0
    }
    CallAt(c, 0x0011EB50, 0x0071206F);  // 0071206A call 0x0011EB50
    Push(c, 0x7F5C18u);  // 0071206F push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 00712074 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, 0x3Bu);  // 00712078 mov dword ptr [esp+0x1A8], 0x3B
    CallAt(c, 0x0011EB50, 0x00712088);  // 00712083 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00712088 lea eax, [esp+0x1C]
    SetLow8(c.ebx, 0x3Cu);  // 0071208C mov bl, 0x3C
    Push(c, c.eax);  // 0071208E push eax
    c.ecx = c.esp + 0x1B0u;  // 0071208F lea ecx, [esp+0x1B0]
    W8(c.esp + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 00712096 mov byte ptr [esp+0x1A8], bl
    CallAt(c, 0x0011A170, 0x007120A2);  // 0071209D call 0x0011A170
    c.ecx = c.esp + 0x18u;  // 007120A2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007120A6 push ecx
    Push(c, c.eax);  // 007120A7 push eax
    c.edx = c.esp + 0x40u;  // 007120A8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 007120AC push edx
    W8(c.esp + 0x1B0u, uint8_t(0x3Du));  // 007120AD mov byte ptr [esp+0x1B0], 0x3D
    W32(c.esp + 0x24u, 0x634D660Cu);  // 007120B5 mov dword ptr [esp+0x24], 0x634D660C
    CallAt(c, 0x0011D8B0, 0x007120C2);  // 007120BD call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 007120C2 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007120C8 add esp, 0x08
    Push(c, c.eax);  // 007120CB push eax
    c.ecx = c.ecx + 0x19Cu;  // 007120CC add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x007120D7);  // 007120D2 call 0x004641E0
    c.ecx = c.eax;  // 007120D7 mov ecx, eax
    CallAt(c, 0x00461030, 0x007120DE);  // 007120D9 call 0x00461030
    c.ebp = R32(c.eax);  // 007120DE mov ebp, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 007120E0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 007120E8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007120EC push eax
    c.ecx = c.esp + 0x30u;  // 007120ED lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 007120F1 push ecx
    Push(c, c.esi);  // 007120F2 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007120F3 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007120F9 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007120FF movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x0071210B);  // 00712105 call [0x00922620]
    c.edx = R32(c.esp + 0x38u);  // 0071210B mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 0071210F mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712113 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x40u);  // 0071211B mov ecx, [esp+0x40]
    W32(c.esp + 0x4Cu, c.edx);  // 0071211F mov [esp+0x4C], edx
    c.edx = c.esp + 0x1Cu;  // 00712123 lea edx, [esp+0x1C]
    W32(c.esp + 0x50u, c.eax);  // 00712127 mov [esp+0x50], eax
    Push(c, c.edx);  // 0071212B push edx
    c.eax = c.esp + 0x30u;  // 0071212C lea eax, [esp+0x30]
    Push(c, c.eax);  // 00712130 push eax
    Push(c, c.esi);  // 00712131 push esi
    W32(c.esp + 0x60u, c.ecx);  // 00712132 mov [esp+0x60], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712136 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071213C movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712142 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071214E);  // 00712148 call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 0071214E mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00712152 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 00712156 mov eax, [esp+0x40]
    Push(c, c.ebp);  // 0071215A push ebp
    W32(c.esp + 0x70u, c.ecx);  // 0071215B mov [esp+0x70], ecx
    c.ecx = c.esp + 0x5Cu;  // 0071215F lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00712163 push ecx
    W32(c.esp + 0x78u, c.edx);  // 00712164 mov [esp+0x78], edx
    c.edx = c.esp + 0x74u;  // 00712168 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0071216C push edx
    Push(c, 0x54E3B2B6u);  // 0071216D push 0x54E3B2B6
    Push(c, c.edi);  // 00712172 push edi
    W32(c.esp + 0x88u, c.eax);  // 00712173 mov [esp+0x88], eax
    CallAt(c, R32(0x9224C0u), 0x00712180);  // 0071217A call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00712180 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 00712183 lea ecx, [esp+0x1C]
    W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 00712187 mov byte ptr [esp+0x1A4], bl
    CallAt(c, 0x0011D640, 0x00712193);  // 0071218E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00712193 lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t(0x3Bu));  // 00712197 mov byte ptr [esp+0x1A4], 0x3B
    CallAt(c, 0x0011D640, 0x007121A4);  // 0071219F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007121A4 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 007121A8 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007121B8);  // 007121B3 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 007121B8 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 007121BD push eax
    Push(c, c.ecx);  // 007121BE push ecx
    c.eax = c.esp;  // 007121BF mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 007121C1 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 007121C5 mov [eax], edi
    CallAt(c, 0x0011E570, 0x007121CC);  // 007121C7 call 0x0011E570
    c.eax = R32(0x922EC0u);  // 007121CC mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 007121D1 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 007121D4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007121D8 push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 007121D9 mov [esp+0x1C], eax
    c.edx = c.esp + 0x20u;  // 007121DD lea edx, [esp+0x20]
    Push(c, c.edx);  // 007121E1 push edx
    c.eax = c.esp + 0x1B8u;  // 007121E2 lea eax, [esp+0x1B8]
    Push(c, c.eax);  // 007121E9 push eax
    Push(c, c.ecx);  // 007121EA push ecx
    c.eax = c.esp;  // 007121EB mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 007121ED mov [esp+0x48], esp
    Push(c, 0x70F6C0u);  // 007121F1 push 0x70F6C0
    Push(c, 0x0u);  // 007121F6 push 0x00
    Push(c, 0x0u);  // 007121F8 push 0x00
    Push(c, 0x0u);  // 007121FA push 0x00
    Push(c, 0x0u);  // 007121FC push 0x00
    W32(c.esp + 0x40u, 0x1u);  // 007121FE mov dword ptr [esp+0x40], 0x01
    W32(c.eax, c.edi);  // 00712206 mov [eax], edi
    CallAt(c, 0x00660240, 0x0071220D);  // 00712208 call 0x00660240
    c.esp = c.esp + 0x24u;  // 0071220D add esp, 0x24
loc_00712210:
    Push(c, c.edi);  // 00712210 push edi
    CallAt(c, 0x0011DB20, 0x00712216);  // 00712211 call 0x0011DB20
    c.ebp = c.eax;  // 00712216 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00712218 add esp, 0x04
    if (c.ebp == 0) {  // 0071221D jnz 0x00712224
        c.ebp = 0x922E94u;  // 0071221F mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00712224 push 0xF895A04C
    c.ecx = c.ebp;  // 00712229 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00712230);  // 0071222B call 0x0011DB70
    if (c.eax == 0) {  // 00712232 jnz 0x00712246
        c.eax = R32(0x922EC0u);  // 00712234 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00712239 push eax
        Push(c, 0xF895A04Cu);  // 0071223A push 0xF895A04C
        c.ecx = c.ebp;  // 0071223F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00712246);  // 00712241 call 0x0011EA10
    }
    if (R32(c.eax) != 0x29u) goto loc_00712760;  // 00712249 jnz 0x00712760
    Push(c, 0x7F5C18u);  // 0071224F push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 00712254 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071225D);  // 00712258 call 0x0011EB50
    Push(c, 0x7F5C18u);  // 0071225D push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 00712262 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, 0x3Eu);  // 00712266 mov dword ptr [esp+0x1A8], 0x3E
    CallAt(c, 0x0011EB50, 0x00712276);  // 00712271 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00712276 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071227A push ecx
    SetLow8(c.ebx, 0x3Fu);  // 0071227B mov bl, 0x3F
    c.ecx = c.esp + 0x1B0u;  // 0071227D lea ecx, [esp+0x1B0]
    W8(c.esp + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 00712284 mov byte ptr [esp+0x1A8], bl
    CallAt(c, 0x0011A170, 0x00712290);  // 0071228B call 0x0011A170
    c.edx = c.esp + 0x18u;  // 00712290 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00712294 push edx
    Push(c, c.eax);  // 00712295 push eax
    c.eax = c.esp + 0x40u;  // 00712296 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0071229A push eax
    W8(c.esp + 0x1B0u, uint8_t(0x40u));  // 0071229B mov byte ptr [esp+0x1B0], 0x40
    W32(c.esp + 0x24u, 0xC31A13E8u);  // 007122A3 mov dword ptr [esp+0x24], 0xC31A13E8
    CallAt(c, 0x0011D8B0, 0x007122B0);  // 007122AB call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 007122B0 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007122B6 add esp, 0x08
    Push(c, c.eax);  // 007122B9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 007122BA add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x007122C5);  // 007122C0 call 0x004641E0
    c.ecx = c.eax;  // 007122C5 mov ecx, eax
    CallAt(c, 0x00461030, 0x007122CC);  // 007122C7 call 0x00461030
    LoadSS(c, 0, R32(0x922EB8u));  // 007122CC movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax);  // 007122D4 mov ebp, [eax]
    c.ecx = c.esp + 0x14u;  // 007122D6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007122DA push ecx
    c.edx = c.esp + 0x30u;  // 007122DB lea edx, [esp+0x30]
    Push(c, c.edx);  // 007122DF push edx
    Push(c, c.esi);  // 007122E0 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007122E1 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007122E7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007122ED movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x007122F9);  // 007122F3 call [0x00922620]
    c.eax = R32(c.esp + 0x38u);  // 007122F9 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 007122FD mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712301 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x40u);  // 00712309 mov edx, [esp+0x40]
    W32(c.esp + 0x4Cu, c.eax);  // 0071230D mov [esp+0x4C], eax
    c.eax = c.esp + 0x1Cu;  // 00712311 lea eax, [esp+0x1C]
    W32(c.esp + 0x50u, c.ecx);  // 00712315 mov [esp+0x50], ecx
    Push(c, c.eax);  // 00712319 push eax
    c.ecx = c.esp + 0x30u;  // 0071231A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0071231E push ecx
    Push(c, c.esi);  // 0071231F push esi
    W32(c.esp + 0x60u, c.edx);  // 00712320 mov [esp+0x60], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712324 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071232A movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712330 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071233C);  // 00712336 call [0x0092261C]
    c.edx = R32(c.esp + 0x38u);  // 0071233C mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00712340 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 00712344 mov ecx, [esp+0x40]
    Push(c, c.ebp);  // 00712348 push ebp
    W32(c.esp + 0x70u, c.edx);  // 00712349 mov [esp+0x70], edx
    c.edx = c.esp + 0x5Cu;  // 0071234D lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00712351 push edx
    W32(c.esp + 0x78u, c.eax);  // 00712352 mov [esp+0x78], eax
    c.eax = c.esp + 0x74u;  // 00712356 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0071235A push eax
    Push(c, 0x54E3B2B6u);  // 0071235B push 0x54E3B2B6
    Push(c, c.edi);  // 00712360 push edi
    W32(c.esp + 0x88u, c.ecx);  // 00712361 mov [esp+0x88], ecx
    CallAt(c, R32(0x9224C0u), 0x0071236E);  // 00712368 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0071236E add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 00712371 lea ecx, [esp+0x1C]
    W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 00712375 mov byte ptr [esp+0x1A4], bl
    CallAt(c, 0x0011D640, 0x00712381);  // 0071237C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00712381 lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t(0x3Eu));  // 00712385 mov byte ptr [esp+0x1A4], 0x3E
    CallAt(c, 0x0011D640, 0x00712392);  // 0071238D call 0x0011D640
    W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 00712392 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0071239D lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x007123A6);  // 007123A1 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 007123A6 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 007123AB push eax
    Push(c, c.ecx);  // 007123AC push ecx
    c.eax = c.esp;  // 007123AD mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 007123AF mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 007123B3 mov [eax], edi
    CallAt(c, 0x0011E570, 0x007123BA);  // 007123B5 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 007123BA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007123BF add esp, 0x08
    if (c.eax != 0) {  // 007123C4 jz 0x007123CB
        c.eax = c.eax + 0x4u;  // 007123C6 add eax, 0x04
        goto loc_007123CD;  // 007123C9 jmp 0x007123CD
    }
    c.eax = 0u;  // 007123CB xor eax, eax
loc_007123CD:
    c.ecx = R32(0x8CBD14u);  // 007123CD mov ecx, [0x008CBD14]
    c.eax = R32(c.eax);  // 007123D3 mov eax, [eax]
    Push(c, c.ecx);  // 007123D5 push ecx
    Push(c, c.eax);  // 007123D6 push eax
    CallAt(c, R32(0x9225CCu), 0x007123DD);  // 007123D7 call [0x009225CC]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x1C0u)));  // 007123DD cvtsi2ss xmm0, [esp+0x1C0]
    FstpF(c, c.esp + 0x88u);  // 007123E6 fstp [esp+0x88]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x88u);  // 007123ED divss xmm0, [esp+0x88]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 007123F6 movss [esp+0x84], xmm0
    c.edx = R32(c.esp + 0x84u);  // 007123FF mov edx, [esp+0x84]
    c.esp = c.esp + 0x8u;  // 00712406 add esp, 0x08
    c.ebx = 0u;  // 00712409 xor ebx, ebx
    W32(c.esp + 0x18u, c.edx);  // 0071240B mov [esp+0x18], edx
loc_00712410:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00712410 movss xmm1, dword ptr [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00712416 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0071241D jbe 0x00712426
        c.eax = 0x1u;  // 0071241F mov eax, 0x01
        goto loc_00712428;  // 00712424 jmp 0x00712428
    }
    c.eax = 0u;  // 00712426 xor eax, eax
loc_00712428:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00712428 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00712433 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x14u;  // 00712437 lea ecx, [esp+0x14]
    Push(c, 0x7F5C18u);  // 0071243B push 0x7F5C18
    if (EvenParity(ua & ub)) {  // 00712440 jnp 0x007125BA
        CallAt(c, 0x0011EB50, 0x0071244B);  // 00712446 call 0x0011EB50
        Push(c, 0x7F5C18u);  // 0071244B push 0x7F5C18
        c.ecx = c.esp + 0x14u;  // 00712450 lea ecx, [esp+0x14]
        W32(c.esp + 0x1A8u, 0x41u);  // 00712454 mov dword ptr [esp+0x1A8], 0x41
        CallAt(c, 0x0011EB50, 0x00712464);  // 0071245F call 0x0011EB50
        c.eax = c.esp + 0x84u;  // 00712464 lea eax, [esp+0x84]
        Push(c, c.eax);  // 0071246B push eax
        c.ecx = c.esp + 0x1B0u;  // 0071246C lea ecx, [esp+0x1B0]
        W8(c.esp + 0x1A8u, uint8_t(0x42u));  // 00712473 mov byte ptr [esp+0x1A8], 0x42
        CallAt(c, 0x0011A170, 0x00712480);  // 0071247B call 0x0011A170
        c.ecx = c.esp + 0x1Cu;  // 00712480 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00712484 push ecx
        Push(c, c.eax);  // 00712485 push eax
        c.edx = c.esp + 0x40u;  // 00712486 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0071248A push edx
        W8(c.esp + 0x1B0u, uint8_t(0x43u));  // 0071248B mov byte ptr [esp+0x1B0], 0x43
        W32(c.esp + 0x28u, 0xA9B0C687u);  // 00712493 mov dword ptr [esp+0x28], 0xA9B0C687
        CallAt(c, 0x0011D8B0, 0x007124A0);  // 0071249B call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 007124A0 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 007124A6 add esp, 0x08
        Push(c, c.eax);  // 007124A9 push eax
        c.ecx = c.ecx + 0x19Cu;  // 007124AA add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x007124B5);  // 007124B0 call 0x004641E0
        c.ecx = c.eax;  // 007124B5 mov ecx, eax
        CallAt(c, 0x00461030, 0x007124BC);  // 007124B7 call 0x00461030
        c.ebp = R32(c.eax);  // 007124BC mov ebp, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 007124BE movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x14u;  // 007124C6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 007124CA push eax
        c.ecx = c.esp + 0x30u;  // 007124CB lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 007124CF push ecx
        Push(c, c.esi);  // 007124D0 push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007124D1 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007124D7 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007124DD movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x007124E9);  // 007124E3 call [0x00922620]
        c.edx = R32(c.esp + 0x38u);  // 007124E9 mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x3Cu);  // 007124ED mov eax, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 007124F1 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x40u);  // 007124F9 mov ecx, [esp+0x40]
        W32(c.esp + 0x4Cu, c.edx);  // 007124FD mov [esp+0x4C], edx
        c.edx = c.esp + 0x1Cu;  // 00712501 lea edx, [esp+0x1C]
        W32(c.esp + 0x50u, c.eax);  // 00712505 mov [esp+0x50], eax
        Push(c, c.edx);  // 00712509 push edx
        c.eax = c.esp + 0x30u;  // 0071250A lea eax, [esp+0x30]
        Push(c, c.eax);  // 0071250E push eax
        Push(c, c.esi);  // 0071250F push esi
        W32(c.esp + 0x60u, c.ecx);  // 00712510 mov [esp+0x60], ecx
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712514 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071251A movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712520 movss [esp+0x40], xmm0
        CallAt(c, R32(0x92261Cu), 0x0071252C);  // 00712526 call [0x0092261C]
        c.ecx = R32(c.esp + 0x38u);  // 0071252C mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00712530 mov edx, [esp+0x3C]
        c.eax = R32(c.esp + 0x40u);  // 00712534 mov eax, [esp+0x40]
        Push(c, c.ebp);  // 00712538 push ebp
        W32(c.esp + 0x70u, c.ecx);  // 00712539 mov [esp+0x70], ecx
        c.ecx = c.esp + 0x5Cu;  // 0071253D lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00712541 push ecx
        W32(c.esp + 0x78u, c.edx);  // 00712542 mov [esp+0x78], edx
        c.edx = c.esp + 0x74u;  // 00712546 lea edx, [esp+0x74]
        Push(c, c.edx);  // 0071254A push edx
        Push(c, 0x54E3B2B6u);  // 0071254B push 0x54E3B2B6
        Push(c, c.edi);  // 00712550 push edi
        W32(c.esp + 0x88u, c.eax);  // 00712551 mov [esp+0x88], eax
        CallAt(c, R32(0x9224C0u), 0x0071255E);  // 00712558 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0071255E add esp, 0x2C
        c.ecx = c.esp + 0x84u;  // 00712561 lea ecx, [esp+0x84]
        W8(c.esp + 0x1A4u, uint8_t(0x42u));  // 00712568 mov byte ptr [esp+0x1A4], 0x42
        CallAt(c, 0x0011D640, 0x00712575);  // 00712570 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00712575 lea ecx, [esp+0x10]
        W8(c.esp + 0x1A4u, uint8_t(0x41u));  // 00712579 mov byte ptr [esp+0x1A4], 0x41
        CallAt(c, 0x0011D640, 0x00712586);  // 00712581 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00712586 lea ecx, [esp+0x14]
        W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 0071258A mov dword ptr [esp+0x1A4], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0071259A);  // 00712595 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0071259A mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0071259F push eax
        Push(c, c.ecx);  // 007125A0 push ecx
        c.eax = c.esp;  // 007125A1 mov eax, esp
        W32(c.esp + 0xC0u, c.esp);  // 007125A3 mov [esp+0xC0], esp
        W32(c.eax, c.edi);  // 007125AA mov [eax], edi
        CallAt(c, 0x0011E570, 0x007125B1);  // 007125AC call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007125B1 add esp, 0x08
        c.ebx = c.ebx + 1u;  // 007125B4 inc ebx
        goto loc_00712410;  // 007125B5 jmp 0x00712410
    }
    CallAt(c, 0x0011EB50, 0x007125BF);  // 007125BA call 0x0011EB50
    Push(c, 0x7F5C18u);  // 007125BF push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 007125C4 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, 0x44u);  // 007125C8 mov dword ptr [esp+0x1A8], 0x44
    CallAt(c, 0x0011EB50, 0x007125D8);  // 007125D3 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 007125D8 lea eax, [esp+0x1C]
    SetLow8(c.ebx, 0x45u);  // 007125DC mov bl, 0x45
    Push(c, c.eax);  // 007125DE push eax
    c.ecx = c.esp + 0x1B0u;  // 007125DF lea ecx, [esp+0x1B0]
    W8(c.esp + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 007125E6 mov byte ptr [esp+0x1A8], bl
    CallAt(c, 0x0011A170, 0x007125F2);  // 007125ED call 0x0011A170
    c.ecx = c.esp + 0x18u;  // 007125F2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007125F6 push ecx
    Push(c, c.eax);  // 007125F7 push eax
    c.edx = c.esp + 0x40u;  // 007125F8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 007125FC push edx
    W8(c.esp + 0x1B0u, uint8_t(0x46u));  // 007125FD mov byte ptr [esp+0x1B0], 0x46
    W32(c.esp + 0x24u, 0x6342660Cu);  // 00712605 mov dword ptr [esp+0x24], 0x6342660C
    CallAt(c, 0x0011D8B0, 0x00712612);  // 0071260D call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00712612 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00712618 add esp, 0x08
    Push(c, c.eax);  // 0071261B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0071261C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00712627);  // 00712622 call 0x004641E0
    c.ecx = c.eax;  // 00712627 mov ecx, eax
    CallAt(c, 0x00461030, 0x0071262E);  // 00712629 call 0x00461030
    c.ebp = R32(c.eax);  // 0071262E mov ebp, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712630 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 00712638 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0071263C push eax
    c.ecx = c.esp + 0x30u;  // 0071263D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00712641 push ecx
    Push(c, c.esi);  // 00712642 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712643 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712649 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0071264F movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x0071265B);  // 00712655 call [0x00922620]
    c.edx = R32(c.esp + 0x38u);  // 0071265B mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 0071265F mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712663 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x40u);  // 0071266B mov ecx, [esp+0x40]
    W32(c.esp + 0x4Cu, c.edx);  // 0071266F mov [esp+0x4C], edx
    c.edx = c.esp + 0x1Cu;  // 00712673 lea edx, [esp+0x1C]
    W32(c.esp + 0x50u, c.eax);  // 00712677 mov [esp+0x50], eax
    Push(c, c.edx);  // 0071267B push edx
    c.eax = c.esp + 0x30u;  // 0071267C lea eax, [esp+0x30]
    Push(c, c.eax);  // 00712680 push eax
    Push(c, c.esi);  // 00712681 push esi
    W32(c.esp + 0x60u, c.ecx);  // 00712682 mov [esp+0x60], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712686 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071268C movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712692 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071269E);  // 00712698 call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 0071269E mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 007126A2 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 007126A6 mov eax, [esp+0x40]
    Push(c, c.ebp);  // 007126AA push ebp
    W32(c.esp + 0x70u, c.ecx);  // 007126AB mov [esp+0x70], ecx
    c.ecx = c.esp + 0x5Cu;  // 007126AF lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 007126B3 push ecx
    W32(c.esp + 0x78u, c.edx);  // 007126B4 mov [esp+0x78], edx
    c.edx = c.esp + 0x74u;  // 007126B8 lea edx, [esp+0x74]
    Push(c, c.edx);  // 007126BC push edx
    Push(c, 0x54E3B2B6u);  // 007126BD push 0x54E3B2B6
    Push(c, c.edi);  // 007126C2 push edi
    W32(c.esp + 0x88u, c.eax);  // 007126C3 mov [esp+0x88], eax
    CallAt(c, R32(0x9224C0u), 0x007126D0);  // 007126CA call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 007126D0 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 007126D3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 007126D7 mov byte ptr [esp+0x1A4], bl
    CallAt(c, 0x0011D640, 0x007126E3);  // 007126DE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007126E3 lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t(0x44u));  // 007126E7 mov byte ptr [esp+0x1A4], 0x44
    CallAt(c, 0x0011D640, 0x007126F4);  // 007126EF call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007126F4 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 007126F8 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00712708);  // 00712703 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00712708 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0071270D push eax
    Push(c, c.ecx);  // 0071270E push ecx
    c.eax = c.esp;  // 0071270F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00712711 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00712715 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071271C);  // 00712717 call 0x0011E570
    c.eax = R32(0x922EC0u);  // 0071271C mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 00712721 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00712724 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00712728 push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 00712729 mov [esp+0x1C], eax
    c.edx = c.esp + 0x20u;  // 0071272D lea edx, [esp+0x20]
    Push(c, c.edx);  // 00712731 push edx
    c.eax = c.esp + 0x1B8u;  // 00712732 lea eax, [esp+0x1B8]
    Push(c, c.eax);  // 00712739 push eax
    Push(c, c.ecx);  // 0071273A push ecx
    c.eax = c.esp;  // 0071273B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0071273D mov [esp+0x48], esp
    Push(c, 0x70F6C0u);  // 00712741 push 0x70F6C0
    Push(c, 0x0u);  // 00712746 push 0x00
    Push(c, 0x0u);  // 00712748 push 0x00
    Push(c, 0x0u);  // 0071274A push 0x00
    Push(c, 0x0u);  // 0071274C push 0x00
    W32(c.esp + 0x40u, 0x1u);  // 0071274E mov dword ptr [esp+0x40], 0x01
    W32(c.eax, c.edi);  // 00712756 mov [eax], edi
    CallAt(c, 0x00660240, 0x0071275D);  // 00712758 call 0x00660240
    c.esp = c.esp + 0x24u;  // 0071275D add esp, 0x24
loc_00712760:
    Push(c, c.edi);  // 00712760 push edi
    CallAt(c, 0x0011DB20, 0x00712766);  // 00712761 call 0x0011DB20
    c.ebp = c.eax;  // 00712766 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00712768 add esp, 0x04
    if (c.ebp == 0) {  // 0071276D jnz 0x00712774
        c.ebp = 0x922E94u;  // 0071276F mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00712774 push 0xF895A04C
    c.ecx = c.ebp;  // 00712779 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00712780);  // 0071277B call 0x0011DB70
    if (c.eax == 0) {  // 00712782 jnz 0x00712796
        c.eax = R32(0x922EC0u);  // 00712784 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00712789 push eax
        Push(c, 0xF895A04Cu);  // 0071278A push 0xF895A04C
        c.ecx = c.ebp;  // 0071278F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00712796);  // 00712791 call 0x0011EA10
    }
    if (R32(c.eax) != 0x32u) goto loc_00712CB0;  // 00712799 jnz 0x00712CB0
    Push(c, 0x7F5C18u);  // 0071279F push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 007127A4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007127AD);  // 007127A8 call 0x0011EB50
    Push(c, 0x7F5C18u);  // 007127AD push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 007127B2 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, 0x47u);  // 007127B6 mov dword ptr [esp+0x1A8], 0x47
    CallAt(c, 0x0011EB50, 0x007127C6);  // 007127C1 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 007127C6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007127CA push ecx
    SetLow8(c.ebx, 0x48u);  // 007127CB mov bl, 0x48
    c.ecx = c.esp + 0x1B0u;  // 007127CD lea ecx, [esp+0x1B0]
    W8(c.esp + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 007127D4 mov byte ptr [esp+0x1A8], bl
    CallAt(c, 0x0011A170, 0x007127E0);  // 007127DB call 0x0011A170
    c.edx = c.esp + 0x18u;  // 007127E0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007127E4 push edx
    Push(c, c.eax);  // 007127E5 push eax
    c.eax = c.esp + 0x40u;  // 007127E6 lea eax, [esp+0x40]
    Push(c, c.eax);  // 007127EA push eax
    W8(c.esp + 0x1B0u, uint8_t(0x49u));  // 007127EB mov byte ptr [esp+0x1B0], 0x49
    W32(c.esp + 0x24u, 0x1B5047FBu);  // 007127F3 mov dword ptr [esp+0x24], 0x1B5047FB
    CallAt(c, 0x0011D8B0, 0x00712800);  // 007127FB call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00712800 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00712806 add esp, 0x08
    Push(c, c.eax);  // 00712809 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0071280A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00712815);  // 00712810 call 0x004641E0
    c.ecx = c.eax;  // 00712815 mov ecx, eax
    CallAt(c, 0x00461030, 0x0071281C);  // 00712817 call 0x00461030
    LoadSS(c, 0, R32(0x922EB8u));  // 0071281C movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax);  // 00712824 mov ebp, [eax]
    c.ecx = c.esp + 0x14u;  // 00712826 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071282A push ecx
    c.edx = c.esp + 0x30u;  // 0071282B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0071282F push edx
    Push(c, c.esi);  // 00712830 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712831 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712837 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0071283D movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x00712849);  // 00712843 call [0x00922620]
    c.eax = R32(c.esp + 0x38u);  // 00712849 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 0071284D mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712851 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x40u);  // 00712859 mov edx, [esp+0x40]
    W32(c.esp + 0x4Cu, c.eax);  // 0071285D mov [esp+0x4C], eax
    c.eax = c.esp + 0x1Cu;  // 00712861 lea eax, [esp+0x1C]
    W32(c.esp + 0x50u, c.ecx);  // 00712865 mov [esp+0x50], ecx
    Push(c, c.eax);  // 00712869 push eax
    c.ecx = c.esp + 0x30u;  // 0071286A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0071286E push ecx
    Push(c, c.esi);  // 0071286F push esi
    W32(c.esp + 0x60u, c.edx);  // 00712870 mov [esp+0x60], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712874 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071287A movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712880 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071288C);  // 00712886 call [0x0092261C]
    c.edx = R32(c.esp + 0x38u);  // 0071288C mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00712890 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 00712894 mov ecx, [esp+0x40]
    Push(c, c.ebp);  // 00712898 push ebp
    W32(c.esp + 0x70u, c.edx);  // 00712899 mov [esp+0x70], edx
    c.edx = c.esp + 0x5Cu;  // 0071289D lea edx, [esp+0x5C]
    Push(c, c.edx);  // 007128A1 push edx
    W32(c.esp + 0x78u, c.eax);  // 007128A2 mov [esp+0x78], eax
    c.eax = c.esp + 0x74u;  // 007128A6 lea eax, [esp+0x74]
    Push(c, c.eax);  // 007128AA push eax
    Push(c, 0x54E3B2B6u);  // 007128AB push 0x54E3B2B6
    Push(c, c.edi);  // 007128B0 push edi
    W32(c.esp + 0x88u, c.ecx);  // 007128B1 mov [esp+0x88], ecx
    CallAt(c, R32(0x9224C0u), 0x007128BE);  // 007128B8 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 007128BE add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 007128C1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 007128C5 mov byte ptr [esp+0x1A4], bl
    CallAt(c, 0x0011D640, 0x007128D1);  // 007128CC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007128D1 lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t(0x47u));  // 007128D5 mov byte ptr [esp+0x1A4], 0x47
    CallAt(c, 0x0011D640, 0x007128E2);  // 007128DD call 0x0011D640
    W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 007128E2 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 007128ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x007128F6);  // 007128F1 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 007128F6 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 007128FB push eax
    Push(c, c.ecx);  // 007128FC push ecx
    c.eax = c.esp;  // 007128FD mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 007128FF mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00712903 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071290A);  // 00712905 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0071290A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071290F add esp, 0x08
    if (c.eax != 0) {  // 00712914 jz 0x0071291B
        c.eax = c.eax + 0x4u;  // 00712916 add eax, 0x04
        goto loc_0071291D;  // 00712919 jmp 0x0071291D
    }
    c.eax = 0u;  // 0071291B xor eax, eax
loc_0071291D:
    c.ecx = R32(0x8CBC0Cu);  // 0071291D mov ecx, [0x008CBC0C]
    c.eax = R32(c.eax);  // 00712923 mov eax, [eax]
    Push(c, c.ecx);  // 00712925 push ecx
    Push(c, c.eax);  // 00712926 push eax
    CallAt(c, R32(0x9225CCu), 0x0071292D);  // 00712927 call [0x009225CC]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x1C0u)));  // 0071292D cvtsi2ss xmm0, [esp+0x1C0]
    FstpF(c, c.esp + 0x88u);  // 00712936 fstp [esp+0x88]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x88u);  // 0071293D divss xmm0, [esp+0x88]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00712946 movss [esp+0x84], xmm0
    c.edx = R32(c.esp + 0x84u);  // 0071294F mov edx, [esp+0x84]
    c.esp = c.esp + 0x8u;  // 00712956 add esp, 0x08
    c.ebx = 0u;  // 00712959 xor ebx, ebx
    W32(c.esp + 0x18u, c.edx);  // 0071295B mov [esp+0x18], edx
loc_00712960:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00712960 movss xmm1, dword ptr [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00712966 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0071296D jbe 0x00712976
        c.eax = 0x1u;  // 0071296F mov eax, 0x01
        goto loc_00712978;  // 00712974 jmp 0x00712978
    }
    c.eax = 0u;  // 00712976 xor eax, eax
loc_00712978:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00712978 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00712983 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x14u;  // 00712987 lea ecx, [esp+0x14]
    Push(c, 0x7F5C18u);  // 0071298B push 0x7F5C18
    if (EvenParity(ua & ub)) {  // 00712990 jnp 0x00712B0A
        CallAt(c, 0x0011EB50, 0x0071299B);  // 00712996 call 0x0011EB50
        Push(c, 0x7F5C18u);  // 0071299B push 0x7F5C18
        c.ecx = c.esp + 0x14u;  // 007129A0 lea ecx, [esp+0x14]
        W32(c.esp + 0x1A8u, 0x4Au);  // 007129A4 mov dword ptr [esp+0x1A8], 0x4A
        CallAt(c, 0x0011EB50, 0x007129B4);  // 007129AF call 0x0011EB50
        c.eax = c.esp + 0x84u;  // 007129B4 lea eax, [esp+0x84]
        Push(c, c.eax);  // 007129BB push eax
        c.ecx = c.esp + 0x1B0u;  // 007129BC lea ecx, [esp+0x1B0]
        W8(c.esp + 0x1A8u, uint8_t(0x4Bu));  // 007129C3 mov byte ptr [esp+0x1A8], 0x4B
        CallAt(c, 0x0011A170, 0x007129D0);  // 007129CB call 0x0011A170
        c.ecx = c.esp + 0x1Cu;  // 007129D0 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 007129D4 push ecx
        Push(c, c.eax);  // 007129D5 push eax
        c.edx = c.esp + 0x40u;  // 007129D6 lea edx, [esp+0x40]
        Push(c, c.edx);  // 007129DA push edx
        W8(c.esp + 0x1B0u, uint8_t(0x4Cu));  // 007129DB mov byte ptr [esp+0x1B0], 0x4C
        W32(c.esp + 0x28u, 0xAD46D412u);  // 007129E3 mov dword ptr [esp+0x28], 0xAD46D412
        CallAt(c, 0x0011D8B0, 0x007129F0);  // 007129EB call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 007129F0 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 007129F6 add esp, 0x08
        Push(c, c.eax);  // 007129F9 push eax
        c.ecx = c.ecx + 0x19Cu;  // 007129FA add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x00712A05);  // 00712A00 call 0x004641E0
        c.ecx = c.eax;  // 00712A05 mov ecx, eax
        CallAt(c, 0x00461030, 0x00712A0C);  // 00712A07 call 0x00461030
        c.ebp = R32(c.eax);  // 00712A0C mov ebp, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 00712A0E movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x14u;  // 00712A16 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00712A1A push eax
        c.ecx = c.esp + 0x30u;  // 00712A1B lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00712A1F push ecx
        Push(c, c.esi);  // 00712A20 push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712A21 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712A27 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712A2D movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x00712A39);  // 00712A33 call [0x00922620]
        c.edx = R32(c.esp + 0x38u);  // 00712A39 mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x3Cu);  // 00712A3D mov eax, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00712A41 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x40u);  // 00712A49 mov ecx, [esp+0x40]
        W32(c.esp + 0x4Cu, c.edx);  // 00712A4D mov [esp+0x4C], edx
        c.edx = c.esp + 0x1Cu;  // 00712A51 lea edx, [esp+0x1C]
        W32(c.esp + 0x50u, c.eax);  // 00712A55 mov [esp+0x50], eax
        Push(c, c.edx);  // 00712A59 push edx
        c.eax = c.esp + 0x30u;  // 00712A5A lea eax, [esp+0x30]
        Push(c, c.eax);  // 00712A5E push eax
        Push(c, c.esi);  // 00712A5F push esi
        W32(c.esp + 0x60u, c.ecx);  // 00712A60 mov [esp+0x60], ecx
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712A64 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712A6A movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712A70 movss [esp+0x40], xmm0
        CallAt(c, R32(0x92261Cu), 0x00712A7C);  // 00712A76 call [0x0092261C]
        c.ecx = R32(c.esp + 0x38u);  // 00712A7C mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00712A80 mov edx, [esp+0x3C]
        c.eax = R32(c.esp + 0x40u);  // 00712A84 mov eax, [esp+0x40]
        Push(c, c.ebp);  // 00712A88 push ebp
        W32(c.esp + 0x70u, c.ecx);  // 00712A89 mov [esp+0x70], ecx
        c.ecx = c.esp + 0x5Cu;  // 00712A8D lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00712A91 push ecx
        W32(c.esp + 0x78u, c.edx);  // 00712A92 mov [esp+0x78], edx
        c.edx = c.esp + 0x74u;  // 00712A96 lea edx, [esp+0x74]
        Push(c, c.edx);  // 00712A9A push edx
        Push(c, 0x54E3B2B6u);  // 00712A9B push 0x54E3B2B6
        Push(c, c.edi);  // 00712AA0 push edi
        W32(c.esp + 0x88u, c.eax);  // 00712AA1 mov [esp+0x88], eax
        CallAt(c, R32(0x9224C0u), 0x00712AAE);  // 00712AA8 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00712AAE add esp, 0x2C
        c.ecx = c.esp + 0x84u;  // 00712AB1 lea ecx, [esp+0x84]
        W8(c.esp + 0x1A4u, uint8_t(0x4Bu));  // 00712AB8 mov byte ptr [esp+0x1A4], 0x4B
        CallAt(c, 0x0011D640, 0x00712AC5);  // 00712AC0 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00712AC5 lea ecx, [esp+0x10]
        W8(c.esp + 0x1A4u, uint8_t(0x4Au));  // 00712AC9 mov byte ptr [esp+0x1A4], 0x4A
        CallAt(c, 0x0011D640, 0x00712AD6);  // 00712AD1 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00712AD6 lea ecx, [esp+0x14]
        W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 00712ADA mov dword ptr [esp+0x1A4], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00712AEA);  // 00712AE5 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 00712AEA mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00712AEF push eax
        Push(c, c.ecx);  // 00712AF0 push ecx
        c.eax = c.esp;  // 00712AF1 mov eax, esp
        W32(c.esp + 0xC0u, c.esp);  // 00712AF3 mov [esp+0xC0], esp
        W32(c.eax, c.edi);  // 00712AFA mov [eax], edi
        CallAt(c, 0x0011E570, 0x00712B01);  // 00712AFC call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00712B01 add esp, 0x08
        c.ebx = c.ebx + 1u;  // 00712B04 inc ebx
        goto loc_00712960;  // 00712B05 jmp 0x00712960
    }
    CallAt(c, 0x0011EB50, 0x00712B0F);  // 00712B0A call 0x0011EB50
    Push(c, 0x7F5C18u);  // 00712B0F push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 00712B14 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, 0x4Du);  // 00712B18 mov dword ptr [esp+0x1A8], 0x4D
    CallAt(c, 0x0011EB50, 0x00712B28);  // 00712B23 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00712B28 lea eax, [esp+0x1C]
    SetLow8(c.ebx, 0x4Eu);  // 00712B2C mov bl, 0x4E
    Push(c, c.eax);  // 00712B2E push eax
    c.ecx = c.esp + 0x1B0u;  // 00712B2F lea ecx, [esp+0x1B0]
    W8(c.esp + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 00712B36 mov byte ptr [esp+0x1A8], bl
    CallAt(c, 0x0011A170, 0x00712B42);  // 00712B3D call 0x0011A170
    c.ecx = c.esp + 0x18u;  // 00712B42 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00712B46 push ecx
    Push(c, c.eax);  // 00712B47 push eax
    c.edx = c.esp + 0x40u;  // 00712B48 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00712B4C push edx
    W8(c.esp + 0x1B0u, uint8_t(0x4Fu));  // 00712B4D mov byte ptr [esp+0x1B0], 0x4F
    W32(c.esp + 0x24u, 0x6A08E477u);  // 00712B55 mov dword ptr [esp+0x24], 0x6A08E477
    CallAt(c, 0x0011D8B0, 0x00712B62);  // 00712B5D call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00712B62 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00712B68 add esp, 0x08
    Push(c, c.eax);  // 00712B6B push eax
    c.ecx = c.ecx + 0x19Cu;  // 00712B6C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00712B77);  // 00712B72 call 0x004641E0
    c.ecx = c.eax;  // 00712B77 mov ecx, eax
    CallAt(c, 0x00461030, 0x00712B7E);  // 00712B79 call 0x00461030
    c.ebp = R32(c.eax);  // 00712B7E mov ebp, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712B80 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 00712B88 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00712B8C push eax
    c.ecx = c.esp + 0x30u;  // 00712B8D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00712B91 push ecx
    Push(c, c.esi);  // 00712B92 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712B93 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712B99 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712B9F movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x00712BAB);  // 00712BA5 call [0x00922620]
    c.edx = R32(c.esp + 0x38u);  // 00712BAB mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00712BAF mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712BB3 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x40u);  // 00712BBB mov ecx, [esp+0x40]
    W32(c.esp + 0x4Cu, c.edx);  // 00712BBF mov [esp+0x4C], edx
    c.edx = c.esp + 0x1Cu;  // 00712BC3 lea edx, [esp+0x1C]
    W32(c.esp + 0x50u, c.eax);  // 00712BC7 mov [esp+0x50], eax
    Push(c, c.edx);  // 00712BCB push edx
    c.eax = c.esp + 0x30u;  // 00712BCC lea eax, [esp+0x30]
    Push(c, c.eax);  // 00712BD0 push eax
    Push(c, c.esi);  // 00712BD1 push esi
    W32(c.esp + 0x60u, c.ecx);  // 00712BD2 mov [esp+0x60], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712BD6 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712BDC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712BE2 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x00712BEE);  // 00712BE8 call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 00712BEE mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00712BF2 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 00712BF6 mov eax, [esp+0x40]
    Push(c, c.ebp);  // 00712BFA push ebp
    W32(c.esp + 0x70u, c.ecx);  // 00712BFB mov [esp+0x70], ecx
    c.ecx = c.esp + 0x5Cu;  // 00712BFF lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00712C03 push ecx
    W32(c.esp + 0x78u, c.edx);  // 00712C04 mov [esp+0x78], edx
    c.edx = c.esp + 0x74u;  // 00712C08 lea edx, [esp+0x74]
    Push(c, c.edx);  // 00712C0C push edx
    Push(c, 0x54E3B2B6u);  // 00712C0D push 0x54E3B2B6
    Push(c, c.edi);  // 00712C12 push edi
    W32(c.esp + 0x88u, c.eax);  // 00712C13 mov [esp+0x88], eax
    CallAt(c, R32(0x9224C0u), 0x00712C20);  // 00712C1A call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00712C20 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 00712C23 lea ecx, [esp+0x1C]
    W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 00712C27 mov byte ptr [esp+0x1A4], bl
    CallAt(c, 0x0011D640, 0x00712C33);  // 00712C2E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00712C33 lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t(0x4Du));  // 00712C37 mov byte ptr [esp+0x1A4], 0x4D
    CallAt(c, 0x0011D640, 0x00712C44);  // 00712C3F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00712C44 lea ecx, [esp+0x14]
    W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 00712C48 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00712C58);  // 00712C53 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00712C58 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00712C5D push eax
    Push(c, c.ecx);  // 00712C5E push ecx
    c.eax = c.esp;  // 00712C5F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00712C61 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00712C65 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00712C6C);  // 00712C67 call 0x0011E570
    c.eax = R32(0x922EC0u);  // 00712C6C mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 00712C71 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00712C74 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00712C78 push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 00712C79 mov [esp+0x1C], eax
    c.edx = c.esp + 0x20u;  // 00712C7D lea edx, [esp+0x20]
    Push(c, c.edx);  // 00712C81 push edx
    c.eax = c.esp + 0x1B8u;  // 00712C82 lea eax, [esp+0x1B8]
    Push(c, c.eax);  // 00712C89 push eax
    Push(c, c.ecx);  // 00712C8A push ecx
    c.eax = c.esp;  // 00712C8B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00712C8D mov [esp+0x48], esp
    Push(c, 0x70F6C0u);  // 00712C91 push 0x70F6C0
    Push(c, 0x0u);  // 00712C96 push 0x00
    Push(c, 0x0u);  // 00712C98 push 0x00
    Push(c, 0x0u);  // 00712C9A push 0x00
    Push(c, 0x0u);  // 00712C9C push 0x00
    W32(c.esp + 0x40u, 0x1u);  // 00712C9E mov dword ptr [esp+0x40], 0x01
    W32(c.eax, c.edi);  // 00712CA6 mov [eax], edi
    CallAt(c, 0x00660240, 0x00712CAD);  // 00712CA8 call 0x00660240
    c.esp = c.esp + 0x24u;  // 00712CAD add esp, 0x24
loc_00712CB0:
    Push(c, c.edi);  // 00712CB0 push edi
    CallAt(c, 0x0011DB20, 0x00712CB6);  // 00712CB1 call 0x0011DB20
    c.ebp = c.eax;  // 00712CB6 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00712CB8 add esp, 0x04
    if (c.ebp == 0) {  // 00712CBD jnz 0x00712CC4
        c.ebp = 0x922E94u;  // 00712CBF mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00712CC4 push 0xF895A04C
    c.ecx = c.ebp;  // 00712CC9 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00712CD0);  // 00712CCB call 0x0011DB70
    if (c.eax == 0) {  // 00712CD2 jnz 0x00712CE6
        c.eax = R32(0x922EC0u);  // 00712CD4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00712CD9 push eax
        Push(c, 0xF895A04Cu);  // 00712CDA push 0xF895A04C
        c.ecx = c.ebp;  // 00712CDF mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00712CE6);  // 00712CE1 call 0x0011EA10
    }
    if (R32(c.eax) == 0x3Du) {  // 00712CE9 jnz 0x00712EF9
        Push(c, 0x7F5C18u);  // 00712CEF push 0x7F5C18
        c.ecx = c.esp + 0x18u;  // 00712CF4 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00712CFD);  // 00712CF8 call 0x0011EB50
        c.ebx = 0x50u;  // 00712CFD mov ebx, 0x50
        Push(c, 0x7F5C18u);  // 00712D02 push 0x7F5C18
        c.ecx = c.esp + 0x14u;  // 00712D07 lea ecx, [esp+0x14]
        W32(c.esp + 0x1A8u, c.ebx);  // 00712D0B mov [esp+0x1A8], ebx
        CallAt(c, 0x0011EB50, 0x00712D17);  // 00712D12 call 0x0011EB50
        c.ecx = c.esp + 0x18u;  // 00712D17 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00712D1B push ecx
        c.ecx = R32(0x921FDCu);  // 00712D1C mov ecx, [0x00921FDC]
        c.edx = c.esp + 0x20u;  // 00712D22 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00712D26 push edx
        c.ecx = c.ecx + 0x19Cu;  // 00712D27 add ecx, 0x19C
        W8(c.esp + 0x1ACu, uint8_t(0x51u));  // 00712D2D mov byte ptr [esp+0x1AC], 0x51
        W32(c.esp + 0x20u, 0x52DBE3EEu);  // 00712D35 mov dword ptr [esp+0x20], 0x52DBE3EE
        W32(c.esp + 0x24u, 0xC54429A9u);  // 00712D3D mov dword ptr [esp+0x24], 0xC54429A9
        CallAt(c, 0x004641E0, 0x00712D4A);  // 00712D45 call 0x004641E0
        c.ecx = c.eax;  // 00712D4A mov ecx, eax
        CallAt(c, 0x00461030, 0x00712D51);  // 00712D4C call 0x00461030
        c.ebp = R32(c.eax);  // 00712D51 mov ebp, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 00712D53 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x14u;  // 00712D5B lea eax, [esp+0x14]
        Push(c, c.eax);  // 00712D5F push eax
        c.ecx = c.esp + 0x30u;  // 00712D60 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00712D64 push ecx
        Push(c, c.esi);  // 00712D65 push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712D66 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712D6C movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712D72 movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x00712D7E);  // 00712D78 call [0x00922620]
        c.edx = R32(c.esp + 0x38u);  // 00712D7E mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x3Cu);  // 00712D82 mov eax, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00712D86 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x40u);  // 00712D8E mov ecx, [esp+0x40]
        W32(c.esp + 0x4Cu, c.edx);  // 00712D92 mov [esp+0x4C], edx
        c.edx = c.esp + 0x1Cu;  // 00712D96 lea edx, [esp+0x1C]
        W32(c.esp + 0x50u, c.eax);  // 00712D9A mov [esp+0x50], eax
        Push(c, c.edx);  // 00712D9E push edx
        c.eax = c.esp + 0x30u;  // 00712D9F lea eax, [esp+0x30]
        Push(c, c.eax);  // 00712DA3 push eax
        Push(c, c.esi);  // 00712DA4 push esi
        W32(c.esp + 0x60u, c.ecx);  // 00712DA5 mov [esp+0x60], ecx
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712DA9 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712DAF movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712DB5 movss [esp+0x40], xmm0
        CallAt(c, R32(0x92261Cu), 0x00712DC1);  // 00712DBB call [0x0092261C]
        c.ecx = R32(c.esp + 0x38u);  // 00712DC1 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00712DC5 mov edx, [esp+0x3C]
        c.eax = R32(c.esp + 0x40u);  // 00712DC9 mov eax, [esp+0x40]
        Push(c, c.ebp);  // 00712DCD push ebp
        W32(c.esp + 0x70u, c.ecx);  // 00712DCE mov [esp+0x70], ecx
        c.ecx = c.esp + 0x5Cu;  // 00712DD2 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00712DD6 push ecx
        W32(c.esp + 0x78u, c.edx);  // 00712DD7 mov [esp+0x78], edx
        c.edx = c.esp + 0x74u;  // 00712DDB lea edx, [esp+0x74]
        Push(c, c.edx);  // 00712DDF push edx
        Push(c, 0x54E3B2B6u);  // 00712DE0 push 0x54E3B2B6
        Push(c, c.edi);  // 00712DE5 push edi
        W32(c.esp + 0x88u, c.eax);  // 00712DE6 mov [esp+0x88], eax
        CallAt(c, R32(0x9224C0u), 0x00712DF3);  // 00712DED call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00712DF3 add esp, 0x2C
        c.ecx = c.esp + 0x10u;  // 00712DF6 lea ecx, [esp+0x10]
        W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 00712DFA mov byte ptr [esp+0x1A4], bl
        CallAt(c, 0x0011D640, 0x00712E06);  // 00712E01 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00712E06 lea ecx, [esp+0x14]
        W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 00712E0A mov dword ptr [esp+0x1A4], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00712E1A);  // 00712E15 call 0x0011D640
        Push(c, 0x81C5B4u);  // 00712E1A push 0x81C5B4
        c.ecx = c.esp + 0x14u;  // 00712E1F lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00712E28);  // 00712E23 call 0x0011EB50
        c.eax = R32(0x921FDCu);  // 00712E28 mov eax, [0x00921FDC]
        c.eax = R32(c.eax + 0x9CCu);  // 00712E2D mov eax, [eax+0x9CC]
        Push(c, c.eax);  // 00712E33 push eax
        W32(c.esp + 0x1A8u, 0x52u);  // 00712E34 mov dword ptr [esp+0x1A8], 0x52
        CallAt(c, 0x0011DB20, 0x00712E44);  // 00712E3F call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00712E44 add esp, 0x04
        if (c.eax == 0) {  // 00712E49 jnz 0x00712E50
            c.eax = 0x922E94u;  // 00712E4B mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 00712E50 push 0x2D315AF3
        c.ecx = c.eax;  // 00712E55 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00712E5C);  // 00712E57 call 0x0045CD50
        c.ebp = c.eax;  // 00712E5C mov ebp, eax
        c.eax = R32(c.ebp + 0x8u);  // 00712E5E mov eax, [ebp+0x08]
        c.ebx = 0x1u;  // 00712E61 mov ebx, 0x01
        if (c.eax <= c.ebx) {  // 00712E68 jnbe 0x00712E75
            Push(c, 0x5u);  // 00712E6A push 0x05
            Push(c, 0x2u);  // 00712E6C push 0x02
            c.ecx = c.ebp;  // 00712E6E mov ecx, ebp
            CallAt(c, 0x00015A90, 0x00712E75);  // 00712E70 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 00712E75 mov eax, [ebp]
        Push(c, 0x0u);  // 00712E78 push 0x00
        c.eax = c.eax + 0x4u;  // 00712E7A add eax, 0x04
        c.eax = R32(c.eax);  // 00712E7D mov eax, [eax]
        Push(c, 0x0u);  // 00712E7F push 0x00
        c.ecx = c.esp + 0x18u;  // 00712E81 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00712E85 push ecx
        Push(c, c.eax);  // 00712E86 push eax
        CallAt(c, R32(0x92220Cu), 0x00712E8D);  // 00712E87 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 00712E8D add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 00712E90 lea ecx, [esp+0x10]
        W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 00712E94 mov dword ptr [esp+0x1A4], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00712EA4);  // 00712E9F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 00712EA4 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00712EA9 push eax
        Push(c, c.ecx);  // 00712EAA push ecx
        c.eax = c.esp;  // 00712EAB mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 00712EAD mov [esp+0x40], esp
        W32(c.eax, c.edi);  // 00712EB1 mov [eax], edi
        CallAt(c, 0x0011E570, 0x00712EB8);  // 00712EB3 call 0x0011E570
        c.edx = R32(0x922EC0u);  // 00712EB8 mov edx, [0x00922EC0]
        c.esp = c.esp + 0x8u;  // 00712EBE add esp, 0x08
        c.eax = c.esp + 0x18u;  // 00712EC1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00712EC5 push eax
        c.ecx = c.esp + 0x20u;  // 00712EC6 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00712ECA push ecx
        W32(c.esp + 0x20u, c.edx);  // 00712ECB mov [esp+0x20], edx
        c.edx = c.esp + 0x1B8u;  // 00712ECF lea edx, [esp+0x1B8]
        Push(c, c.edx);  // 00712ED6 push edx
        Push(c, c.ecx);  // 00712ED7 push ecx
        c.eax = c.esp;  // 00712ED8 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 00712EDA mov [esp+0x48], esp
        Push(c, 0x70F6C0u);  // 00712EDE push 0x70F6C0
        Push(c, 0x0u);  // 00712EE3 push 0x00
        Push(c, 0x0u);  // 00712EE5 push 0x00
        Push(c, 0x0u);  // 00712EE7 push 0x00
        Push(c, 0x0u);  // 00712EE9 push 0x00
        W32(c.esp + 0x40u, c.ebx);  // 00712EEB mov [esp+0x40], ebx
        W32(c.eax, c.edi);  // 00712EEF mov [eax], edi
        CallAt(c, 0x00660240, 0x00712EF6);  // 00712EF1 call 0x00660240
        c.esp = c.esp + 0x24u;  // 00712EF6 add esp, 0x24
    }
    Push(c, c.edi);  // 00712EF9 push edi
    CallAt(c, 0x0011DB20, 0x00712EFF);  // 00712EFA call 0x0011DB20
    c.ebp = c.eax;  // 00712EFF mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00712F01 add esp, 0x04
    if (c.ebp == 0) {  // 00712F06 jnz 0x00712F0D
        c.ebp = 0x922E94u;  // 00712F08 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00712F0D push 0xF895A04C
    c.ecx = c.ebp;  // 00712F12 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00712F19);  // 00712F14 call 0x0011DB70
    if (c.eax == 0) {  // 00712F1B jnz 0x00712F2F
        c.eax = R32(0x922EC0u);  // 00712F1D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00712F22 push eax
        Push(c, 0xF895A04Cu);  // 00712F23 push 0xF895A04C
        c.ecx = c.ebp;  // 00712F28 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00712F2F);  // 00712F2A call 0x0011EA10
    }
    if (R32(c.eax) != 0x40u) goto loc_007130F0;  // 00712F32 jnz 0x007130F0
    Push(c, 0x7F5C18u);  // 00712F38 push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 00712F3D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00712F46);  // 00712F41 call 0x0011EB50
    Push(c, 0x7F5C18u);  // 00712F46 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 00712F4B lea ecx, [esp+0x14]
    W32(c.esp + 0x1A8u, 0x53u);  // 00712F4F mov dword ptr [esp+0x1A8], 0x53
    CallAt(c, 0x0011EB50, 0x00712F5F);  // 00712F5A call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00712F5F lea eax, [esp+0x1C]
    SetLow8(c.ebx, 0x54u);  // 00712F63 mov bl, 0x54
    Push(c, c.eax);  // 00712F65 push eax
    c.ecx = c.esp + 0x1B0u;  // 00712F66 lea ecx, [esp+0x1B0]
    W8(c.esp + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 00712F6D mov byte ptr [esp+0x1A8], bl
    CallAt(c, 0x0011A170, 0x00712F79);  // 00712F74 call 0x0011A170
    c.ecx = c.esp + 0x18u;  // 00712F79 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00712F7D push ecx
    Push(c, c.eax);  // 00712F7E push eax
    c.edx = c.esp + 0x40u;  // 00712F7F lea edx, [esp+0x40]
    Push(c, c.edx);  // 00712F83 push edx
    W8(c.esp + 0x1B0u, uint8_t(0x55u));  // 00712F84 mov byte ptr [esp+0x1B0], 0x55
    W32(c.esp + 0x24u, 0x37F34A02u);  // 00712F8C mov dword ptr [esp+0x24], 0x37F34A02
    CallAt(c, 0x0011D8B0, 0x00712F99);  // 00712F94 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00712F99 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00712F9F add esp, 0x08
    Push(c, c.eax);  // 00712FA2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00712FA3 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00712FAE);  // 00712FA9 call 0x004641E0
    c.ecx = c.eax;  // 00712FAE mov ecx, eax
    CallAt(c, 0x00461030, 0x00712FB5);  // 00712FB0 call 0x00461030
    c.ebp = R32(c.eax);  // 00712FB5 mov ebp, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712FB7 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 00712FBF lea eax, [esp+0x14]
    Push(c, c.eax);  // 00712FC3 push eax
    c.ecx = c.esp + 0x30u;  // 00712FC4 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00712FC8 push ecx
    Push(c, c.esi);  // 00712FC9 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00712FCA movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00712FD0 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00712FD6 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x00712FE2);  // 00712FDC call [0x00922620]
    c.edx = R32(c.esp + 0x38u);  // 00712FE2 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00712FE6 mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00712FEA movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x40u);  // 00712FF2 mov ecx, [esp+0x40]
    W32(c.esp + 0x4Cu, c.edx);  // 00712FF6 mov [esp+0x4C], edx
    c.edx = c.esp + 0x1Cu;  // 00712FFA lea edx, [esp+0x1C]
    W32(c.esp + 0x50u, c.eax);  // 00712FFE mov [esp+0x50], eax
    Push(c, c.edx);  // 00713002 push edx
    c.eax = c.esp + 0x30u;  // 00713003 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00713007 push eax
    Push(c, c.esi);  // 00713008 push esi
    W32(c.esp + 0x60u, c.ecx);  // 00713009 mov [esp+0x60], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071300D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00713013 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00713019 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x00713025);  // 0071301F call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 00713025 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00713029 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0071302D mov eax, [esp+0x40]
    Push(c, c.ebp);  // 00713031 push ebp
    W32(c.esp + 0x70u, c.ecx);  // 00713032 mov [esp+0x70], ecx
    c.ecx = c.esp + 0x5Cu;  // 00713036 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0071303A push ecx
    W32(c.esp + 0x78u, c.edx);  // 0071303B mov [esp+0x78], edx
    c.edx = c.esp + 0x74u;  // 0071303F lea edx, [esp+0x74]
    Push(c, c.edx);  // 00713043 push edx
    Push(c, 0x54E3B2B6u);  // 00713044 push 0x54E3B2B6
    Push(c, c.edi);  // 00713049 push edi
    W32(c.esp + 0x88u, c.eax);  // 0071304A mov [esp+0x88], eax
    CallAt(c, R32(0x9224C0u), 0x00713057);  // 00713051 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00713057 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 0071305A lea ecx, [esp+0x1C]
    W8(c.esp + 0x1A4u, uint8_t((c.ebx & 0xFF)));  // 0071305E mov byte ptr [esp+0x1A4], bl
    CallAt(c, 0x0011D640, 0x0071306A);  // 00713065 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0071306A lea ecx, [esp+0x10]
    W8(c.esp + 0x1A4u, uint8_t(0x53u));  // 0071306E mov byte ptr [esp+0x1A4], 0x53
    CallAt(c, 0x0011D640, 0x0071307B);  // 00713076 call 0x0011D640
    W32(c.esp + 0x1A4u, 0xFFFFFFFFu);  // 0071307B mov dword ptr [esp+0x1A4], 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00713086 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0071308F);  // 0071308A call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0071308F mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00713094 push eax
    Push(c, c.ecx);  // 00713095 push ecx
    c.eax = c.esp;  // 00713096 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00713098 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 0071309C mov [eax], edi
    CallAt(c, 0x0011E570, 0x007130A3);  // 0071309E call 0x0011E570
    c.eax = c.esp + 0x48u;  // 007130A3 lea eax, [esp+0x48]
    Push(c, c.edi);  // 007130A7 push edi
    Push(c, c.eax);  // 007130A8 push eax
    CallAt(c, R32(0x922B20u), 0x007130AF);  // 007130A9 call [0x00922B20]
    c.edx = R32(c.eax);  // 007130AF mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 007130B1 add esp, 0x04
    c.ecx = c.esp;  // 007130B4 mov ecx, esp
    W32(c.ecx, c.edx);  // 007130B6 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 007130B8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007130BB mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 007130BE mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 007130C1 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x19Cu;  // 007130C4 lea ecx, [esp+0x19C]
    Push(c, c.ecx);  // 007130CB push ecx
    CallAt(c, 0x006DEF50, 0x007130D1);  // 007130CC call 0x006DEF50
    c.ecx = R32(c.eax);  // 007130D1 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007130D3 add esp, 0x04
    c.edx = c.esp;  // 007130D6 mov edx, esp
    W32(c.edx, c.ecx);  // 007130D8 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 007130DA mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007130DD mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 007130E0 mov [edx+0x04], ecx
    Push(c, c.edi);  // 007130E3 push edi
    W32(c.edx + 0x8u, c.eax);  // 007130E4 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x007130ED);  // 007130E7 call [0x00922B24]
loc_007130ED:
    c.esp = c.esp + 0x10u;  // 007130ED add esp, 0x10
loc_007130F0:
    c.ecx = R32(c.esp + 0x19Cu);  // 007130F0 mov ecx, [esp+0x19C]
    c.edi = Pop(c);  // 007130F7 pop edi
    c.esi = Pop(c);  // 007130F8 pop esi
    c.ebp = Pop(c);  // 007130F9 pop ebp
    W32(c.fs_base, c.ecx);  // 007130FA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00713101 pop ebx
    c.esp = c.esp + 0x198u;  // 00713102 add esp, 0x198
    return Ret(c);  // 00713108 ret
}

// BroLvl_mons1_EndOnString_EndOn_jeep_crash (00713110): calls Scr_EndOnString ("jeep crash"), the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Vehicle_GetSpeedMph, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's Vehicle_GetSpeedMph, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname ("tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x71428A, the script interface's GScr_GetAnimLength, a tail jump to 0x7142D0, a tail jump to 0x7142EA, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x7142D0, ScrCall_ScrEnt_GetAnimname ("tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, a tail jump to 0x714688, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x71488E, the script interface's GScr_GetAnimLength, a tail jump to 0x7148EA, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x7148D0, ScrCall_ScrEnt_GetAnimname ("tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, a tail jump to 0x714C88, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x714E8E, the script interface's GScr_GetAnimLength, a tail jump to 0x714EEA, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x714ED0, ScrCall_ScrEnt_GetAnimname ("tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, a tail jump to 0x715288, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, a tail jump to 0x7154B1, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x7154C6, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, a tail jump to 0x7158D0, the script interface's Scr_CreateThread, a tail jump to 0x7156B5, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, BroLvl_mons1_CallSlot922414, the script interface's ScrEnt_SetOrigin; sets to 1 the bytes +0x12C, +0x128 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_EndOnString_EndOn_jeep_crash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00713110 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921FDCu);  // 00713116 mov ecx, [0x00921FDC]
    Push(c, 0xFFFFFFFFu);  // 0071311C push 0xFFFFFFFF
    Push(c, 0x3630B6u);  // 0071311E push 0x3630B6
    Push(c, c.eax);  // 00713123 push eax
    W32(c.fs_base, c.esp);  // 00713124 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x110u;  // 0071312B sub esp, 0x110
    ua = c.ecx;
    Push(c, c.ebx);  // 00713133 push ebx
    Push(c, c.ebp);  // 00713134 push ebp
    Push(c, c.esi);  // 00713135 push esi
    Push(c, c.edi);  // 00713136 push edi
    if (ua != 0) {  // 00713137 jz 0x0071313E
        c.ecx = c.ecx + 0x4u;  // 00713139 add ecx, 0x04
        goto loc_00713140;  // 0071313C jmp 0x00713140
    }
    c.ecx = 0u;  // 0071313E xor ecx, ecx
loc_00713140:
    Push(c, 0x812CA0u);  // 00713140 push 0x812CA0
    Push(c, c.ecx);  // 00713145 push ecx
    c.ecx = R32(c.ecx);  // 00713146 mov ecx, [ecx]
    c.eax = c.esp;  // 00713148 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0071314A mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0071314E mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00713155);  // 00713150 call 0x0011D930
    c.eax = R32(0x921FDCu);  // 00713155 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071315A add esp, 0x08
    if (c.eax != 0) {  // 0071315F jz 0x00713166
        c.eax = c.eax + 0x4u;  // 00713161 add eax, 0x04
        goto loc_00713168;  // 00713164 jmp 0x00713168
    }
    c.eax = 0u;  // 00713166 xor eax, eax
loc_00713168:
    c.eax = R32(c.eax);  // 00713168 mov eax, [eax]
    Push(c, 0xF35ABADu);  // 0071316A push 0xF35ABAD
    Push(c, c.eax);  // 0071316F push eax
    CallAt(c, R32(0x922188u), 0x00713176);  // 00713170 call [0x00922188]
    c.edx = R32(c.esp + 0x144u);  // 00713176 mov edx, [esp+0x144]
    c.eax = R32(0x922EC0u);  // 0071317D mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 00713182 add esp, 0x08
    if (c.edx == c.eax) {  // 00713187 jnz 0x00713194
        W32(c.esp + 0x13Cu, 0x0u);  // 00713189 mov dword ptr [esp+0x13C], 0x00
    }
    c.esi = R32(c.esp + 0x130u);  // 00713194 mov esi, [esp+0x130]
    Push(c, c.esi);  // 0071319B push esi
    CallAt(c, 0x0011DB20, 0x007131A1);  // 0071319C call 0x0011DB20
    c.edi = c.eax;  // 007131A1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 007131A3 add esp, 0x04
    if (c.edi == 0) {  // 007131A8 jnz 0x007131AF
        c.edi = 0x922E94u;  // 007131AA mov edi, 0x922E94
    }
    Push(c, 0xC17829FBu);  // 007131AF push 0xC17829FB
    c.ecx = c.edi;  // 007131B4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007131BB);  // 007131B6 call 0x0011DB70
    if (c.eax == 0) {  // 007131BD jnz 0x007131CC
        Push(c, c.eax);  // 007131BF push eax
        Push(c, 0xC17829FBu);  // 007131C0 push 0xC17829FB
        c.ecx = c.edi;  // 007131C5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x007131CC);  // 007131C7 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 007131CC mov eax, [eax]
    Push(c, c.eax);  // 007131CE push eax
    CallAt(c, R32(0x9221A0u), 0x007131D5);  // 007131CF call [0x009221A0]
    Push(c, c.esi);  // 007131D5 push esi
    CallAt(c, 0x0011DB20, 0x007131DB);  // 007131D6 call 0x0011DB20
    c.edi = c.eax;  // 007131DB mov edi, eax
    c.esp = c.esp + 0x8u;  // 007131DD add esp, 0x08
    if (c.edi == 0) {  // 007131E2 jnz 0x007131E9
        c.edi = 0x922E94u;  // 007131E4 mov edi, 0x922E94
    }
    Push(c, 0xC17829FBu);  // 007131E9 push 0xC17829FB
    c.ecx = c.edi;  // 007131EE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007131F5);  // 007131F0 call 0x0011DB70
    c.ebp = c.eax;  // 007131F5 mov ebp, eax
    if (c.ebp == 0) {  // 007131F9 jnz 0x0071320A
        Push(c, c.eax);  // 007131FB push eax
        Push(c, 0xC17829FBu);  // 007131FC push 0xC17829FB
        c.ecx = c.edi;  // 00713201 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00713208);  // 00713203 call 0x0011EA10
        c.ebp = c.eax;  // 00713208 mov ebp, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00713210);  // 0071320A call [0x0092219C]
    Push(c, c.esi);  // 00713210 push esi
    W32(c.ebp, c.eax);  // 00713211 mov [ebp], eax
    CallAt(c, 0x0011DB20, 0x00713219);  // 00713214 call 0x0011DB20
    c.edi = c.eax;  // 00713219 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0071321B add esp, 0x04
    if (c.edi == 0) {  // 00713220 jnz 0x00713227
        c.edi = 0x922E94u;  // 00713222 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00713227 push 0xF895A04C
    c.ecx = c.edi;  // 0071322C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00713233);  // 0071322E call 0x0011DB70
    if (c.eax == 0) {  // 00713235 jnz 0x00713249
        c.eax = R32(0x922EC0u);  // 00713237 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0071323C push eax
        Push(c, 0xF895A04Cu);  // 0071323D push 0xF895A04C
        c.ecx = c.edi;  // 00713242 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00713249);  // 00713244 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x138u);  // 00713249 mov ecx, [esp+0x138]
    c.edi = R32(c.esp + 0x134u);  // 00713250 mov edi, [esp+0x134]
    W32(c.eax, c.ecx);  // 00713257 mov [eax], ecx
    c.ebx = 0x671D0A9Bu;  // 00713259 mov ebx, 0x671D0A9B
    c.edi = c.edi;  // 0071325E mov edi, edi
loc_00713260:
    Push(c, c.esi);  // 00713260 push esi
    CallAt(c, 0x0011DB20, 0x00713266);  // 00713261 call 0x0011DB20
    c.ebp = c.eax;  // 00713266 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00713268 add esp, 0x04
    if (c.ebp == 0) {  // 0071326D jnz 0x00713274
        c.ebp = 0x922E94u;  // 0071326F mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00713274 push 0xF895A04C
    c.ecx = c.ebp;  // 00713279 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00713280);  // 0071327B call 0x0011DB70
    if (c.eax == 0) {  // 00713282 jnz 0x00713296
        c.eax = R32(0x922EC0u);  // 00713284 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00713289 push eax
        Push(c, 0xF895A04Cu);  // 0071328A push 0xF895A04C
        c.ecx = c.ebp;  // 0071328F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00713296);  // 00713291 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 00713299 jnz 0x0071346B
        Push(c, 0x7F5C28u);  // 0071329F push 0x7F5C28
        c.ecx = c.esp + 0x70u;  // 007132A4 lea ecx, [esp+0x70]
        CallAt(c, 0x0011EB50, 0x007132AD);  // 007132A8 call 0x0011EB50
        Push(c, 0x7F5C28u);  // 007132AD push 0x7F5C28
        c.ecx = c.esp + 0x74u;  // 007132B2 lea ecx, [esp+0x74]
        W32(c.esp + 0x12Cu, 0x0u);  // 007132B6 mov dword ptr [esp+0x12C], 0x00
        CallAt(c, 0x0011EB50, 0x007132C6);  // 007132C1 call 0x0011EB50
        c.edx = c.esp + 0x10u;  // 007132C6 lea edx, [esp+0x10]
        Push(c, c.edx);  // 007132CA push edx
        c.ecx = c.esp + 0x134u;  // 007132CB lea ecx, [esp+0x134]
        W8(c.esp + 0x12Cu, uint8_t(0x1u));  // 007132D2 mov byte ptr [esp+0x12C], 0x01
        CallAt(c, 0x0011A170, 0x007132DF);  // 007132DA call 0x0011A170
        Push(c, c.eax);  // 007132DF push eax
        c.eax = c.esp + 0x34u;  // 007132E0 lea eax, [esp+0x34]
        Push(c, c.eax);  // 007132E4 push eax
        W8(c.esp + 0x130u, uint8_t(0x2u));  // 007132E5 mov byte ptr [esp+0x130], 0x02
        W32(c.esp + 0x1Cu, c.ebx);  // 007132ED mov [esp+0x1C], ebx
        CallAt(c, 0x0011D8B0, 0x007132F6);  // 007132F1 call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 007132F6 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 007132FC add esp, 0x08
        Push(c, c.eax);  // 007132FF push eax
        c.ecx = c.ecx + 0x19Cu;  // 00713300 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0071330B);  // 00713306 call 0x004641E0
        c.ecx = c.esp + 0x14u;  // 0071330B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0071330F push ecx
        c.ebp = c.eax;  // 00713310 mov ebp, eax
        c.edx = c.esp + 0x64u;  // 00713312 lea edx, [esp+0x64]
        Push(c, c.edx);  // 00713316 push edx
        c.ecx = c.ebp;  // 00713317 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x0071331E);  // 00713319 call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 0071331E mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x60u);  // 00713321 mov eax, [esp+0x60]
        if (c.eax == c.ecx) {  // 00713327 jnz 0x0071334C
            c.eax = c.esp + 0x64u;  // 00713329 lea eax, [esp+0x64]
            Push(c, c.eax);  // 0071332D push eax
            c.ecx = c.esp + 0x58u;  // 0071332E lea ecx, [esp+0x58]
            Push(c, c.ecx);  // 00713332 push ecx
            c.ecx = c.ebp;  // 00713333 mov ecx, ebp
            W32(c.esp + 0x6Cu, c.ebx);  // 00713335 mov [esp+0x6C], ebx
            W32(c.esp + 0x70u, 0x0u);  // 00713339 mov dword ptr [esp+0x70], 0x00
            CallAt(c, 0x004608A0, 0x00713346);  // 00713341 call 0x004608A0
            c.eax = R32(c.eax);  // 00713346 mov eax, [eax]
            W32(c.esp + 0x60u, c.eax);  // 00713348 mov [esp+0x60], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 0071334C mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 0071334F movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x6Cu;  // 00713357 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0071335B push edx
        c.eax = c.esp + 0x80u;  // 0071335C lea eax, [esp+0x80]
        Push(c, c.eax);  // 00713363 push eax
        Push(c, c.edi);  // 00713364 push edi
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00713365 movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0071336E movss [esp+0x8C], xmm0
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00713377 movss [esp+0x90], xmm0
        CallAt(c, R32(0x922620u), 0x00713386);  // 00713380 call [0x00922620]
        c.ecx = R32(c.esp + 0x88u);  // 00713386 mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 0071338D mov edx, [esp+0x8C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00713394 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x90u);  // 0071339C mov eax, [esp+0x90]
        W32(c.esp + 0x24u, c.ecx);  // 007133A3 mov [esp+0x24], ecx
        c.ecx = c.esp + 0x7Cu;  // 007133A7 lea ecx, [esp+0x7C]
        W32(c.esp + 0x28u, c.edx);  // 007133AB mov [esp+0x28], edx
        Push(c, c.ecx);  // 007133AF push ecx
        c.edx = c.esp + 0xA4u;  // 007133B0 lea edx, [esp+0xA4]
        Push(c, c.edx);  // 007133B7 push edx
        Push(c, c.edi);  // 007133B8 push edi
        W32(c.esp + 0x38u, c.eax);  // 007133B9 mov [esp+0x38], eax
        W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 007133BD movss [esp+0xAC], xmm0
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 007133C6 movss [esp+0xB0], xmm0
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 007133CF movss [esp+0xB4], xmm0
        CallAt(c, R32(0x92261Cu), 0x007133DE);  // 007133D8 call [0x0092261C]
        c.eax = R32(c.esp + 0xACu);  // 007133DE mov eax, [esp+0xAC]
        c.ecx = R32(c.esp + 0xB0u);  // 007133E5 mov ecx, [esp+0xB0]
        c.edx = R32(c.esp + 0xB4u);  // 007133EC mov edx, [esp+0xB4]
        Push(c, c.ebp);  // 007133F3 push ebp
        W32(c.esp + 0x40u, c.eax);  // 007133F4 mov [esp+0x40], eax
        c.eax = c.esp + 0x34u;  // 007133F8 lea eax, [esp+0x34]
        Push(c, c.eax);  // 007133FC push eax
        W32(c.esp + 0x48u, c.ecx);  // 007133FD mov [esp+0x48], ecx
        c.ecx = c.esp + 0x44u;  // 00713401 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00713405 push ecx
        Push(c, 0x54E3B2B6u);  // 00713406 push 0x54E3B2B6
        Push(c, c.esi);  // 0071340B push esi
        W32(c.esp + 0x58u, c.edx);  // 0071340C mov [esp+0x58], edx
        CallAt(c, R32(0x9224C0u), 0x00713416);  // 00713410 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00713416 add esp, 0x2C
        c.ecx = c.esp + 0x10u;  // 00713419 lea ecx, [esp+0x10]
        W8(c.esp + 0x128u, uint8_t(0x1u));  // 0071341D mov byte ptr [esp+0x128], 0x01
        CallAt(c, 0x0011D640, 0x0071342A);  // 00713425 call 0x0011D640
        c.ecx = c.esp + 0x70u;  // 0071342A lea ecx, [esp+0x70]
        W8(c.esp + 0x128u, uint8_t(0x0u));  // 0071342E mov byte ptr [esp+0x128], 0x00
        CallAt(c, 0x0011D640, 0x0071343B);  // 00713436 call 0x0011D640
        c.ecx = c.esp + 0x6Cu;  // 0071343B lea ecx, [esp+0x6C]
        W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 0071343F mov dword ptr [esp+0x128], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0071344F);  // 0071344A call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0071344F mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00713454 push eax
        Push(c, c.ecx);  // 00713455 push ecx
        c.eax = c.esp;  // 00713456 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 00713458 mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 0071345C mov [eax], esi
        CallAt(c, 0x0011E570, 0x00713463);  // 0071345E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00713463 add esp, 0x08
        goto loc_00713260;  // 00713466 jmp 0x00713260
    }
    c.ebx = 0x3u;  // 0071346B mov ebx, 0x03
loc_00713470:
    Push(c, c.esi);  // 00713470 push esi
    CallAt(c, 0x0011DB20, 0x00713476);  // 00713471 call 0x0011DB20
    c.ebp = c.eax;  // 00713476 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00713478 add esp, 0x04
    if (c.ebp == 0) {  // 0071347D jnz 0x00713484
        c.ebp = 0x922E94u;  // 0071347F mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00713484 push 0xF895A04C
    c.ecx = c.ebp;  // 00713489 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00713490);  // 0071348B call 0x0011DB70
    if (c.eax == 0) {  // 00713492 jnz 0x007134A6
        c.eax = R32(0x922EC0u);  // 00713494 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00713499 push eax
        Push(c, 0xF895A04Cu);  // 0071349A push 0xF895A04C
        c.ecx = c.ebp;  // 0071349F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x007134A6);  // 007134A1 call 0x0011EA10
    }
    if (R32(c.eax) == 0x1u) goto loc_00713524;  // 007134A9 jz 0x00713524
    Push(c, c.esi);  // 007134AB push esi
    CallAt(c, 0x0011DB20, 0x007134B1);  // 007134AC call 0x0011DB20
    c.ebp = c.eax;  // 007134B1 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 007134B3 add esp, 0x04
    if (c.ebp == 0) {  // 007134B8 jnz 0x007134BF
        c.ebp = 0x922E94u;  // 007134BA mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 007134BF push 0xF895A04C
    c.ecx = c.ebp;  // 007134C4 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x007134CB);  // 007134C6 call 0x0011DB70
    if (c.eax == 0) {  // 007134CD jnz 0x007134E1
        c.eax = R32(0x922EC0u);  // 007134CF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007134D4 push eax
        Push(c, 0xF895A04Cu);  // 007134D5 push 0xF895A04C
        c.ecx = c.ebp;  // 007134DA mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x007134E1);  // 007134DC call 0x0011EA10
    }
    if (R32(c.eax) == 0x2u) goto loc_00713524;  // 007134E4 jz 0x00713524
    Push(c, c.esi);  // 007134E6 push esi
    CallAt(c, 0x0011DB20, 0x007134EC);  // 007134E7 call 0x0011DB20
    c.ebp = c.eax;  // 007134EC mov ebp, eax
    c.esp = c.esp + 0x4u;  // 007134EE add esp, 0x04
    if (c.ebp == 0) {  // 007134F3 jnz 0x007134FA
        c.ebp = 0x922E94u;  // 007134F5 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 007134FA push 0xF895A04C
    c.ecx = c.ebp;  // 007134FF mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00713506);  // 00713501 call 0x0011DB70
    if (c.eax == 0) {  // 00713508 jnz 0x0071351C
        c.eax = R32(0x922EC0u);  // 0071350A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0071350F push eax
        Push(c, 0xF895A04Cu);  // 00713510 push 0xF895A04C
        c.ecx = c.ebp;  // 00713515 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0071351C);  // 00713517 call 0x0011EA10
    }
    if (R32(c.eax) != c.ebx) goto loc_00713ABB;  // 0071351E jnz 0x00713ABB
loc_00713524:
    Push(c, c.edi);  // 00713524 push edi
    CallAt(c, R32(0x9228A4u), 0x0071352B);  // 00713525 call [0x009228A4]
    x87_push(c, double(F(0x83EF10u)));  // 0071352B fld [0x0083EF10]
    c.esp = c.esp + 0x4u;  // 00713531 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00713534 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00713536 fstp st0
    if (da > db) {  // 00713538 jbe 0x0071370D
        Push(c, 0x7F5C28u);  // 0071353E push 0x7F5C28
        c.ecx = c.esp + 0x70u;  // 00713543 lea ecx, [esp+0x70]
        CallAt(c, 0x0011EB50, 0x0071354C);  // 00713547 call 0x0011EB50
        Push(c, 0x7F5C28u);  // 0071354C push 0x7F5C28
        c.ecx = c.esp + 0x74u;  // 00713551 lea ecx, [esp+0x74]
        W32(c.esp + 0x12Cu, c.ebx);  // 00713555 mov [esp+0x12C], ebx
        CallAt(c, 0x0011EB50, 0x00713561);  // 0071355C call 0x0011EB50
        c.edx = c.esp + 0x5Cu;  // 00713561 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00713565 push edx
        c.ecx = c.esp + 0x134u;  // 00713566 lea ecx, [esp+0x134]
        W8(c.esp + 0x12Cu, uint8_t(0x4u));  // 0071356D mov byte ptr [esp+0x12C], 0x04
        CallAt(c, 0x0011A170, 0x0071357A);  // 00713575 call 0x0011A170
        Push(c, c.eax);  // 0071357A push eax
        c.eax = c.esp + 0x118u;  // 0071357B lea eax, [esp+0x118]
        Push(c, c.eax);  // 00713582 push eax
        W8(c.esp + 0x130u, uint8_t(0x5u));  // 00713583 mov byte ptr [esp+0x130], 0x05
        W32(c.esp + 0x7Cu, 0x671D0A9Bu);  // 0071358B mov dword ptr [esp+0x7C], 0x671D0A9B
        CallAt(c, 0x0011D8B0, 0x00713598);  // 00713593 call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 00713598 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 0071359E add esp, 0x08
        Push(c, c.eax);  // 007135A1 push eax
        c.ecx = c.ecx + 0x19Cu;  // 007135A2 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x007135AD);  // 007135A8 call 0x004641E0
        c.ecx = c.esp + 0x74u;  // 007135AD lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 007135B1 push ecx
        c.ebp = c.eax;  // 007135B2 mov ebp, eax
        c.edx = c.esp + 0x64u;  // 007135B4 lea edx, [esp+0x64]
        Push(c, c.edx);  // 007135B8 push edx
        c.ecx = c.ebp;  // 007135B9 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x007135C0);  // 007135BB call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 007135C0 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x60u);  // 007135C3 mov eax, [esp+0x60]
        if (c.eax == c.ecx) {  // 007135C9 jnz 0x007135FE
            c.eax = c.esp + 0xD0u;  // 007135CB lea eax, [esp+0xD0]
            Push(c, c.eax);  // 007135D2 push eax
            c.ecx = c.esp + 0x11Cu;  // 007135D3 lea ecx, [esp+0x11C]
            Push(c, c.ecx);  // 007135DA push ecx
            c.ecx = c.ebp;  // 007135DB mov ecx, ebp
            W32(c.esp + 0xD8u, 0x671D0A9Bu);  // 007135DD mov dword ptr [esp+0xD8], 0x671D0A9B
            W32(c.esp + 0xDCu, 0x0u);  // 007135E8 mov dword ptr [esp+0xDC], 0x00
            CallAt(c, 0x004608A0, 0x007135F8);  // 007135F3 call 0x004608A0
            c.eax = R32(c.eax);  // 007135F8 mov eax, [eax]
            W32(c.esp + 0x60u, c.eax);  // 007135FA mov [esp+0x60], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 007135FE mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00713601 movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x6Cu;  // 00713609 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0071360D push edx
        c.eax = c.esp + 0xA4u;  // 0071360E lea eax, [esp+0xA4]
        Push(c, c.eax);  // 00713615 push eax
        Push(c, c.edi);  // 00713616 push edi
        W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 00713617 movss [esp+0xAC], xmm0
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00713620 movss [esp+0xB0], xmm0
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00713629 movss [esp+0xB4], xmm0
        CallAt(c, R32(0x922620u), 0x00713638);  // 00713632 call [0x00922620]
        c.ecx = R32(c.esp + 0xACu);  // 00713638 mov ecx, [esp+0xAC]
        c.edx = R32(c.esp + 0xB0u);  // 0071363F mov edx, [esp+0xB0]
        LoadSS(c, 0, R32(0x922EB8u));  // 00713646 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0xB4u);  // 0071364E mov eax, [esp+0xB4]
        W32(c.esp + 0xFCu, c.ecx);  // 00713655 mov [esp+0xFC], ecx
        c.ecx = c.esp + 0x7Cu;  // 0071365C lea ecx, [esp+0x7C]
        W32(c.esp + 0x100u, c.edx);  // 00713660 mov [esp+0x100], edx
        Push(c, c.ecx);  // 00713667 push ecx
        c.edx = c.esp + 0xC8u;  // 00713668 lea edx, [esp+0xC8]
        Push(c, c.edx);  // 0071366F push edx
        Push(c, c.edi);  // 00713670 push edi
        W32(c.esp + 0x110u, c.eax);  // 00713671 mov [esp+0x110], eax
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 00713678 movss [esp+0xD0], xmm0
        W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00713681 movss [esp+0xD4], xmm0
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0071368A movss [esp+0xD8], xmm0
        CallAt(c, R32(0x92261Cu), 0x00713699);  // 00713693 call [0x0092261C]
        c.eax = R32(c.esp + 0xD0u);  // 00713699 mov eax, [esp+0xD0]
        c.ecx = R32(c.esp + 0xD4u);  // 007136A0 mov ecx, [esp+0xD4]
        c.edx = R32(c.esp + 0xD8u);  // 007136A7 mov edx, [esp+0xD8]
        Push(c, c.ebp);  // 007136AE push ebp
        W32(c.esp + 0x100u, c.eax);  // 007136AF mov [esp+0x100], eax
        c.eax = c.esp + 0x10Cu;  // 007136B6 lea eax, [esp+0x10C]
        Push(c, c.eax);  // 007136BD push eax
        W32(c.esp + 0x108u, c.ecx);  // 007136BE mov [esp+0x108], ecx
        c.ecx = c.esp + 0x104u;  // 007136C5 lea ecx, [esp+0x104]
        Push(c, c.ecx);  // 007136CC push ecx
        Push(c, 0x54E3B2B6u);  // 007136CD push 0x54E3B2B6
        Push(c, c.esi);  // 007136D2 push esi
        W32(c.esp + 0x118u, c.edx);  // 007136D3 mov [esp+0x118], edx
        CallAt(c, R32(0x9224C0u), 0x007136E0);  // 007136DA call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 007136E0 add esp, 0x2C
        c.ecx = c.esp + 0x5Cu;  // 007136E3 lea ecx, [esp+0x5C]
        W8(c.esp + 0x128u, uint8_t(0x4u));  // 007136E7 mov byte ptr [esp+0x128], 0x04
        CallAt(c, 0x0011D640, 0x007136F4);  // 007136EF call 0x0011D640
        c.ecx = c.esp + 0x70u;  // 007136F4 lea ecx, [esp+0x70]
        W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 007136F8 mov byte ptr [esp+0x128], bl
        CallAt(c, 0x0011D640, 0x00713704);  // 007136FF call 0x0011D640
        c.ecx = c.esp + 0x6Cu;  // 00713704 lea ecx, [esp+0x6C]
        goto loc_0071390E;  // 00713708 jmp 0x0071390E
    }
    Push(c, c.edi);  // 0071370D push edi
    CallAt(c, R32(0x9228A4u), 0x00713714);  // 0071370E call [0x009228A4]
    x87_push(c, double(F(0x83EE38u)));  // 00713714 fld [0x0083EE38]
    c.esp = c.esp + 0x4u;  // 0071371A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0071371D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0071371F fstp st0
    Push(c, 0x7F5C28u);  // 00713721 push 0x7F5C28
    if (!(da > db)) goto loc_0071393A;  // 00713726 jbe 0x0071393A
    c.ecx = c.esp + 0x8Cu;  // 0071372C lea ecx, [esp+0x8C]
    CallAt(c, 0x0011EB50, 0x00713738);  // 00713733 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 00713738 push 0x7F5C28
    c.ecx = c.esp + 0x90u;  // 0071373D lea ecx, [esp+0x90]
    W32(c.esp + 0x12Cu, 0x6u);  // 00713744 mov dword ptr [esp+0x12C], 0x06
    CallAt(c, 0x0011EB50, 0x00713754);  // 0071374F call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00713754 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00713758 push edx
    c.ecx = c.esp + 0x134u;  // 00713759 lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t(0x7u));  // 00713760 mov byte ptr [esp+0x12C], 0x07
    CallAt(c, 0x0011A170, 0x0071376D);  // 00713768 call 0x0011A170
    Push(c, c.eax);  // 0071376D push eax
    c.eax = c.esp + 0x7Cu;  // 0071376E lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00713772 push eax
    W8(c.esp + 0x130u, uint8_t(0x8u));  // 00713773 mov byte ptr [esp+0x130], 0x08
    W32(c.esp + 0x7Cu, 0x671D0A98u);  // 0071377B mov dword ptr [esp+0x7C], 0x671D0A98
    CallAt(c, 0x0011D8B0, 0x00713788);  // 00713783 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00713788 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071378E add esp, 0x08
    Push(c, c.eax);  // 00713791 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00713792 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0071379D);  // 00713798 call 0x004641E0
    c.ecx = c.esp + 0x74u;  // 0071379D lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 007137A1 push ecx
    c.ebp = c.eax;  // 007137A2 mov ebp, eax
    c.edx = c.esp + 0x94u;  // 007137A4 lea edx, [esp+0x94]
    Push(c, c.edx);  // 007137AB push edx
    c.ecx = c.ebp;  // 007137AC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x007137B3);  // 007137AE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 007137B3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x90u);  // 007137B6 mov eax, [esp+0x90]
    if (c.eax == c.ecx) {  // 007137BF jnz 0x007137F7
        c.eax = c.esp + 0xFCu;  // 007137C1 lea eax, [esp+0xFC]
        Push(c, c.eax);  // 007137C8 push eax
        c.ecx = c.esp + 0x98u;  // 007137C9 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 007137D0 push ecx
        c.ecx = c.ebp;  // 007137D1 mov ecx, ebp
        W32(c.esp + 0x104u, 0x671D0A98u);  // 007137D3 mov dword ptr [esp+0x104], 0x671D0A98
        W32(c.esp + 0x108u, 0x0u);  // 007137DE mov dword ptr [esp+0x108], 0x00
        CallAt(c, 0x004608A0, 0x007137EE);  // 007137E9 call 0x004608A0
        c.eax = R32(c.eax);  // 007137EE mov eax, [eax]
        W32(c.esp + 0x90u, c.eax);  // 007137F0 mov [esp+0x90], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 007137F7 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 007137FA movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x88u;  // 00713802 lea edx, [esp+0x88]
    Push(c, c.edx);  // 00713809 push edx
    c.eax = c.esp + 0xB0u;  // 0071380A lea eax, [esp+0xB0]
    Push(c, c.eax);  // 00713811 push eax
    Push(c, c.edi);  // 00713812 push edi
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00713813 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0071381C movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 00713825 movss [esp+0xC0], xmm0
    CallAt(c, R32(0x922620u), 0x00713834);  // 0071382E call [0x00922620]
    c.ecx = R32(c.esp + 0xB8u);  // 00713834 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 0071383B mov edx, [esp+0xBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 00713842 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xC0u);  // 0071384A mov eax, [esp+0xC0]
    W32(c.esp + 0xE4u, c.ecx);  // 00713851 mov [esp+0xE4], ecx
    c.ecx = c.esp + 0x98u;  // 00713858 lea ecx, [esp+0x98]
    W32(c.esp + 0xE8u, c.edx);  // 0071385F mov [esp+0xE8], edx
    Push(c, c.ecx);  // 00713866 push ecx
    c.edx = c.esp + 0xD4u;  // 00713867 lea edx, [esp+0xD4]
    Push(c, c.edx);  // 0071386E push edx
    Push(c, c.edi);  // 0071386F push edi
    W32(c.esp + 0xF8u, c.eax);  // 00713870 mov [esp+0xF8], eax
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 00713877 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 00713880 movss [esp+0xE0], xmm0
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 00713889 movss [esp+0xE4], xmm0
    CallAt(c, R32(0x92261Cu), 0x00713898);  // 00713892 call [0x0092261C]
    c.eax = R32(c.esp + 0xDCu);  // 00713898 mov eax, [esp+0xDC]
    c.ecx = R32(c.esp + 0xE0u);  // 0071389F mov ecx, [esp+0xE0]
    c.edx = R32(c.esp + 0xE4u);  // 007138A6 mov edx, [esp+0xE4]
    Push(c, c.ebp);  // 007138AD push ebp
    W32(c.esp + 0x124u, c.eax);  // 007138AE mov [esp+0x124], eax
    c.eax = c.esp + 0xF4u;  // 007138B5 lea eax, [esp+0xF4]
    Push(c, c.eax);  // 007138BC push eax
    W32(c.esp + 0x12Cu, c.ecx);  // 007138BD mov [esp+0x12C], ecx
    c.ecx = c.esp + 0x128u;  // 007138C4 lea ecx, [esp+0x128]
    Push(c, c.ecx);  // 007138CB push ecx
    Push(c, 0x54E3B2B6u);  // 007138CC push 0x54E3B2B6
    Push(c, c.esi);  // 007138D1 push esi
    W32(c.esp + 0x13Cu, c.edx);  // 007138D2 mov [esp+0x13C], edx
    CallAt(c, R32(0x9224C0u), 0x007138DF);  // 007138D9 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 007138DF add esp, 0x2C
    c.ecx = c.esp + 0x34u;  // 007138E2 lea ecx, [esp+0x34]
    W8(c.esp + 0x128u, uint8_t(0x7u));  // 007138E6 mov byte ptr [esp+0x128], 0x07
    CallAt(c, 0x0011D640, 0x007138F3);  // 007138EE call 0x0011D640
    c.ecx = c.esp + 0x8Cu;  // 007138F3 lea ecx, [esp+0x8C]
    W8(c.esp + 0x128u, uint8_t(0x6u));  // 007138FA mov byte ptr [esp+0x128], 0x06
    CallAt(c, 0x0011D640, 0x00713907);  // 00713902 call 0x0011D640
    c.ecx = c.esp + 0x88u;  // 00713907 lea ecx, [esp+0x88]
loc_0071390E:
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 0071390E mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071391E);  // 00713919 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0071391E mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00713923 push eax
    Push(c, c.ecx);  // 00713924 push ecx
    c.eax = c.esp;  // 00713925 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 00713927 mov [esp+0x7C], esp
    W32(c.eax, c.esi);  // 0071392B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00713932);  // 0071392D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00713932 add esp, 0x08
    goto loc_00713470;  // 00713935 jmp 0x00713470
loc_0071393A:
    c.ecx = c.esp + 0x18u;  // 0071393A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00713943);  // 0071393E call 0x0011EB50
    Push(c, 0x7F5C28u);  // 00713943 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00713948 lea ecx, [esp+0x14]
    W32(c.esp + 0x12Cu, 0x9u);  // 0071394C mov dword ptr [esp+0x12C], 0x09
    CallAt(c, 0x0011EB50, 0x0071395C);  // 00713957 call 0x0011EB50
    c.edx = c.esp + 0x30u;  // 0071395C lea edx, [esp+0x30]
    Push(c, c.edx);  // 00713960 push edx
    c.ecx = c.esp + 0x134u;  // 00713961 lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t(0xAu));  // 00713968 mov byte ptr [esp+0x12C], 0x0A
    CallAt(c, 0x0011A170, 0x00713975);  // 00713970 call 0x0011A170
    Push(c, c.eax);  // 00713975 push eax
    c.eax = c.esp + 0x68u;  // 00713976 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0071397A push eax
    W8(c.esp + 0x130u, uint8_t(0xBu));  // 0071397B mov byte ptr [esp+0x130], 0x0B
    W32(c.esp + 0x7Cu, 0x671D0A99u);  // 00713983 mov dword ptr [esp+0x7C], 0x671D0A99
    CallAt(c, 0x0011D8B0, 0x00713990);  // 0071398B call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00713990 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00713996 add esp, 0x08
    Push(c, c.eax);  // 00713999 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0071399A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x007139A5);  // 007139A0 call 0x004641E0
    c.ecx = c.esp + 0x74u;  // 007139A5 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 007139A9 push ecx
    c.ebp = c.eax;  // 007139AA mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 007139AC lea edx, [esp+0x3C]
    Push(c, c.edx);  // 007139B0 push edx
    c.ecx = c.ebp;  // 007139B1 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x007139B8);  // 007139B3 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 007139B8 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 007139BB mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 007139C1 jnz 0x007139ED
        c.eax = c.esp + 0x54u;  // 007139C3 lea eax, [esp+0x54]
        Push(c, c.eax);  // 007139C7 push eax
        c.ecx = c.esp + 0x80u;  // 007139C8 lea ecx, [esp+0x80]
        Push(c, c.ecx);  // 007139CF push ecx
        c.ecx = c.ebp;  // 007139D0 mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x671D0A99u);  // 007139D2 mov dword ptr [esp+0x5C], 0x671D0A99
        W32(c.esp + 0x60u, 0x0u);  // 007139DA mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x007139E7);  // 007139E2 call 0x004608A0
        c.eax = R32(c.eax);  // 007139E7 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 007139E9 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 007139ED mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 007139F0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 007139F8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007139FC push edx
    c.eax = c.esp + 0x28u;  // 007139FD lea eax, [esp+0x28]
    Push(c, c.eax);  // 00713A01 push eax
    Push(c, c.edi);  // 00713A02 push edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00713A03 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00713A09 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00713A0F movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x00713A1B);  // 00713A15 call [0x00922620]
    c.ecx = R32(c.esp + 0x30u);  // 00713A1B mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00713A1F mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x922EB8u));  // 00713A23 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x38u);  // 00713A2B mov eax, [esp+0x38]
    W32(c.esp + 0x54u, c.ecx);  // 00713A2F mov [esp+0x54], ecx
    c.ecx = c.esp + 0x1Cu;  // 00713A33 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edx);  // 00713A37 mov [esp+0x58], edx
    Push(c, c.ecx);  // 00713A3B push ecx
    c.edx = c.esp + 0x28u;  // 00713A3C lea edx, [esp+0x28]
    Push(c, c.edx);  // 00713A40 push edx
    Push(c, c.edi);  // 00713A41 push edi
    W32(c.esp + 0x68u, c.eax);  // 00713A42 mov [esp+0x68], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00713A46 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00713A4C movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00713A52 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00713A5E);  // 00713A58 call [0x0092261C]
    c.eax = R32(c.esp + 0x30u);  // 00713A5E mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00713A62 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00713A66 mov edx, [esp+0x38]
    Push(c, c.ebp);  // 00713A6A push ebp
    W32(c.esp + 0x58u, c.eax);  // 00713A6B mov [esp+0x58], eax
    c.eax = c.esp + 0x64u;  // 00713A6F lea eax, [esp+0x64]
    Push(c, c.eax);  // 00713A73 push eax
    W32(c.esp + 0x60u, c.ecx);  // 00713A74 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x5Cu;  // 00713A78 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00713A7C push ecx
    Push(c, 0x54E3B2B6u);  // 00713A7D push 0x54E3B2B6
    Push(c, c.esi);  // 00713A82 push esi
    W32(c.esp + 0x70u, c.edx);  // 00713A83 mov [esp+0x70], edx
    CallAt(c, R32(0x9224C0u), 0x00713A8D);  // 00713A87 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00713A8D add esp, 0x2C
    c.ecx = c.esp + 0x30u;  // 00713A90 lea ecx, [esp+0x30]
    W8(c.esp + 0x128u, uint8_t(0xAu));  // 00713A94 mov byte ptr [esp+0x128], 0x0A
    CallAt(c, 0x0011D640, 0x00713AA1);  // 00713A9C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00713AA1 lea ecx, [esp+0x10]
    W8(c.esp + 0x128u, uint8_t(0x9u));  // 00713AA5 mov byte ptr [esp+0x128], 0x09
    CallAt(c, 0x0011D640, 0x00713AB2);  // 00713AAD call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00713AB2 lea ecx, [esp+0x14]
    goto loc_0071390E;  // 00713AB6 jmp 0x0071390E
loc_00713ABB:
    SetLow8(c.ebx, 0xDu);  // 00713ABB mov bl, 0x0D
    c.ecx = c.ecx;  // 00713ABD lea ecx, [ecx]
loc_00713AC0:
    Push(c, c.esi);  // 00713AC0 push esi
    CallAt(c, 0x0011DB20, 0x00713AC6);  // 00713AC1 call 0x0011DB20
    c.ebp = c.eax;  // 00713AC6 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00713AC8 add esp, 0x04
    if (c.ebp == 0) {  // 00713ACD jnz 0x00713AD4
        c.ebp = 0x922E94u;  // 00713ACF mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00713AD4 push 0xF895A04C
    c.ecx = c.ebp;  // 00713AD9 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00713AE0);  // 00713ADB call 0x0011DB70
    if (c.eax == 0) {  // 00713AE2 jnz 0x00713AF6
        c.eax = R32(0x922EC0u);  // 00713AE4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00713AE9 push eax
        Push(c, 0xF895A04Cu);  // 00713AEA push 0xF895A04C
        c.ecx = c.ebp;  // 00713AEF mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00713AF6);  // 00713AF1 call 0x0011EA10
    }
    if (R32(c.eax) != 0x11u) goto loc_00713CF3;  // 00713AF9 jnz 0x00713CF3
    Push(c, 0x7F5C28u);  // 00713AFF push 0x7F5C28
    c.ecx = c.esp + 0x3Cu;  // 00713B04 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00713B0D);  // 00713B08 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 00713B0D push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00713B12 lea ecx, [esp+0x14]
    W32(c.esp + 0x12Cu, 0xCu);  // 00713B16 mov dword ptr [esp+0x12C], 0x0C
    CallAt(c, 0x0011EB50, 0x00713B26);  // 00713B21 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00713B26 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00713B2A push edx
    c.ecx = c.esp + 0x134u;  // 00713B2B lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00713B32 mov byte ptr [esp+0x12C], bl
    CallAt(c, 0x0011A170, 0x00713B3E);  // 00713B39 call 0x0011A170
    Push(c, c.eax);  // 00713B3E push eax
    c.eax = c.esp + 0x68u;  // 00713B3F lea eax, [esp+0x68]
    Push(c, c.eax);  // 00713B43 push eax
    W8(c.esp + 0x130u, uint8_t(0xEu));  // 00713B44 mov byte ptr [esp+0x130], 0x0E
    W32(c.esp + 0x38u, 0x7D47EEA4u);  // 00713B4C mov dword ptr [esp+0x38], 0x7D47EEA4
    CallAt(c, 0x0011D8B0, 0x00713B59);  // 00713B54 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00713B59 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00713B5F add esp, 0x08
    Push(c, c.eax);  // 00713B62 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00713B63 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00713B6E);  // 00713B69 call 0x004641E0
    c.ecx = c.esp + 0x30u;  // 00713B6E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00713B72 push ecx
    c.ebp = c.eax;  // 00713B73 mov ebp, eax
    c.edx = c.esp + 0x18u;  // 00713B75 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00713B79 push edx
    c.ecx = c.ebp;  // 00713B7A mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00713B81);  // 00713B7C call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00713B81 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00713B84 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00713B8A jnz 0x00713BB6
        c.eax = c.esp + 0x54u;  // 00713B8C lea eax, [esp+0x54]
        Push(c, c.eax);  // 00713B90 push eax
        c.ecx = c.esp + 0x80u;  // 00713B91 lea ecx, [esp+0x80]
        Push(c, c.ecx);  // 00713B98 push ecx
        c.ecx = c.ebp;  // 00713B99 mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x7D47EEA4u);  // 00713B9B mov dword ptr [esp+0x5C], 0x7D47EEA4
        W32(c.esp + 0x60u, 0x0u);  // 00713BA3 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x00713BB0);  // 00713BAB call 0x004608A0
        c.eax = R32(c.eax);  // 00713BB0 mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 00713BB2 mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 00713BB6 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00713BB9 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x38u;  // 00713BC1 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00713BC5 push edx
    c.eax = c.esp + 0x1Cu;  // 00713BC6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00713BCA push eax
    Push(c, c.edi);  // 00713BCB push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00713BCC movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00713BD2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00713BD8 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00713BE4);  // 00713BDE call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 00713BE4 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00713BE8 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 00713BEC movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x2Cu);  // 00713BF4 mov eax, [esp+0x2C]
    W32(c.esp + 0x48u, c.ecx);  // 00713BF8 mov [esp+0x48], ecx
    c.ecx = c.esp + 0x1Cu;  // 00713BFC lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.edx);  // 00713C00 mov [esp+0x4C], edx
    Push(c, c.ecx);  // 00713C04 push ecx
    c.edx = c.esp + 0x34u;  // 00713C05 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00713C09 push edx
    Push(c, c.edi);  // 00713C0A push edi
    W32(c.esp + 0x5Cu, c.eax);  // 00713C0B mov [esp+0x5C], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00713C0F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00713C15 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00713C1B movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x00713C27);  // 00713C21 call [0x0092261C]
    c.eax = R32(c.esp + 0x3Cu);  // 00713C27 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 00713C2B mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00713C2F mov edx, [esp+0x44]
    Push(c, c.ebp);  // 00713C33 push ebp
    W32(c.esp + 0x64u, c.eax);  // 00713C34 mov [esp+0x64], eax
    c.eax = c.esp + 0x58u;  // 00713C38 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00713C3C push eax
    W32(c.esp + 0x6Cu, c.ecx);  // 00713C3D mov [esp+0x6C], ecx
    c.ecx = c.esp + 0x68u;  // 00713C41 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00713C45 push ecx
    Push(c, 0x54E3B2B6u);  // 00713C46 push 0x54E3B2B6
    Push(c, c.esi);  // 00713C4B push esi
    W32(c.esp + 0x7Cu, c.edx);  // 00713C4C mov [esp+0x7C], edx
    CallAt(c, R32(0x9224C0u), 0x00713C56);  // 00713C50 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00713C56 add esp, 0x2C
    c.ecx = c.esp + 0x34u;  // 00713C59 lea ecx, [esp+0x34]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00713C5D mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x00713C69);  // 00713C64 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00713C69 lea ecx, [esp+0x10]
    W8(c.esp + 0x128u, uint8_t(0xCu));  // 00713C6D mov byte ptr [esp+0x128], 0x0C
    CallAt(c, 0x0011D640, 0x00713C7A);  // 00713C75 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00713C7A lea ecx, [esp+0x38]
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00713C7E mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00713C8E);  // 00713C89 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00713C8E mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00713C93 push eax
    Push(c, c.ecx);  // 00713C94 push ecx
    c.eax = c.esp;  // 00713C95 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00713C97 mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 00713C9E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00713CA5);  // 00713CA0 call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 00713CA5 mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 00713CAB push 0x18
    CallAt(c, R32(0x922928u), 0x00713CB3);  // 00713CAD call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00713CB3 add esp, 0x0C
    if (c.eax != 0) {  // 00713CB8 jz 0x00713CD9
        W32(c.eax, 0x7FFBE4u);  // 00713CBA mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 00713CC0 mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 00713CC7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00713CCA mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1u);  // 00713CCD mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 00713CD4 mov [eax+0x14], ebp
        goto loc_00713CDB;  // 00713CD7 jmp 0x00713CDB
    }
    c.eax = 0u;  // 00713CD9 xor eax, eax
loc_00713CDB:
    Push(c, 0x0u);  // 00713CDB push 0x00
    Push(c, c.eax);  // 00713CDD push eax
    Push(c, c.esi);  // 00713CDE push esi
    Push(c, 0x0u);  // 00713CDF push 0x00
    Push(c, 0x0u);  // 00713CE1 push 0x00
    Push(c, 0x0u);  // 00713CE3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00713CEB);  // 00713CE5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00713CEB add esp, 0x18
    goto loc_00713AC0;  // 00713CEE jmp 0x00713AC0
loc_00713CF3:
    SetLow8(c.ebx, 0x10u);  // 00713CF3 mov bl, 0x10
loc_00713CF5:
    Push(c, c.esi);  // 00713CF5 push esi
    CallAt(c, 0x0011DB20, 0x00713CFB);  // 00713CF6 call 0x0011DB20
    c.ebp = c.eax;  // 00713CFB mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00713CFD add esp, 0x04
    if (c.ebp == 0) {  // 00713D02 jnz 0x00713D09
        c.ebp = 0x922E94u;  // 00713D04 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00713D09 push 0xF895A04C
    c.ecx = c.ebp;  // 00713D0E mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00713D15);  // 00713D10 call 0x0011DB70
    if (c.eax == 0) {  // 00713D17 jnz 0x00713D2B
        c.eax = R32(0x922EC0u);  // 00713D19 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00713D1E push eax
        Push(c, 0xF895A04Cu);  // 00713D1F push 0xF895A04C
        c.ecx = c.ebp;  // 00713D24 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00713D2B);  // 00713D26 call 0x0011EA10
    }
    if (R32(c.eax) == 0x12u) {  // 00713D2E jnz 0x00713EE2
        Push(c, 0x7F5C28u);  // 00713D34 push 0x7F5C28
        c.ecx = c.esp + 0x3Cu;  // 00713D39 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x00713D42);  // 00713D3D call 0x0011EB50
        Push(c, 0x7F5C28u);  // 00713D42 push 0x7F5C28
        c.ecx = c.esp + 0x14u;  // 00713D47 lea ecx, [esp+0x14]
        W32(c.esp + 0x12Cu, 0xFu);  // 00713D4B mov dword ptr [esp+0x12C], 0x0F
        CallAt(c, 0x0011EB50, 0x00713D5B);  // 00713D56 call 0x0011EB50
        c.edx = c.esp + 0x34u;  // 00713D5B lea edx, [esp+0x34]
        Push(c, c.edx);  // 00713D5F push edx
        c.ecx = c.esp + 0x134u;  // 00713D60 lea ecx, [esp+0x134]
        W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00713D67 mov byte ptr [esp+0x12C], bl
        CallAt(c, 0x0011A170, 0x00713D73);  // 00713D6E call 0x0011A170
        Push(c, c.eax);  // 00713D73 push eax
        c.eax = c.esp + 0x68u;  // 00713D74 lea eax, [esp+0x68]
        Push(c, c.eax);  // 00713D78 push eax
        W8(c.esp + 0x130u, uint8_t(0x11u));  // 00713D79 mov byte ptr [esp+0x130], 0x11
        W32(c.esp + 0x38u, 0x83EA3EB4u);  // 00713D81 mov dword ptr [esp+0x38], 0x83EA3EB4
        CallAt(c, 0x0011D8B0, 0x00713D8E);  // 00713D89 call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 00713D8E mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00713D94 add esp, 0x08
        Push(c, c.eax);  // 00713D97 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00713D98 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x00713DA3);  // 00713D9E call 0x004641E0
        c.ecx = c.esp + 0x30u;  // 00713DA3 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00713DA7 push ecx
        c.ebp = c.eax;  // 00713DA8 mov ebp, eax
        c.edx = c.esp + 0x18u;  // 00713DAA lea edx, [esp+0x18]
        Push(c, c.edx);  // 00713DAE push edx
        c.ecx = c.ebp;  // 00713DAF mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x00713DB6);  // 00713DB1 call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 00713DB6 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x14u);  // 00713DB9 mov eax, [esp+0x14]
        if (c.eax == c.ecx) {  // 00713DBF jnz 0x00713DEB
            c.eax = c.esp + 0x54u;  // 00713DC1 lea eax, [esp+0x54]
            Push(c, c.eax);  // 00713DC5 push eax
            c.ecx = c.esp + 0x80u;  // 00713DC6 lea ecx, [esp+0x80]
            Push(c, c.ecx);  // 00713DCD push ecx
            c.ecx = c.ebp;  // 00713DCE mov ecx, ebp
            W32(c.esp + 0x5Cu, 0x83EA3EB4u);  // 00713DD0 mov dword ptr [esp+0x5C], 0x83EA3EB4
            W32(c.esp + 0x60u, 0x0u);  // 00713DD8 mov dword ptr [esp+0x60], 0x00
            CallAt(c, 0x004608A0, 0x00713DE5);  // 00713DE0 call 0x004608A0
            c.eax = R32(c.eax);  // 00713DE5 mov eax, [eax]
            W32(c.esp + 0x14u, c.eax);  // 00713DE7 mov [esp+0x14], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 00713DEB mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00713DEE movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x38u;  // 00713DF6 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00713DFA push edx
        c.eax = c.esp + 0x1Cu;  // 00713DFB lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00713DFF push eax
        Push(c, c.edi);  // 00713E00 push edi
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00713E01 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00713E07 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00713E0D movss [esp+0x2C], xmm0
        CallAt(c, R32(0x922620u), 0x00713E19);  // 00713E13 call [0x00922620]
        c.ecx = R32(c.esp + 0x24u);  // 00713E19 mov ecx, [esp+0x24]
        c.edx = R32(c.esp + 0x28u);  // 00713E1D mov edx, [esp+0x28]
        LoadSS(c, 0, R32(0x922EB8u));  // 00713E21 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x2Cu);  // 00713E29 mov eax, [esp+0x2C]
        W32(c.esp + 0x48u, c.ecx);  // 00713E2D mov [esp+0x48], ecx
        c.ecx = c.esp + 0x1Cu;  // 00713E31 lea ecx, [esp+0x1C]
        W32(c.esp + 0x4Cu, c.edx);  // 00713E35 mov [esp+0x4C], edx
        Push(c, c.ecx);  // 00713E39 push ecx
        c.edx = c.esp + 0x34u;  // 00713E3A lea edx, [esp+0x34]
        Push(c, c.edx);  // 00713E3E push edx
        Push(c, c.edi);  // 00713E3F push edi
        W32(c.esp + 0x5Cu, c.eax);  // 00713E40 mov [esp+0x5C], eax
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00713E44 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00713E4A movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00713E50 movss [esp+0x44], xmm0
        CallAt(c, R32(0x92261Cu), 0x00713E5C);  // 00713E56 call [0x0092261C]
        c.eax = R32(c.esp + 0x3Cu);  // 00713E5C mov eax, [esp+0x3C]
        c.ecx = R32(c.esp + 0x40u);  // 00713E60 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x44u);  // 00713E64 mov edx, [esp+0x44]
        Push(c, c.ebp);  // 00713E68 push ebp
        W32(c.esp + 0x64u, c.eax);  // 00713E69 mov [esp+0x64], eax
        c.eax = c.esp + 0x58u;  // 00713E6D lea eax, [esp+0x58]
        Push(c, c.eax);  // 00713E71 push eax
        W32(c.esp + 0x6Cu, c.ecx);  // 00713E72 mov [esp+0x6C], ecx
        c.ecx = c.esp + 0x68u;  // 00713E76 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00713E7A push ecx
        Push(c, 0x54E3B2B6u);  // 00713E7B push 0x54E3B2B6
        Push(c, c.esi);  // 00713E80 push esi
        W32(c.esp + 0x7Cu, c.edx);  // 00713E81 mov [esp+0x7C], edx
        CallAt(c, R32(0x9224C0u), 0x00713E8B);  // 00713E85 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00713E8B add esp, 0x2C
        c.ecx = c.esp + 0x34u;  // 00713E8E lea ecx, [esp+0x34]
        W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00713E92 mov byte ptr [esp+0x128], bl
        CallAt(c, 0x0011D640, 0x00713E9E);  // 00713E99 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00713E9E lea ecx, [esp+0x10]
        W8(c.esp + 0x128u, uint8_t(0xFu));  // 00713EA2 mov byte ptr [esp+0x128], 0x0F
        CallAt(c, 0x0011D640, 0x00713EAF);  // 00713EAA call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 00713EAF lea ecx, [esp+0x38]
        W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00713EB3 mov dword ptr [esp+0x128], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00713EC3);  // 00713EBE call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 00713EC3 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00713EC8 push eax
        Push(c, c.ecx);  // 00713EC9 push ecx
        c.eax = c.esp;  // 00713ECA mov eax, esp
        W32(c.esp + 0x80u, c.esp);  // 00713ECC mov [esp+0x80], esp
        W32(c.eax, c.esi);  // 00713ED3 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00713EDA);  // 00713ED5 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00713EDA add esp, 0x08
        goto loc_00713CF5;  // 00713EDD jmp 0x00713CF5
    }
    Push(c, c.esi);  // 00713EE2 push esi
    CallAt(c, 0x0011DB20, 0x00713EE8);  // 00713EE3 call 0x0011DB20
    c.ebp = c.eax;  // 00713EE8 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00713EEA add esp, 0x04
    if (c.ebp == 0) {  // 00713EEF jnz 0x00713EF6
        c.ebp = 0x922E94u;  // 00713EF1 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00713EF6 push 0xF895A04C
    c.ecx = c.ebp;  // 00713EFB mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00713F02);  // 00713EFD call 0x0011DB70
    if (c.eax == 0) {  // 00713F04 jnz 0x00713F18
        c.eax = R32(0x922EC0u);  // 00713F06 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00713F0B push eax
        Push(c, 0xF895A04Cu);  // 00713F0C push 0xF895A04C
        c.ecx = c.ebp;  // 00713F11 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00713F18);  // 00713F13 call 0x0011EA10
    }
    if (R32(c.eax) != 0x1Fu) goto loc_007140D0;  // 00713F1B jnz 0x007140D0
    Push(c, 0x7F5C28u);  // 00713F21 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00713F26 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00713F2F);  // 00713F2A call 0x0011EB50
    Push(c, 0x7F5C28u);  // 00713F2F push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 00713F34 lea ecx, [esp+0x18]
    W32(c.esp + 0x12Cu, 0x12u);  // 00713F38 mov dword ptr [esp+0x12C], 0x12
    CallAt(c, 0x0011EB50, 0x00713F48);  // 00713F43 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00713F48 lea edx, [esp+0x34]
    SetLow8(c.ebx, 0x13u);  // 00713F4C mov bl, 0x13
    Push(c, c.edx);  // 00713F4E push edx
    c.ecx = c.esp + 0x134u;  // 00713F4F lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00713F56 mov byte ptr [esp+0x12C], bl
    CallAt(c, 0x0011A170, 0x00713F62);  // 00713F5D call 0x0011A170
    c.ecx = c.esp + 0x30u;  // 00713F62 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00713F66 push ecx
    Push(c, c.eax);  // 00713F67 push eax
    c.edx = c.esp + 0x6Cu;  // 00713F68 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00713F6C push edx
    W8(c.esp + 0x134u, uint8_t(0x14u));  // 00713F6D mov byte ptr [esp+0x134], 0x14
    W32(c.esp + 0x3Cu, 0xBFD0402Cu);  // 00713F75 mov dword ptr [esp+0x3C], 0xBFD0402C
    CallAt(c, 0x0011D8B0, 0x00713F82);  // 00713F7D call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00713F82 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00713F88 add esp, 0x08
    Push(c, c.eax);  // 00713F8B push eax
    c.ecx = c.ecx + 0x19Cu;  // 00713F8C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00713F97);  // 00713F92 call 0x004641E0
    c.ecx = c.eax;  // 00713F97 mov ecx, eax
    CallAt(c, 0x00461030, 0x00713F9E);  // 00713F99 call 0x00461030
    c.ebp = R32(c.eax);  // 00713F9E mov ebp, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00713FA0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 00713FA8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00713FAC push eax
    c.ecx = c.esp + 0x1Cu;  // 00713FAD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00713FB1 push ecx
    Push(c, c.edi);  // 00713FB2 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00713FB3 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00713FB9 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00713FBF movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00713FCB);  // 00713FC5 call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 00713FCB mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 00713FCF mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 00713FD3 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 00713FDB mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 00713FDF mov [esp+0x48], edx
    c.edx = c.esp + 0x20u;  // 00713FE3 lea edx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 00713FE7 mov [esp+0x4C], eax
    Push(c, c.edx);  // 00713FEB push edx
    c.eax = c.esp + 0x34u;  // 00713FEC lea eax, [esp+0x34]
    Push(c, c.eax);  // 00713FF0 push eax
    Push(c, c.edi);  // 00713FF1 push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 00713FF2 mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00713FF6 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00713FFC movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00714002 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071400E);  // 00714008 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0071400E mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00714012 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00714016 mov eax, [esp+0x44]
    Push(c, c.ebp);  // 0071401A push ebp
    W32(c.esp + 0x64u, c.ecx);  // 0071401B mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 0071401F lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00714023 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00714024 mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 00714028 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0071402C push edx
    Push(c, 0x54E3B2B6u);  // 0071402D push 0x54E3B2B6
    Push(c, c.esi);  // 00714032 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 00714033 mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x0071403D);  // 00714037 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0071403D add esp, 0x2C
    c.ecx = c.esp + 0x34u;  // 00714040 lea ecx, [esp+0x34]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00714044 mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x00714050);  // 0071404B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00714050 lea ecx, [esp+0x14]
    W8(c.esp + 0x128u, uint8_t(0x12u));  // 00714054 mov byte ptr [esp+0x128], 0x12
    CallAt(c, 0x0011D640, 0x00714061);  // 0071405C call 0x0011D640
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00714061 mov dword ptr [esp+0x128], 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0071406C lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00714075);  // 00714070 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00714075 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0071407A push eax
    Push(c, c.ecx);  // 0071407B push ecx
    c.eax = c.esp;  // 0071407C mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0071407E mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 00714082 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00714089);  // 00714084 call 0x0011E570
    Push(c, 0x18u);  // 00714089 push 0x18
    CallAt(c, R32(0x922928u), 0x00714091);  // 0071408B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00714091 add esp, 0x0C
    if (c.eax != 0) {  // 00714096 jz 0x007140BB
        W32(c.eax, 0x7FFBE4u);  // 00714098 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 0071409E mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 007140A5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 007140A8 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x32u);  // 007140AB mov dword ptr [eax+0x10], 0x32
        W32(c.eax + 0x14u, 0x2u);  // 007140B2 mov dword ptr [eax+0x14], 0x02
        goto loc_007140BD;  // 007140B9 jmp 0x007140BD
    }
    c.eax = 0u;  // 007140BB xor eax, eax
loc_007140BD:
    Push(c, 0x0u);  // 007140BD push 0x00
    Push(c, c.eax);  // 007140BF push eax
    Push(c, c.esi);  // 007140C0 push esi
    Push(c, 0x0u);  // 007140C1 push 0x00
    Push(c, 0x0u);  // 007140C3 push 0x00
    Push(c, 0x0u);  // 007140C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007140CD);  // 007140C7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007140CD add esp, 0x18
loc_007140D0:
    Push(c, c.esi);  // 007140D0 push esi
    CallAt(c, 0x0011DB20, 0x007140D6);  // 007140D1 call 0x0011DB20
    c.ebp = c.eax;  // 007140D6 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 007140D8 add esp, 0x04
    if (c.ebp == 0) {  // 007140DD jnz 0x007140E4
        c.ebp = 0x922E94u;  // 007140DF mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 007140E4 push 0xF895A04C
    c.ecx = c.ebp;  // 007140E9 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x007140F0);  // 007140EB call 0x0011DB70
    if (c.eax == 0) {  // 007140F2 jnz 0x00714106
        c.eax = R32(0x922EC0u);  // 007140F4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007140F9 push eax
        Push(c, 0xF895A04Cu);  // 007140FA push 0xF895A04C
        c.ecx = c.ebp;  // 007140FF mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00714106);  // 00714101 call 0x0011EA10
    }
    if (R32(c.eax) != 0x28u) goto loc_0071469B;  // 00714109 jnz 0x0071469B
    Push(c, 0x7F5C28u);  // 0071410F push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00714114 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071411D);  // 00714118 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0071411D push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 00714122 lea ecx, [esp+0x18]
    W32(c.esp + 0x12Cu, 0x15u);  // 00714126 mov dword ptr [esp+0x12C], 0x15
    CallAt(c, 0x0011EB50, 0x00714136);  // 00714131 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 00714136 lea eax, [esp+0x34]
    SetLow8(c.ebx, 0x16u);  // 0071413A mov bl, 0x16
    Push(c, c.eax);  // 0071413C push eax
    c.ecx = c.esp + 0x134u;  // 0071413D lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00714144 mov byte ptr [esp+0x12C], bl
    CallAt(c, 0x0011A170, 0x00714150);  // 0071414B call 0x0011A170
    c.ecx = c.esp + 0x30u;  // 00714150 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00714154 push ecx
    Push(c, c.eax);  // 00714155 push eax
    c.edx = c.esp + 0x6Cu;  // 00714156 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0071415A push edx
    W8(c.esp + 0x134u, uint8_t(0x17u));  // 0071415B mov byte ptr [esp+0x134], 0x17
    W32(c.esp + 0x3Cu, 0xDC84FCBAu);  // 00714163 mov dword ptr [esp+0x3C], 0xDC84FCBA
    CallAt(c, 0x0011D8B0, 0x00714170);  // 0071416B call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00714170 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00714176 add esp, 0x08
    Push(c, c.eax);  // 00714179 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0071417A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00714185);  // 00714180 call 0x004641E0
    c.ecx = c.eax;  // 00714185 mov ecx, eax
    CallAt(c, 0x00461030, 0x0071418C);  // 00714187 call 0x00461030
    c.ebp = R32(c.eax);  // 0071418C mov ebp, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071418E movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 00714196 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071419A push eax
    c.ecx = c.esp + 0x1Cu;  // 0071419B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071419F push ecx
    Push(c, c.edi);  // 007141A0 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007141A1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007141A7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007141AD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x007141B9);  // 007141B3 call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 007141B9 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 007141BD mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 007141C1 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 007141C9 mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 007141CD mov [esp+0x48], edx
    c.edx = c.esp + 0x20u;  // 007141D1 lea edx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 007141D5 mov [esp+0x4C], eax
    Push(c, c.edx);  // 007141D9 push edx
    c.eax = c.esp + 0x34u;  // 007141DA lea eax, [esp+0x34]
    Push(c, c.eax);  // 007141DE push eax
    Push(c, c.edi);  // 007141DF push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 007141E0 mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007141E4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007141EA movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007141F0 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x007141FC);  // 007141F6 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 007141FC mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00714200 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00714204 mov eax, [esp+0x44]
    Push(c, c.ebp);  // 00714208 push ebp
    W32(c.esp + 0x64u, c.ecx);  // 00714209 mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 0071420D lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00714211 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00714212 mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 00714216 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0071421A push edx
    Push(c, 0x54E3B2B6u);  // 0071421B push 0x54E3B2B6
    Push(c, c.esi);  // 00714220 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 00714221 mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x0071422B);  // 00714225 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0071422B add esp, 0x2C
    c.ecx = c.esp + 0x34u;  // 0071422E lea ecx, [esp+0x34]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00714232 mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x0071423E);  // 00714239 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071423E lea ecx, [esp+0x14]
    W8(c.esp + 0x128u, uint8_t(0x15u));  // 00714242 mov byte ptr [esp+0x128], 0x15
    CallAt(c, 0x0011D640, 0x0071424F);  // 0071424A call 0x0011D640
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 0071424F mov dword ptr [esp+0x128], 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0071425A lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00714263);  // 0071425E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00714263 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00714268 push eax
    Push(c, c.ecx);  // 00714269 push ecx
    c.eax = c.esp;  // 0071426A mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0071426C mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 00714270 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00714277);  // 00714272 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 00714277 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071427C add esp, 0x08
    if (c.eax != 0) {  // 00714281 jz 0x00714288
        c.eax = c.eax + 0x4u;  // 00714283 add eax, 0x04
        goto loc_0071428A;  // 00714286 jmp 0x0071428A
    }
    c.eax = 0u;  // 00714288 xor eax, eax
loc_0071428A:
    c.ecx = R32(0x8CBAB0u);  // 0071428A mov ecx, [0x008CBAB0]
    c.eax = R32(c.eax);  // 00714290 mov eax, [eax]
    Push(c, c.ecx);  // 00714292 push ecx
    Push(c, c.eax);  // 00714293 push eax
    CallAt(c, R32(0x9225CCu), 0x0071429A);  // 00714294 call [0x009225CC]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x144u)));  // 0071429A cvtsi2ss xmm0, [esp+0x144]
    FstpF(c, c.esp + 0x74u);  // 007142A3 fstp [esp+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x74u);  // 007142A7 divss xmm0, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 007142AD movss [esp+0x78], xmm0
    c.edx = R32(c.esp + 0x78u);  // 007142B3 mov edx, [esp+0x78]
    c.esp = c.esp + 0x8u;  // 007142B7 add esp, 0x08
    W32(c.esp + 0x60u, 0x0u);  // 007142BA mov dword ptr [esp+0x60], 0x00
    W32(c.esp + 0x30u, c.edx);  // 007142C2 mov [esp+0x30], edx
    SetLow8(c.ebx, 0x19u);  // 007142C6 mov bl, 0x19
    goto loc_007142D0;  // 007142C8 jmp 0x007142D0
loc_007142D0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x60u)));  // 007142D0 cvtsi2ss xmm0, [esp+0x60]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 007142D6 movss xmm1, dword ptr [esp+0x30]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 007142DF jbe 0x007142E8
        c.eax = 0x1u;  // 007142E1 mov eax, 0x01
        goto loc_007142EA;  // 007142E6 jmp 0x007142EA
    }
    c.eax = 0u;  // 007142E8 xor eax, eax
loc_007142EA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007142EA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007142F5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, 0x7F5C28u);  // 007142F9 push 0x7F5C28
    if (EvenParity(ua & ub)) {  // 007142FE jnp 0x007144B6
        c.ecx = c.esp + 0x3Cu;  // 00714304 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0071430D);  // 00714308 call 0x0011EB50
        Push(c, 0x7F5C28u);  // 0071430D push 0x7F5C28
        c.ecx = c.esp + 0x14u;  // 00714312 lea ecx, [esp+0x14]
        W32(c.esp + 0x12Cu, 0x18u);  // 00714316 mov dword ptr [esp+0x12C], 0x18
        CallAt(c, 0x0011EB50, 0x00714326);  // 00714321 call 0x0011EB50
        c.eax = c.esp + 0x5Cu;  // 00714326 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 0071432A push eax
        c.ecx = c.esp + 0x134u;  // 0071432B lea ecx, [esp+0x134]
        W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00714332 mov byte ptr [esp+0x12C], bl
        CallAt(c, 0x0011A170, 0x0071433E);  // 00714339 call 0x0011A170
        Push(c, c.eax);  // 0071433E push eax
        c.ecx = c.esp + 0x68u;  // 0071433F lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00714343 push ecx
        W8(c.esp + 0x130u, uint8_t(0x1Au));  // 00714344 mov byte ptr [esp+0x130], 0x1A
        W32(c.esp + 0x3Cu, 0x7D37213Cu);  // 0071434C mov dword ptr [esp+0x3C], 0x7D37213C
        CallAt(c, 0x0011D8B0, 0x00714359);  // 00714354 call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 00714359 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 0071435F add esp, 0x08
        Push(c, c.eax);  // 00714362 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00714363 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0071436E);  // 00714369 call 0x004641E0
        c.ebp = c.eax;  // 0071436E mov ebp, eax
        c.edx = c.esp + 0x34u;  // 00714370 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00714374 push edx
        c.eax = c.esp + 0x18u;  // 00714375 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00714379 push eax
        c.ecx = c.ebp;  // 0071437A mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x00714381);  // 0071437C call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 00714381 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x14u);  // 00714384 mov eax, [esp+0x14]
        if (c.eax == c.ecx) {  // 0071438A jnz 0x007143B6
            c.ecx = c.esp + 0x54u;  // 0071438C lea ecx, [esp+0x54]
            Push(c, c.ecx);  // 00714390 push ecx
            c.edx = c.esp + 0x80u;  // 00714391 lea edx, [esp+0x80]
            Push(c, c.edx);  // 00714398 push edx
            c.ecx = c.ebp;  // 00714399 mov ecx, ebp
            W32(c.esp + 0x5Cu, 0x7D37213Cu);  // 0071439B mov dword ptr [esp+0x5C], 0x7D37213C
            W32(c.esp + 0x60u, 0x0u);  // 007143A3 mov dword ptr [esp+0x60], 0x00
            CallAt(c, 0x004608A0, 0x007143B0);  // 007143AB call 0x004608A0
            c.eax = R32(c.eax);  // 007143B0 mov eax, [eax]
            W32(c.esp + 0x14u, c.eax);  // 007143B2 mov [esp+0x14], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 007143B6 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 007143B9 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x38u;  // 007143C1 lea eax, [esp+0x38]
        Push(c, c.eax);  // 007143C5 push eax
        c.ecx = c.esp + 0x1Cu;  // 007143C6 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 007143CA push ecx
        Push(c, c.edi);  // 007143CB push edi
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007143CC movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007143D2 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007143D8 movss [esp+0x2C], xmm0
        CallAt(c, R32(0x922620u), 0x007143E4);  // 007143DE call [0x00922620]
        c.edx = R32(c.esp + 0x24u);  // 007143E4 mov edx, [esp+0x24]
        c.eax = R32(c.esp + 0x28u);  // 007143E8 mov eax, [esp+0x28]
        LoadSS(c, 0, R32(0x922EB8u));  // 007143EC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x2Cu);  // 007143F4 mov ecx, [esp+0x2C]
        W32(c.esp + 0x48u, c.edx);  // 007143F8 mov [esp+0x48], edx
        c.edx = c.esp + 0x1Cu;  // 007143FC lea edx, [esp+0x1C]
        W32(c.esp + 0x4Cu, c.eax);  // 00714400 mov [esp+0x4C], eax
        Push(c, c.edx);  // 00714404 push edx
        c.eax = c.esp + 0x34u;  // 00714405 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00714409 push eax
        Push(c, c.edi);  // 0071440A push edi
        W32(c.esp + 0x5Cu, c.ecx);  // 0071440B mov [esp+0x5C], ecx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071440F movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00714415 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0071441B movss [esp+0x44], xmm0
        CallAt(c, R32(0x92261Cu), 0x00714427);  // 00714421 call [0x0092261C]
        c.ecx = R32(c.esp + 0x3Cu);  // 00714427 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x40u);  // 0071442B mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 0071442F mov eax, [esp+0x44]
        Push(c, c.ebp);  // 00714433 push ebp
        W32(c.esp + 0x64u, c.ecx);  // 00714434 mov [esp+0x64], ecx
        c.ecx = c.esp + 0x58u;  // 00714438 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0071443C push ecx
        W32(c.esp + 0x6Cu, c.edx);  // 0071443D mov [esp+0x6C], edx
        c.edx = c.esp + 0x68u;  // 00714441 lea edx, [esp+0x68]
        Push(c, c.edx);  // 00714445 push edx
        Push(c, 0x54E3B2B6u);  // 00714446 push 0x54E3B2B6
        Push(c, c.esi);  // 0071444B push esi
        W32(c.esp + 0x7Cu, c.eax);  // 0071444C mov [esp+0x7C], eax
        CallAt(c, R32(0x9224C0u), 0x00714456);  // 00714450 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00714456 add esp, 0x2C
        c.ecx = c.esp + 0x5Cu;  // 00714459 lea ecx, [esp+0x5C]
        W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 0071445D mov byte ptr [esp+0x128], bl
        CallAt(c, 0x0011D640, 0x00714469);  // 00714464 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00714469 lea ecx, [esp+0x10]
        W8(c.esp + 0x128u, uint8_t(0x18u));  // 0071446D mov byte ptr [esp+0x128], 0x18
        CallAt(c, 0x0011D640, 0x0071447A);  // 00714475 call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 0071447A lea ecx, [esp+0x38]
        W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 0071447E mov dword ptr [esp+0x128], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0071448E);  // 00714489 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0071448E mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00714493 push eax
        Push(c, c.ecx);  // 00714494 push ecx
        c.eax = c.esp;  // 00714495 mov eax, esp
        W32(c.esp + 0x80u, c.esp);  // 00714497 mov [esp+0x80], esp
        W32(c.eax, c.esi);  // 0071449E mov [eax], esi
        CallAt(c, 0x0011E570, 0x007144A5);  // 007144A0 call 0x0011E570
        c.eax = R32(c.esp + 0x68u);  // 007144A5 mov eax, [esp+0x68]
        c.esp = c.esp + 0x8u;  // 007144A9 add esp, 0x08
        c.eax = c.eax + 1u;  // 007144AC inc eax
        W32(c.esp + 0x60u, c.eax);  // 007144AD mov [esp+0x60], eax
        goto loc_007142D0;  // 007144B1 jmp 0x007142D0
    }
    c.ecx = c.esp + 0x14u;  // 007144B6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007144BF);  // 007144BA call 0x0011EB50
    Push(c, 0x7F5C28u);  // 007144BF push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 007144C4 lea ecx, [esp+0x18]
    W32(c.esp + 0x12Cu, 0x1Bu);  // 007144C8 mov dword ptr [esp+0x12C], 0x1B
    CallAt(c, 0x0011EB50, 0x007144D8);  // 007144D3 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 007144D8 lea eax, [esp+0x5C]
    SetLow8(c.ebx, 0x1Cu);  // 007144DC mov bl, 0x1C
    Push(c, c.eax);  // 007144DE push eax
    c.ecx = c.esp + 0x134u;  // 007144DF lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 007144E6 mov byte ptr [esp+0x12C], bl
    CallAt(c, 0x0011A170, 0x007144F2);  // 007144ED call 0x0011A170
    Push(c, c.eax);  // 007144F2 push eax
    c.ecx = c.esp + 0x68u;  // 007144F3 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 007144F7 push ecx
    W8(c.esp + 0x130u, uint8_t(0x1Du));  // 007144F8 mov byte ptr [esp+0x130], 0x1D
    W32(c.esp + 0x38u, 0x909F8C4Fu);  // 00714500 mov dword ptr [esp+0x38], 0x909F8C4F
    CallAt(c, 0x0011D8B0, 0x0071450D);  // 00714508 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071450D mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00714513 add esp, 0x08
    Push(c, c.eax);  // 00714516 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00714517 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00714522);  // 0071451D call 0x004641E0
    c.ebp = c.eax;  // 00714522 mov ebp, eax
    c.edx = c.esp + 0x30u;  // 00714524 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00714528 push edx
    c.eax = c.esp + 0x38u;  // 00714529 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0071452D push eax
    c.ecx = c.ebp;  // 0071452E mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00714535);  // 00714530 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00714535 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x34u);  // 00714538 mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 0071453E jnz 0x00714566
        c.ecx = c.esp + 0x54u;  // 00714540 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00714544 push ecx
        c.edx = c.esp + 0x80u;  // 00714545 lea edx, [esp+0x80]
        Push(c, c.edx);  // 0071454C push edx
        c.ecx = c.ebp;  // 0071454D mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x909F8C4Fu);  // 0071454F mov dword ptr [esp+0x5C], 0x909F8C4F
        W32(c.esp + 0x60u, 0x0u);  // 00714557 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x00714564);  // 0071455F call 0x004608A0
        c.eax = R32(c.eax);  // 00714564 mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 00714566 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00714569 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 00714571 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00714575 push eax
    c.ecx = c.esp + 0x1Cu;  // 00714576 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071457A push ecx
    Push(c, c.edi);  // 0071457B push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071457C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00714582 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00714588 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00714594);  // 0071458E call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 00714594 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 00714598 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071459C movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 007145A4 mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 007145A8 mov [esp+0x48], edx
    c.edx = c.esp + 0x20u;  // 007145AC lea edx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 007145B0 mov [esp+0x4C], eax
    Push(c, c.edx);  // 007145B4 push edx
    c.eax = c.esp + 0x34u;  // 007145B5 lea eax, [esp+0x34]
    Push(c, c.eax);  // 007145B9 push eax
    Push(c, c.edi);  // 007145BA push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 007145BB mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007145BF movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007145C5 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007145CB movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x007145D7);  // 007145D1 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 007145D7 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 007145DB mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 007145DF mov eax, [esp+0x44]
    Push(c, c.ebp);  // 007145E3 push ebp
    W32(c.esp + 0x64u, c.ecx);  // 007145E4 mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 007145E8 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 007145EC push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 007145ED mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 007145F1 lea edx, [esp+0x68]
    Push(c, c.edx);  // 007145F5 push edx
    Push(c, 0x54E3B2B6u);  // 007145F6 push 0x54E3B2B6
    Push(c, c.esi);  // 007145FB push esi
    W32(c.esp + 0x7Cu, c.eax);  // 007145FC mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x00714606);  // 00714600 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00714606 add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 00714609 lea ecx, [esp+0x5C]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 0071460D mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x00714619);  // 00714614 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00714619 lea ecx, [esp+0x14]
    W8(c.esp + 0x128u, uint8_t(0x1Bu));  // 0071461D mov byte ptr [esp+0x128], 0x1B
    CallAt(c, 0x0011D640, 0x0071462A);  // 00714625 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0071462A lea ecx, [esp+0x10]
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 0071462E mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071463E);  // 00714639 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0071463E mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00714643 push eax
    Push(c, c.ecx);  // 00714644 push ecx
    c.eax = c.esp;  // 00714645 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00714647 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 0071464B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00714652);  // 0071464D call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 00714652 mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 00714658 push 0x18
    CallAt(c, R32(0x922928u), 0x00714660);  // 0071465A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00714660 add esp, 0x0C
    if (c.eax != 0) {  // 00714665 jz 0x00714686
        W32(c.eax, 0x7FFBE4u);  // 00714667 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 0071466D mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 00714674 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00714677 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1u);  // 0071467A mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 00714681 mov [eax+0x14], ebp
        goto loc_00714688;  // 00714684 jmp 0x00714688
    }
    c.eax = 0u;  // 00714686 xor eax, eax
loc_00714688:
    Push(c, 0x0u);  // 00714688 push 0x00
    Push(c, c.eax);  // 0071468A push eax
    Push(c, c.esi);  // 0071468B push esi
    Push(c, 0x0u);  // 0071468C push 0x00
    Push(c, 0x0u);  // 0071468E push 0x00
    Push(c, 0x0u);  // 00714690 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00714698);  // 00714692 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00714698 add esp, 0x18
loc_0071469B:
    Push(c, c.esi);  // 0071469B push esi
    CallAt(c, 0x0011DB20, 0x007146A1);  // 0071469C call 0x0011DB20
    c.ebp = c.eax;  // 007146A1 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 007146A3 add esp, 0x04
    if (c.ebp == 0) {  // 007146A8 jnz 0x007146AF
        c.ebp = 0x922E94u;  // 007146AA mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 007146AF push 0xF895A04C
    c.ecx = c.ebp;  // 007146B4 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x007146BB);  // 007146B6 call 0x0011DB70
    if (c.eax == 0) {  // 007146BD jnz 0x007146D1
        c.eax = R32(0x922EC0u);  // 007146BF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007146C4 push eax
        Push(c, 0xF895A04Cu);  // 007146C5 push 0xF895A04C
        c.ecx = c.ebp;  // 007146CA mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x007146D1);  // 007146CC call 0x0011EA10
    }
    if (R32(c.eax) != 0x29u) goto loc_00714C9B;  // 007146D4 jnz 0x00714C9B
    Push(c, 0x7F5C28u);  // 007146DA push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 007146DF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007146E8);  // 007146E3 call 0x0011EB50
    c.ebx = 0x1Eu;  // 007146E8 mov ebx, 0x1E
    Push(c, 0x7F5C28u);  // 007146ED push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 007146F2 lea ecx, [esp+0x18]
    W32(c.esp + 0x12Cu, c.ebx);  // 007146F6 mov [esp+0x12C], ebx
    CallAt(c, 0x0011EB50, 0x00714702);  // 007146FD call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 00714702 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00714706 push eax
    c.ecx = c.esp + 0x134u;  // 00714707 lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t(0x1Fu));  // 0071470E mov byte ptr [esp+0x12C], 0x1F
    CallAt(c, 0x0011A170, 0x0071471B);  // 00714716 call 0x0011A170
    Push(c, c.eax);  // 0071471B push eax
    c.ecx = c.esp + 0x68u;  // 0071471C lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00714720 push ecx
    W8(c.esp + 0x130u, uint8_t(0x20u));  // 00714721 mov byte ptr [esp+0x130], 0x20
    W32(c.esp + 0x38u, 0xDC8484BAu);  // 00714729 mov dword ptr [esp+0x38], 0xDC8484BA
    CallAt(c, 0x0011D8B0, 0x00714736);  // 00714731 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00714736 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071473C add esp, 0x08
    Push(c, c.eax);  // 0071473F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00714740 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0071474B);  // 00714746 call 0x004641E0
    c.ebp = c.eax;  // 0071474B mov ebp, eax
    c.edx = c.esp + 0x30u;  // 0071474D lea edx, [esp+0x30]
    Push(c, c.edx);  // 00714751 push edx
    c.eax = c.esp + 0x38u;  // 00714752 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00714756 push eax
    c.ecx = c.ebp;  // 00714757 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0071475E);  // 00714759 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0071475E mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x34u);  // 00714761 mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 00714767 jnz 0x0071478F
        c.ecx = c.esp + 0x54u;  // 00714769 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0071476D push ecx
        c.edx = c.esp + 0x80u;  // 0071476E lea edx, [esp+0x80]
        Push(c, c.edx);  // 00714775 push edx
        c.ecx = c.ebp;  // 00714776 mov ecx, ebp
        W32(c.esp + 0x5Cu, 0xDC8484BAu);  // 00714778 mov dword ptr [esp+0x5C], 0xDC8484BA
        W32(c.esp + 0x60u, 0x0u);  // 00714780 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x0071478D);  // 00714788 call 0x004608A0
        c.eax = R32(c.eax);  // 0071478D mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 0071478F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00714792 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 0071479A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071479E push eax
    c.ecx = c.esp + 0x1Cu;  // 0071479F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007147A3 push ecx
    Push(c, c.edi);  // 007147A4 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007147A5 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007147AB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007147B1 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x007147BD);  // 007147B7 call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 007147BD mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 007147C1 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 007147C5 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 007147CD mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 007147D1 mov [esp+0x48], edx
    c.edx = c.esp + 0x20u;  // 007147D5 lea edx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 007147D9 mov [esp+0x4C], eax
    Push(c, c.edx);  // 007147DD push edx
    c.eax = c.esp + 0x34u;  // 007147DE lea eax, [esp+0x34]
    Push(c, c.eax);  // 007147E2 push eax
    Push(c, c.edi);  // 007147E3 push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 007147E4 mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007147E8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007147EE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007147F4 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x00714800);  // 007147FA call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00714800 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00714804 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00714808 mov eax, [esp+0x44]
    Push(c, c.ebp);  // 0071480C push ebp
    W32(c.esp + 0x64u, c.ecx);  // 0071480D mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 00714811 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00714815 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00714816 mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 0071481A lea edx, [esp+0x68]
    Push(c, c.edx);  // 0071481E push edx
    Push(c, 0x54E3B2B6u);  // 0071481F push 0x54E3B2B6
    Push(c, c.esi);  // 00714824 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 00714825 mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x0071482F);  // 00714829 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0071482F add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 00714832 lea ecx, [esp+0x5C]
    W8(c.esp + 0x128u, uint8_t(0x1Fu));  // 00714836 mov byte ptr [esp+0x128], 0x1F
    CallAt(c, 0x0011D640, 0x00714843);  // 0071483E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00714843 lea ecx, [esp+0x14]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00714847 mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x00714853);  // 0071484E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00714853 lea ecx, [esp+0x10]
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00714857 mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00714867);  // 00714862 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00714867 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0071486C push eax
    Push(c, c.ecx);  // 0071486D push ecx
    c.eax = c.esp;  // 0071486E mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00714870 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 00714874 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0071487B);  // 00714876 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0071487B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00714880 add esp, 0x08
    if (c.eax != 0) {  // 00714885 jz 0x0071488C
        c.eax = c.eax + 0x4u;  // 00714887 add eax, 0x04
        goto loc_0071488E;  // 0071488A jmp 0x0071488E
    }
    c.eax = 0u;  // 0071488C xor eax, eax
loc_0071488E:
    c.ecx = R32(0x8CBAB0u);  // 0071488E mov ecx, [0x008CBAB0]
    c.eax = R32(c.eax);  // 00714894 mov eax, [eax]
    Push(c, c.ecx);  // 00714896 push ecx
    Push(c, c.eax);  // 00714897 push eax
    CallAt(c, R32(0x9225CCu), 0x0071489E);  // 00714898 call [0x009225CC]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x144u)));  // 0071489E cvtsi2ss xmm0, [esp+0x144]
    FstpF(c, c.esp + 0x74u);  // 007148A7 fstp [esp+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x74u);  // 007148AB divss xmm0, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 007148B1 movss [esp+0x78], xmm0
    c.edx = R32(c.esp + 0x78u);  // 007148B7 mov edx, [esp+0x78]
    c.esp = c.esp + 0x8u;  // 007148BB add esp, 0x08
    W32(c.esp + 0x60u, 0x0u);  // 007148BE mov dword ptr [esp+0x60], 0x00
    W32(c.esp + 0x30u, c.edx);  // 007148C6 mov [esp+0x30], edx
    SetLow8(c.ebx, 0x22u);  // 007148CA mov bl, 0x22
    c.esp = c.esp;  // 007148CC lea esp, [esp]
loc_007148D0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x60u)));  // 007148D0 cvtsi2ss xmm0, [esp+0x60]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 007148D6 movss xmm1, dword ptr [esp+0x30]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 007148DF jbe 0x007148E8
        c.eax = 0x1u;  // 007148E1 mov eax, 0x01
        goto loc_007148EA;  // 007148E6 jmp 0x007148EA
    }
    c.eax = 0u;  // 007148E8 xor eax, eax
loc_007148EA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007148EA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007148F5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, 0x7F5C28u);  // 007148F9 push 0x7F5C28
    if (EvenParity(ua & ub)) {  // 007148FE jnp 0x00714AB6
        c.ecx = c.esp + 0x3Cu;  // 00714904 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0071490D);  // 00714908 call 0x0011EB50
        Push(c, 0x7F5C28u);  // 0071490D push 0x7F5C28
        c.ecx = c.esp + 0x14u;  // 00714912 lea ecx, [esp+0x14]
        W32(c.esp + 0x12Cu, 0x21u);  // 00714916 mov dword ptr [esp+0x12C], 0x21
        CallAt(c, 0x0011EB50, 0x00714926);  // 00714921 call 0x0011EB50
        c.eax = c.esp + 0x5Cu;  // 00714926 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 0071492A push eax
        c.ecx = c.esp + 0x134u;  // 0071492B lea ecx, [esp+0x134]
        W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00714932 mov byte ptr [esp+0x12C], bl
        CallAt(c, 0x0011A170, 0x0071493E);  // 00714939 call 0x0011A170
        Push(c, c.eax);  // 0071493E push eax
        c.ecx = c.esp + 0x68u;  // 0071493F lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00714943 push ecx
        W8(c.esp + 0x130u, uint8_t(0x23u));  // 00714944 mov byte ptr [esp+0x130], 0x23
        W32(c.esp + 0x3Cu, 0x7D372122u);  // 0071494C mov dword ptr [esp+0x3C], 0x7D372122
        CallAt(c, 0x0011D8B0, 0x00714959);  // 00714954 call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 00714959 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 0071495F add esp, 0x08
        Push(c, c.eax);  // 00714962 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00714963 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0071496E);  // 00714969 call 0x004641E0
        c.ebp = c.eax;  // 0071496E mov ebp, eax
        c.edx = c.esp + 0x34u;  // 00714970 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00714974 push edx
        c.eax = c.esp + 0x18u;  // 00714975 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00714979 push eax
        c.ecx = c.ebp;  // 0071497A mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x00714981);  // 0071497C call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 00714981 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x14u);  // 00714984 mov eax, [esp+0x14]
        if (c.eax == c.ecx) {  // 0071498A jnz 0x007149B6
            c.ecx = c.esp + 0x54u;  // 0071498C lea ecx, [esp+0x54]
            Push(c, c.ecx);  // 00714990 push ecx
            c.edx = c.esp + 0x80u;  // 00714991 lea edx, [esp+0x80]
            Push(c, c.edx);  // 00714998 push edx
            c.ecx = c.ebp;  // 00714999 mov ecx, ebp
            W32(c.esp + 0x5Cu, 0x7D372122u);  // 0071499B mov dword ptr [esp+0x5C], 0x7D372122
            W32(c.esp + 0x60u, 0x0u);  // 007149A3 mov dword ptr [esp+0x60], 0x00
            CallAt(c, 0x004608A0, 0x007149B0);  // 007149AB call 0x004608A0
            c.eax = R32(c.eax);  // 007149B0 mov eax, [eax]
            W32(c.esp + 0x14u, c.eax);  // 007149B2 mov [esp+0x14], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 007149B6 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 007149B9 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x38u;  // 007149C1 lea eax, [esp+0x38]
        Push(c, c.eax);  // 007149C5 push eax
        c.ecx = c.esp + 0x1Cu;  // 007149C6 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 007149CA push ecx
        Push(c, c.edi);  // 007149CB push edi
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007149CC movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007149D2 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007149D8 movss [esp+0x2C], xmm0
        CallAt(c, R32(0x922620u), 0x007149E4);  // 007149DE call [0x00922620]
        c.edx = R32(c.esp + 0x24u);  // 007149E4 mov edx, [esp+0x24]
        c.eax = R32(c.esp + 0x28u);  // 007149E8 mov eax, [esp+0x28]
        LoadSS(c, 0, R32(0x922EB8u));  // 007149EC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x2Cu);  // 007149F4 mov ecx, [esp+0x2C]
        W32(c.esp + 0x48u, c.edx);  // 007149F8 mov [esp+0x48], edx
        c.edx = c.esp + 0x1Cu;  // 007149FC lea edx, [esp+0x1C]
        W32(c.esp + 0x4Cu, c.eax);  // 00714A00 mov [esp+0x4C], eax
        Push(c, c.edx);  // 00714A04 push edx
        c.eax = c.esp + 0x34u;  // 00714A05 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00714A09 push eax
        Push(c, c.edi);  // 00714A0A push edi
        W32(c.esp + 0x5Cu, c.ecx);  // 00714A0B mov [esp+0x5C], ecx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00714A0F movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00714A15 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00714A1B movss [esp+0x44], xmm0
        CallAt(c, R32(0x92261Cu), 0x00714A27);  // 00714A21 call [0x0092261C]
        c.ecx = R32(c.esp + 0x3Cu);  // 00714A27 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x40u);  // 00714A2B mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 00714A2F mov eax, [esp+0x44]
        Push(c, c.ebp);  // 00714A33 push ebp
        W32(c.esp + 0x64u, c.ecx);  // 00714A34 mov [esp+0x64], ecx
        c.ecx = c.esp + 0x58u;  // 00714A38 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 00714A3C push ecx
        W32(c.esp + 0x6Cu, c.edx);  // 00714A3D mov [esp+0x6C], edx
        c.edx = c.esp + 0x68u;  // 00714A41 lea edx, [esp+0x68]
        Push(c, c.edx);  // 00714A45 push edx
        Push(c, 0x54E3B2B6u);  // 00714A46 push 0x54E3B2B6
        Push(c, c.esi);  // 00714A4B push esi
        W32(c.esp + 0x7Cu, c.eax);  // 00714A4C mov [esp+0x7C], eax
        CallAt(c, R32(0x9224C0u), 0x00714A56);  // 00714A50 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00714A56 add esp, 0x2C
        c.ecx = c.esp + 0x5Cu;  // 00714A59 lea ecx, [esp+0x5C]
        W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00714A5D mov byte ptr [esp+0x128], bl
        CallAt(c, 0x0011D640, 0x00714A69);  // 00714A64 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00714A69 lea ecx, [esp+0x10]
        W8(c.esp + 0x128u, uint8_t(0x21u));  // 00714A6D mov byte ptr [esp+0x128], 0x21
        CallAt(c, 0x0011D640, 0x00714A7A);  // 00714A75 call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 00714A7A lea ecx, [esp+0x38]
        W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00714A7E mov dword ptr [esp+0x128], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00714A8E);  // 00714A89 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 00714A8E mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00714A93 push eax
        Push(c, c.ecx);  // 00714A94 push ecx
        c.eax = c.esp;  // 00714A95 mov eax, esp
        W32(c.esp + 0x80u, c.esp);  // 00714A97 mov [esp+0x80], esp
        W32(c.eax, c.esi);  // 00714A9E mov [eax], esi
        CallAt(c, 0x0011E570, 0x00714AA5);  // 00714AA0 call 0x0011E570
        c.eax = R32(c.esp + 0x68u);  // 00714AA5 mov eax, [esp+0x68]
        c.esp = c.esp + 0x8u;  // 00714AA9 add esp, 0x08
        c.eax = c.eax + 1u;  // 00714AAC inc eax
        W32(c.esp + 0x60u, c.eax);  // 00714AAD mov [esp+0x60], eax
        goto loc_007148D0;  // 00714AB1 jmp 0x007148D0
    }
    c.ecx = c.esp + 0x14u;  // 00714AB6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00714ABF);  // 00714ABA call 0x0011EB50
    Push(c, 0x7F5C28u);  // 00714ABF push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 00714AC4 lea ecx, [esp+0x18]
    W32(c.esp + 0x12Cu, 0x24u);  // 00714AC8 mov dword ptr [esp+0x12C], 0x24
    CallAt(c, 0x0011EB50, 0x00714AD8);  // 00714AD3 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 00714AD8 lea eax, [esp+0x5C]
    SetLow8(c.ebx, 0x25u);  // 00714ADC mov bl, 0x25
    Push(c, c.eax);  // 00714ADE push eax
    c.ecx = c.esp + 0x134u;  // 00714ADF lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00714AE6 mov byte ptr [esp+0x12C], bl
    CallAt(c, 0x0011A170, 0x00714AF2);  // 00714AED call 0x0011A170
    Push(c, c.eax);  // 00714AF2 push eax
    c.ecx = c.esp + 0x68u;  // 00714AF3 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00714AF7 push ecx
    W8(c.esp + 0x130u, uint8_t(0x26u));  // 00714AF8 mov byte ptr [esp+0x130], 0x26
    W32(c.esp + 0x38u, 0x90908C4Fu);  // 00714B00 mov dword ptr [esp+0x38], 0x90908C4F
    CallAt(c, 0x0011D8B0, 0x00714B0D);  // 00714B08 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00714B0D mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00714B13 add esp, 0x08
    Push(c, c.eax);  // 00714B16 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00714B17 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00714B22);  // 00714B1D call 0x004641E0
    c.ebp = c.eax;  // 00714B22 mov ebp, eax
    c.edx = c.esp + 0x30u;  // 00714B24 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00714B28 push edx
    c.eax = c.esp + 0x38u;  // 00714B29 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00714B2D push eax
    c.ecx = c.ebp;  // 00714B2E mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00714B35);  // 00714B30 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00714B35 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x34u);  // 00714B38 mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 00714B3E jnz 0x00714B66
        c.ecx = c.esp + 0x54u;  // 00714B40 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00714B44 push ecx
        c.edx = c.esp + 0x80u;  // 00714B45 lea edx, [esp+0x80]
        Push(c, c.edx);  // 00714B4C push edx
        c.ecx = c.ebp;  // 00714B4D mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x90908C4Fu);  // 00714B4F mov dword ptr [esp+0x5C], 0x90908C4F
        W32(c.esp + 0x60u, 0x0u);  // 00714B57 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x00714B64);  // 00714B5F call 0x004608A0
        c.eax = R32(c.eax);  // 00714B64 mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 00714B66 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00714B69 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 00714B71 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00714B75 push eax
    c.ecx = c.esp + 0x1Cu;  // 00714B76 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00714B7A push ecx
    Push(c, c.edi);  // 00714B7B push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00714B7C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00714B82 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00714B88 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00714B94);  // 00714B8E call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 00714B94 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 00714B98 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 00714B9C movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 00714BA4 mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 00714BA8 mov [esp+0x48], edx
    c.edx = c.esp + 0x20u;  // 00714BAC lea edx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 00714BB0 mov [esp+0x4C], eax
    Push(c, c.edx);  // 00714BB4 push edx
    c.eax = c.esp + 0x34u;  // 00714BB5 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00714BB9 push eax
    Push(c, c.edi);  // 00714BBA push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 00714BBB mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00714BBF movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00714BC5 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00714BCB movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x00714BD7);  // 00714BD1 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00714BD7 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00714BDB mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00714BDF mov eax, [esp+0x44]
    Push(c, c.ebp);  // 00714BE3 push ebp
    W32(c.esp + 0x64u, c.ecx);  // 00714BE4 mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 00714BE8 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00714BEC push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00714BED mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 00714BF1 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00714BF5 push edx
    Push(c, 0x54E3B2B6u);  // 00714BF6 push 0x54E3B2B6
    Push(c, c.esi);  // 00714BFB push esi
    W32(c.esp + 0x7Cu, c.eax);  // 00714BFC mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x00714C06);  // 00714C00 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00714C06 add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 00714C09 lea ecx, [esp+0x5C]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00714C0D mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x00714C19);  // 00714C14 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00714C19 lea ecx, [esp+0x14]
    W8(c.esp + 0x128u, uint8_t(0x24u));  // 00714C1D mov byte ptr [esp+0x128], 0x24
    CallAt(c, 0x0011D640, 0x00714C2A);  // 00714C25 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00714C2A lea ecx, [esp+0x10]
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00714C2E mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00714C3E);  // 00714C39 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00714C3E mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00714C43 push eax
    Push(c, c.ecx);  // 00714C44 push ecx
    c.eax = c.esp;  // 00714C45 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00714C47 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 00714C4B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00714C52);  // 00714C4D call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 00714C52 mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 00714C58 push 0x18
    CallAt(c, R32(0x922928u), 0x00714C60);  // 00714C5A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00714C60 add esp, 0x0C
    if (c.eax != 0) {  // 00714C65 jz 0x00714C86
        W32(c.eax, 0x7FFBE4u);  // 00714C67 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 00714C6D mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 00714C74 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00714C77 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1u);  // 00714C7A mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 00714C81 mov [eax+0x14], ebp
        goto loc_00714C88;  // 00714C84 jmp 0x00714C88
    }
    c.eax = 0u;  // 00714C86 xor eax, eax
loc_00714C88:
    Push(c, 0x0u);  // 00714C88 push 0x00
    Push(c, c.eax);  // 00714C8A push eax
    Push(c, c.esi);  // 00714C8B push esi
    Push(c, 0x0u);  // 00714C8C push 0x00
    Push(c, 0x0u);  // 00714C8E push 0x00
    Push(c, 0x0u);  // 00714C90 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00714C98);  // 00714C92 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00714C98 add esp, 0x18
loc_00714C9B:
    Push(c, c.esi);  // 00714C9B push esi
    CallAt(c, 0x0011DB20, 0x00714CA1);  // 00714C9C call 0x0011DB20
    c.ebp = c.eax;  // 00714CA1 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00714CA3 add esp, 0x04
    if (c.ebp == 0) {  // 00714CA8 jnz 0x00714CAF
        c.ebp = 0x922E94u;  // 00714CAA mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00714CAF push 0xF895A04C
    c.ecx = c.ebp;  // 00714CB4 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00714CBB);  // 00714CB6 call 0x0011DB70
    if (c.eax == 0) {  // 00714CBD jnz 0x00714CD1
        c.eax = R32(0x922EC0u);  // 00714CBF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00714CC4 push eax
        Push(c, 0xF895A04Cu);  // 00714CC5 push 0xF895A04C
        c.ecx = c.ebp;  // 00714CCA mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00714CD1);  // 00714CCC call 0x0011EA10
    }
    if (R32(c.eax) != 0x32u) goto loc_0071529B;  // 00714CD4 jnz 0x0071529B
    Push(c, 0x7F5C28u);  // 00714CDA push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00714CDF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00714CE8);  // 00714CE3 call 0x0011EB50
    c.ebx = 0x27u;  // 00714CE8 mov ebx, 0x27
    Push(c, 0x7F5C28u);  // 00714CED push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 00714CF2 lea ecx, [esp+0x18]
    W32(c.esp + 0x12Cu, c.ebx);  // 00714CF6 mov [esp+0x12C], ebx
    CallAt(c, 0x0011EB50, 0x00714D02);  // 00714CFD call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 00714D02 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00714D06 push eax
    c.ecx = c.esp + 0x134u;  // 00714D07 lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t(0x28u));  // 00714D0E mov byte ptr [esp+0x12C], 0x28
    CallAt(c, 0x0011A170, 0x00714D1B);  // 00714D16 call 0x0011A170
    Push(c, c.eax);  // 00714D1B push eax
    c.ecx = c.esp + 0x68u;  // 00714D1C lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00714D20 push ecx
    W8(c.esp + 0x130u, uint8_t(0x29u));  // 00714D21 mov byte ptr [esp+0x130], 0x29
    W32(c.esp + 0x38u, 0x8BACB341u);  // 00714D29 mov dword ptr [esp+0x38], 0x8BACB341
    CallAt(c, 0x0011D8B0, 0x00714D36);  // 00714D31 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00714D36 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00714D3C add esp, 0x08
    Push(c, c.eax);  // 00714D3F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00714D40 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00714D4B);  // 00714D46 call 0x004641E0
    c.ebp = c.eax;  // 00714D4B mov ebp, eax
    c.edx = c.esp + 0x30u;  // 00714D4D lea edx, [esp+0x30]
    Push(c, c.edx);  // 00714D51 push edx
    c.eax = c.esp + 0x38u;  // 00714D52 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00714D56 push eax
    c.ecx = c.ebp;  // 00714D57 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00714D5E);  // 00714D59 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00714D5E mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x34u);  // 00714D61 mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 00714D67 jnz 0x00714D8F
        c.ecx = c.esp + 0x54u;  // 00714D69 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00714D6D push ecx
        c.edx = c.esp + 0x80u;  // 00714D6E lea edx, [esp+0x80]
        Push(c, c.edx);  // 00714D75 push edx
        c.ecx = c.ebp;  // 00714D76 mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x8BACB341u);  // 00714D78 mov dword ptr [esp+0x5C], 0x8BACB341
        W32(c.esp + 0x60u, 0x0u);  // 00714D80 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x00714D8D);  // 00714D88 call 0x004608A0
        c.eax = R32(c.eax);  // 00714D8D mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 00714D8F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00714D92 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 00714D9A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00714D9E push eax
    c.ecx = c.esp + 0x1Cu;  // 00714D9F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00714DA3 push ecx
    Push(c, c.edi);  // 00714DA4 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00714DA5 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00714DAB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00714DB1 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00714DBD);  // 00714DB7 call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 00714DBD mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 00714DC1 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 00714DC5 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 00714DCD mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 00714DD1 mov [esp+0x48], edx
    c.edx = c.esp + 0x20u;  // 00714DD5 lea edx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 00714DD9 mov [esp+0x4C], eax
    Push(c, c.edx);  // 00714DDD push edx
    c.eax = c.esp + 0x34u;  // 00714DDE lea eax, [esp+0x34]
    Push(c, c.eax);  // 00714DE2 push eax
    Push(c, c.edi);  // 00714DE3 push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 00714DE4 mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00714DE8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00714DEE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00714DF4 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x00714E00);  // 00714DFA call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00714E00 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00714E04 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00714E08 mov eax, [esp+0x44]
    Push(c, c.ebp);  // 00714E0C push ebp
    W32(c.esp + 0x64u, c.ecx);  // 00714E0D mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 00714E11 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00714E15 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00714E16 mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 00714E1A lea edx, [esp+0x68]
    Push(c, c.edx);  // 00714E1E push edx
    Push(c, 0x54E3B2B6u);  // 00714E1F push 0x54E3B2B6
    Push(c, c.esi);  // 00714E24 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 00714E25 mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x00714E2F);  // 00714E29 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00714E2F add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 00714E32 lea ecx, [esp+0x5C]
    W8(c.esp + 0x128u, uint8_t(0x28u));  // 00714E36 mov byte ptr [esp+0x128], 0x28
    CallAt(c, 0x0011D640, 0x00714E43);  // 00714E3E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00714E43 lea ecx, [esp+0x14]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00714E47 mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x00714E53);  // 00714E4E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00714E53 lea ecx, [esp+0x10]
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00714E57 mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00714E67);  // 00714E62 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00714E67 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00714E6C push eax
    Push(c, c.ecx);  // 00714E6D push ecx
    c.eax = c.esp;  // 00714E6E mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00714E70 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 00714E74 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00714E7B);  // 00714E76 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 00714E7B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00714E80 add esp, 0x08
    if (c.eax != 0) {  // 00714E85 jz 0x00714E8C
        c.eax = c.eax + 0x4u;  // 00714E87 add eax, 0x04
        goto loc_00714E8E;  // 00714E8A jmp 0x00714E8E
    }
    c.eax = 0u;  // 00714E8C xor eax, eax
loc_00714E8E:
    c.ecx = R32(0x8CBA38u);  // 00714E8E mov ecx, [0x008CBA38]
    c.eax = R32(c.eax);  // 00714E94 mov eax, [eax]
    Push(c, c.ecx);  // 00714E96 push ecx
    Push(c, c.eax);  // 00714E97 push eax
    CallAt(c, R32(0x9225CCu), 0x00714E9E);  // 00714E98 call [0x009225CC]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x144u)));  // 00714E9E cvtsi2ss xmm0, [esp+0x144]
    FstpF(c, c.esp + 0x74u);  // 00714EA7 fstp [esp+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x74u);  // 00714EAB divss xmm0, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00714EB1 movss [esp+0x78], xmm0
    c.edx = R32(c.esp + 0x78u);  // 00714EB7 mov edx, [esp+0x78]
    c.esp = c.esp + 0x8u;  // 00714EBB add esp, 0x08
    W32(c.esp + 0x60u, 0x0u);  // 00714EBE mov dword ptr [esp+0x60], 0x00
    W32(c.esp + 0x30u, c.edx);  // 00714EC6 mov [esp+0x30], edx
    SetLow8(c.ebx, 0x2Bu);  // 00714ECA mov bl, 0x2B
    c.esp = c.esp;  // 00714ECC lea esp, [esp]
loc_00714ED0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x60u)));  // 00714ED0 cvtsi2ss xmm0, [esp+0x60]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00714ED6 movss xmm1, dword ptr [esp+0x30]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00714EDF jbe 0x00714EE8
        c.eax = 0x1u;  // 00714EE1 mov eax, 0x01
        goto loc_00714EEA;  // 00714EE6 jmp 0x00714EEA
    }
    c.eax = 0u;  // 00714EE8 xor eax, eax
loc_00714EEA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00714EEA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00714EF5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, 0x7F5C28u);  // 00714EF9 push 0x7F5C28
    if (EvenParity(ua & ub)) {  // 00714EFE jnp 0x007150B6
        c.ecx = c.esp + 0x3Cu;  // 00714F04 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x00714F0D);  // 00714F08 call 0x0011EB50
        Push(c, 0x7F5C28u);  // 00714F0D push 0x7F5C28
        c.ecx = c.esp + 0x14u;  // 00714F12 lea ecx, [esp+0x14]
        W32(c.esp + 0x12Cu, 0x2Au);  // 00714F16 mov dword ptr [esp+0x12C], 0x2A
        CallAt(c, 0x0011EB50, 0x00714F26);  // 00714F21 call 0x0011EB50
        c.eax = c.esp + 0x5Cu;  // 00714F26 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 00714F2A push eax
        c.ecx = c.esp + 0x134u;  // 00714F2B lea ecx, [esp+0x134]
        W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00714F32 mov byte ptr [esp+0x12C], bl
        CallAt(c, 0x0011A170, 0x00714F3E);  // 00714F39 call 0x0011A170
        Push(c, c.eax);  // 00714F3E push eax
        c.ecx = c.esp + 0x68u;  // 00714F3F lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00714F43 push ecx
        W8(c.esp + 0x130u, uint8_t(0x2Cu));  // 00714F44 mov byte ptr [esp+0x130], 0x2C
        W32(c.esp + 0x3Cu, 0x83E2EB2Fu);  // 00714F4C mov dword ptr [esp+0x3C], 0x83E2EB2F
        CallAt(c, 0x0011D8B0, 0x00714F59);  // 00714F54 call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 00714F59 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00714F5F add esp, 0x08
        Push(c, c.eax);  // 00714F62 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00714F63 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x00714F6E);  // 00714F69 call 0x004641E0
        c.ebp = c.eax;  // 00714F6E mov ebp, eax
        c.edx = c.esp + 0x34u;  // 00714F70 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00714F74 push edx
        c.eax = c.esp + 0x18u;  // 00714F75 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00714F79 push eax
        c.ecx = c.ebp;  // 00714F7A mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x00714F81);  // 00714F7C call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 00714F81 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x14u);  // 00714F84 mov eax, [esp+0x14]
        if (c.eax == c.ecx) {  // 00714F8A jnz 0x00714FB6
            c.ecx = c.esp + 0x54u;  // 00714F8C lea ecx, [esp+0x54]
            Push(c, c.ecx);  // 00714F90 push ecx
            c.edx = c.esp + 0x80u;  // 00714F91 lea edx, [esp+0x80]
            Push(c, c.edx);  // 00714F98 push edx
            c.ecx = c.ebp;  // 00714F99 mov ecx, ebp
            W32(c.esp + 0x5Cu, 0x83E2EB2Fu);  // 00714F9B mov dword ptr [esp+0x5C], 0x83E2EB2F
            W32(c.esp + 0x60u, 0x0u);  // 00714FA3 mov dword ptr [esp+0x60], 0x00
            CallAt(c, 0x004608A0, 0x00714FB0);  // 00714FAB call 0x004608A0
            c.eax = R32(c.eax);  // 00714FB0 mov eax, [eax]
            W32(c.esp + 0x14u, c.eax);  // 00714FB2 mov [esp+0x14], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 00714FB6 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00714FB9 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x38u;  // 00714FC1 lea eax, [esp+0x38]
        Push(c, c.eax);  // 00714FC5 push eax
        c.ecx = c.esp + 0x1Cu;  // 00714FC6 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00714FCA push ecx
        Push(c, c.edi);  // 00714FCB push edi
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00714FCC movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00714FD2 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00714FD8 movss [esp+0x2C], xmm0
        CallAt(c, R32(0x922620u), 0x00714FE4);  // 00714FDE call [0x00922620]
        c.edx = R32(c.esp + 0x24u);  // 00714FE4 mov edx, [esp+0x24]
        c.eax = R32(c.esp + 0x28u);  // 00714FE8 mov eax, [esp+0x28]
        LoadSS(c, 0, R32(0x922EB8u));  // 00714FEC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x2Cu);  // 00714FF4 mov ecx, [esp+0x2C]
        W32(c.esp + 0x48u, c.edx);  // 00714FF8 mov [esp+0x48], edx
        c.edx = c.esp + 0x1Cu;  // 00714FFC lea edx, [esp+0x1C]
        W32(c.esp + 0x4Cu, c.eax);  // 00715000 mov [esp+0x4C], eax
        Push(c, c.edx);  // 00715004 push edx
        c.eax = c.esp + 0x34u;  // 00715005 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00715009 push eax
        Push(c, c.edi);  // 0071500A push edi
        W32(c.esp + 0x5Cu, c.ecx);  // 0071500B mov [esp+0x5C], ecx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071500F movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00715015 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0071501B movss [esp+0x44], xmm0
        CallAt(c, R32(0x92261Cu), 0x00715027);  // 00715021 call [0x0092261C]
        c.ecx = R32(c.esp + 0x3Cu);  // 00715027 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x40u);  // 0071502B mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 0071502F mov eax, [esp+0x44]
        Push(c, c.ebp);  // 00715033 push ebp
        W32(c.esp + 0x64u, c.ecx);  // 00715034 mov [esp+0x64], ecx
        c.ecx = c.esp + 0x58u;  // 00715038 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0071503C push ecx
        W32(c.esp + 0x6Cu, c.edx);  // 0071503D mov [esp+0x6C], edx
        c.edx = c.esp + 0x68u;  // 00715041 lea edx, [esp+0x68]
        Push(c, c.edx);  // 00715045 push edx
        Push(c, 0x54E3B2B6u);  // 00715046 push 0x54E3B2B6
        Push(c, c.esi);  // 0071504B push esi
        W32(c.esp + 0x7Cu, c.eax);  // 0071504C mov [esp+0x7C], eax
        CallAt(c, R32(0x9224C0u), 0x00715056);  // 00715050 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00715056 add esp, 0x2C
        c.ecx = c.esp + 0x5Cu;  // 00715059 lea ecx, [esp+0x5C]
        W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 0071505D mov byte ptr [esp+0x128], bl
        CallAt(c, 0x0011D640, 0x00715069);  // 00715064 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00715069 lea ecx, [esp+0x10]
        W8(c.esp + 0x128u, uint8_t(0x2Au));  // 0071506D mov byte ptr [esp+0x128], 0x2A
        CallAt(c, 0x0011D640, 0x0071507A);  // 00715075 call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 0071507A lea ecx, [esp+0x38]
        W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 0071507E mov dword ptr [esp+0x128], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0071508E);  // 00715089 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0071508E mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00715093 push eax
        Push(c, c.ecx);  // 00715094 push ecx
        c.eax = c.esp;  // 00715095 mov eax, esp
        W32(c.esp + 0x80u, c.esp);  // 00715097 mov [esp+0x80], esp
        W32(c.eax, c.esi);  // 0071509E mov [eax], esi
        CallAt(c, 0x0011E570, 0x007150A5);  // 007150A0 call 0x0011E570
        c.eax = R32(c.esp + 0x68u);  // 007150A5 mov eax, [esp+0x68]
        c.esp = c.esp + 0x8u;  // 007150A9 add esp, 0x08
        c.eax = c.eax + 1u;  // 007150AC inc eax
        W32(c.esp + 0x60u, c.eax);  // 007150AD mov [esp+0x60], eax
        goto loc_00714ED0;  // 007150B1 jmp 0x00714ED0
    }
    c.ecx = c.esp + 0x14u;  // 007150B6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007150BF);  // 007150BA call 0x0011EB50
    Push(c, 0x7F5C28u);  // 007150BF push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 007150C4 lea ecx, [esp+0x18]
    W32(c.esp + 0x12Cu, 0x2Du);  // 007150C8 mov dword ptr [esp+0x12C], 0x2D
    CallAt(c, 0x0011EB50, 0x007150D8);  // 007150D3 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 007150D8 lea eax, [esp+0x5C]
    SetLow8(c.ebx, 0x2Eu);  // 007150DC mov bl, 0x2E
    Push(c, c.eax);  // 007150DE push eax
    c.ecx = c.esp + 0x134u;  // 007150DF lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 007150E6 mov byte ptr [esp+0x12C], bl
    CallAt(c, 0x0011A170, 0x007150F2);  // 007150ED call 0x0011A170
    Push(c, c.eax);  // 007150F2 push eax
    c.ecx = c.esp + 0x68u;  // 007150F3 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 007150F7 push ecx
    W8(c.esp + 0x130u, uint8_t(0x2Fu));  // 007150F8 mov byte ptr [esp+0x130], 0x2F
    W32(c.esp + 0x38u, 0x75967325u);  // 00715100 mov dword ptr [esp+0x38], 0x75967325
    CallAt(c, 0x0011D8B0, 0x0071510D);  // 00715108 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071510D mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00715113 add esp, 0x08
    Push(c, c.eax);  // 00715116 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00715117 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00715122);  // 0071511D call 0x004641E0
    c.ebp = c.eax;  // 00715122 mov ebp, eax
    c.edx = c.esp + 0x30u;  // 00715124 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00715128 push edx
    c.eax = c.esp + 0x38u;  // 00715129 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0071512D push eax
    c.ecx = c.ebp;  // 0071512E mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00715135);  // 00715130 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00715135 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x34u);  // 00715138 mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 0071513E jnz 0x00715166
        c.ecx = c.esp + 0x54u;  // 00715140 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00715144 push ecx
        c.edx = c.esp + 0x80u;  // 00715145 lea edx, [esp+0x80]
        Push(c, c.edx);  // 0071514C push edx
        c.ecx = c.ebp;  // 0071514D mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x75967325u);  // 0071514F mov dword ptr [esp+0x5C], 0x75967325
        W32(c.esp + 0x60u, 0x0u);  // 00715157 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x00715164);  // 0071515F call 0x004608A0
        c.eax = R32(c.eax);  // 00715164 mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 00715166 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00715169 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 00715171 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00715175 push eax
    c.ecx = c.esp + 0x1Cu;  // 00715176 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071517A push ecx
    Push(c, c.edi);  // 0071517B push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071517C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00715182 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00715188 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00715194);  // 0071518E call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 00715194 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 00715198 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071519C movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 007151A4 mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 007151A8 mov [esp+0x48], edx
    c.edx = c.esp + 0x20u;  // 007151AC lea edx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 007151B0 mov [esp+0x4C], eax
    Push(c, c.edx);  // 007151B4 push edx
    c.eax = c.esp + 0x34u;  // 007151B5 lea eax, [esp+0x34]
    Push(c, c.eax);  // 007151B9 push eax
    Push(c, c.edi);  // 007151BA push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 007151BB mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007151BF movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007151C5 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007151CB movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x007151D7);  // 007151D1 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 007151D7 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 007151DB mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 007151DF mov eax, [esp+0x44]
    Push(c, c.ebp);  // 007151E3 push ebp
    W32(c.esp + 0x64u, c.ecx);  // 007151E4 mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 007151E8 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 007151EC push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 007151ED mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 007151F1 lea edx, [esp+0x68]
    Push(c, c.edx);  // 007151F5 push edx
    Push(c, 0x54E3B2B6u);  // 007151F6 push 0x54E3B2B6
    Push(c, c.esi);  // 007151FB push esi
    W32(c.esp + 0x7Cu, c.eax);  // 007151FC mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x00715206);  // 00715200 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00715206 add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 00715209 lea ecx, [esp+0x5C]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 0071520D mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x00715219);  // 00715214 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00715219 lea ecx, [esp+0x14]
    W8(c.esp + 0x128u, uint8_t(0x2Du));  // 0071521D mov byte ptr [esp+0x128], 0x2D
    CallAt(c, 0x0011D640, 0x0071522A);  // 00715225 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0071522A lea ecx, [esp+0x10]
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 0071522E mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071523E);  // 00715239 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0071523E mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00715243 push eax
    Push(c, c.ecx);  // 00715244 push ecx
    c.eax = c.esp;  // 00715245 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00715247 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 0071524B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00715252);  // 0071524D call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 00715252 mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 00715258 push 0x18
    CallAt(c, R32(0x922928u), 0x00715260);  // 0071525A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00715260 add esp, 0x0C
    if (c.eax != 0) {  // 00715265 jz 0x00715286
        W32(c.eax, 0x7FFBE4u);  // 00715267 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 0071526D mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 00715274 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00715277 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1u);  // 0071527A mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 00715281 mov [eax+0x14], ebp
        goto loc_00715288;  // 00715284 jmp 0x00715288
    }
    c.eax = 0u;  // 00715286 xor eax, eax
loc_00715288:
    Push(c, 0x0u);  // 00715288 push 0x00
    Push(c, c.eax);  // 0071528A push eax
    Push(c, c.esi);  // 0071528B push esi
    Push(c, 0x0u);  // 0071528C push 0x00
    Push(c, 0x0u);  // 0071528E push 0x00
    Push(c, 0x0u);  // 00715290 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00715298);  // 00715292 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00715298 add esp, 0x18
loc_0071529B:
    Push(c, c.esi);  // 0071529B push esi
    CallAt(c, 0x0011DB20, 0x007152A1);  // 0071529C call 0x0011DB20
    c.ebp = c.eax;  // 007152A1 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 007152A3 add esp, 0x04
    if (c.ebp == 0) {  // 007152A8 jnz 0x007152AF
        c.ebp = 0x922E94u;  // 007152AA mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 007152AF push 0xF895A04C
    c.ecx = c.ebp;  // 007152B4 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x007152BB);  // 007152B6 call 0x0011DB70
    if (c.eax == 0) {  // 007152BD jnz 0x007152D1
        c.eax = R32(0x922EC0u);  // 007152BF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007152C4 push eax
        Push(c, 0xF895A04Cu);  // 007152C5 push 0xF895A04C
        c.ecx = c.ebp;  // 007152CA mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x007152D1);  // 007152CC call 0x0011EA10
    }
    if (R32(c.eax) != 0x3Du) goto loc_007154C4;  // 007152D4 jnz 0x007154C4
    Push(c, 0x7F5C28u);  // 007152DA push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 007152DF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007152E8);  // 007152E3 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 007152E8 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 007152ED lea ecx, [esp+0x18]
    W32(c.esp + 0x12Cu, 0x30u);  // 007152F1 mov dword ptr [esp+0x12C], 0x30
    CallAt(c, 0x0011EB50, 0x00715301);  // 007152FC call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 00715301 lea eax, [esp+0x5C]
    SetLow8(c.ebx, 0x31u);  // 00715305 mov bl, 0x31
    Push(c, c.eax);  // 00715307 push eax
    c.ecx = c.esp + 0x134u;  // 00715308 lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 0071530F mov byte ptr [esp+0x12C], bl
    CallAt(c, 0x0011A170, 0x0071531B);  // 00715316 call 0x0011A170
    Push(c, c.eax);  // 0071531B push eax
    c.ecx = c.esp + 0x68u;  // 0071531C lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00715320 push ecx
    W8(c.esp + 0x130u, uint8_t(0x32u));  // 00715321 mov byte ptr [esp+0x130], 0x32
    W32(c.esp + 0x38u, 0x7C3F6E78u);  // 00715329 mov dword ptr [esp+0x38], 0x7C3F6E78
    CallAt(c, 0x0011D8B0, 0x00715336);  // 00715331 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00715336 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071533C add esp, 0x08
    Push(c, c.eax);  // 0071533F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00715340 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0071534B);  // 00715346 call 0x004641E0
    c.ebp = c.eax;  // 0071534B mov ebp, eax
    c.edx = c.esp + 0x30u;  // 0071534D lea edx, [esp+0x30]
    Push(c, c.edx);  // 00715351 push edx
    c.eax = c.esp + 0x38u;  // 00715352 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00715356 push eax
    c.ecx = c.ebp;  // 00715357 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0071535E);  // 00715359 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0071535E mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x34u);  // 00715361 mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 00715367 jnz 0x0071538F
        c.ecx = c.esp + 0x54u;  // 00715369 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0071536D push ecx
        c.edx = c.esp + 0x80u;  // 0071536E lea edx, [esp+0x80]
        Push(c, c.edx);  // 00715375 push edx
        c.ecx = c.ebp;  // 00715376 mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x7C3F6E78u);  // 00715378 mov dword ptr [esp+0x5C], 0x7C3F6E78
        W32(c.esp + 0x60u, 0x0u);  // 00715380 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x0071538D);  // 00715388 call 0x004608A0
        c.eax = R32(c.eax);  // 0071538D mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 0071538F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00715392 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 0071539A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071539E push eax
    c.ecx = c.esp + 0x1Cu;  // 0071539F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007153A3 push ecx
    Push(c, c.edi);  // 007153A4 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007153A5 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007153AB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007153B1 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x007153BD);  // 007153B7 call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 007153BD mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 007153C1 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 007153C5 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 007153CD mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 007153D1 mov [esp+0x48], edx
    c.edx = c.esp + 0x20u;  // 007153D5 lea edx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 007153D9 mov [esp+0x4C], eax
    Push(c, c.edx);  // 007153DD push edx
    c.eax = c.esp + 0x34u;  // 007153DE lea eax, [esp+0x34]
    Push(c, c.eax);  // 007153E2 push eax
    Push(c, c.edi);  // 007153E3 push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 007153E4 mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007153E8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007153EE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007153F4 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x00715400);  // 007153FA call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00715400 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00715404 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00715408 mov eax, [esp+0x44]
    Push(c, c.ebp);  // 0071540C push ebp
    W32(c.esp + 0x64u, c.ecx);  // 0071540D mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 00715411 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00715415 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00715416 mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 0071541A lea edx, [esp+0x68]
    Push(c, c.edx);  // 0071541E push edx
    Push(c, 0x54E3B2B6u);  // 0071541F push 0x54E3B2B6
    Push(c, c.esi);  // 00715424 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 00715425 mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x0071542F);  // 00715429 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0071542F add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 00715432 lea ecx, [esp+0x5C]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00715436 mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x00715442);  // 0071543D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00715442 lea ecx, [esp+0x14]
    W8(c.esp + 0x128u, uint8_t(0x30u));  // 00715446 mov byte ptr [esp+0x128], 0x30
    CallAt(c, 0x0011D640, 0x00715453);  // 0071544E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00715453 lea ecx, [esp+0x10]
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00715457 mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00715467);  // 00715462 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00715467 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0071546C push eax
    Push(c, c.ecx);  // 0071546D push ecx
    c.eax = c.esp;  // 0071546E mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00715470 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 00715474 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0071547B);  // 00715476 call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 0071547B mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 00715481 push 0x18
    CallAt(c, R32(0x922928u), 0x00715489);  // 00715483 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00715489 add esp, 0x0C
    if (c.eax != 0) {  // 0071548E jz 0x007154AF
        W32(c.eax, 0x7FFBE4u);  // 00715490 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 00715496 mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 0071549D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 007154A0 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x3Eu);  // 007154A3 mov dword ptr [eax+0x10], 0x3E
        W32(c.eax + 0x14u, c.ebp);  // 007154AA mov [eax+0x14], ebp
        goto loc_007154B1;  // 007154AD jmp 0x007154B1
    }
    c.eax = 0u;  // 007154AF xor eax, eax
loc_007154B1:
    Push(c, 0x0u);  // 007154B1 push 0x00
    Push(c, c.eax);  // 007154B3 push eax
    Push(c, c.esi);  // 007154B4 push esi
    Push(c, 0x0u);  // 007154B5 push 0x00
    Push(c, 0x0u);  // 007154B7 push 0x00
    Push(c, 0x0u);  // 007154B9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007154C1);  // 007154BB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007154C1 add esp, 0x18
loc_007154C4:
    SetLow8(c.ebx, 0x34u);  // 007154C4 mov bl, 0x34
loc_007154C6:
    Push(c, c.esi);  // 007154C6 push esi
    CallAt(c, 0x0011DB20, 0x007154CC);  // 007154C7 call 0x0011DB20
    c.ebp = c.eax;  // 007154CC mov ebp, eax
    c.esp = c.esp + 0x4u;  // 007154CE add esp, 0x04
    if (c.ebp == 0) {  // 007154D3 jnz 0x007154DA
        c.ebp = 0x922E94u;  // 007154D5 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 007154DA push 0xF895A04C
    c.ecx = c.ebp;  // 007154DF mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x007154E6);  // 007154E1 call 0x0011DB70
    if (c.eax == 0) {  // 007154E8 jnz 0x007154FC
        c.eax = R32(0x922EC0u);  // 007154EA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007154EF push eax
        Push(c, 0xF895A04Cu);  // 007154F0 push 0xF895A04C
        c.ecx = c.ebp;  // 007154F5 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x007154FC);  // 007154F7 call 0x0011EA10
    }
    if (R32(c.eax) == 0x3Eu) {  // 007154FF jnz 0x007156B3
        Push(c, 0x7F5C28u);  // 00715505 push 0x7F5C28
        c.ecx = c.esp + 0x3Cu;  // 0071550A lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x00715513);  // 0071550E call 0x0011EB50
        Push(c, 0x7F5C28u);  // 00715513 push 0x7F5C28
        c.ecx = c.esp + 0x14u;  // 00715518 lea ecx, [esp+0x14]
        W32(c.esp + 0x12Cu, 0x33u);  // 0071551C mov dword ptr [esp+0x12C], 0x33
        CallAt(c, 0x0011EB50, 0x0071552C);  // 00715527 call 0x0011EB50
        c.eax = c.esp + 0x34u;  // 0071552C lea eax, [esp+0x34]
        Push(c, c.eax);  // 00715530 push eax
        c.ecx = c.esp + 0x134u;  // 00715531 lea ecx, [esp+0x134]
        W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00715538 mov byte ptr [esp+0x12C], bl
        CallAt(c, 0x0011A170, 0x00715544);  // 0071553F call 0x0011A170
        Push(c, c.eax);  // 00715544 push eax
        c.ecx = c.esp + 0x68u;  // 00715545 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00715549 push ecx
        W8(c.esp + 0x130u, uint8_t(0x35u));  // 0071554A mov byte ptr [esp+0x130], 0x35
        W32(c.esp + 0x38u, 0xC4C2DE13u);  // 00715552 mov dword ptr [esp+0x38], 0xC4C2DE13
        CallAt(c, 0x0011D8B0, 0x0071555F);  // 0071555A call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 0071555F mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00715565 add esp, 0x08
        Push(c, c.eax);  // 00715568 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00715569 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x00715574);  // 0071556F call 0x004641E0
        c.ebp = c.eax;  // 00715574 mov ebp, eax
        c.edx = c.esp + 0x30u;  // 00715576 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0071557A push edx
        c.eax = c.esp + 0x18u;  // 0071557B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0071557F push eax
        c.ecx = c.ebp;  // 00715580 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x00715587);  // 00715582 call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 00715587 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x14u);  // 0071558A mov eax, [esp+0x14]
        if (c.eax == c.ecx) {  // 00715590 jnz 0x007155BC
            c.ecx = c.esp + 0x54u;  // 00715592 lea ecx, [esp+0x54]
            Push(c, c.ecx);  // 00715596 push ecx
            c.edx = c.esp + 0x80u;  // 00715597 lea edx, [esp+0x80]
            Push(c, c.edx);  // 0071559E push edx
            c.ecx = c.ebp;  // 0071559F mov ecx, ebp
            W32(c.esp + 0x5Cu, 0xC4C2DE13u);  // 007155A1 mov dword ptr [esp+0x5C], 0xC4C2DE13
            W32(c.esp + 0x60u, 0x0u);  // 007155A9 mov dword ptr [esp+0x60], 0x00
            CallAt(c, 0x004608A0, 0x007155B6);  // 007155B1 call 0x004608A0
            c.eax = R32(c.eax);  // 007155B6 mov eax, [eax]
            W32(c.esp + 0x14u, c.eax);  // 007155B8 mov [esp+0x14], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 007155BC mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 007155BF movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x38u;  // 007155C7 lea eax, [esp+0x38]
        Push(c, c.eax);  // 007155CB push eax
        c.ecx = c.esp + 0x1Cu;  // 007155CC lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 007155D0 push ecx
        Push(c, c.edi);  // 007155D1 push edi
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007155D2 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007155D8 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007155DE movss [esp+0x2C], xmm0
        CallAt(c, R32(0x922620u), 0x007155EA);  // 007155E4 call [0x00922620]
        c.edx = R32(c.esp + 0x24u);  // 007155EA mov edx, [esp+0x24]
        c.eax = R32(c.esp + 0x28u);  // 007155EE mov eax, [esp+0x28]
        LoadSS(c, 0, R32(0x922EB8u));  // 007155F2 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x2Cu);  // 007155FA mov ecx, [esp+0x2C]
        W32(c.esp + 0x48u, c.edx);  // 007155FE mov [esp+0x48], edx
        c.edx = c.esp + 0x1Cu;  // 00715602 lea edx, [esp+0x1C]
        W32(c.esp + 0x4Cu, c.eax);  // 00715606 mov [esp+0x4C], eax
        Push(c, c.edx);  // 0071560A push edx
        c.eax = c.esp + 0x34u;  // 0071560B lea eax, [esp+0x34]
        Push(c, c.eax);  // 0071560F push eax
        Push(c, c.edi);  // 00715610 push edi
        W32(c.esp + 0x5Cu, c.ecx);  // 00715611 mov [esp+0x5C], ecx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00715615 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0071561B movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00715621 movss [esp+0x44], xmm0
        CallAt(c, R32(0x92261Cu), 0x0071562D);  // 00715627 call [0x0092261C]
        c.ecx = R32(c.esp + 0x3Cu);  // 0071562D mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x40u);  // 00715631 mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 00715635 mov eax, [esp+0x44]
        Push(c, c.ebp);  // 00715639 push ebp
        W32(c.esp + 0x64u, c.ecx);  // 0071563A mov [esp+0x64], ecx
        c.ecx = c.esp + 0x58u;  // 0071563E lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 00715642 push ecx
        W32(c.esp + 0x6Cu, c.edx);  // 00715643 mov [esp+0x6C], edx
        c.edx = c.esp + 0x68u;  // 00715647 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0071564B push edx
        Push(c, 0x54E3B2B6u);  // 0071564C push 0x54E3B2B6
        Push(c, c.esi);  // 00715651 push esi
        W32(c.esp + 0x7Cu, c.eax);  // 00715652 mov [esp+0x7C], eax
        CallAt(c, R32(0x9224C0u), 0x0071565C);  // 00715656 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0071565C add esp, 0x2C
        c.ecx = c.esp + 0x34u;  // 0071565F lea ecx, [esp+0x34]
        W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00715663 mov byte ptr [esp+0x128], bl
        CallAt(c, 0x0011D640, 0x0071566F);  // 0071566A call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 0071566F lea ecx, [esp+0x10]
        W8(c.esp + 0x128u, uint8_t(0x33u));  // 00715673 mov byte ptr [esp+0x128], 0x33
        CallAt(c, 0x0011D640, 0x00715680);  // 0071567B call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 00715680 lea ecx, [esp+0x38]
        W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00715684 mov dword ptr [esp+0x128], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00715694);  // 0071568F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 00715694 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00715699 push eax
        Push(c, c.ecx);  // 0071569A push ecx
        c.eax = c.esp;  // 0071569B mov eax, esp
        W32(c.esp + 0x80u, c.esp);  // 0071569D mov [esp+0x80], esp
        W32(c.eax, c.esi);  // 007156A4 mov [eax], esi
        CallAt(c, 0x0011E570, 0x007156AB);  // 007156A6 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007156AB add esp, 0x08
        goto loc_007154C6;  // 007156AE jmp 0x007154C6
    }
    SetLow8(c.ebx, 0x37u);  // 007156B3 mov bl, 0x37
loc_007156B5:
    Push(c, c.esi);  // 007156B5 push esi
    CallAt(c, 0x0011DB20, 0x007156BB);  // 007156B6 call 0x0011DB20
    c.ebp = c.eax;  // 007156BB mov ebp, eax
    c.esp = c.esp + 0x4u;  // 007156BD add esp, 0x04
    if (c.ebp == 0) {  // 007156C2 jnz 0x007156C9
        c.ebp = 0x922E94u;  // 007156C4 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 007156C9 push 0xF895A04C
    c.ecx = c.ebp;  // 007156CE mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x007156D5);  // 007156D0 call 0x0011DB70
    if (c.eax == 0) {  // 007156D7 jnz 0x007156EB
        c.eax = R32(0x922EC0u);  // 007156D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007156DE push eax
        Push(c, 0xF895A04Cu);  // 007156DF push 0xF895A04C
        c.ecx = c.ebp;  // 007156E4 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x007156EB);  // 007156E6 call 0x0011EA10
    }
    if (R32(c.eax) != 0x3Fu) goto loc_007158E8;  // 007156EE jnz 0x007158E8
    Push(c, 0x7F5C28u);  // 007156F4 push 0x7F5C28
    c.ecx = c.esp + 0x3Cu;  // 007156F9 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00715702);  // 007156FD call 0x0011EB50
    Push(c, 0x7F5C28u);  // 00715702 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00715707 lea ecx, [esp+0x14]
    W32(c.esp + 0x12Cu, 0x36u);  // 0071570B mov dword ptr [esp+0x12C], 0x36
    CallAt(c, 0x0011EB50, 0x0071571B);  // 00715716 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 0071571B lea eax, [esp+0x34]
    Push(c, c.eax);  // 0071571F push eax
    c.ecx = c.esp + 0x134u;  // 00715720 lea ecx, [esp+0x134]
    W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 00715727 mov byte ptr [esp+0x12C], bl
    CallAt(c, 0x0011A170, 0x00715733);  // 0071572E call 0x0011A170
    Push(c, c.eax);  // 00715733 push eax
    c.ecx = c.esp + 0x68u;  // 00715734 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00715738 push ecx
    W8(c.esp + 0x130u, uint8_t(0x38u));  // 00715739 mov byte ptr [esp+0x130], 0x38
    W32(c.esp + 0x38u, 0x28CD8C53u);  // 00715741 mov dword ptr [esp+0x38], 0x28CD8C53
    CallAt(c, 0x0011D8B0, 0x0071574E);  // 00715749 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071574E mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00715754 add esp, 0x08
    Push(c, c.eax);  // 00715757 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00715758 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00715763);  // 0071575E call 0x004641E0
    c.ebp = c.eax;  // 00715763 mov ebp, eax
    c.edx = c.esp + 0x30u;  // 00715765 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00715769 push edx
    c.eax = c.esp + 0x18u;  // 0071576A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0071576E push eax
    c.ecx = c.ebp;  // 0071576F mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00715776);  // 00715771 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00715776 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00715779 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0071577F jnz 0x007157AB
        c.ecx = c.esp + 0x54u;  // 00715781 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00715785 push ecx
        c.edx = c.esp + 0x80u;  // 00715786 lea edx, [esp+0x80]
        Push(c, c.edx);  // 0071578D push edx
        c.ecx = c.ebp;  // 0071578E mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x28CD8C53u);  // 00715790 mov dword ptr [esp+0x5C], 0x28CD8C53
        W32(c.esp + 0x60u, 0x0u);  // 00715798 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x007157A5);  // 007157A0 call 0x004608A0
        c.eax = R32(c.eax);  // 007157A5 mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 007157A7 mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 007157AB mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 007157AE movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x38u;  // 007157B6 lea eax, [esp+0x38]
    Push(c, c.eax);  // 007157BA push eax
    c.ecx = c.esp + 0x1Cu;  // 007157BB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007157BF push ecx
    Push(c, c.edi);  // 007157C0 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007157C1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007157C7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007157CD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x007157D9);  // 007157D3 call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 007157D9 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 007157DD mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 007157E1 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x2Cu);  // 007157E9 mov ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 007157ED mov [esp+0x48], edx
    c.edx = c.esp + 0x1Cu;  // 007157F1 lea edx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.eax);  // 007157F5 mov [esp+0x4C], eax
    Push(c, c.edx);  // 007157F9 push edx
    c.eax = c.esp + 0x34u;  // 007157FA lea eax, [esp+0x34]
    Push(c, c.eax);  // 007157FE push eax
    Push(c, c.edi);  // 007157FF push edi
    W32(c.esp + 0x5Cu, c.ecx);  // 00715800 mov [esp+0x5C], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00715804 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0071580A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00715810 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071581C);  // 00715816 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0071581C mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00715820 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00715824 mov eax, [esp+0x44]
    Push(c, c.ebp);  // 00715828 push ebp
    W32(c.esp + 0x64u, c.ecx);  // 00715829 mov [esp+0x64], ecx
    c.ecx = c.esp + 0x58u;  // 0071582D lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00715831 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00715832 mov [esp+0x6C], edx
    c.edx = c.esp + 0x68u;  // 00715836 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0071583A push edx
    Push(c, 0x54E3B2B6u);  // 0071583B push 0x54E3B2B6
    Push(c, c.esi);  // 00715840 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 00715841 mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x0071584B);  // 00715845 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0071584B add esp, 0x2C
    c.ecx = c.esp + 0x34u;  // 0071584E lea ecx, [esp+0x34]
    W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00715852 mov byte ptr [esp+0x128], bl
    CallAt(c, 0x0011D640, 0x0071585E);  // 00715859 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0071585E lea ecx, [esp+0x10]
    W8(c.esp + 0x128u, uint8_t(0x36u));  // 00715862 mov byte ptr [esp+0x128], 0x36
    CallAt(c, 0x0011D640, 0x0071586F);  // 0071586A call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0071586F lea ecx, [esp+0x38]
    W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00715873 mov dword ptr [esp+0x128], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00715883);  // 0071587E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00715883 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00715888 push eax
    Push(c, c.ecx);  // 00715889 push ecx
    c.eax = c.esp;  // 0071588A mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 0071588C mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 00715893 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0071589A);  // 00715895 call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 0071589A mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 007158A0 push 0x18
    CallAt(c, R32(0x922928u), 0x007158A8);  // 007158A2 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007158A8 add esp, 0x0C
    if (c.eax != 0) {  // 007158AD jz 0x007158CE
        W32(c.eax, 0x7FFBE4u);  // 007158AF mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 007158B5 mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 007158BC mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 007158BF mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1u);  // 007158C2 mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 007158C9 mov [eax+0x14], ebp
        goto loc_007158D0;  // 007158CC jmp 0x007158D0
    }
    c.eax = 0u;  // 007158CE xor eax, eax
loc_007158D0:
    Push(c, 0x0u);  // 007158D0 push 0x00
    Push(c, c.eax);  // 007158D2 push eax
    Push(c, c.esi);  // 007158D3 push esi
    Push(c, 0x0u);  // 007158D4 push 0x00
    Push(c, 0x0u);  // 007158D6 push 0x00
    Push(c, 0x0u);  // 007158D8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007158E0);  // 007158DA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007158E0 add esp, 0x18
    goto loc_007156B5;  // 007158E3 jmp 0x007156B5
loc_007158E8:
    Push(c, c.esi);  // 007158E8 push esi
    CallAt(c, 0x0011DB20, 0x007158EE);  // 007158E9 call 0x0011DB20
    c.ebp = c.eax;  // 007158EE mov ebp, eax
    c.esp = c.esp + 0x4u;  // 007158F0 add esp, 0x04
    if (c.ebp == 0) {  // 007158F5 jnz 0x007158FC
        c.ebp = 0x922E94u;  // 007158F7 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 007158FC push 0xF895A04C
    c.ecx = c.ebp;  // 00715901 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00715908);  // 00715903 call 0x0011DB70
    if (c.eax == 0) {  // 0071590A jnz 0x0071591E
        c.eax = R32(0x922EC0u);  // 0071590C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00715911 push eax
        Push(c, 0xF895A04Cu);  // 00715912 push 0xF895A04C
        c.ecx = c.ebp;  // 00715917 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0071591E);  // 00715919 call 0x0011EA10
    }
    if (R32(c.eax) == 0x40u) {  // 00715921 jnz 0x00715ADC
        Push(c, 0x7F5C28u);  // 00715927 push 0x7F5C28
        c.ecx = c.esp + 0x14u;  // 0071592C lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00715935);  // 00715930 call 0x0011EB50
        Push(c, 0x7F5C28u);  // 00715935 push 0x7F5C28
        c.ecx = c.esp + 0x18u;  // 0071593A lea ecx, [esp+0x18]
        W32(c.esp + 0x12Cu, 0x39u);  // 0071593E mov dword ptr [esp+0x12C], 0x39
        CallAt(c, 0x0011EB50, 0x0071594E);  // 00715949 call 0x0011EB50
        c.eax = c.esp + 0x34u;  // 0071594E lea eax, [esp+0x34]
        SetLow8(c.ebx, 0x3Au);  // 00715952 mov bl, 0x3A
        Push(c, c.eax);  // 00715954 push eax
        c.ecx = c.esp + 0x134u;  // 00715955 lea ecx, [esp+0x134]
        W8(c.esp + 0x12Cu, uint8_t((c.ebx & 0xFF)));  // 0071595C mov byte ptr [esp+0x12C], bl
        CallAt(c, 0x0011A170, 0x00715968);  // 00715963 call 0x0011A170
        c.ecx = c.esp + 0x30u;  // 00715968 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0071596C push ecx
        Push(c, c.eax);  // 0071596D push eax
        c.edx = c.esp + 0x6Cu;  // 0071596E lea edx, [esp+0x6C]
        Push(c, c.edx);  // 00715972 push edx
        W8(c.esp + 0x134u, uint8_t(0x3Bu));  // 00715973 mov byte ptr [esp+0x134], 0x3B
        W32(c.esp + 0x3Cu, 0xB57F62F1u);  // 0071597B mov dword ptr [esp+0x3C], 0xB57F62F1
        CallAt(c, 0x0011D8B0, 0x00715988);  // 00715983 call 0x0011D8B0
        c.ecx = R32(0x921FDCu);  // 00715988 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 0071598E add esp, 0x08
        Push(c, c.eax);  // 00715991 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00715992 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0071599D);  // 00715998 call 0x004641E0
        c.ecx = c.eax;  // 0071599D mov ecx, eax
        CallAt(c, 0x00461030, 0x007159A4);  // 0071599F call 0x00461030
        c.ebp = R32(c.eax);  // 007159A4 mov ebp, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 007159A6 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x10u;  // 007159AE lea eax, [esp+0x10]
        Push(c, c.eax);  // 007159B2 push eax
        c.ecx = c.esp + 0x1Cu;  // 007159B3 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 007159B7 push ecx
        Push(c, c.edi);  // 007159B8 push edi
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007159B9 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007159BF movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007159C5 movss [esp+0x2C], xmm0
        CallAt(c, R32(0x922620u), 0x007159D1);  // 007159CB call [0x00922620]
        c.edx = R32(c.esp + 0x24u);  // 007159D1 mov edx, [esp+0x24]
        c.eax = R32(c.esp + 0x28u);  // 007159D5 mov eax, [esp+0x28]
        LoadSS(c, 0, R32(0x922EB8u));  // 007159D9 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x2Cu);  // 007159E1 mov ecx, [esp+0x2C]
        W32(c.esp + 0x48u, c.edx);  // 007159E5 mov [esp+0x48], edx
        c.edx = c.esp + 0x20u;  // 007159E9 lea edx, [esp+0x20]
        W32(c.esp + 0x4Cu, c.eax);  // 007159ED mov [esp+0x4C], eax
        Push(c, c.edx);  // 007159F1 push edx
        c.eax = c.esp + 0x34u;  // 007159F2 lea eax, [esp+0x34]
        Push(c, c.eax);  // 007159F6 push eax
        Push(c, c.edi);  // 007159F7 push edi
        W32(c.esp + 0x5Cu, c.ecx);  // 007159F8 mov [esp+0x5C], ecx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007159FC movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00715A02 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00715A08 movss [esp+0x44], xmm0
        CallAt(c, R32(0x92261Cu), 0x00715A14);  // 00715A0E call [0x0092261C]
        c.ecx = R32(c.esp + 0x3Cu);  // 00715A14 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x40u);  // 00715A18 mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 00715A1C mov eax, [esp+0x44]
        Push(c, c.ebp);  // 00715A20 push ebp
        W32(c.esp + 0x64u, c.ecx);  // 00715A21 mov [esp+0x64], ecx
        c.ecx = c.esp + 0x58u;  // 00715A25 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 00715A29 push ecx
        W32(c.esp + 0x6Cu, c.edx);  // 00715A2A mov [esp+0x6C], edx
        c.edx = c.esp + 0x68u;  // 00715A2E lea edx, [esp+0x68]
        Push(c, c.edx);  // 00715A32 push edx
        Push(c, 0x54E3B2B6u);  // 00715A33 push 0x54E3B2B6
        Push(c, c.esi);  // 00715A38 push esi
        W32(c.esp + 0x7Cu, c.eax);  // 00715A39 mov [esp+0x7C], eax
        CallAt(c, R32(0x9224C0u), 0x00715A43);  // 00715A3D call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00715A43 add esp, 0x2C
        c.ecx = c.esp + 0x34u;  // 00715A46 lea ecx, [esp+0x34]
        W8(c.esp + 0x128u, uint8_t((c.ebx & 0xFF)));  // 00715A4A mov byte ptr [esp+0x128], bl
        CallAt(c, 0x0011D640, 0x00715A56);  // 00715A51 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00715A56 lea ecx, [esp+0x14]
        W8(c.esp + 0x128u, uint8_t(0x39u));  // 00715A5A mov byte ptr [esp+0x128], 0x39
        CallAt(c, 0x0011D640, 0x00715A67);  // 00715A62 call 0x0011D640
        W32(c.esp + 0x128u, 0xFFFFFFFFu);  // 00715A67 mov dword ptr [esp+0x128], 0xFFFFFFFF
        c.ecx = c.esp + 0x10u;  // 00715A72 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00715A7B);  // 00715A76 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 00715A7B mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00715A80 push eax
        Push(c, c.ecx);  // 00715A81 push ecx
        c.eax = c.esp;  // 00715A82 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 00715A84 mov [esp+0x6C], esp
        W32(c.eax, c.esi);  // 00715A88 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00715A8F);  // 00715A8A call 0x0011E570
        c.eax = c.esp + 0x44u;  // 00715A8F lea eax, [esp+0x44]
        Push(c, c.esi);  // 00715A93 push esi
        Push(c, c.eax);  // 00715A94 push eax
        CallAt(c, R32(0x922B20u), 0x00715A9B);  // 00715A95 call [0x00922B20]
        c.edx = R32(c.eax);  // 00715A9B mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 00715A9D add esp, 0x04
        c.ecx = c.esp;  // 00715AA0 mov ecx, esp
        W32(c.ecx, c.edx);  // 00715AA2 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 00715AA4 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00715AA7 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 00715AAA mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.eax);  // 00715AAD mov [ecx+0x08], eax
        c.ecx = c.esp + 0x108u;  // 00715AB0 lea ecx, [esp+0x108]
        Push(c, c.ecx);  // 00715AB7 push ecx
        CallAt(c, 0x006DEF50, 0x00715ABD);  // 00715AB8 call 0x006DEF50
        c.ecx = R32(c.eax);  // 00715ABD mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 00715ABF add esp, 0x04
        c.edx = c.esp;  // 00715AC2 mov edx, esp
        W32(c.edx, c.ecx);  // 00715AC4 mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 00715AC6 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00715AC9 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 00715ACC mov [edx+0x04], ecx
        Push(c, c.esi);  // 00715ACF push esi
        W32(c.edx + 0x8u, c.eax);  // 00715AD0 mov [edx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x00715AD9);  // 00715AD3 call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 00715AD9 add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x120u);  // 00715ADC mov ecx, [esp+0x120]
    c.edi = Pop(c);  // 00715AE3 pop edi
    c.esi = Pop(c);  // 00715AE4 pop esi
    c.ebp = Pop(c);  // 00715AE5 pop ebp
    W32(c.fs_base, c.ecx);  // 00715AE6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00715AED pop ebx
    c.esp = c.esp + 0x11Cu;  // 00715AEE add esp, 0x11C
    return Ret(c);  // 00715AF4 ret
}

// BroLvl_mons1_Event11Alley1 (007251C0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_mons1_SetGoalNodeByTargetname ("event11_chain1"), BroLvl_mons1_AliveSetGoalEntityLoop, Scr_HashName ("objective 11_1 complete"), Scr_WaitTill, BroLvl_mons1_Event11HedgerowBlast, Scr_Wait, BroLvl_mons1_SetGoalNodeByTargetname ("event11_chain2"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_GetEntArray ("event11_alley1_entrance"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_mons1_Call ("event11_axis_alley1"), BroLvl_mons1_SetGoalNodeByTargetname ("event11_chain3a"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's GScr_GetNode ("targetname", "delaney_alley1_spot1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ptrvec_ORAN, BroLvl_mons1_Call ("event11_axis_alley2"), BroLvl_mons1_SetGoalNodeByTargetname ("event11_chain3b"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ptrvec_ORAN, Scr_HashName ("objective 11_2 complete"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "event11_gateKickNode1"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("event11_gate1"), BroLvl_mons1_KickOpenFence, the script interface's Scr_QueueNotify, BroLvl_mons1_SetGoalNodeByTargetname ("event11_chain4"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_GetEntArray ("event11_smithMoveUp"), Scr_WaitTill, PtrArray_RemoveValue, the script interface's GScr_GetNode ("targetname", "event11_barnClear_helperNode_1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("objective 11_3 complete"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("MON_E11LAB_HAW_Corporalta"), Scr_WaitTill, BroLvl_mons1_SetGoalNodeByTargetname ("event11_chain_preBarn"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_GetEntArray ("event11_smithMoveUp_2"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "event11_barnClear_helperNode_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_mons1_Call ("event11_axis_barnGuys"), DynArray_PushBack, the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_ALC_03_AllClearSi"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E11LAC_HAW_Allrightfo"), Scr_WaitTill, the script interface's GScr_SaveCheckpoint ("chk_88s_barn"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3F800000, 0x82EC7941, 0x8667684F, 0xDFB0A493); threads of BroLvl_mons1_Event11AlleyTriggers, BroLvl_mons1_DelaneySpot, Scr_StartThread_ent_MONS1; in an SEH frame, its script strings released
void BroLvl_mons1_Event11Alley1(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007251C0 push 0xFFFFFFFF
    Push(c, 0x363FFDu);  // 007251C2 push 0x363FFD
    c.eax = R32(c.fs_base);  // 007251C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007251CD push eax
    W32(c.fs_base, c.esp);  // 007251CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007251D5 sub esp, 0x0C
    c.eax = R32(0x921FDCu);  // 007251D8 mov eax, [0x00921FDC]
    Push(c, c.ebx);  // 007251DD push ebx
    Push(c, c.ebp);  // 007251DE push ebp
    Push(c, c.esi);  // 007251DF push esi
    Push(c, c.edi);  // 007251E0 push edi
    c.edi = 0u;  // 007251E1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.edi);  // 007251E5 mov [esp+0x10], edi
    if (ua != ub) {  // 007251E9 jz 0x007251F0
        c.eax = c.eax + 0x4u;  // 007251EB add eax, 0x04
        goto loc_007251F2;  // 007251EE jmp 0x007251F2
    }
    c.eax = 0u;  // 007251F0 xor eax, eax
loc_007251F2:
    c.esi = R32(c.eax);  // 007251F2 mov esi, [eax]
    Push(c, 0x10u);  // 007251F4 push 0x10
    CallAt(c, R32(0x922928u), 0x007251FC);  // 007251F6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007251FC add esp, 0x04
    if (c.eax != c.edi) {  // 00725201 jz 0x00725219
        W32(c.eax, 0x7F4ADCu);  // 00725203 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x6D50E0u);  // 00725209 mov dword ptr [eax+0x04], 0x6D50E0
        W32(c.eax + 0x8u, c.esi);  // 00725210 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00725213 mov byte ptr [eax+0x0C], 0x00
        goto loc_0072521B;  // 00725217 jmp 0x0072521B
    }
    c.eax = 0u;  // 00725219 xor eax, eax
loc_0072521B:
    Push(c, c.edi);  // 0072521B push edi
    Push(c, c.eax);  // 0072521C push eax
    Push(c, c.esi);  // 0072521D push esi
    Push(c, c.edi);  // 0072521E push edi
    Push(c, c.edi);  // 0072521F push edi
    Push(c, c.edi);  // 00725220 push edi
    CallAt(c, R32(0x92216Cu), 0x00725227);  // 00725221 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00725227 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072522C add esp, 0x18
    if (c.eax != c.edi) {  // 00725231 jz 0x00725238
        c.eax = c.eax + 0x4u;  // 00725233 add eax, 0x04
        goto loc_0072523A;  // 00725236 jmp 0x0072523A
    }
    c.eax = 0u;  // 00725238 xor eax, eax
loc_0072523A:
    c.esi = R32(c.eax);  // 0072523A mov esi, [eax]
    Push(c, 0xCu);  // 0072523C push 0x0C
    CallAt(c, R32(0x922928u), 0x00725244);  // 0072523E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725244 add esp, 0x04
    if (c.eax != c.edi) {  // 00725249 jz 0x0072525D
        W32(c.eax, 0x7F5BA0u);  // 0072524B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F8260u);  // 00725251 mov dword ptr [eax+0x04], 0x6F8260
        W32(c.eax + 0x8u, c.esi);  // 00725258 mov [eax+0x08], esi
        goto loc_0072525F;  // 0072525B jmp 0x0072525F
    }
    c.eax = 0u;  // 0072525D xor eax, eax
loc_0072525F:
    Push(c, c.edi);  // 0072525F push edi
    Push(c, c.eax);  // 00725260 push eax
    Push(c, c.esi);  // 00725261 push esi
    Push(c, c.edi);  // 00725262 push edi
    Push(c, c.edi);  // 00725263 push edi
    Push(c, c.edi);  // 00725264 push edi
    CallAt(c, R32(0x92216Cu), 0x0072526B);  // 00725265 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072526B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00725270 add esp, 0x18
    if (c.eax != c.edi) {  // 00725275 jz 0x0072527C
        c.eax = c.eax + 0x4u;  // 00725277 add eax, 0x04
        goto loc_0072527E;  // 0072527A jmp 0x0072527E
    }
    c.eax = 0u;  // 0072527C xor eax, eax
loc_0072527E:
    c.esi = R32(c.eax);  // 0072527E mov esi, [eax]
    Push(c, 0x14u);  // 00725280 push 0x14
    CallAt(c, R32(0x922928u), 0x00725288);  // 00725282 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725288 add esp, 0x04
    ua = c.eax; ub = c.edi;
    c.ebx = 0x6F5910u;  // 0072528D mov ebx, 0x6F5910
    if (ua != ub) {  // 00725292 jz 0x007252AD
        W32(c.eax, 0x8023C8u);  // 00725294 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.ebx);  // 0072529A mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 0072529D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x64u);  // 007252A0 mov dword ptr [eax+0x0C], 0x64
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 007252A7 mov byte ptr [eax+0x10], 0x00
        goto loc_007252AF;  // 007252AB jmp 0x007252AF
    }
    c.eax = 0u;  // 007252AD xor eax, eax
loc_007252AF:
    Push(c, c.edi);  // 007252AF push edi
    Push(c, c.eax);  // 007252B0 push eax
    Push(c, c.esi);  // 007252B1 push esi
    Push(c, c.edi);  // 007252B2 push edi
    Push(c, c.edi);  // 007252B3 push edi
    Push(c, c.edi);  // 007252B4 push edi
    CallAt(c, R32(0x92216Cu), 0x007252BB);  // 007252B5 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007252BB add esp, 0x14
    c.ecx = c.esp;  // 007252BE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007252C0 mov [esp+0x1C], esp
    Push(c, 0x81CE98u);  // 007252C4 push 0x81CE98
    CallAt(c, 0x0011EB50, 0x007252CE);  // 007252C9 call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007252D3);  // 007252CE call 0x006D6580
    c.ecx = R32(0x921FFCu);  // 007252D3 mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 007252D9 mov eax, esp
    W32(c.eax, c.ecx);  // 007252DB mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 007252DD mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 007252E3 add edx, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 007252E9 mov [esp+0x1C], esp
    Push(c, c.edx);  // 007252ED push edx
    CallAt(c, 0x006ECEF0, 0x007252F3);  // 007252EE call 0x006ECEF0
    c.esi = R32(0x921FDCu);  // 007252F3 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007252F9 add esp, 0x08
    if (c.esi != c.edi) {  // 007252FE jz 0x00725305
        c.esi = c.esi + 0x4u;  // 00725300 add esi, 0x04
        goto loc_00725307;  // 00725303 jmp 0x00725307
    }
    c.esi = 0u;  // 00725305 xor esi, esi
loc_00725307:
    c.eax = c.esp + 0x18u;  // 00725307 lea eax, [esp+0x18]
    Push(c, 0x81AA4Cu);  // 0072530B push 0x81AA4C
    Push(c, c.eax);  // 00725310 push eax
    CallAt(c, 0x0011D890, 0x00725316);  // 00725311 call 0x0011D890
    c.ecx = R32(c.eax);  // 00725316 mov ecx, [eax]
    c.edx = R32(c.esi);  // 00725318 mov edx, [esi]
    c.esp = c.esp + 0x8u;  // 0072531A add esp, 0x08
    Push(c, c.ecx);  // 0072531D push ecx
    Push(c, c.ecx);  // 0072531E push ecx
    c.eax = c.esp;  // 0072531F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00725321 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00725325 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072532C);  // 00725327 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0072532C add esp, 0x04
    c.eax = c.esp;  // 0072532F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00725331 mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x0u));  // 00725335 mov byte ptr [eax], 0x00
    CallAt(c, 0x006FF5D0, 0x0072533D);  // 00725338 call 0x006FF5D0
    Push(c, 0x3F800000u);  // 0072533D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00725347);  // 00725342 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00725347 add esp, 0x04
    c.ecx = c.esp;  // 0072534A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072534C mov [esp+0x1C], esp
    Push(c, 0x81CE88u);  // 00725350 push 0x81CE88
    CallAt(c, 0x0011EB50, 0x0072535A);  // 00725355 call 0x0011EB50
    CallAt(c, 0x006D6580, 0x0072535F);  // 0072535A call 0x006D6580
    c.ecx = R32(0x921FFCu);  // 0072535F mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 00725365 mov eax, esp
    W32(c.eax, c.ecx);  // 00725367 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00725369 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 0072536F add edx, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 00725375 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00725379 push edx
    CallAt(c, 0x006ECEF0, 0x0072537F);  // 0072537A call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 0072537F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00725384 add esp, 0x08
    if (c.eax != c.edi) {  // 00725389 jz 0x00725390
        c.eax = c.eax + 0x4u;  // 0072538B add eax, 0x04
        goto loc_00725392;  // 0072538E jmp 0x00725392
    }
    c.eax = 0u;  // 00725390 xor eax, eax
loc_00725392:
    c.esi = R32(c.eax);  // 00725392 mov esi, [eax]
    Push(c, 0x14u);  // 00725394 push 0x14
    CallAt(c, R32(0x922928u), 0x0072539C);  // 00725396 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072539C add esp, 0x04
    if (c.eax != c.edi) {  // 007253A1 jz 0x007253BE
        W32(c.eax, 0x8023C8u);  // 007253A3 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.ebx);  // 007253A9 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 007253AC mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 007253AF mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 007253B5 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 007253B8 mov byte ptr [eax+0x10], 0x00
        goto loc_007253C0;  // 007253BC jmp 0x007253C0
    }
    c.eax = 0u;  // 007253BE xor eax, eax
loc_007253C0:
    Push(c, c.edi);  // 007253C0 push edi
    Push(c, c.eax);  // 007253C1 push eax
    Push(c, c.esi);  // 007253C2 push esi
    Push(c, c.edi);  // 007253C3 push edi
    Push(c, c.edi);  // 007253C4 push edi
    Push(c, c.edi);  // 007253C5 push edi
    CallAt(c, R32(0x92216Cu), 0x007253CC);  // 007253C6 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007253CC mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007253D1 add esp, 0x18
    if (c.eax != c.edi) {  // 007253D6 jz 0x007253DD
        c.ecx = c.eax + 0x4u;  // 007253D8 lea ecx, [eax+0x04]
        goto loc_007253DF;  // 007253DB jmp 0x007253DF
    }
    c.ecx = 0u;  // 007253DD xor ecx, ecx
loc_007253DF:
    c.edx = R32(c.ecx);  // 007253DF mov edx, [ecx]
    c.eax = c.eax + 0xA64u;  // 007253E1 add eax, 0xA64
    Push(c, c.eax);  // 007253E6 push eax
    Push(c, c.ecx);  // 007253E7 push ecx
    c.eax = c.esp;  // 007253E8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007253EA mov [esp+0x20], esp
    Push(c, 0x6ECF70u);  // 007253EE push 0x6ECF70
    Push(c, c.edi);  // 007253F3 push edi
    Push(c, c.edi);  // 007253F4 push edi
    Push(c, c.edi);  // 007253F5 push edi
    Push(c, c.edi);  // 007253F6 push edi
    W32(c.eax, c.edx);  // 007253F7 mov [eax], edx
    CallAt(c, 0x004B1850, 0x007253FE);  // 007253F9 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 007253FE add esp, 0x1C
    Push(c, 0x81CE70u);  // 00725401 push 0x81CE70
    c.ecx = c.esp + 0x18u;  // 00725406 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072540F);  // 0072540A call 0x0011EB50
    Push(c, c.edi);  // 0072540F push edi
    Push(c, c.edi);  // 00725410 push edi
    Push(c, c.edi);  // 00725411 push edi
    c.eax = c.esp + 0x20u;  // 00725412 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00725416 push 0xD786B4C
    Push(c, c.eax);  // 0072541B push eax
    W32(c.esp + 0x38u, c.edi);  // 0072541C mov [esp+0x38], edi
    CallAt(c, R32(0x9221C4u), 0x00725426);  // 00725420 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00725426 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00725429 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0072542C lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00725430 mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 00725432 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0072543B);  // 00725436 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072543B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00725440 push eax
    Push(c, c.ecx);  // 00725441 push ecx
    c.eax = c.esp;  // 00725442 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00725444 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00725448 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072544F);  // 0072544A call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072544F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00725454 add esp, 0x08
    if (c.eax != c.edi) {  // 00725459 jz 0x00725460
        c.eax = c.eax + 0x4u;  // 0072545B add eax, 0x04
        goto loc_00725462;  // 0072545E jmp 0x00725462
    }
    c.eax = 0u;  // 00725460 xor eax, eax
loc_00725462:
    c.esi = R32(c.eax);  // 00725462 mov esi, [eax]
    Push(c, 0xCu);  // 00725464 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072546C);  // 00725466 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072546C add esp, 0x04
    if (c.eax != c.edi) {  // 00725471 jz 0x00725485
        W32(c.eax, 0x7F5BA0u);  // 00725473 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D4F90u);  // 00725479 mov dword ptr [eax+0x04], 0x6D4F90
        W32(c.eax + 0x8u, c.esi);  // 00725480 mov [eax+0x08], esi
        goto loc_00725487;  // 00725483 jmp 0x00725487
    }
    c.eax = 0u;  // 00725485 xor eax, eax
loc_00725487:
    Push(c, c.edi);  // 00725487 push edi
    Push(c, c.eax);  // 00725488 push eax
    Push(c, c.esi);  // 00725489 push esi
    Push(c, c.edi);  // 0072548A push edi
    Push(c, c.edi);  // 0072548B push edi
    Push(c, c.edi);  // 0072548C push edi
    CallAt(c, R32(0x92216Cu), 0x00725493);  // 0072548D call [0x0092216C]
    c.esi = R32(0x921FDCu);  // 00725493 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00725499 add esp, 0x18
    if (c.esi != c.edi) {  // 0072549E jz 0x007254A5
        c.esi = c.esi + 0x4u;  // 007254A0 add esi, 0x04
        goto loc_007254A7;  // 007254A3 jmp 0x007254A7
    }
    c.esi = 0u;  // 007254A5 xor esi, esi
loc_007254A7:
    Push(c, c.ecx);  // 007254A7 push ecx
    c.eax = c.esp;  // 007254A8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007254AA mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x0u));  // 007254AE mov byte ptr [eax], 0x00
    c.ecx = R32(0x922EBCu);  // 007254B1 mov ecx, [0x00922EBC]
    Push(c, c.ecx);  // 007254B7 push ecx
    Push(c, c.ecx);  // 007254B8 push ecx
    c.ecx = c.esp;  // 007254B9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007254BB mov [esp+0x24], esp
    Push(c, 0x81CE5Cu);  // 007254BF push 0x81CE5C
    CallAt(c, 0x0011EB50, 0x007254C9);  // 007254C4 call 0x0011EB50
    Push(c, c.ecx);  // 007254C9 push ecx
    c.ecx = c.esp;  // 007254CA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007254CC mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 007254D0 push 0x922E90
    W32(c.esp + 0x38u, 0x1u);  // 007254D5 mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D5E0, 0x007254E2);  // 007254DD call 0x0011D5E0
    c.edx = R32(c.esi);  // 007254E2 mov edx, [esi]
    Push(c, c.ecx);  // 007254E4 push ecx
    c.eax = c.esp;  // 007254E5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007254E7 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 007254EB mov [eax], edx
    W32(c.esp + 0x38u, c.ebp);  // 007254ED mov [esp+0x38], ebp
    CallAt(c, 0x006FA860, 0x007254F6);  // 007254F1 call 0x006FA860
    c.esp = c.esp + 0x10u;  // 007254F6 add esp, 0x10
    c.ecx = c.esp;  // 007254F9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007254FB mov [esp+0x1C], esp
    Push(c, 0x81CE4Cu);  // 007254FF push 0x81CE4C
    CallAt(c, 0x0011EB50, 0x00725509);  // 00725504 call 0x0011EB50
    CallAt(c, 0x006D6580, 0x0072550E);  // 00725509 call 0x006D6580
    c.ecx = R32(0x921FFCu);  // 0072550E mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 00725514 mov eax, esp
    W32(c.eax, c.ecx);  // 00725516 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00725518 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 0072551E add edx, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 00725524 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00725528 push edx
    CallAt(c, 0x006ECEF0, 0x0072552E);  // 00725529 call 0x006ECEF0
    c.esp = c.esp + 0x8u;  // 0072552E add esp, 0x08
    Push(c, 0x82DDA8u);  // 00725531 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00725536 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072553F);  // 0072553A call 0x0011EB50
    c.ebx = 0x2u;  // 0072553F mov ebx, 0x02
    Push(c, 0x81CE34u);  // 00725544 push 0x81CE34
    c.ecx = c.esp + 0x18u;  // 00725549 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebx);  // 0072554D mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00725556);  // 00725551 call 0x0011EB50
    Push(c, c.edi);  // 00725556 push edi
    Push(c, c.edi);  // 00725557 push edi
    c.eax = c.esp + 0x20u;  // 00725558 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0072555C push eax
    c.ecx = c.esp + 0x20u;  // 0072555D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00725561 push ecx
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 00725562 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221CCu), 0x0072556D);  // 00725567 call [0x009221CC]
    c.edx = R32(0x921FDCu);  // 0072556D mov edx, [0x00921FDC]
    c.esi = c.eax;  // 00725573 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00725575 add esp, 0x10
    zf = c.esi == c.ebp;  // 00725578 cmp esi, ebp
    if (zf) c.esi = c.edi;  // 0072557A cmovz esi, edi
    c.edi = R32(c.edx + 0xA78u);  // 0072557D mov edi, [edx+0xA78]
    Push(c, 0x10u);  // 00725583 push 0x10
    CallAt(c, R32(0x922928u), 0x0072558B);  // 00725585 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072558B add esp, 0x04
    if (c.eax != 0) {  // 00725590 jz 0x007255A7
        W32(c.eax, 0x7F4AACu);  // 00725592 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6DF3E0u);  // 00725598 mov dword ptr [eax+0x04], 0x6DF3E0
        W32(c.eax + 0x8u, c.edi);  // 0072559F mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 007255A2 mov [eax+0x0C], esi
        goto loc_007255A9;  // 007255A5 jmp 0x007255A9
    }
    c.eax = 0u;  // 007255A7 xor eax, eax
loc_007255A9:
    Push(c, 0x0u);  // 007255A9 push 0x00
    Push(c, c.eax);  // 007255AB push eax
    Push(c, c.edi);  // 007255AC push edi
    Push(c, 0x0u);  // 007255AD push 0x00
    Push(c, 0x0u);  // 007255AF push 0x00
    Push(c, 0x0u);  // 007255B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007255B9);  // 007255B3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007255B9 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 007255BC lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 007255C0 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x007255C9);  // 007255C4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 007255C9 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebp);  // 007255CD mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x007255D6);  // 007255D1 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 007255D6 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 007255DD jz 0x007255E4
        c.ecx = c.eax + 0x4u;  // 007255DF lea ecx, [eax+0x04]
        goto loc_007255E6;  // 007255E2 jmp 0x007255E6
    }
    c.ecx = 0u;  // 007255E4 xor ecx, ecx
loc_007255E6:
    c.eax = c.eax + 0xA64u;  // 007255E6 add eax, 0xA64
    Push(c, c.eax);  // 007255EB push eax
    Push(c, c.ecx);  // 007255EC push ecx
    c.ecx = R32(c.ecx);  // 007255ED mov ecx, [ecx]
    c.eax = c.esp;  // 007255EF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007255F1 mov [esp+0x20], esp
    Push(c, 0x6ECF70u);  // 007255F5 push 0x6ECF70
    Push(c, 0x0u);  // 007255FA push 0x00
    Push(c, 0x0u);  // 007255FC push 0x00
    Push(c, 0x0u);  // 007255FE push 0x00
    Push(c, 0x0u);  // 00725600 push 0x00
    W32(c.eax, c.ecx);  // 00725602 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x00725609);  // 00725604 call 0x004B1850
    c.esi = R32(0x921FDCu);  // 00725609 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072560F add esp, 0x1C
    if (c.esi != 0) {  // 00725614 jz 0x0072561B
        c.esi = c.esi + 0x4u;  // 00725616 add esi, 0x04
        goto loc_0072561D;  // 00725619 jmp 0x0072561D
    }
    c.esi = 0u;  // 0072561B xor esi, esi
loc_0072561D:
    Push(c, c.ecx);  // 0072561D push ecx
    c.eax = c.esp;  // 0072561E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00725620 mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x0u));  // 00725624 mov byte ptr [eax], 0x00
    c.edx = R32(0x922EBCu);  // 00725627 mov edx, [0x00922EBC]
    Push(c, c.edx);  // 0072562D push edx
    Push(c, c.ecx);  // 0072562E push ecx
    c.ecx = c.esp;  // 0072562F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00725631 mov [esp+0x24], esp
    Push(c, 0x81CE20u);  // 00725635 push 0x81CE20
    CallAt(c, 0x0011EB50, 0x0072563F);  // 0072563A call 0x0011EB50
    Push(c, c.ecx);  // 0072563F push ecx
    c.ecx = c.esp;  // 00725640 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00725642 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 00725646 push 0x922E90
    W32(c.esp + 0x38u, 0x4u);  // 0072564B mov dword ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D5E0, 0x00725658);  // 00725653 call 0x0011D5E0
    Push(c, c.ecx);  // 00725658 push ecx
    c.ecx = R32(c.esi);  // 00725659 mov ecx, [esi]
    c.eax = c.esp;  // 0072565B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072565D mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00725661 mov [eax], ecx
    W32(c.esp + 0x38u, c.ebp);  // 00725663 mov [esp+0x38], ebp
    CallAt(c, 0x006FA860, 0x0072566C);  // 00725667 call 0x006FA860
    c.esp = c.esp + 0x10u;  // 0072566C add esp, 0x10
    c.ecx = c.esp;  // 0072566F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00725671 mov [esp+0x1C], esp
    Push(c, 0x81CE10u);  // 00725675 push 0x81CE10
    CallAt(c, 0x0011EB50, 0x0072567F);  // 0072567A call 0x0011EB50
    CallAt(c, 0x006D6580, 0x00725684);  // 0072567F call 0x006D6580
    c.edx = R32(0x921FFCu);  // 00725684 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 0072568A mov eax, esp
    W32(c.eax, c.edx);  // 0072568C mov [eax], edx
    c.eax = R32(0x921FDCu);  // 0072568E mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00725693 add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 00725698 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0072569C push eax
    CallAt(c, 0x006ECEF0, 0x007256A2);  // 0072569D call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 007256A2 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007256A7 add esp, 0x08
    if (c.eax != 0) {  // 007256AC jz 0x007256B3
        c.eax = c.eax + 0x4u;  // 007256AE add eax, 0x04
        goto loc_007256B5;  // 007256B1 jmp 0x007256B5
    }
    c.eax = 0u;  // 007256B3 xor eax, eax
loc_007256B5:
    c.esi = R32(c.eax);  // 007256B5 mov esi, [eax]
    Push(c, 0x14u);  // 007256B7 push 0x14
    CallAt(c, R32(0x922928u), 0x007256BF);  // 007256B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007256BF add esp, 0x04
    ua = c.eax;
    c.edi = 0x6F5910u;  // 007256C4 mov edi, 0x6F5910
    if (ua != 0) {  // 007256C9 jz 0x007256E6
        W32(c.eax, 0x8023C8u);  // 007256CB mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.edi);  // 007256D1 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 007256D4 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 007256D7 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 007256DD mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 007256E0 mov byte ptr [eax+0x10], 0x00
        goto loc_007256E8;  // 007256E4 jmp 0x007256E8
    }
    c.eax = 0u;  // 007256E6 xor eax, eax
loc_007256E8:
    Push(c, 0x0u);  // 007256E8 push 0x00
    Push(c, c.eax);  // 007256EA push eax
    Push(c, c.esi);  // 007256EB push esi
    Push(c, 0x0u);  // 007256EC push 0x00
    Push(c, 0x0u);  // 007256EE push 0x00
    Push(c, 0x0u);  // 007256F0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007256F8);  // 007256F2 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007256F8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007256FD add esp, 0x18
    if (c.eax != 0) {  // 00725702 jz 0x00725709
        c.ecx = c.eax + 0x4u;  // 00725704 lea ecx, [eax+0x04]
        goto loc_0072570B;  // 00725707 jmp 0x0072570B
    }
    c.ecx = 0u;  // 00725709 xor ecx, ecx
loc_0072570B:
    c.edx = R32(c.ecx);  // 0072570B mov edx, [ecx]
    c.eax = c.eax + 0xA64u;  // 0072570D add eax, 0xA64
    Push(c, c.eax);  // 00725712 push eax
    Push(c, c.ecx);  // 00725713 push ecx
    c.eax = c.esp;  // 00725714 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00725716 mov [esp+0x20], esp
    Push(c, 0x6ECF70u);  // 0072571A push 0x6ECF70
    Push(c, 0x0u);  // 0072571F push 0x00
    Push(c, 0x0u);  // 00725721 push 0x00
    Push(c, 0x0u);  // 00725723 push 0x00
    Push(c, 0x0u);  // 00725725 push 0x00
    W32(c.eax, c.edx);  // 00725727 mov [eax], edx
    CallAt(c, 0x004B1850, 0x0072572E);  // 00725729 call 0x004B1850
    c.eax = R32(0x921FDCu);  // 0072572E mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x914u)));  // 00725733 mov cl, byte ptr [eax+0x914]
    c.esp = c.esp + 0x1Cu;  // 00725739 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 0072573E jnz 0x0072576B
        c.esi = c.eax + 0x4u;  // 00725740 lea esi, [eax+0x04]
        c.eax = c.esp + 0x18u;  // 00725743 lea eax, [esp+0x18]
        Push(c, 0x819D50u);  // 00725747 push 0x819D50
        Push(c, c.eax);  // 0072574C push eax
        CallAt(c, 0x0011D890, 0x00725752);  // 0072574D call 0x0011D890
        c.ecx = R32(c.eax);  // 00725752 mov ecx, [eax]
        c.edx = R32(c.esi);  // 00725754 mov edx, [esi]
        c.esp = c.esp + 0x8u;  // 00725756 add esp, 0x08
        Push(c, c.ecx);  // 00725759 push ecx
        Push(c, c.ecx);  // 0072575A push ecx
        c.eax = c.esp;  // 0072575B mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0072575D mov [esp+0x1C], esp
        W32(c.eax, c.edx);  // 00725761 mov [eax], edx
        CallAt(c, 0x0011E570, 0x00725768);  // 00725763 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00725768 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0072576B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00725770 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00725779);  // 00725774 call 0x0011EB50
    c.ebx = 0x5u;  // 00725779 mov ebx, 0x05
    Push(c, 0x81CDF8u);  // 0072577E push 0x81CDF8
    c.ecx = c.esp + 0x1Cu;  // 00725783 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebx);  // 00725787 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00725790);  // 0072578B call 0x0011EB50
    Push(c, 0x0u);  // 00725790 push 0x00
    Push(c, 0x0u);  // 00725792 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00725794 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00725798 push eax
    c.ecx = c.esp + 0x24u;  // 00725799 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0072579D push ecx
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 0072579E mov byte ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9221CCu), 0x007257A9);  // 007257A3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007257A9 add esp, 0x10
    if (c.eax == c.ebp) {  // 007257AE jnz 0x007257B2
        c.eax = 0u;  // 007257B0 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 007257B2 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 007257B6 mov [esp+0x10], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 007257BA mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x007257C3);  // 007257BE call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007257C3 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 007257C7 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x007257D0);  // 007257CB call 0x0011D640
    c.edx = R32(0x921FDCu);  // 007257D0 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 007257D6 mov eax, [edx+0x858]
    c.ecx = c.esp + 0x10u;  // 007257DC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007257E0 push ecx
    Push(c, c.eax);  // 007257E1 push eax
    CallAt(c, R32(0x922688u), 0x007257E8);  // 007257E2 call [0x00922688]
    c.edx = R32(0x921FDCu);  // 007257E8 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007257EE add esp, 0x08
    c.eax = 0x32304Cu;  // 007257F1 mov eax, 0x32304C
    Push(c, c.eax);  // 007257F6 push eax
    Push(c, c.ecx);  // 007257F7 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 007257F8 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 007257FE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00725800 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00725804 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072580B);  // 00725806 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072580B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00725810 add esp, 0x08
    if (c.eax != 0) {  // 00725815 jz 0x0072581C
        c.eax = c.eax + 0x4u;  // 00725817 add eax, 0x04
        goto loc_0072581E;  // 0072581A jmp 0x0072581E
    }
    c.eax = 0u;  // 0072581C xor eax, eax
loc_0072581E:
    c.eax = R32(c.eax);  // 0072581E mov eax, [eax]
    Push(c, 0x82EC7941u);  // 00725820 push 0x82EC7941
    Push(c, c.eax);  // 00725825 push eax
    CallAt(c, R32(0x9221A4u), 0x0072582C);  // 00725826 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0072582C add esp, 0x08
    Push(c, 0x819D40u);  // 0072582F push 0x819D40
    c.ecx = c.esp + 0x1Cu;  // 00725834 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072583D);  // 00725838 call 0x0011EB50
    Push(c, 0x0u);  // 0072583D push 0x00
    Push(c, 0x0u);  // 0072583F push 0x00
    Push(c, 0x0u);  // 00725841 push 0x00
    c.edx = c.esp + 0x24u;  // 00725843 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00725847 push 0xD786B4C
    Push(c, c.edx);  // 0072584C push edx
    W32(c.esp + 0x38u, 0x7u);  // 0072584D mov dword ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221C4u), 0x0072585B);  // 00725855 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072585B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072585E lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00725862 mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 00725864 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0072586D);  // 00725868 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0072586D mov ecx, [0x00921FDC]
    if (c.ecx != 0) {  // 00725875 jz 0x0072587C
        c.ecx = c.ecx + 0x4u;  // 00725877 add ecx, 0x04
        goto loc_0072587E;  // 0072587A jmp 0x0072587E
    }
    c.ecx = 0u;  // 0072587C xor ecx, ecx
loc_0072587E:
    c.edx = R32(0x922E84u);  // 0072587E mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00725884 push ecx
    c.eax = c.esp;  // 00725885 mov eax, esp
    W32(c.eax, c.edx);  // 00725887 mov [eax], edx
    W32(c.esp + 0x1Cu, c.esp);  // 00725889 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0072588D push ecx
    c.eax = c.esp;  // 0072588E mov eax, esp
    W32(c.eax, c.esi);  // 00725890 mov [eax], esi
    c.eax = R32(c.esp + 0x18u);  // 00725892 mov eax, [esp+0x18]
    c.edx = R32(0x921FDCu);  // 00725896 mov edx, [0x00921FDC]
    c.edx = R32(c.edx + 0x858u);  // 0072589C mov edx, [edx+0x858]
    W32(c.esp + 0x20u, c.esp);  // 007258A2 mov [esp+0x20], esp
    Push(c, c.eax);  // 007258A6 push eax
    Push(c, c.ecx);  // 007258A7 push ecx
    c.eax = c.esp;  // 007258A8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007258AA mov [esp+0x28], esp
    Push(c, c.ecx);  // 007258AE push ecx
    W32(c.eax, c.edx);  // 007258AF mov [eax], edx
    c.ecx = R32(c.ecx);  // 007258B1 mov ecx, [ecx]
    c.eax = c.esp;  // 007258B3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007258B5 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 007258B9 mov [eax], ecx
    CallAt(c, 0x006F9720, 0x007258C0);  // 007258BB call 0x006F9720
    c.eax = R32(0x921FDCu);  // 007258C0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 007258C5 add esp, 0x14
    if (c.eax != 0) {  // 007258CA jz 0x007258D1
        c.eax = c.eax + 0x4u;  // 007258CC add eax, 0x04
        goto loc_007258D3;  // 007258CF jmp 0x007258D3
    }
    c.eax = 0u;  // 007258D1 xor eax, eax
loc_007258D3:
    c.eax = R32(c.eax);  // 007258D3 mov eax, [eax]
    Push(c, 0x8667684Fu);  // 007258D5 push 0x8667684F
    Push(c, c.eax);  // 007258DA push eax
    CallAt(c, R32(0x9221A4u), 0x007258E1);  // 007258DB call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 007258E1 add esp, 0x04
    c.ecx = c.esp;  // 007258E4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007258E6 mov [esp+0x1C], esp
    Push(c, 0x81CDE8u);  // 007258EA push 0x81CDE8
    CallAt(c, 0x0011EB50, 0x007258F4);  // 007258EF call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007258F9);  // 007258F4 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 007258F9 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 007258FF mov eax, esp
    W32(c.eax, c.edx);  // 00725901 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00725903 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00725908 add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 0072590D mov [esp+0x1C], esp
    Push(c, c.eax);  // 00725911 push eax
    CallAt(c, 0x006ECEF0, 0x00725917);  // 00725912 call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 00725917 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072591C add esp, 0x08
    if (c.eax != 0) {  // 00725921 jz 0x00725928
        c.eax = c.eax + 0x4u;  // 00725923 add eax, 0x04
        goto loc_0072592A;  // 00725926 jmp 0x0072592A
    }
    c.eax = 0u;  // 00725928 xor eax, eax
loc_0072592A:
    c.esi = R32(c.eax);  // 0072592A mov esi, [eax]
    Push(c, 0x14u);  // 0072592C push 0x14
    CallAt(c, R32(0x922928u), 0x00725934);  // 0072592E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725934 add esp, 0x04
    if (c.eax != 0) {  // 00725939 jz 0x00725956
        W32(c.eax, 0x8023C8u);  // 0072593B mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.edi);  // 00725941 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00725944 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00725947 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0072594D mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00725950 mov byte ptr [eax+0x10], 0x00
        goto loc_00725958;  // 00725954 jmp 0x00725958
    }
    c.eax = 0u;  // 00725956 xor eax, eax
loc_00725958:
    Push(c, 0x0u);  // 00725958 push 0x00
    Push(c, c.eax);  // 0072595A push eax
    Push(c, c.esi);  // 0072595B push esi
    Push(c, 0x0u);  // 0072595C push 0x00
    Push(c, 0x0u);  // 0072595E push 0x00
    Push(c, 0x0u);  // 00725960 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00725968);  // 00725962 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00725968 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072596D add esp, 0x18
    if (c.eax != 0) {  // 00725972 jz 0x00725979
        c.ecx = c.eax + 0x4u;  // 00725974 lea ecx, [eax+0x04]
        goto loc_0072597B;  // 00725977 jmp 0x0072597B
    }
    c.ecx = 0u;  // 00725979 xor ecx, ecx
loc_0072597B:
    c.edx = R32(c.ecx);  // 0072597B mov edx, [ecx]
    c.eax = c.eax + 0xA64u;  // 0072597D add eax, 0xA64
    Push(c, c.eax);  // 00725982 push eax
    Push(c, c.ecx);  // 00725983 push ecx
    c.eax = c.esp;  // 00725984 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00725986 mov [esp+0x20], esp
    Push(c, 0x6ECF70u);  // 0072598A push 0x6ECF70
    Push(c, 0x0u);  // 0072598F push 0x00
    Push(c, 0x0u);  // 00725991 push 0x00
    Push(c, 0x0u);  // 00725993 push 0x00
    Push(c, 0x0u);  // 00725995 push 0x00
    W32(c.eax, c.edx);  // 00725997 mov [eax], edx
    CallAt(c, 0x004B1850, 0x0072599E);  // 00725999 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 0072599E add esp, 0x1C
    Push(c, 0x81CDD4u);  // 007259A1 push 0x81CDD4
    c.ecx = c.esp + 0x1Cu;  // 007259A6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007259AF);  // 007259AA call 0x0011EB50
    Push(c, 0x0u);  // 007259AF push 0x00
    Push(c, 0x0u);  // 007259B1 push 0x00
    Push(c, 0x0u);  // 007259B3 push 0x00
    c.eax = c.esp + 0x24u;  // 007259B5 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007259B9 push 0xD786B4C
    Push(c, c.eax);  // 007259BE push eax
    W32(c.esp + 0x38u, 0x8u);  // 007259BF mov dword ptr [esp+0x38], 0x08
    CallAt(c, R32(0x9221C4u), 0x007259CD);  // 007259C7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007259CD add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007259D0 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 007259D4 mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 007259D6 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x007259DF);  // 007259DA call 0x0011D640
    c.eax = 0xE2A210CFu;  // 007259DF mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007259E4 push eax
    Push(c, c.ecx);  // 007259E5 push ecx
    c.eax = c.esp;  // 007259E6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007259E8 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 007259EC mov [eax], esi
    CallAt(c, 0x0011E570, 0x007259F3);  // 007259EE call 0x0011E570
    c.ecx = R32(0x921FDCu);  // 007259F3 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x938u);  // 007259F9 mov edx, [ecx+0x938]
    c.esp = c.esp + 0x4u;  // 007259FF add esp, 0x04
    c.eax = c.esp;  // 00725A02 mov eax, esp
    W32(c.eax, c.edx);  // 00725A04 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00725A06 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00725A0B add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 00725A10 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00725A14 push eax
    CallAt(c, 0x0019BA60, 0x00725A1A);  // 00725A15 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 00725A1A add esp, 0x08
    Push(c, 0x82DDA8u);  // 00725A1D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00725A22 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00725A2B);  // 00725A26 call 0x0011EB50
    c.ebx = 0x9u;  // 00725A2B mov ebx, 0x09
    Push(c, 0x81CDB4u);  // 00725A30 push 0x81CDB4
    c.ecx = c.esp + 0x1Cu;  // 00725A35 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebx);  // 00725A39 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00725A42);  // 00725A3D call 0x0011EB50
    Push(c, 0x0u);  // 00725A42 push 0x00
    Push(c, 0x0u);  // 00725A44 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00725A46 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00725A4A push ecx
    c.edx = c.esp + 0x24u;  // 00725A4B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00725A4F push edx
    W8(c.esp + 0x34u, uint8_t(0xAu));  // 00725A50 mov byte ptr [esp+0x34], 0x0A
    CallAt(c, R32(0x9221CCu), 0x00725A5B);  // 00725A55 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00725A5B add esp, 0x10
    if (c.eax == c.ebp) {  // 00725A60 jnz 0x00725A64
        c.eax = 0u;  // 00725A62 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 00725A64 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00725A68 mov [esp+0x10], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00725A6C mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00725A75);  // 00725A70 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00725A75 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 00725A79 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00725A82);  // 00725A7D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00725A82 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x938u);  // 00725A87 mov esi, [eax+0x938]
    Push(c, 0x10u);  // 00725A8D push 0x10
    CallAt(c, R32(0x922928u), 0x00725A95);  // 00725A8F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725A95 add esp, 0x04
    if (c.eax != 0) {  // 00725A9A jz 0x00725AB5
        W32(c.eax, 0x7F4AACu);  // 00725A9C mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6DF3E0u);  // 00725AA2 mov dword ptr [eax+0x04], 0x6DF3E0
        W32(c.eax + 0x8u, c.esi);  // 00725AA9 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 00725AAC mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 00725AB0 mov [eax+0x0C], ecx
        goto loc_00725AB7;  // 00725AB3 jmp 0x00725AB7
    }
    c.eax = 0u;  // 00725AB5 xor eax, eax
loc_00725AB7:
    Push(c, 0x0u);  // 00725AB7 push 0x00
    Push(c, c.eax);  // 00725AB9 push eax
    Push(c, c.esi);  // 00725ABA push esi
    Push(c, 0x0u);  // 00725ABB push 0x00
    Push(c, 0x0u);  // 00725ABD push 0x00
    Push(c, 0x0u);  // 00725ABF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00725AC7);  // 00725AC1 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00725AC7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00725ACC add esp, 0x18
    if (c.eax != 0) {  // 00725AD1 jz 0x00725AD8
        c.esi = c.eax + 0x4u;  // 00725AD3 lea esi, [eax+0x04]
        goto loc_00725ADA;  // 00725AD6 jmp 0x00725ADA
    }
    c.esi = 0u;  // 00725AD8 xor esi, esi
loc_00725ADA:
    c.edx = c.esp + 0x18u;  // 00725ADA lea edx, [esp+0x18]
    Push(c, 0x81AA34u);  // 00725ADE push 0x81AA34
    Push(c, c.edx);  // 00725AE3 push edx
    CallAt(c, 0x0011D890, 0x00725AE9);  // 00725AE4 call 0x0011D890
    c.eax = R32(c.eax);  // 00725AE9 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 00725AEB add esp, 0x08
    Push(c, c.eax);  // 00725AEE push eax
    Push(c, c.ecx);  // 00725AEF push ecx
    c.ecx = R32(c.esi);  // 00725AF0 mov ecx, [esi]
    c.eax = c.esp;  // 00725AF2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00725AF4 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00725AF8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00725AFF);  // 00725AFA call 0x0011E570
    c.eax = R32(0x921FDCu);  // 00725AFF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00725B04 add esp, 0x08
    if (c.eax != 0) {  // 00725B09 jz 0x00725B10
        c.eax = c.eax + 0x4u;  // 00725B0B add eax, 0x04
        goto loc_00725B12;  // 00725B0E jmp 0x00725B12
    }
    c.eax = 0u;  // 00725B10 xor eax, eax
loc_00725B12:
    c.esi = R32(c.eax);  // 00725B12 mov esi, [eax]
    Push(c, 0xCu);  // 00725B14 push 0x0C
    CallAt(c, R32(0x922928u), 0x00725B1C);  // 00725B16 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725B1C add esp, 0x04
    if (c.eax != 0) {  // 00725B21 jz 0x00725B35
        W32(c.eax, 0x7F5BA0u);  // 00725B23 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D4F00u);  // 00725B29 mov dword ptr [eax+0x04], 0x6D4F00
        W32(c.eax + 0x8u, c.esi);  // 00725B30 mov [eax+0x08], esi
        goto loc_00725B37;  // 00725B33 jmp 0x00725B37
    }
    c.eax = 0u;  // 00725B35 xor eax, eax
loc_00725B37:
    Push(c, 0x0u);  // 00725B37 push 0x00
    Push(c, c.eax);  // 00725B39 push eax
    Push(c, c.esi);  // 00725B3A push esi
    Push(c, 0x0u);  // 00725B3B push 0x00
    Push(c, 0x0u);  // 00725B3D push 0x00
    Push(c, 0x0u);  // 00725B3F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00725B47);  // 00725B41 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00725B47 add esp, 0x18
    Push(c, 0x81CD98u);  // 00725B4A push 0x81CD98
    c.ecx = c.esp + 0x1Cu;  // 00725B4F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00725B58);  // 00725B53 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00725B58 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00725B5E mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 00725B64 push 0x00
    Push(c, 0xDFB0A493u);  // 00725B66 push 0xDFB0A493
    c.ecx = c.esp + 0x20u;  // 00725B6B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00725B6F push ecx
    Push(c, c.eax);  // 00725B70 push eax
    W32(c.esp + 0x34u, 0xBu);  // 00725B71 mov dword ptr [esp+0x34], 0x0B
    CallAt(c, R32(0x92220Cu), 0x00725B7F);  // 00725B79 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00725B7F add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00725B82 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebp);  // 00725B86 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00725B8F);  // 00725B8A call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00725B8F mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 00725B95 mov eax, 0xDFB0A493
    Push(c, c.eax);  // 00725B9A push eax
    Push(c, c.ecx);  // 00725B9B push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 00725B9C mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 00725BA2 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00725BA4 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00725BA8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00725BAF);  // 00725BAA call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00725BAF add esp, 0x04
    c.ecx = c.esp;  // 00725BB2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00725BB4 mov [esp+0x1C], esp
    Push(c, 0x81CD80u);  // 00725BB8 push 0x81CD80
    CallAt(c, 0x0011EB50, 0x00725BC2);  // 00725BBD call 0x0011EB50
    CallAt(c, 0x006D6580, 0x00725BC7);  // 00725BC2 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 00725BC7 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 00725BCD mov eax, esp
    W32(c.eax, c.edx);  // 00725BCF mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00725BD1 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00725BD6 add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 00725BDB mov [esp+0x1C], esp
    Push(c, c.eax);  // 00725BDF push eax
    CallAt(c, 0x006ECEF0, 0x00725BE5);  // 00725BE0 call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 00725BE5 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00725BEA add esp, 0x08
    if (c.eax != 0) {  // 00725BEF jz 0x00725BF6
        c.eax = c.eax + 0x4u;  // 00725BF1 add eax, 0x04
        goto loc_00725BF8;  // 00725BF4 jmp 0x00725BF8
    }
    c.eax = 0u;  // 00725BF6 xor eax, eax
loc_00725BF8:
    c.esi = R32(c.eax);  // 00725BF8 mov esi, [eax]
    Push(c, 0x14u);  // 00725BFA push 0x14
    CallAt(c, R32(0x922928u), 0x00725C02);  // 00725BFC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725C02 add esp, 0x04
    if (c.eax != 0) {  // 00725C07 jz 0x00725C24
        W32(c.eax, 0x8023C8u);  // 00725C09 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.edi);  // 00725C0F mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00725C12 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00725C15 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00725C1B mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00725C1E mov byte ptr [eax+0x10], 0x00
        goto loc_00725C26;  // 00725C22 jmp 0x00725C26
    }
    c.eax = 0u;  // 00725C24 xor eax, eax
loc_00725C26:
    Push(c, 0x0u);  // 00725C26 push 0x00
    Push(c, c.eax);  // 00725C28 push eax
    Push(c, c.esi);  // 00725C29 push esi
    Push(c, 0x0u);  // 00725C2A push 0x00
    Push(c, 0x0u);  // 00725C2C push 0x00
    Push(c, 0x0u);  // 00725C2E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00725C36);  // 00725C30 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00725C36 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00725C3B add esp, 0x18
    if (c.eax != 0) {  // 00725C40 jz 0x00725C47
        c.ecx = c.eax + 0x4u;  // 00725C42 lea ecx, [eax+0x04]
        goto loc_00725C49;  // 00725C45 jmp 0x00725C49
    }
    c.ecx = 0u;  // 00725C47 xor ecx, ecx
loc_00725C49:
    c.edx = R32(c.ecx);  // 00725C49 mov edx, [ecx]
    c.eax = c.eax + 0xA64u;  // 00725C4B add eax, 0xA64
    Push(c, c.eax);  // 00725C50 push eax
    Push(c, c.ecx);  // 00725C51 push ecx
    c.eax = c.esp;  // 00725C52 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00725C54 mov [esp+0x20], esp
    Push(c, 0x6ECF70u);  // 00725C58 push 0x6ECF70
    Push(c, 0x0u);  // 00725C5D push 0x00
    Push(c, 0x0u);  // 00725C5F push 0x00
    Push(c, 0x0u);  // 00725C61 push 0x00
    Push(c, 0x0u);  // 00725C63 push 0x00
    W32(c.eax, c.edx);  // 00725C65 mov [eax], edx
    CallAt(c, 0x004B1850, 0x00725C6C);  // 00725C67 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 00725C6C add esp, 0x1C
    Push(c, 0x81CD68u);  // 00725C6F push 0x81CD68
    c.ecx = c.esp + 0x1Cu;  // 00725C74 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00725C7D);  // 00725C78 call 0x0011EB50
    Push(c, 0x0u);  // 00725C7D push 0x00
    Push(c, 0x0u);  // 00725C7F push 0x00
    Push(c, 0x0u);  // 00725C81 push 0x00
    c.eax = c.esp + 0x24u;  // 00725C83 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00725C87 push 0xD786B4C
    Push(c, c.eax);  // 00725C8C push eax
    W32(c.esp + 0x38u, 0xCu);  // 00725C8D mov dword ptr [esp+0x38], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00725C9B);  // 00725C95 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00725C9B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00725C9E lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00725CA2 mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 00725CA4 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00725CAD);  // 00725CA8 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00725CAD mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00725CB2 push eax
    Push(c, c.ecx);  // 00725CB3 push ecx
    c.eax = c.esp;  // 00725CB4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00725CB6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00725CBA mov [eax], esi
    CallAt(c, 0x0011E570, 0x00725CC1);  // 00725CBC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00725CC1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00725CC4 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00725CC9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00725CD2);  // 00725CCD call 0x0011EB50
    c.ebx = 0xDu;  // 00725CD2 mov ebx, 0x0D
    Push(c, 0x81CD48u);  // 00725CD7 push 0x81CD48
    c.ecx = c.esp + 0x1Cu;  // 00725CDC lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebx);  // 00725CE0 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00725CE9);  // 00725CE4 call 0x0011EB50
    Push(c, 0x0u);  // 00725CE9 push 0x00
    Push(c, 0x0u);  // 00725CEB push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00725CED lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00725CF1 push ecx
    c.edx = c.esp + 0x24u;  // 00725CF2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00725CF6 push edx
    W8(c.esp + 0x34u, uint8_t(0xEu));  // 00725CF7 mov byte ptr [esp+0x34], 0x0E
    CallAt(c, R32(0x9221CCu), 0x00725D02);  // 00725CFC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00725D02 add esp, 0x10
    if (c.eax == c.ebp) {  // 00725D07 jnz 0x00725D0B
        c.eax = 0u;  // 00725D09 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 00725D0B lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00725D0F mov [esp+0x10], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00725D13 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00725D1C);  // 00725D17 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00725D1C lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 00725D20 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00725D29);  // 00725D24 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00725D29 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x938u);  // 00725D2E mov esi, [eax+0x938]
    Push(c, 0x10u);  // 00725D34 push 0x10
    CallAt(c, R32(0x922928u), 0x00725D3C);  // 00725D36 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725D3C add esp, 0x04
    if (c.eax != 0) {  // 00725D41 jz 0x00725D5C
        W32(c.eax, 0x7F4AACu);  // 00725D43 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6DF3E0u);  // 00725D49 mov dword ptr [eax+0x04], 0x6DF3E0
        W32(c.eax + 0x8u, c.esi);  // 00725D50 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 00725D53 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 00725D57 mov [eax+0x0C], ecx
        goto loc_00725D5E;  // 00725D5A jmp 0x00725D5E
    }
    c.eax = 0u;  // 00725D5C xor eax, eax
loc_00725D5E:
    Push(c, 0x0u);  // 00725D5E push 0x00
    Push(c, c.eax);  // 00725D60 push eax
    Push(c, c.esi);  // 00725D61 push esi
    Push(c, 0x0u);  // 00725D62 push 0x00
    Push(c, 0x0u);  // 00725D64 push 0x00
    Push(c, 0x0u);  // 00725D66 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00725D6E);  // 00725D68 call [0x0092216C]
    c.esi = R32(0x921FDCu);  // 00725D6E mov esi, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00725D74 add esp, 0x18
    if (c.esi != 0) {  // 00725D79 jz 0x00725D80
        c.esi = c.esi + 0x4u;  // 00725D7B add esi, 0x04
        goto loc_00725D82;  // 00725D7E jmp 0x00725D82
    }
    c.esi = 0u;  // 00725D80 xor esi, esi
loc_00725D82:
    Push(c, c.ecx);  // 00725D82 push ecx
    c.eax = c.esp;  // 00725D83 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00725D85 mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x0u));  // 00725D89 mov byte ptr [eax], 0x00
    c.edx = R32(0x922EBCu);  // 00725D8C mov edx, [0x00922EBC]
    Push(c, c.edx);  // 00725D92 push edx
    Push(c, c.ecx);  // 00725D93 push ecx
    c.ecx = c.esp;  // 00725D94 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00725D96 mov [esp+0x24], esp
    Push(c, 0x81CD30u);  // 00725D9A push 0x81CD30
    CallAt(c, 0x0011EB50, 0x00725DA4);  // 00725D9F call 0x0011EB50
    Push(c, c.ecx);  // 00725DA4 push ecx
    c.ecx = c.esp;  // 00725DA5 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00725DA7 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 00725DAB push 0x922E90
    W32(c.esp + 0x38u, 0xFu);  // 00725DB0 mov dword ptr [esp+0x38], 0x0F
    CallAt(c, 0x0011D5E0, 0x00725DBD);  // 00725DB8 call 0x0011D5E0
    Push(c, c.ecx);  // 00725DBD push ecx
    c.ecx = R32(c.esi);  // 00725DBE mov ecx, [esi]
    c.eax = c.esp;  // 00725DC0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00725DC2 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00725DC6 mov [eax], ecx
    W32(c.esp + 0x38u, c.ebp);  // 00725DC8 mov [esp+0x38], ebp
    CallAt(c, 0x006FA860, 0x00725DD1);  // 00725DCC call 0x006FA860
    c.eax = R32(0x921FDCu);  // 00725DD1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 00725DD6 add esp, 0x14
    c.edx = c.eax + 0x938u;  // 00725DD9 lea edx, [eax+0x938]
    c.ecx = c.eax + 0xA64u;  // 00725DDF lea ecx, [eax+0xA64]
    Push(c, c.edx);  // 00725DE5 push edx
    CallAt(c, 0x00015B50, 0x00725DEB);  // 00725DE6 call 0x00015B50
    Push(c, 0x81CD14u);  // 00725DEB push 0x81CD14
    c.ecx = c.esp + 0x1Cu;  // 00725DF0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00725DF9);  // 00725DF4 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00725DF9 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x938u);  // 00725DFF mov eax, [edx+0x938]
    Push(c, 0x0u);  // 00725E05 push 0x00
    Push(c, 0xDFB0A493u);  // 00725E07 push 0xDFB0A493
    c.ecx = c.esp + 0x20u;  // 00725E0C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00725E10 push ecx
    Push(c, c.eax);  // 00725E11 push eax
    W32(c.esp + 0x34u, 0x10u);  // 00725E12 mov dword ptr [esp+0x34], 0x10
    CallAt(c, R32(0x92220Cu), 0x00725E20);  // 00725E1A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00725E20 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00725E23 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebp);  // 00725E27 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00725E30);  // 00725E2B call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00725E30 mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 00725E36 mov eax, 0xDFB0A493
    Push(c, c.eax);  // 00725E3B push eax
    Push(c, c.ecx);  // 00725E3C push ecx
    c.ecx = R32(c.edx + 0x938u);  // 00725E3D mov ecx, [edx+0x938]
    c.eax = c.esp;  // 00725E43 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00725E45 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00725E49 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00725E50);  // 00725E4B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00725E50 add esp, 0x08
    Push(c, 0x81CCF8u);  // 00725E53 push 0x81CCF8
    c.ecx = c.esp + 0x1Cu;  // 00725E58 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00725E61);  // 00725E5C call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00725E61 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00725E67 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 00725E6D push 0x00
    Push(c, 0xDFB0A493u);  // 00725E6F push 0xDFB0A493
    c.ecx = c.esp + 0x20u;  // 00725E74 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00725E78 push ecx
    Push(c, c.eax);  // 00725E79 push eax
    W32(c.esp + 0x34u, 0x11u);  // 00725E7A mov dword ptr [esp+0x34], 0x11
    CallAt(c, R32(0x92220Cu), 0x00725E88);  // 00725E82 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00725E88 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00725E8B lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebp);  // 00725E8F mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00725E98);  // 00725E93 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00725E98 mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 00725E9E mov eax, 0xDFB0A493
    Push(c, c.eax);  // 00725EA3 push eax
    Push(c, c.ecx);  // 00725EA4 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00725EA5 mov [esp+0x20], esp
    c.eax = c.esp;  // 00725EA9 mov eax, esp
    c.ecx = R32(c.edx + 0xA78u);  // 00725EAB mov ecx, [edx+0xA78]
    W32(c.eax, c.ecx);  // 00725EB1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00725EB8);  // 00725EB3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00725EB8 add esp, 0x08
    Push(c, 0x81CCE8u);  // 00725EBB push 0x81CCE8
    c.ecx = c.esp + 0x1Cu;  // 00725EC0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00725EC9);  // 00725EC4 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 00725EC9 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x12u);  // 00725ECF mov dword ptr [esp+0x24], 0x12
    if (ua != 0) {  // 00725ED7 jz 0x00725EDE
        c.eax = c.eax + 0x6u;  // 00725ED9 add eax, 0x06
        goto loc_00725EE0;  // 00725EDC jmp 0x00725EE0
    }
    c.eax = 0u;  // 00725EDE xor eax, eax
loc_00725EE0:
    Push(c, c.eax);  // 00725EE0 push eax
    CallAt(c, R32(0x922320u), 0x00725EE7);  // 00725EE1 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00725EE7 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 00725EEA lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebp);  // 00725EEE mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00725EF7);  // 00725EF2 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00725EF7 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00725EFE jz 0x00725F05
        c.eax = c.eax + 0x4u;  // 00725F00 add eax, 0x04
        goto loc_00725F07;  // 00725F03 jmp 0x00725F07
    }
    c.eax = 0u;  // 00725F05 xor eax, eax
loc_00725F07:
    c.esi = R32(c.eax);  // 00725F07 mov esi, [eax]
    Push(c, 0x10u);  // 00725F09 push 0x10
    CallAt(c, R32(0x922928u), 0x00725F11);  // 00725F0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725F11 add esp, 0x04
    if (c.eax != 0) {  // 00725F16 jz 0x00725F2E
        W32(c.eax, 0x7F4ADCu);  // 00725F18 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x723970u);  // 00725F1E mov dword ptr [eax+0x04], 0x723970
        W32(c.eax + 0x8u, c.esi);  // 00725F25 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00725F28 mov byte ptr [eax+0x0C], 0x00
        goto loc_00725F30;  // 00725F2C jmp 0x00725F30
    }
    c.eax = 0u;  // 00725F2E xor eax, eax
loc_00725F30:
    Push(c, 0x0u);  // 00725F30 push 0x00
    Push(c, c.eax);  // 00725F32 push eax
    Push(c, c.esi);  // 00725F33 push esi
    Push(c, 0x0u);  // 00725F34 push 0x00
    Push(c, 0x0u);  // 00725F36 push 0x00
    Push(c, 0x0u);  // 00725F38 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00725F40);  // 00725F3A call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00725F40 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00725F44 add esp, 0x18
    c.edi = Pop(c);  // 00725F47 pop edi
    c.esi = Pop(c);  // 00725F48 pop esi
    c.ebp = Pop(c);  // 00725F49 pop ebp
    W32(c.fs_base, c.ecx);  // 00725F4A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00725F51 pop ebx
    c.esp = c.esp + 0x18u;  // 00725F52 add esp, 0x18
    return Ret(c);  // 00725F55 ret
}

// BroLvl_mons1_Event6Briefing (0072A020): calls PtrArray_RemoveValue, DynArray_Resize, the script interface's Ent_SetSightFlags (2 times), the script interface's GScr_GetEntArray ("event7_igcSound_left"), the script interface's GScr_GetEntArray ("event7_igcSound_right"), the script interface's Ent_PlaySoundAlias, Scr_WaitTill, the script interface's Ent_PlaySoundAlias, Scr_WaitTill, the script interface's G_CreateCodNote ("event8"), Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's Scr_ActorStopUseTurret, Scr_WaitFrames, the script interface's GScr_GetNode ("targetname", "event6_briefing_blount"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event6_briefing_snyder"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event6_briefing_anderson"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event6_briefing_delaney"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetGoalPosFromNode, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_WaitLoop_6ED030, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, BroLvl_mons1_SwapSquadLodModels_3, the script interface's GScr_GetEntArray ("event6_briefing"), Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlayerAllowPmFlag200000, Scr_HashName ("objective 4 complete"), the script interface's Scr_QueueNotify, ScrCall_ScrEnt_GetAnimname (4 times), the script interface's ScrEnt_SetAnimname ("kelly"), the script interface's ScrEnt_SetAnimname ("smith"), the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's ScrEnt_SetAnimname ("hawkins"), Mission_Call141890, the script interface's G_StartCodNote, the script interface's GScr_StopSound (2 times), Scr_WaitTill, the script interface's ScrEnt_SetAnimname (4 times), BroLvl_mons1_SwapSquadLodModels_3, the script interface's GScr_ZoneClearField34, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's Ent_SetSightFlags (2 times), the script interface's GScr_GetEntArray ("sdk_1"), the script interface's GScr_Delete, the script interface's GScr_Unlink, the script interface's GScr_Delete, Scr_Wait, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's GScr_PlayerAllowPmFlag80000, Scr_HashName ("objective 6 complete"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("event11_obj01"), Scr_StartThread_ent_str_str_u_u_MONS1 ("88_fire"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x25635B90, 0x3F800000, 0xD7ABBE8D, 0xE2A210CF, 0x5EA40E0E, 0x927F039C, 0x3E800000, 0x37D92A91); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_mons1_Event6Briefing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0072A020 push 0xFFFFFFFF
    Push(c, 0x3643FDu);  // 0072A022 push 0x3643FD
    c.eax = R32(c.fs_base);  // 0072A027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072A02D push eax
    W32(c.fs_base, c.esp);  // 0072A02E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0072A035 sub esp, 0x48
    c.eax = R32(0x922EC0u);  // 0072A038 mov eax, [0x00922EC0]
    c.ecx = R32(0x921FDCu);  // 0072A03D mov ecx, [0x00921FDC]
    W32(c.ecx + 0xA18u, c.eax);  // 0072A043 mov [ecx+0xA18], eax
    c.eax = R32(0x921FDCu);  // 0072A049 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA6Cu);  // 0072A04E mov ecx, [eax+0xA6C]
    Push(c, c.ebx);  // 0072A054 push ebx
    Push(c, c.ebp);  // 0072A055 push ebp
    Push(c, c.esi);  // 0072A056 push esi
    W32(c.eax + 0xA18u, c.ecx);  // 0072A057 mov [eax+0xA18], ecx
    c.edx = R32(0x921FDCu);  // 0072A05D mov edx, [0x00921FDC]
    Push(c, c.edi);  // 0072A063 push edi
    Push(c, c.ecx);  // 0072A064 push ecx
    c.ecx = R32(c.edx + 0xA60u);  // 0072A065 mov ecx, [edx+0xA60]
    c.eax = c.esp;  // 0072A06B mov eax, esp
    W32(c.eax, c.ecx);  // 0072A06D mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 0072A06F mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 0072A075 add edx, 0xA64
    W32(c.esp + 0x40u, c.esp);  // 0072A07B mov [esp+0x40], esp
    Push(c, c.edx);  // 0072A07F push edx
    CallAt(c, 0x0019BA60, 0x0072A085);  // 0072A080 call 0x0019BA60
    c.eax = R32(0x921FDCu);  // 0072A085 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA6Cu);  // 0072A08A mov ecx, [eax+0xA6C]
    c.edx = 0u;  // 0072A090 xor edx, edx
    c.ebp = 0u;  // 0072A092 xor ebp, ebp
    c.esp = c.esp + 0x8u;  // 0072A094 add esp, 0x08
    c.esi = 0u;  // 0072A097 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0072A09B setnle dl
    c.ecx = c.edx;  // 0072A09E mov ecx, edx
    if (c.ecx == c.ebp) goto loc_0072A0F4;  // 0072A0A2 jz 0x0072A0F4
loc_0072A0A4:
    c.edi = c.eax + 0xA64u;  // 0072A0A4 lea edi, [eax+0xA64]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0072A0AD jnb 0x0072A0B6
        c.eax = R32(c.edi);  // 0072A0AF mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0072A0B1 lea eax, [eax+esi*4]
        goto loc_0072A0CA;  // 0072A0B4 jmp 0x0072A0CA
    }
    c.eax = c.esi + 0x1u;  // 0072A0B6 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0072A0B9 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0072A0BC push ecx
    Push(c, c.eax);  // 0072A0BD push eax
    c.ecx = c.edi;  // 0072A0BE mov ecx, edi
    CallAt(c, 0x00015A90, 0x0072A0C5);  // 0072A0C0 call 0x00015A90
    c.edx = R32(c.edi);  // 0072A0C5 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0072A0C7 lea eax, [edx+esi*4]
loc_0072A0CA:
    c.eax = R32(c.eax);  // 0072A0CA mov eax, [eax]
    Push(c, c.ebp);  // 0072A0CC push ebp
    Push(c, 0x1u);  // 0072A0CD push 0x01
    Push(c, 0x1u);  // 0072A0CF push 0x01
    Push(c, c.eax);  // 0072A0D1 push eax
    CallAt(c, R32(0x9223A0u), 0x0072A0D8);  // 0072A0D2 call [0x009223A0]
    c.eax = R32(0x921FDCu);  // 0072A0D8 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA6Cu);  // 0072A0DD mov ecx, [eax+0xA6C]
    c.esp = c.esp + 0x10u;  // 0072A0E3 add esp, 0x10
    c.edx = 0u;  // 0072A0E6 xor edx, edx
    c.esi = c.esi + 1u;  // 0072A0E8 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0072A0EB setl dl
    c.ecx = c.edx;  // 0072A0EE mov ecx, edx
    if (c.ecx != c.ebp) goto loc_0072A0A4;  // 0072A0F2 jnz 0x0072A0A4
loc_0072A0F4:
    c.eax = R32(c.eax + 0xA78u);  // 0072A0F4 mov eax, [eax+0xA78]
    Push(c, c.ebp);  // 0072A0FA push ebp
    Push(c, 0x1u);  // 0072A0FB push 0x01
    Push(c, 0x1u);  // 0072A0FD push 0x01
    Push(c, c.eax);  // 0072A0FF push eax
    CallAt(c, R32(0x9223A0u), 0x0072A106);  // 0072A100 call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 0072A106 add esp, 0x10
    Push(c, 0x81D300u);  // 0072A109 push 0x81D300
    c.ecx = c.esp + 0x28u;  // 0072A10E lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0072A117);  // 0072A112 call 0x0011EB50
    Push(c, c.ebp);  // 0072A117 push ebp
    Push(c, c.ebp);  // 0072A118 push ebp
    Push(c, c.ebp);  // 0072A119 push ebp
    c.eax = c.esp + 0x30u;  // 0072A11A lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 0072A11E push 0xD786B4C
    Push(c, c.eax);  // 0072A123 push eax
    W32(c.esp + 0x74u, c.ebp);  // 0072A124 mov [esp+0x74], ebp
    CallAt(c, R32(0x9221C4u), 0x0072A12E);  // 0072A128 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0072A12E or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0072A131 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0072A134 lea ecx, [esp+0x24]
    c.esi = c.eax;  // 0072A138 mov esi, eax
    W32(c.esp + 0x60u, c.ebx);  // 0072A13A mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0072A143);  // 0072A13E call 0x0011D640
    Push(c, 0x81D2E8u);  // 0072A143 push 0x81D2E8
    c.ecx = c.esp + 0x28u;  // 0072A148 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0072A151);  // 0072A14C call 0x0011EB50
    Push(c, c.ebp);  // 0072A151 push ebp
    Push(c, c.ebp);  // 0072A152 push ebp
    Push(c, c.ebp);  // 0072A153 push ebp
    c.ecx = c.esp + 0x30u;  // 0072A154 lea ecx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 0072A158 push 0xD786B4C
    Push(c, c.ecx);  // 0072A15D push ecx
    W32(c.esp + 0x74u, 0x1u);  // 0072A15E mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221C4u), 0x0072A16C);  // 0072A166 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072A16C add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0072A16F lea ecx, [esp+0x24]
    c.edi = c.eax;  // 0072A173 mov edi, eax
    W32(c.esp + 0x60u, c.ebx);  // 0072A175 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0072A17E);  // 0072A179 call 0x0011D640
    Push(c, 0x81D2DCu);  // 0072A17E push 0x81D2DC
    c.ecx = c.esp + 0x28u;  // 0072A183 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0072A18C);  // 0072A187 call 0x0011EB50
    Push(c, c.ebp);  // 0072A18C push ebp
    Push(c, 0x25635B90u);  // 0072A18D push 0x25635B90
    c.edx = c.esp + 0x2Cu;  // 0072A192 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0072A196 push edx
    Push(c, c.esi);  // 0072A197 push esi
    W32(c.esp + 0x70u, 0x2u);  // 0072A198 mov dword ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221E8u), 0x0072A1A6);  // 0072A1A0 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 0072A1A6 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 0072A1A9 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.eax);  // 0072A1AD mov [esp+0x38], eax
    W32(c.esp + 0x60u, c.ebx);  // 0072A1B1 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0072A1BA);  // 0072A1B5 call 0x0011D640
    c.eax = 0x25635B90u;  // 0072A1BA mov eax, 0x25635B90
    Push(c, c.eax);  // 0072A1BF push eax
    Push(c, c.ecx);  // 0072A1C0 push ecx
    c.eax = c.esp;  // 0072A1C1 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0072A1C3 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0072A1C7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072A1CE);  // 0072A1C9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072A1CE add esp, 0x08
    Push(c, 0x81D2D0u);  // 0072A1D1 push 0x81D2D0
    c.ecx = c.esp + 0x28u;  // 0072A1D6 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0072A1DF);  // 0072A1DA call 0x0011EB50
    Push(c, c.ebp);  // 0072A1DF push ebp
    Push(c, 0x25635B90u);  // 0072A1E0 push 0x25635B90
    c.eax = c.esp + 0x2Cu;  // 0072A1E5 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0072A1E9 push eax
    Push(c, c.edi);  // 0072A1EA push edi
    W32(c.esp + 0x70u, 0x3u);  // 0072A1EB mov dword ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221E8u), 0x0072A1F9);  // 0072A1F3 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 0072A1F9 add esp, 0x10
    W32(c.esp + 0x3Cu, c.eax);  // 0072A1FC mov [esp+0x3C], eax
    W32(c.esp + 0x60u, c.ebx);  // 0072A200 mov [esp+0x60], ebx
    c.ecx = c.esp + 0x24u;  // 0072A204 lea ecx, [esp+0x24]
    CallAt(c, 0x0011D640, 0x0072A20D);  // 0072A208 call 0x0011D640
    c.eax = 0x25635B90u;  // 0072A20D mov eax, 0x25635B90
    Push(c, c.eax);  // 0072A212 push eax
    Push(c, c.ecx);  // 0072A213 push ecx
    c.eax = c.esp;  // 0072A214 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0072A216 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0072A21A mov [eax], edi
    CallAt(c, 0x0011E570, 0x0072A221);  // 0072A21C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072A221 add esp, 0x08
    Push(c, 0x7FCF38u);  // 0072A224 push 0x7FCF38
    c.ecx = c.esp + 0x28u;  // 0072A229 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0072A232);  // 0072A22D call 0x0011EB50
    c.eax = R32(c.esp + 0x24u);  // 0072A232 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x60u, 0x4u);  // 0072A238 mov dword ptr [esp+0x60], 0x04
    if (ua != ub) {  // 0072A240 jz 0x0072A247
        c.eax = c.eax + 0x6u;  // 0072A242 add eax, 0x06
        goto loc_0072A249;  // 0072A245 jmp 0x0072A249
    }
    c.eax = 0u;  // 0072A247 xor eax, eax
loc_0072A249:
    Push(c, 0x1u);  // 0072A249 push 0x01
    Push(c, 0x3F800000u);  // 0072A24B push 0x3F800000
    Push(c, 0x3F800000u);  // 0072A250 push 0x3F800000
    Push(c, 0xD7ABBE8Du);  // 0072A255 push 0xD7ABBE8D
    Push(c, c.eax);  // 0072A25A push eax
    CallAt(c, R32(0x922A30u), 0x0072A261);  // 0072A25B call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0072A261 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0072A264 lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 0072A268 mov [esp+0x34], eax
    W32(c.esp + 0x60u, c.ebx);  // 0072A26C mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0072A275);  // 0072A270 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072A275 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072A27C jz 0x0072A283
        c.ecx = c.eax + 0x4u;  // 0072A27E lea ecx, [eax+0x04]
        goto loc_0072A285;  // 0072A281 jmp 0x0072A285
    }
    c.ecx = 0u;  // 0072A283 xor ecx, ecx
loc_0072A285:
    c.eax = 0xD7ABBE8Du;  // 0072A285 mov eax, 0xD7ABBE8D
    Push(c, c.eax);  // 0072A28A push eax
    Push(c, c.ecx);  // 0072A28B push ecx
    c.ecx = R32(c.ecx);  // 0072A28C mov ecx, [ecx]
    c.eax = c.esp;  // 0072A28E mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072A290 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0072A294 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072A29B);  // 0072A296 call 0x0011E570
    c.edx = R32(0x921FDCu);  // 0072A29B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x878u);  // 0072A2A1 mov eax, [edx+0x878]
    Push(c, 0xE2A210CFu);  // 0072A2A7 push 0xE2A210CF
    Push(c, c.eax);  // 0072A2AC push eax
    CallAt(c, R32(0x9221A4u), 0x0072A2B3);  // 0072A2AD call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072A2B3 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x878u);  // 0072A2B8 mov eax, [eax+0x878]
    Push(c, c.eax);  // 0072A2BE push eax
    CallAt(c, R32(0x922730u), 0x0072A2C5);  // 0072A2BF call [0x00922730]
    Push(c, c.ebp);  // 0072A2C5 push ebp
    CallAt(c, 0x0011E540, 0x0072A2CB);  // 0072A2C6 call 0x0011E540
    c.ecx = R32(0x921FDCu);  // 0072A2CB mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072A2D1 add esp, 0x18
    W8(c.ecx + 0x260u, uint8_t(0x0u));  // 0072A2D4 mov byte ptr [ecx+0x260], 0x00
    Push(c, 0x82DDA8u);  // 0072A2DB push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 0072A2E0 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072A2E9);  // 0072A2E4 call 0x0011EB50
    c.ebx = 0x5u;  // 0072A2E9 mov ebx, 0x05
    Push(c, 0x81D2B8u);  // 0072A2EE push 0x81D2B8
    c.ecx = c.esp + 0x2Cu;  // 0072A2F3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x64u, c.ebx);  // 0072A2F7 mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x0072A300);  // 0072A2FB call 0x0011EB50
    Push(c, c.ebp);  // 0072A300 push ebp
    Push(c, c.ebp);  // 0072A301 push ebp
    c.edx = c.esp + 0x34u;  // 0072A302 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0072A306 push edx
    c.eax = c.esp + 0x34u;  // 0072A307 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0072A30B push eax
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 0072A30C mov byte ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221CCu), 0x0072A317);  // 0072A311 call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072A317 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0072A31A add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x24u, c.eax);  // 0072A31F mov [esp+0x24], eax
    if (ua == ub) {  // 0072A323 jnz 0x0072A329
        W32(c.esp + 0x24u, c.ebp);  // 0072A325 mov [esp+0x24], ebp
    }
    c.ecx = R32(0x921FDCu);  // 0072A329 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x858u);  // 0072A32F mov eax, [ecx+0x858]
    c.edx = c.esp + 0x24u;  // 0072A335 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0072A339 push edx
    Push(c, c.eax);  // 0072A33A push eax
    CallAt(c, R32(0x922688u), 0x0072A341);  // 0072A33B call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0072A341 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0072A344 lea ecx, [esp+0x28]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A348 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A351);  // 0072A34C call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0072A351 lea ecx, [esp+0x2C]
    W32(c.esp + 0x60u, c.edi);  // 0072A355 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0072A35E);  // 0072A359 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0072A35E push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0072A363 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0072A36C);  // 0072A367 call 0x0011EB50
    c.ebx = 0x7u;  // 0072A36C mov ebx, 0x07
    Push(c, 0x81D2A0u);  // 0072A371 push 0x81D2A0
    c.ecx = c.esp + 0x2Cu;  // 0072A376 lea ecx, [esp+0x2C]
    W32(c.esp + 0x64u, c.ebx);  // 0072A37A mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x0072A383);  // 0072A37E call 0x0011EB50
    Push(c, c.ebp);  // 0072A383 push ebp
    Push(c, c.ebp);  // 0072A384 push ebp
    c.eax = c.esp + 0x2Cu;  // 0072A385 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0072A389 push eax
    c.ecx = c.esp + 0x34u;  // 0072A38A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0072A38E push ecx
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 0072A38F mov byte ptr [esp+0x70], 0x08
    CallAt(c, R32(0x9221CCu), 0x0072A39A);  // 0072A394 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072A39A add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, c.eax);  // 0072A39F mov [esp+0x2C], eax
    if (ua == ub) {  // 0072A3A3 jnz 0x0072A3A9
        W32(c.esp + 0x2Cu, c.ebp);  // 0072A3A5 mov [esp+0x2C], ebp
    }
    c.edx = R32(0x921FDCu);  // 0072A3A9 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x938u);  // 0072A3AF mov eax, [edx+0x938]
    c.ecx = c.esp + 0x2Cu;  // 0072A3B5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0072A3B9 push ecx
    Push(c, c.eax);  // 0072A3BA push eax
    CallAt(c, R32(0x922688u), 0x0072A3C1);  // 0072A3BB call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0072A3C1 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0072A3C4 lea ecx, [esp+0x28]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A3C8 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A3D1);  // 0072A3CC call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0072A3D1 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.edi);  // 0072A3D5 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0072A3DE);  // 0072A3D9 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0072A3DE push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0072A3E3 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0072A3EC);  // 0072A3E7 call 0x0011EB50
    c.ebx = 0x9u;  // 0072A3EC mov ebx, 0x09
    Push(c, 0x81D284u);  // 0072A3F1 push 0x81D284
    c.ecx = c.esp + 0x2Cu;  // 0072A3F6 lea ecx, [esp+0x2C]
    W32(c.esp + 0x64u, c.ebx);  // 0072A3FA mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x0072A403);  // 0072A3FE call 0x0011EB50
    Push(c, c.ebp);  // 0072A403 push ebp
    Push(c, c.ebp);  // 0072A404 push ebp
    c.edx = c.esp + 0x2Cu;  // 0072A405 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0072A409 push edx
    c.eax = c.esp + 0x34u;  // 0072A40A lea eax, [esp+0x34]
    Push(c, c.eax);  // 0072A40E push eax
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 0072A40F mov byte ptr [esp+0x70], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0072A41A);  // 0072A414 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072A41A add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, c.eax);  // 0072A41F mov [esp+0x2C], eax
    if (ua == ub) {  // 0072A423 jnz 0x0072A429
        W32(c.esp + 0x2Cu, c.ebp);  // 0072A425 mov [esp+0x2C], ebp
    }
    c.ecx = R32(0x921FDCu);  // 0072A429 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9FCu);  // 0072A42F mov eax, [ecx+0x9FC]
    c.edx = c.esp + 0x2Cu;  // 0072A435 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0072A439 push edx
    Push(c, c.eax);  // 0072A43A push eax
    CallAt(c, R32(0x922688u), 0x0072A441);  // 0072A43B call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0072A441 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0072A444 lea ecx, [esp+0x28]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A448 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A451);  // 0072A44C call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0072A451 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.edi);  // 0072A455 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0072A45E);  // 0072A459 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0072A45E push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 0072A463 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0072A46C);  // 0072A467 call 0x0011EB50
    c.ebx = 0xBu;  // 0072A46C mov ebx, 0x0B
    Push(c, 0x81D26Cu);  // 0072A471 push 0x81D26C
    c.ecx = c.esp + 0x30u;  // 0072A476 lea ecx, [esp+0x30]
    W32(c.esp + 0x64u, c.ebx);  // 0072A47A mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x0072A483);  // 0072A47E call 0x0011EB50
    Push(c, c.ebp);  // 0072A483 push ebp
    Push(c, c.ebp);  // 0072A484 push ebp
    c.eax = c.esp + 0x30u;  // 0072A485 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0072A489 push eax
    c.ecx = c.esp + 0x38u;  // 0072A48A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0072A48E push ecx
    W8(c.esp + 0x70u, uint8_t(0xCu));  // 0072A48F mov byte ptr [esp+0x70], 0x0C
    CallAt(c, R32(0x9221CCu), 0x0072A49A);  // 0072A494 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072A49A add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0072A49F mov [esp+0x10], eax
    if (ua == ub) {  // 0072A4A3 jnz 0x0072A4A9
        W32(c.esp + 0x10u, c.ebp);  // 0072A4A5 mov [esp+0x10], ebp
    }
    c.ecx = c.esp + 0x2Cu;  // 0072A4A9 lea ecx, [esp+0x2C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A4AD mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A4B6);  // 0072A4B1 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0072A4B6 lea ecx, [esp+0x28]
    W32(c.esp + 0x60u, c.edi);  // 0072A4BA mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0072A4C3);  // 0072A4BE call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072A4C3 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0072A4C9 mov eax, [edx+0xA78]
    Push(c, c.eax);  // 0072A4CF push eax
    CallAt(c, 0x0011DB20, 0x0072A4D5);  // 0072A4D0 call 0x0011DB20
    c.esi = c.eax;  // 0072A4D5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0072A4D7 add esp, 0x04
    if (c.esi == c.ebp) {  // 0072A4DC jnz 0x0072A4E3
        c.esi = 0x922E94u;  // 0072A4DE mov esi, 0x922E94
    }
    Push(c, 0x5EA40E0Eu);  // 0072A4E3 push 0x5EA40E0E
    c.ecx = c.esi;  // 0072A4E8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0072A4EF);  // 0072A4EA call 0x0011DB70
    if (c.eax == c.ebp) {  // 0072A4F1 jnz 0x0072A500
        Push(c, c.ebp);  // 0072A4F3 push ebp
        Push(c, 0x5EA40E0Eu);  // 0072A4F4 push 0x5EA40E0E
        c.ecx = c.esi;  // 0072A4F9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0072A500);  // 0072A4FB call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 0072A500 mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 0072A504 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 0072A506 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0072A50C mov eax, [edx+0xA78]
    c.ecx = c.esp + 0x10u;  // 0072A512 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0072A516 push ecx
    Push(c, c.eax);  // 0072A517 push eax
    CallAt(c, R32(0x922688u), 0x0072A51E);  // 0072A518 call [0x00922688]
    c.edx = R32(0x921FDCu);  // 0072A51E mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0xA78u);  // 0072A524 mov ecx, [edx+0xA78]
    c.esp = c.esp + 0x4u;  // 0072A52A add esp, 0x04
    c.eax = c.esp;  // 0072A52D mov eax, esp
    W32(c.eax, c.ecx);  // 0072A52F mov [eax], ecx
    c.eax = R32(0x921FDCu);  // 0072A531 mov eax, [0x00921FDC]
    W32(c.esp + 0x30u, c.esp);  // 0072A536 mov [esp+0x30], esp
    c.esp = c.esp - 0xCu;  // 0072A53A sub esp, 0x0C
    c.ecx = c.esp;  // 0072A53D mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072A53F add eax, 0xA64
    W32(c.esp + 0x3Cu, c.esp);  // 0072A544 mov [esp+0x3C], esp
    Push(c, c.eax);  // 0072A548 push eax
    W32(c.ecx, c.ebp);  // 0072A549 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0072A54B mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072A54E mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0072A556);  // 0072A551 call 0x0045C270
    CallAt(c, 0x006ED030, 0x0072A55B);  // 0072A556 call 0x006ED030
    c.edx = R32(0x921FDCu);  // 0072A55B mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x9D0u);  // 0072A561 mov esi, [edx+0x9D0]
    Push(c, c.ebp);  // 0072A567 push ebp
    Push(c, c.esi);  // 0072A568 push esi
    CallAt(c, R32(0x9224A4u), 0x0072A56F);  // 0072A569 call [0x009224A4]
    Push(c, c.esi);  // 0072A56F push esi
    CallAt(c, 0x0011E780, 0x0072A575);  // 0072A570 call 0x0011E780
    c.esp = c.esp + 0x18u;  // 0072A575 add esp, 0x18
    c.eax = c.esp;  // 0072A578 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0072A57A mov [esp+0x30], esp
    W8(c.eax, uint8_t(0x1u));  // 0072A57E mov byte ptr [eax], 0x01
    CallAt(c, 0x006E3C40, 0x0072A586);  // 0072A581 call 0x006E3C40
    c.esp = c.esp + 0x4u;  // 0072A586 add esp, 0x04
    Push(c, 0x81D25Cu);  // 0072A589 push 0x81D25C
    c.ecx = c.esp + 0x30u;  // 0072A58E lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072A597);  // 0072A592 call 0x0011EB50
    Push(c, c.ebp);  // 0072A597 push ebp
    Push(c, c.ebp);  // 0072A598 push ebp
    Push(c, c.ebp);  // 0072A599 push ebp
    c.eax = c.esp + 0x38u;  // 0072A59A lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0072A59E push 0xD786B4C
    Push(c, c.eax);  // 0072A5A3 push eax
    W32(c.esp + 0x74u, 0xDu);  // 0072A5A4 mov dword ptr [esp+0x74], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0072A5B2);  // 0072A5AC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072A5B2 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0072A5B5 lea ecx, [esp+0x2C]
    c.esi = c.eax;  // 0072A5B9 mov esi, eax
    W32(c.esp + 0x60u, c.edi);  // 0072A5BB mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0072A5C4);  // 0072A5BF call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072A5C4 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0072A5C9 push eax
    Push(c, c.ecx);  // 0072A5CA push ecx
    c.eax = c.esp;  // 0072A5CB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072A5CD mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0072A5D1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072A5D8);  // 0072A5D3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072A5D8 add esp, 0x08
    Push(c, 0x83AB88u);  // 0072A5DB push 0x83AB88
    c.ecx = c.esp + 0x30u;  // 0072A5E0 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072A5E9);  // 0072A5E4 call 0x0011EB50
    c.ecx = R32(0x921FFCu);  // 0072A5E9 mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 0072A5EF push ecx
    c.edx = c.esp + 0x50u;  // 0072A5F0 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0072A5F4 push edx
    W32(c.esp + 0x68u, 0xEu);  // 0072A5F5 mov dword ptr [esp+0x68], 0x0E
    CallAt(c, R32(0x922B20u), 0x0072A603);  // 0072A5FD call [0x00922B20]
    c.ecx = R32(c.eax);  // 0072A603 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0072A605 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072A609 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 0072A60C mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0072A610 mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 0072A613 mov [esp+0x50], eax
    Push(c, c.ebp);  // 0072A617 push ebp
    c.ecx = c.esp + 0x4Cu;  // 0072A618 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0072A61C push ecx
    c.edx = c.esp + 0x3Cu;  // 0072A61D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0072A621 push edx
    CallAt(c, R32(0x9222F0u), 0x0072A628);  // 0072A622 call [0x009222F0]
    c.esi = c.eax;  // 0072A628 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0072A62A add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0072A62D lea ecx, [esp+0x2C]
    W32(c.esp + 0x28u, c.esi);  // 0072A631 mov [esp+0x28], esi
    W32(c.esp + 0x60u, c.edi);  // 0072A635 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0072A63E);  // 0072A639 call 0x0011D640
    c.eax = R32(0x921FFCu);  // 0072A63E mov eax, [0x00921FFC]
    Push(c, c.esi);  // 0072A643 push esi
    Push(c, c.eax);  // 0072A644 push eax
    CallAt(c, R32(0x9224FCu), 0x0072A64B);  // 0072A645 call [0x009224FC]
    c.ecx = R32(0x921FFCu);  // 0072A64B mov ecx, [0x00921FFC]
    Push(c, c.ebp);  // 0072A651 push ebp
    Push(c, c.ecx);  // 0072A652 push ecx
    CallAt(c, R32(0x922828u), 0x0072A659);  // 0072A653 call [0x00922828]
    c.eax = R32(0x921FDCu);  // 0072A659 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 0072A65E add esp, 0x10
    if (c.eax != c.ebp) {  // 0072A663 jz 0x0072A66A
        c.esi = c.eax + 0x4u;  // 0072A665 lea esi, [eax+0x04]
        goto loc_0072A66C;  // 0072A668 jmp 0x0072A66C
    }
    c.esi = 0u;  // 0072A66A xor esi, esi
loc_0072A66C:
    c.edx = c.esp + 0x2Cu;  // 0072A66C lea edx, [esp+0x2C]
    Push(c, 0x8137BCu);  // 0072A670 push 0x8137BC
    Push(c, c.edx);  // 0072A675 push edx
    CallAt(c, 0x0011D890, 0x0072A67B);  // 0072A676 call 0x0011D890
    c.eax = R32(c.eax);  // 0072A67B mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072A67D mov ecx, [esi]
    Push(c, c.eax);  // 0072A67F push eax
    Push(c, c.ecx);  // 0072A680 push ecx
    CallAt(c, R32(0x9221A4u), 0x0072A687);  // 0072A681 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0072A687 add esp, 0x10
    Push(c, c.ebp);  // 0072A68A push ebp
    c.ecx = c.esp + 0x24u;  // 0072A68B lea ecx, [esp+0x24]
    CallAt(c, 0x0011D5D0, 0x0072A694);  // 0072A68F call 0x0011D5D0
    Push(c, c.ebp);  // 0072A694 push ebp
    c.ecx = c.esp + 0x20u;  // 0072A695 lea ecx, [esp+0x20]
    W32(c.esp + 0x64u, 0xFu);  // 0072A699 mov dword ptr [esp+0x64], 0x0F
    CallAt(c, 0x0011D5D0, 0x0072A6A6);  // 0072A6A1 call 0x0011D5D0
    Push(c, c.ebp);  // 0072A6A6 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0072A6A7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 0072A6AB mov byte ptr [esp+0x64], 0x10
    CallAt(c, 0x0011D5D0, 0x0072A6B5);  // 0072A6B0 call 0x0011D5D0
    Push(c, c.ebp);  // 0072A6B5 push ebp
    c.ecx = c.esp + 0x18u;  // 0072A6B6 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 0072A6BA mov byte ptr [esp+0x64], 0x11
    CallAt(c, 0x0011D5D0, 0x0072A6C4);  // 0072A6BF call 0x0011D5D0
    c.ecx = R32(0x921FDCu);  // 0072A6C4 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x2Cu;  // 0072A6CA lea eax, [esp+0x2C]
    SetLow8(c.ebx, 0x12u);  // 0072A6CE mov bl, 0x12
    Push(c, c.eax);  // 0072A6D0 push eax
    c.ecx = c.ecx + 0xA78u;  // 0072A6D1 add ecx, 0xA78
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 0072A6D7 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011A170, 0x0072A6E0);  // 0072A6DB call 0x0011A170
    Push(c, c.eax);  // 0072A6E0 push eax
    c.ecx = c.esp + 0x24u;  // 0072A6E1 lea ecx, [esp+0x24]
    W8(c.esp + 0x64u, uint8_t(0x13u));  // 0072A6E5 mov byte ptr [esp+0x64], 0x13
    CallAt(c, 0x0011D600, 0x0072A6EF);  // 0072A6EA call 0x0011D600
    c.ecx = c.esp + 0x2Cu;  // 0072A6EF lea ecx, [esp+0x2C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A6F3 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A6FC);  // 0072A6F7 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0072A6FC lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0072A700 push ecx
    c.ecx = R32(0x921FDCu);  // 0072A701 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x9FCu;  // 0072A707 add ecx, 0x9FC
    CallAt(c, 0x0011A170, 0x0072A712);  // 0072A70D call 0x0011A170
    Push(c, c.eax);  // 0072A712 push eax
    c.ecx = c.esp + 0x20u;  // 0072A713 lea ecx, [esp+0x20]
    W8(c.esp + 0x64u, uint8_t(0x14u));  // 0072A717 mov byte ptr [esp+0x64], 0x14
    CallAt(c, 0x0011D600, 0x0072A721);  // 0072A71C call 0x0011D600
    c.ecx = c.esp + 0x2Cu;  // 0072A721 lea ecx, [esp+0x2C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A725 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A72E);  // 0072A729 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0072A72E mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x2Cu;  // 0072A734 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0072A738 push edx
    c.ecx = c.ecx + 0x938u;  // 0072A739 add ecx, 0x938
    CallAt(c, 0x0011A170, 0x0072A744);  // 0072A73F call 0x0011A170
    Push(c, c.eax);  // 0072A744 push eax
    c.ecx = c.esp + 0x1Cu;  // 0072A745 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x15u));  // 0072A749 mov byte ptr [esp+0x64], 0x15
    CallAt(c, 0x0011D600, 0x0072A753);  // 0072A74E call 0x0011D600
    c.ecx = c.esp + 0x2Cu;  // 0072A753 lea ecx, [esp+0x2C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A757 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A760);  // 0072A75B call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0072A760 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x2Cu;  // 0072A766 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0072A76A push eax
    c.ecx = c.ecx + 0x858u;  // 0072A76B add ecx, 0x858
    CallAt(c, 0x0011A170, 0x0072A776);  // 0072A771 call 0x0011A170
    Push(c, c.eax);  // 0072A776 push eax
    c.ecx = c.esp + 0x18u;  // 0072A777 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x16u));  // 0072A77B mov byte ptr [esp+0x64], 0x16
    CallAt(c, 0x0011D600, 0x0072A785);  // 0072A780 call 0x0011D600
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A785 mov byte ptr [esp+0x60], bl
    c.ecx = c.esp + 0x2Cu;  // 0072A789 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x0072A792);  // 0072A78D call 0x0011D640
    Push(c, 0x7F6024u);  // 0072A792 push 0x7F6024
    c.ecx = c.esp + 0x30u;  // 0072A797 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072A7A0);  // 0072A79B call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 0072A7A0 mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 0072A7A6 push ecx
    c.edx = c.esp + 0x30u;  // 0072A7A7 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0072A7AB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0072A7AD mov [esp+0x28], esp
    Push(c, c.edx);  // 0072A7B1 push edx
    W8(c.esp + 0x68u, uint8_t(0x17u));  // 0072A7B2 mov byte ptr [esp+0x68], 0x17
    c.esi = c.esi + 0x858u;  // 0072A7B7 add esi, 0x858
    CallAt(c, 0x0011D5E0, 0x0072A7C2);  // 0072A7BD call 0x0011D5E0
    c.eax = R32(c.esi);  // 0072A7C2 mov eax, [esi]
    Push(c, c.eax);  // 0072A7C4 push eax
    CallAt(c, R32(0x922C44u), 0x0072A7CB);  // 0072A7C5 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0072A7CB add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0072A7CE lea ecx, [esp+0x2C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A7D2 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A7DB);  // 0072A7D6 call 0x0011D640
    Push(c, 0x816A7Cu);  // 0072A7DB push 0x816A7C
    c.ecx = c.esp + 0x30u;  // 0072A7E0 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072A7E9);  // 0072A7E4 call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 0072A7E9 mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 0072A7EF push ecx
    c.edx = c.esp + 0x30u;  // 0072A7F0 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0072A7F4 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0072A7F6 mov [esp+0x28], esp
    Push(c, c.edx);  // 0072A7FA push edx
    W8(c.esp + 0x68u, uint8_t(0x18u));  // 0072A7FB mov byte ptr [esp+0x68], 0x18
    c.esi = c.esi + 0x938u;  // 0072A800 add esi, 0x938
    CallAt(c, 0x0011D5E0, 0x0072A80B);  // 0072A806 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0072A80B mov eax, [esi]
    Push(c, c.eax);  // 0072A80D push eax
    CallAt(c, R32(0x922C44u), 0x0072A814);  // 0072A80E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0072A814 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0072A817 lea ecx, [esp+0x2C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A81B mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A824);  // 0072A81F call 0x0011D640
    Push(c, 0x7F602Cu);  // 0072A824 push 0x7F602C
    c.ecx = c.esp + 0x30u;  // 0072A829 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072A832);  // 0072A82D call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 0072A832 mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 0072A838 push ecx
    c.edx = c.esp + 0x30u;  // 0072A839 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0072A83D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0072A83F mov [esp+0x28], esp
    Push(c, c.edx);  // 0072A843 push edx
    W8(c.esp + 0x68u, uint8_t(0x19u));  // 0072A844 mov byte ptr [esp+0x68], 0x19
    c.esi = c.esi + 0x9FCu;  // 0072A849 add esi, 0x9FC
    CallAt(c, 0x0011D5E0, 0x0072A854);  // 0072A84F call 0x0011D5E0
    c.eax = R32(c.esi);  // 0072A854 mov eax, [esi]
    Push(c, c.eax);  // 0072A856 push eax
    CallAt(c, R32(0x922C44u), 0x0072A85D);  // 0072A857 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0072A85D add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0072A860 lea ecx, [esp+0x2C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A864 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072A86D);  // 0072A868 call 0x0011D640
    Push(c, 0x7F96D8u);  // 0072A86D push 0x7F96D8
    c.ecx = c.esp + 0x30u;  // 0072A872 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072A87B);  // 0072A876 call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 0072A87B mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 0072A881 push ecx
    c.edx = c.esp + 0x30u;  // 0072A882 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0072A886 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0072A888 mov [esp+0x28], esp
    Push(c, c.edx);  // 0072A88C push edx
    W8(c.esp + 0x68u, uint8_t(0x1Au));  // 0072A88D mov byte ptr [esp+0x68], 0x1A
    c.esi = c.esi + 0xA78u;  // 0072A892 add esi, 0xA78
    CallAt(c, 0x0011D5E0, 0x0072A89D);  // 0072A898 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0072A89D mov eax, [esi]
    Push(c, c.eax);  // 0072A89F push eax
    CallAt(c, R32(0x922C44u), 0x0072A8A6);  // 0072A8A0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0072A8A6 add esp, 0x08
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072A8A9 mov byte ptr [esp+0x60], bl
    c.ecx = c.esp + 0x2Cu;  // 0072A8AD lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x0072A8B6);  // 0072A8B1 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072A8B6 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072A8BD jz 0x0072A8C4
        c.ecx = c.eax + 0x4u;  // 0072A8BF lea ecx, [eax+0x04]
        goto loc_0072A8C6;  // 0072A8C2 jmp 0x0072A8C6
    }
    c.ecx = 0u;  // 0072A8C4 xor ecx, ecx
loc_0072A8C6:
    LoadSS(c, 0, R32(0x83EB20u));  // 0072A8C6 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 0072A8CE push ecx
    c.eax = c.esp;  // 0072A8CF mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0072A8D1 mov byte ptr [eax], 0x01
    W32(c.esp + 0x30u, c.esp);  // 0072A8D4 mov [esp+0x30], esp
    Push(c, c.ecx);  // 0072A8D8 push ecx
    c.eax = c.esp;  // 0072A8D9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072A8DB mov [esp+0x34], esp
    Push(c, c.ecx);  // 0072A8DF push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0072A8E0 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0072A8E4 mov ecx, [ecx]
    c.eax = c.esp;  // 0072A8E6 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0072A8E8 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0072A8EC mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x0072A8F3);  // 0072A8EE call 0x00148CE0
    c.edx = R32(c.esp + 0x40u);  // 0072A8F3 mov edx, [esp+0x40]
    Push(c, c.ebp);  // 0072A8F7 push ebp
    Push(c, 0x927F039Cu);  // 0072A8F8 push 0x927F039C
    Push(c, c.edx);  // 0072A8FD push edx
    CallAt(c, R32(0x922A34u), 0x0072A904);  // 0072A8FE call [0x00922A34]
    c.eax = R32(c.esp + 0x50u);  // 0072A904 mov eax, [esp+0x50]
    Push(c, c.eax);  // 0072A908 push eax
    CallAt(c, R32(0x9221ECu), 0x0072A90F);  // 0072A909 call [0x009221EC]
    c.ecx = R32(c.esp + 0x58u);  // 0072A90F mov ecx, [esp+0x58]
    Push(c, c.ecx);  // 0072A913 push ecx
    CallAt(c, R32(0x9221ECu), 0x0072A91A);  // 0072A914 call [0x009221EC]
    c.eax = R32(0x921FDCu);  // 0072A91A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 0072A91F add esp, 0x20
    if (c.eax != c.ebp) {  // 0072A924 jz 0x0072A92B
        c.ecx = c.eax + 0x4u;  // 0072A926 lea ecx, [eax+0x04]
        goto loc_0072A92D;  // 0072A929 jmp 0x0072A92D
    }
    c.ecx = 0u;  // 0072A92B xor ecx, ecx
loc_0072A92D:
    c.edx = R32(c.ecx);  // 0072A92D mov edx, [ecx]
    c.eax = 0x927F039Cu;  // 0072A92F mov eax, 0x927F039C
    Push(c, c.eax);  // 0072A934 push eax
    Push(c, c.ecx);  // 0072A935 push ecx
    c.eax = c.esp;  // 0072A936 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0072A938 mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 0072A93C mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072A943);  // 0072A93E call 0x0011E570
    c.esi = R32(0x921FDCu);  // 0072A943 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072A949 add esp, 0x04
    c.eax = c.esp + 0x24u;  // 0072A94C lea eax, [esp+0x24]
    c.ecx = c.esp;  // 0072A950 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0072A952 mov [esp+0x40], esp
    Push(c, c.eax);  // 0072A956 push eax
    c.esi = c.esi + 0xA78u;  // 0072A957 add esi, 0xA78
    CallAt(c, 0x0011D5E0, 0x0072A962);  // 0072A95D call 0x0011D5E0
    c.ecx = R32(c.esi);  // 0072A962 mov ecx, [esi]
    Push(c, c.ecx);  // 0072A964 push ecx
    CallAt(c, R32(0x922C44u), 0x0072A96B);  // 0072A965 call [0x00922C44]
    c.esi = R32(0x921FDCu);  // 0072A96B mov esi, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072A971 add esp, 0x04
    c.edx = c.esp + 0x20u;  // 0072A974 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0072A978 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0072A97A mov [esp+0x40], esp
    Push(c, c.edx);  // 0072A97E push edx
    c.esi = c.esi + 0x9FCu;  // 0072A97F add esi, 0x9FC
    CallAt(c, 0x0011D5E0, 0x0072A98A);  // 0072A985 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0072A98A mov eax, [esi]
    Push(c, c.eax);  // 0072A98C push eax
    CallAt(c, R32(0x922C44u), 0x0072A993);  // 0072A98D call [0x00922C44]
    c.esi = R32(0x921FDCu);  // 0072A993 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072A999 add esp, 0x04
    c.edx = c.esp + 0x1Cu;  // 0072A99C lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 0072A9A0 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0072A9A2 mov [esp+0x40], esp
    Push(c, c.edx);  // 0072A9A6 push edx
    c.esi = c.esi + 0x938u;  // 0072A9A7 add esi, 0x938
    CallAt(c, 0x0011D5E0, 0x0072A9B2);  // 0072A9AD call 0x0011D5E0
    c.eax = R32(c.esi);  // 0072A9B2 mov eax, [esi]
    Push(c, c.eax);  // 0072A9B4 push eax
    CallAt(c, R32(0x922C44u), 0x0072A9BB);  // 0072A9B5 call [0x00922C44]
    c.esi = R32(0x921FDCu);  // 0072A9BB mov esi, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072A9C1 add esp, 0x04
    c.edx = c.esp + 0x18u;  // 0072A9C4 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0072A9C8 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0072A9CA mov [esp+0x40], esp
    Push(c, c.edx);  // 0072A9CE push edx
    c.esi = c.esi + 0x858u;  // 0072A9CF add esi, 0x858
    CallAt(c, 0x0011D5E0, 0x0072A9DA);  // 0072A9D5 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0072A9DA mov eax, [esi]
    Push(c, c.eax);  // 0072A9DC push eax
    CallAt(c, R32(0x922C44u), 0x0072A9E3);  // 0072A9DD call [0x00922C44]
    c.esp = c.esp + 0x4u;  // 0072A9E3 add esp, 0x04
    c.eax = c.esp;  // 0072A9E6 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072A9E8 mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x0u));  // 0072A9EC mov byte ptr [eax], 0x00
    CallAt(c, 0x006E3C40, 0x0072A9F4);  // 0072A9EF call 0x006E3C40
    c.ecx = R32(0x921FDCu);  // 0072A9F4 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9D0u);  // 0072A9FA mov eax, [ecx+0x9D0]
    Push(c, c.eax);  // 0072AA00 push eax
    CallAt(c, R32(0x9224A8u), 0x0072AA07);  // 0072AA01 call [0x009224A8]
    c.eax = R32(0x921FDCu);  // 0072AA07 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072AA0C add esp, 0x08
    if (c.eax != c.ebp) {  // 0072AA11 jz 0x0072AA18
        c.eax = c.eax + 0x4u;  // 0072AA13 add eax, 0x04
        goto loc_0072AA1A;  // 0072AA16 jmp 0x0072AA1A
    }
    c.eax = 0u;  // 0072AA18 xor eax, eax
loc_0072AA1A:
    LoadSS(c, 0, R32(0x83EB20u));  // 0072AA1A movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 0072AA22 mov esi, [eax]
    Push(c, 0x14u);  // 0072AA24 push 0x14
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0072AA26 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922928u), 0x0072AA32);  // 0072AA2C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072AA32 add esp, 0x04
    if (c.eax != c.ebp) {  // 0072AA37 jz 0x0072AA56
        c.edx = R32(c.esp + 0x3Cu);  // 0072AA39 mov edx, [esp+0x3C]
        W32(c.eax, 0x7F4BE4u);  // 0072AA3D mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0072AA43 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0072AA4A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0072AA4D mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0072AA50 mov byte ptr [eax+0x10], 0x00
        goto loc_0072AA58;  // 0072AA54 jmp 0x0072AA58
    }
    c.eax = 0u;  // 0072AA56 xor eax, eax
loc_0072AA58:
    Push(c, c.ebp);  // 0072AA58 push ebp
    Push(c, c.eax);  // 0072AA59 push eax
    Push(c, c.esi);  // 0072AA5A push esi
    Push(c, c.ebp);  // 0072AA5B push ebp
    Push(c, c.ebp);  // 0072AA5C push ebp
    Push(c, c.ebp);  // 0072AA5D push ebp
    CallAt(c, R32(0x92216Cu), 0x0072AA64);  // 0072AA5E call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072AA64 mov eax, [0x00921FDC]
    c.edi = R32(c.eax + 0xA6Cu);  // 0072AA69 mov edi, [eax+0xA6C]
    c.ecx = 0u;  // 0072AA6F xor ecx, ecx
    c.esp = c.esp + 0x18u;  // 0072AA71 add esp, 0x18
    c.esi = 0u;  // 0072AA74 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 0072AA78 setnle cl
    if (c.ecx == c.ebp) goto loc_0072AACC;  // 0072AA7D jz 0x0072AACC
loc_0072AA80:
    c.edi = c.eax + 0xA64u;  // 0072AA80 lea edi, [eax+0xA64]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0072AA89 jnb 0x0072AA92
        c.eax = R32(c.edi);  // 0072AA8B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0072AA8D lea eax, [eax+esi*4]
        goto loc_0072AAA6;  // 0072AA90 jmp 0x0072AAA6
    }
    c.eax = c.esi + 0x1u;  // 0072AA92 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0072AA95 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0072AA98 push ecx
    Push(c, c.eax);  // 0072AA99 push eax
    c.ecx = c.edi;  // 0072AA9A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0072AAA1);  // 0072AA9C call 0x00015A90
    c.edx = R32(c.edi);  // 0072AAA1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0072AAA3 lea eax, [edx+esi*4]
loc_0072AAA6:
    c.eax = R32(c.eax);  // 0072AAA6 mov eax, [eax]
    Push(c, c.ebp);  // 0072AAA8 push ebp
    Push(c, c.ebp);  // 0072AAA9 push ebp
    Push(c, c.ebp);  // 0072AAAA push ebp
    Push(c, c.eax);  // 0072AAAB push eax
    CallAt(c, R32(0x9223A0u), 0x0072AAB2);  // 0072AAAC call [0x009223A0]
    c.eax = R32(0x921FDCu);  // 0072AAB2 mov eax, [0x00921FDC]
    c.edi = R32(c.eax + 0xA6Cu);  // 0072AAB7 mov edi, [eax+0xA6C]
    c.esp = c.esp + 0x10u;  // 0072AABD add esp, 0x10
    c.esi = c.esi + 1u;  // 0072AAC0 inc esi
    c.ecx = 0u;  // 0072AAC1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0072AAC5 setl cl
    if (c.ecx != c.ebp) goto loc_0072AA80;  // 0072AACA jnz 0x0072AA80
loc_0072AACC:
    c.eax = R32(c.eax + 0xA78u);  // 0072AACC mov eax, [eax+0xA78]
    Push(c, c.ebp);  // 0072AAD2 push ebp
    Push(c, c.ebp);  // 0072AAD3 push ebp
    Push(c, c.ebp);  // 0072AAD4 push ebp
    Push(c, c.eax);  // 0072AAD5 push eax
    CallAt(c, R32(0x9223A0u), 0x0072AADC);  // 0072AAD6 call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 0072AADC add esp, 0x10
    Push(c, 0x81D148u);  // 0072AADF push 0x81D148
    c.ecx = c.esp + 0x30u;  // 0072AAE4 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072AAED);  // 0072AAE8 call 0x0011EB50
    Push(c, 0x1u);  // 0072AAED push 0x01
    Push(c, c.ebp);  // 0072AAEF push ebp
    Push(c, c.ebp);  // 0072AAF0 push ebp
    c.eax = c.esp + 0x38u;  // 0072AAF1 lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0072AAF5 push 0xD786B4C
    Push(c, c.eax);  // 0072AAFA push eax
    W8(c.esp + 0x74u, uint8_t(0x1Bu));  // 0072AAFB mov byte ptr [esp+0x74], 0x1B
    CallAt(c, R32(0x9221C4u), 0x0072AB06);  // 0072AB00 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072AB06 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0072AB09 lea ecx, [esp+0x2C]
    c.esi = c.eax;  // 0072AB0D mov esi, eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072AB0F mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072AB18);  // 0072AB13 call 0x0011D640
    Push(c, c.esi);  // 0072AB18 push esi
    CallAt(c, R32(0x922214u), 0x0072AB1F);  // 0072AB19 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0072AB1F add esp, 0x04
    if (c.eax != 0) {  // 0072AB24 jz 0x0072AB30
        Push(c, c.esi);  // 0072AB26 push esi
        CallAt(c, R32(0x922540u), 0x0072AB2D);  // 0072AB27 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0072AB2D add esp, 0x04
    }
    c.ecx = R32(0x921FFCu);  // 0072AB30 mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 0072AB36 push ecx
    CallAt(c, R32(0x92250Cu), 0x0072AB3D);  // 0072AB37 call [0x0092250C]
    c.esi = R32(c.esp + 0x2Cu);  // 0072AB3D mov esi, [esp+0x2C]
    Push(c, c.esi);  // 0072AB41 push esi
    CallAt(c, R32(0x922214u), 0x0072AB48);  // 0072AB42 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 0072AB48 add esp, 0x08
    if (c.eax != 0) {  // 0072AB4D jz 0x0072AB59
        Push(c, c.esi);  // 0072AB4F push esi
        CallAt(c, R32(0x922540u), 0x0072AB56);  // 0072AB50 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0072AB56 add esp, 0x04
    }
    Push(c, 0x3E800000u);  // 0072AB59 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0072AB63);  // 0072AB5E call 0x0011E4F0
    c.edx = R32(0x921FFCu);  // 0072AB63 mov edx, [0x00921FFC]
    Push(c, 0x1u);  // 0072AB69 push 0x01
    Push(c, c.edx);  // 0072AB6B push edx
    CallAt(c, R32(0x922824u), 0x0072AB72);  // 0072AB6C call [0x00922824]
    c.eax = R32(0x921FFCu);  // 0072AB72 mov eax, [0x00921FFC]
    Push(c, 0x1u);  // 0072AB77 push 0x01
    Push(c, c.eax);  // 0072AB79 push eax
    CallAt(c, R32(0x922828u), 0x0072AB80);  // 0072AB7A call [0x00922828]
    c.ecx = R32(0x921FFCu);  // 0072AB80 mov ecx, [0x00921FFC]
    Push(c, 0x1u);  // 0072AB86 push 0x01
    Push(c, c.ecx);  // 0072AB88 push ecx
    CallAt(c, R32(0x922820u), 0x0072AB8F);  // 0072AB89 call [0x00922820]
    c.eax = R32(0x921FDCu);  // 0072AB8F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072AB94 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0072AB99 jz 0x0072ABA0
        c.esi = c.eax + 0x4u;  // 0072AB9B lea esi, [eax+0x04]
        goto loc_0072ABA2;  // 0072AB9E jmp 0x0072ABA2
    }
    c.esi = 0u;  // 0072ABA0 xor esi, esi
loc_0072ABA2:
    c.edx = c.esp + 0x3Cu;  // 0072ABA2 lea edx, [esp+0x3C]
    Push(c, 0x81AB18u);  // 0072ABA6 push 0x81AB18
    Push(c, c.edx);  // 0072ABAB push edx
    CallAt(c, 0x0011D890, 0x0072ABB1);  // 0072ABAC call 0x0011D890
    c.eax = R32(c.eax);  // 0072ABB1 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072ABB3 mov ecx, [esi]
    Push(c, c.eax);  // 0072ABB5 push eax
    Push(c, c.ecx);  // 0072ABB6 push ecx
    CallAt(c, R32(0x9221A4u), 0x0072ABBD);  // 0072ABB7 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0072ABBD add esp, 0x10
    Push(c, 0x81AAB4u);  // 0072ABC0 push 0x81AAB4
    c.ecx = c.esp + 0x30u;  // 0072ABC5 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072ABCE);  // 0072ABC9 call 0x0011EB50
    Push(c, c.ebp);  // 0072ABCE push ebp
    Push(c, c.ebp);  // 0072ABCF push ebp
    Push(c, c.ebp);  // 0072ABD0 push ebp
    c.eax = c.esp + 0x38u;  // 0072ABD1 lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0072ABD5 push 0xD786B4C
    Push(c, c.eax);  // 0072ABDA push eax
    W8(c.esp + 0x74u, uint8_t(0x1Cu));  // 0072ABDB mov byte ptr [esp+0x74], 0x1C
    CallAt(c, R32(0x9221C4u), 0x0072ABE6);  // 0072ABE0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072ABE6 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0072ABE9 lea ecx, [esp+0x2C]
    c.esi = c.eax;  // 0072ABED mov esi, eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072ABEF mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072ABF8);  // 0072ABF3 call 0x0011D640
    Push(c, 0x819240u);  // 0072ABF8 push 0x819240
    c.ecx = c.esp + 0x34u;  // 0072ABFD lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0072AC06);  // 0072AC01 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECD0u));  // 0072AC06 movss xmm0, dword ptr [0x0083ECD0]
    c.ecx = c.esp + 0x3Cu;  // 0072AC0E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0072AC12 push ecx
    c.edx = c.esp + 0x3Cu;  // 0072AC13 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0072AC17 push edx
    c.eax = c.esp + 0x3Cu;  // 0072AC18 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0072AC1C push eax
    c.ecx = c.esp + 0x3Cu;  // 0072AC1D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0072AC21 push ecx
    Push(c, c.ecx);  // 0072AC22 push ecx
    c.eax = c.esp;  // 0072AC23 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072AC25 mov [esp+0x40], esp
    Push(c, 0x6DF880u);  // 0072AC29 push 0x6DF880
    Push(c, c.ebp);  // 0072AC2E push ebp
    Push(c, c.ebp);  // 0072AC2F push ebp
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0072AC30 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0072AC36 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebp);  // 0072AC3E push ebp
    Push(c, c.ebp);  // 0072AC3F push ebp
    W8(c.esp + 0x88u, uint8_t(0x1Du));  // 0072AC40 mov byte ptr [esp+0x88], 0x1D
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0072AC48 movss [esp+0x60], xmm0
    W32(c.esp + 0x5Cu, 0x37D92A91u);  // 0072AC4E mov dword ptr [esp+0x5C], 0x37D92A91
    W32(c.eax, c.esi);  // 0072AC56 mov [eax], esi
    CallAt(c, 0x0073AB20, 0x0072AC5D);  // 0072AC58 call 0x0073AB20
    c.eax = R32(0x921FDCu);  // 0072AC5D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x28u;  // 0072AC62 add esp, 0x28
    if (c.eax != c.ebp) {  // 0072AC67 jz 0x0072AC6E
        c.eax = c.eax + 0x4u;  // 0072AC69 add eax, 0x04
        goto loc_0072AC70;  // 0072AC6C jmp 0x0072AC70
    }
    c.eax = 0u;  // 0072AC6E xor eax, eax
loc_0072AC70:
    c.esi = R32(c.eax);  // 0072AC70 mov esi, [eax]
    Push(c, 0xCu);  // 0072AC72 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072AC7A);  // 0072AC74 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072AC7A add esp, 0x04
    if (c.eax != c.ebp) {  // 0072AC7F jz 0x0072AC93
        W32(c.eax, 0x7F5BA0u);  // 0072AC81 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x729510u);  // 0072AC87 mov dword ptr [eax+0x04], 0x729510
        W32(c.eax + 0x8u, c.esi);  // 0072AC8E mov [eax+0x08], esi
        goto loc_0072AC95;  // 0072AC91 jmp 0x0072AC95
    }
    c.eax = 0u;  // 0072AC93 xor eax, eax
loc_0072AC95:
    Push(c, c.ebp);  // 0072AC95 push ebp
    Push(c, c.eax);  // 0072AC96 push eax
    Push(c, c.esi);  // 0072AC97 push esi
    Push(c, c.ebp);  // 0072AC98 push ebp
    Push(c, c.ebp);  // 0072AC99 push ebp
    Push(c, c.ebp);  // 0072AC9A push ebp
    CallAt(c, R32(0x92216Cu), 0x0072ACA1);  // 0072AC9B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072ACA1 add esp, 0x18
    c.ecx = c.esp + 0x30u;  // 0072ACA4 lea ecx, [esp+0x30]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0072ACA8 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0072ACB1);  // 0072ACAC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0072ACB1 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x11u));  // 0072ACB5 mov byte ptr [esp+0x60], 0x11
    CallAt(c, 0x0011D640, 0x0072ACBF);  // 0072ACBA call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0072ACBF lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x10u));  // 0072ACC3 mov byte ptr [esp+0x60], 0x10
    CallAt(c, 0x0011D640, 0x0072ACCD);  // 0072ACC8 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0072ACCD lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0xFu));  // 0072ACD1 mov byte ptr [esp+0x60], 0x0F
    CallAt(c, 0x0011D640, 0x0072ACDB);  // 0072ACD6 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0072ACDB lea ecx, [esp+0x20]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 0072ACDF mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072ACEC);  // 0072ACE7 call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 0072ACEC mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 0072ACF0 pop edi
    c.esi = Pop(c);  // 0072ACF1 pop esi
    c.ebp = Pop(c);  // 0072ACF2 pop ebp
    W32(c.fs_base, c.ecx);  // 0072ACF3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072ACFA pop ebx
    c.esp = c.esp + 0x54u;  // 0072ACFB add esp, 0x54
    return Ret(c);  // 0072ACFE ret
}

// BroLvl_mons1_JeepCrashSquadSpots (007318A0): calls the script interface's GScr_ZoneClearField34, the script interface's GameApi_SetFloat34AndBump, BroLvl_mons1_CheckpointRailWeapons, BroLvl_mons1_JeepArrayKeys ("og"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitOnObject, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("jeep3_fake"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, PtrArray_RemoveValue, Scr_StartThread_ent_vec_f_str_f_MONS1, Scr_WaitTill, the script interface's GScr_SaveCheckpoint ("chk_mill"), Mission_StartThread13D650, the script interface's GScr_GetNode ("targetname", "snyder_crashspot2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "mclaughlin_crashspot2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "delaney_crashspot2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "anderson_crashspot2"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos, Scr_Wait, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_ActorSetFloat82cLoop, the script interface's ScrActor_SetFloat_82c, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("MON_E05L01_KEL_CastillosD"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E05L02_BLO_CmonMaxMAX"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E05L03_HAW_HesDeadWeH"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("rail_mortar_fx"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("mons1_delaney_getofftheroad"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "event5_chain1"), Scr_StartThread_ent_vec_f_str_MONS1, Scr_StartThread_ent_ptrvec_ORAN, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_Event4RiverbankMortars, BroLvl_mons1_Event4Mortars, BroLvl_mons1_DelaneySpot, Scr_StartThread_ent_MONS1, BroLvl_mons1_Event5Battle1; in an SEH frame, its script strings released
void BroLvl_mons1_JeepCrashSquadSpots(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007318A0 push 0xFFFFFFFF
    Push(c, 0x364A2Cu);  // 007318A2 push 0x364A2C
    c.eax = R32(c.fs_base);  // 007318A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007318AD push eax
    W32(c.fs_base, c.esp);  // 007318AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 007318B5 sub esp, 0x44
    c.eax = R32(0x921FDCu);  // 007318B8 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9E4u);  // 007318BD mov eax, [eax+0x9E4]
    Push(c, c.ebx);  // 007318C3 push ebx
    Push(c, c.ebp);  // 007318C4 push ebp
    Push(c, c.esi);  // 007318C5 push esi
    Push(c, c.edi);  // 007318C6 push edi
    Push(c, c.eax);  // 007318C7 push eax
    CallAt(c, R32(0x9224A8u), 0x007318CE);  // 007318C8 call [0x009224A8]
    c.ecx = R32(0x921FDCu);  // 007318CE mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA54u);  // 007318D4 mov eax, [ecx+0xA54]
    c.ebp = 0u;  // 007318DA xor ebp, ebp
    Push(c, c.ebp);  // 007318DC push ebp
    Push(c, c.eax);  // 007318DD push eax
    CallAt(c, R32(0x9224A4u), 0x007318E4);  // 007318DE call [0x009224A4]
    c.edx = R32(0x921FDCu);  // 007318E4 mov edx, [0x00921FDC]
    W8(c.edx + 0xA58u, uint8_t(0x0u));  // 007318EA mov byte ptr [edx+0xA58], 0x00
    CallAt(c, 0x006D6840, 0x007318F6);  // 007318F1 call 0x006D6840
    c.esp = c.esp + 0x8u;  // 007318F6 add esp, 0x08
    c.ecx = c.esp;  // 007318F9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007318FB mov [esp+0x1C], esp
    Push(c, 0x81D8A4u);  // 007318FF push 0x81D8A4
    CallAt(c, 0x0011EB50, 0x00731909);  // 00731904 call 0x0011EB50
    CallAt(c, 0x006E6320, 0x0073190E);  // 00731909 call 0x006E6320
    c.eax = R32(0x921FDCu);  // 0073190E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 00731913 add esp, 0x04
    if (c.eax != c.ebp) {  // 00731918 jz 0x0073191F
        c.eax = c.eax + 0x4u;  // 0073191A add eax, 0x04
        goto loc_00731921;  // 0073191D jmp 0x00731921
    }
    c.eax = 0u;  // 0073191F xor eax, eax
loc_00731921:
    c.esi = R32(c.eax);  // 00731921 mov esi, [eax]
    Push(c, 0xCu);  // 00731923 push 0x0C
    CallAt(c, R32(0x922928u), 0x0073192B);  // 00731925 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073192B add esp, 0x04
    if (c.eax != c.ebp) {  // 00731930 jz 0x00731944
        W32(c.eax, 0x7F5BA0u);  // 00731932 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E73B0u);  // 00731938 mov dword ptr [eax+0x04], 0x6E73B0
        W32(c.eax + 0x8u, c.esi);  // 0073193F mov [eax+0x08], esi
        goto loc_00731946;  // 00731942 jmp 0x00731946
    }
    c.eax = 0u;  // 00731944 xor eax, eax
loc_00731946:
    Push(c, c.ebp);  // 00731946 push ebp
    Push(c, c.eax);  // 00731947 push eax
    Push(c, c.esi);  // 00731948 push esi
    Push(c, c.ebp);  // 00731949 push ebp
    Push(c, c.ebp);  // 0073194A push ebp
    Push(c, c.ebp);  // 0073194B push ebp
    CallAt(c, R32(0x92216Cu), 0x00731952);  // 0073194C call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00731952 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x944u);  // 00731957 mov ecx, [eax+0x944]
    Push(c, c.ecx);  // 0073195D push ecx
    CallAt(c, 0x0011E780, 0x00731963);  // 0073195E call 0x0011E780
    c.eax = R32(0x921FDCu);  // 00731963 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 00731968 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0073196D jz 0x00731974
        c.eax = c.eax + 0x4u;  // 0073196F add eax, 0x04
        goto loc_00731976;  // 00731972 jmp 0x00731976
    }
    c.eax = 0u;  // 00731974 xor eax, eax
loc_00731976:
    c.esi = R32(c.eax);  // 00731976 mov esi, [eax]
    Push(c, 0x10u);  // 00731978 push 0x10
    CallAt(c, R32(0x922928u), 0x00731980);  // 0073197A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00731980 add esp, 0x04
    if (c.eax != c.ebp) {  // 00731985 jz 0x0073199D
        W32(c.eax, 0x7F4ADCu);  // 00731987 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x6DF620u);  // 0073198D mov dword ptr [eax+0x04], 0x6DF620
        W32(c.eax + 0x8u, c.esi);  // 00731994 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00731997 mov byte ptr [eax+0x0C], 0x00
        goto loc_0073199F;  // 0073199B jmp 0x0073199F
    }
    c.eax = 0u;  // 0073199D xor eax, eax
loc_0073199F:
    Push(c, c.ebp);  // 0073199F push ebp
    Push(c, c.eax);  // 007319A0 push eax
    Push(c, c.esi);  // 007319A1 push esi
    Push(c, c.ebp);  // 007319A2 push ebp
    Push(c, c.ebp);  // 007319A3 push ebp
    Push(c, c.ebp);  // 007319A4 push ebp
    CallAt(c, R32(0x92216Cu), 0x007319AB);  // 007319A5 call [0x0092216C]
    c.esi = R32(0x921FFCu);  // 007319AB mov esi, [0x00921FFC]
    Push(c, 0xCu);  // 007319B1 push 0x0C
    CallAt(c, R32(0x922928u), 0x007319B9);  // 007319B3 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007319B9 add esp, 0x1C
    if (c.eax != c.ebp) {  // 007319BE jz 0x007319D2
        W32(c.eax, 0x7F5BA0u);  // 007319C0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DBA90u);  // 007319C6 mov dword ptr [eax+0x04], 0x6DBA90
        W32(c.eax + 0x8u, c.esi);  // 007319CD mov [eax+0x08], esi
        goto loc_007319D4;  // 007319D0 jmp 0x007319D4
    }
    c.eax = 0u;  // 007319D2 xor eax, eax
loc_007319D4:
    Push(c, c.ebp);  // 007319D4 push ebp
    Push(c, c.eax);  // 007319D5 push eax
    Push(c, c.esi);  // 007319D6 push esi
    Push(c, c.ebp);  // 007319D7 push ebp
    Push(c, c.ebp);  // 007319D8 push ebp
    Push(c, c.ebp);  // 007319D9 push ebp
    CallAt(c, R32(0x92216Cu), 0x007319E0);  // 007319DA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007319E0 add esp, 0x18
    Push(c, 0x819C78u);  // 007319E3 push 0x819C78
    c.ecx = c.esp + 0x18u;  // 007319E8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007319F1);  // 007319EC call 0x0011EB50
    Push(c, c.ebp);  // 007319F1 push ebp
    Push(c, c.ebp);  // 007319F2 push ebp
    Push(c, c.ebp);  // 007319F3 push ebp
    c.edx = c.esp + 0x20u;  // 007319F4 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007319F8 push 0xD786B4C
    Push(c, c.edx);  // 007319FD push edx
    W32(c.esp + 0x70u, c.ebp);  // 007319FE mov [esp+0x70], ebp
    CallAt(c, R32(0x9221C4u), 0x00731A08);  // 00731A02 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00731A08 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00731A0B lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00731A0F mov edi, eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00731A11 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00731A1E);  // 00731A19 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00731A1E mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00731A25 jz 0x00731A2C
        c.eax = c.eax + 0x4u;  // 00731A27 add eax, 0x04
        goto loc_00731A2E;  // 00731A2A jmp 0x00731A2E
    }
    c.eax = 0u;  // 00731A2C xor eax, eax
loc_00731A2E:
    c.esi = R32(c.eax);  // 00731A2E mov esi, [eax]
    Push(c, 0x14u);  // 00731A30 push 0x14
    CallAt(c, R32(0x922928u), 0x00731A38);  // 00731A32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00731A38 add esp, 0x04
    if (c.eax != c.ebp) {  // 00731A3D jz 0x00731A5B
        W32(c.eax, 0x7F4A88u);  // 00731A3F mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x719570u);  // 00731A45 mov dword ptr [eax+0x04], 0x719570
        W32(c.eax + 0x8u, c.esi);  // 00731A4C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00731A4F mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x4B203259u);  // 00731A52 mov dword ptr [eax+0x10], 0x4B203259
        goto loc_00731A5D;  // 00731A59 jmp 0x00731A5D
    }
    c.eax = 0u;  // 00731A5B xor eax, eax
loc_00731A5D:
    Push(c, c.ebp);  // 00731A5D push ebp
    Push(c, c.eax);  // 00731A5E push eax
    Push(c, c.esi);  // 00731A5F push esi
    Push(c, c.ebp);  // 00731A60 push ebp
    Push(c, c.ebp);  // 00731A61 push ebp
    Push(c, c.ebp);  // 00731A62 push ebp
    CallAt(c, R32(0x92216Cu), 0x00731A69);  // 00731A63 call [0x0092216C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x80u)));  // 00731A69 mov al, byte ptr [esp+0x80]
    c.esp = c.esp + 0x18u;  // 00731A70 add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_00731ABB;  // 00731A75 jz 0x00731ABB
    c.eax = R32(0x921FDCu);  // 00731A77 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00731A7E jz 0x00731A85
        c.eax = c.eax + 0x4u;  // 00731A80 add eax, 0x04
        goto loc_00731A87;  // 00731A83 jmp 0x00731A87
    }
    c.eax = 0u;  // 00731A85 xor eax, eax
loc_00731A87:
    c.esi = R32(c.eax);  // 00731A87 mov esi, [eax]
    Push(c, 0xCu);  // 00731A89 push 0x0C
    CallAt(c, R32(0x922928u), 0x00731A91);  // 00731A8B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00731A91 add esp, 0x04
    if (c.eax != c.ebp) {  // 00731A96 jz 0x00731AAA
        W32(c.eax, 0x7F5BA0u);  // 00731A98 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E7280u);  // 00731A9E mov dword ptr [eax+0x04], 0x6E7280
        W32(c.eax + 0x8u, c.esi);  // 00731AA5 mov [eax+0x08], esi
        goto loc_00731AAC;  // 00731AA8 jmp 0x00731AAC
    }
    c.eax = 0u;  // 00731AAA xor eax, eax
loc_00731AAC:
    Push(c, c.ebp);  // 00731AAC push ebp
    Push(c, c.eax);  // 00731AAD push eax
    Push(c, c.esi);  // 00731AAE push esi
    Push(c, c.ebp);  // 00731AAF push ebp
    Push(c, c.ebp);  // 00731AB0 push ebp
    Push(c, c.ebp);  // 00731AB1 push ebp
    CallAt(c, R32(0x92216Cu), 0x00731AB8);  // 00731AB2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00731AB8 add esp, 0x18
loc_00731ABB:
    Push(c, c.ecx);  // 00731ABB push ecx
    c.ecx = R32(0x921FDCu);  // 00731ABC mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 00731AC2 mov edx, [ecx+0xA78]
    c.eax = c.esp;  // 00731AC8 mov eax, esp
    W32(c.eax, c.edx);  // 00731ACA mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00731ACC mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00731AD1 add eax, 0xA64
    W32(c.esp + 0x6Cu, c.esp);  // 00731AD6 mov [esp+0x6C], esp
    Push(c, c.eax);  // 00731ADA push eax
    CallAt(c, 0x0019BA60, 0x00731AE0);  // 00731ADB call 0x0019BA60
    c.eax = R32(0x921FDCu);  // 00731AE0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00731AE5 add esp, 0x08
    if (c.eax != c.ebp) {  // 00731AEA jz 0x00731AF1
        c.ecx = c.eax + 0x4u;  // 00731AEC lea ecx, [eax+0x04]
        goto loc_00731AF3;  // 00731AEF jmp 0x00731AF3
    }
    c.ecx = 0u;  // 00731AF1 xor ecx, ecx
loc_00731AF3:
    LoadSS(c, 0, R32(0x83EAF4u));  // 00731AF3 movss xmm0, dword ptr [0x0083EAF4]
    c.edx = c.esp + 0x68u;  // 00731AFB lea edx, [esp+0x68]
    Push(c, c.edx);  // 00731AFF push edx
    c.edx = c.esp + 0x1Cu;  // 00731B00 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00731B04 push edx
    c.edx = c.esp + 0x1Cu;  // 00731B05 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00731B09 push edx
    c.eax = c.eax + 0xA64u;  // 00731B0A add eax, 0xA64
    Push(c, c.eax);  // 00731B0F push eax
    Push(c, c.ecx);  // 00731B10 push ecx
    c.ecx = R32(c.ecx);  // 00731B11 mov ecx, [ecx]
    c.eax = c.esp;  // 00731B13 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00731B15 mov [esp+0x38], esp
    Push(c, 0x6F1500u);  // 00731B19 push 0x6F1500
    Push(c, c.ebp);  // 00731B1E push ebp
    Push(c, c.ebp);  // 00731B1F push ebp
    Push(c, c.ebp);  // 00731B20 push ebp
    c.ebx = 0x2u;  // 00731B21 mov ebx, 0x02
    Push(c, c.ebp);  // 00731B26 push ebp
    W32(c.esp + 0x90u, c.ebx);  // 00731B27 mov [esp+0x90], ebx
    W32(c.esp + 0x40u, 0x100u);  // 00731B2E mov dword ptr [esp+0x40], 0x100
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00731B36 movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 00731B3C mov [eax], ecx
    CallAt(c, 0x0073BE60, 0x00731B43);  // 00731B3E call 0x0073BE60
    c.eax = R32(0x921FDCu);  // 00731B43 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA58u)));  // 00731B48 mov cl, byte ptr [eax+0xA58]
    c.esp = c.esp + 0x28u;  // 00731B4E add esp, 0x28
    if ((c.ecx & 0xFF) == 0) {  // 00731B53 jnz 0x00731B6F
        c.edx = R32(c.eax + 0x4u);  // 00731B55 mov edx, [eax+0x04]
        c.ecx = 0x7DA3D36Cu;  // 00731B58 mov ecx, 0x7DA3D36C
        Push(c, c.ecx);  // 00731B5D push ecx
        Push(c, c.ecx);  // 00731B5E push ecx
        c.ecx = c.esp;  // 00731B5F mov ecx, esp
        W32(c.esp + 0x70u, c.esp);  // 00731B61 mov [esp+0x70], esp
        W32(c.ecx, c.edx);  // 00731B65 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00731B6C);  // 00731B67 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00731B6C add esp, 0x08
    }
    Push(c, 0x81D898u);  // 00731B6F push 0x81D898
    c.ecx = c.esp + 0x6Cu;  // 00731B74 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x00731B7D);  // 00731B78 call 0x0011EB50
    c.eax = R32(c.esp + 0x68u);  // 00731B7D mov eax, [esp+0x68]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x5Cu, 0x1u);  // 00731B83 mov dword ptr [esp+0x5C], 0x01
    if (ua != ub) {  // 00731B8B jz 0x00731B92
        c.eax = c.eax + 0x6u;  // 00731B8D add eax, 0x06
        goto loc_00731B94;  // 00731B90 jmp 0x00731B94
    }
    c.eax = 0u;  // 00731B92 xor eax, eax
loc_00731B94:
    Push(c, c.eax);  // 00731B94 push eax
    CallAt(c, R32(0x922320u), 0x00731B9B);  // 00731B95 call [0x00922320]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00731B9B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00731B9E add esp, 0x04
    c.ecx = c.esp + 0x68u;  // 00731BA1 lea ecx, [esp+0x68]
    W32(c.esp + 0x5Cu, c.esi);  // 00731BA5 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00731BAE);  // 00731BA9 call 0x0011D640
    Push(c, c.ecx);  // 00731BAE push ecx
    c.ecx = c.esp;  // 00731BAF mov ecx, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00731BB1 mov [esp+0x6C], esp
    Push(c, 0x922E90u);  // 00731BB5 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00731BBF);  // 00731BBA call 0x0011D5E0
    Push(c, c.ecx);  // 00731BBF push ecx
    c.eax = c.esp;  // 00731BC0 mov eax, esp
    W32(c.eax, c.ebp);  // 00731BC2 mov [eax], ebp
    W32(c.esp + 0x70u, c.esp);  // 00731BC4 mov [esp+0x70], esp
    Push(c, c.ecx);  // 00731BC8 push ecx
    c.eax = c.esp;  // 00731BC9 mov eax, esp
    W32(c.eax, c.ebp);  // 00731BCB mov [eax], ebp
    W32(c.esp + 0x74u, c.esp);  // 00731BCD mov [esp+0x74], esp
    Push(c, c.ecx);  // 00731BD1 push ecx
    c.eax = c.esp;  // 00731BD2 mov eax, esp
    W32(c.eax, c.ebx);  // 00731BD4 mov [eax], ebx
    W32(c.esp + 0x78u, c.esp);  // 00731BD6 mov [esp+0x78], esp
    Push(c, c.ecx);  // 00731BDA push ecx
    c.eax = c.esp;  // 00731BDB mov eax, esp
    W32(c.eax, 0xAu);  // 00731BDD mov dword ptr [eax], 0x0A
    W32(c.esp + 0x7Cu, c.esp);  // 00731BE3 mov [esp+0x7C], esp
    Push(c, c.ecx);  // 00731BE7 push ecx
    c.eax = c.esp;  // 00731BE8 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00731BEA mov [esp+0x80], esp
    Push(c, c.ecx);  // 00731BF1 push ecx
    W32(c.eax, 0x8u);  // 00731BF2 mov dword ptr [eax], 0x08
    c.ecx = R32(0x921FFCu);  // 00731BF8 mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 00731BFE mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 00731C00 mov [esp+0x84], esp
    W32(c.eax, c.ecx);  // 00731C07 mov [eax], ecx
    CallAt(c, 0x00145000, 0x00731C0E);  // 00731C09 call 0x00145000
    c.esp = c.esp + 0x1Cu;  // 00731C0E add esp, 0x1C
    Push(c, 0x82DDA8u);  // 00731C11 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00731C16 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebp);  // 00731C1A mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x00731C23);  // 00731C1E call 0x0011EB50
    Push(c, 0x81D884u);  // 00731C23 push 0x81D884
    c.ecx = c.esp + 0x6Cu;  // 00731C28 lea ecx, [esp+0x6C]
    W32(c.esp + 0x60u, c.ebx);  // 00731C2C mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x00731C35);  // 00731C30 call 0x0011EB50
    Push(c, c.ebp);  // 00731C35 push ebp
    Push(c, c.ebp);  // 00731C36 push ebp
    c.edx = c.esp + 0x1Cu;  // 00731C37 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00731C3B push edx
    c.eax = c.esp + 0x74u;  // 00731C3C lea eax, [esp+0x74]
    Push(c, c.eax);  // 00731C40 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 00731C41 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221CCu), 0x00731C4C);  // 00731C46 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00731C4C add esp, 0x10
    zf = c.eax == c.esi;  // 00731C4F cmp eax, esi
    if (zf) c.eax = c.ebp;  // 00731C51 cmovz eax, ebp
    c.ecx = c.esp + 0x68u;  // 00731C54 lea ecx, [esp+0x68]
    W32(c.esp + 0x10u, c.eax);  // 00731C58 mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00731C5C mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00731C65);  // 00731C60 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00731C65 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00731C69 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00731C72);  // 00731C6D call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00731C72 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x938u);  // 00731C78 mov eax, [ecx+0x938]
    c.edx = c.esp + 0x10u;  // 00731C7E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00731C82 push edx
    Push(c, c.eax);  // 00731C83 push eax
    CallAt(c, R32(0x922688u), 0x00731C8A);  // 00731C84 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00731C8A add esp, 0x08
    Push(c, 0x82DDA8u);  // 00731C8D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00731C92 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00731C9B);  // 00731C96 call 0x0011EB50
    c.ebx = 0x4u;  // 00731C9B mov ebx, 0x04
    W32(c.esp + 0x5Cu, c.ebx);  // 00731CA0 mov [esp+0x5C], ebx
    Push(c, 0x81D86Cu);  // 00731CA4 push 0x81D86C
    c.ecx = c.esp + 0x6Cu;  // 00731CA9 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x00731CB2);  // 00731CAD call 0x0011EB50
    Push(c, c.ebp);  // 00731CB2 push ebp
    Push(c, c.ebp);  // 00731CB3 push ebp
    c.eax = c.esp + 0x1Cu;  // 00731CB4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00731CB8 push eax
    c.ecx = c.esp + 0x74u;  // 00731CB9 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00731CBD push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 00731CBE mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221CCu), 0x00731CC9);  // 00731CC3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00731CC9 add esp, 0x10
    zf = c.eax == c.esi;  // 00731CCC cmp eax, esi
    if (zf) c.eax = c.ebp;  // 00731CCE cmovz eax, ebp
    c.ecx = c.esp + 0x68u;  // 00731CD1 lea ecx, [esp+0x68]
    W32(c.esp + 0x10u, c.eax);  // 00731CD5 mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00731CD9 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00731CE2);  // 00731CDD call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00731CE2 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00731CE6 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00731CEF);  // 00731CEA call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00731CEF mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA60u);  // 00731CF5 mov eax, [edx+0xA60]
    c.ecx = c.esp + 0x10u;  // 00731CFB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00731CFF push ecx
    Push(c, c.eax);  // 00731D00 push eax
    CallAt(c, R32(0x922688u), 0x00731D07);  // 00731D01 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00731D07 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00731D0A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00731D0F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00731D18);  // 00731D13 call 0x0011EB50
    c.ebx = 0x6u;  // 00731D18 mov ebx, 0x06
    Push(c, 0x81D858u);  // 00731D1D push 0x81D858
    c.ecx = c.esp + 0x6Cu;  // 00731D22 lea ecx, [esp+0x6C]
    W32(c.esp + 0x60u, c.ebx);  // 00731D26 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x00731D2F);  // 00731D2A call 0x0011EB50
    Push(c, c.ebp);  // 00731D2F push ebp
    Push(c, c.ebp);  // 00731D30 push ebp
    c.edx = c.esp + 0x1Cu;  // 00731D31 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00731D35 push edx
    c.eax = c.esp + 0x74u;  // 00731D36 lea eax, [esp+0x74]
    Push(c, c.eax);  // 00731D3A push eax
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 00731D3B mov byte ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221CCu), 0x00731D46);  // 00731D40 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00731D46 add esp, 0x10
    zf = c.eax == c.esi;  // 00731D49 cmp eax, esi
    if (zf) c.eax = c.ebp;  // 00731D4B cmovz eax, ebp
    c.ecx = c.esp + 0x68u;  // 00731D4E lea ecx, [esp+0x68]
    W32(c.esp + 0x10u, c.eax);  // 00731D52 mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00731D56 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00731D5F);  // 00731D5A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00731D5F lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00731D63 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00731D6C);  // 00731D67 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00731D6C mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 00731D72 mov eax, [ecx+0xA78]
    c.edx = c.esp + 0x10u;  // 00731D78 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00731D7C push edx
    Push(c, c.eax);  // 00731D7D push eax
    CallAt(c, R32(0x922688u), 0x00731D84);  // 00731D7E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00731D84 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00731D87 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00731D8C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00731D95);  // 00731D90 call 0x0011EB50
    Push(c, 0x81D844u);  // 00731D95 push 0x81D844
    c.ecx = c.esp + 0x6Cu;  // 00731D9A lea ecx, [esp+0x6C]
    W32(c.esp + 0x60u, 0x8u);  // 00731D9E mov dword ptr [esp+0x60], 0x08
    CallAt(c, 0x0011EB50, 0x00731DAB);  // 00731DA6 call 0x0011EB50
    Push(c, c.ebp);  // 00731DAB push ebp
    Push(c, c.ebp);  // 00731DAC push ebp
    c.eax = c.esp + 0x1Cu;  // 00731DAD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00731DB1 push eax
    c.ecx = c.esp + 0x74u;  // 00731DB2 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00731DB6 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 00731DB7 mov byte ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9221CCu), 0x00731DC2);  // 00731DBC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00731DC2 add esp, 0x10
    zf = c.eax == c.esi;  // 00731DC5 cmp eax, esi
    if (zf) c.eax = c.ebp;  // 00731DC7 cmovz eax, ebp
    c.ecx = c.esp + 0x68u;  // 00731DCA lea ecx, [esp+0x68]
    W32(c.esp + 0x10u, c.eax);  // 00731DCE mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 00731DD2 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, 0x0011D640, 0x00731DDC);  // 00731DD7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00731DDC lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00731DE0 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00731DE9);  // 00731DE4 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00731DE9 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 00731DEF mov eax, [edx+0x9FC]
    c.ecx = c.esp + 0x10u;  // 00731DF5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00731DF9 push ecx
    Push(c, c.eax);  // 00731DFA push eax
    CallAt(c, R32(0x922688u), 0x00731E01);  // 00731DFB call [0x00922688]
    c.edx = R32(0x921FDCu);  // 00731E01 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 00731E07 mov eax, [edx+0x858]
    Push(c, c.eax);  // 00731E0D push eax
    c.ecx = c.esp + 0x48u;  // 00731E0E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00731E12 push ecx
    CallAt(c, R32(0x922B20u), 0x00731E19);  // 00731E13 call [0x00922B20]
    c.edx = R32(c.eax);  // 00731E19 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00731E1B mov ecx, [eax+0x04]
    LoadSS(c, 2, R32(0x83ECD8u));  // 00731E1E movss xmm2, dword ptr [0x0083ECD8]
    W32(c.esp + 0x34u, c.edx);  // 00731E26 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 00731E2A mov edx, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x34u));  // 00731E2D movss xmm3, dword ptr [esp+0x34]
    c.eax = R32(0x921FDCu);  // 00731E33 mov eax, [0x00921FDC]
    W32(c.esp + 0x38u, c.ecx);  // 00731E38 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00731E3C movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 00731E42 mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00731E46 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00731E4C addss xmm0, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00731E50 addss xmm3, xmm2
    c.ecx = c.esp + 0x28u;  // 00731E54 lea ecx, [esp+0x28]
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 00731E58 movss [esp+0x28], xmm3
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00731E5E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00731E64 movss [esp+0x30], xmm1
    c.eax = R32(c.eax + 0x858u);  // 00731E6A mov eax, [eax+0x858]
    Push(c, c.ecx);  // 00731E70 push ecx
    Push(c, c.eax);  // 00731E71 push eax
    CallAt(c, R32(0x922684u), 0x00731E78);  // 00731E72 call [0x00922684]
    Push(c, 0x40000000u);  // 00731E78 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00731E82);  // 00731E7D call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00731E82 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 00731E87 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00731E8C jz 0x00731E93
        c.esi = c.eax + 0x4u;  // 00731E8E lea esi, [eax+0x04]
        goto loc_00731E95;  // 00731E91 jmp 0x00731E95
    }
    c.esi = 0u;  // 00731E93 xor esi, esi
loc_00731E95:
    Push(c, c.ecx);  // 00731E95 push ecx
    c.eax = c.esp;  // 00731E96 mov eax, esp
    W32(c.eax, 0x3D0900u);  // 00731E98 mov dword ptr [eax], 0x3D0900
    c.eax = R32(0x921FDCu);  // 00731E9E mov eax, [0x00921FDC]
    W32(c.esp + 0x6Cu, c.esp);  // 00731EA3 mov [esp+0x6C], esp
    c.esp = c.esp - 0xCu;  // 00731EA7 sub esp, 0x0C
    c.ecx = c.esp;  // 00731EAA mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 00731EAC add eax, 0xA64
    W32(c.esp + 0x78u, c.esp);  // 00731EB1 mov [esp+0x78], esp
    Push(c, c.eax);  // 00731EB5 push eax
    W32(c.ecx, c.ebp);  // 00731EB6 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00731EB8 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 00731EBB mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00731EC3);  // 00731EBE call 0x0045C270
    c.edx = R32(c.esi);  // 00731EC3 mov edx, [esi]
    Push(c, c.ecx);  // 00731EC5 push ecx
    c.eax = c.esp;  // 00731EC6 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 00731EC8 mov [esp+0x7C], esp
    W32(c.eax, c.edx);  // 00731ECC mov [eax], edx
    CallAt(c, 0x006EDC30, 0x00731ED3);  // 00731ECE call 0x006EDC30
    c.eax = R32(0x921FDCu);  // 00731ED3 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 00731ED8 mov eax, [eax+0xA78]
    Push(c, 0x4A742400u);  // 00731EDE push 0x4A742400
    Push(c, c.eax);  // 00731EE3 push eax
    CallAt(c, R32(0x922C8Cu), 0x00731EEA);  // 00731EE4 call [0x00922C8C]
    c.eax = R32(0x921FDCu);  // 00731EEA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 00731EEF add esp, 0x1C
    if (c.eax != c.ebp) {  // 00731EF4 jz 0x00731EFB
        c.eax = c.eax + 0x4u;  // 00731EF6 add eax, 0x04
        goto loc_00731EFD;  // 00731EF9 jmp 0x00731EFD
    }
    c.eax = 0u;  // 00731EFB xor eax, eax
loc_00731EFD:
    c.esi = R32(c.eax);  // 00731EFD mov esi, [eax]
    Push(c, 0xCu);  // 00731EFF push 0x0C
    CallAt(c, R32(0x922928u), 0x00731F07);  // 00731F01 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00731F07 add esp, 0x04
    if (c.eax != c.ebp) {  // 00731F0C jz 0x00731F20
        W32(c.eax, 0x7F5BA0u);  // 00731F0E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FB710u);  // 00731F14 mov dword ptr [eax+0x04], 0x6FB710
        W32(c.eax + 0x8u, c.esi);  // 00731F1B mov [eax+0x08], esi
        goto loc_00731F22;  // 00731F1E jmp 0x00731F22
    }
    c.eax = 0u;  // 00731F20 xor eax, eax
loc_00731F22:
    Push(c, c.ebp);  // 00731F22 push ebp
    Push(c, c.eax);  // 00731F23 push eax
    Push(c, c.esi);  // 00731F24 push esi
    Push(c, c.ebp);  // 00731F25 push ebp
    Push(c, c.ebp);  // 00731F26 push ebp
    Push(c, c.ebp);  // 00731F27 push ebp
    CallAt(c, R32(0x92216Cu), 0x00731F2E);  // 00731F28 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00731F2E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00731F33 add esp, 0x18
    if (c.eax != c.ebp) {  // 00731F38 jz 0x00731F3F
        c.eax = c.eax + 0x4u;  // 00731F3A add eax, 0x04
        goto loc_00731F41;  // 00731F3D jmp 0x00731F41
    }
    c.eax = 0u;  // 00731F3F xor eax, eax
loc_00731F41:
    c.esi = R32(c.eax);  // 00731F41 mov esi, [eax]
    Push(c, 0xCu);  // 00731F43 push 0x0C
    CallAt(c, R32(0x922928u), 0x00731F4B);  // 00731F45 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00731F4B add esp, 0x04
    if (c.eax != c.ebp) {  // 00731F50 jz 0x00731F64
        W32(c.eax, 0x7F5BA0u);  // 00731F52 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EF560u);  // 00731F58 mov dword ptr [eax+0x04], 0x6EF560
        W32(c.eax + 0x8u, c.esi);  // 00731F5F mov [eax+0x08], esi
        goto loc_00731F66;  // 00731F62 jmp 0x00731F66
    }
    c.eax = 0u;  // 00731F64 xor eax, eax
loc_00731F66:
    Push(c, 0x0u);  // 00731F66 push 0x00
    Push(c, c.eax);  // 00731F68 push eax
    Push(c, c.esi);  // 00731F69 push esi
    Push(c, 0x0u);  // 00731F6A push 0x00
    Push(c, 0x0u);  // 00731F6C push 0x00
    Push(c, 0x0u);  // 00731F6E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00731F76);  // 00731F70 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 00731F76 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00731F7C add esp, 0x18
    W8(c.ecx + 0x260u, uint8_t(0x0u));  // 00731F7F mov byte ptr [ecx+0x260], 0x00
    Push(c, 0x81D828u);  // 00731F86 push 0x81D828
    c.ecx = c.esp + 0x6Cu;  // 00731F8B lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x00731F94);  // 00731F8F call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00731F94 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 00731F9A mov eax, [edx+0x858]
    Push(c, 0x0u);  // 00731FA0 push 0x00
    Push(c, 0xCBB3B1A5u);  // 00731FA2 push 0xCBB3B1A5
    c.ecx = c.esp + 0x70u;  // 00731FA7 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00731FAB push ecx
    Push(c, c.eax);  // 00731FAC push eax
    W32(c.esp + 0x6Cu, 0xAu);  // 00731FAD mov dword ptr [esp+0x6C], 0x0A
    CallAt(c, R32(0x92220Cu), 0x00731FBB);  // 00731FB5 call [0x0092220C]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00731FBB or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00731FBE add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 00731FC1 lea ecx, [esp+0x68]
    W32(c.esp + 0x5Cu, c.ebx);  // 00731FC5 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x00731FCE);  // 00731FC9 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00731FCE mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x68u;  // 00731FD4 lea edx, [esp+0x68]
    c.ebp = 0xBCB81035u;  // 00731FD8 mov ebp, 0xBCB81035
    c.edi = 0x3B127885u;  // 00731FDD mov edi, 0x3B127885
    Push(c, c.edx);  // 00731FE2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00731FE3 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebp);  // 00731FE9 mov [esp+0x1C], ebp
    W32(c.esp + 0x6Cu, c.edi);  // 00731FED mov [esp+0x6C], edi
    CallAt(c, 0x004641E0, 0x00731FF6);  // 00731FF1 call 0x004641E0
    c.esi = c.eax;  // 00731FF6 mov esi, eax
    c.eax = c.esp + 0x18u;  // 00731FF8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00731FFC push eax
    c.ecx = c.esp + 0x6Cu;  // 00731FFD lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00732001 push ecx
    c.ecx = c.esi;  // 00732002 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00732009);  // 00732004 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00732009 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x68u);  // 0073200C mov eax, [esp+0x68]
    if (c.eax == c.ecx) {  // 00732012 jnz 0x00732033
        c.edx = c.esp + 0x24u;  // 00732014 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00732018 push edx
        c.eax = c.esp + 0x1Cu;  // 00732019 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0073201D push eax
        c.ecx = c.esi;  // 0073201E mov ecx, esi
        W32(c.esp + 0x2Cu, c.ebp);  // 00732020 mov [esp+0x2C], ebp
        W32(c.esp + 0x30u, 0x0u);  // 00732024 mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x00732031);  // 0073202C call 0x004608A0
        c.eax = R32(c.eax);  // 00732031 mov eax, [eax]
    }
    c.ecx = R32(0x921FDCu);  // 00732033 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x858u);  // 00732039 mov edx, [ecx+0x858]
    c.esi = R32(c.eax + 0xCu);  // 0073203F mov esi, [eax+0x0C]
    Push(c, c.edx);  // 00732042 push edx
    c.eax = c.esp + 0x28u;  // 00732043 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00732047 push eax
    CallAt(c, R32(0x922BA0u), 0x0073204E);  // 00732048 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0073204E mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00732050 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00732054 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 00732057 mov ecx, [0x00921FDC]
    W32(c.esp + 0x3Cu, c.edx);  // 0073205D mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00732061 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 00732064 mov [esp+0x40], eax
    c.edx = R32(c.ecx + 0x858u);  // 00732068 mov edx, [ecx+0x858]
    Push(c, c.edx);  // 0073206E push edx
    c.eax = c.esp + 0x54u;  // 0073206F lea eax, [esp+0x54]
    Push(c, c.eax);  // 00732073 push eax
    CallAt(c, R32(0x922B20u), 0x0073207A);  // 00732074 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0073207A mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0073207C mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00732080 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 00732083 mov ecx, [0x00921FDC]
    W32(c.esp + 0x50u, c.edx);  // 00732089 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0073208D mov eax, [eax+0x08]
    Push(c, c.esi);  // 00732090 push esi
    W32(c.esp + 0x58u, c.eax);  // 00732091 mov [esp+0x58], eax
    c.eax = R32(c.ecx + 0x858u);  // 00732095 mov eax, [ecx+0x858]
    c.edx = c.esp + 0x44u;  // 0073209B lea edx, [esp+0x44]
    Push(c, c.edx);  // 0073209F push edx
    c.ecx = c.esp + 0x54u;  // 007320A0 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 007320A4 push ecx
    Push(c, 0x54E3B2B6u);  // 007320A5 push 0x54E3B2B6
    Push(c, c.eax);  // 007320AA push eax
    CallAt(c, R32(0x9224C0u), 0x007320B1);  // 007320AB call [0x009224C0]
    c.edx = R32(0x921FDCu);  // 007320B1 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 007320B7 add esp, 0x24
    c.eax = 0xCBB3B1A5u;  // 007320BA mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 007320BF push eax
    Push(c, c.ecx);  // 007320C0 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 007320C1 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 007320C7 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 007320C9 mov [esp+0x70], esp
    W32(c.eax, c.ecx);  // 007320CD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007320D4);  // 007320CF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007320D4 add esp, 0x08
    Push(c, 0x81D80Cu);  // 007320D7 push 0x81D80C
    c.ecx = c.esp + 0x6Cu;  // 007320DC lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x007320E5);  // 007320E0 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 007320E5 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 007320EB mov eax, [edx+0x9FC]
    Push(c, 0x0u);  // 007320F1 push 0x00
    Push(c, 0xCBB3B1A5u);  // 007320F3 push 0xCBB3B1A5
    c.ecx = c.esp + 0x70u;  // 007320F8 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 007320FC push ecx
    Push(c, c.eax);  // 007320FD push eax
    W32(c.esp + 0x6Cu, 0xBu);  // 007320FE mov dword ptr [esp+0x6C], 0x0B
    CallAt(c, R32(0x92220Cu), 0x0073210C);  // 00732106 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073210C add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 0073210F lea ecx, [esp+0x68]
    W32(c.esp + 0x5Cu, c.ebx);  // 00732113 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0073211C);  // 00732117 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0073211C mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x68u;  // 00732122 lea edx, [esp+0x68]
    c.ebp = 0xED1F0CD3u;  // 00732126 mov ebp, 0xED1F0CD3
    Push(c, c.edx);  // 0073212B push edx
    c.ecx = c.ecx + 0x19Cu;  // 0073212C add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebp);  // 00732132 mov [esp+0x1C], ebp
    W32(c.esp + 0x6Cu, c.edi);  // 00732136 mov [esp+0x6C], edi
    CallAt(c, 0x004641E0, 0x0073213F);  // 0073213A call 0x004641E0
    c.esi = c.eax;  // 0073213F mov esi, eax
    c.eax = c.esp + 0x18u;  // 00732141 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00732145 push eax
    c.ecx = c.esp + 0x6Cu;  // 00732146 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0073214A push ecx
    c.ecx = c.esi;  // 0073214B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00732152);  // 0073214D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00732152 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x68u);  // 00732155 mov eax, [esp+0x68]
    if (c.eax == c.ecx) {  // 0073215B jnz 0x0073217C
        c.edx = c.esp + 0x24u;  // 0073215D lea edx, [esp+0x24]
        Push(c, c.edx);  // 00732161 push edx
        c.eax = c.esp + 0x1Cu;  // 00732162 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00732166 push eax
        c.ecx = c.esi;  // 00732167 mov ecx, esi
        W32(c.esp + 0x2Cu, c.ebp);  // 00732169 mov [esp+0x2C], ebp
        W32(c.esp + 0x30u, 0x0u);  // 0073216D mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x0073217A);  // 00732175 call 0x004608A0
        c.eax = R32(c.eax);  // 0073217A mov eax, [eax]
    }
    c.ecx = R32(0x921FDCu);  // 0073217C mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9FCu);  // 00732182 mov edx, [ecx+0x9FC]
    c.esi = R32(c.eax + 0xCu);  // 00732188 mov esi, [eax+0x0C]
    Push(c, c.edx);  // 0073218B push edx
    c.eax = c.esp + 0x4Cu;  // 0073218C lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00732190 push eax
    CallAt(c, R32(0x922BA0u), 0x00732197);  // 00732191 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00732197 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00732199 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0073219D mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 007321A0 mov ecx, [0x00921FDC]
    W32(c.esp + 0x48u, c.edx);  // 007321A6 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 007321AA mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 007321AD mov [esp+0x4C], eax
    c.edx = R32(c.ecx + 0x9FCu);  // 007321B1 mov edx, [ecx+0x9FC]
    Push(c, c.edx);  // 007321B7 push edx
    c.eax = c.esp + 0x30u;  // 007321B8 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007321BC push eax
    CallAt(c, R32(0x922B20u), 0x007321C3);  // 007321BD call [0x00922B20]
    c.ecx = R32(c.eax);  // 007321C3 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 007321C5 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 007321C9 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 007321CC mov ecx, [0x00921FDC]
    W32(c.esp + 0x44u, c.edx);  // 007321D2 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 007321D6 mov eax, [eax+0x08]
    Push(c, c.esi);  // 007321D9 push esi
    W32(c.esp + 0x4Cu, c.eax);  // 007321DA mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x9FCu);  // 007321DE mov eax, [ecx+0x9FC]
    c.edx = c.esp + 0x50u;  // 007321E4 lea edx, [esp+0x50]
    Push(c, c.edx);  // 007321E8 push edx
    c.ecx = c.esp + 0x48u;  // 007321E9 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 007321ED push ecx
    Push(c, 0x54E3B2B6u);  // 007321EE push 0x54E3B2B6
    Push(c, c.eax);  // 007321F3 push eax
    CallAt(c, R32(0x9224C0u), 0x007321FA);  // 007321F4 call [0x009224C0]
    c.edx = R32(0x921FDCu);  // 007321FA mov edx, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 00732200 add esp, 0x24
    c.eax = 0xCBB3B1A5u;  // 00732203 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 00732208 push eax
    Push(c, c.ecx);  // 00732209 push ecx
    c.ecx = R32(c.edx + 0x9FCu);  // 0073220A mov ecx, [edx+0x9FC]
    c.eax = c.esp;  // 00732210 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 00732212 mov [esp+0x70], esp
    W32(c.eax, c.ecx);  // 00732216 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073221D);  // 00732218 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0073221D add esp, 0x08
    Push(c, 0x81D7F0u);  // 00732220 push 0x81D7F0
    c.ecx = c.esp + 0x6Cu;  // 00732225 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x0073222E);  // 00732229 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0073222E mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00732234 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 0073223A push 0x00
    Push(c, 0xCBB3B1A5u);  // 0073223C push 0xCBB3B1A5
    c.ecx = c.esp + 0x70u;  // 00732241 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00732245 push ecx
    Push(c, c.eax);  // 00732246 push eax
    W32(c.esp + 0x6Cu, 0xCu);  // 00732247 mov dword ptr [esp+0x6C], 0x0C
    CallAt(c, R32(0x92220Cu), 0x00732255);  // 0073224F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00732255 add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 00732258 lea ecx, [esp+0x68]
    W32(c.esp + 0x5Cu, c.ebx);  // 0073225C mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x00732265);  // 00732260 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00732265 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x68u;  // 0073226B lea edx, [esp+0x68]
    c.ebp = 0x6ADB1EDDu;  // 0073226F mov ebp, 0x6ADB1EDD
    Push(c, c.edx);  // 00732274 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00732275 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebp);  // 0073227B mov [esp+0x1C], ebp
    W32(c.esp + 0x6Cu, c.edi);  // 0073227F mov [esp+0x6C], edi
    CallAt(c, 0x004641E0, 0x00732288);  // 00732283 call 0x004641E0
    c.esi = c.eax;  // 00732288 mov esi, eax
    c.eax = c.esp + 0x18u;  // 0073228A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0073228E push eax
    c.ecx = c.esp + 0x6Cu;  // 0073228F lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00732293 push ecx
    c.ecx = c.esi;  // 00732294 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0073229B);  // 00732296 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0073229B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x68u);  // 0073229E mov ecx, [esp+0x68]
    if (c.ecx == c.eax) {  // 007322A4 jnz 0x007322C5
        c.edx = c.esp + 0x24u;  // 007322A6 lea edx, [esp+0x24]
        Push(c, c.edx);  // 007322AA push edx
        c.eax = c.esp + 0x1Cu;  // 007322AB lea eax, [esp+0x1C]
        Push(c, c.eax);  // 007322AF push eax
        c.ecx = c.esi;  // 007322B0 mov ecx, esi
        W32(c.esp + 0x2Cu, c.ebp);  // 007322B2 mov [esp+0x2C], ebp
        W32(c.esp + 0x30u, 0x0u);  // 007322B6 mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x007322C3);  // 007322BE call 0x004608A0
        c.ecx = R32(c.eax);  // 007322C3 mov ecx, [eax]
    }
    c.esi = R32(c.ecx + 0xCu);  // 007322C5 mov esi, [ecx+0x0C]
    c.ecx = R32(0x921FDCu);  // 007322C8 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 007322CE mov edx, [ecx+0xA78]
    Push(c, c.edx);  // 007322D4 push edx
    c.eax = c.esp + 0x4Cu;  // 007322D5 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 007322D9 push eax
    CallAt(c, R32(0x922BA0u), 0x007322E0);  // 007322DA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 007322E0 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 007322E2 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 007322E6 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 007322E9 mov ecx, [0x00921FDC]
    W32(c.esp + 0x48u, c.edx);  // 007322EF mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 007322F3 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 007322F6 mov [esp+0x4C], eax
    c.edx = R32(c.ecx + 0xA78u);  // 007322FA mov edx, [ecx+0xA78]
    Push(c, c.edx);  // 00732300 push edx
    c.eax = c.esp + 0x30u;  // 00732301 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00732305 push eax
    CallAt(c, R32(0x922B20u), 0x0073230C);  // 00732306 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0073230C mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0073230E mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00732312 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 00732315 mov ecx, [0x00921FDC]
    W32(c.esp + 0x44u, c.edx);  // 0073231B mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0073231F mov eax, [eax+0x08]
    Push(c, c.esi);  // 00732322 push esi
    W32(c.esp + 0x4Cu, c.eax);  // 00732323 mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0xA78u);  // 00732327 mov eax, [ecx+0xA78]
    c.edx = c.esp + 0x50u;  // 0073232D lea edx, [esp+0x50]
    Push(c, c.edx);  // 00732331 push edx
    c.ecx = c.esp + 0x48u;  // 00732332 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00732336 push ecx
    Push(c, 0x54E3B2B6u);  // 00732337 push 0x54E3B2B6
    Push(c, c.eax);  // 0073233C push eax
    CallAt(c, R32(0x9224C0u), 0x00732343);  // 0073233D call [0x009224C0]
    c.edx = R32(0x921FDCu);  // 00732343 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 00732349 add esp, 0x24
    c.eax = 0xCBB3B1A5u;  // 0073234C mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 00732351 push eax
    Push(c, c.ecx);  // 00732352 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 00732353 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 00732359 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 0073235B mov [esp+0x70], esp
    W32(c.eax, c.ecx);  // 0073235F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00732366);  // 00732361 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 00732366 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0073236B add esp, 0x08
    if (c.eax != 0) {  // 00732370 jz 0x00732377
        c.esi = c.eax + 0x4u;  // 00732372 lea esi, [eax+0x04]
        goto loc_00732379;  // 00732375 jmp 0x00732379
    }
    c.esi = 0u;  // 00732377 xor esi, esi
loc_00732379:
    Push(c, 0x81CF38u);  // 00732379 push 0x81CF38
    c.ecx = c.esp + 0x6Cu;  // 0073237E lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x00732387);  // 00732382 call 0x0011EB50
    c.edx = R32(c.esi);  // 00732387 mov edx, [esi]
    Push(c, c.eax);  // 00732389 push eax
    Push(c, c.ecx);  // 0073238A push ecx
    c.eax = c.esp;  // 0073238B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0073238D mov [esp+0x2C], esp
    Push(c, 0x6F3110u);  // 00732391 push 0x6F3110
    Push(c, 0x0u);  // 00732396 push 0x00
    Push(c, 0x0u);  // 00732398 push 0x00
    Push(c, 0x0u);  // 0073239A push 0x00
    Push(c, 0x0u);  // 0073239C push 0x00
    W32(c.esp + 0x78u, 0xDu);  // 0073239E mov dword ptr [esp+0x78], 0x0D
    W32(c.eax, c.edx);  // 007323A6 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x007323AD);  // 007323A8 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 007323AD add esp, 0x1C
    c.ecx = c.esp + 0x68u;  // 007323B0 lea ecx, [esp+0x68]
    W32(c.esp + 0x5Cu, c.ebx);  // 007323B4 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x007323BD);  // 007323B8 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 007323BD mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 007323C4 jz 0x007323CB
        c.eax = c.eax + 0x4u;  // 007323C6 add eax, 0x04
        goto loc_007323CD;  // 007323C9 jmp 0x007323CD
    }
    c.eax = 0u;  // 007323CB xor eax, eax
loc_007323CD:
    c.esi = R32(c.eax);  // 007323CD mov esi, [eax]
    Push(c, 0xCu);  // 007323CF push 0x0C
    CallAt(c, R32(0x922928u), 0x007323D7);  // 007323D1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007323D7 add esp, 0x04
    if (c.eax != 0) {  // 007323DC jz 0x007323F0
        W32(c.eax, 0x7F5BA0u);  // 007323DE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FAB50u);  // 007323E4 mov dword ptr [eax+0x04], 0x6FAB50
        W32(c.eax + 0x8u, c.esi);  // 007323EB mov [eax+0x08], esi
        goto loc_007323F2;  // 007323EE jmp 0x007323F2
    }
    c.eax = 0u;  // 007323F0 xor eax, eax
loc_007323F2:
    Push(c, 0x0u);  // 007323F2 push 0x00
    Push(c, c.eax);  // 007323F4 push eax
    Push(c, c.esi);  // 007323F5 push esi
    Push(c, 0x0u);  // 007323F6 push 0x00
    Push(c, 0x0u);  // 007323F8 push 0x00
    Push(c, 0x0u);  // 007323FA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00732402);  // 007323FC call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00732402 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 00732407 mov esi, [eax+0xA78]
    c.ecx = c.esp + 0x80u;  // 0073240D lea ecx, [esp+0x80]
    Push(c, 0x81D7D4u);  // 00732414 push 0x81D7D4
    Push(c, c.ecx);  // 00732419 push ecx
    CallAt(c, 0x0011D890, 0x0073241F);  // 0073241A call 0x0011D890
    Push(c, 0x10u);  // 0073241F push 0x10
    c.edi = c.eax;  // 00732421 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00732429);  // 00732423 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00732429 add esp, 0x24
    if (c.eax != 0) {  // 0073242E jz 0x00732447
        W32(c.eax, 0x7F4B00u);  // 00732430 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x6EE910u);  // 00732436 mov dword ptr [eax+0x04], 0x6EE910
        W32(c.eax + 0x8u, c.esi);  // 0073243D mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00732440 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00732442 mov [eax+0x0C], edx
        goto loc_00732449;  // 00732445 jmp 0x00732449
    }
    c.eax = 0u;  // 00732447 xor eax, eax
loc_00732449:
    Push(c, 0x0u);  // 00732449 push 0x00
    Push(c, c.eax);  // 0073244B push eax
    Push(c, c.esi);  // 0073244C push esi
    Push(c, 0x0u);  // 0073244D push 0x00
    Push(c, 0x0u);  // 0073244F push 0x00
    Push(c, 0x0u);  // 00732451 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00732459);  // 00732453 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00732459 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0073245E add esp, 0x18
    if (c.eax != 0) {  // 00732463 jz 0x0073246A
        c.eax = c.eax + 0x4u;  // 00732465 add eax, 0x04
        goto loc_0073246C;  // 00732468 jmp 0x0073246C
    }
    c.eax = 0u;  // 0073246A xor eax, eax
loc_0073246C:
    c.esi = R32(c.eax);  // 0073246C mov esi, [eax]
    Push(c, 0x14u);  // 0073246E push 0x14
    CallAt(c, R32(0x922928u), 0x00732476);  // 00732470 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00732476 add esp, 0x04
    if (c.eax != 0) {  // 0073247B jz 0x0073249C
        W32(c.eax, 0x8023C8u);  // 0073247D mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 00732483 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 0073248A mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0073248D mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00732493 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00732496 mov byte ptr [eax+0x10], 0x00
        goto loc_0073249E;  // 0073249A jmp 0x0073249E
    }
    c.eax = 0u;  // 0073249C xor eax, eax
loc_0073249E:
    Push(c, 0x0u);  // 0073249E push 0x00
    Push(c, c.eax);  // 007324A0 push eax
    Push(c, c.esi);  // 007324A1 push esi
    Push(c, 0x0u);  // 007324A2 push 0x00
    Push(c, 0x0u);  // 007324A4 push 0x00
    Push(c, 0x0u);  // 007324A6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007324AE);  // 007324A8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007324AE add esp, 0x18
    Push(c, 0x82DDA8u);  // 007324B1 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 007324B6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007324BF);  // 007324BA call 0x0011EB50
    c.ebx = 0xEu;  // 007324BF mov ebx, 0x0E
    Push(c, 0x81D7C4u);  // 007324C4 push 0x81D7C4
    c.ecx = c.esp + 0x6Cu;  // 007324C9 lea ecx, [esp+0x6C]
    W32(c.esp + 0x60u, c.ebx);  // 007324CD mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x007324D6);  // 007324D1 call 0x0011EB50
    Push(c, 0x0u);  // 007324D6 push 0x00
    Push(c, 0x0u);  // 007324D8 push 0x00
    c.edx = c.esp + 0x1Cu;  // 007324DA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007324DE push edx
    c.eax = c.esp + 0x74u;  // 007324DF lea eax, [esp+0x74]
    Push(c, c.eax);  // 007324E3 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xFu));  // 007324E4 mov byte ptr [esp+0x6C], 0x0F
    CallAt(c, R32(0x9221CCu), 0x007324EF);  // 007324E9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007324EF add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 007324F5 mov [esp+0x18], eax
    if (ua == ub) {  // 007324F9 jnz 0x00732503
        W32(c.esp + 0x18u, 0x0u);  // 007324FB mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = c.esp + 0x68u;  // 00732503 lea ecx, [esp+0x68]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00732507 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00732510);  // 0073250B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00732510 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00732514 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00732521);  // 0073251C call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00732521 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00732528 jz 0x0073252F
        c.ecx = c.eax + 0x4u;  // 0073252A lea ecx, [eax+0x04]
        goto loc_00732531;  // 0073252D jmp 0x00732531
    }
    c.ecx = 0u;  // 0073252F xor ecx, ecx
loc_00732531:
    c.edx = c.esp + 0x18u;  // 00732531 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00732535 push edx
    Push(c, 0x921FFCu);  // 00732536 push 0x921FFC
    c.eax = c.eax + 0xA64u;  // 0073253B add eax, 0xA64
    Push(c, c.eax);  // 00732540 push eax
    Push(c, c.ecx);  // 00732541 push ecx
    c.ecx = R32(c.ecx);  // 00732542 mov ecx, [ecx]
    c.eax = c.esp;  // 00732544 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00732546 mov [esp+0x78], esp
    Push(c, 0x6EB2C0u);  // 0073254A push 0x6EB2C0
    Push(c, 0x0u);  // 0073254F push 0x00
    Push(c, 0x0u);  // 00732551 push 0x00
    Push(c, 0x0u);  // 00732553 push 0x00
    Push(c, 0x0u);  // 00732555 push 0x00
    W32(c.eax, c.ecx);  // 00732557 mov [eax], ecx
    CallAt(c, 0x0073BEF0, 0x0073255E);  // 00732559 call 0x0073BEF0
    c.eax = R32(0x921FDCu);  // 0073255E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 00732563 add esp, 0x24
    if (c.eax != 0) {  // 00732568 jz 0x0073256F
        c.ecx = c.eax + 0x4u;  // 0073256A lea ecx, [eax+0x04]
        goto loc_00732571;  // 0073256D jmp 0x00732571
    }
    c.ecx = 0u;  // 0073256F xor ecx, ecx
loc_00732571:
    c.edx = R32(c.ecx);  // 00732571 mov edx, [ecx]
    c.eax = c.eax + 0xA64u;  // 00732573 add eax, 0xA64
    Push(c, c.eax);  // 00732578 push eax
    Push(c, c.ecx);  // 00732579 push ecx
    c.eax = c.esp;  // 0073257A mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 0073257C mov [esp+0x70], esp
    Push(c, 0x6ECF70u);  // 00732580 push 0x6ECF70
    Push(c, 0x0u);  // 00732585 push 0x00
    Push(c, 0x0u);  // 00732587 push 0x00
    Push(c, 0x0u);  // 00732589 push 0x00
    Push(c, 0x0u);  // 0073258B push 0x00
    W32(c.eax, c.edx);  // 0073258D mov [eax], edx
    CallAt(c, 0x004B1850, 0x00732594);  // 0073258F call 0x004B1850
    c.eax = R32(0x921FDCu);  // 00732594 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 00732599 add esp, 0x1C
    if (c.eax != 0) {  // 0073259E jz 0x007325A5
        c.eax = c.eax + 0x4u;  // 007325A0 add eax, 0x04
        goto loc_007325A7;  // 007325A3 jmp 0x007325A7
    }
    c.eax = 0u;  // 007325A5 xor eax, eax
loc_007325A7:
    c.esi = R32(c.eax);  // 007325A7 mov esi, [eax]
    Push(c, 0xCu);  // 007325A9 push 0x0C
    CallAt(c, R32(0x922928u), 0x007325B1);  // 007325AB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007325B1 add esp, 0x04
    if (c.eax != 0) {  // 007325B6 jz 0x007325CA
        W32(c.eax, 0x7F5BA0u);  // 007325B8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x731400u);  // 007325BE mov dword ptr [eax+0x04], 0x731400
        W32(c.eax + 0x8u, c.esi);  // 007325C5 mov [eax+0x08], esi
        goto loc_007325CC;  // 007325C8 jmp 0x007325CC
    }
    c.eax = 0u;  // 007325CA xor eax, eax
loc_007325CC:
    Push(c, 0x0u);  // 007325CC push 0x00
    Push(c, c.eax);  // 007325CE push eax
    Push(c, c.esi);  // 007325CF push esi
    Push(c, 0x0u);  // 007325D0 push 0x00
    Push(c, 0x0u);  // 007325D2 push 0x00
    Push(c, 0x0u);  // 007325D4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007325DC);  // 007325D6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x6Cu);  // 007325DC mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 007325E0 add esp, 0x18
    c.edi = Pop(c);  // 007325E3 pop edi
    c.esi = Pop(c);  // 007325E4 pop esi
    c.ebp = Pop(c);  // 007325E5 pop ebp
    W32(c.fs_base, c.ecx);  // 007325E6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007325ED pop ebx
    c.esp = c.esp + 0x50u;  // 007325EE add esp, 0x50
    return Ret(c);  // 007325F1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007073E0) { decomp::BroLvl_mons1_SetupJeepDrones(ctx); }
DECOMP_FUNC(00711569) { decomp::BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_tag_passenger(ctx); }
DECOMP_FUNC(00713110) { decomp::BroLvl_mons1_EndOnString_EndOn_jeep_crash(ctx); }
DECOMP_FUNC(007251C0) { decomp::BroLvl_mons1_Event11Alley1(ctx); }
DECOMP_FUNC(0072A020) { decomp::BroLvl_mons1_Event6Briefing(ctx); }
DECOMP_FUNC(007318A0) { decomp::BroLvl_mons1_JeepCrashSquadSpots(ctx); }
