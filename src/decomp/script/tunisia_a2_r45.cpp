// script / TUNISIA mission section, agent 2 round 45: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_tunisia_EndOn_GetEntArray_event2_spawntrigger (004CFE20): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("event2_spawntrigger"), Scr_WaitTill, Scr_HashName ("start_event_2"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("event2_panzerschreck_1"), the script interface's GScr_GetEntArray ("event2_rifle_1"), the script interface's GScr_GetEntArray ("event2_damagetrigger1"), the script interface's GScr_GetEntArray ("event2_panzerschreck_2"), the script interface's GScr_GetEntArray ("event2_rifle_2"), the script interface's GScr_GetEntArray ("event2_damagetrigger2"), the script interface's GScr_GetEntArray ("event2_panzerschreck_3"), the script interface's GScr_GetEntArray ("event2_rifle_3"), the script interface's GScr_GetEntArray ("event2_damagetrigger3"), the script interface's GScr_ForceSpawn (2 times), the script interface's ScrActor_SetInt_1328, the script interface's GScr_ForceSpawn (2 times), the script interface's ScrActor_SetInt_1328, the script interface's GScr_ForceSpawn (2 times), the script interface's ScrActor_SetInt_1328, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetTargetname ("event2_panzerschreck_guy1"), the script interface's ScrEnt_SetTargetname ("event2_panzerschreck_guy2"), the script interface's ScrEnt_SetTargetname ("event2_panzerschreck_guy3"), the script interface's ScrEnt_SetTargetname ("event2_rifle_guy1"), the script interface's ScrEnt_SetTargetname ("event2_rifle_guy2"), the script interface's ScrEnt_SetTargetname ("event2_rifle_guy3"), DynArray_Resize (2 times), Scr_StartThread_ent_ptrvec_ORAN, DynArray_Resize (2 times), Scr_StartThread_ent_ptrvec_ORAN, DynArray_Resize (2 times), Scr_StartThread_ent_ptrvec_ORAN, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("event2_roofguy_spawner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_roofguy"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event2_wallguy_spawner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_wallguy"), the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetVehicleNode ("targetname", "event2_m13_1_node"), the script interface's GScr_GetVehicleNode ("targetname", "event2_m13_2_node"), the script interface's ScrVehNode_GetOrigin ("m1340", "event2_m13_1", "v_m13"), the script interface's GScr_SpawnVehicle, DynArray_Resize, the script interface's ScrVehNode_GetOrigin ("m1340", "event2_m13_2", "v_m13"), the script interface's GScr_SpawnVehicle, DynArray_Resize (2 times), the script interface's ScrEnt_SetHealth, DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize, BroScr_VehicleInit_PanzerIV_2, DynArray_Resize, BroScr_VehicleInit_PanzerIV_2, DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, Scr_HashName ("tunisia_utility::CommendPlayer"), the script interface's GScr_SetEntVar, DynArray_Resize, Scr_HashName ("tunisia_utility::CommendPlayer"), the script interface's GScr_SetEntVar, the script interface's GScr_GetEntArray ("event2_m13_1_trigger"), Scr_WaitTill, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrField_Default_9A652FCD, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event2_mg42_spawner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_mg42_guy"), the script interface's ScrActor_SetFloat_130c, the script interface's GScr_GetEntArray ("event2_mg42_friend_spawner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_mg42_friend"), the script interface's ScrActor_SetInt_1328, the script interface's GScr_GetEntArray ("event2_stairsguy_spawner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_stairsguy"), the script interface's ScrActor_SetInt_1328, the script interface's ScrIface_Alloc, a tail jump to 0x4D0ECB, the script interface's Scr_CreateThread, Scr_Wait, a tail jump to 0x4D0F10, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrIface_Alloc, a tail jump to 0x4D0FCB, the script interface's Scr_CreateThread, DynArray_Resize, ScrField_script_accuracy, DynArray_Resize, the script interface's ScrIface_Alloc, a tail jump to 0x4D1070, the script interface's Scr_CreateThread, a tail jump to 0x4D10BD, the script interface's Scr_QueueNotify, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, a tail jump to 0x4D11A7, Scr_WaitTill, the script interface's ScrIface_Alloc, a tail jump to 0x4D11EC, the script interface's Scr_CreateThread, ScrField_script_accuracy, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, a tail jump to 0x4D12AD, the script interface's Scr_CreateThread, Scr_Free (3 times) (notify hashes 0xFFFFFFFF, 0x4CE6BD5B, 0x6A5EB257, 0xE405BF7F, 0x42000000, 0x40000000, 0xE1DF2BE9, 0xEFB05F93); sets to 1 the byte +0x848 of an object it holds (the level object for a notify); threads of BroLvl_tunisia_Event2RoofguyTraverse, BroLvl_tunisia_Event2FriendlyStart, BroLvl_tunisia_TurretThink; in an SEH frame, its script strings released
void BroLvl_tunisia_EndOn_GetEntArray_event2_spawntrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004CFE20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004CFE26 push 0xFFFFFFFF
    Push(c, 0x3450A4u);  // 004CFE28 push 0x3450A4
    Push(c, c.eax);  // 004CFE2D push eax
    c.eax = R32(0x921D6Cu);  // 004CFE2E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004CFE33 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 004CFE3A sub esp, 0x74
    ua = c.eax;
    Push(c, c.ebx);  // 004CFE3F push ebx
    Push(c, c.ebp);  // 004CFE40 push ebp
    Push(c, c.esi);  // 004CFE41 push esi
    Push(c, c.edi);  // 004CFE42 push edi
    if (ua != 0) {  // 004CFE43 jz 0x004CFE4A
        c.eax = c.eax + 0x4u;  // 004CFE45 add eax, 0x04
        goto loc_004CFE4C;  // 004CFE48 jmp 0x004CFE4C
    }
    c.eax = 0u;  // 004CFE4A xor eax, eax
loc_004CFE4C:
    c.eax = R32(c.eax);  // 004CFE4C mov eax, [eax]
    Push(c, 0x4CE6BD5Bu);  // 004CFE4E push 0x4CE6BD5B
    Push(c, c.eax);  // 004CFE53 push eax
    CallAt(c, R32(0x922188u), 0x004CFE5A);  // 004CFE54 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004CFE5A add esp, 0x08
    Push(c, 0x7FEE08u);  // 004CFE5D push 0x7FEE08
    c.ecx = c.esp + 0x1Cu;  // 004CFE62 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004CFE6B);  // 004CFE66 call 0x0011EB50
    Push(c, 0x0u);  // 004CFE6B push 0x00
    Push(c, 0x0u);  // 004CFE6D push 0x00
    Push(c, 0x0u);  // 004CFE6F push 0x00
    c.eax = c.esp + 0x24u;  // 004CFE71 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004CFE75 push 0xD786B4C
    Push(c, c.eax);  // 004CFE7A push eax
    W32(c.esp + 0xA0u, 0x0u);  // 004CFE7B mov dword ptr [esp+0xA0], 0x00
    CallAt(c, R32(0x9221C4u), 0x004CFE8C);  // 004CFE86 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CFE8C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004CFE8F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004CFE93 mov esi, eax
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004CFE95 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CFEA5);  // 004CFEA0 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 004CFEA5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004CFEAA push eax
    Push(c, c.ecx);  // 004CFEAB push ecx
    c.eax = c.esp;  // 004CFEAC mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004CFEAE mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 004CFEB2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004CFEB9);  // 004CFEB4 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004CFEB9 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004CFEBE add esp, 0x08
    if (c.eax != 0) {  // 004CFEC3 jz 0x004CFECA
        c.esi = c.eax + 0x4u;  // 004CFEC5 lea esi, [eax+0x04]
        goto loc_004CFECC;  // 004CFEC8 jmp 0x004CFECC
    }
    c.esi = 0u;  // 004CFECA xor esi, esi
loc_004CFECC:
    c.ecx = c.esp + 0x38u;  // 004CFECC lea ecx, [esp+0x38]
    Push(c, 0x7FEDF8u);  // 004CFED0 push 0x7FEDF8
    Push(c, c.ecx);  // 004CFED5 push ecx
    CallAt(c, 0x0011D890, 0x004CFEDB);  // 004CFED6 call 0x0011D890
    c.eax = R32(c.eax);  // 004CFEDB mov eax, [eax]
    c.ecx = R32(c.esi);  // 004CFEDD mov ecx, [esi]
    Push(c, c.eax);  // 004CFEDF push eax
    Push(c, c.ecx);  // 004CFEE0 push ecx
    CallAt(c, R32(0x9221A4u), 0x004CFEE7);  // 004CFEE1 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004CFEE7 add esp, 0x10
    Push(c, 0x7FEDE0u);  // 004CFEEA push 0x7FEDE0
    c.ecx = c.esp + 0x1Cu;  // 004CFEEF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004CFEF8);  // 004CFEF3 call 0x0011EB50
    Push(c, 0x0u);  // 004CFEF8 push 0x00
    Push(c, 0x0u);  // 004CFEFA push 0x00
    Push(c, 0x0u);  // 004CFEFC push 0x00
    c.edx = c.esp + 0x24u;  // 004CFEFE lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004CFF02 push 0xD786B4C
    Push(c, c.edx);  // 004CFF07 push edx
    W32(c.esp + 0xA0u, 0x1u);  // 004CFF08 mov dword ptr [esp+0xA0], 0x01
    CallAt(c, R32(0x9221C4u), 0x004CFF19);  // 004CFF13 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004CFF19 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004CFF1C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004CFF1F lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 004CFF23 mov ebx, eax
    W32(c.esp + 0x8Cu, c.edi);  // 004CFF25 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004CFF31);  // 004CFF2C call 0x0011D640
    Push(c, 0x7FEDD0u);  // 004CFF31 push 0x7FEDD0
    c.ecx = c.esp + 0x1Cu;  // 004CFF36 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004CFF3F);  // 004CFF3A call 0x0011EB50
    Push(c, 0x0u);  // 004CFF3F push 0x00
    Push(c, 0x0u);  // 004CFF41 push 0x00
    Push(c, 0x0u);  // 004CFF43 push 0x00
    c.eax = c.esp + 0x24u;  // 004CFF45 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004CFF49 push 0xD786B4C
    Push(c, c.eax);  // 004CFF4E push eax
    W32(c.esp + 0xA0u, 0x2u);  // 004CFF4F mov dword ptr [esp+0xA0], 0x02
    CallAt(c, R32(0x9221C4u), 0x004CFF60);  // 004CFF5A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CFF60 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004CFF63 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004CFF67 mov esi, eax
    W32(c.esp + 0x8Cu, c.edi);  // 004CFF69 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004CFF75);  // 004CFF70 call 0x0011D640
    Push(c, 0x7FEDB8u);  // 004CFF75 push 0x7FEDB8
    c.ecx = c.esp + 0x1Cu;  // 004CFF7A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004CFF83);  // 004CFF7E call 0x0011EB50
    Push(c, 0x0u);  // 004CFF83 push 0x00
    Push(c, 0x0u);  // 004CFF85 push 0x00
    Push(c, 0x0u);  // 004CFF87 push 0x00
    c.ecx = c.esp + 0x24u;  // 004CFF89 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004CFF8D push 0xD786B4C
    Push(c, c.ecx);  // 004CFF92 push ecx
    W32(c.esp + 0xA0u, 0x3u);  // 004CFF93 mov dword ptr [esp+0xA0], 0x03
    CallAt(c, R32(0x9221C4u), 0x004CFFA4);  // 004CFF9E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CFFA4 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004CFFA7 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.eax);  // 004CFFAB mov [esp+0x30], eax
    W32(c.esp + 0x8Cu, c.edi);  // 004CFFAF mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004CFFBB);  // 004CFFB6 call 0x0011D640
    Push(c, 0x7FEDA0u);  // 004CFFBB push 0x7FEDA0
    c.ecx = c.esp + 0x1Cu;  // 004CFFC0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004CFFC9);  // 004CFFC4 call 0x0011EB50
    Push(c, 0x0u);  // 004CFFC9 push 0x00
    Push(c, 0x0u);  // 004CFFCB push 0x00
    Push(c, 0x0u);  // 004CFFCD push 0x00
    c.edx = c.esp + 0x24u;  // 004CFFCF lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004CFFD3 push 0xD786B4C
    Push(c, c.edx);  // 004CFFD8 push edx
    W32(c.esp + 0xA0u, 0x4u);  // 004CFFD9 mov dword ptr [esp+0xA0], 0x04
    CallAt(c, R32(0x9221C4u), 0x004CFFEA);  // 004CFFE4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CFFEA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004CFFED lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 004CFFF1 mov [esp+0x20], eax
    W32(c.esp + 0x8Cu, c.edi);  // 004CFFF5 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004D0001);  // 004CFFFC call 0x0011D640
    Push(c, 0x7FED90u);  // 004D0001 push 0x7FED90
    c.ecx = c.esp + 0x1Cu;  // 004D0006 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D000F);  // 004D000A call 0x0011EB50
    Push(c, 0x0u);  // 004D000F push 0x00
    Push(c, 0x0u);  // 004D0011 push 0x00
    Push(c, 0x0u);  // 004D0013 push 0x00
    c.eax = c.esp + 0x24u;  // 004D0015 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D0019 push 0xD786B4C
    Push(c, c.eax);  // 004D001E push eax
    W32(c.esp + 0xA0u, 0x5u);  // 004D001F mov dword ptr [esp+0xA0], 0x05
    CallAt(c, R32(0x9221C4u), 0x004D0030);  // 004D002A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D0030 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D0033 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 004D0037 mov [esp+0x24], eax
    W32(c.esp + 0x8Cu, c.edi);  // 004D003B mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004D0047);  // 004D0042 call 0x0011D640
    Push(c, 0x7FED78u);  // 004D0047 push 0x7FED78
    c.ecx = c.esp + 0x1Cu;  // 004D004C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D0055);  // 004D0050 call 0x0011EB50
    Push(c, 0x0u);  // 004D0055 push 0x00
    Push(c, 0x0u);  // 004D0057 push 0x00
    Push(c, 0x0u);  // 004D0059 push 0x00
    c.ecx = c.esp + 0x24u;  // 004D005B lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D005F push 0xD786B4C
    Push(c, c.ecx);  // 004D0064 push ecx
    W32(c.esp + 0xA0u, 0x6u);  // 004D0065 mov dword ptr [esp+0xA0], 0x06
    CallAt(c, R32(0x9221C4u), 0x004D0076);  // 004D0070 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D0076 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D0079 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.eax);  // 004D007D mov [esp+0x34], eax
    W32(c.esp + 0x8Cu, c.edi);  // 004D0081 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004D008D);  // 004D0088 call 0x0011D640
    Push(c, 0x7FED60u);  // 004D008D push 0x7FED60
    c.ecx = c.esp + 0x1Cu;  // 004D0092 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D009B);  // 004D0096 call 0x0011EB50
    Push(c, 0x0u);  // 004D009B push 0x00
    Push(c, 0x0u);  // 004D009D push 0x00
    Push(c, 0x0u);  // 004D009F push 0x00
    c.edx = c.esp + 0x24u;  // 004D00A1 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D00A5 push 0xD786B4C
    Push(c, c.edx);  // 004D00AA push edx
    W32(c.esp + 0xA0u, 0x7u);  // 004D00AB mov dword ptr [esp+0xA0], 0x07
    CallAt(c, R32(0x9221C4u), 0x004D00BC);  // 004D00B6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D00BC add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D00BF lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.eax);  // 004D00C3 mov [esp+0x28], eax
    W32(c.esp + 0x8Cu, c.edi);  // 004D00C7 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004D00D3);  // 004D00CE call 0x0011D640
    Push(c, 0x7FED50u);  // 004D00D3 push 0x7FED50
    c.ecx = c.esp + 0x1Cu;  // 004D00D8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D00E1);  // 004D00DC call 0x0011EB50
    Push(c, 0x0u);  // 004D00E1 push 0x00
    Push(c, 0x0u);  // 004D00E3 push 0x00
    Push(c, 0x0u);  // 004D00E5 push 0x00
    c.eax = c.esp + 0x24u;  // 004D00E7 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D00EB push 0xD786B4C
    Push(c, c.eax);  // 004D00F0 push eax
    W32(c.esp + 0xA0u, 0x8u);  // 004D00F1 mov dword ptr [esp+0xA0], 0x08
    CallAt(c, R32(0x9221C4u), 0x004D0102);  // 004D00FC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D0102 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D0105 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 004D0109 mov [esp+0x2C], eax
    W32(c.esp + 0x8Cu, c.edi);  // 004D010D mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004D0119);  // 004D0114 call 0x0011D640
    Push(c, 0x7FED38u);  // 004D0119 push 0x7FED38
    c.ecx = c.esp + 0x1Cu;  // 004D011E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D0127);  // 004D0122 call 0x0011EB50
    Push(c, 0x0u);  // 004D0127 push 0x00
    Push(c, 0x0u);  // 004D0129 push 0x00
    Push(c, 0x0u);  // 004D012B push 0x00
    c.ecx = c.esp + 0x24u;  // 004D012D lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D0131 push 0xD786B4C
    Push(c, c.ecx);  // 004D0136 push ecx
    W32(c.esp + 0xA0u, 0x9u);  // 004D0137 mov dword ptr [esp+0xA0], 0x09
    CallAt(c, R32(0x9221C4u), 0x004D0148);  // 004D0142 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D0148 add esp, 0x14
    W32(c.esp + 0x38u, c.eax);  // 004D014B mov [esp+0x38], eax
    W32(c.esp + 0x8Cu, c.edi);  // 004D014F mov [esp+0x8C], edi
    c.ecx = c.esp + 0x18u;  // 004D0156 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x004D015F);  // 004D015A call 0x0011D640
    Push(c, 0x0u);  // 004D015F push 0x00
    Push(c, c.ebx);  // 004D0161 push ebx
    CallAt(c, R32(0x922520u), 0x004D0168);  // 004D0162 call [0x00922520]
    Push(c, 0x0u);  // 004D0168 push 0x00
    Push(c, c.esi);  // 004D016A push esi
    c.ebp = c.eax;  // 004D016B mov ebp, eax
    CallAt(c, R32(0x922520u), 0x004D0173);  // 004D016D call [0x00922520]
    c.edi = c.eax;  // 004D0173 mov edi, eax
    Push(c, 0x29Au);  // 004D0175 push 0x29A
    Push(c, c.edi);  // 004D017A push edi
    CallAt(c, R32(0x922D6Cu), 0x004D0181);  // 004D017B call [0x00922D6C]
    c.edx = R32(c.esp + 0x38u);  // 004D0181 mov edx, [esp+0x38]
    Push(c, 0x0u);  // 004D0185 push 0x00
    Push(c, c.edx);  // 004D0187 push edx
    CallAt(c, R32(0x922520u), 0x004D018E);  // 004D0188 call [0x00922520]
    W32(c.esp + 0x3Cu, c.eax);  // 004D018E mov [esp+0x3C], eax
    c.eax = R32(c.esp + 0x44u);  // 004D0192 mov eax, [esp+0x44]
    Push(c, 0x0u);  // 004D0196 push 0x00
    Push(c, c.eax);  // 004D0198 push eax
    CallAt(c, R32(0x922520u), 0x004D019F);  // 004D0199 call [0x00922520]
    c.ebx = c.eax;  // 004D019F mov ebx, eax
    Push(c, 0x29Au);  // 004D01A1 push 0x29A
    Push(c, c.ebx);  // 004D01A6 push ebx
    CallAt(c, R32(0x922D6Cu), 0x004D01AD);  // 004D01A7 call [0x00922D6C]
    c.ecx = R32(c.esp + 0x58u);  // 004D01AD mov ecx, [esp+0x58]
    Push(c, 0x0u);  // 004D01B1 push 0x00
    Push(c, c.ecx);  // 004D01B3 push ecx
    CallAt(c, R32(0x922520u), 0x004D01BA);  // 004D01B4 call [0x00922520]
    c.edx = R32(c.esp + 0x64u);  // 004D01BA mov edx, [esp+0x64]
    Push(c, 0x0u);  // 004D01BE push 0x00
    Push(c, c.edx);  // 004D01C0 push edx
    W32(c.esp + 0x60u, c.eax);  // 004D01C1 mov [esp+0x60], eax
    CallAt(c, R32(0x922520u), 0x004D01CB);  // 004D01C5 call [0x00922520]
    c.esp = c.esp + 0x40u;  // 004D01CB add esp, 0x40
    c.esi = c.eax;  // 004D01CE mov esi, eax
    Push(c, 0x29Au);  // 004D01D0 push 0x29A
    Push(c, c.esi);  // 004D01D5 push esi
    CallAt(c, R32(0x922D6Cu), 0x004D01DC);  // 004D01D6 call [0x00922D6C]
    c.esp = c.esp + 0x8u;  // 004D01DC add esp, 0x08
    Push(c, 0x7F6000u);  // 004D01DF push 0x7F6000
    Push(c, c.ecx);  // 004D01E4 push ecx
    c.eax = c.esp;  // 004D01E5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004D01E7 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004D01EB mov [eax], esi
    CallAt(c, 0x0011E750, 0x004D01F2);  // 004D01ED call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004D01F2 add esp, 0x08
    Push(c, 0x7FD900u);  // 004D01F5 push 0x7FD900
    c.ecx = c.esp + 0x1Cu;  // 004D01FA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D0203);  // 004D01FE call 0x0011EB50
    Push(c, c.ecx);  // 004D0203 push ecx
    c.eax = c.esp + 0x1Cu;  // 004D0204 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 004D0208 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004D020A mov [esp+0x30], esp
    Push(c, c.eax);  // 004D020E push eax
    W32(c.esp + 0x94u, 0xAu);  // 004D020F mov dword ptr [esp+0x94], 0x0A
    CallAt(c, 0x0011D5E0, 0x004D021F);  // 004D021A call 0x0011D5E0
    Push(c, c.ebp);  // 004D021F push ebp
    CallAt(c, R32(0x922B54u), 0x004D0226);  // 004D0220 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D0226 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004D0229 lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004D022D mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D023D);  // 004D0238 call 0x0011D640
    Push(c, 0x7FD8E4u);  // 004D023D push 0x7FD8E4
    c.ecx = c.esp + 0x1Cu;  // 004D0242 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D024B);  // 004D0246 call 0x0011EB50
    Push(c, c.ecx);  // 004D024B push ecx
    c.edx = c.esp + 0x1Cu;  // 004D024C lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 004D0250 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004D0252 mov [esp+0x30], esp
    Push(c, c.edx);  // 004D0256 push edx
    W32(c.esp + 0x94u, 0xBu);  // 004D0257 mov dword ptr [esp+0x94], 0x0B
    CallAt(c, 0x0011D5E0, 0x004D0267);  // 004D0262 call 0x0011D5E0
    c.eax = R32(c.esp + 0x20u);  // 004D0267 mov eax, [esp+0x20]
    Push(c, c.eax);  // 004D026B push eax
    CallAt(c, R32(0x922B54u), 0x004D0272);  // 004D026C call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D0272 add esp, 0x08
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004D0275 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 004D0280 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x004D0289);  // 004D0284 call 0x0011D640
    Push(c, 0x7FD8C8u);  // 004D0289 push 0x7FD8C8
    c.ecx = c.esp + 0x1Cu;  // 004D028E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D0297);  // 004D0292 call 0x0011EB50
    Push(c, c.ecx);  // 004D0297 push ecx
    c.edx = c.esp + 0x1Cu;  // 004D0298 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 004D029C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004D029E mov [esp+0x30], esp
    Push(c, c.edx);  // 004D02A2 push edx
    W32(c.esp + 0x94u, 0xCu);  // 004D02A3 mov dword ptr [esp+0x94], 0x0C
    CallAt(c, 0x0011D5E0, 0x004D02B3);  // 004D02AE call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 004D02B3 mov eax, [esp+0x24]
    Push(c, c.eax);  // 004D02B7 push eax
    CallAt(c, R32(0x922B54u), 0x004D02BE);  // 004D02B8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D02BE add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004D02C1 lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004D02C5 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D02D5);  // 004D02D0 call 0x0011D640
    Push(c, 0x7FD8B4u);  // 004D02D5 push 0x7FD8B4
    c.ecx = c.esp + 0x1Cu;  // 004D02DA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D02E3);  // 004D02DE call 0x0011EB50
    Push(c, c.ecx);  // 004D02E3 push ecx
    c.edx = c.esp + 0x1Cu;  // 004D02E4 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 004D02E8 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004D02EA mov [esp+0x30], esp
    Push(c, c.edx);  // 004D02EE push edx
    W32(c.esp + 0x94u, 0xDu);  // 004D02EF mov dword ptr [esp+0x94], 0x0D
    CallAt(c, 0x0011D5E0, 0x004D02FF);  // 004D02FA call 0x0011D5E0
    Push(c, c.edi);  // 004D02FF push edi
    CallAt(c, R32(0x922B54u), 0x004D0306);  // 004D0300 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D0306 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004D0309 lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004D030D mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D031D);  // 004D0318 call 0x0011D640
    Push(c, 0x7FD8A0u);  // 004D031D push 0x7FD8A0
    c.ecx = c.esp + 0x1Cu;  // 004D0322 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D032B);  // 004D0326 call 0x0011EB50
    Push(c, c.ecx);  // 004D032B push ecx
    c.eax = c.esp + 0x1Cu;  // 004D032C lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 004D0330 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004D0332 mov [esp+0x30], esp
    Push(c, c.eax);  // 004D0336 push eax
    W32(c.esp + 0x94u, 0xEu);  // 004D0337 mov dword ptr [esp+0x94], 0x0E
    CallAt(c, 0x0011D5E0, 0x004D0347);  // 004D0342 call 0x0011D5E0
    Push(c, c.ebx);  // 004D0347 push ebx
    CallAt(c, R32(0x922B54u), 0x004D034E);  // 004D0348 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D034E add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004D0351 lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004D0355 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D0365);  // 004D0360 call 0x0011D640
    Push(c, 0x7FD88Cu);  // 004D0365 push 0x7FD88C
    c.ecx = c.esp + 0x1Cu;  // 004D036A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D0373);  // 004D036E call 0x0011EB50
    Push(c, c.ecx);  // 004D0373 push ecx
    c.edx = c.esp + 0x1Cu;  // 004D0374 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 004D0378 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004D037A mov [esp+0x30], esp
    Push(c, c.edx);  // 004D037E push edx
    W32(c.esp + 0x94u, 0xFu);  // 004D037F mov dword ptr [esp+0x94], 0x0F
    CallAt(c, 0x0011D5E0, 0x004D038F);  // 004D038A call 0x0011D5E0
    Push(c, c.esi);  // 004D038F push esi
    CallAt(c, R32(0x922B54u), 0x004D0396);  // 004D0390 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D0396 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004D0399 lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004D039D mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D03AD);  // 004D03A8 call 0x0011D640
    c.eax = 0u;  // 004D03AD xor eax, eax
    W32(c.esp + 0x3Cu, c.eax);  // 004D03AF mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.eax);  // 004D03B3 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.eax);  // 004D03B7 mov [esp+0x44], eax
    Push(c, 0x4u);  // 004D03BB push 0x04
    Push(c, 0x1u);  // 004D03BD push 0x01
    c.ecx = c.esp + 0x44u;  // 004D03BF lea ecx, [esp+0x44]
    W32(c.esp + 0x94u, 0x10u);  // 004D03C3 mov dword ptr [esp+0x94], 0x10
    CallAt(c, 0x00015A90, 0x004D03D3);  // 004D03CE call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 004D03D3 mov eax, [esp+0x3C]
    W32(c.eax, c.ebp);  // 004D03D7 mov [eax], ebp
    if (R32(c.esp + 0x44u) <= 0x1u) {  // 004D03DE jnbe 0x004D03ED
        Push(c, 0x5u);  // 004D03E0 push 0x05
        Push(c, 0x2u);  // 004D03E2 push 0x02
        c.ecx = c.esp + 0x44u;  // 004D03E4 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x004D03ED);  // 004D03E8 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x3Cu);  // 004D03ED mov eax, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 004D03F1 mov edx, [esp+0x30]
    c.ecx = c.esp + 0x3Cu;  // 004D03F5 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004D03F9 push ecx
    Push(c, c.ecx);  // 004D03FA push ecx
    c.eax = c.eax + 0x4u;  // 004D03FB add eax, 0x04
    W32(c.esp + 0x34u, c.esp);  // 004D03FE mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004D0402 mov [eax], edi
    c.eax = c.esp;  // 004D0404 mov eax, esp
    Push(c, 0x4C0DA0u);  // 004D0406 push 0x4C0DA0
    c.ebp = 0u;  // 004D040B xor ebp, ebp
    Push(c, c.ebp);  // 004D040D push ebp
    Push(c, c.ebp);  // 004D040E push ebp
    Push(c, c.ebp);  // 004D040F push ebp
    Push(c, c.ebp);  // 004D0410 push ebp
    W32(c.eax, c.edx);  // 004D0411 mov [eax], edx
    CallAt(c, 0x004B1850, 0x004D0418);  // 004D0413 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 004D0418 add esp, 0x1C
    W32(c.esp + 0x54u, c.ebp);  // 004D041B mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 004D041F mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 004D0423 mov [esp+0x5C], ebp
    Push(c, 0x4u);  // 004D0427 push 0x04
    Push(c, 0x1u);  // 004D0429 push 0x01
    c.ecx = c.esp + 0x5Cu;  // 004D042B lea ecx, [esp+0x5C]
    W8(c.esp + 0x94u, uint8_t(0x11u));  // 004D042F mov byte ptr [esp+0x94], 0x11
    CallAt(c, 0x00015A90, 0x004D043C);  // 004D0437 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 004D043C mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x54u);  // 004D0440 mov eax, [esp+0x54]
    W32(c.eax, c.ecx);  // 004D0444 mov [eax], ecx
    if (R32(c.esp + 0x5Cu) <= 0x1u) {  // 004D044B jnbe 0x004D045E
        Push(c, 0x5u);  // 004D044D push 0x05
        Push(c, 0x2u);  // 004D044F push 0x02
        c.ecx = c.esp + 0x5Cu;  // 004D0451 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x004D045A);  // 004D0455 call 0x00015A90
        c.eax = R32(c.esp + 0x54u);  // 004D045A mov eax, [esp+0x54]
    }
    c.edx = c.esp + 0x54u;  // 004D045E lea edx, [esp+0x54]
    Push(c, c.edx);  // 004D0462 push edx
    Push(c, c.ecx);  // 004D0463 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 004D0464 mov ecx, [esp+0x3C]
    c.eax = c.eax + 0x4u;  // 004D0468 add eax, 0x04
    W32(c.esp + 0x38u, c.esp);  // 004D046B mov [esp+0x38], esp
    W32(c.eax, c.ebx);  // 004D046F mov [eax], ebx
    c.eax = c.esp;  // 004D0471 mov eax, esp
    Push(c, 0x4C0DA0u);  // 004D0473 push 0x4C0DA0
    Push(c, c.ebp);  // 004D0478 push ebp
    Push(c, c.ebp);  // 004D0479 push ebp
    Push(c, c.ebp);  // 004D047A push ebp
    Push(c, c.ebp);  // 004D047B push ebp
    W32(c.eax, c.ecx);  // 004D047C mov [eax], ecx
    CallAt(c, 0x004B1850, 0x004D0483);  // 004D047E call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 004D0483 add esp, 0x1C
    W32(c.esp + 0x48u, c.ebp);  // 004D0486 mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 004D048A mov [esp+0x4C], ebp
    W32(c.esp + 0x50u, c.ebp);  // 004D048E mov [esp+0x50], ebp
    Push(c, 0x4u);  // 004D0492 push 0x04
    Push(c, 0x1u);  // 004D0494 push 0x01
    c.ecx = c.esp + 0x50u;  // 004D0496 lea ecx, [esp+0x50]
    W8(c.esp + 0x94u, uint8_t(0x12u));  // 004D049A mov byte ptr [esp+0x94], 0x12
    CallAt(c, 0x00015A90, 0x004D04A7);  // 004D04A2 call 0x00015A90
    ua = R32(c.esp + 0x50u); ub = 0x1u;
    c.eax = R32(c.esp + 0x48u);  // 004D04AC mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x20u);  // 004D04B0 mov edx, [esp+0x20]
    W32(c.eax, c.edx);  // 004D04B4 mov [eax], edx
    if (ua <= ub) {  // 004D04B6 jnbe 0x004D04C9
        Push(c, 0x5u);  // 004D04B8 push 0x05
        Push(c, 0x2u);  // 004D04BA push 0x02
        c.ecx = c.esp + 0x50u;  // 004D04BC lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x004D04C5);  // 004D04C0 call 0x00015A90
        c.eax = R32(c.esp + 0x48u);  // 004D04C5 mov eax, [esp+0x48]
    }
    c.eax = c.eax + 0x4u;  // 004D04C9 add eax, 0x04
    W32(c.eax, c.esi);  // 004D04CC mov [eax], esi
    c.eax = c.esp + 0x48u;  // 004D04CE lea eax, [esp+0x48]
    Push(c, c.eax);  // 004D04D2 push eax
    Push(c, c.ecx);  // 004D04D3 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 004D04D4 mov ecx, [esp+0x40]
    c.eax = c.esp;  // 004D04D8 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D04DA mov [esp+0x3C], esp
    Push(c, 0x4C0DA0u);  // 004D04DE push 0x4C0DA0
    Push(c, c.ebp);  // 004D04E3 push ebp
    Push(c, c.ebp);  // 004D04E4 push ebp
    Push(c, c.ebp);  // 004D04E5 push ebp
    Push(c, c.ebp);  // 004D04E6 push ebp
    W32(c.eax, c.ecx);  // 004D04E7 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x004D04EE);  // 004D04E9 call 0x004B1850
    c.eax = R32(0x921D6Cu);  // 004D04EE mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004D04F3 add esp, 0x1C
    if (c.eax != c.ebp) {  // 004D04F8 jz 0x004D04FF
        c.eax = c.eax + 0x4u;  // 004D04FA add eax, 0x04
        goto loc_004D0501;  // 004D04FD jmp 0x004D0501
    }
    c.eax = 0u;  // 004D04FF xor eax, eax
loc_004D0501:
    c.eax = R32(c.eax);  // 004D0501 mov eax, [eax]
    Push(c, 0x6A5EB257u);  // 004D0503 push 0x6A5EB257
    Push(c, c.eax);  // 004D0508 push eax
    CallAt(c, R32(0x9221A4u), 0x004D050F);  // 004D0509 call [0x009221A4]
    Push(c, c.ebp);  // 004D050F push ebp
    CallAt(c, 0x0011E540, 0x004D0515);  // 004D0510 call 0x0011E540
    c.eax = R32(0x921D6Cu);  // 004D0515 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004D051A add esp, 0x0C
    if (c.eax != c.ebp) {  // 004D051F jz 0x004D0526
        c.eax = c.eax + 0x4u;  // 004D0521 add eax, 0x04
        goto loc_004D0528;  // 004D0524 jmp 0x004D0528
    }
    c.eax = 0u;  // 004D0526 xor eax, eax
loc_004D0528:
    c.eax = R32(c.eax);  // 004D0528 mov eax, [eax]
    Push(c, 0xE405BF7Fu);  // 004D052A push 0xE405BF7F
    Push(c, c.eax);  // 004D052F push eax
    CallAt(c, R32(0x9221A4u), 0x004D0536);  // 004D0530 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D0536 add esp, 0x08
    Push(c, 0x7FED20u);  // 004D0539 push 0x7FED20
    c.ecx = c.esp + 0x24u;  // 004D053E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0547);  // 004D0542 call 0x0011EB50
    Push(c, c.ebp);  // 004D0547 push ebp
    Push(c, c.ebp);  // 004D0548 push ebp
    Push(c, c.ebp);  // 004D0549 push ebp
    c.edx = c.esp + 0x2Cu;  // 004D054A lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004D054E push 0xD786B4C
    Push(c, c.edx);  // 004D0553 push edx
    W8(c.esp + 0xA0u, uint8_t(0x13u));  // 004D0554 mov byte ptr [esp+0xA0], 0x13
    CallAt(c, R32(0x9221C4u), 0x004D0562);  // 004D055C call [0x009221C4]
    Push(c, c.ebp);  // 004D0562 push ebp
    Push(c, c.eax);  // 004D0563 push eax
    CallAt(c, R32(0x922520u), 0x004D056A);  // 004D0564 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004D056A add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004D056D lea ecx, [esp+0x20]
    c.esi = c.eax;  // 004D0571 mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0573 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D0580);  // 004D057B call 0x0011D640
    Push(c, 0x7FD78Cu);  // 004D0580 push 0x7FD78C
    c.ecx = c.esp + 0x24u;  // 004D0585 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D058E);  // 004D0589 call 0x0011EB50
    Push(c, c.ecx);  // 004D058E push ecx
    c.eax = c.esp + 0x24u;  // 004D058F lea eax, [esp+0x24]
    c.ecx = c.esp;  // 004D0593 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D0595 mov [esp+0x3C], esp
    Push(c, c.eax);  // 004D0599 push eax
    W8(c.esp + 0x94u, uint8_t(0x14u));  // 004D059A mov byte ptr [esp+0x94], 0x14
    CallAt(c, 0x0011D5E0, 0x004D05A7);  // 004D05A2 call 0x0011D5E0
    Push(c, c.esi);  // 004D05A7 push esi
    CallAt(c, R32(0x922B54u), 0x004D05AE);  // 004D05A8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D05AE add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004D05B1 lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D05B5 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D05C2);  // 004D05BD call 0x0011D640
    Push(c, 0xCu);  // 004D05C2 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D05CA);  // 004D05C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D05CA add esp, 0x04
    if (c.eax != c.ebp) {  // 004D05CF jz 0x004D05E3
        W32(c.eax, 0x7F5BA0u);  // 004D05D1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C0960u);  // 004D05D7 mov dword ptr [eax+0x04], 0x4C0960
        W32(c.eax + 0x8u, c.esi);  // 004D05DE mov [eax+0x08], esi
        goto loc_004D05E5;  // 004D05E1 jmp 0x004D05E5
    }
    c.eax = 0u;  // 004D05E3 xor eax, eax
loc_004D05E5:
    Push(c, c.ebp);  // 004D05E5 push ebp
    Push(c, c.eax);  // 004D05E6 push eax
    Push(c, c.esi);  // 004D05E7 push esi
    Push(c, c.ebp);  // 004D05E8 push ebp
    Push(c, c.ebp);  // 004D05E9 push ebp
    Push(c, c.ebp);  // 004D05EA push ebp
    CallAt(c, R32(0x92216Cu), 0x004D05F1);  // 004D05EB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D05F1 add esp, 0x18
    Push(c, 0x7FED08u);  // 004D05F4 push 0x7FED08
    c.ecx = c.esp + 0x24u;  // 004D05F9 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0602);  // 004D05FD call 0x0011EB50
    Push(c, c.ebp);  // 004D0602 push ebp
    Push(c, c.ebp);  // 004D0603 push ebp
    Push(c, c.ebp);  // 004D0604 push ebp
    c.ecx = c.esp + 0x2Cu;  // 004D0605 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004D0609 push 0xD786B4C
    Push(c, c.ecx);  // 004D060E push ecx
    W8(c.esp + 0xA0u, uint8_t(0x15u));  // 004D060F mov byte ptr [esp+0xA0], 0x15
    CallAt(c, R32(0x9221C4u), 0x004D061D);  // 004D0617 call [0x009221C4]
    Push(c, c.ebp);  // 004D061D push ebp
    Push(c, c.eax);  // 004D061E push eax
    CallAt(c, R32(0x922520u), 0x004D0625);  // 004D061F call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004D0625 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004D0628 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 004D062C mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D062E mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D063B);  // 004D0636 call 0x0011D640
    Push(c, 0x7FE0A4u);  // 004D063B push 0x7FE0A4
    c.ecx = c.esp + 0x24u;  // 004D0640 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0649);  // 004D0644 call 0x0011EB50
    Push(c, c.ecx);  // 004D0649 push ecx
    c.edx = c.esp + 0x24u;  // 004D064A lea edx, [esp+0x24]
    c.ecx = c.esp;  // 004D064E mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D0650 mov [esp+0x3C], esp
    Push(c, c.edx);  // 004D0654 push edx
    W8(c.esp + 0x94u, uint8_t(0x16u));  // 004D0655 mov byte ptr [esp+0x94], 0x16
    CallAt(c, 0x0011D5E0, 0x004D0662);  // 004D065D call 0x0011D5E0
    Push(c, c.esi);  // 004D0662 push esi
    CallAt(c, R32(0x922B54u), 0x004D0669);  // 004D0663 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D0669 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004D066C lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0670 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D067D);  // 004D0678 call 0x0011D640
    Push(c, 0x42000000u);  // 004D067D push 0x42000000
    Push(c, c.esi);  // 004D0682 push esi
    CallAt(c, R32(0x922DF4u), 0x004D0689);  // 004D0683 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 004D0689 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004D068C push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004D0691 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D069A);  // 004D0695 call 0x0011EB50
    SetLow8(c.ebx, 0x17u);  // 004D069A mov bl, 0x17
    Push(c, 0x7FECF4u);  // 004D069C push 0x7FECF4
    c.ecx = c.esp + 0x24u;  // 004D06A1 lea ecx, [esp+0x24]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 004D06A5 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011EB50, 0x004D06B1);  // 004D06AC call 0x0011EB50
    Push(c, c.ebp);  // 004D06B1 push ebp
    Push(c, c.ebp);  // 004D06B2 push ebp
    c.eax = c.esp + 0x24u;  // 004D06B3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004D06B7 push eax
    c.ecx = c.esp + 0x2Cu;  // 004D06B8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004D06BC push ecx
    W8(c.esp + 0x9Cu, uint8_t(0x18u));  // 004D06BD mov byte ptr [esp+0x9C], 0x18
    CallAt(c, R32(0x9221D0u), 0x004D06CB);  // 004D06C5 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D06CB add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 004D06CE lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 004D06D2 mov [esp+0x10], eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004D06D6 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x004D06E2);  // 004D06DD call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004D06E2 lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D06E6 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D06F3);  // 004D06EE call 0x0011D640
    Push(c, 0x82DDA8u);  // 004D06F3 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004D06F8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D0701);  // 004D06FC call 0x0011EB50
    SetLow8(c.ebx, 0x19u);  // 004D0701 mov bl, 0x19
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004D0703 mov byte ptr [esp+0x8C], bl
    Push(c, 0x7FECE0u);  // 004D070A push 0x7FECE0
    c.ecx = c.esp + 0x24u;  // 004D070F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0718);  // 004D0713 call 0x0011EB50
    Push(c, c.ebp);  // 004D0718 push ebp
    Push(c, c.ebp);  // 004D0719 push ebp
    c.edx = c.esp + 0x24u;  // 004D071A lea edx, [esp+0x24]
    Push(c, c.edx);  // 004D071E push edx
    c.eax = c.esp + 0x2Cu;  // 004D071F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004D0723 push eax
    W8(c.esp + 0x9Cu, uint8_t(0x1Au));  // 004D0724 mov byte ptr [esp+0x9C], 0x1A
    CallAt(c, R32(0x9221D0u), 0x004D0732);  // 004D072C call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D0732 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 004D0735 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.eax);  // 004D0739 mov [esp+0x14], eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004D073D mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x004D0749);  // 004D0744 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004D0749 lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D074D mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D075A);  // 004D0755 call 0x0011D640
    Push(c, 0x7FECD8u);  // 004D075A push 0x7FECD8
    c.ecx = c.esp + 0x1Cu;  // 004D075F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D0768);  // 004D0763 call 0x0011EB50
    Push(c, 0x7FECC8u);  // 004D0768 push 0x7FECC8
    c.ecx = c.esp + 0x20u;  // 004D076D lea ecx, [esp+0x20]
    W8(c.esp + 0x90u, uint8_t(0x1Bu));  // 004D0771 mov byte ptr [esp+0x90], 0x1B
    CallAt(c, 0x0011EB50, 0x004D077E);  // 004D0779 call 0x0011EB50
    SetLow8(c.ebx, 0x1Cu);  // 004D077E mov bl, 0x1C
    Push(c, 0x7FECC0u);  // 004D0780 push 0x7FECC0
    c.ecx = c.esp + 0x24u;  // 004D0785 lea ecx, [esp+0x24]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 004D0789 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011EB50, 0x004D0795);  // 004D0790 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 004D0795 mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 004D0799 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF30u));  // 004D079C movss xmm1, dword ptr [0x0083EF30]
    Push(c, c.ecx);  // 004D07A4 push ecx
    c.edx = c.esp + 0x7Cu;  // 004D07A5 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 004D07A9 push edx
    W8(c.esp + 0x94u, uint8_t(0x1Du));  // 004D07AA mov byte ptr [esp+0x94], 0x1D
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004D07B2 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 004D07B8 movss [esp+0x6C], xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004D07BE movss [esp+0x70], xmm0
    CallAt(c, R32(0x922AF0u), 0x004D07CA);  // 004D07C4 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D07CA mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 004D07CC mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D07D0 mov edx, [eax+0x04]
    Push(c, c.ebp);  // 004D07D3 push ebp
    W32(c.esp + 0x7Cu, c.edx);  // 004D07D4 mov [esp+0x7C], edx
    c.eax = R32(c.eax + 0x8u);  // 004D07D8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 004D07DB lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 004D07DF push ecx
    c.edx = c.esp + 0x7Cu;  // 004D07E0 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 004D07E4 push edx
    W32(c.esp + 0x88u, c.eax);  // 004D07E5 mov [esp+0x88], eax
    c.eax = c.esp + 0x2Cu;  // 004D07EC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004D07F0 push eax
    c.ecx = c.esp + 0x34u;  // 004D07F1 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004D07F5 push ecx
    c.edx = c.esp + 0x3Cu;  // 004D07F6 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D07FA push edx
    CallAt(c, R32(0x9222FCu), 0x004D0801);  // 004D07FB call [0x009222FC]
    c.esi = R32(0x921D6Cu);  // 004D0801 mov esi, [0x00921D6C]
    c.esi = c.esi + 0x84Cu;  // 004D0807 add esi, 0x84C
    c.edi = c.eax;  // 004D080D mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D080F mov eax, [esi+0x08]
    c.esp = c.esp + 0x20u;  // 004D0812 add esp, 0x20
    if (c.eax <= c.ebp) {  // 004D0817 jnbe 0x004D0824
        Push(c, 0x4u);  // 004D0819 push 0x04
        Push(c, 0x1u);  // 004D081B push 0x01
        c.ecx = c.esi;  // 004D081D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0824);  // 004D081F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0824 mov esi, [esi]
    c.ecx = c.esp + 0x20u;  // 004D0826 lea ecx, [esp+0x20]
    W32(c.esi, c.edi);  // 004D082A mov [esi], edi
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004D082C mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x004D0838);  // 004D0833 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004D0838 lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t(0x1Bu));  // 004D083C mov byte ptr [esp+0x8C], 0x1B
    CallAt(c, 0x0011D640, 0x004D0849);  // 004D0844 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D0849 lea ecx, [esp+0x18]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D084D mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D085A);  // 004D0855 call 0x0011D640
    Push(c, 0x7FECD8u);  // 004D085A push 0x7FECD8
    c.ecx = c.esp + 0x1Cu;  // 004D085F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D0868);  // 004D0863 call 0x0011EB50
    Push(c, 0x7FECB0u);  // 004D0868 push 0x7FECB0
    c.ecx = c.esp + 0x20u;  // 004D086D lea ecx, [esp+0x20]
    W8(c.esp + 0x90u, uint8_t(0x1Eu));  // 004D0871 mov byte ptr [esp+0x90], 0x1E
    CallAt(c, 0x0011EB50, 0x004D087E);  // 004D0879 call 0x0011EB50
    SetLow8(c.ebx, 0x1Fu);  // 004D087E mov bl, 0x1F
    Push(c, 0x7FECC0u);  // 004D0880 push 0x7FECC0
    c.ecx = c.esp + 0x24u;  // 004D0885 lea ecx, [esp+0x24]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 004D0889 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011EB50, 0x004D0895);  // 004D0890 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 004D0895 mov eax, [esp+0x14]
    c.xmm[0] = X86Xmm{};  // 004D0899 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF30u));  // 004D089C movss xmm1, dword ptr [0x0083EF30]
    Push(c, c.eax);  // 004D08A4 push eax
    c.ecx = c.esp + 0x7Cu;  // 004D08A5 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 004D08A9 push ecx
    W8(c.esp + 0x94u, uint8_t(0x20u));  // 004D08AA mov byte ptr [esp+0x94], 0x20
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004D08B2 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 004D08B8 movss [esp+0x78], xmm1
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004D08BE movss [esp+0x7C], xmm0
    CallAt(c, R32(0x922AF0u), 0x004D08CA);  // 004D08C4 call [0x00922AF0]
    c.edx = R32(c.eax);  // 004D08CA mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 004D08CC mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 004D08D0 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 004D08D3 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004D08D7 mov edx, [eax+0x08]
    Push(c, c.ebp);  // 004D08DA push ebp
    c.eax = c.esp + 0x78u;  // 004D08DB lea eax, [esp+0x78]
    Push(c, c.eax);  // 004D08DF push eax
    c.ecx = c.esp + 0x70u;  // 004D08E0 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 004D08E4 push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 004D08E5 mov [esp+0x7C], edx
    c.edx = c.esp + 0x2Cu;  // 004D08E9 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004D08ED push edx
    c.eax = c.esp + 0x34u;  // 004D08EE lea eax, [esp+0x34]
    Push(c, c.eax);  // 004D08F2 push eax
    c.ecx = c.esp + 0x3Cu;  // 004D08F3 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004D08F7 push ecx
    CallAt(c, R32(0x9222FCu), 0x004D08FE);  // 004D08F8 call [0x009222FC]
    c.esi = R32(0x921D6Cu);  // 004D08FE mov esi, [0x00921D6C]
    c.esi = c.esi + 0x84Cu;  // 004D0904 add esi, 0x84C
    c.edi = c.eax;  // 004D090A mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D090C mov eax, [esi+0x08]
    c.esp = c.esp + 0x20u;  // 004D090F add esp, 0x20
    if (c.eax <= 0x1u) {  // 004D0915 jnbe 0x004D0922
        Push(c, 0x5u);  // 004D0917 push 0x05
        Push(c, 0x2u);  // 004D0919 push 0x02
        c.ecx = c.esi;  // 004D091B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0922);  // 004D091D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0922 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 004D0924 add esi, 0x04
    c.ecx = c.esp + 0x20u;  // 004D0927 lea ecx, [esp+0x20]
    W32(c.esi, c.edi);  // 004D092B mov [esi], edi
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004D092D mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x004D0939);  // 004D0934 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004D0939 lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t(0x1Eu));  // 004D093D mov byte ptr [esp+0x8C], 0x1E
    CallAt(c, 0x0011D640, 0x004D094A);  // 004D0945 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D094A lea ecx, [esp+0x18]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D094E mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D095B);  // 004D0956 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D095B mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0961 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0967 add esi, 0x84C
    if (c.eax <= c.ebp) {  // 004D096F jnbe 0x004D097C
        Push(c, 0x4u);  // 004D0971 push 0x04
        Push(c, 0x1u);  // 004D0973 push 0x01
        c.ecx = c.esi;  // 004D0975 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D097C);  // 004D0977 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D097C mov esi, [esi]
    c.edx = R32(c.esi);  // 004D097E mov edx, [esi]
    Push(c, 0x5DCu);  // 004D0980 push 0x5DC
    Push(c, c.edx);  // 004D0985 push edx
    CallAt(c, R32(0x922B94u), 0x004D098C);  // 004D0986 call [0x00922B94]
    c.esi = R32(0x921D6Cu);  // 004D098C mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0992 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0998 add esi, 0x84C
    c.ebx = 0x1u;  // 004D099E mov ebx, 0x01
    c.esp = c.esp + 0x8u;  // 004D09A3 add esp, 0x08
    if (c.eax <= c.ebx) {  // 004D09A8 jnbe 0x004D09B5
        Push(c, 0x5u);  // 004D09AA push 0x05
        Push(c, 0x2u);  // 004D09AC push 0x02
        c.ecx = c.esi;  // 004D09AE mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D09B5);  // 004D09B0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D09B5 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D09B7 add eax, 0x04
    c.eax = R32(c.eax);  // 004D09BA mov eax, [eax]
    Push(c, 0x5DCu);  // 004D09BC push 0x5DC
    Push(c, c.eax);  // 004D09C1 push eax
    CallAt(c, R32(0x922B94u), 0x004D09C8);  // 004D09C2 call [0x00922B94]
    c.esi = R32(0x921D6Cu);  // 004D09C8 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D09CE mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D09D4 add esi, 0x84C
    c.esp = c.esp + 0x8u;  // 004D09DA add esp, 0x08
    if (c.eax <= c.ebp) {  // 004D09DF jnbe 0x004D09EB
        Push(c, 0x4u);  // 004D09E1 push 0x04
        Push(c, c.ebx);  // 004D09E3 push ebx
        c.ecx = c.esi;  // 004D09E4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D09EB);  // 004D09E6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D09EB mov esi, [esi]
    Push(c, c.ecx);  // 004D09ED push ecx
    c.ecx = R32(c.esi);  // 004D09EE mov ecx, [esi]
    c.eax = c.esp;  // 004D09F0 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D09F2 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 004D09F6 mov [eax], ecx
    CallAt(c, 0x00166B70, 0x004D09FD);  // 004D09F8 call 0x00166B70
    c.esi = R32(0x921D6Cu);  // 004D09FD mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0A03 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0A09 add esi, 0x84C
    c.esp = c.esp + 0x4u;  // 004D0A0F add esp, 0x04
    if (c.eax <= c.ebx) {  // 004D0A14 jnbe 0x004D0A21
        Push(c, 0x5u);  // 004D0A16 push 0x05
        Push(c, 0x2u);  // 004D0A18 push 0x02
        c.ecx = c.esi;  // 004D0A1A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0A21);  // 004D0A1C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D0A21 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004D0A23 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 004D0A26 push ecx
    c.eax = c.eax + 0x4u;  // 004D0A27 add eax, 0x04
    c.ecx = c.esp;  // 004D0A2A mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D0A2C mov [esp+0x3C], esp
    W32(c.ecx, c.edx);  // 004D0A30 mov [ecx], edx
    CallAt(c, 0x00166B70, 0x004D0A37);  // 004D0A32 call 0x00166B70
    c.esi = R32(0x921D6Cu);  // 004D0A37 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0A3D mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0A43 add esi, 0x84C
    c.esp = c.esp + 0x4u;  // 004D0A49 add esp, 0x04
    if (c.eax <= c.ebp) {  // 004D0A4E jnbe 0x004D0A5A
        Push(c, 0x4u);  // 004D0A50 push 0x04
        Push(c, c.ebx);  // 004D0A52 push ebx
        c.ecx = c.esi;  // 004D0A53 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0A5A);  // 004D0A55 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0A5A mov esi, [esi]
    c.esi = R32(c.esi);  // 004D0A5C mov esi, [esi]
    c.eax = c.esp + 0x10u;  // 004D0A5E lea eax, [esp+0x10]
    Push(c, c.eax);  // 004D0A62 push eax
    Push(c, c.esi);  // 004D0A63 push esi
    CallAt(c, R32(0x92287Cu), 0x004D0A6A);  // 004D0A64 call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004D0A6A mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0A70 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0A76 add esi, 0x84C
    c.esp = c.esp + 0x8u;  // 004D0A7C add esp, 0x08
    if (c.eax <= c.ebx) {  // 004D0A81 jnbe 0x004D0A8E
        Push(c, 0x5u);  // 004D0A83 push 0x05
        Push(c, 0x2u);  // 004D0A85 push 0x02
        c.ecx = c.esi;  // 004D0A87 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0A8E);  // 004D0A89 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D0A8E mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D0A90 add eax, 0x04
    c.eax = R32(c.eax);  // 004D0A93 mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 004D0A95 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004D0A99 push ecx
    Push(c, c.eax);  // 004D0A9A push eax
    CallAt(c, R32(0x92287Cu), 0x004D0AA1);  // 004D0A9B call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004D0AA1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0AA7 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0AAD add esi, 0x84C
    c.esp = c.esp + 0x8u;  // 004D0AB3 add esp, 0x08
    if (c.eax <= c.ebp) {  // 004D0AB8 jnbe 0x004D0AC4
        Push(c, 0x4u);  // 004D0ABA push 0x04
        Push(c, c.ebx);  // 004D0ABC push ebx
        c.ecx = c.esi;  // 004D0ABD mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0AC4);  // 004D0ABF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0AC4 mov esi, [esi]
    c.edx = c.esp + 0x38u;  // 004D0AC6 lea edx, [esp+0x38]
    Push(c, 0x7FD610u);  // 004D0ACA push 0x7FD610
    Push(c, c.edx);  // 004D0ACF push edx
    CallAt(c, 0x0011D890, 0x004D0AD5);  // 004D0AD0 call 0x0011D890
    c.eax = R32(c.eax);  // 004D0AD5 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004D0AD7 mov ecx, [esi]
    Push(c, c.eax);  // 004D0AD9 push eax
    Push(c, 0x6730AE8u);  // 004D0ADA push 0x6730AE8
    Push(c, c.ecx);  // 004D0ADF push ecx
    CallAt(c, R32(0x9221BCu), 0x004D0AE6);  // 004D0AE0 call [0x009221BC]
    c.esi = R32(0x921D6Cu);  // 004D0AE6 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0AEC mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0AF2 add esi, 0x84C
    c.esp = c.esp + 0x14u;  // 004D0AF8 add esp, 0x14
    if (c.eax <= c.ebx) {  // 004D0AFD jnbe 0x004D0B0A
        Push(c, 0x5u);  // 004D0AFF push 0x05
        Push(c, 0x2u);  // 004D0B01 push 0x02
        c.ecx = c.esi;  // 004D0B03 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0B0A);  // 004D0B05 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0B0A mov esi, [esi]
    c.eax = c.esp + 0x38u;  // 004D0B0C lea eax, [esp+0x38]
    Push(c, 0x7FD610u);  // 004D0B10 push 0x7FD610
    Push(c, c.eax);  // 004D0B15 push eax
    c.esi = c.esi + 0x4u;  // 004D0B16 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004D0B1E);  // 004D0B19 call 0x0011D890
    c.eax = R32(c.eax);  // 004D0B1E mov eax, [eax]
    c.esi = R32(c.esi);  // 004D0B20 mov esi, [esi]
    Push(c, c.eax);  // 004D0B22 push eax
    Push(c, 0x6730AE8u);  // 004D0B23 push 0x6730AE8
    Push(c, c.esi);  // 004D0B28 push esi
    CallAt(c, R32(0x9221BCu), 0x004D0B2F);  // 004D0B29 call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 004D0B2F add esp, 0x14
    Push(c, 0x7FEC98u);  // 004D0B32 push 0x7FEC98
    c.ecx = c.esp + 0x24u;  // 004D0B37 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0B40);  // 004D0B3B call 0x0011EB50
    Push(c, c.ebp);  // 004D0B40 push ebp
    Push(c, c.ebp);  // 004D0B41 push ebp
    Push(c, c.ebp);  // 004D0B42 push ebp
    c.ecx = c.esp + 0x2Cu;  // 004D0B43 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004D0B47 push 0xD786B4C
    Push(c, c.ecx);  // 004D0B4C push ecx
    W8(c.esp + 0xA0u, uint8_t(0x21u));  // 004D0B4D mov byte ptr [esp+0xA0], 0x21
    CallAt(c, R32(0x9221C4u), 0x004D0B5B);  // 004D0B55 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D0B5B add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004D0B5E lea ecx, [esp+0x20]
    c.esi = c.eax;  // 004D0B62 mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0B64 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D0B71);  // 004D0B6C call 0x0011D640
    c.eax = 0xE2A210CFu;  // 004D0B71 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004D0B76 push eax
    Push(c, c.ecx);  // 004D0B77 push ecx
    c.eax = c.esp;  // 004D0B78 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004D0B7A mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 004D0B7E mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D0B85);  // 004D0B80 call 0x0011E570
    c.esi = R32(0x921D6Cu);  // 004D0B85 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0B8B mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0B91 add esi, 0x84C
    c.esp = c.esp + 0x8u;  // 004D0B97 add esp, 0x08
    if (c.eax <= c.ebp) {  // 004D0B9C jnbe 0x004D0BA8
        Push(c, 0x4u);  // 004D0B9E push 0x04
        Push(c, c.ebx);  // 004D0BA0 push ebx
        c.ecx = c.esi;  // 004D0BA1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0BA8);  // 004D0BA3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0BA8 mov esi, [esi]
    c.edx = R32(c.esi);  // 004D0BAA mov edx, [esi]
    Push(c, c.edx);  // 004D0BAC push edx
    CallAt(c, R32(0x922214u), 0x004D0BB3);  // 004D0BAD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D0BB3 add esp, 0x04
    ua = c.eax;
    c.edi = 0x4C6200u;  // 004D0BB8 mov edi, 0x4C6200
    if (ua == 0) goto loc_004D0C89;  // 004D0BBD jz 0x004D0C89
    c.esi = R32(0x921D6Cu);  // 004D0BC3 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0BC9 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0BCF add esi, 0x84C
    if (c.eax <= c.ebp) {  // 004D0BD7 jnbe 0x004D0BE3
        Push(c, 0x4u);  // 004D0BD9 push 0x04
        Push(c, c.ebx);  // 004D0BDB push ebx
        c.ecx = c.esi;  // 004D0BDC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0BE3);  // 004D0BDE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0BE3 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D0BE5 mov esi, [esi]
    Push(c, c.esi);  // 004D0BE7 push esi
    CallAt(c, R32(0x922210u), 0x004D0BEE);  // 004D0BE8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D0BEE add esp, 0x04
    if (c.eax == 0) goto loc_004D0C89;  // 004D0BF3 jz 0x004D0C89
    c.esi = R32(0x921D6Cu);  // 004D0BF9 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0BFF mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0C05 add esi, 0x84C
    if (c.eax <= c.ebp) {  // 004D0C0D jnbe 0x004D0C19
        Push(c, 0x4u);  // 004D0C0F push 0x04
        Push(c, c.ebx);  // 004D0C11 push ebx
        c.ecx = c.esi;  // 004D0C12 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0C19);  // 004D0C14 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0C19 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D0C1B mov esi, [esi]
    Push(c, 0x10u);  // 004D0C1D push 0x10
    CallAt(c, R32(0x922928u), 0x004D0C25);  // 004D0C1F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D0C25 add esp, 0x04
    if (c.eax != c.ebp) {  // 004D0C2A jz 0x004D0C41
        W32(c.eax, 0x7F8F1Cu);  // 004D0C2C mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.edi);  // 004D0C32 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D0C35 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D0C38 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D0C3C mov [eax+0x0C], ecx
        goto loc_004D0C43;  // 004D0C3F jmp 0x004D0C43
    }
    c.eax = 0u;  // 004D0C41 xor eax, eax
loc_004D0C43:
    Push(c, c.ebp);  // 004D0C43 push ebp
    Push(c, c.eax);  // 004D0C44 push eax
    Push(c, c.esi);  // 004D0C45 push esi
    Push(c, c.ebp);  // 004D0C46 push ebp
    Push(c, c.ebp);  // 004D0C47 push ebp
    Push(c, c.ebp);  // 004D0C48 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D0C4F);  // 004D0C49 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004D0C4F mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0C55 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0C5B add esi, 0x84C
    c.esp = c.esp + 0x18u;  // 004D0C61 add esp, 0x18
    if (c.eax <= c.ebp) {  // 004D0C66 jnbe 0x004D0C72
        Push(c, 0x4u);  // 004D0C68 push 0x04
        Push(c, c.ebx);  // 004D0C6A push ebx
        c.ecx = c.esi;  // 004D0C6B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0C72);  // 004D0C6D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D0C72 mov esi, [esi]
    c.edx = R32(c.esi);  // 004D0C74 mov edx, [esi]
    Push(c, c.ecx);  // 004D0C76 push ecx
    c.eax = c.esp;  // 004D0C77 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D0C79 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 004D0C7D mov [eax], edx
    CallAt(c, 0x001297F0, 0x004D0C84);  // 004D0C7F call 0x001297F0
    c.esp = c.esp + 0x4u;  // 004D0C84 add esp, 0x04
    W32(c.eax, c.ebx);  // 004D0C87 mov [eax], ebx
loc_004D0C89:
    c.esi = R32(0x921D6Cu);  // 004D0C89 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D0C8F mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D0C95 add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004D0C9D jnbe 0x004D0CAA
        Push(c, 0x5u);  // 004D0C9F push 0x05
        Push(c, 0x2u);  // 004D0CA1 push 0x02
        c.ecx = c.esi;  // 004D0CA3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D0CAA);  // 004D0CA5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D0CAA mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004D0CAC mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004D0CAF add eax, 0x04
    Push(c, 0x10u);  // 004D0CB2 push 0x10
    CallAt(c, R32(0x922928u), 0x004D0CBA);  // 004D0CB4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D0CBA add esp, 0x04
    if (c.eax != c.ebp) {  // 004D0CBF jz 0x004D0CD6
        W32(c.eax, 0x7F8F1Cu);  // 004D0CC1 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.edi);  // 004D0CC7 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D0CCA mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x14u);  // 004D0CCD mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.ecx);  // 004D0CD1 mov [eax+0x0C], ecx
        goto loc_004D0CD8;  // 004D0CD4 jmp 0x004D0CD8
    }
    c.eax = 0u;  // 004D0CD6 xor eax, eax
loc_004D0CD8:
    Push(c, c.ebp);  // 004D0CD8 push ebp
    Push(c, c.eax);  // 004D0CD9 push eax
    Push(c, c.esi);  // 004D0CDA push esi
    Push(c, c.ebp);  // 004D0CDB push ebp
    Push(c, c.ebp);  // 004D0CDC push ebp
    Push(c, c.ebp);  // 004D0CDD push ebp
    CallAt(c, R32(0x92216Cu), 0x004D0CE4);  // 004D0CDE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D0CE4 add esp, 0x18
    Push(c, 0x7FEC84u);  // 004D0CE7 push 0x7FEC84
    c.ecx = c.esp + 0x24u;  // 004D0CEC lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0CF5);  // 004D0CF0 call 0x0011EB50
    Push(c, c.ebp);  // 004D0CF5 push ebp
    Push(c, c.ebp);  // 004D0CF6 push ebp
    Push(c, c.ebp);  // 004D0CF7 push ebp
    c.edx = c.esp + 0x2Cu;  // 004D0CF8 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004D0CFC push 0xD786B4C
    Push(c, c.edx);  // 004D0D01 push edx
    W8(c.esp + 0xA0u, uint8_t(0x22u));  // 004D0D02 mov byte ptr [esp+0xA0], 0x22
    CallAt(c, R32(0x9221C4u), 0x004D0D10);  // 004D0D0A call [0x009221C4]
    Push(c, c.ebp);  // 004D0D10 push ebp
    Push(c, c.eax);  // 004D0D11 push eax
    CallAt(c, R32(0x922520u), 0x004D0D18);  // 004D0D12 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004D0D18 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004D0D1B lea ecx, [esp+0x20]
    c.esi = c.eax;  // 004D0D1F mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0D21 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D0D2E);  // 004D0D29 call 0x0011D640
    Push(c, 0x7FD87Cu);  // 004D0D2E push 0x7FD87C
    c.ecx = c.esp + 0x24u;  // 004D0D33 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0D3C);  // 004D0D37 call 0x0011EB50
    Push(c, c.ecx);  // 004D0D3C push ecx
    c.eax = c.esp + 0x24u;  // 004D0D3D lea eax, [esp+0x24]
    c.ecx = c.esp;  // 004D0D41 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D0D43 mov [esp+0x3C], esp
    Push(c, c.eax);  // 004D0D47 push eax
    W8(c.esp + 0x94u, uint8_t(0x23u));  // 004D0D48 mov byte ptr [esp+0x94], 0x23
    CallAt(c, 0x0011D5E0, 0x004D0D55);  // 004D0D50 call 0x0011D5E0
    Push(c, c.esi);  // 004D0D55 push esi
    CallAt(c, R32(0x922B54u), 0x004D0D5C);  // 004D0D56 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D0D5C add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004D0D5F lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0D63 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D0D70);  // 004D0D6B call 0x0011D640
    Push(c, c.ebp);  // 004D0D70 push ebp
    Push(c, c.esi);  // 004D0D71 push esi
    CallAt(c, R32(0x922D54u), 0x004D0D78);  // 004D0D72 call [0x00922D54]
    c.esp = c.esp + 0x8u;  // 004D0D78 add esp, 0x08
    Push(c, 0x7FEC68u);  // 004D0D7B push 0x7FEC68
    c.ecx = c.esp + 0x24u;  // 004D0D80 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0D89);  // 004D0D84 call 0x0011EB50
    Push(c, c.ebp);  // 004D0D89 push ebp
    Push(c, c.ebp);  // 004D0D8A push ebp
    Push(c, c.ebp);  // 004D0D8B push ebp
    c.ecx = c.esp + 0x2Cu;  // 004D0D8C lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004D0D90 push 0xD786B4C
    Push(c, c.ecx);  // 004D0D95 push ecx
    W8(c.esp + 0xA0u, uint8_t(0x24u));  // 004D0D96 mov byte ptr [esp+0xA0], 0x24
    CallAt(c, R32(0x9221C4u), 0x004D0DA4);  // 004D0D9E call [0x009221C4]
    Push(c, c.ebp);  // 004D0DA4 push ebp
    Push(c, c.eax);  // 004D0DA5 push eax
    CallAt(c, R32(0x922520u), 0x004D0DAC);  // 004D0DA6 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004D0DAC add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004D0DAF lea ecx, [esp+0x20]
    c.esi = c.eax;  // 004D0DB3 mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0DB5 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D0DC2);  // 004D0DBD call 0x0011D640
    Push(c, 0x7FD868u);  // 004D0DC2 push 0x7FD868
    c.ecx = c.esp + 0x24u;  // 004D0DC7 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0DD0);  // 004D0DCB call 0x0011EB50
    Push(c, c.ecx);  // 004D0DD0 push ecx
    c.edx = c.esp + 0x24u;  // 004D0DD1 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 004D0DD5 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D0DD7 mov [esp+0x3C], esp
    Push(c, c.edx);  // 004D0DDB push edx
    W8(c.esp + 0x94u, uint8_t(0x25u));  // 004D0DDC mov byte ptr [esp+0x94], 0x25
    CallAt(c, 0x0011D5E0, 0x004D0DE9);  // 004D0DE4 call 0x0011D5E0
    Push(c, c.esi);  // 004D0DE9 push esi
    CallAt(c, R32(0x922B54u), 0x004D0DF0);  // 004D0DEA call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D0DF0 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004D0DF3 lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0DF7 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D0E04);  // 004D0DFF call 0x0011D640
    Push(c, 0x7A69u);  // 004D0E04 push 0x7A69
    Push(c, c.esi);  // 004D0E09 push esi
    CallAt(c, R32(0x922D6Cu), 0x004D0E10);  // 004D0E0A call [0x00922D6C]
    c.esp = c.esp + 0x8u;  // 004D0E10 add esp, 0x08
    Push(c, 0x7FEC4Cu);  // 004D0E13 push 0x7FEC4C
    c.ecx = c.esp + 0x24u;  // 004D0E18 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0E21);  // 004D0E1C call 0x0011EB50
    Push(c, c.ebp);  // 004D0E21 push ebp
    Push(c, c.ebp);  // 004D0E22 push ebp
    Push(c, c.ebp);  // 004D0E23 push ebp
    c.eax = c.esp + 0x2Cu;  // 004D0E24 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004D0E28 push 0xD786B4C
    Push(c, c.eax);  // 004D0E2D push eax
    W8(c.esp + 0xA0u, uint8_t(0x26u));  // 004D0E2E mov byte ptr [esp+0xA0], 0x26
    CallAt(c, R32(0x9221C4u), 0x004D0E3C);  // 004D0E36 call [0x009221C4]
    Push(c, c.ebp);  // 004D0E3C push ebp
    Push(c, c.eax);  // 004D0E3D push eax
    CallAt(c, R32(0x922520u), 0x004D0E44);  // 004D0E3E call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004D0E44 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004D0E47 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 004D0E4B mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0E4D mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D0E5A);  // 004D0E55 call 0x0011D640
    Push(c, 0x7FE0B4u);  // 004D0E5A push 0x7FE0B4
    c.ecx = c.esp + 0x24u;  // 004D0E5F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D0E68);  // 004D0E63 call 0x0011EB50
    Push(c, c.ecx);  // 004D0E68 push ecx
    c.edx = c.esp + 0x24u;  // 004D0E69 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 004D0E6D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D0E6F mov [esp+0x3C], esp
    Push(c, c.edx);  // 004D0E73 push edx
    W8(c.esp + 0x94u, uint8_t(0x27u));  // 004D0E74 mov byte ptr [esp+0x94], 0x27
    CallAt(c, 0x0011D5E0, 0x004D0E81);  // 004D0E7C call 0x0011D5E0
    Push(c, c.esi);  // 004D0E81 push esi
    CallAt(c, R32(0x922B54u), 0x004D0E88);  // 004D0E82 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004D0E88 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004D0E8B lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004D0E8F mov byte ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011D640, 0x004D0E9C);  // 004D0E97 call 0x0011D640
    Push(c, 0x7A69u);  // 004D0E9C push 0x7A69
    Push(c, c.esi);  // 004D0EA1 push esi
    CallAt(c, R32(0x922D6Cu), 0x004D0EA8);  // 004D0EA2 call [0x00922D6C]
    Push(c, 0xCu);  // 004D0EA8 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D0EB0);  // 004D0EAA call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004D0EB0 add esp, 0x0C
    if (c.eax != c.ebp) {  // 004D0EB5 jz 0x004D0EC9
        W32(c.eax, 0x7F5BA0u);  // 004D0EB7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C0A50u);  // 004D0EBD mov dword ptr [eax+0x04], 0x4C0A50
        W32(c.eax + 0x8u, c.esi);  // 004D0EC4 mov [eax+0x08], esi
        goto loc_004D0ECB;  // 004D0EC7 jmp 0x004D0ECB
    }
    c.eax = 0u;  // 004D0EC9 xor eax, eax
loc_004D0ECB:
    Push(c, c.ebp);  // 004D0ECB push ebp
    Push(c, c.eax);  // 004D0ECC push eax
    Push(c, c.esi);  // 004D0ECD push esi
    Push(c, c.ebp);  // 004D0ECE push ebp
    Push(c, c.ebp);  // 004D0ECF push ebp
    Push(c, c.ebp);  // 004D0ED0 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D0ED7);  // 004D0ED1 call [0x0092216C]
    Push(c, 0x40000000u);  // 004D0ED7 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004D0EE1);  // 004D0EDC call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004D0EE1 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x854u);  // 004D0EE6 mov ecx, [eax+0x854]
    c.edx = 0u;  // 004D0EEC xor edx, edx
    c.esp = c.esp + 0x1Cu;  // 004D0EEE add esp, 0x1C
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004D0EF3 setnle dl
    c.ecx = c.edx;  // 004D0EF6 mov ecx, edx
    if (c.ecx == c.ebp) goto loc_004D10A6;  // 004D0EFA jz 0x004D10A6
    c.ebx = 0u;  // 004D0F00 xor ebx, ebx
    c.esi = 0x1u;  // 004D0F02 mov esi, 0x01
    goto loc_004D0F10;  // 004D0F07 jmp 0x004D0F10
loc_004D0F10:
    c.edi = c.eax + 0x84Cu;  // 004D0F10 lea edi, [eax+0x84C]
    c.eax = R32(c.edi + 0x8u);  // 004D0F16 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 004D0F19 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004D0F1E jb 0x004D0F2C
        c.eax = c.esi + 0x3u;  // 004D0F20 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D0F23 push eax
        Push(c, c.esi);  // 004D0F24 push esi
        c.ecx = c.edi;  // 004D0F25 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D0F2C);  // 004D0F27 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D0F2C mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004D0F2E mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D0F31 add eax, ebx
    Push(c, c.ecx);  // 004D0F33 push ecx
    CallAt(c, R32(0x922214u), 0x004D0F3A);  // 004D0F34 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D0F3A add esp, 0x04
    if (c.eax == 0) goto loc_004D1083;  // 004D0F3F jz 0x004D1083
    c.edi = R32(0x921D6Cu);  // 004D0F45 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004D0F4B mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004D0F51 add edi, 0x84C
    if (c.ebp >= c.eax) {  // 004D0F59 jb 0x004D0F67
        c.edx = c.esi + 0x3u;  // 004D0F5B lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D0F5E push edx
        Push(c, c.esi);  // 004D0F5F push esi
        c.ecx = c.edi;  // 004D0F60 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D0F67);  // 004D0F62 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D0F67 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004D0F69 add eax, ebx
    c.eax = R32(c.eax);  // 004D0F6B mov eax, [eax]
    Push(c, c.eax);  // 004D0F6D push eax
    CallAt(c, R32(0x922210u), 0x004D0F74);  // 004D0F6E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D0F74 add esp, 0x04
    if (c.eax == 0) goto loc_004D1083;  // 004D0F79 jz 0x004D1083
    c.edi = R32(0x921D6Cu);  // 004D0F7F mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004D0F85 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004D0F8B add edi, 0x84C
    if (c.ebp >= c.eax) {  // 004D0F93 jb 0x004D0FA1
        c.eax = c.esi + 0x3u;  // 004D0F95 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D0F98 push eax
        Push(c, c.esi);  // 004D0F99 push esi
        c.ecx = c.edi;  // 004D0F9A mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D0FA1);  // 004D0F9C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D0FA1 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 004D0FA3 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D0FA6 add eax, ebx
    Push(c, 0xCu);  // 004D0FA8 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D0FB0);  // 004D0FAA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D0FB0 add esp, 0x04
    if (c.eax != 0) {  // 004D0FB5 jz 0x004D0FC9
        W32(c.eax, 0x7F5BA0u);  // 004D0FB7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CED00u);  // 004D0FBD mov dword ptr [eax+0x04], 0x4CED00
        W32(c.eax + 0x8u, c.edi);  // 004D0FC4 mov [eax+0x08], edi
        goto loc_004D0FCB;  // 004D0FC7 jmp 0x004D0FCB
    }
    c.eax = 0u;  // 004D0FC9 xor eax, eax
loc_004D0FCB:
    Push(c, 0x0u);  // 004D0FCB push 0x00
    Push(c, c.eax);  // 004D0FCD push eax
    Push(c, c.edi);  // 004D0FCE push edi
    Push(c, 0x0u);  // 004D0FCF push 0x00
    Push(c, 0x0u);  // 004D0FD1 push 0x00
    Push(c, 0x0u);  // 004D0FD3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D0FDB);  // 004D0FD5 call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D0FDB mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004D0FE1 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004D0FE7 add edi, 0x84C
    c.esp = c.esp + 0x18u;  // 004D0FED add esp, 0x18
    if (c.ebp >= c.eax) {  // 004D0FF2 jb 0x004D1000
        c.ecx = c.esi + 0x3u;  // 004D0FF4 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D0FF7 push ecx
        Push(c, c.esi);  // 004D0FF8 push esi
        c.ecx = c.edi;  // 004D0FF9 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D1000);  // 004D0FFB call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D1000 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004D1002 mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 004D1005 push ecx
    c.eax = c.eax + c.ebx;  // 004D1006 add eax, ebx
    c.ecx = c.esp;  // 004D1008 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D100A mov [esp+0x3C], esp
    W32(c.ecx, c.edx);  // 004D100E mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D1015);  // 004D1010 call 0x00192770
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004D1015 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D101D movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004D1021 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004D1027 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004D102D add edi, 0x84C
    c.esp = c.esp + 0x4u;  // 004D1033 add esp, 0x04
    if (c.ebp >= c.eax) {  // 004D1038 jb 0x004D1046
        c.eax = c.esi + 0x3u;  // 004D103A lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D103D push eax
        Push(c, c.esi);  // 004D103E push esi
        c.ecx = c.edi;  // 004D103F mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D1046);  // 004D1041 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D1046 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 004D1048 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D104B add eax, ebx
    Push(c, 0xCu);  // 004D104D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D1055);  // 004D104F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D1055 add esp, 0x04
    if (c.eax != 0) {  // 004D105A jz 0x004D106E
        W32(c.eax, 0x7F5BA0u);  // 004D105C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D1062 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.edi);  // 004D1069 mov [eax+0x08], edi
        goto loc_004D1070;  // 004D106C jmp 0x004D1070
    }
    c.eax = 0u;  // 004D106E xor eax, eax
loc_004D1070:
    Push(c, 0x0u);  // 004D1070 push 0x00
    Push(c, c.eax);  // 004D1072 push eax
    Push(c, c.edi);  // 004D1073 push edi
    Push(c, 0x0u);  // 004D1074 push 0x00
    Push(c, 0x0u);  // 004D1076 push 0x00
    Push(c, 0x0u);  // 004D1078 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D1080);  // 004D107A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D1080 add esp, 0x18
loc_004D1083:
    c.eax = R32(0x921D6Cu);  // 004D1083 mov eax, [0x00921D6C]
    c.edi = R32(c.eax + 0x854u);  // 004D1088 mov edi, [eax+0x854]
    c.esi = c.esi + 1u;  // 004D108E inc esi
    c.edx = 0u;  // 004D108F xor edx, edx
    c.ecx = c.esi - 0x1u;  // 004D1091 lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004D1094 add ebx, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 004D1099 setl dl
    c.ecx = c.edx;  // 004D109C mov ecx, edx
    if (c.ecx != 0) goto loc_004D0F10;  // 004D10A0 jnz 0x004D0F10
loc_004D10A6:
    W8(c.eax + 0x848u, uint8_t(0x1u));  // 004D10A6 mov byte ptr [eax+0x848], 0x01
    c.eax = R32(0x921D6Cu);  // 004D10AD mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D10B4 jz 0x004D10BB
        c.eax = c.eax + 0x4u;  // 004D10B6 add eax, 0x04
        goto loc_004D10BD;  // 004D10B9 jmp 0x004D10BD
    }
    c.eax = 0u;  // 004D10BB xor eax, eax
loc_004D10BD:
    c.eax = R32(c.eax);  // 004D10BD mov eax, [eax]
    Push(c, 0xE1DF2BE9u);  // 004D10BF push 0xE1DF2BE9
    Push(c, c.eax);  // 004D10C4 push eax
    CallAt(c, R32(0x9221A4u), 0x004D10CB);  // 004D10C5 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D10CB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D10D1 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D10D7 add esi, 0x84C
    c.esp = c.esp + 0x8u;  // 004D10DD add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004D10E2 jnbe 0x004D10EF
        Push(c, 0x4u);  // 004D10E4 push 0x04
        Push(c, 0x1u);  // 004D10E6 push 0x01
        c.ecx = c.esi;  // 004D10E8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D10EF);  // 004D10EA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D10EF mov esi, [esi]
    c.eax = R32(c.esi);  // 004D10F1 mov eax, [esi]
    Push(c, c.eax);  // 004D10F3 push eax
    CallAt(c, R32(0x922214u), 0x004D10FA);  // 004D10F4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D10FA add esp, 0x04
    if (c.eax == 0) goto loc_004D1163;  // 004D10FF jz 0x004D1163
    c.esi = R32(0x921D6Cu);  // 004D1101 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D1107 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D110D add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 004D1115 jnbe 0x004D1122
        Push(c, 0x4u);  // 004D1117 push 0x04
        Push(c, 0x1u);  // 004D1119 push 0x01
        c.ecx = c.esi;  // 004D111B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1122);  // 004D111D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D1122 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D1124 mov esi, [esi]
    Push(c, c.esi);  // 004D1126 push esi
    CallAt(c, R32(0x922210u), 0x004D112D);  // 004D1127 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D112D add esp, 0x04
    if (c.eax == 0) goto loc_004D1163;  // 004D1132 jz 0x004D1163
    c.esi = R32(0x921D6Cu);  // 004D1134 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D113A mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D1140 add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 004D1148 jnbe 0x004D1155
        Push(c, 0x4u);  // 004D114A push 0x04
        Push(c, 0x1u);  // 004D114C push 0x01
        c.ecx = c.esi;  // 004D114E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1155);  // 004D1150 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D1155 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D1157 mov esi, [esi]
    Push(c, c.esi);  // 004D1159 push esi
    CallAt(c, R32(0x922880u), 0x004D1160);  // 004D115A call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004D1160 add esp, 0x04
loc_004D1163:
    c.esi = R32(0x921D6Cu);  // 004D1163 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D1169 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D116F add esi, 0x84C
    if (c.eax <= 0x1u) {  // 004D1178 jnbe 0x004D1185
        Push(c, 0x5u);  // 004D117A push 0x05
        Push(c, 0x2u);  // 004D117C push 0x02
        c.ecx = c.esi;  // 004D117E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1185);  // 004D1180 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D1185 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D1187 add eax, 0x04
    c.eax = R32(c.eax);  // 004D118A mov eax, [eax]
    Push(c, c.eax);  // 004D118C push eax
    CallAt(c, R32(0x922880u), 0x004D1193);  // 004D118D call [0x00922880]
    c.ecx = R32(0x921D6Cu);  // 004D1193 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D1199 add esp, 0x04
    if (c.ecx != 0) {  // 004D119E jz 0x004D11A5
        c.ecx = c.ecx + 0x4u;  // 004D11A0 add ecx, 0x04
        goto loc_004D11A7;  // 004D11A3 jmp 0x004D11A7
    }
    c.ecx = 0u;  // 004D11A5 xor ecx, ecx
loc_004D11A7:
    c.eax = 0xF96EEB04u;  // 004D11A7 mov eax, 0xF96EEB04
    Push(c, c.eax);  // 004D11AC push eax
    Push(c, c.ecx);  // 004D11AD push ecx
    c.ecx = R32(c.ecx);  // 004D11AE mov ecx, [ecx]
    c.eax = c.esp;  // 004D11B0 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004D11B2 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 004D11B6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D11BD);  // 004D11B8 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004D11BD mov edx, [0x00921D6C]
    c.esi = R32(c.edx + 0x858u);  // 004D11C3 mov esi, [edx+0x858]
    Push(c, 0xCu);  // 004D11C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D11D1);  // 004D11CB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004D11D1 add esp, 0x0C
    if (c.eax != 0) {  // 004D11D6 jz 0x004D11EA
        W32(c.eax, 0x7F5BA0u);  // 004D11D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CC5A0u);  // 004D11DE mov dword ptr [eax+0x04], 0x4CC5A0
        W32(c.eax + 0x8u, c.esi);  // 004D11E5 mov [eax+0x08], esi
        goto loc_004D11EC;  // 004D11E8 jmp 0x004D11EC
    }
    c.eax = 0u;  // 004D11EA xor eax, eax
loc_004D11EC:
    Push(c, 0x0u);  // 004D11EC push 0x00
    Push(c, c.eax);  // 004D11EE push eax
    Push(c, c.esi);  // 004D11EF push esi
    Push(c, 0x0u);  // 004D11F0 push 0x00
    Push(c, 0x0u);  // 004D11F2 push 0x00
    Push(c, 0x0u);  // 004D11F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D11FC);  // 004D11F6 call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D11FC mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x858u);  // 004D1202 mov edx, [ecx+0x858]
    c.esp = c.esp + 0x14u;  // 004D1208 add esp, 0x14
    c.eax = c.esp;  // 004D120B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D120D mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 004D1211 mov [eax], edx
    CallAt(c, 0x00192770, 0x004D1218);  // 004D1213 call 0x00192770
    LoadSS(c, 0, R32(0x83F11Cu));  // 004D1218 movss xmm0, dword ptr [0x0083F11C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D1220 movss [eax], xmm0
    c.eax = R32(0x921D6Cu);  // 004D1224 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x858u);  // 004D1229 mov eax, [eax+0x858]
    Push(c, c.eax);  // 004D122F push eax
    CallAt(c, 0x0011DB20, 0x004D1235);  // 004D1230 call 0x0011DB20
    c.esi = c.eax;  // 004D1235 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004D1237 add esp, 0x08
    if (c.esi == 0) {  // 004D123C jnz 0x004D1243
        c.esi = 0x922E94u;  // 004D123E mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D1243 push 0xEFB05F93
    c.ecx = c.esi;  // 004D1248 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D124F);  // 004D124A call 0x0011DB70
    if (c.eax == 0) {  // 004D1251 jnz 0x004D1272
        LoadSS(c, 0, R32(0x922EACu));  // 004D1253 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004D125B movss [esp+0x38], xmm0
        c.ecx = R32(c.esp + 0x38u);  // 004D1261 mov ecx, [esp+0x38]
        Push(c, c.ecx);  // 004D1265 push ecx
        Push(c, 0xEFB05F93u);  // 004D1266 push 0xEFB05F93
        c.ecx = c.esi;  // 004D126B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D1272);  // 004D126D call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004D1272 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 004D127A movss [eax], xmm0
    c.edx = R32(0x921D6Cu);  // 004D127E mov edx, [0x00921D6C]
    c.esi = R32(c.edx + 0x858u);  // 004D1284 mov esi, [edx+0x858]
    Push(c, 0xCu);  // 004D128A push 0x0C
    CallAt(c, R32(0x922928u), 0x004D1292);  // 004D128C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D1292 add esp, 0x04
    if (c.eax != 0) {  // 004D1297 jz 0x004D12AB
        W32(c.eax, 0x7F5BA0u);  // 004D1299 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D129F mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D12A6 mov [eax+0x08], esi
        goto loc_004D12AD;  // 004D12A9 jmp 0x004D12AD
    }
    c.eax = 0u;  // 004D12AB xor eax, eax
loc_004D12AD:
    Push(c, 0x0u);  // 004D12AD push 0x00
    Push(c, c.eax);  // 004D12AF push eax
    Push(c, c.esi);  // 004D12B0 push esi
    Push(c, 0x0u);  // 004D12B1 push 0x00
    Push(c, 0x0u);  // 004D12B3 push 0x00
    Push(c, 0x0u);  // 004D12B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D12BD);  // 004D12B7 call [0x0092216C]
    c.eax = R32(c.esp + 0x60u);  // 004D12BD mov eax, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 004D12C1 add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x8Cu, uint8_t(0x11u));  // 004D12C6 mov byte ptr [esp+0x8C], 0x11
    if (ua != 0) {  // 004D12CE jz 0x004D12D9
        Push(c, c.eax);  // 004D12D0 push eax
        CallAt(c, 0x002F5E10, 0x004D12D6);  // 004D12D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004D12D6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x54u);  // 004D12D9 mov eax, [esp+0x54]
    ua = c.eax;
    W8(c.esp + 0x8Cu, uint8_t(0x10u));  // 004D12DF mov byte ptr [esp+0x8C], 0x10
    if (ua != 0) {  // 004D12E7 jz 0x004D12F2
        Push(c, c.eax);  // 004D12E9 push eax
        CallAt(c, 0x002F5E10, 0x004D12EF);  // 004D12EA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004D12EF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 004D12F2 mov eax, [esp+0x3C]
    ua = c.eax;
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004D12F8 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    if (ua != 0) {  // 004D1303 jz 0x004D130E
        Push(c, c.eax);  // 004D1305 push eax
        CallAt(c, 0x002F5E10, 0x004D130B);  // 004D1306 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004D130B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x84u);  // 004D130E mov ecx, [esp+0x84]
    c.edi = Pop(c);  // 004D1315 pop edi
    c.esi = Pop(c);  // 004D1316 pop esi
    c.ebp = Pop(c);  // 004D1317 pop ebp
    W32(c.fs_base, c.ecx);  // 004D1318 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D131F pop ebx
    c.esp = c.esp + 0x80u;  // 004D1320 add esp, 0x80
    return Ret(c);  // 004D1326 ret
}

// BroLvl_tunisia_TankPathSwitches (004D52D0): calls the script interface's BroLvl_prologue_VarsD_Get (2 times), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_ScrVehNode_GetScriptNoteworthy (2 times), ScrCall_ScrVehNode_GetScriptNoteworthy ("pathexitswitch"), the script interface's GScr_Vehicle_SetWaitNode ("offramp"), Scr_WaitTill, the script interface's BroLvl_prologue_VarsD_Get (2 times), ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("offramp2"), Scr_WaitTill, the script interface's BroLvl_prologue_VarsD_Get (2 times), Scr_StartThread_ent_i_ORAN, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("offramp_alternate"), Scr_WaitTill, the script interface's BroLvl_prologue_VarsD_Get, the script interface's BroLvl_prologue_VarsD_Set, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("offramp_after1"), Scr_WaitTill, the script interface's BroLvl_prologue_VarsD_Get, the script interface's BroLvl_prologue_VarsD_Set, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("offramp_notleadtank"), Scr_WaitTill, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("eventwait"), Scr_WaitTill, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("eventwait_after1"), Scr_WaitTill, ScrObj_GetField_FEFDB41B (2 times), Scr_StartThread_ent_i_ORAN, ScrObj_SetField_FEFDB41B, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("pzsshoot"), Scr_WaitTill, ScrObj_GetField_FEFDB41B (2 times), Scr_StartThread_ent_i_ORAN, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("event2_freewait"), Scr_WaitTill, ScrObj_GetField_FEFDB41B (2 times), Scr_StartThread_ent_i_ORAN, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("triggeredthink"), Scr_WaitTill, ScrIface_NotifyName ("triggeredthink"), ScrField_Default_9A652FCD, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("spawnphase2"), Scr_WaitTill, the script interface's Scr_QueueNotify, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("spawnphase3"), Scr_WaitTill, the script interface's Scr_QueueNotify, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("voice_depot"), Scr_WaitTill, the script interface's Scr_QueueNotify, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("deathrollon"), Scr_WaitTill, BroLvl_tunisia_SetGoalDefault70C2E5BB, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("deathrolloff"), Scr_WaitTill, BroLvl_tunisia_NotifyDefault70C2E5BB, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("pause5"), Scr_WaitTill, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("e7p1pause3"), Scr_WaitTill, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("e7p2pause3"), Scr_WaitTill, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetWaitNode ("e7p3pause3"), Scr_WaitTill, Scr_StartThread_ent_f_PROLOGUE, BroLvl_tunisia_GetTargetNode, the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's BroLvl_prologue_VarsF_Get (2 times), the script interface's Vehicle_AttachPath, the script interface's BroLvl_prologue_VarsF_Get (notify hashes 0xFFFFFFFF, 0xED6F4F3D, 0x93DFF1D7, 0x674430F8, 0x674450F8, 0xF9A6C795, 0xE1453A61, 0xE087BE85); in an SEH frame, its script strings released
void BroLvl_tunisia_TankPathSwitches(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004D52D0 push 0xFFFFFFFF
    Push(c, 0x345397u);  // 004D52D2 push 0x345397
    c.eax = R32(c.fs_base);  // 004D52D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D52DD push eax
    W32(c.fs_base, c.esp);  // 004D52DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x88u;  // 004D52E5 sub esp, 0x88
    c.eax = R32(c.esp + 0x9Cu);  // 004D52EB mov eax, [esp+0x9C]
    Push(c, c.ebx);  // 004D52F2 push ebx
    Push(c, c.esi);  // 004D52F3 push esi
    Push(c, c.edi);  // 004D52F4 push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 004D52F5 or edi, 0xFFFFFFFF
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 004D52FA mov [esp+0x0C], eax
    if (ua == ub) goto loc_004D5577;  // 004D52FE jz 0x004D5577
    c.esi = R32(c.esp + 0xA4u);  // 004D5304 mov esi, [esp+0xA4]
    goto loc_004D5310;  // 004D530B jmp 0x004D5310
loc_004D5310:
    Push(c, 0xED6F4F3Du);  // 004D5310 push 0xED6F4F3D
    Push(c, c.eax);  // 004D5315 push eax
    CallAt(c, R32(0x922980u), 0x004D531C);  // 004D5316 call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004D531C mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 004D5322 add esp, 0x08
    if (c.eax == c.ecx) goto loc_004D53A6;  // 004D5327 jz 0x004D53A6
    c.eax = R32(c.esp + 0xCu);  // 004D5329 mov eax, [esp+0x0C]
    Push(c, 0xED6F4F3Du);  // 004D532D push 0xED6F4F3D
    Push(c, c.eax);  // 004D5332 push eax
    CallAt(c, R32(0x922980u), 0x004D5339);  // 004D5333 call [0x00922980]
    c.esp = c.esp + 0x8u;  // 004D5339 add esp, 0x08
    if (c.eax != 0x1u) goto loc_004D53A6;  // 004D533F jnz 0x004D53A6
    c.ecx = c.esp + 0xCu;  // 004D5341 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004D5345 push ecx
    Push(c, c.esi);  // 004D5346 push esi
    CallAt(c, R32(0x922888u), 0x004D534D);  // 004D5347 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D534D add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5350 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5355 push eax
    Push(c, c.ecx);  // 004D5356 push ecx
    c.eax = c.esp;  // 004D5357 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5359 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D535D mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5364);  // 004D535F call 0x0011E570
    Push(c, 0x10u);  // 004D5364 push 0x10
    CallAt(c, R32(0x922928u), 0x004D536C);  // 004D5366 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004D536C add esp, 0x0C
    if (c.eax != 0) {  // 004D5371 jz 0x004D538C
        W32(c.eax, 0x7F8F1Cu);  // 004D5373 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4B74E0u);  // 004D5379 mov dword ptr [eax+0x04], 0x4B74E0
        W32(c.eax + 0x8u, c.esi);  // 004D5380 mov [eax+0x08], esi
        c.edx = R32(c.esp + 0xCu);  // 004D5383 mov edx, [esp+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 004D5387 mov [eax+0x0C], edx
        goto loc_004D538E;  // 004D538A jmp 0x004D538E
    }
    c.eax = 0u;  // 004D538C xor eax, eax
loc_004D538E:
    Push(c, 0x0u);  // 004D538E push 0x00
    Push(c, c.eax);  // 004D5390 push eax
    Push(c, c.esi);  // 004D5391 push esi
    Push(c, 0x0u);  // 004D5392 push 0x00
    Push(c, 0x0u);  // 004D5394 push 0x00
    Push(c, 0x0u);  // 004D5396 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D539E);  // 004D5398 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D539E add esp, 0x18
    goto loc_004D5F49;  // 004D53A1 jmp 0x004D5F49
loc_004D53A6:
    c.eax = c.esp + 0x74u;  // 004D53A6 lea eax, [esp+0x74]
    Push(c, c.eax);  // 004D53AA push eax
    c.ecx = c.esp + 0x10u;  // 004D53AB lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D53B4);  // 004D53AF call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x74u;  // 004D53B7 lea ecx, [esp+0x74]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004D53BB setnz bl
    CallAt(c, 0x0011D640, 0x004D53C3);  // 004D53BE call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5F49;  // 004D53C5 jz 0x004D5F49
    c.ecx = c.esp + 0x60u;  // 004D53CB lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 004D53CF push ecx
    c.ecx = c.esp + 0x10u;  // 004D53D0 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D53D9);  // 004D53D4 call 0x00119C90
    Push(c, 0x7FE968u);  // 004D53D9 push 0x7FE968
    Push(c, c.eax);  // 004D53DE push eax
    W32(c.esp + 0xA4u, 0x0u);  // 004D53DF mov dword ptr [esp+0xA4], 0x00
    CallAt(c, 0x0011D7C0, 0x004D53EF);  // 004D53EA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D53EF add esp, 0x08
    c.ecx = c.esp + 0x60u;  // 004D53F2 lea ecx, [esp+0x60]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D53F6 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D53F8 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5404);  // 004D53FF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_004D5F8D;  // 004D5406 jnz 0x004D5F8D
    c.edx = c.esp + 0x50u;  // 004D540C lea edx, [esp+0x50]
    Push(c, c.edx);  // 004D5410 push edx
    c.ecx = c.esp + 0x10u;  // 004D5411 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D541A);  // 004D5415 call 0x00119C90
    Push(c, 0x7FF174u);  // 004D541A push 0x7FF174
    Push(c, c.eax);  // 004D541F push eax
    W32(c.esp + 0xA4u, 0x1u);  // 004D5420 mov dword ptr [esp+0xA4], 0x01
    CallAt(c, 0x0011D7C0, 0x004D5430);  // 004D542B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5430 add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 004D5433 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5437 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5439 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5445);  // 004D5440 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D54AE;  // 004D5447 jz 0x004D54AE
    c.eax = c.esp + 0xCu;  // 004D5449 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D544D push eax
    Push(c, c.esi);  // 004D544E push esi
    CallAt(c, R32(0x922888u), 0x004D5455);  // 004D544F call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5455 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5458 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D545D push eax
    Push(c, c.ecx);  // 004D545E push ecx
    c.eax = c.esp;  // 004D545F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5461 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5465 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D546C);  // 004D5467 call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 004D546C mov ecx, [esp+0x14]
    Push(c, 0x93DFF1D7u);  // 004D5470 push 0x93DFF1D7
    Push(c, c.ecx);  // 004D5475 push ecx
    CallAt(c, R32(0x922980u), 0x004D547C);  // 004D5476 call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004D547C mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x10u;  // 004D5482 add esp, 0x10
    if (c.eax == c.ecx) goto loc_004D54A4;  // 004D5487 jz 0x004D54A4
    c.edx = R32(c.esp + 0xCu);  // 004D5489 mov edx, [esp+0x0C]
    Push(c, 0x93DFF1D7u);  // 004D548D push 0x93DFF1D7
    Push(c, c.edx);  // 004D5492 push edx
    CallAt(c, R32(0x922980u), 0x004D5499);  // 004D5493 call [0x00922980]
    c.esp = c.esp + 0x8u;  // 004D5499 add esp, 0x08
    if (c.eax != 0) goto loc_004D5F49;  // 004D549E jnz 0x004D5F49
loc_004D54A4:
    c.ecx = c.esp + 0xCu;  // 004D54A4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004D54A8 push ecx
    goto loc_004D5559;  // 004D54A9 jmp 0x004D5559
loc_004D54AE:
    c.eax = c.esp + 0x58u;  // 004D54AE lea eax, [esp+0x58]
    Push(c, c.eax);  // 004D54B2 push eax
    c.ecx = c.esp + 0x10u;  // 004D54B3 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D54BC);  // 004D54B7 call 0x00119C90
    Push(c, 0x7FF168u);  // 004D54BC push 0x7FF168
    Push(c, c.eax);  // 004D54C1 push eax
    W32(c.esp + 0xA4u, 0x2u);  // 004D54C2 mov dword ptr [esp+0xA4], 0x02
    CallAt(c, 0x0011D7C0, 0x004D54D2);  // 004D54CD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D54D2 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 004D54D5 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D54D9 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D54DB mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D54E7);  // 004D54E2 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 004D54E9 lea ecx, [esp+0x0C]
    if (ua == 0) goto loc_004D558F;  // 004D54ED jz 0x004D558F
    Push(c, c.ecx);  // 004D54F3 push ecx
    Push(c, c.esi);  // 004D54F4 push esi
    CallAt(c, R32(0x922888u), 0x004D54FB);  // 004D54F5 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D54FB add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D54FE mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5503 push eax
    Push(c, c.ecx);  // 004D5504 push ecx
    c.eax = c.esp;  // 004D5505 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5507 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D550B mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5512);  // 004D550D call 0x0011E570
    c.edx = R32(c.esp + 0x14u);  // 004D5512 mov edx, [esp+0x14]
    Push(c, 0x93DFF1D7u);  // 004D5516 push 0x93DFF1D7
    Push(c, c.edx);  // 004D551B push edx
    CallAt(c, R32(0x922980u), 0x004D5522);  // 004D551C call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004D5522 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x10u;  // 004D5528 add esp, 0x10
    if (c.eax == c.ecx) goto loc_004D5554;  // 004D552D jz 0x004D5554
    c.eax = R32(c.esp + 0xCu);  // 004D552F mov eax, [esp+0x0C]
    Push(c, 0x93DFF1D7u);  // 004D5533 push 0x93DFF1D7
    Push(c, c.eax);  // 004D5538 push eax
    CallAt(c, R32(0x922980u), 0x004D553F);  // 004D5539 call [0x00922980]
    c.ecx = 0u;  // 004D553F xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 004D5541 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 004D5547 setl cl
    c.eax = c.ecx;  // 004D554A mov eax, ecx
    if (c.eax == 0) goto loc_004D5F49;  // 004D554E jz 0x004D5F49
loc_004D5554:
    c.edx = c.esp + 0xCu;  // 004D5554 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004D5558 push edx
loc_004D5559:
    Push(c, c.ecx);  // 004D5559 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004D555A mov [esp+0x1C], esp
    c.eax = c.esp;  // 004D555E mov eax, esp
    Push(c, 0x4C6690u);  // 004D5560 push 0x4C6690
loc_004D5565:
    Push(c, 0x0u);  // 004D5565 push 0x00
    Push(c, 0x0u);  // 004D5567 push 0x00
    Push(c, 0x0u);  // 004D5569 push 0x00
    Push(c, 0x0u);  // 004D556B push 0x00
    W32(c.eax, c.esi);  // 004D556D mov [eax], esi
    CallAt(c, 0x004B04F0, 0x004D5574);  // 004D556F call 0x004B04F0
    c.esp = c.esp + 0x1Cu;  // 004D5574 add esp, 0x1C
loc_004D5577:
    c.ecx = R32(c.esp + 0x94u);  // 004D5577 mov ecx, [esp+0x94]
    W32(c.fs_base, c.ecx);  // 004D557E mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004D5585 pop edi
    c.esi = Pop(c);  // 004D5586 pop esi
    c.ebx = Pop(c);  // 004D5587 pop ebx
    c.esp = c.esp + 0x94u;  // 004D5588 add esp, 0x94
    return Ret(c);  // 004D558E ret
loc_004D558F:
    c.edx = c.esp + 0x7Cu;  // 004D558F lea edx, [esp+0x7C]
    Push(c, c.edx);  // 004D5593 push edx
    CallAt(c, 0x00119C90, 0x004D5599);  // 004D5594 call 0x00119C90
    Push(c, 0x7FF154u);  // 004D5599 push 0x7FF154
    Push(c, c.eax);  // 004D559E push eax
    W32(c.esp + 0xA4u, 0x3u);  // 004D559F mov dword ptr [esp+0xA4], 0x03
    CallAt(c, 0x0011D7C0, 0x004D55AF);  // 004D55AA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D55AF add esp, 0x08
    c.ecx = c.esp + 0x7Cu;  // 004D55B2 lea ecx, [esp+0x7C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D55B6 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D55B8 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D55C4);  // 004D55BF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D55C6 jz 0x004D562B
        c.eax = c.esp + 0xCu;  // 004D55C8 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D55CC push eax
        Push(c, c.esi);  // 004D55CD push esi
        CallAt(c, R32(0x922888u), 0x004D55D4);  // 004D55CE call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D55D4 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D55D7 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D55DC push eax
        Push(c, c.ecx);  // 004D55DD push ecx
        c.eax = c.esp;  // 004D55DE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D55E0 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D55E4 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D55EB);  // 004D55E6 call 0x0011E570
        c.ecx = R32(c.esp + 0x14u);  // 004D55EB mov ecx, [esp+0x14]
        Push(c, 0x93DFF1D7u);  // 004D55EF push 0x93DFF1D7
        Push(c, c.ecx);  // 004D55F4 push ecx
        CallAt(c, R32(0x922980u), 0x004D55FB);  // 004D55F5 call [0x00922980]
        c.ecx = R32(0x922EC0u);  // 004D55FB mov ecx, [0x00922EC0]
        c.esp = c.esp + 0x10u;  // 004D5601 add esp, 0x10
        if (c.eax == c.ecx) goto loc_004D602B;  // 004D5606 jz 0x004D602B
        c.edx = R32(0x922EBCu);  // 004D560C mov edx, [0x00922EBC]
        c.eax = R32(c.esp + 0xCu);  // 004D5612 mov eax, [esp+0x0C]
        Push(c, c.edx);  // 004D5616 push edx
        Push(c, 0x93DFF1D7u);  // 004D5617 push 0x93DFF1D7
        Push(c, c.eax);  // 004D561C push eax
        CallAt(c, R32(0x92297Cu), 0x004D5623);  // 004D561D call [0x0092297C]
        c.esp = c.esp + 0xCu;  // 004D5623 add esp, 0x0C
        goto loc_004D5F49;  // 004D5626 jmp 0x004D5F49
    }
    c.ecx = c.esp + 0x70u;  // 004D562B lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 004D562F push ecx
    c.ecx = c.esp + 0x10u;  // 004D5630 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5639);  // 004D5634 call 0x00119C90
    Push(c, 0x7FF144u);  // 004D5639 push 0x7FF144
    Push(c, c.eax);  // 004D563E push eax
    W32(c.esp + 0xA4u, 0x4u);  // 004D563F mov dword ptr [esp+0xA4], 0x04
    CallAt(c, 0x0011D7C0, 0x004D564F);  // 004D564A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D564F add esp, 0x08
    c.ecx = c.esp + 0x70u;  // 004D5652 lea ecx, [esp+0x70]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5656 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5658 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5664);  // 004D565F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5666 jz 0x004D56C6
        c.edx = c.esp + 0xCu;  // 004D5668 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D566C push edx
        Push(c, c.esi);  // 004D566D push esi
        CallAt(c, R32(0x922888u), 0x004D5674);  // 004D566E call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5674 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5677 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D567C push eax
        Push(c, c.ecx);  // 004D567D push ecx
        c.eax = c.esp;  // 004D567E mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5680 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5684 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D568B);  // 004D5686 call 0x0011E570
        c.eax = R32(c.esp + 0x14u);  // 004D568B mov eax, [esp+0x14]
        Push(c, 0x93DFF1D7u);  // 004D568F push 0x93DFF1D7
        Push(c, c.eax);  // 004D5694 push eax
        CallAt(c, R32(0x922980u), 0x004D569B);  // 004D5695 call [0x00922980]
        c.ecx = R32(0x922EC0u);  // 004D569B mov ecx, [0x00922EC0]
        c.esp = c.esp + 0x10u;  // 004D56A1 add esp, 0x10
        if (c.eax != c.ecx) goto loc_004D54A4;  // 004D56A6 jnz 0x004D54A4
        c.ecx = R32(c.esp + 0xCu);  // 004D56AC mov ecx, [esp+0x0C]
        Push(c, 0x0u);  // 004D56B0 push 0x00
        Push(c, 0x93DFF1D7u);  // 004D56B2 push 0x93DFF1D7
        Push(c, c.ecx);  // 004D56B7 push ecx
        CallAt(c, R32(0x92297Cu), 0x004D56BE);  // 004D56B8 call [0x0092297C]
        c.esp = c.esp + 0xCu;  // 004D56BE add esp, 0x0C
        goto loc_004D5F49;  // 004D56C1 jmp 0x004D5F49
    }
    c.edx = c.esp + 0x2Cu;  // 004D56C6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004D56CA push edx
    c.ecx = c.esp + 0x10u;  // 004D56CB lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D56D4);  // 004D56CF call 0x00119C90
    Push(c, 0x7FF130u);  // 004D56D4 push 0x7FF130
    Push(c, c.eax);  // 004D56D9 push eax
    W32(c.esp + 0xA4u, 0x5u);  // 004D56DA mov dword ptr [esp+0xA4], 0x05
    CallAt(c, 0x0011D7C0, 0x004D56EA);  // 004D56E5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D56EA add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 004D56ED lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D56F1 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D56F3 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D56FF);  // 004D56FA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5701 jz 0x004D5742
        c.eax = c.esp + 0xCu;  // 004D5703 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5707 push eax
        Push(c, c.esi);  // 004D5708 push esi
        CallAt(c, R32(0x922888u), 0x004D570F);  // 004D5709 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D570F add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5712 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5717 push eax
        Push(c, c.ecx);  // 004D5718 push ecx
        c.eax = c.esp;  // 004D5719 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D571B mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D571F mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5726);  // 004D5721 call 0x0011E570
        c.ecx = R32(0x921D6Cu);  // 004D5726 mov ecx, [0x00921D6C]
        c.eax = R32(c.ecx + 0x858u);  // 004D572C mov eax, [ecx+0x858]
        c.esp = c.esp + 0x8u;  // 004D5732 add esp, 0x08
        if (c.esi != c.eax) goto loc_004D5554;  // 004D5737 jnz 0x004D5554
        goto loc_004D5F49;  // 004D573D jmp 0x004D5F49
    }
    c.edx = c.esp + 0x6Cu;  // 004D5742 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 004D5746 push edx
    c.ecx = c.esp + 0x10u;  // 004D5747 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5750);  // 004D574B call 0x00119C90
    Push(c, 0x7FD18Cu);  // 004D5750 push 0x7FD18C
    Push(c, c.eax);  // 004D5755 push eax
    W32(c.esp + 0xA4u, 0x6u);  // 004D5756 mov dword ptr [esp+0xA4], 0x06
    CallAt(c, 0x0011D7C0, 0x004D5766);  // 004D5761 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5766 add esp, 0x08
    c.ecx = c.esp + 0x6Cu;  // 004D5769 lea ecx, [esp+0x6C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D576D mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D576F mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D577B);  // 004D5776 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D577D jz 0x004D57AF
        c.eax = c.esp + 0xCu;  // 004D577F lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5783 push eax
        Push(c, c.esi);  // 004D5784 push esi
        CallAt(c, R32(0x922888u), 0x004D578B);  // 004D5785 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D578B add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D578E mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5793 push eax
        Push(c, c.ecx);  // 004D5794 push ecx
        c.eax = c.esp;  // 004D5795 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5797 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D579B mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D57A2);  // 004D579D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004D57A2 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 004D57A5 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004D57A9 push ecx
        goto loc_004D584C;  // 004D57AA jmp 0x004D584C
    }
    c.edx = c.esp + 0x34u;  // 004D57AF lea edx, [esp+0x34]
    Push(c, c.edx);  // 004D57B3 push edx
    c.ecx = c.esp + 0x10u;  // 004D57B4 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D57BD);  // 004D57B8 call 0x00119C90
    Push(c, 0x7FF11Cu);  // 004D57BD push 0x7FF11C
    Push(c, c.eax);  // 004D57C2 push eax
    W32(c.esp + 0xA4u, 0x7u);  // 004D57C3 mov dword ptr [esp+0xA4], 0x07
    CallAt(c, 0x0011D7C0, 0x004D57D3);  // 004D57CE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D57D3 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 004D57D6 lea ecx, [esp+0x34]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D57DA mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D57DC mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D57E8);  // 004D57E3 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5887;  // 004D57EA jz 0x004D5887
    c.eax = c.esp + 0xCu;  // 004D57F0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D57F4 push eax
    Push(c, c.esi);  // 004D57F5 push esi
    CallAt(c, R32(0x922888u), 0x004D57FC);  // 004D57F6 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D57FC add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D57FF mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5804 push eax
    Push(c, c.ecx);  // 004D5805 push ecx
    c.eax = c.esp;  // 004D5806 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5808 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D580C mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5813);  // 004D580E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004D5813 add esp, 0x08
    c.ecx = c.esp + 0x80u;  // 004D5816 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 004D581D push ecx
    c.ecx = c.esp + 0x10u;  // 004D581E lea ecx, [esp+0x10]
    CallAt(c, 0x0011B7F0, 0x004D5827);  // 004D5822 call 0x0011B7F0
    c.eax = R32(c.eax);  // 004D5827 mov eax, [eax]
    if (c.eax == R32(0x922EC0u)) goto loc_004D586C;  // 004D582F jz 0x004D586C
    c.edx = c.esp + 0x84u;  // 004D5831 lea edx, [esp+0x84]
    Push(c, c.edx);  // 004D5838 push edx
    c.ecx = c.esp + 0x10u;  // 004D5839 lea ecx, [esp+0x10]
    CallAt(c, 0x0011B7F0, 0x004D5842);  // 004D583D call 0x0011B7F0
    if (R32(c.eax) == 0x0u) goto loc_004D586C;  // 004D5845 jz 0x004D586C
    c.eax = c.esp + 0xCu;  // 004D5847 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D584B push eax
loc_004D584C:
    Push(c, c.ecx);  // 004D584C push ecx
    c.eax = c.esp;  // 004D584D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D584F mov [esp+0x18], esp
    Push(c, 0x4B7600u);  // 004D5853 push 0x4B7600
    Push(c, 0x0u);  // 004D5858 push 0x00
    Push(c, 0x0u);  // 004D585A push 0x00
    Push(c, 0x0u);  // 004D585C push 0x00
    Push(c, 0x0u);  // 004D585E push 0x00
    W32(c.eax, c.esi);  // 004D5860 mov [eax], esi
    CallAt(c, 0x004B04F0, 0x004D5867);  // 004D5862 call 0x004B04F0
    goto loc_004D5F46;  // 004D5867 jmp 0x004D5F46
loc_004D586C:
    c.ecx = c.esp + 0x10u;  // 004D586C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004D5870 push ecx
    c.ecx = c.esp + 0x10u;  // 004D5871 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, 0x1u);  // 004D5875 mov dword ptr [esp+0x14], 0x01
    CallAt(c, 0x0011B7D0, 0x004D5882);  // 004D587D call 0x0011B7D0
    goto loc_004D5F49;  // 004D5882 jmp 0x004D5F49
loc_004D5887:
    c.edx = c.esp + 0x3Cu;  // 004D5887 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D588B push edx
    c.ecx = c.esp + 0x10u;  // 004D588C lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5895);  // 004D5890 call 0x00119C90
    Push(c, 0x7FF110u);  // 004D5895 push 0x7FF110
    Push(c, c.eax);  // 004D589A push eax
    W32(c.esp + 0xA4u, 0x8u);  // 004D589B mov dword ptr [esp+0xA4], 0x08
    CallAt(c, 0x0011D7C0, 0x004D58AB);  // 004D58A6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D58AB add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 004D58AE lea ecx, [esp+0x3C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D58B2 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D58B4 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D58C0);  // 004D58BB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D58C2 jz 0x004D5948
        c.eax = c.esp + 0xCu;  // 004D58C8 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D58CC push eax
        Push(c, c.esi);  // 004D58CD push esi
        CallAt(c, R32(0x922888u), 0x004D58D4);  // 004D58CE call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D58D4 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D58D7 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D58DC push eax
        Push(c, c.ecx);  // 004D58DD push ecx
        c.eax = c.esp;  // 004D58DE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D58E0 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D58E4 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D58EB);  // 004D58E6 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004D58EB add esp, 0x08
        c.ecx = c.esp + 0x88u;  // 004D58EE lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 004D58F5 push ecx
        c.ecx = c.esp + 0x10u;  // 004D58F6 lea ecx, [esp+0x10]
        CallAt(c, 0x0011B7F0, 0x004D58FF);  // 004D58FA call 0x0011B7F0
        c.eax = R32(c.eax);  // 004D58FF mov eax, [eax]
        if (c.eax != R32(0x922EC0u)) {  // 004D5907 jz 0x004D5923
            c.edx = c.esp + 0x8Cu;  // 004D5909 lea edx, [esp+0x8C]
            Push(c, c.edx);  // 004D5910 push edx
            c.ecx = c.esp + 0x10u;  // 004D5911 lea ecx, [esp+0x10]
            CallAt(c, 0x0011B7F0, 0x004D591A);  // 004D5915 call 0x0011B7F0
            if (R32(c.eax) != 0x0u) goto loc_004D5F49;  // 004D591D jnz 0x004D5F49
        }
        c.eax = c.esp + 0xCu;  // 004D5923 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5927 push eax
        Push(c, c.ecx);  // 004D5928 push ecx
        c.eax = c.esp;  // 004D5929 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D592B mov [esp+0x18], esp
        Push(c, 0x4D4400u);  // 004D592F push 0x4D4400
        Push(c, 0x0u);  // 004D5934 push 0x00
        Push(c, 0x0u);  // 004D5936 push 0x00
        Push(c, 0x0u);  // 004D5938 push 0x00
        Push(c, 0x0u);  // 004D593A push 0x00
        W32(c.eax, c.esi);  // 004D593C mov [eax], esi
        CallAt(c, 0x004B04F0, 0x004D5943);  // 004D593E call 0x004B04F0
        goto loc_004D5F46;  // 004D5943 jmp 0x004D5F46
    }
    c.ecx = c.esp + 0x68u;  // 004D5948 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004D594C push ecx
    c.ecx = c.esp + 0x10u;  // 004D594D lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5956);  // 004D5951 call 0x00119C90
    Push(c, 0x7FF100u);  // 004D5956 push 0x7FF100
    Push(c, c.eax);  // 004D595B push eax
    W32(c.esp + 0xA4u, 0x9u);  // 004D595C mov dword ptr [esp+0xA4], 0x09
    CallAt(c, 0x0011D7C0, 0x004D596C);  // 004D5967 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D596C add esp, 0x08
    c.ecx = c.esp + 0x68u;  // 004D596F lea ecx, [esp+0x68]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5973 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5975 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5981);  // 004D597C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5983 jz 0x004D59FF
        c.edx = c.esp + 0xCu;  // 004D5985 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D5989 push edx
        Push(c, c.esi);  // 004D598A push esi
        CallAt(c, R32(0x922888u), 0x004D5991);  // 004D598B call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5991 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5994 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5999 push eax
        Push(c, c.ecx);  // 004D599A push ecx
        c.eax = c.esp;  // 004D599B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D599D mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D59A1 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D59A8);  // 004D59A3 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004D59A8 add esp, 0x08
        c.eax = c.esp + 0x20u;  // 004D59AB lea eax, [esp+0x20]
        Push(c, c.eax);  // 004D59AF push eax
        c.ecx = c.esp + 0x10u;  // 004D59B0 lea ecx, [esp+0x10]
        CallAt(c, 0x0011B7F0, 0x004D59B9);  // 004D59B4 call 0x0011B7F0
        c.eax = R32(c.eax);  // 004D59B9 mov eax, [eax]
        if (c.eax != R32(0x922EC0u)) {  // 004D59C1 jz 0x004D59DA
            c.ecx = c.esp + 0x14u;  // 004D59C3 lea ecx, [esp+0x14]
            Push(c, c.ecx);  // 004D59C7 push ecx
            c.ecx = c.esp + 0x10u;  // 004D59C8 lea ecx, [esp+0x10]
            CallAt(c, 0x0011B7F0, 0x004D59D1);  // 004D59CC call 0x0011B7F0
            if (R32(c.eax) != 0x0u) goto loc_004D5F49;  // 004D59D4 jnz 0x004D5F49
        }
        c.edx = c.esp + 0xCu;  // 004D59DA lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D59DE push edx
        Push(c, c.ecx);  // 004D59DF push ecx
        c.eax = c.esp;  // 004D59E0 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D59E2 mov [esp+0x18], esp
        Push(c, 0x4B76E0u);  // 004D59E6 push 0x4B76E0
        Push(c, 0x0u);  // 004D59EB push 0x00
        Push(c, 0x0u);  // 004D59ED push 0x00
        Push(c, 0x0u);  // 004D59EF push 0x00
        Push(c, 0x0u);  // 004D59F1 push 0x00
        W32(c.eax, c.esi);  // 004D59F3 mov [eax], esi
        CallAt(c, 0x004B04F0, 0x004D59FA);  // 004D59F5 call 0x004B04F0
        goto loc_004D5F46;  // 004D59FA jmp 0x004D5F46
    }
    c.eax = c.esp + 0x44u;  // 004D59FF lea eax, [esp+0x44]
    Push(c, c.eax);  // 004D5A03 push eax
    c.ecx = c.esp + 0x10u;  // 004D5A04 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5A0D);  // 004D5A08 call 0x00119C90
    Push(c, 0x7FE754u);  // 004D5A0D push 0x7FE754
    Push(c, c.eax);  // 004D5A12 push eax
    W32(c.esp + 0xA4u, 0xAu);  // 004D5A13 mov dword ptr [esp+0xA4], 0x0A
    CallAt(c, 0x0011D7C0, 0x004D5A23);  // 004D5A1E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5A23 add esp, 0x08
    c.ecx = c.esp + 0x44u;  // 004D5A26 lea ecx, [esp+0x44]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5A2A mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5A2C mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5A38);  // 004D5A33 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 004D5A3A lea ecx, [esp+0x0C]
    if (ua != 0) {  // 004D5A3E jz 0x004D5A8F
        Push(c, c.ecx);  // 004D5A40 push ecx
        Push(c, c.esi);  // 004D5A41 push esi
        CallAt(c, R32(0x922888u), 0x004D5A48);  // 004D5A42 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5A48 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5A4B mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5A50 push eax
        Push(c, c.ecx);  // 004D5A51 push ecx
        c.eax = c.esp;  // 004D5A52 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5A54 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5A58 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5A5F);  // 004D5A5A call 0x0011E570
        c.edx = c.esp + 0xACu;  // 004D5A5F lea edx, [esp+0xAC]
        Push(c, 0x7FE754u);  // 004D5A66 push 0x7FE754
        Push(c, c.edx);  // 004D5A6B push edx
        CallAt(c, 0x0011A780, 0x004D5A71);  // 004D5A6C call 0x0011A780
        c.esp = c.esp + 0xCu;  // 004D5A71 add esp, 0x0C
        c.eax = c.esp;  // 004D5A74 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004D5A76 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004D5A7A mov [eax], esi
        CallAt(c, 0x001297F0, 0x004D5A81);  // 004D5A7C call 0x001297F0
        c.esp = c.esp + 0x4u;  // 004D5A81 add esp, 0x04
        W32(c.eax, 0x0u);  // 004D5A84 mov dword ptr [eax], 0x00
        goto loc_004D5F49;  // 004D5A8A jmp 0x004D5F49
    }
    c.eax = c.esp + 0x78u;  // 004D5A8F lea eax, [esp+0x78]
    Push(c, c.eax);  // 004D5A93 push eax
    CallAt(c, 0x00119C90, 0x004D5A99);  // 004D5A94 call 0x00119C90
    Push(c, 0x7FF0F4u);  // 004D5A99 push 0x7FF0F4
    Push(c, c.eax);  // 004D5A9E push eax
    W32(c.esp + 0xA4u, 0xBu);  // 004D5A9F mov dword ptr [esp+0xA4], 0x0B
    CallAt(c, 0x0011D7C0, 0x004D5AAF);  // 004D5AAA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5AAF add esp, 0x08
    c.ecx = c.esp + 0x78u;  // 004D5AB2 lea ecx, [esp+0x78]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5AB6 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5AB8 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5AC4);  // 004D5ABF call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 004D5AC6 lea ecx, [esp+0x0C]
    if (ua == 0) goto loc_004D5B14;  // 004D5ACA jz 0x004D5B14
    Push(c, c.ecx);  // 004D5ACC push ecx
    Push(c, c.esi);  // 004D5ACD push esi
    CallAt(c, R32(0x922888u), 0x004D5AD4);  // 004D5ACE call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5AD4 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5AD7 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5ADC push eax
    Push(c, c.ecx);  // 004D5ADD push ecx
    c.eax = c.esp;  // 004D5ADE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5AE0 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5AE4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5AEB);  // 004D5AE6 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D5AEB mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D5AF0 add esp, 0x08
    if (c.eax != 0) {  // 004D5AF5 jz 0x004D5AFC
        c.eax = c.eax + 0x4u;  // 004D5AF7 add eax, 0x04
        goto loc_004D5AFE;  // 004D5AFA jmp 0x004D5AFE
    }
    c.eax = 0u;  // 004D5AFC xor eax, eax
loc_004D5AFE:
    c.eax = R32(c.eax);  // 004D5AFE mov eax, [eax]
    Push(c, 0x674430F8u);  // 004D5B00 push 0x674430F8
    Push(c, c.eax);  // 004D5B05 push eax
    CallAt(c, R32(0x9221A4u), 0x004D5B0C);  // 004D5B06 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D5B0C add esp, 0x08
    goto loc_004D5F49;  // 004D5B0F jmp 0x004D5F49
loc_004D5B14:
    c.edx = c.esp + 0x4Cu;  // 004D5B14 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004D5B18 push edx
    CallAt(c, 0x00119C90, 0x004D5B1E);  // 004D5B19 call 0x00119C90
    Push(c, 0x7FF0E8u);  // 004D5B1E push 0x7FF0E8
    Push(c, c.eax);  // 004D5B23 push eax
    W32(c.esp + 0xA4u, 0xCu);  // 004D5B24 mov dword ptr [esp+0xA4], 0x0C
    CallAt(c, 0x0011D7C0, 0x004D5B34);  // 004D5B2F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5B34 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 004D5B37 lea ecx, [esp+0x4C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5B3B mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5B3D mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5B49);  // 004D5B44 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5B99;  // 004D5B4B jz 0x004D5B99
    c.eax = c.esp + 0xCu;  // 004D5B4D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D5B51 push eax
    Push(c, c.esi);  // 004D5B52 push esi
    CallAt(c, R32(0x922888u), 0x004D5B59);  // 004D5B53 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5B59 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5B5C mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5B61 push eax
    Push(c, c.ecx);  // 004D5B62 push ecx
    c.eax = c.esp;  // 004D5B63 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5B65 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5B69 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5B70);  // 004D5B6B call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D5B70 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D5B75 add esp, 0x08
    if (c.eax != 0) {  // 004D5B7A jz 0x004D5B81
        c.eax = c.eax + 0x4u;  // 004D5B7C add eax, 0x04
        goto loc_004D5B83;  // 004D5B7F jmp 0x004D5B83
    }
    c.eax = 0u;  // 004D5B81 xor eax, eax
loc_004D5B83:
    c.eax = R32(c.eax);  // 004D5B83 mov eax, [eax]
    Push(c, 0x674450F8u);  // 004D5B85 push 0x674450F8
    Push(c, c.eax);  // 004D5B8A push eax
    CallAt(c, R32(0x9221A4u), 0x004D5B91);  // 004D5B8B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D5B91 add esp, 0x08
    goto loc_004D5F49;  // 004D5B94 jmp 0x004D5F49
loc_004D5B99:
    c.ecx = c.esp + 0x24u;  // 004D5B99 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004D5B9D push ecx
    c.ecx = c.esp + 0x10u;  // 004D5B9E lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5BA7);  // 004D5BA2 call 0x00119C90
    Push(c, 0x7FF0DCu);  // 004D5BA7 push 0x7FF0DC
    Push(c, c.eax);  // 004D5BAC push eax
    W32(c.esp + 0xA4u, 0xDu);  // 004D5BAD mov dword ptr [esp+0xA4], 0x0D
    CallAt(c, 0x0011D7C0, 0x004D5BBD);  // 004D5BB8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5BBD add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004D5BC0 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5BC4 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5BC6 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5BD2);  // 004D5BCD call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5C22;  // 004D5BD4 jz 0x004D5C22
    c.edx = c.esp + 0xCu;  // 004D5BD6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004D5BDA push edx
    Push(c, c.esi);  // 004D5BDB push esi
    CallAt(c, R32(0x922888u), 0x004D5BE2);  // 004D5BDC call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5BE2 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5BE5 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5BEA push eax
    Push(c, c.ecx);  // 004D5BEB push ecx
    c.eax = c.esp;  // 004D5BEC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5BEE mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5BF2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5BF9);  // 004D5BF4 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D5BF9 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D5BFE add esp, 0x08
    if (c.eax != 0) {  // 004D5C03 jz 0x004D5C0A
        c.eax = c.eax + 0x4u;  // 004D5C05 add eax, 0x04
        goto loc_004D5C0C;  // 004D5C08 jmp 0x004D5C0C
    }
    c.eax = 0u;  // 004D5C0A xor eax, eax
loc_004D5C0C:
    c.eax = R32(c.eax);  // 004D5C0C mov eax, [eax]
    Push(c, 0xF9A6C795u);  // 004D5C0E push 0xF9A6C795
    Push(c, c.eax);  // 004D5C13 push eax
    CallAt(c, R32(0x9221A4u), 0x004D5C1A);  // 004D5C14 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D5C1A add esp, 0x08
    goto loc_004D5F49;  // 004D5C1D jmp 0x004D5F49
loc_004D5C22:
    c.eax = c.esp + 0x54u;  // 004D5C22 lea eax, [esp+0x54]
    Push(c, c.eax);  // 004D5C26 push eax
    c.ecx = c.esp + 0x10u;  // 004D5C27 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5C30);  // 004D5C2B call 0x00119C90
    Push(c, 0x7FE728u);  // 004D5C30 push 0x7FE728
    Push(c, c.eax);  // 004D5C35 push eax
    W32(c.esp + 0xA4u, 0xEu);  // 004D5C36 mov dword ptr [esp+0xA4], 0x0E
    CallAt(c, 0x0011D7C0, 0x004D5C46);  // 004D5C41 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5C46 add esp, 0x08
    c.ecx = c.esp + 0x54u;  // 004D5C49 lea ecx, [esp+0x54]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5C4D mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5C4F mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5C5B);  // 004D5C56 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 004D5C5D lea ecx, [esp+0x0C]
    if (ua != 0) {  // 004D5C61 jz 0x004D5C9A
        Push(c, c.ecx);  // 004D5C63 push ecx
        Push(c, c.esi);  // 004D5C64 push esi
        CallAt(c, R32(0x922888u), 0x004D5C6B);  // 004D5C65 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5C6B add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5C6E mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5C73 push eax
        Push(c, c.ecx);  // 004D5C74 push ecx
        c.eax = c.esp;  // 004D5C75 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5C77 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5C7B mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5C82);  // 004D5C7D call 0x0011E570
        c.esp = c.esp + 0x4u;  // 004D5C82 add esp, 0x04
        c.eax = c.esp;  // 004D5C85 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004D5C87 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004D5C8B mov [eax], esi
        CallAt(c, 0x004B3E80, 0x004D5C92);  // 004D5C8D call 0x004B3E80
        c.esp = c.esp + 0x4u;  // 004D5C92 add esp, 0x04
        goto loc_004D5F49;  // 004D5C95 jmp 0x004D5F49
    }
    c.edx = c.esp + 0x64u;  // 004D5C9A lea edx, [esp+0x64]
    Push(c, c.edx);  // 004D5C9E push edx
    CallAt(c, 0x00119C90, 0x004D5CA4);  // 004D5C9F call 0x00119C90
    Push(c, 0x7FE718u);  // 004D5CA4 push 0x7FE718
    Push(c, c.eax);  // 004D5CA9 push eax
    W32(c.esp + 0xA4u, 0xFu);  // 004D5CAA mov dword ptr [esp+0xA4], 0x0F
    CallAt(c, 0x0011D7C0, 0x004D5CBA);  // 004D5CB5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5CBA add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 004D5CBD lea ecx, [esp+0x64]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5CC1 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5CC3 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5CCF);  // 004D5CCA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5CD1 jz 0x004D5D0E
        c.eax = c.esp + 0xCu;  // 004D5CD3 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5CD7 push eax
        Push(c, c.esi);  // 004D5CD8 push esi
        CallAt(c, R32(0x922888u), 0x004D5CDF);  // 004D5CD9 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5CDF add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5CE2 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5CE7 push eax
        Push(c, c.ecx);  // 004D5CE8 push ecx
        c.eax = c.esp;  // 004D5CE9 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5CEB mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5CEF mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5CF6);  // 004D5CF1 call 0x0011E570
        c.esp = c.esp + 0x4u;  // 004D5CF6 add esp, 0x04
        c.eax = c.esp;  // 004D5CF9 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004D5CFB mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004D5CFF mov [eax], esi
        CallAt(c, 0x004B7930, 0x004D5D06);  // 004D5D01 call 0x004B7930
        c.esp = c.esp + 0x4u;  // 004D5D06 add esp, 0x04
        goto loc_004D5F49;  // 004D5D09 jmp 0x004D5F49
    }
    c.ecx = c.esp + 0x5Cu;  // 004D5D0E lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004D5D12 push ecx
    c.ecx = c.esp + 0x10u;  // 004D5D13 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5D1C);  // 004D5D17 call 0x00119C90
    Push(c, 0x7FE734u);  // 004D5D1C push 0x7FE734
    Push(c, c.eax);  // 004D5D21 push eax
    W32(c.esp + 0xA4u, 0x10u);  // 004D5D22 mov dword ptr [esp+0xA4], 0x10
    CallAt(c, 0x0011D7C0, 0x004D5D32);  // 004D5D2D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5D32 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 004D5D35 lea ecx, [esp+0x5C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5D39 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5D3B mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5D47);  // 004D5D42 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5D49 jz 0x004D5D88
        c.edx = c.esp + 0xCu;  // 004D5D4B lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D5D4F push edx
        Push(c, c.esi);  // 004D5D50 push esi
        CallAt(c, R32(0x922888u), 0x004D5D57);  // 004D5D51 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5D57 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5D5A mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5D5F push eax
        Push(c, c.ecx);  // 004D5D60 push ecx
        c.eax = c.esp;  // 004D5D61 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5D63 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5D67 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5D6E);  // 004D5D69 call 0x0011E570
        LoadSS(c, 0, R32(0x83ECE8u));  // 004D5D6E movss xmm0, dword ptr [0x0083ECE8]
        c.esp = c.esp + 0x8u;  // 004D5D76 add esp, 0x08
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004D5D79 movss [esp+0x28], xmm0
        c.eax = c.esp + 0x28u;  // 004D5D7F lea eax, [esp+0x28]
        goto loc_004D5F2A;  // 004D5D83 jmp 0x004D5F2A
    }
    c.ecx = c.esp + 0x30u;  // 004D5D88 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004D5D8C push ecx
    c.ecx = c.esp + 0x10u;  // 004D5D8D lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5D96);  // 004D5D91 call 0x00119C90
    Push(c, 0x7FF0D0u);  // 004D5D96 push 0x7FF0D0
    Push(c, c.eax);  // 004D5D9B push eax
    W32(c.esp + 0xA4u, 0x11u);  // 004D5D9C mov dword ptr [esp+0xA4], 0x11
    CallAt(c, 0x0011D7C0, 0x004D5DAC);  // 004D5DA7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5DAC add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 004D5DAF lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5DB3 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5DB5 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5DC1);  // 004D5DBC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5DC3 jz 0x004D5E16
        c.edx = c.esp + 0xCu;  // 004D5DC5 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D5DC9 push edx
        Push(c, c.esi);  // 004D5DCA push esi
        CallAt(c, R32(0x922888u), 0x004D5DD1);  // 004D5DCB call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5DD1 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5DD4 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5DD9 push eax
        Push(c, c.ecx);  // 004D5DDA push ecx
        c.eax = c.esp;  // 004D5DDB mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5DDD mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5DE1 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5DE8);  // 004D5DE3 call 0x0011E570
        c.eax = R32(0x921D6Cu);  // 004D5DE8 mov eax, [0x00921D6C]
        c.ecx = R32(c.eax + 0x8FCu);  // 004D5DED mov ecx, [eax+0x8FC]
        c.esp = c.esp + 0x8u;  // 004D5DF3 add esp, 0x08
        if (c.ecx != 0) goto loc_004D5F49;  // 004D5DF8 jnz 0x004D5F49
        LoadSS(c, 0, R32(0x83EC9Cu));  // 004D5DFE movss xmm0, dword ptr [0x0083EC9C]
        c.ecx = c.esp + 0x38u;  // 004D5E06 lea ecx, [esp+0x38]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004D5E0A movss [esp+0x38], xmm0
        Push(c, c.ecx);  // 004D5E10 push ecx
        goto loc_004D5F2B;  // 004D5E11 jmp 0x004D5F2B
    }
    c.edx = c.esp + 0x40u;  // 004D5E16 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004D5E1A push edx
    c.ecx = c.esp + 0x10u;  // 004D5E1B lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5E24);  // 004D5E1F call 0x00119C90
    Push(c, 0x7FF0C4u);  // 004D5E24 push 0x7FF0C4
    Push(c, c.eax);  // 004D5E29 push eax
    W32(c.esp + 0xA4u, 0x12u);  // 004D5E2A mov dword ptr [esp+0xA4], 0x12
    CallAt(c, 0x0011D7C0, 0x004D5E3A);  // 004D5E35 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5E3A add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 004D5E3D lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5E41 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5E43 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5E4F);  // 004D5E4A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5E51 jz 0x004D5EA5
        c.eax = c.esp + 0xCu;  // 004D5E53 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5E57 push eax
        Push(c, c.esi);  // 004D5E58 push esi
        CallAt(c, R32(0x922888u), 0x004D5E5F);  // 004D5E59 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5E5F add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5E62 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5E67 push eax
        Push(c, c.ecx);  // 004D5E68 push ecx
        c.eax = c.esp;  // 004D5E69 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5E6B mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5E6F mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5E76);  // 004D5E71 call 0x0011E570
        c.ecx = R32(0x921D6Cu);  // 004D5E76 mov ecx, [0x00921D6C]
        c.eax = R32(c.ecx + 0x868u);  // 004D5E7C mov eax, [ecx+0x868]
        c.esp = c.esp + 0x8u;  // 004D5E82 add esp, 0x08
        if (c.eax != 0) goto loc_004D5F49;  // 004D5E87 jnz 0x004D5F49
        LoadSS(c, 0, R32(0x83EC9Cu));  // 004D5E8D movss xmm0, dword ptr [0x0083EC9C]
        c.edx = c.esp + 0x48u;  // 004D5E95 lea edx, [esp+0x48]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004D5E99 movss [esp+0x48], xmm0
        Push(c, c.edx);  // 004D5E9F push edx
        goto loc_004D5F2B;  // 004D5EA0 jmp 0x004D5F2B
    }
    c.eax = c.esp + 0x1Cu;  // 004D5EA5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004D5EA9 push eax
    c.ecx = c.esp + 0x10u;  // 004D5EAA lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5EB3);  // 004D5EAE call 0x00119C90
    Push(c, 0x7FF0B8u);  // 004D5EB3 push 0x7FF0B8
    Push(c, c.eax);  // 004D5EB8 push eax
    W32(c.esp + 0xA4u, 0x13u);  // 004D5EB9 mov dword ptr [esp+0xA4], 0x13
    CallAt(c, 0x0011D7C0, 0x004D5EC9);  // 004D5EC4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5EC9 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004D5ECC lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5ED0 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5ED2 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5EDE);  // 004D5ED9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5F49;  // 004D5EE0 jz 0x004D5F49
    c.ecx = c.esp + 0xCu;  // 004D5EE2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004D5EE6 push ecx
    Push(c, c.esi);  // 004D5EE7 push esi
    CallAt(c, R32(0x922888u), 0x004D5EEE);  // 004D5EE8 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5EEE add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5EF1 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5EF6 push eax
    Push(c, c.ecx);  // 004D5EF7 push ecx
    c.eax = c.esp;  // 004D5EF8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5EFA mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5EFE mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5F05);  // 004D5F00 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004D5F05 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8F8u);  // 004D5F0B mov eax, [edx+0x8F8]
    c.esp = c.esp + 0x8u;  // 004D5F11 add esp, 0x08
    if (c.eax != 0) goto loc_004D5F49;  // 004D5F16 jnz 0x004D5F49
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004D5F18 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004D5F20 movss [esp+0x18], xmm0
    c.eax = c.esp + 0x18u;  // 004D5F26 lea eax, [esp+0x18]
loc_004D5F2A:
    Push(c, c.eax);  // 004D5F2A push eax
loc_004D5F2B:
    Push(c, c.ecx);  // 004D5F2B push ecx
    c.eax = c.esp;  // 004D5F2C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5F2E mov [esp+0x18], esp
    Push(c, 0x4BECD0u);  // 004D5F32 push 0x4BECD0
    Push(c, 0x0u);  // 004D5F37 push 0x00
    Push(c, 0x0u);  // 004D5F39 push 0x00
    Push(c, 0x0u);  // 004D5F3B push 0x00
    Push(c, 0x0u);  // 004D5F3D push 0x00
    W32(c.eax, c.esi);  // 004D5F3F mov [eax], esi
    CallAt(c, 0x0045A920, 0x004D5F46);  // 004D5F41 call 0x0045A920
loc_004D5F46:
    c.esp = c.esp + 0x1Cu;  // 004D5F46 add esp, 0x1C
loc_004D5F49:
    c.ecx = R32(c.esp + 0xCu);  // 004D5F49 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004D5F4D push ecx
    Push(c, c.ecx);  // 004D5F4E push ecx
    c.eax = c.esp;  // 004D5F4F mov eax, esp
    c.edx = c.esp + 0x98u;  // 004D5F51 lea edx, [esp+0x98]
    W32(c.esp + 0x18u, c.esp);  // 004D5F58 mov [esp+0x18], esp
    Push(c, c.edx);  // 004D5F5C push edx
    W32(c.eax, c.esi);  // 004D5F5D mov [eax], esi
    CallAt(c, 0x004B7240, 0x004D5F64);  // 004D5F5F call 0x004B7240
    c.eax = R32(c.eax);  // 004D5F64 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 004D5F66 add esp, 0x0C
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 004D5F6B mov [esp+0x0C], eax
    if (ua != ub) goto loc_004D5310;  // 004D5F6F jnz 0x004D5310
    c.ecx = R32(c.esp + 0x94u);  // 004D5F75 mov ecx, [esp+0x94]
    c.edi = Pop(c);  // 004D5F7C pop edi
    c.esi = Pop(c);  // 004D5F7D pop esi
    W32(c.fs_base, c.ecx);  // 004D5F7E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D5F85 pop ebx
    c.esp = c.esp + 0x94u;  // 004D5F86 add esp, 0x94
    return Ret(c);  // 004D5F8C ret
loc_004D5F8D:
    c.eax = c.esp + 0xCu;  // 004D5F8D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D5F91 push eax
    Push(c, c.esi);  // 004D5F92 push esi
    CallAt(c, R32(0x922888u), 0x004D5F99);  // 004D5F93 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5F99 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5F9C mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5FA1 push eax
    Push(c, c.ecx);  // 004D5FA2 push ecx
    c.eax = c.esp;  // 004D5FA3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D5FA5 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004D5FA9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5FB0);  // 004D5FAB call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 004D5FB0 mov ecx, [esp+0x14]
    Push(c, 0xE1453A61u);  // 004D5FB4 push 0xE1453A61
    Push(c, c.ecx);  // 004D5FB9 push ecx
    c.edx = c.esp + 0x24u;  // 004D5FBA lea edx, [esp+0x24]
    Push(c, c.edx);  // 004D5FBE push edx
    CallAt(c, R32(0x922990u), 0x004D5FC5);  // 004D5FBF call [0x00922990]
    c.ecx = R32(c.esp + 0x20u);  // 004D5FC5 mov ecx, [esp+0x20]
    c.eax = R32(c.eax);  // 004D5FC9 mov eax, [eax]
    Push(c, 0xE087BE85u);  // 004D5FCB push 0xE087BE85
    Push(c, c.ecx);  // 004D5FD0 push ecx
    c.edx = c.esp + 0x3Cu;  // 004D5FD1 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D5FD5 push edx
    W32(c.esp + 0x38u, c.eax);  // 004D5FD6 mov [esp+0x38], eax
    CallAt(c, R32(0x922990u), 0x004D5FE0);  // 004D5FDA call [0x00922990]
    c.eax = R32(c.eax);  // 004D5FE0 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 004D5FE2 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004D5FE6 push ecx
    c.edx = c.esp + 0x40u;  // 004D5FE7 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004D5FEB push edx
    Push(c, c.esi);  // 004D5FEC push esi
    W32(c.esp + 0x48u, c.eax);  // 004D5FED mov [esp+0x48], eax
    CallAt(c, R32(0x922884u), 0x004D5FF7);  // 004D5FF1 call [0x00922884]
    c.eax = R32(c.esp + 0x38u);  // 004D5FF7 mov eax, [esp+0x38]
    Push(c, 0xE1453A61u);  // 004D5FFB push 0xE1453A61
    Push(c, c.eax);  // 004D6000 push eax
    c.ecx = c.esp + 0x48u;  // 004D6001 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004D6005 push ecx
    CallAt(c, R32(0x922990u), 0x004D600C);  // 004D6006 call [0x00922990]
    c.edx = R32(c.eax);  // 004D600C mov edx, [eax]
    c.esp = c.esp + 0x38u;  // 004D600E add esp, 0x38
    c.eax = c.esp + 0x18u;  // 004D6011 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004D6015 push eax
    Push(c, c.ecx);  // 004D6016 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004D6017 mov [esp+0x28], esp
    c.eax = c.esp;  // 004D601B mov eax, esp
    W32(c.esp + 0x20u, c.edx);  // 004D601D mov [esp+0x20], edx
    Push(c, 0x4D61B0u);  // 004D6021 push 0x4D61B0
    goto loc_004D5565;  // 004D6026 jmp 0x004D5565
loc_004D602B:
    c.eax = c.esp + 0xCu;  // 004D602B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D602F push eax
    goto loc_004D5559;  // 004D6030 jmp 0x004D5559
}

// BroLvl_tunisia_SkipToDropoff1 (004D6DB0): calls the script interface's GScr_GetVehicleNode ("targetname", "dkramer_18"), the script interface's ScrVehNode_GetOrigin, the script interface's Player_Teleport, the script interface's GScr_FindZone ("tunisia_zone03"), the script interface's GScr_FindZone ("tunisia_zone04"), the script interface's GScr_FindZone ("tunisia_zone05"), Scr_WaitOnObject (3 times), the script interface's GScr_GetVehicleNode ("targetname", "dkramer_60"), DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "dkramer_17"), DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "dkramer_59"), DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("player_tank"), the script interface's GScr_Delete, the script interface's GScr_GetVehicleNode ("targetname", "dkramer_18"), the script interface's ScrVehNode_GetOrigin ("stuart_tunisia", "player_tank", "v_stuart_mp"), the script interface's GScr_SpawnVehicle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_UseBy, BroLvl_tunisia_SkipToApplyDifficulty_WaitFrames_4B8990, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("deadtank1"), the script interface's GScr_GetEntArray ("deadtank2"), the script interface's GScr_GetEntArray ("deadhalftrack"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_m13_d1"), the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_m13_d1"), the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_M3A1_Halftrack_troop_d1_desert"), the script interface's ScrEnt_SetAngles, Scr_WaitTill, Scr_Wait, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x5C of an object it holds (the level object for a notify); threads of BroScr_TunisiaPanzerIVInit; in an SEH frame, its script strings released
void BroLvl_tunisia_SkipToDropoff1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004D6DB0 push 0xFFFFFFFF
    Push(c, 0x3454CDu);  // 004D6DB2 push 0x3454CD
    c.eax = R32(c.fs_base);  // 004D6DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D6DBD push eax
    W32(c.fs_base, c.esp);  // 004D6DBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004D6DC5 sub esp, 0x34
    Push(c, c.ebx);  // 004D6DC8 push ebx
    Push(c, c.ebp);  // 004D6DC9 push ebp
    Push(c, c.esi);  // 004D6DCA push esi
    Push(c, c.edi);  // 004D6DCB push edi
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004D6DCC or ebx, 0xFFFFFFFF
    Push(c, 0x82DDA8u);  // 004D6DCF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D6DD4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.ebx);  // 004D6DD8 mov [esp+0x14], ebx
    CallAt(c, 0x0011EB50, 0x004D6DE1);  // 004D6DDC call 0x0011EB50
    Push(c, 0x7FA8E8u);  // 004D6DE1 push 0x7FA8E8
    c.ecx = c.esp + 0x18u;  // 004D6DE6 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, 0x0u);  // 004D6DEA mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011EB50, 0x004D6DF7);  // 004D6DF2 call 0x0011EB50
    Push(c, 0x0u);  // 004D6DF7 push 0x00
    Push(c, 0x0u);  // 004D6DF9 push 0x00
    c.eax = c.esp + 0x20u;  // 004D6DFB lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D6DFF push eax
    c.ecx = c.esp + 0x20u;  // 004D6E00 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004D6E04 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 004D6E05 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221D0u), 0x004D6E10);  // 004D6E0A call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D6E10 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D6E13 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 004D6E17 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 004D6E1B mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004D6E25);  // 004D6E20 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D6E25 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D6E29 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D6E32);  // 004D6E2D call 0x0011D640
    c.edx = R32(c.esp + 0x10u);  // 004D6E32 mov edx, [esp+0x10]
    Push(c, c.edx);  // 004D6E36 push edx
    c.eax = c.esp + 0x30u;  // 004D6E37 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004D6E3B push eax
    CallAt(c, R32(0x922AF0u), 0x004D6E42);  // 004D6E3C call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D6E42 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004D6E44 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D6E48 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 004D6E4B mov [esp+0x2C], edx
    c.edx = R32(0x921D88u);  // 004D6E4F mov edx, [0x00921D88]
    c.eax = R32(c.eax + 0x8u);  // 004D6E55 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 004D6E58 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004D6E5C push ecx
    Push(c, c.edx);  // 004D6E5D push edx
    W32(c.esp + 0x38u, c.eax);  // 004D6E5E mov [esp+0x38], eax
    CallAt(c, R32(0x9227F4u), 0x004D6E68);  // 004D6E62 call [0x009227F4]
    c.esp = c.esp + 0x10u;  // 004D6E68 add esp, 0x10
    Push(c, 0x7FF204u);  // 004D6E6B push 0x7FF204
    c.ecx = c.esp + 0x1Cu;  // 004D6E70 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D6E79);  // 004D6E74 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004D6E79 lea eax, [esp+0x18]
    c.ebp = 0x2u;  // 004D6E7D mov ebp, 0x02
    Push(c, c.eax);  // 004D6E82 push eax
    W32(c.esp + 0x50u, c.ebp);  // 004D6E83 mov [esp+0x50], ebp
    CallAt(c, R32(0x922494u), 0x004D6E8D);  // 004D6E87 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D6E8D mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8B0u, c.eax);  // 004D6E93 mov [ecx+0x8B0], eax
    c.esp = c.esp + 0x4u;  // 004D6E99 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D6E9C lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D6EA0 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D6EA9);  // 004D6EA4 call 0x0011D640
    Push(c, 0x7FF1F4u);  // 004D6EA9 push 0x7FF1F4
    c.ecx = c.esp + 0x1Cu;  // 004D6EAE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D6EB7);  // 004D6EB2 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004D6EB7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D6EBB push edx
    W32(c.esp + 0x50u, 0x3u);  // 004D6EBC mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x922494u), 0x004D6ECA);  // 004D6EC4 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D6ECA mov ecx, [0x00921D6C]
    W32(c.ecx + 0x930u, c.eax);  // 004D6ED0 mov [ecx+0x930], eax
    c.esp = c.esp + 0x4u;  // 004D6ED6 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D6ED9 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D6EDD mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D6EE6);  // 004D6EE1 call 0x0011D640
    Push(c, 0x7FF1E4u);  // 004D6EE6 push 0x7FF1E4
    c.ecx = c.esp + 0x1Cu;  // 004D6EEB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D6EF4);  // 004D6EEF call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004D6EF4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D6EF8 push edx
    W32(c.esp + 0x50u, 0x4u);  // 004D6EF9 mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x922494u), 0x004D6F07);  // 004D6F01 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D6F07 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8A8u, c.eax);  // 004D6F0D mov [ecx+0x8A8], eax
    c.esp = c.esp + 0x4u;  // 004D6F13 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D6F16 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D6F1A mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D6F23);  // 004D6F1E call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004D6F23 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8B0u);  // 004D6F29 mov eax, [edx+0x8B0]
    Push(c, c.eax);  // 004D6F2F push eax
    CallAt(c, 0x0011E780, 0x004D6F35);  // 004D6F30 call 0x0011E780
    c.ecx = R32(0x921D6Cu);  // 004D6F35 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x930u);  // 004D6F3B mov edx, [ecx+0x930]
    Push(c, c.edx);  // 004D6F41 push edx
    CallAt(c, 0x0011E780, 0x004D6F47);  // 004D6F42 call 0x0011E780
    c.eax = R32(0x921D6Cu);  // 004D6F47 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8A8u);  // 004D6F4C mov ecx, [eax+0x8A8]
    Push(c, c.ecx);  // 004D6F52 push ecx
    CallAt(c, 0x0011E780, 0x004D6F58);  // 004D6F53 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004D6F58 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 004D6F5B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D6F60 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D6F69);  // 004D6F64 call 0x0011EB50
    Push(c, 0x7FF1D8u);  // 004D6F69 push 0x7FF1D8
    c.ecx = c.esp + 0x1Cu;  // 004D6F6E lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x5u);  // 004D6F72 mov dword ptr [esp+0x50], 0x05
    CallAt(c, 0x0011EB50, 0x004D6F7F);  // 004D6F7A call 0x0011EB50
    Push(c, 0x0u);  // 004D6F7F push 0x00
    Push(c, 0x0u);  // 004D6F81 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004D6F83 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D6F87 push edx
    c.eax = c.esp + 0x24u;  // 004D6F88 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004D6F8C push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 004D6F8D mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221D0u), 0x004D6F98);  // 004D6F92 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D6F98 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004D6F9B lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004D6F9F mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 004D6FA3 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x004D6FAD);  // 004D6FA8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D6FAD lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D6FB1 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D6FBA);  // 004D6FB5 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D6FBA mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D6FC0 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D6FC6 add esi, 0x90C
    ua = c.eax;
    c.edi = 0x1u;  // 004D6FCE mov edi, 0x01
    if (int32_t(ua) == 0) {  // 004D6FD3 jnbe 0x004D6FDF
        Push(c, 0x4u);  // 004D6FD5 push 0x04
        Push(c, c.edi);  // 004D6FD7 push edi
        c.ecx = c.esi;  // 004D6FD8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D6FDF);  // 004D6FDA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D6FDF mov esi, [esi]
    c.esi = R32(c.esi);  // 004D6FE1 mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 004D6FE3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004D6FE7 push ecx
    Push(c, c.esi);  // 004D6FE8 push esi
    CallAt(c, R32(0x92287Cu), 0x004D6FEF);  // 004D6FE9 call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004D6FEF mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D6FF5 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D6FFB add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D7001 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004D7006 jnbe 0x004D7012
        Push(c, 0x4u);  // 004D7008 push 0x04
        Push(c, c.edi);  // 004D700A push edi
        c.ecx = c.esi;  // 004D700B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D7012);  // 004D700D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D7012 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D7014 mov esi, [esi]
    Push(c, c.esi);  // 004D7016 push esi
    CallAt(c, 0x0011DB20, 0x004D701C);  // 004D7017 call 0x0011DB20
    c.esi = c.eax;  // 004D701C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D701E add esp, 0x04
    if (c.esi == 0) {  // 004D7023 jnz 0x004D702A
        c.esi = 0x922E94u;  // 004D7025 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D702A push 0xFD2768EA
    c.ecx = c.esi;  // 004D702F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D7036);  // 004D7031 call 0x0011DB70
    if (c.eax == 0) {  // 004D7038 jnz 0x004D7047
        Push(c, c.ebx);  // 004D703A push ebx
        Push(c, 0xFD2768EAu);  // 004D703B push 0xFD2768EA
        c.ecx = c.esi;  // 004D7040 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D7047);  // 004D7042 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 004D7047 mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 004D704B mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004D704D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D7053 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D7059 add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004D7061 jnbe 0x004D706D
        Push(c, 0x4u);  // 004D7063 push 0x04
        Push(c, c.edi);  // 004D7065 push edi
        c.ecx = c.esi;  // 004D7066 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D706D);  // 004D7068 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D706D mov esi, [esi]
    c.esi = R32(c.esi);  // 004D706F mov esi, [esi]
    Push(c, 0x10u);  // 004D7071 push 0x10
    CallAt(c, R32(0x922928u), 0x004D7079);  // 004D7073 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D7079 add esp, 0x04
    if (c.eax != 0) {  // 004D707E jz 0x004D7099
        W32(c.eax, 0x7F8F1Cu);  // 004D7080 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D7086 mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.esi);  // 004D708D mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D7090 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D7094 mov [eax+0x0C], ecx
        goto loc_004D709B;  // 004D7097 jmp 0x004D709B
    }
    c.eax = 0u;  // 004D7099 xor eax, eax
loc_004D709B:
    Push(c, 0x0u);  // 004D709B push 0x00
    Push(c, c.eax);  // 004D709D push eax
    Push(c, c.esi);  // 004D709E push esi
    Push(c, 0x0u);  // 004D709F push 0x00
    Push(c, 0x0u);  // 004D70A1 push 0x00
    Push(c, 0x0u);  // 004D70A3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D70AB);  // 004D70A5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D70AB add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D70AE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D70B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D70BC);  // 004D70B7 call 0x0011EB50
    Push(c, 0x7FF1CCu);  // 004D70BC push 0x7FF1CC
    c.ecx = c.esp + 0x1Cu;  // 004D70C1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x7u);  // 004D70C5 mov dword ptr [esp+0x50], 0x07
    CallAt(c, 0x0011EB50, 0x004D70D2);  // 004D70CD call 0x0011EB50
    Push(c, 0x0u);  // 004D70D2 push 0x00
    Push(c, 0x0u);  // 004D70D4 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004D70D6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D70DA push edx
    c.eax = c.esp + 0x24u;  // 004D70DB lea eax, [esp+0x24]
    Push(c, c.eax);  // 004D70DF push eax
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 004D70E0 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x9221D0u), 0x004D70EB);  // 004D70E5 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D70EB add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004D70EE lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004D70F2 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 004D70F6 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011D640, 0x004D7100);  // 004D70FB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D7100 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D7104 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D710D);  // 004D7108 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D710D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D7113 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D7119 add esi, 0x90C
    if (c.eax <= c.edi) {  // 004D7121 jnbe 0x004D712D
        Push(c, 0x5u);  // 004D7123 push 0x05
        Push(c, c.ebp);  // 004D7125 push ebp
        c.ecx = c.esi;  // 004D7126 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D712D);  // 004D7128 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D712D mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 004D712F lea ecx, [esp+0x10]
    c.esi = c.esi + 0x4u;  // 004D7133 add esi, 0x04
    c.esi = R32(c.esi);  // 004D7136 mov esi, [esi]
    Push(c, c.ecx);  // 004D7138 push ecx
    Push(c, c.esi);  // 004D7139 push esi
    CallAt(c, R32(0x92287Cu), 0x004D7140);  // 004D713A call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004D7140 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D7146 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D714C add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D7152 add esp, 0x08
    if (c.eax <= c.edi) {  // 004D7157 jnbe 0x004D7163
        Push(c, 0x5u);  // 004D7159 push 0x05
        Push(c, c.ebp);  // 004D715B push ebp
        c.ecx = c.esi;  // 004D715C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D7163);  // 004D715E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D7163 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D7165 add eax, 0x04
    c.eax = R32(c.eax);  // 004D7168 mov eax, [eax]
    Push(c, c.eax);  // 004D716A push eax
    CallAt(c, 0x0011DB20, 0x004D7170);  // 004D716B call 0x0011DB20
    c.esi = c.eax;  // 004D7170 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D7172 add esp, 0x04
    if (c.esi == 0) {  // 004D7177 jnz 0x004D717E
        c.esi = 0x922E94u;  // 004D7179 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D717E push 0xFD2768EA
    c.ecx = c.esi;  // 004D7183 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D718A);  // 004D7185 call 0x0011DB70
    if (c.eax == 0) {  // 004D718C jnz 0x004D719B
        Push(c, c.ebx);  // 004D718E push ebx
        Push(c, 0xFD2768EAu);  // 004D718F push 0xFD2768EA
        c.ecx = c.esi;  // 004D7194 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D719B);  // 004D7196 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 004D719B mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 004D719F mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004D71A1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D71A7 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D71AD add esi, 0x90C
    if (c.eax <= c.edi) {  // 004D71B5 jnbe 0x004D71C1
        Push(c, 0x5u);  // 004D71B7 push 0x05
        Push(c, c.ebp);  // 004D71B9 push ebp
        c.ecx = c.esi;  // 004D71BA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D71C1);  // 004D71BC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D71C1 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004D71C3 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004D71C6 add eax, 0x04
    Push(c, 0x10u);  // 004D71C9 push 0x10
    CallAt(c, R32(0x922928u), 0x004D71D1);  // 004D71CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D71D1 add esp, 0x04
    if (c.eax != 0) {  // 004D71D6 jz 0x004D71F1
        W32(c.eax, 0x7F8F1Cu);  // 004D71D8 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D71DE mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.esi);  // 004D71E5 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D71E8 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D71EC mov [eax+0x0C], ecx
        goto loc_004D71F3;  // 004D71EF jmp 0x004D71F3
    }
    c.eax = 0u;  // 004D71F1 xor eax, eax
loc_004D71F3:
    Push(c, 0x0u);  // 004D71F3 push 0x00
    Push(c, c.eax);  // 004D71F5 push eax
    Push(c, c.esi);  // 004D71F6 push esi
    Push(c, 0x0u);  // 004D71F7 push 0x00
    Push(c, 0x0u);  // 004D71F9 push 0x00
    Push(c, 0x0u);  // 004D71FB push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D7203);  // 004D71FD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D7203 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D7206 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D720B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D7214);  // 004D720F call 0x0011EB50
    Push(c, 0x7FF1C0u);  // 004D7214 push 0x7FF1C0
    c.ecx = c.esp + 0x1Cu;  // 004D7219 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x9u);  // 004D721D mov dword ptr [esp+0x50], 0x09
    CallAt(c, 0x0011EB50, 0x004D722A);  // 004D7225 call 0x0011EB50
    Push(c, 0x0u);  // 004D722A push 0x00
    Push(c, 0x0u);  // 004D722C push 0x00
    c.edx = c.esp + 0x1Cu;  // 004D722E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D7232 push edx
    c.eax = c.esp + 0x24u;  // 004D7233 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004D7237 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 004D7238 mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x9221D0u), 0x004D7243);  // 004D723D call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D7243 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004D7246 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004D724A mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 004D724E mov byte ptr [esp+0x4C], 0x09
    CallAt(c, 0x0011D640, 0x004D7258);  // 004D7253 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D7258 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D725C mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D7265);  // 004D7260 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D7265 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D726B mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D7271 add esi, 0x90C
    if (c.eax <= c.ebp) {  // 004D7279 jnbe 0x004D7286
        Push(c, 0x6u);  // 004D727B push 0x06
        Push(c, 0x3u);  // 004D727D push 0x03
        c.ecx = c.esi;  // 004D727F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D7286);  // 004D7281 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D7286 mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 004D7288 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x8u;  // 004D728C add esi, 0x08
    c.esi = R32(c.esi);  // 004D728F mov esi, [esi]
    Push(c, c.ecx);  // 004D7291 push ecx
    Push(c, c.esi);  // 004D7292 push esi
    CallAt(c, R32(0x92287Cu), 0x004D7299);  // 004D7293 call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004D7299 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D729F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D72A5 add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D72AB add esp, 0x08
    if (c.eax <= c.ebp) {  // 004D72B0 jnbe 0x004D72BD
        Push(c, 0x6u);  // 004D72B2 push 0x06
        Push(c, 0x3u);  // 004D72B4 push 0x03
        c.ecx = c.esi;  // 004D72B6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D72BD);  // 004D72B8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D72BD mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D72BF add eax, 0x08
    c.eax = R32(c.eax);  // 004D72C2 mov eax, [eax]
    Push(c, c.eax);  // 004D72C4 push eax
    CallAt(c, 0x0011DB20, 0x004D72CA);  // 004D72C5 call 0x0011DB20
    c.esi = c.eax;  // 004D72CA mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D72CC add esp, 0x04
    if (c.esi == 0) {  // 004D72D1 jnz 0x004D72D8
        c.esi = 0x922E94u;  // 004D72D3 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D72D8 push 0xFD2768EA
    c.ecx = c.esi;  // 004D72DD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D72E4);  // 004D72DF call 0x0011DB70
    if (c.eax == 0) {  // 004D72E6 jnz 0x004D72F5
        Push(c, c.ebx);  // 004D72E8 push ebx
        Push(c, 0xFD2768EAu);  // 004D72E9 push 0xFD2768EA
        c.ecx = c.esi;  // 004D72EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D72F5);  // 004D72F0 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 004D72F5 mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 004D72F9 mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004D72FB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D7301 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D7307 add esi, 0x90C
    if (c.eax <= c.ebp) {  // 004D730F jnbe 0x004D731C
        Push(c, 0x6u);  // 004D7311 push 0x06
        Push(c, 0x3u);  // 004D7313 push 0x03
        c.ecx = c.esi;  // 004D7315 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D731C);  // 004D7317 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D731C mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004D731E mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004D7321 add eax, 0x08
    Push(c, 0x10u);  // 004D7324 push 0x10
    CallAt(c, R32(0x922928u), 0x004D732C);  // 004D7326 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D732C add esp, 0x04
    if (c.eax != 0) {  // 004D7331 jz 0x004D734C
        W32(c.eax, 0x7F8F1Cu);  // 004D7333 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D7339 mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.esi);  // 004D7340 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D7343 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D7347 mov [eax+0x0C], ecx
        goto loc_004D734E;  // 004D734A jmp 0x004D734E
    }
    c.eax = 0u;  // 004D734C xor eax, eax
loc_004D734E:
    Push(c, 0x0u);  // 004D734E push 0x00
    Push(c, c.eax);  // 004D7350 push eax
    Push(c, c.esi);  // 004D7351 push esi
    Push(c, 0x0u);  // 004D7352 push 0x00
    Push(c, 0x0u);  // 004D7354 push 0x00
    Push(c, 0x0u);  // 004D7356 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D735E);  // 004D7358 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D735E add esp, 0x18
    Push(c, 0x82DD9Cu);  // 004D7361 push 0x82DD9C
    c.ecx = c.esp + 0x1Cu;  // 004D7366 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D736F);  // 004D736A call 0x0011EB50
    Push(c, 0x0u);  // 004D736F push 0x00
    Push(c, 0x0u);  // 004D7371 push 0x00
    Push(c, 0x0u);  // 004D7373 push 0x00
    c.edx = c.esp + 0x24u;  // 004D7375 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D7379 push 0xD786B4C
    Push(c, c.edx);  // 004D737E push edx
    W32(c.esp + 0x60u, 0xBu);  // 004D737F mov dword ptr [esp+0x60], 0x0B
    CallAt(c, R32(0x9221C4u), 0x004D738D);  // 004D7387 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D738D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D7390 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004D7394 mov esi, eax
    W32(c.esp + 0x4Cu, c.ebx);  // 004D7396 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D739F);  // 004D739A call 0x0011D640
    Push(c, c.esi);  // 004D739F push esi
    CallAt(c, R32(0x922540u), 0x004D73A6);  // 004D73A0 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004D73A6 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004D73A9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D73AE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D73B7);  // 004D73B2 call 0x0011EB50
    Push(c, 0x7FA8E8u);  // 004D73B7 push 0x7FA8E8
    c.ecx = c.esp + 0x1Cu;  // 004D73BC lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0xCu);  // 004D73C0 mov dword ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011EB50, 0x004D73CD);  // 004D73C8 call 0x0011EB50
    Push(c, 0x0u);  // 004D73CD push 0x00
    Push(c, 0x0u);  // 004D73CF push 0x00
    c.eax = c.esp + 0x1Cu;  // 004D73D1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004D73D5 push eax
    c.ecx = c.esp + 0x24u;  // 004D73D6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004D73DA push ecx
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 004D73DB mov byte ptr [esp+0x5C], 0x0D
    CallAt(c, R32(0x9221D0u), 0x004D73E6);  // 004D73E0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D73E6 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004D73E9 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004D73ED mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 004D73F1 mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, 0x0011D640, 0x004D73FB);  // 004D73F6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D73FB lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D73FF mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D7408);  // 004D7403 call 0x0011D640
    Push(c, 0x7FEC0Cu);  // 004D7408 push 0x7FEC0C
    c.ecx = c.esp + 0x20u;  // 004D740D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D7416);  // 004D7411 call 0x0011EB50
    Push(c, 0x82DD9Cu);  // 004D7416 push 0x82DD9C
    c.ecx = c.esp + 0x18u;  // 004D741B lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, 0xEu);  // 004D741F mov dword ptr [esp+0x50], 0x0E
    CallAt(c, 0x0011EB50, 0x004D742C);  // 004D7427 call 0x0011EB50
    Push(c, 0x7FEC00u);  // 004D742C push 0x7FEC00
    c.ecx = c.esp + 0x1Cu;  // 004D7431 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 004D7435 mov byte ptr [esp+0x50], 0x0F
    CallAt(c, 0x0011EB50, 0x004D743F);  // 004D743A call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 004D743F mov edx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 004D7443 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7FAD10u));  // 004D7446 movss xmm1, dword ptr [0x007FAD10]
    Push(c, c.edx);  // 004D744E push edx
    c.eax = c.esp + 0x3Cu;  // 004D744F lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004D7453 push eax
    W8(c.esp + 0x54u, uint8_t(0x10u));  // 004D7454 mov byte ptr [esp+0x54], 0x10
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004D7459 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 004D745F movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004D7465 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922AF0u), 0x004D7471);  // 004D746B call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D7471 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004D7473 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D7477 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 004D747A push 0x00
    W32(c.esp + 0x3Cu, c.edx);  // 004D747C mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 004D7480 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 004D7483 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004D7487 push ecx
    c.edx = c.esp + 0x3Cu;  // 004D7488 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D748C push edx
    W32(c.esp + 0x48u, c.eax);  // 004D748D mov [esp+0x48], eax
    c.eax = c.esp + 0x30u;  // 004D7491 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004D7495 push eax
    c.ecx = c.esp + 0x2Cu;  // 004D7496 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004D749A push ecx
    c.edx = c.esp + 0x34u;  // 004D749B lea edx, [esp+0x34]
    Push(c, c.edx);  // 004D749F push edx
    CallAt(c, R32(0x9222FCu), 0x004D74A6);  // 004D74A0 call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004D74A6 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 004D74A9 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004D74AD mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0xFu));  // 004D74AF mov byte ptr [esp+0x4C], 0x0F
    CallAt(c, 0x0011D640, 0x004D74B9);  // 004D74B4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D74B9 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 004D74BD mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, 0x0011D640, 0x004D74C7);  // 004D74C2 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004D74C7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D74CB mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D74D4);  // 004D74CF call 0x0011D640
    Push(c, 0xCu);  // 004D74D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D74DC);  // 004D74D6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D74DC add esp, 0x04
    if (c.eax != 0) {  // 004D74E1 jz 0x004D74F5
        W32(c.eax, 0x7F5BA0u);  // 004D74E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1579D0u);  // 004D74E9 mov dword ptr [eax+0x04], 0x1579D0
        W32(c.eax + 0x8u, c.esi);  // 004D74F0 mov [eax+0x08], esi
        goto loc_004D74F7;  // 004D74F3 jmp 0x004D74F7
    }
    c.eax = 0u;  // 004D74F5 xor eax, eax
loc_004D74F7:
    Push(c, 0x0u);  // 004D74F7 push 0x00
    Push(c, c.eax);  // 004D74F9 push eax
    Push(c, c.esi);  // 004D74FA push esi
    Push(c, 0x0u);  // 004D74FB push 0x00
    Push(c, 0x0u);  // 004D74FD push 0x00
    Push(c, 0x0u);  // 004D74FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D7507);  // 004D7501 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004D7507 mov eax, [0x00921D6C]
    W32(c.eax + 0x6ECu, c.esi);  // 004D750C mov [eax+0x6EC], esi
    c.ecx = R32(0x921D6Cu);  // 004D7512 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004D7518 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 004D751E push eax
    Push(c, c.esi);  // 004D751F push esi
    CallAt(c, R32(0x92252Cu), 0x004D7526);  // 004D7520 call [0x0092252C]
    c.eax = R32(0x921D6Cu);  // 004D7526 mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x920u)));  // 004D752B mov cl, byte ptr [eax+0x920]
    c.esp = c.esp + 0x20u;  // 004D7531 add esp, 0x20
    if ((c.ecx & 0xFF) != 0) {  // 004D7536 jz 0x004D7542
        CallAt(c, 0x004B8990, 0x004D753D);  // 004D7538 call 0x004B8990
        c.eax = R32(0x921D6Cu);  // 004D753D mov eax, [0x00921D6C]
    }
    c.esi = R32(c.eax + 0x7F8u);  // 004D7542 mov esi, [eax+0x7F8]
    Push(c, 0x10u);  // 004D7548 push 0x10
    c.edi = c.eax + 0x6ECu;  // 004D754A lea edi, [eax+0x6EC]
    CallAt(c, R32(0x922928u), 0x004D7556);  // 004D7550 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D7556 add esp, 0x04
    if (c.eax != 0) {  // 004D755B jz 0x004D7574
        W32(c.eax, 0x7F4A28u);  // 004D755D mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4BEA00u);  // 004D7563 mov dword ptr [eax+0x04], 0x4BEA00
        W32(c.eax + 0x8u, c.esi);  // 004D756A mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 004D756D mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 004D756F mov [eax+0x0C], edx
        goto loc_004D7576;  // 004D7572 jmp 0x004D7576
    }
    c.eax = 0u;  // 004D7574 xor eax, eax
loc_004D7576:
    Push(c, 0x0u);  // 004D7576 push 0x00
    Push(c, c.eax);  // 004D7578 push eax
    Push(c, c.esi);  // 004D7579 push esi
    Push(c, 0x0u);  // 004D757A push 0x00
    Push(c, 0x0u);  // 004D757C push 0x00
    Push(c, 0x0u);  // 004D757E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D7586);  // 004D7580 call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D7586 mov ecx, [0x00921D6C]
    c.edi = R32(c.ecx + 0x8D0u);  // 004D758C mov edi, [ecx+0x8D0]
    c.eax = 0u;  // 004D7592 xor eax, eax
    c.esp = c.esp + 0x18u;  // 004D7594 add esp, 0x18
    c.esi = 0u;  // 004D7597 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 004D759B setnle al
    if (c.eax == 0) goto loc_004D75F3;  // 004D75A0 jz 0x004D75F3
loc_004D75A2:
    c.eax = R32(c.ecx + 0x8D0u);  // 004D75A2 mov eax, [ecx+0x8D0]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8C8u;  // 004D75AA lea edi, [ecx+0x8C8]
    if (ua < ub) {  // 004D75B0 jnb 0x004D75B9
        c.eax = R32(c.edi);  // 004D75B2 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 004D75B4 lea eax, [eax+esi*4]
        goto loc_004D75CD;  // 004D75B7 jmp 0x004D75CD
    }
    c.eax = c.esi + 0x1u;  // 004D75B9 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004D75BC lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004D75BF push ecx
    Push(c, c.eax);  // 004D75C0 push eax
    c.ecx = c.edi;  // 004D75C1 mov ecx, edi
    CallAt(c, 0x00015A90, 0x004D75C8);  // 004D75C3 call 0x00015A90
    c.edx = R32(c.edi);  // 004D75C8 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004D75CA lea eax, [edx+esi*4]
loc_004D75CD:
    c.eax = R32(c.eax);  // 004D75CD mov eax, [eax]
    Push(c, c.eax);  // 004D75CF push eax
    CallAt(c, R32(0x922540u), 0x004D75D6);  // 004D75D0 call [0x00922540]
    c.ecx = R32(0x921D6Cu);  // 004D75D6 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x8D0u);  // 004D75DC mov eax, [ecx+0x8D0]
    c.esp = c.esp + 0x4u;  // 004D75E2 add esp, 0x04
    c.edx = 0u;  // 004D75E5 xor edx, edx
    c.esi = c.esi + 1u;  // 004D75E7 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004D75EA setl dl
    c.eax = c.edx;  // 004D75ED mov eax, edx
    if (c.eax != 0) goto loc_004D75A2;  // 004D75F1 jnz 0x004D75A2
loc_004D75F3:
    Push(c, 0x7FF1B4u);  // 004D75F3 push 0x7FF1B4
    c.ecx = c.esp + 0x20u;  // 004D75F8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D7601);  // 004D75FC call 0x0011EB50
    Push(c, 0x0u);  // 004D7601 push 0x00
    Push(c, 0x0u);  // 004D7603 push 0x00
    Push(c, 0x0u);  // 004D7605 push 0x00
    c.eax = c.esp + 0x28u;  // 004D7607 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004D760B push 0xD786B4C
    Push(c, c.eax);  // 004D7610 push eax
    W32(c.esp + 0x60u, 0x11u);  // 004D7611 mov dword ptr [esp+0x60], 0x11
    CallAt(c, R32(0x9221C4u), 0x004D761F);  // 004D7619 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D761F add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D7622 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004D7626 mov esi, eax
    W32(c.esp + 0x4Cu, c.ebx);  // 004D7628 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D7631);  // 004D762C call 0x0011D640
    Push(c, 0x7FF1A8u);  // 004D7631 push 0x7FF1A8
    c.ecx = c.esp + 0x20u;  // 004D7636 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D763F);  // 004D763A call 0x0011EB50
    Push(c, 0x0u);  // 004D763F push 0x00
    Push(c, 0x0u);  // 004D7641 push 0x00
    Push(c, 0x0u);  // 004D7643 push 0x00
    c.ecx = c.esp + 0x28u;  // 004D7645 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004D7649 push 0xD786B4C
    Push(c, c.ecx);  // 004D764E push ecx
    W32(c.esp + 0x60u, 0x12u);  // 004D764F mov dword ptr [esp+0x60], 0x12
    CallAt(c, R32(0x9221C4u), 0x004D765D);  // 004D7657 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D765D add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D7660 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 004D7664 mov edi, eax
    W32(c.esp + 0x4Cu, c.ebx);  // 004D7666 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D766F);  // 004D766A call 0x0011D640
    Push(c, 0x7FF198u);  // 004D766F push 0x7FF198
    c.ecx = c.esp + 0x20u;  // 004D7674 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D767D);  // 004D7678 call 0x0011EB50
    Push(c, 0x0u);  // 004D767D push 0x00
    Push(c, 0x0u);  // 004D767F push 0x00
    Push(c, 0x0u);  // 004D7681 push 0x00
    c.edx = c.esp + 0x28u;  // 004D7683 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004D7687 push 0xD786B4C
    Push(c, c.edx);  // 004D768C push edx
    W32(c.esp + 0x60u, 0x13u);  // 004D768D mov dword ptr [esp+0x60], 0x13
    CallAt(c, R32(0x9221C4u), 0x004D769B);  // 004D7695 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D769B add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D769E lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 004D76A2 mov ebp, eax
    W32(c.esp + 0x4Cu, c.ebx);  // 004D76A4 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D76AD);  // 004D76A8 call 0x0011D640
    Push(c, 0x83AB98u);  // 004D76AD push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 004D76B2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D76BB);  // 004D76B6 call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 004D76BB lea eax, [esp+0x38]
    Push(c, c.esi);  // 004D76BF push esi
    Push(c, c.eax);  // 004D76C0 push eax
    W32(c.esp + 0x54u, 0x14u);  // 004D76C1 mov dword ptr [esp+0x54], 0x14
    CallAt(c, R32(0x922B20u), 0x004D76CF);  // 004D76C9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004D76CF mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004D76D1 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D76D5 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 004D76D8 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004D76DC mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004D76DF push 0x00
    c.ecx = c.esp + 0x38u;  // 004D76E1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004D76E5 push ecx
    c.edx = c.esp + 0x2Cu;  // 004D76E6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004D76EA push edx
    W32(c.esp + 0x48u, c.eax);  // 004D76EB mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x004D76F5);  // 004D76EF call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004D76F5 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D76F8 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004D76FC mov esi, eax
    W32(c.esp + 0x4Cu, c.ebx);  // 004D76FE mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D7707);  // 004D7702 call 0x0011D640
    Push(c, 0x7FDA48u);  // 004D7707 push 0x7FDA48
    c.ecx = c.esp + 0x20u;  // 004D770C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D7715);  // 004D7710 call 0x0011EB50
    Push(c, 0x0u);  // 004D7715 push 0x00
    c.eax = c.esp + 0x20u;  // 004D7717 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D771B push eax
    Push(c, c.esi);  // 004D771C push esi
    W32(c.esp + 0x58u, 0x15u);  // 004D771D mov dword ptr [esp+0x58], 0x15
    CallAt(c, R32(0x922548u), 0x004D772B);  // 004D7725 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004D772B add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 004D772E lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D7732 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D773B);  // 004D7736 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004D773B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F1D0u));  // 004D773E movss xmm1, dword ptr [0x0083F1D0]
    c.esp = c.esp - 0xCu;  // 004D7746 sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004D7749 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 004D774F mov edx, [esp+0x2C]
    c.ecx = c.esp;  // 004D7753 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D7755 mov [ecx], edx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 004D7757 movss [esp+0x30], xmm1
    c.eax = R32(c.esp + 0x30u);  // 004D775D mov eax, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004D7761 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 004D7767 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 004D776B mov [ecx+0x04], eax
    Push(c, c.esi);  // 004D776E push esi
    W32(c.ecx + 0x8u, c.edx);  // 004D776F mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x004D7778);  // 004D7772 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004D7778 add esp, 0x10
    Push(c, 0x83AB98u);  // 004D777B push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 004D7780 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D7789);  // 004D7784 call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 004D7789 lea eax, [esp+0x38]
    Push(c, c.edi);  // 004D778D push edi
    Push(c, c.eax);  // 004D778E push eax
    W32(c.esp + 0x54u, 0x16u);  // 004D778F mov dword ptr [esp+0x54], 0x16
    CallAt(c, R32(0x922B20u), 0x004D779D);  // 004D7797 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004D779D mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004D779F mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D77A3 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 004D77A6 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004D77AA mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004D77AD push 0x00
    c.ecx = c.esp + 0x38u;  // 004D77AF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004D77B3 push ecx
    c.edx = c.esp + 0x2Cu;  // 004D77B4 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004D77B8 push edx
    W32(c.esp + 0x48u, c.eax);  // 004D77B9 mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x004D77C3);  // 004D77BD call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004D77C3 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D77C6 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004D77CA mov esi, eax
    W32(c.esp + 0x4Cu, c.ebx);  // 004D77CC mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D77D5);  // 004D77D0 call 0x0011D640
    Push(c, 0x7FDA48u);  // 004D77D5 push 0x7FDA48
    c.ecx = c.esp + 0x20u;  // 004D77DA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D77E3);  // 004D77DE call 0x0011EB50
    Push(c, 0x0u);  // 004D77E3 push 0x00
    c.eax = c.esp + 0x20u;  // 004D77E5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D77E9 push eax
    Push(c, c.esi);  // 004D77EA push esi
    W32(c.esp + 0x58u, 0x17u);  // 004D77EB mov dword ptr [esp+0x58], 0x17
    CallAt(c, R32(0x922548u), 0x004D77F9);  // 004D77F3 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004D77F9 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 004D77FC lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D7800 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D7809);  // 004D7804 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004D7809 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF30u));  // 004D780C movss xmm1, dword ptr [0x0083EF30]
    c.esp = c.esp - 0xCu;  // 004D7814 sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004D7817 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 004D781D mov edx, [esp+0x2C]
    c.ecx = c.esp;  // 004D7821 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D7823 mov [ecx], edx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 004D7825 movss [esp+0x30], xmm1
    c.eax = R32(c.esp + 0x30u);  // 004D782B mov eax, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004D782F movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 004D7835 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 004D7839 mov [ecx+0x04], eax
    Push(c, c.esi);  // 004D783C push esi
    W32(c.ecx + 0x8u, c.edx);  // 004D783D mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x004D7846);  // 004D7840 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004D7846 add esp, 0x10
    Push(c, 0x83AB98u);  // 004D7849 push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 004D784E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D7857);  // 004D7852 call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 004D7857 lea eax, [esp+0x38]
    Push(c, c.ebp);  // 004D785B push ebp
    Push(c, c.eax);  // 004D785C push eax
    W32(c.esp + 0x54u, 0x18u);  // 004D785D mov dword ptr [esp+0x54], 0x18
    CallAt(c, R32(0x922B20u), 0x004D786B);  // 004D7865 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004D786B mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004D786D mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D7871 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 004D7874 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004D7878 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004D787B push 0x00
    c.ecx = c.esp + 0x38u;  // 004D787D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004D7881 push ecx
    c.edx = c.esp + 0x2Cu;  // 004D7882 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004D7886 push edx
    W32(c.esp + 0x48u, c.eax);  // 004D7887 mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x004D7891);  // 004D788B call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004D7891 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D7894 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004D7898 mov esi, eax
    W32(c.esp + 0x4Cu, c.ebx);  // 004D789A mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D78A3);  // 004D789E call 0x0011D640
    Push(c, 0x7FA2A0u);  // 004D78A3 push 0x7FA2A0
    c.ecx = c.esp + 0x20u;  // 004D78A8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D78B1);  // 004D78AC call 0x0011EB50
    Push(c, 0x0u);  // 004D78B1 push 0x00
    c.eax = c.esp + 0x20u;  // 004D78B3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D78B7 push eax
    Push(c, c.esi);  // 004D78B8 push esi
    W32(c.esp + 0x58u, 0x19u);  // 004D78B9 mov dword ptr [esp+0x58], 0x19
    CallAt(c, R32(0x922548u), 0x004D78C7);  // 004D78C1 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004D78C7 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 004D78CA lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.ebx);  // 004D78CE mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x004D78D7);  // 004D78D2 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004D78D7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFACu));  // 004D78DA movss xmm1, dword ptr [0x0083EFAC]
    c.esp = c.esp - 0xCu;  // 004D78E2 sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004D78E5 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 004D78EB mov edx, [esp+0x2C]
    c.ecx = c.esp;  // 004D78EF mov ecx, esp
    W32(c.ecx, c.edx);  // 004D78F1 mov [ecx], edx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 004D78F3 movss [esp+0x30], xmm1
    c.eax = R32(c.esp + 0x30u);  // 004D78F9 mov eax, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004D78FD movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 004D7903 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 004D7907 mov [ecx+0x04], eax
    Push(c, c.esi);  // 004D790A push esi
    W32(c.ecx + 0x8u, c.edx);  // 004D790B mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x004D7914);  // 004D790E call [0x00922BA4]
    c.eax = R32(0x921D6Cu);  // 004D7914 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x10u;  // 004D7919 add esp, 0x10
    if (c.eax != 0) {  // 004D791E jz 0x004D7925
        c.ecx = c.eax + 0x4u;  // 004D7920 lea ecx, [eax+0x04]
        goto loc_004D7927;  // 004D7923 jmp 0x004D7927
    }
    c.ecx = 0u;  // 004D7925 xor ecx, ecx
loc_004D7927:
    c.eax = 0xD06E3679u;  // 004D7927 mov eax, 0xD06E3679
    Push(c, c.eax);  // 004D792C push eax
    Push(c, c.ecx);  // 004D792D push ecx
    c.ecx = R32(c.ecx);  // 004D792E mov ecx, [ecx]
    c.eax = c.esp;  // 004D7930 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D7932 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004D7936 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D793D);  // 004D7938 call 0x0011E570
    Push(c, 0x3F800000u);  // 004D793D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004D7947);  // 004D7942 call 0x0011E4F0
    c.esi = R32(0x921D6Cu);  // 004D7947 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D794D mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D7953 add esi, 0x90C
    c.esp = c.esp + 0xCu;  // 004D7959 add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 004D795E jnbe 0x004D796B
        Push(c, 0x4u);  // 004D7960 push 0x04
        Push(c, 0x1u);  // 004D7962 push 0x01
        c.ecx = c.esi;  // 004D7964 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D796B);  // 004D7966 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D796B mov esi, [esi]
    c.edx = R32(c.esi);  // 004D796D mov edx, [esi]
    Push(c, c.edx);  // 004D796F push edx
    CallAt(c, R32(0x922880u), 0x004D7976);  // 004D7970 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D7976 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D797C mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D7982 add esi, 0x90C
    c.esp = c.esp + 0x4u;  // 004D7988 add esp, 0x04
    if (c.eax <= 0x1u) {  // 004D798E jnbe 0x004D799B
        Push(c, 0x5u);  // 004D7990 push 0x05
        Push(c, 0x2u);  // 004D7992 push 0x02
        c.ecx = c.esi;  // 004D7994 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D799B);  // 004D7996 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D799B mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D799D add eax, 0x04
    c.eax = R32(c.eax);  // 004D79A0 mov eax, [eax]
    Push(c, c.eax);  // 004D79A2 push eax
    CallAt(c, R32(0x922880u), 0x004D79A9);  // 004D79A3 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D79A9 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D79AF mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D79B5 add esi, 0x90C
    c.esp = c.esp + 0x4u;  // 004D79BB add esp, 0x04
    if (c.eax <= 0x2u) {  // 004D79C1 jnbe 0x004D79CE
        Push(c, 0x6u);  // 004D79C3 push 0x06
        Push(c, 0x3u);  // 004D79C5 push 0x03
        c.ecx = c.esi;  // 004D79C7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D79CE);  // 004D79C9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D79CE mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 004D79D0 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004D79D3 add eax, 0x08
    Push(c, c.ecx);  // 004D79D6 push ecx
    CallAt(c, R32(0x922880u), 0x004D79DD);  // 004D79D7 call [0x00922880]
    c.eax = R32(0x921D6Cu);  // 004D79DD mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D79E2 add esp, 0x04
    if (c.eax != 0) {  // 004D79E7 jz 0x004D79EE
        c.eax = c.eax + 0x4u;  // 004D79E9 add eax, 0x04
        goto loc_004D79F0;  // 004D79EC jmp 0x004D79F0
    }
    c.eax = 0u;  // 004D79EE xor eax, eax
loc_004D79F0:
    c.esi = R32(c.eax);  // 004D79F0 mov esi, [eax]
    Push(c, 0xCu);  // 004D79F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D79FA);  // 004D79F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D79FA add esp, 0x04
    if (c.eax != 0) {  // 004D79FF jz 0x004D7A13
        W32(c.eax, 0x7F5BA0u);  // 004D7A01 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B48B0u);  // 004D7A07 mov dword ptr [eax+0x04], 0x4B48B0
        W32(c.eax + 0x8u, c.esi);  // 004D7A0E mov [eax+0x08], esi
        goto loc_004D7A15;  // 004D7A11 jmp 0x004D7A15
    }
    c.eax = 0u;  // 004D7A13 xor eax, eax
loc_004D7A15:
    Push(c, 0x0u);  // 004D7A15 push 0x00
    Push(c, c.eax);  // 004D7A17 push eax
    Push(c, c.esi);  // 004D7A18 push esi
    Push(c, 0x0u);  // 004D7A19 push 0x00
    Push(c, 0x0u);  // 004D7A1B push 0x00
    Push(c, 0x0u);  // 004D7A1D push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D7A25);  // 004D7A1F call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004D7A25 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D7A2A add esp, 0x18
    if (c.eax != 0) {  // 004D7A2F jz 0x004D7A36
        c.eax = c.eax + 0x4u;  // 004D7A31 add eax, 0x04
        goto loc_004D7A38;  // 004D7A34 jmp 0x004D7A38
    }
    c.eax = 0u;  // 004D7A36 xor eax, eax
loc_004D7A38:
    c.esi = R32(c.eax);  // 004D7A38 mov esi, [eax]
    Push(c, 0xCu);  // 004D7A3A push 0x0C
    CallAt(c, R32(0x922928u), 0x004D7A42);  // 004D7A3C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D7A42 add esp, 0x04
    if (c.eax != 0) {  // 004D7A47 jz 0x004D7A5B
        W32(c.eax, 0x7F5BA0u);  // 004D7A49 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CFE20u);  // 004D7A4F mov dword ptr [eax+0x04], 0x4CFE20
        W32(c.eax + 0x8u, c.esi);  // 004D7A56 mov [eax+0x08], esi
        goto loc_004D7A5D;  // 004D7A59 jmp 0x004D7A5D
    }
    c.eax = 0u;  // 004D7A5B xor eax, eax
loc_004D7A5D:
    Push(c, 0x0u);  // 004D7A5D push 0x00
    Push(c, c.eax);  // 004D7A5F push eax
    Push(c, c.esi);  // 004D7A60 push esi
    Push(c, 0x0u);  // 004D7A61 push 0x00
    Push(c, 0x0u);  // 004D7A63 push 0x00
    Push(c, 0x0u);  // 004D7A65 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D7A6D);  // 004D7A67 call [0x0092216C]
    c.ecx = R32(c.esp + 0x5Cu);  // 004D7A6D mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 004D7A71 add esp, 0x18
    c.edi = Pop(c);  // 004D7A74 pop edi
    c.esi = Pop(c);  // 004D7A75 pop esi
    c.ebp = Pop(c);  // 004D7A76 pop ebp
    W32(c.fs_base, c.ecx);  // 004D7A77 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D7A7E pop ebx
    c.esp = c.esp + 0x40u;  // 004D7A7F add esp, 0x40
    return Ret(c);  // 004D7A82 ret
}

// BroLvl_tunisia_EndOn_ScrEnt_GetAnimname_tag_driver (004DECB0): calls the script interface's Scr_EndOn (5 times), the script interface's 0x170E0 ("tag_driver"), the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, a tail jump to 0x4DFE8E, the script interface's 0x170E0, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_Wait; sets to 1 the byte +0x31C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_EndOn_ScrEnt_GetAnimname_tag_driver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004DECB0 push 0xFFFFFFFF
    Push(c, 0x34590Eu);  // 004DECB2 push 0x34590E
    c.eax = R32(c.fs_base);  // 004DECB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DECBD push eax
    W32(c.fs_base, c.esp);  // 004DECBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2FCu;  // 004DECC5 sub esp, 0x2FC
    Push(c, c.ebx);  // 004DECCB push ebx
    Push(c, c.ebp);  // 004DECCC push ebp
    Push(c, c.esi);  // 004DECCD push esi
    Push(c, c.edi);  // 004DECCE push edi
    c.edi = R32(c.esp + 0x320u);  // 004DECCF mov edi, [esp+0x320]
    Push(c, 0xD6E32CDu);  // 004DECD6 push 0xD6E32CD
    c.ebx = 0u;  // 004DECDB xor ebx, ebx
    Push(c, c.edi);  // 004DECDD push edi
    W32(c.esp + 0x31Cu, c.ebx);  // 004DECDE mov [esp+0x31C], ebx
    CallAt(c, R32(0x922188u), 0x004DECEB);  // 004DECE5 call [0x00922188]
    Push(c, 0x4C0560CEu);  // 004DECEB push 0x4C0560CE
    Push(c, c.edi);  // 004DECF0 push edi
    CallAt(c, R32(0x922188u), 0x004DECF7);  // 004DECF1 call [0x00922188]
    Push(c, 0x6730AE8u);  // 004DECF7 push 0x6730AE8
    Push(c, c.edi);  // 004DECFC push edi
    CallAt(c, R32(0x922188u), 0x004DED03);  // 004DECFD call [0x00922188]
    c.esi = R32(c.esp + 0x334u);  // 004DED03 mov esi, [esp+0x334]
    Push(c, 0x6730AE8u);  // 004DED0A push 0x6730AE8
    Push(c, c.esi);  // 004DED0F push esi
    CallAt(c, R32(0x922188u), 0x004DED16);  // 004DED10 call [0x00922188]
    Push(c, 0x4C0560CEu);  // 004DED16 push 0x4C0560CE
    Push(c, c.esi);  // 004DED1B push esi
    CallAt(c, R32(0x922188u), 0x004DED22);  // 004DED1C call [0x00922188]
    c.eax = R32(0x921D6Cu);  // 004DED22 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x7F8u);  // 004DED27 mov ecx, [eax+0x7F8]
    c.esp = c.esp + 0x28u;  // 004DED2D add esp, 0x28
    if (c.edi != c.ecx) goto loc_004DED70;  // 004DED32 jnz 0x004DED70
    c.ecx = c.esp + 0x324u;  // 004DED34 lea ecx, [esp+0x324]
    W32(c.esp + 0x314u, 0xFFFFFFFFu);  // 004DED3B mov dword ptr [esp+0x314], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004DED4B);  // 004DED46 call 0x0011D640
    c.ecx = R32(c.esp + 0x30Cu);  // 004DED4B mov ecx, [esp+0x30C]
    c.edi = Pop(c);  // 004DED52 pop edi
    c.esi = Pop(c);  // 004DED53 pop esi
    c.ebp = Pop(c);  // 004DED54 pop ebp
    W32(c.fs_base, c.ecx);  // 004DED55 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DED5C pop ebx
    c.esp = c.esp + 0x308u;  // 004DED5D add esp, 0x308
    return Ret(c);  // 004DED63 ret
loc_004DED70:
    c.ecx = c.esp + 0x324u;  // 004DED70 lea ecx, [esp+0x324]
    Push(c, 0x7F5C28u);  // 004DED77 push 0x7F5C28
    Push(c, c.ecx);  // 004DED7C push ecx
    CallAt(c, 0x0011D7C0, 0x004DED82);  // 004DED7D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004DED82 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004DFEB4;  // 004DED87 jz 0x004DFEB4
    Push(c, c.esi);  // 004DED8D push esi
    CallAt(c, R32(0x922B38u), 0x004DED94);  // 004DED8E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DED94 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004DED9A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DED9D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DED9F fstp st0
    if (da > db) {  // 004DEDA1 jbe 0x004DEDAA
        c.eax = 0x1u;  // 004DEDA3 mov eax, 0x01
        goto loc_004DEDAC;  // 004DEDA8 jmp 0x004DEDAC
    }
    c.eax = 0u;  // 004DEDAA xor eax, eax
loc_004DEDAC:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DEDAC cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DEDB7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF110;  // 004DEDBB jnp 0x004DF110
loc_004DEDC1:
    Push(c, c.esi);  // 004DEDC1 push esi
    CallAt(c, R32(0x922B38u), 0x004DEDC8);  // 004DEDC2 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DEDC8 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004DEDCE add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DEDD1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DEDD3 fstp st0
    if (da > db) {  // 004DEDD5 jbe 0x004DEDDE
        c.eax = 0x1u;  // 004DEDD7 mov eax, 0x01
        goto loc_004DEDE0;  // 004DEDDC jmp 0x004DEDE0
    }
    c.eax = 0u;  // 004DEDDE xor eax, eax
loc_004DEDE0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DEDE0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DEDEB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x320u;  // 004DEDEF lea ecx, [esp+0x320]
    if (EvenParity(ua & ub)) {  // 004DEDF6 jnp 0x004DEFA0
        c.edx = c.esp + 0x140u;  // 004DEDFC lea edx, [esp+0x140]
        Push(c, c.edx);  // 004DEE03 push edx
        CallAt(c, 0x0011A170, 0x004DEE09);  // 004DEE04 call 0x0011A170
        Push(c, c.eax);  // 004DEE09 push eax
        c.eax = c.esp + 0x298u;  // 004DEE0A lea eax, [esp+0x298]
        Push(c, c.eax);  // 004DEE11 push eax
        W8(c.esp + 0x31Cu, uint8_t(0x1u));  // 004DEE12 mov byte ptr [esp+0x31C], 0x01
        W32(c.esp + 0x18u, 0x3453EC23u);  // 004DEE1A mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x004DEE27);  // 004DEE22 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004DEE27 mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004DEE2D add esp, 0x08
        Push(c, c.eax);  // 004DEE30 push eax
        c.ecx = c.ecx + 0x19Cu;  // 004DEE31 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x004DEE3C);  // 004DEE37 call 0x004641E0
        c.ecx = c.esp + 0x10u;  // 004DEE3C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004DEE40 push ecx
        c.ebp = c.eax;  // 004DEE41 mov ebp, eax
        c.edx = c.esp + 0x38u;  // 004DEE43 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004DEE47 push edx
        c.ecx = c.ebp;  // 004DEE48 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x004DEE4F);  // 004DEE4A call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 004DEE4F mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x34u);  // 004DEE52 mov eax, [esp+0x34]
        if (c.eax == c.ecx) {  // 004DEE58 jnz 0x004DEE89
            c.eax = c.esp + 0x184u;  // 004DEE5A lea eax, [esp+0x184]
            Push(c, c.eax);  // 004DEE61 push eax
            c.ecx = c.esp + 0x308u;  // 004DEE62 lea ecx, [esp+0x308]
            Push(c, c.ecx);  // 004DEE69 push ecx
            c.ecx = c.ebp;  // 004DEE6A mov ecx, ebp
            W32(c.esp + 0x18Cu, 0x3453EC23u);  // 004DEE6C mov dword ptr [esp+0x18C], 0x3453EC23
            W32(c.esp + 0x190u, c.ebx);  // 004DEE77 mov [esp+0x190], ebx
            CallAt(c, 0x004608A0, 0x004DEE83);  // 004DEE7E call 0x004608A0
            c.eax = R32(c.eax);  // 004DEE83 mov eax, [eax]
            W32(c.esp + 0x34u, c.eax);  // 004DEE85 mov [esp+0x34], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 004DEE89 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 004DEE8C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x324u;  // 004DEE94 lea edx, [esp+0x324]
        Push(c, c.edx);  // 004DEE9B push edx
        c.eax = c.esp + 0x118u;  // 004DEE9C lea eax, [esp+0x118]
        Push(c, c.eax);  // 004DEEA3 push eax
        Push(c, c.esi);  // 004DEEA4 push esi
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 004DEEA5 movss [esp+0x120], xmm0
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 004DEEAE movss [esp+0x124], xmm0
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 004DEEB7 movss [esp+0x128], xmm0
        CallAt(c, R32(0x922620u), 0x004DEEC6);  // 004DEEC0 call [0x00922620]
        c.ecx = R32(c.esp + 0x120u);  // 004DEEC6 mov ecx, [esp+0x120]
        c.edx = R32(c.esp + 0x124u);  // 004DEECD mov edx, [esp+0x124]
        LoadSS(c, 0, R32(0x922EB8u));  // 004DEED4 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x128u);  // 004DEEDC mov eax, [esp+0x128]
        W32(c.esp + 0x288u, c.ecx);  // 004DEEE3 mov [esp+0x288], ecx
        c.ecx = c.esp + 0x330u;  // 004DEEEA lea ecx, [esp+0x330]
        W32(c.esp + 0x28Cu, c.edx);  // 004DEEF1 mov [esp+0x28C], edx
        Push(c, c.ecx);  // 004DEEF8 push ecx
        c.edx = c.esp + 0x7Cu;  // 004DEEF9 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 004DEEFD push edx
        Push(c, c.esi);  // 004DEEFE push esi
        W32(c.esp + 0x29Cu, c.eax);  // 004DEEFF mov [esp+0x29C], eax
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004DEF06 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004DEF0F movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004DEF18 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x004DEF27);  // 004DEF21 call [0x0092261C]
        c.eax = R32(c.esp + 0x84u);  // 004DEF27 mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 004DEF2E mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 004DEF35 mov edx, [esp+0x8C]
        Push(c, c.ebp);  // 004DEF3C push ebp
        W32(c.esp + 0x1F0u, c.eax);  // 004DEF3D mov [esp+0x1F0], eax
        c.eax = c.esp + 0x298u;  // 004DEF44 lea eax, [esp+0x298]
        Push(c, c.eax);  // 004DEF4B push eax
        W32(c.esp + 0x1F8u, c.ecx);  // 004DEF4C mov [esp+0x1F8], ecx
        c.ecx = c.esp + 0x1F4u;  // 004DEF53 lea ecx, [esp+0x1F4]
        Push(c, c.ecx);  // 004DEF5A push ecx
        Push(c, 0x54E3B2B6u);  // 004DEF5B push 0x54E3B2B6
        Push(c, c.edi);  // 004DEF60 push edi
        W32(c.esp + 0x208u, c.edx);  // 004DEF61 mov [esp+0x208], edx
        CallAt(c, R32(0x9224C0u), 0x004DEF6E);  // 004DEF68 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 004DEF6E add esp, 0x2C
        c.ecx = c.esp + 0x140u;  // 004DEF71 lea ecx, [esp+0x140]
        W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DEF78 mov byte ptr [esp+0x314], bl
        CallAt(c, 0x0011D640, 0x004DEF84);  // 004DEF7F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 004DEF84 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004DEF89 push eax
        Push(c, c.ecx);  // 004DEF8A push ecx
        c.eax = c.esp;  // 004DEF8B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004DEF8D mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004DEF91 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004DEF98);  // 004DEF93 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004DEF98 add esp, 0x08
        goto loc_004DEDC1;  // 004DEF9B jmp 0x004DEDC1
    }
    c.edx = c.esp + 0x148u;  // 004DEFA0 lea edx, [esp+0x148]
    Push(c, c.edx);  // 004DEFA7 push edx
    CallAt(c, 0x0011A170, 0x004DEFAD);  // 004DEFA8 call 0x0011A170
    Push(c, c.eax);  // 004DEFAD push eax
    c.eax = c.esp + 0x2B4u;  // 004DEFAE lea eax, [esp+0x2B4]
    Push(c, c.eax);  // 004DEFB5 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x2u));  // 004DEFB6 mov byte ptr [esp+0x31C], 0x02
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 004DEFBE mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x004DEFCB);  // 004DEFC6 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DEFCB mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DEFD1 add esp, 0x08
    Push(c, c.eax);  // 004DEFD4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DEFD5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DEFE0);  // 004DEFDB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DEFE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DEFE4 push ecx
    c.ebp = c.eax;  // 004DEFE5 mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 004DEFE7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004DEFEB push edx
    c.ecx = c.ebp;  // 004DEFEC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DEFF3);  // 004DEFEE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DEFF3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 004DEFF6 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 004DEFFC jnz 0x004DF02D
        c.eax = c.esp + 0x174u;  // 004DEFFE lea eax, [esp+0x174]
        Push(c, c.eax);  // 004DF005 push eax
        c.ecx = c.esp + 0x2D8u;  // 004DF006 lea ecx, [esp+0x2D8]
        Push(c, c.ecx);  // 004DF00D push ecx
        c.ecx = c.ebp;  // 004DF00E mov ecx, ebp
        W32(c.esp + 0x17Cu, 0x8BD5B2F2u);  // 004DF010 mov dword ptr [esp+0x17C], 0x8BD5B2F2
        W32(c.esp + 0x180u, c.ebx);  // 004DF01B mov [esp+0x180], ebx
        CallAt(c, 0x004608A0, 0x004DF027);  // 004DF022 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF027 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 004DF029 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF02D mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF030 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF038 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF03F push edx
    c.eax = c.esp + 0x40u;  // 004DF040 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004DF044 push eax
    Push(c, c.esi);  // 004DF045 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DF046 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004DF04C movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DF052 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004DF05E);  // 004DF058 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 004DF05E mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004DF062 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF066 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 004DF06E mov eax, [esp+0x50]
    W32(c.esp + 0x240u, c.ecx);  // 004DF072 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x330u;  // 004DF079 lea ecx, [esp+0x330]
    W32(c.esp + 0x244u, c.edx);  // 004DF080 mov [esp+0x244], edx
    Push(c, c.ecx);  // 004DF087 push ecx
    c.edx = c.esp + 0x94u;  // 004DF088 lea edx, [esp+0x94]
    Push(c, c.edx);  // 004DF08F push edx
    Push(c, c.esi);  // 004DF090 push esi
    W32(c.esp + 0x254u, c.eax);  // 004DF091 mov [esp+0x254], eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004DF098 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004DF0A1 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004DF0AA movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF0B9);  // 004DF0B3 call [0x0092261C]
    c.eax = R32(c.esp + 0x9Cu);  // 004DF0B9 mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0xA0u);  // 004DF0C0 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004DF0C7 mov edx, [esp+0xA4]
    Push(c, c.ebp);  // 004DF0CE push ebp
    W32(c.esp + 0x1C0u, c.eax);  // 004DF0CF mov [esp+0x1C0], eax
    c.eax = c.esp + 0x250u;  // 004DF0D6 lea eax, [esp+0x250]
    Push(c, c.eax);  // 004DF0DD push eax
    W32(c.esp + 0x1C8u, c.ecx);  // 004DF0DE mov [esp+0x1C8], ecx
    c.ecx = c.esp + 0x1C4u;  // 004DF0E5 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 004DF0EC push ecx
    Push(c, 0x54E3B2B6u);  // 004DF0ED push 0x54E3B2B6
    Push(c, c.edi);  // 004DF0F2 push edi
    W32(c.esp + 0x1D8u, c.edx);  // 004DF0F3 mov [esp+0x1D8], edx
    CallAt(c, R32(0x9224C0u), 0x004DF100);  // 004DF0FA call [0x009224C0]
    c.ecx = c.esp + 0x174u;  // 004DF100 lea ecx, [esp+0x174]
    goto loc_004DFE8E;  // 004DF107 jmp 0x004DFE8E
loc_004DF110:
    Push(c, c.esi);  // 004DF110 push esi
    CallAt(c, R32(0x922B38u), 0x004DF117);  // 004DF111 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF117 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF11D fxch st1
    c.esp = c.esp + 0x4u;  // 004DF11F add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF122 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF124 fstp st0
    if (da > db) {  // 004DF126 jbe 0x004DF12F
        c.eax = 0x1u;  // 004DF128 mov eax, 0x01
        goto loc_004DF131;  // 004DF12D jmp 0x004DF131
    }
    c.eax = 0u;  // 004DF12F xor eax, eax
loc_004DF131:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF131 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF13C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DFD20;  // 004DF140 jnp 0x004DFD20
    Push(c, c.ecx);  // 004DF146 push ecx
    c.eax = c.esp;  // 004DF147 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF149 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF14D mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF154);  // 004DF14F call 0x00129400
    c.ecx = R32(c.eax);  // 004DF154 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF156 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004DF64F;  // 004DF15F jnz 0x004DF64F
    c.edx = c.esp + 0x150u;  // 004DF165 lea edx, [esp+0x150]
    Push(c, c.edx);  // 004DF16C push edx
    c.ecx = c.esp + 0x324u;  // 004DF16D lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF179);  // 004DF174 call 0x0011A170
    Push(c, c.eax);  // 004DF179 push eax
    c.eax = c.esp + 0x2A4u;  // 004DF17A lea eax, [esp+0x2A4]
    Push(c, c.eax);  // 004DF181 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x3u));  // 004DF182 mov byte ptr [esp+0x31C], 0x03
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 004DF18A mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x004DF197);  // 004DF192 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF197 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF19D add esp, 0x08
    Push(c, c.eax);  // 004DF1A0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF1A1 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF1AC);  // 004DF1A7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF1AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF1B0 push ecx
    c.ebp = c.eax;  // 004DF1B1 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 004DF1B3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004DF1B7 push edx
    c.ecx = c.ebp;  // 004DF1B8 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF1BF);  // 004DF1BA call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF1BF mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 004DF1C2 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 004DF1C8 jnz 0x004DF1F9
        c.eax = c.esp + 0x194u;  // 004DF1CA lea eax, [esp+0x194]
        Push(c, c.eax);  // 004DF1D1 push eax
        c.ecx = c.esp + 0x2E8u;  // 004DF1D2 lea ecx, [esp+0x2E8]
        Push(c, c.ecx);  // 004DF1D9 push ecx
        c.ecx = c.ebp;  // 004DF1DA mov ecx, ebp
        W32(c.esp + 0x19Cu, 0x95F5DF60u);  // 004DF1DC mov dword ptr [esp+0x19C], 0x95F5DF60
        W32(c.esp + 0x1A0u, c.ebx);  // 004DF1E7 mov [esp+0x1A0], ebx
        CallAt(c, 0x004608A0, 0x004DF1F3);  // 004DF1EE call 0x004608A0
        c.eax = R32(c.eax);  // 004DF1F3 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 004DF1F5 mov [esp+0x1C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF1F9 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF1FC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF204 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF20B push edx
    c.eax = c.esp + 0x100u;  // 004DF20C lea eax, [esp+0x100]
    Push(c, c.eax);  // 004DF213 push eax
    Push(c, c.esi);  // 004DF214 push esi
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004DF215 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004DF21E movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004DF227 movss [esp+0x110], xmm0
    CallAt(c, R32(0x922620u), 0x004DF236);  // 004DF230 call [0x00922620]
    c.ecx = R32(c.esp + 0x108u);  // 004DF236 mov ecx, [esp+0x108]
    c.edx = R32(c.esp + 0x10Cu);  // 004DF23D mov edx, [esp+0x10C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF244 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x110u);  // 004DF24C mov eax, [esp+0x110]
    W32(c.esp + 0x270u, c.ecx);  // 004DF253 mov [esp+0x270], ecx
    c.ecx = c.esp + 0x330u;  // 004DF25A lea ecx, [esp+0x330]
    W32(c.esp + 0x274u, c.edx);  // 004DF261 mov [esp+0x274], edx
    Push(c, c.ecx);  // 004DF268 push ecx
    c.edx = c.esp + 0xACu;  // 004DF269 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004DF270 push edx
    Push(c, c.esi);  // 004DF271 push esi
    W32(c.esp + 0x284u, c.eax);  // 004DF272 mov [esp+0x284], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004DF279 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004DF282 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004DF28B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF29A);  // 004DF294 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 004DF29A mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 004DF2A1 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 004DF2A8 mov edx, [esp+0xBC]
    Push(c, c.ebp);  // 004DF2AF push ebp
    W32(c.esp + 0x220u, c.eax);  // 004DF2B0 mov [esp+0x220], eax
    c.eax = c.esp + 0x280u;  // 004DF2B7 lea eax, [esp+0x280]
    Push(c, c.eax);  // 004DF2BE push eax
    W32(c.esp + 0x228u, c.ecx);  // 004DF2BF mov [esp+0x228], ecx
    c.ecx = c.esp + 0x224u;  // 004DF2C6 lea ecx, [esp+0x224]
    Push(c, c.ecx);  // 004DF2CD push ecx
    Push(c, 0x54E3B2B6u);  // 004DF2CE push 0x54E3B2B6
    Push(c, c.edi);  // 004DF2D3 push edi
    W32(c.esp + 0x238u, c.edx);  // 004DF2D4 mov [esp+0x238], edx
    CallAt(c, R32(0x9224C0u), 0x004DF2E1);  // 004DF2DB call [0x009224C0]
    c.ecx = c.esp + 0x17Cu;  // 004DF2E1 lea ecx, [esp+0x17C]
loc_004DF2E8:
    c.esp = c.esp + 0x2Cu;  // 004DF2E8 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DF2EB mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DF2F7);  // 004DF2F2 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DF2F7 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DF2FC push eax
    Push(c, c.ecx);  // 004DF2FD push ecx
    c.eax = c.esp;  // 004DF2FE mov eax, esp
    W32(c.eax, c.edi);  // 004DF300 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DF302 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DF30B);  // 004DF306 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DF30B add esp, 0x08
    Push(c, c.ecx);  // 004DF30E push ecx
    c.eax = c.esp;  // 004DF30F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF311 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF315 mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF31C);  // 004DF317 call 0x00129400
    c.ecx = R32(c.eax);  // 004DF31C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF31E add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004DF4EB;  // 004DF327 jnz 0x004DF4EB
    Push(c, c.esi);  // 004DF32D push esi
    CallAt(c, R32(0x922B38u), 0x004DF334);  // 004DF32E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF334 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF33A fxch st1
    c.esp = c.esp + 0x4u;  // 004DF33C add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF33F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF341 fstp st0
    if (da > db) {  // 004DF343 jbe 0x004DF34C
        c.eax = 0x1u;  // 004DF345 mov eax, 0x01
        goto loc_004DF34E;  // 004DF34A jmp 0x004DF34E
    }
    c.eax = 0u;  // 004DF34C xor eax, eax
loc_004DF34E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF34E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF359 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF4EB;  // 004DF35D jnp 0x004DF4EB
    c.edx = c.esp + 0x134u;  // 004DF363 lea edx, [esp+0x134]
    Push(c, c.edx);  // 004DF36A push edx
    c.ecx = c.esp + 0x324u;  // 004DF36B lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF377);  // 004DF372 call 0x0011A170
    Push(c, c.eax);  // 004DF377 push eax
    c.eax = c.esp + 0x2ACu;  // 004DF378 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 004DF37F push eax
    W8(c.esp + 0x31Cu, uint8_t(0x4u));  // 004DF380 mov byte ptr [esp+0x31C], 0x04
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 004DF388 mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x004DF395);  // 004DF390 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF395 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF39B add esp, 0x08
    Push(c, c.eax);  // 004DF39E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF39F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF3AA);  // 004DF3A5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF3AA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF3AE push ecx
    c.ebp = c.eax;  // 004DF3AF mov ebp, eax
    c.edx = c.esp + 0x30u;  // 004DF3B1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DF3B5 push edx
    c.ecx = c.ebp;  // 004DF3B6 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF3BD);  // 004DF3B8 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF3BD mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004DF3C0 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 004DF3C6 jnz 0x004DF3F7
        c.eax = c.esp + 0x15Cu;  // 004DF3C8 lea eax, [esp+0x15C]
        Push(c, c.eax);  // 004DF3CF push eax
        c.ecx = c.esp + 0x2F8u;  // 004DF3D0 lea ecx, [esp+0x2F8]
        Push(c, c.ecx);  // 004DF3D7 push ecx
        c.ecx = c.ebp;  // 004DF3D8 mov ecx, ebp
        W32(c.esp + 0x164u, 0x8BA57D74u);  // 004DF3DA mov dword ptr [esp+0x164], 0x8BA57D74
        W32(c.esp + 0x168u, c.ebx);  // 004DF3E5 mov [esp+0x168], ebx
        CallAt(c, 0x004608A0, 0x004DF3F1);  // 004DF3EC call 0x004608A0
        c.eax = R32(c.eax);  // 004DF3F1 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 004DF3F3 mov [esp+0x2C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF3F7 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF3FA movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF402 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF409 push edx
    c.eax = c.esp + 0xE8u;  // 004DF40A lea eax, [esp+0xE8]
    Push(c, c.eax);  // 004DF411 push eax
    Push(c, c.esi);  // 004DF412 push esi
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004DF413 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 004DF41C movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004DF425 movss [esp+0xF8], xmm0
    CallAt(c, R32(0x922620u), 0x004DF434);  // 004DF42E call [0x00922620]
    c.ecx = R32(c.esp + 0xF0u);  // 004DF434 mov ecx, [esp+0xF0]
    c.edx = R32(c.esp + 0xF4u);  // 004DF43B mov edx, [esp+0xF4]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF442 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF8u);  // 004DF44A mov eax, [esp+0xF8]
    W32(c.esp + 0x258u, c.ecx);  // 004DF451 mov [esp+0x258], ecx
    c.ecx = c.esp + 0x330u;  // 004DF458 lea ecx, [esp+0x330]
    W32(c.esp + 0x25Cu, c.edx);  // 004DF45F mov [esp+0x25C], edx
    Push(c, c.ecx);  // 004DF466 push ecx
    c.edx = c.esp + 0xC4u;  // 004DF467 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 004DF46E push edx
    Push(c, c.esi);  // 004DF46F push esi
    W32(c.esp + 0x26Cu, c.eax);  // 004DF470 mov [esp+0x26C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004DF477 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004DF480 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004DF489 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF498);  // 004DF492 call [0x0092261C]
    c.eax = R32(c.esp + 0xCCu);  // 004DF498 mov eax, [esp+0xCC]
    c.ecx = R32(c.esp + 0xD0u);  // 004DF49F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 004DF4A6 mov edx, [esp+0xD4]
    Push(c, c.ebp);  // 004DF4AD push ebp
    W32(c.esp + 0x238u, c.eax);  // 004DF4AE mov [esp+0x238], eax
    c.eax = c.esp + 0x268u;  // 004DF4B5 lea eax, [esp+0x268]
    Push(c, c.eax);  // 004DF4BC push eax
    W32(c.esp + 0x240u, c.ecx);  // 004DF4BD mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 004DF4C4 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 004DF4CB push ecx
    Push(c, 0x54E3B2B6u);  // 004DF4CC push 0x54E3B2B6
    Push(c, c.edi);  // 004DF4D1 push edi
    W32(c.esp + 0x250u, c.edx);  // 004DF4D2 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x004DF4DF);  // 004DF4D9 call [0x009224C0]
    c.ecx = c.esp + 0x160u;  // 004DF4DF lea ecx, [esp+0x160]
    goto loc_004DF2E8;  // 004DF4E6 jmp 0x004DF2E8
loc_004DF4EB:
    c.edx = c.esp + 0x144u;  // 004DF4EB lea edx, [esp+0x144]
    Push(c, c.edx);  // 004DF4F2 push edx
    c.ecx = c.esp + 0x324u;  // 004DF4F3 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF4FF);  // 004DF4FA call 0x0011A170
    Push(c, c.eax);  // 004DF4FF push eax
    c.eax = c.esp + 0x2BCu;  // 004DF500 lea eax, [esp+0x2BC]
    Push(c, c.eax);  // 004DF507 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x5u));  // 004DF508 mov byte ptr [esp+0x31C], 0x05
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004DF510 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x004DF51D);  // 004DF518 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF51D mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF523 add esp, 0x08
    Push(c, c.eax);  // 004DF526 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF527 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF532);  // 004DF52D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF532 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF536 push ecx
    c.ebp = c.eax;  // 004DF537 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 004DF539 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004DF53D push edx
    c.ecx = c.ebp;  // 004DF53E mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF545);  // 004DF540 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF545 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004DF548 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 004DF54E jnz 0x004DF57F
        c.eax = c.esp + 0x16Cu;  // 004DF550 lea eax, [esp+0x16C]
        Push(c, c.eax);  // 004DF557 push eax
        c.ecx = c.esp + 0x2C0u;  // 004DF558 lea ecx, [esp+0x2C0]
        Push(c, c.ecx);  // 004DF55F push ecx
        c.ecx = c.ebp;  // 004DF560 mov ecx, ebp
        W32(c.esp + 0x174u, 0xBEBBF706u);  // 004DF562 mov dword ptr [esp+0x174], 0xBEBBF706
        W32(c.esp + 0x178u, c.ebx);  // 004DF56D mov [esp+0x178], ebx
        CallAt(c, 0x004608A0, 0x004DF579);  // 004DF574 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF579 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 004DF57B mov [esp+0x24], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF57F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF582 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF58A lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF591 push edx
    c.eax = c.esp + 0x4Cu;  // 004DF592 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004DF596 push eax
    Push(c, c.esi);  // 004DF597 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004DF598 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DF59E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DF5A4 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x004DF5B0);  // 004DF5AA call [0x00922620]
    c.ecx = R32(c.esp + 0x54u);  // 004DF5B0 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004DF5B4 mov edx, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF5B8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 004DF5C0 mov eax, [esp+0x5C]
    W32(c.esp + 0x1BCu, c.ecx);  // 004DF5C4 mov [esp+0x1BC], ecx
    c.ecx = c.esp + 0x330u;  // 004DF5CB lea ecx, [esp+0x330]
    W32(c.esp + 0x1C0u, c.edx);  // 004DF5D2 mov [esp+0x1C0], edx
    Push(c, c.ecx);  // 004DF5D9 push ecx
    c.edx = c.esp + 0x70u;  // 004DF5DA lea edx, [esp+0x70]
    Push(c, c.edx);  // 004DF5DE push edx
    Push(c, c.esi);  // 004DF5DF push esi
    W32(c.esp + 0x1D0u, c.eax);  // 004DF5E0 mov [esp+0x1D0], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004DF5E7 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004DF5ED movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004DF5F3 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF602);  // 004DF5FC call [0x0092261C]
    c.eax = R32(c.esp + 0x78u);  // 004DF602 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004DF606 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 004DF60A mov edx, [esp+0x80]
    Push(c, c.ebp);  // 004DF611 push ebp
    W32(c.esp + 0x1E4u, c.eax);  // 004DF612 mov [esp+0x1E4], eax
    c.eax = c.esp + 0x1CCu;  // 004DF619 lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 004DF620 push eax
    W32(c.esp + 0x1ECu, c.ecx);  // 004DF621 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x1E8u;  // 004DF628 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 004DF62F push ecx
    Push(c, 0x54E3B2B6u);  // 004DF630 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF635 push edi
    W32(c.esp + 0x1FCu, c.edx);  // 004DF636 mov [esp+0x1FC], edx
    CallAt(c, R32(0x9224C0u), 0x004DF643);  // 004DF63D call [0x009224C0]
    c.ecx = c.esp + 0x170u;  // 004DF643 lea ecx, [esp+0x170]
    goto loc_004DFB74;  // 004DF64A jmp 0x004DFB74
loc_004DF64F:
    Push(c, c.ecx);  // 004DF64F push ecx
    c.eax = c.esp;  // 004DF650 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF652 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF656 mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF65D);  // 004DF658 call 0x00129400
    c.ecx = R32(c.eax);  // 004DF65D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF65F add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.esp + 0x320u;  // 004DF668 lea ecx, [esp+0x320]
    if (ua != ub) goto loc_004DFB9F;  // 004DF66F jnz 0x004DFB9F
    c.edx = c.esp + 0x13Cu;  // 004DF675 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 004DF67C push edx
    CallAt(c, 0x0011A170, 0x004DF682);  // 004DF67D call 0x0011A170
    Push(c, c.eax);  // 004DF682 push eax
    c.eax = c.esp + 0x2A0u;  // 004DF683 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 004DF68A push eax
    W8(c.esp + 0x31Cu, uint8_t(0x6u));  // 004DF68B mov byte ptr [esp+0x31C], 0x06
    W32(c.esp + 0x18u, 0x95F5A760u);  // 004DF693 mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x004DF6A0);  // 004DF69B call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF6A0 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF6A6 add esp, 0x08
    Push(c, c.eax);  // 004DF6A9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF6AA add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF6B5);  // 004DF6B0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF6B5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF6B9 push ecx
    c.ebp = c.eax;  // 004DF6BA mov ebp, eax
    c.edx = c.esp + 0x18u;  // 004DF6BC lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DF6C0 push edx
    c.ecx = c.ebp;  // 004DF6C1 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF6C8);  // 004DF6C3 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF6C8 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004DF6CB mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004DF6D1 jnz 0x004DF702
        c.eax = c.esp + 0x17Cu;  // 004DF6D3 lea eax, [esp+0x17C]
        Push(c, c.eax);  // 004DF6DA push eax
        c.ecx = c.esp + 0x2D0u;  // 004DF6DB lea ecx, [esp+0x2D0]
        Push(c, c.ecx);  // 004DF6E2 push ecx
        c.ecx = c.ebp;  // 004DF6E3 mov ecx, ebp
        W32(c.esp + 0x184u, 0x95F5A760u);  // 004DF6E5 mov dword ptr [esp+0x184], 0x95F5A760
        W32(c.esp + 0x188u, c.ebx);  // 004DF6F0 mov [esp+0x188], ebx
        CallAt(c, 0x004608A0, 0x004DF6FC);  // 004DF6F7 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF6FC mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004DF6FE mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF702 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF705 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF70D lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF714 push edx
    c.eax = c.esp + 0x7Cu;  // 004DF715 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004DF719 push eax
    Push(c, c.esi);  // 004DF71A push esi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004DF71B movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004DF724 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004DF72D movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922620u), 0x004DF73C);  // 004DF736 call [0x00922620]
    c.ecx = R32(c.esp + 0x84u);  // 004DF73C mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 004DF743 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF74A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x8Cu);  // 004DF752 mov eax, [esp+0x8C]
    W32(c.esp + 0x1ECu, c.ecx);  // 004DF759 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x330u;  // 004DF760 lea ecx, [esp+0x330]
    W32(c.esp + 0x1F0u, c.edx);  // 004DF767 mov [esp+0x1F0], edx
    Push(c, c.ecx);  // 004DF76E push ecx
    c.edx = c.esp + 0xA0u;  // 004DF76F lea edx, [esp+0xA0]
    Push(c, c.edx);  // 004DF776 push edx
    Push(c, c.esi);  // 004DF777 push esi
    W32(c.esp + 0x200u, c.eax);  // 004DF778 mov [esp+0x200], eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004DF77F movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004DF788 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004DF791 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF7A0);  // 004DF79A call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 004DF7A0 mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 004DF7A7 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 004DF7AE mov edx, [esp+0xB0]
    Push(c, c.ebp);  // 004DF7B5 push ebp
    W32(c.esp + 0x214u, c.eax);  // 004DF7B6 mov [esp+0x214], eax
    c.eax = c.esp + 0x1FCu;  // 004DF7BD lea eax, [esp+0x1FC]
    Push(c, c.eax);  // 004DF7C4 push eax
    W32(c.esp + 0x21Cu, c.ecx);  // 004DF7C5 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x218u;  // 004DF7CC lea ecx, [esp+0x218]
    Push(c, c.ecx);  // 004DF7D3 push ecx
    Push(c, 0x54E3B2B6u);  // 004DF7D4 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF7D9 push edi
    W32(c.esp + 0x22Cu, c.edx);  // 004DF7DA mov [esp+0x22C], edx
    CallAt(c, R32(0x9224C0u), 0x004DF7E7);  // 004DF7E1 call [0x009224C0]
    c.ecx = c.esp + 0x168u;  // 004DF7E7 lea ecx, [esp+0x168]
loc_004DF7EE:
    c.esp = c.esp + 0x2Cu;  // 004DF7EE add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DF7F1 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DF7FD);  // 004DF7F8 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DF7FD mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DF802 push eax
    Push(c, c.ecx);  // 004DF803 push ecx
    c.eax = c.esp;  // 004DF804 mov eax, esp
    W32(c.eax, c.edi);  // 004DF806 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DF808 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DF811);  // 004DF80C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DF811 add esp, 0x08
    Push(c, c.ecx);  // 004DF814 push ecx
    c.eax = c.esp;  // 004DF815 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF817 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF81B mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF822);  // 004DF81D call 0x00129400
    c.ecx = R32(c.eax);  // 004DF822 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF824 add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_004DF9F1;  // 004DF82D jnz 0x004DF9F1
    Push(c, c.esi);  // 004DF833 push esi
    CallAt(c, R32(0x922B38u), 0x004DF83A);  // 004DF834 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF83A fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF840 fxch st1
    c.esp = c.esp + 0x4u;  // 004DF842 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF845 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF847 fstp st0
    if (da > db) {  // 004DF849 jbe 0x004DF852
        c.eax = 0x1u;  // 004DF84B mov eax, 0x01
        goto loc_004DF854;  // 004DF850 jmp 0x004DF854
    }
    c.eax = 0u;  // 004DF852 xor eax, eax
loc_004DF854:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF854 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF85F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF9F1;  // 004DF863 jnp 0x004DF9F1
    c.edx = c.esp + 0x14Cu;  // 004DF869 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 004DF870 push edx
    c.ecx = c.esp + 0x324u;  // 004DF871 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF87D);  // 004DF878 call 0x0011A170
    Push(c, c.eax);  // 004DF87D push eax
    c.eax = c.esp + 0x2B0u;  // 004DF87E lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 004DF885 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x7u));  // 004DF886 mov byte ptr [esp+0x31C], 0x07
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 004DF88E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x004DF89B);  // 004DF896 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF89B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF8A1 add esp, 0x08
    Push(c, c.eax);  // 004DF8A4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF8A5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF8B0);  // 004DF8AB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF8B0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF8B4 push ecx
    c.ebp = c.eax;  // 004DF8B5 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 004DF8B7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DF8BB push edx
    c.ecx = c.ebp;  // 004DF8BC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF8C3);  // 004DF8BE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF8C3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 004DF8C6 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 004DF8CC jnz 0x004DF8FD
        c.eax = c.esp + 0x18Cu;  // 004DF8CE lea eax, [esp+0x18C]
        Push(c, c.eax);  // 004DF8D5 push eax
        c.ecx = c.esp + 0x2F0u;  // 004DF8D6 lea ecx, [esp+0x2F0]
        Push(c, c.ecx);  // 004DF8DD push ecx
        c.ecx = c.ebp;  // 004DF8DE mov ecx, ebp
        W32(c.esp + 0x194u, 0x8BA57D6Au);  // 004DF8E0 mov dword ptr [esp+0x194], 0x8BA57D6A
        W32(c.esp + 0x198u, c.ebx);  // 004DF8EB mov [esp+0x198], ebx
        CallAt(c, 0x004608A0, 0x004DF8F7);  // 004DF8F2 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF8F7 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 004DF8F9 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF8FD mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF900 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF908 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF90F push edx
    c.eax = c.esp + 0xACu;  // 004DF910 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 004DF917 push eax
    Push(c, c.esi);  // 004DF918 push esi
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004DF919 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004DF922 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004DF92B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922620u), 0x004DF93A);  // 004DF934 call [0x00922620]
    c.ecx = R32(c.esp + 0xB4u);  // 004DF93A mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 004DF941 mov edx, [esp+0xB8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF948 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xBCu);  // 004DF950 mov eax, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.ecx);  // 004DF957 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x330u;  // 004DF95E lea ecx, [esp+0x330]
    W32(c.esp + 0x220u, c.edx);  // 004DF965 mov [esp+0x220], edx
    Push(c, c.ecx);  // 004DF96C push ecx
    c.edx = c.esp + 0xD0u;  // 004DF96D lea edx, [esp+0xD0]
    Push(c, c.edx);  // 004DF974 push edx
    Push(c, c.esi);  // 004DF975 push esi
    W32(c.esp + 0x230u, c.eax);  // 004DF976 mov [esp+0x230], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004DF97D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004DF986 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004DF98F movss [esp+0xE0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF99E);  // 004DF998 call [0x0092261C]
    c.eax = R32(c.esp + 0xD8u);  // 004DF99E mov eax, [esp+0xD8]
    c.ecx = R32(c.esp + 0xDCu);  // 004DF9A5 mov ecx, [esp+0xDC]
    c.edx = R32(c.esp + 0xE0u);  // 004DF9AC mov edx, [esp+0xE0]
    Push(c, c.ebp);  // 004DF9B3 push ebp
    W32(c.esp + 0x244u, c.eax);  // 004DF9B4 mov [esp+0x244], eax
    c.eax = c.esp + 0x22Cu;  // 004DF9BB lea eax, [esp+0x22C]
    Push(c, c.eax);  // 004DF9C2 push eax
    W32(c.esp + 0x24Cu, c.ecx);  // 004DF9C3 mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x248u;  // 004DF9CA lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 004DF9D1 push ecx
    Push(c, 0x54E3B2B6u);  // 004DF9D2 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF9D7 push edi
    W32(c.esp + 0x25Cu, c.edx);  // 004DF9D8 mov [esp+0x25C], edx
    CallAt(c, R32(0x9224C0u), 0x004DF9E5);  // 004DF9DF call [0x009224C0]
    c.ecx = c.esp + 0x178u;  // 004DF9E5 lea ecx, [esp+0x178]
    goto loc_004DF7EE;  // 004DF9EC jmp 0x004DF7EE
loc_004DF9F1:
    c.edx = c.esp + 0x130u;  // 004DF9F1 lea edx, [esp+0x130]
    Push(c, c.edx);  // 004DF9F8 push edx
    c.ecx = c.esp + 0x324u;  // 004DF9F9 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DFA05);  // 004DFA00 call 0x0011A170
    Push(c, c.eax);  // 004DFA05 push eax
    c.eax = c.esp + 0x2A8u;  // 004DFA06 lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 004DFA0D push eax
    W8(c.esp + 0x31Cu, uint8_t(0x8u));  // 004DFA0E mov byte ptr [esp+0x31C], 0x08
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 004DFA16 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x004DFA23);  // 004DFA1E call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFA23 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFA29 add esp, 0x08
    Push(c, c.eax);  // 004DFA2C push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFA2D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFA38);  // 004DFA33 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFA38 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFA3C push ecx
    c.ebp = c.eax;  // 004DFA3D mov ebp, eax
    c.edx = c.esp + 0x24u;  // 004DFA3F lea edx, [esp+0x24]
    Push(c, c.edx);  // 004DFA43 push edx
    c.ecx = c.ebp;  // 004DFA44 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFA4B);  // 004DFA46 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFA4B mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004DFA4E mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 004DFA54 jnz 0x004DFA85
        c.eax = c.esp + 0x19Cu;  // 004DFA56 lea eax, [esp+0x19C]
        Push(c, c.eax);  // 004DFA5D push eax
        c.ecx = c.esp + 0x2E0u;  // 004DFA5E lea ecx, [esp+0x2E0]
        Push(c, c.ecx);  // 004DFA65 push ecx
        c.ecx = c.ebp;  // 004DFA66 mov ecx, ebp
        W32(c.esp + 0x1A4u, 0xBEB4F706u);  // 004DFA68 mov dword ptr [esp+0x1A4], 0xBEB4F706
        W32(c.esp + 0x1A8u, c.ebx);  // 004DFA73 mov [esp+0x1A8], ebx
        CallAt(c, 0x004608A0, 0x004DFA7F);  // 004DFA7A call 0x004608A0
        c.eax = R32(c.eax);  // 004DFA7F mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 004DFA81 mov [esp+0x20], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFA85 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFA88 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFA90 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFA97 push edx
    c.eax = c.esp + 0xDCu;  // 004DFA98 lea eax, [esp+0xDC]
    Push(c, c.eax);  // 004DFA9F push eax
    Push(c, c.esi);  // 004DFAA0 push esi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 004DFAA1 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004DFAAA movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004DFAB3 movss [esp+0xEC], xmm0
    CallAt(c, R32(0x922620u), 0x004DFAC2);  // 004DFABC call [0x00922620]
    c.ecx = R32(c.esp + 0xE4u);  // 004DFAC2 mov ecx, [esp+0xE4]
    c.edx = R32(c.esp + 0xE8u);  // 004DFAC9 mov edx, [esp+0xE8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFAD0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xECu);  // 004DFAD8 mov eax, [esp+0xEC]
    W32(c.esp + 0x24Cu, c.ecx);  // 004DFADF mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x330u;  // 004DFAE6 lea ecx, [esp+0x330]
    W32(c.esp + 0x250u, c.edx);  // 004DFAED mov [esp+0x250], edx
    Push(c, c.ecx);  // 004DFAF4 push ecx
    c.edx = c.esp + 0x100u;  // 004DFAF5 lea edx, [esp+0x100]
    Push(c, c.edx);  // 004DFAFC push edx
    Push(c, c.esi);  // 004DFAFD push esi
    W32(c.esp + 0x260u, c.eax);  // 004DFAFE mov [esp+0x260], eax
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004DFB05 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004DFB0E movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004DFB17 movss [esp+0x110], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFB26);  // 004DFB20 call [0x0092261C]
    c.eax = R32(c.esp + 0x108u);  // 004DFB26 mov eax, [esp+0x108]
    c.ecx = R32(c.esp + 0x10Cu);  // 004DFB2D mov ecx, [esp+0x10C]
    c.edx = R32(c.esp + 0x110u);  // 004DFB34 mov edx, [esp+0x110]
    Push(c, c.ebp);  // 004DFB3B push ebp
    W32(c.esp + 0x274u, c.eax);  // 004DFB3C mov [esp+0x274], eax
    c.eax = c.esp + 0x25Cu;  // 004DFB43 lea eax, [esp+0x25C]
    Push(c, c.eax);  // 004DFB4A push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 004DFB4B mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 004DFB52 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 004DFB59 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFB5A push 0x54E3B2B6
    Push(c, c.edi);  // 004DFB5F push edi
    W32(c.esp + 0x28Cu, c.edx);  // 004DFB60 mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x004DFB6D);  // 004DFB67 call [0x009224C0]
    c.ecx = c.esp + 0x15Cu;  // 004DFB6D lea ecx, [esp+0x15C]
loc_004DFB74:
    c.esp = c.esp + 0x2Cu;  // 004DFB74 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DFB77 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DFB83);  // 004DFB7E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DFB83 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DFB88 push eax
    Push(c, c.ecx);  // 004DFB89 push ecx
    c.eax = c.esp;  // 004DFB8A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004DFB8C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004DFB90 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004DFB97);  // 004DFB92 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DFB97 add esp, 0x08
    goto loc_004DF110;  // 004DFB9A jmp 0x004DF110
loc_004DFB9F:
    c.edx = c.esp + 0x138u;  // 004DFB9F lea edx, [esp+0x138]
    Push(c, c.edx);  // 004DFBA6 push edx
    CallAt(c, 0x0011A170, 0x004DFBAC);  // 004DFBA7 call 0x0011A170
    Push(c, c.eax);  // 004DFBAC push eax
    c.eax = c.esp + 0x2B8u;  // 004DFBAD lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 004DFBB4 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x9u));  // 004DFBB5 mov byte ptr [esp+0x31C], 0x09
    W32(c.esp + 0x18u, 0x8AA69263u);  // 004DFBBD mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x004DFBCA);  // 004DFBC5 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFBCA mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFBD0 add esp, 0x08
    Push(c, c.eax);  // 004DFBD3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFBD4 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFBDF);  // 004DFBDA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFBDF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFBE3 push ecx
    c.ebp = c.eax;  // 004DFBE4 mov ebp, eax
    c.edx = c.esp + 0x2Cu;  // 004DFBE6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004DFBEA push edx
    c.ecx = c.ebp;  // 004DFBEB mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFBF2);  // 004DFBED call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFBF2 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004DFBF5 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 004DFBFB jnz 0x004DFC2C
        c.eax = c.esp + 0x164u;  // 004DFBFD lea eax, [esp+0x164]
        Push(c, c.eax);  // 004DFC04 push eax
        c.ecx = c.esp + 0x300u;  // 004DFC05 lea ecx, [esp+0x300]
        Push(c, c.ecx);  // 004DFC0C push ecx
        c.ecx = c.ebp;  // 004DFC0D mov ecx, ebp
        W32(c.esp + 0x16Cu, 0x8AA69263u);  // 004DFC0F mov dword ptr [esp+0x16C], 0x8AA69263
        W32(c.esp + 0x170u, c.ebx);  // 004DFC1A mov [esp+0x170], ebx
        CallAt(c, 0x004608A0, 0x004DFC26);  // 004DFC21 call 0x004608A0
        c.eax = R32(c.eax);  // 004DFC26 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 004DFC28 mov [esp+0x28], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFC2C mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFC2F movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFC37 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFC3E push edx
    c.eax = c.esp + 0x10Cu;  // 004DFC3F lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004DFC46 push eax
    Push(c, c.esi);  // 004DFC47 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 004DFC48 movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 004DFC51 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 004DFC5A movss [esp+0x11C], xmm0
    CallAt(c, R32(0x922620u), 0x004DFC69);  // 004DFC63 call [0x00922620]
    c.ecx = R32(c.esp + 0x114u);  // 004DFC69 mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 004DFC70 mov edx, [esp+0x118]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFC77 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x11Cu);  // 004DFC7F mov eax, [esp+0x11C]
    W32(c.esp + 0x27Cu, c.ecx);  // 004DFC86 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x330u;  // 004DFC8D lea ecx, [esp+0x330]
    W32(c.esp + 0x280u, c.edx);  // 004DFC94 mov [esp+0x280], edx
    Push(c, c.ecx);  // 004DFC9B push ecx
    c.edx = c.esp + 0x130u;  // 004DFC9C lea edx, [esp+0x130]
    Push(c, c.edx);  // 004DFCA3 push edx
    Push(c, c.esi);  // 004DFCA4 push esi
    W32(c.esp + 0x290u, c.eax);  // 004DFCA5 mov [esp+0x290], eax
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 004DFCAC movss [esp+0x138], xmm0
    W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 004DFCB5 movss [esp+0x13C], xmm0
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 004DFCBE movss [esp+0x140], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFCCD);  // 004DFCC7 call [0x0092261C]
    c.eax = R32(c.esp + 0x138u);  // 004DFCCD mov eax, [esp+0x138]
    c.ecx = R32(c.esp + 0x13Cu);  // 004DFCD4 mov ecx, [esp+0x13C]
    c.edx = R32(c.esp + 0x140u);  // 004DFCDB mov edx, [esp+0x140]
    Push(c, c.ebp);  // 004DFCE2 push ebp
    W32(c.esp + 0x2A4u, c.eax);  // 004DFCE3 mov [esp+0x2A4], eax
    c.eax = c.esp + 0x28Cu;  // 004DFCEA lea eax, [esp+0x28C]
    Push(c, c.eax);  // 004DFCF1 push eax
    W32(c.esp + 0x2ACu, c.ecx);  // 004DFCF2 mov [esp+0x2AC], ecx
    c.ecx = c.esp + 0x2A8u;  // 004DFCF9 lea ecx, [esp+0x2A8]
    Push(c, c.ecx);  // 004DFD00 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFD01 push 0x54E3B2B6
    Push(c, c.edi);  // 004DFD06 push edi
    W32(c.esp + 0x2BCu, c.edx);  // 004DFD07 mov [esp+0x2BC], edx
    CallAt(c, R32(0x9224C0u), 0x004DFD14);  // 004DFD0E call [0x009224C0]
    c.ecx = c.esp + 0x164u;  // 004DFD14 lea ecx, [esp+0x164]
    goto loc_004DFB74;  // 004DFD1B jmp 0x004DFB74
loc_004DFD20:
    c.edx = c.esp + 0x12Cu;  // 004DFD20 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 004DFD27 push edx
    c.ecx = c.esp + 0x324u;  // 004DFD28 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DFD34);  // 004DFD2F call 0x0011A170
    Push(c, c.eax);  // 004DFD34 push eax
    c.eax = c.esp + 0x29Cu;  // 004DFD35 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 004DFD3C push eax
    W8(c.esp + 0x31Cu, uint8_t(0xAu));  // 004DFD3D mov byte ptr [esp+0x31C], 0x0A
    W32(c.esp + 0x18u, 0x345EAC56u);  // 004DFD45 mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x004DFD52);  // 004DFD4D call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFD52 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFD58 add esp, 0x08
    Push(c, c.eax);  // 004DFD5B push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFD5C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFD67);  // 004DFD62 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFD67 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFD6B push ecx
    c.ebp = c.eax;  // 004DFD6C mov ebp, eax
    c.edx = c.esp + 0x34u;  // 004DFD6E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004DFD72 push edx
    c.ecx = c.ebp;  // 004DFD73 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFD7A);  // 004DFD75 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFD7A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 004DFD7D mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 004DFD83 jnz 0x004DFDB4
        c.eax = c.esp + 0x154u;  // 004DFD85 lea eax, [esp+0x154]
        Push(c, c.eax);  // 004DFD8C push eax
        c.ecx = c.esp + 0x2C8u;  // 004DFD8D lea ecx, [esp+0x2C8]
        Push(c, c.ecx);  // 004DFD94 push ecx
        c.ecx = c.ebp;  // 004DFD95 mov ecx, ebp
        W32(c.esp + 0x15Cu, 0x345EAC56u);  // 004DFD97 mov dword ptr [esp+0x15C], 0x345EAC56
        W32(c.esp + 0x160u, c.ebx);  // 004DFDA2 mov [esp+0x160], ebx
        CallAt(c, 0x004608A0, 0x004DFDAE);  // 004DFDA9 call 0x004608A0
        c.eax = R32(c.eax);  // 004DFDAE mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 004DFDB0 mov [esp+0x30], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFDB4 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFDB7 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFDBF lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFDC6 push edx
    c.eax = c.esp + 0xD0u;  // 004DFDC7 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 004DFDCE push eax
    Push(c, c.esi);  // 004DFDCF push esi
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004DFDD0 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004DFDD9 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004DFDE2 movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922620u), 0x004DFDF1);  // 004DFDEB call [0x00922620]
    c.ecx = R32(c.esp + 0xD8u);  // 004DFDF1 mov ecx, [esp+0xD8]
    c.edx = R32(c.esp + 0xDCu);  // 004DFDF8 mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFDFF movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xE0u);  // 004DFE07 mov eax, [esp+0xE0]
    W32(c.esp + 0x1F8u, c.ecx);  // 004DFE0E mov [esp+0x1F8], ecx
    c.ecx = c.esp + 0x330u;  // 004DFE15 lea ecx, [esp+0x330]
    W32(c.esp + 0x1FCu, c.edx);  // 004DFE1C mov [esp+0x1FC], edx
    Push(c, c.ecx);  // 004DFE23 push ecx
    c.edx = c.esp + 0x64u;  // 004DFE24 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004DFE28 push edx
    Push(c, c.esi);  // 004DFE29 push esi
    W32(c.esp + 0x20Cu, c.eax);  // 004DFE2A mov [esp+0x20C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004DFE31 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004DFE37 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004DFE3D movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFE49);  // 004DFE43 call [0x0092261C]
    c.eax = R32(c.esp + 0x6Cu);  // 004DFE49 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 004DFE4D mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 004DFE51 mov edx, [esp+0x74]
    Push(c, c.ebp);  // 004DFE55 push ebp
    W32(c.esp + 0x1D8u, c.eax);  // 004DFE56 mov [esp+0x1D8], eax
    c.eax = c.esp + 0x208u;  // 004DFE5D lea eax, [esp+0x208]
    Push(c, c.eax);  // 004DFE64 push eax
    W32(c.esp + 0x1E0u, c.ecx);  // 004DFE65 mov [esp+0x1E0], ecx
    c.ecx = c.esp + 0x1DCu;  // 004DFE6C lea ecx, [esp+0x1DC]
    Push(c, c.ecx);  // 004DFE73 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFE74 push 0x54E3B2B6
    Push(c, c.edi);  // 004DFE79 push edi
    W32(c.esp + 0x1F0u, c.edx);  // 004DFE7A mov [esp+0x1F0], edx
    CallAt(c, R32(0x9224C0u), 0x004DFE87);  // 004DFE81 call [0x009224C0]
    c.ecx = c.esp + 0x158u;  // 004DFE87 lea ecx, [esp+0x158]
loc_004DFE8E:
    c.esp = c.esp + 0x2Cu;  // 004DFE8E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DFE91 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DFE9D);  // 004DFE98 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DFE9D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DFEA2 push eax
    Push(c, c.ecx);  // 004DFEA3 push ecx
    c.eax = c.esp;  // 004DFEA4 mov eax, esp
    W32(c.eax, c.edi);  // 004DFEA6 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DFEA8 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DFEB1);  // 004DFEAC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DFEB1 add esp, 0x08
loc_004DFEB4:
    Push(c, 0x3D4CCCCDu);  // 004DFEB4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DFEBE);  // 004DFEB9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DFEBE add esp, 0x04
    goto loc_004DED70;  // 004DFEC1 jmp 0x004DED70
}

// BroLvl_tunisia_ScrEnt_GetAnimname_HashScriptString_tag_driver (004DF10C): calls the script interface's 0x170E0 ("tag_driver"), a tail jump to 0x4DEDAC, the script interface's 0x170E0, a tail jump to 0x4DEDE0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x4DEDC1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's 0x170E0, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_Wait, a tail jump to 0x4DED70; sets to 1 the byte +0x31C of an object it holds (the level object for a notify)
void BroLvl_tunisia_ScrEnt_GetAnimname_HashScriptString_tag_driver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    goto loc_004DF10C;
loc_004DED70:
    c.ecx = c.esp + 0x324u;  // 004DED70 lea ecx, [esp+0x324]
    Push(c, 0x7F5C28u);  // 004DED77 push 0x7F5C28
    Push(c, c.ecx);  // 004DED7C push ecx
    CallAt(c, 0x0011D7C0, 0x004DED82);  // 004DED7D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004DED82 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004DFEB4;  // 004DED87 jz 0x004DFEB4
    Push(c, c.esi);  // 004DED8D push esi
    CallAt(c, R32(0x922B38u), 0x004DED94);  // 004DED8E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DED94 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004DED9A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DED9D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DED9F fstp st0
    if (da > db) {  // 004DEDA1 jbe 0x004DEDAA
        c.eax = 0x1u;  // 004DEDA3 mov eax, 0x01
        goto loc_004DEDAC;  // 004DEDA8 jmp 0x004DEDAC
    }
    c.eax = 0u;  // 004DEDAA xor eax, eax
loc_004DEDAC:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DEDAC cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DEDB7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF110;  // 004DEDBB jnp 0x004DF110
loc_004DEDC1:
    Push(c, c.esi);  // 004DEDC1 push esi
    CallAt(c, R32(0x922B38u), 0x004DEDC8);  // 004DEDC2 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DEDC8 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004DEDCE add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DEDD1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DEDD3 fstp st0
    if (da > db) {  // 004DEDD5 jbe 0x004DEDDE
        c.eax = 0x1u;  // 004DEDD7 mov eax, 0x01
        goto loc_004DEDE0;  // 004DEDDC jmp 0x004DEDE0
    }
    c.eax = 0u;  // 004DEDDE xor eax, eax
loc_004DEDE0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DEDE0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DEDEB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x320u;  // 004DEDEF lea ecx, [esp+0x320]
    if (EvenParity(ua & ub)) {  // 004DEDF6 jnp 0x004DEFA0
        c.edx = c.esp + 0x140u;  // 004DEDFC lea edx, [esp+0x140]
        Push(c, c.edx);  // 004DEE03 push edx
        CallAt(c, 0x0011A170, 0x004DEE09);  // 004DEE04 call 0x0011A170
        Push(c, c.eax);  // 004DEE09 push eax
        c.eax = c.esp + 0x298u;  // 004DEE0A lea eax, [esp+0x298]
        Push(c, c.eax);  // 004DEE11 push eax
        W8(c.esp + 0x31Cu, uint8_t(0x1u));  // 004DEE12 mov byte ptr [esp+0x31C], 0x01
        W32(c.esp + 0x18u, 0x3453EC23u);  // 004DEE1A mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x004DEE27);  // 004DEE22 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004DEE27 mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004DEE2D add esp, 0x08
        Push(c, c.eax);  // 004DEE30 push eax
        c.ecx = c.ecx + 0x19Cu;  // 004DEE31 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x004DEE3C);  // 004DEE37 call 0x004641E0
        c.ecx = c.esp + 0x10u;  // 004DEE3C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004DEE40 push ecx
        c.ebp = c.eax;  // 004DEE41 mov ebp, eax
        c.edx = c.esp + 0x38u;  // 004DEE43 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004DEE47 push edx
        c.ecx = c.ebp;  // 004DEE48 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x004DEE4F);  // 004DEE4A call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 004DEE4F mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x34u);  // 004DEE52 mov eax, [esp+0x34]
        if (c.eax == c.ecx) {  // 004DEE58 jnz 0x004DEE89
            c.eax = c.esp + 0x184u;  // 004DEE5A lea eax, [esp+0x184]
            Push(c, c.eax);  // 004DEE61 push eax
            c.ecx = c.esp + 0x308u;  // 004DEE62 lea ecx, [esp+0x308]
            Push(c, c.ecx);  // 004DEE69 push ecx
            c.ecx = c.ebp;  // 004DEE6A mov ecx, ebp
            W32(c.esp + 0x18Cu, 0x3453EC23u);  // 004DEE6C mov dword ptr [esp+0x18C], 0x3453EC23
            W32(c.esp + 0x190u, c.ebx);  // 004DEE77 mov [esp+0x190], ebx
            CallAt(c, 0x004608A0, 0x004DEE83);  // 004DEE7E call 0x004608A0
            c.eax = R32(c.eax);  // 004DEE83 mov eax, [eax]
            W32(c.esp + 0x34u, c.eax);  // 004DEE85 mov [esp+0x34], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 004DEE89 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 004DEE8C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x324u;  // 004DEE94 lea edx, [esp+0x324]
        Push(c, c.edx);  // 004DEE9B push edx
        c.eax = c.esp + 0x118u;  // 004DEE9C lea eax, [esp+0x118]
        Push(c, c.eax);  // 004DEEA3 push eax
        Push(c, c.esi);  // 004DEEA4 push esi
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 004DEEA5 movss [esp+0x120], xmm0
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 004DEEAE movss [esp+0x124], xmm0
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 004DEEB7 movss [esp+0x128], xmm0
        CallAt(c, R32(0x922620u), 0x004DEEC6);  // 004DEEC0 call [0x00922620]
        c.ecx = R32(c.esp + 0x120u);  // 004DEEC6 mov ecx, [esp+0x120]
        c.edx = R32(c.esp + 0x124u);  // 004DEECD mov edx, [esp+0x124]
        LoadSS(c, 0, R32(0x922EB8u));  // 004DEED4 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x128u);  // 004DEEDC mov eax, [esp+0x128]
        W32(c.esp + 0x288u, c.ecx);  // 004DEEE3 mov [esp+0x288], ecx
        c.ecx = c.esp + 0x330u;  // 004DEEEA lea ecx, [esp+0x330]
        W32(c.esp + 0x28Cu, c.edx);  // 004DEEF1 mov [esp+0x28C], edx
        Push(c, c.ecx);  // 004DEEF8 push ecx
        c.edx = c.esp + 0x7Cu;  // 004DEEF9 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 004DEEFD push edx
        Push(c, c.esi);  // 004DEEFE push esi
        W32(c.esp + 0x29Cu, c.eax);  // 004DEEFF mov [esp+0x29C], eax
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004DEF06 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004DEF0F movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004DEF18 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x004DEF27);  // 004DEF21 call [0x0092261C]
        c.eax = R32(c.esp + 0x84u);  // 004DEF27 mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 004DEF2E mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 004DEF35 mov edx, [esp+0x8C]
        Push(c, c.ebp);  // 004DEF3C push ebp
        W32(c.esp + 0x1F0u, c.eax);  // 004DEF3D mov [esp+0x1F0], eax
        c.eax = c.esp + 0x298u;  // 004DEF44 lea eax, [esp+0x298]
        Push(c, c.eax);  // 004DEF4B push eax
        W32(c.esp + 0x1F8u, c.ecx);  // 004DEF4C mov [esp+0x1F8], ecx
        c.ecx = c.esp + 0x1F4u;  // 004DEF53 lea ecx, [esp+0x1F4]
        Push(c, c.ecx);  // 004DEF5A push ecx
        Push(c, 0x54E3B2B6u);  // 004DEF5B push 0x54E3B2B6
        Push(c, c.edi);  // 004DEF60 push edi
        W32(c.esp + 0x208u, c.edx);  // 004DEF61 mov [esp+0x208], edx
        CallAt(c, R32(0x9224C0u), 0x004DEF6E);  // 004DEF68 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 004DEF6E add esp, 0x2C
        c.ecx = c.esp + 0x140u;  // 004DEF71 lea ecx, [esp+0x140]
        W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DEF78 mov byte ptr [esp+0x314], bl
        CallAt(c, 0x0011D640, 0x004DEF84);  // 004DEF7F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 004DEF84 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004DEF89 push eax
        Push(c, c.ecx);  // 004DEF8A push ecx
        c.eax = c.esp;  // 004DEF8B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004DEF8D mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004DEF91 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004DEF98);  // 004DEF93 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004DEF98 add esp, 0x08
        goto loc_004DEDC1;  // 004DEF9B jmp 0x004DEDC1
    }
    c.edx = c.esp + 0x148u;  // 004DEFA0 lea edx, [esp+0x148]
    Push(c, c.edx);  // 004DEFA7 push edx
    CallAt(c, 0x0011A170, 0x004DEFAD);  // 004DEFA8 call 0x0011A170
    Push(c, c.eax);  // 004DEFAD push eax
    c.eax = c.esp + 0x2B4u;  // 004DEFAE lea eax, [esp+0x2B4]
    Push(c, c.eax);  // 004DEFB5 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x2u));  // 004DEFB6 mov byte ptr [esp+0x31C], 0x02
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 004DEFBE mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x004DEFCB);  // 004DEFC6 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DEFCB mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DEFD1 add esp, 0x08
    Push(c, c.eax);  // 004DEFD4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DEFD5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DEFE0);  // 004DEFDB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DEFE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DEFE4 push ecx
    c.ebp = c.eax;  // 004DEFE5 mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 004DEFE7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004DEFEB push edx
    c.ecx = c.ebp;  // 004DEFEC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DEFF3);  // 004DEFEE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DEFF3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 004DEFF6 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 004DEFFC jnz 0x004DF02D
        c.eax = c.esp + 0x174u;  // 004DEFFE lea eax, [esp+0x174]
        Push(c, c.eax);  // 004DF005 push eax
        c.ecx = c.esp + 0x2D8u;  // 004DF006 lea ecx, [esp+0x2D8]
        Push(c, c.ecx);  // 004DF00D push ecx
        c.ecx = c.ebp;  // 004DF00E mov ecx, ebp
        W32(c.esp + 0x17Cu, 0x8BD5B2F2u);  // 004DF010 mov dword ptr [esp+0x17C], 0x8BD5B2F2
        W32(c.esp + 0x180u, c.ebx);  // 004DF01B mov [esp+0x180], ebx
        CallAt(c, 0x004608A0, 0x004DF027);  // 004DF022 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF027 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 004DF029 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF02D mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF030 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF038 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF03F push edx
    c.eax = c.esp + 0x40u;  // 004DF040 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004DF044 push eax
    Push(c, c.esi);  // 004DF045 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DF046 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004DF04C movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DF052 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004DF05E);  // 004DF058 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 004DF05E mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004DF062 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF066 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 004DF06E mov eax, [esp+0x50]
    W32(c.esp + 0x240u, c.ecx);  // 004DF072 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x330u;  // 004DF079 lea ecx, [esp+0x330]
    W32(c.esp + 0x244u, c.edx);  // 004DF080 mov [esp+0x244], edx
    Push(c, c.ecx);  // 004DF087 push ecx
    c.edx = c.esp + 0x94u;  // 004DF088 lea edx, [esp+0x94]
    Push(c, c.edx);  // 004DF08F push edx
    Push(c, c.esi);  // 004DF090 push esi
    W32(c.esp + 0x254u, c.eax);  // 004DF091 mov [esp+0x254], eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004DF098 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004DF0A1 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004DF0AA movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF0B9);  // 004DF0B3 call [0x0092261C]
    c.eax = R32(c.esp + 0x9Cu);  // 004DF0B9 mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0xA0u);  // 004DF0C0 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004DF0C7 mov edx, [esp+0xA4]
    Push(c, c.ebp);  // 004DF0CE push ebp
    W32(c.esp + 0x1C0u, c.eax);  // 004DF0CF mov [esp+0x1C0], eax
    c.eax = c.esp + 0x250u;  // 004DF0D6 lea eax, [esp+0x250]
    Push(c, c.eax);  // 004DF0DD push eax
    W32(c.esp + 0x1C8u, c.ecx);  // 004DF0DE mov [esp+0x1C8], ecx
    c.ecx = c.esp + 0x1C4u;  // 004DF0E5 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 004DF0EC push ecx
    Push(c, 0x54E3B2B6u);  // 004DF0ED push 0x54E3B2B6
    Push(c, c.edi);  // 004DF0F2 push edi
    W32(c.esp + 0x1D8u, c.edx);  // 004DF0F3 mov [esp+0x1D8], edx
    CallAt(c, R32(0x9224C0u), 0x004DF100);  // 004DF0FA call [0x009224C0]
    c.ecx = c.esp + 0x174u;  // 004DF100 lea ecx, [esp+0x174]
    goto loc_004DFE8E;  // 004DF107 jmp 0x004DFE8E
loc_004DF10C:
    c.esp = c.esp;  // 004DF10C lea esp, [esp]
loc_004DF110:
    Push(c, c.esi);  // 004DF110 push esi
    CallAt(c, R32(0x922B38u), 0x004DF117);  // 004DF111 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF117 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF11D fxch st1
    c.esp = c.esp + 0x4u;  // 004DF11F add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF122 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF124 fstp st0
    if (da > db) {  // 004DF126 jbe 0x004DF12F
        c.eax = 0x1u;  // 004DF128 mov eax, 0x01
        goto loc_004DF131;  // 004DF12D jmp 0x004DF131
    }
    c.eax = 0u;  // 004DF12F xor eax, eax
loc_004DF131:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF131 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF13C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DFD20;  // 004DF140 jnp 0x004DFD20
    Push(c, c.ecx);  // 004DF146 push ecx
    c.eax = c.esp;  // 004DF147 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF149 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF14D mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF154);  // 004DF14F call 0x00129400
    c.ecx = R32(c.eax);  // 004DF154 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF156 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004DF64F;  // 004DF15F jnz 0x004DF64F
    c.edx = c.esp + 0x150u;  // 004DF165 lea edx, [esp+0x150]
    Push(c, c.edx);  // 004DF16C push edx
    c.ecx = c.esp + 0x324u;  // 004DF16D lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF179);  // 004DF174 call 0x0011A170
    Push(c, c.eax);  // 004DF179 push eax
    c.eax = c.esp + 0x2A4u;  // 004DF17A lea eax, [esp+0x2A4]
    Push(c, c.eax);  // 004DF181 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x3u));  // 004DF182 mov byte ptr [esp+0x31C], 0x03
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 004DF18A mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x004DF197);  // 004DF192 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF197 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF19D add esp, 0x08
    Push(c, c.eax);  // 004DF1A0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF1A1 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF1AC);  // 004DF1A7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF1AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF1B0 push ecx
    c.ebp = c.eax;  // 004DF1B1 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 004DF1B3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004DF1B7 push edx
    c.ecx = c.ebp;  // 004DF1B8 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF1BF);  // 004DF1BA call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF1BF mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 004DF1C2 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 004DF1C8 jnz 0x004DF1F9
        c.eax = c.esp + 0x194u;  // 004DF1CA lea eax, [esp+0x194]
        Push(c, c.eax);  // 004DF1D1 push eax
        c.ecx = c.esp + 0x2E8u;  // 004DF1D2 lea ecx, [esp+0x2E8]
        Push(c, c.ecx);  // 004DF1D9 push ecx
        c.ecx = c.ebp;  // 004DF1DA mov ecx, ebp
        W32(c.esp + 0x19Cu, 0x95F5DF60u);  // 004DF1DC mov dword ptr [esp+0x19C], 0x95F5DF60
        W32(c.esp + 0x1A0u, c.ebx);  // 004DF1E7 mov [esp+0x1A0], ebx
        CallAt(c, 0x004608A0, 0x004DF1F3);  // 004DF1EE call 0x004608A0
        c.eax = R32(c.eax);  // 004DF1F3 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 004DF1F5 mov [esp+0x1C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF1F9 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF1FC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF204 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF20B push edx
    c.eax = c.esp + 0x100u;  // 004DF20C lea eax, [esp+0x100]
    Push(c, c.eax);  // 004DF213 push eax
    Push(c, c.esi);  // 004DF214 push esi
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004DF215 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004DF21E movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004DF227 movss [esp+0x110], xmm0
    CallAt(c, R32(0x922620u), 0x004DF236);  // 004DF230 call [0x00922620]
    c.ecx = R32(c.esp + 0x108u);  // 004DF236 mov ecx, [esp+0x108]
    c.edx = R32(c.esp + 0x10Cu);  // 004DF23D mov edx, [esp+0x10C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF244 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x110u);  // 004DF24C mov eax, [esp+0x110]
    W32(c.esp + 0x270u, c.ecx);  // 004DF253 mov [esp+0x270], ecx
    c.ecx = c.esp + 0x330u;  // 004DF25A lea ecx, [esp+0x330]
    W32(c.esp + 0x274u, c.edx);  // 004DF261 mov [esp+0x274], edx
    Push(c, c.ecx);  // 004DF268 push ecx
    c.edx = c.esp + 0xACu;  // 004DF269 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004DF270 push edx
    Push(c, c.esi);  // 004DF271 push esi
    W32(c.esp + 0x284u, c.eax);  // 004DF272 mov [esp+0x284], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004DF279 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004DF282 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004DF28B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF29A);  // 004DF294 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 004DF29A mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 004DF2A1 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 004DF2A8 mov edx, [esp+0xBC]
    Push(c, c.ebp);  // 004DF2AF push ebp
    W32(c.esp + 0x220u, c.eax);  // 004DF2B0 mov [esp+0x220], eax
    c.eax = c.esp + 0x280u;  // 004DF2B7 lea eax, [esp+0x280]
    Push(c, c.eax);  // 004DF2BE push eax
    W32(c.esp + 0x228u, c.ecx);  // 004DF2BF mov [esp+0x228], ecx
    c.ecx = c.esp + 0x224u;  // 004DF2C6 lea ecx, [esp+0x224]
    Push(c, c.ecx);  // 004DF2CD push ecx
    Push(c, 0x54E3B2B6u);  // 004DF2CE push 0x54E3B2B6
    Push(c, c.edi);  // 004DF2D3 push edi
    W32(c.esp + 0x238u, c.edx);  // 004DF2D4 mov [esp+0x238], edx
    CallAt(c, R32(0x9224C0u), 0x004DF2E1);  // 004DF2DB call [0x009224C0]
    c.ecx = c.esp + 0x17Cu;  // 004DF2E1 lea ecx, [esp+0x17C]
loc_004DF2E8:
    c.esp = c.esp + 0x2Cu;  // 004DF2E8 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DF2EB mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DF2F7);  // 004DF2F2 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DF2F7 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DF2FC push eax
    Push(c, c.ecx);  // 004DF2FD push ecx
    c.eax = c.esp;  // 004DF2FE mov eax, esp
    W32(c.eax, c.edi);  // 004DF300 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DF302 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DF30B);  // 004DF306 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DF30B add esp, 0x08
    Push(c, c.ecx);  // 004DF30E push ecx
    c.eax = c.esp;  // 004DF30F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF311 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF315 mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF31C);  // 004DF317 call 0x00129400
    c.ecx = R32(c.eax);  // 004DF31C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF31E add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004DF4EB;  // 004DF327 jnz 0x004DF4EB
    Push(c, c.esi);  // 004DF32D push esi
    CallAt(c, R32(0x922B38u), 0x004DF334);  // 004DF32E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF334 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF33A fxch st1
    c.esp = c.esp + 0x4u;  // 004DF33C add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF33F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF341 fstp st0
    if (da > db) {  // 004DF343 jbe 0x004DF34C
        c.eax = 0x1u;  // 004DF345 mov eax, 0x01
        goto loc_004DF34E;  // 004DF34A jmp 0x004DF34E
    }
    c.eax = 0u;  // 004DF34C xor eax, eax
loc_004DF34E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF34E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF359 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF4EB;  // 004DF35D jnp 0x004DF4EB
    c.edx = c.esp + 0x134u;  // 004DF363 lea edx, [esp+0x134]
    Push(c, c.edx);  // 004DF36A push edx
    c.ecx = c.esp + 0x324u;  // 004DF36B lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF377);  // 004DF372 call 0x0011A170
    Push(c, c.eax);  // 004DF377 push eax
    c.eax = c.esp + 0x2ACu;  // 004DF378 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 004DF37F push eax
    W8(c.esp + 0x31Cu, uint8_t(0x4u));  // 004DF380 mov byte ptr [esp+0x31C], 0x04
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 004DF388 mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x004DF395);  // 004DF390 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF395 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF39B add esp, 0x08
    Push(c, c.eax);  // 004DF39E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF39F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF3AA);  // 004DF3A5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF3AA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF3AE push ecx
    c.ebp = c.eax;  // 004DF3AF mov ebp, eax
    c.edx = c.esp + 0x30u;  // 004DF3B1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DF3B5 push edx
    c.ecx = c.ebp;  // 004DF3B6 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF3BD);  // 004DF3B8 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF3BD mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004DF3C0 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 004DF3C6 jnz 0x004DF3F7
        c.eax = c.esp + 0x15Cu;  // 004DF3C8 lea eax, [esp+0x15C]
        Push(c, c.eax);  // 004DF3CF push eax
        c.ecx = c.esp + 0x2F8u;  // 004DF3D0 lea ecx, [esp+0x2F8]
        Push(c, c.ecx);  // 004DF3D7 push ecx
        c.ecx = c.ebp;  // 004DF3D8 mov ecx, ebp
        W32(c.esp + 0x164u, 0x8BA57D74u);  // 004DF3DA mov dword ptr [esp+0x164], 0x8BA57D74
        W32(c.esp + 0x168u, c.ebx);  // 004DF3E5 mov [esp+0x168], ebx
        CallAt(c, 0x004608A0, 0x004DF3F1);  // 004DF3EC call 0x004608A0
        c.eax = R32(c.eax);  // 004DF3F1 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 004DF3F3 mov [esp+0x2C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF3F7 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF3FA movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF402 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF409 push edx
    c.eax = c.esp + 0xE8u;  // 004DF40A lea eax, [esp+0xE8]
    Push(c, c.eax);  // 004DF411 push eax
    Push(c, c.esi);  // 004DF412 push esi
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004DF413 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 004DF41C movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004DF425 movss [esp+0xF8], xmm0
    CallAt(c, R32(0x922620u), 0x004DF434);  // 004DF42E call [0x00922620]
    c.ecx = R32(c.esp + 0xF0u);  // 004DF434 mov ecx, [esp+0xF0]
    c.edx = R32(c.esp + 0xF4u);  // 004DF43B mov edx, [esp+0xF4]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF442 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF8u);  // 004DF44A mov eax, [esp+0xF8]
    W32(c.esp + 0x258u, c.ecx);  // 004DF451 mov [esp+0x258], ecx
    c.ecx = c.esp + 0x330u;  // 004DF458 lea ecx, [esp+0x330]
    W32(c.esp + 0x25Cu, c.edx);  // 004DF45F mov [esp+0x25C], edx
    Push(c, c.ecx);  // 004DF466 push ecx
    c.edx = c.esp + 0xC4u;  // 004DF467 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 004DF46E push edx
    Push(c, c.esi);  // 004DF46F push esi
    W32(c.esp + 0x26Cu, c.eax);  // 004DF470 mov [esp+0x26C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004DF477 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004DF480 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004DF489 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF498);  // 004DF492 call [0x0092261C]
    c.eax = R32(c.esp + 0xCCu);  // 004DF498 mov eax, [esp+0xCC]
    c.ecx = R32(c.esp + 0xD0u);  // 004DF49F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 004DF4A6 mov edx, [esp+0xD4]
    Push(c, c.ebp);  // 004DF4AD push ebp
    W32(c.esp + 0x238u, c.eax);  // 004DF4AE mov [esp+0x238], eax
    c.eax = c.esp + 0x268u;  // 004DF4B5 lea eax, [esp+0x268]
    Push(c, c.eax);  // 004DF4BC push eax
    W32(c.esp + 0x240u, c.ecx);  // 004DF4BD mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 004DF4C4 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 004DF4CB push ecx
    Push(c, 0x54E3B2B6u);  // 004DF4CC push 0x54E3B2B6
    Push(c, c.edi);  // 004DF4D1 push edi
    W32(c.esp + 0x250u, c.edx);  // 004DF4D2 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x004DF4DF);  // 004DF4D9 call [0x009224C0]
    c.ecx = c.esp + 0x160u;  // 004DF4DF lea ecx, [esp+0x160]
    goto loc_004DF2E8;  // 004DF4E6 jmp 0x004DF2E8
loc_004DF4EB:
    c.edx = c.esp + 0x144u;  // 004DF4EB lea edx, [esp+0x144]
    Push(c, c.edx);  // 004DF4F2 push edx
    c.ecx = c.esp + 0x324u;  // 004DF4F3 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF4FF);  // 004DF4FA call 0x0011A170
    Push(c, c.eax);  // 004DF4FF push eax
    c.eax = c.esp + 0x2BCu;  // 004DF500 lea eax, [esp+0x2BC]
    Push(c, c.eax);  // 004DF507 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x5u));  // 004DF508 mov byte ptr [esp+0x31C], 0x05
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004DF510 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x004DF51D);  // 004DF518 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF51D mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF523 add esp, 0x08
    Push(c, c.eax);  // 004DF526 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF527 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF532);  // 004DF52D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF532 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF536 push ecx
    c.ebp = c.eax;  // 004DF537 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 004DF539 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004DF53D push edx
    c.ecx = c.ebp;  // 004DF53E mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF545);  // 004DF540 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF545 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004DF548 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 004DF54E jnz 0x004DF57F
        c.eax = c.esp + 0x16Cu;  // 004DF550 lea eax, [esp+0x16C]
        Push(c, c.eax);  // 004DF557 push eax
        c.ecx = c.esp + 0x2C0u;  // 004DF558 lea ecx, [esp+0x2C0]
        Push(c, c.ecx);  // 004DF55F push ecx
        c.ecx = c.ebp;  // 004DF560 mov ecx, ebp
        W32(c.esp + 0x174u, 0xBEBBF706u);  // 004DF562 mov dword ptr [esp+0x174], 0xBEBBF706
        W32(c.esp + 0x178u, c.ebx);  // 004DF56D mov [esp+0x178], ebx
        CallAt(c, 0x004608A0, 0x004DF579);  // 004DF574 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF579 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 004DF57B mov [esp+0x24], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF57F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF582 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF58A lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF591 push edx
    c.eax = c.esp + 0x4Cu;  // 004DF592 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004DF596 push eax
    Push(c, c.esi);  // 004DF597 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004DF598 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DF59E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DF5A4 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x004DF5B0);  // 004DF5AA call [0x00922620]
    c.ecx = R32(c.esp + 0x54u);  // 004DF5B0 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004DF5B4 mov edx, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF5B8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 004DF5C0 mov eax, [esp+0x5C]
    W32(c.esp + 0x1BCu, c.ecx);  // 004DF5C4 mov [esp+0x1BC], ecx
    c.ecx = c.esp + 0x330u;  // 004DF5CB lea ecx, [esp+0x330]
    W32(c.esp + 0x1C0u, c.edx);  // 004DF5D2 mov [esp+0x1C0], edx
    Push(c, c.ecx);  // 004DF5D9 push ecx
    c.edx = c.esp + 0x70u;  // 004DF5DA lea edx, [esp+0x70]
    Push(c, c.edx);  // 004DF5DE push edx
    Push(c, c.esi);  // 004DF5DF push esi
    W32(c.esp + 0x1D0u, c.eax);  // 004DF5E0 mov [esp+0x1D0], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004DF5E7 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004DF5ED movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004DF5F3 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF602);  // 004DF5FC call [0x0092261C]
    c.eax = R32(c.esp + 0x78u);  // 004DF602 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004DF606 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 004DF60A mov edx, [esp+0x80]
    Push(c, c.ebp);  // 004DF611 push ebp
    W32(c.esp + 0x1E4u, c.eax);  // 004DF612 mov [esp+0x1E4], eax
    c.eax = c.esp + 0x1CCu;  // 004DF619 lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 004DF620 push eax
    W32(c.esp + 0x1ECu, c.ecx);  // 004DF621 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x1E8u;  // 004DF628 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 004DF62F push ecx
    Push(c, 0x54E3B2B6u);  // 004DF630 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF635 push edi
    W32(c.esp + 0x1FCu, c.edx);  // 004DF636 mov [esp+0x1FC], edx
    CallAt(c, R32(0x9224C0u), 0x004DF643);  // 004DF63D call [0x009224C0]
    c.ecx = c.esp + 0x170u;  // 004DF643 lea ecx, [esp+0x170]
    goto loc_004DFB74;  // 004DF64A jmp 0x004DFB74
loc_004DF64F:
    Push(c, c.ecx);  // 004DF64F push ecx
    c.eax = c.esp;  // 004DF650 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF652 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF656 mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF65D);  // 004DF658 call 0x00129400
    c.ecx = R32(c.eax);  // 004DF65D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF65F add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.esp + 0x320u;  // 004DF668 lea ecx, [esp+0x320]
    if (ua != ub) goto loc_004DFB9F;  // 004DF66F jnz 0x004DFB9F
    c.edx = c.esp + 0x13Cu;  // 004DF675 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 004DF67C push edx
    CallAt(c, 0x0011A170, 0x004DF682);  // 004DF67D call 0x0011A170
    Push(c, c.eax);  // 004DF682 push eax
    c.eax = c.esp + 0x2A0u;  // 004DF683 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 004DF68A push eax
    W8(c.esp + 0x31Cu, uint8_t(0x6u));  // 004DF68B mov byte ptr [esp+0x31C], 0x06
    W32(c.esp + 0x18u, 0x95F5A760u);  // 004DF693 mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x004DF6A0);  // 004DF69B call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF6A0 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF6A6 add esp, 0x08
    Push(c, c.eax);  // 004DF6A9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF6AA add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF6B5);  // 004DF6B0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF6B5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF6B9 push ecx
    c.ebp = c.eax;  // 004DF6BA mov ebp, eax
    c.edx = c.esp + 0x18u;  // 004DF6BC lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DF6C0 push edx
    c.ecx = c.ebp;  // 004DF6C1 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF6C8);  // 004DF6C3 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF6C8 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004DF6CB mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004DF6D1 jnz 0x004DF702
        c.eax = c.esp + 0x17Cu;  // 004DF6D3 lea eax, [esp+0x17C]
        Push(c, c.eax);  // 004DF6DA push eax
        c.ecx = c.esp + 0x2D0u;  // 004DF6DB lea ecx, [esp+0x2D0]
        Push(c, c.ecx);  // 004DF6E2 push ecx
        c.ecx = c.ebp;  // 004DF6E3 mov ecx, ebp
        W32(c.esp + 0x184u, 0x95F5A760u);  // 004DF6E5 mov dword ptr [esp+0x184], 0x95F5A760
        W32(c.esp + 0x188u, c.ebx);  // 004DF6F0 mov [esp+0x188], ebx
        CallAt(c, 0x004608A0, 0x004DF6FC);  // 004DF6F7 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF6FC mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004DF6FE mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF702 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF705 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF70D lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF714 push edx
    c.eax = c.esp + 0x7Cu;  // 004DF715 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004DF719 push eax
    Push(c, c.esi);  // 004DF71A push esi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004DF71B movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004DF724 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004DF72D movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922620u), 0x004DF73C);  // 004DF736 call [0x00922620]
    c.ecx = R32(c.esp + 0x84u);  // 004DF73C mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 004DF743 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF74A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x8Cu);  // 004DF752 mov eax, [esp+0x8C]
    W32(c.esp + 0x1ECu, c.ecx);  // 004DF759 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x330u;  // 004DF760 lea ecx, [esp+0x330]
    W32(c.esp + 0x1F0u, c.edx);  // 004DF767 mov [esp+0x1F0], edx
    Push(c, c.ecx);  // 004DF76E push ecx
    c.edx = c.esp + 0xA0u;  // 004DF76F lea edx, [esp+0xA0]
    Push(c, c.edx);  // 004DF776 push edx
    Push(c, c.esi);  // 004DF777 push esi
    W32(c.esp + 0x200u, c.eax);  // 004DF778 mov [esp+0x200], eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004DF77F movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004DF788 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004DF791 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF7A0);  // 004DF79A call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 004DF7A0 mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 004DF7A7 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 004DF7AE mov edx, [esp+0xB0]
    Push(c, c.ebp);  // 004DF7B5 push ebp
    W32(c.esp + 0x214u, c.eax);  // 004DF7B6 mov [esp+0x214], eax
    c.eax = c.esp + 0x1FCu;  // 004DF7BD lea eax, [esp+0x1FC]
    Push(c, c.eax);  // 004DF7C4 push eax
    W32(c.esp + 0x21Cu, c.ecx);  // 004DF7C5 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x218u;  // 004DF7CC lea ecx, [esp+0x218]
    Push(c, c.ecx);  // 004DF7D3 push ecx
    Push(c, 0x54E3B2B6u);  // 004DF7D4 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF7D9 push edi
    W32(c.esp + 0x22Cu, c.edx);  // 004DF7DA mov [esp+0x22C], edx
    CallAt(c, R32(0x9224C0u), 0x004DF7E7);  // 004DF7E1 call [0x009224C0]
    c.ecx = c.esp + 0x168u;  // 004DF7E7 lea ecx, [esp+0x168]
loc_004DF7EE:
    c.esp = c.esp + 0x2Cu;  // 004DF7EE add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DF7F1 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DF7FD);  // 004DF7F8 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DF7FD mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DF802 push eax
    Push(c, c.ecx);  // 004DF803 push ecx
    c.eax = c.esp;  // 004DF804 mov eax, esp
    W32(c.eax, c.edi);  // 004DF806 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DF808 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DF811);  // 004DF80C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DF811 add esp, 0x08
    Push(c, c.ecx);  // 004DF814 push ecx
    c.eax = c.esp;  // 004DF815 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF817 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF81B mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF822);  // 004DF81D call 0x00129400
    c.ecx = R32(c.eax);  // 004DF822 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF824 add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_004DF9F1;  // 004DF82D jnz 0x004DF9F1
    Push(c, c.esi);  // 004DF833 push esi
    CallAt(c, R32(0x922B38u), 0x004DF83A);  // 004DF834 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF83A fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF840 fxch st1
    c.esp = c.esp + 0x4u;  // 004DF842 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF845 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF847 fstp st0
    if (da > db) {  // 004DF849 jbe 0x004DF852
        c.eax = 0x1u;  // 004DF84B mov eax, 0x01
        goto loc_004DF854;  // 004DF850 jmp 0x004DF854
    }
    c.eax = 0u;  // 004DF852 xor eax, eax
loc_004DF854:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF854 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF85F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF9F1;  // 004DF863 jnp 0x004DF9F1
    c.edx = c.esp + 0x14Cu;  // 004DF869 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 004DF870 push edx
    c.ecx = c.esp + 0x324u;  // 004DF871 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF87D);  // 004DF878 call 0x0011A170
    Push(c, c.eax);  // 004DF87D push eax
    c.eax = c.esp + 0x2B0u;  // 004DF87E lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 004DF885 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x7u));  // 004DF886 mov byte ptr [esp+0x31C], 0x07
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 004DF88E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x004DF89B);  // 004DF896 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF89B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF8A1 add esp, 0x08
    Push(c, c.eax);  // 004DF8A4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF8A5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF8B0);  // 004DF8AB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF8B0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF8B4 push ecx
    c.ebp = c.eax;  // 004DF8B5 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 004DF8B7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DF8BB push edx
    c.ecx = c.ebp;  // 004DF8BC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF8C3);  // 004DF8BE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF8C3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 004DF8C6 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 004DF8CC jnz 0x004DF8FD
        c.eax = c.esp + 0x18Cu;  // 004DF8CE lea eax, [esp+0x18C]
        Push(c, c.eax);  // 004DF8D5 push eax
        c.ecx = c.esp + 0x2F0u;  // 004DF8D6 lea ecx, [esp+0x2F0]
        Push(c, c.ecx);  // 004DF8DD push ecx
        c.ecx = c.ebp;  // 004DF8DE mov ecx, ebp
        W32(c.esp + 0x194u, 0x8BA57D6Au);  // 004DF8E0 mov dword ptr [esp+0x194], 0x8BA57D6A
        W32(c.esp + 0x198u, c.ebx);  // 004DF8EB mov [esp+0x198], ebx
        CallAt(c, 0x004608A0, 0x004DF8F7);  // 004DF8F2 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF8F7 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 004DF8F9 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF8FD mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF900 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF908 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF90F push edx
    c.eax = c.esp + 0xACu;  // 004DF910 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 004DF917 push eax
    Push(c, c.esi);  // 004DF918 push esi
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004DF919 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004DF922 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004DF92B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922620u), 0x004DF93A);  // 004DF934 call [0x00922620]
    c.ecx = R32(c.esp + 0xB4u);  // 004DF93A mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 004DF941 mov edx, [esp+0xB8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF948 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xBCu);  // 004DF950 mov eax, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.ecx);  // 004DF957 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x330u;  // 004DF95E lea ecx, [esp+0x330]
    W32(c.esp + 0x220u, c.edx);  // 004DF965 mov [esp+0x220], edx
    Push(c, c.ecx);  // 004DF96C push ecx
    c.edx = c.esp + 0xD0u;  // 004DF96D lea edx, [esp+0xD0]
    Push(c, c.edx);  // 004DF974 push edx
    Push(c, c.esi);  // 004DF975 push esi
    W32(c.esp + 0x230u, c.eax);  // 004DF976 mov [esp+0x230], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004DF97D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004DF986 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004DF98F movss [esp+0xE0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF99E);  // 004DF998 call [0x0092261C]
    c.eax = R32(c.esp + 0xD8u);  // 004DF99E mov eax, [esp+0xD8]
    c.ecx = R32(c.esp + 0xDCu);  // 004DF9A5 mov ecx, [esp+0xDC]
    c.edx = R32(c.esp + 0xE0u);  // 004DF9AC mov edx, [esp+0xE0]
    Push(c, c.ebp);  // 004DF9B3 push ebp
    W32(c.esp + 0x244u, c.eax);  // 004DF9B4 mov [esp+0x244], eax
    c.eax = c.esp + 0x22Cu;  // 004DF9BB lea eax, [esp+0x22C]
    Push(c, c.eax);  // 004DF9C2 push eax
    W32(c.esp + 0x24Cu, c.ecx);  // 004DF9C3 mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x248u;  // 004DF9CA lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 004DF9D1 push ecx
    Push(c, 0x54E3B2B6u);  // 004DF9D2 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF9D7 push edi
    W32(c.esp + 0x25Cu, c.edx);  // 004DF9D8 mov [esp+0x25C], edx
    CallAt(c, R32(0x9224C0u), 0x004DF9E5);  // 004DF9DF call [0x009224C0]
    c.ecx = c.esp + 0x178u;  // 004DF9E5 lea ecx, [esp+0x178]
    goto loc_004DF7EE;  // 004DF9EC jmp 0x004DF7EE
loc_004DF9F1:
    c.edx = c.esp + 0x130u;  // 004DF9F1 lea edx, [esp+0x130]
    Push(c, c.edx);  // 004DF9F8 push edx
    c.ecx = c.esp + 0x324u;  // 004DF9F9 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DFA05);  // 004DFA00 call 0x0011A170
    Push(c, c.eax);  // 004DFA05 push eax
    c.eax = c.esp + 0x2A8u;  // 004DFA06 lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 004DFA0D push eax
    W8(c.esp + 0x31Cu, uint8_t(0x8u));  // 004DFA0E mov byte ptr [esp+0x31C], 0x08
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 004DFA16 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x004DFA23);  // 004DFA1E call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFA23 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFA29 add esp, 0x08
    Push(c, c.eax);  // 004DFA2C push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFA2D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFA38);  // 004DFA33 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFA38 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFA3C push ecx
    c.ebp = c.eax;  // 004DFA3D mov ebp, eax
    c.edx = c.esp + 0x24u;  // 004DFA3F lea edx, [esp+0x24]
    Push(c, c.edx);  // 004DFA43 push edx
    c.ecx = c.ebp;  // 004DFA44 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFA4B);  // 004DFA46 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFA4B mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004DFA4E mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 004DFA54 jnz 0x004DFA85
        c.eax = c.esp + 0x19Cu;  // 004DFA56 lea eax, [esp+0x19C]
        Push(c, c.eax);  // 004DFA5D push eax
        c.ecx = c.esp + 0x2E0u;  // 004DFA5E lea ecx, [esp+0x2E0]
        Push(c, c.ecx);  // 004DFA65 push ecx
        c.ecx = c.ebp;  // 004DFA66 mov ecx, ebp
        W32(c.esp + 0x1A4u, 0xBEB4F706u);  // 004DFA68 mov dword ptr [esp+0x1A4], 0xBEB4F706
        W32(c.esp + 0x1A8u, c.ebx);  // 004DFA73 mov [esp+0x1A8], ebx
        CallAt(c, 0x004608A0, 0x004DFA7F);  // 004DFA7A call 0x004608A0
        c.eax = R32(c.eax);  // 004DFA7F mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 004DFA81 mov [esp+0x20], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFA85 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFA88 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFA90 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFA97 push edx
    c.eax = c.esp + 0xDCu;  // 004DFA98 lea eax, [esp+0xDC]
    Push(c, c.eax);  // 004DFA9F push eax
    Push(c, c.esi);  // 004DFAA0 push esi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 004DFAA1 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004DFAAA movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004DFAB3 movss [esp+0xEC], xmm0
    CallAt(c, R32(0x922620u), 0x004DFAC2);  // 004DFABC call [0x00922620]
    c.ecx = R32(c.esp + 0xE4u);  // 004DFAC2 mov ecx, [esp+0xE4]
    c.edx = R32(c.esp + 0xE8u);  // 004DFAC9 mov edx, [esp+0xE8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFAD0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xECu);  // 004DFAD8 mov eax, [esp+0xEC]
    W32(c.esp + 0x24Cu, c.ecx);  // 004DFADF mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x330u;  // 004DFAE6 lea ecx, [esp+0x330]
    W32(c.esp + 0x250u, c.edx);  // 004DFAED mov [esp+0x250], edx
    Push(c, c.ecx);  // 004DFAF4 push ecx
    c.edx = c.esp + 0x100u;  // 004DFAF5 lea edx, [esp+0x100]
    Push(c, c.edx);  // 004DFAFC push edx
    Push(c, c.esi);  // 004DFAFD push esi
    W32(c.esp + 0x260u, c.eax);  // 004DFAFE mov [esp+0x260], eax
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004DFB05 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004DFB0E movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004DFB17 movss [esp+0x110], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFB26);  // 004DFB20 call [0x0092261C]
    c.eax = R32(c.esp + 0x108u);  // 004DFB26 mov eax, [esp+0x108]
    c.ecx = R32(c.esp + 0x10Cu);  // 004DFB2D mov ecx, [esp+0x10C]
    c.edx = R32(c.esp + 0x110u);  // 004DFB34 mov edx, [esp+0x110]
    Push(c, c.ebp);  // 004DFB3B push ebp
    W32(c.esp + 0x274u, c.eax);  // 004DFB3C mov [esp+0x274], eax
    c.eax = c.esp + 0x25Cu;  // 004DFB43 lea eax, [esp+0x25C]
    Push(c, c.eax);  // 004DFB4A push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 004DFB4B mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 004DFB52 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 004DFB59 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFB5A push 0x54E3B2B6
    Push(c, c.edi);  // 004DFB5F push edi
    W32(c.esp + 0x28Cu, c.edx);  // 004DFB60 mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x004DFB6D);  // 004DFB67 call [0x009224C0]
    c.ecx = c.esp + 0x15Cu;  // 004DFB6D lea ecx, [esp+0x15C]
loc_004DFB74:
    c.esp = c.esp + 0x2Cu;  // 004DFB74 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DFB77 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DFB83);  // 004DFB7E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DFB83 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DFB88 push eax
    Push(c, c.ecx);  // 004DFB89 push ecx
    c.eax = c.esp;  // 004DFB8A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004DFB8C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004DFB90 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004DFB97);  // 004DFB92 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DFB97 add esp, 0x08
    goto loc_004DF110;  // 004DFB9A jmp 0x004DF110
loc_004DFB9F:
    c.edx = c.esp + 0x138u;  // 004DFB9F lea edx, [esp+0x138]
    Push(c, c.edx);  // 004DFBA6 push edx
    CallAt(c, 0x0011A170, 0x004DFBAC);  // 004DFBA7 call 0x0011A170
    Push(c, c.eax);  // 004DFBAC push eax
    c.eax = c.esp + 0x2B8u;  // 004DFBAD lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 004DFBB4 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x9u));  // 004DFBB5 mov byte ptr [esp+0x31C], 0x09
    W32(c.esp + 0x18u, 0x8AA69263u);  // 004DFBBD mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x004DFBCA);  // 004DFBC5 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFBCA mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFBD0 add esp, 0x08
    Push(c, c.eax);  // 004DFBD3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFBD4 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFBDF);  // 004DFBDA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFBDF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFBE3 push ecx
    c.ebp = c.eax;  // 004DFBE4 mov ebp, eax
    c.edx = c.esp + 0x2Cu;  // 004DFBE6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004DFBEA push edx
    c.ecx = c.ebp;  // 004DFBEB mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFBF2);  // 004DFBED call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFBF2 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004DFBF5 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 004DFBFB jnz 0x004DFC2C
        c.eax = c.esp + 0x164u;  // 004DFBFD lea eax, [esp+0x164]
        Push(c, c.eax);  // 004DFC04 push eax
        c.ecx = c.esp + 0x300u;  // 004DFC05 lea ecx, [esp+0x300]
        Push(c, c.ecx);  // 004DFC0C push ecx
        c.ecx = c.ebp;  // 004DFC0D mov ecx, ebp
        W32(c.esp + 0x16Cu, 0x8AA69263u);  // 004DFC0F mov dword ptr [esp+0x16C], 0x8AA69263
        W32(c.esp + 0x170u, c.ebx);  // 004DFC1A mov [esp+0x170], ebx
        CallAt(c, 0x004608A0, 0x004DFC26);  // 004DFC21 call 0x004608A0
        c.eax = R32(c.eax);  // 004DFC26 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 004DFC28 mov [esp+0x28], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFC2C mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFC2F movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFC37 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFC3E push edx
    c.eax = c.esp + 0x10Cu;  // 004DFC3F lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004DFC46 push eax
    Push(c, c.esi);  // 004DFC47 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 004DFC48 movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 004DFC51 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 004DFC5A movss [esp+0x11C], xmm0
    CallAt(c, R32(0x922620u), 0x004DFC69);  // 004DFC63 call [0x00922620]
    c.ecx = R32(c.esp + 0x114u);  // 004DFC69 mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 004DFC70 mov edx, [esp+0x118]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFC77 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x11Cu);  // 004DFC7F mov eax, [esp+0x11C]
    W32(c.esp + 0x27Cu, c.ecx);  // 004DFC86 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x330u;  // 004DFC8D lea ecx, [esp+0x330]
    W32(c.esp + 0x280u, c.edx);  // 004DFC94 mov [esp+0x280], edx
    Push(c, c.ecx);  // 004DFC9B push ecx
    c.edx = c.esp + 0x130u;  // 004DFC9C lea edx, [esp+0x130]
    Push(c, c.edx);  // 004DFCA3 push edx
    Push(c, c.esi);  // 004DFCA4 push esi
    W32(c.esp + 0x290u, c.eax);  // 004DFCA5 mov [esp+0x290], eax
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 004DFCAC movss [esp+0x138], xmm0
    W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 004DFCB5 movss [esp+0x13C], xmm0
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 004DFCBE movss [esp+0x140], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFCCD);  // 004DFCC7 call [0x0092261C]
    c.eax = R32(c.esp + 0x138u);  // 004DFCCD mov eax, [esp+0x138]
    c.ecx = R32(c.esp + 0x13Cu);  // 004DFCD4 mov ecx, [esp+0x13C]
    c.edx = R32(c.esp + 0x140u);  // 004DFCDB mov edx, [esp+0x140]
    Push(c, c.ebp);  // 004DFCE2 push ebp
    W32(c.esp + 0x2A4u, c.eax);  // 004DFCE3 mov [esp+0x2A4], eax
    c.eax = c.esp + 0x28Cu;  // 004DFCEA lea eax, [esp+0x28C]
    Push(c, c.eax);  // 004DFCF1 push eax
    W32(c.esp + 0x2ACu, c.ecx);  // 004DFCF2 mov [esp+0x2AC], ecx
    c.ecx = c.esp + 0x2A8u;  // 004DFCF9 lea ecx, [esp+0x2A8]
    Push(c, c.ecx);  // 004DFD00 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFD01 push 0x54E3B2B6
    Push(c, c.edi);  // 004DFD06 push edi
    W32(c.esp + 0x2BCu, c.edx);  // 004DFD07 mov [esp+0x2BC], edx
    CallAt(c, R32(0x9224C0u), 0x004DFD14);  // 004DFD0E call [0x009224C0]
    c.ecx = c.esp + 0x164u;  // 004DFD14 lea ecx, [esp+0x164]
    goto loc_004DFB74;  // 004DFD1B jmp 0x004DFB74
loc_004DFD20:
    c.edx = c.esp + 0x12Cu;  // 004DFD20 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 004DFD27 push edx
    c.ecx = c.esp + 0x324u;  // 004DFD28 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DFD34);  // 004DFD2F call 0x0011A170
    Push(c, c.eax);  // 004DFD34 push eax
    c.eax = c.esp + 0x29Cu;  // 004DFD35 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 004DFD3C push eax
    W8(c.esp + 0x31Cu, uint8_t(0xAu));  // 004DFD3D mov byte ptr [esp+0x31C], 0x0A
    W32(c.esp + 0x18u, 0x345EAC56u);  // 004DFD45 mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x004DFD52);  // 004DFD4D call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFD52 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFD58 add esp, 0x08
    Push(c, c.eax);  // 004DFD5B push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFD5C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFD67);  // 004DFD62 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFD67 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFD6B push ecx
    c.ebp = c.eax;  // 004DFD6C mov ebp, eax
    c.edx = c.esp + 0x34u;  // 004DFD6E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004DFD72 push edx
    c.ecx = c.ebp;  // 004DFD73 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFD7A);  // 004DFD75 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFD7A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 004DFD7D mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 004DFD83 jnz 0x004DFDB4
        c.eax = c.esp + 0x154u;  // 004DFD85 lea eax, [esp+0x154]
        Push(c, c.eax);  // 004DFD8C push eax
        c.ecx = c.esp + 0x2C8u;  // 004DFD8D lea ecx, [esp+0x2C8]
        Push(c, c.ecx);  // 004DFD94 push ecx
        c.ecx = c.ebp;  // 004DFD95 mov ecx, ebp
        W32(c.esp + 0x15Cu, 0x345EAC56u);  // 004DFD97 mov dword ptr [esp+0x15C], 0x345EAC56
        W32(c.esp + 0x160u, c.ebx);  // 004DFDA2 mov [esp+0x160], ebx
        CallAt(c, 0x004608A0, 0x004DFDAE);  // 004DFDA9 call 0x004608A0
        c.eax = R32(c.eax);  // 004DFDAE mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 004DFDB0 mov [esp+0x30], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFDB4 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFDB7 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFDBF lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFDC6 push edx
    c.eax = c.esp + 0xD0u;  // 004DFDC7 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 004DFDCE push eax
    Push(c, c.esi);  // 004DFDCF push esi
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004DFDD0 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004DFDD9 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004DFDE2 movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922620u), 0x004DFDF1);  // 004DFDEB call [0x00922620]
    c.ecx = R32(c.esp + 0xD8u);  // 004DFDF1 mov ecx, [esp+0xD8]
    c.edx = R32(c.esp + 0xDCu);  // 004DFDF8 mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFDFF movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xE0u);  // 004DFE07 mov eax, [esp+0xE0]
    W32(c.esp + 0x1F8u, c.ecx);  // 004DFE0E mov [esp+0x1F8], ecx
    c.ecx = c.esp + 0x330u;  // 004DFE15 lea ecx, [esp+0x330]
    W32(c.esp + 0x1FCu, c.edx);  // 004DFE1C mov [esp+0x1FC], edx
    Push(c, c.ecx);  // 004DFE23 push ecx
    c.edx = c.esp + 0x64u;  // 004DFE24 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004DFE28 push edx
    Push(c, c.esi);  // 004DFE29 push esi
    W32(c.esp + 0x20Cu, c.eax);  // 004DFE2A mov [esp+0x20C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004DFE31 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004DFE37 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004DFE3D movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFE49);  // 004DFE43 call [0x0092261C]
    c.eax = R32(c.esp + 0x6Cu);  // 004DFE49 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 004DFE4D mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 004DFE51 mov edx, [esp+0x74]
    Push(c, c.ebp);  // 004DFE55 push ebp
    W32(c.esp + 0x1D8u, c.eax);  // 004DFE56 mov [esp+0x1D8], eax
    c.eax = c.esp + 0x208u;  // 004DFE5D lea eax, [esp+0x208]
    Push(c, c.eax);  // 004DFE64 push eax
    W32(c.esp + 0x1E0u, c.ecx);  // 004DFE65 mov [esp+0x1E0], ecx
    c.ecx = c.esp + 0x1DCu;  // 004DFE6C lea ecx, [esp+0x1DC]
    Push(c, c.ecx);  // 004DFE73 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFE74 push 0x54E3B2B6
    Push(c, c.edi);  // 004DFE79 push edi
    W32(c.esp + 0x1F0u, c.edx);  // 004DFE7A mov [esp+0x1F0], edx
    CallAt(c, R32(0x9224C0u), 0x004DFE87);  // 004DFE81 call [0x009224C0]
    c.ecx = c.esp + 0x158u;  // 004DFE87 lea ecx, [esp+0x158]
loc_004DFE8E:
    c.esp = c.esp + 0x2Cu;  // 004DFE8E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DFE91 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DFE9D);  // 004DFE98 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DFE9D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DFEA2 push eax
    Push(c, c.ecx);  // 004DFEA3 push ecx
    c.eax = c.esp;  // 004DFEA4 mov eax, esp
    W32(c.eax, c.edi);  // 004DFEA6 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DFEA8 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DFEB1);  // 004DFEAC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DFEB1 add esp, 0x08
loc_004DFEB4:
    Push(c, 0x3D4CCCCDu);  // 004DFEB4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DFEBE);  // 004DFEB9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DFEBE add esp, 0x04
    goto loc_004DED70;  // 004DFEC1 jmp 0x004DED70
}

// BroLvl_tunisia_EndOn_ScrEnt_GetAnimname_tag_driver_4E4F50 (004E4F50): calls the script interface's Scr_EndOn (5 times), the script interface's 0x170E0 ("tag_driver"), the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, a tail jump to 0x4E612E, the script interface's 0x170E0, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_Wait; sets to 1 the byte +0x31C of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_tunisia_EndOn_ScrEnt_GetAnimname_tag_driver, 0x004DECB0, of TUNISIA)
void BroLvl_tunisia_EndOn_ScrEnt_GetAnimname_tag_driver_4E4F50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004E4F50 push 0xFFFFFFFF
    Push(c, 0x345A28u);  // 004E4F52 push 0x345A28
    c.eax = R32(c.fs_base);  // 004E4F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E4F5D push eax
    W32(c.fs_base, c.esp);  // 004E4F5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2FCu;  // 004E4F65 sub esp, 0x2FC
    Push(c, c.ebx);  // 004E4F6B push ebx
    Push(c, c.ebp);  // 004E4F6C push ebp
    Push(c, c.esi);  // 004E4F6D push esi
    Push(c, c.edi);  // 004E4F6E push edi
    c.edi = R32(c.esp + 0x320u);  // 004E4F6F mov edi, [esp+0x320]
    Push(c, 0xD6E32CDu);  // 004E4F76 push 0xD6E32CD
    c.ebx = 0u;  // 004E4F7B xor ebx, ebx
    Push(c, c.edi);  // 004E4F7D push edi
    W32(c.esp + 0x31Cu, c.ebx);  // 004E4F7E mov [esp+0x31C], ebx
    CallAt(c, R32(0x922188u), 0x004E4F8B);  // 004E4F85 call [0x00922188]
    Push(c, 0x4C0560CEu);  // 004E4F8B push 0x4C0560CE
    Push(c, c.edi);  // 004E4F90 push edi
    CallAt(c, R32(0x922188u), 0x004E4F97);  // 004E4F91 call [0x00922188]
    Push(c, 0x6730AE8u);  // 004E4F97 push 0x6730AE8
    Push(c, c.edi);  // 004E4F9C push edi
    CallAt(c, R32(0x922188u), 0x004E4FA3);  // 004E4F9D call [0x00922188]
    c.esi = R32(c.esp + 0x334u);  // 004E4FA3 mov esi, [esp+0x334]
    Push(c, 0x6730AE8u);  // 004E4FAA push 0x6730AE8
    Push(c, c.esi);  // 004E4FAF push esi
    CallAt(c, R32(0x922188u), 0x004E4FB6);  // 004E4FB0 call [0x00922188]
    Push(c, 0x4C0560CEu);  // 004E4FB6 push 0x4C0560CE
    Push(c, c.esi);  // 004E4FBB push esi
    CallAt(c, R32(0x922188u), 0x004E4FC2);  // 004E4FBC call [0x00922188]
    c.eax = R32(0x921D6Cu);  // 004E4FC2 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x7F8u);  // 004E4FC7 mov ecx, [eax+0x7F8]
    c.esp = c.esp + 0x28u;  // 004E4FCD add esp, 0x28
    if (c.edi != c.ecx) goto loc_004E5010;  // 004E4FD2 jnz 0x004E5010
    c.ecx = c.esp + 0x324u;  // 004E4FD4 lea ecx, [esp+0x324]
    W32(c.esp + 0x314u, 0xFFFFFFFFu);  // 004E4FDB mov dword ptr [esp+0x314], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004E4FEB);  // 004E4FE6 call 0x0011D640
    c.ecx = R32(c.esp + 0x30Cu);  // 004E4FEB mov ecx, [esp+0x30C]
    c.edi = Pop(c);  // 004E4FF2 pop edi
    c.esi = Pop(c);  // 004E4FF3 pop esi
    c.ebp = Pop(c);  // 004E4FF4 pop ebp
    W32(c.fs_base, c.ecx);  // 004E4FF5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004E4FFC pop ebx
    c.esp = c.esp + 0x308u;  // 004E4FFD add esp, 0x308
    return Ret(c);  // 004E5003 ret
loc_004E5010:
    c.ecx = c.esp + 0x324u;  // 004E5010 lea ecx, [esp+0x324]
    Push(c, 0x7F5C28u);  // 004E5017 push 0x7F5C28
    Push(c, c.ecx);  // 004E501C push ecx
    CallAt(c, 0x0011D7C0, 0x004E5022);  // 004E501D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004E5022 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004E6154;  // 004E5027 jz 0x004E6154
    Push(c, c.esi);  // 004E502D push esi
    CallAt(c, R32(0x922B38u), 0x004E5034);  // 004E502E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5034 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004E503A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E503D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E503F fstp st0
    if (da > db) {  // 004E5041 jbe 0x004E504A
        c.eax = 0x1u;  // 004E5043 mov eax, 0x01
        goto loc_004E504C;  // 004E5048 jmp 0x004E504C
    }
    c.eax = 0u;  // 004E504A xor eax, eax
loc_004E504C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E504C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E5057 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E53B0;  // 004E505B jnp 0x004E53B0
loc_004E5061:
    Push(c, c.esi);  // 004E5061 push esi
    CallAt(c, R32(0x922B38u), 0x004E5068);  // 004E5062 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5068 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004E506E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E5071 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E5073 fstp st0
    if (da > db) {  // 004E5075 jbe 0x004E507E
        c.eax = 0x1u;  // 004E5077 mov eax, 0x01
        goto loc_004E5080;  // 004E507C jmp 0x004E5080
    }
    c.eax = 0u;  // 004E507E xor eax, eax
loc_004E5080:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E5080 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E508B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x320u;  // 004E508F lea ecx, [esp+0x320]
    if (EvenParity(ua & ub)) {  // 004E5096 jnp 0x004E5240
        c.edx = c.esp + 0x140u;  // 004E509C lea edx, [esp+0x140]
        Push(c, c.edx);  // 004E50A3 push edx
        CallAt(c, 0x0011A170, 0x004E50A9);  // 004E50A4 call 0x0011A170
        Push(c, c.eax);  // 004E50A9 push eax
        c.eax = c.esp + 0x298u;  // 004E50AA lea eax, [esp+0x298]
        Push(c, c.eax);  // 004E50B1 push eax
        W8(c.esp + 0x31Cu, uint8_t(0x1u));  // 004E50B2 mov byte ptr [esp+0x31C], 0x01
        W32(c.esp + 0x18u, 0x3453EC23u);  // 004E50BA mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x004E50C7);  // 004E50C2 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004E50C7 mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004E50CD add esp, 0x08
        Push(c, c.eax);  // 004E50D0 push eax
        c.ecx = c.ecx + 0x19Cu;  // 004E50D1 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x004E50DC);  // 004E50D7 call 0x004641E0
        c.ecx = c.esp + 0x10u;  // 004E50DC lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004E50E0 push ecx
        c.ebp = c.eax;  // 004E50E1 mov ebp, eax
        c.edx = c.esp + 0x38u;  // 004E50E3 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004E50E7 push edx
        c.ecx = c.ebp;  // 004E50E8 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x004E50EF);  // 004E50EA call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 004E50EF mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x34u);  // 004E50F2 mov eax, [esp+0x34]
        if (c.eax == c.ecx) {  // 004E50F8 jnz 0x004E5129
            c.eax = c.esp + 0x184u;  // 004E50FA lea eax, [esp+0x184]
            Push(c, c.eax);  // 004E5101 push eax
            c.ecx = c.esp + 0x308u;  // 004E5102 lea ecx, [esp+0x308]
            Push(c, c.ecx);  // 004E5109 push ecx
            c.ecx = c.ebp;  // 004E510A mov ecx, ebp
            W32(c.esp + 0x18Cu, 0x3453EC23u);  // 004E510C mov dword ptr [esp+0x18C], 0x3453EC23
            W32(c.esp + 0x190u, c.ebx);  // 004E5117 mov [esp+0x190], ebx
            CallAt(c, 0x004608A0, 0x004E5123);  // 004E511E call 0x004608A0
            c.eax = R32(c.eax);  // 004E5123 mov eax, [eax]
            W32(c.esp + 0x34u, c.eax);  // 004E5125 mov [esp+0x34], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 004E5129 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 004E512C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x324u;  // 004E5134 lea edx, [esp+0x324]
        Push(c, c.edx);  // 004E513B push edx
        c.eax = c.esp + 0x118u;  // 004E513C lea eax, [esp+0x118]
        Push(c, c.eax);  // 004E5143 push eax
        Push(c, c.esi);  // 004E5144 push esi
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 004E5145 movss [esp+0x120], xmm0
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 004E514E movss [esp+0x124], xmm0
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 004E5157 movss [esp+0x128], xmm0
        CallAt(c, R32(0x922620u), 0x004E5166);  // 004E5160 call [0x00922620]
        c.ecx = R32(c.esp + 0x120u);  // 004E5166 mov ecx, [esp+0x120]
        c.edx = R32(c.esp + 0x124u);  // 004E516D mov edx, [esp+0x124]
        LoadSS(c, 0, R32(0x922EB8u));  // 004E5174 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x128u);  // 004E517C mov eax, [esp+0x128]
        W32(c.esp + 0x288u, c.ecx);  // 004E5183 mov [esp+0x288], ecx
        c.ecx = c.esp + 0x330u;  // 004E518A lea ecx, [esp+0x330]
        W32(c.esp + 0x28Cu, c.edx);  // 004E5191 mov [esp+0x28C], edx
        Push(c, c.ecx);  // 004E5198 push ecx
        c.edx = c.esp + 0x7Cu;  // 004E5199 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 004E519D push edx
        Push(c, c.esi);  // 004E519E push esi
        W32(c.esp + 0x29Cu, c.eax);  // 004E519F mov [esp+0x29C], eax
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004E51A6 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004E51AF movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004E51B8 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x004E51C7);  // 004E51C1 call [0x0092261C]
        c.eax = R32(c.esp + 0x84u);  // 004E51C7 mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 004E51CE mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 004E51D5 mov edx, [esp+0x8C]
        Push(c, c.ebp);  // 004E51DC push ebp
        W32(c.esp + 0x1F0u, c.eax);  // 004E51DD mov [esp+0x1F0], eax
        c.eax = c.esp + 0x298u;  // 004E51E4 lea eax, [esp+0x298]
        Push(c, c.eax);  // 004E51EB push eax
        W32(c.esp + 0x1F8u, c.ecx);  // 004E51EC mov [esp+0x1F8], ecx
        c.ecx = c.esp + 0x1F4u;  // 004E51F3 lea ecx, [esp+0x1F4]
        Push(c, c.ecx);  // 004E51FA push ecx
        Push(c, 0x54E3B2B6u);  // 004E51FB push 0x54E3B2B6
        Push(c, c.edi);  // 004E5200 push edi
        W32(c.esp + 0x208u, c.edx);  // 004E5201 mov [esp+0x208], edx
        CallAt(c, R32(0x9224C0u), 0x004E520E);  // 004E5208 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 004E520E add esp, 0x2C
        c.ecx = c.esp + 0x140u;  // 004E5211 lea ecx, [esp+0x140]
        W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5218 mov byte ptr [esp+0x314], bl
        CallAt(c, 0x0011D640, 0x004E5224);  // 004E521F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 004E5224 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004E5229 push eax
        Push(c, c.ecx);  // 004E522A push ecx
        c.eax = c.esp;  // 004E522B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004E522D mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004E5231 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004E5238);  // 004E5233 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004E5238 add esp, 0x08
        goto loc_004E5061;  // 004E523B jmp 0x004E5061
    }
    c.edx = c.esp + 0x148u;  // 004E5240 lea edx, [esp+0x148]
    Push(c, c.edx);  // 004E5247 push edx
    CallAt(c, 0x0011A170, 0x004E524D);  // 004E5248 call 0x0011A170
    Push(c, c.eax);  // 004E524D push eax
    c.eax = c.esp + 0x2B4u;  // 004E524E lea eax, [esp+0x2B4]
    Push(c, c.eax);  // 004E5255 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x2u));  // 004E5256 mov byte ptr [esp+0x31C], 0x02
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 004E525E mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x004E526B);  // 004E5266 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E526B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5271 add esp, 0x08
    Push(c, c.eax);  // 004E5274 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5275 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5280);  // 004E527B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5280 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5284 push ecx
    c.ebp = c.eax;  // 004E5285 mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 004E5287 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004E528B push edx
    c.ecx = c.ebp;  // 004E528C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5293);  // 004E528E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5293 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 004E5296 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 004E529C jnz 0x004E52CD
        c.eax = c.esp + 0x174u;  // 004E529E lea eax, [esp+0x174]
        Push(c, c.eax);  // 004E52A5 push eax
        c.ecx = c.esp + 0x2D8u;  // 004E52A6 lea ecx, [esp+0x2D8]
        Push(c, c.ecx);  // 004E52AD push ecx
        c.ecx = c.ebp;  // 004E52AE mov ecx, ebp
        W32(c.esp + 0x17Cu, 0x8BD5B2F2u);  // 004E52B0 mov dword ptr [esp+0x17C], 0x8BD5B2F2
        W32(c.esp + 0x180u, c.ebx);  // 004E52BB mov [esp+0x180], ebx
        CallAt(c, 0x004608A0, 0x004E52C7);  // 004E52C2 call 0x004608A0
        c.eax = R32(c.eax);  // 004E52C7 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 004E52C9 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E52CD mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E52D0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E52D8 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E52DF push edx
    c.eax = c.esp + 0x40u;  // 004E52E0 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004E52E4 push eax
    Push(c, c.esi);  // 004E52E5 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004E52E6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004E52EC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004E52F2 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004E52FE);  // 004E52F8 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 004E52FE mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004E5302 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5306 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 004E530E mov eax, [esp+0x50]
    W32(c.esp + 0x240u, c.ecx);  // 004E5312 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x330u;  // 004E5319 lea ecx, [esp+0x330]
    W32(c.esp + 0x244u, c.edx);  // 004E5320 mov [esp+0x244], edx
    Push(c, c.ecx);  // 004E5327 push ecx
    c.edx = c.esp + 0x94u;  // 004E5328 lea edx, [esp+0x94]
    Push(c, c.edx);  // 004E532F push edx
    Push(c, c.esi);  // 004E5330 push esi
    W32(c.esp + 0x254u, c.eax);  // 004E5331 mov [esp+0x254], eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004E5338 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004E5341 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004E534A movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5359);  // 004E5353 call [0x0092261C]
    c.eax = R32(c.esp + 0x9Cu);  // 004E5359 mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0xA0u);  // 004E5360 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004E5367 mov edx, [esp+0xA4]
    Push(c, c.ebp);  // 004E536E push ebp
    W32(c.esp + 0x1C0u, c.eax);  // 004E536F mov [esp+0x1C0], eax
    c.eax = c.esp + 0x250u;  // 004E5376 lea eax, [esp+0x250]
    Push(c, c.eax);  // 004E537D push eax
    W32(c.esp + 0x1C8u, c.ecx);  // 004E537E mov [esp+0x1C8], ecx
    c.ecx = c.esp + 0x1C4u;  // 004E5385 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 004E538C push ecx
    Push(c, 0x54E3B2B6u);  // 004E538D push 0x54E3B2B6
    Push(c, c.edi);  // 004E5392 push edi
    W32(c.esp + 0x1D8u, c.edx);  // 004E5393 mov [esp+0x1D8], edx
    CallAt(c, R32(0x9224C0u), 0x004E53A0);  // 004E539A call [0x009224C0]
    c.ecx = c.esp + 0x174u;  // 004E53A0 lea ecx, [esp+0x174]
    goto loc_004E612E;  // 004E53A7 jmp 0x004E612E
loc_004E53B0:
    Push(c, c.esi);  // 004E53B0 push esi
    CallAt(c, R32(0x922B38u), 0x004E53B7);  // 004E53B1 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E53B7 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E53BD fxch st1
    c.esp = c.esp + 0x4u;  // 004E53BF add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E53C2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E53C4 fstp st0
    if (da > db) {  // 004E53C6 jbe 0x004E53CF
        c.eax = 0x1u;  // 004E53C8 mov eax, 0x01
        goto loc_004E53D1;  // 004E53CD jmp 0x004E53D1
    }
    c.eax = 0u;  // 004E53CF xor eax, eax
loc_004E53D1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E53D1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E53DC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E5FC0;  // 004E53E0 jnp 0x004E5FC0
    Push(c, c.ecx);  // 004E53E6 push ecx
    c.eax = c.esp;  // 004E53E7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E53E9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E53ED mov [eax], esi
    CallAt(c, 0x00129400, 0x004E53F4);  // 004E53EF call 0x00129400
    c.ecx = R32(c.eax);  // 004E53F4 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E53F6 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004E58EF;  // 004E53FF jnz 0x004E58EF
    c.edx = c.esp + 0x150u;  // 004E5405 lea edx, [esp+0x150]
    Push(c, c.edx);  // 004E540C push edx
    c.ecx = c.esp + 0x324u;  // 004E540D lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5419);  // 004E5414 call 0x0011A170
    Push(c, c.eax);  // 004E5419 push eax
    c.eax = c.esp + 0x2A4u;  // 004E541A lea eax, [esp+0x2A4]
    Push(c, c.eax);  // 004E5421 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x3u));  // 004E5422 mov byte ptr [esp+0x31C], 0x03
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 004E542A mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x004E5437);  // 004E5432 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5437 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E543D add esp, 0x08
    Push(c, c.eax);  // 004E5440 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5441 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E544C);  // 004E5447 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E544C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5450 push ecx
    c.ebp = c.eax;  // 004E5451 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 004E5453 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004E5457 push edx
    c.ecx = c.ebp;  // 004E5458 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E545F);  // 004E545A call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E545F mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 004E5462 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 004E5468 jnz 0x004E5499
        c.eax = c.esp + 0x194u;  // 004E546A lea eax, [esp+0x194]
        Push(c, c.eax);  // 004E5471 push eax
        c.ecx = c.esp + 0x2E8u;  // 004E5472 lea ecx, [esp+0x2E8]
        Push(c, c.ecx);  // 004E5479 push ecx
        c.ecx = c.ebp;  // 004E547A mov ecx, ebp
        W32(c.esp + 0x19Cu, 0x95F5DF60u);  // 004E547C mov dword ptr [esp+0x19C], 0x95F5DF60
        W32(c.esp + 0x1A0u, c.ebx);  // 004E5487 mov [esp+0x1A0], ebx
        CallAt(c, 0x004608A0, 0x004E5493);  // 004E548E call 0x004608A0
        c.eax = R32(c.eax);  // 004E5493 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 004E5495 mov [esp+0x1C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5499 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E549C movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E54A4 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E54AB push edx
    c.eax = c.esp + 0x100u;  // 004E54AC lea eax, [esp+0x100]
    Push(c, c.eax);  // 004E54B3 push eax
    Push(c, c.esi);  // 004E54B4 push esi
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004E54B5 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004E54BE movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004E54C7 movss [esp+0x110], xmm0
    CallAt(c, R32(0x922620u), 0x004E54D6);  // 004E54D0 call [0x00922620]
    c.ecx = R32(c.esp + 0x108u);  // 004E54D6 mov ecx, [esp+0x108]
    c.edx = R32(c.esp + 0x10Cu);  // 004E54DD mov edx, [esp+0x10C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E54E4 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x110u);  // 004E54EC mov eax, [esp+0x110]
    W32(c.esp + 0x270u, c.ecx);  // 004E54F3 mov [esp+0x270], ecx
    c.ecx = c.esp + 0x330u;  // 004E54FA lea ecx, [esp+0x330]
    W32(c.esp + 0x274u, c.edx);  // 004E5501 mov [esp+0x274], edx
    Push(c, c.ecx);  // 004E5508 push ecx
    c.edx = c.esp + 0xACu;  // 004E5509 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004E5510 push edx
    Push(c, c.esi);  // 004E5511 push esi
    W32(c.esp + 0x284u, c.eax);  // 004E5512 mov [esp+0x284], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004E5519 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004E5522 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004E552B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E553A);  // 004E5534 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 004E553A mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 004E5541 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 004E5548 mov edx, [esp+0xBC]
    Push(c, c.ebp);  // 004E554F push ebp
    W32(c.esp + 0x220u, c.eax);  // 004E5550 mov [esp+0x220], eax
    c.eax = c.esp + 0x280u;  // 004E5557 lea eax, [esp+0x280]
    Push(c, c.eax);  // 004E555E push eax
    W32(c.esp + 0x228u, c.ecx);  // 004E555F mov [esp+0x228], ecx
    c.ecx = c.esp + 0x224u;  // 004E5566 lea ecx, [esp+0x224]
    Push(c, c.ecx);  // 004E556D push ecx
    Push(c, 0x54E3B2B6u);  // 004E556E push 0x54E3B2B6
    Push(c, c.edi);  // 004E5573 push edi
    W32(c.esp + 0x238u, c.edx);  // 004E5574 mov [esp+0x238], edx
    CallAt(c, R32(0x9224C0u), 0x004E5581);  // 004E557B call [0x009224C0]
    c.ecx = c.esp + 0x17Cu;  // 004E5581 lea ecx, [esp+0x17C]
loc_004E5588:
    c.esp = c.esp + 0x2Cu;  // 004E5588 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E558B mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5597);  // 004E5592 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5597 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E559C push eax
    Push(c, c.ecx);  // 004E559D push ecx
    c.eax = c.esp;  // 004E559E mov eax, esp
    W32(c.eax, c.edi);  // 004E55A0 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E55A2 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E55AB);  // 004E55A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E55AB add esp, 0x08
    Push(c, c.ecx);  // 004E55AE push ecx
    c.eax = c.esp;  // 004E55AF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E55B1 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E55B5 mov [eax], esi
    CallAt(c, 0x00129400, 0x004E55BC);  // 004E55B7 call 0x00129400
    c.ecx = R32(c.eax);  // 004E55BC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E55BE add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004E578B;  // 004E55C7 jnz 0x004E578B
    Push(c, c.esi);  // 004E55CD push esi
    CallAt(c, R32(0x922B38u), 0x004E55D4);  // 004E55CE call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E55D4 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E55DA fxch st1
    c.esp = c.esp + 0x4u;  // 004E55DC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E55DF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E55E1 fstp st0
    if (da > db) {  // 004E55E3 jbe 0x004E55EC
        c.eax = 0x1u;  // 004E55E5 mov eax, 0x01
        goto loc_004E55EE;  // 004E55EA jmp 0x004E55EE
    }
    c.eax = 0u;  // 004E55EC xor eax, eax
loc_004E55EE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E55EE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E55F9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E578B;  // 004E55FD jnp 0x004E578B
    c.edx = c.esp + 0x134u;  // 004E5603 lea edx, [esp+0x134]
    Push(c, c.edx);  // 004E560A push edx
    c.ecx = c.esp + 0x324u;  // 004E560B lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5617);  // 004E5612 call 0x0011A170
    Push(c, c.eax);  // 004E5617 push eax
    c.eax = c.esp + 0x2ACu;  // 004E5618 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 004E561F push eax
    W8(c.esp + 0x31Cu, uint8_t(0x4u));  // 004E5620 mov byte ptr [esp+0x31C], 0x04
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 004E5628 mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x004E5635);  // 004E5630 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5635 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E563B add esp, 0x08
    Push(c, c.eax);  // 004E563E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E563F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E564A);  // 004E5645 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E564A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E564E push ecx
    c.ebp = c.eax;  // 004E564F mov ebp, eax
    c.edx = c.esp + 0x30u;  // 004E5651 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E5655 push edx
    c.ecx = c.ebp;  // 004E5656 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E565D);  // 004E5658 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E565D mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004E5660 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 004E5666 jnz 0x004E5697
        c.eax = c.esp + 0x15Cu;  // 004E5668 lea eax, [esp+0x15C]
        Push(c, c.eax);  // 004E566F push eax
        c.ecx = c.esp + 0x2F8u;  // 004E5670 lea ecx, [esp+0x2F8]
        Push(c, c.ecx);  // 004E5677 push ecx
        c.ecx = c.ebp;  // 004E5678 mov ecx, ebp
        W32(c.esp + 0x164u, 0x8BA57D74u);  // 004E567A mov dword ptr [esp+0x164], 0x8BA57D74
        W32(c.esp + 0x168u, c.ebx);  // 004E5685 mov [esp+0x168], ebx
        CallAt(c, 0x004608A0, 0x004E5691);  // 004E568C call 0x004608A0
        c.eax = R32(c.eax);  // 004E5691 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 004E5693 mov [esp+0x2C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5697 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E569A movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E56A2 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E56A9 push edx
    c.eax = c.esp + 0xE8u;  // 004E56AA lea eax, [esp+0xE8]
    Push(c, c.eax);  // 004E56B1 push eax
    Push(c, c.esi);  // 004E56B2 push esi
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004E56B3 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 004E56BC movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004E56C5 movss [esp+0xF8], xmm0
    CallAt(c, R32(0x922620u), 0x004E56D4);  // 004E56CE call [0x00922620]
    c.ecx = R32(c.esp + 0xF0u);  // 004E56D4 mov ecx, [esp+0xF0]
    c.edx = R32(c.esp + 0xF4u);  // 004E56DB mov edx, [esp+0xF4]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E56E2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF8u);  // 004E56EA mov eax, [esp+0xF8]
    W32(c.esp + 0x258u, c.ecx);  // 004E56F1 mov [esp+0x258], ecx
    c.ecx = c.esp + 0x330u;  // 004E56F8 lea ecx, [esp+0x330]
    W32(c.esp + 0x25Cu, c.edx);  // 004E56FF mov [esp+0x25C], edx
    Push(c, c.ecx);  // 004E5706 push ecx
    c.edx = c.esp + 0xC4u;  // 004E5707 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 004E570E push edx
    Push(c, c.esi);  // 004E570F push esi
    W32(c.esp + 0x26Cu, c.eax);  // 004E5710 mov [esp+0x26C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004E5717 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004E5720 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004E5729 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5738);  // 004E5732 call [0x0092261C]
    c.eax = R32(c.esp + 0xCCu);  // 004E5738 mov eax, [esp+0xCC]
    c.ecx = R32(c.esp + 0xD0u);  // 004E573F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 004E5746 mov edx, [esp+0xD4]
    Push(c, c.ebp);  // 004E574D push ebp
    W32(c.esp + 0x238u, c.eax);  // 004E574E mov [esp+0x238], eax
    c.eax = c.esp + 0x268u;  // 004E5755 lea eax, [esp+0x268]
    Push(c, c.eax);  // 004E575C push eax
    W32(c.esp + 0x240u, c.ecx);  // 004E575D mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 004E5764 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 004E576B push ecx
    Push(c, 0x54E3B2B6u);  // 004E576C push 0x54E3B2B6
    Push(c, c.edi);  // 004E5771 push edi
    W32(c.esp + 0x250u, c.edx);  // 004E5772 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x004E577F);  // 004E5779 call [0x009224C0]
    c.ecx = c.esp + 0x160u;  // 004E577F lea ecx, [esp+0x160]
    goto loc_004E5588;  // 004E5786 jmp 0x004E5588
loc_004E578B:
    c.edx = c.esp + 0x144u;  // 004E578B lea edx, [esp+0x144]
    Push(c, c.edx);  // 004E5792 push edx
    c.ecx = c.esp + 0x324u;  // 004E5793 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E579F);  // 004E579A call 0x0011A170
    Push(c, c.eax);  // 004E579F push eax
    c.eax = c.esp + 0x2BCu;  // 004E57A0 lea eax, [esp+0x2BC]
    Push(c, c.eax);  // 004E57A7 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x5u));  // 004E57A8 mov byte ptr [esp+0x31C], 0x05
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004E57B0 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x004E57BD);  // 004E57B8 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E57BD mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E57C3 add esp, 0x08
    Push(c, c.eax);  // 004E57C6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E57C7 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E57D2);  // 004E57CD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E57D2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E57D6 push ecx
    c.ebp = c.eax;  // 004E57D7 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 004E57D9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004E57DD push edx
    c.ecx = c.ebp;  // 004E57DE mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E57E5);  // 004E57E0 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E57E5 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004E57E8 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 004E57EE jnz 0x004E581F
        c.eax = c.esp + 0x16Cu;  // 004E57F0 lea eax, [esp+0x16C]
        Push(c, c.eax);  // 004E57F7 push eax
        c.ecx = c.esp + 0x2C0u;  // 004E57F8 lea ecx, [esp+0x2C0]
        Push(c, c.ecx);  // 004E57FF push ecx
        c.ecx = c.ebp;  // 004E5800 mov ecx, ebp
        W32(c.esp + 0x174u, 0xBEBBF706u);  // 004E5802 mov dword ptr [esp+0x174], 0xBEBBF706
        W32(c.esp + 0x178u, c.ebx);  // 004E580D mov [esp+0x178], ebx
        CallAt(c, 0x004608A0, 0x004E5819);  // 004E5814 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5819 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 004E581B mov [esp+0x24], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E581F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5822 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E582A lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5831 push edx
    c.eax = c.esp + 0x4Cu;  // 004E5832 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004E5836 push eax
    Push(c, c.esi);  // 004E5837 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004E5838 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004E583E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004E5844 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x004E5850);  // 004E584A call [0x00922620]
    c.ecx = R32(c.esp + 0x54u);  // 004E5850 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004E5854 mov edx, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5858 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 004E5860 mov eax, [esp+0x5C]
    W32(c.esp + 0x1BCu, c.ecx);  // 004E5864 mov [esp+0x1BC], ecx
    c.ecx = c.esp + 0x330u;  // 004E586B lea ecx, [esp+0x330]
    W32(c.esp + 0x1C0u, c.edx);  // 004E5872 mov [esp+0x1C0], edx
    Push(c, c.ecx);  // 004E5879 push ecx
    c.edx = c.esp + 0x70u;  // 004E587A lea edx, [esp+0x70]
    Push(c, c.edx);  // 004E587E push edx
    Push(c, c.esi);  // 004E587F push esi
    W32(c.esp + 0x1D0u, c.eax);  // 004E5880 mov [esp+0x1D0], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004E5887 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004E588D movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004E5893 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E58A2);  // 004E589C call [0x0092261C]
    c.eax = R32(c.esp + 0x78u);  // 004E58A2 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004E58A6 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 004E58AA mov edx, [esp+0x80]
    Push(c, c.ebp);  // 004E58B1 push ebp
    W32(c.esp + 0x1E4u, c.eax);  // 004E58B2 mov [esp+0x1E4], eax
    c.eax = c.esp + 0x1CCu;  // 004E58B9 lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 004E58C0 push eax
    W32(c.esp + 0x1ECu, c.ecx);  // 004E58C1 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x1E8u;  // 004E58C8 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 004E58CF push ecx
    Push(c, 0x54E3B2B6u);  // 004E58D0 push 0x54E3B2B6
    Push(c, c.edi);  // 004E58D5 push edi
    W32(c.esp + 0x1FCu, c.edx);  // 004E58D6 mov [esp+0x1FC], edx
    CallAt(c, R32(0x9224C0u), 0x004E58E3);  // 004E58DD call [0x009224C0]
    c.ecx = c.esp + 0x170u;  // 004E58E3 lea ecx, [esp+0x170]
    goto loc_004E5E14;  // 004E58EA jmp 0x004E5E14
loc_004E58EF:
    Push(c, c.ecx);  // 004E58EF push ecx
    c.eax = c.esp;  // 004E58F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E58F2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E58F6 mov [eax], esi
    CallAt(c, 0x00129400, 0x004E58FD);  // 004E58F8 call 0x00129400
    c.ecx = R32(c.eax);  // 004E58FD mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E58FF add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.esp + 0x320u;  // 004E5908 lea ecx, [esp+0x320]
    if (ua != ub) goto loc_004E5E3F;  // 004E590F jnz 0x004E5E3F
    c.edx = c.esp + 0x13Cu;  // 004E5915 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 004E591C push edx
    CallAt(c, 0x0011A170, 0x004E5922);  // 004E591D call 0x0011A170
    Push(c, c.eax);  // 004E5922 push eax
    c.eax = c.esp + 0x2A0u;  // 004E5923 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 004E592A push eax
    W8(c.esp + 0x31Cu, uint8_t(0x6u));  // 004E592B mov byte ptr [esp+0x31C], 0x06
    W32(c.esp + 0x18u, 0x95F5A760u);  // 004E5933 mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x004E5940);  // 004E593B call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5940 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5946 add esp, 0x08
    Push(c, c.eax);  // 004E5949 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E594A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5955);  // 004E5950 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5955 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5959 push ecx
    c.ebp = c.eax;  // 004E595A mov ebp, eax
    c.edx = c.esp + 0x18u;  // 004E595C lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E5960 push edx
    c.ecx = c.ebp;  // 004E5961 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5968);  // 004E5963 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5968 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004E596B mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004E5971 jnz 0x004E59A2
        c.eax = c.esp + 0x17Cu;  // 004E5973 lea eax, [esp+0x17C]
        Push(c, c.eax);  // 004E597A push eax
        c.ecx = c.esp + 0x2D0u;  // 004E597B lea ecx, [esp+0x2D0]
        Push(c, c.ecx);  // 004E5982 push ecx
        c.ecx = c.ebp;  // 004E5983 mov ecx, ebp
        W32(c.esp + 0x184u, 0x95F5A760u);  // 004E5985 mov dword ptr [esp+0x184], 0x95F5A760
        W32(c.esp + 0x188u, c.ebx);  // 004E5990 mov [esp+0x188], ebx
        CallAt(c, 0x004608A0, 0x004E599C);  // 004E5997 call 0x004608A0
        c.eax = R32(c.eax);  // 004E599C mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004E599E mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E59A2 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E59A5 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E59AD lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E59B4 push edx
    c.eax = c.esp + 0x7Cu;  // 004E59B5 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004E59B9 push eax
    Push(c, c.esi);  // 004E59BA push esi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004E59BB movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004E59C4 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004E59CD movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922620u), 0x004E59DC);  // 004E59D6 call [0x00922620]
    c.ecx = R32(c.esp + 0x84u);  // 004E59DC mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 004E59E3 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E59EA movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x8Cu);  // 004E59F2 mov eax, [esp+0x8C]
    W32(c.esp + 0x1ECu, c.ecx);  // 004E59F9 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x330u;  // 004E5A00 lea ecx, [esp+0x330]
    W32(c.esp + 0x1F0u, c.edx);  // 004E5A07 mov [esp+0x1F0], edx
    Push(c, c.ecx);  // 004E5A0E push ecx
    c.edx = c.esp + 0xA0u;  // 004E5A0F lea edx, [esp+0xA0]
    Push(c, c.edx);  // 004E5A16 push edx
    Push(c, c.esi);  // 004E5A17 push esi
    W32(c.esp + 0x200u, c.eax);  // 004E5A18 mov [esp+0x200], eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004E5A1F movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004E5A28 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004E5A31 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5A40);  // 004E5A3A call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 004E5A40 mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 004E5A47 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 004E5A4E mov edx, [esp+0xB0]
    Push(c, c.ebp);  // 004E5A55 push ebp
    W32(c.esp + 0x214u, c.eax);  // 004E5A56 mov [esp+0x214], eax
    c.eax = c.esp + 0x1FCu;  // 004E5A5D lea eax, [esp+0x1FC]
    Push(c, c.eax);  // 004E5A64 push eax
    W32(c.esp + 0x21Cu, c.ecx);  // 004E5A65 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x218u;  // 004E5A6C lea ecx, [esp+0x218]
    Push(c, c.ecx);  // 004E5A73 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5A74 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5A79 push edi
    W32(c.esp + 0x22Cu, c.edx);  // 004E5A7A mov [esp+0x22C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5A87);  // 004E5A81 call [0x009224C0]
    c.ecx = c.esp + 0x168u;  // 004E5A87 lea ecx, [esp+0x168]
loc_004E5A8E:
    c.esp = c.esp + 0x2Cu;  // 004E5A8E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5A91 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5A9D);  // 004E5A98 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5A9D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E5AA2 push eax
    Push(c, c.ecx);  // 004E5AA3 push ecx
    c.eax = c.esp;  // 004E5AA4 mov eax, esp
    W32(c.eax, c.edi);  // 004E5AA6 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E5AA8 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E5AB1);  // 004E5AAC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E5AB1 add esp, 0x08
    Push(c, c.ecx);  // 004E5AB4 push ecx
    c.eax = c.esp;  // 004E5AB5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E5AB7 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E5ABB mov [eax], esi
    CallAt(c, 0x00129400, 0x004E5AC2);  // 004E5ABD call 0x00129400
    c.ecx = R32(c.eax);  // 004E5AC2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E5AC4 add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_004E5C91;  // 004E5ACD jnz 0x004E5C91
    Push(c, c.esi);  // 004E5AD3 push esi
    CallAt(c, R32(0x922B38u), 0x004E5ADA);  // 004E5AD4 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5ADA fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E5AE0 fxch st1
    c.esp = c.esp + 0x4u;  // 004E5AE2 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E5AE5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E5AE7 fstp st0
    if (da > db) {  // 004E5AE9 jbe 0x004E5AF2
        c.eax = 0x1u;  // 004E5AEB mov eax, 0x01
        goto loc_004E5AF4;  // 004E5AF0 jmp 0x004E5AF4
    }
    c.eax = 0u;  // 004E5AF2 xor eax, eax
loc_004E5AF4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E5AF4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E5AFF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E5C91;  // 004E5B03 jnp 0x004E5C91
    c.edx = c.esp + 0x14Cu;  // 004E5B09 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 004E5B10 push edx
    c.ecx = c.esp + 0x324u;  // 004E5B11 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5B1D);  // 004E5B18 call 0x0011A170
    Push(c, c.eax);  // 004E5B1D push eax
    c.eax = c.esp + 0x2B0u;  // 004E5B1E lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 004E5B25 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x7u));  // 004E5B26 mov byte ptr [esp+0x31C], 0x07
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 004E5B2E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x004E5B3B);  // 004E5B36 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5B3B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5B41 add esp, 0x08
    Push(c, c.eax);  // 004E5B44 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5B45 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5B50);  // 004E5B4B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5B50 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5B54 push ecx
    c.ebp = c.eax;  // 004E5B55 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 004E5B57 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E5B5B push edx
    c.ecx = c.ebp;  // 004E5B5C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5B63);  // 004E5B5E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5B63 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 004E5B66 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 004E5B6C jnz 0x004E5B9D
        c.eax = c.esp + 0x18Cu;  // 004E5B6E lea eax, [esp+0x18C]
        Push(c, c.eax);  // 004E5B75 push eax
        c.ecx = c.esp + 0x2F0u;  // 004E5B76 lea ecx, [esp+0x2F0]
        Push(c, c.ecx);  // 004E5B7D push ecx
        c.ecx = c.ebp;  // 004E5B7E mov ecx, ebp
        W32(c.esp + 0x194u, 0x8BA57D6Au);  // 004E5B80 mov dword ptr [esp+0x194], 0x8BA57D6A
        W32(c.esp + 0x198u, c.ebx);  // 004E5B8B mov [esp+0x198], ebx
        CallAt(c, 0x004608A0, 0x004E5B97);  // 004E5B92 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5B97 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 004E5B99 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5B9D mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5BA0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5BA8 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5BAF push edx
    c.eax = c.esp + 0xACu;  // 004E5BB0 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 004E5BB7 push eax
    Push(c, c.esi);  // 004E5BB8 push esi
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004E5BB9 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004E5BC2 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004E5BCB movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922620u), 0x004E5BDA);  // 004E5BD4 call [0x00922620]
    c.ecx = R32(c.esp + 0xB4u);  // 004E5BDA mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 004E5BE1 mov edx, [esp+0xB8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5BE8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xBCu);  // 004E5BF0 mov eax, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.ecx);  // 004E5BF7 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5BFE lea ecx, [esp+0x330]
    W32(c.esp + 0x220u, c.edx);  // 004E5C05 mov [esp+0x220], edx
    Push(c, c.ecx);  // 004E5C0C push ecx
    c.edx = c.esp + 0xD0u;  // 004E5C0D lea edx, [esp+0xD0]
    Push(c, c.edx);  // 004E5C14 push edx
    Push(c, c.esi);  // 004E5C15 push esi
    W32(c.esp + 0x230u, c.eax);  // 004E5C16 mov [esp+0x230], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004E5C1D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004E5C26 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004E5C2F movss [esp+0xE0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5C3E);  // 004E5C38 call [0x0092261C]
    c.eax = R32(c.esp + 0xD8u);  // 004E5C3E mov eax, [esp+0xD8]
    c.ecx = R32(c.esp + 0xDCu);  // 004E5C45 mov ecx, [esp+0xDC]
    c.edx = R32(c.esp + 0xE0u);  // 004E5C4C mov edx, [esp+0xE0]
    Push(c, c.ebp);  // 004E5C53 push ebp
    W32(c.esp + 0x244u, c.eax);  // 004E5C54 mov [esp+0x244], eax
    c.eax = c.esp + 0x22Cu;  // 004E5C5B lea eax, [esp+0x22C]
    Push(c, c.eax);  // 004E5C62 push eax
    W32(c.esp + 0x24Cu, c.ecx);  // 004E5C63 mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x248u;  // 004E5C6A lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 004E5C71 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5C72 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5C77 push edi
    W32(c.esp + 0x25Cu, c.edx);  // 004E5C78 mov [esp+0x25C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5C85);  // 004E5C7F call [0x009224C0]
    c.ecx = c.esp + 0x178u;  // 004E5C85 lea ecx, [esp+0x178]
    goto loc_004E5A8E;  // 004E5C8C jmp 0x004E5A8E
loc_004E5C91:
    c.edx = c.esp + 0x130u;  // 004E5C91 lea edx, [esp+0x130]
    Push(c, c.edx);  // 004E5C98 push edx
    c.ecx = c.esp + 0x324u;  // 004E5C99 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5CA5);  // 004E5CA0 call 0x0011A170
    Push(c, c.eax);  // 004E5CA5 push eax
    c.eax = c.esp + 0x2A8u;  // 004E5CA6 lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 004E5CAD push eax
    W8(c.esp + 0x31Cu, uint8_t(0x8u));  // 004E5CAE mov byte ptr [esp+0x31C], 0x08
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 004E5CB6 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x004E5CC3);  // 004E5CBE call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5CC3 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5CC9 add esp, 0x08
    Push(c, c.eax);  // 004E5CCC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5CCD add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5CD8);  // 004E5CD3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5CD8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5CDC push ecx
    c.ebp = c.eax;  // 004E5CDD mov ebp, eax
    c.edx = c.esp + 0x24u;  // 004E5CDF lea edx, [esp+0x24]
    Push(c, c.edx);  // 004E5CE3 push edx
    c.ecx = c.ebp;  // 004E5CE4 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5CEB);  // 004E5CE6 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5CEB mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004E5CEE mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 004E5CF4 jnz 0x004E5D25
        c.eax = c.esp + 0x19Cu;  // 004E5CF6 lea eax, [esp+0x19C]
        Push(c, c.eax);  // 004E5CFD push eax
        c.ecx = c.esp + 0x2E0u;  // 004E5CFE lea ecx, [esp+0x2E0]
        Push(c, c.ecx);  // 004E5D05 push ecx
        c.ecx = c.ebp;  // 004E5D06 mov ecx, ebp
        W32(c.esp + 0x1A4u, 0xBEB4F706u);  // 004E5D08 mov dword ptr [esp+0x1A4], 0xBEB4F706
        W32(c.esp + 0x1A8u, c.ebx);  // 004E5D13 mov [esp+0x1A8], ebx
        CallAt(c, 0x004608A0, 0x004E5D1F);  // 004E5D1A call 0x004608A0
        c.eax = R32(c.eax);  // 004E5D1F mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 004E5D21 mov [esp+0x20], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5D25 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5D28 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5D30 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5D37 push edx
    c.eax = c.esp + 0xDCu;  // 004E5D38 lea eax, [esp+0xDC]
    Push(c, c.eax);  // 004E5D3F push eax
    Push(c, c.esi);  // 004E5D40 push esi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 004E5D41 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004E5D4A movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004E5D53 movss [esp+0xEC], xmm0
    CallAt(c, R32(0x922620u), 0x004E5D62);  // 004E5D5C call [0x00922620]
    c.ecx = R32(c.esp + 0xE4u);  // 004E5D62 mov ecx, [esp+0xE4]
    c.edx = R32(c.esp + 0xE8u);  // 004E5D69 mov edx, [esp+0xE8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5D70 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xECu);  // 004E5D78 mov eax, [esp+0xEC]
    W32(c.esp + 0x24Cu, c.ecx);  // 004E5D7F mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5D86 lea ecx, [esp+0x330]
    W32(c.esp + 0x250u, c.edx);  // 004E5D8D mov [esp+0x250], edx
    Push(c, c.ecx);  // 004E5D94 push ecx
    c.edx = c.esp + 0x100u;  // 004E5D95 lea edx, [esp+0x100]
    Push(c, c.edx);  // 004E5D9C push edx
    Push(c, c.esi);  // 004E5D9D push esi
    W32(c.esp + 0x260u, c.eax);  // 004E5D9E mov [esp+0x260], eax
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004E5DA5 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004E5DAE movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004E5DB7 movss [esp+0x110], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5DC6);  // 004E5DC0 call [0x0092261C]
    c.eax = R32(c.esp + 0x108u);  // 004E5DC6 mov eax, [esp+0x108]
    c.ecx = R32(c.esp + 0x10Cu);  // 004E5DCD mov ecx, [esp+0x10C]
    c.edx = R32(c.esp + 0x110u);  // 004E5DD4 mov edx, [esp+0x110]
    Push(c, c.ebp);  // 004E5DDB push ebp
    W32(c.esp + 0x274u, c.eax);  // 004E5DDC mov [esp+0x274], eax
    c.eax = c.esp + 0x25Cu;  // 004E5DE3 lea eax, [esp+0x25C]
    Push(c, c.eax);  // 004E5DEA push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 004E5DEB mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 004E5DF2 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 004E5DF9 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5DFA push 0x54E3B2B6
    Push(c, c.edi);  // 004E5DFF push edi
    W32(c.esp + 0x28Cu, c.edx);  // 004E5E00 mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5E0D);  // 004E5E07 call [0x009224C0]
    c.ecx = c.esp + 0x15Cu;  // 004E5E0D lea ecx, [esp+0x15C]
loc_004E5E14:
    c.esp = c.esp + 0x2Cu;  // 004E5E14 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5E17 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5E23);  // 004E5E1E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5E23 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E5E28 push eax
    Push(c, c.ecx);  // 004E5E29 push ecx
    c.eax = c.esp;  // 004E5E2A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004E5E2C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004E5E30 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004E5E37);  // 004E5E32 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E5E37 add esp, 0x08
    goto loc_004E53B0;  // 004E5E3A jmp 0x004E53B0
loc_004E5E3F:
    c.edx = c.esp + 0x138u;  // 004E5E3F lea edx, [esp+0x138]
    Push(c, c.edx);  // 004E5E46 push edx
    CallAt(c, 0x0011A170, 0x004E5E4C);  // 004E5E47 call 0x0011A170
    Push(c, c.eax);  // 004E5E4C push eax
    c.eax = c.esp + 0x2B8u;  // 004E5E4D lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 004E5E54 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x9u));  // 004E5E55 mov byte ptr [esp+0x31C], 0x09
    W32(c.esp + 0x18u, 0x8AA69263u);  // 004E5E5D mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x004E5E6A);  // 004E5E65 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5E6A mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5E70 add esp, 0x08
    Push(c, c.eax);  // 004E5E73 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5E74 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5E7F);  // 004E5E7A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5E7F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5E83 push ecx
    c.ebp = c.eax;  // 004E5E84 mov ebp, eax
    c.edx = c.esp + 0x2Cu;  // 004E5E86 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004E5E8A push edx
    c.ecx = c.ebp;  // 004E5E8B mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5E92);  // 004E5E8D call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5E92 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004E5E95 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 004E5E9B jnz 0x004E5ECC
        c.eax = c.esp + 0x164u;  // 004E5E9D lea eax, [esp+0x164]
        Push(c, c.eax);  // 004E5EA4 push eax
        c.ecx = c.esp + 0x300u;  // 004E5EA5 lea ecx, [esp+0x300]
        Push(c, c.ecx);  // 004E5EAC push ecx
        c.ecx = c.ebp;  // 004E5EAD mov ecx, ebp
        W32(c.esp + 0x16Cu, 0x8AA69263u);  // 004E5EAF mov dword ptr [esp+0x16C], 0x8AA69263
        W32(c.esp + 0x170u, c.ebx);  // 004E5EBA mov [esp+0x170], ebx
        CallAt(c, 0x004608A0, 0x004E5EC6);  // 004E5EC1 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5EC6 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 004E5EC8 mov [esp+0x28], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5ECC mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5ECF movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5ED7 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5EDE push edx
    c.eax = c.esp + 0x10Cu;  // 004E5EDF lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004E5EE6 push eax
    Push(c, c.esi);  // 004E5EE7 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 004E5EE8 movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 004E5EF1 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 004E5EFA movss [esp+0x11C], xmm0
    CallAt(c, R32(0x922620u), 0x004E5F09);  // 004E5F03 call [0x00922620]
    c.ecx = R32(c.esp + 0x114u);  // 004E5F09 mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 004E5F10 mov edx, [esp+0x118]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5F17 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x11Cu);  // 004E5F1F mov eax, [esp+0x11C]
    W32(c.esp + 0x27Cu, c.ecx);  // 004E5F26 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5F2D lea ecx, [esp+0x330]
    W32(c.esp + 0x280u, c.edx);  // 004E5F34 mov [esp+0x280], edx
    Push(c, c.ecx);  // 004E5F3B push ecx
    c.edx = c.esp + 0x130u;  // 004E5F3C lea edx, [esp+0x130]
    Push(c, c.edx);  // 004E5F43 push edx
    Push(c, c.esi);  // 004E5F44 push esi
    W32(c.esp + 0x290u, c.eax);  // 004E5F45 mov [esp+0x290], eax
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 004E5F4C movss [esp+0x138], xmm0
    W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 004E5F55 movss [esp+0x13C], xmm0
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 004E5F5E movss [esp+0x140], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5F6D);  // 004E5F67 call [0x0092261C]
    c.eax = R32(c.esp + 0x138u);  // 004E5F6D mov eax, [esp+0x138]
    c.ecx = R32(c.esp + 0x13Cu);  // 004E5F74 mov ecx, [esp+0x13C]
    c.edx = R32(c.esp + 0x140u);  // 004E5F7B mov edx, [esp+0x140]
    Push(c, c.ebp);  // 004E5F82 push ebp
    W32(c.esp + 0x2A4u, c.eax);  // 004E5F83 mov [esp+0x2A4], eax
    c.eax = c.esp + 0x28Cu;  // 004E5F8A lea eax, [esp+0x28C]
    Push(c, c.eax);  // 004E5F91 push eax
    W32(c.esp + 0x2ACu, c.ecx);  // 004E5F92 mov [esp+0x2AC], ecx
    c.ecx = c.esp + 0x2A8u;  // 004E5F99 lea ecx, [esp+0x2A8]
    Push(c, c.ecx);  // 004E5FA0 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5FA1 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5FA6 push edi
    W32(c.esp + 0x2BCu, c.edx);  // 004E5FA7 mov [esp+0x2BC], edx
    CallAt(c, R32(0x9224C0u), 0x004E5FB4);  // 004E5FAE call [0x009224C0]
    c.ecx = c.esp + 0x164u;  // 004E5FB4 lea ecx, [esp+0x164]
    goto loc_004E5E14;  // 004E5FBB jmp 0x004E5E14
loc_004E5FC0:
    c.edx = c.esp + 0x12Cu;  // 004E5FC0 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 004E5FC7 push edx
    c.ecx = c.esp + 0x324u;  // 004E5FC8 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5FD4);  // 004E5FCF call 0x0011A170
    Push(c, c.eax);  // 004E5FD4 push eax
    c.eax = c.esp + 0x29Cu;  // 004E5FD5 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 004E5FDC push eax
    W8(c.esp + 0x31Cu, uint8_t(0xAu));  // 004E5FDD mov byte ptr [esp+0x31C], 0x0A
    W32(c.esp + 0x18u, 0x345EAC56u);  // 004E5FE5 mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x004E5FF2);  // 004E5FED call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5FF2 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5FF8 add esp, 0x08
    Push(c, c.eax);  // 004E5FFB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5FFC add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E6007);  // 004E6002 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E6007 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E600B push ecx
    c.ebp = c.eax;  // 004E600C mov ebp, eax
    c.edx = c.esp + 0x34u;  // 004E600E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004E6012 push edx
    c.ecx = c.ebp;  // 004E6013 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E601A);  // 004E6015 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E601A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 004E601D mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 004E6023 jnz 0x004E6054
        c.eax = c.esp + 0x154u;  // 004E6025 lea eax, [esp+0x154]
        Push(c, c.eax);  // 004E602C push eax
        c.ecx = c.esp + 0x2C8u;  // 004E602D lea ecx, [esp+0x2C8]
        Push(c, c.ecx);  // 004E6034 push ecx
        c.ecx = c.ebp;  // 004E6035 mov ecx, ebp
        W32(c.esp + 0x15Cu, 0x345EAC56u);  // 004E6037 mov dword ptr [esp+0x15C], 0x345EAC56
        W32(c.esp + 0x160u, c.ebx);  // 004E6042 mov [esp+0x160], ebx
        CallAt(c, 0x004608A0, 0x004E604E);  // 004E6049 call 0x004608A0
        c.eax = R32(c.eax);  // 004E604E mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 004E6050 mov [esp+0x30], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E6054 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E6057 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E605F lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E6066 push edx
    c.eax = c.esp + 0xD0u;  // 004E6067 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 004E606E push eax
    Push(c, c.esi);  // 004E606F push esi
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004E6070 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004E6079 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004E6082 movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922620u), 0x004E6091);  // 004E608B call [0x00922620]
    c.ecx = R32(c.esp + 0xD8u);  // 004E6091 mov ecx, [esp+0xD8]
    c.edx = R32(c.esp + 0xDCu);  // 004E6098 mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E609F movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xE0u);  // 004E60A7 mov eax, [esp+0xE0]
    W32(c.esp + 0x1F8u, c.ecx);  // 004E60AE mov [esp+0x1F8], ecx
    c.ecx = c.esp + 0x330u;  // 004E60B5 lea ecx, [esp+0x330]
    W32(c.esp + 0x1FCu, c.edx);  // 004E60BC mov [esp+0x1FC], edx
    Push(c, c.ecx);  // 004E60C3 push ecx
    c.edx = c.esp + 0x64u;  // 004E60C4 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004E60C8 push edx
    Push(c, c.esi);  // 004E60C9 push esi
    W32(c.esp + 0x20Cu, c.eax);  // 004E60CA mov [esp+0x20C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004E60D1 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004E60D7 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004E60DD movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E60E9);  // 004E60E3 call [0x0092261C]
    c.eax = R32(c.esp + 0x6Cu);  // 004E60E9 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 004E60ED mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 004E60F1 mov edx, [esp+0x74]
    Push(c, c.ebp);  // 004E60F5 push ebp
    W32(c.esp + 0x1D8u, c.eax);  // 004E60F6 mov [esp+0x1D8], eax
    c.eax = c.esp + 0x208u;  // 004E60FD lea eax, [esp+0x208]
    Push(c, c.eax);  // 004E6104 push eax
    W32(c.esp + 0x1E0u, c.ecx);  // 004E6105 mov [esp+0x1E0], ecx
    c.ecx = c.esp + 0x1DCu;  // 004E610C lea ecx, [esp+0x1DC]
    Push(c, c.ecx);  // 004E6113 push ecx
    Push(c, 0x54E3B2B6u);  // 004E6114 push 0x54E3B2B6
    Push(c, c.edi);  // 004E6119 push edi
    W32(c.esp + 0x1F0u, c.edx);  // 004E611A mov [esp+0x1F0], edx
    CallAt(c, R32(0x9224C0u), 0x004E6127);  // 004E6121 call [0x009224C0]
    c.ecx = c.esp + 0x158u;  // 004E6127 lea ecx, [esp+0x158]
loc_004E612E:
    c.esp = c.esp + 0x2Cu;  // 004E612E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E6131 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E613D);  // 004E6138 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E613D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E6142 push eax
    Push(c, c.ecx);  // 004E6143 push ecx
    c.eax = c.esp;  // 004E6144 mov eax, esp
    W32(c.eax, c.edi);  // 004E6146 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E6148 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E6151);  // 004E614C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E6151 add esp, 0x08
loc_004E6154:
    Push(c, 0x3D4CCCCDu);  // 004E6154 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004E615E);  // 004E6159 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004E615E add esp, 0x04
    goto loc_004E5010;  // 004E6161 jmp 0x004E5010
}

// BroLvl_tunisia_ScrEnt_GetAnimname_HashScriptString_tag_driver_4E53AC (004E53AC): calls the script interface's 0x170E0 ("tag_driver"), a tail jump to 0x4E504C, the script interface's 0x170E0, a tail jump to 0x4E5080, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, a tail jump to 0x4E5061, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's 0x170E0, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_Wait, a tail jump to 0x4E5010; sets to 1 the byte +0x31C of an object it holds (the level object for a notify) (the same code as BroLvl_tunisia_ScrEnt_GetAnimname_HashScriptString_tag_driver, 0x004DF10C, of TUNISIA)
void BroLvl_tunisia_ScrEnt_GetAnimname_HashScriptString_tag_driver_4E53AC(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    goto loc_004E53AC;
loc_004E5010:
    c.ecx = c.esp + 0x324u;  // 004E5010 lea ecx, [esp+0x324]
    Push(c, 0x7F5C28u);  // 004E5017 push 0x7F5C28
    Push(c, c.ecx);  // 004E501C push ecx
    CallAt(c, 0x0011D7C0, 0x004E5022);  // 004E501D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004E5022 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004E6154;  // 004E5027 jz 0x004E6154
    Push(c, c.esi);  // 004E502D push esi
    CallAt(c, R32(0x922B38u), 0x004E5034);  // 004E502E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5034 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004E503A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E503D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E503F fstp st0
    if (da > db) {  // 004E5041 jbe 0x004E504A
        c.eax = 0x1u;  // 004E5043 mov eax, 0x01
        goto loc_004E504C;  // 004E5048 jmp 0x004E504C
    }
    c.eax = 0u;  // 004E504A xor eax, eax
loc_004E504C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E504C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E5057 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E53B0;  // 004E505B jnp 0x004E53B0
loc_004E5061:
    Push(c, c.esi);  // 004E5061 push esi
    CallAt(c, R32(0x922B38u), 0x004E5068);  // 004E5062 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5068 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004E506E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E5071 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E5073 fstp st0
    if (da > db) {  // 004E5075 jbe 0x004E507E
        c.eax = 0x1u;  // 004E5077 mov eax, 0x01
        goto loc_004E5080;  // 004E507C jmp 0x004E5080
    }
    c.eax = 0u;  // 004E507E xor eax, eax
loc_004E5080:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E5080 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E508B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x320u;  // 004E508F lea ecx, [esp+0x320]
    if (EvenParity(ua & ub)) {  // 004E5096 jnp 0x004E5240
        c.edx = c.esp + 0x140u;  // 004E509C lea edx, [esp+0x140]
        Push(c, c.edx);  // 004E50A3 push edx
        CallAt(c, 0x0011A170, 0x004E50A9);  // 004E50A4 call 0x0011A170
        Push(c, c.eax);  // 004E50A9 push eax
        c.eax = c.esp + 0x298u;  // 004E50AA lea eax, [esp+0x298]
        Push(c, c.eax);  // 004E50B1 push eax
        W8(c.esp + 0x31Cu, uint8_t(0x1u));  // 004E50B2 mov byte ptr [esp+0x31C], 0x01
        W32(c.esp + 0x18u, 0x3453EC23u);  // 004E50BA mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x004E50C7);  // 004E50C2 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004E50C7 mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004E50CD add esp, 0x08
        Push(c, c.eax);  // 004E50D0 push eax
        c.ecx = c.ecx + 0x19Cu;  // 004E50D1 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x004E50DC);  // 004E50D7 call 0x004641E0
        c.ecx = c.esp + 0x10u;  // 004E50DC lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004E50E0 push ecx
        c.ebp = c.eax;  // 004E50E1 mov ebp, eax
        c.edx = c.esp + 0x38u;  // 004E50E3 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004E50E7 push edx
        c.ecx = c.ebp;  // 004E50E8 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x004E50EF);  // 004E50EA call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 004E50EF mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x34u);  // 004E50F2 mov eax, [esp+0x34]
        if (c.eax == c.ecx) {  // 004E50F8 jnz 0x004E5129
            c.eax = c.esp + 0x184u;  // 004E50FA lea eax, [esp+0x184]
            Push(c, c.eax);  // 004E5101 push eax
            c.ecx = c.esp + 0x308u;  // 004E5102 lea ecx, [esp+0x308]
            Push(c, c.ecx);  // 004E5109 push ecx
            c.ecx = c.ebp;  // 004E510A mov ecx, ebp
            W32(c.esp + 0x18Cu, 0x3453EC23u);  // 004E510C mov dword ptr [esp+0x18C], 0x3453EC23
            W32(c.esp + 0x190u, c.ebx);  // 004E5117 mov [esp+0x190], ebx
            CallAt(c, 0x004608A0, 0x004E5123);  // 004E511E call 0x004608A0
            c.eax = R32(c.eax);  // 004E5123 mov eax, [eax]
            W32(c.esp + 0x34u, c.eax);  // 004E5125 mov [esp+0x34], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 004E5129 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 004E512C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x324u;  // 004E5134 lea edx, [esp+0x324]
        Push(c, c.edx);  // 004E513B push edx
        c.eax = c.esp + 0x118u;  // 004E513C lea eax, [esp+0x118]
        Push(c, c.eax);  // 004E5143 push eax
        Push(c, c.esi);  // 004E5144 push esi
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 004E5145 movss [esp+0x120], xmm0
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 004E514E movss [esp+0x124], xmm0
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 004E5157 movss [esp+0x128], xmm0
        CallAt(c, R32(0x922620u), 0x004E5166);  // 004E5160 call [0x00922620]
        c.ecx = R32(c.esp + 0x120u);  // 004E5166 mov ecx, [esp+0x120]
        c.edx = R32(c.esp + 0x124u);  // 004E516D mov edx, [esp+0x124]
        LoadSS(c, 0, R32(0x922EB8u));  // 004E5174 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x128u);  // 004E517C mov eax, [esp+0x128]
        W32(c.esp + 0x288u, c.ecx);  // 004E5183 mov [esp+0x288], ecx
        c.ecx = c.esp + 0x330u;  // 004E518A lea ecx, [esp+0x330]
        W32(c.esp + 0x28Cu, c.edx);  // 004E5191 mov [esp+0x28C], edx
        Push(c, c.ecx);  // 004E5198 push ecx
        c.edx = c.esp + 0x7Cu;  // 004E5199 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 004E519D push edx
        Push(c, c.esi);  // 004E519E push esi
        W32(c.esp + 0x29Cu, c.eax);  // 004E519F mov [esp+0x29C], eax
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004E51A6 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004E51AF movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004E51B8 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x004E51C7);  // 004E51C1 call [0x0092261C]
        c.eax = R32(c.esp + 0x84u);  // 004E51C7 mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 004E51CE mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 004E51D5 mov edx, [esp+0x8C]
        Push(c, c.ebp);  // 004E51DC push ebp
        W32(c.esp + 0x1F0u, c.eax);  // 004E51DD mov [esp+0x1F0], eax
        c.eax = c.esp + 0x298u;  // 004E51E4 lea eax, [esp+0x298]
        Push(c, c.eax);  // 004E51EB push eax
        W32(c.esp + 0x1F8u, c.ecx);  // 004E51EC mov [esp+0x1F8], ecx
        c.ecx = c.esp + 0x1F4u;  // 004E51F3 lea ecx, [esp+0x1F4]
        Push(c, c.ecx);  // 004E51FA push ecx
        Push(c, 0x54E3B2B6u);  // 004E51FB push 0x54E3B2B6
        Push(c, c.edi);  // 004E5200 push edi
        W32(c.esp + 0x208u, c.edx);  // 004E5201 mov [esp+0x208], edx
        CallAt(c, R32(0x9224C0u), 0x004E520E);  // 004E5208 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 004E520E add esp, 0x2C
        c.ecx = c.esp + 0x140u;  // 004E5211 lea ecx, [esp+0x140]
        W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5218 mov byte ptr [esp+0x314], bl
        CallAt(c, 0x0011D640, 0x004E5224);  // 004E521F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 004E5224 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004E5229 push eax
        Push(c, c.ecx);  // 004E522A push ecx
        c.eax = c.esp;  // 004E522B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004E522D mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004E5231 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004E5238);  // 004E5233 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004E5238 add esp, 0x08
        goto loc_004E5061;  // 004E523B jmp 0x004E5061
    }
    c.edx = c.esp + 0x148u;  // 004E5240 lea edx, [esp+0x148]
    Push(c, c.edx);  // 004E5247 push edx
    CallAt(c, 0x0011A170, 0x004E524D);  // 004E5248 call 0x0011A170
    Push(c, c.eax);  // 004E524D push eax
    c.eax = c.esp + 0x2B4u;  // 004E524E lea eax, [esp+0x2B4]
    Push(c, c.eax);  // 004E5255 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x2u));  // 004E5256 mov byte ptr [esp+0x31C], 0x02
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 004E525E mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x004E526B);  // 004E5266 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E526B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5271 add esp, 0x08
    Push(c, c.eax);  // 004E5274 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5275 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5280);  // 004E527B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5280 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5284 push ecx
    c.ebp = c.eax;  // 004E5285 mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 004E5287 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004E528B push edx
    c.ecx = c.ebp;  // 004E528C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5293);  // 004E528E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5293 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 004E5296 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 004E529C jnz 0x004E52CD
        c.eax = c.esp + 0x174u;  // 004E529E lea eax, [esp+0x174]
        Push(c, c.eax);  // 004E52A5 push eax
        c.ecx = c.esp + 0x2D8u;  // 004E52A6 lea ecx, [esp+0x2D8]
        Push(c, c.ecx);  // 004E52AD push ecx
        c.ecx = c.ebp;  // 004E52AE mov ecx, ebp
        W32(c.esp + 0x17Cu, 0x8BD5B2F2u);  // 004E52B0 mov dword ptr [esp+0x17C], 0x8BD5B2F2
        W32(c.esp + 0x180u, c.ebx);  // 004E52BB mov [esp+0x180], ebx
        CallAt(c, 0x004608A0, 0x004E52C7);  // 004E52C2 call 0x004608A0
        c.eax = R32(c.eax);  // 004E52C7 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 004E52C9 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E52CD mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E52D0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E52D8 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E52DF push edx
    c.eax = c.esp + 0x40u;  // 004E52E0 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004E52E4 push eax
    Push(c, c.esi);  // 004E52E5 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004E52E6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004E52EC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004E52F2 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004E52FE);  // 004E52F8 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 004E52FE mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004E5302 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5306 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 004E530E mov eax, [esp+0x50]
    W32(c.esp + 0x240u, c.ecx);  // 004E5312 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x330u;  // 004E5319 lea ecx, [esp+0x330]
    W32(c.esp + 0x244u, c.edx);  // 004E5320 mov [esp+0x244], edx
    Push(c, c.ecx);  // 004E5327 push ecx
    c.edx = c.esp + 0x94u;  // 004E5328 lea edx, [esp+0x94]
    Push(c, c.edx);  // 004E532F push edx
    Push(c, c.esi);  // 004E5330 push esi
    W32(c.esp + 0x254u, c.eax);  // 004E5331 mov [esp+0x254], eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004E5338 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004E5341 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004E534A movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5359);  // 004E5353 call [0x0092261C]
    c.eax = R32(c.esp + 0x9Cu);  // 004E5359 mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0xA0u);  // 004E5360 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004E5367 mov edx, [esp+0xA4]
    Push(c, c.ebp);  // 004E536E push ebp
    W32(c.esp + 0x1C0u, c.eax);  // 004E536F mov [esp+0x1C0], eax
    c.eax = c.esp + 0x250u;  // 004E5376 lea eax, [esp+0x250]
    Push(c, c.eax);  // 004E537D push eax
    W32(c.esp + 0x1C8u, c.ecx);  // 004E537E mov [esp+0x1C8], ecx
    c.ecx = c.esp + 0x1C4u;  // 004E5385 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 004E538C push ecx
    Push(c, 0x54E3B2B6u);  // 004E538D push 0x54E3B2B6
    Push(c, c.edi);  // 004E5392 push edi
    W32(c.esp + 0x1D8u, c.edx);  // 004E5393 mov [esp+0x1D8], edx
    CallAt(c, R32(0x9224C0u), 0x004E53A0);  // 004E539A call [0x009224C0]
    c.ecx = c.esp + 0x174u;  // 004E53A0 lea ecx, [esp+0x174]
    goto loc_004E612E;  // 004E53A7 jmp 0x004E612E
loc_004E53AC:
    c.esp = c.esp;  // 004E53AC lea esp, [esp]
loc_004E53B0:
    Push(c, c.esi);  // 004E53B0 push esi
    CallAt(c, R32(0x922B38u), 0x004E53B7);  // 004E53B1 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E53B7 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E53BD fxch st1
    c.esp = c.esp + 0x4u;  // 004E53BF add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E53C2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E53C4 fstp st0
    if (da > db) {  // 004E53C6 jbe 0x004E53CF
        c.eax = 0x1u;  // 004E53C8 mov eax, 0x01
        goto loc_004E53D1;  // 004E53CD jmp 0x004E53D1
    }
    c.eax = 0u;  // 004E53CF xor eax, eax
loc_004E53D1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E53D1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E53DC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E5FC0;  // 004E53E0 jnp 0x004E5FC0
    Push(c, c.ecx);  // 004E53E6 push ecx
    c.eax = c.esp;  // 004E53E7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E53E9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E53ED mov [eax], esi
    CallAt(c, 0x00129400, 0x004E53F4);  // 004E53EF call 0x00129400
    c.ecx = R32(c.eax);  // 004E53F4 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E53F6 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004E58EF;  // 004E53FF jnz 0x004E58EF
    c.edx = c.esp + 0x150u;  // 004E5405 lea edx, [esp+0x150]
    Push(c, c.edx);  // 004E540C push edx
    c.ecx = c.esp + 0x324u;  // 004E540D lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5419);  // 004E5414 call 0x0011A170
    Push(c, c.eax);  // 004E5419 push eax
    c.eax = c.esp + 0x2A4u;  // 004E541A lea eax, [esp+0x2A4]
    Push(c, c.eax);  // 004E5421 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x3u));  // 004E5422 mov byte ptr [esp+0x31C], 0x03
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 004E542A mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x004E5437);  // 004E5432 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5437 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E543D add esp, 0x08
    Push(c, c.eax);  // 004E5440 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5441 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E544C);  // 004E5447 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E544C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5450 push ecx
    c.ebp = c.eax;  // 004E5451 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 004E5453 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004E5457 push edx
    c.ecx = c.ebp;  // 004E5458 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E545F);  // 004E545A call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E545F mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 004E5462 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 004E5468 jnz 0x004E5499
        c.eax = c.esp + 0x194u;  // 004E546A lea eax, [esp+0x194]
        Push(c, c.eax);  // 004E5471 push eax
        c.ecx = c.esp + 0x2E8u;  // 004E5472 lea ecx, [esp+0x2E8]
        Push(c, c.ecx);  // 004E5479 push ecx
        c.ecx = c.ebp;  // 004E547A mov ecx, ebp
        W32(c.esp + 0x19Cu, 0x95F5DF60u);  // 004E547C mov dword ptr [esp+0x19C], 0x95F5DF60
        W32(c.esp + 0x1A0u, c.ebx);  // 004E5487 mov [esp+0x1A0], ebx
        CallAt(c, 0x004608A0, 0x004E5493);  // 004E548E call 0x004608A0
        c.eax = R32(c.eax);  // 004E5493 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 004E5495 mov [esp+0x1C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5499 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E549C movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E54A4 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E54AB push edx
    c.eax = c.esp + 0x100u;  // 004E54AC lea eax, [esp+0x100]
    Push(c, c.eax);  // 004E54B3 push eax
    Push(c, c.esi);  // 004E54B4 push esi
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004E54B5 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004E54BE movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004E54C7 movss [esp+0x110], xmm0
    CallAt(c, R32(0x922620u), 0x004E54D6);  // 004E54D0 call [0x00922620]
    c.ecx = R32(c.esp + 0x108u);  // 004E54D6 mov ecx, [esp+0x108]
    c.edx = R32(c.esp + 0x10Cu);  // 004E54DD mov edx, [esp+0x10C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E54E4 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x110u);  // 004E54EC mov eax, [esp+0x110]
    W32(c.esp + 0x270u, c.ecx);  // 004E54F3 mov [esp+0x270], ecx
    c.ecx = c.esp + 0x330u;  // 004E54FA lea ecx, [esp+0x330]
    W32(c.esp + 0x274u, c.edx);  // 004E5501 mov [esp+0x274], edx
    Push(c, c.ecx);  // 004E5508 push ecx
    c.edx = c.esp + 0xACu;  // 004E5509 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004E5510 push edx
    Push(c, c.esi);  // 004E5511 push esi
    W32(c.esp + 0x284u, c.eax);  // 004E5512 mov [esp+0x284], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004E5519 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004E5522 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004E552B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E553A);  // 004E5534 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 004E553A mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 004E5541 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 004E5548 mov edx, [esp+0xBC]
    Push(c, c.ebp);  // 004E554F push ebp
    W32(c.esp + 0x220u, c.eax);  // 004E5550 mov [esp+0x220], eax
    c.eax = c.esp + 0x280u;  // 004E5557 lea eax, [esp+0x280]
    Push(c, c.eax);  // 004E555E push eax
    W32(c.esp + 0x228u, c.ecx);  // 004E555F mov [esp+0x228], ecx
    c.ecx = c.esp + 0x224u;  // 004E5566 lea ecx, [esp+0x224]
    Push(c, c.ecx);  // 004E556D push ecx
    Push(c, 0x54E3B2B6u);  // 004E556E push 0x54E3B2B6
    Push(c, c.edi);  // 004E5573 push edi
    W32(c.esp + 0x238u, c.edx);  // 004E5574 mov [esp+0x238], edx
    CallAt(c, R32(0x9224C0u), 0x004E5581);  // 004E557B call [0x009224C0]
    c.ecx = c.esp + 0x17Cu;  // 004E5581 lea ecx, [esp+0x17C]
loc_004E5588:
    c.esp = c.esp + 0x2Cu;  // 004E5588 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E558B mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5597);  // 004E5592 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5597 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E559C push eax
    Push(c, c.ecx);  // 004E559D push ecx
    c.eax = c.esp;  // 004E559E mov eax, esp
    W32(c.eax, c.edi);  // 004E55A0 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E55A2 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E55AB);  // 004E55A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E55AB add esp, 0x08
    Push(c, c.ecx);  // 004E55AE push ecx
    c.eax = c.esp;  // 004E55AF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E55B1 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E55B5 mov [eax], esi
    CallAt(c, 0x00129400, 0x004E55BC);  // 004E55B7 call 0x00129400
    c.ecx = R32(c.eax);  // 004E55BC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E55BE add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004E578B;  // 004E55C7 jnz 0x004E578B
    Push(c, c.esi);  // 004E55CD push esi
    CallAt(c, R32(0x922B38u), 0x004E55D4);  // 004E55CE call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E55D4 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E55DA fxch st1
    c.esp = c.esp + 0x4u;  // 004E55DC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E55DF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E55E1 fstp st0
    if (da > db) {  // 004E55E3 jbe 0x004E55EC
        c.eax = 0x1u;  // 004E55E5 mov eax, 0x01
        goto loc_004E55EE;  // 004E55EA jmp 0x004E55EE
    }
    c.eax = 0u;  // 004E55EC xor eax, eax
loc_004E55EE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E55EE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E55F9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E578B;  // 004E55FD jnp 0x004E578B
    c.edx = c.esp + 0x134u;  // 004E5603 lea edx, [esp+0x134]
    Push(c, c.edx);  // 004E560A push edx
    c.ecx = c.esp + 0x324u;  // 004E560B lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5617);  // 004E5612 call 0x0011A170
    Push(c, c.eax);  // 004E5617 push eax
    c.eax = c.esp + 0x2ACu;  // 004E5618 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 004E561F push eax
    W8(c.esp + 0x31Cu, uint8_t(0x4u));  // 004E5620 mov byte ptr [esp+0x31C], 0x04
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 004E5628 mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x004E5635);  // 004E5630 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5635 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E563B add esp, 0x08
    Push(c, c.eax);  // 004E563E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E563F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E564A);  // 004E5645 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E564A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E564E push ecx
    c.ebp = c.eax;  // 004E564F mov ebp, eax
    c.edx = c.esp + 0x30u;  // 004E5651 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E5655 push edx
    c.ecx = c.ebp;  // 004E5656 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E565D);  // 004E5658 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E565D mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004E5660 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 004E5666 jnz 0x004E5697
        c.eax = c.esp + 0x15Cu;  // 004E5668 lea eax, [esp+0x15C]
        Push(c, c.eax);  // 004E566F push eax
        c.ecx = c.esp + 0x2F8u;  // 004E5670 lea ecx, [esp+0x2F8]
        Push(c, c.ecx);  // 004E5677 push ecx
        c.ecx = c.ebp;  // 004E5678 mov ecx, ebp
        W32(c.esp + 0x164u, 0x8BA57D74u);  // 004E567A mov dword ptr [esp+0x164], 0x8BA57D74
        W32(c.esp + 0x168u, c.ebx);  // 004E5685 mov [esp+0x168], ebx
        CallAt(c, 0x004608A0, 0x004E5691);  // 004E568C call 0x004608A0
        c.eax = R32(c.eax);  // 004E5691 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 004E5693 mov [esp+0x2C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5697 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E569A movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E56A2 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E56A9 push edx
    c.eax = c.esp + 0xE8u;  // 004E56AA lea eax, [esp+0xE8]
    Push(c, c.eax);  // 004E56B1 push eax
    Push(c, c.esi);  // 004E56B2 push esi
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004E56B3 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 004E56BC movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004E56C5 movss [esp+0xF8], xmm0
    CallAt(c, R32(0x922620u), 0x004E56D4);  // 004E56CE call [0x00922620]
    c.ecx = R32(c.esp + 0xF0u);  // 004E56D4 mov ecx, [esp+0xF0]
    c.edx = R32(c.esp + 0xF4u);  // 004E56DB mov edx, [esp+0xF4]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E56E2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF8u);  // 004E56EA mov eax, [esp+0xF8]
    W32(c.esp + 0x258u, c.ecx);  // 004E56F1 mov [esp+0x258], ecx
    c.ecx = c.esp + 0x330u;  // 004E56F8 lea ecx, [esp+0x330]
    W32(c.esp + 0x25Cu, c.edx);  // 004E56FF mov [esp+0x25C], edx
    Push(c, c.ecx);  // 004E5706 push ecx
    c.edx = c.esp + 0xC4u;  // 004E5707 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 004E570E push edx
    Push(c, c.esi);  // 004E570F push esi
    W32(c.esp + 0x26Cu, c.eax);  // 004E5710 mov [esp+0x26C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004E5717 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004E5720 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004E5729 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5738);  // 004E5732 call [0x0092261C]
    c.eax = R32(c.esp + 0xCCu);  // 004E5738 mov eax, [esp+0xCC]
    c.ecx = R32(c.esp + 0xD0u);  // 004E573F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 004E5746 mov edx, [esp+0xD4]
    Push(c, c.ebp);  // 004E574D push ebp
    W32(c.esp + 0x238u, c.eax);  // 004E574E mov [esp+0x238], eax
    c.eax = c.esp + 0x268u;  // 004E5755 lea eax, [esp+0x268]
    Push(c, c.eax);  // 004E575C push eax
    W32(c.esp + 0x240u, c.ecx);  // 004E575D mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 004E5764 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 004E576B push ecx
    Push(c, 0x54E3B2B6u);  // 004E576C push 0x54E3B2B6
    Push(c, c.edi);  // 004E5771 push edi
    W32(c.esp + 0x250u, c.edx);  // 004E5772 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x004E577F);  // 004E5779 call [0x009224C0]
    c.ecx = c.esp + 0x160u;  // 004E577F lea ecx, [esp+0x160]
    goto loc_004E5588;  // 004E5786 jmp 0x004E5588
loc_004E578B:
    c.edx = c.esp + 0x144u;  // 004E578B lea edx, [esp+0x144]
    Push(c, c.edx);  // 004E5792 push edx
    c.ecx = c.esp + 0x324u;  // 004E5793 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E579F);  // 004E579A call 0x0011A170
    Push(c, c.eax);  // 004E579F push eax
    c.eax = c.esp + 0x2BCu;  // 004E57A0 lea eax, [esp+0x2BC]
    Push(c, c.eax);  // 004E57A7 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x5u));  // 004E57A8 mov byte ptr [esp+0x31C], 0x05
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004E57B0 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x004E57BD);  // 004E57B8 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E57BD mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E57C3 add esp, 0x08
    Push(c, c.eax);  // 004E57C6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E57C7 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E57D2);  // 004E57CD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E57D2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E57D6 push ecx
    c.ebp = c.eax;  // 004E57D7 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 004E57D9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004E57DD push edx
    c.ecx = c.ebp;  // 004E57DE mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E57E5);  // 004E57E0 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E57E5 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004E57E8 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 004E57EE jnz 0x004E581F
        c.eax = c.esp + 0x16Cu;  // 004E57F0 lea eax, [esp+0x16C]
        Push(c, c.eax);  // 004E57F7 push eax
        c.ecx = c.esp + 0x2C0u;  // 004E57F8 lea ecx, [esp+0x2C0]
        Push(c, c.ecx);  // 004E57FF push ecx
        c.ecx = c.ebp;  // 004E5800 mov ecx, ebp
        W32(c.esp + 0x174u, 0xBEBBF706u);  // 004E5802 mov dword ptr [esp+0x174], 0xBEBBF706
        W32(c.esp + 0x178u, c.ebx);  // 004E580D mov [esp+0x178], ebx
        CallAt(c, 0x004608A0, 0x004E5819);  // 004E5814 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5819 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 004E581B mov [esp+0x24], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E581F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5822 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E582A lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5831 push edx
    c.eax = c.esp + 0x4Cu;  // 004E5832 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004E5836 push eax
    Push(c, c.esi);  // 004E5837 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004E5838 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004E583E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004E5844 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x004E5850);  // 004E584A call [0x00922620]
    c.ecx = R32(c.esp + 0x54u);  // 004E5850 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004E5854 mov edx, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5858 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 004E5860 mov eax, [esp+0x5C]
    W32(c.esp + 0x1BCu, c.ecx);  // 004E5864 mov [esp+0x1BC], ecx
    c.ecx = c.esp + 0x330u;  // 004E586B lea ecx, [esp+0x330]
    W32(c.esp + 0x1C0u, c.edx);  // 004E5872 mov [esp+0x1C0], edx
    Push(c, c.ecx);  // 004E5879 push ecx
    c.edx = c.esp + 0x70u;  // 004E587A lea edx, [esp+0x70]
    Push(c, c.edx);  // 004E587E push edx
    Push(c, c.esi);  // 004E587F push esi
    W32(c.esp + 0x1D0u, c.eax);  // 004E5880 mov [esp+0x1D0], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004E5887 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004E588D movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004E5893 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E58A2);  // 004E589C call [0x0092261C]
    c.eax = R32(c.esp + 0x78u);  // 004E58A2 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004E58A6 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 004E58AA mov edx, [esp+0x80]
    Push(c, c.ebp);  // 004E58B1 push ebp
    W32(c.esp + 0x1E4u, c.eax);  // 004E58B2 mov [esp+0x1E4], eax
    c.eax = c.esp + 0x1CCu;  // 004E58B9 lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 004E58C0 push eax
    W32(c.esp + 0x1ECu, c.ecx);  // 004E58C1 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x1E8u;  // 004E58C8 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 004E58CF push ecx
    Push(c, 0x54E3B2B6u);  // 004E58D0 push 0x54E3B2B6
    Push(c, c.edi);  // 004E58D5 push edi
    W32(c.esp + 0x1FCu, c.edx);  // 004E58D6 mov [esp+0x1FC], edx
    CallAt(c, R32(0x9224C0u), 0x004E58E3);  // 004E58DD call [0x009224C0]
    c.ecx = c.esp + 0x170u;  // 004E58E3 lea ecx, [esp+0x170]
    goto loc_004E5E14;  // 004E58EA jmp 0x004E5E14
loc_004E58EF:
    Push(c, c.ecx);  // 004E58EF push ecx
    c.eax = c.esp;  // 004E58F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E58F2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E58F6 mov [eax], esi
    CallAt(c, 0x00129400, 0x004E58FD);  // 004E58F8 call 0x00129400
    c.ecx = R32(c.eax);  // 004E58FD mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E58FF add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.esp + 0x320u;  // 004E5908 lea ecx, [esp+0x320]
    if (ua != ub) goto loc_004E5E3F;  // 004E590F jnz 0x004E5E3F
    c.edx = c.esp + 0x13Cu;  // 004E5915 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 004E591C push edx
    CallAt(c, 0x0011A170, 0x004E5922);  // 004E591D call 0x0011A170
    Push(c, c.eax);  // 004E5922 push eax
    c.eax = c.esp + 0x2A0u;  // 004E5923 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 004E592A push eax
    W8(c.esp + 0x31Cu, uint8_t(0x6u));  // 004E592B mov byte ptr [esp+0x31C], 0x06
    W32(c.esp + 0x18u, 0x95F5A760u);  // 004E5933 mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x004E5940);  // 004E593B call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5940 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5946 add esp, 0x08
    Push(c, c.eax);  // 004E5949 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E594A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5955);  // 004E5950 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5955 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5959 push ecx
    c.ebp = c.eax;  // 004E595A mov ebp, eax
    c.edx = c.esp + 0x18u;  // 004E595C lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E5960 push edx
    c.ecx = c.ebp;  // 004E5961 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5968);  // 004E5963 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5968 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004E596B mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004E5971 jnz 0x004E59A2
        c.eax = c.esp + 0x17Cu;  // 004E5973 lea eax, [esp+0x17C]
        Push(c, c.eax);  // 004E597A push eax
        c.ecx = c.esp + 0x2D0u;  // 004E597B lea ecx, [esp+0x2D0]
        Push(c, c.ecx);  // 004E5982 push ecx
        c.ecx = c.ebp;  // 004E5983 mov ecx, ebp
        W32(c.esp + 0x184u, 0x95F5A760u);  // 004E5985 mov dword ptr [esp+0x184], 0x95F5A760
        W32(c.esp + 0x188u, c.ebx);  // 004E5990 mov [esp+0x188], ebx
        CallAt(c, 0x004608A0, 0x004E599C);  // 004E5997 call 0x004608A0
        c.eax = R32(c.eax);  // 004E599C mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004E599E mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E59A2 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E59A5 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E59AD lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E59B4 push edx
    c.eax = c.esp + 0x7Cu;  // 004E59B5 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004E59B9 push eax
    Push(c, c.esi);  // 004E59BA push esi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004E59BB movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004E59C4 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004E59CD movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922620u), 0x004E59DC);  // 004E59D6 call [0x00922620]
    c.ecx = R32(c.esp + 0x84u);  // 004E59DC mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 004E59E3 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E59EA movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x8Cu);  // 004E59F2 mov eax, [esp+0x8C]
    W32(c.esp + 0x1ECu, c.ecx);  // 004E59F9 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x330u;  // 004E5A00 lea ecx, [esp+0x330]
    W32(c.esp + 0x1F0u, c.edx);  // 004E5A07 mov [esp+0x1F0], edx
    Push(c, c.ecx);  // 004E5A0E push ecx
    c.edx = c.esp + 0xA0u;  // 004E5A0F lea edx, [esp+0xA0]
    Push(c, c.edx);  // 004E5A16 push edx
    Push(c, c.esi);  // 004E5A17 push esi
    W32(c.esp + 0x200u, c.eax);  // 004E5A18 mov [esp+0x200], eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004E5A1F movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004E5A28 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004E5A31 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5A40);  // 004E5A3A call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 004E5A40 mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 004E5A47 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 004E5A4E mov edx, [esp+0xB0]
    Push(c, c.ebp);  // 004E5A55 push ebp
    W32(c.esp + 0x214u, c.eax);  // 004E5A56 mov [esp+0x214], eax
    c.eax = c.esp + 0x1FCu;  // 004E5A5D lea eax, [esp+0x1FC]
    Push(c, c.eax);  // 004E5A64 push eax
    W32(c.esp + 0x21Cu, c.ecx);  // 004E5A65 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x218u;  // 004E5A6C lea ecx, [esp+0x218]
    Push(c, c.ecx);  // 004E5A73 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5A74 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5A79 push edi
    W32(c.esp + 0x22Cu, c.edx);  // 004E5A7A mov [esp+0x22C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5A87);  // 004E5A81 call [0x009224C0]
    c.ecx = c.esp + 0x168u;  // 004E5A87 lea ecx, [esp+0x168]
loc_004E5A8E:
    c.esp = c.esp + 0x2Cu;  // 004E5A8E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5A91 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5A9D);  // 004E5A98 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5A9D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E5AA2 push eax
    Push(c, c.ecx);  // 004E5AA3 push ecx
    c.eax = c.esp;  // 004E5AA4 mov eax, esp
    W32(c.eax, c.edi);  // 004E5AA6 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E5AA8 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E5AB1);  // 004E5AAC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E5AB1 add esp, 0x08
    Push(c, c.ecx);  // 004E5AB4 push ecx
    c.eax = c.esp;  // 004E5AB5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E5AB7 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E5ABB mov [eax], esi
    CallAt(c, 0x00129400, 0x004E5AC2);  // 004E5ABD call 0x00129400
    c.ecx = R32(c.eax);  // 004E5AC2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E5AC4 add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_004E5C91;  // 004E5ACD jnz 0x004E5C91
    Push(c, c.esi);  // 004E5AD3 push esi
    CallAt(c, R32(0x922B38u), 0x004E5ADA);  // 004E5AD4 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5ADA fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E5AE0 fxch st1
    c.esp = c.esp + 0x4u;  // 004E5AE2 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E5AE5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E5AE7 fstp st0
    if (da > db) {  // 004E5AE9 jbe 0x004E5AF2
        c.eax = 0x1u;  // 004E5AEB mov eax, 0x01
        goto loc_004E5AF4;  // 004E5AF0 jmp 0x004E5AF4
    }
    c.eax = 0u;  // 004E5AF2 xor eax, eax
loc_004E5AF4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E5AF4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E5AFF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E5C91;  // 004E5B03 jnp 0x004E5C91
    c.edx = c.esp + 0x14Cu;  // 004E5B09 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 004E5B10 push edx
    c.ecx = c.esp + 0x324u;  // 004E5B11 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5B1D);  // 004E5B18 call 0x0011A170
    Push(c, c.eax);  // 004E5B1D push eax
    c.eax = c.esp + 0x2B0u;  // 004E5B1E lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 004E5B25 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x7u));  // 004E5B26 mov byte ptr [esp+0x31C], 0x07
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 004E5B2E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x004E5B3B);  // 004E5B36 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5B3B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5B41 add esp, 0x08
    Push(c, c.eax);  // 004E5B44 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5B45 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5B50);  // 004E5B4B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5B50 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5B54 push ecx
    c.ebp = c.eax;  // 004E5B55 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 004E5B57 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E5B5B push edx
    c.ecx = c.ebp;  // 004E5B5C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5B63);  // 004E5B5E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5B63 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 004E5B66 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 004E5B6C jnz 0x004E5B9D
        c.eax = c.esp + 0x18Cu;  // 004E5B6E lea eax, [esp+0x18C]
        Push(c, c.eax);  // 004E5B75 push eax
        c.ecx = c.esp + 0x2F0u;  // 004E5B76 lea ecx, [esp+0x2F0]
        Push(c, c.ecx);  // 004E5B7D push ecx
        c.ecx = c.ebp;  // 004E5B7E mov ecx, ebp
        W32(c.esp + 0x194u, 0x8BA57D6Au);  // 004E5B80 mov dword ptr [esp+0x194], 0x8BA57D6A
        W32(c.esp + 0x198u, c.ebx);  // 004E5B8B mov [esp+0x198], ebx
        CallAt(c, 0x004608A0, 0x004E5B97);  // 004E5B92 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5B97 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 004E5B99 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5B9D mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5BA0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5BA8 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5BAF push edx
    c.eax = c.esp + 0xACu;  // 004E5BB0 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 004E5BB7 push eax
    Push(c, c.esi);  // 004E5BB8 push esi
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004E5BB9 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004E5BC2 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004E5BCB movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922620u), 0x004E5BDA);  // 004E5BD4 call [0x00922620]
    c.ecx = R32(c.esp + 0xB4u);  // 004E5BDA mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 004E5BE1 mov edx, [esp+0xB8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5BE8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xBCu);  // 004E5BF0 mov eax, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.ecx);  // 004E5BF7 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5BFE lea ecx, [esp+0x330]
    W32(c.esp + 0x220u, c.edx);  // 004E5C05 mov [esp+0x220], edx
    Push(c, c.ecx);  // 004E5C0C push ecx
    c.edx = c.esp + 0xD0u;  // 004E5C0D lea edx, [esp+0xD0]
    Push(c, c.edx);  // 004E5C14 push edx
    Push(c, c.esi);  // 004E5C15 push esi
    W32(c.esp + 0x230u, c.eax);  // 004E5C16 mov [esp+0x230], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004E5C1D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004E5C26 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004E5C2F movss [esp+0xE0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5C3E);  // 004E5C38 call [0x0092261C]
    c.eax = R32(c.esp + 0xD8u);  // 004E5C3E mov eax, [esp+0xD8]
    c.ecx = R32(c.esp + 0xDCu);  // 004E5C45 mov ecx, [esp+0xDC]
    c.edx = R32(c.esp + 0xE0u);  // 004E5C4C mov edx, [esp+0xE0]
    Push(c, c.ebp);  // 004E5C53 push ebp
    W32(c.esp + 0x244u, c.eax);  // 004E5C54 mov [esp+0x244], eax
    c.eax = c.esp + 0x22Cu;  // 004E5C5B lea eax, [esp+0x22C]
    Push(c, c.eax);  // 004E5C62 push eax
    W32(c.esp + 0x24Cu, c.ecx);  // 004E5C63 mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x248u;  // 004E5C6A lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 004E5C71 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5C72 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5C77 push edi
    W32(c.esp + 0x25Cu, c.edx);  // 004E5C78 mov [esp+0x25C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5C85);  // 004E5C7F call [0x009224C0]
    c.ecx = c.esp + 0x178u;  // 004E5C85 lea ecx, [esp+0x178]
    goto loc_004E5A8E;  // 004E5C8C jmp 0x004E5A8E
loc_004E5C91:
    c.edx = c.esp + 0x130u;  // 004E5C91 lea edx, [esp+0x130]
    Push(c, c.edx);  // 004E5C98 push edx
    c.ecx = c.esp + 0x324u;  // 004E5C99 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5CA5);  // 004E5CA0 call 0x0011A170
    Push(c, c.eax);  // 004E5CA5 push eax
    c.eax = c.esp + 0x2A8u;  // 004E5CA6 lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 004E5CAD push eax
    W8(c.esp + 0x31Cu, uint8_t(0x8u));  // 004E5CAE mov byte ptr [esp+0x31C], 0x08
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 004E5CB6 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x004E5CC3);  // 004E5CBE call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5CC3 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5CC9 add esp, 0x08
    Push(c, c.eax);  // 004E5CCC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5CCD add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5CD8);  // 004E5CD3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5CD8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5CDC push ecx
    c.ebp = c.eax;  // 004E5CDD mov ebp, eax
    c.edx = c.esp + 0x24u;  // 004E5CDF lea edx, [esp+0x24]
    Push(c, c.edx);  // 004E5CE3 push edx
    c.ecx = c.ebp;  // 004E5CE4 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5CEB);  // 004E5CE6 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5CEB mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004E5CEE mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 004E5CF4 jnz 0x004E5D25
        c.eax = c.esp + 0x19Cu;  // 004E5CF6 lea eax, [esp+0x19C]
        Push(c, c.eax);  // 004E5CFD push eax
        c.ecx = c.esp + 0x2E0u;  // 004E5CFE lea ecx, [esp+0x2E0]
        Push(c, c.ecx);  // 004E5D05 push ecx
        c.ecx = c.ebp;  // 004E5D06 mov ecx, ebp
        W32(c.esp + 0x1A4u, 0xBEB4F706u);  // 004E5D08 mov dword ptr [esp+0x1A4], 0xBEB4F706
        W32(c.esp + 0x1A8u, c.ebx);  // 004E5D13 mov [esp+0x1A8], ebx
        CallAt(c, 0x004608A0, 0x004E5D1F);  // 004E5D1A call 0x004608A0
        c.eax = R32(c.eax);  // 004E5D1F mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 004E5D21 mov [esp+0x20], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5D25 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5D28 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5D30 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5D37 push edx
    c.eax = c.esp + 0xDCu;  // 004E5D38 lea eax, [esp+0xDC]
    Push(c, c.eax);  // 004E5D3F push eax
    Push(c, c.esi);  // 004E5D40 push esi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 004E5D41 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004E5D4A movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004E5D53 movss [esp+0xEC], xmm0
    CallAt(c, R32(0x922620u), 0x004E5D62);  // 004E5D5C call [0x00922620]
    c.ecx = R32(c.esp + 0xE4u);  // 004E5D62 mov ecx, [esp+0xE4]
    c.edx = R32(c.esp + 0xE8u);  // 004E5D69 mov edx, [esp+0xE8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5D70 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xECu);  // 004E5D78 mov eax, [esp+0xEC]
    W32(c.esp + 0x24Cu, c.ecx);  // 004E5D7F mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5D86 lea ecx, [esp+0x330]
    W32(c.esp + 0x250u, c.edx);  // 004E5D8D mov [esp+0x250], edx
    Push(c, c.ecx);  // 004E5D94 push ecx
    c.edx = c.esp + 0x100u;  // 004E5D95 lea edx, [esp+0x100]
    Push(c, c.edx);  // 004E5D9C push edx
    Push(c, c.esi);  // 004E5D9D push esi
    W32(c.esp + 0x260u, c.eax);  // 004E5D9E mov [esp+0x260], eax
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004E5DA5 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004E5DAE movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004E5DB7 movss [esp+0x110], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5DC6);  // 004E5DC0 call [0x0092261C]
    c.eax = R32(c.esp + 0x108u);  // 004E5DC6 mov eax, [esp+0x108]
    c.ecx = R32(c.esp + 0x10Cu);  // 004E5DCD mov ecx, [esp+0x10C]
    c.edx = R32(c.esp + 0x110u);  // 004E5DD4 mov edx, [esp+0x110]
    Push(c, c.ebp);  // 004E5DDB push ebp
    W32(c.esp + 0x274u, c.eax);  // 004E5DDC mov [esp+0x274], eax
    c.eax = c.esp + 0x25Cu;  // 004E5DE3 lea eax, [esp+0x25C]
    Push(c, c.eax);  // 004E5DEA push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 004E5DEB mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 004E5DF2 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 004E5DF9 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5DFA push 0x54E3B2B6
    Push(c, c.edi);  // 004E5DFF push edi
    W32(c.esp + 0x28Cu, c.edx);  // 004E5E00 mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5E0D);  // 004E5E07 call [0x009224C0]
    c.ecx = c.esp + 0x15Cu;  // 004E5E0D lea ecx, [esp+0x15C]
loc_004E5E14:
    c.esp = c.esp + 0x2Cu;  // 004E5E14 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5E17 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5E23);  // 004E5E1E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5E23 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E5E28 push eax
    Push(c, c.ecx);  // 004E5E29 push ecx
    c.eax = c.esp;  // 004E5E2A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004E5E2C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004E5E30 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004E5E37);  // 004E5E32 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E5E37 add esp, 0x08
    goto loc_004E53B0;  // 004E5E3A jmp 0x004E53B0
loc_004E5E3F:
    c.edx = c.esp + 0x138u;  // 004E5E3F lea edx, [esp+0x138]
    Push(c, c.edx);  // 004E5E46 push edx
    CallAt(c, 0x0011A170, 0x004E5E4C);  // 004E5E47 call 0x0011A170
    Push(c, c.eax);  // 004E5E4C push eax
    c.eax = c.esp + 0x2B8u;  // 004E5E4D lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 004E5E54 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x9u));  // 004E5E55 mov byte ptr [esp+0x31C], 0x09
    W32(c.esp + 0x18u, 0x8AA69263u);  // 004E5E5D mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x004E5E6A);  // 004E5E65 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5E6A mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5E70 add esp, 0x08
    Push(c, c.eax);  // 004E5E73 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5E74 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5E7F);  // 004E5E7A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5E7F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5E83 push ecx
    c.ebp = c.eax;  // 004E5E84 mov ebp, eax
    c.edx = c.esp + 0x2Cu;  // 004E5E86 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004E5E8A push edx
    c.ecx = c.ebp;  // 004E5E8B mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5E92);  // 004E5E8D call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5E92 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004E5E95 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 004E5E9B jnz 0x004E5ECC
        c.eax = c.esp + 0x164u;  // 004E5E9D lea eax, [esp+0x164]
        Push(c, c.eax);  // 004E5EA4 push eax
        c.ecx = c.esp + 0x300u;  // 004E5EA5 lea ecx, [esp+0x300]
        Push(c, c.ecx);  // 004E5EAC push ecx
        c.ecx = c.ebp;  // 004E5EAD mov ecx, ebp
        W32(c.esp + 0x16Cu, 0x8AA69263u);  // 004E5EAF mov dword ptr [esp+0x16C], 0x8AA69263
        W32(c.esp + 0x170u, c.ebx);  // 004E5EBA mov [esp+0x170], ebx
        CallAt(c, 0x004608A0, 0x004E5EC6);  // 004E5EC1 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5EC6 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 004E5EC8 mov [esp+0x28], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5ECC mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5ECF movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5ED7 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5EDE push edx
    c.eax = c.esp + 0x10Cu;  // 004E5EDF lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004E5EE6 push eax
    Push(c, c.esi);  // 004E5EE7 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 004E5EE8 movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 004E5EF1 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 004E5EFA movss [esp+0x11C], xmm0
    CallAt(c, R32(0x922620u), 0x004E5F09);  // 004E5F03 call [0x00922620]
    c.ecx = R32(c.esp + 0x114u);  // 004E5F09 mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 004E5F10 mov edx, [esp+0x118]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5F17 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x11Cu);  // 004E5F1F mov eax, [esp+0x11C]
    W32(c.esp + 0x27Cu, c.ecx);  // 004E5F26 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5F2D lea ecx, [esp+0x330]
    W32(c.esp + 0x280u, c.edx);  // 004E5F34 mov [esp+0x280], edx
    Push(c, c.ecx);  // 004E5F3B push ecx
    c.edx = c.esp + 0x130u;  // 004E5F3C lea edx, [esp+0x130]
    Push(c, c.edx);  // 004E5F43 push edx
    Push(c, c.esi);  // 004E5F44 push esi
    W32(c.esp + 0x290u, c.eax);  // 004E5F45 mov [esp+0x290], eax
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 004E5F4C movss [esp+0x138], xmm0
    W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 004E5F55 movss [esp+0x13C], xmm0
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 004E5F5E movss [esp+0x140], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5F6D);  // 004E5F67 call [0x0092261C]
    c.eax = R32(c.esp + 0x138u);  // 004E5F6D mov eax, [esp+0x138]
    c.ecx = R32(c.esp + 0x13Cu);  // 004E5F74 mov ecx, [esp+0x13C]
    c.edx = R32(c.esp + 0x140u);  // 004E5F7B mov edx, [esp+0x140]
    Push(c, c.ebp);  // 004E5F82 push ebp
    W32(c.esp + 0x2A4u, c.eax);  // 004E5F83 mov [esp+0x2A4], eax
    c.eax = c.esp + 0x28Cu;  // 004E5F8A lea eax, [esp+0x28C]
    Push(c, c.eax);  // 004E5F91 push eax
    W32(c.esp + 0x2ACu, c.ecx);  // 004E5F92 mov [esp+0x2AC], ecx
    c.ecx = c.esp + 0x2A8u;  // 004E5F99 lea ecx, [esp+0x2A8]
    Push(c, c.ecx);  // 004E5FA0 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5FA1 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5FA6 push edi
    W32(c.esp + 0x2BCu, c.edx);  // 004E5FA7 mov [esp+0x2BC], edx
    CallAt(c, R32(0x9224C0u), 0x004E5FB4);  // 004E5FAE call [0x009224C0]
    c.ecx = c.esp + 0x164u;  // 004E5FB4 lea ecx, [esp+0x164]
    goto loc_004E5E14;  // 004E5FBB jmp 0x004E5E14
loc_004E5FC0:
    c.edx = c.esp + 0x12Cu;  // 004E5FC0 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 004E5FC7 push edx
    c.ecx = c.esp + 0x324u;  // 004E5FC8 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5FD4);  // 004E5FCF call 0x0011A170
    Push(c, c.eax);  // 004E5FD4 push eax
    c.eax = c.esp + 0x29Cu;  // 004E5FD5 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 004E5FDC push eax
    W8(c.esp + 0x31Cu, uint8_t(0xAu));  // 004E5FDD mov byte ptr [esp+0x31C], 0x0A
    W32(c.esp + 0x18u, 0x345EAC56u);  // 004E5FE5 mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x004E5FF2);  // 004E5FED call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5FF2 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5FF8 add esp, 0x08
    Push(c, c.eax);  // 004E5FFB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5FFC add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E6007);  // 004E6002 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E6007 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E600B push ecx
    c.ebp = c.eax;  // 004E600C mov ebp, eax
    c.edx = c.esp + 0x34u;  // 004E600E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004E6012 push edx
    c.ecx = c.ebp;  // 004E6013 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E601A);  // 004E6015 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E601A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 004E601D mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 004E6023 jnz 0x004E6054
        c.eax = c.esp + 0x154u;  // 004E6025 lea eax, [esp+0x154]
        Push(c, c.eax);  // 004E602C push eax
        c.ecx = c.esp + 0x2C8u;  // 004E602D lea ecx, [esp+0x2C8]
        Push(c, c.ecx);  // 004E6034 push ecx
        c.ecx = c.ebp;  // 004E6035 mov ecx, ebp
        W32(c.esp + 0x15Cu, 0x345EAC56u);  // 004E6037 mov dword ptr [esp+0x15C], 0x345EAC56
        W32(c.esp + 0x160u, c.ebx);  // 004E6042 mov [esp+0x160], ebx
        CallAt(c, 0x004608A0, 0x004E604E);  // 004E6049 call 0x004608A0
        c.eax = R32(c.eax);  // 004E604E mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 004E6050 mov [esp+0x30], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E6054 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E6057 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E605F lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E6066 push edx
    c.eax = c.esp + 0xD0u;  // 004E6067 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 004E606E push eax
    Push(c, c.esi);  // 004E606F push esi
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004E6070 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004E6079 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004E6082 movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922620u), 0x004E6091);  // 004E608B call [0x00922620]
    c.ecx = R32(c.esp + 0xD8u);  // 004E6091 mov ecx, [esp+0xD8]
    c.edx = R32(c.esp + 0xDCu);  // 004E6098 mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E609F movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xE0u);  // 004E60A7 mov eax, [esp+0xE0]
    W32(c.esp + 0x1F8u, c.ecx);  // 004E60AE mov [esp+0x1F8], ecx
    c.ecx = c.esp + 0x330u;  // 004E60B5 lea ecx, [esp+0x330]
    W32(c.esp + 0x1FCu, c.edx);  // 004E60BC mov [esp+0x1FC], edx
    Push(c, c.ecx);  // 004E60C3 push ecx
    c.edx = c.esp + 0x64u;  // 004E60C4 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004E60C8 push edx
    Push(c, c.esi);  // 004E60C9 push esi
    W32(c.esp + 0x20Cu, c.eax);  // 004E60CA mov [esp+0x20C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004E60D1 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004E60D7 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004E60DD movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E60E9);  // 004E60E3 call [0x0092261C]
    c.eax = R32(c.esp + 0x6Cu);  // 004E60E9 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 004E60ED mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 004E60F1 mov edx, [esp+0x74]
    Push(c, c.ebp);  // 004E60F5 push ebp
    W32(c.esp + 0x1D8u, c.eax);  // 004E60F6 mov [esp+0x1D8], eax
    c.eax = c.esp + 0x208u;  // 004E60FD lea eax, [esp+0x208]
    Push(c, c.eax);  // 004E6104 push eax
    W32(c.esp + 0x1E0u, c.ecx);  // 004E6105 mov [esp+0x1E0], ecx
    c.ecx = c.esp + 0x1DCu;  // 004E610C lea ecx, [esp+0x1DC]
    Push(c, c.ecx);  // 004E6113 push ecx
    Push(c, 0x54E3B2B6u);  // 004E6114 push 0x54E3B2B6
    Push(c, c.edi);  // 004E6119 push edi
    W32(c.esp + 0x1F0u, c.edx);  // 004E611A mov [esp+0x1F0], edx
    CallAt(c, R32(0x9224C0u), 0x004E6127);  // 004E6121 call [0x009224C0]
    c.ecx = c.esp + 0x158u;  // 004E6127 lea ecx, [esp+0x158]
loc_004E612E:
    c.esp = c.esp + 0x2Cu;  // 004E612E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E6131 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E613D);  // 004E6138 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E613D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E6142 push eax
    Push(c, c.ecx);  // 004E6143 push ecx
    c.eax = c.esp;  // 004E6144 mov eax, esp
    W32(c.eax, c.edi);  // 004E6146 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E6148 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E6151);  // 004E614C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E6151 add esp, 0x08
loc_004E6154:
    Push(c, 0x3D4CCCCDu);  // 004E6154 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004E615E);  // 004E6159 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004E615E add esp, 0x04
    goto loc_004E5010;  // 004E6161 jmp 0x004E5010
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004CFE20) { decomp::BroLvl_tunisia_EndOn_GetEntArray_event2_spawntrigger(ctx); }
DECOMP_FUNC(004D52D0) { decomp::BroLvl_tunisia_TankPathSwitches(ctx); }
DECOMP_FUNC(004D6DB0) { decomp::BroLvl_tunisia_SkipToDropoff1(ctx); }
DECOMP_FUNC(004DECB0) { decomp::BroLvl_tunisia_EndOn_ScrEnt_GetAnimname_tag_driver(ctx); }
DECOMP_FUNC(004DF10C) { decomp::BroLvl_tunisia_ScrEnt_GetAnimname_HashScriptString_tag_driver(ctx); }
DECOMP_FUNC(004E4F50) { decomp::BroLvl_tunisia_EndOn_ScrEnt_GetAnimname_tag_driver_4E4F50(ctx); }
DECOMP_FUNC(004E53AC) { decomp::BroLvl_tunisia_ScrEnt_GetAnimname_HashScriptString_tag_driver_4E53AC(ctx); }
