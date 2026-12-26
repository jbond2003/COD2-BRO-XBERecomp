// script / KASSPASS mission section, agent 2 round 44: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasserine_pass_SpawnConvoyGroup (00514FB0): calls the script interface's GScr_GetVehicleNode ("targetname"), PtrVector_PushBack_PROLOGUE, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, PtrVector_PushBack_PROLOGUE, DynArray_ReserveString_PROLOGUE ("_convoy_group", "_convoy_vehicle_"), Scr_HashScriptString, BroLvl_kasspass_HashMapSetString, ScrString_CopyAppendInt ("null"), DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetAngles, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, ScrString_CopyAppendInt, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetAngles, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's ScrEnt_SetGroupname, the script interface's ScrEnt_SetScriptNoteworthy, Scr_StartThread_ent_str_str_PROLOGUE ("stuart", "v_stuart_lean", "tag_guncoax"), the script interface's ScrIface_Alloc, the script interface's ScrIface_Alloc ("willyjeep_nogun", "willyjeep"), the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_PushBack, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrField_h147beb00, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_AttachPath, Scr_Wait (2 times), DynArray_Resize, the script interface's GScr_Vehicle_StartPath, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Free (6 times) (notify hashes 0xFFFFFFFF, 0xE8FD47E0); sets to 1 the bytes +0xC0, +0xC0 of an object it holds (the level object for a notify); threads of BroScr_TankInit_4, BroLvl_kasserine_pass_AttachPlayerToVehicle, BroScr_WillyJeepSetup_2, BroLvl_kasserine_pass_AttachDriverPassenger, BroScr_VehicleDeadStop; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_SpawnConvoyGroup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00514FB0 push 0xFFFFFFFF
    Push(c, 0x3482ECu);  // 00514FB2 push 0x3482EC
    c.eax = R32(c.fs_base);  // 00514FB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00514FBD push eax
    W32(c.fs_base, c.esp);  // 00514FBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA8u;  // 00514FC5 sub esp, 0xA8
    Push(c, c.ebx);  // 00514FCB push ebx
    Push(c, c.ebp);  // 00514FCC push ebp
    Push(c, c.esi);  // 00514FCD push esi
    Push(c, c.edi);  // 00514FCE push edi
    c.ebx = 0u;  // 00514FCF xor ebx, ebx
    W32(c.esp + 0xC0u, c.ebx);  // 00514FD1 mov [esp+0xC0], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00514FD8 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00514FDC mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00514FE0 mov [esp+0x1C], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00514FE4 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00514FE8 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00514FEC mov [esp+0x40], ebx
    Push(c, 0x82DDA8u);  // 00514FF0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00514FF5 lea ecx, [esp+0x14]
    W8(c.esp + 0xC4u, uint8_t(0x4u));  // 00514FF9 mov byte ptr [esp+0xC4], 0x04
    CallAt(c, 0x0011EB50, 0x00515006);  // 00515001 call 0x0011EB50
    Push(c, c.ebx);  // 00515006 push ebx
    Push(c, c.ebx);  // 00515007 push ebx
    c.eax = c.esp + 0x18u;  // 00515008 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051500C push eax
    c.ecx = c.esp + 0x10Cu;  // 0051500D lea ecx, [esp+0x10C]
    Push(c, c.ecx);  // 00515014 push ecx
    W8(c.esp + 0xD0u, uint8_t(0x5u));  // 00515015 mov byte ptr [esp+0xD0], 0x05
    CallAt(c, R32(0x9221D0u), 0x00515023);  // 0051501D call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00515023 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00515026 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0051502A mov esi, eax
    W8(c.esp + 0xC0u, uint8_t(0x4u));  // 0051502C mov byte ptr [esp+0xC0], 0x04
    CallAt(c, 0x0011D640, 0x00515039);  // 00515034 call 0x0011D640
    c.ebp = R32(c.esp + 0xFCu);  // 00515039 mov ebp, [esp+0xFC]
    c.eax = 0u;  // 00515040 xor eax, eax
    W32(c.esp + 0x10u, c.esi);  // 00515042 mov [esp+0x10], esi
    c.esi = 0u;  // 00515046 xor esi, esi
    c.edi = c.ebp - 0x1u;  // 00515048 lea edi, [ebp-0x01]
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 0051504D setnle al
    if (c.eax == c.ebx) goto loc_005150DF;  // 00515052 jz 0x005150DF
    SetLow8(c.ebx, 0x6u);  // 00515058 mov bl, 0x06
    c.ebx = c.ebx;  // 0051505A lea ebx, [ebx]
loc_00515060:
    c.edx = c.esp + 0x10u;  // 00515060 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00515064 push edx
    c.ecx = c.esp + 0x18u;  // 00515065 lea ecx, [esp+0x18]
    CallAt(c, 0x0045C550, 0x0051506E);  // 00515069 call 0x0045C550
    Push(c, 0x82DDA8u);  // 0051506E push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 00515073 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0051507C);  // 00515077 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 0051507C lea eax, [esp+0x44]
    Push(c, c.eax);  // 00515080 push eax
    c.ecx = c.esp + 0x14u;  // 00515081 lea ecx, [esp+0x14]
    W8(c.esp + 0xC4u, uint8_t((c.ebx & 0xFF)));  // 00515085 mov byte ptr [esp+0xC4], bl
    CallAt(c, 0x00119BE0, 0x00515091);  // 0051508C call 0x00119BE0
    Push(c, 0x0u);  // 00515091 push 0x00
    Push(c, 0x0u);  // 00515093 push 0x00
    c.ecx = c.esp + 0x28u;  // 00515095 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00515099 push ecx
    Push(c, c.eax);  // 0051509A push eax
    W8(c.esp + 0xD0u, uint8_t(0x7u));  // 0051509B mov byte ptr [esp+0xD0], 0x07
    CallAt(c, R32(0x9221D0u), 0x005150A9);  // 005150A3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005150A9 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 005150AC lea ecx, [esp+0x44]
    W32(c.esp + 0x10u, c.eax);  // 005150B0 mov [esp+0x10], eax
    W8(c.esp + 0xC0u, uint8_t((c.ebx & 0xFF)));  // 005150B4 mov byte ptr [esp+0xC0], bl
    CallAt(c, 0x0011D640, 0x005150C0);  // 005150BB call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005150C0 lea ecx, [esp+0x20]
    W8(c.esp + 0xC0u, uint8_t(0x4u));  // 005150C4 mov byte ptr [esp+0xC0], 0x04
    CallAt(c, 0x0011D640, 0x005150D1);  // 005150CC call 0x0011D640
    c.esi = c.esi + 1u;  // 005150D1 inc esi
    c.eax = 0u;  // 005150D2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005150D6 setl al
    if (c.eax != 0) goto loc_00515060;  // 005150DB jnz 0x00515060
    c.ebx = 0u;  // 005150DD xor ebx, ebx
loc_005150DF:
    c.edx = c.esp + 0x10u;  // 005150DF lea edx, [esp+0x10]
    Push(c, c.edx);  // 005150E3 push edx
    c.ecx = c.esp + 0x18u;  // 005150E4 lea ecx, [esp+0x18]
    CallAt(c, 0x0045C550, 0x005150ED);  // 005150E8 call 0x0045C550
    Push(c, 0x80179Cu);  // 005150ED push 0x80179C
    c.eax = c.esp + 0x104u;  // 005150F2 lea eax, [esp+0x104]
    Push(c, c.eax);  // 005150F9 push eax
    c.ecx = c.esp + 0x54u;  // 005150FA lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005150FE push ecx
    CallAt(c, 0x0011EEC0, 0x00515104);  // 005150FF call 0x0011EEC0
    Push(c, 0x801948u);  // 00515104 push 0x801948
    c.edx = c.esp + 0x110u;  // 00515109 lea edx, [esp+0x110]
    Push(c, c.edx);  // 00515110 push edx
    c.eax = c.esp + 0x5Cu;  // 00515111 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00515115 push eax
    W8(c.esp + 0xD8u, uint8_t(0x8u));  // 00515116 mov byte ptr [esp+0xD8], 0x08
    CallAt(c, 0x0011EEC0, 0x00515123);  // 0051511E call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 00515123 add esp, 0x18
    c.eax = 0u;  // 00515126 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0051512A setnle al
    W8(c.esp + 0xC0u, uint8_t(0x9u));  // 0051512D mov byte ptr [esp+0xC0], 0x09
    if (c.eax == c.ebx) goto loc_00515687;  // 00515137 jz 0x00515687
    c.edi = 0x1u;  // 0051513D mov edi, 0x01
loc_00515142:
    Push(c, 0x0u);  // 00515142 push 0x00
    c.ecx = c.esp + 0x28u;  // 00515144 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D5D0, 0x0051514D);  // 00515148 call 0x0011D5D0
    Push(c, 0x0u);  // 0051514D push 0x00
    c.ecx = c.esp + 0x2Cu;  // 0051514F lea ecx, [esp+0x2C]
    W8(c.esp + 0xC4u, uint8_t(0xAu));  // 00515153 mov byte ptr [esp+0xC4], 0x0A
    CallAt(c, 0x0011D5D0, 0x00515160);  // 0051515B call 0x0011D5D0
    c.ecx = R32(0x922EC0u);  // 00515160 mov ecx, [0x00922EC0]
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00515166 mov dl, byte ptr [0x00922ED0]
    W32(c.esp + 0x2Cu, c.ecx);  // 0051516C mov [esp+0x2C], ecx
    W8(c.esp + 0x30u, uint8_t((c.edx & 0xFF)));  // 00515170 mov byte ptr [esp+0x30], dl
    c.eax = c.edi - 0x1u;  // 00515174 lea eax, [edi-0x01]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0xC0u, uint8_t(0xBu));  // 00515179 mov byte ptr [esp+0xC0], 0x0B
    if (ua < ub) {  // 00515181 jnb 0x0051518E
        c.eax = R32(c.esp + 0xF4u);  // 00515183 mov eax, [esp+0xF4]
        c.eax = c.eax + c.ebx;  // 0051518A add eax, ebx
        goto loc_005151B0;  // 0051518C jmp 0x005151B0
    }
    c.ecx = c.edi + 0x3u;  // 0051518E lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00515191 push ecx
    Push(c, c.edi);  // 00515192 push edi
    c.ecx = c.esp + 0xFCu;  // 00515193 lea ecx, [esp+0xFC]
    CallAt(c, 0x0045C2E0, 0x0051519F);  // 0051519A call 0x0045C2E0
    c.edx = R32(c.esp + 0xF4u);  // 0051519F mov edx, [esp+0xF4]
    c.ebp = R32(c.esp + 0xFCu);  // 005151A6 mov ebp, [esp+0xFC]
    c.eax = c.ebx + c.edx * 1;  // 005151AD lea eax, [ebx+edx*1]
loc_005151B0:
    Push(c, c.eax);  // 005151B0 push eax
    c.eax = c.esp + 0x48u;  // 005151B1 lea eax, [esp+0x48]
    Push(c, c.eax);  // 005151B5 push eax
    CallAt(c, 0x0011D8B0, 0x005151BB);  // 005151B6 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 005151BB add esp, 0x08
    c.ecx = c.esp + 0x44u;  // 005151BE lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005151C2 push ecx
    c.ecx = c.esp + 0xD0u;  // 005151C3 lea ecx, [esp+0xD0]
    CallAt(c, 0x0052F6A0, 0x005151CF);  // 005151CA call 0x0052F6A0
    c.esi = c.eax;  // 005151CF mov esi, eax
    Push(c, c.esi);  // 005151D1 push esi
    c.ecx = c.esp + 0x28u;  // 005151D2 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D600, 0x005151DB);  // 005151D6 call 0x0011D600
    c.edx = c.esi + 0x4u;  // 005151DB lea edx, [esi+0x04]
    Push(c, c.edx);  // 005151DE push edx
    c.ecx = c.esp + 0x2Cu;  // 005151DF lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D600, 0x005151E8);  // 005151E3 call 0x0011D600
    c.eax = R32(c.esi + 0x8u);  // 005151E8 mov eax, [esi+0x08]
    W32(c.esp + 0x2Cu, c.eax);  // 005151EB mov [esp+0x2C], eax
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0xCu)));  // 005151EF mov cl, byte ptr [esi+0x0C]
    c.edx = c.esp + 0x24u;  // 005151F2 lea edx, [esp+0x24]
    Push(c, 0x801940u);  // 005151F6 push 0x801940
    Push(c, c.edx);  // 005151FB push edx
    W8(c.esp + 0x38u, uint8_t((c.ecx & 0xFF)));  // 005151FC mov byte ptr [esp+0x38], cl
    CallAt(c, 0x0011D7C0, 0x00515205);  // 00515200 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00515205 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0051520A jz 0x00515233
        c.ecx = c.esp + 0x28u;  // 0051520C lea ecx, [esp+0x28]
        W8(c.esp + 0xC0u, uint8_t(0xCu));  // 00515210 mov byte ptr [esp+0xC0], 0x0C
        CallAt(c, 0x0011D640, 0x0051521D);  // 00515218 call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 0051521D lea ecx, [esp+0x24]
        W8(c.esp + 0xC0u, uint8_t(0x9u));  // 00515221 mov byte ptr [esp+0xC0], 0x09
        CallAt(c, 0x0011D640, 0x0051522E);  // 00515229 call 0x0011D640
        goto loc_0051566F;  // 0051522E jmp 0x0051566F
    }
    c.eax = R32(c.esp + 0x104u);  // 00515233 mov eax, [esp+0x104]
    if (c.eax == 0) goto loc_00515347;  // 0051523C jz 0x00515347
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 00515242 mov al, byte ptr [esp+0x30]
    if ((c.eax & 0xFF) == 0) goto loc_00515347;  // 00515248 jz 0x00515347
    c.eax = c.edi - 0x1u;  // 0051524E lea eax, [edi-0x01]
    Push(c, c.eax);  // 00515251 push eax
    c.ecx = c.esp + 0x4Cu;  // 00515252 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00515256 push ecx
    c.edx = c.esp + 0x18u;  // 00515257 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051525B push edx
    CallAt(c, 0x0011B1C0, 0x00515261);  // 0051525C call 0x0011B1C0
    c.esp = c.esp + 0xCu;  // 00515261 add esp, 0x0C
    c.esi = c.eax;  // 00515264 mov esi, eax
    c.ecx = R32(c.esp + 0x1Cu);  // 00515266 mov ecx, [esp+0x1C]
    c.eax = c.edi - 0x1u;  // 0051526A lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0xC0u, uint8_t(0xDu));  // 0051526F mov byte ptr [esp+0xC0], 0x0D
    if (ua < ub) {  // 00515277 jnb 0x00515282
        c.eax = R32(c.esp + 0x14u);  // 00515279 mov eax, [esp+0x14]
        c.ebp = c.ebx + c.eax * 1;  // 0051527D lea ebp, [ebx+eax*1]
        goto loc_00515297;  // 00515280 jmp 0x00515297
    }
    c.ecx = c.edi + 0x3u;  // 00515282 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00515285 push ecx
    Push(c, c.edi);  // 00515286 push edi
    c.ecx = c.esp + 0x1Cu;  // 00515287 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C4A0, 0x00515290);  // 0051528B call 0x0045C4A0
    c.edx = R32(c.esp + 0x14u);  // 00515290 mov edx, [esp+0x14]
    c.ebp = c.ebx + c.edx * 1;  // 00515294 lea ebp, [ebx+edx*1]
