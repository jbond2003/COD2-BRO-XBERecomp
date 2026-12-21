// script / ORAN mission section, agent 2 round 45: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_oran_Event4Hangar3 (004940D0): calls the script interface's GScr_FindZone ("oran_zone08a"), Scr_WaitOnObject, the script interface's GScr_GetEntArray ("trigger_event4_hanger3_moveup_0"), Scr_WaitTill, ScrCall_GScr_GetCvar ("checkpoint"), ScrCall_GScr_GetCvar ("hangers_half", "skipto"), the script interface's Checkpoint_SetValue ("skip3"), the script interface's Checkpoint_SetValue, the script interface's GScr_GetEntArray ("vehicle_hanger2_stuka"), the script interface's ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, the script interface's ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, the script interface's GScr_SaveCheckpoint ("hangers_half"), Scr_HashName, the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "node_event4_hanger3_moveup_0_0", "door_hanger3_0", "targetname" ...), the script interface's GScr_GetEntArray, the script interface's GScr_GetNode, DynArray_Resize, Scr_StartThread_ent_i_f_f_i_i_i_ORAN, DynArray_Resize, Scr_WaitTill, BroLvl_oran_SpawnFourField602384D4, the script interface's GScr_GetEntArray ("spawner_hanger3"), BroLvl_oran_StartThread4742A0 ("node_event4_hanger3_moveup_0_"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("trigger_event4_hanger3_moveup_2"), Scr_WaitTill, the script interface's Scr_QueueNotify, BroLvl_oran_Hanger3EntranceGuys, the script interface's GScr_GetEntArray ("door_hanger3_0"), BroLvl_oran_ScrEnt_GetTargetname_HashScriptString, the script interface's GScr_GetEntArray ("section_4"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("section_5"), the script interface's GScr_Delete, the script interface's GScr_FindZone ("oran_zone08b"), Scr_WaitOnObject, BroLvl_oran_SetupEvent4Chains ("hanger3_retreat", "hanger3_attack"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_FindZone ("oran_zone08c"), Scr_WaitOnObject, the script interface's GScr_GetEntArray ("trigger_event4_hanger3_start_chains"), Scr_WaitTill, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrThread_StartFunctor168, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrThread_StartFunctor168, BroLvl_oran_ApplyField02D62A20Args ("hanger3_spawners_always"), BroLvl_oran_Call474B30 ("hanger3_spawners_0"), BroLvl_oran_StartThread487D90 ("hanger3_spawners_2"), the script interface's GScr_GetEntArray ("trigger_hanger3_stop_waves"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, BroLvl_oran_GetEntArray_DynArray_Resize ("hanger3_battle_guy"), BroScr_DeleteLevelEntArrays, BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_StartThread4742A0 ("node_event4_hanger3_moveup_6_"), the script interface's GScr_FindZone ("oran_zone08c"), Scr_WaitOnObject, the script interface's GScr_GetEntArray ("trigger_event4_hanger3_moveup_7"), Scr_WaitTill, the script interface's GScr_GetEntArray ("door_hanger3_1", "targetname", "hanger3_kick_1"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, BroLvl_oran_SpawnFourField602384D4, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_StartThread4742A0 ("node_event4_hanger3_moveup_7_"), BroLvl_oran_DeleteHangarEntities (notify hashes 0xFFFFFFFF, 0xFB4F81EE, 0x5A27696A, 0xF3D6CDA3, 0xF3D68997, 0x3DCCCCCD, 0x5E974870); sets to 1 the byte +0x13 of an object it holds (the level object for a notify); threads of BroLvl_oran_Event4Hangar3Crash, BroLvl_oran_Event4Hangar3Smoke; in an SEH frame, its script strings released
void BroLvl_oran_Event4Hangar3(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004940D0 push 0xFFFFFFFF
    Push(c, 0x341D83u);  // 004940D2 push 0x341D83
    c.eax = R32(c.fs_base);  // 004940D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004940DD push eax
    W32(c.fs_base, c.esp);  // 004940DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 004940E5 sub esp, 0x48
    Push(c, c.ebx);  // 004940E8 push ebx
    Push(c, c.ebp);  // 004940E9 push ebp
    Push(c, c.esi);  // 004940EA push esi
    Push(c, c.edi);  // 004940EB push edi
    c.edi = 0u;  // 004940EC xor edi, edi
    Push(c, 0x7F9578u);  // 004940EE push 0x7F9578
    c.ecx = c.esp + 0x18u;  // 004940F3 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.edi);  // 004940F7 mov [esp+0x18], edi
    CallAt(c, 0x0011EB50, 0x00494100);  // 004940FB call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00494100 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00494104 push eax
    W32(c.esp + 0x64u, c.edi);  // 00494105 mov [esp+0x64], edi
    CallAt(c, R32(0x922494u), 0x0049410F);  // 00494109 call [0x00922494]
    Push(c, c.eax);  // 0049410F push eax
    CallAt(c, 0x0011E780, 0x00494115);  // 00494110 call 0x0011E780
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00494115 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00494118 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0049411B lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0049411F mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494128);  // 00494123 call 0x0011D640
    Push(c, 0x7FB5DCu);  // 00494128 push 0x7FB5DC
    c.ecx = c.esp + 0x18u;  // 0049412D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00494136);  // 00494131 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00494136 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049413B push eax
    Push(c, c.ecx);  // 0049413C push ecx
    W32(c.esp + 0x44u, c.esp);  // 0049413D mov [esp+0x44], esp
    c.esi = c.esp;  // 00494141 mov esi, esp
    Push(c, c.edi);  // 00494143 push edi
    Push(c, c.edi);  // 00494144 push edi
    Push(c, c.edi);  // 00494145 push edi
    c.ecx = c.esp + 0x28u;  // 00494146 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0049414A push 0xD786B4C
    c.ebx = 0x1u;  // 0049414F mov ebx, 0x01
    Push(c, c.ecx);  // 00494154 push ecx
    W32(c.esp + 0x7Cu, c.ebx);  // 00494155 mov [esp+0x7C], ebx
    CallAt(c, R32(0x9221C4u), 0x0049415F);  // 00494159 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049415F add esp, 0x14
    W32(c.esi, c.eax);  // 00494162 mov [esi], eax
    CallAt(c, 0x0011E570, 0x00494169);  // 00494164 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00494169 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0049416C lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 00494170 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494179);  // 00494174 call 0x0011D640
    c.edx = c.esp + 0x20u;  // 00494179 lea edx, [esp+0x20]
    Push(c, 0x8353B8u);  // 0049417D push 0x8353B8
    Push(c, c.edx);  // 00494182 push edx
    CallAt(c, 0x0011A6B0, 0x00494188);  // 00494183 call 0x0011A6B0
    Push(c, 0x7FACA4u);  // 00494188 push 0x7FACA4
    c.esi = 0x2u;  // 0049418D mov esi, 0x02
    Push(c, c.eax);  // 00494192 push eax
    W32(c.esp + 0x70u, c.esi);  // 00494193 mov [esp+0x70], esi
    W32(c.esp + 0x24u, c.ebx);  // 00494197 mov [esp+0x24], ebx
    CallAt(c, 0x0011D7C0, 0x004941A0);  // 0049419B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004941A0 add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 004941A5 jnz 0x004941DA
        c.eax = c.esp + 0x24u;  // 004941A7 lea eax, [esp+0x24]
        Push(c, 0x7F4CCCu);  // 004941AB push 0x7F4CCC
        Push(c, c.eax);  // 004941B0 push eax
        CallAt(c, 0x0011A6B0, 0x004941B6);  // 004941B1 call 0x0011A6B0
        c.ebx = 0x3u;  // 004941B6 mov ebx, 0x03
        Push(c, 0x7FB5D4u);  // 004941BB push 0x7FB5D4
        Push(c, c.eax);  // 004941C0 push eax
        W32(c.esp + 0x70u, c.ebx);  // 004941C1 mov [esp+0x70], ebx
        W32(c.esp + 0x24u, c.ebx);  // 004941C5 mov [esp+0x24], ebx
        CallAt(c, 0x0011D7C0, 0x004941CE);  // 004941C9 call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 004941CE add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 004941D3 mov byte ptr [esp+0x13], 0x01
        if (ua == 0) goto loc_004941DF;  // 004941D8 jz 0x004941DF
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 004941DA mov byte ptr [esp+0x13], 0x00
loc_004941DF:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x60u, c.esi);  // 004941E2 mov [esp+0x60], esi
    if ((ua & ub) != 0) {  // 004941E6 jz 0x004941F8
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 004941E8 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x24u;  // 004941EB lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.ebx);  // 004941EF mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x004941F8);  // 004941F3 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x60u, c.ebp);  // 004941FB mov [esp+0x60], ebp
    if ((ua & ub) != 0) {  // 004941FF jz 0x0049420A
        c.ecx = c.esp + 0x20u;  // 00494201 lea ecx, [esp+0x20]
        CallAt(c, 0x0011D640, 0x0049420A);  // 00494205 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0049420A mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00494336;  // 00494210 jz 0x00494336
    c.ecx = R32(0x921D04u);  // 00494216 mov ecx, [0x00921D04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8F0u)));  // 0049421C mov al, byte ptr [ecx+0x8F0]
    if ((c.eax & 0xFF) != 0) {  // 00494224 jz 0x0049422A
        Push(c, 0x1u);  // 00494226 push 0x01
        goto loc_0049422B;  // 00494228 jmp 0x0049422B
    }
    Push(c, c.edi);  // 0049422A push edi
loc_0049422B:
    Push(c, 0xFB4F81EEu);  // 0049422B push 0xFB4F81EE
    CallAt(c, R32(0x922338u), 0x00494236);  // 00494230 call [0x00922338]
    c.edx = R32(0x921D04u);  // 00494236 mov edx, [0x00921D04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x984u)));  // 0049423C mov al, byte ptr [edx+0x984]
    c.esp = c.esp + 0x8u;  // 00494242 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00494247 jz 0x0049424D
        Push(c, 0x1u);  // 00494249 push 0x01
        goto loc_0049424E;  // 0049424B jmp 0x0049424E
    }
    Push(c, c.edi);  // 0049424D push edi
loc_0049424E:
    Push(c, 0x5A27696Au);  // 0049424E push 0x5A27696A
    CallAt(c, R32(0x922338u), 0x00494259);  // 00494253 call [0x00922338]
    c.esp = c.esp + 0x8u;  // 00494259 add esp, 0x08
    Push(c, 0x7FA5B8u);  // 0049425C push 0x7FA5B8
    c.ecx = c.esp + 0x18u;  // 00494261 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049426A);  // 00494265 call 0x0011EB50
    Push(c, c.edi);  // 0049426A push edi
    Push(c, c.edi);  // 0049426B push edi
    Push(c, c.edi);  // 0049426C push edi
    c.eax = c.esp + 0x20u;  // 0049426D lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00494271 push 0xD786B4C
    Push(c, c.eax);  // 00494276 push eax
    W32(c.esp + 0x74u, 0x4u);  // 00494277 mov dword ptr [esp+0x74], 0x04
    CallAt(c, R32(0x9221C4u), 0x00494285);  // 0049427F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00494285 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00494288 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0049428C mov esi, eax
    W32(c.esp + 0x60u, c.ebp);  // 0049428E mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494297);  // 00494292 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 00494297 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0049429B push esi
    Push(c, c.ecx);  // 0049429C push ecx
    CallAt(c, R32(0x922B20u), 0x004942A3);  // 0049429D call [0x00922B20]
    c.edx = R32(c.eax);  // 004942A3 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 004942A5 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 004942A9 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 004942AC mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004942B0 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 004942B3 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004942B7 push eax
    Push(c, 0xF3D6CDA3u);  // 004942B8 push 0xF3D6CDA3
    W32(c.esp + 0x58u, c.edx);  // 004942BD mov [esp+0x58], edx
    CallAt(c, R32(0x922334u), 0x004942C7);  // 004942C1 call [0x00922334]
    c.ecx = c.esp + 0x5Cu;  // 004942C7 lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 004942CB push esi
    Push(c, c.ecx);  // 004942CC push ecx
    CallAt(c, R32(0x922BA0u), 0x004942D3);  // 004942CD call [0x00922BA0]
    c.edx = R32(c.eax);  // 004942D3 mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 004942D5 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 004942D9 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 004942DC mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004942E0 mov edx, [eax+0x08]
    c.eax = c.esp + 0x58u;  // 004942E3 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004942E7 push eax
    Push(c, 0xF3D68997u);  // 004942E8 push 0xF3D68997
    W32(c.esp + 0x68u, c.edx);  // 004942ED mov [esp+0x68], edx
    CallAt(c, R32(0x922334u), 0x004942F7);  // 004942F1 call [0x00922334]
    c.esp = c.esp + 0x20u;  // 004942F7 add esp, 0x20
    Push(c, 0x7FACA4u);  // 004942FA push 0x7FACA4
    c.ecx = c.esp + 0x18u;  // 004942FF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00494308);  // 00494303 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 00494308 mov eax, [esp+0x14]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x60u, 0x5u);  // 0049430E mov dword ptr [esp+0x60], 0x05
    if (ua != ub) {  // 00494316 jz 0x0049431D
        c.eax = c.eax + 0x6u;  // 00494318 add eax, 0x06
        goto loc_0049431F;  // 0049431B jmp 0x0049431F
    }
    c.eax = 0u;  // 0049431D xor eax, eax
loc_0049431F:
    Push(c, c.eax);  // 0049431F push eax
    CallAt(c, R32(0x922320u), 0x00494326);  // 00494320 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00494326 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00494329 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0049432D mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494336);  // 00494331 call 0x0011D640
loc_00494336:
    c.eax = R32(0x921D04u);  // 00494336 mov eax, [0x00921D04]
    if (c.eax != c.edi) {  // 0049433D jz 0x00494344
        c.esi = c.eax + 0x4u;  // 0049433F lea esi, [eax+0x04]
        goto loc_00494346;  // 00494342 jmp 0x00494346
    }
    c.esi = 0u;  // 00494344 xor esi, esi
loc_00494346:
    c.ecx = c.esp + 0x3Cu;  // 00494346 lea ecx, [esp+0x3C]
    Push(c, 0x7FA7F4u);  // 0049434A push 0x7FA7F4
    Push(c, c.ecx);  // 0049434F push ecx
    CallAt(c, 0x0011D890, 0x00494355);  // 00494350 call 0x0011D890
    c.eax = R32(c.eax);  // 00494355 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00494357 mov ecx, [esi]
    Push(c, c.eax);  // 00494359 push eax
    Push(c, c.ecx);  // 0049435A push ecx
    CallAt(c, R32(0x9221A4u), 0x00494361);  // 0049435B call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00494361 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00494364 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 00494369 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00494372);  // 0049436D call 0x0011EB50
    Push(c, 0x7FB5B4u);  // 00494372 push 0x7FB5B4
    c.ecx = c.esp + 0x24u;  // 00494377 lea ecx, [esp+0x24]
    W32(c.esp + 0x64u, 0x6u);  // 0049437B mov dword ptr [esp+0x64], 0x06
    CallAt(c, 0x0011EB50, 0x00494388);  // 00494383 call 0x0011EB50
    Push(c, 0x7FB5A4u);  // 00494388 push 0x7FB5A4
    c.ecx = c.esp + 0x20u;  // 0049438D lea ecx, [esp+0x20]
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 00494391 mov byte ptr [esp+0x64], 0x07
    CallAt(c, 0x0011EB50, 0x0049439B);  // 00494396 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0049439B push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004943A0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 004943A4 mov byte ptr [esp+0x64], 0x08
    CallAt(c, 0x0011EB50, 0x004943AE);  // 004943A9 call 0x0011EB50
    Push(c, 0x7FB594u);  // 004943AE push 0x7FB594
    c.ecx = c.esp + 0x18u;  // 004943B3 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 004943B7 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011EB50, 0x004943C1);  // 004943BC call 0x0011EB50
    Push(c, c.edi);  // 004943C1 push edi
    Push(c, c.edi);  // 004943C2 push edi
    c.edx = c.esp + 0x2Cu;  // 004943C3 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004943C7 push edx
    c.eax = c.esp + 0x2Cu;  // 004943C8 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004943CC push eax
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 004943CD mov byte ptr [esp+0x70], 0x0A
    CallAt(c, R32(0x9221CCu), 0x004943D8);  // 004943D2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004943D8 add esp, 0x10
    Push(c, 0x0u);  // 004943DB push 0x00
    Push(c, 0x0u);  // 004943DD push 0x00
    c.esi = c.eax;  // 004943DF mov esi, eax
    Push(c, 0x0u);  // 004943E1 push 0x00
    c.ecx = c.esp + 0x28u;  // 004943E3 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004943E7 push 0xD786B4C
    zf = c.esi == c.ebp;  // 004943EC cmp esi, ebp
    Push(c, c.ecx);  // 004943EE push ecx
    if (zf) c.esi = c.edi;  // 004943EF cmovz esi, edi
    CallAt(c, R32(0x9221C4u), 0x004943F8);  // 004943F2 call [0x009221C4]
    c.edx = R32(0x922E84u);  // 004943F8 mov edx, [0x00922E84]
    Push(c, 0x0u);  // 004943FE push 0x00
    W32(c.esp + 0x48u, c.eax);  // 00494400 mov [esp+0x48], eax
    Push(c, 0x0u);  // 00494404 push 0x00
    c.eax = c.esp + 0x34u;  // 00494406 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0049440A push eax
    c.ecx = c.esp + 0x34u;  // 0049440B lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0049440F push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00494410 mov [esp+0x5C], edx
    CallAt(c, R32(0x9221CCu), 0x0049441A);  // 00494414 call [0x009221CC]
    c.edi = c.eax;  // 0049441A mov edi, eax
    c.esp = c.esp + 0x24u;  // 0049441C add esp, 0x24
    if (c.edi == c.ebp) {  // 00494421 jnz 0x00494425
        c.edi = 0u;  // 00494423 xor edi, edi
    }
    c.ebx = R32(0x921D04u);  // 00494425 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8D0u);  // 0049442B mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 00494431 add ebx, 0x8C8
    if (int32_t(c.eax) == 0) {  // 00494439 jnbe 0x00494446
        Push(c, 0x4u);  // 0049443B push 0x04
        Push(c, 0x1u);  // 0049443D push 0x01
        c.ecx = c.ebx;  // 0049443F mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00494446);  // 00494441 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00494446 mov eax, [ebx]
    LoadSS(c, 0, R32(0x83EDA4u));  // 00494448 movss xmm0, dword ptr [0x0083EDA4]
    c.eax = R32(c.eax);  // 00494450 mov eax, [eax]
    c.edx = c.esp + 0x28u;  // 00494452 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00494456 push edx
    c.ecx = c.esp + 0x30u;  // 00494457 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0049445B push ecx
    c.edx = c.esp + 0x38u;  // 0049445C lea edx, [esp+0x38]
    Push(c, c.edx);  // 00494460 push edx
    c.ecx = c.esp + 0x40u;  // 00494461 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00494465 push ecx
    c.edx = c.esp + 0x48u;  // 00494466 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0049446A push edx
    c.ecx = c.esp + 0x50u;  // 0049446B lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0049446F push ecx
    Push(c, c.ecx);  // 00494470 push ecx
    c.ecx = c.esp;  // 00494471 mov ecx, esp
    Push(c, 0x4937D0u);  // 00494473 push 0x4937D0
    Push(c, 0x0u);  // 00494478 push 0x00
    Push(c, 0x0u);  // 0049447A push 0x00
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0049447C movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 00494482 movss xmm0, dword ptr [0x0083EB68]
    Push(c, 0x0u);  // 0049448A push 0x00
    Push(c, 0x0u);  // 0049448C push 0x00
    W32(c.esp + 0x58u, c.esi);  // 0049448E mov [esp+0x58], esi
    W32(c.esp + 0x6Cu, c.edi);  // 00494492 mov [esp+0x6C], edi
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00494496 movss [esp+0x64], xmm0
    W32(c.ecx, c.eax);  // 0049449C mov [ecx], eax
    CallAt(c, 0x004B0540, 0x004944A3);  // 0049449E call 0x004B0540
    c.esp = c.esp + 0x30u;  // 004944A3 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 004944A6 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 004944AA mov byte ptr [esp+0x60], 0x09
    CallAt(c, 0x0011D640, 0x004944B4);  // 004944AF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004944B4 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 004944B8 mov byte ptr [esp+0x60], 0x08
    CallAt(c, 0x0011D640, 0x004944C2);  // 004944BD call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004944C2 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 004944C6 mov byte ptr [esp+0x60], 0x07
    CallAt(c, 0x0011D640, 0x004944D0);  // 004944CB call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004944D0 lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 004944D4 mov byte ptr [esp+0x60], 0x06
    CallAt(c, 0x0011D640, 0x004944DE);  // 004944D9 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004944DE lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 004944E2 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x004944EB);  // 004944E6 call 0x0011D640
    c.esi = R32(0x921D04u);  // 004944EB mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004944F1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004944F7 add esi, 0x8C8
    ua = c.eax;
    c.edi = 0x13C3D9F5u;  // 004944FF mov edi, 0x13C3D9F5
    if (int32_t(ua) == 0) {  // 00494504 jnbe 0x00494511
        Push(c, 0x4u);  // 00494506 push 0x04
        Push(c, 0x1u);  // 00494508 push 0x01
        c.ecx = c.esi;  // 0049450A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00494511);  // 0049450C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00494511 mov esi, [esi]
    c.edx = R32(c.esi);  // 00494513 mov edx, [esi]
    Push(c, c.edi);  // 00494515 push edi
    Push(c, c.ecx);  // 00494516 push ecx
    c.eax = c.esp;  // 00494517 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00494519 mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 0049451D mov [eax], edx
    CallAt(c, 0x0011E570, 0x00494524);  // 0049451F call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00494524 add esp, 0x04
    c.eax = c.esp;  // 00494527 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00494529 mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x0u));  // 0049452D mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x00494535);  // 00494530 call 0x004753A0
    c.esp = c.esp + 0x4u;  // 00494535 add esp, 0x04
    Push(c, 0x7FAD1Cu);  // 00494538 push 0x7FAD1C
    c.ecx = c.esp + 0x28u;  // 0049453D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00494546);  // 00494541 call 0x0011EB50
    Push(c, 0x0u);  // 00494546 push 0x00
    Push(c, 0x0u);  // 00494548 push 0x00
    Push(c, 0x0u);  // 0049454A push 0x00
    c.eax = c.esp + 0x30u;  // 0049454C lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 00494550 push 0xD786B4C
    Push(c, c.eax);  // 00494555 push eax
    W32(c.esp + 0x74u, 0xBu);  // 00494556 mov dword ptr [esp+0x74], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00494564);  // 0049455E call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 00494564 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 0049456A mov [ecx+0x94C], eax
    c.esp = c.esp + 0x14u;  // 00494570 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00494573 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 00494577 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494580);  // 0049457B call 0x0011D640
    LoadSS(c, 0, R32(0x83EB58u));  // 00494580 movss xmm0, dword ptr [0x0083EB58]
    Push(c, c.ecx);  // 00494588 push ecx
    W32(c.esp + 0x40u, c.esp);  // 00494589 mov [esp+0x40], esp
    c.eax = c.esp;  // 0049458D mov eax, esp
    Push(c, c.ecx);  // 0049458F push ecx
    c.ecx = c.esp;  // 00494590 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00494592 mov [esp+0x44], esp
    Push(c, 0x7FB574u);  // 00494596 push 0x7FB574
    W32(c.eax, c.xmm[0].u[0]);  // 0049459B movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004945A4);  // 0049459F call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004945A9);  // 004945A4 call 0x0047D7A0
    c.eax = R32(0x921D04u);  // 004945A9 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004945AE add esp, 0x08
    if (c.eax != 0) {  // 004945B3 jz 0x004945BA
        c.eax = c.eax + 0x4u;  // 004945B5 add eax, 0x04
        goto loc_004945BC;  // 004945B8 jmp 0x004945BC
    }
    c.eax = 0u;  // 004945BA xor eax, eax
loc_004945BC:
    c.esi = R32(c.eax);  // 004945BC mov esi, [eax]
    Push(c, 0xCu);  // 004945BE push 0x0C
    CallAt(c, R32(0x922928u), 0x004945C6);  // 004945C0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004945C6 add esp, 0x04
    if (c.eax != 0) {  // 004945CB jz 0x004945DF
        W32(c.eax, 0x7F5BA0u);  // 004945CD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x480D70u);  // 004945D3 mov dword ptr [eax+0x04], 0x480D70
        W32(c.eax + 0x8u, c.esi);  // 004945DA mov [eax+0x08], esi
        goto loc_004945E1;  // 004945DD jmp 0x004945E1
    }
    c.eax = 0u;  // 004945DF xor eax, eax
loc_004945E1:
    Push(c, 0x0u);  // 004945E1 push 0x00
    Push(c, c.eax);  // 004945E3 push eax
    Push(c, c.esi);  // 004945E4 push esi
    Push(c, 0x0u);  // 004945E5 push 0x00
    Push(c, 0x0u);  // 004945E7 push 0x00
    Push(c, 0x0u);  // 004945E9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004945F1);  // 004945EB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004945F1 add esp, 0x18
    Push(c, 0x7FB554u);  // 004945F4 push 0x7FB554
    c.ecx = c.esp + 0x28u;  // 004945F9 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00494602);  // 004945FD call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00494602 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00494607 push eax
    Push(c, c.ecx);  // 00494608 push ecx
    W32(c.esp + 0x44u, c.esp);  // 00494609 mov [esp+0x44], esp
    c.esi = c.esp;  // 0049460D mov esi, esp
    Push(c, 0x0u);  // 0049460F push 0x00
    Push(c, 0x0u);  // 00494611 push 0x00
    Push(c, 0x0u);  // 00494613 push 0x00
    c.edx = c.esp + 0x38u;  // 00494615 lea edx, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 00494619 push 0xD786B4C
    Push(c, c.edx);  // 0049461E push edx
    W32(c.esp + 0x7Cu, 0xCu);  // 0049461F mov dword ptr [esp+0x7C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0049462D);  // 00494627 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049462D add esp, 0x14
    W32(c.esi, c.eax);  // 00494630 mov [esi], eax
    CallAt(c, 0x0011E570, 0x00494637);  // 00494632 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00494637 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0049463A lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 0049463E mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494647);  // 00494642 call 0x0011D640
    c.eax = R32(0x921D04u);  // 00494647 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0049464E jz 0x00494655
        c.eax = c.eax + 0x4u;  // 00494650 add eax, 0x04
        goto loc_00494657;  // 00494653 jmp 0x00494657
    }
    c.eax = 0u;  // 00494655 xor eax, eax
loc_00494657:
    c.eax = R32(c.eax);  // 00494657 mov eax, [eax]
    Push(c, 0x779727Du);  // 00494659 push 0x779727D
    Push(c, c.eax);  // 0049465E push eax
    CallAt(c, R32(0x9221A4u), 0x00494665);  // 0049465F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00494665 add esp, 0x08
    CallAt(c, 0x00478A50, 0x0049466D);  // 00494668 call 0x00478A50
    Push(c, 0x7FB5A4u);  // 0049466D push 0x7FB5A4
    c.ecx = c.esp + 0x28u;  // 00494672 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0049467B);  // 00494676 call 0x0011EB50
    Push(c, c.ecx);  // 0049467B push ecx
    W32(c.esp + 0x40u, c.esp);  // 0049467C mov [esp+0x40], esp
    c.esi = c.esp;  // 00494680 mov esi, esp
    Push(c, 0x0u);  // 00494682 push 0x00
    Push(c, 0x0u);  // 00494684 push 0x00
    Push(c, 0x0u);  // 00494686 push 0x00
    c.eax = c.esp + 0x34u;  // 00494688 lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0049468C push 0xD786B4C
    Push(c, c.eax);  // 00494691 push eax
    W32(c.esp + 0x78u, 0xDu);  // 00494692 mov dword ptr [esp+0x78], 0x0D
    CallAt(c, R32(0x9221C4u), 0x004946A0);  // 0049469A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004946A0 add esp, 0x14
    W32(c.esi, c.eax);  // 004946A3 mov [esi], eax
    CallAt(c, 0x004910B0, 0x004946AA);  // 004946A5 call 0x004910B0
    c.esp = c.esp + 0x4u;  // 004946AA add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 004946AD lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 004946B1 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x004946BA);  // 004946B5 call 0x0011D640
    Push(c, 0x7FB548u);  // 004946BA push 0x7FB548
    c.ecx = c.esp + 0x28u;  // 004946BF lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004946C8);  // 004946C3 call 0x0011EB50
    Push(c, 0x0u);  // 004946C8 push 0x00
    Push(c, 0x0u);  // 004946CA push 0x00
    Push(c, 0x0u);  // 004946CC push 0x00
    c.ecx = c.esp + 0x30u;  // 004946CE lea ecx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 004946D2 push 0xD786B4C
    Push(c, c.ecx);  // 004946D7 push ecx
    W32(c.esp + 0x74u, 0xEu);  // 004946D8 mov dword ptr [esp+0x74], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004946E6);  // 004946E0 call [0x009221C4]
    Push(c, c.eax);  // 004946E6 push eax
    CallAt(c, R32(0x922540u), 0x004946ED);  // 004946E7 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 004946ED add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 004946F0 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 004946F4 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x004946FD);  // 004946F8 call 0x0011D640
    Push(c, 0x7FB53Cu);  // 004946FD push 0x7FB53C
    c.ecx = c.esp + 0x28u;  // 00494702 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0049470B);  // 00494706 call 0x0011EB50
    Push(c, 0x0u);  // 0049470B push 0x00
    Push(c, 0x0u);  // 0049470D push 0x00
    Push(c, 0x0u);  // 0049470F push 0x00
    c.edx = c.esp + 0x30u;  // 00494711 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 00494715 push 0xD786B4C
    Push(c, c.edx);  // 0049471A push edx
    W32(c.esp + 0x74u, 0xFu);  // 0049471B mov dword ptr [esp+0x74], 0x0F
    CallAt(c, R32(0x9221C4u), 0x00494729);  // 00494723 call [0x009221C4]
    Push(c, c.eax);  // 00494729 push eax
    CallAt(c, R32(0x922540u), 0x00494730);  // 0049472A call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00494730 add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 00494733 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 00494737 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494740);  // 0049473B call 0x0011D640
    Push(c, 0x7F9598u);  // 00494740 push 0x7F9598
    c.ecx = c.esp + 0x28u;  // 00494745 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0049474E);  // 00494749 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 0049474E lea eax, [esp+0x24]
    Push(c, c.eax);  // 00494752 push eax
    W32(c.esp + 0x64u, 0x10u);  // 00494753 mov dword ptr [esp+0x64], 0x10
    CallAt(c, R32(0x922494u), 0x00494761);  // 0049475B call [0x00922494]
    Push(c, c.eax);  // 00494761 push eax
    CallAt(c, 0x0011E780, 0x00494767);  // 00494762 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 00494767 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0049476A lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 0049476E mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494777);  // 00494772 call 0x0011D640
    Push(c, c.ecx);  // 00494777 push ecx
    c.ecx = c.esp;  // 00494778 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0049477A mov [esp+0x40], esp
    Push(c, 0x7FB52Cu);  // 0049477E push 0x7FB52C
    CallAt(c, 0x0011EB50, 0x00494788);  // 00494783 call 0x0011EB50
    Push(c, c.ecx);  // 00494788 push ecx
    c.ecx = c.esp;  // 00494789 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0049478B mov [esp+0x40], esp
    Push(c, 0x7FB51Cu);  // 0049478F push 0x7FB51C
    W32(c.esp + 0x6Cu, 0x11u);  // 00494794 mov dword ptr [esp+0x6C], 0x11
    CallAt(c, 0x0011EB50, 0x004947A1);  // 0049479C call 0x0011EB50
    W32(c.esp + 0x68u, c.ebp);  // 004947A1 mov [esp+0x68], ebp
    CallAt(c, 0x001C4A80, 0x004947AA);  // 004947A5 call 0x001C4A80
    c.eax = R32(0x921D04u);  // 004947AA mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004947AF add esp, 0x08
    if (c.eax != 0) {  // 004947B4 jz 0x004947BB
        c.eax = c.eax + 0x4u;  // 004947B6 add eax, 0x04
        goto loc_004947BD;  // 004947B9 jmp 0x004947BD
    }
    c.eax = 0u;  // 004947BB xor eax, eax
loc_004947BD:
    c.esi = R32(c.eax);  // 004947BD mov esi, [eax]
    Push(c, 0xCu);  // 004947BF push 0x0C
    CallAt(c, R32(0x922928u), 0x004947C7);  // 004947C1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004947C7 add esp, 0x04
    if (c.eax != 0) {  // 004947CC jz 0x004947E0
        W32(c.eax, 0x7F5BA0u);  // 004947CE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x478CC0u);  // 004947D4 mov dword ptr [eax+0x04], 0x478CC0
        W32(c.eax + 0x8u, c.esi);  // 004947DB mov [eax+0x08], esi
        goto loc_004947E2;  // 004947DE jmp 0x004947E2
    }
    c.eax = 0u;  // 004947E0 xor eax, eax
loc_004947E2:
    Push(c, 0x0u);  // 004947E2 push 0x00
    Push(c, c.eax);  // 004947E4 push eax
    Push(c, c.esi);  // 004947E5 push esi
    Push(c, 0x0u);  // 004947E6 push 0x00
    Push(c, 0x0u);  // 004947E8 push 0x00
    Push(c, 0x0u);  // 004947EA push 0x00
    CallAt(c, R32(0x92216Cu), 0x004947F2);  // 004947EC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004947F2 add esp, 0x18
    Push(c, 0x7F9588u);  // 004947F5 push 0x7F9588
    c.ecx = c.esp + 0x28u;  // 004947FA lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00494803);  // 004947FE call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 00494803 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00494807 push ecx
    W32(c.esp + 0x64u, 0x12u);  // 00494808 mov dword ptr [esp+0x64], 0x12
    CallAt(c, R32(0x922494u), 0x00494816);  // 00494810 call [0x00922494]
    Push(c, c.eax);  // 00494816 push eax
    CallAt(c, 0x0011E780, 0x0049481C);  // 00494817 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0049481C add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0049481F lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 00494823 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0049482C);  // 00494827 call 0x0011D640
    Push(c, 0x7FB4F8u);  // 0049482C push 0x7FB4F8
    c.ecx = c.esp + 0x28u;  // 00494831 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0049483A);  // 00494835 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0049483A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049483F push eax
    Push(c, c.ecx);  // 00494840 push ecx
    W32(c.esp + 0x44u, c.esp);  // 00494841 mov [esp+0x44], esp
    c.esi = c.esp;  // 00494845 mov esi, esp
    Push(c, 0x0u);  // 00494847 push 0x00
    Push(c, 0x0u);  // 00494849 push 0x00
    Push(c, 0x0u);  // 0049484B push 0x00
    c.edx = c.esp + 0x38u;  // 0049484D lea edx, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 00494851 push 0xD786B4C
    Push(c, c.edx);  // 00494856 push edx
    W32(c.esp + 0x7Cu, 0x13u);  // 00494857 mov dword ptr [esp+0x7C], 0x13
    CallAt(c, R32(0x9221C4u), 0x00494865);  // 0049485F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00494865 add esp, 0x14
    W32(c.esi, c.eax);  // 00494868 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0049486F);  // 0049486A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049486F add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00494872 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 00494876 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0049487F);  // 0049487A call 0x0011D640
    c.esi = R32(0x921D04u);  // 0049487F mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00494885 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049488B add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 00494893 jnbe 0x004948A0
        Push(c, 0x4u);  // 00494895 push 0x04
        Push(c, 0x1u);  // 00494897 push 0x01
        c.ecx = c.esi;  // 00494899 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004948A0);  // 0049489B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004948A0 mov esi, [esi]
    c.esi = R32(c.esi);  // 004948A2 mov esi, [esi]
    Push(c, 0xCu);  // 004948A4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004948AC);  // 004948A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004948AC add esp, 0x04
    if (c.eax != 0) {  // 004948B1 jz 0x004948C5
        W32(c.eax, 0x7F5BA0u);  // 004948B3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1BC150u);  // 004948B9 mov dword ptr [eax+0x04], 0x1BC150
        W32(c.eax + 0x8u, c.esi);  // 004948C0 mov [eax+0x08], esi
        goto loc_004948C7;  // 004948C3 jmp 0x004948C7
    }
    c.eax = 0u;  // 004948C5 xor eax, eax
loc_004948C7:
    Push(c, 0x0u);  // 004948C7 push 0x00
    Push(c, c.eax);  // 004948C9 push eax
    Push(c, c.esi);  // 004948CA push esi
    Push(c, 0x0u);  // 004948CB push 0x00
    Push(c, 0x0u);  // 004948CD push 0x00
    Push(c, 0x0u);  // 004948CF push 0x00
    CallAt(c, R32(0x922168u), 0x004948D7);  // 004948D1 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 004948D7 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x004948E0);  // 004948DA call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 004948E2 jz 0x004948EE
        Push(c, 0x0u);  // 004948E4 push 0x00
        CallAt(c, 0x0011E540, 0x004948EB);  // 004948E6 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004948EB add esp, 0x04
    }
    c.esi = R32(0x921D04u);  // 004948EE mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004948F4 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004948FA add esi, 0x8C8
    ua = c.eax; ub = 0x1u;
    c.ebx = 0x2u;  // 00494903 mov ebx, 0x02
    if (ua <= ub) {  // 00494908 jnbe 0x00494914
        Push(c, 0x5u);  // 0049490A push 0x05
        Push(c, c.ebx);  // 0049490C push ebx
        c.ecx = c.esi;  // 0049490D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00494914);  // 0049490F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00494914 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 00494916 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00494919 add eax, 0x04
    Push(c, 0xCu);  // 0049491C push 0x0C
    CallAt(c, R32(0x922928u), 0x00494924);  // 0049491E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00494924 add esp, 0x04
    if (c.eax != 0) {  // 00494929 jz 0x0049493D
        W32(c.eax, 0x7F5BA0u);  // 0049492B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1BC150u);  // 00494931 mov dword ptr [eax+0x04], 0x1BC150
        W32(c.eax + 0x8u, c.esi);  // 00494938 mov [eax+0x08], esi
        goto loc_0049493F;  // 0049493B jmp 0x0049493F
    }
    c.eax = 0u;  // 0049493D xor eax, eax
loc_0049493F:
    Push(c, 0x0u);  // 0049493F push 0x00
    Push(c, c.eax);  // 00494941 push eax
    Push(c, c.esi);  // 00494942 push esi
    Push(c, 0x0u);  // 00494943 push 0x00
    Push(c, 0x0u);  // 00494945 push 0x00
    Push(c, 0x0u);  // 00494947 push 0x00
    CallAt(c, R32(0x922168u), 0x0049494F);  // 00494949 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0049494F add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x00494958);  // 00494952 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0049495A jz 0x00494966
        Push(c, 0x0u);  // 0049495C push 0x00
        CallAt(c, 0x0011E540, 0x00494963);  // 0049495E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 00494963 add esp, 0x04
    }
    c.esi = R32(0x921D04u);  // 00494966 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049496C mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00494972 add esi, 0x8C8
    ua = c.eax; ub = c.ebx;
    c.edi = 0x3u;  // 0049497A mov edi, 0x03
    if (ua <= ub) {  // 0049497F jnbe 0x0049498B
        Push(c, 0x6u);  // 00494981 push 0x06
        Push(c, c.edi);  // 00494983 push edi
        c.ecx = c.esi;  // 00494984 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049498B);  // 00494986 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0049498B mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0049498D add eax, 0x08
    c.eax = R32(c.eax);  // 00494990 mov eax, [eax]
    Push(c, c.eax);  // 00494992 push eax
    CallAt(c, R32(0x922214u), 0x00494999);  // 00494993 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00494999 add esp, 0x04
    if (c.eax == 0) goto loc_00494A1B;  // 0049499E jz 0x00494A1B
    c.esi = R32(0x921D04u);  // 004949A0 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004949A6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004949AC add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004949B4 jnbe 0x004949C0
        Push(c, 0x6u);  // 004949B6 push 0x06
        Push(c, c.edi);  // 004949B8 push edi
        c.ecx = c.esi;  // 004949B9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004949C0);  // 004949BB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004949C0 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004949C2 add eax, 0x08
    c.eax = R32(c.eax);  // 004949C5 mov eax, [eax]
    Push(c, c.eax);  // 004949C7 push eax
    CallAt(c, R32(0x922210u), 0x004949CE);  // 004949C8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004949CE add esp, 0x04
    if (c.eax == 0) goto loc_00494A1B;  // 004949D3 jz 0x00494A1B
    c.esi = R32(0x921D04u);  // 004949D5 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004949DB mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004949E1 add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004949E9 jnbe 0x004949F5
        Push(c, 0x6u);  // 004949EB push 0x06
        Push(c, c.edi);  // 004949ED push edi
        c.ecx = c.esi;  // 004949EE mov ecx, esi
        CallAt(c, 0x00015A90, 0x004949F5);  // 004949F0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004949F5 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 004949F7 mov edx, [eax+0x08]
    Push(c, c.ecx);  // 004949FA push ecx
    c.ecx = c.esp;  // 004949FB mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 004949FD mov [esp+0x40], esp
    Push(c, 0x1BC150u);  // 00494A01 push 0x1BC150
    Push(c, 0x0u);  // 00494A06 push 0x00
    Push(c, 0x0u);  // 00494A08 push 0x00
    c.eax = c.eax + 0x8u;  // 00494A0A add eax, 0x08
    Push(c, 0x0u);  // 00494A0D push 0x00
    Push(c, 0x0u);  // 00494A0F push 0x00
    W32(c.ecx, c.edx);  // 00494A11 mov [ecx], edx
    CallAt(c, 0x0011B4D0, 0x00494A18);  // 00494A13 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 00494A18 add esp, 0x18
loc_00494A1B:
    c.esi = R32(0x921D04u);  // 00494A1B mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00494A21 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00494A27 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 00494A2F jnbe 0x00494A3C
        Push(c, 0x7u);  // 00494A31 push 0x07
        Push(c, 0x4u);  // 00494A33 push 0x04
        c.ecx = c.esi;  // 00494A35 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00494A3C);  // 00494A37 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00494A3C mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00494A3E add eax, 0x0C
    c.eax = R32(c.eax);  // 00494A41 mov eax, [eax]
    Push(c, c.eax);  // 00494A43 push eax
    CallAt(c, R32(0x922214u), 0x00494A4A);  // 00494A44 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00494A4A add esp, 0x04
    if (c.eax == 0) goto loc_00494ACE;  // 00494A4F jz 0x00494ACE
    c.esi = R32(0x921D04u);  // 00494A51 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00494A57 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00494A5D add esi, 0x8C8
    if (c.eax <= c.edi) {  // 00494A65 jnbe 0x00494A72
        Push(c, 0x7u);  // 00494A67 push 0x07
        Push(c, 0x4u);  // 00494A69 push 0x04
        c.ecx = c.esi;  // 00494A6B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00494A72);  // 00494A6D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00494A72 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00494A74 add eax, 0x0C
    c.eax = R32(c.eax);  // 00494A77 mov eax, [eax]
    Push(c, c.eax);  // 00494A79 push eax
    CallAt(c, R32(0x922210u), 0x00494A80);  // 00494A7A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00494A80 add esp, 0x04
    if (c.eax == 0) goto loc_00494ACE;  // 00494A85 jz 0x00494ACE
    c.esi = R32(0x921D04u);  // 00494A87 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00494A8D mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00494A93 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 00494A9B jnbe 0x00494AA8
        Push(c, 0x7u);  // 00494A9D push 0x07
        Push(c, 0x4u);  // 00494A9F push 0x04
        c.ecx = c.esi;  // 00494AA1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00494AA8);  // 00494AA3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00494AA8 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 00494AAA mov edx, [eax+0x0C]
    Push(c, c.ecx);  // 00494AAD push ecx
    c.ecx = c.esp;  // 00494AAE mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00494AB0 mov [esp+0x40], esp
    Push(c, 0x1BC150u);  // 00494AB4 push 0x1BC150
    Push(c, 0x0u);  // 00494AB9 push 0x00
    Push(c, 0x0u);  // 00494ABB push 0x00
    c.eax = c.eax + 0xCu;  // 00494ABD add eax, 0x0C
    Push(c, 0x0u);  // 00494AC0 push 0x00
    Push(c, 0x0u);  // 00494AC2 push 0x00
    W32(c.ecx, c.edx);  // 00494AC4 mov [ecx], edx
    CallAt(c, 0x0011B4D0, 0x00494ACB);  // 00494AC6 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 00494ACB add esp, 0x18
loc_00494ACE:
    c.eax = 0xD786B4Cu;  // 00494ACE mov eax, 0xD786B4C
    Push(c, c.eax);  // 00494AD3 push eax
    Push(c, c.ecx);  // 00494AD4 push ecx
    c.ecx = c.esp;  // 00494AD5 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00494AD7 mov [esp+0x44], esp
    Push(c, 0x7FB4E0u);  // 00494ADB push 0x7FB4E0
    CallAt(c, 0x0011EB50, 0x00494AE5);  // 00494AE0 call 0x0011EB50
    CallAt(c, 0x00474980, 0x00494AEA);  // 00494AE5 call 0x00474980
    c.esp = c.esp + 0x4u;  // 00494AEA add esp, 0x04
    c.eax = c.esp;  // 00494AED mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00494AEF mov [esp+0x40], esp
    Push(c, c.ecx);  // 00494AF3 push ecx
    W32(c.eax, c.edi);  // 00494AF4 mov [eax], edi
    c.eax = c.esp;  // 00494AF6 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00494AF8 mov [esp+0x44], esp
    W32(c.eax, c.ebx);  // 00494AFC mov [eax], ebx
    c.eax = 0xD786B4Cu;  // 00494AFE mov eax, 0xD786B4C
    Push(c, c.eax);  // 00494B03 push eax
    Push(c, c.ecx);  // 00494B04 push ecx
    c.ecx = c.esp;  // 00494B05 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00494B07 mov [esp+0x4C], esp
    Push(c, 0x7FB4CCu);  // 00494B0B push 0x7FB4CC
    CallAt(c, 0x0011EB50, 0x00494B15);  // 00494B10 call 0x0011EB50
    CallAt(c, 0x0047DC10, 0x00494B1A);  // 00494B15 call 0x0047DC10
    c.eax = R32(0x921D04u);  // 00494B1A mov eax, [0x00921D04]
    W32(c.eax + 0x858u, c.ebx);  // 00494B1F mov [eax+0x858], ebx
    c.ecx = R32(0x921D04u);  // 00494B25 mov ecx, [0x00921D04]
    W32(c.ecx + 0x890u, c.edi);  // 00494B2B mov [ecx+0x890], edi
    c.edx = R32(0x921D04u);  // 00494B31 mov edx, [0x00921D04]
    c.eax = 0x5u;  // 00494B37 mov eax, 0x05
    W32(c.edx + 0x8B0u, c.eax);  // 00494B3C mov [edx+0x8B0], eax
    c.ecx = R32(0x921D04u);  // 00494B42 mov ecx, [0x00921D04]
    W32(c.ecx + 0x900u, 0x8u);  // 00494B48 mov dword ptr [ecx+0x900], 0x08
    c.edx = R32(0x921D04u);  // 00494B52 mov edx, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 00494B58 add esp, 0x10
    W32(c.edx + 0x950u, c.eax);  // 00494B5B mov [edx+0x950], eax
    c.eax = 0xD786B4Cu;  // 00494B61 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00494B66 push eax
    Push(c, c.ecx);  // 00494B67 push ecx
    c.ecx = c.esp;  // 00494B68 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00494B6A mov [esp+0x44], esp
    Push(c, 0x7FB4B8u);  // 00494B6E push 0x7FB4B8
    CallAt(c, 0x0011EB50, 0x00494B78);  // 00494B73 call 0x0011EB50
    CallAt(c, 0x00489EC0, 0x00494B7D);  // 00494B78 call 0x00489EC0
    c.esp = c.esp + 0x8u;  // 00494B7D add esp, 0x08
    Push(c, 0x7FB49Cu);  // 00494B80 push 0x7FB49C
    c.ecx = c.esp + 0x28u;  // 00494B85 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00494B8E);  // 00494B89 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00494B8E mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00494B93 push eax
    Push(c, c.ecx);  // 00494B94 push ecx
    W32(c.esp + 0x44u, c.esp);  // 00494B95 mov [esp+0x44], esp
    c.esi = c.esp;  // 00494B99 mov esi, esp
    Push(c, 0x0u);  // 00494B9B push 0x00
    Push(c, 0x0u);  // 00494B9D push 0x00
    Push(c, 0x0u);  // 00494B9F push 0x00
    c.eax = c.esp + 0x38u;  // 00494BA1 lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 00494BA5 push 0xD786B4C
    Push(c, c.eax);  // 00494BAA push eax
    W32(c.esp + 0x7Cu, 0x14u);  // 00494BAB mov dword ptr [esp+0x7C], 0x14
    CallAt(c, R32(0x9221C4u), 0x00494BB9);  // 00494BB3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00494BB9 add esp, 0x14
    W32(c.esi, c.eax);  // 00494BBC mov [esi], eax
    CallAt(c, 0x0011E570, 0x00494BC3);  // 00494BBE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00494BC3 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00494BC6 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebp);  // 00494BCA mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00494BD3);  // 00494BCE call 0x0011D640
    c.eax = R32(0x921D04u);  // 00494BD3 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00494BDA jz 0x00494BE1
        c.eax = c.eax + 0x4u;  // 00494BDC add eax, 0x04
        goto loc_00494BE3;  // 00494BDF jmp 0x00494BE3
    }
    c.eax = 0u;  // 00494BE1 xor eax, eax
loc_00494BE3:
    c.esi = R32(c.eax);  // 00494BE3 mov esi, [eax]
    Push(c, 0xCu);  // 00494BE5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00494BED);  // 00494BE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00494BED add esp, 0x04
    if (c.eax != 0) {  // 00494BF2 jz 0x00494C06
        W32(c.eax, 0x7F5BA0u);  // 00494BF4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46D720u);  // 00494BFA mov dword ptr [eax+0x04], 0x46D720
        W32(c.eax + 0x8u, c.esi);  // 00494C01 mov [eax+0x08], esi
        goto loc_00494C08;  // 00494C04 jmp 0x00494C08
    }
    c.eax = 0u;  // 00494C06 xor eax, eax
loc_00494C08:
    Push(c, 0x0u);  // 00494C08 push 0x00
    Push(c, c.eax);  // 00494C0A push eax
    Push(c, c.esi);  // 00494C0B push esi
    Push(c, 0x0u);  // 00494C0C push 0x00
    Push(c, 0x0u);  // 00494C0E push 0x00
    Push(c, 0x0u);  // 00494C10 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00494C18);  // 00494C12 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00494C18 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00494C1D add esp, 0x18
    if (c.eax != 0) {  // 00494C22 jz 0x00494C29
        c.eax = c.eax + 0x4u;  // 00494C24 add eax, 0x04
        goto loc_00494C2B;  // 00494C27 jmp 0x00494C2B
    }
    c.eax = 0u;  // 00494C29 xor eax, eax
loc_00494C2B:
    c.esi = R32(c.eax);  // 00494C2B mov esi, [eax]
    Push(c, 0xCu);  // 00494C2D push 0x0C
    CallAt(c, R32(0x922928u), 0x00494C35);  // 00494C2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00494C35 add esp, 0x04
    if (c.eax != 0) {  // 00494C3A jz 0x00494C4E
        W32(c.eax, 0x7F5BA0u);  // 00494C3C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46B110u);  // 00494C42 mov dword ptr [eax+0x04], 0x46B110
        W32(c.eax + 0x8u, c.esi);  // 00494C49 mov [eax+0x08], esi
        goto loc_00494C50;  // 00494C4C jmp 0x00494C50
    }
    c.eax = 0u;  // 00494C4E xor eax, eax
loc_00494C50:
    Push(c, 0x0u);  // 00494C50 push 0x00
    Push(c, c.eax);  // 00494C52 push eax
    Push(c, c.esi);  // 00494C53 push esi
    Push(c, 0x0u);  // 00494C54 push 0x00
    Push(c, 0x0u);  // 00494C56 push 0x00
    Push(c, 0x0u);  // 00494C58 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00494C60);  // 00494C5A call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00494C60 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00494C65 add esp, 0x18
    if (c.eax != 0) {  // 00494C6A jz 0x00494C71
        c.ecx = c.eax + 0x4u;  // 00494C6C lea ecx, [eax+0x04]
        goto loc_00494C73;  // 00494C6F jmp 0x00494C73
    }
    c.ecx = 0u;  // 00494C71 xor ecx, ecx
loc_00494C73:
    c.eax = 0x65F03996u;  // 00494C73 mov eax, 0x65F03996
    Push(c, c.eax);  // 00494C78 push eax
    Push(c, c.ecx);  // 00494C79 push ecx
    c.ecx = R32(c.ecx);  // 00494C7A mov ecx, [ecx]
    c.eax = c.esp;  // 00494C7C mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00494C7E mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 00494C82 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00494C89);  // 00494C84 call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 00494C89 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00494C93);  // 00494C8E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00494C93 add esp, 0x0C
    c.eax = 0xD786B4Cu;  // 00494C96 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00494C9B push eax
    Push(c, c.ecx);  // 00494C9C push ecx
    c.ecx = c.esp;  // 00494C9D mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00494C9F mov [esp+0x44], esp
    Push(c, 0x7FB488u);  // 00494CA3 push 0x7FB488
    CallAt(c, 0x0011EB50, 0x00494CAD);  // 00494CA8 call 0x0011EB50
    CallAt(c, 0x00474830, 0x00494CB2);  // 00494CAD call 0x00474830
    CallAt(c, 0x001A4540, 0x00494CB7);  // 00494CB2 call 0x001A4540
    c.esp = c.esp + 0x4u;  // 00494CB7 add esp, 0x04
    c.eax = c.esp;  // 00494CBA mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00494CBC mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x1u));  // 00494CC0 mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x00494CC8);  // 00494CC3 call 0x004753A0
    LoadSS(c, 0, R32(0x83EB20u));  // 00494CC8 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x40u, c.esp);  // 00494CD0 mov [esp+0x40], esp
    c.eax = c.esp;  // 00494CD4 mov eax, esp
    Push(c, c.ecx);  // 00494CD6 push ecx
    c.ecx = c.esp;  // 00494CD7 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00494CD9 mov [esp+0x44], esp
    Push(c, 0x7FB468u);  // 00494CDD push 0x7FB468
    W32(c.eax, c.xmm[0].u[0]);  // 00494CE2 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00494CEB);  // 00494CE6 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x00494CF0);  // 00494CEB call 0x0047D7A0
    c.esp = c.esp + 0x8u;  // 00494CF0 add esp, 0x08
    Push(c, 0x7F9588u);  // 00494CF3 push 0x7F9588
    c.ecx = c.esp + 0x28u;  // 00494CF8 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00494D01);  // 00494CFC call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00494D01 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00494D05 push edx
    W32(c.esp + 0x64u, 0x15u);  // 00494D06 mov dword ptr [esp+0x64], 0x15
    CallAt(c, R32(0x922494u), 0x00494D14);  // 00494D0E call [0x00922494]
    Push(c, c.eax);  // 00494D14 push eax
    CallAt(c, 0x0011E780, 0x00494D1A);  // 00494D15 call 0x0011E780
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00494D1A or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00494D1D add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00494D20 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebx);  // 00494D24 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x00494D2D);  // 00494D28 call 0x0011D640
    Push(c, 0x7FB448u);  // 00494D2D push 0x7FB448
    c.ecx = c.esp + 0x28u;  // 00494D32 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00494D3B);  // 00494D36 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00494D3B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00494D40 push eax
    Push(c, c.ecx);  // 00494D41 push ecx
    W32(c.esp + 0x44u, c.esp);  // 00494D42 mov [esp+0x44], esp
    c.esi = c.esp;  // 00494D46 mov esi, esp
    Push(c, 0x0u);  // 00494D48 push 0x00
    Push(c, 0x0u);  // 00494D4A push 0x00
    Push(c, 0x0u);  // 00494D4C push 0x00
    c.eax = c.esp + 0x38u;  // 00494D4E lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 00494D52 push 0xD786B4C
    Push(c, c.eax);  // 00494D57 push eax
    W32(c.esp + 0x7Cu, 0x16u);  // 00494D58 mov dword ptr [esp+0x7C], 0x16
    CallAt(c, R32(0x9221C4u), 0x00494D66);  // 00494D60 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00494D66 add esp, 0x14
    W32(c.esi, c.eax);  // 00494D69 mov [esi], eax
    CallAt(c, 0x0011E570, 0x00494D70);  // 00494D6B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00494D70 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00494D73 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.ebx);  // 00494D77 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x00494D80);  // 00494D7B call 0x0011D640
    Push(c, 0x7FB438u);  // 00494D80 push 0x7FB438
    c.ecx = c.esp + 0x1Cu;  // 00494D85 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00494D8E);  // 00494D89 call 0x0011EB50
    W32(c.esp + 0x60u, 0x17u);  // 00494D8E mov dword ptr [esp+0x60], 0x17
    Push(c, 0x82DDA8u);  // 00494D96 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00494D9B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00494DA4);  // 00494D9F call 0x0011EB50
    Push(c, 0x7FB428u);  // 00494DA4 push 0x7FB428
    c.ecx = c.esp + 0x24u;  // 00494DA9 lea ecx, [esp+0x24]
    W8(c.esp + 0x64u, uint8_t(0x18u));  // 00494DAD mov byte ptr [esp+0x64], 0x18
    CallAt(c, 0x0011EB50, 0x00494DB7);  // 00494DB2 call 0x0011EB50
    Push(c, 0x0u);  // 00494DB7 push 0x00
    Push(c, 0x0u);  // 00494DB9 push 0x00
    Push(c, 0x0u);  // 00494DBB push 0x00
    c.ecx = c.esp + 0x24u;  // 00494DBD lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00494DC1 push 0xD786B4C
    Push(c, c.ecx);  // 00494DC6 push ecx
    W8(c.esp + 0x74u, uint8_t(0x19u));  // 00494DC7 mov byte ptr [esp+0x74], 0x19
    CallAt(c, R32(0x9221C4u), 0x00494DD2);  // 00494DCC call [0x009221C4]
    c.ebp = R32(0x922E84u);  // 00494DD2 mov ebp, [0x00922E84]
    Push(c, 0x0u);  // 00494DD8 push 0x00
    Push(c, 0x0u);  // 00494DDA push 0x00
    c.edx = c.esp + 0x38u;  // 00494DDC lea edx, [esp+0x38]
    c.edi = c.eax;  // 00494DE0 mov edi, eax
    Push(c, c.edx);  // 00494DE2 push edx
    c.eax = c.esp + 0x40u;  // 00494DE3 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00494DE7 push eax
    CallAt(c, R32(0x9221CCu), 0x00494DEE);  // 00494DE8 call [0x009221CC]
    c.esi = c.eax;  // 00494DEE mov esi, eax
    c.esp = c.esp + 0x24u;  // 00494DF0 add esp, 0x24
    if (c.esi == c.ebx) {  // 00494DF5 jnz 0x00494DF9
        c.esi = 0u;  // 00494DF7 xor esi, esi
    }
    c.eax = R32(0x921D04u);  // 00494DF9 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 00494DFE mov ecx, [eax+0x8D0]
    c.eax = c.eax + 0x8C8u;  // 00494E04 add eax, 0x8C8
    ua = c.ecx;
    W32(c.esp + 0x24u, c.eax);  // 00494E0B mov [esp+0x24], eax
    if (int32_t(ua) != 0) {  // 00494E0F jbe 0x00494E15
        c.eax = R32(c.eax);  // 00494E11 mov eax, [eax]
        goto loc_00494E28;  // 00494E13 jmp 0x00494E28
    }
    c.ecx = R32(c.esp + 0x24u);  // 00494E15 mov ecx, [esp+0x24]
    Push(c, 0x4u);  // 00494E19 push 0x04
    Push(c, 0x1u);  // 00494E1B push 0x01
    CallAt(c, 0x00015A90, 0x00494E22);  // 00494E1D call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00494E22 mov ecx, [esp+0x24]
    c.eax = R32(c.ecx);  // 00494E26 mov eax, [ecx]
loc_00494E28:
    c.edx = R32(0x922EB4u);  // 00494E28 mov edx, [0x00922EB4]
    c.eax = R32(c.eax);  // 00494E2E mov eax, [eax]
    LoadSS(c, 0, R32(0x83EDA4u));  // 00494E30 movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.edx);  // 00494E38 push edx
    Push(c, c.ecx);  // 00494E39 push ecx
    c.ecx = c.esp;  // 00494E3A mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 00494E3C movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 00494E40 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 00494E48 push ecx
    c.ecx = c.esp;  // 00494E49 mov ecx, esp
    Push(c, c.ecx);  // 00494E4B push ecx
    W32(c.ecx, c.edi);  // 00494E4C mov [ecx], edi
    c.ecx = c.esp;  // 00494E4E mov ecx, esp
    Push(c, c.ecx);  // 00494E50 push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 00494E51 movss [ecx], xmm0
    c.ecx = c.esp;  // 00494E55 mov ecx, esp
    Push(c, c.esi);  // 00494E57 push esi
    W32(c.ecx, c.ebp);  // 00494E58 mov [ecx], ebp
    Push(c, c.ecx);  // 00494E5A push ecx
    c.ecx = c.esp;  // 00494E5B mov ecx, esp
    W32(c.ecx, c.eax);  // 00494E5D mov [ecx], eax
    CallAt(c, 0x004906C0, 0x00494E64);  // 00494E5F call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 00494E64 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 00494E67 lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t(0x18u));  // 00494E6B mov byte ptr [esp+0x60], 0x18
    CallAt(c, 0x0011D640, 0x00494E75);  // 00494E70 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00494E75 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x17u));  // 00494E79 mov byte ptr [esp+0x60], 0x17
    CallAt(c, 0x0011D640, 0x00494E83);  // 00494E7E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00494E83 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebx);  // 00494E87 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x00494E90);  // 00494E8B call 0x0011D640
    Push(c, c.ecx);  // 00494E90 push ecx
    c.eax = c.esp;  // 00494E91 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00494E93 mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x0u));  // 00494E97 mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x00494E9F);  // 00494E9A call 0x004753A0
    c.eax = R32(0x921D04u);  // 00494E9F mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00494EA4 add esp, 0x04
    if (c.eax != 0) {  // 00494EA9 jz 0x00494EB0
        c.eax = c.eax + 0x4u;  // 00494EAB add eax, 0x04
        goto loc_00494EB2;  // 00494EAE jmp 0x00494EB2
    }
    c.eax = 0u;  // 00494EB0 xor eax, eax
loc_00494EB2:
    c.eax = R32(c.eax);  // 00494EB2 mov eax, [eax]
    Push(c, 0x5E974870u);  // 00494EB4 push 0x5E974870
    Push(c, c.eax);  // 00494EB9 push eax
    CallAt(c, R32(0x9221A4u), 0x00494EC0);  // 00494EBA call [0x009221A4]
    c.eax = R32(0x921D04u);  // 00494EC0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00494EC5 add esp, 0x08
    if (c.eax != 0) {  // 00494ECA jz 0x00494ED1
        c.eax = c.eax + 0x4u;  // 00494ECC add eax, 0x04
        goto loc_00494ED3;  // 00494ECF jmp 0x00494ED3
    }
    c.eax = 0u;  // 00494ED1 xor eax, eax
loc_00494ED3:
    c.esi = R32(c.eax);  // 00494ED3 mov esi, [eax]
    Push(c, 0xCu);  // 00494ED5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00494EDD);  // 00494ED7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00494EDD add esp, 0x04
    if (c.eax != 0) {  // 00494EE2 jz 0x00494EF6
        W32(c.eax, 0x7F5BA0u);  // 00494EE4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46DB50u);  // 00494EEA mov dword ptr [eax+0x04], 0x46DB50
        W32(c.eax + 0x8u, c.esi);  // 00494EF1 mov [eax+0x08], esi
        goto loc_00494EF8;  // 00494EF4 jmp 0x00494EF8
    }
    c.eax = 0u;  // 00494EF6 xor eax, eax
loc_00494EF8:
    Push(c, 0x0u);  // 00494EF8 push 0x00
    Push(c, c.eax);  // 00494EFA push eax
    Push(c, c.esi);  // 00494EFB push esi
    Push(c, 0x0u);  // 00494EFC push 0x00
    Push(c, 0x0u);  // 00494EFE push 0x00
    Push(c, 0x0u);  // 00494F00 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00494F08);  // 00494F02 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00494F08 add esp, 0x14
    c.eax = c.esp;  // 00494F0B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00494F0D mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x1u));  // 00494F11 mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x00494F19);  // 00494F14 call 0x004753A0
    LoadSS(c, 0, R32(0x83EB20u));  // 00494F19 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x40u, c.esp);  // 00494F21 mov [esp+0x40], esp
    c.eax = c.esp;  // 00494F25 mov eax, esp
    Push(c, c.ecx);  // 00494F27 push ecx
    c.ecx = c.esp;  // 00494F28 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00494F2A mov [esp+0x44], esp
    Push(c, 0x7FB408u);  // 00494F2E push 0x7FB408
    W32(c.eax, c.xmm[0].u[0]);  // 00494F33 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00494F3C);  // 00494F37 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x00494F41);  // 00494F3C call 0x0047D7A0
    c.esp = c.esp + 0x4u;  // 00494F41 add esp, 0x04
    c.eax = c.esp;  // 00494F44 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00494F46 mov [esp+0x40], esp
    W32(c.eax, 0x2u);  // 00494F4A mov dword ptr [eax], 0x02
    CallAt(c, 0x00479410, 0x00494F55);  // 00494F50 call 0x00479410
    c.ecx = R32(c.esp + 0x5Cu);  // 00494F55 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x4u;  // 00494F59 add esp, 0x04
    c.edi = Pop(c);  // 00494F5C pop edi
    c.esi = Pop(c);  // 00494F5D pop esi
    c.ebp = Pop(c);  // 00494F5E pop ebp
    W32(c.fs_base, c.ecx);  // 00494F5F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00494F66 pop ebx
    c.esp = c.esp + 0x54u;  // 00494F67 add esp, 0x54
    return Ret(c);  // 00494F6A ret
}

// BroLvl_oran_EndOn_Slot_D91E5C5B_tag_gunner (0049DA00): calls the script interface's Scr_EndOn (5 times), ScrField_Slot_D91E5C5B, ScrField_Slot_D91E5C5B ("tag_gunner"), Scr_CallThread_ent_hash_ORAN_4B09E0 ("tag_driver"), ScrField_Default_B8826C68, ScrField_Slot_D91E5C5B ("tag_gunner"), ScrField_Slot_D91E5C5B ("tag_driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_B8826C68, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScrField_Slot_D91E5C5B (2 times), ScrIface_GetVec3_620, ScrIface_GetVec3_61C, the script interface's GScr_AnimScriptedNoNotify, ScrField_Default_B8826C68, the script interface's Scr_RandomInt, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScrField_Slot_D91E5C5B (2 times), ScrIface_GetVec3_620, ScrIface_GetVec3_61C, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScrField_Slot_D91E5C5B (2 times), ScrIface_GetVec3_620, ScrIface_GetVec3_61C, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_DroneMuzzleFlash_RunOnLoop_47AE90, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScrField_Slot_D91E5C5B (2 times), ScrIface_GetVec3_620, ScrIface_GetVec3_61C, the script interface's GScr_AnimScriptedNoNotify, ScrField_Slot_D91E5C5B ("tag_gunner"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's 0x170E0 (2 times), ScrField_Default_B8826C68, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's 0x170E0, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, a tail jump to 0x49F160, ScrField_Default_59CB9DD1, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_Default_59CB9DD1, the script interface's 0x170E0, a tail jump to 0x49EE1A, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, a tail jump to 0x49EDB0, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, a tail jump to 0x49F160, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify; sets to 1 the bytes +0x1C, +0x14, +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_EndOn_Slot_D91E5C5B_tag_gunner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0049DA00 push ebp
    c.ebp = c.esp;  // 0049DA01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0049DA03 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0049DA06 push 0xFFFFFFFF
    Push(c, 0x342063u);  // 0049DA08 push 0x342063
    c.eax = R32(c.fs_base);  // 0049DA0D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049DA13 push eax
    W32(c.fs_base, c.esp);  // 0049DA14 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x410u;  // 0049DA1B sub esp, 0x410
    Push(c, c.ebx);  // 0049DA21 push ebx
    Push(c, c.esi);  // 0049DA22 push esi
    c.esi = R32(c.ebp + 0xCu);  // 0049DA23 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0049DA26 push edi
    Push(c, 0xD6E32CDu);  // 0049DA27 push 0xD6E32CD
    Push(c, c.esi);  // 0049DA2C push esi
    CallAt(c, R32(0x922188u), 0x0049DA33);  // 0049DA2D call [0x00922188]
    Push(c, 0x78DBE561u);  // 0049DA33 push 0x78DBE561
    Push(c, c.esi);  // 0049DA38 push esi
    CallAt(c, R32(0x922188u), 0x0049DA3F);  // 0049DA39 call [0x00922188]
    Push(c, 0x6730AE8u);  // 0049DA3F push 0x6730AE8
    Push(c, c.esi);  // 0049DA44 push esi
    CallAt(c, R32(0x922188u), 0x0049DA4B);  // 0049DA45 call [0x00922188]
    c.edi = R32(c.ebp + 0x8u);  // 0049DA4B mov edi, [ebp+0x08]
    Push(c, 0x6730AE8u);  // 0049DA4E push 0x6730AE8
    Push(c, c.edi);  // 0049DA53 push edi
    CallAt(c, R32(0x922188u), 0x0049DA5A);  // 0049DA54 call [0x00922188]
    Push(c, 0x78DBE561u);  // 0049DA5A push 0x78DBE561
    Push(c, c.edi);  // 0049DA5F push edi
    CallAt(c, R32(0x922188u), 0x0049DA66);  // 0049DA60 call [0x00922188]
    c.eax = R32(0x921D04u);  // 0049DA66 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0049DA6B mov ecx, [eax+0x7F8]
    c.esp = c.esp + 0x28u;  // 0049DA71 add esp, 0x28
    if (c.esi == c.ecx) goto loc_0049F4A7;  // 0049DA76 jz 0x0049F4A7
    Push(c, c.ecx);  // 0049DA7C push ecx
    c.eax = c.esp;  // 0049DA7D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049DA7F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0049DA83 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049DA8A);  // 0049DA85 call 0x0012CBB0
    Push(c, 0x7FA47Cu);  // 0049DA8A push 0x7FA47C
    Push(c, c.eax);  // 0049DA8F push eax
    CallAt(c, 0x0011D7C0, 0x0049DA95);  // 0049DA90 call 0x0011D7C0
    c.esp = c.esp + 0xCu;  // 0049DA95 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0049DADE;  // 0049DA9A jnz 0x0049DADE
    Push(c, c.ecx);  // 0049DA9C push ecx
    c.eax = c.esp;  // 0049DA9D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049DA9F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0049DAA3 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049DAAA);  // 0049DAA5 call 0x0012CBB0
    Push(c, 0x7F5C28u);  // 0049DAAA push 0x7F5C28
    Push(c, c.eax);  // 0049DAAF push eax
    CallAt(c, 0x0011D7C0, 0x0049DAB5);  // 0049DAB0 call 0x0011D7C0
    c.esp = c.esp + 0xCu;  // 0049DAB5 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0049DADE;  // 0049DABA jnz 0x0049DADE
    c.ecx = c.ebp + 0xCu;  // 0049DABC lea ecx, [ebp+0x0C]
    Push(c, c.ecx);  // 0049DABF push ecx
    Push(c, c.ecx);  // 0049DAC0 push ecx
    c.eax = c.esp;  // 0049DAC1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0049DAC3 mov [esp+0x20], esp
    Push(c, 0x49D4A0u);  // 0049DAC7 push 0x49D4A0
    Push(c, 0x0u);  // 0049DACC push 0x00
    Push(c, 0x0u);  // 0049DACE push 0x00
    Push(c, 0x0u);  // 0049DAD0 push 0x00
    Push(c, 0x0u);  // 0049DAD2 push 0x00
    W32(c.eax, c.edi);  // 0049DAD4 mov [eax], edi
    CallAt(c, 0x004B09E0, 0x0049DADB);  // 0049DAD6 call 0x004B09E0
    c.esp = c.esp + 0x1Cu;  // 0049DADB add esp, 0x1C
loc_0049DADE:
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0049DADE mov byte ptr [esp+0x1C], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0049DAE3 mov byte ptr [esp+0x14], 0x00
loc_0049DAE8:
    Push(c, c.ecx);  // 0049DAE8 push ecx
    c.eax = c.esp;  // 0049DAE9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049DAEB mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0049DAEF mov [eax], edi
    CallAt(c, 0x0012B8D0, 0x0049DAF6);  // 0049DAF1 call 0x0012B8D0
    c.edx = R32(c.eax);  // 0049DAF6 mov edx, [eax]
    c.eax = R32(0x921D20u);  // 0049DAF8 mov eax, [0x00921D20]
    c.esp = c.esp + 0x4u;  // 0049DAFD add esp, 0x04
    if (c.edx == c.eax) goto loc_0049E099;  // 0049DB02 jz 0x0049E099
    Push(c, 0x7FA47Cu);  // 0049DB08 push 0x7FA47C
    Push(c, c.ecx);  // 0049DB0D push ecx
    c.eax = c.esp;  // 0049DB0E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049DB10 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049DB14 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049DB1B);  // 0049DB16 call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 0049DB1B add esp, 0x04
    Push(c, c.eax);  // 0049DB1E push eax
    CallAt(c, 0x0011D7C0, 0x0049DB24);  // 0049DB1F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0049DB24 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0049E099;  // 0049DB29 jnz 0x0049E099
    Push(c, 0x7F5C28u);  // 0049DB2F push 0x7F5C28
    Push(c, c.ecx);  // 0049DB34 push ecx
    c.eax = c.esp;  // 0049DB35 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049DB37 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049DB3B mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049DB42);  // 0049DB3D call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 0049DB42 add esp, 0x04
    Push(c, c.eax);  // 0049DB45 push eax
    CallAt(c, 0x0011D7C0, 0x0049DB4B);  // 0049DB46 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0049DB4B add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0049E099;  // 0049DB50 jnz 0x0049E099
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 0049DB56 mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) != 0) {  // 0049DB5C jz 0x0049DCD1
        c.eax = c.esp + 0x198u;  // 0049DB62 lea eax, [esp+0x198]
        Push(c, c.eax);  // 0049DB69 push eax
        c.ecx = c.ebp + 0xCu;  // 0049DB6A lea ecx, [ebp+0x0C]
        CallAt(c, 0x0011A170, 0x0049DB72);  // 0049DB6D call 0x0011A170
        c.ecx = c.esp + 0x10u;  // 0049DB72 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0049DB76 push ecx
        Push(c, c.eax);  // 0049DB77 push eax
        c.edx = c.esp + 0x360u;  // 0049DB78 lea edx, [esp+0x360]
        Push(c, c.edx);  // 0049DB7F push edx
        W32(c.esp + 0x430u, 0xBu);  // 0049DB80 mov dword ptr [esp+0x430], 0x0B
        W32(c.esp + 0x1Cu, 0x8AF9A2F2u);  // 0049DB8B mov dword ptr [esp+0x1C], 0x8AF9A2F2
        CallAt(c, 0x0011D8B0, 0x0049DB98);  // 0049DB93 call 0x0011D8B0
        c.ecx = R32(0x921D04u);  // 0049DB98 mov ecx, [0x00921D04]
        c.esp = c.esp + 0x8u;  // 0049DB9E add esp, 0x08
        Push(c, c.eax);  // 0049DBA1 push eax
        c.ecx = c.ecx + 0x19Cu;  // 0049DBA2 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0049DBAD);  // 0049DBA8 call 0x004641E0
        c.ecx = c.eax;  // 0049DBAD mov ecx, eax
        CallAt(c, 0x00461030, 0x0049DBB4);  // 0049DBAF call 0x00461030
        c.ebx = R32(c.eax);  // 0049DBB4 mov ebx, [eax]
        Push(c, c.ecx);  // 0049DBB6 push ecx
        c.eax = c.esp;  // 0049DBB7 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0049DBB9 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0049DBBD mov [eax], esi
        CallAt(c, 0x0012CBB0, 0x0049DBC4);  // 0049DBBF call 0x0012CBB0
        LoadSS(c, 0, R32(0x922EB8u));  // 0049DBC4 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 0049DBCC push eax
        c.eax = c.esp + 0x12Cu;  // 0049DBCD lea eax, [esp+0x12C]
        Push(c, c.eax);  // 0049DBD4 push eax
        Push(c, c.edi);  // 0049DBD5 push edi
        W32(c.esp + 0x134u, c.xmm[0].u[0]);  // 0049DBD6 movss [esp+0x134], xmm0
        W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0049DBDF movss [esp+0x138], xmm0
        W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 0049DBE8 movss [esp+0x13C], xmm0
        CallAt(c, R32(0x922620u), 0x0049DBF7);  // 0049DBF1 call [0x00922620]
        c.eax = R32(c.esp + 0x13Cu);  // 0049DBF7 mov eax, [esp+0x13C]
        c.ecx = R32(c.esp + 0x134u);  // 0049DBFE mov ecx, [esp+0x134]
        c.edx = R32(c.esp + 0x138u);  // 0049DC05 mov edx, [esp+0x138]
        c.esp = c.esp + 0xCu;  // 0049DC0C add esp, 0x0C
        W32(c.esp + 0x2E4u, c.eax);  // 0049DC0F mov [esp+0x2E4], eax
        c.eax = c.esp;  // 0049DC16 mov eax, esp
        W32(c.esp + 0x2DCu, c.ecx);  // 0049DC18 mov [esp+0x2DC], ecx
        W32(c.esp + 0x2E0u, c.edx);  // 0049DC1F mov [esp+0x2E0], edx
        W32(c.esp + 0x10u, c.esp);  // 0049DC26 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0049DC2A mov [eax], esi
        CallAt(c, 0x0012CBB0, 0x0049DC31);  // 0049DC2C call 0x0012CBB0
        LoadSS(c, 0, R32(0x922EB8u));  // 0049DC31 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 0049DC39 push eax
        c.ecx = c.esp + 0x54u;  // 0049DC3A lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0049DC3E push ecx
        Push(c, c.edi);  // 0049DC3F push edi
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0049DC40 movss [esp+0x5C], xmm0
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0049DC46 movss [esp+0x60], xmm0
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0049DC4C movss [esp+0x64], xmm0
        CallAt(c, R32(0x92261Cu), 0x0049DC58);  // 0049DC52 call [0x0092261C]
        c.edx = R32(c.esp + 0x5Cu);  // 0049DC58 mov edx, [esp+0x5C]
        c.eax = R32(c.esp + 0x60u);  // 0049DC5C mov eax, [esp+0x60]
        c.ecx = R32(c.esp + 0x64u);  // 0049DC60 mov ecx, [esp+0x64]
        Push(c, c.ebx);  // 0049DC64 push ebx
        W32(c.esp + 0x244u, c.edx);  // 0049DC65 mov [esp+0x244], edx
        c.edx = c.esp + 0x2ECu;  // 0049DC6C lea edx, [esp+0x2EC]
        Push(c, c.edx);  // 0049DC73 push edx
        W32(c.esp + 0x24Cu, c.eax);  // 0049DC74 mov [esp+0x24C], eax
        c.eax = c.esp + 0x248u;  // 0049DC7B lea eax, [esp+0x248]
        Push(c, c.eax);  // 0049DC82 push eax
        Push(c, 0x54E3B2B6u);  // 0049DC83 push 0x54E3B2B6
        Push(c, c.esi);  // 0049DC88 push esi
        W32(c.esp + 0x25Cu, c.ecx);  // 0049DC89 mov [esp+0x25C], ecx
        CallAt(c, R32(0x9224C0u), 0x0049DC96);  // 0049DC90 call [0x009224C0]
        c.esp = c.esp + 0x24u;  // 0049DC96 add esp, 0x24
        c.ecx = c.esp + 0x198u;  // 0049DC99 lea ecx, [esp+0x198]
        W32(c.esp + 0x424u, 0xFFFFFFFFu);  // 0049DCA0 mov dword ptr [esp+0x424], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0049DCB0);  // 0049DCAB call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0049DCB0 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0049DCB5 push eax
        Push(c, c.ecx);  // 0049DCB6 push ecx
        c.eax = c.esp;  // 0049DCB7 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0049DCB9 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0049DCBD mov [eax], esi
        CallAt(c, 0x0011E570, 0x0049DCC4);  // 0049DCBF call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0049DCC4 add esp, 0x08
        W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0049DCC7 mov byte ptr [esp+0x1C], 0x00
        goto loc_0049DAE8;  // 0049DCCC jmp 0x0049DAE8
    }
    Push(c, c.ecx);  // 0049DCD1 push ecx
    c.eax = c.esp;  // 0049DCD2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049DCD4 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0049DCD8 mov [eax], edi
    CallAt(c, 0x0012B8D0, 0x0049DCDF);  // 0049DCDA call 0x0012B8D0
    c.ecx = R32(c.eax);  // 0049DCDF mov ecx, [eax]
    c.eax = R32(0x8C6280u);  // 0049DCE1 mov eax, [0x008C6280]
    c.esp = c.esp + 0x4u;  // 0049DCE6 add esp, 0x04
    if (c.ecx == c.eax) {  // 0049DCEB jnz 0x0049DDBA
        c.edx = c.esp + 0x180u;  // 0049DCF1 lea edx, [esp+0x180]
        Push(c, c.edx);  // 0049DCF8 push edx
        c.ecx = c.ebp + 0xCu;  // 0049DCF9 lea ecx, [ebp+0x0C]
        CallAt(c, 0x0011A170, 0x0049DD01);  // 0049DCFC call 0x0011A170
        c.ecx = c.esp + 0x10u;  // 0049DD01 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0049DD05 push ecx
        Push(c, c.eax);  // 0049DD06 push eax
        c.edx = c.esp + 0x328u;  // 0049DD07 lea edx, [esp+0x328]
        Push(c, c.edx);  // 0049DD0E push edx
        W32(c.esp + 0x430u, 0xCu);  // 0049DD0F mov dword ptr [esp+0x430], 0x0C
        W32(c.esp + 0x1Cu, 0xE0D0EEA0u);  // 0049DD1A mov dword ptr [esp+0x1C], 0xE0D0EEA0
        CallAt(c, 0x0011D8B0, 0x0049DD27);  // 0049DD22 call 0x0011D8B0
        c.ecx = R32(0x921D04u);  // 0049DD27 mov ecx, [0x00921D04]
        c.esp = c.esp + 0x8u;  // 0049DD2D add esp, 0x08
        Push(c, c.eax);  // 0049DD30 push eax
        c.ecx = c.ecx + 0x19Cu;  // 0049DD31 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0049DD3C);  // 0049DD37 call 0x004641E0
        c.ecx = c.eax;  // 0049DD3C mov ecx, eax
        CallAt(c, 0x00461030, 0x0049DD43);  // 0049DD3E call 0x00461030
        c.ebx = R32(c.eax);  // 0049DD43 mov ebx, [eax]
        Push(c, c.ecx);  // 0049DD45 push ecx
        c.eax = c.esp;  // 0049DD46 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0049DD48 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0049DD4C mov [eax], esi
        CallAt(c, 0x0012CBB0, 0x0049DD53);  // 0049DD4E call 0x0012CBB0
        W32(c.esp + 0x14u, c.eax);  // 0049DD53 mov [esp+0x14], eax
        c.eax = c.esp;  // 0049DD57 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0049DD59 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0049DD5D mov [eax], esi
        CallAt(c, 0x0012CBB0, 0x0049DD64);  // 0049DD5F call 0x0012CBB0
        W32(c.esp + 0x10u, c.eax);  // 0049DD64 mov [esp+0x10], eax
        c.eax = R32(c.esp + 0x14u);  // 0049DD68 mov eax, [esp+0x14]
        Push(c, c.eax);  // 0049DD6C push eax
        c.ecx = c.ebp + 0x8u;  // 0049DD6D lea ecx, [ebp+0x08]
        Push(c, c.ecx);  // 0049DD70 push ecx
        c.edx = c.esp + 0x3C4u;  // 0049DD71 lea edx, [esp+0x3C4]
        Push(c, c.edx);  // 0049DD78 push edx
        CallAt(c, 0x0011A500, 0x0049DD7E);  // 0049DD79 call 0x0011A500
        W32(c.esp + 0x20u, c.eax);  // 0049DD7E mov [esp+0x20], eax
        c.eax = R32(c.esp + 0x1Cu);  // 0049DD82 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 0049DD86 push eax
        c.ecx = c.ebp + 0x8u;  // 0049DD87 lea ecx, [ebp+0x08]
        Push(c, c.ecx);  // 0049DD8A push ecx
        c.edx = c.esp + 0x3E8u;  // 0049DD8B lea edx, [esp+0x3E8]
        Push(c, c.edx);  // 0049DD92 push edx
        CallAt(c, 0x0011A4A0, 0x0049DD98);  // 0049DD93 call 0x0011A4A0
        c.ecx = R32(c.esp + 0x2Cu);  // 0049DD98 mov ecx, [esp+0x2C]
        Push(c, c.ebx);  // 0049DD9C push ebx
        Push(c, c.ecx);  // 0049DD9D push ecx
        Push(c, c.eax);  // 0049DD9E push eax
        Push(c, 0x54E3B2B6u);  // 0049DD9F push 0x54E3B2B6
        Push(c, c.esi);  // 0049DDA4 push esi
        CallAt(c, R32(0x9224C0u), 0x0049DDAB);  // 0049DDA5 call [0x009224C0]
        c.esp = c.esp + 0x30u;  // 0049DDAB add esp, 0x30
        c.ecx = c.esp + 0x180u;  // 0049DDAE lea ecx, [esp+0x180]
        goto loc_0049E647;  // 0049DDB5 jmp 0x0049E647
    }
    Push(c, c.ecx);  // 0049DDBA push ecx
    c.eax = c.esp;  // 0049DDBB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049DDBD mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0049DDC1 mov [eax], edi
    CallAt(c, 0x0012B8D0, 0x0049DDC8);  // 0049DDC3 call 0x0012B8D0
    c.edx = R32(c.eax);  // 0049DDC8 mov edx, [eax]
    c.eax = R32(0x8C6284u);  // 0049DDCA mov eax, [0x008C6284]
    c.esp = c.esp + 0x4u;  // 0049DDCF add esp, 0x04
    if (c.edx != c.eax) goto loc_0049DAE8;  // 0049DDD4 jnz 0x0049DAE8
    Push(c, 0x64u);  // 0049DDDA push 0x64
    CallAt(c, R32(0x92222Cu), 0x0049DDE2);  // 0049DDDC call [0x0092222C]
    c.ecx = 0u;  // 0049DDE2 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0049DDE4 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x46u)) ? 1u : 0u);  // 0049DDEA setl cl
    if (c.ecx != 0) goto loc_0049DFCB;  // 0049DDEF jnz 0x0049DFCB
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x14u)));  // 0049DDF5 mov cl, byte ptr [esp+0x14]
    if ((c.ecx & 0xFF) != 0) goto loc_0049DFCB;  // 0049DDFB jnz 0x0049DFCB
    c.ecx = 0u;  // 0049DE01 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x55u)) ? 1u : 0u);  // 0049DE06 setl cl
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0049DE09 mov byte ptr [esp+0x14], 0x01
    c.eax = c.ecx;  // 0049DE0E mov eax, ecx
    ua = c.eax;
    c.ecx = c.ebp + 0xCu;  // 0049DE12 lea ecx, [ebp+0x0C]
    if (ua != 0) {  // 0049DE15 jz 0x0049DEDE
        c.edx = c.esp + 0x1A0u;  // 0049DE1B lea edx, [esp+0x1A0]
        Push(c, c.edx);  // 0049DE22 push edx
        CallAt(c, 0x0011A170, 0x0049DE28);  // 0049DE23 call 0x0011A170
        c.ecx = c.esp + 0xCu;  // 0049DE28 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0049DE2C push ecx
        Push(c, c.eax);  // 0049DE2D push eax
        c.edx = c.esp + 0x348u;  // 0049DE2E lea edx, [esp+0x348]
        Push(c, c.edx);  // 0049DE35 push edx
        W32(c.esp + 0x430u, 0xEu);  // 0049DE36 mov dword ptr [esp+0x430], 0x0E
        W32(c.esp + 0x18u, 0x8A8B7C57u);  // 0049DE41 mov dword ptr [esp+0x18], 0x8A8B7C57
        CallAt(c, 0x0011D8B0, 0x0049DE4E);  // 0049DE49 call 0x0011D8B0
        c.ecx = R32(0x921D04u);  // 0049DE4E mov ecx, [0x00921D04]
        c.esp = c.esp + 0x8u;  // 0049DE54 add esp, 0x08
        Push(c, c.eax);  // 0049DE57 push eax
        c.ecx = c.ecx + 0x19Cu;  // 0049DE58 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0049DE63);  // 0049DE5E call 0x004641E0
        c.ecx = c.eax;  // 0049DE63 mov ecx, eax
        CallAt(c, 0x00461030, 0x0049DE6A);  // 0049DE65 call 0x00461030
        c.ebx = R32(c.eax);  // 0049DE6A mov ebx, [eax]
        Push(c, c.ecx);  // 0049DE6C push ecx
        c.eax = c.esp;  // 0049DE6D mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0049DE6F mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0049DE73 mov [eax], esi
        CallAt(c, 0x0012CBB0, 0x0049DE7A);  // 0049DE75 call 0x0012CBB0
        W32(c.esp + 0x10u, c.eax);  // 0049DE7A mov [esp+0x10], eax
        c.eax = c.esp;  // 0049DE7E mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0049DE80 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0049DE84 mov [eax], esi
        CallAt(c, 0x0012CBB0, 0x0049DE8B);  // 0049DE86 call 0x0012CBB0
        W32(c.esp + 0x14u, c.eax);  // 0049DE8B mov [esp+0x14], eax
        c.eax = R32(c.esp + 0x10u);  // 0049DE8F mov eax, [esp+0x10]
        Push(c, c.eax);  // 0049DE93 push eax
        c.ecx = c.ebp + 0x8u;  // 0049DE94 lea ecx, [ebp+0x08]
        Push(c, c.ecx);  // 0049DE97 push ecx
        c.edx = c.esp + 0x40Cu;  // 0049DE98 lea edx, [esp+0x40C]
        Push(c, c.edx);  // 0049DE9F push edx
        CallAt(c, 0x0011A500, 0x0049DEA5);  // 0049DEA0 call 0x0011A500
        W32(c.esp + 0x1Cu, c.eax);  // 0049DEA5 mov [esp+0x1C], eax
        c.eax = R32(c.esp + 0x20u);  // 0049DEA9 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0049DEAD push eax
        c.ecx = c.ebp + 0x8u;  // 0049DEAE lea ecx, [ebp+0x08]
        Push(c, c.ecx);  // 0049DEB1 push ecx
        c.edx = c.esp + 0x400u;  // 0049DEB2 lea edx, [esp+0x400]
        Push(c, c.edx);  // 0049DEB9 push edx
        CallAt(c, 0x0011A4A0, 0x0049DEBF);  // 0049DEBA call 0x0011A4A0
        c.ecx = R32(c.esp + 0x28u);  // 0049DEBF mov ecx, [esp+0x28]
        Push(c, c.ebx);  // 0049DEC3 push ebx
        Push(c, c.ecx);  // 0049DEC4 push ecx
        Push(c, c.eax);  // 0049DEC5 push eax
        Push(c, 0x54E3B2B6u);  // 0049DEC6 push 0x54E3B2B6
        Push(c, c.esi);  // 0049DECB push esi
        CallAt(c, R32(0x9224C0u), 0x0049DED2);  // 0049DECC call [0x009224C0]
        c.ecx = c.esp + 0x1D0u;  // 0049DED2 lea ecx, [esp+0x1D0]
        goto loc_0049DF9C;  // 0049DED9 jmp 0x0049DF9C
    }
    c.edx = c.esp + 0x188u;  // 0049DEDE lea edx, [esp+0x188]
    Push(c, c.edx);  // 0049DEE5 push edx
    CallAt(c, 0x0011A170, 0x0049DEEB);  // 0049DEE6 call 0x0011A170
    c.ecx = c.esp + 0xCu;  // 0049DEEB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0049DEEF push ecx
    Push(c, c.eax);  // 0049DEF0 push eax
    c.edx = c.esp + 0x35Cu;  // 0049DEF1 lea edx, [esp+0x35C]
    Push(c, c.edx);  // 0049DEF8 push edx
    W32(c.esp + 0x430u, 0xFu);  // 0049DEF9 mov dword ptr [esp+0x430], 0x0F
    W32(c.esp + 0x18u, 0x8A8B7C54u);  // 0049DF04 mov dword ptr [esp+0x18], 0x8A8B7C54
    CallAt(c, 0x0011D8B0, 0x0049DF11);  // 0049DF0C call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049DF11 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049DF17 add esp, 0x08
    Push(c, c.eax);  // 0049DF1A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049DF1B add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049DF26);  // 0049DF21 call 0x004641E0
    c.ecx = c.eax;  // 0049DF26 mov ecx, eax
    CallAt(c, 0x00461030, 0x0049DF2D);  // 0049DF28 call 0x00461030
    c.ebx = R32(c.eax);  // 0049DF2D mov ebx, [eax]
    Push(c, c.ecx);  // 0049DF2F push ecx
    c.eax = c.esp;  // 0049DF30 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049DF32 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049DF36 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049DF3D);  // 0049DF38 call 0x0012CBB0
    W32(c.esp + 0x10u, c.eax);  // 0049DF3D mov [esp+0x10], eax
    c.eax = c.esp;  // 0049DF41 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049DF43 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049DF47 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049DF4E);  // 0049DF49 call 0x0012CBB0
    W32(c.esp + 0x14u, c.eax);  // 0049DF4E mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x10u);  // 0049DF52 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0049DF56 push eax
    c.ecx = c.ebp + 0x8u;  // 0049DF57 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0049DF5A push ecx
    c.edx = c.esp + 0x3D0u;  // 0049DF5B lea edx, [esp+0x3D0]
    Push(c, c.edx);  // 0049DF62 push edx
    CallAt(c, 0x0011A500, 0x0049DF68);  // 0049DF63 call 0x0011A500
    W32(c.esp + 0x1Cu, c.eax);  // 0049DF68 mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x20u);  // 0049DF6C mov eax, [esp+0x20]
    Push(c, c.eax);  // 0049DF70 push eax
    c.ecx = c.ebp + 0x8u;  // 0049DF71 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0049DF74 push ecx
    c.edx = c.esp + 0x3F4u;  // 0049DF75 lea edx, [esp+0x3F4]
    Push(c, c.edx);  // 0049DF7C push edx
    CallAt(c, 0x0011A4A0, 0x0049DF82);  // 0049DF7D call 0x0011A4A0
    c.ecx = R32(c.esp + 0x28u);  // 0049DF82 mov ecx, [esp+0x28]
    Push(c, c.ebx);  // 0049DF86 push ebx
    Push(c, c.ecx);  // 0049DF87 push ecx
    Push(c, c.eax);  // 0049DF88 push eax
    Push(c, 0x54E3B2B6u);  // 0049DF89 push 0x54E3B2B6
    Push(c, c.esi);  // 0049DF8E push esi
    CallAt(c, R32(0x9224C0u), 0x0049DF95);  // 0049DF8F call [0x009224C0]
    c.ecx = c.esp + 0x1B8u;  // 0049DF95 lea ecx, [esp+0x1B8]
loc_0049DF9C:
    c.esp = c.esp + 0x30u;  // 0049DF9C add esp, 0x30
    W32(c.esp + 0x424u, 0xFFFFFFFFu);  // 0049DF9F mov dword ptr [esp+0x424], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049DFAF);  // 0049DFAA call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049DFAF mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049DFB4 push eax
    Push(c, c.ecx);  // 0049DFB5 push ecx
    c.eax = c.esp;  // 0049DFB6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049DFB8 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049DFBC mov [eax], esi
    CallAt(c, 0x0047AE90, 0x0049DFC3);  // 0049DFBE call 0x0047AE90
    c.esp = c.esp + 0x8u;  // 0049DFC3 add esp, 0x08
    goto loc_0049DAE8;  // 0049DFC6 jmp 0x0049DAE8
loc_0049DFCB:
    c.edx = c.esp + 0x170u;  // 0049DFCB lea edx, [esp+0x170]
    Push(c, c.edx);  // 0049DFD2 push edx
    c.ecx = c.ebp + 0xCu;  // 0049DFD3 lea ecx, [ebp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0049DFD6 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011A170, 0x0049DFE0);  // 0049DFDB call 0x0011A170
    c.ecx = c.esp + 0xCu;  // 0049DFE0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0049DFE4 push ecx
    Push(c, c.eax);  // 0049DFE5 push eax
    c.edx = c.esp + 0x364u;  // 0049DFE6 lea edx, [esp+0x364]
    Push(c, c.edx);  // 0049DFED push edx
    W32(c.esp + 0x430u, 0xDu);  // 0049DFEE mov dword ptr [esp+0x430], 0x0D
    W32(c.esp + 0x18u, 0xE0D0EEA0u);  // 0049DFF9 mov dword ptr [esp+0x18], 0xE0D0EEA0
    CallAt(c, 0x0011D8B0, 0x0049E006);  // 0049E001 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049E006 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049E00C add esp, 0x08
    Push(c, c.eax);  // 0049E00F push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049E010 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049E01B);  // 0049E016 call 0x004641E0
    c.ecx = c.eax;  // 0049E01B mov ecx, eax
    CallAt(c, 0x00461030, 0x0049E022);  // 0049E01D call 0x00461030
    c.ebx = R32(c.eax);  // 0049E022 mov ebx, [eax]
    Push(c, c.ecx);  // 0049E024 push ecx
    c.eax = c.esp;  // 0049E025 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049E027 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E02B mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E032);  // 0049E02D call 0x0012CBB0
    W32(c.esp + 0x10u, c.eax);  // 0049E032 mov [esp+0x10], eax
    c.eax = c.esp;  // 0049E036 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049E038 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049E03C mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E043);  // 0049E03E call 0x0012CBB0
    W32(c.esp + 0x14u, c.eax);  // 0049E043 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x10u);  // 0049E047 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0049E04B push eax
    c.ecx = c.ebp + 0x8u;  // 0049E04C lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0049E04F push ecx
    c.edx = c.esp + 0x400u;  // 0049E050 lea edx, [esp+0x400]
    Push(c, c.edx);  // 0049E057 push edx
    CallAt(c, 0x0011A500, 0x0049E05D);  // 0049E058 call 0x0011A500
    W32(c.esp + 0x1Cu, c.eax);  // 0049E05D mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x20u);  // 0049E061 mov eax, [esp+0x20]
    Push(c, c.eax);  // 0049E065 push eax
    c.ecx = c.ebp + 0x8u;  // 0049E066 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0049E069 push ecx
    c.edx = c.esp + 0x424u;  // 0049E06A lea edx, [esp+0x424]
    Push(c, c.edx);  // 0049E071 push edx
    CallAt(c, 0x0011A4A0, 0x0049E077);  // 0049E072 call 0x0011A4A0
    c.ecx = R32(c.esp + 0x28u);  // 0049E077 mov ecx, [esp+0x28]
    Push(c, c.ebx);  // 0049E07B push ebx
    Push(c, c.ecx);  // 0049E07C push ecx
    Push(c, c.eax);  // 0049E07D push eax
    Push(c, 0x54E3B2B6u);  // 0049E07E push 0x54E3B2B6
    Push(c, c.esi);  // 0049E083 push esi
    CallAt(c, R32(0x9224C0u), 0x0049E08A);  // 0049E084 call [0x009224C0]
    c.esp = c.esp + 0x30u;  // 0049E08A add esp, 0x30
    c.ecx = c.esp + 0x170u;  // 0049E08D lea ecx, [esp+0x170]
    goto loc_0049E647;  // 0049E094 jmp 0x0049E647
loc_0049E099:
    Push(c, 0x7FA47Cu);  // 0049E099 push 0x7FA47C
    Push(c, c.ecx);  // 0049E09E push ecx
    c.eax = c.esp;  // 0049E09F mov eax, esp
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0049E0A1 mov byte ptr [esp+0x24], 0x01
    W32(c.esp + 0x14u, c.esp);  // 0049E0A6 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049E0AA mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E0B1);  // 0049E0AC call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 0049E0B1 add esp, 0x04
    Push(c, c.eax);  // 0049E0B4 push eax
    CallAt(c, 0x0011D7C0, 0x0049E0BA);  // 0049E0B5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0049E0BA add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0049E0BF jz 0x0049E260
        c.edx = c.esp + 0x174u;  // 0049E0C5 lea edx, [esp+0x174]
        Push(c, c.edx);  // 0049E0CC push edx
        c.ecx = c.ebp + 0xCu;  // 0049E0CD lea ecx, [ebp+0x0C]
        CallAt(c, 0x0011A170, 0x0049E0D5);  // 0049E0D0 call 0x0011A170
        Push(c, c.eax);  // 0049E0D5 push eax
        c.eax = c.esp + 0x32Cu;  // 0049E0D6 lea eax, [esp+0x32C]
        Push(c, c.eax);  // 0049E0DD push eax
        W32(c.esp + 0x42Cu, 0x0u);  // 0049E0DE mov dword ptr [esp+0x42C], 0x00
        W32(c.esp + 0x14u, 0x8AA69263u);  // 0049E0E9 mov dword ptr [esp+0x14], 0x8AA69263
        CallAt(c, 0x0011D8B0, 0x0049E0F6);  // 0049E0F1 call 0x0011D8B0
        c.ecx = R32(0x921D04u);  // 0049E0F6 mov ecx, [0x00921D04]
        c.esp = c.esp + 0x8u;  // 0049E0FC add esp, 0x08
        Push(c, c.eax);  // 0049E0FF push eax
        c.ecx = c.ecx + 0x19Cu;  // 0049E100 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0049E10B);  // 0049E106 call 0x004641E0
        c.ecx = c.esp + 0xCu;  // 0049E10B lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0049E10F push ecx
        c.ebx = c.eax;  // 0049E110 mov ebx, eax
        c.edx = c.esp + 0x30u;  // 0049E112 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0049E116 push edx
        c.ecx = c.ebx;  // 0049E117 mov ecx, ebx
        CallAt(c, 0x0045E6D0, 0x0049E11E);  // 0049E119 call 0x0045E6D0
        c.ecx = R32(c.ebx + 0x8u);  // 0049E11E mov ecx, [ebx+0x08]
        c.eax = R32(c.esp + 0x2Cu);  // 0049E121 mov eax, [esp+0x2C]
        if (c.eax == c.ecx) {  // 0049E127 jnz 0x0049E15C
            c.eax = c.esp + 0x1E0u;  // 0049E129 lea eax, [esp+0x1E0]
            Push(c, c.eax);  // 0049E130 push eax
            c.ecx = c.esp + 0x39Cu;  // 0049E131 lea ecx, [esp+0x39C]
            Push(c, c.ecx);  // 0049E138 push ecx
            c.ecx = c.ebx;  // 0049E139 mov ecx, ebx
            W32(c.esp + 0x1E8u, 0x8AA69263u);  // 0049E13B mov dword ptr [esp+0x1E8], 0x8AA69263
            W32(c.esp + 0x1ECu, 0x0u);  // 0049E146 mov dword ptr [esp+0x1EC], 0x00
            CallAt(c, 0x004608A0, 0x0049E156);  // 0049E151 call 0x004608A0
            c.eax = R32(c.eax);  // 0049E156 mov eax, [eax]
            W32(c.esp + 0x2Cu, c.eax);  // 0049E158 mov [esp+0x2C], eax
        }
        c.ebx = R32(c.eax + 0xCu);  // 0049E15C mov ebx, [eax+0x0C]
        Push(c, c.ecx);  // 0049E15F push ecx
        c.eax = c.esp;  // 0049E160 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0049E162 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0049E166 mov [eax], esi
        CallAt(c, 0x0012CBB0, 0x0049E16D);  // 0049E168 call 0x0012CBB0
        LoadSS(c, 0, R32(0x922EB8u));  // 0049E16D movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 0049E175 push eax
        c.edx = c.esp + 0xFCu;  // 0049E176 lea edx, [esp+0xFC]
        Push(c, c.edx);  // 0049E17D push edx
        Push(c, c.edi);  // 0049E17E push edi
        W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 0049E17F movss [esp+0x104], xmm0
        W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 0049E188 movss [esp+0x108], xmm0
        W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 0049E191 movss [esp+0x10C], xmm0
        CallAt(c, R32(0x922620u), 0x0049E1A0);  // 0049E19A call [0x00922620]
        c.eax = R32(c.esp + 0x104u);  // 0049E1A0 mov eax, [esp+0x104]
        c.ecx = R32(c.esp + 0x108u);  // 0049E1A7 mov ecx, [esp+0x108]
        c.edx = R32(c.esp + 0x10Cu);  // 0049E1AE mov edx, [esp+0x10C]
        c.esp = c.esp + 0xCu;  // 0049E1B5 add esp, 0x0C
        W32(c.esp + 0x2ACu, c.eax);  // 0049E1B8 mov [esp+0x2AC], eax
        c.eax = c.esp;  // 0049E1BF mov eax, esp
        W32(c.esp + 0x2B0u, c.ecx);  // 0049E1C1 mov [esp+0x2B0], ecx
        W32(c.esp + 0x2B4u, c.edx);  // 0049E1C8 mov [esp+0x2B4], edx
        W32(c.esp + 0x10u, c.esp);  // 0049E1CF mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0049E1D3 mov [eax], esi
        CallAt(c, 0x0012CBB0, 0x0049E1DA);  // 0049E1D5 call 0x0012CBB0
        LoadSS(c, 0, R32(0x922EB8u));  // 0049E1DA movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 0049E1E2 push eax
        c.eax = c.esp + 0x9Cu;  // 0049E1E3 lea eax, [esp+0x9C]
        Push(c, c.eax);  // 0049E1EA push eax
        Push(c, c.edi);  // 0049E1EB push edi
        W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0049E1EC movss [esp+0xA4], xmm0
        W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 0049E1F5 movss [esp+0xA8], xmm0
        W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 0049E1FE movss [esp+0xAC], xmm0
        CallAt(c, R32(0x92261Cu), 0x0049E20D);  // 0049E207 call [0x0092261C]
        c.ecx = R32(c.esp + 0xA4u);  // 0049E20D mov ecx, [esp+0xA4]
        c.edx = R32(c.esp + 0xA8u);  // 0049E214 mov edx, [esp+0xA8]
        c.eax = R32(c.esp + 0xACu);  // 0049E21B mov eax, [esp+0xAC]
        Push(c, c.ebx);  // 0049E222 push ebx
        W32(c.esp + 0x25Cu, c.ecx);  // 0049E223 mov [esp+0x25C], ecx
        c.ecx = c.esp + 0x2BCu;  // 0049E22A lea ecx, [esp+0x2BC]
        Push(c, c.ecx);  // 0049E231 push ecx
        W32(c.esp + 0x264u, c.edx);  // 0049E232 mov [esp+0x264], edx
        c.edx = c.esp + 0x260u;  // 0049E239 lea edx, [esp+0x260]
        Push(c, c.edx);  // 0049E240 push edx
        Push(c, 0x54E3B2B6u);  // 0049E241 push 0x54E3B2B6
        Push(c, c.esi);  // 0049E246 push esi
        W32(c.esp + 0x274u, c.eax);  // 0049E247 mov [esp+0x274], eax
        CallAt(c, R32(0x9224C0u), 0x0049E254);  // 0049E24E call [0x009224C0]
        c.ecx = c.esp + 0x198u;  // 0049E254 lea ecx, [esp+0x198]
        goto loc_0049E644;  // 0049E25B jmp 0x0049E644
    }
    Push(c, c.edi);  // 0049E260 push edi
    CallAt(c, R32(0x922B38u), 0x0049E267);  // 0049E261 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0049E267 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 0049E26D add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0049E270 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0049E272 fstp st0
    if (da > db) {  // 0049E274 jbe 0x0049E27D
        c.eax = 0x1u;  // 0049E276 mov eax, 0x01
        goto loc_0049E27F;  // 0049E27B jmp 0x0049E27F
    }
    c.eax = 0u;  // 0049E27D xor eax, eax
loc_0049E27F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0049E27F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0049E28A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0049E673;  // 0049E28E jnp 0x0049E673
loc_0049E294:
    Push(c, c.edi);  // 0049E294 push edi
    CallAt(c, R32(0x922B38u), 0x0049E29B);  // 0049E295 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0049E29B fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 0049E2A1 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0049E2A4 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0049E2A6 fstp st0
    if (da > db) {  // 0049E2A8 jbe 0x0049E2B1
        c.eax = 0x1u;  // 0049E2AA mov eax, 0x01
        goto loc_0049E2B3;  // 0049E2AF jmp 0x0049E2B3
    }
    c.eax = 0u;  // 0049E2B1 xor eax, eax
loc_0049E2B3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0049E2B3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0049E2BE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0049E4AE;  // 0049E2C2 jnp 0x0049E4AE
    Push(c, c.ecx);  // 0049E2C8 push ecx
    c.eax = c.esp;  // 0049E2C9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049E2CB mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0049E2CF mov [eax], edi
    CallAt(c, 0x0012B8D0, 0x0049E2D6);  // 0049E2D1 call 0x0012B8D0
    c.eax = R32(c.eax);  // 0049E2D6 mov eax, [eax]
    c.ecx = R32(0x921D20u);  // 0049E2D8 mov ecx, [0x00921D20]
    c.esp = c.esp + 0x4u;  // 0049E2DE add esp, 0x04
    if (c.eax != c.ecx) goto loc_0049E4AE;  // 0049E2E3 jnz 0x0049E4AE
    c.ecx = c.esp + 0x17Cu;  // 0049E2E9 lea ecx, [esp+0x17C]
    Push(c, c.ecx);  // 0049E2F0 push ecx
    c.ecx = c.ebp + 0xCu;  // 0049E2F1 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049E2F9);  // 0049E2F4 call 0x0011A170
    Push(c, c.eax);  // 0049E2F9 push eax
    c.edx = c.esp + 0x354u;  // 0049E2FA lea edx, [esp+0x354]
    Push(c, c.edx);  // 0049E301 push edx
    W32(c.esp + 0x42Cu, 0x1u);  // 0049E302 mov dword ptr [esp+0x42C], 0x01
    W32(c.esp + 0x14u, 0x3453EC23u);  // 0049E30D mov dword ptr [esp+0x14], 0x3453EC23
    CallAt(c, 0x0011D8B0, 0x0049E31A);  // 0049E315 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049E31A mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049E320 add esp, 0x08
    Push(c, c.eax);  // 0049E323 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049E324 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049E32F);  // 0049E32A call 0x004641E0
    c.ebx = c.eax;  // 0049E32F mov ebx, eax
    c.eax = c.esp + 0xCu;  // 0049E331 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0049E335 push eax
    c.ecx = c.esp + 0x3Cu;  // 0049E336 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0049E33A push ecx
    c.ecx = c.ebx;  // 0049E33B mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049E342);  // 0049E33D call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049E342 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x38u);  // 0049E345 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 0049E34B jnz 0x0049E380
        c.edx = c.esp + 0x1D0u;  // 0049E34D lea edx, [esp+0x1D0]
        Push(c, c.edx);  // 0049E354 push edx
        c.eax = c.esp + 0x3B4u;  // 0049E355 lea eax, [esp+0x3B4]
        Push(c, c.eax);  // 0049E35C push eax
        c.ecx = c.ebx;  // 0049E35D mov ecx, ebx
        W32(c.esp + 0x1D8u, 0x3453EC23u);  // 0049E35F mov dword ptr [esp+0x1D8], 0x3453EC23
        W32(c.esp + 0x1DCu, 0x0u);  // 0049E36A mov dword ptr [esp+0x1DC], 0x00
        CallAt(c, 0x004608A0, 0x0049E37A);  // 0049E375 call 0x004608A0
        c.eax = R32(c.eax);  // 0049E37A mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 0049E37C mov [esp+0x38], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049E380 mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049E383 push ecx
    c.eax = c.esp;  // 0049E384 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049E386 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E38A mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E391);  // 0049E38C call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049E391 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049E399 push eax
    c.ecx = c.esp + 0x15Cu;  // 0049E39A lea ecx, [esp+0x15C]
    Push(c, c.ecx);  // 0049E3A1 push ecx
    Push(c, c.edi);  // 0049E3A2 push edi
    W32(c.esp + 0x164u, c.xmm[0].u[0]);  // 0049E3A3 movss [esp+0x164], xmm0
    W32(c.esp + 0x168u, c.xmm[0].u[0]);  // 0049E3AC movss [esp+0x168], xmm0
    W32(c.esp + 0x16Cu, c.xmm[0].u[0]);  // 0049E3B5 movss [esp+0x16C], xmm0
    CallAt(c, R32(0x922620u), 0x0049E3C4);  // 0049E3BE call [0x00922620]
    c.eax = R32(c.esp + 0x168u);  // 0049E3C4 mov eax, [esp+0x168]
    c.edx = R32(c.esp + 0x164u);  // 0049E3CB mov edx, [esp+0x164]
    c.ecx = R32(c.esp + 0x16Cu);  // 0049E3D2 mov ecx, [esp+0x16C]
    c.esp = c.esp + 0xCu;  // 0049E3D9 add esp, 0x0C
    W32(c.esp + 0x310u, c.eax);  // 0049E3DC mov [esp+0x310], eax
    c.eax = c.esp;  // 0049E3E3 mov eax, esp
    W32(c.esp + 0x30Cu, c.edx);  // 0049E3E5 mov [esp+0x30C], edx
    W32(c.esp + 0x314u, c.ecx);  // 0049E3EC mov [esp+0x314], ecx
    W32(c.esp + 0x10u, c.esp);  // 0049E3F3 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E3F7 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E3FE);  // 0049E3F9 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049E3FE movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049E406 push eax
    c.edx = c.esp + 0xB4u;  // 0049E407 lea edx, [esp+0xB4]
    Push(c, c.edx);  // 0049E40E push edx
    Push(c, c.edi);  // 0049E40F push edi
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0049E410 movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0049E419 movss [esp+0xC0], xmm0
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 0049E422 movss [esp+0xC4], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049E431);  // 0049E42B call [0x0092261C]
    c.eax = R32(c.esp + 0xBCu);  // 0049E431 mov eax, [esp+0xBC]
    c.ecx = R32(c.esp + 0xC0u);  // 0049E438 mov ecx, [esp+0xC0]
    c.edx = R32(c.esp + 0xC4u);  // 0049E43F mov edx, [esp+0xC4]
    Push(c, c.ebx);  // 0049E446 push ebx
    W32(c.esp + 0x274u, c.eax);  // 0049E447 mov [esp+0x274], eax
    c.eax = c.esp + 0x31Cu;  // 0049E44E lea eax, [esp+0x31C]
    Push(c, c.eax);  // 0049E455 push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 0049E456 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 0049E45D lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 0049E464 push ecx
    Push(c, 0x54E3B2B6u);  // 0049E465 push 0x54E3B2B6
    Push(c, c.esi);  // 0049E46A push esi
    W32(c.esp + 0x28Cu, c.edx);  // 0049E46B mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x0049E478);  // 0049E472 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049E478 add esp, 0x24
    c.ecx = c.esp + 0x17Cu;  // 0049E47B lea ecx, [esp+0x17C]
    W32(c.esp + 0x424u, 0xFFFFFFFFu);  // 0049E482 mov dword ptr [esp+0x424], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049E492);  // 0049E48D call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049E492 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049E497 push eax
    Push(c, c.ecx);  // 0049E498 push ecx
    c.eax = c.esp;  // 0049E499 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049E49B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049E49F mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049E4A6);  // 0049E4A1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049E4A6 add esp, 0x08
    goto loc_0049E294;  // 0049E4A9 jmp 0x0049E294
loc_0049E4AE:
    c.edx = c.esp + 0x184u;  // 0049E4AE lea edx, [esp+0x184]
    Push(c, c.edx);  // 0049E4B5 push edx
    c.ecx = c.ebp + 0xCu;  // 0049E4B6 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049E4BE);  // 0049E4B9 call 0x0011A170
    Push(c, c.eax);  // 0049E4BE push eax
    c.eax = c.esp + 0x334u;  // 0049E4BF lea eax, [esp+0x334]
    Push(c, c.eax);  // 0049E4C6 push eax
    W32(c.esp + 0x42Cu, 0x2u);  // 0049E4C7 mov dword ptr [esp+0x42C], 0x02
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 0049E4D2 mov dword ptr [esp+0x14], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x0049E4DF);  // 0049E4DA call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049E4DF mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049E4E5 add esp, 0x08
    Push(c, c.eax);  // 0049E4E8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049E4E9 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049E4F4);  // 0049E4EF call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 0049E4F4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0049E4F8 push ecx
    c.ebx = c.eax;  // 0049E4F9 mov ebx, eax
    c.edx = c.esp + 0x44u;  // 0049E4FB lea edx, [esp+0x44]
    Push(c, c.edx);  // 0049E4FF push edx
    c.ecx = c.ebx;  // 0049E500 mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049E507);  // 0049E502 call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049E507 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x40u);  // 0049E50A mov eax, [esp+0x40]
    if (c.eax == c.ecx) {  // 0049E510 jnz 0x0049E545
        c.eax = c.esp + 0x1D8u;  // 0049E512 lea eax, [esp+0x1D8]
        Push(c, c.eax);  // 0049E519 push eax
        c.ecx = c.esp + 0x38Cu;  // 0049E51A lea ecx, [esp+0x38C]
        Push(c, c.ecx);  // 0049E521 push ecx
        c.ecx = c.ebx;  // 0049E522 mov ecx, ebx
        W32(c.esp + 0x1E0u, 0x8BD5B2F2u);  // 0049E524 mov dword ptr [esp+0x1E0], 0x8BD5B2F2
        W32(c.esp + 0x1E4u, 0x0u);  // 0049E52F mov dword ptr [esp+0x1E4], 0x00
        CallAt(c, 0x004608A0, 0x0049E53F);  // 0049E53A call 0x004608A0
        c.eax = R32(c.eax);  // 0049E53F mov eax, [eax]
        W32(c.esp + 0x40u, c.eax);  // 0049E541 mov [esp+0x40], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049E545 mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049E548 push ecx
    c.eax = c.esp;  // 0049E549 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049E54B mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E54F mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E556);  // 0049E551 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049E556 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049E55E push eax
    c.edx = c.esp + 0x114u;  // 0049E55F lea edx, [esp+0x114]
    Push(c, c.edx);  // 0049E566 push edx
    Push(c, c.edi);  // 0049E567 push edi
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 0049E568 movss [esp+0x11C], xmm0
    W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 0049E571 movss [esp+0x120], xmm0
    W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 0049E57A movss [esp+0x124], xmm0
    CallAt(c, R32(0x922620u), 0x0049E589);  // 0049E583 call [0x00922620]
    c.eax = R32(c.esp + 0x11Cu);  // 0049E589 mov eax, [esp+0x11C]
    c.ecx = R32(c.esp + 0x120u);  // 0049E590 mov ecx, [esp+0x120]
    c.edx = R32(c.esp + 0x124u);  // 0049E597 mov edx, [esp+0x124]
    c.esp = c.esp + 0xCu;  // 0049E59E add esp, 0x0C
    W32(c.esp + 0x204u, c.eax);  // 0049E5A1 mov [esp+0x204], eax
    c.eax = c.esp;  // 0049E5A8 mov eax, esp
    W32(c.esp + 0x208u, c.ecx);  // 0049E5AA mov [esp+0x208], ecx
    W32(c.esp + 0x20Cu, c.edx);  // 0049E5B1 mov [esp+0x20C], edx
    W32(c.esp + 0x10u, c.esp);  // 0049E5B8 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E5BC mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E5C3);  // 0049E5BE call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049E5C3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049E5CB push eax
    c.eax = c.esp + 0xCCu;  // 0049E5CC lea eax, [esp+0xCC]
    Push(c, c.eax);  // 0049E5D3 push eax
    Push(c, c.edi);  // 0049E5D4 push edi
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 0049E5D5 movss [esp+0xD4], xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0049E5DE movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 0049E5E7 movss [esp+0xDC], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049E5F6);  // 0049E5F0 call [0x0092261C]
    c.ecx = R32(c.esp + 0xD4u);  // 0049E5F6 mov ecx, [esp+0xD4]
    c.edx = R32(c.esp + 0xD8u);  // 0049E5FD mov edx, [esp+0xD8]
    c.eax = R32(c.esp + 0xDCu);  // 0049E604 mov eax, [esp+0xDC]
    Push(c, c.ebx);  // 0049E60B push ebx
    W32(c.esp + 0x28Cu, c.ecx);  // 0049E60C mov [esp+0x28C], ecx
    c.ecx = c.esp + 0x214u;  // 0049E613 lea ecx, [esp+0x214]
    Push(c, c.ecx);  // 0049E61A push ecx
    W32(c.esp + 0x294u, c.edx);  // 0049E61B mov [esp+0x294], edx
    c.edx = c.esp + 0x290u;  // 0049E622 lea edx, [esp+0x290]
    Push(c, c.edx);  // 0049E629 push edx
    Push(c, 0x54E3B2B6u);  // 0049E62A push 0x54E3B2B6
    Push(c, c.esi);  // 0049E62F push esi
    W32(c.esp + 0x2A4u, c.eax);  // 0049E630 mov [esp+0x2A4], eax
    CallAt(c, R32(0x9224C0u), 0x0049E63D);  // 0049E637 call [0x009224C0]
    c.ecx = c.esp + 0x1A8u;  // 0049E63D lea ecx, [esp+0x1A8]
loc_0049E644:
    c.esp = c.esp + 0x24u;  // 0049E644 add esp, 0x24
loc_0049E647:
    W32(c.esp + 0x424u, 0xFFFFFFFFu);  // 0049E647 mov dword ptr [esp+0x424], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049E657);  // 0049E652 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049E657 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049E65C push eax
    Push(c, c.ecx);  // 0049E65D push ecx
    c.eax = c.esp;  // 0049E65E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049E660 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049E664 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049E66B);  // 0049E666 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049E66B add esp, 0x08
    goto loc_0049DAE8;  // 0049E66E jmp 0x0049DAE8
loc_0049E673:
    Push(c, c.edi);  // 0049E673 push edi
    CallAt(c, R32(0x922B38u), 0x0049E67A);  // 0049E674 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0049E67A fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0049E680 fxch st1
    c.esp = c.esp + 0x4u;  // 0049E682 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0049E685 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0049E687 fstp st0
    if (da > db) {  // 0049E689 jbe 0x0049E692
        c.eax = 0x1u;  // 0049E68B mov eax, 0x01
        goto loc_0049E694;  // 0049E690 jmp 0x0049E694
    }
    c.eax = 0u;  // 0049E692 xor eax, eax
loc_0049E694:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0049E694 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0049E69F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0049F327;  // 0049E6A3 jnp 0x0049F327
    Push(c, c.ecx);  // 0049E6A9 push ecx
    c.eax = c.esp;  // 0049E6AA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049E6AC mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0049E6B0 mov [eax], edi
    CallAt(c, 0x00129400, 0x0049E6B7);  // 0049E6B2 call 0x00129400
    c.ecx = R32(c.eax);  // 0049E6B7 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0049E6B9 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_0049EBFB;  // 0049E6C2 jnz 0x0049EBFB
    c.eax = c.esp + 0x18Cu;  // 0049E6C8 lea eax, [esp+0x18C]
    Push(c, c.eax);  // 0049E6CF push eax
    c.ecx = c.ebp + 0xCu;  // 0049E6D0 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049E6D8);  // 0049E6D3 call 0x0011A170
    Push(c, c.eax);  // 0049E6D8 push eax
    c.ecx = c.esp + 0x34Cu;  // 0049E6D9 lea ecx, [esp+0x34C]
    Push(c, c.ecx);  // 0049E6E0 push ecx
    W32(c.esp + 0x42Cu, 0x3u);  // 0049E6E1 mov dword ptr [esp+0x42C], 0x03
    W32(c.esp + 0x14u, 0x95F5DF60u);  // 0049E6EC mov dword ptr [esp+0x14], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x0049E6F9);  // 0049E6F4 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049E6F9 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049E6FF add esp, 0x08
    Push(c, c.eax);  // 0049E702 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049E703 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049E70E);  // 0049E709 call 0x004641E0
    c.ebx = c.eax;  // 0049E70E mov ebx, eax
    c.edx = c.esp + 0xCu;  // 0049E710 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0049E714 push edx
    c.eax = c.esp + 0x4Cu;  // 0049E715 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0049E719 push eax
    c.ecx = c.ebx;  // 0049E71A mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049E721);  // 0049E71C call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049E721 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x48u);  // 0049E724 mov eax, [esp+0x48]
    if (c.eax == c.ecx) {  // 0049E72A jnz 0x0049E75F
        c.ecx = c.esp + 0x1E8u;  // 0049E72C lea ecx, [esp+0x1E8]
        Push(c, c.ecx);  // 0049E733 push ecx
        c.edx = c.esp + 0x3ACu;  // 0049E734 lea edx, [esp+0x3AC]
        Push(c, c.edx);  // 0049E73B push edx
        c.ecx = c.ebx;  // 0049E73C mov ecx, ebx
        W32(c.esp + 0x1F0u, 0x95F5DF60u);  // 0049E73E mov dword ptr [esp+0x1F0], 0x95F5DF60
        W32(c.esp + 0x1F4u, 0x0u);  // 0049E749 mov dword ptr [esp+0x1F4], 0x00
        CallAt(c, 0x004608A0, 0x0049E759);  // 0049E754 call 0x004608A0
        c.eax = R32(c.eax);  // 0049E759 mov eax, [eax]
        W32(c.esp + 0x48u, c.eax);  // 0049E75B mov [esp+0x48], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049E75F mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049E762 push ecx
    c.eax = c.esp;  // 0049E763 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049E765 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E769 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E770);  // 0049E76B call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049E770 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049E778 push eax
    c.eax = c.esp + 0x144u;  // 0049E779 lea eax, [esp+0x144]
    Push(c, c.eax);  // 0049E780 push eax
    Push(c, c.edi);  // 0049E781 push edi
    W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 0049E782 movss [esp+0x14C], xmm0
    W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 0049E78B movss [esp+0x150], xmm0
    W32(c.esp + 0x154u, c.xmm[0].u[0]);  // 0049E794 movss [esp+0x154], xmm0
    CallAt(c, R32(0x922620u), 0x0049E7A3);  // 0049E79D call [0x00922620]
    c.eax = R32(c.esp + 0x154u);  // 0049E7A3 mov eax, [esp+0x154]
    c.ecx = R32(c.esp + 0x14Cu);  // 0049E7AA mov ecx, [esp+0x14C]
    c.edx = R32(c.esp + 0x150u);  // 0049E7B1 mov edx, [esp+0x150]
    c.esp = c.esp + 0xCu;  // 0049E7B8 add esp, 0x0C
    W32(c.esp + 0x2FCu, c.eax);  // 0049E7BB mov [esp+0x2FC], eax
    c.eax = c.esp;  // 0049E7C2 mov eax, esp
    W32(c.esp + 0x2F4u, c.ecx);  // 0049E7C4 mov [esp+0x2F4], ecx
    W32(c.esp + 0x2F8u, c.edx);  // 0049E7CB mov [esp+0x2F8], edx
    W32(c.esp + 0x10u, c.esp);  // 0049E7D2 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E7D6 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E7DD);  // 0049E7D8 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049E7DD movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049E7E5 push eax
    c.ecx = c.esp + 0xE4u;  // 0049E7E6 lea ecx, [esp+0xE4]
    Push(c, c.ecx);  // 0049E7ED push ecx
    Push(c, c.edi);  // 0049E7EE push edi
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 0049E7EF movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 0049E7F8 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 0049E801 movss [esp+0xF4], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049E810);  // 0049E80A call [0x0092261C]
    c.edx = R32(c.esp + 0xECu);  // 0049E810 mov edx, [esp+0xEC]
    c.eax = R32(c.esp + 0xF0u);  // 0049E817 mov eax, [esp+0xF0]
    c.ecx = R32(c.esp + 0xF4u);  // 0049E81E mov ecx, [esp+0xF4]
    Push(c, c.ebx);  // 0049E825 push ebx
    W32(c.esp + 0x2A4u, c.edx);  // 0049E826 mov [esp+0x2A4], edx
    c.edx = c.esp + 0x304u;  // 0049E82D lea edx, [esp+0x304]
    Push(c, c.edx);  // 0049E834 push edx
    W32(c.esp + 0x2ACu, c.eax);  // 0049E835 mov [esp+0x2AC], eax
    c.eax = c.esp + 0x2A8u;  // 0049E83C lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 0049E843 push eax
    Push(c, 0x54E3B2B6u);  // 0049E844 push 0x54E3B2B6
    Push(c, c.esi);  // 0049E849 push esi
    W32(c.esp + 0x2BCu, c.ecx);  // 0049E84A mov [esp+0x2BC], ecx
    CallAt(c, R32(0x9224C0u), 0x0049E857);  // 0049E851 call [0x009224C0]
    c.ecx = c.esp + 0x1B0u;  // 0049E857 lea ecx, [esp+0x1B0]
loc_0049E85E:
    c.esp = c.esp + 0x24u;  // 0049E85E add esp, 0x24
    W32(c.esp + 0x424u, 0xFFFFFFFFu);  // 0049E861 mov dword ptr [esp+0x424], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049E871);  // 0049E86C call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049E871 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049E876 push eax
    Push(c, c.ecx);  // 0049E877 push ecx
    c.eax = c.esp;  // 0049E878 mov eax, esp
    W32(c.eax, c.esi);  // 0049E87A mov [eax], esi
    W32(c.esp + 0x14u, c.esp);  // 0049E87C mov [esp+0x14], esp
    CallAt(c, 0x0011E570, 0x0049E885);  // 0049E880 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049E885 add esp, 0x08
    Push(c, c.ecx);  // 0049E888 push ecx
    c.eax = c.esp;  // 0049E889 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049E88B mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0049E88F mov [eax], edi
    CallAt(c, 0x00129400, 0x0049E896);  // 0049E891 call 0x00129400
    c.ecx = R32(c.eax);  // 0049E896 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0049E898 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_0049EA60;  // 0049E8A1 jnz 0x0049EA60
    Push(c, c.edi);  // 0049E8A7 push edi
    CallAt(c, R32(0x922B38u), 0x0049E8AE);  // 0049E8A8 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0049E8AE fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0049E8B4 fxch st1
    c.esp = c.esp + 0x4u;  // 0049E8B6 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0049E8B9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0049E8BB fstp st0
    if (da > db) {  // 0049E8BD jbe 0x0049E8C6
        c.eax = 0x1u;  // 0049E8BF mov eax, 0x01
        goto loc_0049E8C8;  // 0049E8C4 jmp 0x0049E8C8
    }
    c.eax = 0u;  // 0049E8C6 xor eax, eax
loc_0049E8C8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0049E8C8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0049E8D3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0049EA60;  // 0049E8D7 jnp 0x0049EA60
    c.ecx = c.esp + 0x194u;  // 0049E8DD lea ecx, [esp+0x194]
    Push(c, c.ecx);  // 0049E8E4 push ecx
    c.ecx = c.ebp + 0xCu;  // 0049E8E5 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049E8ED);  // 0049E8E8 call 0x0011A170
    Push(c, c.eax);  // 0049E8ED push eax
    c.edx = c.esp + 0x33Cu;  // 0049E8EE lea edx, [esp+0x33C]
    Push(c, c.edx);  // 0049E8F5 push edx
    W32(c.esp + 0x42Cu, 0x4u);  // 0049E8F6 mov dword ptr [esp+0x42C], 0x04
    W32(c.esp + 0x14u, 0x8BA57D74u);  // 0049E901 mov dword ptr [esp+0x14], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x0049E90E);  // 0049E909 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049E90E mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049E914 add esp, 0x08
    Push(c, c.eax);  // 0049E917 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049E918 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049E923);  // 0049E91E call 0x004641E0
    c.ebx = c.eax;  // 0049E923 mov ebx, eax
    c.eax = c.esp + 0xCu;  // 0049E925 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0049E929 push eax
    c.ecx = c.esp + 0x48u;  // 0049E92A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0049E92E push ecx
    c.ecx = c.ebx;  // 0049E92F mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049E936);  // 0049E931 call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049E936 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x44u);  // 0049E939 mov eax, [esp+0x44]
    if (c.eax == c.ecx) {  // 0049E93F jnz 0x0049E974
        c.edx = c.esp + 0x1F8u;  // 0049E941 lea edx, [esp+0x1F8]
        Push(c, c.edx);  // 0049E948 push edx
        c.eax = c.esp + 0x364u;  // 0049E949 lea eax, [esp+0x364]
        Push(c, c.eax);  // 0049E950 push eax
        c.ecx = c.ebx;  // 0049E951 mov ecx, ebx
        W32(c.esp + 0x200u, 0x8BA57D74u);  // 0049E953 mov dword ptr [esp+0x200], 0x8BA57D74
        W32(c.esp + 0x204u, 0x0u);  // 0049E95E mov dword ptr [esp+0x204], 0x00
        CallAt(c, 0x004608A0, 0x0049E96E);  // 0049E969 call 0x004608A0
        c.eax = R32(c.eax);  // 0049E96E mov eax, [eax]
        W32(c.esp + 0x44u, c.eax);  // 0049E970 mov [esp+0x44], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049E974 mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049E977 push ecx
    c.eax = c.esp;  // 0049E978 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049E97A mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E97E mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E985);  // 0049E980 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049E985 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049E98D push eax
    c.ecx = c.esp + 0x60u;  // 0049E98E lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0049E992 push ecx
    Push(c, c.edi);  // 0049E993 push edi
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0049E994 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0049E99A movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0049E9A0 movss [esp+0x70], xmm0
    CallAt(c, R32(0x922620u), 0x0049E9AC);  // 0049E9A6 call [0x00922620]
    c.eax = R32(c.esp + 0x6Cu);  // 0049E9AC mov eax, [esp+0x6C]
    c.edx = R32(c.esp + 0x68u);  // 0049E9B0 mov edx, [esp+0x68]
    c.ecx = R32(c.esp + 0x70u);  // 0049E9B4 mov ecx, [esp+0x70]
    c.esp = c.esp + 0xCu;  // 0049E9B8 add esp, 0x0C
    W32(c.esp + 0x214u, c.eax);  // 0049E9BB mov [esp+0x214], eax
    c.eax = c.esp;  // 0049E9C2 mov eax, esp
    W32(c.esp + 0x210u, c.edx);  // 0049E9C4 mov [esp+0x210], edx
    W32(c.esp + 0x218u, c.ecx);  // 0049E9CB mov [esp+0x218], ecx
    W32(c.esp + 0x10u, c.esp);  // 0049E9D2 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049E9D6 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049E9DD);  // 0049E9D8 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049E9DD movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049E9E5 push eax
    c.edx = c.esp + 0x78u;  // 0049E9E6 lea edx, [esp+0x78]
    Push(c, c.edx);  // 0049E9EA push edx
    Push(c, c.edi);  // 0049E9EB push edi
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0049E9EC movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0049E9F5 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0049E9FE movss [esp+0x88], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049EA0D);  // 0049EA07 call [0x0092261C]
    c.eax = R32(c.esp + 0x80u);  // 0049EA0D mov eax, [esp+0x80]
    c.ecx = R32(c.esp + 0x84u);  // 0049EA14 mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 0049EA1B mov edx, [esp+0x88]
    Push(c, c.ebx);  // 0049EA22 push ebx
    W32(c.esp + 0x238u, c.eax);  // 0049EA23 mov [esp+0x238], eax
    c.eax = c.esp + 0x220u;  // 0049EA2A lea eax, [esp+0x220]
    Push(c, c.eax);  // 0049EA31 push eax
    W32(c.esp + 0x240u, c.ecx);  // 0049EA32 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 0049EA39 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 0049EA40 push ecx
    Push(c, 0x54E3B2B6u);  // 0049EA41 push 0x54E3B2B6
    Push(c, c.esi);  // 0049EA46 push esi
    W32(c.esp + 0x250u, c.edx);  // 0049EA47 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x0049EA54);  // 0049EA4E call [0x009224C0]
    c.ecx = c.esp + 0x1B8u;  // 0049EA54 lea ecx, [esp+0x1B8]
    goto loc_0049E85E;  // 0049EA5B jmp 0x0049E85E
loc_0049EA60:
    c.edx = c.esp + 0x19Cu;  // 0049EA60 lea edx, [esp+0x19C]
    Push(c, c.edx);  // 0049EA67 push edx
    c.ecx = c.ebp + 0xCu;  // 0049EA68 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049EA70);  // 0049EA6B call 0x0011A170
    Push(c, c.eax);  // 0049EA70 push eax
    c.eax = c.esp + 0x328u;  // 0049EA71 lea eax, [esp+0x328]
    Push(c, c.eax);  // 0049EA78 push eax
    W32(c.esp + 0x42Cu, 0x5u);  // 0049EA79 mov dword ptr [esp+0x42C], 0x05
    W32(c.esp + 0x14u, 0xBEBBF706u);  // 0049EA84 mov dword ptr [esp+0x14], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x0049EA91);  // 0049EA8C call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049EA91 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049EA97 add esp, 0x08
    Push(c, c.eax);  // 0049EA9A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049EA9B add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049EAA6);  // 0049EAA1 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 0049EAA6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0049EAAA push ecx
    c.ebx = c.eax;  // 0049EAAB mov ebx, eax
    c.edx = c.esp + 0x24u;  // 0049EAAD lea edx, [esp+0x24]
    Push(c, c.edx);  // 0049EAB1 push edx
    c.ecx = c.ebx;  // 0049EAB2 mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049EAB9);  // 0049EAB4 call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049EAB9 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0049EABC mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 0049EAC2 jnz 0x0049EAF7
        c.eax = c.esp + 0x1A8u;  // 0049EAC4 lea eax, [esp+0x1A8]
        Push(c, c.eax);  // 0049EACB push eax
        c.ecx = c.esp + 0x384u;  // 0049EACC lea ecx, [esp+0x384]
        Push(c, c.ecx);  // 0049EAD3 push ecx
        c.ecx = c.ebx;  // 0049EAD4 mov ecx, ebx
        W32(c.esp + 0x1B0u, 0xBEBBF706u);  // 0049EAD6 mov dword ptr [esp+0x1B0], 0xBEBBF706
        W32(c.esp + 0x1B4u, 0x0u);  // 0049EAE1 mov dword ptr [esp+0x1B4], 0x00
        CallAt(c, 0x004608A0, 0x0049EAF1);  // 0049EAEC call 0x004608A0
        c.eax = R32(c.eax);  // 0049EAF1 mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 0049EAF3 mov [esp+0x20], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049EAF7 mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049EAFA push ecx
    c.eax = c.esp;  // 0049EAFB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049EAFD mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049EB01 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049EB08);  // 0049EB03 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049EB08 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049EB10 push eax
    c.edx = c.esp + 0x90u;  // 0049EB11 lea edx, [esp+0x90]
    Push(c, c.edx);  // 0049EB18 push edx
    Push(c, c.edi);  // 0049EB19 push edi
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0049EB1A movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0049EB23 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0049EB2C movss [esp+0xA0], xmm0
    CallAt(c, R32(0x922620u), 0x0049EB3B);  // 0049EB35 call [0x00922620]
    c.eax = R32(c.esp + 0x98u);  // 0049EB3B mov eax, [esp+0x98]
    c.ecx = R32(c.esp + 0x9Cu);  // 0049EB42 mov ecx, [esp+0x9C]
    c.edx = R32(c.esp + 0xA0u);  // 0049EB49 mov edx, [esp+0xA0]
    c.esp = c.esp + 0xCu;  // 0049EB50 add esp, 0x0C
    W32(c.esp + 0x240u, c.eax);  // 0049EB53 mov [esp+0x240], eax
    c.eax = c.esp;  // 0049EB5A mov eax, esp
    W32(c.esp + 0x244u, c.ecx);  // 0049EB5C mov [esp+0x244], ecx
    W32(c.esp + 0x248u, c.edx);  // 0049EB63 mov [esp+0x248], edx
    W32(c.esp + 0x10u, c.esp);  // 0049EB6A mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049EB6E mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049EB75);  // 0049EB70 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049EB75 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049EB7D push eax
    c.eax = c.esp + 0xA8u;  // 0049EB7E lea eax, [esp+0xA8]
    Push(c, c.eax);  // 0049EB85 push eax
    Push(c, c.edi);  // 0049EB86 push edi
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0049EB87 movss [esp+0xB0], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0049EB90 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0049EB99 movss [esp+0xB8], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049EBA8);  // 0049EBA2 call [0x0092261C]
    c.ecx = R32(c.esp + 0xB0u);  // 0049EBA8 mov ecx, [esp+0xB0]
    c.edx = R32(c.esp + 0xB4u);  // 0049EBAF mov edx, [esp+0xB4]
    c.eax = R32(c.esp + 0xB8u);  // 0049EBB6 mov eax, [esp+0xB8]
    Push(c, c.ebx);  // 0049EBBD push ebx
    W32(c.esp + 0x268u, c.ecx);  // 0049EBBE mov [esp+0x268], ecx
    c.ecx = c.esp + 0x250u;  // 0049EBC5 lea ecx, [esp+0x250]
    Push(c, c.ecx);  // 0049EBCC push ecx
    W32(c.esp + 0x270u, c.edx);  // 0049EBCD mov [esp+0x270], edx
    c.edx = c.esp + 0x26Cu;  // 0049EBD4 lea edx, [esp+0x26C]
    Push(c, c.edx);  // 0049EBDB push edx
    Push(c, 0x54E3B2B6u);  // 0049EBDC push 0x54E3B2B6
    Push(c, c.esi);  // 0049EBE1 push esi
    W32(c.esp + 0x280u, c.eax);  // 0049EBE2 mov [esp+0x280], eax
    CallAt(c, R32(0x9224C0u), 0x0049EBEF);  // 0049EBE9 call [0x009224C0]
    c.ecx = c.esp + 0x1C0u;  // 0049EBEF lea ecx, [esp+0x1C0]
    goto loc_0049F160;  // 0049EBF6 jmp 0x0049F160
loc_0049EBFB:
    Push(c, c.ecx);  // 0049EBFB push ecx
    c.eax = c.esp;  // 0049EBFC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049EBFE mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0049EC02 mov [eax], edi
    CallAt(c, 0x00129400, 0x0049EC09);  // 0049EC04 call 0x00129400
    c.ecx = R32(c.eax);  // 0049EC09 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0049EC0B add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.ebp + 0xCu;  // 0049EC14 lea ecx, [ebp+0x0C]
    if (ua != ub) goto loc_0049F18F;  // 0049EC17 jnz 0x0049F18F
    c.eax = c.esp + 0x1A4u;  // 0049EC1D lea eax, [esp+0x1A4]
    Push(c, c.eax);  // 0049EC24 push eax
    CallAt(c, 0x0011A170, 0x0049EC2A);  // 0049EC25 call 0x0011A170
    Push(c, c.eax);  // 0049EC2A push eax
    c.ecx = c.esp + 0x330u;  // 0049EC2B lea ecx, [esp+0x330]
    Push(c, c.ecx);  // 0049EC32 push ecx
    W32(c.esp + 0x42Cu, 0x6u);  // 0049EC33 mov dword ptr [esp+0x42C], 0x06
    W32(c.esp + 0x14u, 0x95F5A760u);  // 0049EC3E mov dword ptr [esp+0x14], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x0049EC4B);  // 0049EC46 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049EC4B mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049EC51 add esp, 0x08
    Push(c, c.eax);  // 0049EC54 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049EC55 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049EC60);  // 0049EC5B call 0x004641E0
    c.ebx = c.eax;  // 0049EC60 mov ebx, eax
    c.edx = c.esp + 0xCu;  // 0049EC62 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0049EC66 push edx
    c.eax = c.esp + 0x40u;  // 0049EC67 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0049EC6B push eax
    c.ecx = c.ebx;  // 0049EC6C mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049EC73);  // 0049EC6E call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049EC73 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x3Cu);  // 0049EC76 mov eax, [esp+0x3C]
    if (c.eax == c.ecx) {  // 0049EC7C jnz 0x0049ECB1
        c.ecx = c.esp + 0x1B0u;  // 0049EC7E lea ecx, [esp+0x1B0]
        Push(c, c.ecx);  // 0049EC85 push ecx
        c.edx = c.esp + 0x394u;  // 0049EC86 lea edx, [esp+0x394]
        Push(c, c.edx);  // 0049EC8D push edx
        c.ecx = c.ebx;  // 0049EC8E mov ecx, ebx
        W32(c.esp + 0x1B8u, 0x95F5A760u);  // 0049EC90 mov dword ptr [esp+0x1B8], 0x95F5A760
        W32(c.esp + 0x1BCu, 0x0u);  // 0049EC9B mov dword ptr [esp+0x1BC], 0x00
        CallAt(c, 0x004608A0, 0x0049ECAB);  // 0049ECA6 call 0x004608A0
        c.eax = R32(c.eax);  // 0049ECAB mov eax, [eax]
        W32(c.esp + 0x3Cu, c.eax);  // 0049ECAD mov [esp+0x3C], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049ECB1 mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049ECB4 push ecx
    c.eax = c.esp;  // 0049ECB5 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049ECB7 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049ECBB mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049ECC2);  // 0049ECBD call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049ECC2 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049ECCA push eax
    c.eax = c.esp + 0xC0u;  // 0049ECCB lea eax, [esp+0xC0]
    Push(c, c.eax);  // 0049ECD2 push eax
    Push(c, c.edi);  // 0049ECD3 push edi
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 0049ECD4 movss [esp+0xC8], xmm0
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 0049ECDD movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0049ECE6 movss [esp+0xD0], xmm0
    CallAt(c, R32(0x922620u), 0x0049ECF5);  // 0049ECEF call [0x00922620]
    c.eax = R32(c.esp + 0xD0u);  // 0049ECF5 mov eax, [esp+0xD0]
    c.ecx = R32(c.esp + 0xC8u);  // 0049ECFC mov ecx, [esp+0xC8]
    c.edx = R32(c.esp + 0xCCu);  // 0049ED03 mov edx, [esp+0xCC]
    c.esp = c.esp + 0xCu;  // 0049ED0A add esp, 0x0C
    W32(c.esp + 0x278u, c.eax);  // 0049ED0D mov [esp+0x278], eax
    c.eax = c.esp;  // 0049ED14 mov eax, esp
    W32(c.esp + 0x270u, c.ecx);  // 0049ED16 mov [esp+0x270], ecx
    W32(c.esp + 0x274u, c.edx);  // 0049ED1D mov [esp+0x274], edx
    W32(c.esp + 0x10u, c.esp);  // 0049ED24 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049ED28 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049ED2F);  // 0049ED2A call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049ED2F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049ED37 push eax
    c.ecx = c.esp + 0xD8u;  // 0049ED38 lea ecx, [esp+0xD8]
    Push(c, c.ecx);  // 0049ED3F push ecx
    Push(c, c.edi);  // 0049ED40 push edi
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 0049ED41 movss [esp+0xE0], xmm0
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0049ED4A movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 0049ED53 movss [esp+0xE8], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049ED62);  // 0049ED5C call [0x0092261C]
    c.edx = R32(c.esp + 0xE0u);  // 0049ED62 mov edx, [esp+0xE0]
    c.eax = R32(c.esp + 0xE4u);  // 0049ED69 mov eax, [esp+0xE4]
    c.ecx = R32(c.esp + 0xE8u);  // 0049ED70 mov ecx, [esp+0xE8]
    Push(c, c.ebx);  // 0049ED77 push ebx
    W32(c.esp + 0x298u, c.edx);  // 0049ED78 mov [esp+0x298], edx
    c.edx = c.esp + 0x280u;  // 0049ED7F lea edx, [esp+0x280]
    Push(c, c.edx);  // 0049ED86 push edx
    W32(c.esp + 0x2A0u, c.eax);  // 0049ED87 mov [esp+0x2A0], eax
    c.eax = c.esp + 0x29Cu;  // 0049ED8E lea eax, [esp+0x29C]
    Push(c, c.eax);  // 0049ED95 push eax
    Push(c, 0x54E3B2B6u);  // 0049ED96 push 0x54E3B2B6
    Push(c, c.esi);  // 0049ED9B push esi
    W32(c.esp + 0x2B0u, c.ecx);  // 0049ED9C mov [esp+0x2B0], ecx
    CallAt(c, R32(0x9224C0u), 0x0049EDA9);  // 0049EDA3 call [0x009224C0]
    c.ecx = c.esp + 0x1C8u;  // 0049EDA9 lea ecx, [esp+0x1C8]
loc_0049EDB0:
    c.esp = c.esp + 0x24u;  // 0049EDB0 add esp, 0x24
    W32(c.esp + 0x424u, 0xFFFFFFFFu);  // 0049EDB3 mov dword ptr [esp+0x424], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049EDC3);  // 0049EDBE call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049EDC3 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049EDC8 push eax
    Push(c, c.ecx);  // 0049EDC9 push ecx
    c.eax = c.esp;  // 0049EDCA mov eax, esp
    W32(c.eax, c.esi);  // 0049EDCC mov [eax], esi
    W32(c.esp + 0x14u, c.esp);  // 0049EDCE mov [esp+0x14], esp
    CallAt(c, 0x0011E570, 0x0049EDD7);  // 0049EDD2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049EDD7 add esp, 0x08
    Push(c, c.ecx);  // 0049EDDA push ecx
    c.eax = c.esp;  // 0049EDDB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049EDDD mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0049EDE1 mov [eax], edi
    CallAt(c, 0x00129400, 0x0049EDE8);  // 0049EDE3 call 0x00129400
    c.ecx = R32(c.eax);  // 0049EDE8 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0049EDEA add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_0049EFCA;  // 0049EDF3 jnz 0x0049EFCA
    Push(c, c.edi);  // 0049EDF9 push edi
    CallAt(c, R32(0x922B38u), 0x0049EE00);  // 0049EDFA call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0049EE00 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0049EE06 fxch st1
    c.esp = c.esp + 0x4u;  // 0049EE08 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0049EE0B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0049EE0D fstp st0
    if (da > db) {  // 0049EE0F jbe 0x0049EE18
        c.eax = 0x1u;  // 0049EE11 mov eax, 0x01
        goto loc_0049EE1A;  // 0049EE16 jmp 0x0049EE1A
    }
    c.eax = 0u;  // 0049EE18 xor eax, eax
loc_0049EE1A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0049EE1A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0049EE25 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0049EFCA;  // 0049EE29 jnp 0x0049EFCA
    c.ecx = c.esp + 0x16Cu;  // 0049EE2F lea ecx, [esp+0x16C]
    Push(c, c.ecx);  // 0049EE36 push ecx
    c.ecx = c.ebp + 0xCu;  // 0049EE37 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049EE3F);  // 0049EE3A call 0x0011A170
    Push(c, c.eax);  // 0049EE3F push eax
    c.edx = c.esp + 0x338u;  // 0049EE40 lea edx, [esp+0x338]
    Push(c, c.edx);  // 0049EE47 push edx
    W32(c.esp + 0x42Cu, 0x7u);  // 0049EE48 mov dword ptr [esp+0x42C], 0x07
    W32(c.esp + 0x14u, 0x8BA57D6Au);  // 0049EE53 mov dword ptr [esp+0x14], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x0049EE60);  // 0049EE5B call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049EE60 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049EE66 add esp, 0x08
    Push(c, c.eax);  // 0049EE69 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049EE6A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049EE75);  // 0049EE70 call 0x004641E0
    c.ebx = c.eax;  // 0049EE75 mov ebx, eax
    c.eax = c.esp + 0xCu;  // 0049EE77 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0049EE7B push eax
    c.ecx = c.esp + 0x38u;  // 0049EE7C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0049EE80 push ecx
    c.ecx = c.ebx;  // 0049EE81 mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049EE88);  // 0049EE83 call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049EE88 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x34u);  // 0049EE8B mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 0049EE91 jnz 0x0049EEC6
        c.edx = c.esp + 0x1B8u;  // 0049EE93 lea edx, [esp+0x1B8]
        Push(c, c.edx);  // 0049EE9A push edx
        c.eax = c.esp + 0x36Cu;  // 0049EE9B lea eax, [esp+0x36C]
        Push(c, c.eax);  // 0049EEA2 push eax
        c.ecx = c.ebx;  // 0049EEA3 mov ecx, ebx
        W32(c.esp + 0x1C0u, 0x8BA57D6Au);  // 0049EEA5 mov dword ptr [esp+0x1C0], 0x8BA57D6A
        W32(c.esp + 0x1C4u, 0x0u);  // 0049EEB0 mov dword ptr [esp+0x1C4], 0x00
        CallAt(c, 0x004608A0, 0x0049EEC0);  // 0049EEBB call 0x004608A0
        c.eax = R32(c.eax);  // 0049EEC0 mov eax, [eax]
        W32(c.esp + 0x34u, c.eax);  // 0049EEC2 mov [esp+0x34], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049EEC6 mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049EEC9 push ecx
    c.eax = c.esp;  // 0049EECA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049EECC mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049EED0 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049EED7);  // 0049EED2 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049EED7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049EEDF push eax
    c.ecx = c.esp + 0xF0u;  // 0049EEE0 lea ecx, [esp+0xF0]
    Push(c, c.ecx);  // 0049EEE7 push ecx
    Push(c, c.edi);  // 0049EEE8 push edi
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 0049EEE9 movss [esp+0xF8], xmm0
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 0049EEF2 movss [esp+0xFC], xmm0
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 0049EEFB movss [esp+0x100], xmm0
    CallAt(c, R32(0x922620u), 0x0049EF0A);  // 0049EF04 call [0x00922620]
    c.eax = R32(c.esp + 0xFCu);  // 0049EF0A mov eax, [esp+0xFC]
    c.edx = R32(c.esp + 0xF8u);  // 0049EF11 mov edx, [esp+0xF8]
    c.ecx = R32(c.esp + 0x100u);  // 0049EF18 mov ecx, [esp+0x100]
    c.esp = c.esp + 0xCu;  // 0049EF1F add esp, 0x0C
    W32(c.esp + 0x2A4u, c.eax);  // 0049EF22 mov [esp+0x2A4], eax
    c.eax = c.esp;  // 0049EF29 mov eax, esp
    W32(c.esp + 0x2A0u, c.edx);  // 0049EF2B mov [esp+0x2A0], edx
    W32(c.esp + 0x2A8u, c.ecx);  // 0049EF32 mov [esp+0x2A8], ecx
    W32(c.esp + 0x10u, c.esp);  // 0049EF39 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049EF3D mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049EF44);  // 0049EF3F call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049EF44 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049EF4C push eax
    c.edx = c.esp + 0x108u;  // 0049EF4D lea edx, [esp+0x108]
    Push(c, c.edx);  // 0049EF54 push edx
    Push(c, c.edi);  // 0049EF55 push edi
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 0049EF56 movss [esp+0x110], xmm0
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 0049EF5F movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 0049EF68 movss [esp+0x118], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049EF77);  // 0049EF71 call [0x0092261C]
    c.eax = R32(c.esp + 0x110u);  // 0049EF77 mov eax, [esp+0x110]
    c.ecx = R32(c.esp + 0x114u);  // 0049EF7E mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 0049EF85 mov edx, [esp+0x118]
    Push(c, c.ebx);  // 0049EF8C push ebx
    W32(c.esp + 0x2C8u, c.eax);  // 0049EF8D mov [esp+0x2C8], eax
    c.eax = c.esp + 0x2B0u;  // 0049EF94 lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 0049EF9B push eax
    W32(c.esp + 0x2D0u, c.ecx);  // 0049EF9C mov [esp+0x2D0], ecx
    c.ecx = c.esp + 0x2CCu;  // 0049EFA3 lea ecx, [esp+0x2CC]
    Push(c, c.ecx);  // 0049EFAA push ecx
    Push(c, 0x54E3B2B6u);  // 0049EFAB push 0x54E3B2B6
    Push(c, c.esi);  // 0049EFB0 push esi
    W32(c.esp + 0x2E0u, c.edx);  // 0049EFB1 mov [esp+0x2E0], edx
    CallAt(c, R32(0x9224C0u), 0x0049EFBE);  // 0049EFB8 call [0x009224C0]
    c.ecx = c.esp + 0x190u;  // 0049EFBE lea ecx, [esp+0x190]
    goto loc_0049EDB0;  // 0049EFC5 jmp 0x0049EDB0
loc_0049EFCA:
    c.edx = c.esp + 0x178u;  // 0049EFCA lea edx, [esp+0x178]
    Push(c, c.edx);  // 0049EFD1 push edx
    c.ecx = c.ebp + 0xCu;  // 0049EFD2 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049EFDA);  // 0049EFD5 call 0x0011A170
    Push(c, c.eax);  // 0049EFDA push eax
    c.eax = c.esp + 0x340u;  // 0049EFDB lea eax, [esp+0x340]
    Push(c, c.eax);  // 0049EFE2 push eax
    W32(c.esp + 0x42Cu, 0x8u);  // 0049EFE3 mov dword ptr [esp+0x42C], 0x08
    W32(c.esp + 0x14u, 0xBEB4F706u);  // 0049EFEE mov dword ptr [esp+0x14], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x0049EFFB);  // 0049EFF6 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049EFFB mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049F001 add esp, 0x08
    Push(c, c.eax);  // 0049F004 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049F005 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049F010);  // 0049F00B call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 0049F010 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0049F014 push ecx
    c.ebx = c.eax;  // 0049F015 mov ebx, eax
    c.edx = c.esp + 0x28u;  // 0049F017 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0049F01B push edx
    c.ecx = c.ebx;  // 0049F01C mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049F023);  // 0049F01E call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049F023 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x24u);  // 0049F026 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 0049F02C jnz 0x0049F061
        c.eax = c.esp + 0x1C8u;  // 0049F02E lea eax, [esp+0x1C8]
        Push(c, c.eax);  // 0049F035 push eax
        c.ecx = c.esp + 0x374u;  // 0049F036 lea ecx, [esp+0x374]
        Push(c, c.ecx);  // 0049F03D push ecx
        c.ecx = c.ebx;  // 0049F03E mov ecx, ebx
        W32(c.esp + 0x1D0u, 0xBEB4F706u);  // 0049F040 mov dword ptr [esp+0x1D0], 0xBEB4F706
        W32(c.esp + 0x1D4u, 0x0u);  // 0049F04B mov dword ptr [esp+0x1D4], 0x00
        CallAt(c, 0x004608A0, 0x0049F05B);  // 0049F056 call 0x004608A0
        c.eax = R32(c.eax);  // 0049F05B mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 0049F05D mov [esp+0x24], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049F061 mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049F064 push ecx
    c.eax = c.esp;  // 0049F065 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049F067 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049F06B mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049F072);  // 0049F06D call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049F072 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049F07A push eax
    c.edx = c.esp + 0x120u;  // 0049F07B lea edx, [esp+0x120]
    Push(c, c.edx);  // 0049F082 push edx
    Push(c, c.edi);  // 0049F083 push edi
    W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 0049F084 movss [esp+0x128], xmm0
    W32(c.esp + 0x12Cu, c.xmm[0].u[0]);  // 0049F08D movss [esp+0x12C], xmm0
    W32(c.esp + 0x130u, c.xmm[0].u[0]);  // 0049F096 movss [esp+0x130], xmm0
    CallAt(c, R32(0x922620u), 0x0049F0A5);  // 0049F09F call [0x00922620]
    c.eax = R32(c.esp + 0x128u);  // 0049F0A5 mov eax, [esp+0x128]
    c.ecx = R32(c.esp + 0x12Cu);  // 0049F0AC mov ecx, [esp+0x12C]
    c.edx = R32(c.esp + 0x130u);  // 0049F0B3 mov edx, [esp+0x130]
    c.esp = c.esp + 0xCu;  // 0049F0BA add esp, 0x0C
    W32(c.esp + 0x2D0u, c.eax);  // 0049F0BD mov [esp+0x2D0], eax
    c.eax = c.esp;  // 0049F0C4 mov eax, esp
    W32(c.esp + 0x2D4u, c.ecx);  // 0049F0C6 mov [esp+0x2D4], ecx
    W32(c.esp + 0x2D8u, c.edx);  // 0049F0CD mov [esp+0x2D8], edx
    W32(c.esp + 0x10u, c.esp);  // 0049F0D4 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049F0D8 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049F0DF);  // 0049F0DA call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049F0DF movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049F0E7 push eax
    c.eax = c.esp + 0x138u;  // 0049F0E8 lea eax, [esp+0x138]
    Push(c, c.eax);  // 0049F0EF push eax
    Push(c, c.edi);  // 0049F0F0 push edi
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 0049F0F1 movss [esp+0x140], xmm0
    W32(c.esp + 0x144u, c.xmm[0].u[0]);  // 0049F0FA movss [esp+0x144], xmm0
    W32(c.esp + 0x148u, c.xmm[0].u[0]);  // 0049F103 movss [esp+0x148], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049F112);  // 0049F10C call [0x0092261C]
    c.ecx = R32(c.esp + 0x140u);  // 0049F112 mov ecx, [esp+0x140]
    c.edx = R32(c.esp + 0x144u);  // 0049F119 mov edx, [esp+0x144]
    c.eax = R32(c.esp + 0x148u);  // 0049F120 mov eax, [esp+0x148]
    Push(c, c.ebx);  // 0049F127 push ebx
    W32(c.esp + 0x2F8u, c.ecx);  // 0049F128 mov [esp+0x2F8], ecx
    c.ecx = c.esp + 0x2E0u;  // 0049F12F lea ecx, [esp+0x2E0]
    Push(c, c.ecx);  // 0049F136 push ecx
    W32(c.esp + 0x300u, c.edx);  // 0049F137 mov [esp+0x300], edx
    c.edx = c.esp + 0x2FCu;  // 0049F13E lea edx, [esp+0x2FC]
    Push(c, c.edx);  // 0049F145 push edx
    Push(c, 0x54E3B2B6u);  // 0049F146 push 0x54E3B2B6
    Push(c, c.esi);  // 0049F14B push esi
    W32(c.esp + 0x310u, c.eax);  // 0049F14C mov [esp+0x310], eax
    CallAt(c, R32(0x9224C0u), 0x0049F159);  // 0049F153 call [0x009224C0]
    c.ecx = c.esp + 0x19Cu;  // 0049F159 lea ecx, [esp+0x19C]
loc_0049F160:
    c.esp = c.esp + 0x24u;  // 0049F160 add esp, 0x24
    W32(c.esp + 0x424u, 0xFFFFFFFFu);  // 0049F163 mov dword ptr [esp+0x424], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049F173);  // 0049F16E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049F173 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049F178 push eax
    Push(c, c.ecx);  // 0049F179 push ecx
    c.eax = c.esp;  // 0049F17A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049F17C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049F180 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049F187);  // 0049F182 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049F187 add esp, 0x08
    goto loc_0049E673;  // 0049F18A jmp 0x0049E673
loc_0049F18F:
    c.eax = c.esp + 0x190u;  // 0049F18F lea eax, [esp+0x190]
    Push(c, c.eax);  // 0049F196 push eax
    CallAt(c, 0x0011A170, 0x0049F19C);  // 0049F197 call 0x0011A170
    Push(c, c.eax);  // 0049F19C push eax
    c.ecx = c.esp + 0x348u;  // 0049F19D lea ecx, [esp+0x348]
    Push(c, c.ecx);  // 0049F1A4 push ecx
    W32(c.esp + 0x42Cu, 0x9u);  // 0049F1A5 mov dword ptr [esp+0x42C], 0x09
    W32(c.esp + 0x14u, 0x8AA69263u);  // 0049F1B0 mov dword ptr [esp+0x14], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x0049F1BD);  // 0049F1B8 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049F1BD mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049F1C3 add esp, 0x08
    Push(c, c.eax);  // 0049F1C6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049F1C7 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049F1D2);  // 0049F1CD call 0x004641E0
    c.ebx = c.eax;  // 0049F1D2 mov ebx, eax
    c.edx = c.esp + 0xCu;  // 0049F1D4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0049F1D8 push edx
    c.eax = c.esp + 0x2Cu;  // 0049F1D9 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0049F1DD push eax
    c.ecx = c.ebx;  // 0049F1DE mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049F1E5);  // 0049F1E0 call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049F1E5 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0049F1E8 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 0049F1EE jnz 0x0049F223
        c.ecx = c.esp + 0x1F0u;  // 0049F1F0 lea ecx, [esp+0x1F0]
        Push(c, c.ecx);  // 0049F1F7 push ecx
        c.edx = c.esp + 0x3A4u;  // 0049F1F8 lea edx, [esp+0x3A4]
        Push(c, c.edx);  // 0049F1FF push edx
        c.ecx = c.ebx;  // 0049F200 mov ecx, ebx
        W32(c.esp + 0x1F8u, 0x8AA69263u);  // 0049F202 mov dword ptr [esp+0x1F8], 0x8AA69263
        W32(c.esp + 0x1FCu, 0x0u);  // 0049F20D mov dword ptr [esp+0x1FC], 0x00
        CallAt(c, 0x004608A0, 0x0049F21D);  // 0049F218 call 0x004608A0
        c.eax = R32(c.eax);  // 0049F21D mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 0049F21F mov [esp+0x28], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049F223 mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049F226 push ecx
    c.eax = c.esp;  // 0049F227 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049F229 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049F22D mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049F234);  // 0049F22F call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049F234 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049F23C push eax
    c.eax = c.esp + 0x150u;  // 0049F23D lea eax, [esp+0x150]
    Push(c, c.eax);  // 0049F244 push eax
    Push(c, c.edi);  // 0049F245 push edi
    W32(c.esp + 0x158u, c.xmm[0].u[0]);  // 0049F246 movss [esp+0x158], xmm0
    W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 0049F24F movss [esp+0x15C], xmm0
    W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 0049F258 movss [esp+0x160], xmm0
    CallAt(c, R32(0x922620u), 0x0049F267);  // 0049F261 call [0x00922620]
    c.eax = R32(c.esp + 0x160u);  // 0049F267 mov eax, [esp+0x160]
    c.ecx = R32(c.esp + 0x158u);  // 0049F26E mov ecx, [esp+0x158]
    c.edx = R32(c.esp + 0x15Cu);  // 0049F275 mov edx, [esp+0x15C]
    c.esp = c.esp + 0xCu;  // 0049F27C add esp, 0x0C
    W32(c.esp + 0x308u, c.eax);  // 0049F27F mov [esp+0x308], eax
    c.eax = c.esp;  // 0049F286 mov eax, esp
    W32(c.esp + 0x300u, c.ecx);  // 0049F288 mov [esp+0x300], ecx
    W32(c.esp + 0x304u, c.edx);  // 0049F28F mov [esp+0x304], edx
    W32(c.esp + 0x10u, c.esp);  // 0049F296 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049F29A mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049F2A1);  // 0049F29C call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049F2A1 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049F2A9 push eax
    c.ecx = c.esp + 0x168u;  // 0049F2AA lea ecx, [esp+0x168]
    Push(c, c.ecx);  // 0049F2B1 push ecx
    Push(c, c.edi);  // 0049F2B2 push edi
    W32(c.esp + 0x170u, c.xmm[0].u[0]);  // 0049F2B3 movss [esp+0x170], xmm0
    W32(c.esp + 0x174u, c.xmm[0].u[0]);  // 0049F2BC movss [esp+0x174], xmm0
    W32(c.esp + 0x178u, c.xmm[0].u[0]);  // 0049F2C5 movss [esp+0x178], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049F2D4);  // 0049F2CE call [0x0092261C]
    c.edx = R32(c.esp + 0x170u);  // 0049F2D4 mov edx, [esp+0x170]
    c.eax = R32(c.esp + 0x174u);  // 0049F2DB mov eax, [esp+0x174]
    c.ecx = R32(c.esp + 0x178u);  // 0049F2E2 mov ecx, [esp+0x178]
    Push(c, c.ebx);  // 0049F2E9 push ebx
    W32(c.esp + 0x328u, c.edx);  // 0049F2EA mov [esp+0x328], edx
    c.edx = c.esp + 0x310u;  // 0049F2F1 lea edx, [esp+0x310]
    Push(c, c.edx);  // 0049F2F8 push edx
    W32(c.esp + 0x330u, c.eax);  // 0049F2F9 mov [esp+0x330], eax
    c.eax = c.esp + 0x32Cu;  // 0049F300 lea eax, [esp+0x32C]
    Push(c, c.eax);  // 0049F307 push eax
    Push(c, 0x54E3B2B6u);  // 0049F308 push 0x54E3B2B6
    Push(c, c.esi);  // 0049F30D push esi
    W32(c.esp + 0x340u, c.ecx);  // 0049F30E mov [esp+0x340], ecx
    CallAt(c, R32(0x9224C0u), 0x0049F31B);  // 0049F315 call [0x009224C0]
    c.ecx = c.esp + 0x1B4u;  // 0049F31B lea ecx, [esp+0x1B4]
    goto loc_0049F160;  // 0049F322 jmp 0x0049F160
loc_0049F327:
    c.ecx = c.esp + 0x18u;  // 0049F327 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049F32B push ecx
    c.ecx = c.ebp + 0xCu;  // 0049F32C lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049F334);  // 0049F32F call 0x0011A170
    Push(c, c.eax);  // 0049F334 push eax
    c.edx = c.esp + 0x350u;  // 0049F335 lea edx, [esp+0x350]
    Push(c, c.edx);  // 0049F33C push edx
    W32(c.esp + 0x42Cu, 0xAu);  // 0049F33D mov dword ptr [esp+0x42C], 0x0A
    W32(c.esp + 0x14u, 0x345EAC56u);  // 0049F348 mov dword ptr [esp+0x14], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x0049F355);  // 0049F350 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049F355 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049F35B add esp, 0x08
    Push(c, c.eax);  // 0049F35E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049F35F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049F36A);  // 0049F365 call 0x004641E0
    c.ebx = c.eax;  // 0049F36A mov ebx, eax
    c.eax = c.esp + 0xCu;  // 0049F36C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0049F370 push eax
    c.ecx = c.esp + 0x34u;  // 0049F371 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0049F375 push ecx
    c.ecx = c.ebx;  // 0049F376 mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049F37D);  // 0049F378 call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049F37D mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x30u);  // 0049F380 mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 0049F386 jnz 0x0049F3BB
        c.edx = c.esp + 0x1C0u;  // 0049F388 lea edx, [esp+0x1C0]
        Push(c, c.edx);  // 0049F38F push edx
        c.eax = c.esp + 0x37Cu;  // 0049F390 lea eax, [esp+0x37C]
        Push(c, c.eax);  // 0049F397 push eax
        c.ecx = c.ebx;  // 0049F398 mov ecx, ebx
        W32(c.esp + 0x1C8u, 0x345EAC56u);  // 0049F39A mov dword ptr [esp+0x1C8], 0x345EAC56
        W32(c.esp + 0x1CCu, 0x0u);  // 0049F3A5 mov dword ptr [esp+0x1CC], 0x00
        CallAt(c, 0x004608A0, 0x0049F3B5);  // 0049F3B0 call 0x004608A0
        c.eax = R32(c.eax);  // 0049F3B5 mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 0049F3B7 mov [esp+0x30], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049F3BB mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049F3BE push ecx
    c.eax = c.esp;  // 0049F3BF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049F3C1 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049F3C5 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049F3CC);  // 0049F3C7 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049F3CC movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049F3D4 push eax
    c.ecx = c.esp + 0x84u;  // 0049F3D5 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0049F3DC push ecx
    Push(c, c.edi);  // 0049F3DD push edi
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0049F3DE movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0049F3E7 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0049F3F0 movss [esp+0x94], xmm0
    CallAt(c, R32(0x922620u), 0x0049F3FF);  // 0049F3F9 call [0x00922620]
    c.eax = R32(c.esp + 0x90u);  // 0049F3FF mov eax, [esp+0x90]
    c.edx = R32(c.esp + 0x8Cu);  // 0049F406 mov edx, [esp+0x8C]
    c.ecx = R32(c.esp + 0x94u);  // 0049F40D mov ecx, [esp+0x94]
    c.esp = c.esp + 0xCu;  // 0049F414 add esp, 0x0C
    W32(c.esp + 0x2C8u, c.eax);  // 0049F417 mov [esp+0x2C8], eax
    c.eax = c.esp;  // 0049F41E mov eax, esp
    W32(c.esp + 0x2C4u, c.edx);  // 0049F420 mov [esp+0x2C4], edx
    W32(c.esp + 0x2CCu, c.ecx);  // 0049F427 mov [esp+0x2CC], ecx
    W32(c.esp + 0x10u, c.esp);  // 0049F42E mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0049F432 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049F439);  // 0049F434 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049F439 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049F441 push eax
    c.edx = c.esp + 0x6Cu;  // 0049F442 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0049F446 push edx
    Push(c, c.edi);  // 0049F447 push edi
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0049F448 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0049F44E movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0049F454 movss [esp+0x7C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049F460);  // 0049F45A call [0x0092261C]
    c.eax = R32(c.esp + 0x74u);  // 0049F460 mov eax, [esp+0x74]
    c.ecx = R32(c.esp + 0x78u);  // 0049F464 mov ecx, [esp+0x78]
    c.edx = R32(c.esp + 0x7Cu);  // 0049F468 mov edx, [esp+0x7C]
    Push(c, c.ebx);  // 0049F46C push ebx
    W32(c.esp + 0x22Cu, c.eax);  // 0049F46D mov [esp+0x22C], eax
    c.eax = c.esp + 0x2D4u;  // 0049F474 lea eax, [esp+0x2D4]
    Push(c, c.eax);  // 0049F47B push eax
    W32(c.esp + 0x234u, c.ecx);  // 0049F47C mov [esp+0x234], ecx
    c.ecx = c.esp + 0x230u;  // 0049F483 lea ecx, [esp+0x230]
    Push(c, c.ecx);  // 0049F48A push ecx
    Push(c, 0x54E3B2B6u);  // 0049F48B push 0x54E3B2B6
    Push(c, c.esi);  // 0049F490 push esi
    W32(c.esp + 0x244u, c.edx);  // 0049F491 mov [esp+0x244], edx
    CallAt(c, R32(0x9224C0u), 0x0049F49E);  // 0049F498 call [0x009224C0]
    c.ecx = c.esp + 0x3Cu;  // 0049F49E lea ecx, [esp+0x3C]
    goto loc_0049E644;  // 0049F4A2 jmp 0x0049E644
loc_0049F4A7:
    c.ecx = R32(c.esp + 0x41Cu);  // 0049F4A7 mov ecx, [esp+0x41C]
    c.edi = Pop(c);  // 0049F4AE pop edi
    c.esi = Pop(c);  // 0049F4AF pop esi
    W32(c.fs_base, c.ecx);  // 0049F4B0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049F4B7 pop ebx
    c.esp = c.ebp;  // 0049F4B8 mov esp, ebp
    c.ebp = Pop(c);  // 0049F4BA pop ebp
    return Ret(c);  // 0049F4BB ret
}

// BroLvl_oran_Event3DiningRoom (0049F720): calls Scr_GetEntArray ("flood_spawner_event3_dinning"), the script interface's GScr_GetEntArray ("trigger_breach_dinning"), Scr_WaitTill, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("spawner_office"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's GScr_GetEntArray ("door_dinning_0", "targetname", "dinning_kick_0"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, BroLvl_oran_SpawnFourField602384D4, the script interface's GScr_GetEntArray ("event3_table_friendly", "targetname", "node_event3_table_friendly"), the script interface's GScr_GetNode, DynArray_Resize, Scr_StartThread_ent_u_u_b_u_b_ORAN, Scr_WaitTill, DynArray_Resize, the script interface's Ent_Set29C, the script interface's GScr_GetNode ("targetname", "node_event3_table_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's GScr_GetNode ("targetname", "node_event3_dinning_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_armor_corner"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_armor_wait"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetEntArray ("trigger_event3_player_in_dinning"), Scr_WaitTill, the script interface's GScr_GetEntArray ("spawner_event3_dinning_kick_1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("spawner_event3_dinning_kick_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_oran_Call_474FA0 ("ORA_E03L22_BLO_HeyIWonder"), Scr_Wait, the script interface's GScr_GetEntArray ("door_armory", "targetname", "node_armory_lock_pick"), the script interface's GScr_GetNode, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "node_event3_table_1"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, DynArray_Resize, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("spawner_event3_dinning_kick_1"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("spawner_event3_dinning_kick_2"), the script interface's Scr_QueueNotify, Scr_Wait, BroLvl_oran_GetEntArray_DynArray_Resize ("event3_dinning_guy"), Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "event3_armory_chat_kelly"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event3_armory_chat_other_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event3_armory_chat_other_1"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, BroLvl_oran_Call ("ORA_E03L26a_KEL_Brooklyny"), BroLvl_oran_Call ("ORA_E03L26b_BLO_Wellprofe"), Scr_Free (notify hashes 0xFFFFFFFF, 0x72DDB273, 0x3F000000, 0x3F800000, 0x40400000, 0x8B942950, 0x8B942951); sets to 1 the bytes +0x54, +0x26, +0x27 of an object it holds (the level object for a notify); threads of BroLvl_oran_TableFlip; in an SEH frame, its script strings released
void BroLvl_oran_Event3DiningRoom(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0049F720 push 0xFFFFFFFF
    Push(c, 0x34219Fu);  // 0049F722 push 0x34219F
    c.eax = R32(c.fs_base);  // 0049F727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049F72D push eax
    W32(c.fs_base, c.esp);  // 0049F72E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0049F735 sub esp, 0x2C
    Push(c, c.ebx);  // 0049F738 push ebx
    Push(c, c.ebp);  // 0049F739 push ebp
    c.ebx = 0u;  // 0049F73A xor ebx, ebx
    Push(c, c.esi);  // 0049F73C push esi
    Push(c, c.edi);  // 0049F73D push edi
    W32(c.esp + 0x30u, c.ebx);  // 0049F73E mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0049F742 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0049F746 mov [esp+0x38], ebx
    Push(c, 0x7FBAE4u);  // 0049F74A push 0x7FBAE4
    c.ecx = c.esp + 0x18u;  // 0049F74F lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebx);  // 0049F753 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0049F75C);  // 0049F757 call 0x0011EB50
    Push(c, c.ebx);  // 0049F75C push ebx
    c.ecx = c.esp + 0x34u;  // 0049F75D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0049F761 push ecx
    c.eax = 0x2D36ED4Eu;  // 0049F762 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0049F767 push eax
    c.edx = c.esp + 0x20u;  // 0049F768 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0049F76C push edx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0049F76D mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011F5D0, 0x0049F777);  // 0049F772 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0049F777 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0049F77A lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049F77E mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049F787);  // 0049F782 call 0x0011D640
    Push(c, 0x7FBACCu);  // 0049F787 push 0x7FBACC
    c.ecx = c.esp + 0x18u;  // 0049F78C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049F795);  // 0049F790 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0049F795 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049F79A push eax
    Push(c, c.ecx);  // 0049F79B push ecx
    W32(c.esp + 0x30u, c.esp);  // 0049F79C mov [esp+0x30], esp
    c.esi = c.esp;  // 0049F7A0 mov esi, esp
    Push(c, c.ebx);  // 0049F7A2 push ebx
    Push(c, c.ebx);  // 0049F7A3 push ebx
    Push(c, c.ebx);  // 0049F7A4 push ebx
    c.eax = c.esp + 0x28u;  // 0049F7A5 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0049F7A9 push 0xD786B4C
    Push(c, c.eax);  // 0049F7AE push eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0049F7AF mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221C4u), 0x0049F7BA);  // 0049F7B4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049F7BA add esp, 0x14
    W32(c.esi, c.eax);  // 0049F7BD mov [esi], eax
    CallAt(c, 0x0011E570, 0x0049F7C4);  // 0049F7BF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049F7C4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0049F7C7 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049F7CB mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049F7D4);  // 0049F7CF call 0x0011D640
    c.ecx = R32(0x921D04u);  // 0049F7D4 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x94Cu);  // 0049F7DA mov eax, [ecx+0x94C]
    Push(c, c.eax);  // 0049F7E0 push eax
    CallAt(c, R32(0x922540u), 0x0049F7E7);  // 0049F7E1 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0049F7E7 add esp, 0x04
    Push(c, 0x7FBABCu);  // 0049F7EA push 0x7FBABC
    c.ecx = c.esp + 0x18u;  // 0049F7EF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049F7F8);  // 0049F7F3 call 0x0011EB50
    Push(c, c.ebx);  // 0049F7F8 push ebx
    Push(c, c.ebx);  // 0049F7F9 push ebx
    Push(c, c.ebx);  // 0049F7FA push ebx
    c.edx = c.esp + 0x20u;  // 0049F7FB lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0049F7FF push 0xD786B4C
    Push(c, c.edx);  // 0049F804 push edx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0049F805 mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x0049F810);  // 0049F80A call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 0049F810 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 0049F816 mov [ecx+0x94C], eax
    c.esp = c.esp + 0x14u;  // 0049F81C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0049F81F lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049F823 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049F82C);  // 0049F827 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0049F82C mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 0049F833 jz 0x0049F83A
        c.eax = c.eax + 0x4u;  // 0049F835 add eax, 0x04
        goto loc_0049F83C;  // 0049F838 jmp 0x0049F83C
    }
    c.eax = 0u;  // 0049F83A xor eax, eax
loc_0049F83C:
    c.esi = R32(c.eax);  // 0049F83C mov esi, [eax]
    Push(c, 0xCu);  // 0049F83E push 0x0C
    CallAt(c, R32(0x922928u), 0x0049F846);  // 0049F840 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0049F846 add esp, 0x04
    if (c.eax != c.ebx) {  // 0049F84B jz 0x0049F85F
        W32(c.eax, 0x7F5BA0u);  // 0049F84D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46D3E0u);  // 0049F853 mov dword ptr [eax+0x04], 0x46D3E0
        W32(c.eax + 0x8u, c.esi);  // 0049F85A mov [eax+0x08], esi
        goto loc_0049F861;  // 0049F85D jmp 0x0049F861
    }
    c.eax = 0u;  // 0049F85F xor eax, eax
loc_0049F861:
    Push(c, c.ebx);  // 0049F861 push ebx
    Push(c, c.eax);  // 0049F862 push eax
    Push(c, c.esi);  // 0049F863 push esi
    Push(c, c.ebx);  // 0049F864 push ebx
    Push(c, c.ebx);  // 0049F865 push ebx
    Push(c, c.ebx);  // 0049F866 push ebx
    CallAt(c, R32(0x92216Cu), 0x0049F86D);  // 0049F867 call [0x0092216C]
    c.esi = R32(0x921D04u);  // 0049F86D mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049F873 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049F879 add esi, 0x8C8
    c.esp = c.esp + 0x18u;  // 0049F87F add esp, 0x18
    if (c.eax <= c.ebx) {  // 0049F884 jnbe 0x0049F891
        Push(c, 0x4u);  // 0049F886 push 0x04
        Push(c, 0x1u);  // 0049F888 push 0x01
        c.ecx = c.esi;  // 0049F88A mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049F891);  // 0049F88C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0049F891 mov esi, [esi]
    c.eax = R32(c.esi);  // 0049F893 mov eax, [esi]
    Push(c, c.ebx);  // 0049F895 push ebx
    Push(c, 0x1u);  // 0049F896 push 0x01
    Push(c, 0x1u);  // 0049F898 push 0x01
    Push(c, c.eax);  // 0049F89A push eax
    CallAt(c, R32(0x9223A0u), 0x0049F8A1);  // 0049F89B call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 0049F8A1 add esp, 0x10
    Push(c, 0x7FB7C8u);  // 0049F8A4 push 0x7FB7C8
    c.ecx = c.esp + 0x24u;  // 0049F8A9 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0049F8B2);  // 0049F8AD call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0049F8B2 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0049F8B7 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0049F8BB mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x0049F8C5);  // 0049F8C0 call 0x0011EB50
    Push(c, 0x7FBAACu);  // 0049F8C5 push 0x7FBAAC
    c.ecx = c.esp + 0x1Cu;  // 0049F8CA lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 0049F8CE mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011EB50, 0x0049F8D8);  // 0049F8D3 call 0x0011EB50
    c.edi = R32(0x922E84u);  // 0049F8D8 mov edi, [0x00922E84]
    Push(c, c.ebx);  // 0049F8DE push ebx
    Push(c, c.ebx);  // 0049F8DF push ebx
    Push(c, c.ebx);  // 0049F8E0 push ebx
    c.edx = c.esp + 0x2Cu;  // 0049F8E1 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0049F8E5 push 0xD786B4C
    Push(c, c.edx);  // 0049F8EA push edx
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 0049F8EB mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221C4u), 0x0049F8F6);  // 0049F8F0 call [0x009221C4]
    Push(c, c.ebx);  // 0049F8F6 push ebx
    c.ebp = c.eax;  // 0049F8F7 mov ebp, eax
    Push(c, c.ebx);  // 0049F8F9 push ebx
    c.eax = c.esp + 0x38u;  // 0049F8FA lea eax, [esp+0x38]
    Push(c, c.eax);  // 0049F8FE push eax
    c.ecx = c.esp + 0x38u;  // 0049F8FF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0049F903 push ecx
    CallAt(c, R32(0x9221CCu), 0x0049F90A);  // 0049F904 call [0x009221CC]
    c.esi = c.eax;  // 0049F90A mov esi, eax
    c.eax = R32(0x921D04u);  // 0049F90C mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 0049F911 mov ecx, [eax+0x8D0]
    c.esp = c.esp + 0x24u;  // 0049F917 add esp, 0x24
    zf = c.esi == 0xFFFFFFFFu;  // 0049F91A cmp esi, 0xFFFFFFFF
    if (zf) c.esi = c.ebx;  // 0049F91D cmovz esi, ebx
    c.eax = c.eax + 0x8C8u;  // 0049F920 add eax, 0x8C8
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x14u, c.eax);  // 0049F927 mov [esp+0x14], eax
    if (ua > ub) {  // 0049F92B jbe 0x0049F931
        c.eax = R32(c.eax);  // 0049F92D mov eax, [eax]
        goto loc_0049F944;  // 0049F92F jmp 0x0049F944
    }
    c.ecx = R32(c.esp + 0x14u);  // 0049F931 mov ecx, [esp+0x14]
    Push(c, 0x4u);  // 0049F935 push 0x04
    Push(c, 0x1u);  // 0049F937 push 0x01
    CallAt(c, 0x00015A90, 0x0049F93E);  // 0049F939 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0049F93E mov edx, [esp+0x14]
    c.eax = R32(c.edx);  // 0049F942 mov eax, [edx]
loc_0049F944:
    c.ecx = R32(0x922EB4u);  // 0049F944 mov ecx, [0x00922EB4]
    c.eax = R32(c.eax);  // 0049F94A mov eax, [eax]
    LoadSS(c, 0, R32(0x83EDA4u));  // 0049F94C movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.ecx);  // 0049F954 push ecx
    Push(c, c.ecx);  // 0049F955 push ecx
    c.ecx = c.esp;  // 0049F956 mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 0049F958 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 0049F95C movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 0049F964 push ecx
    c.ecx = c.esp;  // 0049F965 mov ecx, esp
    Push(c, c.ecx);  // 0049F967 push ecx
    W32(c.ecx, c.edi);  // 0049F968 mov [ecx], edi
    c.ecx = c.esp;  // 0049F96A mov ecx, esp
    Push(c, c.ecx);  // 0049F96C push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 0049F96D movss [ecx], xmm0
    c.ecx = c.esp;  // 0049F971 mov ecx, esp
    Push(c, c.esi);  // 0049F973 push esi
    W32(c.ecx, c.ebp);  // 0049F974 mov [ecx], ebp
    Push(c, c.ecx);  // 0049F976 push ecx
    c.ecx = c.esp;  // 0049F977 mov ecx, esp
    W32(c.ecx, c.eax);  // 0049F979 mov [ecx], eax
    CallAt(c, 0x004906C0, 0x0049F980);  // 0049F97B call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 0049F980 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 0049F983 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 0049F987 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011D640, 0x0049F991);  // 0049F98C call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0049F991 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0049F995 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x0049F99F);  // 0049F99A call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0049F99F lea ecx, [esp+0x20]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049F9A3 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049F9AC);  // 0049F9A7 call 0x0011D640
    Push(c, c.ecx);  // 0049F9AC push ecx
    c.eax = c.esp;  // 0049F9AD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049F9AF mov [esp+0x2C], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0049F9B3 mov byte ptr [eax], bl
    CallAt(c, 0x004753A0, 0x0049F9BA);  // 0049F9B5 call 0x004753A0
    c.esp = c.esp + 0x4u;  // 0049F9BA add esp, 0x04
    Push(c, 0x7FBA94u);  // 0049F9BD push 0x7FBA94
    c.ecx = c.esp + 0x18u;  // 0049F9C2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049F9CB);  // 0049F9C6 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0049F9CB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0049F9D0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 0049F9D4 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011EB50, 0x0049F9DE);  // 0049F9D9 call 0x0011EB50
    Push(c, 0x7FBA78u);  // 0049F9DE push 0x7FBA78
    c.ecx = c.esp + 0x20u;  // 0049F9E3 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 0049F9E7 mov byte ptr [esp+0x48], 0x08
    CallAt(c, 0x0011EB50, 0x0049F9F1);  // 0049F9EC call 0x0011EB50
    Push(c, c.ebx);  // 0049F9F1 push ebx
    Push(c, c.ebx);  // 0049F9F2 push ebx
    Push(c, c.ebx);  // 0049F9F3 push ebx
    c.edx = c.esp + 0x20u;  // 0049F9F4 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0049F9F8 push 0xD786B4C
    Push(c, c.edx);  // 0049F9FD push edx
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 0049F9FE mov byte ptr [esp+0x58], 0x09
    W8(c.esp + 0x26u, uint8_t(0x1u));  // 0049FA03 mov byte ptr [esp+0x26], 0x01
    W32(c.esp + 0x38u, 0x72DDB273u);  // 0049FA08 mov dword ptr [esp+0x38], 0x72DDB273
    W8(c.esp + 0x27u, uint8_t(0x1u));  // 0049FA10 mov byte ptr [esp+0x27], 0x01
    CallAt(c, R32(0x9221C4u), 0x0049FA1B);  // 0049FA15 call [0x009221C4]
    Push(c, c.ebx);  // 0049FA1B push ebx
    W32(c.esp + 0x40u, c.eax);  // 0049FA1C mov [esp+0x40], eax
    Push(c, c.ebx);  // 0049FA20 push ebx
    c.eax = c.esp + 0x34u;  // 0049FA21 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0049FA25 push eax
    c.ecx = c.esp + 0x3Cu;  // 0049FA26 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0049FA2A push ecx
    CallAt(c, R32(0x9221CCu), 0x0049FA31);  // 0049FA2B call [0x009221CC]
    c.esp = c.esp + 0x24u;  // 0049FA31 add esp, 0x24
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0049FA37 mov [esp+0x20], eax
    if (ua == ub) {  // 0049FA3B jnz 0x0049FA41
        W32(c.esp + 0x20u, c.ebx);  // 0049FA3D mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 0049FA41 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049FA47 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049FA4D add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 0049FA55 jnbe 0x0049FA62
        Push(c, 0x4u);  // 0049FA57 push 0x04
        Push(c, 0x1u);  // 0049FA59 push 0x01
        c.ecx = c.esi;  // 0049FA5B mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049FA62);  // 0049FA5D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0049FA62 mov esi, [esi]
    c.edx = c.esp + 0x12u;  // 0049FA64 lea edx, [esp+0x12]
    Push(c, c.edx);  // 0049FA68 push edx
    c.eax = c.esp + 0x28u;  // 0049FA69 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0049FA6D push eax
    c.ecx = c.esp + 0x1Bu;  // 0049FA6E lea ecx, [esp+0x1B]
    Push(c, c.ecx);  // 0049FA72 push ecx
    c.edx = c.esp + 0x34u;  // 0049FA73 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0049FA77 push edx
    c.eax = c.esp + 0x30u;  // 0049FA78 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0049FA7C push eax
    Push(c, c.ecx);  // 0049FA7D push ecx
    c.ecx = R32(c.esi);  // 0049FA7E mov ecx, [esi]
    c.eax = c.esp;  // 0049FA80 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0049FA82 mov [esp+0x44], esp
    Push(c, 0x47D170u);  // 0049FA86 push 0x47D170
    Push(c, c.ebx);  // 0049FA8B push ebx
    Push(c, c.ebx);  // 0049FA8C push ebx
    Push(c, c.ebx);  // 0049FA8D push ebx
    Push(c, c.ebx);  // 0049FA8E push ebx
    W32(c.eax, c.ecx);  // 0049FA8F mov [eax], ecx
    CallAt(c, 0x004B0730, 0x0049FA96);  // 0049FA91 call 0x004B0730
    c.esp = c.esp + 0x2Cu;  // 0049FA96 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 0049FA99 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x8u));  // 0049FA9D mov byte ptr [esp+0x44], 0x08
    CallAt(c, 0x0011D640, 0x0049FAA7);  // 0049FAA2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0049FAA7 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 0049FAAB mov byte ptr [esp+0x44], 0x07
    CallAt(c, 0x0011D640, 0x0049FAB5);  // 0049FAB0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0049FAB5 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049FAB9 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049FAC2);  // 0049FABD call 0x0011D640
    c.ecx = R32(0x921D04u);  // 0049FAC2 mov ecx, [0x00921D04]
    if (c.ecx != c.ebx) {  // 0049FACA jz 0x0049FAD1
        c.ecx = c.ecx + 0x4u;  // 0049FACC add ecx, 0x04
        goto loc_0049FAD3;  // 0049FACF jmp 0x0049FAD3
    }
    c.ecx = 0u;  // 0049FAD1 xor ecx, ecx
loc_0049FAD3:
    c.edx = R32(c.ecx);  // 0049FAD3 mov edx, [ecx]
    c.eax = 0x72DDB273u;  // 0049FAD5 mov eax, 0x72DDB273
    Push(c, c.eax);  // 0049FADA push eax
    Push(c, c.ecx);  // 0049FADB push ecx
    c.eax = c.esp;  // 0049FADC mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0049FADE mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0049FAE2 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0049FAE9);  // 0049FAE4 call 0x0011E570
    c.esi = R32(0x921D04u);  // 0049FAE9 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049FAEF mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049FAF5 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 0049FAFB add esp, 0x08
    if (c.eax <= c.ebx) {  // 0049FB00 jnbe 0x0049FB0D
        Push(c, 0x4u);  // 0049FB02 push 0x04
        Push(c, 0x1u);  // 0049FB04 push 0x01
        c.ecx = c.esi;  // 0049FB06 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049FB0D);  // 0049FB08 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0049FB0D mov esi, [esi]
    c.eax = R32(c.esi);  // 0049FB0F mov eax, [esi]
    Push(c, c.ebx);  // 0049FB11 push ebx
    Push(c, c.eax);  // 0049FB12 push eax
    CallAt(c, R32(0x92255Cu), 0x0049FB19);  // 0049FB13 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 0049FB19 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0049FB1C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0049FB21 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0049FB2A);  // 0049FB25 call 0x0011EB50
    Push(c, 0x7FBA64u);  // 0049FB2A push 0x7FBA64
    c.ecx = c.esp + 0x20u;  // 0049FB2F lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0049FB33 mov byte ptr [esp+0x48], 0x0A
    CallAt(c, 0x0011EB50, 0x0049FB3D);  // 0049FB38 call 0x0011EB50
    Push(c, c.ebx);  // 0049FB3D push ebx
    Push(c, c.ebx);  // 0049FB3E push ebx
    c.eax = c.esp + 0x20u;  // 0049FB3F lea eax, [esp+0x20]
    Push(c, c.eax);  // 0049FB43 push eax
    c.ecx = c.esp + 0x28u;  // 0049FB44 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049FB48 push ecx
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 0049FB49 mov byte ptr [esp+0x54], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0049FB54);  // 0049FB4E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049FB54 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0049FB5A mov [esp+0x20], eax
    if (ua == ub) {  // 0049FB5E jnz 0x0049FB64
        W32(c.esp + 0x20u, c.ebx);  // 0049FB60 mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 0049FB64 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049FB6A mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049FB70 add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 0049FB78 jnbe 0x0049FB85
        Push(c, 0x4u);  // 0049FB7A push 0x04
        Push(c, 0x1u);  // 0049FB7C push 0x01
        c.ecx = c.esi;  // 0049FB7E mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049FB85);  // 0049FB80 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0049FB85 mov esi, [esi]
    c.eax = R32(c.esi);  // 0049FB87 mov eax, [esi]
    c.edx = c.esp + 0x20u;  // 0049FB89 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0049FB8D push edx
    Push(c, c.eax);  // 0049FB8E push eax
    CallAt(c, R32(0x922688u), 0x0049FB95);  // 0049FB8F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049FB95 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0049FB98 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 0049FB9C mov byte ptr [esp+0x44], 0x0A
    CallAt(c, 0x0011D640, 0x0049FBA6);  // 0049FBA1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0049FBA6 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049FBAA mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049FBB3);  // 0049FBAE call 0x0011D640
    c.esi = R32(0x921D04u);  // 0049FBB3 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049FBB9 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049FBBF add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 0049FBC7 jnbe 0x0049FBD4
        Push(c, 0x4u);  // 0049FBC9 push 0x04
        Push(c, 0x1u);  // 0049FBCB push 0x01
        c.ecx = c.esi;  // 0049FBCD mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049FBD4);  // 0049FBCF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0049FBD4 mov esi, [esi]
    c.eax = R32(c.esi);  // 0049FBD6 mov eax, [esi]
    Push(c, c.ebx);  // 0049FBD8 push ebx
    Push(c, c.ebx);  // 0049FBD9 push ebx
    Push(c, c.ebx);  // 0049FBDA push ebx
    Push(c, c.eax);  // 0049FBDB push eax
    CallAt(c, R32(0x9223A0u), 0x0049FBE2);  // 0049FBDC call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 0049FBE2 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0049FBE5 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0049FBEA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0049FBF3);  // 0049FBEE call 0x0011EB50
    Push(c, 0x7FBA4Cu);  // 0049FBF3 push 0x7FBA4C
    c.ecx = c.esp + 0x20u;  // 0049FBF8 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0xCu));  // 0049FBFC mov byte ptr [esp+0x48], 0x0C
    CallAt(c, 0x0011EB50, 0x0049FC06);  // 0049FC01 call 0x0011EB50
    Push(c, c.ebx);  // 0049FC06 push ebx
    Push(c, c.ebx);  // 0049FC07 push ebx
    c.eax = c.esp + 0x20u;  // 0049FC08 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0049FC0C push eax
    c.ecx = c.esp + 0x28u;  // 0049FC0D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049FC11 push ecx
    W8(c.esp + 0x54u, uint8_t(0xDu));  // 0049FC12 mov byte ptr [esp+0x54], 0x0D
    CallAt(c, R32(0x9221CCu), 0x0049FC1D);  // 0049FC17 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049FC1D add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0049FC23 mov [esp+0x20], eax
    if (ua == ub) {  // 0049FC27 jnz 0x0049FC2D
        W32(c.esp + 0x20u, c.ebx);  // 0049FC29 mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 0049FC2D mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049FC33 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049FC39 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 0049FC42 jnbe 0x0049FC4F
        Push(c, 0x6u);  // 0049FC44 push 0x06
        Push(c, 0x3u);  // 0049FC46 push 0x03
        c.ecx = c.esi;  // 0049FC48 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049FC4F);  // 0049FC4A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0049FC4F mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0049FC51 add eax, 0x08
    c.eax = R32(c.eax);  // 0049FC54 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0049FC56 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0049FC5A push edx
    Push(c, c.eax);  // 0049FC5B push eax
    CallAt(c, R32(0x922688u), 0x0049FC62);  // 0049FC5C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049FC62 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0049FC65 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0xCu));  // 0049FC69 mov byte ptr [esp+0x44], 0x0C
    CallAt(c, 0x0011D640, 0x0049FC73);  // 0049FC6E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0049FC73 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049FC77 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049FC80);  // 0049FC7B call 0x0011D640
    Push(c, 0x3F000000u);  // 0049FC80 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0049FC8A);  // 0049FC85 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0049FC8A add esp, 0x04
    Push(c, 0x82DDA8u);  // 0049FC8D push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0049FC92 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0049FC9B);  // 0049FC96 call 0x0011EB50
    Push(c, 0x7FBA30u);  // 0049FC9B push 0x7FBA30
    c.ecx = c.esp + 0x20u;  // 0049FCA0 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0xEu));  // 0049FCA4 mov byte ptr [esp+0x48], 0x0E
    CallAt(c, 0x0011EB50, 0x0049FCAE);  // 0049FCA9 call 0x0011EB50
    Push(c, c.ebx);  // 0049FCAE push ebx
    Push(c, c.ebx);  // 0049FCAF push ebx
    c.eax = c.esp + 0x20u;  // 0049FCB0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0049FCB4 push eax
    c.ecx = c.esp + 0x28u;  // 0049FCB5 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049FCB9 push ecx
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 0049FCBA mov byte ptr [esp+0x54], 0x0F
    CallAt(c, R32(0x9221CCu), 0x0049FCC5);  // 0049FCBF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049FCC5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0049FCCB mov [esp+0x20], eax
    if (ua == ub) {  // 0049FCCF jnz 0x0049FCD5
        W32(c.esp + 0x20u, c.ebx);  // 0049FCD1 mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 0049FCD5 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049FCDB mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049FCE1 add esi, 0x8C8
    c.ebp = 0x1u;  // 0049FCE7 mov ebp, 0x01
    if (c.eax <= c.ebp) {  // 0049FCEE jnbe 0x0049FCFB
        Push(c, 0x5u);  // 0049FCF0 push 0x05
        Push(c, 0x2u);  // 0049FCF2 push 0x02
        c.ecx = c.esi;  // 0049FCF4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049FCFB);  // 0049FCF6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0049FCFB mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0049FCFD add eax, 0x04
    c.eax = R32(c.eax);  // 0049FD00 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0049FD02 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0049FD06 push edx
    Push(c, c.eax);  // 0049FD07 push eax
    CallAt(c, R32(0x922688u), 0x0049FD0E);  // 0049FD08 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049FD0E add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0049FD11 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0xEu));  // 0049FD15 mov byte ptr [esp+0x44], 0x0E
    CallAt(c, 0x0011D640, 0x0049FD1F);  // 0049FD1A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0049FD1F lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049FD23 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049FD2C);  // 0049FD27 call 0x0011D640
    Push(c, 0x3F000000u);  // 0049FD2C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0049FD36);  // 0049FD31 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0049FD36 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0049FD39 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0049FD3E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0049FD47);  // 0049FD42 call 0x0011EB50
    Push(c, 0x7FBA18u);  // 0049FD47 push 0x7FBA18
    c.ecx = c.esp + 0x20u;  // 0049FD4C lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 0049FD50 mov byte ptr [esp+0x48], 0x10
    CallAt(c, 0x0011EB50, 0x0049FD5A);  // 0049FD55 call 0x0011EB50
    Push(c, c.ebx);  // 0049FD5A push ebx
    Push(c, c.ebx);  // 0049FD5B push ebx
    c.eax = c.esp + 0x20u;  // 0049FD5C lea eax, [esp+0x20]
    Push(c, c.eax);  // 0049FD60 push eax
    c.ecx = c.esp + 0x28u;  // 0049FD61 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049FD65 push ecx
    W8(c.esp + 0x54u, uint8_t(0x11u));  // 0049FD66 mov byte ptr [esp+0x54], 0x11
    CallAt(c, R32(0x9221CCu), 0x0049FD71);  // 0049FD6B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049FD71 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0049FD77 mov [esp+0x20], eax
    if (ua == ub) {  // 0049FD7B jnz 0x0049FD81
        W32(c.esp + 0x20u, c.ebx);  // 0049FD7D mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 0049FD81 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049FD87 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049FD8D add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 0049FD96 jnbe 0x0049FDA3
        Push(c, 0x7u);  // 0049FD98 push 0x07
        Push(c, 0x4u);  // 0049FD9A push 0x04
        c.ecx = c.esi;  // 0049FD9C mov ecx, esi
        CallAt(c, 0x00015A90, 0x0049FDA3);  // 0049FD9E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0049FDA3 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 0049FDA5 add eax, 0x0C
    c.eax = R32(c.eax);  // 0049FDA8 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0049FDAA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0049FDAE push edx
    Push(c, c.eax);  // 0049FDAF push eax
    CallAt(c, R32(0x922688u), 0x0049FDB6);  // 0049FDB0 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049FDB6 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0049FDB9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x10u));  // 0049FDBD mov byte ptr [esp+0x44], 0x10
    CallAt(c, 0x0011D640, 0x0049FDC7);  // 0049FDC2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0049FDC7 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049FDCB mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049FDD4);  // 0049FDCF call 0x0011D640
    Push(c, 0x3F000000u);  // 0049FDD4 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0049FDDE);  // 0049FDD9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0049FDDE add esp, 0x04
    Push(c, 0x7FB9F4u);  // 0049FDE1 push 0x7FB9F4
    c.ecx = c.esp + 0x24u;  // 0049FDE6 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0049FDEF);  // 0049FDEA call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0049FDEF mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049FDF4 push eax
    Push(c, c.ecx);  // 0049FDF5 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0049FDF6 mov [esp+0x34], esp
    c.esi = c.esp;  // 0049FDFA mov esi, esp
    Push(c, c.ebx);  // 0049FDFC push ebx
    Push(c, c.ebx);  // 0049FDFD push ebx
    Push(c, c.ebx);  // 0049FDFE push ebx
    c.eax = c.esp + 0x34u;  // 0049FDFF lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0049FE03 push 0xD786B4C
    Push(c, c.eax);  // 0049FE08 push eax
    W8(c.esp + 0x60u, uint8_t(0x12u));  // 0049FE09 mov byte ptr [esp+0x60], 0x12
    CallAt(c, R32(0x9221C4u), 0x0049FE14);  // 0049FE0E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049FE14 add esp, 0x14
    W32(c.esi, c.eax);  // 0049FE17 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0049FE1E);  // 0049FE19 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049FE1E add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0049FE21 lea ecx, [esp+0x20]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049FE25 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049FE2E);  // 0049FE29 call 0x0011D640
    Push(c, 0x7FB9D4u);  // 0049FE2E push 0x7FB9D4
    c.ecx = c.esp + 0x24u;  // 0049FE33 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0049FE3C);  // 0049FE37 call 0x0011EB50
    Push(c, c.ebx);  // 0049FE3C push ebx
    Push(c, c.ebx);  // 0049FE3D push ebx
    Push(c, c.ebx);  // 0049FE3E push ebx
    c.ecx = c.esp + 0x2Cu;  // 0049FE3F lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0049FE43 push 0xD786B4C
    Push(c, c.ecx);  // 0049FE48 push ecx
    W8(c.esp + 0x58u, uint8_t(0x13u));  // 0049FE49 mov byte ptr [esp+0x58], 0x13
    CallAt(c, R32(0x9221C4u), 0x0049FE54);  // 0049FE4E call [0x009221C4]
    Push(c, 0x10u);  // 0049FE54 push 0x10
    c.esi = c.eax;  // 0049FE56 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0049FE5E);  // 0049FE58 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0049FE5E add esp, 0x18
    ua = c.eax; ub = c.ebx;
    c.edi = 0x484C30u;  // 0049FE63 mov edi, 0x484C30
    if (ua != ub) {  // 0049FE68 jz 0x0049FE7B
        W32(c.eax, 0x7F4A1Cu);  // 0049FE6A mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0049FE70 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0049FE73 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0049FE76 mov [eax+0x0C], ebx
        goto loc_0049FE7D;  // 0049FE79 jmp 0x0049FE7D
    }
    c.eax = 0u;  // 0049FE7B xor eax, eax
loc_0049FE7D:
    Push(c, c.ebx);  // 0049FE7D push ebx
    Push(c, c.eax);  // 0049FE7E push eax
    Push(c, c.esi);  // 0049FE7F push esi
    Push(c, c.ebx);  // 0049FE80 push ebx
    Push(c, c.ebx);  // 0049FE81 push ebx
    Push(c, c.ebx);  // 0049FE82 push ebx
    CallAt(c, R32(0x92216Cu), 0x0049FE89);  // 0049FE83 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0049FE89 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0049FE8C lea ecx, [esp+0x20]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049FE90 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049FE99);  // 0049FE94 call 0x0011D640
    Push(c, 0x7FB9B4u);  // 0049FE99 push 0x7FB9B4
    c.ecx = c.esp + 0x24u;  // 0049FE9E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0049FEA7);  // 0049FEA2 call 0x0011EB50
    Push(c, c.ebx);  // 0049FEA7 push ebx
    Push(c, c.ebx);  // 0049FEA8 push ebx
    Push(c, c.ebx);  // 0049FEA9 push ebx
    c.edx = c.esp + 0x2Cu;  // 0049FEAA lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0049FEAE push 0xD786B4C
    Push(c, c.edx);  // 0049FEB3 push edx
    W8(c.esp + 0x58u, uint8_t(0x14u));  // 0049FEB4 mov byte ptr [esp+0x58], 0x14
    CallAt(c, R32(0x9221C4u), 0x0049FEBF);  // 0049FEB9 call [0x009221C4]
    Push(c, 0x10u);  // 0049FEBF push 0x10
    c.esi = c.eax;  // 0049FEC1 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0049FEC9);  // 0049FEC3 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0049FEC9 add esp, 0x18
    if (c.eax != c.ebx) {  // 0049FECE jz 0x0049FEE1
        W32(c.eax, 0x7F4A1Cu);  // 0049FED0 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0049FED6 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0049FED9 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0049FEDC mov [eax+0x0C], ebp
        goto loc_0049FEE3;  // 0049FEDF jmp 0x0049FEE3
    }
    c.eax = 0u;  // 0049FEE1 xor eax, eax
loc_0049FEE3:
    Push(c, c.ebx);  // 0049FEE3 push ebx
    Push(c, c.eax);  // 0049FEE4 push eax
    Push(c, c.esi);  // 0049FEE5 push esi
    Push(c, c.ebx);  // 0049FEE6 push ebx
    Push(c, c.ebx);  // 0049FEE7 push ebx
    Push(c, c.ebx);  // 0049FEE8 push ebx
    CallAt(c, R32(0x92216Cu), 0x0049FEEF);  // 0049FEE9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0049FEEF add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0049FEF2 lea ecx, [esp+0x20]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0049FEF6 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0049FEFF);  // 0049FEFA call 0x0011D640
    Push(c, 0x3F800000u);  // 0049FEFF push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0049FF09);  // 0049FF04 call 0x0011E4F0
    c.ecx = c.esp;  // 0049FF09 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0049FF0B mov [esp+0x30], esp
    Push(c, 0x7FB998u);  // 0049FF0F push 0x7FB998
    CallAt(c, 0x0011EB50, 0x0049FF19);  // 0049FF14 call 0x0011EB50
    Push(c, c.ecx);  // 0049FF19 push ecx
    c.ecx = R32(0x921D04u);  // 0049FF1A mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 0049FF20 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 0049FF26 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0049FF28 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0049FF2C mov [eax], edx
    CallAt(c, 0x00474FA0, 0x0049FF33);  // 0049FF2E call 0x00474FA0
    Push(c, 0x40400000u);  // 0049FF33 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0049FF3D);  // 0049FF38 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0049FF3D add esp, 0x0C
    Push(c, 0x7FB98Cu);  // 0049FF40 push 0x7FB98C
    c.ecx = c.esp + 0x1Cu;  // 0049FF45 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0049FF4E);  // 0049FF49 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0049FF4E push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0049FF53 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x15u));  // 0049FF57 mov byte ptr [esp+0x48], 0x15
    CallAt(c, 0x0011EB50, 0x0049FF61);  // 0049FF5C call 0x0011EB50
    Push(c, 0x7FB974u);  // 0049FF61 push 0x7FB974
    c.ecx = c.esp + 0x24u;  // 0049FF66 lea ecx, [esp+0x24]
    W8(c.esp + 0x48u, uint8_t(0x16u));  // 0049FF6A mov byte ptr [esp+0x48], 0x16
    CallAt(c, 0x0011EB50, 0x0049FF74);  // 0049FF6F call 0x0011EB50
    Push(c, c.ebx);  // 0049FF74 push ebx
    Push(c, c.ebx);  // 0049FF75 push ebx
    Push(c, c.ebx);  // 0049FF76 push ebx
    c.eax = c.esp + 0x24u;  // 0049FF77 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0049FF7B push 0xD786B4C
    Push(c, c.eax);  // 0049FF80 push eax
    W8(c.esp + 0x58u, uint8_t(0x17u));  // 0049FF81 mov byte ptr [esp+0x58], 0x17
    CallAt(c, R32(0x9221C4u), 0x0049FF8C);  // 0049FF86 call [0x009221C4]
    Push(c, c.ebx);  // 0049FF8C push ebx
    Push(c, c.ebx);  // 0049FF8D push ebx
    c.ecx = c.esp + 0x38u;  // 0049FF8E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0049FF92 push ecx
    c.edx = c.esp + 0x40u;  // 0049FF93 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0049FF97 push edx
    c.ebp = c.eax;  // 0049FF98 mov ebp, eax
    CallAt(c, R32(0x9221CCu), 0x0049FFA0);  // 0049FF9A call [0x009221CC]
    c.edi = R32(0x921D04u);  // 0049FFA0 mov edi, [0x00921D04]
    c.esi = c.eax;  // 0049FFA6 mov esi, eax
    c.eax = R32(c.edi + 0x8D0u);  // 0049FFA8 mov eax, [edi+0x8D0]
    c.esp = c.esp + 0x24u;  // 0049FFAE add esp, 0x24
    zf = c.esi == 0xFFFFFFFFu;  // 0049FFB1 cmp esi, 0xFFFFFFFF
    if (zf) c.esi = c.ebx;  // 0049FFB4 cmovz esi, ebx
    c.edi = c.edi + 0x8C8u;  // 0049FFB7 add edi, 0x8C8
    if (c.eax <= c.ebx) {  // 0049FFBF jnbe 0x0049FFCC
        Push(c, 0x4u);  // 0049FFC1 push 0x04
        Push(c, 0x1u);  // 0049FFC3 push 0x01
        c.ecx = c.edi;  // 0049FFC5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0049FFCC);  // 0049FFC7 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0049FFCC mov edi, [edi]
    c.edi = R32(c.edi);  // 0049FFCE mov edi, [edi]
    Push(c, 0x14u);  // 0049FFD0 push 0x14
    CallAt(c, R32(0x922928u), 0x0049FFD8);  // 0049FFD2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0049FFD8 add esp, 0x04
    if (c.eax != c.ebx) {  // 0049FFDD jz 0x0049FFF7
        W32(c.eax, 0x7F8FB8u);  // 0049FFDF mov dword ptr [eax], 0x7F8FB8
        W32(c.eax + 0x4u, 0x49B6F0u);  // 0049FFE5 mov dword ptr [eax+0x04], 0x49B6F0
        W32(c.eax + 0x8u, c.edi);  // 0049FFEC mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0049FFEF mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0049FFF2 mov [eax+0x10], ebp
        goto loc_0049FFF9;  // 0049FFF5 jmp 0x0049FFF9
    }
    c.eax = 0u;  // 0049FFF7 xor eax, eax
loc_0049FFF9:
    Push(c, c.ebx);  // 0049FFF9 push ebx
    Push(c, c.eax);  // 0049FFFA push eax
    Push(c, c.edi);  // 0049FFFB push edi
    Push(c, c.ebx);  // 0049FFFC push ebx
    Push(c, c.ebx);  // 0049FFFD push ebx
    Push(c, c.ebx);  // 0049FFFE push ebx
    CallAt(c, R32(0x92216Cu), 0x004A0005);  // 0049FFFF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A0005 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004A0008 lea ecx, [esp+0x20]
    W8(c.esp + 0x44u, uint8_t(0x16u));  // 004A000C mov byte ptr [esp+0x44], 0x16
    CallAt(c, 0x0011D640, 0x004A0016);  // 004A0011 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A0016 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x15u));  // 004A001A mov byte ptr [esp+0x44], 0x15
    CallAt(c, 0x0011D640, 0x004A0024);  // 004A001F call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A0024 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A0028 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004A0031);  // 004A002C call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A0031 mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A0038 jz 0x004A003F
        c.ecx = c.eax + 0x4u;  // 004A003A lea ecx, [eax+0x04]
        goto loc_004A0041;  // 004A003D jmp 0x004A0041
    }
    c.ecx = 0u;  // 004A003F xor ecx, ecx
loc_004A0041:
    c.eax = 0x726FB858u;  // 004A0041 mov eax, 0x726FB858
    Push(c, c.eax);  // 004A0046 push eax
    Push(c, c.ecx);  // 004A0047 push ecx
    c.ecx = R32(c.ecx);  // 004A0048 mov ecx, [ecx]
    c.eax = c.esp;  // 004A004A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A004C mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 004A0050 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A0057);  // 004A0052 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A0057 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A005A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A005F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A0068);  // 004A0063 call 0x0011EB50
    Push(c, 0x7FB960u);  // 004A0068 push 0x7FB960
    c.ecx = c.esp + 0x20u;  // 004A006D lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x18u));  // 004A0071 mov byte ptr [esp+0x48], 0x18
    CallAt(c, 0x0011EB50, 0x004A007B);  // 004A0076 call 0x0011EB50
    Push(c, c.ebx);  // 004A007B push ebx
    Push(c, c.ebx);  // 004A007C push ebx
    c.edx = c.esp + 0x20u;  // 004A007D lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A0081 push edx
    c.eax = c.esp + 0x28u;  // 004A0082 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A0086 push eax
    W8(c.esp + 0x54u, uint8_t(0x19u));  // 004A0087 mov byte ptr [esp+0x54], 0x19
    CallAt(c, R32(0x9221CCu), 0x004A0092);  // 004A008C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A0092 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004A0098 mov [esp+0x20], eax
    if (ua == ub) {  // 004A009C jnz 0x004A00A2
        W32(c.esp + 0x20u, c.ebx);  // 004A009E mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 004A00A2 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A00A8 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A00AE add esi, 0x8C8
    c.edi = 0x2u;  // 004A00B4 mov edi, 0x02
    if (c.eax <= c.edi) {  // 004A00BB jnbe 0x004A00C8
        Push(c, 0x6u);  // 004A00BD push 0x06
        Push(c, 0x3u);  // 004A00BF push 0x03
        c.ecx = c.esi;  // 004A00C1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A00C8);  // 004A00C3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A00C8 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004A00CA add eax, 0x08
    c.eax = R32(c.eax);  // 004A00CD mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004A00CF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A00D3 push ecx
    Push(c, c.eax);  // 004A00D4 push eax
    CallAt(c, R32(0x922688u), 0x004A00DB);  // 004A00D5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A00DB add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A00DE lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x18u));  // 004A00E2 mov byte ptr [esp+0x44], 0x18
    CallAt(c, 0x0011D640, 0x004A00EC);  // 004A00E7 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A00EC lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A00F0 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004A00F9);  // 004A00F4 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 004A00F9 mov ecx, [0x00921D04]
    if (c.ecx != c.ebx) {  // 004A0101 jz 0x004A0108
        c.ecx = c.ecx + 0x4u;  // 004A0103 add ecx, 0x04
        goto loc_004A010A;  // 004A0106 jmp 0x004A010A
    }
    c.ecx = 0u;  // 004A0108 xor ecx, ecx
loc_004A010A:
    c.edx = R32(c.ecx);  // 004A010A mov edx, [ecx]
    c.eax = 0xE92ADFF1u;  // 004A010C mov eax, 0xE92ADFF1
    Push(c, c.eax);  // 004A0111 push eax
    Push(c, c.ecx);  // 004A0112 push ecx
    c.eax = c.esp;  // 004A0113 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A0115 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 004A0119 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004A0120);  // 004A011B call 0x0011E570
    c.ecx = R32(c.esp + 0x40u);  // 004A0120 mov ecx, [esp+0x40]
    c.eax = 0u;  // 004A0124 xor eax, eax
    c.esp = c.esp + 0x8u;  // 004A0126 add esp, 0x08
    c.esi = 0u;  // 004A0129 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004A012D setnle al
    if (c.eax == c.ebx) goto loc_004A0175;  // 004A0132 jz 0x004A0175
loc_004A0134:
    if (c.esi < c.ecx) {  // 004A0136 jnb 0x004A0141
        c.eax = R32(c.esp + 0x30u);  // 004A0138 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 004A013C lea eax, [eax+esi*4]
        goto loc_004A0159;  // 004A013F jmp 0x004A0159
    }
    c.eax = c.esi + 0x1u;  // 004A0141 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004A0144 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004A0147 push ecx
    Push(c, c.eax);  // 004A0148 push eax
    c.ecx = c.esp + 0x38u;  // 004A0149 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x004A0152);  // 004A014D call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 004A0152 mov edx, [esp+0x30]
    c.eax = c.edx + c.esi * 4;  // 004A0156 lea eax, [edx+esi*4]
loc_004A0159:
    c.eax = R32(c.eax);  // 004A0159 mov eax, [eax]
    Push(c, c.eax);  // 004A015B push eax
    CallAt(c, R32(0x922540u), 0x004A0162);  // 004A015C call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 004A0162 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 004A0166 add esp, 0x04
    c.esi = c.esi + 1u;  // 004A0169 inc esi
    c.eax = 0u;  // 004A016A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004A016E setl al
    if (c.eax != c.ebx) goto loc_004A0134;  // 004A0173 jnz 0x004A0134
loc_004A0175:
    Push(c, 0x7FB9D4u);  // 004A0175 push 0x7FB9D4
    c.ecx = c.esp + 0x24u;  // 004A017A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A0183);  // 004A017E call 0x0011EB50
    Push(c, c.ebx);  // 004A0183 push ebx
    Push(c, c.ebx);  // 004A0184 push ebx
    Push(c, c.ebx);  // 004A0185 push ebx
    c.eax = c.esp + 0x2Cu;  // 004A0186 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A018A push 0xD786B4C
    Push(c, c.eax);  // 004A018F push eax
    W8(c.esp + 0x58u, uint8_t(0x1Au));  // 004A0190 mov byte ptr [esp+0x58], 0x1A
    CallAt(c, R32(0x9221C4u), 0x004A019B);  // 004A0195 call [0x009221C4]
    Push(c, 0x8B942950u);  // 004A019B push 0x8B942950
    Push(c, c.eax);  // 004A01A0 push eax
    CallAt(c, R32(0x9221A4u), 0x004A01A7);  // 004A01A1 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 004A01A7 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004A01AA lea ecx, [esp+0x20]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A01AE mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004A01B7);  // 004A01B2 call 0x0011D640
    Push(c, 0x7FB9B4u);  // 004A01B7 push 0x7FB9B4
    c.ecx = c.esp + 0x24u;  // 004A01BC lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A01C5);  // 004A01C0 call 0x0011EB50
    Push(c, c.ebx);  // 004A01C5 push ebx
    Push(c, c.ebx);  // 004A01C6 push ebx
    Push(c, c.ebx);  // 004A01C7 push ebx
    c.ecx = c.esp + 0x2Cu;  // 004A01C8 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A01CC push 0xD786B4C
    Push(c, c.ecx);  // 004A01D1 push ecx
    W8(c.esp + 0x58u, uint8_t(0x1Bu));  // 004A01D2 mov byte ptr [esp+0x58], 0x1B
    CallAt(c, R32(0x9221C4u), 0x004A01DD);  // 004A01D7 call [0x009221C4]
    Push(c, 0x8B942951u);  // 004A01DD push 0x8B942951
    Push(c, c.eax);  // 004A01E2 push eax
    CallAt(c, R32(0x9221A4u), 0x004A01E9);  // 004A01E3 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 004A01E9 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004A01EC lea ecx, [esp+0x20]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A01F0 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004A01F9);  // 004A01F4 call 0x0011D640
    Push(c, 0x3F000000u);  // 004A01F9 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A0203);  // 004A01FE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A0203 add esp, 0x04
    c.eax = 0xD786B4Cu;  // 004A0206 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A020B push eax
    Push(c, c.ecx);  // 004A020C push ecx
    c.ecx = c.esp;  // 004A020D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004A020F mov [esp+0x34], esp
    Push(c, 0x7FB94Cu);  // 004A0213 push 0x7FB94C
    CallAt(c, 0x0011EB50, 0x004A021D);  // 004A0218 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A0222);  // 004A021D call 0x00474830
    Push(c, 0x3F800000u);  // 004A0222 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004A022C);  // 004A0227 call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 004A022C mov eax, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 004A0231 add esp, 0x0C
    if (c.eax != c.ebx) {  // 004A0236 jz 0x004A023D
        c.eax = c.eax + 0x4u;  // 004A0238 add eax, 0x04
        goto loc_004A023F;  // 004A023B jmp 0x004A023F
    }
    c.eax = 0u;  // 004A023D xor eax, eax
loc_004A023F:
    c.eax = R32(c.eax);  // 004A023F mov eax, [eax]
    Push(c, 0xD32323Du);  // 004A0241 push 0xD32323D
    Push(c, c.eax);  // 004A0246 push eax
    CallAt(c, R32(0x9221A4u), 0x004A024D);  // 004A0247 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004A024D add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A0250 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A0255 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A025E);  // 004A0259 call 0x0011EB50
    Push(c, 0x7FB930u);  // 004A025E push 0x7FB930
    c.ecx = c.esp + 0x20u;  // 004A0263 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x1Cu));  // 004A0267 mov byte ptr [esp+0x48], 0x1C
    CallAt(c, 0x0011EB50, 0x004A0271);  // 004A026C call 0x0011EB50
    Push(c, c.ebx);  // 004A0271 push ebx
    Push(c, c.ebx);  // 004A0272 push ebx
    c.edx = c.esp + 0x20u;  // 004A0273 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A0277 push edx
    c.eax = c.esp + 0x28u;  // 004A0278 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A027C push eax
    W8(c.esp + 0x54u, uint8_t(0x1Du));  // 004A027D mov byte ptr [esp+0x54], 0x1D
    CallAt(c, R32(0x9221CCu), 0x004A0288);  // 004A0282 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A0288 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004A028E mov [esp+0x20], eax
    if (ua == ub) {  // 004A0292 jnz 0x004A0298
        W32(c.esp + 0x20u, c.ebx);  // 004A0294 mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 004A0298 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A029E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A02A4 add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004A02AD jnbe 0x004A02B9
        Push(c, 0x5u);  // 004A02AF push 0x05
        Push(c, c.edi);  // 004A02B1 push edi
        c.ecx = c.esi;  // 004A02B2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A02B9);  // 004A02B4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A02B9 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004A02BB add eax, 0x04
    c.eax = R32(c.eax);  // 004A02BE mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004A02C0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A02C4 push ecx
    Push(c, c.eax);  // 004A02C5 push eax
    CallAt(c, R32(0x922688u), 0x004A02CC);  // 004A02C6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A02CC add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A02CF lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x1Cu));  // 004A02D3 mov byte ptr [esp+0x44], 0x1C
    CallAt(c, 0x0011D640, 0x004A02DD);  // 004A02D8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A02DD lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A02E1 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004A02EA);  // 004A02E5 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004A02EA push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A02EF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A02F8);  // 004A02F3 call 0x0011EB50
    Push(c, 0x7FB914u);  // 004A02F8 push 0x7FB914
    c.ecx = c.esp + 0x20u;  // 004A02FD lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x1Eu));  // 004A0301 mov byte ptr [esp+0x48], 0x1E
    CallAt(c, 0x0011EB50, 0x004A030B);  // 004A0306 call 0x0011EB50
    Push(c, c.ebx);  // 004A030B push ebx
    Push(c, c.ebx);  // 004A030C push ebx
    c.edx = c.esp + 0x20u;  // 004A030D lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A0311 push edx
    c.eax = c.esp + 0x28u;  // 004A0312 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A0316 push eax
    W8(c.esp + 0x54u, uint8_t(0x1Fu));  // 004A0317 mov byte ptr [esp+0x54], 0x1F
    CallAt(c, R32(0x9221CCu), 0x004A0322);  // 004A031C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A0322 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004A0328 mov [esp+0x20], eax
    if (ua == ub) {  // 004A032C jnz 0x004A0332
        W32(c.esp + 0x20u, c.ebx);  // 004A032E mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 004A0332 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A0338 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A033E add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A0346 jnbe 0x004A0353
        Push(c, 0x6u);  // 004A0348 push 0x06
        Push(c, 0x3u);  // 004A034A push 0x03
        c.ecx = c.esi;  // 004A034C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A0353);  // 004A034E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A0353 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004A0355 add eax, 0x08
    c.eax = R32(c.eax);  // 004A0358 mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004A035A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A035E push ecx
    Push(c, c.eax);  // 004A035F push eax
    CallAt(c, R32(0x922688u), 0x004A0366);  // 004A0360 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A0366 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A0369 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x1Eu));  // 004A036D mov byte ptr [esp+0x44], 0x1E
    CallAt(c, 0x0011D640, 0x004A0377);  // 004A0372 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A0377 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A037B mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004A0384);  // 004A037F call 0x0011D640
    Push(c, 0x82DDA8u);  // 004A0384 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A0389 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A0392);  // 004A038D call 0x0011EB50
    Push(c, 0x7FB8F8u);  // 004A0392 push 0x7FB8F8
    c.ecx = c.esp + 0x20u;  // 004A0397 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x20u));  // 004A039B mov byte ptr [esp+0x48], 0x20
    CallAt(c, 0x0011EB50, 0x004A03A5);  // 004A03A0 call 0x0011EB50
    Push(c, c.ebx);  // 004A03A5 push ebx
    Push(c, c.ebx);  // 004A03A6 push ebx
    c.edx = c.esp + 0x20u;  // 004A03A7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A03AB push edx
    c.eax = c.esp + 0x28u;  // 004A03AC lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A03B0 push eax
    W8(c.esp + 0x54u, uint8_t(0x21u));  // 004A03B1 mov byte ptr [esp+0x54], 0x21
    CallAt(c, R32(0x9221CCu), 0x004A03BC);  // 004A03B6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A03BC add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004A03C2 mov [esp+0x20], eax
    if (ua == ub) {  // 004A03C6 jnz 0x004A03CC
        W32(c.esp + 0x20u, c.ebx);  // 004A03C8 mov [esp+0x20], ebx
    }
    c.esi = R32(0x921D04u);  // 004A03CC mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A03D2 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A03D8 add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 004A03E1 jnbe 0x004A03EE
        Push(c, 0x7u);  // 004A03E3 push 0x07
        Push(c, 0x4u);  // 004A03E5 push 0x04
        c.ecx = c.esi;  // 004A03E7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A03EE);  // 004A03E9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A03EE mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004A03F0 add eax, 0x0C
    c.eax = R32(c.eax);  // 004A03F3 mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004A03F5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A03F9 push ecx
    Push(c, c.eax);  // 004A03FA push eax
    CallAt(c, R32(0x922688u), 0x004A0401);  // 004A03FB call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A0401 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A0404 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x20u));  // 004A0408 mov byte ptr [esp+0x44], 0x20
    CallAt(c, 0x0011D640, 0x004A0412);  // 004A040D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A0412 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A0416 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004A041F);  // 004A041A call 0x0011D640
    Push(c, 0x3F800000u);  // 004A041F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004A0429);  // 004A0424 call 0x0011E4F0
    c.ecx = c.esp;  // 004A0429 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A042B mov [esp+0x30], esp
    Push(c, 0x7FB8DCu);  // 004A042F push 0x7FB8DC
    CallAt(c, 0x0011EB50, 0x004A0439);  // 004A0434 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004A0439 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004A043F push ecx
    c.ecx = R32(c.edx + 0x84Cu);  // 004A0440 mov ecx, [edx+0x84C]
    c.eax = c.esp;  // 004A0446 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A0448 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 004A044C mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x004A0453);  // 004A044E call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 004A0453 add esp, 0x04
    c.ecx = c.esp;  // 004A0456 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A0458 mov [esp+0x30], esp
    Push(c, 0x7FB8C0u);  // 004A045C push 0x7FB8C0
    CallAt(c, 0x0011EB50, 0x004A0466);  // 004A0461 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004A0466 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004A046C push ecx
    c.ecx = R32(c.edx + 0x850u);  // 004A046D mov ecx, [edx+0x850]
    c.eax = c.esp;  // 004A0473 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A0475 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 004A0479 mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x004A0480);  // 004A047B call 0x00470FE0
    c.eax = R32(c.esp + 0x38u);  // 004A0480 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 004A0484 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 004A0489 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 004A0491 jz 0x004A049C
        Push(c, c.eax);  // 004A0493 push eax
        CallAt(c, 0x002F5E10, 0x004A0499);  // 004A0494 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004A0499 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 004A049C mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 004A04A0 pop edi
    c.esi = Pop(c);  // 004A04A1 pop esi
    c.ebp = Pop(c);  // 004A04A2 pop ebp
    W32(c.fs_base, c.ecx);  // 004A04A3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A04AA pop ebx
    c.esp = c.esp + 0x38u;  // 004A04AB add esp, 0x38
    return Ret(c);  // 004A04AE ret
}

// BroLvl_oran_Event4Hangar1Stairs (004A04B0): calls the script interface's GScr_GetEntArray ("trigger_event4_hanger1_moveup_stairs"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("trigger_event4_hanger1_moveup_0"), Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's GScr_FindZone ("oran_zone06b"), Scr_WaitOnObject, BroLvl_oran_SetupEvent4Chains ("hanger1_retreat", "hanger1_attack"), the script interface's GScr_GetNode ("targetname", "node_event4_hanger1_moveup_0_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_oran_ApplyField02D62A20Args ("hanger1_spawners_always"), BroLvl_oran_Call474B30 ("hanger1_spawners_0"), BroLvl_oran_StartThread487D90 ("hanger1_spawners_2"), Scr_WaitFrames, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrThread_StartFunctor168, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrThread_StartFunctor168, Scr_WaitFrames, the script interface's GScr_GetEntArray ("trigger_event4_hanger1_moveup_1"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "node_event4_hanger1_moveup_1_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_oran_RemoveVehicleByName ("convoy2"), BroLvl_oran_RemoveVehicleByName ("convoy3"), Scr_WaitFrames, the script interface's GScr_GetEntArray ("trigger_event4_hanger1_moveup_2"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "node_event4_hanger1_moveup_2_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_WaitFrames, the script interface's GScr_GetEntArray ("trigger_event4_hanger1_moveup_3"), Scr_WaitTill, the script interface's GScr_GetEntArray ("hanger1_upper_spawner_0"), the script interface's GScr_Delete, the script interface's GScr_GetNode ("targetname", "node_event4_hanger1_moveup_3_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_GetEntArray_DynArray_Resize ("hanger1_battle_guy"), the script interface's Scr_QueueNotify, BroScr_DeleteLevelEntArrays, Scr_Wait, BroLvl_oran_StartThread4742A0 ("node_event4_hanger1_moveup_4_"), BroLvl_oran_GetEntArray_ScrIface_Alloc ("trigger_event4_hanger1_moveup_5_lower", "trigger_event4_hanger1_moveup_5_upper"), the script interface's GScr_GetEntArray ("hanger1_upper_spawner_1"), the script interface's GScr_Delete, the script interface's ScrActor_GetFloat_130c, Scr_GetEntArray ("hanger1_spawners_alley"), DynArray_Resize, the script interface's GScr_ForceSpawn, BroLvl_oran_StartThread4742A0 ("node_event4_hanger1_moveup_5_"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_oran_GetEntArray_DynArray_Resize ("hanger1_alley_guys"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "node_event4_hanger1_moveup_6_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "node_event4_hanger1_moveup_6_1"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event4_hanger1_moveup_6_2"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event4_hanger1_moveup_6_3"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's ScrActor_SetFloat_130c, DynArray_Resize, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetFloat_130c, Scr_Free (notify hashes 0xFFFFFFFF, 0x68B80268, 0x3DCCCCCD, 0x45D9F160, 0x3E800000, 0x40A00000, 0xE5942EDC, 0x3F000000, 0xDE974870); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); threads of BroLvl_oran_ZoneOverrideRelease; in an SEH frame, its script strings released
void BroLvl_oran_Event4Hangar1Stairs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A04B0 push 0xFFFFFFFF
    Push(c, 0x342289u);  // 004A04B2 push 0x342289
    c.eax = R32(c.fs_base);  // 004A04B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A04BD push eax
    W32(c.fs_base, c.esp);  // 004A04BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004A04C5 sub esp, 0x20
    Push(c, c.ebx);  // 004A04C8 push ebx
    Push(c, c.ebp);  // 004A04C9 push ebp
    c.ebp = 0u;  // 004A04CA xor ebp, ebp
    Push(c, c.esi);  // 004A04CC push esi
    Push(c, c.edi);  // 004A04CD push edi
    W32(c.esp + 0x24u, c.ebp);  // 004A04CE mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 004A04D2 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 004A04D6 mov [esp+0x2C], ebp
    Push(c, 0x7FBDB0u);  // 004A04DA push 0x7FBDB0
    c.ecx = c.esp + 0x14u;  // 004A04DF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 004A04E3 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x004A04EC);  // 004A04E7 call 0x0011EB50
    Push(c, c.ebp);  // 004A04EC push ebp
    Push(c, c.ebp);  // 004A04ED push ebp
    Push(c, c.ebp);  // 004A04EE push ebp
    c.eax = c.esp + 0x1Cu;  // 004A04EF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004A04F3 push 0xD786B4C
    Push(c, c.eax);  // 004A04F8 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 004A04F9 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004A0504);  // 004A04FE call [0x009221C4]
    Push(c, 0xCu);  // 004A0504 push 0x0C
    c.esi = c.eax;  // 004A0506 mov esi, eax
    CallAt(c, R32(0x922928u), 0x004A050E);  // 004A0508 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 004A050E add esp, 0x18
    if (c.eax != c.ebp) {  // 004A0513 jz 0x004A0527
        W32(c.eax, 0x7F5BA0u);  // 004A0515 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4785D0u);  // 004A051B mov dword ptr [eax+0x04], 0x4785D0
        W32(c.eax + 0x8u, c.esi);  // 004A0522 mov [eax+0x08], esi
        goto loc_004A0529;  // 004A0525 jmp 0x004A0529
    }
    c.eax = 0u;  // 004A0527 xor eax, eax
loc_004A0529:
    Push(c, c.ebp);  // 004A0529 push ebp
    Push(c, c.eax);  // 004A052A push eax
    Push(c, c.esi);  // 004A052B push esi
    Push(c, c.ebp);  // 004A052C push ebp
    Push(c, c.ebp);  // 004A052D push ebp
    Push(c, c.ebp);  // 004A052E push ebp
    CallAt(c, R32(0x92216Cu), 0x004A0535);  // 004A052F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A0535 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 004A0538 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A053C mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0546);  // 004A0541 call 0x0011D640
    Push(c, 0x7FBD90u);  // 004A0546 push 0x7FBD90
    c.ecx = c.esp + 0x14u;  // 004A054B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A0554);  // 004A054F call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A0554 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A0559 push eax
    Push(c, c.ecx);  // 004A055A push ecx
    W32(c.esp + 0x28u, c.esp);  // 004A055B mov [esp+0x28], esp
    c.esi = c.esp;  // 004A055F mov esi, esp
    Push(c, c.ebp);  // 004A0561 push ebp
    Push(c, c.ebp);  // 004A0562 push ebp
    Push(c, c.ebp);  // 004A0563 push ebp
    c.ecx = c.esp + 0x24u;  // 004A0564 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A0568 push 0xD786B4C
    Push(c, c.ecx);  // 004A056D push ecx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 004A056E mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x004A0579);  // 004A0573 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A0579 add esp, 0x14
    W32(c.esi, c.eax);  // 004A057C mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A0583);  // 004A057E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A0583 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A0586 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A058A mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0594);  // 004A058F call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A0594 mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 004A059B jz 0x004A05A2
        c.eax = c.eax + 0x4u;  // 004A059D add eax, 0x04
        goto loc_004A05A4;  // 004A05A0 jmp 0x004A05A4
    }
    c.eax = 0u;  // 004A05A2 xor eax, eax
loc_004A05A4:
    c.eax = R32(c.eax);  // 004A05A4 mov eax, [eax]
    Push(c, 0x68B80268u);  // 004A05A6 push 0x68B80268
    Push(c, c.eax);  // 004A05AB push eax
    CallAt(c, R32(0x9221A4u), 0x004A05B2);  // 004A05AC call [0x009221A4]
    c.eax = R32(0x921D04u);  // 004A05B2 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A05B7 add esp, 0x08
    if (c.eax != c.ebp) {  // 004A05BC jz 0x004A05C3
        c.eax = c.eax + 0x4u;  // 004A05BE add eax, 0x04
        goto loc_004A05C5;  // 004A05C1 jmp 0x004A05C5
    }
    c.eax = 0u;  // 004A05C3 xor eax, eax
loc_004A05C5:
    c.esi = R32(c.eax);  // 004A05C5 mov esi, [eax]
    Push(c, 0xCu);  // 004A05C7 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A05CF);  // 004A05C9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A05CF add esp, 0x04
    if (c.eax != c.ebp) {  // 004A05D4 jz 0x004A05E8
        W32(c.eax, 0x7F5BA0u);  // 004A05D6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4915B0u);  // 004A05DC mov dword ptr [eax+0x04], 0x4915B0
        W32(c.eax + 0x8u, c.esi);  // 004A05E3 mov [eax+0x08], esi
        goto loc_004A05EA;  // 004A05E6 jmp 0x004A05EA
    }
    c.eax = 0u;  // 004A05E8 xor eax, eax
loc_004A05EA:
    Push(c, c.ebp);  // 004A05EA push ebp
    Push(c, c.eax);  // 004A05EB push eax
    Push(c, c.esi);  // 004A05EC push esi
    Push(c, c.ebp);  // 004A05ED push ebp
    Push(c, c.ebp);  // 004A05EE push ebp
    Push(c, c.ebp);  // 004A05EF push ebp
    CallAt(c, R32(0x922168u), 0x004A05F6);  // 004A05F0 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 004A05F6 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x004A05FF);  // 004A05F9 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 004A0601 jz 0x004A060C
        Push(c, c.ebp);  // 004A0603 push ebp
        CallAt(c, 0x0011E540, 0x004A0609);  // 004A0604 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004A0609 add esp, 0x04
    }
    Push(c, 0x7F95F4u);  // 004A060C push 0x7F95F4
    c.ecx = c.esp + 0x14u;  // 004A0611 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A061A);  // 004A0615 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004A061A lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A061E push edx
    c.edi = 0x3u;  // 004A061F mov edi, 0x03
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 004A0624 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x922494u), 0x004A062F);  // 004A0629 call [0x00922494]
    Push(c, c.eax);  // 004A062F push eax
    CallAt(c, 0x0011E780, 0x004A0635);  // 004A0630 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004A0635 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A0638 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A063C mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0646);  // 004A0641 call 0x0011D640
    Push(c, c.ecx);  // 004A0646 push ecx
    c.ecx = c.esp;  // 004A0647 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A0649 mov [esp+0x24], esp
    Push(c, 0x7FBD80u);  // 004A064D push 0x7FBD80
    CallAt(c, 0x0011EB50, 0x004A0657);  // 004A0652 call 0x0011EB50
    Push(c, c.ecx);  // 004A0657 push ecx
    c.ecx = c.esp;  // 004A0658 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A065A mov [esp+0x24], esp
    Push(c, 0x7FBD70u);  // 004A065E push 0x7FBD70
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 004A0663 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011EB50, 0x004A066D);  // 004A0668 call 0x0011EB50
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 004A066D mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x001C4A80, 0x004A0677);  // 004A0672 call 0x001C4A80
    c.esp = c.esp + 0x8u;  // 004A0677 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A067A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A067F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A0688);  // 004A0683 call 0x0011EB50
    Push(c, 0x7F9ED8u);  // 004A0688 push 0x7F9ED8
    c.ecx = c.esp + 0x18u;  // 004A068D lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 004A0691 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011EB50, 0x004A069B);  // 004A0696 call 0x0011EB50
    Push(c, c.ebp);  // 004A069B push ebp
    Push(c, c.ebp);  // 004A069C push ebp
    c.eax = c.esp + 0x20u;  // 004A069D lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A06A1 push eax
    c.ecx = c.esp + 0x20u;  // 004A06A2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A06A6 push ecx
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 004A06A7 mov byte ptr [esp+0x48], 0x06
    CallAt(c, R32(0x9221CCu), 0x004A06B2);  // 004A06AC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A06B2 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 004A06B8 mov [esp+0x10], eax
    if (ua == ub) {  // 004A06BC jnz 0x004A06C2
        W32(c.esp + 0x10u, c.ebp);  // 004A06BE mov [esp+0x10], ebp
    }
    c.esi = R32(0x921D04u);  // 004A06C2 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A06C8 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A06CE add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A06D6 jnbe 0x004A06E3
        Push(c, 0x4u);  // 004A06D8 push 0x04
        Push(c, 0x1u);  // 004A06DA push 0x01
        c.ecx = c.esi;  // 004A06DC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A06E3);  // 004A06DE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A06E3 mov eax, [esi]
    c.eax = R32(c.eax);  // 004A06E5 mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 004A06E7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A06EB push edx
    Push(c, c.eax);  // 004A06EC push eax
    CallAt(c, R32(0x922688u), 0x004A06F3);  // 004A06ED call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A06F3 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A06F6 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 004A06FA mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D640, 0x004A0704);  // 004A06FF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A0704 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0708 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0712);  // 004A070D call 0x0011D640
    c.eax = 0xD786B4Cu;  // 004A0712 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A0717 push eax
    Push(c, c.ecx);  // 004A0718 push ecx
    c.ecx = c.esp;  // 004A0719 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004A071B mov [esp+0x28], esp
    Push(c, 0x7FBD58u);  // 004A071F push 0x7FBD58
    CallAt(c, 0x0011EB50, 0x004A0729);  // 004A0724 call 0x0011EB50
    CallAt(c, 0x00474980, 0x004A072E);  // 004A0729 call 0x00474980
    c.esp = c.esp + 0x4u;  // 004A072E add esp, 0x04
    c.eax = c.esp;  // 004A0731 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A0733 mov [esp+0x24], esp
    Push(c, c.ecx);  // 004A0737 push ecx
    c.esi = 0x4u;  // 004A0738 mov esi, 0x04
    W32(c.eax, c.esi);  // 004A073D mov [eax], esi
    c.eax = c.esp;  // 004A073F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A0741 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 004A0745 mov [eax], edi
    c.eax = 0xD786B4Cu;  // 004A0747 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A074C push eax
    Push(c, c.ecx);  // 004A074D push ecx
    c.ecx = c.esp;  // 004A074E mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A0750 mov [esp+0x30], esp
    Push(c, 0x7FBD44u);  // 004A0754 push 0x7FBD44
    CallAt(c, 0x0011EB50, 0x004A075E);  // 004A0759 call 0x0011EB50
    CallAt(c, 0x0047DC10, 0x004A0763);  // 004A075E call 0x0047DC10
    c.eax = R32(0x921D04u);  // 004A0763 mov eax, [0x00921D04]
    W32(c.eax + 0x858u, c.edi);  // 004A0768 mov [eax+0x858], edi
    c.ecx = R32(0x921D04u);  // 004A076E mov ecx, [0x00921D04]
    W32(c.ecx + 0x890u, c.esi);  // 004A0774 mov [ecx+0x890], esi
    c.edx = R32(0x921D04u);  // 004A077A mov edx, [0x00921D04]
    W32(c.edx + 0x8B0u, c.esi);  // 004A0780 mov [edx+0x8B0], esi
    c.eax = R32(0x921D04u);  // 004A0786 mov eax, [0x00921D04]
    c.ebx = 0x8u;  // 004A078B mov ebx, 0x08
    W32(c.eax + 0x900u, c.ebx);  // 004A0790 mov [eax+0x900], ebx
    c.ecx = R32(0x921D04u);  // 004A0796 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A079C add esp, 0x10
    c.eax = 0xD786B4Cu;  // 004A079F mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A07A4 push eax
    Push(c, c.ecx);  // 004A07A5 push ecx
    W32(c.ecx + 0x950u, c.ebx);  // 004A07A6 mov [ecx+0x950], ebx
    c.ecx = c.esp;  // 004A07AC mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004A07AE mov [esp+0x28], esp
    Push(c, 0x7FBD30u);  // 004A07B2 push 0x7FBD30
    CallAt(c, 0x0011EB50, 0x004A07BC);  // 004A07B7 call 0x0011EB50
    CallAt(c, 0x00489EC0, 0x004A07C1);  // 004A07BC call 0x00489EC0
    Push(c, c.ebp);  // 004A07C1 push ebp
    CallAt(c, 0x0011E540, 0x004A07C7);  // 004A07C2 call 0x0011E540
    c.esi = R32(0x921D04u);  // 004A07C7 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A07CD mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A07D3 add esi, 0x8C8
    c.esp = c.esp + 0xCu;  // 004A07D9 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 004A07DF jnbe 0x004A07EC
        Push(c, 0x5u);  // 004A07E1 push 0x05
        Push(c, 0x2u);  // 004A07E3 push 0x02
        c.ecx = c.esi;  // 004A07E5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A07EC);  // 004A07E7 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A07EC mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 004A07EE add esi, 0x04
    c.esi = R32(c.esi);  // 004A07F1 mov esi, [esi]
    Push(c, 0xCu);  // 004A07F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A07FB);  // 004A07F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A07FB add esp, 0x04
    if (c.eax != c.ebp) {  // 004A0800 jz 0x004A0814
        W32(c.eax, 0x7F5BA0u);  // 004A0802 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1BC150u);  // 004A0808 mov dword ptr [eax+0x04], 0x1BC150
        W32(c.eax + 0x8u, c.esi);  // 004A080F mov [eax+0x08], esi
        goto loc_004A0816;  // 004A0812 jmp 0x004A0816
    }
    c.eax = 0u;  // 004A0814 xor eax, eax
loc_004A0816:
    Push(c, c.ebp);  // 004A0816 push ebp
    Push(c, c.eax);  // 004A0817 push eax
    Push(c, c.esi);  // 004A0818 push esi
    Push(c, c.ebp);  // 004A0819 push ebp
    Push(c, c.ebp);  // 004A081A push ebp
    Push(c, c.ebp);  // 004A081B push ebp
    CallAt(c, R32(0x922168u), 0x004A0822);  // 004A081C call [0x00922168]
    c.esp = c.esp + 0x18u;  // 004A0822 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x004A082B);  // 004A0825 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 004A082D jz 0x004A0838
        Push(c, c.ebp);  // 004A082F push ebp
        CallAt(c, 0x0011E540, 0x004A0835);  // 004A0830 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004A0835 add esp, 0x04
    }
    c.esi = R32(0x921D04u);  // 004A0838 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A083E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A0844 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A084D jnbe 0x004A0859
        Push(c, 0x6u);  // 004A084F push 0x06
        Push(c, c.edi);  // 004A0851 push edi
        c.ecx = c.esi;  // 004A0852 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A0859);  // 004A0854 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A0859 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004A085B mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004A085E add eax, ebx
    Push(c, c.edx);  // 004A0860 push edx
    CallAt(c, R32(0x922214u), 0x004A0867);  // 004A0861 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004A0867 add esp, 0x04
    if (c.eax == 0) goto loc_004A08E4;  // 004A086C jz 0x004A08E4
    c.esi = R32(0x921D04u);  // 004A086E mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A0874 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A087A add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A0883 jnbe 0x004A088F
        Push(c, 0x6u);  // 004A0885 push 0x06
        Push(c, c.edi);  // 004A0887 push edi
        c.ecx = c.esi;  // 004A0888 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A088F);  // 004A088A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A088F mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 004A0891 add eax, ebx
    c.eax = R32(c.eax);  // 004A0893 mov eax, [eax]
    Push(c, c.eax);  // 004A0895 push eax
    CallAt(c, R32(0x922210u), 0x004A089C);  // 004A0896 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004A089C add esp, 0x04
    if (c.eax == 0) goto loc_004A08E4;  // 004A08A1 jz 0x004A08E4
    c.esi = R32(0x921D04u);  // 004A08A3 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A08A9 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A08AF add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A08B8 jnbe 0x004A08C4
        Push(c, 0x6u);  // 004A08BA push 0x06
        Push(c, c.edi);  // 004A08BC push edi
        c.ecx = c.esi;  // 004A08BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A08C4);  // 004A08BF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A08C4 mov eax, [esi]
    Push(c, c.ecx);  // 004A08C6 push ecx
    c.ecx = c.esp;  // 004A08C7 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A08C9 mov [esp+0x24], esp
    Push(c, 0x1BC150u);  // 004A08CD push 0x1BC150
    Push(c, c.ebp);  // 004A08D2 push ebp
    Push(c, c.ebp);  // 004A08D3 push ebp
    c.eax = c.eax + c.ebx;  // 004A08D4 add eax, ebx
    c.eax = R32(c.eax);  // 004A08D6 mov eax, [eax]
    Push(c, c.ebp);  // 004A08D8 push ebp
    Push(c, c.ebp);  // 004A08D9 push ebp
    W32(c.ecx, c.eax);  // 004A08DA mov [ecx], eax
    CallAt(c, 0x0011B4D0, 0x004A08E1);  // 004A08DC call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 004A08E1 add esp, 0x18
loc_004A08E4:
    c.esi = R32(0x921D04u);  // 004A08E4 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A08EA mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A08F0 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A08F8 jnbe 0x004A0905
        Push(c, 0x7u);  // 004A08FA push 0x07
        Push(c, 0x4u);  // 004A08FC push 0x04
        c.ecx = c.esi;  // 004A08FE mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A0905);  // 004A0900 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A0905 mov eax, [esi]
    c.ecx = R32(c.eax + 0xCu);  // 004A0907 mov ecx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 004A090A add eax, 0x0C
    Push(c, c.ecx);  // 004A090D push ecx
    CallAt(c, R32(0x922214u), 0x004A0914);  // 004A090E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004A0914 add esp, 0x04
    if (c.eax == 0) goto loc_004A0994;  // 004A0919 jz 0x004A0994
    c.esi = R32(0x921D04u);  // 004A091B mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A0921 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A0927 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A092F jnbe 0x004A093C
        Push(c, 0x7u);  // 004A0931 push 0x07
        Push(c, 0x4u);  // 004A0933 push 0x04
        c.ecx = c.esi;  // 004A0935 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A093C);  // 004A0937 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A093C mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004A093E add eax, 0x0C
    c.eax = R32(c.eax);  // 004A0941 mov eax, [eax]
    Push(c, c.eax);  // 004A0943 push eax
    CallAt(c, R32(0x922210u), 0x004A094A);  // 004A0944 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004A094A add esp, 0x04
    if (c.eax == 0) goto loc_004A0994;  // 004A094F jz 0x004A0994
    c.esi = R32(0x921D04u);  // 004A0951 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A0957 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A095D add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A0965 jnbe 0x004A0972
        Push(c, 0x7u);  // 004A0967 push 0x07
        Push(c, 0x4u);  // 004A0969 push 0x04
        c.ecx = c.esi;  // 004A096B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A0972);  // 004A096D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A0972 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 004A0974 mov edx, [eax+0x0C]
    Push(c, c.ecx);  // 004A0977 push ecx
    c.ecx = c.esp;  // 004A0978 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A097A mov [esp+0x24], esp
    Push(c, 0x1BC150u);  // 004A097E push 0x1BC150
    Push(c, c.ebp);  // 004A0983 push ebp
    Push(c, c.ebp);  // 004A0984 push ebp
    c.eax = c.eax + 0xCu;  // 004A0985 add eax, 0x0C
    Push(c, c.ebp);  // 004A0988 push ebp
    Push(c, c.ebp);  // 004A0989 push ebp
    W32(c.ecx, c.edx);  // 004A098A mov [ecx], edx
    CallAt(c, 0x0011B4D0, 0x004A0991);  // 004A098C call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 004A0991 add esp, 0x18
loc_004A0994:
    Push(c, c.ebp);  // 004A0994 push ebp
    CallAt(c, 0x0011E540, 0x004A099A);  // 004A0995 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004A099A add esp, 0x04
    Push(c, 0x7FBD10u);  // 004A099D push 0x7FBD10
    c.ecx = c.esp + 0x1Cu;  // 004A09A2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A09AB);  // 004A09A6 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A09AB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A09B0 push eax
    Push(c, c.ecx);  // 004A09B1 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004A09B2 mov [esp+0x28], esp
    c.esi = c.esp;  // 004A09B6 mov esi, esp
    Push(c, c.ebp);  // 004A09B8 push ebp
    Push(c, c.ebp);  // 004A09B9 push ebp
    Push(c, c.ebp);  // 004A09BA push ebp
    c.eax = c.esp + 0x2Cu;  // 004A09BB lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A09BF push 0xD786B4C
    Push(c, c.eax);  // 004A09C4 push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 004A09C5 mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221C4u), 0x004A09D0);  // 004A09CA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A09D0 add esp, 0x14
    W32(c.esi, c.eax);  // 004A09D3 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A09DA);  // 004A09D5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A09DA add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A09DD lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A09E1 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A09EB);  // 004A09E6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004A09EB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A09F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A09F9);  // 004A09F4 call 0x0011EB50
    Push(c, 0x7FBCF0u);  // 004A09F9 push 0x7FBCF0
    c.ecx = c.esp + 0x18u;  // 004A09FE lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 004A0A02 mov byte ptr [esp+0x3C], 0x08
    CallAt(c, 0x0011EB50, 0x004A0A0C);  // 004A0A07 call 0x0011EB50
    Push(c, c.ebp);  // 004A0A0C push ebp
    Push(c, c.ebp);  // 004A0A0D push ebp
    c.ecx = c.esp + 0x18u;  // 004A0A0E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A0A12 push ecx
    c.edx = c.esp + 0x20u;  // 004A0A13 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A0A17 push edx
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 004A0A18 mov byte ptr [esp+0x48], 0x09
    CallAt(c, R32(0x9221CCu), 0x004A0A23);  // 004A0A1D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A0A23 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A0A29 mov [esp+0x18], eax
    if (ua == ub) {  // 004A0A2D jnz 0x004A0A33
        W32(c.esp + 0x18u, c.ebp);  // 004A0A2F mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004A0A33 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A0A39 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A0A3F add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A0A47 jnbe 0x004A0A54
        Push(c, 0x4u);  // 004A0A49 push 0x04
        Push(c, 0x1u);  // 004A0A4B push 0x01
        c.ecx = c.esi;  // 004A0A4D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A0A54);  // 004A0A4F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A0A54 mov eax, [esi]
    c.eax = R32(c.eax);  // 004A0A56 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 004A0A58 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A0A5C push ecx
    Push(c, c.eax);  // 004A0A5D push eax
    CallAt(c, R32(0x922688u), 0x004A0A64);  // 004A0A5E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A0A64 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A0A67 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 004A0A6B mov byte ptr [esp+0x38], 0x08
    CallAt(c, 0x0011D640, 0x004A0A75);  // 004A0A70 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A0A75 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0A79 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0A83);  // 004A0A7E call 0x0011D640
    Push(c, c.ecx);  // 004A0A83 push ecx
    c.ecx = c.esp;  // 004A0A84 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A0A86 mov [esp+0x24], esp
    Push(c, 0x7FA264u);  // 004A0A8A push 0x7FA264
    CallAt(c, 0x0011EB50, 0x004A0A94);  // 004A0A8F call 0x0011EB50
    CallAt(c, 0x00485F70, 0x004A0A99);  // 004A0A94 call 0x00485F70
    c.ecx = c.esp;  // 004A0A99 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A0A9B mov [esp+0x24], esp
    Push(c, 0x7FA63Cu);  // 004A0A9F push 0x7FA63C
    CallAt(c, 0x0011EB50, 0x004A0AA9);  // 004A0AA4 call 0x0011EB50
    CallAt(c, 0x00485F70, 0x004A0AAE);  // 004A0AA9 call 0x00485F70
    Push(c, c.ebp);  // 004A0AAE push ebp
    CallAt(c, 0x0011E540, 0x004A0AB4);  // 004A0AAF call 0x0011E540
    c.esp = c.esp + 0x8u;  // 004A0AB4 add esp, 0x08
    Push(c, 0x7FBCD0u);  // 004A0AB7 push 0x7FBCD0
    c.ecx = c.esp + 0x1Cu;  // 004A0ABC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A0AC5);  // 004A0AC0 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A0AC5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A0ACA push eax
    Push(c, c.ecx);  // 004A0ACB push ecx
    W32(c.esp + 0x28u, c.esp);  // 004A0ACC mov [esp+0x28], esp
    c.esi = c.esp;  // 004A0AD0 mov esi, esp
    Push(c, c.ebp);  // 004A0AD2 push ebp
    Push(c, c.ebp);  // 004A0AD3 push ebp
    Push(c, c.ebp);  // 004A0AD4 push ebp
    c.edx = c.esp + 0x2Cu;  // 004A0AD5 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A0AD9 push 0xD786B4C
    Push(c, c.edx);  // 004A0ADE push edx
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 004A0ADF mov byte ptr [esp+0x54], 0x0A
    CallAt(c, R32(0x9221C4u), 0x004A0AEA);  // 004A0AE4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A0AEA add esp, 0x14
    W32(c.esi, c.eax);  // 004A0AED mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A0AF4);  // 004A0AEF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A0AF4 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A0AF7 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0AFB mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0B05);  // 004A0B00 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A0B05 mov eax, [0x00921D04]
    W32(c.eax + 0x858u, 0x2u);  // 004A0B0A mov dword ptr [eax+0x858], 0x02
    c.ecx = R32(0x921D04u);  // 004A0B14 mov ecx, [0x00921D04]
    W32(c.ecx + 0x890u, c.edi);  // 004A0B1A mov [ecx+0x890], edi
    c.edx = R32(0x921D04u);  // 004A0B20 mov edx, [0x00921D04]
    Push(c, 0x82DDA8u);  // 004A0B26 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A0B2B lea ecx, [esp+0x14]
    W32(c.edx + 0x950u, 0x5u);  // 004A0B2F mov dword ptr [edx+0x950], 0x05
    CallAt(c, 0x0011EB50, 0x004A0B3E);  // 004A0B39 call 0x0011EB50
    SetLow8(c.ebx, 0xBu);  // 004A0B3E mov bl, 0x0B
    Push(c, 0x7FBCB0u);  // 004A0B40 push 0x7FBCB0
    c.ecx = c.esp + 0x18u;  // 004A0B45 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A0B49 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x004A0B52);  // 004A0B4D call 0x0011EB50
    Push(c, c.ebp);  // 004A0B52 push ebp
    Push(c, c.ebp);  // 004A0B53 push ebp
    c.eax = c.esp + 0x18u;  // 004A0B54 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004A0B58 push eax
    c.ecx = c.esp + 0x20u;  // 004A0B59 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A0B5D push ecx
    W8(c.esp + 0x48u, uint8_t(0xCu));  // 004A0B5E mov byte ptr [esp+0x48], 0x0C
    CallAt(c, R32(0x9221CCu), 0x004A0B69);  // 004A0B63 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A0B69 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A0B6F mov [esp+0x18], eax
    if (ua == ub) {  // 004A0B73 jnz 0x004A0B79
        W32(c.esp + 0x18u, c.ebp);  // 004A0B75 mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004A0B79 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A0B7F mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A0B85 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A0B8D jnbe 0x004A0B9A
        Push(c, 0x4u);  // 004A0B8F push 0x04
        Push(c, 0x1u);  // 004A0B91 push 0x01
        c.ecx = c.esi;  // 004A0B93 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A0B9A);  // 004A0B95 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A0B9A mov eax, [esi]
    c.eax = R32(c.eax);  // 004A0B9C mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 004A0B9E lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A0BA2 push edx
    Push(c, c.eax);  // 004A0BA3 push eax
    CallAt(c, R32(0x922688u), 0x004A0BAA);  // 004A0BA4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A0BAA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A0BAD lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004A0BB1 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004A0BBA);  // 004A0BB5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A0BBA lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0BBE mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0BC8);  // 004A0BC3 call 0x0011D640
    Push(c, c.ebp);  // 004A0BC8 push ebp
    CallAt(c, 0x0011E540, 0x004A0BCE);  // 004A0BC9 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004A0BCE add esp, 0x04
    Push(c, 0x7FBC90u);  // 004A0BD1 push 0x7FBC90
    c.ecx = c.esp + 0x1Cu;  // 004A0BD6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A0BDF);  // 004A0BDA call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A0BDF mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A0BE4 push eax
    Push(c, c.ecx);  // 004A0BE5 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004A0BE6 mov [esp+0x28], esp
    c.esi = c.esp;  // 004A0BEA mov esi, esp
    Push(c, c.ebp);  // 004A0BEC push ebp
    Push(c, c.ebp);  // 004A0BED push ebp
    Push(c, c.ebp);  // 004A0BEE push ebp
    c.eax = c.esp + 0x2Cu;  // 004A0BEF lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A0BF3 push 0xD786B4C
    Push(c, c.eax);  // 004A0BF8 push eax
    W8(c.esp + 0x54u, uint8_t(0xDu));  // 004A0BF9 mov byte ptr [esp+0x54], 0x0D
    CallAt(c, R32(0x9221C4u), 0x004A0C04);  // 004A0BFE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A0C04 add esp, 0x14
    W32(c.esi, c.eax);  // 004A0C07 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A0C0E);  // 004A0C09 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A0C0E add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A0C11 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0C15 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0C1F);  // 004A0C1A call 0x0011D640
    Push(c, 0x7FBC78u);  // 004A0C1F push 0x7FBC78
    c.ecx = c.esp + 0x1Cu;  // 004A0C24 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A0C2D);  // 004A0C28 call 0x0011EB50
    Push(c, c.ebp);  // 004A0C2D push ebp
    Push(c, c.ebp);  // 004A0C2E push ebp
    Push(c, c.ebp);  // 004A0C2F push ebp
    c.ecx = c.esp + 0x24u;  // 004A0C30 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A0C34 push 0xD786B4C
    Push(c, c.ecx);  // 004A0C39 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 004A0C3A mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004A0C45);  // 004A0C3F call [0x009221C4]
    Push(c, c.eax);  // 004A0C45 push eax
    CallAt(c, R32(0x922540u), 0x004A0C4C);  // 004A0C46 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 004A0C4C add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004A0C4F lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0C53 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0C5D);  // 004A0C58 call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A0C5D mov edx, [0x00921D04]
    Push(c, 0x82DDA8u);  // 004A0C63 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A0C68 lea ecx, [esp+0x14]
    W32(c.edx + 0x950u, 0x4u);  // 004A0C6C mov dword ptr [edx+0x950], 0x04
    CallAt(c, 0x0011EB50, 0x004A0C7B);  // 004A0C76 call 0x0011EB50
    SetLow8(c.ebx, 0xFu);  // 004A0C7B mov bl, 0x0F
    Push(c, 0x7FBC58u);  // 004A0C7D push 0x7FBC58
    c.ecx = c.esp + 0x18u;  // 004A0C82 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A0C86 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x004A0C8F);  // 004A0C8A call 0x0011EB50
    Push(c, c.ebp);  // 004A0C8F push ebp
    Push(c, c.ebp);  // 004A0C90 push ebp
    c.eax = c.esp + 0x18u;  // 004A0C91 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004A0C95 push eax
    c.ecx = c.esp + 0x20u;  // 004A0C96 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A0C9A push ecx
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 004A0C9B mov byte ptr [esp+0x48], 0x10
    CallAt(c, R32(0x9221CCu), 0x004A0CA6);  // 004A0CA0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A0CA6 add esp, 0x10
    W32(c.esp + 0x18u, c.eax);  // 004A0CA9 mov [esp+0x18], eax
    if (c.eax == 0xFFFFFFFFu) {  // 004A0CB0 jnz 0x004A0CB6
        W32(c.esp + 0x18u, c.ebp);  // 004A0CB2 mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004A0CB6 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A0CBC mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A0CC2 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A0CCA jnbe 0x004A0CD7
        Push(c, 0x4u);  // 004A0CCC push 0x04
        Push(c, 0x1u);  // 004A0CCE push 0x01
        c.ecx = c.esi;  // 004A0CD0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A0CD7);  // 004A0CD2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A0CD7 mov esi, [esi]
    c.esi = R32(c.esi);  // 004A0CD9 mov esi, [esi]
    c.edx = c.esp + 0x18u;  // 004A0CDB lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A0CDF push edx
    Push(c, c.esi);  // 004A0CE0 push esi
    CallAt(c, R32(0x922688u), 0x004A0CE7);  // 004A0CE1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A0CE7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A0CEA lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004A0CEE mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004A0CF7);  // 004A0CF2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A0CF7 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0CFB mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0D05);  // 004A0D00 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A0D05 mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 004A0D0C jz 0x004A0D13
        c.eax = c.eax + 0x4u;  // 004A0D0E add eax, 0x04
        goto loc_004A0D15;  // 004A0D11 jmp 0x004A0D15
    }
    c.eax = 0u;  // 004A0D13 xor eax, eax
loc_004A0D15:
    c.esi = R32(c.eax);  // 004A0D15 mov esi, [eax]
    Push(c, 0xCu);  // 004A0D17 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A0D1F);  // 004A0D19 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A0D1F add esp, 0x04
    if (c.eax != c.ebp) {  // 004A0D24 jz 0x004A0D38
        W32(c.eax, 0x7F5BA0u);  // 004A0D26 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46B110u);  // 004A0D2C mov dword ptr [eax+0x04], 0x46B110
        W32(c.eax + 0x8u, c.esi);  // 004A0D33 mov [eax+0x08], esi
        goto loc_004A0D3A;  // 004A0D36 jmp 0x004A0D3A
    }
    c.eax = 0u;  // 004A0D38 xor eax, eax
loc_004A0D3A:
    Push(c, c.ebp);  // 004A0D3A push ebp
    Push(c, c.eax);  // 004A0D3B push eax
    Push(c, c.esi);  // 004A0D3C push esi
    Push(c, c.ebp);  // 004A0D3D push ebp
    Push(c, c.ebp);  // 004A0D3E push ebp
    Push(c, c.ebp);  // 004A0D3F push ebp
    CallAt(c, R32(0x92216Cu), 0x004A0D46);  // 004A0D40 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A0D46 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A0D4B add esp, 0x18
    if (c.eax != c.ebp) {  // 004A0D50 jz 0x004A0D57
        c.ecx = c.eax + 0x4u;  // 004A0D52 lea ecx, [eax+0x04]
        goto loc_004A0D59;  // 004A0D55 jmp 0x004A0D59
    }
    c.ecx = 0u;  // 004A0D57 xor ecx, ecx
loc_004A0D59:
    c.eax = 0x65F03996u;  // 004A0D59 mov eax, 0x65F03996
    Push(c, c.eax);  // 004A0D5E push eax
    Push(c, c.ecx);  // 004A0D5F push ecx
    c.ecx = R32(c.ecx);  // 004A0D60 mov ecx, [ecx]
    c.eax = c.esp;  // 004A0D62 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A0D64 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004A0D68 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A0D6F);  // 004A0D6A call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 004A0D6F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004A0D79);  // 004A0D74 call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 004A0D79 mov eax, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 004A0D7E add esp, 0x0C
    if (c.eax != c.ebp) {  // 004A0D83 jz 0x004A0D8A
        c.eax = c.eax + 0x4u;  // 004A0D85 add eax, 0x04
        goto loc_004A0D8C;  // 004A0D88 jmp 0x004A0D8C
    }
    c.eax = 0u;  // 004A0D8A xor eax, eax
loc_004A0D8C:
    c.esi = R32(c.eax);  // 004A0D8C mov esi, [eax]
    Push(c, 0xCu);  // 004A0D8E push 0x0C
    CallAt(c, R32(0x922928u), 0x004A0D96);  // 004A0D90 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A0D96 add esp, 0x04
    if (c.eax != c.ebp) {  // 004A0D9B jz 0x004A0DAF
        W32(c.eax, 0x7F5BA0u);  // 004A0D9D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4786E0u);  // 004A0DA3 mov dword ptr [eax+0x04], 0x4786E0
        W32(c.eax + 0x8u, c.esi);  // 004A0DAA mov [eax+0x08], esi
        goto loc_004A0DB1;  // 004A0DAD jmp 0x004A0DB1
    }
    c.eax = 0u;  // 004A0DAF xor eax, eax
loc_004A0DB1:
    Push(c, c.ebp);  // 004A0DB1 push ebp
    Push(c, c.eax);  // 004A0DB2 push eax
    Push(c, c.esi);  // 004A0DB3 push esi
    Push(c, c.ebp);  // 004A0DB4 push ebp
    Push(c, c.ebp);  // 004A0DB5 push ebp
    Push(c, c.ebp);  // 004A0DB6 push ebp
    CallAt(c, R32(0x92216Cu), 0x004A0DBD);  // 004A0DB7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A0DBD add esp, 0x18
    c.eax = 0xD786B4Cu;  // 004A0DC0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A0DC5 push eax
    Push(c, c.ecx);  // 004A0DC6 push ecx
    c.ecx = c.esp;  // 004A0DC7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004A0DC9 mov [esp+0x28], esp
    Push(c, 0x7F9EF8u);  // 004A0DCD push 0x7F9EF8
    CallAt(c, 0x0011EB50, 0x004A0DD7);  // 004A0DD2 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A0DDC);  // 004A0DD7 call 0x00474830
    c.eax = R32(0x921D04u);  // 004A0DDC mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A0DE1 add esp, 0x08
    if (c.eax != c.ebp) {  // 004A0DE6 jz 0x004A0DED
        c.eax = c.eax + 0x4u;  // 004A0DE8 add eax, 0x04
        goto loc_004A0DEF;  // 004A0DEB jmp 0x004A0DEF
    }
    c.eax = 0u;  // 004A0DED xor eax, eax
loc_004A0DEF:
    c.eax = R32(c.eax);  // 004A0DEF mov eax, [eax]
    Push(c, 0x45D9F160u);  // 004A0DF1 push 0x45D9F160
    Push(c, c.eax);  // 004A0DF6 push eax
    CallAt(c, R32(0x9221A4u), 0x004A0DFD);  // 004A0DF7 call [0x009221A4]
    CallAt(c, 0x001A4540, 0x004A0E02);  // 004A0DFD call 0x001A4540
    Push(c, 0x3E800000u);  // 004A0E02 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004A0E0C);  // 004A0E07 call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EB24u));  // 004A0E0C movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x8u;  // 004A0E14 add esp, 0x08
    W32(c.esp + 0x24u, c.esp);  // 004A0E17 mov [esp+0x24], esp
    c.eax = c.esp;  // 004A0E1B mov eax, esp
    Push(c, c.ecx);  // 004A0E1D push ecx
    c.ecx = c.esp;  // 004A0E1E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004A0E20 mov [esp+0x28], esp
    Push(c, 0x7FBC38u);  // 004A0E24 push 0x7FBC38
    W32(c.eax, c.xmm[0].u[0]);  // 004A0E29 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004A0E32);  // 004A0E2D call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004A0E37);  // 004A0E32 call 0x0047D7A0
    c.esp = c.esp + 0x4u;  // 004A0E37 add esp, 0x04
    c.ecx = c.esp;  // 004A0E3A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A0E3C mov [esp+0x24], esp
    Push(c, 0x7FBC10u);  // 004A0E40 push 0x7FBC10
    CallAt(c, 0x0011EB50, 0x004A0E4A);  // 004A0E45 call 0x0011EB50
    Push(c, c.ecx);  // 004A0E4A push ecx
    c.ecx = c.esp;  // 004A0E4B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A0E4D mov [esp+0x24], esp
    Push(c, 0x7FBBE8u);  // 004A0E51 push 0x7FBBE8
    W8(c.esp + 0x44u, uint8_t(0x11u));  // 004A0E56 mov byte ptr [esp+0x44], 0x11
    CallAt(c, 0x0011EB50, 0x004A0E60);  // 004A0E5B call 0x0011EB50
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 004A0E60 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x00470E20, 0x004A0E6A);  // 004A0E65 call 0x00470E20
    c.esp = c.esp + 0x8u;  // 004A0E6A add esp, 0x08
    Push(c, 0x7FBBD0u);  // 004A0E6D push 0x7FBBD0
    c.ecx = c.esp + 0x1Cu;  // 004A0E72 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A0E7B);  // 004A0E76 call 0x0011EB50
    Push(c, c.ebp);  // 004A0E7B push ebp
    Push(c, c.ebp);  // 004A0E7C push ebp
    Push(c, c.ebp);  // 004A0E7D push ebp
    c.edx = c.esp + 0x24u;  // 004A0E7E lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A0E82 push 0xD786B4C
    Push(c, c.edx);  // 004A0E87 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x12u));  // 004A0E88 mov byte ptr [esp+0x4C], 0x12
    CallAt(c, R32(0x9221C4u), 0x004A0E93);  // 004A0E8D call [0x009221C4]
    Push(c, c.eax);  // 004A0E93 push eax
    CallAt(c, R32(0x922540u), 0x004A0E9A);  // 004A0E94 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 004A0E9A add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004A0E9D lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0EA1 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0EAB);  // 004A0EA6 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A0EAB mov eax, [0x00921D04]
    c.ecx = R32(0x922E84u);  // 004A0EB0 mov ecx, [0x00922E84]
    W32(c.eax + 0x94Cu, c.ecx);  // 004A0EB6 mov [eax+0x94C], ecx
    c.edx = R32(0x921D04u);  // 004A0EBC mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x84Cu);  // 004A0EC2 mov eax, [edx+0x84C]
    Push(c, c.eax);  // 004A0EC8 push eax
    CallAt(c, R32(0x922D50u), 0x004A0ECF);  // 004A0EC9 call [0x00922D50]
    FstpF(c, c.esp + 0x24u);  // 004A0ECF fstp [esp+0x24]
    c.ecx = R32(0x921D04u);  // 004A0ED3 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004A0ED9 add esp, 0x04
    W32(c.ecx + 0x8B8u, c.ebp);  // 004A0EDC mov [ecx+0x8B8], ebp
    Push(c, 0x7FBBB8u);  // 004A0EE2 push 0x7FBBB8
    c.ecx = c.esp + 0x1Cu;  // 004A0EE7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A0EF0);  // 004A0EEB call 0x0011EB50
    Push(c, c.ebp);  // 004A0EF0 push ebp
    c.edx = c.esp + 0x28u;  // 004A0EF1 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004A0EF5 push edx
    c.eax = 0xD786B4Cu;  // 004A0EF6 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A0EFB push eax
    c.eax = c.esp + 0x24u;  // 004A0EFC lea eax, [esp+0x24]
    Push(c, c.eax);  // 004A0F00 push eax
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 004A0F01 mov byte ptr [esp+0x48], 0x13
    CallAt(c, 0x0011F5D0, 0x004A0F0B);  // 004A0F06 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004A0F0B add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004A0F0E lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A0F12 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A0F1C);  // 004A0F17 call 0x0011D640
    c.esi = 0u;  // 004A0F1C xor esi, esi
    c.ecx = 0u;  // 004A0F1E xor ecx, ecx
    c.eax = R32(c.esp + 0x2Cu);  // 004A0F20 mov eax, [esp+0x2C]
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 004A0F26 setnle cl
    if (c.ecx == c.ebp) goto loc_004A0F72;  // 004A0F2B jz 0x004A0F72
    c.ecx = c.ecx;  // 004A0F2D lea ecx, [ecx]
loc_004A0F30:
    if (c.esi < c.eax) {  // 004A0F32 jnb 0x004A0F3D
        c.ecx = R32(c.esp + 0x24u);  // 004A0F34 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.esi * 4;  // 004A0F38 lea eax, [ecx+esi*4]
        goto loc_004A0F55;  // 004A0F3B jmp 0x004A0F55
    }
    c.eax = c.esi + 0x1u;  // 004A0F3D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004A0F40 lea edx, [eax+0x03]
    Push(c, c.edx);  // 004A0F43 push edx
    Push(c, c.eax);  // 004A0F44 push eax
    c.ecx = c.esp + 0x2Cu;  // 004A0F45 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x004A0F4E);  // 004A0F49 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 004A0F4E mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 004A0F52 lea eax, [eax+esi*4]
loc_004A0F55:
    c.eax = R32(c.eax);  // 004A0F55 mov eax, [eax]
    Push(c, c.ebp);  // 004A0F57 push ebp
    Push(c, c.eax);  // 004A0F58 push eax
    CallAt(c, R32(0x922520u), 0x004A0F5F);  // 004A0F59 call [0x00922520]
    c.eax = R32(c.esp + 0x34u);  // 004A0F5F mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 004A0F63 add esp, 0x08
    c.esi = c.esi + 1u;  // 004A0F66 inc esi
    c.ecx = 0u;  // 004A0F67 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004A0F6B setl cl
    if (c.ecx != c.ebp) goto loc_004A0F30;  // 004A0F70 jnz 0x004A0F30
loc_004A0F72:
    LoadSS(c, 0, R32(0x83EB24u));  // 004A0F72 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 004A0F7A push ecx
    W32(c.esp + 0x20u, c.esp);  // 004A0F7B mov [esp+0x20], esp
    c.eax = c.esp;  // 004A0F7F mov eax, esp
    Push(c, c.ecx);  // 004A0F81 push ecx
    c.ecx = c.esp;  // 004A0F82 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A0F84 mov [esp+0x24], esp
    Push(c, 0x7FBB98u);  // 004A0F88 push 0x7FBB98
    W32(c.eax, c.xmm[0].u[0]);  // 004A0F8D movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004A0F96);  // 004A0F91 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004A0F9B);  // 004A0F96 call 0x0047D7A0
    c.esi = R32(0x921D04u);  // 004A0F9B mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A0FA1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A0FA7 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004A0FAD add esp, 0x08
    if (c.eax <= c.ebp) {  // 004A0FB2 jnbe 0x004A0FBF
        Push(c, 0x4u);  // 004A0FB4 push 0x04
        Push(c, 0x1u);  // 004A0FB6 push 0x01
        c.ecx = c.esi;  // 004A0FB8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A0FBF);  // 004A0FBA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A0FBF mov esi, [esi]
    c.esi = R32(c.esi);  // 004A0FC1 mov esi, [esi]
    Push(c, 0xCu);  // 004A0FC3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A0FCB);  // 004A0FC5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A0FCB add esp, 0x04
    if (c.eax != c.ebp) {  // 004A0FD0 jz 0x004A0FE4
        W32(c.eax, 0x7F5BA0u);  // 004A0FD2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x49C390u);  // 004A0FD8 mov dword ptr [eax+0x04], 0x49C390
        W32(c.eax + 0x8u, c.esi);  // 004A0FDF mov [eax+0x08], esi
        goto loc_004A0FE6;  // 004A0FE2 jmp 0x004A0FE6
    }
    c.eax = 0u;  // 004A0FE4 xor eax, eax
loc_004A0FE6:
    Push(c, c.ebp);  // 004A0FE6 push ebp
    Push(c, c.eax);  // 004A0FE7 push eax
    Push(c, c.esi);  // 004A0FE8 push esi
    Push(c, c.ebp);  // 004A0FE9 push ebp
    Push(c, c.ebp);  // 004A0FEA push ebp
    Push(c, c.ebp);  // 004A0FEB push ebp
    CallAt(c, R32(0x92216Cu), 0x004A0FF2);  // 004A0FEC call [0x0092216C]
    Push(c, 0x40A00000u);  // 004A0FF2 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004A0FFC);  // 004A0FF7 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 004A0FFC add esp, 0x1C
    c.eax = 0xD786B4Cu;  // 004A0FFF mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A1004 push eax
    Push(c, c.ecx);  // 004A1005 push ecx
    c.ecx = c.esp;  // 004A1006 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A1008 mov [esp+0x24], esp
    Push(c, 0x7FBB84u);  // 004A100C push 0x7FBB84
    CallAt(c, 0x0011EB50, 0x004A1016);  // 004A1011 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A101B);  // 004A1016 call 0x00474830
    c.eax = R32(0x921D04u);  // 004A101B mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A1020 add esp, 0x08
    if (c.eax != c.ebp) {  // 004A1025 jz 0x004A102C
        c.eax = c.eax + 0x4u;  // 004A1027 add eax, 0x04
        goto loc_004A102E;  // 004A102A jmp 0x004A102E
    }
    c.eax = 0u;  // 004A102C xor eax, eax
loc_004A102E:
    c.eax = R32(c.eax);  // 004A102E mov eax, [eax]
    Push(c, 0xE5942EDCu);  // 004A1030 push 0xE5942EDC
    Push(c, c.eax);  // 004A1035 push eax
    CallAt(c, R32(0x9221A4u), 0x004A103C);  // 004A1036 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004A103C add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A103F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A1044 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A104D);  // 004A1048 call 0x0011EB50
    SetLow8(c.ebx, 0x14u);  // 004A104D mov bl, 0x14
    Push(c, 0x7FBB64u);  // 004A104F push 0x7FBB64
    c.ecx = c.esp + 0x18u;  // 004A1054 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1058 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x004A1061);  // 004A105C call 0x0011EB50
    Push(c, c.ebp);  // 004A1061 push ebp
    Push(c, c.ebp);  // 004A1062 push ebp
    c.ecx = c.esp + 0x18u;  // 004A1063 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A1067 push ecx
    c.edx = c.esp + 0x20u;  // 004A1068 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A106C push edx
    W8(c.esp + 0x48u, uint8_t(0x15u));  // 004A106D mov byte ptr [esp+0x48], 0x15
    CallAt(c, R32(0x9221CCu), 0x004A1078);  // 004A1072 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A1078 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A107E mov [esp+0x18], eax
    if (ua == ub) {  // 004A1082 jnz 0x004A1088
        W32(c.esp + 0x18u, c.ebp);  // 004A1084 mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004A1088 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A108E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A1094 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A109C jnbe 0x004A10A9
        Push(c, 0x4u);  // 004A109E push 0x04
        Push(c, 0x1u);  // 004A10A0 push 0x01
        c.ecx = c.esi;  // 004A10A2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A10A9);  // 004A10A4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A10A9 mov esi, [esi]
    c.eax = R32(c.esi);  // 004A10AB mov eax, [esi]
    c.ecx = c.esp + 0x18u;  // 004A10AD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A10B1 push ecx
    Push(c, c.eax);  // 004A10B2 push eax
    CallAt(c, R32(0x922688u), 0x004A10B9);  // 004A10B3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A10B9 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A10BC lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004A10C0 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004A10C9);  // 004A10C4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A10C9 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A10CD mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A10D7);  // 004A10D2 call 0x0011D640
    c.esi = R32(0x921D04u);  // 004A10D7 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A10DD mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A10E3 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A10EB jnbe 0x004A10F8
        Push(c, 0x4u);  // 004A10ED push 0x04
        Push(c, 0x1u);  // 004A10EF push 0x01
        c.ecx = c.esi;  // 004A10F1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A10F8);  // 004A10F3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A10F8 mov esi, [esi]
    c.esi = R32(c.esi);  // 004A10FA mov esi, [esi]
    Push(c, 0xCu);  // 004A10FC push 0x0C
    CallAt(c, R32(0x922928u), 0x004A1104);  // 004A10FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A1104 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.edi = 0x4664A0u;  // 004A1109 mov edi, 0x4664A0
    if (ua != ub) {  // 004A110E jz 0x004A111E
        W32(c.eax, 0x7F5BA0u);  // 004A1110 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004A1116 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004A1119 mov [eax+0x08], esi
        goto loc_004A1120;  // 004A111C jmp 0x004A1120
    }
    c.eax = 0u;  // 004A111E xor eax, eax
loc_004A1120:
    Push(c, c.ebp);  // 004A1120 push ebp
    Push(c, c.eax);  // 004A1121 push eax
    Push(c, c.esi);  // 004A1122 push esi
    Push(c, c.ebp);  // 004A1123 push ebp
    Push(c, c.ebp);  // 004A1124 push ebp
    Push(c, c.ebp);  // 004A1125 push ebp
    CallAt(c, R32(0x92216Cu), 0x004A112C);  // 004A1126 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A112C add esp, 0x18
    Push(c, 0x82DDA8u);  // 004A112F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A1134 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A113D);  // 004A1138 call 0x0011EB50
    SetLow8(c.ebx, 0x16u);  // 004A113D mov bl, 0x16
    Push(c, 0x7FBB44u);  // 004A113F push 0x7FBB44
    c.ecx = c.esp + 0x18u;  // 004A1144 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1148 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x004A1151);  // 004A114C call 0x0011EB50
    Push(c, c.ebp);  // 004A1151 push ebp
    Push(c, c.ebp);  // 004A1152 push ebp
    c.edx = c.esp + 0x18u;  // 004A1153 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A1157 push edx
    c.eax = c.esp + 0x20u;  // 004A1158 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A115C push eax
    W8(c.esp + 0x48u, uint8_t(0x17u));  // 004A115D mov byte ptr [esp+0x48], 0x17
    CallAt(c, R32(0x9221CCu), 0x004A1168);  // 004A1162 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A1168 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A116E mov [esp+0x18], eax
    if (ua == ub) {  // 004A1172 jnz 0x004A1178
        W32(c.esp + 0x18u, c.ebp);  // 004A1174 mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004A1178 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A117E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A1184 add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004A118D jnbe 0x004A119A
        Push(c, 0x5u);  // 004A118F push 0x05
        Push(c, 0x2u);  // 004A1191 push 0x02
        c.ecx = c.esi;  // 004A1193 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A119A);  // 004A1195 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A119A mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004A119C add eax, 0x04
    c.eax = R32(c.eax);  // 004A119F mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 004A11A1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A11A5 push ecx
    Push(c, c.eax);  // 004A11A6 push eax
    CallAt(c, R32(0x922688u), 0x004A11AD);  // 004A11A7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A11AD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A11B0 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004A11B4 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004A11BD);  // 004A11B8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A11BD lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A11C1 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A11CB);  // 004A11C6 call 0x0011D640
    c.esi = R32(0x921D04u);  // 004A11CB mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A11D1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A11D7 add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004A11E0 jnbe 0x004A11ED
        Push(c, 0x5u);  // 004A11E2 push 0x05
        Push(c, 0x2u);  // 004A11E4 push 0x02
        c.ecx = c.esi;  // 004A11E6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A11ED);  // 004A11E8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A11ED mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004A11EF mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004A11F2 add eax, 0x04
    Push(c, 0xCu);  // 004A11F5 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A11FD);  // 004A11F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A11FD add esp, 0x04
    if (c.eax != c.ebp) {  // 004A1202 jz 0x004A1212
        W32(c.eax, 0x7F5BA0u);  // 004A1204 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004A120A mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004A120D mov [eax+0x08], esi
        goto loc_004A1214;  // 004A1210 jmp 0x004A1214
    }
    c.eax = 0u;  // 004A1212 xor eax, eax
loc_004A1214:
    Push(c, c.ebp);  // 004A1214 push ebp
    Push(c, c.eax);  // 004A1215 push eax
    Push(c, c.esi);  // 004A1216 push esi
    Push(c, c.ebp);  // 004A1217 push ebp
    Push(c, c.ebp);  // 004A1218 push ebp
    Push(c, c.ebp);  // 004A1219 push ebp
    CallAt(c, R32(0x92216Cu), 0x004A1220);  // 004A121A call [0x0092216C]
    Push(c, 0x3F000000u);  // 004A1220 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A122A);  // 004A1225 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 004A122A add esp, 0x1C
    Push(c, 0x82DDA8u);  // 004A122D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A1232 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A123B);  // 004A1236 call 0x0011EB50
    SetLow8(c.ebx, 0x18u);  // 004A123B mov bl, 0x18
    Push(c, 0x7FBB24u);  // 004A123D push 0x7FBB24
    c.ecx = c.esp + 0x18u;  // 004A1242 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1246 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x004A124F);  // 004A124A call 0x0011EB50
    Push(c, c.ebp);  // 004A124F push ebp
    Push(c, c.ebp);  // 004A1250 push ebp
    c.edx = c.esp + 0x18u;  // 004A1251 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A1255 push edx
    c.eax = c.esp + 0x20u;  // 004A1256 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A125A push eax
    W8(c.esp + 0x48u, uint8_t(0x19u));  // 004A125B mov byte ptr [esp+0x48], 0x19
    CallAt(c, R32(0x9221CCu), 0x004A1266);  // 004A1260 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A1266 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A126C mov [esp+0x18], eax
    if (ua == ub) {  // 004A1270 jnz 0x004A1276
        W32(c.esp + 0x18u, c.ebp);  // 004A1272 mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004A1276 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A127C mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A1282 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A128B jnbe 0x004A1298
        Push(c, 0x6u);  // 004A128D push 0x06
        Push(c, 0x3u);  // 004A128F push 0x03
        c.ecx = c.esi;  // 004A1291 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1298);  // 004A1293 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A1298 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004A129A add eax, 0x08
    c.eax = R32(c.eax);  // 004A129D mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 004A129F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A12A3 push ecx
    Push(c, c.eax);  // 004A12A4 push eax
    CallAt(c, R32(0x922688u), 0x004A12AB);  // 004A12A5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A12AB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A12AE lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004A12B2 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004A12BB);  // 004A12B6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A12BB lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A12BF mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A12C9);  // 004A12C4 call 0x0011D640
    Push(c, 0x3F000000u);  // 004A12C9 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A12D3);  // 004A12CE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A12D3 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A12D6 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A12DB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A12E4);  // 004A12DF call 0x0011EB50
    SetLow8(c.ebx, 0x1Au);  // 004A12E4 mov bl, 0x1A
    Push(c, 0x7FBB04u);  // 004A12E6 push 0x7FBB04
    c.ecx = c.esp + 0x18u;  // 004A12EB lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A12EF mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x004A12F8);  // 004A12F3 call 0x0011EB50
    Push(c, c.ebp);  // 004A12F8 push ebp
    Push(c, c.ebp);  // 004A12F9 push ebp
    c.edx = c.esp + 0x18u;  // 004A12FA lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A12FE push edx
    c.eax = c.esp + 0x20u;  // 004A12FF lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A1303 push eax
    W8(c.esp + 0x48u, uint8_t(0x1Bu));  // 004A1304 mov byte ptr [esp+0x48], 0x1B
    CallAt(c, R32(0x9221CCu), 0x004A130F);  // 004A1309 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A130F add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A1315 mov [esp+0x18], eax
    if (ua == ub) {  // 004A1319 jnz 0x004A131F
        W32(c.esp + 0x18u, c.ebp);  // 004A131B mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004A131F mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A1325 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A132B add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 004A1334 jnbe 0x004A1341
        Push(c, 0x7u);  // 004A1336 push 0x07
        Push(c, 0x4u);  // 004A1338 push 0x04
        c.ecx = c.esi;  // 004A133A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1341);  // 004A133C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A1341 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004A1343 add eax, 0x0C
    c.eax = R32(c.eax);  // 004A1346 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 004A1348 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A134C push ecx
    Push(c, c.eax);  // 004A134D push eax
    CallAt(c, R32(0x922688u), 0x004A1354);  // 004A134E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A1354 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A1357 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004A135B mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004A1364);  // 004A135F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A1364 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004A1368 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004A1372);  // 004A136D call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A1372 mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 004A1379 jz 0x004A1380
        c.eax = c.eax + 0x4u;  // 004A137B add eax, 0x04
        goto loc_004A1382;  // 004A137E jmp 0x004A1382
    }
    c.eax = 0u;  // 004A1380 xor eax, eax
loc_004A1382:
    c.eax = R32(c.eax);  // 004A1382 mov eax, [eax]
    Push(c, 0xDE974870u);  // 004A1384 push 0xDE974870
    Push(c, c.eax);  // 004A1389 push eax
    CallAt(c, R32(0x9221A4u), 0x004A1390);  // 004A138A call [0x009221A4]
    c.esi = R32(0x921D04u);  // 004A1390 mov esi, [0x00921D04]
    LoadSS(c, 0, R32(c.esi + 0x970u));  // 004A1396 movss xmm0, dword ptr [esi+0x970]
    c.eax = R32(c.esi + 0x8D0u);  // 004A139E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A13A4 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004A13AA add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004A13AF movss [esp+0x1C], xmm0
    if (ua <= ub) {  // 004A13B5 jnbe 0x004A13C2
        Push(c, 0x4u);  // 004A13B7 push 0x04
        Push(c, 0x1u);  // 004A13B9 push 0x01
        c.ecx = c.esi;  // 004A13BB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A13C2);  // 004A13BD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A13C2 mov esi, [esi]
    c.edx = R32(c.esp + 0x1Cu);  // 004A13C4 mov edx, [esp+0x1C]
    c.eax = R32(c.esi);  // 004A13C8 mov eax, [esi]
    Push(c, c.edx);  // 004A13CA push edx
    Push(c, c.eax);  // 004A13CB push eax
    CallAt(c, R32(0x922D54u), 0x004A13D2);  // 004A13CC call [0x00922D54]
    c.esi = R32(0x921D04u);  // 004A13D2 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A13D8 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A13DE add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004A13E4 add esp, 0x08
    if (c.eax <= c.ebp) {  // 004A13E9 jnbe 0x004A13F6
        Push(c, 0x4u);  // 004A13EB push 0x04
        Push(c, 0x1u);  // 004A13ED push 0x01
        c.ecx = c.esi;  // 004A13EF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A13F6);  // 004A13F1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A13F6 mov esi, [esi]
    c.ecx = R32(c.esi);  // 004A13F8 mov ecx, [esi]
    Push(c, c.ebp);  // 004A13FA push ebp
    Push(c, c.ecx);  // 004A13FB push ecx
    CallAt(c, R32(0x922E0Cu), 0x004A1402);  // 004A13FC call [0x00922E0C]
    c.edx = R32(c.esp + 0x28u);  // 004A1402 mov edx, [esp+0x28]
    c.eax = R32(0x921D04u);  // 004A1406 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x84Cu);  // 004A140B mov ecx, [eax+0x84C]
    Push(c, c.edx);  // 004A1411 push edx
    Push(c, c.ecx);  // 004A1412 push ecx
    CallAt(c, R32(0x922D54u), 0x004A1419);  // 004A1413 call [0x00922D54]
    c.eax = R32(c.esp + 0x34u);  // 004A1419 mov eax, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 004A141D add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004A1422 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 004A142A jz 0x004A1435
        Push(c, c.eax);  // 004A142C push eax
        CallAt(c, 0x002F5E10, 0x004A1432);  // 004A142D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004A1432 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 004A1435 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 004A1439 pop edi
    c.esi = Pop(c);  // 004A143A pop esi
    c.ebp = Pop(c);  // 004A143B pop ebp
    W32(c.fs_base, c.ecx);  // 004A143C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A1443 pop ebx
    c.esp = c.esp + 0x2Cu;  // 004A1444 add esp, 0x2C
    return Ret(c);  // 004A1447 ret
}

// BroLvl_oran_Event3BreachOffice (004A3900): calls the script interface's GScr_GetEntArray ("trigger_event3_breach_office"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_oran_StartThread4742A0 ("node_event3_breach_"), the script interface's GScr_GetEntArray ("office_0_soldier"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetNode ("targetname", "node_office_1_rolloff", "door_office_room1_0", "targetname" ...), the script interface's GScr_GetEntArray, the script interface's GScr_GetNode, DynArray_Resize, Scr_StartThread_ent_i_f_f_i_i_i_ORAN, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "node_office_1_breach_0"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_office_1_breach_1"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_breach_0"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("trigger_event3_office_room_1_player_in"), the script interface's GScr_IsTouching, the script interface's GScr_GetEntArray ("office_1_surprise"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_GetEntArray_DynArray_Resize ("event3_office1_guy"), BroLvl_oran_Call_474FA0, the script interface's Scr_QueueNotify, Scr_HashName ("door_office_room1_1"), the script interface's GScr_IsAlive, PtrMap_Index_ORAN, the script interface's GScr_GetEntArray ("door_office_room1_1", "targetname", "office_kick_room1_1_no_surprise"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_RunOn_492360, BroLvl_oran_GetEntArray_DynArray_Resize ("event3_office1_guy"), BroLvl_oran_Call_474FA0, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("door_office_room1_1", "targetname", "office_kick_room1_1_no_surprise"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, BroLvl_oran_SpawnFourField602384D4, the script interface's GScr_GetNode ("targetname", "node_event3_mgroom_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_mgroom_2"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_mgroom_1"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_mgroom_3"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetEntArray ("trigger_event3_breach_room_2"), Scr_WaitTill, the script interface's GScr_GetEntArray ("door_barracks_0"), BroLvl_oran_ScrEnt_GetTargetname_HashScriptString, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "node_office_2_rolloff", "door_office_room2_0", "targetname" ...), the script interface's GScr_GetEntArray, the script interface's GScr_GetNode, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_SpawnFourField602384D4, DynArray_Resize, Scr_WaitTill, Scr_Wait, BroLvl_oran_Call_474FA0 ("ORA_E03L21_BLO_ThisDontLo"), BroLvl_oran_GetEntArray_DynArray_Resize ("event3_office2_first_guy"), the script interface's GScr_GetNode ("targetname", "node_office_2_breach_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_oran_GetEntArray_DynArray_Resize ("event3_office2_guy"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_SpawnFourField602384D4, the script interface's GScr_GetNode ("targetname", "node_event3_dinning_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_dinning_2"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_dinning_1"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event3_dinning_3"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode (notify hashes 0xFFFFFFFF, 0x3F000000, 0x3E800000, 0x3F800000, 0xF9C21436, 0x39C21436); threads of BroLvl_oran_OfficeRoom1Door; in an SEH frame, its script strings released
void BroLvl_oran_Event3BreachOffice(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A3900 push 0xFFFFFFFF
    Push(c, 0x34265Fu);  // 004A3902 push 0x34265F
    c.eax = R32(c.fs_base);  // 004A3907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A390D push eax
    W32(c.fs_base, c.esp);  // 004A390E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004A3915 sub esp, 0x30
    Push(c, c.ebx);  // 004A3918 push ebx
    Push(c, c.ebp);  // 004A3919 push ebp
    Push(c, c.esi);  // 004A391A push esi
    Push(c, c.edi);  // 004A391B push edi
    Push(c, 0x7FC37Cu);  // 004A391C push 0x7FC37C
    c.ecx = c.esp + 0x14u;  // 004A3921 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A392A);  // 004A3925 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A392A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A392F push eax
    Push(c, c.ecx);  // 004A3930 push ecx
    W32(c.esp + 0x44u, c.esp);  // 004A3931 mov [esp+0x44], esp
    c.esi = c.esp;  // 004A3935 mov esi, esp
    Push(c, 0x0u);  // 004A3937 push 0x00
    Push(c, 0x0u);  // 004A3939 push 0x00
    Push(c, 0x0u);  // 004A393B push 0x00
    c.eax = c.esp + 0x24u;  // 004A393D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A3941 push 0xD786B4C
    Push(c, c.eax);  // 004A3946 push eax
    W32(c.esp + 0x64u, 0x0u);  // 004A3947 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x004A3955);  // 004A394F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A3955 add esp, 0x14
    W32(c.esi, c.eax);  // 004A3958 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A395F);  // 004A395A call 0x0011E570
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004A395F or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 004A3962 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A3965 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebx);  // 004A3969 mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x004A3972);  // 004A396D call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A3972 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A3979 jz 0x004A3980
        c.eax = c.eax + 0x4u;  // 004A397B add eax, 0x04
        goto loc_004A3982;  // 004A397E jmp 0x004A3982
    }
    c.eax = 0u;  // 004A3980 xor eax, eax
loc_004A3982:
    c.esi = R32(c.eax);  // 004A3982 mov esi, [eax]
    Push(c, 0xCu);  // 004A3984 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A398C);  // 004A3986 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A398C add esp, 0x04
    if (c.eax != 0) {  // 004A3991 jz 0x004A39A5
        W32(c.eax, 0x7F5BA0u);  // 004A3993 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x49F6F0u);  // 004A3999 mov dword ptr [eax+0x04], 0x49F6F0
        W32(c.eax + 0x8u, c.esi);  // 004A39A0 mov [eax+0x08], esi
        goto loc_004A39A7;  // 004A39A3 jmp 0x004A39A7
    }
    c.eax = 0u;  // 004A39A5 xor eax, eax
loc_004A39A7:
    Push(c, 0x0u);  // 004A39A7 push 0x00
    Push(c, c.eax);  // 004A39A9 push eax
    Push(c, c.esi);  // 004A39AA push esi
    Push(c, 0x0u);  // 004A39AB push 0x00
    Push(c, 0x0u);  // 004A39AD push 0x00
    Push(c, 0x0u);  // 004A39AF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A39B7);  // 004A39B1 call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 004A39B7 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A39BD add esp, 0x18
    if (c.ecx != 0) {  // 004A39C2 jz 0x004A39C9
        c.ecx = c.ecx + 0x4u;  // 004A39C4 add ecx, 0x04
        goto loc_004A39CB;  // 004A39C7 jmp 0x004A39CB
    }
    c.ecx = 0u;  // 004A39C9 xor ecx, ecx
loc_004A39CB:
    c.eax = 0x536B74F0u;  // 004A39CB mov eax, 0x536B74F0
    Push(c, c.eax);  // 004A39D0 push eax
    Push(c, c.ecx);  // 004A39D1 push ecx
    c.ecx = R32(c.ecx);  // 004A39D2 mov ecx, [ecx]
    c.eax = c.esp;  // 004A39D4 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A39D6 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 004A39DA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A39E1);  // 004A39DC call 0x0011E570
    LoadSS(c, 0, R32(0x83EB58u));  // 004A39E1 movss xmm0, dword ptr [0x0083EB58]
    c.esp = c.esp + 0x4u;  // 004A39E9 add esp, 0x04
    W32(c.esp + 0x40u, c.esp);  // 004A39EC mov [esp+0x40], esp
    c.eax = c.esp;  // 004A39F0 mov eax, esp
    Push(c, c.ecx);  // 004A39F2 push ecx
    c.ecx = c.esp;  // 004A39F3 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A39F5 mov [esp+0x44], esp
    Push(c, 0x7FC368u);  // 004A39F9 push 0x7FC368
    W32(c.eax, c.xmm[0].u[0]);  // 004A39FE movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004A3A07);  // 004A3A02 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004A3A0C);  // 004A3A07 call 0x0047D7A0
    c.esp = c.esp + 0x8u;  // 004A3A0C add esp, 0x08
    Push(c, 0x7FC354u);  // 004A3A0F push 0x7FC354
    c.ecx = c.esp + 0x14u;  // 004A3A14 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A3A1D);  // 004A3A18 call 0x0011EB50
    Push(c, 0x0u);  // 004A3A1D push 0x00
    Push(c, 0x0u);  // 004A3A1F push 0x00
    Push(c, 0x0u);  // 004A3A21 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004A3A23 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004A3A27 push 0xD786B4C
    Push(c, c.edx);  // 004A3A2C push edx
    W32(c.esp + 0x5Cu, 0x1u);  // 004A3A2D mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004A3A3B);  // 004A3A35 call [0x009221C4]
    Push(c, 0x0u);  // 004A3A3B push 0x00
    Push(c, c.eax);  // 004A3A3D push eax
    CallAt(c, R32(0x922520u), 0x004A3A44);  // 004A3A3E call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004A3A44 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004A3A47 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004A3A4B mov edi, eax
    W32(c.esp + 0x48u, c.ebx);  // 004A3A4D mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x004A3A56);  // 004A3A51 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004A3A56 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 004A3A5B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A3A64);  // 004A3A5F call 0x0011EB50
    Push(c, 0x7FC33Cu);  // 004A3A64 push 0x7FC33C
    c.ecx = c.esp + 0x20u;  // 004A3A69 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0x2u);  // 004A3A6D mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x004A3A7A);  // 004A3A75 call 0x0011EB50
    Push(c, 0x7FC328u);  // 004A3A7A push 0x7FC328
    c.ecx = c.esp + 0x1Cu;  // 004A3A7F lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 004A3A83 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011EB50, 0x004A3A8D);  // 004A3A88 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004A3A8D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A3A92 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 004A3A96 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EB50, 0x004A3AA0);  // 004A3A9B call 0x0011EB50
    Push(c, 0x7FC314u);  // 004A3AA0 push 0x7FC314
    c.ecx = c.esp + 0x14u;  // 004A3AA5 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 004A3AA9 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011EB50, 0x004A3AB3);  // 004A3AAE call 0x0011EB50
    Push(c, 0x0u);  // 004A3AB3 push 0x00
    Push(c, 0x0u);  // 004A3AB5 push 0x00
    c.eax = c.esp + 0x28u;  // 004A3AB7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A3ABB push eax
    c.ecx = c.esp + 0x28u;  // 004A3ABC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A3AC0 push ecx
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 004A3AC1 mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221CCu), 0x004A3ACC);  // 004A3AC6 call [0x009221CC]
    c.esi = c.eax;  // 004A3ACC mov esi, eax
    c.esp = c.esp + 0x10u;  // 004A3ACE add esp, 0x10
    if (c.esi == c.ebx) {  // 004A3AD3 jnz 0x004A3AD7
        c.esi = 0u;  // 004A3AD5 xor esi, esi
    }
    c.edx = R32(0x922E84u);  // 004A3AD7 mov edx, [0x00922E84]
    Push(c, 0x0u);  // 004A3ADD push 0x00
    Push(c, 0x0u);  // 004A3ADF push 0x00
    Push(c, 0x0u);  // 004A3AE1 push 0x00
    c.eax = c.esp + 0x24u;  // 004A3AE3 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A3AE7 push 0xD786B4C
    Push(c, c.eax);  // 004A3AEC push eax
    W32(c.esp + 0x40u, c.edx);  // 004A3AED mov [esp+0x40], edx
    CallAt(c, R32(0x9221C4u), 0x004A3AF7);  // 004A3AF1 call [0x009221C4]
    Push(c, 0x0u);  // 004A3AF7 push 0x00
    Push(c, 0x0u);  // 004A3AF9 push 0x00
    c.ecx = c.esp + 0x30u;  // 004A3AFB lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004A3AFF push ecx
    c.edx = c.esp + 0x30u;  // 004A3B00 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004A3B04 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004A3B05 mov [esp+0x4C], eax
    CallAt(c, R32(0x9221CCu), 0x004A3B0F);  // 004A3B09 call [0x009221CC]
    c.ebp = c.eax;  // 004A3B0F mov ebp, eax
    c.esp = c.esp + 0x24u;  // 004A3B11 add esp, 0x24
    if (c.ebp == c.ebx) {  // 004A3B16 jnz 0x004A3B1A
        c.ebp = 0u;  // 004A3B18 xor ebp, ebp
    }
    c.ebx = R32(0x921D04u);  // 004A3B1A mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8D0u);  // 004A3B20 mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 004A3B26 add ebx, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A3B2E jnbe 0x004A3B3B
        Push(c, 0x4u);  // 004A3B30 push 0x04
        Push(c, 0x1u);  // 004A3B32 push 0x01
        c.ecx = c.ebx;  // 004A3B34 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004A3B3B);  // 004A3B36 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004A3B3B mov eax, [ebx]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004A3B3D movss xmm0, dword ptr [0x0083EDA4]
    c.eax = R32(c.eax);  // 004A3B45 mov eax, [eax]
    c.ecx = c.esp + 0x30u;  // 004A3B47 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004A3B4B push ecx
    c.edx = c.esp + 0x38u;  // 004A3B4C lea edx, [esp+0x38]
    Push(c, c.edx);  // 004A3B50 push edx
    c.ecx = c.esp + 0x34u;  // 004A3B51 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A3B55 push ecx
    c.edx = c.esp + 0x44u;  // 004A3B56 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004A3B5A push edx
    c.ecx = c.esp + 0x38u;  // 004A3B5B lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004A3B5F push ecx
    c.edx = c.esp + 0x50u;  // 004A3B60 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004A3B64 push edx
    Push(c, c.ecx);  // 004A3B65 push ecx
    c.ecx = c.esp;  // 004A3B66 mov ecx, esp
    Push(c, 0x4937D0u);  // 004A3B68 push 0x4937D0
    Push(c, 0x0u);  // 004A3B6D push 0x00
    Push(c, 0x0u);  // 004A3B6F push 0x00
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004A3B71 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004A3B77 movss xmm0, dword ptr [0x0083EB68]
    Push(c, 0x0u);  // 004A3B7F push 0x00
    Push(c, 0x0u);  // 004A3B81 push 0x00
    W32(c.esp + 0x60u, c.esi);  // 004A3B83 mov [esp+0x60], esi
    W32(c.esp + 0x6Cu, c.ebp);  // 004A3B87 mov [esp+0x6C], ebp
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004A3B8B movss [esp+0x68], xmm0
    W32(c.ecx, c.eax);  // 004A3B91 mov [ecx], eax
    CallAt(c, 0x004B0540, 0x004A3B98);  // 004A3B93 call 0x004B0540
    c.esp = c.esp + 0x30u;  // 004A3B98 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 004A3B9B lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 004A3B9F mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011D640, 0x004A3BA9);  // 004A3BA4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A3BA9 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 004A3BAD mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x004A3BB7);  // 004A3BB2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A3BB7 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 004A3BBB mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x004A3BC5);  // 004A3BC0 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A3BC5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 004A3BC9 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x004A3BD3);  // 004A3BCE call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004A3BD3 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x20u;  // 004A3BD6 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ebp);  // 004A3BDA mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A3BE3);  // 004A3BDE call 0x0011D640
    c.eax = 0x6730AE8u;  // 004A3BE3 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004A3BE8 push eax
    Push(c, c.ecx);  // 004A3BE9 push ecx
    c.eax = c.esp;  // 004A3BEA mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A3BEC mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 004A3BF0 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004A3BF7);  // 004A3BF2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A3BF7 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A3BFA push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A3BFF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A3C08);  // 004A3C03 call 0x0011EB50
    Push(c, 0x7FC2FCu);  // 004A3C08 push 0x7FC2FC
    c.ecx = c.esp + 0x24u;  // 004A3C0D lea ecx, [esp+0x24]
    W32(c.esp + 0x4Cu, 0x7u);  // 004A3C11 mov dword ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011EB50, 0x004A3C1E);  // 004A3C19 call 0x0011EB50
    Push(c, 0x0u);  // 004A3C1E push 0x00
    Push(c, 0x0u);  // 004A3C20 push 0x00
    c.eax = c.esp + 0x24u;  // 004A3C22 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004A3C26 push eax
    c.ecx = c.esp + 0x2Cu;  // 004A3C27 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004A3C2B push ecx
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 004A3C2C mov byte ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221CCu), 0x004A3C37);  // 004A3C31 call [0x009221CC]
    c.esi = c.eax;  // 004A3C37 mov esi, eax
    c.esp = c.esp + 0x10u;  // 004A3C39 add esp, 0x10
    if (c.esi == c.ebp) {  // 004A3C3E jnz 0x004A3C42
        c.esi = 0u;  // 004A3C40 xor esi, esi
    }
    c.edi = R32(0x921D04u);  // 004A3C42 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004A3C48 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004A3C4E add edi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A3C56 jnbe 0x004A3C63
        Push(c, 0x4u);  // 004A3C58 push 0x04
        Push(c, 0x1u);  // 004A3C5A push 0x01
        c.ecx = c.edi;  // 004A3C5C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A3C63);  // 004A3C5E call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004A3C63 mov edi, [edi]
    c.edi = R32(c.edi);  // 004A3C65 mov edi, [edi]
    Push(c, 0x10u);  // 004A3C67 push 0x10
    CallAt(c, R32(0x922928u), 0x004A3C6F);  // 004A3C69 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A3C6F add esp, 0x04
    if (c.eax != 0) {  // 004A3C74 jz 0x004A3C8B
        W32(c.eax, 0x7F4AACu);  // 004A3C76 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x46ACA0u);  // 004A3C7C mov dword ptr [eax+0x04], 0x46ACA0
        W32(c.eax + 0x8u, c.edi);  // 004A3C83 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004A3C86 mov [eax+0x0C], esi
        goto loc_004A3C8D;  // 004A3C89 jmp 0x004A3C8D
    }
    c.eax = 0u;  // 004A3C8B xor eax, eax
loc_004A3C8D:
    Push(c, 0x0u);  // 004A3C8D push 0x00
    Push(c, c.eax);  // 004A3C8F push eax
    Push(c, c.edi);  // 004A3C90 push edi
    Push(c, 0x0u);  // 004A3C91 push 0x00
    Push(c, 0x0u);  // 004A3C93 push 0x00
    Push(c, 0x0u);  // 004A3C95 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A3C9D);  // 004A3C97 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A3C9D add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004A3CA0 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 004A3CA4 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011D640, 0x004A3CAE);  // 004A3CA9 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A3CAE lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebp);  // 004A3CB2 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A3CBB);  // 004A3CB6 call 0x0011D640
    Push(c, 0x3F000000u);  // 004A3CBB push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A3CC5);  // 004A3CC0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A3CC5 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A3CC8 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A3CCD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A3CD6);  // 004A3CD1 call 0x0011EB50
    c.ebx = 0x9u;  // 004A3CD6 mov ebx, 0x09
    Push(c, 0x7FC2E4u);  // 004A3CDB push 0x7FC2E4
    c.ecx = c.esp + 0x24u;  // 004A3CE0 lea ecx, [esp+0x24]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A3CE4 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A3CED);  // 004A3CE8 call 0x0011EB50
    Push(c, 0x0u);  // 004A3CED push 0x00
    Push(c, 0x0u);  // 004A3CEF push 0x00
    c.edx = c.esp + 0x24u;  // 004A3CF1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004A3CF5 push edx
    c.eax = c.esp + 0x2Cu;  // 004A3CF6 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004A3CFA push eax
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 004A3CFB mov byte ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x9221CCu), 0x004A3D06);  // 004A3D00 call [0x009221CC]
    c.edi = c.eax;  // 004A3D06 mov edi, eax
    c.esp = c.esp + 0x10u;  // 004A3D08 add esp, 0x10
    if (c.edi == c.ebp) {  // 004A3D0D jnz 0x004A3D11
        c.edi = 0u;  // 004A3D0F xor edi, edi
    }
    c.esi = R32(0x921D04u);  // 004A3D11 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A3D17 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A3D1D add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A3D26 jnbe 0x004A3D33
        Push(c, 0x6u);  // 004A3D28 push 0x06
        Push(c, 0x3u);  // 004A3D2A push 0x03
        c.ecx = c.esi;  // 004A3D2C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A3D33);  // 004A3D2E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A3D33 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004A3D35 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004A3D38 add eax, 0x08
    Push(c, 0x10u);  // 004A3D3B push 0x10
    CallAt(c, R32(0x922928u), 0x004A3D43);  // 004A3D3D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A3D43 add esp, 0x04
    if (c.eax != 0) {  // 004A3D48 jz 0x004A3D5F
        W32(c.eax, 0x7F4AACu);  // 004A3D4A mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x46ACA0u);  // 004A3D50 mov dword ptr [eax+0x04], 0x46ACA0
        W32(c.eax + 0x8u, c.esi);  // 004A3D57 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004A3D5A mov [eax+0x0C], edi
        goto loc_004A3D61;  // 004A3D5D jmp 0x004A3D61
    }
    c.eax = 0u;  // 004A3D5F xor eax, eax
loc_004A3D61:
    Push(c, 0x0u);  // 004A3D61 push 0x00
    Push(c, c.eax);  // 004A3D63 push eax
    Push(c, c.esi);  // 004A3D64 push esi
    Push(c, 0x0u);  // 004A3D65 push 0x00
    Push(c, 0x0u);  // 004A3D67 push 0x00
    Push(c, 0x0u);  // 004A3D69 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A3D71);  // 004A3D6B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A3D71 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004A3D74 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A3D78 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A3D81);  // 004A3D7C call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A3D81 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebp);  // 004A3D85 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A3D8E);  // 004A3D89 call 0x0011D640
    Push(c, 0x3E800000u);  // 004A3D8E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004A3D98);  // 004A3D93 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A3D98 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A3D9B push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A3DA0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A3DA9);  // 004A3DA4 call 0x0011EB50
    c.ebx = 0xBu;  // 004A3DA9 mov ebx, 0x0B
    Push(c, 0x7FC2CCu);  // 004A3DAE push 0x7FC2CC
    c.ecx = c.esp + 0x24u;  // 004A3DB3 lea ecx, [esp+0x24]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A3DB7 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A3DC0);  // 004A3DBB call 0x0011EB50
    Push(c, 0x0u);  // 004A3DC0 push 0x00
    Push(c, 0x0u);  // 004A3DC2 push 0x00
    c.ecx = c.esp + 0x24u;  // 004A3DC4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004A3DC8 push ecx
    c.edx = c.esp + 0x2Cu;  // 004A3DC9 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004A3DCD push edx
    W8(c.esp + 0x58u, uint8_t(0xCu));  // 004A3DCE mov byte ptr [esp+0x58], 0x0C
    CallAt(c, R32(0x9221CCu), 0x004A3DD9);  // 004A3DD3 call [0x009221CC]
    c.edi = c.eax;  // 004A3DD9 mov edi, eax
    c.esp = c.esp + 0x10u;  // 004A3DDB add esp, 0x10
    if (c.edi == c.ebp) {  // 004A3DE0 jnz 0x004A3DE4
        c.edi = 0u;  // 004A3DE2 xor edi, edi
    }
    c.esi = R32(0x921D04u);  // 004A3DE4 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A3DEA mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A3DF0 add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004A3DF9 jnbe 0x004A3E06
        Push(c, 0x5u);  // 004A3DFB push 0x05
        Push(c, 0x2u);  // 004A3DFD push 0x02
        c.ecx = c.esi;  // 004A3DFF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A3E06);  // 004A3E01 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A3E06 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004A3E08 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004A3E0B add eax, 0x04
    Push(c, 0x10u);  // 004A3E0E push 0x10
    CallAt(c, R32(0x922928u), 0x004A3E16);  // 004A3E10 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A3E16 add esp, 0x04
    if (c.eax != 0) {  // 004A3E1B jz 0x004A3E32
        W32(c.eax, 0x7F4AACu);  // 004A3E1D mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x46ACA0u);  // 004A3E23 mov dword ptr [eax+0x04], 0x46ACA0
        W32(c.eax + 0x8u, c.esi);  // 004A3E2A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004A3E2D mov [eax+0x0C], edi
        goto loc_004A3E34;  // 004A3E30 jmp 0x004A3E34
    }
    c.eax = 0u;  // 004A3E32 xor eax, eax
loc_004A3E34:
    c.edi = 0u;  // 004A3E34 xor edi, edi
    Push(c, c.edi);  // 004A3E36 push edi
    Push(c, c.eax);  // 004A3E37 push eax
    Push(c, c.esi);  // 004A3E38 push esi
    Push(c, c.edi);  // 004A3E39 push edi
    Push(c, c.edi);  // 004A3E3A push edi
    Push(c, c.edi);  // 004A3E3B push edi
    CallAt(c, R32(0x92216Cu), 0x004A3E42);  // 004A3E3C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A3E42 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004A3E45 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A3E49 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A3E52);  // 004A3E4D call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004A3E52 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 004A3E55 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebp);  // 004A3E59 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A3E62);  // 004A3E5D call 0x0011D640
    Push(c, 0x3F800000u);  // 004A3E62 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004A3E6C);  // 004A3E67 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A3E6C add esp, 0x04
    Push(c, 0x7FC2A4u);  // 004A3E6F push 0x7FC2A4
    c.ecx = c.esp + 0x24u;  // 004A3E74 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A3E7D);  // 004A3E78 call 0x0011EB50
    Push(c, c.edi);  // 004A3E7D push edi
    Push(c, c.edi);  // 004A3E7E push edi
    Push(c, c.edi);  // 004A3E7F push edi
    c.eax = c.esp + 0x2Cu;  // 004A3E80 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A3E84 push 0xD786B4C
    Push(c, c.eax);  // 004A3E89 push eax
    W32(c.esp + 0x5Cu, 0xDu);  // 004A3E8A mov dword ptr [esp+0x5C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x004A3E98);  // 004A3E92 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004A3E98 mov ecx, [0x00921D04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 004A3E9E mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 004A3EA4 push ecx
    Push(c, c.eax);  // 004A3EA5 push eax
    CallAt(c, R32(0x922530u), 0x004A3EAC);  // 004A3EA6 call [0x00922530]
    c.esp = c.esp + 0x1Cu;  // 004A3EAC add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004A3EAF lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004A3EB3 mov bl, al
    W32(c.esp + 0x48u, c.ebp);  // 004A3EB5 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A3EBE);  // 004A3EB9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004A40E2;  // 004A3EC0 jz 0x004A40E2
    Push(c, 0x7FC290u);  // 004A3EC6 push 0x7FC290
    c.ecx = c.esp + 0x24u;  // 004A3ECB lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A3ED4);  // 004A3ECF call 0x0011EB50
    Push(c, c.edi);  // 004A3ED4 push edi
    Push(c, c.edi);  // 004A3ED5 push edi
    Push(c, c.edi);  // 004A3ED6 push edi
    c.edx = c.esp + 0x2Cu;  // 004A3ED7 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A3EDB push 0xD786B4C
    Push(c, c.edx);  // 004A3EE0 push edx
    W32(c.esp + 0x5Cu, 0xEu);  // 004A3EE1 mov dword ptr [esp+0x5C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004A3EEF);  // 004A3EE9 call [0x009221C4]
    Push(c, c.edi);  // 004A3EEF push edi
    Push(c, c.eax);  // 004A3EF0 push eax
    CallAt(c, R32(0x922520u), 0x004A3EF7);  // 004A3EF1 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004A3EF7 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004A3EFA lea ecx, [esp+0x20]
    c.esi = c.eax;  // 004A3EFE mov esi, eax
    W32(c.esp + 0x48u, c.ebp);  // 004A3F00 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A3F09);  // 004A3F04 call 0x0011D640
    Push(c, 0x7F6000u);  // 004A3F09 push 0x7F6000
    Push(c, c.ecx);  // 004A3F0E push ecx
    c.eax = c.esp;  // 004A3F0F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A3F11 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 004A3F15 mov [eax], esi
    CallAt(c, 0x0011E750, 0x004A3F1C);  // 004A3F17 call 0x0011E750
    Push(c, 0xCu);  // 004A3F1C push 0x0C
    CallAt(c, R32(0x922928u), 0x004A3F24);  // 004A3F1E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004A3F24 add esp, 0x0C
    if (c.eax != c.edi) {  // 004A3F29 jz 0x004A3F3D
        W32(c.eax, 0x7F5BA0u);  // 004A3F2B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4929C0u);  // 004A3F31 mov dword ptr [eax+0x04], 0x4929C0
        W32(c.eax + 0x8u, c.esi);  // 004A3F38 mov [eax+0x08], esi
        goto loc_004A3F3F;  // 004A3F3B jmp 0x004A3F3F
    }
    c.eax = 0u;  // 004A3F3D xor eax, eax
loc_004A3F3F:
    Push(c, c.edi);  // 004A3F3F push edi
    Push(c, c.eax);  // 004A3F40 push eax
    Push(c, c.esi);  // 004A3F41 push esi
    Push(c, c.edi);  // 004A3F42 push edi
    Push(c, c.edi);  // 004A3F43 push edi
    Push(c, c.edi);  // 004A3F44 push edi
    CallAt(c, R32(0x92216Cu), 0x004A3F4B);  // 004A3F45 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A3F4B add esp, 0x18
    c.eax = 0xD786B4Cu;  // 004A3F4E mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A3F53 push eax
    Push(c, c.ecx);  // 004A3F54 push ecx
    c.ecx = c.esp;  // 004A3F55 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 004A3F57 mov [esp+0x40], esp
    Push(c, 0x7FC27Cu);  // 004A3F5B push 0x7FC27C
    CallAt(c, 0x0011EB50, 0x004A3F65);  // 004A3F60 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A3F6A);  // 004A3F65 call 0x00474830
    c.esp = c.esp + 0x4u;  // 004A3F6A add esp, 0x04
    c.ecx = c.esp;  // 004A3F6D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004A3F6F mov [esp+0x3C], esp
    Push(c, 0x7FC264u);  // 004A3F73 push 0x7FC264
    CallAt(c, 0x0011EB50, 0x004A3F7D);  // 004A3F78 call 0x0011EB50
    Push(c, c.ecx);  // 004A3F7D push ecx
    c.ecx = R32(0x921D04u);  // 004A3F7E mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 004A3F84 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 004A3F8A mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A3F8C mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 004A3F90 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x004A3F97);  // 004A3F92 call 0x00474FA0
    c.eax = R32(0x921D04u);  // 004A3F97 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A3F9C add esp, 0x08
    if (c.eax != c.edi) {  // 004A3FA1 jz 0x004A3FA8
        c.eax = c.eax + 0x4u;  // 004A3FA3 add eax, 0x04
        goto loc_004A3FAA;  // 004A3FA6 jmp 0x004A3FAA
    }
    c.eax = 0u;  // 004A3FA8 xor eax, eax
loc_004A3FAA:
    c.eax = R32(c.eax);  // 004A3FAA mov eax, [eax]
    Push(c, 0xF9C21436u);  // 004A3FAC push 0xF9C21436
    Push(c, c.eax);  // 004A3FB1 push eax
    CallAt(c, R32(0x9221A4u), 0x004A3FB8);  // 004A3FB2 call [0x009221A4]
    c.eax = c.esp + 0x44u;  // 004A3FB8 lea eax, [esp+0x44]
    Push(c, 0x7FB09Cu);  // 004A3FBC push 0x7FB09C
    Push(c, c.eax);  // 004A3FC1 push eax
    CallAt(c, 0x0011D890, 0x004A3FC7);  // 004A3FC2 call 0x0011D890
    Push(c, c.esi);  // 004A3FC7 push esi
    CallAt(c, R32(0x922210u), 0x004A3FCE);  // 004A3FC8 call [0x00922210]
    c.esp = c.esp + 0x14u;  // 004A3FCE add esp, 0x14
    if (c.eax != 0) goto loc_004A425D;  // 004A3FD3 jnz 0x004A425D
    c.ecx = c.esp + 0x3Cu;  // 004A3FD9 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004A3FDD push ecx
    c.ecx = R32(0x921D04u);  // 004A3FDE mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x860u;  // 004A3FE4 add ecx, 0x860
    CallAt(c, 0x004B2B20, 0x004A3FEF);  // 004A3FEA call 0x004B2B20
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_004A425D;  // 004A3FF2 jnz 0x004A425D
    Push(c, 0x7FB09Cu);  // 004A3FF8 push 0x7FB09C
    c.ecx = c.esp + 0x1Cu;  // 004A3FFD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A4006);  // 004A4001 call 0x0011EB50
    c.ebx = 0xFu;  // 004A4006 mov ebx, 0x0F
    Push(c, 0x82DDA8u);  // 004A400B push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A4010 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A4014 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A401D);  // 004A4018 call 0x0011EB50
    Push(c, 0x7FC244u);  // 004A401D push 0x7FC244
    c.ecx = c.esp + 0x24u;  // 004A4022 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x10u));  // 004A4026 mov byte ptr [esp+0x4C], 0x10
    CallAt(c, 0x0011EB50, 0x004A4030);  // 004A402B call 0x0011EB50
    Push(c, c.ecx);  // 004A4030 push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 004A4031 mov [esp+0x3C], esp
    c.esi = c.esp;  // 004A4035 mov esi, esp
    Push(c, c.edi);  // 004A4037 push edi
    Push(c, c.edi);  // 004A4038 push edi
    Push(c, c.edi);  // 004A4039 push edi
    c.edx = c.esp + 0x28u;  // 004A403A lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004A403E push 0xD786B4C
    Push(c, c.edx);  // 004A4043 push edx
    W8(c.esp + 0x60u, uint8_t(0x11u));  // 004A4044 mov byte ptr [esp+0x60], 0x11
    CallAt(c, R32(0x9221C4u), 0x004A404F);  // 004A4049 call [0x009221C4]
    c.esp = c.esp + 0x10u;  // 004A404F add esp, 0x10
    W32(c.esi, c.eax);  // 004A4052 mov [esi], eax
    c.ecx = R32(0x922E84u);  // 004A4054 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004A405A mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A405C mov [esp+0x40], esp
    Push(c, c.edi);  // 004A4060 push edi
    Push(c, c.edi);  // 004A4061 push edi
    c.edx = c.esp + 0x2Cu;  // 004A4062 lea edx, [esp+0x2C]
    W32(c.eax, c.ecx);  // 004A4066 mov [eax], ecx
    Push(c, c.edx);  // 004A4068 push edx
    c.eax = c.esp + 0x34u;  // 004A4069 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004A406D push eax
    CallAt(c, R32(0x9221CCu), 0x004A4074);  // 004A406E call [0x009221CC]
    c.esi = c.eax;  // 004A4074 mov esi, eax
    c.esp = c.esp + 0x10u;  // 004A4076 add esp, 0x10
    zf = c.esi == c.ebp;  // 004A4079 cmp esi, ebp
    if (zf) c.esi = c.edi;  // 004A407B cmovz esi, edi
    c.edi = R32(0x921D04u);  // 004A407E mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004A4084 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004A408A add edi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A4092 jnbe 0x004A409F
        Push(c, 0x4u);  // 004A4094 push 0x04
        Push(c, 0x1u);  // 004A4096 push 0x01
        c.ecx = c.edi;  // 004A4098 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A409F);  // 004A409A call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004A409F mov edi, [edi]
    Push(c, c.esi);  // 004A40A1 push esi
    Push(c, c.ecx);  // 004A40A2 push ecx
    c.ecx = R32(c.edi);  // 004A40A3 mov ecx, [edi]
    c.eax = c.esp;  // 004A40A5 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004A40A7 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 004A40AB mov [eax], ecx
    CallAt(c, 0x00492360, 0x004A40B2);  // 004A40AD call 0x00492360
    c.esp = c.esp + 0x10u;  // 004A40B2 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 004A40B5 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 004A40B9 mov byte ptr [esp+0x48], 0x10
    CallAt(c, 0x0011D640, 0x004A40C3);  // 004A40BE call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A40C3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A40C7 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A40D0);  // 004A40CB call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A40D0 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A40D4 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A40DD);  // 004A40D8 call 0x0011D640
    goto loc_004A425B;  // 004A40DD jmp 0x004A425B
loc_004A40E2:
    c.eax = 0xD786B4Cu;  // 004A40E2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A40E7 push eax
    Push(c, c.ecx);  // 004A40E8 push ecx
    c.ecx = c.esp;  // 004A40E9 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A40EB mov [esp+0x44], esp
    Push(c, 0x7FC27Cu);  // 004A40EF push 0x7FC27C
    CallAt(c, 0x0011EB50, 0x004A40F9);  // 004A40F4 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A40FE);  // 004A40F9 call 0x00474830
    c.esp = c.esp + 0x4u;  // 004A40FE add esp, 0x04
    c.ecx = c.esp;  // 004A4101 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 004A4103 mov [esp+0x40], esp
    Push(c, 0x7FC264u);  // 004A4107 push 0x7FC264
    CallAt(c, 0x0011EB50, 0x004A4111);  // 004A410C call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004A4111 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004A4117 push ecx
    c.ecx = R32(c.edx + 0x850u);  // 004A4118 mov ecx, [edx+0x850]
    c.eax = c.esp;  // 004A411E mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A4120 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 004A4124 mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x004A412B);  // 004A4126 call 0x00474FA0
    c.eax = R32(0x921D04u);  // 004A412B mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A4130 add esp, 0x08
    if (c.eax != c.edi) {  // 004A4135 jz 0x004A413C
        c.eax = c.eax + 0x4u;  // 004A4137 add eax, 0x04
        goto loc_004A413E;  // 004A413A jmp 0x004A413E
    }
    c.eax = 0u;  // 004A413C xor eax, eax
loc_004A413E:
    c.eax = R32(c.eax);  // 004A413E mov eax, [eax]
    Push(c, 0xF9C21436u);  // 004A4140 push 0xF9C21436
    Push(c, c.eax);  // 004A4145 push eax
    CallAt(c, R32(0x9221A4u), 0x004A414C);  // 004A4146 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004A414C add esp, 0x08
    Push(c, 0x7FB09Cu);  // 004A414F push 0x7FB09C
    c.ecx = c.esp + 0x1Cu;  // 004A4154 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A415D);  // 004A4158 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004A415D push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A4162 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0x12u);  // 004A4166 mov dword ptr [esp+0x4C], 0x12
    CallAt(c, 0x0011EB50, 0x004A4173);  // 004A416E call 0x0011EB50
    Push(c, 0x7FC244u);  // 004A4173 push 0x7FC244
    c.ecx = c.esp + 0x24u;  // 004A4178 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x13u));  // 004A417C mov byte ptr [esp+0x4C], 0x13
    CallAt(c, 0x0011EB50, 0x004A4186);  // 004A4181 call 0x0011EB50
    Push(c, 0x0u);  // 004A4186 push 0x00
    Push(c, 0x0u);  // 004A4188 push 0x00
    Push(c, 0x0u);  // 004A418A push 0x00
    c.edx = c.esp + 0x24u;  // 004A418C lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A4190 push 0xD786B4C
    Push(c, c.edx);  // 004A4195 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x14u));  // 004A4196 mov byte ptr [esp+0x5C], 0x14
    CallAt(c, R32(0x9221C4u), 0x004A41A1);  // 004A419B call [0x009221C4]
    c.ebx = R32(0x922E84u);  // 004A41A1 mov ebx, [0x00922E84]
    Push(c, 0x0u);  // 004A41A7 push 0x00
    c.edi = c.eax;  // 004A41A9 mov edi, eax
    Push(c, 0x0u);  // 004A41AB push 0x00
    c.eax = c.esp + 0x38u;  // 004A41AD lea eax, [esp+0x38]
    Push(c, c.eax);  // 004A41B1 push eax
    c.ecx = c.esp + 0x40u;  // 004A41B2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004A41B6 push ecx
    CallAt(c, R32(0x9221CCu), 0x004A41BD);  // 004A41B7 call [0x009221CC]
    c.esi = c.eax;  // 004A41BD mov esi, eax
    c.esp = c.esp + 0x24u;  // 004A41BF add esp, 0x24
    if (c.esi == c.ebp) {  // 004A41C4 jnz 0x004A41C8
        c.esi = 0u;  // 004A41C6 xor esi, esi
    }
    c.ebp = R32(0x921D04u);  // 004A41C8 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x8D0u);  // 004A41CE mov eax, [ebp+0x8D0]
    c.ebp = c.ebp + 0x8C8u;  // 004A41D4 add ebp, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A41DC jnbe 0x004A41E9
        Push(c, 0x4u);  // 004A41DE push 0x04
        Push(c, 0x1u);  // 004A41E0 push 0x01
        c.ecx = c.ebp;  // 004A41E2 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004A41E9);  // 004A41E4 call 0x00015A90
    }
    c.edx = R32(0x922EB4u);  // 004A41E9 mov edx, [0x00922EB4]
    c.eax = R32(c.ebp);  // 004A41EF mov eax, [ebp]
    c.eax = R32(c.eax);  // 004A41F2 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004A41F4 movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.edx);  // 004A41FC push edx
    Push(c, c.ecx);  // 004A41FD push ecx
    c.ecx = c.esp;  // 004A41FE mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 004A4200 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004A4204 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 004A420C push ecx
    c.ecx = c.esp;  // 004A420D mov ecx, esp
    Push(c, c.ecx);  // 004A420F push ecx
    W32(c.ecx, c.edi);  // 004A4210 mov [ecx], edi
    c.ecx = c.esp;  // 004A4212 mov ecx, esp
    Push(c, c.ecx);  // 004A4214 push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 004A4215 movss [ecx], xmm0
    c.ecx = c.esp;  // 004A4219 mov ecx, esp
    Push(c, c.esi);  // 004A421B push esi
    W32(c.ecx, c.ebx);  // 004A421C mov [ecx], ebx
    Push(c, c.ecx);  // 004A421E push ecx
    c.ecx = c.esp;  // 004A421F mov ecx, esp
    W32(c.ecx, c.eax);  // 004A4221 mov [ecx], eax
    CallAt(c, 0x004906C0, 0x004A4228);  // 004A4223 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 004A4228 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004A422B lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 004A422F mov byte ptr [esp+0x48], 0x13
    CallAt(c, 0x0011D640, 0x004A4239);  // 004A4234 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A4239 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x12u));  // 004A423D mov byte ptr [esp+0x48], 0x12
    CallAt(c, 0x0011D640, 0x004A4247);  // 004A4242 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A4247 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004A424B mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A4258);  // 004A4253 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004A4258 or ebp, 0xFFFFFFFF
loc_004A425B:
    c.edi = 0u;  // 004A425B xor edi, edi
loc_004A425D:
    Push(c, c.ecx);  // 004A425D push ecx
    c.eax = c.esp;  // 004A425E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A4260 mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x1u));  // 004A4264 mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x004A426C);  // 004A4267 call 0x004753A0
    c.esp = c.esp + 0x4u;  // 004A426C add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A426F push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A4274 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A427D);  // 004A4278 call 0x0011EB50
    c.ebx = 0x15u;  // 004A427D mov ebx, 0x15
    Push(c, 0x7FC22Cu);  // 004A4282 push 0x7FC22C
    c.ecx = c.esp + 0x20u;  // 004A4287 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A428B mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A4294);  // 004A428F call 0x0011EB50
    Push(c, c.edi);  // 004A4294 push edi
    Push(c, c.edi);  // 004A4295 push edi
    c.eax = c.esp + 0x20u;  // 004A4296 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A429A push eax
    c.ecx = c.esp + 0x28u;  // 004A429B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A429F push ecx
    W8(c.esp + 0x58u, uint8_t(0x16u));  // 004A42A0 mov byte ptr [esp+0x58], 0x16
    CallAt(c, R32(0x9221CCu), 0x004A42AB);  // 004A42A5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A42AB add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004A42B0 mov [esp+0x20], eax
    if (ua == ub) {  // 004A42B4 jnz 0x004A42BA
        W32(c.esp + 0x20u, c.edi);  // 004A42B6 mov [esp+0x20], edi
    }
    c.esi = R32(0x921D04u);  // 004A42BA mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A42C0 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A42C6 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A42CE jnbe 0x004A42DB
        Push(c, 0x4u);  // 004A42D0 push 0x04
        Push(c, 0x1u);  // 004A42D2 push 0x01
        c.ecx = c.esi;  // 004A42D4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A42DB);  // 004A42D6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A42DB mov esi, [esi]
    c.eax = R32(c.esi);  // 004A42DD mov eax, [esi]
    c.edx = c.esp + 0x20u;  // 004A42DF lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A42E3 push edx
    Push(c, c.eax);  // 004A42E4 push eax
    CallAt(c, R32(0x922688u), 0x004A42EB);  // 004A42E5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A42EB add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A42EE lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A42F2 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A42FB);  // 004A42F6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A42FB lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A42FF mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A4308);  // 004A4303 call 0x0011D640
    Push(c, 0x3F800000u);  // 004A4308 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004A4312);  // 004A430D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A4312 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A4315 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A431A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A4323);  // 004A431E call 0x0011EB50
    c.ebx = 0x17u;  // 004A4323 mov ebx, 0x17
    Push(c, 0x7FC214u);  // 004A4328 push 0x7FC214
    c.ecx = c.esp + 0x20u;  // 004A432D lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A4331 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A433A);  // 004A4335 call 0x0011EB50
    Push(c, c.edi);  // 004A433A push edi
    Push(c, c.edi);  // 004A433B push edi
    c.eax = c.esp + 0x20u;  // 004A433C lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A4340 push eax
    c.ecx = c.esp + 0x28u;  // 004A4341 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A4345 push ecx
    W8(c.esp + 0x58u, uint8_t(0x18u));  // 004A4346 mov byte ptr [esp+0x58], 0x18
    CallAt(c, R32(0x9221CCu), 0x004A4351);  // 004A434B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A4351 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004A4356 mov [esp+0x20], eax
    if (ua == ub) {  // 004A435A jnz 0x004A4360
        W32(c.esp + 0x20u, c.edi);  // 004A435C mov [esp+0x20], edi
    }
    c.esi = R32(0x921D04u);  // 004A4360 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4366 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A436C add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004A4375 jnbe 0x004A4382
        Push(c, 0x5u);  // 004A4377 push 0x05
        Push(c, 0x2u);  // 004A4379 push 0x02
        c.ecx = c.esi;  // 004A437B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4382);  // 004A437D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A4382 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004A4384 add eax, 0x04
    c.eax = R32(c.eax);  // 004A4387 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 004A4389 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A438D push edx
    Push(c, c.eax);  // 004A438E push eax
    CallAt(c, R32(0x922688u), 0x004A4395);  // 004A438F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A4395 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A4398 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A439C mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A43A5);  // 004A43A0 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A43A5 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A43A9 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A43B2);  // 004A43AD call 0x0011D640
    Push(c, 0x3F000000u);  // 004A43B2 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A43BC);  // 004A43B7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A43BC add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A43BF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A43C4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A43CD);  // 004A43C8 call 0x0011EB50
    c.ebx = 0x19u;  // 004A43CD mov ebx, 0x19
    Push(c, 0x7FC1FCu);  // 004A43D2 push 0x7FC1FC
    c.ecx = c.esp + 0x20u;  // 004A43D7 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A43DB mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A43E4);  // 004A43DF call 0x0011EB50
    Push(c, c.edi);  // 004A43E4 push edi
    Push(c, c.edi);  // 004A43E5 push edi
    c.eax = c.esp + 0x20u;  // 004A43E6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A43EA push eax
    c.ecx = c.esp + 0x28u;  // 004A43EB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A43EF push ecx
    W8(c.esp + 0x58u, uint8_t(0x1Au));  // 004A43F0 mov byte ptr [esp+0x58], 0x1A
    CallAt(c, R32(0x9221CCu), 0x004A43FB);  // 004A43F5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A43FB add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004A4400 mov [esp+0x20], eax
    if (ua == ub) {  // 004A4404 jnz 0x004A440A
        W32(c.esp + 0x20u, c.edi);  // 004A4406 mov [esp+0x20], edi
    }
    c.esi = R32(0x921D04u);  // 004A440A mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4410 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4416 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A441F jnbe 0x004A442C
        Push(c, 0x6u);  // 004A4421 push 0x06
        Push(c, 0x3u);  // 004A4423 push 0x03
        c.ecx = c.esi;  // 004A4425 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A442C);  // 004A4427 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A442C mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004A442E add eax, 0x08
    c.eax = R32(c.eax);  // 004A4431 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 004A4433 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A4437 push edx
    Push(c, c.eax);  // 004A4438 push eax
    CallAt(c, R32(0x922688u), 0x004A443F);  // 004A4439 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A443F add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A4442 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A4446 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A444F);  // 004A444A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A444F lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A4453 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A445C);  // 004A4457 call 0x0011D640
    Push(c, 0x3F000000u);  // 004A445C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A4466);  // 004A4461 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A4466 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A4469 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A446E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A4477);  // 004A4472 call 0x0011EB50
    c.ebx = 0x1Bu;  // 004A4477 mov ebx, 0x1B
    Push(c, 0x7FC1E4u);  // 004A447C push 0x7FC1E4
    c.ecx = c.esp + 0x20u;  // 004A4481 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A4485 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A448E);  // 004A4489 call 0x0011EB50
    Push(c, c.edi);  // 004A448E push edi
    Push(c, c.edi);  // 004A448F push edi
    c.eax = c.esp + 0x20u;  // 004A4490 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A4494 push eax
    c.ecx = c.esp + 0x28u;  // 004A4495 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A4499 push ecx
    W8(c.esp + 0x58u, uint8_t(0x1Cu));  // 004A449A mov byte ptr [esp+0x58], 0x1C
    CallAt(c, R32(0x9221CCu), 0x004A44A5);  // 004A449F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A44A5 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004A44AA mov [esp+0x20], eax
    if (ua == ub) {  // 004A44AE jnz 0x004A44B4
        W32(c.esp + 0x20u, c.edi);  // 004A44B0 mov [esp+0x20], edi
    }
    c.esi = R32(0x921D04u);  // 004A44B4 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A44BA mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A44C0 add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 004A44C9 jnbe 0x004A44D6
        Push(c, 0x7u);  // 004A44CB push 0x07
        Push(c, 0x4u);  // 004A44CD push 0x04
        c.ecx = c.esi;  // 004A44CF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A44D6);  // 004A44D1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A44D6 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004A44D8 add eax, 0x0C
    c.eax = R32(c.eax);  // 004A44DB mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 004A44DD lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A44E1 push edx
    Push(c, c.eax);  // 004A44E2 push eax
    CallAt(c, R32(0x922688u), 0x004A44E9);  // 004A44E3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A44E9 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A44EC lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A44F0 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A44F9);  // 004A44F4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A44F9 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A44FD mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A4506);  // 004A4501 call 0x0011D640
    Push(c, 0x3F000000u);  // 004A4506 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A4510);  // 004A450B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A4510 add esp, 0x04
    Push(c, 0x7FC1C4u);  // 004A4513 push 0x7FC1C4
    c.ecx = c.esp + 0x24u;  // 004A4518 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A4521);  // 004A451C call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A4521 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A4526 push eax
    Push(c, c.ecx);  // 004A4527 push ecx
    W32(c.esp + 0x44u, c.esp);  // 004A4528 mov [esp+0x44], esp
    c.esi = c.esp;  // 004A452C mov esi, esp
    Push(c, c.edi);  // 004A452E push edi
    Push(c, c.edi);  // 004A452F push edi
    Push(c, c.edi);  // 004A4530 push edi
    c.eax = c.esp + 0x34u;  // 004A4531 lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004A4535 push 0xD786B4C
    Push(c, c.eax);  // 004A453A push eax
    W32(c.esp + 0x64u, 0x1Du);  // 004A453B mov dword ptr [esp+0x64], 0x1D
    CallAt(c, R32(0x9221C4u), 0x004A4549);  // 004A4543 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A4549 add esp, 0x14
    W32(c.esi, c.eax);  // 004A454C mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A4553);  // 004A454E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A4553 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004A4556 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ebp);  // 004A455A mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A4563);  // 004A455E call 0x0011D640
    Push(c, 0x7FB3E0u);  // 004A4563 push 0x7FB3E0
    c.ecx = c.esp + 0x24u;  // 004A4568 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A4571);  // 004A456C call 0x0011EB50
    Push(c, c.ecx);  // 004A4571 push ecx
    W32(c.esp + 0x40u, c.esp);  // 004A4572 mov [esp+0x40], esp
    c.esi = c.esp;  // 004A4576 mov esi, esp
    Push(c, c.edi);  // 004A4578 push edi
    Push(c, c.edi);  // 004A4579 push edi
    Push(c, c.edi);  // 004A457A push edi
    c.ecx = c.esp + 0x30u;  // 004A457B lea ecx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 004A457F push 0xD786B4C
    Push(c, c.ecx);  // 004A4584 push ecx
    W32(c.esp + 0x60u, 0x1Eu);  // 004A4585 mov dword ptr [esp+0x60], 0x1E
    CallAt(c, R32(0x9221C4u), 0x004A4593);  // 004A458D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A4593 add esp, 0x14
    W32(c.esi, c.eax);  // 004A4596 mov [esi], eax
    CallAt(c, 0x004910B0, 0x004A459D);  // 004A4598 call 0x004910B0
    c.esp = c.esp + 0x4u;  // 004A459D add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 004A45A0 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ebp);  // 004A45A4 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A45AD);  // 004A45A8 call 0x0011D640
    c.esi = R32(0x921D04u);  // 004A45AD mov esi, [0x00921D04]
    c.edx = c.esp + 0x3Cu;  // 004A45B3 lea edx, [esp+0x3C]
    Push(c, 0x7F64F4u);  // 004A45B7 push 0x7F64F4
    Push(c, c.edx);  // 004A45BC push edx
    c.esi = c.esi + 0x88Cu;  // 004A45BD add esi, 0x88C
    CallAt(c, 0x0011D890, 0x004A45C8);  // 004A45C3 call 0x0011D890
    c.eax = R32(c.eax);  // 004A45C8 mov eax, [eax]
    c.esi = R32(c.esi);  // 004A45CA mov esi, [esi]
    Push(c, c.eax);  // 004A45CC push eax
    Push(c, c.esi);  // 004A45CD push esi
    CallAt(c, R32(0x9221A4u), 0x004A45D4);  // 004A45CE call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004A45D4 add esp, 0x10
    Push(c, 0x82DDA8u);  // 004A45D7 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A45DC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A45E5);  // 004A45E0 call 0x0011EB50
    W32(c.esp + 0x48u, 0x1Fu);  // 004A45E5 mov dword ptr [esp+0x48], 0x1F
    Push(c, 0x7FC1ACu);  // 004A45ED push 0x7FC1AC
    c.ecx = c.esp + 0x18u;  // 004A45F2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A45FB);  // 004A45F6 call 0x0011EB50
    Push(c, 0x7FAE0Cu);  // 004A45FB push 0x7FAE0C
    c.ecx = c.esp + 0x1Cu;  // 004A4600 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x20u));  // 004A4604 mov byte ptr [esp+0x4C], 0x20
    CallAt(c, 0x0011EB50, 0x004A460E);  // 004A4609 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004A460E push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A4613 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x21u));  // 004A4617 mov byte ptr [esp+0x4C], 0x21
    CallAt(c, 0x0011EB50, 0x004A4621);  // 004A461C call 0x0011EB50
    Push(c, 0x7FC198u);  // 004A4621 push 0x7FC198
    c.ecx = c.esp + 0x24u;  // 004A4626 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x22u));  // 004A462A mov byte ptr [esp+0x4C], 0x22
    CallAt(c, 0x0011EB50, 0x004A4634);  // 004A462F call 0x0011EB50
    Push(c, c.edi);  // 004A4634 push edi
    Push(c, c.edi);  // 004A4635 push edi
    c.eax = c.esp + 0x18u;  // 004A4636 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004A463A push eax
    c.ecx = c.esp + 0x20u;  // 004A463B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A463F push ecx
    W8(c.esp + 0x58u, uint8_t(0x23u));  // 004A4640 mov byte ptr [esp+0x58], 0x23
    CallAt(c, R32(0x9221CCu), 0x004A464B);  // 004A4645 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A464B add esp, 0x10
    Push(c, 0x0u);  // 004A464E push 0x00
    Push(c, 0x0u);  // 004A4650 push 0x00
    c.esi = c.eax;  // 004A4652 mov esi, eax
    Push(c, 0x0u);  // 004A4654 push 0x00
    c.edx = c.esp + 0x24u;  // 004A4656 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A465A push 0xD786B4C
    zf = c.esi == c.ebp;  // 004A465F cmp esi, ebp
    Push(c, c.edx);  // 004A4661 push edx
    if (zf) c.esi = c.edi;  // 004A4662 cmovz esi, edi
    CallAt(c, R32(0x9221C4u), 0x004A466B);  // 004A4665 call [0x009221C4]
    Push(c, 0x0u);  // 004A466B push 0x00
    c.ebp = c.eax;  // 004A466D mov ebp, eax
    Push(c, 0x0u);  // 004A466F push 0x00
    c.eax = c.esp + 0x38u;  // 004A4671 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004A4675 push eax
    c.ecx = c.esp + 0x40u;  // 004A4676 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004A467A push ecx
    CallAt(c, R32(0x9221CCu), 0x004A4681);  // 004A467B call [0x009221CC]
    c.ebx = c.eax;  // 004A4681 mov ebx, eax
    c.esp = c.esp + 0x24u;  // 004A4683 add esp, 0x24
    if (c.ebx == 0xFFFFFFFFu) {  // 004A4689 jnz 0x004A468D
        c.ebx = 0u;  // 004A468B xor ebx, ebx
    }
    c.edi = R32(0x921D04u);  // 004A468D mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004A4693 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004A4699 add edi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A46A1 jnbe 0x004A46AE
        Push(c, 0x4u);  // 004A46A3 push 0x04
        Push(c, 0x1u);  // 004A46A5 push 0x01
        c.ecx = c.edi;  // 004A46A7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A46AE);  // 004A46A9 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004A46AE mov edi, [edi]
    c.edi = R32(c.edi);  // 004A46B0 mov edi, [edi]
    Push(c, 0x1Cu);  // 004A46B2 push 0x1C
    CallAt(c, R32(0x922928u), 0x004A46BA);  // 004A46B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A46BA add esp, 0x04
    if (c.eax != 0) {  // 004A46BF jz 0x004A46E5
        W32(c.eax, 0x7F8FACu);  // 004A46C1 mov dword ptr [eax], 0x7F8FAC
        W32(c.eax + 0x4u, 0x493860u);  // 004A46C7 mov dword ptr [eax+0x04], 0x493860
        W32(c.eax + 0x8u, c.edi);  // 004A46CE mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 004A46D1 mov [eax+0x0C], ebx
        c.edx = R32(0x922E84u);  // 004A46D4 mov edx, [0x00922E84]
        W32(c.eax + 0x10u, c.edx);  // 004A46DA mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebp);  // 004A46DD mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.esi);  // 004A46E0 mov [eax+0x18], esi
        goto loc_004A46E7;  // 004A46E3 jmp 0x004A46E7
    }
    c.eax = 0u;  // 004A46E5 xor eax, eax
loc_004A46E7:
    Push(c, 0x0u);  // 004A46E7 push 0x00
    Push(c, c.eax);  // 004A46E9 push eax
    Push(c, c.edi);  // 004A46EA push edi
    Push(c, 0x0u);  // 004A46EB push 0x00
    Push(c, 0x0u);  // 004A46ED push 0x00
    Push(c, 0x0u);  // 004A46EF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A46F7);  // 004A46F1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A46F7 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004A46FA lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x22u));  // 004A46FE mov byte ptr [esp+0x48], 0x22
    CallAt(c, 0x0011D640, 0x004A4708);  // 004A4703 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A4708 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x21u));  // 004A470C mov byte ptr [esp+0x48], 0x21
    CallAt(c, 0x0011D640, 0x004A4716);  // 004A4711 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A4716 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x20u));  // 004A471A mov byte ptr [esp+0x48], 0x20
    CallAt(c, 0x0011D640, 0x004A4724);  // 004A471F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A4724 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1Fu));  // 004A4728 mov byte ptr [esp+0x48], 0x1F
    CallAt(c, 0x0011D640, 0x004A4732);  // 004A472D call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004A4732 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 004A4735 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebp);  // 004A4739 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A4742);  // 004A473D call 0x0011D640
    Push(c, c.ecx);  // 004A4742 push ecx
    c.eax = c.esp;  // 004A4743 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A4745 mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x0u));  // 004A4749 mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x004A4751);  // 004A474C call 0x004753A0
    c.esi = R32(0x921D04u);  // 004A4751 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4757 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A475D add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 004A4763 add esp, 0x04
    ua = c.eax;
    c.edi = 0xDDC3C0C6u;  // 004A4768 mov edi, 0xDDC3C0C6
    if (int32_t(ua) == 0) {  // 004A476D jnbe 0x004A477A
        Push(c, 0x4u);  // 004A476F push 0x04
        Push(c, 0x1u);  // 004A4771 push 0x01
        c.ecx = c.esi;  // 004A4773 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A477A);  // 004A4775 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A477A mov esi, [esi]
    Push(c, c.edi);  // 004A477C push edi
    Push(c, c.ecx);  // 004A477D push ecx
    c.ecx = R32(c.esi);  // 004A477E mov ecx, [esi]
    c.eax = c.esp;  // 004A4780 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A4782 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 004A4786 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A478D);  // 004A4788 call 0x0011E570
    Push(c, 0x3F000000u);  // 004A478D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A4797);  // 004A4792 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004A4797 add esp, 0x08
    c.ecx = c.esp;  // 004A479A mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 004A479C mov [esp+0x40], esp
    Push(c, 0x7FC17Cu);  // 004A47A0 push 0x7FC17C
    CallAt(c, 0x0011EB50, 0x004A47AA);  // 004A47A5 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004A47AA mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004A47B0 push ecx
    c.ecx = R32(c.edx + 0x850u);  // 004A47B1 mov ecx, [edx+0x850]
    c.eax = c.esp;  // 004A47B7 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A47B9 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 004A47BD mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x004A47C4);  // 004A47BF call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 004A47C4 add esp, 0x08
    c.eax = 0xD786B4Cu;  // 004A47C7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A47CC push eax
    Push(c, c.ecx);  // 004A47CD push ecx
    c.ecx = c.esp;  // 004A47CE mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A47D0 mov [esp+0x44], esp
    Push(c, 0x7FC160u);  // 004A47D4 push 0x7FC160
    CallAt(c, 0x0011EB50, 0x004A47DE);  // 004A47D9 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A47E3);  // 004A47DE call 0x00474830
    c.esp = c.esp + 0x8u;  // 004A47E3 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A47E6 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A47EB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A47F4);  // 004A47EF call 0x0011EB50
    c.ebx = 0x24u;  // 004A47F4 mov ebx, 0x24
    Push(c, 0x7FC148u);  // 004A47F9 push 0x7FC148
    c.ecx = c.esp + 0x20u;  // 004A47FE lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A4802 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A480B);  // 004A4806 call 0x0011EB50
    Push(c, 0x0u);  // 004A480B push 0x00
    Push(c, 0x0u);  // 004A480D push 0x00
    c.edx = c.esp + 0x20u;  // 004A480F lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A4813 push edx
    c.eax = c.esp + 0x28u;  // 004A4814 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A4818 push eax
    W8(c.esp + 0x58u, uint8_t(0x25u));  // 004A4819 mov byte ptr [esp+0x58], 0x25
    CallAt(c, R32(0x9221CCu), 0x004A4824);  // 004A481E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A4824 add esp, 0x10
    c.edi = 0u;  // 004A4827 xor edi, edi
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004A482B mov [esp+0x20], eax
    if (ua == ub) {  // 004A482F jnz 0x004A4835
        W32(c.esp + 0x20u, c.edi);  // 004A4831 mov [esp+0x20], edi
    }
    c.esi = R32(0x921D04u);  // 004A4835 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A483B mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4841 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A4849 jnbe 0x004A4856
        Push(c, 0x4u);  // 004A484B push 0x04
        Push(c, 0x1u);  // 004A484D push 0x01
        c.ecx = c.esi;  // 004A484F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4856);  // 004A4851 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A4856 mov esi, [esi]
    c.eax = R32(c.esi);  // 004A4858 mov eax, [esi]
    c.ecx = c.esp + 0x20u;  // 004A485A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A485E push ecx
    Push(c, c.eax);  // 004A485F push eax
    CallAt(c, R32(0x922688u), 0x004A4866);  // 004A4860 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A4866 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A4869 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A486D mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A4876);  // 004A4871 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A4876 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A487A mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A4883);  // 004A487E call 0x0011D640
    c.eax = 0xD786B4Cu;  // 004A4883 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A4888 push eax
    Push(c, c.ecx);  // 004A4889 push ecx
    c.ecx = c.esp;  // 004A488A mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A488C mov [esp+0x44], esp
    Push(c, 0x7FC134u);  // 004A4890 push 0x7FC134
    CallAt(c, 0x0011EB50, 0x004A489A);  // 004A4895 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A489F);  // 004A489A call 0x00474830
    c.eax = R32(0x921D04u);  // 004A489F mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A48A4 add esp, 0x08
    if (c.eax != c.edi) {  // 004A48A9 jz 0x004A48B0
        c.eax = c.eax + 0x4u;  // 004A48AB add eax, 0x04
        goto loc_004A48B2;  // 004A48AE jmp 0x004A48B2
    }
    c.eax = 0u;  // 004A48B0 xor eax, eax
loc_004A48B2:
    c.eax = R32(c.eax);  // 004A48B2 mov eax, [eax]
    Push(c, 0x39C21436u);  // 004A48B4 push 0x39C21436
    Push(c, c.eax);  // 004A48B9 push eax
    CallAt(c, R32(0x9221A4u), 0x004A48C0);  // 004A48BA call [0x009221A4]
    c.eax = R32(0x921D04u);  // 004A48C0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A48C5 add esp, 0x08
    if (c.eax != c.edi) {  // 004A48CA jz 0x004A48D1
        c.eax = c.eax + 0x4u;  // 004A48CC add eax, 0x04
        goto loc_004A48D3;  // 004A48CF jmp 0x004A48D3
    }
    c.eax = 0u;  // 004A48D1 xor eax, eax
loc_004A48D3:
    c.esi = R32(c.eax);  // 004A48D3 mov esi, [eax]
    Push(c, 0xCu);  // 004A48D5 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A48DD);  // 004A48D7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A48DD add esp, 0x04
    if (c.eax != c.edi) {  // 004A48E2 jz 0x004A48F6
        W32(c.eax, 0x7F5BA0u);  // 004A48E4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x484B70u);  // 004A48EA mov dword ptr [eax+0x04], 0x484B70
        W32(c.eax + 0x8u, c.esi);  // 004A48F1 mov [eax+0x08], esi
        goto loc_004A48F8;  // 004A48F4 jmp 0x004A48F8
    }
    c.eax = 0u;  // 004A48F6 xor eax, eax
loc_004A48F8:
    Push(c, c.edi);  // 004A48F8 push edi
    Push(c, c.eax);  // 004A48F9 push eax
    Push(c, c.esi);  // 004A48FA push esi
    Push(c, c.edi);  // 004A48FB push edi
    Push(c, c.edi);  // 004A48FC push edi
    Push(c, c.edi);  // 004A48FD push edi
    CallAt(c, R32(0x92216Cu), 0x004A4904);  // 004A48FE call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 004A4904 add esp, 0x14
    c.eax = c.esp;  // 004A4907 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A4909 mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x1u));  // 004A490D mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x004A4915);  // 004A4910 call 0x004753A0
    c.esp = c.esp + 0x4u;  // 004A4915 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A4918 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A491D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A4926);  // 004A4921 call 0x0011EB50
    c.ebx = 0x26u;  // 004A4926 mov ebx, 0x26
    Push(c, 0x7FBA4Cu);  // 004A492B push 0x7FBA4C
    c.ecx = c.esp + 0x20u;  // 004A4930 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A4934 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A493D);  // 004A4938 call 0x0011EB50
    Push(c, c.edi);  // 004A493D push edi
    Push(c, c.edi);  // 004A493E push edi
    c.edx = c.esp + 0x20u;  // 004A493F lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A4943 push edx
    c.eax = c.esp + 0x28u;  // 004A4944 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A4948 push eax
    W8(c.esp + 0x58u, uint8_t(0x27u));  // 004A4949 mov byte ptr [esp+0x58], 0x27
    CallAt(c, R32(0x9221CCu), 0x004A4954);  // 004A494E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A4954 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004A4959 mov [esp+0x20], eax
    if (ua == ub) {  // 004A495D jnz 0x004A4963
        W32(c.esp + 0x20u, c.edi);  // 004A495F mov [esp+0x20], edi
    }
    c.esi = R32(0x921D04u);  // 004A4963 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4969 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A496F add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A4977 jnbe 0x004A4984
        Push(c, 0x4u);  // 004A4979 push 0x04
        Push(c, 0x1u);  // 004A497B push 0x01
        c.ecx = c.esi;  // 004A497D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4984);  // 004A497F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A4984 mov esi, [esi]
    c.eax = R32(c.esi);  // 004A4986 mov eax, [esi]
    c.ecx = c.esp + 0x20u;  // 004A4988 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A498C push ecx
    Push(c, c.eax);  // 004A498D push eax
    CallAt(c, R32(0x922688u), 0x004A4994);  // 004A498E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A4994 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A4997 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A499B mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A49A4);  // 004A499F call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A49A4 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A49A8 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A49B1);  // 004A49AC call 0x0011D640
    Push(c, 0x3F000000u);  // 004A49B1 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A49BB);  // 004A49B6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A49BB add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A49BE push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A49C3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A49CC);  // 004A49C7 call 0x0011EB50
    c.ebx = 0x28u;  // 004A49CC mov ebx, 0x28
    Push(c, 0x7FC11Cu);  // 004A49D1 push 0x7FC11C
    c.ecx = c.esp + 0x20u;  // 004A49D6 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A49DA mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A49E3);  // 004A49DE call 0x0011EB50
    Push(c, c.edi);  // 004A49E3 push edi
    Push(c, c.edi);  // 004A49E4 push edi
    c.edx = c.esp + 0x20u;  // 004A49E5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A49E9 push edx
    c.eax = c.esp + 0x28u;  // 004A49EA lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A49EE push eax
    W8(c.esp + 0x58u, uint8_t(0x29u));  // 004A49EF mov byte ptr [esp+0x58], 0x29
    CallAt(c, R32(0x9221CCu), 0x004A49FA);  // 004A49F4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A49FA add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004A49FF mov [esp+0x20], eax
    if (ua == ub) {  // 004A4A03 jnz 0x004A4A09
        W32(c.esp + 0x20u, c.edi);  // 004A4A05 mov [esp+0x20], edi
    }
    c.esi = R32(0x921D04u);  // 004A4A09 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4A0F mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4A15 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A4A1E jnbe 0x004A4A2B
        Push(c, 0x6u);  // 004A4A20 push 0x06
        Push(c, 0x3u);  // 004A4A22 push 0x03
        c.ecx = c.esi;  // 004A4A24 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4A2B);  // 004A4A26 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A4A2B mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004A4A2D add eax, 0x08
    c.eax = R32(c.eax);  // 004A4A30 mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004A4A32 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A4A36 push ecx
    Push(c, c.eax);  // 004A4A37 push eax
    CallAt(c, R32(0x922688u), 0x004A4A3E);  // 004A4A38 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A4A3E add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A4A41 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A4A45 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A4A4E);  // 004A4A49 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A4A4E lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A4A52 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A4A5B);  // 004A4A56 call 0x0011D640
    Push(c, 0x3F000000u);  // 004A4A5B push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A4A65);  // 004A4A60 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A4A65 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A4A68 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A4A6D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A4A76);  // 004A4A71 call 0x0011EB50
    c.ebx = 0x2Au;  // 004A4A76 mov ebx, 0x2A
    Push(c, 0x7FC104u);  // 004A4A7B push 0x7FC104
    c.ecx = c.esp + 0x20u;  // 004A4A80 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A4A84 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A4A8D);  // 004A4A88 call 0x0011EB50
    Push(c, c.edi);  // 004A4A8D push edi
    Push(c, c.edi);  // 004A4A8E push edi
    c.edx = c.esp + 0x20u;  // 004A4A8F lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A4A93 push edx
    c.eax = c.esp + 0x28u;  // 004A4A94 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A4A98 push eax
    W8(c.esp + 0x58u, uint8_t(0x2Bu));  // 004A4A99 mov byte ptr [esp+0x58], 0x2B
    CallAt(c, R32(0x9221CCu), 0x004A4AA4);  // 004A4A9E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A4AA4 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004A4AA9 mov [esp+0x20], eax
    if (ua == ub) {  // 004A4AAD jnz 0x004A4AB3
        W32(c.esp + 0x20u, c.edi);  // 004A4AAF mov [esp+0x20], edi
    }
    c.esi = R32(0x921D04u);  // 004A4AB3 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4AB9 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4ABF add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004A4AC8 jnbe 0x004A4AD5
        Push(c, 0x5u);  // 004A4ACA push 0x05
        Push(c, 0x2u);  // 004A4ACC push 0x02
        c.ecx = c.esi;  // 004A4ACE mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4AD5);  // 004A4AD0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A4AD5 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004A4AD7 add eax, 0x04
    c.eax = R32(c.eax);  // 004A4ADA mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004A4ADC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A4AE0 push ecx
    Push(c, c.eax);  // 004A4AE1 push eax
    CallAt(c, R32(0x922688u), 0x004A4AE8);  // 004A4AE2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A4AE8 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A4AEB lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A4AEF mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A4AF8);  // 004A4AF3 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A4AF8 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 004A4AFC mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A4B05);  // 004A4B00 call 0x0011D640
    Push(c, 0x3F000000u);  // 004A4B05 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A4B0F);  // 004A4B0A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A4B0F add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A4B12 push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 004A4B17 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004A4B20);  // 004A4B1B call 0x0011EB50
    c.ebx = 0x2Cu;  // 004A4B20 mov ebx, 0x2C
    Push(c, 0x7FC0ECu);  // 004A4B25 push 0x7FC0EC
    c.ecx = c.esp + 0x2Cu;  // 004A4B2A lea ecx, [esp+0x2C]
    W32(c.esp + 0x4Cu, c.ebx);  // 004A4B2E mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004A4B37);  // 004A4B32 call 0x0011EB50
    Push(c, c.edi);  // 004A4B37 push edi
    Push(c, c.edi);  // 004A4B38 push edi
    c.edx = c.esp + 0x34u;  // 004A4B39 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004A4B3D push edx
    c.eax = c.esp + 0x34u;  // 004A4B3E lea eax, [esp+0x34]
    Push(c, c.eax);  // 004A4B42 push eax
    W8(c.esp + 0x58u, uint8_t(0x2Du));  // 004A4B43 mov byte ptr [esp+0x58], 0x2D
    CallAt(c, R32(0x9221CCu), 0x004A4B4E);  // 004A4B48 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A4B4E add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x24u, c.eax);  // 004A4B53 mov [esp+0x24], eax
    if (ua == ub) {  // 004A4B57 jnz 0x004A4B5D
        W32(c.esp + 0x24u, c.edi);  // 004A4B59 mov [esp+0x24], edi
    }
    c.esi = R32(0x921D04u);  // 004A4B5D mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4B63 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4B69 add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 004A4B72 jnbe 0x004A4B7F
        Push(c, 0x7u);  // 004A4B74 push 0x07
        Push(c, 0x4u);  // 004A4B76 push 0x04
        c.ecx = c.esi;  // 004A4B78 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4B7F);  // 004A4B7A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A4B7F mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004A4B81 add eax, 0x0C
    c.eax = R32(c.eax);  // 004A4B84 mov eax, [eax]
    c.ecx = c.esp + 0x24u;  // 004A4B86 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004A4B8A push ecx
    Push(c, c.eax);  // 004A4B8B push eax
    CallAt(c, R32(0x922688u), 0x004A4B92);  // 004A4B8C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A4B92 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 004A4B95 lea ecx, [esp+0x28]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004A4B99 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004A4BA2);  // 004A4B9D call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 004A4BA2 lea ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.ebp);  // 004A4BA6 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x004A4BAF);  // 004A4BAA call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 004A4BAF mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 004A4BB3 pop edi
    c.esi = Pop(c);  // 004A4BB4 pop esi
    c.ebp = Pop(c);  // 004A4BB5 pop ebp
    W32(c.fs_base, c.ecx);  // 004A4BB6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A4BBD pop ebx
    c.esp = c.esp + 0x3Cu;  // 004A4BBE add esp, 0x3C
    return Ret(c);  // 004A4BC1 ret
}

// BroLvl_oran_Event4Hangar4 (004AD970): calls the script interface's GScr_GetEntArray ("vehicle_hanger2_stuka"), the script interface's GScr_Delete, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_FindZone ("oran_zone07"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone20a"), the script interface's GameApi_SetFloat34AndBump, Scr_GetEntArray ("hanger4_flood_spawners"), BroLvl_oran_GetFlakGuns, the script interface's GScr_GetEntArray ("trigger_event4_hanger4_moveup_0"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrSentient_SetInt_30, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Ent_Set29C, DynArray_Resize, the script interface's ScrEnt_SetHealth, the script interface's GScr_GetEntArray ("door_hanger4_0", "targetname", "hanger4_kick_0"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's Ent_Set29C, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Ent_Set29C, DynArray_Resize, the script interface's ScrEnt_SetHealth, the script interface's GScr_GetEntArray ("door_hanger4_0", "targetname", "hanger4_kick_0"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_RunOn_492360, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's Ent_Set29C, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_GetEntArray ("door_hanger4_0", "targetname", "hanger4_kick_0"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_RunOn_492360, the script interface's GScr_GetNode ("targetname", "node_event4_hanger3_moveup_8_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_oran_SpawnFourField602384D4, HashMap_Index_PROLOGUE_4641E0 ("event4_hanger4_grenade"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrIface_Alloc, AeThreadFunctor8_ent_vec_u_u_vec_u_u_u_ORAN_Ctor, the script interface's Scr_CreateThread, DynArray_Resize, Scr_WaitTill, DynArray_Resize, the script interface's ScrSentient_SetInt_30, Scr_Wait, BroLvl_oran_StartThread4742A0 ("node_event4_hanger4_moveup_0_"), Scr_Wait, BroLvl_oran_Call_474FA0 ("ORA_E04L08_BLO_ThanksButY"), Scr_WaitFrames, the script interface's GScr_GetEntArray ("trigger_event4_hanger4_moveup_1"), Scr_WaitTill, the script interface's GScr_GetEntArray ("door_hanger4_0"), BroLvl_oran_ScrEnt_GetTargetname_HashScriptString, the script interface's GScr_FindZone ("oran_zone07"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone08a"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone08b"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone08c"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_GetEntArray ("spawner_hanger4"), the script interface's GScr_GetEntArray ("door_hanger4_1", "targetname", "hanger4_kick_1"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, the script interface's GScr_GetNode ("targetname", "node_event4_hanger4_moveup_1_1"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("door_hanger4_2", "targetname", "hanger4_kick_2"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, the script interface's GScr_GetNode ("targetname", "node_event4_hanger4_moveup_1_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_event4_hanger4_moveup_1_2"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_event4_hanger4_moveup_1_3"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, a tail jump to 0x4AEC5F, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, a tail jump to 0x4AEC5F, the script interface's Ent_Set29C, the script interface's GScr_GetEntArray ("door_event7_bunker"), BroLvl_oran_RotateDoorOpen_WaitTill_490FE0, a tail jump to 0x4AECDB, the script interface's ScrIface_Alloc, a tail jump to 0x4AED08, the script interface's Scr_CreateThread, a tail jump to 0x4AED2B, the script interface's ScrIface_Alloc, a tail jump to 0x4AED53, the script interface's Scr_CreateThread, the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay, BroLvl_oran_WaitFramesLoop_4834D0, Scr_Wait, BroLvl_oran_Event6PlaneCrash, BroLvl_oran_ResetState, the script interface's GameApi_SetFloat897954, the script interface's GameApi_SetFloat897958, the script interface's GameApi_SetFloat89795C, the script interface's GameApi_SetGlobal897960, the script interface's GScr_GetEntArray ("trigger_event4_convoy_leave_hanger"), Scr_WaitTill, BroLvl_oran_Call_474FA0 ("ORA_E04L10_HAW_TheyGotA20"), Scr_Wait, the script interface's GScr_FindZone ("oran_zone07"), Scr_WaitOnObjectNoFlag, the script interface's GScr_FindZone ("oran_zone08a"), Scr_WaitOnObjectNoFlag, the script interface's GScr_FindZone ("oran_zone08b"), Scr_WaitOnObjectNoFlag, the script interface's GScr_FindZone ("oran_zone08c"), Scr_WaitOnObjectNoFlag, the script interface's GScr_FindZone ("oran_zone09"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone09"), Scr_WaitOnObject, a tail jump to 0x4AEFC1, the script interface's ScrIface_Alloc, a tail jump to 0x4AEFE9, the script interface's Scr_CreateThread, a tail jump to 0x4AF035, DynArray_Resize, the script interface's GScr_Delete, BroLvl_oran_DeleteHangarEntities, a tail jump to 0x4AF072, the script interface's ScrIface_Alloc, a tail jump to 0x4AF097, the script interface's Scr_CreateThread, Scr_Free; threads of BroScr_ThrowGrenadeAtTarget_2, BroLvl_oran_Event4HangarDoors; in an SEH frame, its script strings released
void BroLvl_oran_Event4Hangar4(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004AD970 push 0xFFFFFFFF
    Push(c, 0x34303Au);  // 004AD972 push 0x34303A
    c.eax = R32(c.fs_base);  // 004AD977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AD97D push eax
    W32(c.fs_base, c.esp);  // 004AD97E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 004AD985 sub esp, 0x58
    Push(c, c.ebx);  // 004AD988 push ebx
    Push(c, c.ebp);  // 004AD989 push ebp
    Push(c, c.esi);  // 004AD98A push esi
    Push(c, c.edi);  // 004AD98B push edi
    Push(c, 0x7FA5B8u);  // 004AD98C push 0x7FA5B8
    c.ecx = c.esp + 0x14u;  // 004AD991 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AD99A);  // 004AD995 call 0x0011EB50
    c.ebp = 0u;  // 004AD99A xor ebp, ebp
    Push(c, c.ebp);  // 004AD99C push ebp
    Push(c, c.ebp);  // 004AD99D push ebp
    Push(c, c.ebp);  // 004AD99E push ebp
    c.eax = c.esp + 0x1Cu;  // 004AD99F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004AD9A3 push 0xD786B4C
    Push(c, c.eax);  // 004AD9A8 push eax
    W32(c.esp + 0x84u, c.ebp);  // 004AD9A9 mov [esp+0x84], ebp
    CallAt(c, R32(0x9221C4u), 0x004AD9B6);  // 004AD9B0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AD9B6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004AD9B9 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004AD9BD mov esi, eax
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 004AD9BF mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004AD9CC);  // 004AD9C7 call 0x0011D640
    Push(c, c.esi);  // 004AD9CC push esi
    CallAt(c, R32(0x922214u), 0x004AD9D3);  // 004AD9CD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004AD9D3 add esp, 0x04
    if (c.eax != 0) {  // 004AD9D8 jz 0x004AD9E4
        Push(c, c.esi);  // 004AD9DA push esi
        CallAt(c, R32(0x922540u), 0x004AD9E1);  // 004AD9DB call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004AD9E1 add esp, 0x04
    }
    c.ecx = R32(0x921D04u);  // 004AD9E4 mov ecx, [0x00921D04]
    c.esi = R32(c.ecx + 0x954u);  // 004AD9EA mov esi, [ecx+0x954]
    Push(c, c.ebp);  // 004AD9F0 push ebp
    Push(c, c.esi);  // 004AD9F1 push esi
    CallAt(c, R32(0x9224A4u), 0x004AD9F8);  // 004AD9F2 call [0x009224A4]
    Push(c, c.esi);  // 004AD9F8 push esi
    CallAt(c, 0x0011E780, 0x004AD9FE);  // 004AD9F9 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004AD9FE add esp, 0x0C
    Push(c, 0x7F95B8u);  // 004ADA01 push 0x7F95B8
    c.ecx = c.esp + 0x14u;  // 004ADA06 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004ADA0F);  // 004ADA0A call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004ADA0F lea edx, [esp+0x10]
    Push(c, c.edx);  // 004ADA13 push edx
    W32(c.esp + 0x74u, 0x1u);  // 004ADA14 mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x922494u), 0x004ADA22);  // 004ADA1C call [0x00922494]
    Push(c, c.ebp);  // 004ADA22 push ebp
    Push(c, c.eax);  // 004ADA23 push eax
    CallAt(c, R32(0x9224A4u), 0x004ADA2A);  // 004ADA24 call [0x009224A4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004ADA2A or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004ADA2D add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004ADA30 lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, c.esi);  // 004ADA34 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x004ADA3D);  // 004ADA38 call 0x0011D640
    Push(c, 0x7F95A8u);  // 004ADA3D push 0x7F95A8
    c.ecx = c.esp + 0x14u;  // 004ADA42 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004ADA4B);  // 004ADA46 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004ADA4B lea eax, [esp+0x10]
    c.edi = 0x2u;  // 004ADA4F mov edi, 0x02
    Push(c, c.eax);  // 004ADA54 push eax
    W32(c.esp + 0x74u, c.edi);  // 004ADA55 mov [esp+0x74], edi
    CallAt(c, R32(0x922494u), 0x004ADA5F);  // 004ADA59 call [0x00922494]
    Push(c, c.ebp);  // 004ADA5F push ebp
    Push(c, c.eax);  // 004ADA60 push eax
    CallAt(c, R32(0x9224A4u), 0x004ADA67);  // 004ADA61 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004ADA67 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004ADA6A lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, c.esi);  // 004ADA6E mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x004ADA77);  // 004ADA72 call 0x0011D640
    W32(c.esp + 0x38u, c.ebp);  // 004ADA77 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 004ADA7B mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 004ADA7F mov [esp+0x40], ebp
    c.ebx = 0x3u;  // 004ADA83 mov ebx, 0x03
    Push(c, 0x7FCE3Cu);  // 004ADA88 push 0x7FCE3C
    c.ecx = c.esp + 0x14u;  // 004ADA8D lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.ebx);  // 004ADA91 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x004ADA9A);  // 004ADA95 call 0x0011EB50
    Push(c, c.ebp);  // 004ADA9A push ebp
    c.ecx = c.esp + 0x3Cu;  // 004ADA9B lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004ADA9F push ecx
    c.eax = 0x2D36ED4Eu;  // 004ADAA0 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004ADAA5 push eax
    c.edx = c.esp + 0x1Cu;  // 004ADAA6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004ADAAA push edx
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 004ADAAB mov byte ptr [esp+0x80], 0x04
    CallAt(c, 0x0011F5D0, 0x004ADAB8);  // 004ADAB3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004ADAB8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004ADABB lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004ADABF mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004ADAC8);  // 004ADAC3 call 0x0011D640
    CallAt(c, 0x0046AD40, 0x004ADACD);  // 004ADAC8 call 0x0046AD40
    c.ecx = R32(0x922E84u);  // 004ADACD mov ecx, [0x00922E84]
    c.eax = R32(0x921D04u);  // 004ADAD3 mov eax, [0x00921D04]
    W32(c.eax + 0x94Cu, c.ecx);  // 004ADAD8 mov [eax+0x94C], ecx
    Push(c, 0x7FCE1Cu);  // 004ADADE push 0x7FCE1C
    c.ecx = c.esp + 0x14u;  // 004ADAE3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004ADAEC);  // 004ADAE7 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004ADAEC mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004ADAF1 push eax
    Push(c, c.ecx);  // 004ADAF2 push ecx
    W32(c.esp + 0x30u, c.esp);  // 004ADAF3 mov [esp+0x30], esp
    c.esi = c.esp;  // 004ADAF7 mov esi, esp
    Push(c, c.ebp);  // 004ADAF9 push ebp
    Push(c, c.ebp);  // 004ADAFA push ebp
    Push(c, c.ebp);  // 004ADAFB push ebp
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 004ADAFC mov byte ptr [esp+0x84], 0x05
    Push(c, 0xD786B4Cu);  // 004ADB04 push 0xD786B4C
    c.edx = c.esp + 0x28u;  // 004ADB09 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004ADB0D push edx
    CallAt(c, R32(0x9221C4u), 0x004ADB14);  // 004ADB0E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004ADB14 add esp, 0x14
    W32(c.esi, c.eax);  // 004ADB17 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004ADB1E);  // 004ADB19 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004ADB1E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004ADB21 lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004ADB25 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004ADB2E);  // 004ADB29 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004ADB2E mov eax, [0x00921D04]
    W8(c.eax + 0x960u, uint8_t(0x0u));  // 004ADB33 mov byte ptr [eax+0x960], 0x00
    c.eax = R32(0x921D04u);  // 004ADB3A mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 004ADB41 jz 0x004ADB48
        c.eax = c.eax + 0x4u;  // 004ADB43 add eax, 0x04
        goto loc_004ADB4A;  // 004ADB46 jmp 0x004ADB4A
    }
    c.eax = 0u;  // 004ADB48 xor eax, eax
loc_004ADB4A:
    c.esi = R32(c.eax);  // 004ADB4A mov esi, [eax]
    Push(c, 0xCu);  // 004ADB4C push 0x0C
    CallAt(c, R32(0x922928u), 0x004ADB54);  // 004ADB4E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004ADB54 add esp, 0x04
    if (c.eax != c.ebp) {  // 004ADB59 jz 0x004ADB6D
        W32(c.eax, 0x7F5BA0u);  // 004ADB5B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4AA5F0u);  // 004ADB61 mov dword ptr [eax+0x04], 0x4AA5F0
        W32(c.eax + 0x8u, c.esi);  // 004ADB68 mov [eax+0x08], esi
        goto loc_004ADB6F;  // 004ADB6B jmp 0x004ADB6F
    }
    c.eax = 0u;  // 004ADB6D xor eax, eax
loc_004ADB6F:
    Push(c, c.ebp);  // 004ADB6F push ebp
    Push(c, c.eax);  // 004ADB70 push eax
    Push(c, c.esi);  // 004ADB71 push esi
    Push(c, c.ebp);  // 004ADB72 push ebp
    Push(c, c.ebp);  // 004ADB73 push ebp
    Push(c, c.ebp);  // 004ADB74 push ebp
    CallAt(c, R32(0x92216Cu), 0x004ADB7B);  // 004ADB75 call [0x0092216C]
    c.esi = R32(0x921D04u);  // 004ADB7B mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004ADB81 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004ADB87 add esi, 0x8C8
    c.esp = c.esp + 0x18u;  // 004ADB8D add esp, 0x18
    if (c.eax <= c.ebp) {  // 004ADB92 jnbe 0x004ADB9F
        Push(c, 0x4u);  // 004ADB94 push 0x04
        Push(c, 0x1u);  // 004ADB96 push 0x01
        c.ecx = c.esi;  // 004ADB98 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADB9F);  // 004ADB9A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004ADB9F mov esi, [esi]
    c.ecx = R32(c.esi);  // 004ADBA1 mov ecx, [esi]
    Push(c, 0x1u);  // 004ADBA3 push 0x01
    Push(c, c.ecx);  // 004ADBA5 push ecx
    CallAt(c, R32(0x922E0Cu), 0x004ADBAC);  // 004ADBA6 call [0x00922E0C]
    c.esi = R32(0x921D04u);  // 004ADBAC mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004ADBB2 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004ADBB8 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004ADBBE add esp, 0x08
    if (c.eax <= c.ebp) {  // 004ADBC3 jnbe 0x004ADBD0
        Push(c, 0x4u);  // 004ADBC5 push 0x04
        Push(c, 0x1u);  // 004ADBC7 push 0x01
        c.ecx = c.esi;  // 004ADBC9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADBD0);  // 004ADBCB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004ADBD0 mov esi, [esi]
    c.edx = R32(c.esi);  // 004ADBD2 mov edx, [esi]
    Push(c, 0x1u);  // 004ADBD4 push 0x01
    Push(c, c.edx);  // 004ADBD6 push edx
    CallAt(c, R32(0x922D14u), 0x004ADBDD);  // 004ADBD7 call [0x00922D14]
    c.esi = R32(0x921D04u);  // 004ADBDD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004ADBE3 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004ADBE9 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004ADBEF add esp, 0x08
    if (c.eax <= c.ebx) {  // 004ADBF4 jnbe 0x004ADC01
        Push(c, 0x7u);  // 004ADBF6 push 0x07
        Push(c, 0x4u);  // 004ADBF8 push 0x04
        c.ecx = c.esi;  // 004ADBFA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADC01);  // 004ADBFC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADC01 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004ADC03 add eax, 0x0C
    c.eax = R32(c.eax);  // 004ADC06 mov eax, [eax]
    Push(c, c.eax);  // 004ADC08 push eax
    CallAt(c, R32(0x922210u), 0x004ADC0F);  // 004ADC09 call [0x00922210]
    c.esi = R32(0x921D04u);  // 004ADC0F mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004ADC15 add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 004ADC1B add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esi + 0x8u);  // 004ADC20 mov eax, [esi+0x08]
    if (ua == 0) goto loc_004ADE9F;  // 004ADC23 jz 0x004ADE9F
    if (c.eax <= c.ebx) {  // 004ADC2B jnbe 0x004ADC38
        Push(c, 0x7u);  // 004ADC2D push 0x07
        Push(c, 0x4u);  // 004ADC2F push 0x04
        c.ecx = c.esi;  // 004ADC31 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADC38);  // 004ADC33 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADC38 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004ADC3A add eax, 0x0C
    c.eax = R32(c.eax);  // 004ADC3D mov eax, [eax]
    Push(c, c.ebp);  // 004ADC3F push ebp
    Push(c, c.eax);  // 004ADC40 push eax
    CallAt(c, R32(0x92255Cu), 0x004ADC47);  // 004ADC41 call [0x0092255C]
    c.esi = R32(0x921D04u);  // 004ADC47 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004ADC4D mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004ADC53 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004ADC59 add esp, 0x08
    if (c.eax <= c.ebx) {  // 004ADC5E jnbe 0x004ADC6B
        Push(c, 0x7u);  // 004ADC60 push 0x07
        Push(c, 0x4u);  // 004ADC62 push 0x04
        c.ecx = c.esi;  // 004ADC64 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADC6B);  // 004ADC66 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADC6B mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004ADC6D add eax, 0x0C
    c.eax = R32(c.eax);  // 004ADC70 mov eax, [eax]
    Push(c, 0x5u);  // 004ADC72 push 0x05
    Push(c, c.eax);  // 004ADC74 push eax
    CallAt(c, R32(0x922B94u), 0x004ADC7B);  // 004ADC75 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004ADC7B add esp, 0x08
    Push(c, 0x7FCE0Cu);  // 004ADC7E push 0x7FCE0C
    c.ecx = c.esp + 0x24u;  // 004ADC83 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004ADC8C);  // 004ADC87 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004ADC8C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004ADC91 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x6u));  // 004ADC95 mov byte ptr [esp+0x74], 0x06
    CallAt(c, 0x0011EB50, 0x004ADC9F);  // 004ADC9A call 0x0011EB50
    Push(c, 0x7FCDFCu);  // 004ADC9F push 0x7FCDFC
    c.ecx = c.esp + 0x18u;  // 004ADCA4 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 004ADCA8 mov byte ptr [esp+0x74], 0x07
    CallAt(c, 0x0011EB50, 0x004ADCB2);  // 004ADCAD call 0x0011EB50
    Push(c, 0x0u);  // 004ADCB2 push 0x00
    Push(c, 0x0u);  // 004ADCB4 push 0x00
    Push(c, 0x0u);  // 004ADCB6 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 004ADCB8 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004ADCBC push 0xD786B4C
    Push(c, c.ecx);  // 004ADCC1 push ecx
    W8(c.esp + 0x84u, uint8_t(0x8u));  // 004ADCC2 mov byte ptr [esp+0x84], 0x08
    CallAt(c, R32(0x9221C4u), 0x004ADCD0);  // 004ADCCA call [0x009221C4]
    c.ebp = R32(0x922E84u);  // 004ADCD0 mov ebp, [0x00922E84]
    Push(c, 0x0u);  // 004ADCD6 push 0x00
    Push(c, 0x0u);  // 004ADCD8 push 0x00
    c.edx = c.esp + 0x34u;  // 004ADCDA lea edx, [esp+0x34]
    c.edi = c.eax;  // 004ADCDE mov edi, eax
    Push(c, c.edx);  // 004ADCE0 push edx
    c.eax = c.esp + 0x34u;  // 004ADCE1 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004ADCE5 push eax
    CallAt(c, R32(0x9221CCu), 0x004ADCEC);  // 004ADCE6 call [0x009221CC]
    c.esi = c.eax;  // 004ADCEC mov esi, eax
    c.esp = c.esp + 0x24u;  // 004ADCEE add esp, 0x24
    if (c.esi == 0xFFFFFFFFu) {  // 004ADCF4 jnz 0x004ADCF8
        c.esi = 0u;  // 004ADCF6 xor esi, esi
    }
    c.eax = R32(0x921D04u);  // 004ADCF8 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004ADCFD mov ecx, [eax+0x8D0]
    c.eax = c.eax + 0x8C8u;  // 004ADD03 add eax, 0x8C8
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x10u, c.eax);  // 004ADD0A mov [esp+0x10], eax
    if (ua > ub) {  // 004ADD0E jbe 0x004ADD14
        c.eax = R32(c.eax);  // 004ADD10 mov eax, [eax]
        goto loc_004ADD27;  // 004ADD12 jmp 0x004ADD27
    }
    c.ecx = R32(c.esp + 0x10u);  // 004ADD14 mov ecx, [esp+0x10]
    Push(c, 0x7u);  // 004ADD18 push 0x07
    Push(c, 0x4u);  // 004ADD1A push 0x04
    CallAt(c, 0x00015A90, 0x004ADD21);  // 004ADD1C call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 004ADD21 mov ecx, [esp+0x10]
    c.eax = R32(c.ecx);  // 004ADD25 mov eax, [ecx]
loc_004ADD27:
    c.edx = R32(0x922EB4u);  // 004ADD27 mov edx, [0x00922EB4]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004ADD2D movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.edx);  // 004ADD35 push edx
    Push(c, c.ecx);  // 004ADD36 push ecx
    c.ecx = c.esp;  // 004ADD37 mov ecx, esp
    Push(c, c.ecx);  // 004ADD39 push ecx
    c.eax = c.eax + 0xCu;  // 004ADD3A add eax, 0x0C
    c.eax = R32(c.eax);  // 004ADD3D mov eax, [eax]
    W32(c.ecx, c.xmm[0].u[0]);  // 004ADD3F movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004ADD43 movss xmm0, dword ptr [0x0083EB68]
    c.ecx = c.esp;  // 004ADD4B mov ecx, esp
    Push(c, c.ecx);  // 004ADD4D push ecx
    W32(c.ecx, c.edi);  // 004ADD4E mov [ecx], edi
    c.ecx = c.esp;  // 004ADD50 mov ecx, esp
    Push(c, c.ecx);  // 004ADD52 push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 004ADD53 movss [ecx], xmm0
    c.ecx = c.esp;  // 004ADD57 mov ecx, esp
    Push(c, c.esi);  // 004ADD59 push esi
    W32(c.ecx, c.ebp);  // 004ADD5A mov [ecx], ebp
    Push(c, c.ecx);  // 004ADD5C push ecx
    c.ecx = c.esp;  // 004ADD5D mov ecx, esp
    W32(c.ecx, c.eax);  // 004ADD5F mov [ecx], eax
    CallAt(c, 0x004906C0, 0x004ADD66);  // 004ADD61 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 004ADD66 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 004ADD69 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 004ADD6D mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x004ADD77);  // 004ADD72 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004ADD77 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 004ADD7B mov byte ptr [esp+0x70], 0x06
    CallAt(c, 0x0011D640, 0x004ADD85);  // 004ADD80 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004ADD85 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004ADD89 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004ADD92);  // 004ADD8D call 0x0011D640
    c.eax = R32(0x921D04u);  // 004ADD92 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004ADD99 jz 0x004ADDA0
        c.eax = c.eax + 0x4u;  // 004ADD9B add eax, 0x04
        goto loc_004ADDA2;  // 004ADD9E jmp 0x004ADDA2
    }
    c.eax = 0u;  // 004ADDA0 xor eax, eax
loc_004ADDA2:
    c.esi = R32(c.eax);  // 004ADDA2 mov esi, [eax]
    Push(c, 0xCu);  // 004ADDA4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004ADDAC);  // 004ADDA6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004ADDAC add esp, 0x04
    if (c.eax != 0) {  // 004ADDB1 jz 0x004ADDC5
        W32(c.eax, 0x7F5BA0u);  // 004ADDB3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46D9D0u);  // 004ADDB9 mov dword ptr [eax+0x04], 0x46D9D0
        W32(c.eax + 0x8u, c.esi);  // 004ADDC0 mov [eax+0x08], esi
        goto loc_004ADDC7;  // 004ADDC3 jmp 0x004ADDC7
    }
    c.eax = 0u;  // 004ADDC5 xor eax, eax
loc_004ADDC7:
    Push(c, 0x0u);  // 004ADDC7 push 0x00
    Push(c, c.eax);  // 004ADDC9 push eax
    Push(c, c.esi);  // 004ADDCA push esi
    Push(c, 0x0u);  // 004ADDCB push 0x00
    Push(c, 0x0u);  // 004ADDCD push 0x00
    Push(c, 0x0u);  // 004ADDCF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004ADDD7);  // 004ADDD1 call [0x0092216C]
    c.esi = R32(0x921D04u);  // 004ADDD7 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004ADDDD mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004ADDE3 add esi, 0x8C8
    c.esp = c.esp + 0x18u;  // 004ADDE9 add esp, 0x18
    if (c.eax <= c.ebx) {  // 004ADDEE jnbe 0x004ADDFB
        Push(c, 0x7u);  // 004ADDF0 push 0x07
        Push(c, 0x4u);  // 004ADDF2 push 0x04
        c.ecx = c.esi;  // 004ADDF4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADDFB);  // 004ADDF6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADDFB mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004ADDFD add eax, 0x0C
    c.eax = R32(c.eax);  // 004ADE00 mov eax, [eax]
    Push(c, 0x1u);  // 004ADE02 push 0x01
    Push(c, c.eax);  // 004ADE04 push eax
    CallAt(c, R32(0x92255Cu), 0x004ADE0B);  // 004ADE05 call [0x0092255C]
    c.xmm[0] = X86Xmm{};  // 004ADE0B xorps xmm0, xmm0
    c.esi = R32(0x921D04u);  // 004ADE0E mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004ADE14 add esi, 0x8C8
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004ADE1A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004ADE20 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004ADE26 movss [esp+0x3C], xmm0
    c.eax = R32(c.esi + 0x8u);  // 004ADE2C mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 004ADE2F add esp, 0x08
    if (c.eax <= 0x2u) {  // 004ADE35 jnbe 0x004ADE41
        Push(c, 0x6u);  // 004ADE37 push 0x06
        Push(c, c.ebx);  // 004ADE39 push ebx
        c.ecx = c.esi;  // 004ADE3A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADE41);  // 004ADE3C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADE41 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004ADE43 add eax, 0x08
    c.eax = R32(c.eax);  // 004ADE46 mov eax, [eax]
    Push(c, c.eax);  // 004ADE48 push eax
    CallAt(c, R32(0x922B90u), 0x004ADE4F);  // 004ADE49 call [0x00922B90]
    c.esi = R32(0x921D04u);  // 004ADE4F mov esi, [0x00921D04]
    c.eax = c.eax + 0x64u;  // 004ADE55 add eax, 0x64
    c.esi = c.esi + 0x8C8u;  // 004ADE58 add esi, 0x8C8
    W32(c.esp + 0x24u, c.eax);  // 004ADE5E mov [esp+0x24], eax
    c.eax = R32(c.esi + 0x8u);  // 004ADE62 mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 004ADE65 add esp, 0x04
    if (c.eax <= c.ebx) {  // 004ADE6A jnbe 0x004ADE77
        Push(c, 0x7u);  // 004ADE6C push 0x07
        Push(c, 0x4u);  // 004ADE6E push 0x04
        c.ecx = c.esi;  // 004ADE70 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADE77);  // 004ADE72 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADE77 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004ADE79 add eax, 0x0C
loc_004ADE7C:
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004ADE7C fild [esp+0x20]
    c.eax = R32(c.eax);  // 004ADE80 mov eax, [eax]
    c.ecx = c.esp + 0x2Cu;  // 004ADE82 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004ADE86 push ecx
    FstpF(c, c.esp + 0x24u);  // 004ADE87 fstp [esp+0x24]
    c.edx = R32(c.esp + 0x24u);  // 004ADE8B mov edx, [esp+0x24]
    Push(c, c.edx);  // 004ADE8F push edx
    Push(c, c.eax);  // 004ADE90 push eax
    CallAt(c, R32(0x922558u), 0x004ADE97);  // 004ADE91 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 004ADE97 add esp, 0x0C
    goto loc_004AE282;  // 004ADE9A jmp 0x004AE282
loc_004ADE9F:
    if (c.eax <= c.edi) {  // 004ADEA1 jnbe 0x004ADEAD
        Push(c, 0x6u);  // 004ADEA3 push 0x06
        Push(c, c.ebx);  // 004ADEA5 push ebx
        c.ecx = c.esi;  // 004ADEA6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADEAD);  // 004ADEA8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADEAD mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004ADEAF add eax, 0x08
    c.eax = R32(c.eax);  // 004ADEB2 mov eax, [eax]
    Push(c, c.eax);  // 004ADEB4 push eax
    CallAt(c, R32(0x922210u), 0x004ADEBB);  // 004ADEB5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004ADEBB add esp, 0x04
    if (c.eax == 0) goto loc_004AE102;  // 004ADEC0 jz 0x004AE102
    c.esi = R32(0x921D04u);  // 004ADEC6 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004ADECC mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004ADED2 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004ADEDA jnbe 0x004ADEE6
        Push(c, 0x6u);  // 004ADEDC push 0x06
        Push(c, c.ebx);  // 004ADEDE push ebx
        c.ecx = c.esi;  // 004ADEDF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADEE6);  // 004ADEE1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADEE6 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004ADEE8 add eax, 0x08
    c.eax = R32(c.eax);  // 004ADEEB mov eax, [eax]
    Push(c, c.ebp);  // 004ADEED push ebp
    Push(c, c.eax);  // 004ADEEE push eax
    CallAt(c, R32(0x92255Cu), 0x004ADEF5);  // 004ADEEF call [0x0092255C]
    c.esi = R32(0x921D04u);  // 004ADEF5 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004ADEFB mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004ADF01 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004ADF07 add esp, 0x08
    if (c.eax <= c.edi) {  // 004ADF0C jnbe 0x004ADF18
        Push(c, 0x6u);  // 004ADF0E push 0x06
        Push(c, c.ebx);  // 004ADF10 push ebx
        c.ecx = c.esi;  // 004ADF11 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ADF18);  // 004ADF13 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ADF18 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004ADF1A add eax, 0x08
    c.eax = R32(c.eax);  // 004ADF1D mov eax, [eax]
    Push(c, 0x5u);  // 004ADF1F push 0x05
    Push(c, c.eax);  // 004ADF21 push eax
    CallAt(c, R32(0x922B94u), 0x004ADF28);  // 004ADF22 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004ADF28 add esp, 0x08
    Push(c, 0x7FCE0Cu);  // 004ADF2B push 0x7FCE0C
    c.ecx = c.esp + 0x18u;  // 004ADF30 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004ADF39);  // 004ADF34 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004ADF39 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004ADF3E lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 004ADF42 mov byte ptr [esp+0x74], 0x09
    CallAt(c, 0x0011EB50, 0x004ADF4C);  // 004ADF47 call 0x0011EB50
    Push(c, 0x7FCDFCu);  // 004ADF4C push 0x7FCDFC
    c.ecx = c.esp + 0x24u;  // 004ADF51 lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 004ADF55 mov byte ptr [esp+0x74], 0x0A
    CallAt(c, 0x0011EB50, 0x004ADF5F);  // 004ADF5A call 0x0011EB50
    Push(c, c.ecx);  // 004ADF5F push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004ADF60 mov [esp+0x2C], esp
    c.esi = c.esp;  // 004ADF64 mov esi, esp
    Push(c, c.ebp);  // 004ADF66 push ebp
    Push(c, c.ebp);  // 004ADF67 push ebp
    Push(c, c.ebp);  // 004ADF68 push ebp
    c.ecx = c.esp + 0x24u;  // 004ADF69 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004ADF6D push 0xD786B4C
    Push(c, c.ecx);  // 004ADF72 push ecx
    W8(c.esp + 0x88u, uint8_t(0xBu));  // 004ADF73 mov byte ptr [esp+0x88], 0x0B
    CallAt(c, R32(0x9221C4u), 0x004ADF81);  // 004ADF7B call [0x009221C4]
    c.esp = c.esp + 0x10u;  // 004ADF81 add esp, 0x10
    W32(c.esi, c.eax);  // 004ADF84 mov [esi], eax
    c.edx = R32(0x922E84u);  // 004ADF86 mov edx, [0x00922E84]
    c.eax = c.esp;  // 004ADF8C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004ADF8E mov [esp+0x30], esp
    Push(c, c.ebp);  // 004ADF92 push ebp
    W32(c.eax, c.edx);  // 004ADF93 mov [eax], edx
    Push(c, c.ebp);  // 004ADF95 push ebp
    c.eax = c.esp + 0x28u;  // 004ADF96 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004ADF9A push eax
    c.ecx = c.esp + 0x34u;  // 004ADF9B lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004ADF9F push ecx
    CallAt(c, R32(0x9221CCu), 0x004ADFA6);  // 004ADFA0 call [0x009221CC]
    c.edi = R32(0x921D04u);  // 004ADFA6 mov edi, [0x00921D04]
    c.esi = c.eax;  // 004ADFAC mov esi, eax
    c.eax = R32(c.edi + 0x8D0u);  // 004ADFAE mov eax, [edi+0x8D0]
    c.esp = c.esp + 0x10u;  // 004ADFB4 add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 004ADFB7 cmp esi, 0xFFFFFFFF
    if (zf) c.esi = c.ebp;  // 004ADFBA cmovz esi, ebp
    c.edi = c.edi + 0x8C8u;  // 004ADFBD add edi, 0x8C8
    if (c.eax <= 0x2u) {  // 004ADFC6 jnbe 0x004ADFD2
        Push(c, 0x6u);  // 004ADFC8 push 0x06
        Push(c, c.ebx);  // 004ADFCA push ebx
        c.ecx = c.edi;  // 004ADFCB mov ecx, edi
        CallAt(c, 0x00015A90, 0x004ADFD2);  // 004ADFCD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004ADFD2 mov eax, [edi]
    c.edx = R32(c.eax + 0x8u);  // 004ADFD4 mov edx, [eax+0x08]
    Push(c, c.esi);  // 004ADFD7 push esi
    Push(c, c.ecx);  // 004ADFD8 push ecx
    c.eax = c.eax + 0x8u;  // 004ADFD9 add eax, 0x08
    c.ecx = c.esp;  // 004ADFDC mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004ADFDE mov [esp+0x38], esp
    W32(c.ecx, c.edx);  // 004ADFE2 mov [ecx], edx
    CallAt(c, 0x00492360, 0x004ADFE9);  // 004ADFE4 call 0x00492360
    c.esp = c.esp + 0x10u;  // 004ADFE9 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 004ADFEC lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 004ADFF0 mov byte ptr [esp+0x70], 0x0A
    CallAt(c, 0x0011D640, 0x004ADFFA);  // 004ADFF5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004ADFFA lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 004ADFFE mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D640, 0x004AE008);  // 004AE003 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AE008 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE00C mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE015);  // 004AE010 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004AE015 mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 004AE01C jz 0x004AE023
        c.eax = c.eax + 0x4u;  // 004AE01E add eax, 0x04
        goto loc_004AE025;  // 004AE021 jmp 0x004AE025
    }
    c.eax = 0u;  // 004AE023 xor eax, eax
loc_004AE025:
    c.esi = R32(c.eax);  // 004AE025 mov esi, [eax]
    Push(c, 0xCu);  // 004AE027 push 0x0C
    CallAt(c, R32(0x922928u), 0x004AE02F);  // 004AE029 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AE02F add esp, 0x04
    if (c.eax != c.ebp) {  // 004AE034 jz 0x004AE048
        W32(c.eax, 0x7F5BA0u);  // 004AE036 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46D9D0u);  // 004AE03C mov dword ptr [eax+0x04], 0x46D9D0
        W32(c.eax + 0x8u, c.esi);  // 004AE043 mov [eax+0x08], esi
        goto loc_004AE04A;  // 004AE046 jmp 0x004AE04A
    }
    c.eax = 0u;  // 004AE048 xor eax, eax
loc_004AE04A:
    Push(c, c.ebp);  // 004AE04A push ebp
    Push(c, c.eax);  // 004AE04B push eax
    Push(c, c.esi);  // 004AE04C push esi
    Push(c, c.ebp);  // 004AE04D push ebp
    Push(c, c.ebp);  // 004AE04E push ebp
    Push(c, c.ebp);  // 004AE04F push ebp
    CallAt(c, R32(0x92216Cu), 0x004AE056);  // 004AE050 call [0x0092216C]
    c.esi = R32(0x921D04u);  // 004AE056 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AE05C mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AE062 add esi, 0x8C8
    c.edi = 0x2u;  // 004AE068 mov edi, 0x02
    c.esp = c.esp + 0x18u;  // 004AE06D add esp, 0x18
    if (c.eax <= c.edi) {  // 004AE072 jnbe 0x004AE07E
        Push(c, 0x6u);  // 004AE074 push 0x06
        Push(c, c.ebx);  // 004AE076 push ebx
        c.ecx = c.esi;  // 004AE077 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AE07E);  // 004AE079 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AE07E mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004AE080 add eax, 0x08
    c.eax = R32(c.eax);  // 004AE083 mov eax, [eax]
    Push(c, 0x1u);  // 004AE085 push 0x01
    Push(c, c.eax);  // 004AE087 push eax
    CallAt(c, R32(0x92255Cu), 0x004AE08E);  // 004AE088 call [0x0092255C]
    c.xmm[0] = X86Xmm{};  // 004AE08E xorps xmm0, xmm0
    c.esi = R32(0x921D04u);  // 004AE091 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004AE097 add esi, 0x8C8
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004AE09D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004AE0A3 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004AE0A9 movss [esp+0x3C], xmm0
    c.eax = R32(c.esi + 0x8u);  // 004AE0AF mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 004AE0B2 add esp, 0x08
    if (c.eax <= c.edi) {  // 004AE0B7 jnbe 0x004AE0C3
        Push(c, 0x6u);  // 004AE0B9 push 0x06
        Push(c, c.ebx);  // 004AE0BB push ebx
        c.ecx = c.esi;  // 004AE0BC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AE0C3);  // 004AE0BE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AE0C3 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004AE0C5 add eax, 0x08
    c.eax = R32(c.eax);  // 004AE0C8 mov eax, [eax]
    Push(c, c.eax);  // 004AE0CA push eax
    CallAt(c, R32(0x922B90u), 0x004AE0D1);  // 004AE0CB call [0x00922B90]
    c.esi = R32(0x921D04u);  // 004AE0D1 mov esi, [0x00921D04]
    c.eax = c.eax + 0x64u;  // 004AE0D7 add eax, 0x64
    c.esi = c.esi + 0x8C8u;  // 004AE0DA add esi, 0x8C8
    W32(c.esp + 0x24u, c.eax);  // 004AE0E0 mov [esp+0x24], eax
    c.eax = R32(c.esi + 0x8u);  // 004AE0E4 mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 004AE0E7 add esp, 0x04
    if (c.eax <= c.edi) {  // 004AE0EC jnbe 0x004AE0F8
        Push(c, 0x6u);  // 004AE0EE push 0x06
        Push(c, c.ebx);  // 004AE0F0 push ebx
        c.ecx = c.esi;  // 004AE0F1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AE0F8);  // 004AE0F3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AE0F8 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004AE0FA add eax, 0x08
    goto loc_004ADE7C;  // 004AE0FD jmp 0x004ADE7C
loc_004AE102:
    Push(c, 0x7FCE0Cu);  // 004AE102 push 0x7FCE0C
    c.ecx = c.esp + 0x18u;  // 004AE107 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004AE110);  // 004AE10B call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004AE110 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004AE115 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0xCu));  // 004AE119 mov byte ptr [esp+0x74], 0x0C
    CallAt(c, 0x0011EB50, 0x004AE123);  // 004AE11E call 0x0011EB50
    Push(c, 0x7FCDFCu);  // 004AE123 push 0x7FCDFC
    c.ecx = c.esp + 0x24u;  // 004AE128 lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t(0xDu));  // 004AE12C mov byte ptr [esp+0x74], 0x0D
    CallAt(c, 0x0011EB50, 0x004AE136);  // 004AE131 call 0x0011EB50
    Push(c, c.ecx);  // 004AE136 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004AE137 mov [esp+0x2C], esp
    c.esi = c.esp;  // 004AE13B mov esi, esp
    Push(c, c.ebp);  // 004AE13D push ebp
    Push(c, c.ebp);  // 004AE13E push ebp
    Push(c, c.ebp);  // 004AE13F push ebp
    c.eax = c.esp + 0x24u;  // 004AE140 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AE144 push 0xD786B4C
    Push(c, c.eax);  // 004AE149 push eax
    W8(c.esp + 0x88u, uint8_t(0xEu));  // 004AE14A mov byte ptr [esp+0x88], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004AE158);  // 004AE152 call [0x009221C4]
    c.esp = c.esp + 0x10u;  // 004AE158 add esp, 0x10
    W32(c.esi, c.eax);  // 004AE15B mov [esi], eax
    c.ecx = R32(0x922E84u);  // 004AE15D mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004AE163 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004AE165 mov [esp+0x30], esp
    Push(c, c.ebp);  // 004AE169 push ebp
    Push(c, c.ebp);  // 004AE16A push ebp
    c.edx = c.esp + 0x28u;  // 004AE16B lea edx, [esp+0x28]
    W32(c.eax, c.ecx);  // 004AE16F mov [eax], ecx
    Push(c, c.edx);  // 004AE171 push edx
    c.eax = c.esp + 0x34u;  // 004AE172 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004AE176 push eax
    CallAt(c, R32(0x9221CCu), 0x004AE17D);  // 004AE177 call [0x009221CC]
    c.edi = R32(0x921D04u);  // 004AE17D mov edi, [0x00921D04]
    c.esi = c.eax;  // 004AE183 mov esi, eax
    c.eax = R32(c.edi + 0x8D0u);  // 004AE185 mov eax, [edi+0x8D0]
    c.esp = c.esp + 0x10u;  // 004AE18B add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 004AE18E cmp esi, 0xFFFFFFFF
    if (zf) c.esi = c.ebp;  // 004AE191 cmovz esi, ebp
    c.edi = c.edi + 0x8C8u;  // 004AE194 add edi, 0x8C8
    if (c.eax <= c.ebp) {  // 004AE19C jnbe 0x004AE1A9
        Push(c, 0x4u);  // 004AE19E push 0x04
        Push(c, 0x1u);  // 004AE1A0 push 0x01
        c.ecx = c.edi;  // 004AE1A2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004AE1A9);  // 004AE1A4 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 004AE1A9 mov ecx, [edi]
    Push(c, c.esi);  // 004AE1AB push esi
    Push(c, c.ecx);  // 004AE1AC push ecx
    c.ecx = R32(c.ecx);  // 004AE1AD mov ecx, [ecx]
    c.eax = c.esp;  // 004AE1AF mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004AE1B1 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 004AE1B5 mov [eax], ecx
    CallAt(c, 0x00492360, 0x004AE1BC);  // 004AE1B7 call 0x00492360
    c.esp = c.esp + 0x10u;  // 004AE1BC add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 004AE1BF lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 004AE1C3 mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D640, 0x004AE1CD);  // 004AE1C8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004AE1CD lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0xCu));  // 004AE1D1 mov byte ptr [esp+0x70], 0x0C
    CallAt(c, 0x0011D640, 0x004AE1DB);  // 004AE1D6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AE1DB lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE1DF mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE1E8);  // 004AE1E3 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AE1E8 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AE1ED lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004AE1F6);  // 004AE1F1 call 0x0011EB50
    Push(c, 0x7FCDDCu);  // 004AE1F6 push 0x7FCDDC
    c.ecx = c.esp + 0x1Cu;  // 004AE1FB lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0xFu));  // 004AE1FF mov byte ptr [esp+0x74], 0x0F
    CallAt(c, 0x0011EB50, 0x004AE209);  // 004AE204 call 0x0011EB50
    Push(c, c.ebp);  // 004AE209 push ebp
    Push(c, c.ebp);  // 004AE20A push ebp
    c.edx = c.esp + 0x1Cu;  // 004AE20B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004AE20F push edx
    c.eax = c.esp + 0x24u;  // 004AE210 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004AE214 push eax
    W8(c.esp + 0x80u, uint8_t(0x10u));  // 004AE215 mov byte ptr [esp+0x80], 0x10
    CallAt(c, R32(0x9221CCu), 0x004AE223);  // 004AE21D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AE223 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004AE229 mov [esp+0x20], eax
    if (ua == ub) {  // 004AE22D jnz 0x004AE233
        W32(c.esp + 0x20u, c.ebp);  // 004AE22F mov [esp+0x20], ebp
    }
    c.esi = R32(0x921D04u);  // 004AE233 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AE239 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AE23F add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004AE247 jnbe 0x004AE254
        Push(c, 0x4u);  // 004AE249 push 0x04
        Push(c, 0x1u);  // 004AE24B push 0x01
        c.ecx = c.esi;  // 004AE24D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AE254);  // 004AE24F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AE254 mov esi, [esi]
    c.esi = R32(c.esi);  // 004AE256 mov esi, [esi]
    c.ecx = c.esp + 0x20u;  // 004AE258 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AE25C push ecx
    Push(c, c.esi);  // 004AE25D push esi
    CallAt(c, R32(0x922688u), 0x004AE264);  // 004AE25E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AE264 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004AE267 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0xFu));  // 004AE26B mov byte ptr [esp+0x70], 0x0F
    CallAt(c, 0x0011D640, 0x004AE275);  // 004AE270 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AE275 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE279 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE282);  // 004AE27D call 0x0011D640
loc_004AE282:
    Push(c, c.ecx);  // 004AE282 push ecx
    c.eax = c.esp;  // 004AE283 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AE285 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 004AE289 mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x004AE291);  // 004AE28C call 0x004753A0
    c.esp = c.esp + 0x4u;  // 004AE291 add esp, 0x04
    Push(c, 0x7FCDC4u);  // 004AE294 push 0x7FCDC4
    c.ecx = c.esp + 0x24u;  // 004AE299 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AE2A2);  // 004AE29D call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB60u));  // 004AE2A2 movss xmm0, dword ptr [0x0083EB60]
    c.ecx = R32(0x921D04u);  // 004AE2AA mov ecx, [0x00921D04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004AE2B0 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 004AE2B6 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004AE2BE movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FCDC0u));  // 004AE2C4 movss xmm0, dword ptr [0x007FCDC0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004AE2CC movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7FCDBCu));  // 004AE2D2 movss xmm0, dword ptr [0x007FCDBC]
    c.edx = c.esp + 0x18u;  // 004AE2DA lea edx, [esp+0x18]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004AE2DE movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83F01Cu));  // 004AE2E4 movss xmm0, dword ptr [0x0083F01C]
    c.ebp = 0xFD8355A5u;  // 004AE2EC mov ebp, 0xFD8355A5
    Push(c, c.edx);  // 004AE2F1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004AE2F2 add ecx, 0x19C
    W8(c.esp + 0x74u, uint8_t(0x11u));  // 004AE2F8 mov byte ptr [esp+0x74], 0x11
    W32(c.esp + 0x14u, 0x3798B4u);  // 004AE2FD mov dword ptr [esp+0x14], 0x3798B4
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004AE305 movss [esp+0x50], xmm0
    W32(c.esp + 0x18u, c.ebp);  // 004AE30B mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, 0x18F3A8CEu);  // 004AE30F mov dword ptr [esp+0x1C], 0x18F3A8CE
    CallAt(c, 0x004641E0, 0x004AE31C);  // 004AE317 call 0x004641E0
    c.esi = c.eax;  // 004AE31C mov esi, eax
    c.eax = c.esp + 0x14u;  // 004AE31E lea eax, [esp+0x14]
    Push(c, c.eax);  // 004AE322 push eax
    c.ecx = c.esp + 0x1Cu;  // 004AE323 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004AE327 push ecx
    c.ecx = c.esi;  // 004AE328 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004AE32F);  // 004AE32A call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 004AE32F mov eax, [esi+0x08]
    c.edi = R32(c.esp + 0x18u);  // 004AE332 mov edi, [esp+0x18]
    if (c.edi == c.eax) {  // 004AE338 jnz 0x004AE359
        c.edx = c.esp + 0x18u;  // 004AE33A lea edx, [esp+0x18]
        Push(c, c.edx);  // 004AE33E push edx
        c.eax = c.esp + 0x30u;  // 004AE33F lea eax, [esp+0x30]
        Push(c, c.eax);  // 004AE343 push eax
        c.ecx = c.esi;  // 004AE344 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004AE346 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, 0x0u);  // 004AE34A mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x004AE357);  // 004AE352 call 0x004608A0
        c.edi = R32(c.eax);  // 004AE357 mov edi, [eax]
    }
    LoadSS(c, 0, R32(0x83EAF4u));  // 004AE359 movss xmm0, dword ptr [0x0083EAF4]
    Push(c, 0x0u);  // 004AE361 push 0x00
    Push(c, 0x0u);  // 004AE363 push 0x00
    Push(c, 0x0u);  // 004AE365 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 004AE367 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004AE36B push 0xD786B4C
    Push(c, c.ecx);  // 004AE370 push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004AE371 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9221C4u), 0x004AE37D);  // 004AE377 call [0x009221C4]
    Push(c, c.eax);  // 004AE37D push eax
    c.edx = c.esp + 0x74u;  // 004AE37E lea edx, [esp+0x74]
    Push(c, c.edx);  // 004AE382 push edx
    CallAt(c, R32(0x922B20u), 0x004AE389);  // 004AE383 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004AE389 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004AE38B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004AE38E mov eax, [eax+0x08]
    c.esi = R32(0x921D04u);  // 004AE391 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004AE397 add esi, 0x8C8
    W32(c.esp + 0x74u, c.eax);  // 004AE39D mov [esp+0x74], eax
    c.eax = R32(c.esi + 0x8u);  // 004AE3A1 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 004AE3A4 add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0x50u, c.ecx);  // 004AE3A9 mov [esp+0x50], ecx
    W32(c.esp + 0x54u, c.edx);  // 004AE3AD mov [esp+0x54], edx
    if (int32_t(ua) == 0) {  // 004AE3B1 jnbe 0x004AE3BE
        Push(c, 0x4u);  // 004AE3B3 push 0x04
        Push(c, 0x1u);  // 004AE3B5 push 0x01
        c.ecx = c.esi;  // 004AE3B7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AE3BE);  // 004AE3B9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AE3BE mov esi, [esi]
    c.esi = R32(c.esi);  // 004AE3C0 mov esi, [esi]
    Push(c, 0x38u);  // 004AE3C2 push 0x38
    W32(c.esp + 0x18u, c.esi);  // 004AE3C4 mov [esp+0x18], esi
    c.edi = c.edi + 0xCu;  // 004AE3C8 add edi, 0x0C
    CallAt(c, R32(0x922928u), 0x004AE3D1);  // 004AE3CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AE3D1 add esp, 0x04
    if (c.eax != 0) {  // 004AE3D6 jz 0x004AE40A
        c.ecx = c.esp + 0x10u;  // 004AE3D8 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004AE3DC push ecx
        c.edx = c.esp + 0x28u;  // 004AE3DD lea edx, [esp+0x28]
        Push(c, c.edx);  // 004AE3E1 push edx
        c.ecx = c.esp + 0x30u;  // 004AE3E2 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004AE3E6 push ecx
        c.edx = c.esp + 0x50u;  // 004AE3E7 lea edx, [esp+0x50]
        Push(c, c.edx);  // 004AE3EB push edx
        Push(c, c.edi);  // 004AE3EC push edi
        c.ecx = c.esp + 0x2Cu;  // 004AE3ED lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 004AE3F1 push ecx
        c.edx = c.esp + 0x68u;  // 004AE3F2 lea edx, [esp+0x68]
        Push(c, c.edx);  // 004AE3F6 push edx
        c.ecx = c.esp + 0x30u;  // 004AE3F7 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004AE3FB push ecx
        Push(c, 0x125290u);  // 004AE3FC push 0x125290
        c.ecx = c.eax;  // 004AE401 mov ecx, eax
        CallAt(c, 0x004B01F0, 0x004AE408);  // 004AE403 call 0x004B01F0
        goto loc_004AE40C;  // 004AE408 jmp 0x004AE40C
    }
    c.eax = 0u;  // 004AE40A xor eax, eax
loc_004AE40C:
    Push(c, 0x0u);  // 004AE40C push 0x00
    Push(c, c.eax);  // 004AE40E push eax
    Push(c, c.esi);  // 004AE40F push esi
    Push(c, 0x0u);  // 004AE410 push 0x00
    Push(c, 0x0u);  // 004AE412 push 0x00
    Push(c, 0x0u);  // 004AE414 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AE41C);  // 004AE416 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004AE41C add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004AE41F lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE423 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE42C);  // 004AE427 call 0x0011D640
    c.esi = R32(0x921D04u);  // 004AE42C mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AE432 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AE438 add esi, 0x8C8
    ua = c.eax;
    c.edi = 0x3D8CF578u;  // 004AE440 mov edi, 0x3D8CF578
    if (int32_t(ua) == 0) {  // 004AE445 jnbe 0x004AE452
        Push(c, 0x4u);  // 004AE447 push 0x04
        Push(c, 0x1u);  // 004AE449 push 0x01
        c.ecx = c.esi;  // 004AE44B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AE452);  // 004AE44D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AE452 mov esi, [esi]
    c.edx = R32(c.esi);  // 004AE454 mov edx, [esi]
    Push(c, c.edi);  // 004AE456 push edi
    Push(c, c.ecx);  // 004AE457 push ecx
    c.eax = c.esp;  // 004AE458 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004AE45A mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004AE45E mov [eax], edx
    CallAt(c, 0x0011E570, 0x004AE465);  // 004AE460 call 0x0011E570
    c.esi = R32(0x921D04u);  // 004AE465 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AE46B mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AE471 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004AE477 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004AE47C jnbe 0x004AE489
        Push(c, 0x4u);  // 004AE47E push 0x04
        Push(c, 0x1u);  // 004AE480 push 0x01
        c.ecx = c.esi;  // 004AE482 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AE489);  // 004AE484 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AE489 mov esi, [esi]
    c.eax = R32(c.esi);  // 004AE48B mov eax, [esi]
    Push(c, 0x0u);  // 004AE48D push 0x00
    Push(c, c.eax);  // 004AE48F push eax
    CallAt(c, R32(0x922E0Cu), 0x004AE496);  // 004AE490 call [0x00922E0C]
    Push(c, 0x3F800000u);  // 004AE496 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004AE4A0);  // 004AE49B call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EB24u));  // 004AE4A0 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x8u;  // 004AE4A8 add esp, 0x08
    W32(c.esp + 0x2Cu, c.esp);  // 004AE4AB mov [esp+0x2C], esp
    c.eax = c.esp;  // 004AE4AF mov eax, esp
    Push(c, c.ecx);  // 004AE4B1 push ecx
    c.ecx = c.esp;  // 004AE4B2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004AE4B4 mov [esp+0x30], esp
    Push(c, 0x7FCD9Cu);  // 004AE4B8 push 0x7FCD9C
    W32(c.eax, c.xmm[0].u[0]);  // 004AE4BD movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004AE4C6);  // 004AE4C1 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004AE4CB);  // 004AE4C6 call 0x0047D7A0
    Push(c, 0x40C00000u);  // 004AE4CB push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x004AE4D5);  // 004AE4D0 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004AE4D5 add esp, 0x08
    c.ecx = c.esp;  // 004AE4D8 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AE4DA mov [esp+0x2C], esp
    Push(c, 0x7FCD80u);  // 004AE4DE push 0x7FCD80
    CallAt(c, 0x0011EB50, 0x004AE4E8);  // 004AE4E3 call 0x0011EB50
    Push(c, c.ecx);  // 004AE4E8 push ecx
    c.ecx = R32(0x921D04u);  // 004AE4E9 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 004AE4EF mov edx, [ecx+0x850]
    c.eax = c.esp;  // 004AE4F5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004AE4F7 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004AE4FB mov [eax], edx
    CallAt(c, 0x00474FA0, 0x004AE502);  // 004AE4FD call 0x00474FA0
    c.eax = R32(0x921D04u);  // 004AE502 mov eax, [0x00921D04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x960u)));  // 004AE507 mov cl, byte ptr [eax+0x960]
    c.esp = c.esp + 0x8u;  // 004AE50D add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_004AE52E;  // 004AE512 jnz 0x004AE52E
loc_004AE514:
    Push(c, 0x0u);  // 004AE514 push 0x00
    CallAt(c, 0x0011E540, 0x004AE51B);  // 004AE516 call 0x0011E540
    c.ecx = R32(0x921D04u);  // 004AE51B mov ecx, [0x00921D04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x960u)));  // 004AE521 mov al, byte ptr [ecx+0x960]
    c.esp = c.esp + 0x4u;  // 004AE527 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_004AE514;  // 004AE52C jz 0x004AE514
loc_004AE52E:
    Push(c, 0x7FCD60u);  // 004AE52E push 0x7FCD60
    c.ecx = c.esp + 0x24u;  // 004AE533 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AE53C);  // 004AE537 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AE53C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AE541 push eax
    Push(c, c.ecx);  // 004AE542 push ecx
    W32(c.esp + 0x30u, c.esp);  // 004AE543 mov [esp+0x30], esp
    c.esi = c.esp;  // 004AE547 mov esi, esp
    Push(c, 0x0u);  // 004AE549 push 0x00
    Push(c, 0x0u);  // 004AE54B push 0x00
    Push(c, 0x0u);  // 004AE54D push 0x00
    c.edx = c.esp + 0x34u;  // 004AE54F lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004AE553 push 0xD786B4C
    Push(c, c.edx);  // 004AE558 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 004AE559 mov byte ptr [esp+0x8C], 0x12
    CallAt(c, R32(0x9221C4u), 0x004AE567);  // 004AE561 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AE567 add esp, 0x14
    W32(c.esi, c.eax);  // 004AE56A mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AE571);  // 004AE56C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AE571 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004AE574 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE578 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE581);  // 004AE57C call 0x0011D640
    Push(c, 0x7FCE0Cu);  // 004AE581 push 0x7FCE0C
    c.ecx = c.esp + 0x24u;  // 004AE586 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AE58F);  // 004AE58A call 0x0011EB50
    Push(c, c.ecx);  // 004AE58F push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004AE590 mov [esp+0x2C], esp
    c.esi = c.esp;  // 004AE594 mov esi, esp
    Push(c, 0x0u);  // 004AE596 push 0x00
    Push(c, 0x0u);  // 004AE598 push 0x00
    Push(c, 0x0u);  // 004AE59A push 0x00
    c.eax = c.esp + 0x30u;  // 004AE59C lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 004AE5A0 push 0xD786B4C
    Push(c, c.eax);  // 004AE5A5 push eax
    W8(c.esp + 0x88u, uint8_t(0x13u));  // 004AE5A6 mov byte ptr [esp+0x88], 0x13
    CallAt(c, R32(0x9221C4u), 0x004AE5B4);  // 004AE5AE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AE5B4 add esp, 0x14
    W32(c.esi, c.eax);  // 004AE5B7 mov [esi], eax
    CallAt(c, 0x004910B0, 0x004AE5BE);  // 004AE5B9 call 0x004910B0
    c.esp = c.esp + 0x4u;  // 004AE5BE add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 004AE5C1 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE5C5 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE5CE);  // 004AE5C9 call 0x0011D640
    Push(c, 0x7F95B8u);  // 004AE5CE push 0x7F95B8
    c.ecx = c.esp + 0x24u;  // 004AE5D3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AE5DC);  // 004AE5D7 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 004AE5DC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AE5E0 push ecx
    W8(c.esp + 0x74u, uint8_t(0x14u));  // 004AE5E1 mov byte ptr [esp+0x74], 0x14
    CallAt(c, R32(0x922494u), 0x004AE5EC);  // 004AE5E6 call [0x00922494]
    Push(c, 0xBF800000u);  // 004AE5EC push 0xBF800000
    Push(c, c.eax);  // 004AE5F1 push eax
    CallAt(c, R32(0x9224A4u), 0x004AE5F8);  // 004AE5F2 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004AE5F8 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 004AE5FB lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE5FF mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE608);  // 004AE603 call 0x0011D640
    Push(c, 0x7F9578u);  // 004AE608 push 0x7F9578
    c.ecx = c.esp + 0x24u;  // 004AE60D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AE616);  // 004AE611 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 004AE616 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004AE61A push edx
    W8(c.esp + 0x74u, uint8_t(0x15u));  // 004AE61B mov byte ptr [esp+0x74], 0x15
    CallAt(c, R32(0x922494u), 0x004AE626);  // 004AE620 call [0x00922494]
    Push(c, 0xBF800000u);  // 004AE626 push 0xBF800000
    Push(c, c.eax);  // 004AE62B push eax
    CallAt(c, R32(0x9224A4u), 0x004AE632);  // 004AE62C call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004AE632 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 004AE635 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE639 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE642);  // 004AE63D call 0x0011D640
    Push(c, 0x7F9598u);  // 004AE642 push 0x7F9598
    c.ecx = c.esp + 0x24u;  // 004AE647 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AE650);  // 004AE64B call 0x0011EB50
    W8(c.esp + 0x70u, uint8_t(0x16u));  // 004AE650 mov byte ptr [esp+0x70], 0x16
    c.eax = c.esp + 0x20u;  // 004AE655 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004AE659 push eax
    CallAt(c, R32(0x922494u), 0x004AE660);  // 004AE65A call [0x00922494]
    Push(c, 0xBF800000u);  // 004AE660 push 0xBF800000
    Push(c, c.eax);  // 004AE665 push eax
    CallAt(c, R32(0x9224A4u), 0x004AE66C);  // 004AE666 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004AE66C add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 004AE66F lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE673 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE67C);  // 004AE677 call 0x0011D640
    Push(c, 0x7F9588u);  // 004AE67C push 0x7F9588
    c.ecx = c.esp + 0x24u;  // 004AE681 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AE68A);  // 004AE685 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 004AE68A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AE68E push ecx
    W8(c.esp + 0x74u, uint8_t(0x17u));  // 004AE68F mov byte ptr [esp+0x74], 0x17
    CallAt(c, R32(0x922494u), 0x004AE69A);  // 004AE694 call [0x00922494]
    Push(c, 0xBF800000u);  // 004AE69A push 0xBF800000
    Push(c, c.eax);  // 004AE69F push eax
    CallAt(c, R32(0x9224A4u), 0x004AE6A6);  // 004AE6A0 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004AE6A6 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 004AE6A9 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE6AD mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE6B6);  // 004AE6B1 call 0x0011D640
    Push(c, 0x7FCD50u);  // 004AE6B6 push 0x7FCD50
    c.ecx = c.esp + 0x24u;  // 004AE6BB lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AE6C4);  // 004AE6BF call 0x0011EB50
    Push(c, 0x0u);  // 004AE6C4 push 0x00
    Push(c, 0x0u);  // 004AE6C6 push 0x00
    Push(c, 0x0u);  // 004AE6C8 push 0x00
    c.edx = c.esp + 0x2Cu;  // 004AE6CA lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004AE6CE push 0xD786B4C
    Push(c, c.edx);  // 004AE6D3 push edx
    W8(c.esp + 0x84u, uint8_t(0x18u));  // 004AE6D4 mov byte ptr [esp+0x84], 0x18
    CallAt(c, R32(0x9221C4u), 0x004AE6E2);  // 004AE6DC call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004AE6E2 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 004AE6E8 mov [ecx+0x94C], eax
    c.esp = c.esp + 0x14u;  // 004AE6EE add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004AE6F1 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE6F5 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE6FE);  // 004AE6F9 call 0x0011D640
    Push(c, 0x7FCD40u);  // 004AE6FE push 0x7FCD40
    c.ecx = c.esp + 0x14u;  // 004AE703 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AE70C);  // 004AE707 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004AE70C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AE711 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x19u));  // 004AE715 mov byte ptr [esp+0x74], 0x19
    CallAt(c, 0x0011EB50, 0x004AE71F);  // 004AE71A call 0x0011EB50
    Push(c, 0x7FCD30u);  // 004AE71F push 0x7FCD30
    c.ecx = c.esp + 0x1Cu;  // 004AE724 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x1Au));  // 004AE728 mov byte ptr [esp+0x74], 0x1A
    CallAt(c, 0x0011EB50, 0x004AE732);  // 004AE72D call 0x0011EB50
    c.edi = R32(0x922E84u);  // 004AE732 mov edi, [0x00922E84]
    Push(c, 0x0u);  // 004AE738 push 0x00
    Push(c, 0x0u);  // 004AE73A push 0x00
    Push(c, 0x0u);  // 004AE73C push 0x00
    c.edx = c.esp + 0x1Cu;  // 004AE73E lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004AE742 push 0xD786B4C
    Push(c, c.edx);  // 004AE747 push edx
    W8(c.esp + 0x84u, uint8_t(0x1Bu));  // 004AE748 mov byte ptr [esp+0x84], 0x1B
    CallAt(c, R32(0x9221C4u), 0x004AE756);  // 004AE750 call [0x009221C4]
    Push(c, 0x0u);  // 004AE756 push 0x00
    c.ebp = c.eax;  // 004AE758 mov ebp, eax
    Push(c, 0x0u);  // 004AE75A push 0x00
    c.eax = c.esp + 0x30u;  // 004AE75C lea eax, [esp+0x30]
    Push(c, c.eax);  // 004AE760 push eax
    c.ecx = c.esp + 0x38u;  // 004AE761 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004AE765 push ecx
    CallAt(c, R32(0x9221CCu), 0x004AE76C);  // 004AE766 call [0x009221CC]
    c.esi = c.eax;  // 004AE76C mov esi, eax
    c.esp = c.esp + 0x24u;  // 004AE76E add esp, 0x24
    if (c.esi == 0xFFFFFFFFu) {  // 004AE774 jnz 0x004AE778
        c.esi = 0u;  // 004AE776 xor esi, esi
    }
    c.eax = R32(0x921D04u);  // 004AE778 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004AE77D mov ecx, [eax+0x8D0]
    c.eax = c.eax + 0x8C8u;  // 004AE783 add eax, 0x8C8
    ua = c.ecx; ub = 0x1u;
    W32(c.esp + 0x20u, c.eax);  // 004AE78B mov [esp+0x20], eax
    if (ua > ub) {  // 004AE78F jbe 0x004AE795
        c.eax = R32(c.eax);  // 004AE791 mov eax, [eax]
        goto loc_004AE7A8;  // 004AE793 jmp 0x004AE7A8
    }
    c.ecx = R32(c.esp + 0x20u);  // 004AE795 mov ecx, [esp+0x20]
    Push(c, 0x5u);  // 004AE799 push 0x05
    Push(c, 0x2u);  // 004AE79B push 0x02
    CallAt(c, 0x00015A90, 0x004AE7A2);  // 004AE79D call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 004AE7A2 mov edx, [esp+0x20]
    c.eax = R32(c.edx);  // 004AE7A6 mov eax, [edx]
loc_004AE7A8:
    c.ecx = R32(0x922EB4u);  // 004AE7A8 mov ecx, [0x00922EB4]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004AE7AE movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.ecx);  // 004AE7B6 push ecx
    Push(c, c.ecx);  // 004AE7B7 push ecx
    c.ecx = c.esp;  // 004AE7B8 mov ecx, esp
    Push(c, c.ecx);  // 004AE7BA push ecx
    c.eax = c.eax + 0x4u;  // 004AE7BB add eax, 0x04
    c.eax = R32(c.eax);  // 004AE7BE mov eax, [eax]
    W32(c.ecx, c.xmm[0].u[0]);  // 004AE7C0 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004AE7C4 movss xmm0, dword ptr [0x0083EB68]
    c.ecx = c.esp;  // 004AE7CC mov ecx, esp
    Push(c, c.ecx);  // 004AE7CE push ecx
    W32(c.ecx, c.edi);  // 004AE7CF mov [ecx], edi
    c.ecx = c.esp;  // 004AE7D1 mov ecx, esp
    Push(c, c.ecx);  // 004AE7D3 push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 004AE7D4 movss [ecx], xmm0
    c.ecx = c.esp;  // 004AE7D8 mov ecx, esp
    Push(c, c.esi);  // 004AE7DA push esi
    W32(c.ecx, c.ebp);  // 004AE7DB mov [ecx], ebp
    Push(c, c.ecx);  // 004AE7DD push ecx
    c.ecx = c.esp;  // 004AE7DE mov ecx, esp
    W32(c.ecx, c.eax);  // 004AE7E0 mov [ecx], eax
    CallAt(c, 0x004906C0, 0x004AE7E7);  // 004AE7E2 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 004AE7E7 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004AE7EA lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x1Au));  // 004AE7EE mov byte ptr [esp+0x70], 0x1A
    CallAt(c, 0x0011D640, 0x004AE7F8);  // 004AE7F3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AE7F8 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x19u));  // 004AE7FC mov byte ptr [esp+0x70], 0x19
    CallAt(c, 0x0011D640, 0x004AE806);  // 004AE801 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004AE806 lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE80A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE813);  // 004AE80E call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AE813 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AE818 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004AE821);  // 004AE81C call 0x0011EB50
    Push(c, 0x7FCD10u);  // 004AE821 push 0x7FCD10
    c.ecx = c.esp + 0x1Cu;  // 004AE826 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x1Cu));  // 004AE82A mov byte ptr [esp+0x74], 0x1C
    CallAt(c, 0x0011EB50, 0x004AE834);  // 004AE82F call 0x0011EB50
    Push(c, 0x0u);  // 004AE834 push 0x00
    Push(c, 0x0u);  // 004AE836 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004AE838 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004AE83C push edx
    c.eax = c.esp + 0x24u;  // 004AE83D lea eax, [esp+0x24]
    Push(c, c.eax);  // 004AE841 push eax
    W8(c.esp + 0x80u, uint8_t(0x1Du));  // 004AE842 mov byte ptr [esp+0x80], 0x1D
    CallAt(c, R32(0x9221CCu), 0x004AE850);  // 004AE84A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AE850 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004AE856 mov [esp+0x20], eax
    if (ua == ub) {  // 004AE85A jnz 0x004AE864
        W32(c.esp + 0x20u, 0x0u);  // 004AE85C mov dword ptr [esp+0x20], 0x00
    }
    c.esi = R32(0x921D04u);  // 004AE864 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AE86A mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AE870 add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004AE879 jnbe 0x004AE886
        Push(c, 0x5u);  // 004AE87B push 0x05
        Push(c, 0x2u);  // 004AE87D push 0x02
        c.ecx = c.esi;  // 004AE87F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AE886);  // 004AE881 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AE886 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004AE888 add eax, 0x04
    c.eax = R32(c.eax);  // 004AE88B mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004AE88D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AE891 push ecx
    Push(c, c.eax);  // 004AE892 push eax
    CallAt(c, R32(0x922688u), 0x004AE899);  // 004AE893 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AE899 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004AE89C lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x1Cu));  // 004AE8A0 mov byte ptr [esp+0x70], 0x1C
    CallAt(c, 0x0011D640, 0x004AE8AA);  // 004AE8A5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AE8AA lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE8AE mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE8B7);  // 004AE8B2 call 0x0011D640
    Push(c, 0x7FCD00u);  // 004AE8B7 push 0x7FCD00
    c.ecx = c.esp + 0x14u;  // 004AE8BC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AE8C5);  // 004AE8C0 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004AE8C5 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AE8CA lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x1Eu));  // 004AE8CE mov byte ptr [esp+0x74], 0x1E
    CallAt(c, 0x0011EB50, 0x004AE8D8);  // 004AE8D3 call 0x0011EB50
    Push(c, 0x7FCCF0u);  // 004AE8D8 push 0x7FCCF0
    c.ecx = c.esp + 0x1Cu;  // 004AE8DD lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x1Fu));  // 004AE8E1 mov byte ptr [esp+0x74], 0x1F
    CallAt(c, 0x0011EB50, 0x004AE8EB);  // 004AE8E6 call 0x0011EB50
    Push(c, 0x0u);  // 004AE8EB push 0x00
    Push(c, 0x0u);  // 004AE8ED push 0x00
    Push(c, 0x0u);  // 004AE8EF push 0x00
    c.edx = c.esp + 0x1Cu;  // 004AE8F1 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004AE8F5 push 0xD786B4C
    Push(c, c.edx);  // 004AE8FA push edx
    W8(c.esp + 0x84u, uint8_t(0x20u));  // 004AE8FB mov byte ptr [esp+0x84], 0x20
    CallAt(c, R32(0x9221C4u), 0x004AE909);  // 004AE903 call [0x009221C4]
    c.ebp = R32(0x922E84u);  // 004AE909 mov ebp, [0x00922E84]
    Push(c, 0x0u);  // 004AE90F push 0x00
    c.edi = c.eax;  // 004AE911 mov edi, eax
    Push(c, 0x0u);  // 004AE913 push 0x00
    c.eax = c.esp + 0x30u;  // 004AE915 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004AE919 push eax
    c.ecx = c.esp + 0x38u;  // 004AE91A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004AE91E push ecx
    CallAt(c, R32(0x9221CCu), 0x004AE925);  // 004AE91F call [0x009221CC]
    c.esi = c.eax;  // 004AE925 mov esi, eax
    c.esp = c.esp + 0x24u;  // 004AE927 add esp, 0x24
    if (c.esi == 0xFFFFFFFFu) {  // 004AE92D jnz 0x004AE931
        c.esi = 0u;  // 004AE92F xor esi, esi
    }
    c.eax = R32(0x921D04u);  // 004AE931 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004AE936 mov ecx, [eax+0x8D0]
    c.eax = c.eax + 0x8C8u;  // 004AE93C add eax, 0x8C8
    ua = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 004AE943 mov [esp+0x20], eax
    if (int32_t(ua) != 0) {  // 004AE947 jbe 0x004AE94D
        c.eax = R32(c.eax);  // 004AE949 mov eax, [eax]
        goto loc_004AE960;  // 004AE94B jmp 0x004AE960
    }
    c.ecx = R32(c.esp + 0x20u);  // 004AE94D mov ecx, [esp+0x20]
    Push(c, 0x4u);  // 004AE951 push 0x04
    Push(c, 0x1u);  // 004AE953 push 0x01
    CallAt(c, 0x00015A90, 0x004AE95A);  // 004AE955 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 004AE95A mov edx, [esp+0x20]
    c.eax = R32(c.edx);  // 004AE95E mov eax, [edx]
loc_004AE960:
    c.ecx = R32(0x922EB4u);  // 004AE960 mov ecx, [0x00922EB4]
    c.eax = R32(c.eax);  // 004AE966 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004AE968 movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.ecx);  // 004AE970 push ecx
    Push(c, c.ecx);  // 004AE971 push ecx
    c.ecx = c.esp;  // 004AE972 mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 004AE974 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004AE978 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 004AE980 push ecx
    c.ecx = c.esp;  // 004AE981 mov ecx, esp
    Push(c, c.ecx);  // 004AE983 push ecx
    W32(c.ecx, c.edi);  // 004AE984 mov [ecx], edi
    c.ecx = c.esp;  // 004AE986 mov ecx, esp
    Push(c, c.ecx);  // 004AE988 push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 004AE989 movss [ecx], xmm0
    c.ecx = c.esp;  // 004AE98D mov ecx, esp
    Push(c, c.esi);  // 004AE98F push esi
    W32(c.ecx, c.ebp);  // 004AE990 mov [ecx], ebp
    Push(c, c.ecx);  // 004AE992 push ecx
    c.ecx = c.esp;  // 004AE993 mov ecx, esp
    W32(c.ecx, c.eax);  // 004AE995 mov [ecx], eax
    CallAt(c, 0x004906C0, 0x004AE99C);  // 004AE997 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 004AE99C add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004AE99F lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x1Fu));  // 004AE9A3 mov byte ptr [esp+0x70], 0x1F
    CallAt(c, 0x0011D640, 0x004AE9AD);  // 004AE9A8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AE9AD lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x1Eu));  // 004AE9B1 mov byte ptr [esp+0x70], 0x1E
    CallAt(c, 0x0011D640, 0x004AE9BB);  // 004AE9B6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004AE9BB lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AE9BF mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AE9C8);  // 004AE9C3 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AE9C8 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AE9CD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004AE9D6);  // 004AE9D1 call 0x0011EB50
    Push(c, 0x7FCCD0u);  // 004AE9D6 push 0x7FCCD0
    c.ecx = c.esp + 0x1Cu;  // 004AE9DB lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x21u));  // 004AE9DF mov byte ptr [esp+0x74], 0x21
    CallAt(c, 0x0011EB50, 0x004AE9E9);  // 004AE9E4 call 0x0011EB50
    Push(c, 0x0u);  // 004AE9E9 push 0x00
    Push(c, 0x0u);  // 004AE9EB push 0x00
    c.edx = c.esp + 0x1Cu;  // 004AE9ED lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004AE9F1 push edx
    c.eax = c.esp + 0x24u;  // 004AE9F2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004AE9F6 push eax
    W8(c.esp + 0x80u, uint8_t(0x22u));  // 004AE9F7 mov byte ptr [esp+0x80], 0x22
    CallAt(c, R32(0x9221CCu), 0x004AEA05);  // 004AE9FF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AEA05 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004AEA0B mov [esp+0x20], eax
    if (ua == ub) {  // 004AEA0F jnz 0x004AEA19
        W32(c.esp + 0x20u, 0x0u);  // 004AEA11 mov dword ptr [esp+0x20], 0x00
    }
    c.esi = R32(0x921D04u);  // 004AEA19 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AEA1F mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AEA25 add esi, 0x8C8
    c.ebp = 0u;  // 004AEA2B xor ebp, ebp
    if (c.eax <= c.ebp) {  // 004AEA2F jnbe 0x004AEA3C
        Push(c, 0x4u);  // 004AEA31 push 0x04
        Push(c, 0x1u);  // 004AEA33 push 0x01
        c.ecx = c.esi;  // 004AEA35 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AEA3C);  // 004AEA37 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AEA3C mov esi, [esi]
    c.eax = R32(c.esi);  // 004AEA3E mov eax, [esi]
    c.ecx = c.esp + 0x20u;  // 004AEA40 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AEA44 push ecx
    Push(c, c.eax);  // 004AEA45 push eax
    CallAt(c, R32(0x922688u), 0x004AEA4C);  // 004AEA46 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AEA4C add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004AEA4F lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x21u));  // 004AEA53 mov byte ptr [esp+0x70], 0x21
    CallAt(c, 0x0011D640, 0x004AEA5D);  // 004AEA58 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AEA5D lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEA61 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEA6A);  // 004AEA65 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AEA6A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AEA6F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004AEA78);  // 004AEA73 call 0x0011EB50
    Push(c, 0x7FCCB0u);  // 004AEA78 push 0x7FCCB0
    c.ecx = c.esp + 0x1Cu;  // 004AEA7D lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x23u));  // 004AEA81 mov byte ptr [esp+0x74], 0x23
    CallAt(c, 0x0011EB50, 0x004AEA8B);  // 004AEA86 call 0x0011EB50
    Push(c, c.ebp);  // 004AEA8B push ebp
    Push(c, c.ebp);  // 004AEA8C push ebp
    c.edx = c.esp + 0x1Cu;  // 004AEA8D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004AEA91 push edx
    c.eax = c.esp + 0x24u;  // 004AEA92 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004AEA96 push eax
    W8(c.esp + 0x80u, uint8_t(0x24u));  // 004AEA97 mov byte ptr [esp+0x80], 0x24
    CallAt(c, R32(0x9221CCu), 0x004AEAA5);  // 004AEA9F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AEAA5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004AEAAB mov [esp+0x20], eax
    if (ua == ub) {  // 004AEAAF jnz 0x004AEAB5
        W32(c.esp + 0x20u, c.ebp);  // 004AEAB1 mov [esp+0x20], ebp
    }
    c.esi = R32(0x921D04u);  // 004AEAB5 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AEABB mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AEAC1 add esi, 0x8C8
    c.edi = 0x2u;  // 004AEAC7 mov edi, 0x02
    if (c.eax <= c.edi) {  // 004AEACE jnbe 0x004AEADA
        Push(c, 0x6u);  // 004AEAD0 push 0x06
        Push(c, c.ebx);  // 004AEAD2 push ebx
        c.ecx = c.esi;  // 004AEAD3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AEADA);  // 004AEAD5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AEADA mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004AEADC add eax, 0x08
    c.eax = R32(c.eax);  // 004AEADF mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004AEAE1 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AEAE5 push ecx
    Push(c, c.eax);  // 004AEAE6 push eax
    CallAt(c, R32(0x922688u), 0x004AEAED);  // 004AEAE7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AEAED add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004AEAF0 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x23u));  // 004AEAF4 mov byte ptr [esp+0x70], 0x23
    CallAt(c, 0x0011D640, 0x004AEAFE);  // 004AEAF9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AEAFE lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEB02 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEB0B);  // 004AEB06 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AEB0B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AEB10 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004AEB19);  // 004AEB14 call 0x0011EB50
    Push(c, 0x7FCC90u);  // 004AEB19 push 0x7FCC90
    c.ecx = c.esp + 0x1Cu;  // 004AEB1E lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x25u));  // 004AEB22 mov byte ptr [esp+0x74], 0x25
    CallAt(c, 0x0011EB50, 0x004AEB2C);  // 004AEB27 call 0x0011EB50
    Push(c, c.ebp);  // 004AEB2C push ebp
    Push(c, c.ebp);  // 004AEB2D push ebp
    c.edx = c.esp + 0x1Cu;  // 004AEB2E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004AEB32 push edx
    c.eax = c.esp + 0x24u;  // 004AEB33 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004AEB37 push eax
    W8(c.esp + 0x80u, uint8_t(0x26u));  // 004AEB38 mov byte ptr [esp+0x80], 0x26
    CallAt(c, R32(0x9221CCu), 0x004AEB46);  // 004AEB40 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AEB46 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004AEB4C mov [esp+0x20], eax
    if (ua == ub) {  // 004AEB50 jnz 0x004AEB56
        W32(c.esp + 0x20u, c.ebp);  // 004AEB52 mov [esp+0x20], ebp
    }
    c.esi = R32(0x921D04u);  // 004AEB56 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AEB5C mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AEB62 add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004AEB6A jnbe 0x004AEB77
        Push(c, 0x7u);  // 004AEB6C push 0x07
        Push(c, 0x4u);  // 004AEB6E push 0x04
        c.ecx = c.esi;  // 004AEB70 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AEB77);  // 004AEB72 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AEB77 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004AEB79 add eax, 0x0C
    c.eax = R32(c.eax);  // 004AEB7C mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 004AEB7E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AEB82 push ecx
    Push(c, c.eax);  // 004AEB83 push eax
    CallAt(c, R32(0x922688u), 0x004AEB8A);  // 004AEB84 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AEB8A add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004AEB8D lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x25u));  // 004AEB91 mov byte ptr [esp+0x70], 0x25
    CallAt(c, 0x0011D640, 0x004AEB9B);  // 004AEB96 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AEB9B lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEB9F mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEBA8);  // 004AEBA3 call 0x0011D640
    c.esi = R32(0x921D04u);  // 004AEBA8 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AEBAE mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AEBB4 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004AEBBC jnbe 0x004AEBC8
        Push(c, 0x6u);  // 004AEBBE push 0x06
        Push(c, c.ebx);  // 004AEBC0 push ebx
        c.ecx = c.esi;  // 004AEBC1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AEBC8);  // 004AEBC3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AEBC8 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 004AEBCA add esi, 0x08
    c.esi = R32(c.esi);  // 004AEBCD mov esi, [esi]
    Push(c, c.esi);  // 004AEBCF push esi
    CallAt(c, R32(0x922210u), 0x004AEBD6);  // 004AEBD0 call [0x00922210]
    c.esi = R32(0x921D04u);  // 004AEBD6 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004AEBDC add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 004AEBE2 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esi + 0x8u);  // 004AEBE7 mov eax, [esi+0x08]
    if (ua != 0) {  // 004AEBEA jz 0x004AEC04
        if (c.eax <= c.edi) {  // 004AEBEE jnbe 0x004AEBFA
            Push(c, 0x6u);  // 004AEBF0 push 0x06
            Push(c, c.ebx);  // 004AEBF2 push ebx
            c.ecx = c.esi;  // 004AEBF3 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004AEBFA);  // 004AEBF5 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004AEBFA mov eax, [esi]
        c.ebp = R32(c.eax + 0x8u);  // 004AEBFC mov ebp, [eax+0x08]
        c.eax = c.eax + 0x8u;  // 004AEBFF add eax, 0x08
        goto loc_004AEC5F;  // 004AEC02 jmp 0x004AEC5F
    }
    if (c.eax <= c.ebx) {  // 004AEC06 jnbe 0x004AEC13
        Push(c, 0x7u);  // 004AEC08 push 0x07
        Push(c, 0x4u);  // 004AEC0A push 0x04
        c.ecx = c.esi;  // 004AEC0C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AEC13);  // 004AEC0E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AEC13 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004AEC15 add eax, 0x0C
    c.eax = R32(c.eax);  // 004AEC18 mov eax, [eax]
    Push(c, c.eax);  // 004AEC1A push eax
    CallAt(c, R32(0x922210u), 0x004AEC21);  // 004AEC1B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004AEC21 add esp, 0x04
    if (c.eax != 0) {  // 004AEC26 jz 0x004AEC53
        c.esi = R32(0x921D04u);  // 004AEC28 mov esi, [0x00921D04]
        c.eax = R32(c.esi + 0x8D0u);  // 004AEC2E mov eax, [esi+0x8D0]
        c.esi = c.esi + 0x8C8u;  // 004AEC34 add esi, 0x8C8
        if (c.eax <= c.ebx) {  // 004AEC3C jnbe 0x004AEC49
            Push(c, 0x7u);  // 004AEC3E push 0x07
            Push(c, 0x4u);  // 004AEC40 push 0x04
            c.ecx = c.esi;  // 004AEC42 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004AEC49);  // 004AEC44 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004AEC49 mov eax, [esi]
        c.ebp = R32(c.eax + 0xCu);  // 004AEC4B mov ebp, [eax+0x0C]
        c.eax = c.eax + 0xCu;  // 004AEC4E add eax, 0x0C
        goto loc_004AEC5F;  // 004AEC51 jmp 0x004AEC5F
    }
    c.edx = R32(0x921D04u);  // 004AEC53 mov edx, [0x00921D04]
    c.ebp = R32(c.edx + 0x84Cu);  // 004AEC59 mov ebp, [edx+0x84C]
loc_004AEC5F:
    Push(c, 0x0u);  // 004AEC5F push 0x00
    Push(c, c.ebp);  // 004AEC61 push ebp
    CallAt(c, R32(0x92255Cu), 0x004AEC68);  // 004AEC62 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 004AEC68 add esp, 0x08
    Push(c, 0x7FB220u);  // 004AEC6B push 0x7FB220
    c.ecx = c.esp + 0x24u;  // 004AEC70 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AEC79);  // 004AEC74 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB64u));  // 004AEC79 movss xmm0, dword ptr [0x0083EB64]
    Push(c, c.ecx);  // 004AEC81 push ecx
    c.eax = c.esp;  // 004AEC82 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AEC84 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004AEC88 push ecx
    W32(c.esp + 0x30u, c.esp);  // 004AEC89 mov [esp+0x30], esp
    c.esi = c.esp;  // 004AEC8D mov esi, esp
    Push(c, 0x0u);  // 004AEC8F push 0x00
    Push(c, 0x0u);  // 004AEC91 push 0x00
    Push(c, 0x0u);  // 004AEC93 push 0x00
    W32(c.eax, c.xmm[0].u[0]);  // 004AEC95 movss [eax], xmm0
    c.eax = c.esp + 0x34u;  // 004AEC99 lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004AEC9D push 0xD786B4C
    Push(c, c.eax);  // 004AECA2 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x27u));  // 004AECA3 mov byte ptr [esp+0x8C], 0x27
    CallAt(c, R32(0x9221C4u), 0x004AECB1);  // 004AECAB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AECB1 add esp, 0x14
    W32(c.esi, c.eax);  // 004AECB4 mov [esi], eax
    CallAt(c, 0x00490FE0, 0x004AECBB);  // 004AECB6 call 0x00490FE0
    c.esp = c.esp + 0x8u;  // 004AECBB add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004AECBE lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AECC2 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AECCB);  // 004AECC6 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004AECCB mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AECD2 jz 0x004AECD9
        c.eax = c.eax + 0x4u;  // 004AECD4 add eax, 0x04
        goto loc_004AECDB;  // 004AECD7 jmp 0x004AECDB
    }
    c.eax = 0u;  // 004AECD9 xor eax, eax
loc_004AECDB:
    c.esi = R32(c.eax);  // 004AECDB mov esi, [eax]
    Push(c, 0x10u);  // 004AECDD push 0x10
    CallAt(c, R32(0x922928u), 0x004AECE5);  // 004AECDF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AECE5 add esp, 0x04
    ua = c.eax;
    c.edi = 0x470BE0u;  // 004AECEA mov edi, 0x470BE0
    if (ua != 0) {  // 004AECEF jz 0x004AED06
        W32(c.eax, 0x7F4A1Cu);  // 004AECF1 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 004AECF7 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004AECFA mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 004AECFD mov dword ptr [eax+0x0C], 0x00
        goto loc_004AED08;  // 004AED04 jmp 0x004AED08
    }
    c.eax = 0u;  // 004AED06 xor eax, eax
loc_004AED08:
    Push(c, 0x0u);  // 004AED08 push 0x00
    Push(c, c.eax);  // 004AED0A push eax
    Push(c, c.esi);  // 004AED0B push esi
    Push(c, 0x0u);  // 004AED0C push 0x00
    Push(c, 0x0u);  // 004AED0E push 0x00
    Push(c, 0x0u);  // 004AED10 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AED18);  // 004AED12 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004AED18 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004AED1D add esp, 0x18
    if (c.eax != 0) {  // 004AED22 jz 0x004AED29
        c.eax = c.eax + 0x4u;  // 004AED24 add eax, 0x04
        goto loc_004AED2B;  // 004AED27 jmp 0x004AED2B
    }
    c.eax = 0u;  // 004AED29 xor eax, eax
loc_004AED2B:
    c.esi = R32(c.eax);  // 004AED2B mov esi, [eax]
    Push(c, 0x10u);  // 004AED2D push 0x10
    CallAt(c, R32(0x922928u), 0x004AED35);  // 004AED2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AED35 add esp, 0x04
    if (c.eax != 0) {  // 004AED3A jz 0x004AED51
        W32(c.eax, 0x7F4A1Cu);  // 004AED3C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 004AED42 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004AED45 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 004AED48 mov dword ptr [eax+0x0C], 0x01
        goto loc_004AED53;  // 004AED4F jmp 0x004AED53
    }
    c.eax = 0u;  // 004AED51 xor eax, eax
loc_004AED53:
    Push(c, 0x0u);  // 004AED53 push 0x00
    Push(c, c.eax);  // 004AED55 push eax
    Push(c, c.esi);  // 004AED56 push esi
    Push(c, 0x0u);  // 004AED57 push 0x00
    Push(c, 0x0u);  // 004AED59 push 0x00
    Push(c, 0x0u);  // 004AED5B push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AED63);  // 004AED5D call [0x0092216C]
    Push(c, 0x0u);  // 004AED63 push 0x00
    CallAt(c, R32(0x92230Cu), 0x004AED6B);  // 004AED65 call [0x0092230C]
    Push(c, 0x3F800000u);  // 004AED6B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004AED75);  // 004AED70 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 004AED75 add esp, 0x20
    Push(c, 0x7FCC80u);  // 004AED78 push 0x7FCC80
    c.ecx = c.esp + 0x24u;  // 004AED7D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AED86);  // 004AED81 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 004AED86 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AED8A push ecx
    W8(c.esp + 0x74u, uint8_t(0x28u));  // 004AED8B mov byte ptr [esp+0x74], 0x28
    CallAt(c, R32(0x922308u), 0x004AED96);  // 004AED90 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 004AED96 add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 004AED99 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AED9D mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEDA6);  // 004AEDA1 call 0x0011D640
    CallAt(c, 0x004834D0, 0x004AEDAB);  // 004AEDA6 call 0x004834D0
    Push(c, 0x3F800000u);  // 004AEDAB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004AEDB5);  // 004AEDB0 call 0x0011E4F0
    CallAt(c, 0x004882C0, 0x004AEDBA);  // 004AEDB5 call 0x004882C0
    CallAt(c, 0x00492490, 0x004AEDBF);  // 004AEDBA call 0x00492490
    Push(c, 0x3F4CCCCDu);  // 004AEDBF push 0x3F4CCCCD
    CallAt(c, R32(0x922A14u), 0x004AEDCA);  // 004AEDC4 call [0x00922A14]
    Push(c, 0x3F19999Au);  // 004AEDCA push 0x3F19999A
    CallAt(c, R32(0x922A18u), 0x004AEDD5);  // 004AEDCF call [0x00922A18]
    Push(c, 0x3F800000u);  // 004AEDD5 push 0x3F800000
    CallAt(c, R32(0x922A1Cu), 0x004AEDE0);  // 004AEDDA call [0x00922A1C]
    Push(c, 0x6u);  // 004AEDE0 push 0x06
    CallAt(c, R32(0x922A20u), 0x004AEDE8);  // 004AEDE2 call [0x00922A20]
    c.esp = c.esp + 0x14u;  // 004AEDE8 add esp, 0x14
    Push(c, 0x7FCC5Cu);  // 004AEDEB push 0x7FCC5C
    c.ecx = c.esp + 0x24u;  // 004AEDF0 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AEDF9);  // 004AEDF4 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AEDF9 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AEDFE push eax
    Push(c, c.ecx);  // 004AEDFF push ecx
    W32(c.esp + 0x30u, c.esp);  // 004AEE00 mov [esp+0x30], esp
    c.esi = c.esp;  // 004AEE04 mov esi, esp
    Push(c, 0x0u);  // 004AEE06 push 0x00
    Push(c, 0x0u);  // 004AEE08 push 0x00
    Push(c, 0x0u);  // 004AEE0A push 0x00
    c.edx = c.esp + 0x34u;  // 004AEE0C lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004AEE10 push 0xD786B4C
    Push(c, c.edx);  // 004AEE15 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x29u));  // 004AEE16 mov byte ptr [esp+0x8C], 0x29
    CallAt(c, R32(0x9221C4u), 0x004AEE24);  // 004AEE1E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AEE24 add esp, 0x14
    W32(c.esi, c.eax);  // 004AEE27 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AEE2E);  // 004AEE29 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AEE2E add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004AEE31 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEE35 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEE3E);  // 004AEE39 call 0x0011D640
    Push(c, c.ecx);  // 004AEE3E push ecx
    c.ecx = c.esp;  // 004AEE3F mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AEE41 mov [esp+0x2C], esp
    Push(c, 0x7FCC40u);  // 004AEE45 push 0x7FCC40
    CallAt(c, 0x0011EB50, 0x004AEE4F);  // 004AEE4A call 0x0011EB50
    Push(c, c.ecx);  // 004AEE4F push ecx
    c.ecx = R32(0x921D04u);  // 004AEE50 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 004AEE56 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 004AEE5C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004AEE5E mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004AEE62 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x004AEE69);  // 004AEE64 call 0x00474FA0
    Push(c, 0x41200000u);  // 004AEE69 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x004AEE73);  // 004AEE6E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004AEE73 add esp, 0x0C
    Push(c, 0x7F95B8u);  // 004AEE76 push 0x7F95B8
    c.ecx = c.esp + 0x24u;  // 004AEE7B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AEE84);  // 004AEE7F call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 004AEE84 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004AEE88 push eax
    W8(c.esp + 0x74u, uint8_t(0x2Au));  // 004AEE89 mov byte ptr [esp+0x74], 0x2A
    CallAt(c, R32(0x922494u), 0x004AEE94);  // 004AEE8E call [0x00922494]
    Push(c, c.eax);  // 004AEE94 push eax
    CallAt(c, 0x0011E7C0, 0x004AEE9A);  // 004AEE95 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 004AEE9A add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004AEE9D lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEEA1 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEEAA);  // 004AEEA5 call 0x0011D640
    Push(c, 0x7F9578u);  // 004AEEAA push 0x7F9578
    c.ecx = c.esp + 0x24u;  // 004AEEAF lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AEEB8);  // 004AEEB3 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 004AEEB8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AEEBC push ecx
    W8(c.esp + 0x74u, uint8_t(0x2Bu));  // 004AEEBD mov byte ptr [esp+0x74], 0x2B
    CallAt(c, R32(0x922494u), 0x004AEEC8);  // 004AEEC2 call [0x00922494]
    Push(c, c.eax);  // 004AEEC8 push eax
    CallAt(c, 0x0011E7C0, 0x004AEECE);  // 004AEEC9 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 004AEECE add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004AEED1 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEED5 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEEDE);  // 004AEED9 call 0x0011D640
    Push(c, 0x7F9598u);  // 004AEEDE push 0x7F9598
    c.ecx = c.esp + 0x24u;  // 004AEEE3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AEEEC);  // 004AEEE7 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 004AEEEC lea edx, [esp+0x20]
    Push(c, c.edx);  // 004AEEF0 push edx
    W8(c.esp + 0x74u, uint8_t(0x2Cu));  // 004AEEF1 mov byte ptr [esp+0x74], 0x2C
    CallAt(c, R32(0x922494u), 0x004AEEFC);  // 004AEEF6 call [0x00922494]
    Push(c, c.eax);  // 004AEEFC push eax
    CallAt(c, 0x0011E7C0, 0x004AEF02);  // 004AEEFD call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 004AEF02 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004AEF05 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEF09 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEF12);  // 004AEF0D call 0x0011D640
    Push(c, 0x7F9588u);  // 004AEF12 push 0x7F9588
    c.ecx = c.esp + 0x24u;  // 004AEF17 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AEF20);  // 004AEF1B call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 004AEF20 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004AEF24 push eax
    W8(c.esp + 0x74u, uint8_t(0x2Du));  // 004AEF25 mov byte ptr [esp+0x74], 0x2D
    CallAt(c, R32(0x922494u), 0x004AEF30);  // 004AEF2A call [0x00922494]
    Push(c, c.eax);  // 004AEF30 push eax
    CallAt(c, 0x0011E7C0, 0x004AEF36);  // 004AEF31 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 004AEF36 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004AEF39 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEF3D mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEF46);  // 004AEF41 call 0x0011D640
    Push(c, 0x7F956Cu);  // 004AEF46 push 0x7F956C
    c.ecx = c.esp + 0x24u;  // 004AEF4B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AEF54);  // 004AEF4F call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 004AEF54 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AEF58 push ecx
    W8(c.esp + 0x74u, uint8_t(0x2Eu));  // 004AEF59 mov byte ptr [esp+0x74], 0x2E
    CallAt(c, R32(0x922494u), 0x004AEF64);  // 004AEF5E call [0x00922494]
    Push(c, 0x0u);  // 004AEF64 push 0x00
    Push(c, c.eax);  // 004AEF66 push eax
    CallAt(c, R32(0x9224A4u), 0x004AEF6D);  // 004AEF67 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004AEF6D add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 004AEF70 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEF74 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEF7D);  // 004AEF78 call 0x0011D640
    Push(c, 0x7F956Cu);  // 004AEF7D push 0x7F956C
    c.ecx = c.esp + 0x24u;  // 004AEF82 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004AEF8B);  // 004AEF86 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 004AEF8B lea edx, [esp+0x20]
    Push(c, c.edx);  // 004AEF8F push edx
    W8(c.esp + 0x74u, uint8_t(0x2Fu));  // 004AEF90 mov byte ptr [esp+0x74], 0x2F
    CallAt(c, R32(0x922494u), 0x004AEF9B);  // 004AEF95 call [0x00922494]
    Push(c, c.eax);  // 004AEF9B push eax
    CallAt(c, 0x0011E780, 0x004AEFA1);  // 004AEF9C call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004AEFA1 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004AEFA4 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004AEFA8 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004AEFB1);  // 004AEFAC call 0x0011D640
    c.eax = R32(0x921D04u);  // 004AEFB1 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AEFB8 jz 0x004AEFBF
        c.eax = c.eax + 0x4u;  // 004AEFBA add eax, 0x04
        goto loc_004AEFC1;  // 004AEFBD jmp 0x004AEFC1
    }
    c.eax = 0u;  // 004AEFBF xor eax, eax
loc_004AEFC1:
    c.esi = R32(c.eax);  // 004AEFC1 mov esi, [eax]
    Push(c, 0x10u);  // 004AEFC3 push 0x10
    CallAt(c, R32(0x922928u), 0x004AEFCB);  // 004AEFC5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AEFCB add esp, 0x04
    if (c.eax != 0) {  // 004AEFD0 jz 0x004AEFE7
        W32(c.eax, 0x7F4A28u);  // 004AEFD2 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x46DED0u);  // 004AEFD8 mov dword ptr [eax+0x04], 0x46DED0
        W32(c.eax + 0x8u, c.esi);  // 004AEFDF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 004AEFE2 mov [eax+0x0C], ebp
        goto loc_004AEFE9;  // 004AEFE5 jmp 0x004AEFE9
    }
    c.eax = 0u;  // 004AEFE7 xor eax, eax
loc_004AEFE9:
    Push(c, 0x0u);  // 004AEFE9 push 0x00
    Push(c, c.eax);  // 004AEFEB push eax
    Push(c, c.esi);  // 004AEFEC push esi
    Push(c, 0x0u);  // 004AEFED push 0x00
    Push(c, 0x0u);  // 004AEFEF push 0x00
    Push(c, 0x0u);  // 004AEFF1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AEFF9);  // 004AEFF3 call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 004AEFF9 mov ecx, [esp+0x58]
    c.eax = 0u;  // 004AEFFD xor eax, eax
    c.esp = c.esp + 0x18u;  // 004AEFFF add esp, 0x18
    c.esi = 0u;  // 004AF002 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004AF006 setnle al
    if (c.eax == 0) goto loc_004AF051;  // 004AF00B jz 0x004AF051
    c.ecx = c.ecx;  // 004AF00D lea ecx, [ecx]
loc_004AF010:
    if (c.esi < c.ecx) {  // 004AF012 jnb 0x004AF01D
        c.eax = R32(c.esp + 0x38u);  // 004AF014 mov eax, [esp+0x38]
        c.eax = c.eax + c.esi * 4;  // 004AF018 lea eax, [eax+esi*4]
        goto loc_004AF035;  // 004AF01B jmp 0x004AF035
    }
    c.eax = c.esi + 0x1u;  // 004AF01D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004AF020 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004AF023 push ecx
    Push(c, c.eax);  // 004AF024 push eax
    c.ecx = c.esp + 0x40u;  // 004AF025 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x004AF02E);  // 004AF029 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 004AF02E mov edx, [esp+0x38]
    c.eax = c.edx + c.esi * 4;  // 004AF032 lea eax, [edx+esi*4]
loc_004AF035:
    c.eax = R32(c.eax);  // 004AF035 mov eax, [eax]
    Push(c, c.eax);  // 004AF037 push eax
    CallAt(c, R32(0x922540u), 0x004AF03E);  // 004AF038 call [0x00922540]
    c.ecx = R32(c.esp + 0x44u);  // 004AF03E mov ecx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 004AF042 add esp, 0x04
    c.esi = c.esi + 1u;  // 004AF045 inc esi
    c.eax = 0u;  // 004AF046 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004AF04A setl al
    if (c.eax != 0) goto loc_004AF010;  // 004AF04F jnz 0x004AF010
loc_004AF051:
    Push(c, c.ecx);  // 004AF051 push ecx
    c.eax = c.esp;  // 004AF052 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AF054 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 004AF058 mov [eax], ebx
    CallAt(c, 0x00479410, 0x004AF05F);  // 004AF05A call 0x00479410
    c.eax = R32(0x921D04u);  // 004AF05F mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004AF064 add esp, 0x04
    if (c.eax != 0) {  // 004AF069 jz 0x004AF070
        c.eax = c.eax + 0x4u;  // 004AF06B add eax, 0x04
        goto loc_004AF072;  // 004AF06E jmp 0x004AF072
    }
    c.eax = 0u;  // 004AF070 xor eax, eax
loc_004AF072:
    c.esi = R32(c.eax);  // 004AF072 mov esi, [eax]
    Push(c, 0xCu);  // 004AF074 push 0x0C
    CallAt(c, R32(0x922928u), 0x004AF07C);  // 004AF076 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AF07C add esp, 0x04
    if (c.eax != 0) {  // 004AF081 jz 0x004AF095
        W32(c.eax, 0x7F5BA0u);  // 004AF083 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4AD1C0u);  // 004AF089 mov dword ptr [eax+0x04], 0x4AD1C0
        W32(c.eax + 0x8u, c.esi);  // 004AF090 mov [eax+0x08], esi
        goto loc_004AF097;  // 004AF093 jmp 0x004AF097
    }
    c.eax = 0u;  // 004AF095 xor eax, eax
loc_004AF097:
    Push(c, 0x0u);  // 004AF097 push 0x00
    Push(c, c.eax);  // 004AF099 push eax
    Push(c, c.esi);  // 004AF09A push esi
    Push(c, 0x0u);  // 004AF09B push 0x00
    Push(c, 0x0u);  // 004AF09D push 0x00
    Push(c, 0x0u);  // 004AF09F push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AF0A7);  // 004AF0A1 call [0x0092216C]
    c.eax = R32(c.esp + 0x50u);  // 004AF0A7 mov eax, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 004AF0AB add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 004AF0B0 mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != 0) {  // 004AF0B8 jz 0x004AF0C3
        Push(c, c.eax);  // 004AF0BA push eax
        CallAt(c, 0x002F5E10, 0x004AF0C0);  // 004AF0BB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004AF0C0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 004AF0C3 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 004AF0C7 pop edi
    c.esi = Pop(c);  // 004AF0C8 pop esi
    c.ebp = Pop(c);  // 004AF0C9 pop ebp
    W32(c.fs_base, c.ecx);  // 004AF0CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004AF0D1 pop ebx
    c.esp = c.esp + 0x64u;  // 004AF0D2 add esp, 0x64
    return Ret(c);  // 004AF0D5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004940D0) { decomp::BroLvl_oran_Event4Hangar3(ctx); }
DECOMP_FUNC(0049DA00) { decomp::BroLvl_oran_EndOn_Slot_D91E5C5B_tag_gunner(ctx); }
DECOMP_FUNC(0049F720) { decomp::BroLvl_oran_Event3DiningRoom(ctx); }
DECOMP_FUNC(004A04B0) { decomp::BroLvl_oran_Event4Hangar1Stairs(ctx); }
DECOMP_FUNC(004A3900) { decomp::BroLvl_oran_Event3BreachOffice(ctx); }
DECOMP_FUNC(004AD970) { decomp::BroLvl_oran_Event4Hangar4(ctx); }