loc_00515297:
    c.eax = R32(c.ebp);  // 00515297 mov eax, [ebp]
    Push(c, c.eax);  // 0051529A push eax
    c.ecx = c.esp + 0xB0u;  // 0051529B lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 005152A2 push ecx
    CallAt(c, R32(0x922AF8u), 0x005152A9);  // 005152A3 call [0x00922AF8]
    c.edx = R32(c.eax);  // 005152A9 mov edx, [eax]
    W32(c.esp + 0x84u, c.edx);  // 005152AB mov [esp+0x84], edx
    c.ecx = R32(c.eax + 0x4u);  // 005152B2 mov ecx, [eax+0x04]
    W32(c.esp + 0x88u, c.ecx);  // 005152B5 mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x8u);  // 005152BC mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x24u);  // 005152BF mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 005152C3 lea eax, [edi-0x01]
    c.esp = c.esp + 0x8u;  // 005152C6 add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x84u, c.edx);  // 005152CB mov [esp+0x84], edx
    if (ua >= ub) {  // 005152D2 jb 0x005152E9
        c.eax = c.edi + 0x3u;  // 005152D4 lea eax, [edi+0x03]
        Push(c, c.eax);  // 005152D7 push eax
        Push(c, c.edi);  // 005152D8 push edi
        c.ecx = c.esp + 0x1Cu;  // 005152D9 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C4A0, 0x005152E2);  // 005152DD call 0x0045C4A0
        c.ecx = R32(c.esp + 0x14u);  // 005152E2 mov ecx, [esp+0x14]
        c.ebp = c.ebx + c.ecx * 1;  // 005152E6 lea ebp, [ebx+ecx*1]
    }
    c.edx = R32(c.ebp);  // 005152E9 mov edx, [ebp]
    Push(c, c.edx);  // 005152EC push edx
    c.eax = c.esp + 0x8Cu;  // 005152ED lea eax, [esp+0x8C]
    Push(c, c.eax);  // 005152F4 push eax
    CallAt(c, R32(0x922AF0u), 0x005152FB);  // 005152F5 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 005152FB mov ecx, [eax]
    W32(c.esp + 0x78u, c.ecx);  // 005152FD mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x4u);  // 00515301 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x10Cu);  // 00515304 mov ecx, [esp+0x10C]
    Push(c, c.ecx);  // 0051530B push ecx
    W32(c.esp + 0x80u, c.edx);  // 0051530C mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 00515313 mov eax, [eax+0x08]
    c.edx = c.esp + 0x88u;  // 00515316 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0051531D push edx
    W32(c.esp + 0x88u, c.eax);  // 0051531E mov [esp+0x88], eax
    c.eax = c.esp + 0x80u;  // 00515325 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0051532C push eax
    c.ecx = c.esp + 0x3Cu;  // 0051532D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00515331 push ecx
    c.edx = c.esp + 0x3Cu;  // 00515332 lea edx, [esp+0x3C]
    Push(c, c.esi);  // 00515336 push esi
    Push(c, c.edx);  // 00515337 push edx
    CallAt(c, R32(0x9222FCu), 0x0051533E);  // 00515338 call [0x009222FC]
    c.ecx = c.esp + 0x30u;  // 0051533E lea ecx, [esp+0x30]
    goto loc_00515423;  // 00515342 jmp 0x00515423
loc_00515347:
    c.eax = c.edi - 0x1u;  // 00515347 lea eax, [edi-0x01]
    Push(c, c.eax);  // 0051534A push eax
    c.ecx = c.esp + 0x4Cu;  // 0051534B lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0051534F push ecx
    c.edx = c.esp + 0x58u;  // 00515350 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00515354 push edx
    CallAt(c, 0x0011B1C0, 0x0051535A);  // 00515355 call 0x0011B1C0
    c.esp = c.esp + 0xCu;  // 0051535A add esp, 0x0C
    c.esi = c.eax;  // 0051535D mov esi, eax
    c.ecx = R32(c.esp + 0x1Cu);  // 0051535F mov ecx, [esp+0x1C]
    c.eax = c.edi - 0x1u;  // 00515363 lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0xC0u, uint8_t(0xEu));  // 00515368 mov byte ptr [esp+0xC0], 0x0E
    if (ua < ub) {  // 00515370 jnb 0x0051537B
        c.eax = R32(c.esp + 0x14u);  // 00515372 mov eax, [esp+0x14]
        c.ebp = c.ebx + c.eax * 1;  // 00515376 lea ebp, [ebx+eax*1]
        goto loc_00515390;  // 00515379 jmp 0x00515390
    }
    c.ecx = c.edi + 0x3u;  // 0051537B lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0051537E push ecx
    Push(c, c.edi);  // 0051537F push edi
    c.ecx = c.esp + 0x1Cu;  // 00515380 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C4A0, 0x00515389);  // 00515384 call 0x0045C4A0
    c.edx = R32(c.esp + 0x14u);  // 00515389 mov edx, [esp+0x14]
    c.ebp = c.ebx + c.edx * 1;  // 0051538D lea ebp, [ebx+edx*1]
loc_00515390:
    c.eax = R32(c.ebp);  // 00515390 mov eax, [ebp]
    Push(c, c.eax);  // 00515393 push eax
    c.ecx = c.esp + 0xA4u;  // 00515394 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 0051539B push ecx
    CallAt(c, R32(0x922AF8u), 0x005153A2);  // 0051539C call [0x00922AF8]
    c.edx = R32(c.eax);  // 005153A2 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 005153A4 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 005153A8 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 005153AB mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 005153AF mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x24u);  // 005153B2 mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 005153B6 lea eax, [edi-0x01]
    c.esp = c.esp + 0x8u;  // 005153B9 add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x60u, c.edx);  // 005153BE mov [esp+0x60], edx
    if (ua >= ub) {  // 005153C2 jb 0x005153D9
        c.eax = c.edi + 0x3u;  // 005153C4 lea eax, [edi+0x03]
        Push(c, c.eax);  // 005153C7 push eax
        Push(c, c.edi);  // 005153C8 push edi
        c.ecx = c.esp + 0x1Cu;  // 005153C9 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C4A0, 0x005153D2);  // 005153CD call 0x0045C4A0
        c.ecx = R32(c.esp + 0x14u);  // 005153D2 mov ecx, [esp+0x14]
        c.ebp = c.ebx + c.ecx * 1;  // 005153D6 lea ebp, [ebx+ecx*1]
    }
    c.edx = R32(c.ebp);  // 005153D9 mov edx, [ebp]
    Push(c, c.edx);  // 005153DC push edx
    c.eax = c.esp + 0x98u;  // 005153DD lea eax, [esp+0x98]
    Push(c, c.eax);  // 005153E4 push eax
    CallAt(c, R32(0x922AF0u), 0x005153EB);  // 005153E5 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 005153EB mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 005153ED mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005153F1 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005153F4 push 0x00
    W32(c.esp + 0x74u, c.edx);  // 005153F6 mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 005153FA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 005153FD lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00515401 push ecx
    c.edx = c.esp + 0x74u;  // 00515402 lea edx, [esp+0x74]
    Push(c, c.edx);  // 00515406 push edx
    W32(c.esp + 0x80u, c.eax);  // 00515407 mov [esp+0x80], eax
    c.eax = c.esp + 0x3Cu;  // 0051540E lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00515412 push eax
    c.ecx = c.esp + 0x3Cu;  // 00515413 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00515417 push esi
    Push(c, c.ecx);  // 00515418 push ecx
    CallAt(c, R32(0x9222FCu), 0x0051541F);  // 00515419 call [0x009222FC]
    c.ecx = c.esp + 0x70u;  // 0051541F lea ecx, [esp+0x70]
loc_00515423:
    c.esi = c.eax;  // 00515423 mov esi, eax
    c.esp = c.esp + 0x20u;  // 00515425 add esp, 0x20
    W8(c.esp + 0xC0u, uint8_t(0xBu));  // 00515428 mov byte ptr [esp+0xC0], 0x0B
    W32(c.esp + 0x20u, c.esi);  // 00515430 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00515439);  // 00515434 call 0x0011D640
    Push(c, c.ecx);  // 00515439 push ecx
    c.edx = c.esp + 0x50u;  // 0051543A lea edx, [esp+0x50]
    c.ecx = c.esp;  // 0051543E mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00515440 mov [esp+0x38], esp
    Push(c, c.edx);  // 00515444 push edx
    CallAt(c, 0x0011D5E0, 0x0051544A);  // 00515445 call 0x0011D5E0
    Push(c, c.esi);  // 0051544A push esi
    CallAt(c, R32(0x922C1Cu), 0x00515451);  // 0051544B call [0x00922C1C]
    c.esp = c.esp + 0x4u;  // 00515451 add esp, 0x04
    c.eax = c.esp + 0x2Cu;  // 00515454 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00515458 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0051545A mov [esp+0x38], esp
    Push(c, c.eax);  // 0051545E push eax
    CallAt(c, 0x0011D5E0, 0x00515464);  // 0051545F call 0x0011D5E0
    Push(c, c.esi);  // 00515464 push esi
    CallAt(c, R32(0x922C2Cu), 0x0051546B);  // 00515465 call [0x00922C2C]
    c.ecx = c.esp + 0x30u;  // 0051546B lea ecx, [esp+0x30]
    Push(c, 0x800940u);  // 0051546F push 0x800940
    Push(c, c.ecx);  // 00515474 push ecx
    CallAt(c, 0x0011D7C0, 0x0051547A);  // 00515475 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0051547A add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_00515515;  // 0051547F jz 0x00515515
    c.edx = c.esp + 0x24u;  // 00515485 lea edx, [esp+0x24]
    Push(c, 0x801714u);  // 00515489 push 0x801714
    Push(c, c.edx);  // 0051548E push edx
    CallAt(c, 0x0011D7C0, 0x00515494);  // 0051548F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00515494 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00515515;  // 00515499 jnz 0x00515515
    Push(c, 0x838714u);  // 0051549B push 0x838714
    c.ecx = c.esp + 0x58u;  // 005154A0 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x005154A9);  // 005154A4 call 0x0011EB50
    Push(c, c.eax);  // 005154A9 push eax
    Push(c, 0x922E90u);  // 005154AA push 0x922E90
    Push(c, c.ecx);  // 005154AF push ecx
    c.eax = c.esp;  // 005154B0 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005154B2 mov [esp+0x40], esp
    Push(c, 0x167DC0u);  // 005154B6 push 0x167DC0
    Push(c, 0x0u);  // 005154BB push 0x00
    Push(c, 0x0u);  // 005154BD push 0x00
    Push(c, 0x0u);  // 005154BF push 0x00
    Push(c, 0x0u);  // 005154C1 push 0x00
    W8(c.esp + 0xE0u, uint8_t(0xFu));  // 005154C3 mov byte ptr [esp+0xE0], 0x0F
    W32(c.eax, c.esi);  // 005154CB mov [eax], esi
    CallAt(c, 0x0045AFF0, 0x005154D2);  // 005154CD call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 005154D2 add esp, 0x20
    c.ecx = c.esp + 0x54u;  // 005154D5 lea ecx, [esp+0x54]
    W8(c.esp + 0xC0u, uint8_t(0xBu));  // 005154D9 mov byte ptr [esp+0xC0], 0x0B
    CallAt(c, 0x0011D640, 0x005154E6);  // 005154E1 call 0x0011D640
    Push(c, 0x10u);  // 005154E6 push 0x10
    CallAt(c, R32(0x922928u), 0x005154EE);  // 005154E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005154EE add esp, 0x04
    if (c.eax == 0) goto loc_00515595;  // 005154F3 jz 0x00515595
    W32(c.eax, 0x7F4A1Cu);  // 005154F9 mov dword ptr [eax], 0x7F4A1C
    W32(c.eax + 0x4u, 0x5139F0u);  // 005154FF mov dword ptr [eax+0x04], 0x5139F0
    W32(c.eax + 0x8u, c.esi);  // 00515506 mov [eax+0x08], esi
    c.ecx = R32(c.esp + 0x2Cu);  // 00515509 mov ecx, [esp+0x2C]
    W32(c.eax + 0xCu, c.ecx);  // 0051550D mov [eax+0x0C], ecx
    goto loc_00515597;  // 00515510 jmp 0x00515597
loc_00515515:
    c.edx = c.esp + 0x28u;  // 00515515 lea edx, [esp+0x28]
    Push(c, 0x800910u);  // 00515519 push 0x800910
    Push(c, c.edx);  // 0051551E push edx
    CallAt(c, 0x0011D7C0, 0x00515524);  // 0051551F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00515524 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00515529 jnz 0x00515541
        c.eax = c.esp + 0x28u;  // 0051552B lea eax, [esp+0x28]
        Push(c, 0x7F4948u);  // 0051552F push 0x7F4948
        Push(c, c.eax);  // 00515534 push eax
        CallAt(c, 0x0011D7C0, 0x0051553A);  // 00515535 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0051553A add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_005155AA;  // 0051553F jz 0x005155AA
    }
    Push(c, 0xCu);  // 00515541 push 0x0C
    CallAt(c, R32(0x922928u), 0x00515549);  // 00515543 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00515549 add esp, 0x04
    if (c.eax != 0) {  // 0051554E jz 0x00515562
        W32(c.eax, 0x7F5BA0u);  // 00515550 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x153ED0u);  // 00515556 mov dword ptr [eax+0x04], 0x153ED0
        W32(c.eax + 0x8u, c.esi);  // 0051555D mov [eax+0x08], esi
        goto loc_00515564;  // 00515560 jmp 0x00515564
    }
    c.eax = 0u;  // 00515562 xor eax, eax
loc_00515564:
    Push(c, 0x0u);  // 00515564 push 0x00
    Push(c, c.eax);  // 00515566 push eax
    Push(c, c.esi);  // 00515567 push esi
    Push(c, 0x0u);  // 00515568 push 0x00
    Push(c, 0x0u);  // 0051556A push 0x00
    Push(c, 0x0u);  // 0051556C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00515574);  // 0051556E call [0x0092216C]
    Push(c, 0xCu);  // 00515574 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051557C);  // 00515576 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0051557C add esp, 0x1C
    if (c.eax == 0) goto loc_00515595;  // 00515581 jz 0x00515595
    W32(c.eax, 0x7F5BA0u);  // 00515583 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x513410u);  // 00515589 mov dword ptr [eax+0x04], 0x513410
    W32(c.eax + 0x8u, c.esi);  // 00515590 mov [eax+0x08], esi
    goto loc_00515597;  // 00515593 jmp 0x00515597
loc_00515595:
    c.eax = 0u;  // 00515595 xor eax, eax
loc_00515597:
    Push(c, 0x0u);  // 00515597 push 0x00
    Push(c, c.eax);  // 00515599 push eax
    Push(c, c.esi);  // 0051559A push esi
    Push(c, 0x0u);  // 0051559B push 0x00
    Push(c, 0x0u);  // 0051559D push 0x00
    Push(c, 0x0u);  // 0051559F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005155A7);  // 005155A1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005155A7 add esp, 0x18
loc_005155AA:
    c.ecx = c.esp + 0x20u;  // 005155AA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005155AE push ecx
    c.ecx = c.esp + 0x3Cu;  // 005155AF lea ecx, [esp+0x3C]
    CallAt(c, 0x00015B50, 0x005155B8);  // 005155B3 call 0x00015B50
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x108u)));  // 005155B8 mov al, byte ptr [esp+0x108]
    if ((c.eax & 0xFF) == 0) goto loc_005155F9;  // 005155C1 jz 0x005155F9
    Push(c, 0xCu);  // 005155C3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005155CB);  // 005155C5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005155CB add esp, 0x04
    if (c.eax != 0) {  // 005155D0 jz 0x005155E4
        W32(c.eax, 0x7F5BA0u);  // 005155D2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x153210u);  // 005155D8 mov dword ptr [eax+0x04], 0x153210
        W32(c.eax + 0x8u, c.esi);  // 005155DF mov [eax+0x08], esi
        goto loc_005155E6;  // 005155E2 jmp 0x005155E6
    }
    c.eax = 0u;  // 005155E4 xor eax, eax
loc_005155E6:
    Push(c, 0x0u);  // 005155E6 push 0x00
    Push(c, c.eax);  // 005155E8 push eax
    Push(c, c.esi);  // 005155E9 push esi
    Push(c, 0x0u);  // 005155EA push 0x00
    Push(c, 0x0u);  // 005155EC push 0x00
    Push(c, 0x0u);  // 005155EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005155F6);  // 005155F0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005155F6 add esp, 0x18
loc_005155F9:
    Push(c, c.ecx);  // 005155F9 push ecx
    c.eax = c.esp;  // 005155FA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005155FC mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00515600 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x00515607);  // 00515602 call 0x0012DA10
    c.edx = uint32_t(R8(c.esp + 0x10Cu));  // 00515607 movzx edx, byte ptr [esp+0x10C]
    c.ecx = R32(c.esp + 0x20u);  // 0051560F mov ecx, [esp+0x20]
    W32(c.eax, c.edx);  // 00515613 mov [eax], edx
    c.eax = c.edi - 0x1u;  // 00515615 lea eax, [edi-0x01]
    c.esp = c.esp + 0x4u;  // 00515618 add esp, 0x04
    if (c.eax >= c.ecx) {  // 0051561D jb 0x00515634
        c.eax = c.edi + 0x3u;  // 0051561F lea eax, [edi+0x03]
        Push(c, c.eax);  // 00515622 push eax
        Push(c, c.edi);  // 00515623 push edi
        c.ecx = c.esp + 0x1Cu;  // 00515624 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C4A0, 0x0051562D);  // 00515628 call 0x0045C4A0
        c.ecx = R32(c.esp + 0x14u);  // 0051562D mov ecx, [esp+0x14]
        c.ebp = c.ebx + c.ecx * 1;  // 00515631 lea ebp, [ebx+ecx*1]
    }
    Push(c, c.ebp);  // 00515634 push ebp
    Push(c, c.esi);  // 00515635 push esi
    CallAt(c, R32(0x92287Cu), 0x0051563C);  // 00515636 call [0x0092287C]
    Push(c, 0x0u);  // 0051563C push 0x00
    CallAt(c, 0x0011E4F0, 0x00515643);  // 0051563E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00515643 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 00515646 lea ecx, [esp+0x28]
    W8(c.esp + 0xC0u, uint8_t(0x10u));  // 0051564A mov byte ptr [esp+0xC0], 0x10
    CallAt(c, 0x0011D640, 0x00515657);  // 00515652 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00515657 lea ecx, [esp+0x24]
    W8(c.esp + 0xC0u, uint8_t(0x9u));  // 0051565B mov byte ptr [esp+0xC0], 0x09
    CallAt(c, 0x0011D640, 0x00515668);  // 00515663 call 0x0011D640
    c.ebp = R32(c.esp + 0xFCu);  // 00515668 mov ebp, [esp+0xFC]
loc_0051566F:
    c.edi = c.edi + 1u;  // 0051566F inc edi
    c.eax = 0u;  // 00515670 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 00515672 add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 00515675 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebp)) ? 1u : 0u);  // 0051567A setl al
    if (c.eax != 0) goto loc_00515142;  // 0051567F jnz 0x00515142
    c.ebx = 0u;  // 00515685 xor ebx, ebx
loc_00515687:
    Push(c, c.ebx);  // 00515687 push ebx
    CallAt(c, 0x0011E4F0, 0x0051568D);  // 00515688 call 0x0011E4F0
    c.edx = R32(c.esp + 0x44u);  // 0051568D mov edx, [esp+0x44]
    c.eax = 0u;  // 00515691 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00515693 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00515698 setnle al
    if (c.eax == c.ebx) goto loc_0051575D;  // 0051569D jz 0x0051575D
    c.ebp = 0u;  // 005156A3 xor ebp, ebp
    c.esi = 0x1u;  // 005156A5 mov esi, 0x01
    c.ebx = c.ebx;  // 005156AA lea ebx, [ebx]
loc_005156B0:
    c.eax = R32(c.esp + 0x40u);  // 005156B0 mov eax, [esp+0x40]
    c.ebx = c.esi - 0x1u;  // 005156B4 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005156B9 jnb 0x005156C4
        c.eax = R32(c.esp + 0x38u);  // 005156BB mov eax, [esp+0x38]
        c.edi = c.eax + c.ebp * 1;  // 005156BF lea edi, [eax+ebp*1]
        goto loc_005156D9;  // 005156C2 jmp 0x005156D9
    }
    c.ecx = c.esi + 0x3u;  // 005156C4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005156C7 push ecx
    Push(c, c.esi);  // 005156C8 push esi
    c.ecx = c.esp + 0x40u;  // 005156C9 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x005156D2);  // 005156CD call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 005156D2 mov edx, [esp+0x38]
    c.edi = c.edx + c.ebp * 1;  // 005156D6 lea edi, [edx+ebp*1]
loc_005156D9:
    c.eax = R32(c.edi);  // 005156D9 mov eax, [edi]
    Push(c, c.eax);  // 005156DB push eax
    CallAt(c, R32(0x922880u), 0x005156E2);  // 005156DC call [0x00922880]
    c.eax = R32(c.esp + 0x44u);  // 005156E2 mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 005156E6 add esp, 0x04
    if (c.ebx >= c.eax) {  // 005156EB jb 0x00515702
        c.eax = c.esi + 0x3u;  // 005156ED lea eax, [esi+0x03]
        Push(c, c.eax);  // 005156F0 push eax
        Push(c, c.esi);  // 005156F1 push esi
        c.ecx = c.esp + 0x40u;  // 005156F2 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x005156FB);  // 005156F6 call 0x00015A90
        c.ecx = R32(c.esp + 0x38u);  // 005156FB mov ecx, [esp+0x38]
        c.edi = c.ecx + c.ebp * 1;  // 005156FF lea edi, [ecx+ebp*1]
    }
    c.edi = R32(c.edi);  // 00515702 mov edi, [edi]
    Push(c, 0xCu);  // 00515704 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051570C);  // 00515706 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051570C add esp, 0x04
    if (c.eax != 0) {  // 00515711 jz 0x00515725
        W32(c.eax, 0x7F5BA0u);  // 00515713 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4ED810u);  // 00515719 mov dword ptr [eax+0x04], 0x4ED810
        W32(c.eax + 0x8u, c.edi);  // 00515720 mov [eax+0x08], edi
        goto loc_00515727;  // 00515723 jmp 0x00515727
    }
    c.eax = 0u;  // 00515725 xor eax, eax
loc_00515727:
    Push(c, 0x0u);  // 00515727 push 0x00
    Push(c, c.eax);  // 00515729 push eax
    Push(c, c.edi);  // 0051572A push edi
    Push(c, 0x0u);  // 0051572B push 0x00
    Push(c, 0x0u);  // 0051572D push 0x00
    Push(c, 0x0u);  // 0051572F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00515737);  // 00515731 call [0x0092216C]
    Push(c, 0x0u);  // 00515737 push 0x00
    CallAt(c, 0x0011E4F0, 0x0051573E);  // 00515739 call 0x0011E4F0
    c.edi = R32(c.esp + 0x5Cu);  // 0051573E mov edi, [esp+0x5C]
    c.esp = c.esp + 0x1Cu;  // 00515742 add esp, 0x1C
    c.esi = c.esi + 1u;  // 00515745 inc esi
    c.eax = 0u;  // 00515746 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00515748 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0051574B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 00515750 setl al
    if (c.eax != 0) goto loc_005156B0;  // 00515755 jnz 0x005156B0
    c.ebx = 0u;  // 0051575B xor ebx, ebx
loc_0051575D:
    c.eax = R32(0x921DBCu);  // 0051575D mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00515764 jz 0x0051576B
        c.eax = c.eax + 0x4u;  // 00515766 add eax, 0x04
        goto loc_0051576D;  // 00515769 jmp 0x0051576D
    }
    c.eax = 0u;  // 0051576B xor eax, eax
loc_0051576D:
    c.eax = R32(c.eax);  // 0051576D mov eax, [eax]
    Push(c, 0xE8FD47E0u);  // 0051576F push 0xE8FD47E0
    Push(c, c.eax);  // 00515774 push eax
    CallAt(c, R32(0x9221A4u), 0x0051577B);  // 00515775 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0051577B add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 0051577E lea ecx, [esp+0x48]
    W8(c.esp + 0xC0u, uint8_t(0x8u));  // 00515782 mov byte ptr [esp+0xC0], 0x08
    CallAt(c, 0x0011D640, 0x0051578F);  // 0051578A call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 0051578F lea ecx, [esp+0x4C]
    W8(c.esp + 0xC0u, uint8_t(0x4u));  // 00515793 mov byte ptr [esp+0xC0], 0x04
    CallAt(c, 0x0011D640, 0x005157A0);  // 0051579B call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 005157A0 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0xC0u, uint8_t(0x3u));  // 005157A6 mov byte ptr [esp+0xC0], 0x03
    if (ua != ub) {  // 005157AE jz 0x005157B9
        Push(c, c.eax);  // 005157B0 push eax
        CallAt(c, 0x002F5E10, 0x005157B6);  // 005157B1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005157B6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x14u);  // 005157B9 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0xC0u, uint8_t(0x2u));  // 005157BF mov byte ptr [esp+0xC0], 0x02
    if (ua != ub) {  // 005157C7 jz 0x005157D2
        Push(c, c.eax);  // 005157C9 push eax
        CallAt(c, 0x002F5E10, 0x005157CF);  // 005157CA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005157CF add esp, 0x04
    }
    c.eax = R32(c.esp + 0xE0u);  // 005157D2 mov eax, [esp+0xE0]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0xC0u, uint8_t(0x11u));  // 005157DB mov byte ptr [esp+0xC0], 0x11
    if (ua != ub) {  // 005157E3 jz 0x005157EE
        Push(c, c.eax);  // 005157E5 push eax
        CallAt(c, 0x002F5E10, 0x005157EB);  // 005157E6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005157EB add esp, 0x04
    }
    c.ebx = R32(c.esp + 0xD4u);  // 005157EE mov ebx, [esp+0xD4]
    c.esi = R32(c.ebx);  // 005157F5 mov esi, [ebx]
    ua = c.esi; ub = c.ebx;
    W32(c.ebx, c.ebx);  // 005157F9 mov [ebx], ebx
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 005157FB mov byte ptr [esp+0xC0], 0x01
    W32(c.ebx + 0x4u, c.ebx);  // 00515803 mov [ebx+0x04], ebx
    if (ua == ub) goto loc_00515847;  // 00515806 jz 0x00515847
    goto loc_00515810;  // 00515808 jmp 0x00515810
loc_00515810:
    c.edi = R32(c.esi);  // 00515810 mov edi, [esi]
    c.ebp = c.esi + 0xCu;  // 00515812 lea ebp, [esi+0x0C]
    W32(c.esp + 0x34u, c.ebp);  // 00515815 mov [esp+0x34], ebp
    c.ecx = c.ebp + 0x4u;  // 00515819 lea ecx, [ebp+0x04]
    W8(c.esp + 0xC0u, uint8_t(0x12u));  // 0051581C mov byte ptr [esp+0xC0], 0x12
    CallAt(c, 0x0011D640, 0x00515829);  // 00515824 call 0x0011D640
    c.ecx = c.ebp;  // 00515829 mov ecx, ebp
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 0051582B mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00515838);  // 00515833 call 0x0011D640
    Push(c, c.esi);  // 00515838 push esi
    CallAt(c, 0x002F5E10, 0x0051583E);  // 00515839 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0051583E add esp, 0x04
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 00515843 mov esi, edi
    if (ua != ub) goto loc_00515810;  // 00515845 jnz 0x00515810
loc_00515847:
    Push(c, c.ebx);  // 00515847 push ebx
    CallAt(c, 0x002F5E10, 0x0051584D);  // 00515848 call 0x002F5E10
    c.ebx = R32(c.esp + 0xF8u);  // 0051584D mov ebx, [esp+0xF8]
    c.esp = c.esp + 0x4u;  // 00515854 add esp, 0x04
    ua = c.ebx;
    W8(c.esp + 0xC0u, uint8_t(0x0u));  // 00515859 mov byte ptr [esp+0xC0], 0x00
    if (ua == 0) goto loc_0051588A;  // 00515861 jz 0x0051588A
    c.eax = R32(c.esp + 0xFCu);  // 00515863 mov eax, [esp+0xFC]
    c.edi = c.ebx + c.eax * 4;  // 0051586A lea edi, [ebx+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 0051586F mov esi, ebx
    if (ua == ub) goto loc_00515881;  // 00515871 jz 0x00515881
loc_00515873:
    c.ecx = c.esi;  // 00515873 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0051587A);  // 00515875 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0051587A add esi, 0x04
    if (c.esi != c.edi) goto loc_00515873;  // 0051587F jnz 0x00515873
loc_00515881:
    Push(c, c.ebx);  // 00515881 push ebx
    CallAt(c, 0x002F5E10, 0x00515887);  // 00515882 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00515887 add esp, 0x04
loc_0051588A:
    c.ecx = c.esp + 0x100u;  // 0051588A lea ecx, [esp+0x100]
    W32(c.esp + 0xC0u, 0xFFFFFFFFu);  // 00515891 mov dword ptr [esp+0xC0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005158A1);  // 0051589C call 0x0011D640
    c.ecx = R32(c.esp + 0xB8u);  // 005158A1 mov ecx, [esp+0xB8]
    c.edi = Pop(c);  // 005158A8 pop edi
    c.esi = Pop(c);  // 005158A9 pop esi
    c.ebp = Pop(c);  // 005158AA pop ebp
    W32(c.fs_base, c.ecx);  // 005158AB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005158B2 pop ebx
    c.esp = c.esp + 0xB4u;  // 005158B3 add esp, 0xB4
    return Ret(c);  // 005158B9 ret
}

// BroLvl_kasserine_pass_Event3TankCommander (00517060): calls BroLvl_kasserine_pass_SetCharacterModelsLod0_KASSPASS_4EE6A0 ("tag_player", "tag_guy09", "tag_guy10"), the script interface's Scr_QueueNotify, the script interface's Ent_SetSightFlags (2 times), the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "e3_hawkins_tank_commander"), BroScr_GetNodeRadius, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "e3_denley_tank_commander"), BroScr_GetNodeRadius, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, Scr_HashName ("activate meet tank commander objective"), the script interface's Scr_QueueNotify, the script interface's GScr_GetTagOrigin, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_GetTagAngles, the script interface's GScr_GetEntArray ("tank_commander"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, ScrField_hasweapon, BroScr_PutGunInHand, BroLvl_kasspass_TankCommClipOn, Scr_CallThread_ent_str_PROLOGUE, Scr_WaitTill, the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's ScrEnt_SetAnimname ("denley"), the script interface's ScrEnt_SetAnimname ("tank_commander"), the script interface's GScr_GetEntArray ("sound_reference_left_event3"), the script interface's GScr_GetEntArray ("sound_reference_right_event3"), the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's G_CreateCodNote ("event3"), Scr_WaitTill, the script interface's GScr_GetEntArray ("e3_player_tank_commander"), Scr_WaitTillTimeout (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Scr_Wait, Scr_HashName ("meet tank commander objective complete"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_SetEntFlag4000000 (2 times), the script interface's GScr_StopSound (2 times), the script interface's G_StartCodNote, Scr_WaitTill, the script interface's GScr_SetGoalEntity (2 times), Scr_Wait, the script interface's GScr_GetEntArray ("e3_foxhole_guard_crap"), the script interface's GScr_ConnectPaths, the script interface's GScr_Delete, the script interface's Ent_SetSightFlags (2 times), BroLvl_kasserine_pass_SetCharacterModels_Wait_4EE860, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "e4_hawkins_engineers_stand_node_yo"), the script interface's GScr_SetGoalPosFromNode (notify hashes 0xFFFFFFFF, 0x8B890996, 0x42000000, 0xAC6B7235, 0xAC6B7236, 0x3F000000, 0x5B1AF321, 0x42700000, 0x40000000, 0xF95C2FCF, 0x3F800000, 0xEA602B2C); sets to 1 the bytes +0x28, +0x74, +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event3TankCommander(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00517060 push 0xFFFFFFFF
    Push(c, 0x348504u);  // 00517062 push 0x348504
    c.eax = R32(c.fs_base);  // 00517067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051706D push eax
    W32(c.fs_base, c.esp);  // 0051706E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00517075 sub esp, 0x58
    Push(c, c.ebx);  // 00517078 push ebx
    Push(c, c.ebp);  // 00517079 push ebp
    Push(c, c.esi);  // 0051707A push esi
    Push(c, c.edi);  // 0051707B push edi
    c.ebp = 0u;  // 0051707C xor ebp, ebp
    Push(c, 0x838A54u);  // 0051707E push 0x838A54
    c.ecx = c.esp + 0x30u;  // 00517083 lea ecx, [esp+0x30]
    W32(c.esp + 0x14u, c.ebp);  // 00517087 mov [esp+0x14], ebp
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0051708B mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011EB50, 0x00517095);  // 00517090 call 0x0011EB50
    Push(c, 0x801B60u);  // 00517095 push 0x801B60
    c.ecx = c.esp + 0x1Cu;  // 0051709A lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.ebp);  // 0051709E mov [esp+0x74], ebp
    CallAt(c, 0x0011EB50, 0x005170A7);  // 005170A2 call 0x0011EB50
    Push(c, 0x801B54u);  // 005170A7 push 0x801B54
    c.ecx = c.esp + 0x18u;  // 005170AC lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 005170B0 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011EB50, 0x005170BA);  // 005170B5 call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 005170BA mov bl, 0x02
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005170BC mov byte ptr [esp+0x70], bl
    CallAt(c, 0x004EE6A0, 0x005170C5);  // 005170C0 call 0x004EE6A0
    c.eax = R32(0x921DBCu);  // 005170C5 mov eax, [0x00921DBC]
    if (c.eax != c.ebp) {  // 005170CC jz 0x005170D3
        c.eax = c.eax + 0x4u;  // 005170CE add eax, 0x04
        goto loc_005170D5;  // 005170D1 jmp 0x005170D5
    }
    c.eax = 0u;  // 005170D3 xor eax, eax
loc_005170D5:
    c.eax = R32(c.eax);  // 005170D5 mov eax, [eax]
    Push(c, 0x8B890996u);  // 005170D7 push 0x8B890996
    Push(c, c.eax);  // 005170DC push eax
    CallAt(c, R32(0x9221A4u), 0x005170E3);  // 005170DD call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 005170E3 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 005170E8 mov eax, [eax+0x880]
    Push(c, c.ebp);  // 005170EE push ebp
    Push(c, 0x1u);  // 005170EF push 0x01
    Push(c, 0x1u);  // 005170F1 push 0x01
    Push(c, c.eax);  // 005170F3 push eax
    CallAt(c, R32(0x9223A0u), 0x005170FA);  // 005170F4 call [0x009223A0]
    c.ecx = R32(0x921DBCu);  // 005170FA mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 00517100 mov eax, [ecx+0x974]
    Push(c, c.ebp);  // 00517106 push ebp
    Push(c, 0x1u);  // 00517107 push 0x01
    Push(c, 0x1u);  // 00517109 push 0x01
    Push(c, c.eax);  // 0051710B push eax
    CallAt(c, R32(0x9223A0u), 0x00517112);  // 0051710C call [0x009223A0]
    c.edx = R32(0x921DBCu);  // 00517112 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00517118 mov eax, [edx+0x880]
    Push(c, 0x42000000u);  // 0051711E push 0x42000000
    Push(c, c.eax);  // 00517123 push eax
    CallAt(c, R32(0x922DF4u), 0x0051712A);  // 00517124 call [0x00922DF4]
    c.esp = c.esp + 0x30u;  // 0051712A add esp, 0x30
    Push(c, 0x82DDA8u);  // 0051712D push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 00517132 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0051713B);  // 00517136 call 0x0011EB50
    Push(c, 0x801B38u);  // 0051713B push 0x801B38
    c.ecx = c.esp + 0x20u;  // 00517140 lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 00517144 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011EB50, 0x0051714E);  // 00517149 call 0x0011EB50
    Push(c, c.ebp);  // 0051714E push ebp
    Push(c, c.ebp);  // 0051714F push ebp
    c.ecx = c.esp + 0x28u;  // 00517150 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00517154 push ecx
    c.edx = c.esp + 0x28u;  // 00517155 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00517159 push edx
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 0051715A mov byte ptr [esp+0x80], 0x04
    CallAt(c, R32(0x9221CCu), 0x00517168);  // 00517162 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00517168 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0051716B cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebp;  // 0051716E cmovz eax, ebp
    c.ecx = c.esp + 0x1Cu;  // 00517171 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 00517175 mov [esp+0x10], eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 00517179 mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011D640, 0x00517183);  // 0051717E call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00517183 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517187 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00517190);  // 0051718B call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 00517190 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00517194 push eax
    c.ecx = c.esp + 0x38u;  // 00517195 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00517199 push ecx
    CallAt(c, 0x0018B1E0, 0x0051719F);  // 0051719A call 0x0018B1E0
    LoadSS(c, 0, R32(0x83EEACu));  // 0051719F movss xmm0, dword ptr [0x0083EEAC]
    W32(c.eax, c.xmm[0].u[0]);  // 005171A7 movss [eax], xmm0
    c.edx = R32(0x921DBCu);  // 005171AB mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 005171B1 mov eax, [edx+0x880]
    c.ecx = c.esp + 0x18u;  // 005171B7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005171BB push ecx
    Push(c, c.eax);  // 005171BC push eax
    CallAt(c, R32(0x922688u), 0x005171C3);  // 005171BD call [0x00922688]
    c.edx = R32(0x921DBCu);  // 005171C3 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 005171C9 mov eax, [edx+0x974]
    Push(c, 0x42000000u);  // 005171CF push 0x42000000
    Push(c, c.eax);  // 005171D4 push eax
    CallAt(c, R32(0x922DF4u), 0x005171DB);  // 005171D5 call [0x00922DF4]
    c.esp = c.esp + 0x18u;  // 005171DB add esp, 0x18
    Push(c, 0x82DDA8u);  // 005171DE push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005171E3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005171EC);  // 005171E7 call 0x0011EB50
    Push(c, 0x801B1Cu);  // 005171EC push 0x801B1C
    c.ecx = c.esp + 0x24u;  // 005171F1 lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 005171F5 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011EB50, 0x005171FF);  // 005171FA call 0x0011EB50
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 005171FF mov byte ptr [esp+0x70], 0x06
    Push(c, c.ebp);  // 00517204 push ebp
    Push(c, c.ebp);  // 00517205 push ebp
    c.ecx = c.esp + 0x24u;  // 00517206 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0051720A push ecx
    c.edx = c.esp + 0x2Cu;  // 0051720B lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0051720F push edx
    CallAt(c, R32(0x9221CCu), 0x00517216);  // 00517210 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00517216 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 00517219 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebp;  // 0051721C cmovz eax, ebp
    c.ecx = c.esp + 0x20u;  // 0051721F lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 00517223 mov [esp+0x10], eax
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 00517227 mov byte ptr [esp+0x70], 0x05
    CallAt(c, 0x0011D640, 0x00517231);  // 0051722C call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00517231 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517235 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0051723E);  // 00517239 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 0051723E mov eax, [esp+0x10]
    Push(c, c.eax);  // 00517242 push eax
    c.ecx = c.esp + 0x38u;  // 00517243 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00517247 push ecx
    CallAt(c, 0x0018B1E0, 0x0051724D);  // 00517248 call 0x0018B1E0
    LoadSS(c, 0, R32(0x83EEACu));  // 0051724D movss xmm0, dword ptr [0x0083EEAC]
    W32(c.eax, c.xmm[0].u[0]);  // 00517255 movss [eax], xmm0
    c.edx = R32(0x921DBCu);  // 00517259 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 0051725F mov eax, [edx+0x974]
    c.ecx = c.esp + 0x18u;  // 00517265 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00517269 push ecx
    Push(c, c.eax);  // 0051726A push eax
    CallAt(c, R32(0x922688u), 0x00517271);  // 0051726B call [0x00922688]
    Push(c, c.ebp);  // 00517271 push ebp
    CallAt(c, 0x0011E4F0, 0x00517277);  // 00517272 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00517277 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 0051727C add esp, 0x14
    if (c.eax != c.ebp) {  // 00517281 jz 0x00517288
        c.esi = c.eax + 0x4u;  // 00517283 lea esi, [eax+0x04]
        goto loc_0051728A;  // 00517286 jmp 0x0051728A
    }
    c.esi = 0u;  // 00517288 xor esi, esi
loc_0051728A:
    c.edx = c.esp + 0x34u;  // 0051728A lea edx, [esp+0x34]
    Push(c, 0x7FF818u);  // 0051728E push 0x7FF818
    Push(c, c.edx);  // 00517293 push edx
    CallAt(c, 0x0011D890, 0x00517299);  // 00517294 call 0x0011D890
    c.eax = R32(c.eax);  // 00517299 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0051729B mov ecx, [esi]
    Push(c, c.eax);  // 0051729D push eax
    Push(c, c.ecx);  // 0051729E push ecx
    CallAt(c, R32(0x9221A4u), 0x005172A5);  // 0051729F call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 005172A5 mov eax, [0x00921DBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 005172AA movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x92Cu);  // 005172B2 mov eax, [eax+0x92C]
    c.ecx = c.esp + 0x28u;  // 005172B8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005172BC push ecx
    c.edx = c.esp + 0x4Cu;  // 005172BD lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005172C1 push edx
    Push(c, c.eax);  // 005172C2 push eax
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005172C3 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005172C9 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005172CF movss [esp+0x5C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005172DB);  // 005172D5 call [0x0092261C]
    c.eax = R32(0x921DBCu);  // 005172DB mov eax, [0x00921DBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 005172E0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x92Cu);  // 005172E8 mov eax, [eax+0x92C]
    c.ecx = c.esp + 0x34u;  // 005172EE lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005172F2 push ecx
    c.edx = c.esp + 0x58u;  // 005172F3 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005172F7 push edx
    Push(c, c.eax);  // 005172F8 push eax
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005172F9 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005172FF movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00517305 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922620u), 0x00517311);  // 0051730B call [0x00922620]
    c.eax = R32(0x921DBCu);  // 00517311 mov eax, [0x00921DBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 00517316 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x92Cu);  // 0051731E mov eax, [eax+0x92C]
    c.ecx = c.esp + 0x3Cu;  // 00517324 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00517328 push ecx
    c.edx = c.esp + 0x64u;  // 00517329 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0051732D push edx
    Push(c, c.eax);  // 0051732E push eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0051732F movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00517335 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0051733B movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x00517347);  // 00517341 call [0x0092261C]
    c.eax = R32(0x921DBCu);  // 00517347 mov eax, [0x00921DBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 0051734C movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x92Cu);  // 00517354 mov eax, [eax+0x92C]
    c.ecx = c.esp + 0x48u;  // 0051735A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0051735E push ecx
    c.edx = c.esp + 0x70u;  // 0051735F lea edx, [esp+0x70]
    Push(c, c.edx);  // 00517363 push edx
    Push(c, c.eax);  // 00517364 push eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00517365 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0051736B movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00517371 movss [esp+0x80], xmm0
    CallAt(c, R32(0x922620u), 0x00517380);  // 0051737A call [0x00922620]
    c.esp = c.esp + 0x40u;  // 00517380 add esp, 0x40
    Push(c, 0x801B0Cu);  // 00517383 push 0x801B0C
    c.ecx = c.esp + 0x24u;  // 00517388 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00517391);  // 0051738C call 0x0011EB50
    Push(c, c.ebp);  // 00517391 push ebp
    Push(c, c.ebp);  // 00517392 push ebp
    Push(c, c.ebp);  // 00517393 push ebp
    c.eax = c.esp + 0x2Cu;  // 00517394 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00517398 push 0xD786B4C
    Push(c, c.eax);  // 0051739D push eax
    W8(c.esp + 0x84u, uint8_t(0x7u));  // 0051739E mov byte ptr [esp+0x84], 0x07
    CallAt(c, R32(0x9221C4u), 0x005173AC);  // 005173A6 call [0x009221C4]
    Push(c, c.ebp);  // 005173AC push ebp
    Push(c, c.eax);  // 005173AD push eax
    CallAt(c, R32(0x922520u), 0x005173B4);  // 005173AE call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005173B4 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 005173B7 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 005173BB mov esi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005173BD mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005173C6);  // 005173C1 call 0x0011D640
    Push(c, 0x7F6000u);  // 005173C6 push 0x7F6000
    Push(c, c.ecx);  // 005173CB push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 005173CC mov [esp+0x3C], esp
    c.eax = c.esp;  // 005173D0 mov eax, esp
    W32(c.eax, c.esi);  // 005173D2 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005173D9);  // 005173D4 call 0x0011E750
    Push(c, c.ebp);  // 005173D9 push ebp
    Push(c, c.esi);  // 005173DA push esi
    CallAt(c, R32(0x92255Cu), 0x005173E1);  // 005173DB call [0x0092255C]
    c.esp = c.esp + 0xCu;  // 005173E1 add esp, 0x0C
    c.eax = c.esp;  // 005173E4 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005173E6 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005173EA mov [eax], esi
    CallAt(c, 0x001951F0, 0x005173F1);  // 005173EC call 0x001951F0
    W32(c.eax, c.ebp);  // 005173F1 mov [eax], ebp
    c.esp = c.esp + 0x4u;  // 005173F3 add esp, 0x04
    c.eax = 0x36B1A5u;  // 005173F6 mov eax, 0x36B1A5
    Push(c, c.eax);  // 005173FB push eax
    Push(c, c.ecx);  // 005173FC push ecx
    c.eax = c.esp;  // 005173FD mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005173FF mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 00517403 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x0051740A);  // 00517405 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 0051740A add esp, 0x08
    CallAt(c, 0x004EFDA0, 0x00517412);  // 0051740D call 0x004EFDA0
    c.ecx = c.esp + 0x2Cu;  // 00517412 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00517416 push ecx
    Push(c, c.ecx);  // 00517417 push ecx
    c.eax = c.esp;  // 00517418 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051741A mov [esp+0x3C], esp
    Push(c, 0x4F0540u);  // 0051741E push 0x4F0540
    Push(c, c.ebp);  // 00517423 push ebp
    Push(c, c.ebp);  // 00517424 push ebp
    Push(c, c.ebp);  // 00517425 push ebp
    Push(c, c.ebp);  // 00517426 push ebp
    W32(c.eax, c.esi);  // 00517427 mov [eax], esi
    CallAt(c, 0x0045B2B0, 0x0051742E);  // 00517429 call 0x0045B2B0
    c.eax = R32(0x921DBCu);  // 0051742E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 00517433 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00517438 jz 0x0051743F
        c.ecx = c.eax + 0x4u;  // 0051743A lea ecx, [eax+0x04]
        goto loc_00517441;  // 0051743D jmp 0x00517441
    }
    c.ecx = 0u;  // 0051743F xor ecx, ecx
loc_00517441:
    c.edx = R32(c.ecx);  // 00517441 mov edx, [ecx]
    c.eax = 0xC5D59AC5u;  // 00517443 mov eax, 0xC5D59AC5
    Push(c, c.eax);  // 00517448 push eax
    Push(c, c.ecx);  // 00517449 push ecx
    c.eax = c.esp;  // 0051744A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051744C mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00517450 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00517457);  // 00517452 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00517457 add esp, 0x08
    Push(c, 0x7F96D8u);  // 0051745A push 0x7F96D8
    c.ecx = c.esp + 0x24u;  // 0051745F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00517468);  // 00517463 call 0x0011EB50
    c.edi = R32(0x921DBCu);  // 00517468 mov edi, [0x00921DBC]
    Push(c, c.ecx);  // 0051746E push ecx
    c.eax = c.esp + 0x24u;  // 0051746F lea eax, [esp+0x24]
    c.ecx = c.esp;  // 00517473 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00517475 mov [esp+0x38], esp
    Push(c, c.eax);  // 00517479 push eax
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 0051747A mov byte ptr [esp+0x78], 0x08
    c.edi = c.edi + 0x880u;  // 0051747F add edi, 0x880
    CallAt(c, 0x0011D5E0, 0x0051748A);  // 00517485 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 0051748A mov ecx, [edi]
    Push(c, c.ecx);  // 0051748C push ecx
    CallAt(c, R32(0x922C44u), 0x00517493);  // 0051748D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00517493 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00517496 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0051749A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005174A3);  // 0051749E call 0x0011D640
    Push(c, 0x7F96C0u);  // 005174A3 push 0x7F96C0
    c.ecx = c.esp + 0x24u;  // 005174A8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005174B1);  // 005174AC call 0x0011EB50
    c.edi = R32(0x921DBCu);  // 005174B1 mov edi, [0x00921DBC]
    Push(c, c.ecx);  // 005174B7 push ecx
    c.edx = c.esp + 0x24u;  // 005174B8 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 005174BC mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005174BE mov [esp+0x38], esp
    Push(c, c.edx);  // 005174C2 push edx
    W8(c.esp + 0x78u, uint8_t(0x9u));  // 005174C3 mov byte ptr [esp+0x78], 0x09
    c.edi = c.edi + 0x974u;  // 005174C8 add edi, 0x974
    CallAt(c, 0x0011D5E0, 0x005174D3);  // 005174CE call 0x0011D5E0
    c.eax = R32(c.edi);  // 005174D3 mov eax, [edi]
    Push(c, c.eax);  // 005174D5 push eax
    CallAt(c, R32(0x922C44u), 0x005174DC);  // 005174D6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005174DC add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 005174DF lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005174E3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005174EC);  // 005174E7 call 0x0011D640
    Push(c, 0x801B0Cu);  // 005174EC push 0x801B0C
    c.ecx = c.esp + 0x24u;  // 005174F1 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005174FA);  // 005174F5 call 0x0011EB50
    Push(c, c.ecx);  // 005174FA push ecx
    c.edx = c.esp + 0x24u;  // 005174FB lea edx, [esp+0x24]
    c.ecx = c.esp;  // 005174FF mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00517501 mov [esp+0x38], esp
    Push(c, c.edx);  // 00517505 push edx
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 00517506 mov byte ptr [esp+0x78], 0x0A
    CallAt(c, 0x0011D5E0, 0x00517510);  // 0051750B call 0x0011D5E0
    Push(c, c.esi);  // 00517510 push esi
    CallAt(c, R32(0x922C44u), 0x00517517);  // 00517511 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00517517 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0051751A lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0051751E mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00517527);  // 00517522 call 0x0011D640
    Push(c, 0x801AF0u);  // 00517527 push 0x801AF0
    c.ecx = c.esp + 0x24u;  // 0051752C lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00517535);  // 00517530 call 0x0011EB50
    Push(c, c.ebp);  // 00517535 push ebp
    Push(c, c.ebp);  // 00517536 push ebp
    Push(c, c.ebp);  // 00517537 push ebp
    c.eax = c.esp + 0x2Cu;  // 00517538 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0051753C push 0xD786B4C
    Push(c, c.eax);  // 00517541 push eax
    W8(c.esp + 0x84u, uint8_t(0xBu));  // 00517542 mov byte ptr [esp+0x84], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00517550);  // 0051754A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00517550 add esp, 0x14
    c.edi = c.eax;  // 00517553 mov edi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517555 mov byte ptr [esp+0x70], bl
    c.ecx = c.esp + 0x20u;  // 00517559 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x00517562);  // 0051755D call 0x0011D640
    Push(c, 0x801AD0u);  // 00517562 push 0x801AD0
    c.ecx = c.esp + 0x24u;  // 00517567 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00517570);  // 0051756B call 0x0011EB50
    Push(c, c.ebp);  // 00517570 push ebp
    Push(c, c.ebp);  // 00517571 push ebp
    Push(c, c.ebp);  // 00517572 push ebp
    c.ecx = c.esp + 0x2Cu;  // 00517573 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00517577 push 0xD786B4C
    Push(c, c.ecx);  // 0051757C push ecx
    W8(c.esp + 0x84u, uint8_t(0xCu));  // 0051757D mov byte ptr [esp+0x84], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0051758B);  // 00517585 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0051758B add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0051758E lea ecx, [esp+0x20]
    c.ebp = c.eax;  // 00517592 mov ebp, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517594 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0051759D);  // 00517598 call 0x0011D640
    Push(c, 0x801AC4u);  // 0051759D push 0x801AC4
    c.ecx = c.esp + 0x24u;  // 005175A2 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005175AB);  // 005175A6 call 0x0011EB50
    Push(c, 0x0u);  // 005175AB push 0x00
    Push(c, 0x0u);  // 005175AD push 0x00
    Push(c, 0xAC6B7235u);  // 005175AF push 0xAC6B7235
    c.edx = c.esp + 0x2Cu;  // 005175B4 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005175B8 push edx
    Push(c, c.edi);  // 005175B9 push edi
    W8(c.esp + 0x84u, uint8_t(0xDu));  // 005175BA mov byte ptr [esp+0x84], 0x0D
    CallAt(c, R32(0x9221E4u), 0x005175C8);  // 005175C2 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 005175C8 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 005175CB lea ecx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 005175CF mov [esp+0x1C], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005175D3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005175DC);  // 005175D7 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 005175DC mov eax, 0xAC6B7235
    Push(c, c.eax);  // 005175E1 push eax
    Push(c, c.ecx);  // 005175E2 push ecx
    c.eax = c.esp;  // 005175E3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005175E5 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 005175E9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005175F0);  // 005175EB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005175F0 add esp, 0x08
    Push(c, 0x801AB8u);  // 005175F3 push 0x801AB8
    c.ecx = c.esp + 0x24u;  // 005175F8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00517601);  // 005175FC call 0x0011EB50
    Push(c, 0x0u);  // 00517601 push 0x00
    Push(c, 0x0u);  // 00517603 push 0x00
    Push(c, 0xAC6B7236u);  // 00517605 push 0xAC6B7236
    c.eax = c.esp + 0x2Cu;  // 0051760A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0051760E push eax
    Push(c, c.ebp);  // 0051760F push ebp
    W8(c.esp + 0x84u, uint8_t(0xEu));  // 00517610 mov byte ptr [esp+0x84], 0x0E
    CallAt(c, R32(0x9221E4u), 0x0051761E);  // 00517618 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0051761E add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00517621 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.eax);  // 00517625 mov [esp+0x30], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517629 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00517632);  // 0051762D call 0x0011D640
    c.eax = 0xAC6B7236u;  // 00517632 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 00517637 push eax
    Push(c, c.ecx);  // 00517638 push ecx
    c.eax = c.esp;  // 00517639 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051763B mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 0051763F mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00517646);  // 00517641 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00517646 add esp, 0x08
    Push(c, 0x7FCF48u);  // 00517649 push 0x7FCF48
    c.ecx = c.esp + 0x24u;  // 0051764E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00517657);  // 00517652 call 0x0011EB50
    c.eax = R32(c.esp + 0x20u);  // 00517657 mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0x70u, uint8_t(0xFu));  // 0051765D mov byte ptr [esp+0x70], 0x0F
    if (ua != 0) {  // 00517662 jz 0x00517669
        c.eax = c.eax + 0x6u;  // 00517664 add eax, 0x06
        goto loc_0051766B;  // 00517667 jmp 0x0051766B
    }
    c.eax = 0u;  // 00517669 xor eax, eax
loc_0051766B:
    Push(c, 0x1u);  // 0051766B push 0x01
    Push(c, 0x3F000000u);  // 0051766D push 0x3F000000
    Push(c, 0x3F000000u);  // 00517672 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 00517677 push 0x5B1AF321
    Push(c, c.eax);  // 0051767C push eax
    CallAt(c, R32(0x922A30u), 0x00517683);  // 0051767D call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00517683 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00517686 lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.eax);  // 0051768A mov [esp+0x34], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0051768E mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00517697);  // 00517692 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00517697 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0051769E jz 0x005176A5
        c.ecx = c.eax + 0x4u;  // 005176A0 lea ecx, [eax+0x04]
        goto loc_005176A7;  // 005176A3 jmp 0x005176A7
    }
    c.ecx = 0u;  // 005176A5 xor ecx, ecx
loc_005176A7:
    c.eax = 0x5B1AF321u;  // 005176A7 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 005176AC push eax
    Push(c, c.ecx);  // 005176AD push ecx
    c.ecx = R32(c.ecx);  // 005176AE mov ecx, [ecx]
    c.eax = c.esp;  // 005176B0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005176B2 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005176B6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005176BD);  // 005176B8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005176BD add esp, 0x08
    Push(c, 0x80072Cu);  // 005176C0 push 0x80072C
    c.ecx = c.esp + 0x24u;  // 005176C5 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005176CE);  // 005176C9 call 0x0011EB50
    Push(c, 0x0u);  // 005176CE push 0x00
    Push(c, 0x0u);  // 005176D0 push 0x00
    Push(c, 0x0u);  // 005176D2 push 0x00
    c.edx = c.esp + 0x2Cu;  // 005176D4 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 005176D8 push 0xD786B4C
    Push(c, c.edx);  // 005176DD push edx
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 005176DE mov byte ptr [esp+0x84], 0x10
    CallAt(c, R32(0x9221C4u), 0x005176EC);  // 005176E6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005176EC add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 005176EF lea ecx, [esp+0x20]
    c.edi = c.eax;  // 005176F3 mov edi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005176F5 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005176FE);  // 005176F9 call 0x0011D640
    c.eax = 0x32304Cu;  // 005176FE mov eax, 0x32304C
    Push(c, 0x42700000u);  // 00517703 push 0x42700000
    Push(c, c.eax);  // 00517708 push eax
    Push(c, c.ecx);  // 00517709 push ecx
    c.ecx = R32(0x921DBCu);  // 0051770A mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 00517710 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 00517716 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00517718 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0051771C mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x00517723);  // 0051771E call 0x0011E5E0
    c.esp = c.esp + 0xCu;  // 00517723 add esp, 0x0C
    c.eax = 0x32304Cu;  // 00517726 mov eax, 0x32304C
    Push(c, 0x42700000u);  // 0051772B push 0x42700000
    Push(c, c.eax);  // 00517730 push eax
    Push(c, c.ecx);  // 00517731 push ecx
    c.ecx = R32(0x921DBCu);  // 00517732 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00517738 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 0051773E mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00517740 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 00517744 mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x0051774B);  // 00517746 call 0x0011E5E0
    c.eax = R32(0x921DBCu);  // 0051774B mov eax, [0x00921DBC]
    c.ebp = R32(c.eax + 0x974u);  // 00517750 mov ebp, [eax+0x974]
    Push(c, 0x14u);  // 00517756 push 0x14
    CallAt(c, R32(0x922928u), 0x0051775E);  // 00517758 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0051775E add esp, 0x10
    if (c.eax != 0) {  // 00517763 jz 0x00517787
        W32(c.eax, 0x7FFB90u);  // 00517765 mov dword ptr [eax], 0x7FFB90
        W32(c.eax + 0x4u, 0x4F2470u);  // 0051776B mov dword ptr [eax+0x04], 0x4F2470
        W32(c.eax + 0x8u, c.ebp);  // 00517772 mov [eax+0x08], ebp
        c.ecx = R32(0x8CF420u);  // 00517775 mov ecx, [0x008CF420]
        W32(c.eax + 0xCu, c.ecx);  // 0051777B mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0xEA602B2Cu);  // 0051777E mov dword ptr [eax+0x10], 0xEA602B2C
        goto loc_00517789;  // 00517785 jmp 0x00517789
    }
    c.eax = 0u;  // 00517787 xor eax, eax
loc_00517789:
    Push(c, 0x0u);  // 00517789 push 0x00
    Push(c, c.eax);  // 0051778B push eax
    Push(c, c.ebp);  // 0051778C push ebp
    Push(c, 0x0u);  // 0051778D push 0x00
    Push(c, 0x0u);  // 0051778F push 0x00
    Push(c, 0x0u);  // 00517791 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00517799);  // 00517793 call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 00517799 mov edx, [0x00921DBC]
    c.ebp = R32(c.edx + 0x880u);  // 0051779F mov ebp, [edx+0x880]
    Push(c, 0x14u);  // 005177A5 push 0x14
    CallAt(c, R32(0x922928u), 0x005177AD);  // 005177A7 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005177AD add esp, 0x1C
    if (c.eax != 0) {  // 005177B2 jz 0x005177D6
        W32(c.eax, 0x7FFB90u);  // 005177B4 mov dword ptr [eax], 0x7FFB90
        W32(c.eax + 0x4u, 0x4F2470u);  // 005177BA mov dword ptr [eax+0x04], 0x4F2470
        W32(c.eax + 0x8u, c.ebp);  // 005177C1 mov [eax+0x08], ebp
        c.ecx = R32(0x8CF420u);  // 005177C4 mov ecx, [0x008CF420]
        W32(c.eax + 0xCu, c.ecx);  // 005177CA mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0xEA602B2Cu);  // 005177CD mov dword ptr [eax+0x10], 0xEA602B2C
        goto loc_005177D8;  // 005177D4 jmp 0x005177D8
    }
    c.eax = 0u;  // 005177D6 xor eax, eax
loc_005177D8:
    Push(c, 0x0u);  // 005177D8 push 0x00
    Push(c, c.eax);  // 005177DA push eax
    Push(c, c.ebp);  // 005177DB push ebp
    Push(c, 0x0u);  // 005177DC push 0x00
    Push(c, 0x0u);  // 005177DE push 0x00
    Push(c, 0x0u);  // 005177E0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005177E8);  // 005177E2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005177E8 add esp, 0x18
    goto loc_005177F0;  // 005177EB jmp 0x005177F0
loc_005177F0:
    c.edx = R32(0x921DD0u);  // 005177F0 mov edx, [0x00921DD0]
    Push(c, c.edx);  // 005177F6 push edx
    c.eax = c.esp + 0x54u;  // 005177F7 lea eax, [esp+0x54]
    Push(c, c.eax);  // 005177FB push eax
    CallAt(c, R32(0x922B20u), 0x00517802);  // 005177FC call [0x00922B20]
    c.ecx = R32(c.eax);  // 00517802 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00517804 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00517808 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0051780B mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0051780F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 00517812 lea ecx, [esp+0x64]
    Push(c, c.edi);  // 00517816 push edi
    Push(c, c.ecx);  // 00517817 push ecx
    W32(c.esp + 0x50u, c.eax);  // 00517818 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x00517822);  // 0051781C call [0x00922B20]
    c.edx = R32(c.eax);  // 00517822 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 00517824 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 00517828 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0051782B mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051782F mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 00517832 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00517836 push eax
    c.ecx = c.esp + 0x58u;  // 00517837 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0051783B push ecx
    W32(c.esp + 0x64u, c.edx);  // 0051783C mov [esp+0x64], edx
    CallAt(c, R32(0x92226Cu), 0x00517846);  // 00517840 call [0x0092226C]
    x87_push(c, double(F(0x83ED4Cu)));  // 00517846 fld [0x0083ED4C]
    c.esp = c.esp + 0x18u;  // 0051784C add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0051784F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00517851 fstp st0
    if (da > db) {  // 00517853 jbe 0x0051785C
        c.eax = 0x1u;  // 00517855 mov eax, 0x01
        goto loc_0051785E;  // 0051785A jmp 0x0051785E
    }
    c.eax = 0u;  // 0051785C xor eax, eax
loc_0051785E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0051785E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00517869 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0051786D jnp 0x00517874
        W8(c.esp + 0x24u, uint8_t(0x0u));  // 0051786F mov byte ptr [esp+0x24], 0x00
    }
    Push(c, 0x0u);  // 00517874 push 0x00
    CallAt(c, 0x0011E4F0, 0x0051787B);  // 00517876 call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 0051787B mov al, byte ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0051787F add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_005177F0;  // 00517884 jnz 0x005177F0
    c.ebp = R32(0x921DBCu);  // 0051788A mov ebp, [0x00921DBC]
    if (c.ebp != 0) {  // 00517892 jz 0x00517899
        c.ebp = c.ebp + 0x4u;  // 00517894 add ebp, 0x04
        goto loc_0051789B;  // 00517897 jmp 0x0051789B
    }
    c.ebp = 0u;  // 00517899 xor ebp, ebp
loc_0051789B:
    c.edx = c.esp + 0x28u;  // 0051789B lea edx, [esp+0x28]
    Push(c, 0x7FF950u);  // 0051789F push 0x7FF950
    Push(c, c.edx);  // 005178A4 push edx
    CallAt(c, 0x0011D890, 0x005178AA);  // 005178A5 call 0x0011D890
    c.eax = R32(c.eax);  // 005178AA mov eax, [eax]
    c.ecx = R32(c.ebp);  // 005178AC mov ecx, [ebp]
    Push(c, c.eax);  // 005178AF push eax
    Push(c, c.ecx);  // 005178B0 push ecx
    CallAt(c, R32(0x9221A4u), 0x005178B7);  // 005178B1 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 005178B7 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 005178BC add esp, 0x10
    if (c.eax != 0) {  // 005178C1 jz 0x005178C8
        c.eax = c.eax + 0x4u;  // 005178C3 add eax, 0x04
        goto loc_005178CA;  // 005178C6 jmp 0x005178CA
    }
    c.eax = 0u;  // 005178C8 xor eax, eax
loc_005178CA:
    LoadSS(c, 0, R32(0x83EB20u));  // 005178CA movss xmm0, dword ptr [0x0083EB20]
    c.ebp = R32(c.eax);  // 005178D2 mov ebp, [eax]
    Push(c, 0x10u);  // 005178D4 push 0x10
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005178D6 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x005178E2);  // 005178DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005178E2 add esp, 0x04
    if (c.eax != 0) {  // 005178E7 jz 0x00517902
        c.ecx = R32(c.esp + 0x28u);  // 005178E9 mov ecx, [esp+0x28]
        W32(c.eax, 0x7F4A70u);  // 005178ED mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4F4090u);  // 005178F3 mov dword ptr [eax+0x04], 0x4F4090
        W32(c.eax + 0x8u, c.ebp);  // 005178FA mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 005178FD mov [eax+0x0C], ecx
        goto loc_00517904;  // 00517900 jmp 0x00517904
    }
    c.eax = 0u;  // 00517902 xor eax, eax
loc_00517904:
    Push(c, 0x0u);  // 00517904 push 0x00
    Push(c, c.eax);  // 00517906 push eax
    Push(c, c.ebp);  // 00517907 push ebp
    Push(c, 0x0u);  // 00517908 push 0x00
    Push(c, 0x0u);  // 0051790A push 0x00
    Push(c, 0x0u);  // 0051790C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00517914);  // 0051790E call [0x0092216C]
    Push(c, 0x40000000u);  // 00517914 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0051791E);  // 00517919 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 0051791E mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00517924 mov eax, [edx+0x880]
    Push(c, c.eax);  // 0051792A push eax
    CallAt(c, R32(0x922A40u), 0x00517931);  // 0051792B call [0x00922A40]
    c.eax = R32(0x921DBCu);  // 00517931 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x974u);  // 00517936 mov eax, [eax+0x974]
    Push(c, c.eax);  // 0051793C push eax
    CallAt(c, R32(0x922A40u), 0x00517943);  // 0051793D call [0x00922A40]
    c.ecx = R32(c.esp + 0x40u);  // 00517943 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 00517947 push ecx
    CallAt(c, R32(0x9221ECu), 0x0051794E);  // 00517948 call [0x009221EC]
    c.edx = R32(c.esp + 0x58u);  // 0051794E mov edx, [esp+0x58]
    Push(c, c.edx);  // 00517952 push edx
    CallAt(c, R32(0x9221ECu), 0x00517959);  // 00517953 call [0x009221EC]
    c.eax = R32(c.esp + 0x60u);  // 00517959 mov eax, [esp+0x60]
    Push(c, 0x0u);  // 0051795D push 0x00
    Push(c, 0xF95C2FCFu);  // 0051795F push 0xF95C2FCF
    Push(c, c.eax);  // 00517964 push eax
    CallAt(c, R32(0x922A34u), 0x0051796B);  // 00517965 call [0x00922A34]
    c.eax = R32(0x921DBCu);  // 0051796B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x38u;  // 00517970 add esp, 0x38
    if (c.eax != 0) {  // 00517975 jz 0x0051797C
        c.ecx = c.eax + 0x4u;  // 00517977 lea ecx, [eax+0x04]
        goto loc_0051797E;  // 0051797A jmp 0x0051797E
    }
    c.ecx = 0u;  // 0051797C xor ecx, ecx
loc_0051797E:
    c.eax = 0xF95C2FCFu;  // 0051797E mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 00517983 push eax
    Push(c, c.ecx);  // 00517984 push ecx
    c.ecx = R32(c.ecx);  // 00517985 mov ecx, [ecx]
    c.eax = c.esp;  // 00517987 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00517989 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0051798D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00517994);  // 0051798F call 0x0011E570
    c.edx = R32(0x921DBCu);  // 00517994 mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 0051799A mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x974u);  // 005179A0 mov eax, [edx+0x974]
    Push(c, c.ecx);  // 005179A6 push ecx
    Push(c, c.eax);  // 005179A7 push eax
    CallAt(c, R32(0x92268Cu), 0x005179AE);  // 005179A8 call [0x0092268C]
    c.edx = R32(0x921DBCu);  // 005179AE mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 005179B4 mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x880u);  // 005179BA mov eax, [edx+0x880]
    Push(c, c.ecx);  // 005179C0 push ecx
    Push(c, c.eax);  // 005179C1 push eax
    CallAt(c, R32(0x92268Cu), 0x005179C8);  // 005179C2 call [0x0092268C]
    Push(c, 0x3F800000u);  // 005179C8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005179D2);  // 005179CD call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005179D2 add esp, 0x1C
    Push(c, 0x800284u);  // 005179D5 push 0x800284
    c.ecx = c.esp + 0x28u;  // 005179DA lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005179E3);  // 005179DE call 0x0011EB50
    Push(c, 0x0u);  // 005179E3 push 0x00
    Push(c, 0x0u);  // 005179E5 push 0x00
    Push(c, 0x0u);  // 005179E7 push 0x00
    c.edx = c.esp + 0x30u;  // 005179E9 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 005179ED push 0xD786B4C
    Push(c, c.edx);  // 005179F2 push edx
    W8(c.esp + 0x84u, uint8_t(0x11u));  // 005179F3 mov byte ptr [esp+0x84], 0x11
    CallAt(c, R32(0x9221C4u), 0x00517A01);  // 005179FB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00517A01 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00517A04 lea ecx, [esp+0x24]
    c.edi = c.eax;  // 00517A08 mov edi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517A0A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00517A13);  // 00517A0E call 0x0011D640
    Push(c, c.edi);  // 00517A13 push edi
    CallAt(c, R32(0x922574u), 0x00517A1A);  // 00517A14 call [0x00922574]
    Push(c, c.edi);  // 00517A1A push edi
    CallAt(c, R32(0x922540u), 0x00517A21);  // 00517A1B call [0x00922540]
    c.eax = R32(0x921DBCu);  // 00517A21 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 00517A26 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 00517A2C push 0x00
    Push(c, 0x0u);  // 00517A2E push 0x00
    Push(c, 0x0u);  // 00517A30 push 0x00
    Push(c, c.eax);  // 00517A32 push eax
    CallAt(c, R32(0x9223A0u), 0x00517A39);  // 00517A33 call [0x009223A0]
    c.ecx = R32(0x921DBCu);  // 00517A39 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 00517A3F mov eax, [ecx+0x974]
    Push(c, 0x0u);  // 00517A45 push 0x00
    Push(c, 0x0u);  // 00517A47 push 0x00
    Push(c, 0x0u);  // 00517A49 push 0x00
    Push(c, c.eax);  // 00517A4B push eax
    CallAt(c, R32(0x9223A0u), 0x00517A52);  // 00517A4C call [0x009223A0]
    CallAt(c, 0x004EE860, 0x00517A57);  // 00517A52 call 0x004EE860
    c.edx = R32(0x921DBCu);  // 00517A57 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00517A5D mov eax, [edx+0x880]
    Push(c, 0x1u);  // 00517A63 push 0x01
    Push(c, c.eax);  // 00517A65 push eax
    CallAt(c, R32(0x922E0Cu), 0x00517A6C);  // 00517A66 call [0x00922E0C]
    c.ecx = R32(0x921DBCu);  // 00517A6C mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 00517A72 mov edx, [ecx+0x880]
    Push(c, 0x1u);  // 00517A78 push 0x01
    Push(c, c.edx);  // 00517A7A push edx
    CallAt(c, R32(0x922D14u), 0x00517A81);  // 00517A7B call [0x00922D14]
    c.eax = R32(0x921DBCu);  // 00517A81 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x974u);  // 00517A86 mov eax, [eax+0x974]
    Push(c, 0xEA602B2Cu);  // 00517A8C push 0xEA602B2C
    Push(c, c.eax);  // 00517A91 push eax
    CallAt(c, R32(0x9221A4u), 0x00517A98);  // 00517A92 call [0x009221A4]
    c.ecx = R32(0x921DBCu);  // 00517A98 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x880u);  // 00517A9E mov eax, [ecx+0x880]
    c.esp = c.esp + 0x40u;  // 00517AA4 add esp, 0x40
    Push(c, 0xEA602B2Cu);  // 00517AA7 push 0xEA602B2C
    Push(c, c.eax);  // 00517AAC push eax
    CallAt(c, R32(0x9221A4u), 0x00517AB3);  // 00517AAD call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00517AB3 add esp, 0x08
    c.eax = R32(0x921DBCu);  // 00517AB6 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00517ABD jz 0x00517AC4
        c.eax = c.eax + 0x4u;  // 00517ABF add eax, 0x04
        goto loc_00517AC6;  // 00517AC2 jmp 0x00517AC6
    }
    c.eax = 0u;  // 00517AC4 xor eax, eax
loc_00517AC6:
    LoadSS(c, 0, R32(0x83EB20u));  // 00517AC6 movss xmm0, dword ptr [0x0083EB20]
    c.edi = R32(c.eax);  // 00517ACE mov edi, [eax]
    Push(c, 0x10u);  // 00517AD0 push 0x10
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00517AD2 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922928u), 0x00517ADE);  // 00517AD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00517ADE add esp, 0x04
    if (c.eax != 0) {  // 00517AE3 jz 0x00517AFE
        c.edx = R32(c.esp + 0x34u);  // 00517AE5 mov edx, [esp+0x34]
        W32(c.eax, 0x7F4A70u);  // 00517AE9 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4F41C0u);  // 00517AEF mov dword ptr [eax+0x04], 0x4F41C0
        W32(c.eax + 0x8u, c.edi);  // 00517AF6 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 00517AF9 mov [eax+0x0C], edx
        goto loc_00517B00;  // 00517AFC jmp 0x00517B00
    }
    c.eax = 0u;  // 00517AFE xor eax, eax
loc_00517B00:
    Push(c, 0x0u);  // 00517B00 push 0x00
    Push(c, c.eax);  // 00517B02 push eax
    Push(c, c.edi);  // 00517B03 push edi
    Push(c, 0x0u);  // 00517B04 push 0x00
    Push(c, 0x0u);  // 00517B06 push 0x00
    Push(c, 0x0u);  // 00517B08 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00517B10);  // 00517B0A call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00517B10 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00517B15 add esp, 0x18
    if (c.eax != 0) {  // 00517B1A jz 0x00517B21
        c.eax = c.eax + 0x4u;  // 00517B1C add eax, 0x04
        goto loc_00517B23;  // 00517B1F jmp 0x00517B23
    }
    c.eax = 0u;  // 00517B21 xor eax, eax
loc_00517B23:
    c.edi = R32(c.eax);  // 00517B23 mov edi, [eax]
    Push(c, 0xCu);  // 00517B25 push 0x0C
    CallAt(c, R32(0x922928u), 0x00517B2D);  // 00517B27 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00517B2D add esp, 0x04
    if (c.eax != 0) {  // 00517B32 jz 0x00517B46
        W32(c.eax, 0x7F5BA0u);  // 00517B34 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x517050u);  // 00517B3A mov dword ptr [eax+0x04], 0x517050
        W32(c.eax + 0x8u, c.edi);  // 00517B41 mov [eax+0x08], edi
        goto loc_00517B48;  // 00517B44 jmp 0x00517B48
    }
    c.eax = 0u;  // 00517B46 xor eax, eax
loc_00517B48:
    Push(c, 0x0u);  // 00517B48 push 0x00
    Push(c, c.eax);  // 00517B4A push eax
    Push(c, c.edi);  // 00517B4B push edi
    Push(c, 0x0u);  // 00517B4C push 0x00
    Push(c, 0x0u);  // 00517B4E push 0x00
    Push(c, 0x0u);  // 00517B50 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00517B58);  // 00517B52 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00517B58 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00517B5D add esp, 0x18
    Push(c, 0x82DDA8u);  // 00517B60 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 00517B65 lea ecx, [esp+0x2C]
    W32(c.eax + 0x86Cu, c.esi);  // 00517B69 mov [eax+0x86C], esi
    CallAt(c, 0x0011EB50, 0x00517B74);  // 00517B6F call 0x0011EB50
    Push(c, 0x801A94u);  // 00517B74 push 0x801A94
    c.ecx = c.esp + 0x20u;  // 00517B79 lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t(0x12u));  // 00517B7D mov byte ptr [esp+0x74], 0x12
    CallAt(c, 0x0011EB50, 0x00517B87);  // 00517B82 call 0x0011EB50
    Push(c, 0x0u);  // 00517B87 push 0x00
    Push(c, 0x0u);  // 00517B89 push 0x00
    c.ecx = c.esp + 0x30u;  // 00517B8B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00517B8F push ecx
    c.edx = c.esp + 0x28u;  // 00517B90 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00517B94 push edx
    W8(c.esp + 0x80u, uint8_t(0x13u));  // 00517B95 mov byte ptr [esp+0x80], 0x13
    CallAt(c, R32(0x9221CCu), 0x00517BA3);  // 00517B9D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00517BA3 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 00517BA9 mov [esp+0x20], eax
    if (ua == ub) {  // 00517BAD jnz 0x00517BB7
        W32(c.esp + 0x20u, 0x0u);  // 00517BAF mov dword ptr [esp+0x20], 0x00
    }
    c.eax = R32(0x921DBCu);  // 00517BB7 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 00517BBC mov eax, [eax+0x880]
    c.ecx = c.esp + 0x20u;  // 00517BC2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00517BC6 push ecx
    Push(c, c.eax);  // 00517BC7 push eax
    CallAt(c, R32(0x922688u), 0x00517BCE);  // 00517BC8 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00517BCE add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00517BD1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x12u));  // 00517BD5 mov byte ptr [esp+0x70], 0x12
    CallAt(c, 0x0011D640, 0x00517BDF);  // 00517BDA call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00517BDF lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517BE3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00517BEC);  // 00517BE7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00517BEC lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00517BF0 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x00517BFA);  // 00517BF5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00517BFA lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 00517BFE mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x00517C08);  // 00517C03 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00517C08 lea ecx, [esp+0x2C]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00517C0C mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00517C19);  // 00517C14 call 0x0011D640
    c.ecx = R32(c.esp + 0x68u);  // 00517C19 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00517C1D pop edi
    c.esi = Pop(c);  // 00517C1E pop esi
    c.ebp = Pop(c);  // 00517C1F pop ebp
    W32(c.fs_base, c.ecx);  // 00517C20 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00517C27 pop ebx
    c.esp = c.esp + 0x64u;  // 00517C28 add esp, 0x64
    return Ret(c);  // 00517C2B ret
}

// BroLvl_kasserine_pass_Event9P38Crash (00522D50): calls the script interface's GScr_GetVehicleNode ("targetname", "e9_p38_crash"), the script interface's ScrVehNode_GetAngles ("p38", "e9_p38_crasher", "v_p-38_wrockets"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, Scr_Wait, the script interface's ScrEnt_SetScriptNoteworthy ("noturrets"), BroScr_PlaneSpawnWingTurrets_50cal, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_PlaySound ("P38_Approach"), Scr_Wait, the script interface's GScr_Vehicle_StartPath, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetModel ("p-38_crashed_air"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlaySound ("plane_explode_a_effect"), the script interface's GScr_PlaySound ("P38_Crash"), the script interface's GScr_PlaySound ("plane_fire_trail"), Scr_Wait, the script interface's GScr_FreeSound, Scr_WaitTill, the script interface's GScr_Delete, the script interface's GScr_Spawn ("script_model"), the script interface's ScrEnt_SetAngles, the script interface's GScr_SetModel ("p-38_crashed_grd"), Scr_Wait, the script interface's GScr_PlaySound ("plane_explode_ground_a_effect"), the script interface's GScr_PlaySound ("search_destroy_exp"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, BroLvl_kasserine_pass_RocketExplosion_Wait_4F0830, Scr_Wait, the script interface's GScr_GetEntArray ("fire_ruin_plume_md_f25", "e9_p38_fire"), the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_Delete; sets to 1 the byte +0x70 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event9Lines, BroLvl_kasserine_pass_P38CrasherGuys; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event9P38Crash(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00522D50 push 0xFFFFFFFF
    Push(c, 0x348AF6u);  // 00522D52 push 0x348AF6
    c.eax = R32(c.fs_base);  // 00522D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00522D5D push eax
    W32(c.fs_base, c.esp);  // 00522D5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00522D65 sub esp, 0x48
    Push(c, c.ebx);  // 00522D68 push ebx
    Push(c, c.ebp);  // 00522D69 push ebp
    Push(c, c.esi);  // 00522D6A push esi
    Push(c, c.edi);  // 00522D6B push edi
    Push(c, 0x82DDA8u);  // 00522D6C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00522D71 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00522D7A);  // 00522D75 call 0x0011EB50
    Push(c, 0x802024u);  // 00522D7A push 0x802024
    c.ecx = c.esp + 0x18u;  // 00522D7F lea ecx, [esp+0x18]
    W32(c.esp + 0x64u, 0x0u);  // 00522D83 mov dword ptr [esp+0x64], 0x00
    CallAt(c, 0x0011EB50, 0x00522D90);  // 00522D8B call 0x0011EB50
    Push(c, 0x0u);  // 00522D90 push 0x00
    Push(c, 0x0u);  // 00522D92 push 0x00
    c.eax = c.esp + 0x20u;  // 00522D94 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00522D98 push eax
    c.ecx = c.esp + 0x20u;  // 00522D99 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00522D9D push ecx
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00522D9E mov byte ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221D0u), 0x00522DA9);  // 00522DA3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00522DA9 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00522DAC lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00522DB0 mov [esp+0x10], eax
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 00522DB4 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x00522DBE);  // 00522DB9 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00522DBE or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00522DC1 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.edi);  // 00522DC5 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00522DCE);  // 00522DC9 call 0x0011D640
    Push(c, 0x800B00u);  // 00522DCE push 0x800B00
    c.ecx = c.esp + 0x20u;  // 00522DD3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00522DDC);  // 00522DD7 call 0x0011EB50
    Push(c, 0x802014u);  // 00522DDC push 0x802014
    c.ecx = c.esp + 0x18u;  // 00522DE1 lea ecx, [esp+0x18]
    W32(c.esp + 0x64u, 0x2u);  // 00522DE5 mov dword ptr [esp+0x64], 0x02
    CallAt(c, 0x0011EB50, 0x00522DF2);  // 00522DED call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 00522DF2 mov bl, 0x03
    Push(c, 0x7FD130u);  // 00522DF4 push 0x7FD130
    c.ecx = c.esp + 0x1Cu;  // 00522DF9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 00522DFD mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011EB50, 0x00522E06);  // 00522E01 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 00522E06 mov edx, [esp+0x10]
    Push(c, c.edx);  // 00522E0A push edx
    c.eax = c.esp + 0x44u;  // 00522E0B lea eax, [esp+0x44]
    Push(c, c.eax);  // 00522E0F push eax
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00522E10 mov byte ptr [esp+0x68], 0x04
    CallAt(c, R32(0x922AF8u), 0x00522E1B);  // 00522E15 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00522E1B mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00522E1D mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00522E21 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 00522E24 mov ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edx);  // 00522E28 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00522E2C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00522E2F push ecx
    c.edx = c.esp + 0x58u;  // 00522E30 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00522E34 push edx
    W32(c.esp + 0x40u, c.eax);  // 00522E35 mov [esp+0x40], eax
    CallAt(c, R32(0x922AF0u), 0x00522E3F);  // 00522E39 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00522E3F mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00522E41 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00522E45 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00522E48 mov ecx, [0x00921DBC]
    W32(c.esp + 0x48u, c.edx);  // 00522E4E mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00522E52 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 00522E55 mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x844u);  // 00522E59 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00522E5F push eax
    c.edx = c.esp + 0x3Cu;  // 00522E60 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00522E64 push edx
    c.eax = c.esp + 0x4Cu;  // 00522E65 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00522E69 push eax
    c.ecx = c.esp + 0x38u;  // 00522E6A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00522E6E push ecx
    c.edx = c.esp + 0x34u;  // 00522E6F lea edx, [esp+0x34]
    Push(c, c.edx);  // 00522E73 push edx
    c.eax = c.esp + 0x3Cu;  // 00522E74 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00522E78 push eax
    CallAt(c, R32(0x9222FCu), 0x00522E7F);  // 00522E79 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 00522E7F add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 00522E82 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00522E86 mov esi, eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00522E88 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00522E91);  // 00522E8C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00522E91 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 00522E95 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x00522E9F);  // 00522E9A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00522E9F lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00522EA3 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00522EAC);  // 00522EA7 call 0x0011D640
    Push(c, 0x0u);  // 00522EAC push 0x00
    CallAt(c, 0x0011E4F0, 0x00522EB3);  // 00522EAE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00522EB3 add esp, 0x04
    Push(c, 0x7F60B4u);  // 00522EB6 push 0x7F60B4
    c.ecx = c.esp + 0x20u;  // 00522EBB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00522EC4);  // 00522EBF call 0x0011EB50
    Push(c, c.ecx);  // 00522EC4 push ecx
    c.edx = c.esp + 0x20u;  // 00522EC5 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00522EC9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00522ECB mov [esp+0x1C], esp
    Push(c, c.edx);  // 00522ECF push edx
    W32(c.esp + 0x68u, 0x5u);  // 00522ED0 mov dword ptr [esp+0x68], 0x05
    CallAt(c, 0x0011D5E0, 0x00522EDD);  // 00522ED8 call 0x0011D5E0
    Push(c, c.esi);  // 00522EDD push esi
    CallAt(c, R32(0x922C2Cu), 0x00522EE4);  // 00522EDE call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 00522EE4 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00522EE7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00522EEB mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00522EF4);  // 00522EEF call 0x0011D640
    Push(c, c.ecx);  // 00522EF4 push ecx
    c.eax = c.esp;  // 00522EF5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00522EF7 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00522EFB push ecx
    W32(c.eax, 0x0u);  // 00522EFC mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00522F02 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00522F04 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00522F08 mov [eax], esi
    CallAt(c, 0x00155610, 0x00522F0F);  // 00522F0A call 0x00155610
    c.eax = c.esp + 0x18u;  // 00522F0F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00522F13 push eax
    Push(c, c.esi);  // 00522F14 push esi
    CallAt(c, R32(0x92287Cu), 0x00522F1B);  // 00522F15 call [0x0092287C]
    c.esp = c.esp + 0x10u;  // 00522F1B add esp, 0x10
    Push(c, 0x802004u);  // 00522F1E push 0x802004
    c.ecx = c.esp + 0x20u;  // 00522F23 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00522F2C);  // 00522F27 call 0x0011EB50
    Push(c, 0x0u);  // 00522F2C push 0x00
    Push(c, 0x0u);  // 00522F2E push 0x00
    Push(c, 0x0u);  // 00522F30 push 0x00
    c.ecx = c.esp + 0x28u;  // 00522F32 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00522F36 push ecx
    Push(c, c.esi);  // 00522F37 push esi
    W32(c.esp + 0x74u, 0x6u);  // 00522F38 mov dword ptr [esp+0x74], 0x06
    CallAt(c, R32(0x9221DCu), 0x00522F46);  // 00522F40 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00522F46 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00522F49 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00522F4D mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00522F56);  // 00522F51 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00522F56 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00522F60);  // 00522F5B call 0x0011E4F0
    Push(c, c.esi);  // 00522F60 push esi
    CallAt(c, R32(0x922880u), 0x00522F67);  // 00522F61 call [0x00922880]
    Push(c, c.esi);  // 00522F67 push esi
    CallAt(c, 0x0011DB20, 0x00522F6D);  // 00522F68 call 0x0011DB20
    c.ebx = c.eax;  // 00522F6D mov ebx, eax
    c.esp = c.esp + 0xCu;  // 00522F6F add esp, 0x0C
    if (c.ebx == 0) {  // 00522F74 jnz 0x00522F7B
        c.ebx = 0x922E94u;  // 00522F76 mov ebx, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00522F7B push 0xFD2768EA
    c.ecx = c.ebx;  // 00522F80 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00522F87);  // 00522F82 call 0x0011DB70
    if (c.eax == 0) {  // 00522F89 jnz 0x00522F98
        Push(c, c.edi);  // 00522F8B push edi
        Push(c, 0xFD2768EAu);  // 00522F8C push 0xFD2768EA
        c.ecx = c.ebx;  // 00522F91 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00522F98);  // 00522F93 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 00522F98 mov edx, [esp+0x10]
    Push(c, 0x10u);  // 00522F9C push 0x10
    W32(c.eax, c.edx);  // 00522F9E mov [eax], edx
    CallAt(c, R32(0x922928u), 0x00522FA6);  // 00522FA0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00522FA6 add esp, 0x04
    if (c.eax != 0) {  // 00522FAB jz 0x00522FC3
        W32(c.eax, 0x7F4ADCu);  // 00522FAD mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x5211B0u);  // 00522FB3 mov dword ptr [eax+0x04], 0x5211B0
        W32(c.eax + 0x8u, c.esi);  // 00522FBA mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00522FBD mov byte ptr [eax+0x0C], 0x00
        goto loc_00522FC5;  // 00522FC1 jmp 0x00522FC5
    }
    c.eax = 0u;  // 00522FC3 xor eax, eax
loc_00522FC5:
    Push(c, 0x0u);  // 00522FC5 push 0x00
    Push(c, c.eax);  // 00522FC7 push eax
    Push(c, c.esi);  // 00522FC8 push esi
    Push(c, 0x0u);  // 00522FC9 push 0x00
    Push(c, 0x0u);  // 00522FCB push 0x00
    Push(c, 0x0u);  // 00522FCD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00522FD5);  // 00522FCF call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 00522FD5 xorps xmm0, xmm0
    c.eax = R32(0x921DBCu);  // 00522FD8 mov eax, [0x00921DBC]
    c.ebx = R32(c.eax + 0x8BCu);  // 00522FDD mov ebx, [eax+0x8BC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00522FE3 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00522FE9 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x18u);  // 00522FF1 push 0x18
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00522FF3 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922928u), 0x00522FFF);  // 00522FF9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00522FFF add esp, 0x1C
    if (c.eax != 0) {  // 00523004 jz 0x00523029
        c.ecx = R32(c.esp + 0x1Cu);  // 00523006 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x18u);  // 0052300A mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A4Cu);  // 0052300E mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x4F74A0u);  // 00523014 mov dword ptr [eax+0x04], 0x4F74A0
        W32(c.eax + 0x8u, c.ebx);  // 0052301B mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.esi);  // 0052301E mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ecx);  // 00523021 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 00523024 mov [eax+0x14], edx
        goto loc_0052302B;  // 00523027 jmp 0x0052302B
    }
    c.eax = 0u;  // 00523029 xor eax, eax
loc_0052302B:
    Push(c, 0x0u);  // 0052302B push 0x00
    Push(c, c.eax);  // 0052302D push eax
    Push(c, c.ebx);  // 0052302E push ebx
    Push(c, 0x0u);  // 0052302F push 0x00
    Push(c, 0x0u);  // 00523031 push 0x00
    Push(c, 0x0u);  // 00523033 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052303B);  // 00523035 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0052303B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00523040 add esp, 0x18
    if (c.eax != 0) {  // 00523045 jz 0x0052304C
        c.ecx = c.eax + 0x4u;  // 00523047 lea ecx, [eax+0x04]
        goto loc_0052304E;  // 0052304A jmp 0x0052304E
    }
    c.ecx = 0u;  // 0052304C xor ecx, ecx
loc_0052304E:
    c.eax = 0xA1767B13u;  // 0052304E mov eax, 0xA1767B13
    Push(c, c.eax);  // 00523053 push eax
    Push(c, c.ecx);  // 00523054 push ecx
    c.ecx = R32(c.ecx);  // 00523055 mov ecx, [ecx]
    c.eax = c.esp;  // 00523057 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00523059 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0052305D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00523064);  // 0052305F call 0x0011E570
    c.eax = R32(0x921DBCu);  // 00523064 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00523069 add esp, 0x08
    if (c.eax != 0) {  // 0052306E jz 0x00523075
        c.eax = c.eax + 0x4u;  // 00523070 add eax, 0x04
        goto loc_00523077;  // 00523073 jmp 0x00523077
    }
    c.eax = 0u;  // 00523075 xor eax, eax
loc_00523077:
    c.ebx = R32(c.eax);  // 00523077 mov ebx, [eax]
    Push(c, 0xCu);  // 00523079 push 0x0C
    CallAt(c, R32(0x922928u), 0x00523081);  // 0052307B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00523081 add esp, 0x04
    if (c.eax != 0) {  // 00523086 jz 0x0052309A
        W32(c.eax, 0x7F5BA0u);  // 00523088 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F6BB0u);  // 0052308E mov dword ptr [eax+0x04], 0x4F6BB0
        W32(c.eax + 0x8u, c.ebx);  // 00523095 mov [eax+0x08], ebx
        goto loc_0052309C;  // 00523098 jmp 0x0052309C
    }
    c.eax = 0u;  // 0052309A xor eax, eax
loc_0052309C:
    Push(c, 0x0u);  // 0052309C push 0x00
    Push(c, c.eax);  // 0052309E push eax
    Push(c, c.ebx);  // 0052309F push ebx
    Push(c, 0x0u);  // 005230A0 push 0x00
    Push(c, 0x0u);  // 005230A2 push 0x00
    Push(c, 0x0u);  // 005230A4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005230AC);  // 005230A6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005230AC add esp, 0x18
    Push(c, 0x801FF0u);  // 005230AF push 0x801FF0
    c.ecx = c.esp + 0x20u;  // 005230B4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005230BD);  // 005230B8 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 005230BD mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x844u);  // 005230C3 mov eax, [edx+0x844]
    Push(c, c.eax);  // 005230C9 push eax
    c.eax = c.esp + 0x20u;  // 005230CA lea eax, [esp+0x20]
    Push(c, c.eax);  // 005230CE push eax
    Push(c, c.esi);  // 005230CF push esi
    W32(c.esp + 0x6Cu, 0x7u);  // 005230D0 mov dword ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x922548u), 0x005230DE);  // 005230D8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005230DE add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 005230E1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 005230E5 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x005230EE);  // 005230E9 call 0x0011D640
    Push(c, 0x83AB88u);  // 005230EE push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 005230F3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005230FC);  // 005230F7 call 0x0011EB50
    c.ecx = c.esp + 0x4Cu;  // 005230FC lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00523100 push esi
    Push(c, c.ecx);  // 00523101 push ecx
    W32(c.esp + 0x68u, 0x8u);  // 00523102 mov dword ptr [esp+0x68], 0x08
    CallAt(c, R32(0x922B20u), 0x00523110);  // 0052310A call [0x00922B20]
    c.edx = R32(c.eax);  // 00523110 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00523112 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00523116 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00523119 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0052311D mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00523120 push 0x00
    c.eax = c.esp + 0x40u;  // 00523122 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00523126 push eax
    c.ecx = c.esp + 0x2Cu;  // 00523127 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0052312B push ecx
    W32(c.esp + 0x50u, c.edx);  // 0052312C mov [esp+0x50], edx
    CallAt(c, R32(0x9222F0u), 0x00523136);  // 00523130 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00523136 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00523139 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 0052313D mov ebp, eax
    W32(c.esp + 0x60u, c.edi);  // 0052313F mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00523148);  // 00523143 call 0x0011D640
    Push(c, c.esi);  // 00523148 push esi
    Push(c, c.ebp);  // 00523149 push ebp
    CallAt(c, R32(0x9224FCu), 0x00523150);  // 0052314A call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00523150 add esp, 0x08
    Push(c, 0x7F6A48u);  // 00523153 push 0x7F6A48
    c.ecx = c.esp + 0x20u;  // 00523158 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00523161);  // 0052315C call 0x0011EB50
    Push(c, 0x0u);  // 00523161 push 0x00
    Push(c, 0x0u);  // 00523163 push 0x00
    Push(c, 0x0u);  // 00523165 push 0x00
    c.edx = c.esp + 0x28u;  // 00523167 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0052316B push edx
    Push(c, c.ebp);  // 0052316C push ebp
    W32(c.esp + 0x74u, 0x9u);  // 0052316D mov dword ptr [esp+0x74], 0x09
    CallAt(c, R32(0x9221DCu), 0x0052317B);  // 00523175 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0052317B add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0052317E lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00523182 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0052318B);  // 00523186 call 0x0011D640
    Push(c, 0x801FE4u);  // 0052318B push 0x801FE4
    c.ecx = c.esp + 0x20u;  // 00523190 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00523199);  // 00523194 call 0x0011EB50
    Push(c, 0x0u);  // 00523199 push 0x00
    Push(c, 0x0u);  // 0052319B push 0x00
    Push(c, 0x0u);  // 0052319D push 0x00
    c.eax = c.esp + 0x28u;  // 0052319F lea eax, [esp+0x28]
    Push(c, c.eax);  // 005231A3 push eax
    W32(c.esp + 0x70u, 0xAu);  // 005231A4 mov dword ptr [esp+0x70], 0x0A
    Push(c, c.ebp);  // 005231AC push ebp
    CallAt(c, R32(0x9221DCu), 0x005231B3);  // 005231AD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005231B3 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005231B6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 005231BA mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x005231C3);  // 005231BE call 0x0011D640
    Push(c, 0x7F5E14u);  // 005231C3 push 0x7F5E14
    c.ecx = c.esp + 0x20u;  // 005231C8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005231D1);  // 005231CC call 0x0011EB50
    Push(c, 0x0u);  // 005231D1 push 0x00
    Push(c, 0x0u);  // 005231D3 push 0x00
    Push(c, 0x0u);  // 005231D5 push 0x00
    c.ecx = c.esp + 0x28u;  // 005231D7 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005231DB push ecx
    Push(c, c.esi);  // 005231DC push esi
    W32(c.esp + 0x74u, 0xBu);  // 005231DD mov dword ptr [esp+0x74], 0x0B
    CallAt(c, R32(0x9221DCu), 0x005231EB);  // 005231E5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005231EB add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005231EE lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 005231F2 mov ebx, eax
    W32(c.esp + 0x60u, c.edi);  // 005231F4 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x005231FD);  // 005231F8 call 0x0011D640
    Push(c, 0x40000000u);  // 005231FD push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00523207);  // 00523202 call 0x0011E4F0
    Push(c, c.ebx);  // 00523207 push ebx
    CallAt(c, R32(0x9221F4u), 0x0052320E);  // 00523208 call [0x009221F4]
    c.esp = c.esp + 0x8u;  // 0052320E add esp, 0x08
    c.eax = 0x485DE552u;  // 00523211 mov eax, 0x485DE552
    Push(c, c.eax);  // 00523216 push eax
    Push(c, c.ecx);  // 00523217 push ecx
    c.eax = c.esp;  // 00523218 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0052321A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0052321E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00523225);  // 00523220 call 0x0011E570
    Push(c, c.esi);  // 00523225 push esi
    CallAt(c, R32(0x922540u), 0x0052322C);  // 00523226 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0052322C add esp, 0x0C
    Push(c, 0x83AB98u);  // 0052322F push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 00523234 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0052323D);  // 00523238 call 0x0011EB50
    LoadSS(c, 0, R32(0x801FE0u));  // 0052323D movss xmm0, dword ptr [0x00801FE0]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00523245 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x801FDCu));  // 0052324B movss xmm0, dword ptr [0x00801FDC]
    Push(c, 0x0u);  // 00523253 push 0x00
    c.edx = c.esp + 0x38u;  // 00523255 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00523259 push edx
    c.eax = c.esp + 0x24u;  // 0052325A lea eax, [esp+0x24]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0052325E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x801FD8u));  // 00523264 movss xmm0, dword ptr [0x00801FD8]
    Push(c, c.eax);  // 0052326C push eax
    W32(c.esp + 0x6Cu, 0xCu);  // 0052326D mov dword ptr [esp+0x6C], 0x0C
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00523275 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x00523281);  // 0052327B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00523281 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00523284 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00523288 mov esi, eax
    W32(c.esp + 0x60u, c.edi);  // 0052328A mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00523293);  // 0052328E call 0x0011D640
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00523293 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0052329B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x801FD4u));  // 005232A1 movss xmm0, dword ptr [0x00801FD4]
    c.edx = R32(c.esp + 0x28u);  // 005232A9 mov edx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 005232AD sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005232B0 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC5Cu));  // 005232B6 movss xmm0, dword ptr [0x0083EC5C]
    c.eax = R32(c.esp + 0x38u);  // 005232BE mov eax, [esp+0x38]
    c.ecx = c.esp;  // 005232C2 mov ecx, esp
    W32(c.ecx, c.edx);  // 005232C4 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005232C6 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 005232CC mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 005232D0 mov [ecx+0x04], eax
    Push(c, c.esi);  // 005232D3 push esi
    W32(c.ecx + 0x8u, c.edx);  // 005232D4 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x005232DD);  // 005232D7 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005232DD add esp, 0x10
    Push(c, 0x801FC0u);  // 005232E0 push 0x801FC0
    c.ecx = c.esp + 0x20u;  // 005232E5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005232EE);  // 005232E9 call 0x0011EB50
    W32(c.esp + 0x60u, 0xDu);  // 005232EE mov dword ptr [esp+0x60], 0x0D
    c.eax = R32(0x921DBCu);  // 005232F6 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x844u);  // 005232FB mov eax, [eax+0x844]
    Push(c, c.eax);  // 00523301 push eax
    c.ecx = c.esp + 0x20u;  // 00523302 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00523306 push ecx
    Push(c, c.esi);  // 00523307 push esi
    CallAt(c, R32(0x922548u), 0x0052330E);  // 00523308 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0052330E add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00523311 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00523315 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0052331E);  // 00523319 call 0x0011D640
    Push(c, 0x0u);  // 0052331E push 0x00
    CallAt(c, 0x0011E4F0, 0x00523325);  // 00523320 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00523325 add esp, 0x04
    Push(c, 0x7F862Cu);  // 00523328 push 0x7F862C
    c.ecx = c.esp + 0x20u;  // 0052332D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00523336);  // 00523331 call 0x0011EB50
    Push(c, 0x0u);  // 00523336 push 0x00
    Push(c, 0x0u);  // 00523338 push 0x00
    Push(c, 0x0u);  // 0052333A push 0x00
    c.edx = c.esp + 0x28u;  // 0052333C lea edx, [esp+0x28]
    Push(c, c.edx);  // 00523340 push edx
    Push(c, c.esi);  // 00523341 push esi
    W32(c.esp + 0x74u, 0xEu);  // 00523342 mov dword ptr [esp+0x74], 0x0E
    CallAt(c, R32(0x9221DCu), 0x00523350);  // 0052334A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00523350 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00523353 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00523357 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00523360);  // 0052335B call 0x0011D640
    Push(c, 0x801FACu);  // 00523360 push 0x801FAC
    c.ecx = c.esp + 0x20u;  // 00523365 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0052336E);  // 00523369 call 0x0011EB50
    c.ecx = R32(0x921DD0u);  // 0052336E mov ecx, [0x00921DD0]
    Push(c, 0x0u);  // 00523374 push 0x00
    Push(c, 0x0u);  // 00523376 push 0x00
    Push(c, 0x0u);  // 00523378 push 0x00
    c.eax = c.esp + 0x28u;  // 0052337A lea eax, [esp+0x28]
    Push(c, c.eax);  // 0052337E push eax
    Push(c, c.ecx);  // 0052337F push ecx
    W32(c.esp + 0x74u, 0xFu);  // 00523380 mov dword ptr [esp+0x74], 0x0F
    CallAt(c, R32(0x9221DCu), 0x0052338E);  // 00523388 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0052338E add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00523391 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00523395 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0052339E);  // 00523399 call 0x0011D640
    c.edx = c.esp + 0x4Cu;  // 0052339E lea edx, [esp+0x4C]
    Push(c, c.esi);  // 005233A2 push esi
    Push(c, c.edx);  // 005233A3 push edx
    CallAt(c, R32(0x922B20u), 0x005233AA);  // 005233A4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005233AA mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005233AC mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005233B0 mov edx, [eax+0x04]
    Push(c, 0x459C4000u);  // 005233B3 push 0x459C4000
    c.ecx = c.esp + 0x40u;  // 005233B8 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005233BC push ecx
    W32(c.esp + 0x48u, c.edx);  // 005233BD mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005233C1 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005233C4 push 0x40000000
    Push(c, 0x3F666666u);  // 005233C9 push 0x3F666666
    W32(c.esp + 0x54u, c.eax);  // 005233CE mov [esp+0x54], eax
    CallAt(c, R32(0x922444u), 0x005233D8);  // 005233D2 call [0x00922444]
    c.eax = R32(0x921DBCu);  // 005233D8 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005233DD add esp, 0x18
    if (c.eax != 0) {  // 005233E2 jz 0x005233E9
        c.eax = c.eax + 0x4u;  // 005233E4 add eax, 0x04
        goto loc_005233EB;  // 005233E7 jmp 0x005233EB
    }
    c.eax = 0u;  // 005233E9 xor eax, eax
loc_005233EB:
    c.ebx = R32(c.eax);  // 005233EB mov ebx, [eax]
    Push(c, 0xCu);  // 005233ED push 0x0C
    CallAt(c, R32(0x922928u), 0x005233F5);  // 005233EF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005233F5 add esp, 0x04
    if (c.eax != 0) {  // 005233FA jz 0x0052340E
        W32(c.eax, 0x7F5BA0u);  // 005233FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x505700u);  // 00523402 mov dword ptr [eax+0x04], 0x505700
        W32(c.eax + 0x8u, c.ebx);  // 00523409 mov [eax+0x08], ebx
        goto loc_00523410;  // 0052340C jmp 0x00523410
    }
    c.eax = 0u;  // 0052340E xor eax, eax
loc_00523410:
    Push(c, 0x0u);  // 00523410 push 0x00
    Push(c, c.eax);  // 00523412 push eax
    Push(c, c.ebx);  // 00523413 push ebx
    Push(c, 0x0u);  // 00523414 push 0x00
    Push(c, 0x0u);  // 00523416 push 0x00
    Push(c, 0x0u);  // 00523418 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00523420);  // 0052341A call [0x0092216C]
    c.edx = c.esp + 0x64u;  // 00523420 lea edx, [esp+0x64]
    Push(c, c.esi);  // 00523424 push esi
    Push(c, c.edx);  // 00523425 push edx
    CallAt(c, R32(0x922B20u), 0x0052342C);  // 00523426 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0052342C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0052342E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00523431 mov eax, [eax+0x08]
    Push(c, 0x41C80000u);  // 00523434 push 0x41C80000
    W32(c.esp + 0x4Cu, c.ecx);  // 00523439 mov [esp+0x4C], ecx
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0052343D movss xmm2, dword ptr [esp+0x4C]
    Push(c, 0x43C80000u);  // 00523443 push 0x43C80000
    W32(c.esp + 0x58u, c.eax);  // 00523448 mov [esp+0x58], eax
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0052344C movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 00523452 addss xmm0, [0x0083EB98]
    c.ecx = c.esp + 0x5Cu;  // 0052345A lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.edx);  // 0052345E mov [esp+0x54], edx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00523462 movss xmm1, dword ptr [esp+0x54]
    Push(c, 0x447A0000u);  // 00523468 push 0x447A0000
    Push(c, c.ecx);  // 0052346D push ecx
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0052346E movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00523474 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0052347A movss [esp+0x6C], xmm0
    CallAt(c, R32(0x922428u), 0x00523486);  // 00523480 call [0x00922428]
    c.edx = c.esp + 0x7Cu;  // 00523486 lea edx, [esp+0x7C]
    Push(c, c.esi);  // 0052348A push esi
    Push(c, c.edx);  // 0052348B push edx
    CallAt(c, R32(0x922B20u), 0x00523492);  // 0052348C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00523492 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 00523494 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00523498 mov edx, [eax+0x04]
    c.ecx = R32(0x921DD0u);  // 0052349B mov ecx, [0x00921DD0]
    W32(c.esp + 0x70u, c.edx);  // 005234A1 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 005234A5 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005234A8 push ecx
    c.edx = c.esp + 0x7Cu;  // 005234A9 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 005234AD push edx
    W32(c.esp + 0x7Cu, c.eax);  // 005234AE mov [esp+0x7C], eax
    CallAt(c, R32(0x922B20u), 0x005234B8);  // 005234B2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005234B8 mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 005234BA mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 005234BE mov edx, [eax+0x04]
    c.esp = c.esp + 0x40u;  // 005234C1 add esp, 0x40
    W32(c.esp + 0x2Cu, c.edx);  // 005234C4 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 005234C8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 005234CB lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005234CF push ecx
    c.edx = c.esp + 0x2Cu;  // 005234D0 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005234D4 push edx
    W32(c.esp + 0x38u, c.eax);  // 005234D5 mov [esp+0x38], eax
    CallAt(c, R32(0x92226Cu), 0x005234DF);  // 005234D9 call [0x0092226C]
    x87_push(c, double(F(0x801FA8u)));  // 005234DF fld [0x00801FA8]
    c.esp = c.esp + 0x8u;  // 005234E5 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005234E8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005234EA fstp st0
    if (da > db) {  // 005234EC jbe 0x0052355D
        Push(c, c.ecx);  // 005234EE push ecx
        c.ecx = c.esp;  // 005234EF mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 005234F1 mov [esp+0x20], esp
        Push(c, 0x922E90u);  // 005234F5 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x005234FF);  // 005234FA call 0x0011D5E0
        Push(c, c.ecx);  // 005234FF push ecx
        c.eax = c.esp;  // 00523500 mov eax, esp
        W32(c.eax, 0x1u);  // 00523502 mov dword ptr [eax], 0x01
        W32(c.esp + 0x24u, c.esp);  // 00523508 mov [esp+0x24], esp
        Push(c, c.ecx);  // 0052350C push ecx
        c.eax = c.esp;  // 0052350D mov eax, esp
        W32(c.eax, 0x0u);  // 0052350F mov dword ptr [eax], 0x00
        W32(c.esp + 0x28u, c.esp);  // 00523515 mov [esp+0x28], esp
        Push(c, c.ecx);  // 00523519 push ecx
        c.eax = c.esp;  // 0052351A mov eax, esp
        W32(c.eax, 0x1u);  // 0052351C mov dword ptr [eax], 0x01
        W32(c.esp + 0x2Cu, c.esp);  // 00523522 mov [esp+0x2C], esp
        Push(c, c.ecx);  // 00523526 push ecx
        c.eax = c.esp;  // 00523527 mov eax, esp
        W32(c.eax, 0x1u);  // 00523529 mov dword ptr [eax], 0x01
        W32(c.esp + 0x30u, c.esp);  // 0052352F mov [esp+0x30], esp
        Push(c, c.ecx);  // 00523533 push ecx
        c.eax = c.esp;  // 00523534 mov eax, esp
        W32(c.eax, 0x1u);  // 00523536 mov dword ptr [eax], 0x01
        W32(c.esp + 0x34u, c.esp);  // 0052353C mov [esp+0x34], esp
        Push(c, c.ecx);  // 00523540 push ecx
        c.ecx = R32(0x921DBCu);  // 00523541 mov ecx, [0x00921DBC]
        c.edx = R32(c.ecx + 0x7F8u);  // 00523547 mov edx, [ecx+0x7F8]
        c.eax = c.esp;  // 0052354D mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0052354F mov [esp+0x38], esp
        W32(c.eax, c.edx);  // 00523553 mov [eax], edx
        CallAt(c, 0x004F0830, 0x0052355A);  // 00523555 call 0x004F0830
        c.esp = c.esp + 0x1Cu;  // 0052355A add esp, 0x1C
    }
    Push(c, 0x40800000u);  // 0052355D push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00523567);  // 00523562 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00523567 add esp, 0x04
    Push(c, 0x801F90u);  // 0052356A push 0x801F90
    c.ecx = c.esp + 0x28u;  // 0052356F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00523578);  // 00523573 call 0x0011EB50
    Push(c, 0x80117Cu);  // 00523578 push 0x80117C
    c.ecx = c.esp + 0x24u;  // 0052357D lea ecx, [esp+0x24]
    W32(c.esp + 0x64u, 0x10u);  // 00523581 mov dword ptr [esp+0x64], 0x10
    CallAt(c, 0x0011EB50, 0x0052358E);  // 00523589 call 0x0011EB50
    Push(c, 0x0u);  // 0052358E push 0x00
    Push(c, 0x0u);  // 00523590 push 0x00
    Push(c, 0x0u);  // 00523592 push 0x00
    c.eax = c.esp + 0x2Cu;  // 00523594 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00523598 push 0xD786B4C
    Push(c, c.eax);  // 0052359D push eax
    W8(c.esp + 0x74u, uint8_t(0x11u));  // 0052359E mov byte ptr [esp+0x74], 0x11
    CallAt(c, R32(0x9221C4u), 0x005235A9);  // 005235A3 call [0x009221C4]
    Push(c, 0x0u);  // 005235A9 push 0x00
    Push(c, 0x0u);  // 005235AB push 0x00
    Push(c, 0x0u);  // 005235AD push 0x00
    c.ecx = c.esp + 0x44u;  // 005235AF lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005235B3 push ecx
    Push(c, c.eax);  // 005235B4 push eax
    CallAt(c, R32(0x9221DCu), 0x005235BB);  // 005235B5 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 005235BB add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 005235BE lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t(0x10u));  // 005235C2 mov byte ptr [esp+0x60], 0x10
    CallAt(c, 0x0011D640, 0x005235CC);  // 005235C7 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 005235CC lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.edi);  // 005235D0 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x005235D9);  // 005235D4 call 0x0011D640
    Push(c, 0x41800000u);  // 005235D9 push 0x41800000
    CallAt(c, 0x0011E4F0, 0x005235E3);  // 005235DE call 0x0011E4F0
    Push(c, c.ebp);  // 005235E3 push ebp
    CallAt(c, R32(0x922540u), 0x005235EA);  // 005235E4 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 005235EA mov ecx, [esp+0x60]
    c.esp = c.esp + 0x8u;  // 005235EE add esp, 0x08
    c.edi = Pop(c);  // 005235F1 pop edi
    c.esi = Pop(c);  // 005235F2 pop esi
    c.ebp = Pop(c);  // 005235F3 pop ebp
    W32(c.fs_base, c.ecx);  // 005235F4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005235FB pop ebx
    c.esp = c.esp + 0x54u;  // 005235FC add esp, 0x54
    return Ret(c);  // 005235FF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00514FB0) { decomp::BroLvl_kasserine_pass_SpawnConvoyGroup(ctx); }
DECOMP_FUNC(00517060) { decomp::BroLvl_kasserine_pass_Event3TankCommander(ctx); }
DECOMP_FUNC(00522D50) { decomp::BroLvl_kasserine_pass_Event9P38Crash(ctx); }
