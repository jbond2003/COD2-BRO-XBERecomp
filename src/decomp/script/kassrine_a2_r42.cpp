// script / KASSRINE mission section, agent 2 round 42: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasserine_Event1MedicScene (005339D0): calls the script interface's GScr_GetEntArray ("ev01_medic_scene_medic0"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's GScr_GetEntArray ("ev01_medic_scene_medic1"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's GScr_GetEntArray ("ev01_medic_scene_wounded"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetAnimname ("medica"), the script interface's ScrEnt_SetAnimname ("medicb"), the script interface's ScrEnt_SetAnimname ("wounded"), ScrField_hasweapon (3 times), BroScr_PutGunInHand (3 times), the script interface's GScr_GetEntArray ("ev01_medic_scene_jeep"), BroScr_SpawnVehicleFromEnt ("ev01_medic_scene_jeep"), the script interface's ScrEnt_SetAnimname ("jeep"), the script interface's GScr_Vehicle_Clear200, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev01_medic_scene_stretcher"), BroScr_ReplaceWithScriptModel, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetAnimname ("stretcher"), the script interface's GScr_SetEntFlag400, the script interface's GScr_LinkTo; in an SEH frame, its script strings released
void BroLvl_kasserine_Event1MedicScene(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005339D0 push 0xFFFFFFFF
    Push(c, 0x349974u);  // 005339D2 push 0x349974
    c.eax = R32(c.fs_base);  // 005339D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005339DD push eax
    W32(c.fs_base, c.esp);  // 005339DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005339E5 sub esp, 0x24
    Push(c, c.ebx);  // 005339E8 push ebx
    Push(c, c.esi);  // 005339E9 push esi
    Push(c, c.edi);  // 005339EA push edi
    Push(c, 0x8026D8u);  // 005339EB push 0x8026D8
    c.ecx = c.esp + 0x10u;  // 005339F0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005339F9);  // 005339F4 call 0x0011EB50
    Push(c, 0x0u);  // 005339F9 push 0x00
    Push(c, 0x0u);  // 005339FB push 0x00
    Push(c, 0x0u);  // 005339FD push 0x00
    c.eax = c.esp + 0x18u;  // 005339FF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00533A03 push 0xD786B4C
    Push(c, c.eax);  // 00533A08 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00533A09 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00533A17);  // 00533A11 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00533A17 mov ecx, [0x00921E04]
    W32(c.ecx + 0x918u, c.eax);  // 00533A1D mov [ecx+0x918], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 00533A23 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00533A26 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00533A29 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00533A2D mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533A36);  // 00533A31 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00533A36 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x918u);  // 00533A3C mov eax, [edx+0x918]
    Push(c, 0x0u);  // 00533A42 push 0x00
    Push(c, c.eax);  // 00533A44 push eax
    CallAt(c, R32(0x922520u), 0x00533A4B);  // 00533A45 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00533A4B mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00533A51 add esp, 0x08
    W32(c.ecx + 0x918u, c.eax);  // 00533A54 mov [ecx+0x918], eax
    c.edx = R32(0x921E04u);  // 00533A5A mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00533A60 push 0x7F6000
    Push(c, c.ecx);  // 00533A65 push ecx
    c.ecx = R32(c.edx + 0x918u);  // 00533A66 mov ecx, [edx+0x918]
    c.eax = c.esp;  // 00533A6C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00533A6E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00533A72 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00533A79);  // 00533A74 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00533A79 add esp, 0x08
    Push(c, 0x8026C0u);  // 00533A7C push 0x8026C0
    c.ecx = c.esp + 0x10u;  // 00533A81 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533A8A);  // 00533A85 call 0x0011EB50
    Push(c, 0x0u);  // 00533A8A push 0x00
    Push(c, 0x0u);  // 00533A8C push 0x00
    Push(c, 0x0u);  // 00533A8E push 0x00
    c.edx = c.esp + 0x18u;  // 00533A90 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00533A94 push 0xD786B4C
    Push(c, c.edx);  // 00533A99 push edx
    W32(c.esp + 0x4Cu, 0x1u);  // 00533A9A mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00533AA8);  // 00533AA2 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00533AA8 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8ACu, c.eax);  // 00533AAE mov [ecx+0x8AC], eax
    c.esp = c.esp + 0x14u;  // 00533AB4 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00533AB7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00533ABB mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533AC4);  // 00533ABF call 0x0011D640
    c.edx = R32(0x921E04u);  // 00533AC4 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8ACu);  // 00533ACA mov eax, [edx+0x8AC]
    Push(c, 0x0u);  // 00533AD0 push 0x00
    Push(c, c.eax);  // 00533AD2 push eax
    CallAt(c, R32(0x922520u), 0x00533AD9);  // 00533AD3 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00533AD9 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00533ADF add esp, 0x08
    W32(c.ecx + 0x8ACu, c.eax);  // 00533AE2 mov [ecx+0x8AC], eax
    c.edx = R32(0x921E04u);  // 00533AE8 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00533AEE push 0x7F6000
    Push(c, c.ecx);  // 00533AF3 push ecx
    c.ecx = R32(c.edx + 0x8ACu);  // 00533AF4 mov ecx, [edx+0x8AC]
    c.eax = c.esp;  // 00533AFA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00533AFC mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00533B00 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00533B07);  // 00533B02 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00533B07 add esp, 0x08
    Push(c, 0x8026A4u);  // 00533B0A push 0x8026A4
    c.ecx = c.esp + 0x10u;  // 00533B0F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533B18);  // 00533B13 call 0x0011EB50
    Push(c, 0x0u);  // 00533B18 push 0x00
    W32(c.esp + 0x3Cu, 0x2u);  // 00533B1A mov dword ptr [esp+0x3C], 0x02
    Push(c, 0x0u);  // 00533B22 push 0x00
    Push(c, 0x0u);  // 00533B24 push 0x00
    c.edx = c.esp + 0x18u;  // 00533B26 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00533B2A push 0xD786B4C
    Push(c, c.edx);  // 00533B2F push edx
    CallAt(c, R32(0x9221C4u), 0x00533B36);  // 00533B30 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00533B36 mov ecx, [0x00921E04]
    W32(c.ecx + 0x99Cu, c.eax);  // 00533B3C mov [ecx+0x99C], eax
    c.esp = c.esp + 0x14u;  // 00533B42 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00533B45 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00533B49 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533B52);  // 00533B4D call 0x0011D640
    c.edx = R32(0x921E04u);  // 00533B52 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x99Cu);  // 00533B58 mov eax, [edx+0x99C]
    Push(c, 0x0u);  // 00533B5E push 0x00
    Push(c, c.eax);  // 00533B60 push eax
    CallAt(c, R32(0x922520u), 0x00533B67);  // 00533B61 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00533B67 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00533B6D add esp, 0x08
    W32(c.ecx + 0x99Cu, c.eax);  // 00533B70 mov [ecx+0x99C], eax
    c.edx = R32(0x921E04u);  // 00533B76 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00533B7C push 0x7F6000
    Push(c, c.ecx);  // 00533B81 push ecx
    c.ecx = R32(c.edx + 0x99Cu);  // 00533B82 mov ecx, [edx+0x99C]
    c.eax = c.esp;  // 00533B88 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00533B8A mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00533B8E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00533B95);  // 00533B90 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00533B95 add esp, 0x08
    Push(c, 0x80269Cu);  // 00533B98 push 0x80269C
    c.ecx = c.esp + 0x10u;  // 00533B9D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533BA6);  // 00533BA1 call 0x0011EB50
    c.edi = R32(0x921E04u);  // 00533BA6 mov edi, [0x00921E04]
    Push(c, c.ecx);  // 00533BAC push ecx
    c.edx = c.esp + 0x10u;  // 00533BAD lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00533BB1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00533BB3 mov [esp+0x18], esp
    Push(c, c.edx);  // 00533BB7 push edx
    W32(c.esp + 0x40u, 0x3u);  // 00533BB8 mov dword ptr [esp+0x40], 0x03
    c.edi = c.edi + 0x918u;  // 00533BC0 add edi, 0x918
    CallAt(c, 0x0011D5E0, 0x00533BCB);  // 00533BC6 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00533BCB mov eax, [edi]
    Push(c, c.eax);  // 00533BCD push eax
    CallAt(c, R32(0x922C44u), 0x00533BD4);  // 00533BCE call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00533BD4 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00533BD7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00533BDB mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533BE4);  // 00533BDF call 0x0011D640
    Push(c, 0x802694u);  // 00533BE4 push 0x802694
    c.ecx = c.esp + 0x10u;  // 00533BE9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533BF2);  // 00533BED call 0x0011EB50
    c.edi = R32(0x921E04u);  // 00533BF2 mov edi, [0x00921E04]
    Push(c, c.ecx);  // 00533BF8 push ecx
    c.edx = c.esp + 0x10u;  // 00533BF9 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00533BFD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00533BFF mov [esp+0x18], esp
    Push(c, c.edx);  // 00533C03 push edx
    W32(c.esp + 0x40u, 0x4u);  // 00533C04 mov dword ptr [esp+0x40], 0x04
    c.edi = c.edi + 0x8ACu;  // 00533C0C add edi, 0x8AC
    CallAt(c, 0x0011D5E0, 0x00533C17);  // 00533C12 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00533C17 mov eax, [edi]
    Push(c, c.eax);  // 00533C19 push eax
    CallAt(c, R32(0x922C44u), 0x00533C20);  // 00533C1A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00533C20 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00533C23 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00533C27 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533C30);  // 00533C2B call 0x0011D640
    Push(c, 0x83AADCu);  // 00533C30 push 0x83AADC
    c.ecx = c.esp + 0x10u;  // 00533C35 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533C3E);  // 00533C39 call 0x0011EB50
    c.edi = R32(0x921E04u);  // 00533C3E mov edi, [0x00921E04]
    Push(c, c.ecx);  // 00533C44 push ecx
    c.edx = c.esp + 0x10u;  // 00533C45 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00533C49 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00533C4B mov [esp+0x18], esp
    Push(c, c.edx);  // 00533C4F push edx
    W32(c.esp + 0x40u, 0x5u);  // 00533C50 mov dword ptr [esp+0x40], 0x05
    c.edi = c.edi + 0x99Cu;  // 00533C58 add edi, 0x99C
    CallAt(c, 0x0011D5E0, 0x00533C63);  // 00533C5E call 0x0011D5E0
    c.eax = R32(c.edi);  // 00533C63 mov eax, [edi]
    Push(c, c.eax);  // 00533C65 push eax
    CallAt(c, R32(0x922C44u), 0x00533C6C);  // 00533C66 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00533C6C add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00533C6F lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00533C73 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533C7C);  // 00533C77 call 0x0011D640
    Push(c, c.ecx);  // 00533C7C push ecx
    c.ecx = R32(0x921E04u);  // 00533C7D mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x918u);  // 00533C83 mov edx, [ecx+0x918]
    c.eax = c.esp;  // 00533C89 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00533C8B mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00533C8F mov [eax], edx
    CallAt(c, 0x001951F0, 0x00533C96);  // 00533C91 call 0x001951F0
    W32(c.eax, 0x0u);  // 00533C96 mov dword ptr [eax], 0x00
    c.ecx = R32(0x921E04u);  // 00533C9C mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x8ACu);  // 00533CA2 mov edx, [ecx+0x8AC]
    c.eax = c.esp;  // 00533CA8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00533CAA mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00533CAE mov [eax], edx
    CallAt(c, 0x001951F0, 0x00533CB5);  // 00533CB0 call 0x001951F0
    W32(c.eax, 0x0u);  // 00533CB5 mov dword ptr [eax], 0x00
    c.ecx = R32(0x921E04u);  // 00533CBB mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x99Cu);  // 00533CC1 mov edx, [ecx+0x99C]
    c.eax = c.esp;  // 00533CC7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00533CC9 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00533CCD mov [eax], edx
    CallAt(c, 0x001951F0, 0x00533CD4);  // 00533CCF call 0x001951F0
    W32(c.eax, 0x0u);  // 00533CD4 mov dword ptr [eax], 0x00
    c.esp = c.esp + 0x4u;  // 00533CDA add esp, 0x04
    c.eax = 0x36B1A5u;  // 00533CDD mov eax, 0x36B1A5
    Push(c, c.eax);  // 00533CE2 push eax
    Push(c, c.ecx);  // 00533CE3 push ecx
    c.ecx = R32(0x921E04u);  // 00533CE4 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x918u);  // 00533CEA mov edx, [ecx+0x918]
    c.eax = c.esp;  // 00533CF0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00533CF2 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00533CF6 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00533CFD);  // 00533CF8 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00533CFD add esp, 0x08
    c.eax = 0x36B1A5u;  // 00533D00 mov eax, 0x36B1A5
    Push(c, c.eax);  // 00533D05 push eax
    Push(c, c.ecx);  // 00533D06 push ecx
    c.ecx = R32(0x921E04u);  // 00533D07 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x8ACu);  // 00533D0D mov edx, [ecx+0x8AC]
    c.eax = c.esp;  // 00533D13 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00533D15 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00533D19 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00533D20);  // 00533D1B call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00533D20 add esp, 0x08
    c.eax = 0x36B1A5u;  // 00533D23 mov eax, 0x36B1A5
    Push(c, c.eax);  // 00533D28 push eax
    Push(c, c.ecx);  // 00533D29 push ecx
    c.ecx = R32(0x921E04u);  // 00533D2A mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x99Cu);  // 00533D30 mov edx, [ecx+0x99C]
    c.eax = c.esp;  // 00533D36 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00533D38 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00533D3C mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00533D43);  // 00533D3E call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00533D43 add esp, 0x08
    Push(c, 0x80267Cu);  // 00533D46 push 0x80267C
    c.ecx = c.esp + 0x10u;  // 00533D4B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533D54);  // 00533D4F call 0x0011EB50
    Push(c, 0x0u);  // 00533D54 push 0x00
    Push(c, 0x0u);  // 00533D56 push 0x00
    Push(c, 0x0u);  // 00533D58 push 0x00
    c.eax = c.esp + 0x18u;  // 00533D5A lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00533D5E push 0xD786B4C
    Push(c, c.eax);  // 00533D63 push eax
    W32(c.esp + 0x4Cu, 0x6u);  // 00533D64 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x9221C4u), 0x00533D72);  // 00533D6C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00533D72 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00533D75 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00533D79 mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 00533D7B mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533D84);  // 00533D7F call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00533D84 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x8A8u);  // 00533D8A mov edx, [ecx+0x8A8]
    Push(c, c.edx);  // 00533D90 push edx
    Push(c, c.ecx);  // 00533D91 push ecx
    c.ecx = c.esp;  // 00533D92 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00533D94 mov [esp+0x1C], esp
    Push(c, 0x80267Cu);  // 00533D98 push 0x80267C
    CallAt(c, 0x0011EB50, 0x00533DA2);  // 00533D9D call 0x0011EB50
    Push(c, c.ecx);  // 00533DA2 push ecx
    c.eax = c.esp;  // 00533DA3 mov eax, esp
    W32(c.eax, c.edi);  // 00533DA5 mov [eax], edi
    c.eax = c.esp + 0x18u;  // 00533DA7 lea eax, [esp+0x18]
    W32(c.esp + 0x20u, c.esp);  // 00533DAB mov [esp+0x20], esp
    Push(c, c.eax);  // 00533DAF push eax
    CallAt(c, 0x00133EB0, 0x00533DB5);  // 00533DB0 call 0x00133EB0
    c.ebx = R32(c.eax);  // 00533DB5 mov ebx, [eax]
    c.esp = c.esp + 0x10u;  // 00533DB7 add esp, 0x10
    Push(c, 0x7F82A4u);  // 00533DBA push 0x7F82A4
    c.ecx = c.esp + 0x10u;  // 00533DBF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533DC8);  // 00533DC3 call 0x0011EB50
    Push(c, c.ecx);  // 00533DC8 push ecx
    c.edx = c.esp + 0x10u;  // 00533DC9 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00533DCD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00533DCF mov [esp+0x18], esp
    Push(c, c.edx);  // 00533DD3 push edx
    W32(c.esp + 0x40u, 0x7u);  // 00533DD4 mov dword ptr [esp+0x40], 0x07
    CallAt(c, 0x0011D5E0, 0x00533DE1);  // 00533DDC call 0x0011D5E0
    Push(c, c.ebx);  // 00533DE1 push ebx
    CallAt(c, R32(0x922C44u), 0x00533DE8);  // 00533DE2 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00533DE8 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00533DEB lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00533DEF mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533DF8);  // 00533DF3 call 0x0011D640
    Push(c, c.ebx);  // 00533DF8 push ebx
    CallAt(c, R32(0x9228B0u), 0x00533DFF);  // 00533DF9 call [0x009228B0]
    Push(c, c.edi);  // 00533DFF push edi
    CallAt(c, R32(0x922540u), 0x00533E06);  // 00533E00 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00533E06 add esp, 0x08
    Push(c, 0x802660u);  // 00533E09 push 0x802660
    c.ecx = c.esp + 0x10u;  // 00533E0E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533E17);  // 00533E12 call 0x0011EB50
    Push(c, 0x0u);  // 00533E17 push 0x00
    Push(c, 0x0u);  // 00533E19 push 0x00
    Push(c, 0x0u);  // 00533E1B push 0x00
    c.eax = c.esp + 0x18u;  // 00533E1D lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00533E21 push 0xD786B4C
    Push(c, c.eax);  // 00533E26 push eax
    W32(c.esp + 0x4Cu, 0x8u);  // 00533E27 mov dword ptr [esp+0x4C], 0x08
    CallAt(c, R32(0x9221C4u), 0x00533E35);  // 00533E2F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00533E35 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00533E38 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00533E3C mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 00533E3E mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533E47);  // 00533E42 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00533E47 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x8A8u);  // 00533E4D mov edx, [ecx+0x8A8]
    Push(c, c.edx);  // 00533E53 push edx
    Push(c, c.ecx);  // 00533E54 push ecx
    c.eax = c.esp;  // 00533E55 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00533E57 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00533E5B mov [eax], edi
    c.eax = c.esp + 0x1Cu;  // 00533E5D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00533E61 push eax
    CallAt(c, 0x00134100, 0x00533E67);  // 00533E62 call 0x00134100
    c.xmm[0] = X86Xmm{};  // 00533E67 xorps xmm0, xmm0
    c.edi = R32(c.eax);  // 00533E6A mov edi, [eax]
    LoadSS(c, 1, R32(0x83EB64u));  // 00533E6C movss xmm1, dword ptr [0x0083EB64]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00533E74 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00533E7A mov edx, [esp+0x24]
    c.ecx = c.esp;  // 00533E7E mov ecx, esp
    W32(c.ecx, c.edx);  // 00533E80 mov [ecx], edx
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00533E82 movss [esp+0x28], xmm1
    c.eax = R32(c.esp + 0x28u);  // 00533E88 mov eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00533E8C movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 00533E92 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 00533E96 mov [ecx+0x04], eax
    Push(c, c.edi);  // 00533E99 push edi
    W32(c.ecx + 0x8u, c.edx);  // 00533E9A mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00533EA3);  // 00533E9D call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00533EA3 add esp, 0x10
    Push(c, 0x83AB88u);  // 00533EA6 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00533EAB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00533EB4);  // 00533EAF call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 00533EB4 lea eax, [esp+0x24]
    Push(c, c.edi);  // 00533EB8 push edi
    Push(c, c.eax);  // 00533EB9 push eax
    W32(c.esp + 0x40u, 0x9u);  // 00533EBA mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x922B20u), 0x00533EC8);  // 00533EC2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00533EC8 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00533ECA mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00533ECE mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00533ED1 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00533ED5 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00533ED8 push 0x00
    c.ecx = c.esp + 0x24u;  // 00533EDA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00533EDE push ecx
    c.edx = c.esp + 0x1Cu;  // 00533EDF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00533EE3 push edx
    W32(c.esp + 0x34u, c.eax);  // 00533EE4 mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x00533EEE);  // 00533EE8 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00533EEE add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00533EF1 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 00533EF5 mov ebx, eax
    W32(c.esp + 0x38u, c.esi);  // 00533EF7 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533F00);  // 00533EFB call 0x0011D640
    Push(c, 0x802654u);  // 00533F00 push 0x802654
    c.ecx = c.esp + 0x14u;  // 00533F05 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00533F0E);  // 00533F09 call 0x0011EB50
    Push(c, c.ecx);  // 00533F0E push ecx
    c.eax = c.esp + 0x14u;  // 00533F0F lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00533F13 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00533F15 mov [esp+0x18], esp
    Push(c, c.eax);  // 00533F19 push eax
    W32(c.esp + 0x40u, 0xAu);  // 00533F1A mov dword ptr [esp+0x40], 0x0A
    CallAt(c, 0x0011D5E0, 0x00533F27);  // 00533F22 call 0x0011D5E0
    Push(c, c.ebx);  // 00533F27 push ebx
    CallAt(c, R32(0x922C44u), 0x00533F2E);  // 00533F28 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00533F2E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00533F31 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00533F35 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00533F3E);  // 00533F39 call 0x0011D640
    Push(c, c.ebx);  // 00533F3E push ebx
    CallAt(c, R32(0x922568u), 0x00533F45);  // 00533F3F call [0x00922568]
    Push(c, c.ebx);  // 00533F45 push ebx
    Push(c, c.edi);  // 00533F46 push edi
    CallAt(c, R32(0x9224FCu), 0x00533F4D);  // 00533F47 call [0x009224FC]
    c.ecx = R32(c.esp + 0x3Cu);  // 00533F4D mov ecx, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 00533F51 add esp, 0x0C
    c.edi = Pop(c);  // 00533F54 pop edi
    c.esi = Pop(c);  // 00533F55 pop esi
    W32(c.fs_base, c.ecx);  // 00533F56 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00533F5D pop ebx
    c.esp = c.esp + 0x30u;  // 00533F5E add esp, 0x30
    return Ret(c);  // 00533F61 ret
}

// BroLvl_kassrine_ha1763cc1_EndOn (00539AA0): calls ScrField_ha1763cc1, the script interface's Scr_EndOn, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_had6d6fd5 (4 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Ent_SetSightFlags (3 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_had6d6fd5 (4 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Ent_SetSightFlags (4 times), Scr_Wait, the script interface's GScr_IsAlive; in an SEH frame, its script strings released
void BroLvl_kassrine_ha1763cc1_EndOn(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00539AA0 push 0xFFFFFFFF
    Push(c, 0x349E1Cu);  // 00539AA2 push 0x349E1C
    c.eax = R32(c.fs_base);  // 00539AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00539AAD push eax
    W32(c.fs_base, c.esp);  // 00539AAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 00539AB5 sub esp, 0x50
    Push(c, c.esi);  // 00539AB8 push esi
    Push(c, c.edi);  // 00539AB9 push edi
    c.edi = R32(c.esp + 0x68u);  // 00539ABA mov edi, [esp+0x68]
    Push(c, c.ecx);  // 00539ABE push ecx
    c.eax = c.esp;  // 00539ABF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00539AC1 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 00539AC5 mov [eax], edi
    CallAt(c, 0x001963C0, 0x00539ACC);  // 00539AC7 call 0x001963C0
    c.esp = c.esp + 0x4u;  // 00539ACC add esp, 0x04
    Push(c, c.eax);  // 00539ACF push eax
    c.ecx = c.esp + 0x28u;  // 00539AD0 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D5E0, 0x00539AD9);  // 00539AD4 call 0x0011D5E0
    c.eax = R32(0x921E04u);  // 00539AD9 mov eax, [0x00921E04]
    ua = c.eax;
    W32(c.esp + 0x60u, 0x0u);  // 00539AE0 mov dword ptr [esp+0x60], 0x00
    if (ua != 0) {  // 00539AE8 jz 0x00539AEF
        c.eax = c.eax + 0x4u;  // 00539AEA add eax, 0x04
        goto loc_00539AF1;  // 00539AED jmp 0x00539AF1
    }
    c.eax = 0u;  // 00539AEF xor eax, eax
loc_00539AF1:
    c.eax = R32(c.eax);  // 00539AF1 mov eax, [eax]
    Push(c, 0x8A544F50u);  // 00539AF3 push 0x8A544F50
    Push(c, c.eax);  // 00539AF8 push eax
    CallAt(c, R32(0x922188u), 0x00539AFF);  // 00539AF9 call [0x00922188]
    Push(c, c.edi);  // 00539AFF push edi
    CallAt(c, R32(0x922210u), 0x00539B06);  // 00539B00 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 00539B06 add esp, 0x0C
    if (c.eax == 0) goto loc_00539F80;  // 00539B0B jz 0x00539F80
loc_00539B11:
    Push(c, c.edi);  // 00539B11 push edi
    CallAt(c, R32(0x922214u), 0x00539B18);  // 00539B12 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00539B18 add esp, 0x04
    if (c.eax == 0) goto loc_00539F80;  // 00539B1D jz 0x00539F80
    c.eax = R32(0x921E04u);  // 00539B23 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x924u);  // 00539B28 mov ecx, [eax+0x924]
    Push(c, c.ecx);  // 00539B2E push ecx
    c.edx = c.esp + 0x44u;  // 00539B2F lea edx, [esp+0x44]
    Push(c, c.edx);  // 00539B33 push edx
    CallAt(c, R32(0x922B20u), 0x00539B3A);  // 00539B34 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00539B3A mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00539B3C mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00539B40 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00539B43 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00539B47 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00539B4A lea ecx, [esp+0x54]
    Push(c, c.edi);  // 00539B4E push edi
    Push(c, c.ecx);  // 00539B4F push ecx
    W32(c.esp + 0x40u, c.eax);  // 00539B50 mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x00539B5A);  // 00539B54 call [0x00922B20]
    c.edx = R32(c.eax);  // 00539B5A mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00539B5C mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00539B60 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00539B63 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00539B67 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 00539B6A lea eax, [esp+0x38]
    Push(c, c.eax);  // 00539B6E push eax
    c.ecx = c.esp + 0x48u;  // 00539B6F lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00539B73 push ecx
    W32(c.esp + 0x54u, c.edx);  // 00539B74 mov [esp+0x54], edx
    CallAt(c, R32(0x92226Cu), 0x00539B7E);  // 00539B78 call [0x0092226C]
    FstpF(c, c.esp + 0x80u);  // 00539B7E fstp [esp+0x80]
    Push(c, c.edi);  // 00539B85 push edi
    CallAt(c, 0x0011DB20, 0x00539B8B);  // 00539B86 call 0x0011DB20
    c.esi = c.eax;  // 00539B8B mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00539B8D add esp, 0x1C
    if (c.esi == 0) {  // 00539B92 jnz 0x00539B99
        c.esi = 0x922E94u;  // 00539B94 mov esi, 0x922E94
    }
    Push(c, 0xD863C775u);  // 00539B99 push 0xD863C775
    c.ecx = c.esi;  // 00539B9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00539BA5);  // 00539BA0 call 0x0011DB70
    if (c.eax == 0) {  // 00539BA7 jnz 0x00539BC4
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00539BA9 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.edx & 0xFF)));  // 00539BAF mov byte ptr [esp+0x08], dl
        c.eax = R32(c.esp + 0x8u);  // 00539BB3 mov eax, [esp+0x08]
        Push(c, c.eax);  // 00539BB7 push eax
        Push(c, 0xD863C775u);  // 00539BB8 push 0xD863C775
        c.ecx = c.esi;  // 00539BBD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00539BC4);  // 00539BBF call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00539DBE;  // 00539BC7 jnz 0x00539DBE
    c.ecx = R32(c.esp + 0x68u);  // 00539BCD mov ecx, [esp+0x68]
    LoadSS(c, 0, R32(0x83EFB0u));  // 00539BD1 movss xmm0, dword ptr [0x0083EFB0]
    W32(c.esp + 0xCu, c.ecx);  // 00539BD9 mov [esp+0x0C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 00539BE2 jbe 0x00539BEB
        c.eax = 0x1u;  // 00539BE4 mov eax, 0x01
        goto loc_00539BED;  // 00539BE9 jmp 0x00539BED
    }
    c.eax = 0u;  // 00539BEB xor eax, eax
loc_00539BED:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00539BED cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00539BF8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00539F64;  // 00539BFC jnp 0x00539F64
    c.edx = R32(0x921E04u);  // 00539C02 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x924u);  // 00539C08 mov eax, [edx+0x924]
    Push(c, c.eax);  // 00539C0E push eax
    CallAt(c, 0x0011DB20, 0x00539C14);  // 00539C0F call 0x0011DB20
    c.esi = c.eax;  // 00539C14 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00539C16 add esp, 0x04
    if (c.esi == 0) {  // 00539C1B jnz 0x00539C22
        c.esi = 0x922E94u;  // 00539C1D mov esi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 00539C22 push 0x744FCCC2
    c.ecx = c.esi;  // 00539C27 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00539C2E);  // 00539C29 call 0x0011DB70
    if (c.eax == 0) {  // 00539C30 jnz 0x00539C4C
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00539C32 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00539C37 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 00539C3B mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 00539C3F push ecx
        Push(c, 0x744FCCC2u);  // 00539C40 push 0x744FCCC2
        c.ecx = c.esi;  // 00539C45 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00539C4C);  // 00539C47 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 00539C4F jnz 0x00539C9E
        c.edx = R32(0x921E04u);  // 00539C51 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x924u);  // 00539C57 mov eax, [edx+0x924]
        Push(c, c.eax);  // 00539C5D push eax
        CallAt(c, 0x0011DB20, 0x00539C63);  // 00539C5E call 0x0011DB20
        c.esi = c.eax;  // 00539C63 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00539C65 add esp, 0x04
        if (c.esi == 0) {  // 00539C6A jnz 0x00539C71
            c.esi = 0x922E94u;  // 00539C6C mov esi, 0x922E94
        }
        Push(c, 0x62B73B4Du);  // 00539C71 push 0x62B73B4D
        c.ecx = c.esi;  // 00539C76 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00539C7D);  // 00539C78 call 0x0011DB70
        if (c.eax == 0) {  // 00539C7F jnz 0x00539C9B
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00539C81 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 00539C86 mov byte ptr [esp+0x14], al
            c.ecx = R32(c.esp + 0x14u);  // 00539C8A mov ecx, [esp+0x14]
            Push(c, c.ecx);  // 00539C8E push ecx
            Push(c, 0x62B73B4Du);  // 00539C8F push 0x62B73B4D
            c.ecx = c.esi;  // 00539C94 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00539C9B);  // 00539C96 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 00539C9B mov byte ptr [eax], 0x01
    }
    c.edx = R32(0x921E04u);  // 00539C9E mov edx, [0x00921E04]
    Push(c, c.ecx);  // 00539CA4 push ecx
    c.ecx = R32(c.edx + 0x890u);  // 00539CA5 mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00539CAB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00539CAD mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00539CB1 mov [eax], ecx
    CallAt(c, 0x00195150, 0x00539CB8);  // 00539CB3 call 0x00195150
    W32(c.eax, 0x0u);  // 00539CB8 mov dword ptr [eax], 0x00
    c.edx = R32(0x921E04u);  // 00539CBE mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x848u);  // 00539CC4 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 00539CCA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00539CCC mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00539CD0 mov [eax], ecx
    CallAt(c, 0x00195150, 0x00539CD7);  // 00539CD2 call 0x00195150
    W32(c.eax, 0x0u);  // 00539CD7 mov dword ptr [eax], 0x00
    c.edx = R32(0x921E04u);  // 00539CDD mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x934u);  // 00539CE3 mov ecx, [edx+0x934]
    c.eax = c.esp;  // 00539CE9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00539CEB mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00539CEF mov [eax], ecx
    CallAt(c, 0x00195150, 0x00539CF6);  // 00539CF1 call 0x00195150
    W32(c.eax, 0x0u);  // 00539CF6 mov dword ptr [eax], 0x00
    c.edx = R32(0x921E04u);  // 00539CFC mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x860u);  // 00539D02 mov ecx, [edx+0x860]
    c.eax = c.esp;  // 00539D08 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00539D0A mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00539D0E mov [eax], ecx
    CallAt(c, 0x00195150, 0x00539D15);  // 00539D10 call 0x00195150
    Push(c, c.edi);  // 00539D15 push edi
    W32(c.eax, 0x0u);  // 00539D16 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00539D21);  // 00539D1C call 0x0011DB20
    c.esi = c.eax;  // 00539D21 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00539D23 add esp, 0x08
    if (c.esi == 0) {  // 00539D28 jnz 0x00539D2F
        c.esi = 0x922E94u;  // 00539D2A mov esi, 0x922E94
    }
    Push(c, 0xD863C775u);  // 00539D2F push 0xD863C775
    c.ecx = c.esi;  // 00539D34 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00539D3B);  // 00539D36 call 0x0011DB70
    if (c.eax == 0) {  // 00539D3D jnz 0x00539D5A
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00539D3F mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.edx & 0xFF)));  // 00539D45 mov byte ptr [esp+0x18], dl
        c.eax = R32(c.esp + 0x18u);  // 00539D49 mov eax, [esp+0x18]
        Push(c, c.eax);  // 00539D4D push eax
        Push(c, 0xD863C775u);  // 00539D4E push 0xD863C775
        c.ecx = c.esi;  // 00539D53 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00539D5A);  // 00539D55 call 0x0011EA10
    }
    Push(c, 0x0u);  // 00539D5A push 0x00
    W8(c.eax, uint8_t(0x1u));  // 00539D5C mov byte ptr [eax], 0x01
    c.ecx = R32(0x921E04u);  // 00539D5F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x890u);  // 00539D65 mov eax, [ecx+0x890]
    Push(c, 0x0u);  // 00539D6B push 0x00
    Push(c, 0x1u);  // 00539D6D push 0x01
    Push(c, c.eax);  // 00539D6F push eax
    CallAt(c, R32(0x9223A0u), 0x00539D76);  // 00539D70 call [0x009223A0]
    c.edx = R32(0x921E04u);  // 00539D76 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 00539D7C mov eax, [edx+0x848]
    Push(c, 0x0u);  // 00539D82 push 0x00
    Push(c, 0x0u);  // 00539D84 push 0x00
    Push(c, 0x1u);  // 00539D86 push 0x01
    Push(c, c.eax);  // 00539D88 push eax
    CallAt(c, R32(0x9223A0u), 0x00539D8F);  // 00539D89 call [0x009223A0]
    c.eax = R32(0x921E04u);  // 00539D8F mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x934u);  // 00539D94 mov eax, [eax+0x934]
    Push(c, 0x0u);  // 00539D9A push 0x00
    Push(c, 0x0u);  // 00539D9C push 0x00
    Push(c, 0x1u);  // 00539D9E push 0x01
    Push(c, c.eax);  // 00539DA0 push eax
    CallAt(c, R32(0x9223A0u), 0x00539DA7);  // 00539DA1 call [0x009223A0]
    c.ecx = R32(0x921E04u);  // 00539DA7 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x860u);  // 00539DAD mov eax, [ecx+0x860]
    Push(c, 0x0u);  // 00539DB3 push 0x00
    Push(c, 0x0u);  // 00539DB5 push 0x00
    Push(c, 0x1u);  // 00539DB7 push 0x01
    goto loc_00539F5A;  // 00539DB9 jmp 0x00539F5A
loc_00539DBE:
    c.edx = R32(c.esp + 0x68u);  // 00539DBE mov edx, [esp+0x68]
    LoadSS(c, 0, R32(0x801FA8u));  // 00539DC2 movss xmm0, dword ptr [0x00801FA8]
    W32(c.esp + 0xCu, c.edx);  // 00539DCA mov [esp+0x0C], edx
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 00539DD3 jbe 0x00539DDC
        c.eax = 0x1u;  // 00539DD5 mov eax, 0x01
        goto loc_00539DDE;  // 00539DDA jmp 0x00539DDE
    }
    c.eax = 0u;  // 00539DDC xor eax, eax
loc_00539DDE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00539DDE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00539DE9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00539F64;  // 00539DED jnp 0x00539F64
    c.eax = R32(0x921E04u);  // 00539DF3 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x924u);  // 00539DF8 mov eax, [eax+0x924]
    Push(c, c.eax);  // 00539DFE push eax
    CallAt(c, 0x0011DB20, 0x00539E04);  // 00539DFF call 0x0011DB20
    c.esi = c.eax;  // 00539E04 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00539E06 add esp, 0x04
    if (c.esi == 0) {  // 00539E0B jnz 0x00539E12
        c.esi = 0x922E94u;  // 00539E0D mov esi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 00539E12 push 0x62B73B4D
    c.ecx = c.esi;  // 00539E17 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00539E1E);  // 00539E19 call 0x0011DB70
    if (c.eax == 0) {  // 00539E20 jnz 0x00539E3D
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00539E22 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 00539E28 mov byte ptr [esp+0x1C], cl
        c.edx = R32(c.esp + 0x1Cu);  // 00539E2C mov edx, [esp+0x1C]
        Push(c, c.edx);  // 00539E30 push edx
        Push(c, 0x62B73B4Du);  // 00539E31 push 0x62B73B4D
        c.ecx = c.esi;  // 00539E36 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00539E3D);  // 00539E38 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00539E3D mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 00539E40 push ecx
    c.ecx = R32(0x921E04u);  // 00539E41 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 00539E47 mov edx, [ecx+0x890]
    c.eax = c.esp;  // 00539E4D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00539E4F mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00539E53 mov [eax], edx
    CallAt(c, 0x00195150, 0x00539E5A);  // 00539E55 call 0x00195150
    W32(c.eax, 0x1u);  // 00539E5A mov dword ptr [eax], 0x01
    c.ecx = R32(0x921E04u);  // 00539E60 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 00539E66 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00539E6C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00539E6E mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00539E72 mov [eax], edx
    CallAt(c, 0x00195150, 0x00539E79);  // 00539E74 call 0x00195150
    W32(c.eax, 0x1u);  // 00539E79 mov dword ptr [eax], 0x01
    c.ecx = R32(0x921E04u);  // 00539E7F mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00539E85 mov edx, [ecx+0x934]
    c.eax = c.esp;  // 00539E8B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00539E8D mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00539E91 mov [eax], edx
    CallAt(c, 0x00195150, 0x00539E98);  // 00539E93 call 0x00195150
    W32(c.eax, 0x1u);  // 00539E98 mov dword ptr [eax], 0x01
    c.ecx = R32(0x921E04u);  // 00539E9E mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 00539EA4 mov edx, [ecx+0x860]
    c.eax = c.esp;  // 00539EAA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00539EAC mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00539EB0 mov [eax], edx
    CallAt(c, 0x00195150, 0x00539EB7);  // 00539EB2 call 0x00195150
    Push(c, c.edi);  // 00539EB7 push edi
    W32(c.eax, 0x1u);  // 00539EB8 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x00539EC3);  // 00539EBE call 0x0011DB20
    c.esi = c.eax;  // 00539EC3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00539EC5 add esp, 0x08
    if (c.esi == 0) {  // 00539ECA jnz 0x00539ED1
        c.esi = 0x922E94u;  // 00539ECC mov esi, 0x922E94
    }
    Push(c, 0xD863C775u);  // 00539ED1 push 0xD863C775
    c.ecx = c.esi;  // 00539ED6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00539EDD);  // 00539ED8 call 0x0011DB70
    if (c.eax == 0) {  // 00539EDF jnz 0x00539EFB
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00539EE1 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 00539EE6 mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 00539EEA mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 00539EEE push ecx
        Push(c, 0xD863C775u);  // 00539EEF push 0xD863C775
        c.ecx = c.esi;  // 00539EF4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00539EFB);  // 00539EF6 call 0x0011EA10
    }
    Push(c, 0x0u);  // 00539EFB push 0x00
    W8(c.eax, uint8_t(0x0u));  // 00539EFD mov byte ptr [eax], 0x00
    c.edx = R32(0x921E04u);  // 00539F00 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00539F06 mov eax, [edx+0x890]
    Push(c, 0x0u);  // 00539F0C push 0x00
    Push(c, 0x0u);  // 00539F0E push 0x00
    Push(c, c.eax);  // 00539F10 push eax
    CallAt(c, R32(0x9223A0u), 0x00539F17);  // 00539F11 call [0x009223A0]
    c.eax = R32(0x921E04u);  // 00539F17 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x848u);  // 00539F1C mov eax, [eax+0x848]
    Push(c, 0x0u);  // 00539F22 push 0x00
    Push(c, 0x0u);  // 00539F24 push 0x00
    Push(c, 0x0u);  // 00539F26 push 0x00
    Push(c, c.eax);  // 00539F28 push eax
    CallAt(c, R32(0x9223A0u), 0x00539F2F);  // 00539F29 call [0x009223A0]
    c.ecx = R32(0x921E04u);  // 00539F2F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x934u);  // 00539F35 mov eax, [ecx+0x934]
    Push(c, 0x0u);  // 00539F3B push 0x00
    Push(c, 0x0u);  // 00539F3D push 0x00
    Push(c, 0x0u);  // 00539F3F push 0x00
    Push(c, c.eax);  // 00539F41 push eax
    CallAt(c, R32(0x9223A0u), 0x00539F48);  // 00539F42 call [0x009223A0]
    c.edx = R32(0x921E04u);  // 00539F48 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00539F4E mov eax, [edx+0x860]
    Push(c, 0x0u);  // 00539F54 push 0x00
    Push(c, 0x0u);  // 00539F56 push 0x00
    Push(c, 0x0u);  // 00539F58 push 0x00
loc_00539F5A:
    Push(c, c.eax);  // 00539F5A push eax
    CallAt(c, R32(0x9223A0u), 0x00539F61);  // 00539F5B call [0x009223A0]
    c.esp = c.esp + 0x40u;  // 00539F61 add esp, 0x40
loc_00539F64:
    Push(c, 0x3E99999Au);  // 00539F64 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00539F6E);  // 00539F69 call 0x0011E4F0
    Push(c, c.edi);  // 00539F6E push edi
    CallAt(c, R32(0x922210u), 0x00539F75);  // 00539F6F call [0x00922210]
    c.esp = c.esp + 0x8u;  // 00539F75 add esp, 0x08
    if (c.eax != 0) goto loc_00539B11;  // 00539F7A jnz 0x00539B11
loc_00539F80:
    c.ecx = c.esp + 0x24u;  // 00539F80 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 00539F84 mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00539F91);  // 00539F8C call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 00539F91 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 00539F95 pop edi
    W32(c.fs_base, c.ecx);  // 00539F96 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00539F9D pop esi
    c.esp = c.esp + 0x5Cu;  // 00539F9E add esp, 0x5C
    return Ret(c);  // 00539FA1 ret
}

// BroLvl_kassrine_ObjectiveActive_SubObjective_objective (0053C350): calls BroLvl_kasserine_ObjectiveActive (2 times), BroLvl_kasserine_SubObjective, the script interface's GScr_GetEntArray ("objective", "_trigger"), Scr_WaitTill, the script interface's GScr_GetEntArray ("subobjective", "_trigger"), Scr_WaitTill, Scr_HashName ("objective_done"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("objective_done"), the script interface's Scr_SetObjectiveState ("done"), Scr_WaitFrames, the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetFloat_6c, the script interface's GScr_HudSetShader ("black"), the script interface's ScrHudElem_SetAlpha, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha, Scr_Wait, the script interface's Level_EndMission ("liberator") (notify hashes 0xFFFFFFFF, 0x3FCCCCCD); sets to 1 the byte +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_ObjectiveActive_SubObjective_objective(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0053C350 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0053C356 push 0xFFFFFFFF
    Push(c, 0x34A058u);  // 0053C358 push 0x34A058
    Push(c, c.eax);  // 0053C35D push eax
    c.eax = R32(0x921E04u);  // 0053C35E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 0053C363 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x948u);  // 0053C36A mov ecx, [eax+0x948]
    c.edx = R32(c.eax + 0x858u);  // 0053C370 mov edx, [eax+0x858]
    c.esp = c.esp - 0x30u;  // 0053C376 sub esp, 0x30
    Push(c, c.ebx);  // 0053C379 push ebx
    Push(c, c.esi);  // 0053C37A push esi
    Push(c, c.edi);  // 0053C37B push edi
    c.ebx = 0u;  // 0053C37C xor ebx, ebx
    c.edi = c.edi | 0xFFFFFFFFu;  // 0053C37E or edi, 0xFFFFFFFF
    if (int32_t(c.ecx) > int32_t(c.edx)) goto loc_0053C7AB;  // 0053C383 jnle 0x0053C7AB
    c.esp = c.esp;  // 0053C389 lea esp, [esp]
loc_0053C390:
    c.eax = R32(c.eax + 0x91Cu);  // 0053C390 mov eax, [eax+0x91C]
    c.edx = 0u;  // 0053C396 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0053C39A setl dl
    if (c.edx == c.ebx) goto loc_0053C3D4;  // 0053C39F jz 0x0053C3D4
    c.eax = c.ecx - 0x1u;  // 0053C3A1 lea eax, [ecx-0x01]
    if (c.eax > 0x8u) goto loc_0053C3C0;  // 0053C3A7 jnbe 0x0053C3C0
    switch (R32(c.eax * 4 + 0x53C8A0u)) {  // 0053C3A9 jmp [eax*4+0x53C8A0]
    case 0x53C3B0u: goto loc_0053C3B0;
    case 0x53C3C0u: goto loc_0053C3C0;
    default: return Jump(c, R32(c.eax * 4 + 0x53C8A0u));
    }
loc_0053C3B0:
    Push(c, c.ecx);  // 0053C3B0 push ecx
    c.eax = c.esp;  // 0053C3B1 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0053C3B3 mov [esp+0x38], esp
    W32(c.eax, c.ebx);  // 0053C3B7 mov [eax], ebx
    CallAt(c, 0x00537BF0, 0x0053C3BE);  // 0053C3B9 call 0x00537BF0
    goto loc_0053C411;  // 0053C3BE jmp 0x0053C411
loc_0053C3C0:
    Push(c, c.ecx);  // 0053C3C0 push ecx
    c.eax = c.esp;  // 0053C3C1 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0053C3C3 mov [esp+0x38], esp
    W32(c.eax, 0x1u);  // 0053C3C7 mov dword ptr [eax], 0x01
    CallAt(c, 0x00537BF0, 0x0053C3D2);  // 0053C3CD call 0x00537BF0
    goto loc_0053C411;  // 0053C3D2 jmp 0x0053C411
loc_0053C3D4:
    c.ecx = c.ecx - 1u;  // 0053C3D4 dec ecx
    if (c.ecx > 0x8u) goto loc_0053C3FF;  // 0053C3D8 jnbe 0x0053C3FF
    switch (R32(c.ecx * 4 + 0x53C8C4u)) {  // 0053C3DA jmp [ecx*4+0x53C8C4]
    case 0x53C3E1u: goto loc_0053C3E1;
    case 0x53C3FFu: goto loc_0053C3FF;
    case 0x53C3E8u: goto loc_0053C3E8;
    default: return Jump(c, R32(c.ecx * 4 + 0x53C8C4u));
    }
loc_0053C3E1:
    Push(c, c.ecx);  // 0053C3E1 push ecx
    c.eax = c.esp;  // 0053C3E2 mov eax, esp
    W32(c.eax, c.ebx);  // 0053C3E4 mov [eax], ebx
    goto loc_0053C408;  // 0053C3E6 jmp 0x0053C408
loc_0053C3E8:
    Push(c, c.ecx);  // 0053C3E8 push ecx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.esp);  // 0053C3EB mov [esp+0x38], esp
    c.eax = c.esp;  // 0053C3EF mov eax, esp
    if (ua == ub) {  // 0053C3F1 jnz 0x0053C3FB
        W32(c.eax, 0x1u);  // 0053C3F3 mov dword ptr [eax], 0x01
        goto loc_0053C40C;  // 0053C3F9 jmp 0x0053C40C
    }
    W32(c.eax, c.ebx);  // 0053C3FB mov [eax], ebx
    goto loc_0053C40C;  // 0053C3FD jmp 0x0053C40C
loc_0053C3FF:
    Push(c, c.ecx);  // 0053C3FF push ecx
    c.eax = c.esp;  // 0053C400 mov eax, esp
    W32(c.eax, 0x1u);  // 0053C402 mov dword ptr [eax], 0x01
loc_0053C408:
    W32(c.esp + 0x38u, c.esp);  // 0053C408 mov [esp+0x38], esp
loc_0053C40C:
    CallAt(c, 0x00537D30, 0x0053C411);  // 0053C40C call 0x00537D30
loc_0053C411:
    c.eax = R32(0x921E04u);  // 0053C411 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8A4u);  // 0053C416 mov ecx, [eax+0x8A4]
    c.esp = c.esp + 0x4u;  // 0053C41C add esp, 0x04
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ecx - c.ebx;  // 0053C41F sub ecx, ebx
    if (ua == ub) goto loc_0053C5F9;  // 0053C421 jz 0x0053C5F9
    c.ecx = c.ecx - 1u;  // 0053C427 dec ecx
    if (c.ecx != 0) goto loc_0053C617;  // 0053C428 jnz 0x0053C617
    c.ecx = R32(c.eax + 0x91Cu);  // 0053C42E mov ecx, [eax+0x91C]
    c.edx = 0u;  // 0053C434 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.ebx)) ? 1u : 0u);  // 0053C438 setl dl
    c.ecx = c.edx;  // 0053C43B mov ecx, edx
    if (c.ecx != c.ebx) {  // 0053C43F jz 0x0053C4B5
        c.eax = R32(c.eax + 0x948u);  // 0053C441 mov eax, [eax+0x948]
        Push(c, c.eax);  // 0053C447 push eax
        c.ecx = c.esp + 0x1Cu;  // 0053C448 lea ecx, [esp+0x1C]
        Push(c, 0x82DC78u);  // 0053C44C push 0x82DC78
        Push(c, c.ecx);  // 0053C451 push ecx
        CallAt(c, 0x0011A7D0, 0x0053C457);  // 0053C452 call 0x0011A7D0
        Push(c, 0x800A30u);  // 0053C457 push 0x800A30
        c.edx = c.esp + 0x28u;  // 0053C45C lea edx, [esp+0x28]
        Push(c, c.edx);  // 0053C460 push edx
        c.eax = c.esp + 0x38u;  // 0053C461 lea eax, [esp+0x38]
        Push(c, c.eax);  // 0053C465 push eax
        W32(c.esp + 0x5Cu, c.ebx);  // 0053C466 mov [esp+0x5C], ebx
        CallAt(c, 0x0011EEC0, 0x0053C46F);  // 0053C46A call 0x0011EEC0
        Push(c, c.ebx);  // 0053C46F push ebx
        Push(c, c.ebx);  // 0053C470 push ebx
        Push(c, c.ebx);  // 0053C471 push ebx
        Push(c, 0xD786B4Cu);  // 0053C472 push 0xD786B4C
        Push(c, c.eax);  // 0053C477 push eax
        W8(c.esp + 0x70u, uint8_t(0x1u));  // 0053C478 mov byte ptr [esp+0x70], 0x01
        CallAt(c, R32(0x9221C4u), 0x0053C483);  // 0053C47D call [0x009221C4]
        c.esp = c.esp + 0x2Cu;  // 0053C483 add esp, 0x2C
        c.ecx = c.esp + 0x24u;  // 0053C486 lea ecx, [esp+0x24]
        c.esi = c.eax;  // 0053C48A mov esi, eax
        W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0053C48C mov byte ptr [esp+0x44], bl
        CallAt(c, 0x0011D640, 0x0053C495);  // 0053C490 call 0x0011D640
        c.eax = 0xE2A210CFu;  // 0053C495 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0053C49A push eax
        Push(c, c.ecx);  // 0053C49B push ecx
        c.eax = c.esp;  // 0053C49C mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0053C49E mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 0053C4A2 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0053C4A9);  // 0053C4A4 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0053C4A9 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 0053C4AC lea ecx, [esp+0x18]
        goto loc_0053C5C0;  // 0053C4B0 jmp 0x0053C5C0
    }
    c.ecx = R32(c.eax + 0x948u);  // 0053C4B5 mov ecx, [eax+0x948]
    Push(c, c.ecx);  // 0053C4BB push ecx
    c.edx = c.esp + 0x18u;  // 0053C4BC lea edx, [esp+0x18]
    Push(c, 0x802A80u);  // 0053C4C0 push 0x802A80
    Push(c, c.edx);  // 0053C4C5 push edx
    CallAt(c, 0x0011A7D0, 0x0053C4CB);  // 0053C4C6 call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 0053C4CB push 0x82B1B8
    c.eax = c.esp + 0x24u;  // 0053C4D0 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0053C4D4 push eax
    c.ecx = c.esp + 0x3Cu;  // 0053C4D5 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0053C4D9 push ecx
    W32(c.esp + 0x5Cu, 0x2u);  // 0053C4DA mov dword ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EEC0, 0x0053C4E7);  // 0053C4E2 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 0053C4E7 add esp, 0x18
    Push(c, c.eax);  // 0053C4EA push eax
    c.ecx = c.esp + 0x18u;  // 0053C4EB lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0053C4EF mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D600, 0x0053C4F9);  // 0053C4F4 call 0x0011D600
    c.ecx = c.esp + 0x28u;  // 0053C4F9 lea ecx, [esp+0x28]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0053C4FD mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x0053C507);  // 0053C502 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053C507 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x91Cu);  // 0053C50D mov eax, [edx+0x91C]
    Push(c, c.eax);  // 0053C513 push eax
    c.ecx = c.esp + 0x14u;  // 0053C514 lea ecx, [esp+0x14]
    Push(c, 0x82DFEBu);  // 0053C518 push 0x82DFEB
    Push(c, c.ecx);  // 0053C51D push ecx
    CallAt(c, 0x0011A7D0, 0x0053C523);  // 0053C51E call 0x0011A7D0
    Push(c, 0x800A30u);  // 0053C523 push 0x800A30
    c.edx = c.esp + 0x20u;  // 0053C528 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0053C52C push edx
    c.eax = c.esp + 0x40u;  // 0053C52D lea eax, [esp+0x40]
    Push(c, c.eax);  // 0053C531 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0053C532 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011EEC0, 0x0053C53C);  // 0053C537 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 0053C53C add esp, 0x18
    Push(c, c.eax);  // 0053C53F push eax
    c.ecx = c.esp + 0x14u;  // 0053C540 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 0053C544 mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011D600, 0x0053C54E);  // 0053C549 call 0x0011D600
    c.ecx = c.esp + 0x2Cu;  // 0053C54E lea ecx, [esp+0x2C]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0053C552 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x0053C55C);  // 0053C557 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0053C55C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0053C560 push ecx
    c.edx = c.esp + 0x18u;  // 0053C561 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0053C565 push edx
    c.eax = c.esp + 0x38u;  // 0053C566 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0053C56A push eax
    CallAt(c, 0x0011E340, 0x0053C570);  // 0053C56B call 0x0011E340
    Push(c, c.ebx);  // 0053C570 push ebx
    Push(c, c.ebx);  // 0053C571 push ebx
    Push(c, c.ebx);  // 0053C572 push ebx
    Push(c, 0xD786B4Cu);  // 0053C573 push 0xD786B4C
    Push(c, c.eax);  // 0053C578 push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0053C579 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x0053C584);  // 0053C57E call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 0053C584 add esp, 0x20
    c.ecx = c.esp + 0x30u;  // 0053C587 lea ecx, [esp+0x30]
    c.esi = c.eax;  // 0053C58B mov esi, eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0053C58D mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x0053C597);  // 0053C592 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0053C597 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0053C59C push eax
    Push(c, c.ecx);  // 0053C59D push ecx
    c.eax = c.esp;  // 0053C59E mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0053C5A0 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0053C5A4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053C5AB);  // 0053C5A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053C5AB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0053C5AE lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0053C5B2 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x0053C5BC);  // 0053C5B7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0053C5BC lea ecx, [esp+0x14]
loc_0053C5C0:
    W32(c.esp + 0x44u, c.edi);  // 0053C5C0 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0053C5C9);  // 0053C5C4 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0053C5C9 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0053C5D0 jz 0x0053C5D7
        c.esi = c.eax + 0x4u;  // 0053C5D2 lea esi, [eax+0x04]
        goto loc_0053C5D9;  // 0053C5D5 jmp 0x0053C5D9
    }
    c.esi = 0u;  // 0053C5D7 xor esi, esi
loc_0053C5D9:
    c.ecx = c.esp + 0x38u;  // 0053C5D9 lea ecx, [esp+0x38]
    Push(c, 0x802DDCu);  // 0053C5DD push 0x802DDC
    Push(c, c.ecx);  // 0053C5E2 push ecx
    CallAt(c, 0x0011D890, 0x0053C5E8);  // 0053C5E3 call 0x0011D890
    c.eax = R32(c.eax);  // 0053C5E8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0053C5EA mov ecx, [esi]
    Push(c, c.eax);  // 0053C5EC push eax
    Push(c, c.ecx);  // 0053C5ED push ecx
    CallAt(c, R32(0x9221A4u), 0x0053C5F4);  // 0053C5EE call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0053C5F4 add esp, 0x10
    goto loc_0053C612;  // 0053C5F7 jmp 0x0053C612
loc_0053C5F9:
    c.edx = R32(c.eax + 0x4u);  // 0053C5F9 mov edx, [eax+0x04]
    Push(c, 0x802DDCu);  // 0053C5FC push 0x802DDC
    Push(c, c.ecx);  // 0053C601 push ecx
    c.ecx = c.esp;  // 0053C602 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0053C604 mov [esp+0x3C], esp
    W32(c.ecx, c.edx);  // 0053C608 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0053C60F);  // 0053C60A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0053C60F add esp, 0x08
loc_0053C612:
    c.eax = R32(0x921E04u);  // 0053C612 mov eax, [0x00921E04]
loc_0053C617:
    c.ecx = R32(c.eax + 0x91Cu);  // 0053C617 mov ecx, [eax+0x91C]
    c.edx = 0u;  // 0053C61D xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.ebx)) ? 1u : 0u);  // 0053C621 setl dl
    c.ecx = c.edx;  // 0053C624 mov ecx, edx
    if (c.ecx == c.ebx) goto loc_0053C662;  // 0053C628 jz 0x0053C662
    c.ecx = R32(c.eax + 0x948u);  // 0053C62A mov ecx, [eax+0x948]
    if (c.ecx == 0x1u) goto loc_0053C657;  // 0053C633 jz 0x0053C657
    if (c.ecx == 0x2u) goto loc_0053C657;  // 0053C638 jz 0x0053C657
    if (c.ecx == 0x3u) goto loc_0053C657;  // 0053C63D jz 0x0053C657
    if (c.ecx == 0x4u) goto loc_0053C657;  // 0053C642 jz 0x0053C657
    if (c.ecx == 0x5u) goto loc_0053C657;  // 0053C647 jz 0x0053C657
    if (c.ecx == 0x7u) goto loc_0053C657;  // 0053C64C jz 0x0053C657
    if (c.ecx != 0x9u) goto loc_0053C72D;  // 0053C651 jnz 0x0053C72D
loc_0053C657:
    W32(c.eax + 0x91Cu, c.ebx);  // 0053C657 mov [eax+0x91C], ebx
    goto loc_0053C728;  // 0053C65D jmp 0x0053C728
loc_0053C662:
    W32(c.eax + 0x91Cu, R32(c.eax + 0x91Cu) + 1u);  // 0053C662 inc [eax+0x91C]
    c.eax = R32(0x921E04u);  // 0053C668 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x948u);  // 0053C66D mov esi, [eax+0x948]
    if (c.esi == 0x1u) {  // 0053C676 jnz 0x0053C68F
        c.ecx = R32(c.eax + 0x91Cu);  // 0053C678 mov ecx, [eax+0x91C]
        c.edx = 0u;  // 0053C67E xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 0053C682 setnle dl
        c.ecx = c.edx;  // 0053C685 mov ecx, edx
        if (c.ecx != c.ebx) goto loc_0053C722;  // 0053C689 jnz 0x0053C722
    }
    if (c.esi == 0x2u) {  // 0053C692 jnz 0x0053C6A8
        c.ecx = R32(c.eax + 0x91Cu);  // 0053C694 mov ecx, [eax+0x91C]
        c.edx = 0u;  // 0053C69A xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x1u)) ? 1u : 0u);  // 0053C69F setnle dl
        c.ecx = c.edx;  // 0053C6A2 mov ecx, edx
        if (c.ecx != c.ebx) goto loc_0053C722;  // 0053C6A6 jnz 0x0053C722
    }
    if (c.esi == 0x3u) {  // 0053C6AB jnz 0x0053C6C0
        c.ecx = R32(c.eax + 0x91Cu);  // 0053C6AD mov ecx, [eax+0x91C]
        c.edx = 0u;  // 0053C6B3 xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0053C6B7 setnle dl
        c.ecx = c.edx;  // 0053C6BA mov ecx, edx
        if (c.ecx != c.ebx) goto loc_0053C722;  // 0053C6BE jnz 0x0053C722
    }
    if (c.esi == 0x4u) {  // 0053C6C3 jnz 0x0053C6D8
        c.ecx = R32(c.eax + 0x91Cu);  // 0053C6C5 mov ecx, [eax+0x91C]
        c.edx = 0u;  // 0053C6CB xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 0053C6CF setnle dl
        c.ecx = c.edx;  // 0053C6D2 mov ecx, edx
        if (c.ecx != c.ebx) goto loc_0053C722;  // 0053C6D6 jnz 0x0053C722
    }
    if (c.esi == 0x5u) {  // 0053C6DB jnz 0x0053C6F0
        c.ecx = R32(c.eax + 0x91Cu);  // 0053C6DD mov ecx, [eax+0x91C]
        c.edx = 0u;  // 0053C6E3 xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0053C6E7 setnle dl
        c.ecx = c.edx;  // 0053C6EA mov ecx, edx
        if (c.ecx != c.ebx) goto loc_0053C722;  // 0053C6EE jnz 0x0053C722
    }
    if (c.esi == 0x7u) {  // 0053C6F3 jnz 0x0053C709
        c.ecx = R32(c.eax + 0x91Cu);  // 0053C6F5 mov ecx, [eax+0x91C]
        c.edx = 0u;  // 0053C6FB xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x4u)) ? 1u : 0u);  // 0053C700 setnle dl
        c.ecx = c.edx;  // 0053C703 mov ecx, edx
        if (c.ecx != c.ebx) goto loc_0053C722;  // 0053C707 jnz 0x0053C722
    }
    if (c.esi != 0x9u) goto loc_0053C72D;  // 0053C70C jnz 0x0053C72D
    c.ecx = R32(c.eax + 0x91Cu);  // 0053C70E mov ecx, [eax+0x91C]
    c.edx = 0u;  // 0053C714 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x2u)) ? 1u : 0u);  // 0053C719 setnle dl
    c.ecx = c.edx;  // 0053C71C mov ecx, edx
    if (c.ecx == c.ebx) goto loc_0053C72D;  // 0053C720 jz 0x0053C72D
loc_0053C722:
    W32(c.eax + 0x91Cu, c.edi);  // 0053C722 mov [eax+0x91C], edi
loc_0053C728:
    c.eax = R32(0x921E04u);  // 0053C728 mov eax, [0x00921E04]
loc_0053C72D:
    c.eax = R32(c.eax + 0x91Cu);  // 0053C72D mov eax, [eax+0x91C]
    c.ecx = 0u;  // 0053C733 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0053C737 setl cl
    c.eax = c.ecx;  // 0053C73A mov eax, ecx
    if (c.eax != c.ebx) {  // 0053C73E jz 0x0053C789
        Push(c, 0x83AE34u);  // 0053C740 push 0x83AE34
        c.ecx = c.esp + 0x20u;  // 0053C745 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0053C74E);  // 0053C749 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053C74E mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x948u);  // 0053C754 mov eax, [edx+0x948]
        c.ecx = c.esp + 0x1Cu;  // 0053C75A lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0053C75E push ecx
        Push(c, c.eax);  // 0053C75F push eax
        W32(c.esp + 0x4Cu, 0x7u);  // 0053C760 mov dword ptr [esp+0x4C], 0x07
        CallAt(c, R32(0x9222BCu), 0x0053C76E);  // 0053C768 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 0053C76E add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 0053C771 lea ecx, [esp+0x1C]
        W32(c.esp + 0x44u, c.edi);  // 0053C775 mov [esp+0x44], edi
        CallAt(c, 0x0011D640, 0x0053C77E);  // 0053C779 call 0x0011D640
        c.eax = R32(0x921E04u);  // 0053C77E mov eax, [0x00921E04]
        W32(c.eax + 0x948u, R32(c.eax + 0x948u) + 1u);  // 0053C783 inc [eax+0x948]
    }
    Push(c, c.ebx);  // 0053C789 push ebx
    CallAt(c, 0x0011E540, 0x0053C78F);  // 0053C78A call 0x0011E540
    c.eax = R32(0x921E04u);  // 0053C78F mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x948u);  // 0053C794 mov ecx, [eax+0x948]
    c.edx = R32(c.eax + 0x858u);  // 0053C79A mov edx, [eax+0x858]
    c.esp = c.esp + 0x4u;  // 0053C7A0 add esp, 0x04
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_0053C390;  // 0053C7A5 jle 0x0053C390
loc_0053C7AB:
    c.edx = c.esp + 0x38u;  // 0053C7AB lea edx, [esp+0x38]
    Push(c, c.edx);  // 0053C7AF push edx
    W32(c.esp + 0x10u, c.edi);  // 0053C7B0 mov [esp+0x10], edi
    CallAt(c, R32(0x92248Cu), 0x0053C7BA);  // 0053C7B4 call [0x0092248C]
    c.eax = R32(c.eax);  // 0053C7BA mov eax, [eax]
    Push(c, c.ebx);  // 0053C7BC push ebx
    Push(c, c.eax);  // 0053C7BD push eax
    W32(c.esp + 0x18u, c.eax);  // 0053C7BE mov [esp+0x18], eax
    CallAt(c, R32(0x922A48u), 0x0053C7C8);  // 0053C7C2 call [0x00922A48]
    c.eax = R32(c.esp + 0x18u);  // 0053C7C8 mov eax, [esp+0x18]
    Push(c, c.ebx);  // 0053C7CC push ebx
    Push(c, c.eax);  // 0053C7CD push eax
    CallAt(c, R32(0x922A50u), 0x0053C7D4);  // 0053C7CE call [0x00922A50]
    c.ecx = R32(c.esp + 0x20u);  // 0053C7D4 mov ecx, [esp+0x20]
    Push(c, c.ebx);  // 0053C7D8 push ebx
    Push(c, c.ecx);  // 0053C7D9 push ecx
    CallAt(c, R32(0x922A68u), 0x0053C7E0);  // 0053C7DA call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 0053C7E0 add esp, 0x1C
    Push(c, 0x7F51F8u);  // 0053C7E3 push 0x7F51F8
    c.ecx = c.esp + 0x20u;  // 0053C7E8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0053C7F1);  // 0053C7EC call 0x0011EB50
    Push(c, 0x1E0u);  // 0053C7F1 push 0x1E0
    Push(c, 0x280u);  // 0053C7F6 push 0x280
    c.edx = c.esp + 0x24u;  // 0053C7FB lea edx, [esp+0x24]
    Push(c, c.edx);  // 0053C7FF push edx
    c.eax = c.esp + 0x18u;  // 0053C800 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0053C804 push eax
    W32(c.esp + 0x54u, 0x8u);  // 0053C805 mov dword ptr [esp+0x54], 0x08
    CallAt(c, R32(0x9228ECu), 0x0053C813);  // 0053C80D call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 0053C813 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0053C816 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.edi);  // 0053C81A mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0053C823);  // 0053C81E call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0053C823 mov ecx, [esp+0x0C]
    Push(c, c.ebx);  // 0053C827 push ebx
    Push(c, c.ecx);  // 0053C828 push ecx
    CallAt(c, R32(0x922A78u), 0x0053C82F);  // 0053C829 call [0x00922A78]
    c.edx = c.esp + 0x14u;  // 0053C82F lea edx, [esp+0x14]
    Push(c, 0x3FCCCCCDu);  // 0053C833 push 0x3FCCCCCD
    Push(c, c.edx);  // 0053C838 push edx
    CallAt(c, R32(0x92290Cu), 0x0053C83F);  // 0053C839 call [0x0092290C]
    c.eax = R32(c.esp + 0x1Cu);  // 0053C83F mov eax, [esp+0x1C]
    Push(c, 0xFFu);  // 0053C843 push 0xFF
    Push(c, c.eax);  // 0053C848 push eax
    CallAt(c, R32(0x922A78u), 0x0053C84F);  // 0053C849 call [0x00922A78]
    Push(c, 0x3FCCCCCDu);  // 0053C84F push 0x3FCCCCCD
    CallAt(c, 0x0011E4F0, 0x0053C859);  // 0053C854 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0053C859 add esp, 0x1C
    Push(c, 0x82CC0Cu);  // 0053C85C push 0x82CC0C
    c.ecx = c.esp + 0x24u;  // 0053C861 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0053C86A);  // 0053C865 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0053C86A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0053C86E push ecx
    W32(c.esp + 0x48u, 0x9u);  // 0053C86F mov dword ptr [esp+0x48], 0x09
    CallAt(c, R32(0x922434u), 0x0053C87D);  // 0053C877 call [0x00922434]
    c.esp = c.esp + 0x4u;  // 0053C87D add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 0053C880 lea ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.edi);  // 0053C884 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0053C88D);  // 0053C888 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0053C88D mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0053C891 pop edi
    c.esi = Pop(c);  // 0053C892 pop esi
    W32(c.fs_base, c.ecx);  // 0053C893 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053C89A pop ebx
    c.esp = c.esp + 0x3Cu;  // 0053C89B add esp, 0x3C
    return Ret(c);  // 0053C89E ret
}

// BroLvl_kassrine_WaitTill_GetNode_targetname (005413B0): calls Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev03_second_house_hawkins_node"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev03_second_house_denley_node"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev03_cover_hawkins_as_he_gets_shot_node01"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev03_cover_hawkins_as_he_gets_shot_node00"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait; sets to 1 the bytes +0x30, +0x872 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_GoToNodeUntilNear; in an SEH frame, its script strings released
void BroLvl_kassrine_WaitTill_GetNode_targetname(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005413B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005413B6 push 0xFFFFFFFF
    Push(c, 0x34A670u);  // 005413B8 push 0x34A670
    Push(c, c.eax);  // 005413BD push eax
    c.eax = R32(0x921E04u);  // 005413BE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 005413C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005413CA sub esp, 0x08
    Push(c, c.ebx);  // 005413CD push ebx
    Push(c, c.ebp);  // 005413CE push ebp
    W8(c.eax + 0x872u, uint8_t(0x0u));  // 005413CF mov byte ptr [eax+0x872], 0x00
    c.eax = R32(0x921E04u);  // 005413D6 mov eax, [0x00921E04]
    c.ebx = 0u;  // 005413DB xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 005413DF push esi
    Push(c, c.edi);  // 005413E0 push edi
    if (ua != ub) {  // 005413E1 jz 0x005413E8
        c.ecx = c.eax + 0x4u;  // 005413E3 lea ecx, [eax+0x04]
        goto loc_005413EA;  // 005413E6 jmp 0x005413EA
    }
    c.ecx = 0u;  // 005413E8 xor ecx, ecx
loc_005413EA:
    c.eax = 0x4CCCA06Eu;  // 005413EA mov eax, 0x4CCCA06E
    Push(c, c.eax);  // 005413EF push eax
    Push(c, c.ecx);  // 005413F0 push ecx
    c.ecx = R32(c.ecx);  // 005413F1 mov ecx, [ecx]
    c.eax = c.esp;  // 005413F3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005413F5 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005413F9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00541400);  // 005413FB call 0x0011E570
    c.edx = R32(0x921E04u);  // 00541400 mov edx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00541406 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00541409 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0054140E lea ecx, [esp+0x18]
    W32(c.edx + 0x958u, c.ebx);  // 00541412 mov [edx+0x958], ebx
    CallAt(c, 0x0011EB50, 0x0054141D);  // 00541418 call 0x0011EB50
    Push(c, 0x803998u);  // 0054141D push 0x803998
    c.ecx = c.esp + 0x14u;  // 00541422 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 00541426 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0054142F);  // 0054142A call 0x0011EB50
    Push(c, c.ebx);  // 0054142F push ebx
    Push(c, c.ebx);  // 00541430 push ebx
    c.eax = c.esp + 0x1Cu;  // 00541431 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00541435 push eax
    c.ecx = c.esp + 0x1Cu;  // 00541436 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0054143A push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0054143B mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221CCu), 0x00541446);  // 00541440 call [0x009221CC]
    c.edx = R32(0x921E04u);  // 00541446 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x890u);  // 0054144C mov edi, [edx+0x890]
    c.esi = c.eax;  // 00541452 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00541454 add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 00541457 cmp esi, 0xFFFFFFFF
    Push(c, 0x14u);  // 0054145A push 0x14
    if (zf) c.esi = c.ebx;  // 0054145C cmovz esi, ebx
    CallAt(c, R32(0x922928u), 0x00541465);  // 0054145F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00541465 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.ebp = 0x1000u;  // 0054146A mov ebp, 0x1000
    if (ua != ub) {  // 0054146F jz 0x00541489
        W32(c.eax, 0x8023BCu);  // 00541471 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 00541477 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0054147E mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00541481 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 00541484 mov [eax+0x10], ebp
        goto loc_0054148B;  // 00541487 jmp 0x0054148B
    }
    c.eax = 0u;  // 00541489 xor eax, eax
loc_0054148B:
    Push(c, c.ebx);  // 0054148B push ebx
    Push(c, c.eax);  // 0054148C push eax
    Push(c, c.edi);  // 0054148D push edi
    Push(c, c.ebx);  // 0054148E push ebx
    Push(c, c.ebx);  // 0054148F push ebx
    Push(c, c.ebx);  // 00541490 push ebx
    CallAt(c, R32(0x92216Cu), 0x00541497);  // 00541491 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00541497 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0054149A lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0054149E mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x005414A8);  // 005414A3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005414A8 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005414AC mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005414B9);  // 005414B4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005414B9 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005414BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005414C7);  // 005414C2 call 0x0011EB50
    c.ebx = 0x2u;  // 005414C7 mov ebx, 0x02
    Push(c, 0x803978u);  // 005414CC push 0x803978
    c.ecx = c.esp + 0x18u;  // 005414D1 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebx);  // 005414D5 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005414DE);  // 005414D9 call 0x0011EB50
    Push(c, 0x0u);  // 005414DE push 0x00
    Push(c, 0x0u);  // 005414E0 push 0x00
    c.eax = c.esp + 0x18u;  // 005414E2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005414E6 push eax
    c.ecx = c.esp + 0x20u;  // 005414E7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005414EB push ecx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 005414EC mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221CCu), 0x005414F7);  // 005414F1 call [0x009221CC]
    c.esi = c.eax;  // 005414F7 mov esi, eax
    c.esp = c.esp + 0x10u;  // 005414F9 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 005414FF jnz 0x00541503
        c.esi = 0u;  // 00541501 xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 00541503 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x934u);  // 00541509 mov edi, [edx+0x934]
    Push(c, 0x14u);  // 0054150F push 0x14
    CallAt(c, R32(0x922928u), 0x00541517);  // 00541511 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00541517 add esp, 0x04
    if (c.eax != 0) {  // 0054151C jz 0x00541536
        W32(c.eax, 0x8023BCu);  // 0054151E mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 00541524 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0054152B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0054152E mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 00541531 mov [eax+0x10], ebp
        goto loc_00541538;  // 00541534 jmp 0x00541538
    }
    c.eax = 0u;  // 00541536 xor eax, eax
loc_00541538:
    Push(c, 0x0u);  // 00541538 push 0x00
    Push(c, c.eax);  // 0054153A push eax
    Push(c, c.edi);  // 0054153B push edi
    Push(c, 0x0u);  // 0054153C push 0x00
    Push(c, 0x0u);  // 0054153E push 0x00
    Push(c, 0x0u);  // 00541540 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00541548);  // 00541542 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00541548 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0054154B lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0054154F mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00541558);  // 00541553 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00541558 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0054155B lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 0054155F mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00541568);  // 00541563 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00541568 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0054156D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00541576);  // 00541571 call 0x0011EB50
    Push(c, 0x80394Cu);  // 00541576 push 0x80394C
    c.ecx = c.esp + 0x18u;  // 0054157B lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x4u);  // 0054157F mov dword ptr [esp+0x24], 0x04
    CallAt(c, 0x0011EB50, 0x0054158C);  // 00541587 call 0x0011EB50
    Push(c, 0x0u);  // 0054158C push 0x00
    Push(c, 0x0u);  // 0054158E push 0x00
    c.eax = c.esp + 0x18u;  // 00541590 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00541594 push eax
    c.ecx = c.esp + 0x20u;  // 00541595 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00541599 push ecx
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 0054159A mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221CCu), 0x005415A5);  // 0054159F call [0x009221CC]
    c.esi = c.eax;  // 005415A5 mov esi, eax
    c.esp = c.esp + 0x10u;  // 005415A7 add esp, 0x10
    if (c.esi == c.ebx) {  // 005415AC jnz 0x005415B0
        c.esi = 0u;  // 005415AE xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 005415B0 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x848u);  // 005415B6 mov edi, [edx+0x848]
    Push(c, 0x14u);  // 005415BC push 0x14
    CallAt(c, R32(0x922928u), 0x005415C4);  // 005415BE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005415C4 add esp, 0x04
    if (c.eax != 0) {  // 005415C9 jz 0x005415E3
        W32(c.eax, 0x8023BCu);  // 005415CB mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 005415D1 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 005415D8 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005415DB mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 005415DE mov [eax+0x10], ebp
        goto loc_005415E5;  // 005415E1 jmp 0x005415E5
    }
    c.eax = 0u;  // 005415E3 xor eax, eax
loc_005415E5:
    Push(c, 0x0u);  // 005415E5 push 0x00
    Push(c, c.eax);  // 005415E7 push eax
    Push(c, c.edi);  // 005415E8 push edi
    Push(c, 0x0u);  // 005415E9 push 0x00
    Push(c, 0x0u);  // 005415EB push 0x00
    Push(c, 0x0u);  // 005415ED push 0x00
    CallAt(c, R32(0x92216Cu), 0x005415F5);  // 005415EF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005415F5 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005415F8 lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 005415FC mov byte ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D640, 0x00541606);  // 00541601 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00541606 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 0054160A mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00541613);  // 0054160E call 0x0011D640
    Push(c, 0x82DDA8u);  // 00541613 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00541618 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00541621);  // 0054161C call 0x0011EB50
    c.ebx = 0x6u;  // 00541621 mov ebx, 0x06
    Push(c, 0x803920u);  // 00541626 push 0x803920
    c.ecx = c.esp + 0x18u;  // 0054162B lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebx);  // 0054162F mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00541638);  // 00541633 call 0x0011EB50
    Push(c, 0x0u);  // 00541638 push 0x00
    Push(c, 0x0u);  // 0054163A push 0x00
    c.eax = c.esp + 0x18u;  // 0054163C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00541640 push eax
    c.ecx = c.esp + 0x20u;  // 00541641 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00541645 push ecx
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 00541646 mov byte ptr [esp+0x30], 0x07
    CallAt(c, R32(0x9221CCu), 0x00541651);  // 0054164B call [0x009221CC]
    c.esi = c.eax;  // 00541651 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00541653 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 00541659 jnz 0x0054165D
        c.esi = 0u;  // 0054165B xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 0054165D mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x860u);  // 00541663 mov edi, [edx+0x860]
    Push(c, 0x14u);  // 00541669 push 0x14
    CallAt(c, R32(0x922928u), 0x00541671);  // 0054166B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00541671 add esp, 0x04
    if (c.eax != 0) {  // 00541676 jz 0x00541690
        W32(c.eax, 0x8023BCu);  // 00541678 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0054167E mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 00541685 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00541688 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0054168B mov [eax+0x10], ebp
        goto loc_00541692;  // 0054168E jmp 0x00541692
    }
    c.eax = 0u;  // 00541690 xor eax, eax
loc_00541692:
    Push(c, 0x0u);  // 00541692 push 0x00
    Push(c, c.eax);  // 00541694 push eax
    Push(c, c.edi);  // 00541695 push edi
    Push(c, 0x0u);  // 00541696 push 0x00
    Push(c, 0x0u);  // 00541698 push 0x00
    Push(c, 0x0u);  // 0054169A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005416A2);  // 0054169C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005416A2 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005416A5 lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005416A9 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005416B2);  // 005416AD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005416B2 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005416B6 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005416C3);  // 005416BE call 0x0011D640
    c.eax = R32(0x921E04u);  // 005416C3 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x890u);  // 005416C8 mov esi, [eax+0x890]
    Push(c, 0xCu);  // 005416CE push 0x0C
    CallAt(c, R32(0x922928u), 0x005416D6);  // 005416D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005416D6 add esp, 0x04
    ua = c.eax;
    c.edi = 0x534FB0u;  // 005416DB mov edi, 0x534FB0
    if (ua != 0) {  // 005416E0 jz 0x005416F0
        W32(c.eax, 0x7F5BA0u);  // 005416E2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005416E8 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005416EB mov [eax+0x08], esi
        goto loc_005416F2;  // 005416EE jmp 0x005416F2
    }
    c.eax = 0u;  // 005416F0 xor eax, eax
loc_005416F2:
    Push(c, 0x0u);  // 005416F2 push 0x00
    Push(c, c.eax);  // 005416F4 push eax
    Push(c, c.esi);  // 005416F5 push esi
    Push(c, 0x0u);  // 005416F6 push 0x00
    Push(c, 0x0u);  // 005416F8 push 0x00
    Push(c, 0x0u);  // 005416FA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00541702);  // 005416FC call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00541702 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x934u);  // 00541708 mov esi, [ecx+0x934]
    Push(c, 0xCu);  // 0054170E push 0x0C
    CallAt(c, R32(0x922928u), 0x00541716);  // 00541710 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00541716 add esp, 0x1C
    if (c.eax != 0) {  // 0054171B jz 0x0054172B
        W32(c.eax, 0x7F5BA0u);  // 0054171D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00541723 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00541726 mov [eax+0x08], esi
        goto loc_0054172D;  // 00541729 jmp 0x0054172D
    }
    c.eax = 0u;  // 0054172B xor eax, eax
loc_0054172D:
    Push(c, 0x0u);  // 0054172D push 0x00
    Push(c, c.eax);  // 0054172F push eax
    Push(c, c.esi);  // 00541730 push esi
    Push(c, 0x0u);  // 00541731 push 0x00
    Push(c, 0x0u);  // 00541733 push 0x00
    Push(c, 0x0u);  // 00541735 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054173D);  // 00541737 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0054173D mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x848u);  // 00541743 mov esi, [edx+0x848]
    Push(c, 0xCu);  // 00541749 push 0x0C
    CallAt(c, R32(0x922928u), 0x00541751);  // 0054174B call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00541751 add esp, 0x1C
    if (c.eax != 0) {  // 00541756 jz 0x00541766
        W32(c.eax, 0x7F5BA0u);  // 00541758 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054175E mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00541761 mov [eax+0x08], esi
        goto loc_00541768;  // 00541764 jmp 0x00541768
    }
    c.eax = 0u;  // 00541766 xor eax, eax
loc_00541768:
    Push(c, 0x0u);  // 00541768 push 0x00
    Push(c, c.eax);  // 0054176A push eax
    Push(c, c.esi);  // 0054176B push esi
    Push(c, 0x0u);  // 0054176C push 0x00
    Push(c, 0x0u);  // 0054176E push 0x00
    Push(c, 0x0u);  // 00541770 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00541778);  // 00541772 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00541778 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x860u);  // 0054177D mov esi, [eax+0x860]
    Push(c, 0xCu);  // 00541783 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054178B);  // 00541785 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054178B add esp, 0x1C
    if (c.eax != 0) {  // 00541790 jz 0x005417A0
        W32(c.eax, 0x7F5BA0u);  // 00541792 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00541798 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054179B mov [eax+0x08], esi
        goto loc_005417A2;  // 0054179E jmp 0x005417A2
    }
    c.eax = 0u;  // 005417A0 xor eax, eax
loc_005417A2:
    Push(c, 0x0u);  // 005417A2 push 0x00
    Push(c, c.eax);  // 005417A4 push eax
    Push(c, c.esi);  // 005417A5 push esi
    Push(c, 0x0u);  // 005417A6 push 0x00
    Push(c, 0x0u);  // 005417A8 push 0x00
    Push(c, 0x0u);  // 005417AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005417B2);  // 005417AC call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005417B2 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x958u);  // 005417B7 mov ecx, [eax+0x958]
    c.esi = 0x4u;  // 005417BD mov esi, 0x04
    c.esp = c.esp + 0x18u;  // 005417C2 add esp, 0x18
    if (int32_t(c.ecx) >= int32_t(c.esi)) goto loc_005417EC;  // 005417C7 jnl 0x005417EC
    c.esp = c.esp;  // 005417C9 lea esp, [esp]
loc_005417D0:
    Push(c, 0x3E99999Au);  // 005417D0 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x005417DA);  // 005417D5 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 005417DA mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x958u);  // 005417DF mov ecx, [eax+0x958]
    c.esp = c.esp + 0x4u;  // 005417E5 add esp, 0x04
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_005417D0;  // 005417EA jl 0x005417D0
loc_005417EC:
    c.ecx = R32(c.esp + 0x18u);  // 005417EC mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005417F0 pop edi
    c.esi = Pop(c);  // 005417F1 pop esi
    c.ebp = Pop(c);  // 005417F2 pop ebp
    W8(c.eax + 0x872u, uint8_t(0x1u));  // 005417F3 mov byte ptr [eax+0x872], 0x01
    W32(c.fs_base, c.ecx);  // 005417FA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00541801 pop ebx
    c.esp = c.esp + 0x14u;  // 00541802 add esp, 0x14
    return Ret(c);  // 00541805 ret
}

// BroLvl_kasserine_Event6SquadPassengers (0054BAC0): calls the script interface's GScr_GetEntArray ("pvt_bloomfield_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, ScrIface_Jump9E8 ("tag_passenger1"), ScriptKeyTable_GetString, the script interface's GScr_GetEntArray ("pvt_denley_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, ScrIface_Jump9E8 ("tag_passenger3"), ScriptKeyTable_GetString, the script interface's GScr_GetEntArray ("sgt_hawkins_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, ScrIface_Jump9E8 ("tag_passenger4"), ScriptKeyTable_GetString, the script interface's GScr_GetEntArray ("pvt_kelly_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, ScrIface_Jump9E8 ("tag_passenger5"), ScriptKeyTable_GetString, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_kasserine_Event6SquadPassengers(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0054BAC0 push 0xFFFFFFFF
    Push(c, 0x34AE3Bu);  // 0054BAC2 push 0x34AE3B
    c.eax = R32(c.fs_base);  // 0054BAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054BACD push eax
    W32(c.fs_base, c.esp);  // 0054BACE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0054BAD5 push ecx
    c.eax = R32(0x921E04u);  // 0054BAD6 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 0054BADB mov ecx, [eax+0x860]
    Push(c, c.esi);  // 0054BAE1 push esi
    Push(c, c.edi);  // 0054BAE2 push edi
    Push(c, c.ecx);  // 0054BAE3 push ecx
    CallAt(c, R32(0x922214u), 0x0054BAEA);  // 0054BAE4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054BAEA add esp, 0x04
    c.esi = c.esi | 0xFFFFFFFFu;  // 0054BAED or esi, 0xFFFFFFFF
    if (c.eax == 0) {  // 0054BAF2 jnz 0x0054BBD0
        Push(c, 0x802A30u);  // 0054BAF8 push 0x802A30
        c.ecx = c.esp + 0xCu;  // 0054BAFD lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0054BB06);  // 0054BB01 call 0x0011EB50
        Push(c, 0x0u);  // 0054BB06 push 0x00
        Push(c, 0x0u);  // 0054BB08 push 0x00
        Push(c, 0x0u);  // 0054BB0A push 0x00
        c.edx = c.esp + 0x14u;  // 0054BB0C lea edx, [esp+0x14]
        Push(c, 0xD786B4Cu);  // 0054BB10 push 0xD786B4C
        Push(c, c.edx);  // 0054BB15 push edx
        W32(c.esp + 0x28u, 0x0u);  // 0054BB16 mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221C4u), 0x0054BB24);  // 0054BB1E call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 0054BB24 mov ecx, [0x00921E04]
        W32(c.ecx + 0x860u, c.eax);  // 0054BB2A mov [ecx+0x860], eax
        c.esp = c.esp + 0x14u;  // 0054BB30 add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 0054BB33 lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, c.esi);  // 0054BB37 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0054BB40);  // 0054BB3B call 0x0011D640
        c.edx = R32(0x921E04u);  // 0054BB40 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x860u);  // 0054BB46 mov eax, [edx+0x860]
        Push(c, 0x0u);  // 0054BB4C push 0x00
        Push(c, c.eax);  // 0054BB4E push eax
        CallAt(c, R32(0x922520u), 0x0054BB55);  // 0054BB4F call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0054BB55 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0054BB5B add esp, 0x08
        W32(c.ecx + 0x860u, c.eax);  // 0054BB5E mov [ecx+0x860], eax
        c.edx = R32(0x921E04u);  // 0054BB64 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0054BB6A push 0x7F6000
        Push(c, c.ecx);  // 0054BB6F push ecx
        c.ecx = R32(c.edx + 0x860u);  // 0054BB70 mov ecx, [edx+0x860]
        c.eax = c.esp;  // 0054BB76 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0054BB78 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0054BB7C mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0054BB83);  // 0054BB7E call 0x0011E750
        c.edx = R32(0x921E04u);  // 0054BB83 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x860u);  // 0054BB89 mov eax, [edx+0x860]
        Push(c, 0x0u);  // 0054BB8F push 0x00
        Push(c, c.eax);  // 0054BB91 push eax
        CallAt(c, R32(0x92255Cu), 0x0054BB98);  // 0054BB92 call [0x0092255C]
        c.eax = R32(0x921E04u);  // 0054BB98 mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x860u);  // 0054BB9D mov eax, [eax+0x860]
        c.esp = c.esp + 0x10u;  // 0054BBA3 add esp, 0x10
        Push(c, 0x7FC0BCu);  // 0054BBA6 push 0x7FC0BC
        Push(c, c.eax);  // 0054BBAB push eax
        CallAt(c, 0x0011DB20, 0x0054BBB1);  // 0054BBAC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0054BBB1 add esp, 0x04
        if (c.eax == 0) {  // 0054BBB6 jnz 0x0054BBBD
            c.eax = 0x922E94u;  // 0054BBB8 mov eax, 0x922E94
        }
        Push(c, 0x31A2EBC9u);  // 0054BBBD push 0x31A2EBC9
        c.ecx = c.eax;  // 0054BBC2 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0054BBC9);  // 0054BBC4 call 0x00458DA0
        c.ecx = c.eax;  // 0054BBC9 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0054BBD0);  // 0054BBCB call 0x0011DD20
    }
    c.ecx = R32(0x921E04u);  // 0054BBD0 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 0054BBD6 mov edx, [ecx+0x934]
    Push(c, c.edx);  // 0054BBDC push edx
    CallAt(c, R32(0x922214u), 0x0054BBE3);  // 0054BBDD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054BBE3 add esp, 0x04
    if (c.eax == 0) {  // 0054BBE8 jnz 0x0054BCC6
        Push(c, 0x802A1Cu);  // 0054BBEE push 0x802A1C
        c.ecx = c.esp + 0xCu;  // 0054BBF3 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0054BBFC);  // 0054BBF7 call 0x0011EB50
        Push(c, 0x0u);  // 0054BBFC push 0x00
        Push(c, 0x0u);  // 0054BBFE push 0x00
        Push(c, 0x0u);  // 0054BC00 push 0x00
        c.eax = c.esp + 0x14u;  // 0054BC02 lea eax, [esp+0x14]
        Push(c, 0xD786B4Cu);  // 0054BC06 push 0xD786B4C
        Push(c, c.eax);  // 0054BC0B push eax
        W32(c.esp + 0x28u, 0x1u);  // 0054BC0C mov dword ptr [esp+0x28], 0x01
        CallAt(c, R32(0x9221C4u), 0x0054BC1A);  // 0054BC14 call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 0054BC1A mov ecx, [0x00921E04]
        W32(c.ecx + 0x934u, c.eax);  // 0054BC20 mov [ecx+0x934], eax
        c.esp = c.esp + 0x14u;  // 0054BC26 add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 0054BC29 lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, c.esi);  // 0054BC2D mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0054BC36);  // 0054BC31 call 0x0011D640
        c.edx = R32(0x921E04u);  // 0054BC36 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x934u);  // 0054BC3C mov eax, [edx+0x934]
        Push(c, 0x0u);  // 0054BC42 push 0x00
        Push(c, c.eax);  // 0054BC44 push eax
        CallAt(c, R32(0x922520u), 0x0054BC4B);  // 0054BC45 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0054BC4B mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0054BC51 add esp, 0x08
        W32(c.ecx + 0x934u, c.eax);  // 0054BC54 mov [ecx+0x934], eax
        c.edx = R32(0x921E04u);  // 0054BC5A mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0054BC60 push 0x7F6000
        Push(c, c.ecx);  // 0054BC65 push ecx
        c.ecx = R32(c.edx + 0x934u);  // 0054BC66 mov ecx, [edx+0x934]
        c.eax = c.esp;  // 0054BC6C mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0054BC6E mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0054BC72 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0054BC79);  // 0054BC74 call 0x0011E750
        c.edx = R32(0x921E04u);  // 0054BC79 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x934u);  // 0054BC7F mov eax, [edx+0x934]
        Push(c, 0x0u);  // 0054BC85 push 0x00
        Push(c, c.eax);  // 0054BC87 push eax
        CallAt(c, R32(0x92255Cu), 0x0054BC8E);  // 0054BC88 call [0x0092255C]
        c.eax = R32(0x921E04u);  // 0054BC8E mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x934u);  // 0054BC93 mov eax, [eax+0x934]
        c.esp = c.esp + 0x10u;  // 0054BC99 add esp, 0x10
        Push(c, 0x7FC094u);  // 0054BC9C push 0x7FC094
        Push(c, c.eax);  // 0054BCA1 push eax
        CallAt(c, 0x0011DB20, 0x0054BCA7);  // 0054BCA2 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0054BCA7 add esp, 0x04
        if (c.eax == 0) {  // 0054BCAC jnz 0x0054BCB3
            c.eax = 0x922E94u;  // 0054BCAE mov eax, 0x922E94
        }
        Push(c, 0x31A2EBC9u);  // 0054BCB3 push 0x31A2EBC9
        c.ecx = c.eax;  // 0054BCB8 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0054BCBF);  // 0054BCBA call 0x00458DA0
        c.ecx = c.eax;  // 0054BCBF mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0054BCC6);  // 0054BCC1 call 0x0011DD20
    }
    c.ecx = R32(0x921E04u);  // 0054BCC6 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 0054BCCC mov edx, [ecx+0x890]
    Push(c, c.edx);  // 0054BCD2 push edx
    CallAt(c, R32(0x922214u), 0x0054BCD9);  // 0054BCD3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054BCD9 add esp, 0x04
    if (c.eax == 0) {  // 0054BCDE jnz 0x0054BDBC
        Push(c, 0x802A04u);  // 0054BCE4 push 0x802A04
        c.ecx = c.esp + 0xCu;  // 0054BCE9 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0054BCF2);  // 0054BCED call 0x0011EB50
        Push(c, 0x0u);  // 0054BCF2 push 0x00
        Push(c, 0x0u);  // 0054BCF4 push 0x00
        Push(c, 0x0u);  // 0054BCF6 push 0x00
        c.eax = c.esp + 0x14u;  // 0054BCF8 lea eax, [esp+0x14]
        Push(c, 0xD786B4Cu);  // 0054BCFC push 0xD786B4C
        Push(c, c.eax);  // 0054BD01 push eax
        W32(c.esp + 0x28u, 0x2u);  // 0054BD02 mov dword ptr [esp+0x28], 0x02
        CallAt(c, R32(0x9221C4u), 0x0054BD10);  // 0054BD0A call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 0054BD10 mov ecx, [0x00921E04]
        W32(c.ecx + 0x890u, c.eax);  // 0054BD16 mov [ecx+0x890], eax
        c.esp = c.esp + 0x14u;  // 0054BD1C add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 0054BD1F lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, c.esi);  // 0054BD23 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0054BD2C);  // 0054BD27 call 0x0011D640
        c.edx = R32(0x921E04u);  // 0054BD2C mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x890u);  // 0054BD32 mov eax, [edx+0x890]
        Push(c, 0x0u);  // 0054BD38 push 0x00
        Push(c, c.eax);  // 0054BD3A push eax
        CallAt(c, R32(0x922520u), 0x0054BD41);  // 0054BD3B call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0054BD41 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0054BD47 add esp, 0x08
        W32(c.ecx + 0x890u, c.eax);  // 0054BD4A mov [ecx+0x890], eax
        c.edx = R32(0x921E04u);  // 0054BD50 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0054BD56 push 0x7F6000
        Push(c, c.ecx);  // 0054BD5B push ecx
        c.ecx = R32(c.edx + 0x890u);  // 0054BD5C mov ecx, [edx+0x890]
        c.eax = c.esp;  // 0054BD62 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0054BD64 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0054BD68 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0054BD6F);  // 0054BD6A call 0x0011E750
        c.edx = R32(0x921E04u);  // 0054BD6F mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x890u);  // 0054BD75 mov eax, [edx+0x890]
        Push(c, 0x0u);  // 0054BD7B push 0x00
        Push(c, c.eax);  // 0054BD7D push eax
        CallAt(c, R32(0x92255Cu), 0x0054BD84);  // 0054BD7E call [0x0092255C]
        c.eax = R32(0x921E04u);  // 0054BD84 mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x890u);  // 0054BD89 mov eax, [eax+0x890]
        c.esp = c.esp + 0x10u;  // 0054BD8F add esp, 0x10
        Push(c, 0x7F5BF8u);  // 0054BD92 push 0x7F5BF8
        Push(c, c.eax);  // 0054BD97 push eax
        CallAt(c, 0x0011DB20, 0x0054BD9D);  // 0054BD98 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0054BD9D add esp, 0x04
        if (c.eax == 0) {  // 0054BDA2 jnz 0x0054BDA9
            c.eax = 0x922E94u;  // 0054BDA4 mov eax, 0x922E94
        }
        Push(c, 0x31A2EBC9u);  // 0054BDA9 push 0x31A2EBC9
        c.ecx = c.eax;  // 0054BDAE mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0054BDB5);  // 0054BDB0 call 0x00458DA0
        c.ecx = c.eax;  // 0054BDB5 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0054BDBC);  // 0054BDB7 call 0x0011DD20
    }
    c.ecx = R32(0x921E04u);  // 0054BDBC mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 0054BDC2 mov edx, [ecx+0x848]
    Push(c, c.edx);  // 0054BDC8 push edx
    CallAt(c, R32(0x922214u), 0x0054BDCF);  // 0054BDC9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054BDCF add esp, 0x04
    if (c.eax == 0) {  // 0054BDD4 jnz 0x0054BEB2
        Push(c, 0x8029F0u);  // 0054BDDA push 0x8029F0
        c.ecx = c.esp + 0xCu;  // 0054BDDF lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0054BDE8);  // 0054BDE3 call 0x0011EB50
        Push(c, 0x0u);  // 0054BDE8 push 0x00
        Push(c, 0x0u);  // 0054BDEA push 0x00
        Push(c, 0x0u);  // 0054BDEC push 0x00
        c.eax = c.esp + 0x14u;  // 0054BDEE lea eax, [esp+0x14]
        Push(c, 0xD786B4Cu);  // 0054BDF2 push 0xD786B4C
        Push(c, c.eax);  // 0054BDF7 push eax
        W32(c.esp + 0x28u, 0x3u);  // 0054BDF8 mov dword ptr [esp+0x28], 0x03
        CallAt(c, R32(0x9221C4u), 0x0054BE06);  // 0054BE00 call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 0054BE06 mov ecx, [0x00921E04]
        W32(c.ecx + 0x848u, c.eax);  // 0054BE0C mov [ecx+0x848], eax
        c.esp = c.esp + 0x14u;  // 0054BE12 add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 0054BE15 lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, c.esi);  // 0054BE19 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0054BE22);  // 0054BE1D call 0x0011D640
        c.edx = R32(0x921E04u);  // 0054BE22 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x848u);  // 0054BE28 mov eax, [edx+0x848]
        Push(c, 0x0u);  // 0054BE2E push 0x00
        Push(c, c.eax);  // 0054BE30 push eax
        CallAt(c, R32(0x922520u), 0x0054BE37);  // 0054BE31 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0054BE37 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0054BE3D add esp, 0x08
        W32(c.ecx + 0x848u, c.eax);  // 0054BE40 mov [ecx+0x848], eax
        c.edx = R32(0x921E04u);  // 0054BE46 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0054BE4C push 0x7F6000
        Push(c, c.ecx);  // 0054BE51 push ecx
        c.ecx = R32(c.edx + 0x848u);  // 0054BE52 mov ecx, [edx+0x848]
        c.eax = c.esp;  // 0054BE58 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0054BE5A mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0054BE5E mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0054BE65);  // 0054BE60 call 0x0011E750
        c.edx = R32(0x921E04u);  // 0054BE65 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x848u);  // 0054BE6B mov eax, [edx+0x848]
        Push(c, 0x0u);  // 0054BE71 push 0x00
        Push(c, c.eax);  // 0054BE73 push eax
        CallAt(c, R32(0x92255Cu), 0x0054BE7A);  // 0054BE74 call [0x0092255C]
        c.eax = R32(0x921E04u);  // 0054BE7A mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x848u);  // 0054BE7F mov eax, [eax+0x848]
        c.esp = c.esp + 0x10u;  // 0054BE85 add esp, 0x10
        Push(c, 0x7F5BE8u);  // 0054BE88 push 0x7F5BE8
        Push(c, c.eax);  // 0054BE8D push eax
        CallAt(c, 0x0011DB20, 0x0054BE93);  // 0054BE8E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0054BE93 add esp, 0x04
        if (c.eax == 0) {  // 0054BE98 jnz 0x0054BE9F
            c.eax = 0x922E94u;  // 0054BE9A mov eax, 0x922E94
        }
        Push(c, 0x31A2EBC9u);  // 0054BE9F push 0x31A2EBC9
        c.ecx = c.eax;  // 0054BEA4 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0054BEAB);  // 0054BEA6 call 0x00458DA0
        c.ecx = c.eax;  // 0054BEAB mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0054BEB2);  // 0054BEAD call 0x0011DD20
    }
    c.ecx = R32(0x921E04u);  // 0054BEB2 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x848u);  // 0054BEB8 mov esi, [ecx+0x848]
    Push(c, 0xCu);  // 0054BEBE push 0x0C
    CallAt(c, R32(0x922928u), 0x0054BEC6);  // 0054BEC0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054BEC6 add esp, 0x04
    ua = c.eax;
    c.edi = 0x549A60u;  // 0054BECB mov edi, 0x549A60
    if (ua != 0) {  // 0054BED0 jz 0x0054BEE0
        W32(c.eax, 0x7F5BA0u);  // 0054BED2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054BED8 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054BEDB mov [eax+0x08], esi
        goto loc_0054BEE2;  // 0054BEDE jmp 0x0054BEE2
    }
    c.eax = 0u;  // 0054BEE0 xor eax, eax
loc_0054BEE2:
    Push(c, 0x0u);  // 0054BEE2 push 0x00
    Push(c, c.eax);  // 0054BEE4 push eax
    Push(c, c.esi);  // 0054BEE5 push esi
    Push(c, 0x0u);  // 0054BEE6 push 0x00
    Push(c, 0x0u);  // 0054BEE8 push 0x00
    Push(c, 0x0u);  // 0054BEEA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054BEF2);  // 0054BEEC call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0054BEF2 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x890u);  // 0054BEF8 mov esi, [edx+0x890]
    Push(c, 0xCu);  // 0054BEFE push 0x0C
    CallAt(c, R32(0x922928u), 0x0054BF06);  // 0054BF00 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054BF06 add esp, 0x1C
    if (c.eax != 0) {  // 0054BF0B jz 0x0054BF1B
        W32(c.eax, 0x7F5BA0u);  // 0054BF0D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054BF13 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054BF16 mov [eax+0x08], esi
        goto loc_0054BF1D;  // 0054BF19 jmp 0x0054BF1D
    }
    c.eax = 0u;  // 0054BF1B xor eax, eax
loc_0054BF1D:
    Push(c, 0x0u);  // 0054BF1D push 0x00
    Push(c, c.eax);  // 0054BF1F push eax
    Push(c, c.esi);  // 0054BF20 push esi
    Push(c, 0x0u);  // 0054BF21 push 0x00
    Push(c, 0x0u);  // 0054BF23 push 0x00
    Push(c, 0x0u);  // 0054BF25 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054BF2D);  // 0054BF27 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054BF2D mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x934u);  // 0054BF32 mov esi, [eax+0x934]
    Push(c, 0xCu);  // 0054BF38 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054BF40);  // 0054BF3A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054BF40 add esp, 0x1C
    if (c.eax != 0) {  // 0054BF45 jz 0x0054BF55
        W32(c.eax, 0x7F5BA0u);  // 0054BF47 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054BF4D mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054BF50 mov [eax+0x08], esi
        goto loc_0054BF57;  // 0054BF53 jmp 0x0054BF57
    }
    c.eax = 0u;  // 0054BF55 xor eax, eax
loc_0054BF57:
    Push(c, 0x0u);  // 0054BF57 push 0x00
    Push(c, c.eax);  // 0054BF59 push eax
    Push(c, c.esi);  // 0054BF5A push esi
    Push(c, 0x0u);  // 0054BF5B push 0x00
    Push(c, 0x0u);  // 0054BF5D push 0x00
    Push(c, 0x0u);  // 0054BF5F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054BF67);  // 0054BF61 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0054BF67 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x860u);  // 0054BF6D mov esi, [ecx+0x860]
    Push(c, 0xCu);  // 0054BF73 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054BF7B);  // 0054BF75 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054BF7B add esp, 0x1C
    if (c.eax != 0) {  // 0054BF80 jz 0x0054BF90
        W32(c.eax, 0x7F5BA0u);  // 0054BF82 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054BF88 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054BF8B mov [eax+0x08], esi
        goto loc_0054BF92;  // 0054BF8E jmp 0x0054BF92
    }
    c.eax = 0u;  // 0054BF90 xor eax, eax
loc_0054BF92:
    Push(c, 0x0u);  // 0054BF92 push 0x00
    Push(c, c.eax);  // 0054BF94 push eax
    Push(c, c.esi);  // 0054BF95 push esi
    Push(c, 0x0u);  // 0054BF96 push 0x00
    Push(c, 0x0u);  // 0054BF98 push 0x00
    Push(c, 0x0u);  // 0054BF9A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054BFA2);  // 0054BF9C call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 0054BFA2 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0054BFA6 add esp, 0x18
    c.edi = Pop(c);  // 0054BFA9 pop edi
    W32(c.fs_base, c.ecx);  // 0054BFAA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0054BFB1 pop esi
    c.esp = c.esp + 0x10u;  // 0054BFB2 add esp, 0x10
    return Ret(c);  // 0054BFB5 ret
}

// BroLvl_kassrine_GetPlayerNumbers_ScrEnt_GetTarget (0054F3B0): calls the script interface's Scr_GetPlayerNumbers, ScrCall_ScrEnt_GetTarget, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize, DynArray_PushBack, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_TriggerOff, Scr_WaitTill, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize (2 times), DynArray_PushBack, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (3 times); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_GetPlayerNumbers_ScrEnt_GetTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0054F3B0 push 0xFFFFFFFF
    Push(c, 0x34AFC8u);  // 0054F3B2 push 0x34AFC8
    c.eax = R32(c.fs_base);  // 0054F3B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054F3BD push eax
    W32(c.fs_base, c.esp);  // 0054F3BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0054F3C5 sub esp, 0x2C
    Push(c, c.ebx);  // 0054F3C8 push ebx
    Push(c, c.ebp);  // 0054F3C9 push ebp
    c.ebp = 0u;  // 0054F3CA xor ebp, ebp
    Push(c, c.esi);  // 0054F3CC push esi
    Push(c, c.edi);  // 0054F3CD push edi
    W32(c.esp + 0x30u, c.ebp);  // 0054F3CE mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0054F3D2 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 0054F3D6 mov [esp+0x38], ebp
    c.edi = 0u;  // 0054F3DA xor edi, edi
    W32(c.esp + 0x44u, c.ebp);  // 0054F3DC mov [esp+0x44], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0054F3E0 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0054F3E4 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.edi);  // 0054F3E8 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.ebp);  // 0054F3EC mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0054F3F0 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0054F3F4 mov [esp+0x2C], ebp
    c.eax = c.esp + 0x30u;  // 0054F3F8 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0054F3FC push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0054F3FD mov byte ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9223D8u), 0x0054F408);  // 0054F402 call [0x009223D8]
    c.edx = R32(c.esp + 0x3Cu);  // 0054F408 mov edx, [esp+0x3C]
    c.eax = 0u;  // 0054F40C xor eax, eax
    c.esp = c.esp + 0x4u;  // 0054F40E add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 0054F413 setnle al
    if (c.eax == c.ebp) goto loc_0054F4EA;  // 0054F418 jz 0x0054F4EA
    c.esi = 0x1u;  // 0054F41E mov esi, 0x01
loc_0054F423:
    c.ecx = c.esp + 0x14u;  // 0054F423 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0054F427 push ecx
    c.ecx = c.esp + 0x50u;  // 0054F428 lea ecx, [esp+0x50]
    CallAt(c, 0x00119E50, 0x0054F431);  // 0054F42C call 0x00119E50
    c.ebx = c.eax;  // 0054F431 mov ebx, eax
    c.eax = R32(c.esp + 0x38u);  // 0054F433 mov eax, [esp+0x38]
    c.edi = c.esi - 0x1u;  // 0054F437 lea edi, [esi-0x01]
    ua = c.edi; ub = c.eax;
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 0054F43C mov byte ptr [esp+0x44], 0x03
    if (ua < ub) {  // 0054F441 jnb 0x0054F44C
        c.edx = R32(c.esp + 0x30u);  // 0054F443 mov edx, [esp+0x30]
        c.ecx = c.edx + c.ebp * 1;  // 0054F447 lea ecx, [edx+ebp*1]
        goto loc_0054F460;  // 0054F44A jmp 0x0054F460
    }
    c.eax = c.esi + 0x3u;  // 0054F44C lea eax, [esi+0x03]
    Push(c, c.eax);  // 0054F44F push eax
    Push(c, c.esi);  // 0054F450 push esi
    c.ecx = c.esp + 0x38u;  // 0054F451 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0054F45A);  // 0054F455 call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 0054F45A mov ecx, [esp+0x30]
    c.ecx = c.ecx + c.ebp;  // 0054F45E add ecx, ebp
loc_0054F460:
    c.edx = c.esp + 0x10u;  // 0054F460 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0054F464 push edx
    CallAt(c, 0x00119EF0, 0x0054F46A);  // 0054F465 call 0x00119EF0
    Push(c, c.ebx);  // 0054F46A push ebx
    Push(c, c.eax);  // 0054F46B push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0054F46C mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D820, 0x0054F476);  // 0054F471 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0054F476 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054F479 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0054F47D mov bl, al
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 0054F47F mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D640, 0x0054F489);  // 0054F484 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0054F489 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0054F48D mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x0054F497);  // 0054F492 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0054F4C8;  // 0054F499 jz 0x0054F4C8
    if (c.edi < R32(c.esp + 0x38u)) {  // 0054F49F jnb 0x0054F4A9
        c.eax = R32(c.esp + 0x30u);  // 0054F4A1 mov eax, [esp+0x30]
        c.eax = c.eax + c.ebp;  // 0054F4A5 add eax, ebp
        goto loc_0054F4BE;  // 0054F4A7 jmp 0x0054F4BE
    }
    c.ecx = c.esi + 0x3u;  // 0054F4A9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0054F4AC push ecx
    Push(c, c.esi);  // 0054F4AD push esi
    c.ecx = c.esp + 0x38u;  // 0054F4AE lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0054F4B7);  // 0054F4B2 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 0054F4B7 mov edx, [esp+0x30]
    c.eax = c.edx + c.ebp * 1;  // 0054F4BB lea eax, [edx+ebp*1]
loc_0054F4BE:
    Push(c, c.eax);  // 0054F4BE push eax
    c.ecx = c.esp + 0x1Cu;  // 0054F4BF lea ecx, [esp+0x1C]
    CallAt(c, 0x00015B50, 0x0054F4C8);  // 0054F4C3 call 0x00015B50
loc_0054F4C8:
    c.edx = R32(c.esp + 0x38u);  // 0054F4C8 mov edx, [esp+0x38]
    c.esi = c.esi + 1u;  // 0054F4CC inc esi
    c.ecx = 0u;  // 0054F4CD xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0054F4CF lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0054F4D2 add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0054F4D7 setl cl
    c.eax = c.ecx;  // 0054F4DA mov eax, ecx
    if (c.eax != 0) goto loc_0054F423;  // 0054F4DE jnz 0x0054F423
    c.edi = R32(c.esp + 0x20u);  // 0054F4E4 mov edi, [esp+0x20]
    c.ebp = 0u;  // 0054F4E8 xor ebp, ebp
loc_0054F4EA:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x54u)));  // 0054F4EA mov al, byte ptr [esp+0x54]
    if ((c.eax & 0xFF) == 0) goto loc_0054F582;  // 0054F4F0 jz 0x0054F582
    if (R32(c.esp + 0x1Cu) == c.ebp) goto loc_0054F571;  // 0054F4FA jz 0x0054F571
    c.eax = 0u;  // 0054F4FC xor eax, eax
    c.esi = 0u;  // 0054F4FE xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 0054F502 setnle al
    if (c.eax == c.ebp) goto loc_0054F571;  // 0054F507 jz 0x0054F571
    c.esp = c.esp;  // 0054F509 lea esp, [esp]
loc_0054F510:
    if (c.esi >= c.edi) {  // 0054F512 jb 0x0054F529
        c.eax = c.esi + 0x1u;  // 0054F514 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0054F517 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0054F51A push ecx
        Push(c, c.eax);  // 0054F51B push eax
        c.ecx = c.esp + 0x20u;  // 0054F51C lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0054F525);  // 0054F520 call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 0054F525 mov edi, [esp+0x20]
    }
    c.edx = R32(c.esp + 0x18u);  // 0054F529 mov edx, [esp+0x18]
    c.ebx = R32(c.edx + c.esi * 4);  // 0054F52D mov ebx, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 0054F530 lea eax, [edx+esi*4]
    Push(c, 0xCu);  // 0054F533 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054F53B);  // 0054F535 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054F53B add esp, 0x04
    if (c.eax != c.ebp) {  // 0054F540 jz 0x0054F554
        W32(c.eax, 0x7F5BA0u);  // 0054F542 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532440u);  // 0054F548 mov dword ptr [eax+0x04], 0x532440
        W32(c.eax + 0x8u, c.ebx);  // 0054F54F mov [eax+0x08], ebx
        goto loc_0054F556;  // 0054F552 jmp 0x0054F556
    }
    c.eax = 0u;  // 0054F554 xor eax, eax
loc_0054F556:
    Push(c, c.ebp);  // 0054F556 push ebp
    Push(c, c.eax);  // 0054F557 push eax
    Push(c, c.ebx);  // 0054F558 push ebx
    Push(c, c.ebp);  // 0054F559 push ebp
    Push(c, c.ebp);  // 0054F55A push ebp
    Push(c, c.ebp);  // 0054F55B push ebp
    CallAt(c, R32(0x92216Cu), 0x0054F562);  // 0054F55C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054F562 add esp, 0x18
    c.esi = c.esi + 1u;  // 0054F565 inc esi
    c.eax = 0u;  // 0054F566 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0054F56A setl al
    if (c.eax != c.ebp) goto loc_0054F510;  // 0054F56F jnz 0x0054F510
loc_0054F571:
    c.eax = 0xE2A210CFu;  // 0054F571 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0054F576 push eax
    Push(c, c.ecx);  // 0054F577 push ecx
    c.ecx = R32(c.esp + 0x54u);  // 0054F578 mov ecx, [esp+0x54]
    c.eax = c.esp;  // 0054F57C mov eax, esp
    W32(c.eax, c.ecx);  // 0054F57E mov [eax], ecx
    goto loc_0054F5A2;  // 0054F580 jmp 0x0054F5A2
loc_0054F582:
    c.esi = R32(c.esp + 0x4Cu);  // 0054F582 mov esi, [esp+0x4C]
    Push(c, c.ecx);  // 0054F586 push ecx
    c.eax = c.esp;  // 0054F587 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0054F589 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 0054F58D mov [eax], esi
    CallAt(c, 0x0019B830, 0x0054F594);  // 0054F58F call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0054F594 add esp, 0x04
    c.eax = 0x639E6AD3u;  // 0054F597 mov eax, 0x639E6AD3
    Push(c, c.eax);  // 0054F59C push eax
    Push(c, c.ecx);  // 0054F59D push ecx
    c.eax = c.esp;  // 0054F59E mov eax, esp
    W32(c.eax, c.esi);  // 0054F5A0 mov [eax], esi
loc_0054F5A2:
    W32(c.esp + 0x5Cu, c.esp);  // 0054F5A2 mov [esp+0x5C], esp
    CallAt(c, 0x0011E570, 0x0054F5AB);  // 0054F5A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0054F5AB add esp, 0x08
    c.edx = c.esp + 0x54u;  // 0054F5AE lea edx, [esp+0x54]
    Push(c, c.edx);  // 0054F5B2 push edx
    c.ecx = c.esp + 0x50u;  // 0054F5B3 lea ecx, [esp+0x50]
    CallAt(c, 0x0011A0D0, 0x0054F5BC);  // 0054F5B7 call 0x0011A0D0
    c.ecx = c.esp + 0x54u;  // 0054F5BC lea ecx, [esp+0x54]
    CallAt(c, 0x0011D640, 0x0054F5C5);  // 0054F5C0 call 0x0011D640
    c.eax = 0u;  // 0054F5C5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 0054F5C9 setnle al
    if (c.eax == c.ebp) goto loc_0054F76A;  // 0054F5CE jz 0x0054F76A
    c.esi = 0x1u;  // 0054F5D4 mov esi, 0x01
    goto loc_0054F5E0;  // 0054F5D9 jmp 0x0054F5E0
loc_0054F5DB:
    c.edi = R32(c.esp + 0x20u);  // 0054F5DB mov edi, [esp+0x20]
loc_0054F5E0:
    c.ebx = c.esi - 0x1u;  // 0054F5E0 lea ebx, [esi-0x01]
    if (c.ebx < c.edi) {  // 0054F5E5 jnb 0x0054F5F0
        c.eax = R32(c.esp + 0x18u);  // 0054F5E7 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 0054F5EB lea edi, [eax+ebp*1]
        goto loc_0054F605;  // 0054F5EE jmp 0x0054F605
    }
    c.ecx = c.esi + 0x3u;  // 0054F5F0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0054F5F3 push ecx
    Push(c, c.esi);  // 0054F5F4 push esi
    c.ecx = c.esp + 0x20u;  // 0054F5F5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0054F5FE);  // 0054F5F9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0054F5FE mov edx, [esp+0x18]
    c.edi = c.edx + c.ebp * 1;  // 0054F602 lea edi, [edx+ebp*1]
loc_0054F605:
    c.eax = R32(c.edi);  // 0054F605 mov eax, [edi]
    Push(c, c.eax);  // 0054F607 push eax
    CallAt(c, R32(0x922214u), 0x0054F60E);  // 0054F608 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054F60E add esp, 0x04
    if (c.eax != 0) {  // 0054F613 jz 0x0054F63A
        if (c.ebx >= R32(c.esp + 0x20u)) {  // 0054F619 jb 0x0054F630
            c.ecx = c.esi + 0x3u;  // 0054F61B lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0054F61E push ecx
            Push(c, c.esi);  // 0054F61F push esi
            c.ecx = c.esp + 0x20u;  // 0054F620 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x0054F629);  // 0054F624 call 0x00015A90
            c.edx = R32(c.esp + 0x18u);  // 0054F629 mov edx, [esp+0x18]
            c.edi = c.edx + c.ebp * 1;  // 0054F62D lea edi, [edx+ebp*1]
        }
        Push(c, c.edi);  // 0054F630 push edi
        c.ecx = c.esp + 0x28u;  // 0054F631 lea ecx, [esp+0x28]
        CallAt(c, 0x00015B50, 0x0054F63A);  // 0054F635 call 0x00015B50
    }
    c.edx = R32(c.esp + 0x20u);  // 0054F63A mov edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 0054F63E inc esi
    c.ecx = 0u;  // 0054F63F xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0054F641 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0054F644 add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0054F649 setl cl
    c.eax = c.ecx;  // 0054F64C mov eax, ecx
    if (c.eax != 0) goto loc_0054F5DB;  // 0054F650 jnz 0x0054F5DB
    c.eax = R32(c.esp + 0x28u);  // 0054F652 mov eax, [esp+0x28]
    if (c.eax == 0) goto loc_0054F768;  // 0054F658 jz 0x0054F768
    c.edx = R32(c.esp + 0x2Cu);  // 0054F65E mov edx, [esp+0x2C]
    c.eax = 0u;  // 0054F662 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0054F666 setnle al
    if (c.eax == 0) goto loc_0054F768;  // 0054F66B jz 0x0054F768
    c.ebp = 0u;  // 0054F671 xor ebp, ebp
    c.esi = 0x1u;  // 0054F673 mov esi, 0x01
    goto loc_0054F680;  // 0054F678 jmp 0x0054F680
loc_0054F680:
    c.ecx = R32(c.esp + 0x2Cu);  // 0054F680 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 0054F684 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0054F689 jnb 0x0054F694
        c.edx = R32(c.esp + 0x24u);  // 0054F68B mov edx, [esp+0x24]
        c.ebx = c.edx + c.ebp * 1;  // 0054F68F lea ebx, [edx+ebp*1]
        goto loc_0054F6A9;  // 0054F692 jmp 0x0054F6A9
    }
    c.eax = c.esi + 0x3u;  // 0054F694 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0054F697 push eax
    Push(c, c.esi);  // 0054F698 push esi
    c.ecx = c.esp + 0x2Cu;  // 0054F699 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0054F6A2);  // 0054F69D call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0054F6A2 mov ecx, [esp+0x24]
    c.ebx = c.ecx + c.ebp * 1;  // 0054F6A6 lea ebx, [ecx+ebp*1]
loc_0054F6A9:
    c.eax = c.ebx;  // 0054F6A9 mov eax, ebx
    c.eax = R32(c.eax);  // 0054F6AB mov eax, [eax]
    Push(c, c.eax);  // 0054F6AD push eax
    CallAt(c, 0x0011DB20, 0x0054F6B3);  // 0054F6AE call 0x0011DB20
    c.edi = c.eax;  // 0054F6B3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054F6B5 add esp, 0x04
    if (c.edi == 0) {  // 0054F6BA jnz 0x0054F6C1
        c.edi = 0x922E94u;  // 0054F6BC mov edi, 0x922E94
    }
    Push(c, 0xF928FA88u);  // 0054F6C1 push 0xF928FA88
    c.ecx = c.edi;  // 0054F6C6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0054F6CD);  // 0054F6C8 call 0x0011DB70
    if (c.eax == 0) {  // 0054F6CF jnz 0x0054F6EC
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0054F6D1 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x54u, uint8_t((c.edx & 0xFF)));  // 0054F6D7 mov byte ptr [esp+0x54], dl
        c.eax = R32(c.esp + 0x54u);  // 0054F6DB mov eax, [esp+0x54]
        Push(c, c.eax);  // 0054F6DF push eax
        Push(c, 0xF928FA88u);  // 0054F6E0 push 0xF928FA88
        c.ecx = c.edi;  // 0054F6E5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054F6EC);  // 0054F6E7 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0054F6EC mov ecx, [esp+0x2C]
    W8(c.eax, uint8_t(0x0u));  // 0054F6F0 mov byte ptr [eax], 0x00
    c.eax = c.esi - 0x1u;  // 0054F6F3 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0054F6F8 jb 0x0054F70F
        c.ecx = c.esi + 0x3u;  // 0054F6FA lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0054F6FD push ecx
        Push(c, c.esi);  // 0054F6FE push esi
        c.ecx = c.esp + 0x2Cu;  // 0054F6FF lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0054F708);  // 0054F703 call 0x00015A90
        c.edx = R32(c.esp + 0x24u);  // 0054F708 mov edx, [esp+0x24]
        c.ebx = c.edx + c.ebp * 1;  // 0054F70C lea ebx, [edx+ebp*1]
    }
    c.edi = R32(c.ebx);  // 0054F70F mov edi, [ebx]
    Push(c, 0x10u);  // 0054F711 push 0x10
    CallAt(c, R32(0x922928u), 0x0054F719);  // 0054F713 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054F719 add esp, 0x04
    if (c.eax != 0) {  // 0054F71E jz 0x0054F739
        c.ecx = R32(c.esp + 0x50u);  // 0054F720 mov ecx, [esp+0x50]
        W32(c.eax, 0x7F4A1Cu);  // 0054F724 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x54DAC0u);  // 0054F72A mov dword ptr [eax+0x04], 0x54DAC0
        W32(c.eax + 0x8u, c.edi);  // 0054F731 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0054F734 mov [eax+0x0C], ecx
        goto loc_0054F73B;  // 0054F737 jmp 0x0054F73B
    }
    c.eax = 0u;  // 0054F739 xor eax, eax
loc_0054F73B:
    Push(c, 0x0u);  // 0054F73B push 0x00
    Push(c, c.eax);  // 0054F73D push eax
    Push(c, c.edi);  // 0054F73E push edi
    Push(c, 0x0u);  // 0054F73F push 0x00
    Push(c, 0x0u);  // 0054F741 push 0x00
    Push(c, 0x0u);  // 0054F743 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F74B);  // 0054F745 call [0x0092216C]
    c.edi = R32(c.esp + 0x44u);  // 0054F74B mov edi, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0054F74F add esp, 0x18
    c.esi = c.esi + 1u;  // 0054F752 inc esi
    c.eax = 0u;  // 0054F753 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0054F755 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0054F758 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 0054F75D setl al
    if (c.eax != 0) goto loc_0054F680;  // 0054F762 jnz 0x0054F680
loc_0054F768:
    c.ebp = 0u;  // 0054F768 xor ebp, ebp
loc_0054F76A:
    c.eax = R32(c.esp + 0x24u);  // 0054F76A mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0054F770 mov byte ptr [esp+0x44], 0x01
    if (ua != ub) {  // 0054F775 jz 0x0054F780
        Push(c, c.eax);  // 0054F777 push eax
        CallAt(c, 0x002F5E10, 0x0054F77D);  // 0054F778 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054F77D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0054F780 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0054F786 mov byte ptr [esp+0x44], 0x00
    if (ua != ub) {  // 0054F78B jz 0x0054F796
        Push(c, c.eax);  // 0054F78D push eax
        CallAt(c, 0x002F5E10, 0x0054F793);  // 0054F78E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054F793 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 0054F796 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0054F79C mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 0054F7A4 jz 0x0054F7AF
        Push(c, c.eax);  // 0054F7A6 push eax
        CallAt(c, 0x002F5E10, 0x0054F7AC);  // 0054F7A7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054F7AC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0054F7AF mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0054F7B3 pop edi
    c.esi = Pop(c);  // 0054F7B4 pop esi
    c.ebp = Pop(c);  // 0054F7B5 pop ebp
    W32(c.fs_base, c.ecx);  // 0054F7B6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054F7BD pop ebx
    c.esp = c.esp + 0x38u;  // 0054F7BE add esp, 0x38
    return Ret(c);  // 0054F7C1 ret
}

// BroLvl_kasserine_HawkinsYap (00553380): calls DynArray_Resize, the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's Actor_SetAllowedStances, ScrCall_ScrEnt_GetAnimname, Scr_HashName ("yap_talk"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs, ScrCall_ScrEnt_GetAnimname, Scr_HashName ("yap_pointA"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs, Scr_Wait, ScrCall_ScrEnt_GetAnimname, Scr_HashName ("yap_pointB"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs, Scr_Free; sets to 1 the byte +0x84 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_HawkinsYap(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00553380 push 0xFFFFFFFF
    Push(c, 0x34B223u);  // 00553382 push 0x34B223
    c.eax = R32(c.fs_base);  // 00553387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0055338D push eax
    W32(c.fs_base, c.esp);  // 0055338E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00553395 sub esp, 0x64
    Push(c, c.ebx);  // 00553398 push ebx
    Push(c, c.ebp);  // 00553399 push ebp
    c.ebx = 0u;  // 0055339A xor ebx, ebx
    Push(c, c.esi);  // 0055339C push esi
    Push(c, c.edi);  // 0055339D push edi
    W32(c.esp + 0x38u, c.ebx);  // 0055339E mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 005533A2 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 005533A6 mov [esp+0x40], ebx
    Push(c, 0x4u);  // 005533AA push 0x04
    Push(c, 0x1u);  // 005533AC push 0x01
    c.ecx = c.esp + 0x40u;  // 005533AE lea ecx, [esp+0x40]
    W32(c.esp + 0x84u, c.ebx);  // 005533B2 mov [esp+0x84], ebx
    CallAt(c, 0x00015A90, 0x005533BE);  // 005533B9 call 0x00015A90
    c.eax = R32(0x921E04u);  // 005533BE mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 005533C3 mov ecx, [eax+0x890]
    c.ebp = R32(c.esp + 0x38u);  // 005533C9 mov ebp, [esp+0x38]
    W32(c.ebp, c.ecx);  // 005533CD mov [ebp], ecx
    Push(c, 0x7F96D8u);  // 005533D0 push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 005533D5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005533DE);  // 005533D9 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 005533DE mov esi, [0x00921E04]
    Push(c, c.ecx);  // 005533E4 push ecx
    c.edx = c.esp + 0x14u;  // 005533E5 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005533E9 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005533EB mov [esp+0x20], esp
    Push(c, c.edx);  // 005533EF push edx
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005533F0 mov byte ptr [esp+0x84], 0x01
    c.esi = c.esi + 0x890u;  // 005533F8 add esi, 0x890
    CallAt(c, 0x0011D5E0, 0x00553403);  // 005533FE call 0x0011D5E0
    c.eax = R32(c.esi);  // 00553403 mov eax, [esi]
    Push(c, c.eax);  // 00553405 push eax
    CallAt(c, R32(0x922C44u), 0x0055340C);  // 00553406 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0055340C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0055340F lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00553413 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x0055341C);  // 00553417 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0055341C mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x890u);  // 00553422 mov eax, [ecx+0x890]
    Push(c, 0xC1165808u);  // 00553428 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055342D push 0xC1165808
    Push(c, 0xC1165808u);  // 00553432 push 0xC1165808
    Push(c, c.eax);  // 00553437 push eax
    CallAt(c, R32(0x922710u), 0x0055343E);  // 00553438 call [0x00922710]
    c.ecx = R32(0x921E04u);  // 0055343E mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00553444 add esp, 0x10
    c.edx = c.esp + 0x1Cu;  // 00553447 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0055344B push edx
    c.ecx = c.ecx + 0x890u;  // 0055344C add ecx, 0x890
    CallAt(c, 0x0011A170, 0x00553457);  // 00553452 call 0x0011A170
    c.esi = c.eax;  // 00553457 mov esi, eax
    c.eax = c.esp + 0x28u;  // 00553459 lea eax, [esp+0x28]
    Push(c, 0x804498u);  // 0055345D push 0x804498
    Push(c, c.eax);  // 00553462 push eax
    W8(c.esp + 0x84u, uint8_t(0x2u));  // 00553463 mov byte ptr [esp+0x84], 0x02
    CallAt(c, 0x0011D890, 0x00553470);  // 0055346B call 0x0011D890
    c.ecx = c.esp + 0x34u;  // 00553470 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 00553474 push esi
    Push(c, c.ecx);  // 00553475 push ecx
    c.edi = c.eax;  // 00553476 mov edi, eax
    CallAt(c, 0x0011D8B0, 0x0055347D);  // 00553478 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 0055347D mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00553483 add esp, 0x10
    Push(c, c.eax);  // 00553486 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00553487 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00553492);  // 0055348D call 0x004641E0
    c.esi = c.eax;  // 00553492 mov esi, eax
    Push(c, c.edi);  // 00553494 push edi
    c.edx = c.esp + 0x14u;  // 00553495 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00553499 push edx
    c.ecx = c.esi;  // 0055349A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005534A1);  // 0055349C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005534A1 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005534A4 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005534AA jnz 0x005534C9
        c.eax = R32(c.edi);  // 005534AC mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 005534AE lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005534B2 push ecx
        c.edx = c.esp + 0x34u;  // 005534B3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005534B7 push edx
        c.ecx = c.esi;  // 005534B8 mov ecx, esi
        W32(c.esp + 0x18u, c.eax);  // 005534BA mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.ebx);  // 005534BE mov [esp+0x1C], ebx
        CallAt(c, 0x004608A0, 0x005534C7);  // 005534C2 call 0x004608A0
        c.eax = R32(c.eax);  // 005534C7 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 005534C9 mov esi, [eax+0x0C]
    c.eax = R32(0x921E04u);  // 005534CC mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 005534D1 mov ecx, [eax+0x890]
    Push(c, c.ecx);  // 005534D7 push ecx
    c.edx = c.esp + 0x14u;  // 005534D8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005534DC push edx
    CallAt(c, R32(0x922BA0u), 0x005534E3);  // 005534DD call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005534E3 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 005534E5 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005534E9 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 005534EC mov ecx, [0x00921E04]
    W32(c.esp + 0x50u, c.edx);  // 005534F2 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 005534F6 mov eax, [eax+0x08]
    W32(c.esp + 0x54u, c.eax);  // 005534F9 mov [esp+0x54], eax
    c.edx = R32(c.ecx + 0x890u);  // 005534FD mov edx, [ecx+0x890]
    Push(c, c.edx);  // 00553503 push edx
    c.eax = c.esp + 0x68u;  // 00553504 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00553508 push eax
    CallAt(c, R32(0x922B20u), 0x0055350F);  // 00553509 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055350F mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 00553511 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 00553515 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 00553518 mov ecx, [0x00921E04]
    W32(c.esp + 0x64u, c.edx);  // 0055351E mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 00553522 mov eax, [eax+0x08]
    Push(c, c.esi);  // 00553525 push esi
    W32(c.esp + 0x6Cu, c.eax);  // 00553526 mov [esp+0x6C], eax
    c.eax = R32(c.ecx + 0x890u);  // 0055352A mov eax, [ecx+0x890]
    c.edx = c.esp + 0x58u;  // 00553530 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00553534 push edx
    c.ecx = c.esp + 0x68u;  // 00553535 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00553539 push ecx
    Push(c, 0xCE00786Eu);  // 0055353A push 0xCE00786E
    Push(c, c.eax);  // 0055353F push eax
    CallAt(c, R32(0x9224C0u), 0x00553546);  // 00553540 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00553546 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 00553549 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0055354D mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00553556);  // 00553551 call 0x0011D640
    Push(c, c.ecx);  // 00553556 push ecx
    c.eax = c.esp;  // 00553557 mov eax, esp
    W32(c.eax, c.ebx);  // 00553559 mov [eax], ebx
    W32(c.esp + 0x30u, c.esp);  // 0055355B mov [esp+0x30], esp
    Push(c, c.ecx);  // 0055355F push ecx
    c.eax = c.esp;  // 00553560 mov eax, esp
    W32(c.eax, c.ebx);  // 00553562 mov [eax], ebx
    c.edx = R32(0x921E04u);  // 00553564 mov edx, [0x00921E04]
    W32(c.esp + 0x34u, c.esp);  // 0055356A mov [esp+0x34], esp
    c.eax = 0x199A4u;  // 0055356E mov eax, 0x199A4
    Push(c, c.eax);  // 00553573 push eax
    c.ecx = 0xCE00786Eu;  // 00553574 mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 00553579 push ecx
    Push(c, c.ecx);  // 0055357A push ecx
    c.ecx = R32(c.edx + 0x890u);  // 0055357B mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00553581 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00553583 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00553587 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0055358E);  // 00553589 call 0x0011E650
    c.ecx = R32(0x921E04u);  // 0055358E mov ecx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00553594 add esp, 0x14
    c.edx = c.esp + 0x10u;  // 00553597 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0055359B push edx
    c.ecx = c.ecx + 0x890u;  // 0055359C add ecx, 0x890
    CallAt(c, 0x0011A170, 0x005535A7);  // 005535A2 call 0x0011A170
    c.esi = c.eax;  // 005535A7 mov esi, eax
    c.eax = c.esp + 0x2Cu;  // 005535A9 lea eax, [esp+0x2C]
    Push(c, 0x80448Cu);  // 005535AD push 0x80448C
    Push(c, c.eax);  // 005535B2 push eax
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 005535B3 mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D890, 0x005535C0);  // 005535BB call 0x0011D890
    c.ecx = c.esp + 0x30u;  // 005535C0 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 005535C4 push esi
    Push(c, c.ecx);  // 005535C5 push ecx
    c.edi = c.eax;  // 005535C6 mov edi, eax
    CallAt(c, 0x0011D8B0, 0x005535CD);  // 005535C8 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 005535CD mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 005535D3 add esp, 0x10
    Push(c, c.eax);  // 005535D6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005535D7 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x005535E2);  // 005535DD call 0x004641E0
    c.esi = c.eax;  // 005535E2 mov esi, eax
    Push(c, c.edi);  // 005535E4 push edi
    c.edx = c.esp + 0x20u;  // 005535E5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005535E9 push edx
    c.ecx = c.esi;  // 005535EA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005535F1);  // 005535EC call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005535F1 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 005535F4 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 005535FA jnz 0x00553619
        c.eax = R32(c.edi);  // 005535FC mov eax, [edi]
        c.ecx = c.esp + 0x1Cu;  // 005535FE lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00553602 push ecx
        c.edx = c.esp + 0x34u;  // 00553603 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00553607 push edx
        c.ecx = c.esi;  // 00553608 mov ecx, esi
        W32(c.esp + 0x24u, c.eax);  // 0055360A mov [esp+0x24], eax
        W32(c.esp + 0x28u, c.ebx);  // 0055360E mov [esp+0x28], ebx
        CallAt(c, 0x004608A0, 0x00553617);  // 00553612 call 0x004608A0
        c.eax = R32(c.eax);  // 00553617 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 00553619 mov esi, [eax+0x0C]
    c.eax = R32(0x921E04u);  // 0055361C mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 00553621 mov ecx, [eax+0x890]
    Push(c, c.ecx);  // 00553627 push ecx
    c.edx = c.esp + 0x60u;  // 00553628 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0055362C push edx
    CallAt(c, R32(0x922BA0u), 0x00553633);  // 0055362D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00553633 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 00553635 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00553639 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055363C mov ecx, [0x00921E04]
    W32(c.esp + 0x5Cu, c.edx);  // 00553642 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 00553646 mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 00553649 mov [esp+0x60], eax
    c.edx = R32(c.ecx + 0x890u);  // 0055364D mov edx, [ecx+0x890]
    Push(c, c.edx);  // 00553653 push edx
    c.eax = c.esp + 0x28u;  // 00553654 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00553658 push eax
    CallAt(c, R32(0x922B20u), 0x0055365F);  // 00553659 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055365F mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00553661 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00553665 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 00553668 mov ecx, [0x00921E04]
    W32(c.esp + 0x58u, c.edx);  // 0055366E mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 00553672 mov eax, [eax+0x08]
    Push(c, c.esi);  // 00553675 push esi
    W32(c.esp + 0x60u, c.eax);  // 00553676 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x890u);  // 0055367A mov eax, [ecx+0x890]
    c.edx = c.esp + 0x64u;  // 00553680 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00553684 push edx
    c.ecx = c.esp + 0x5Cu;  // 00553685 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00553689 push ecx
    Push(c, 0xCE00786Eu);  // 0055368A push 0xCE00786E
    Push(c, c.eax);  // 0055368F push eax
    CallAt(c, R32(0x9224C0u), 0x00553696);  // 00553690 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00553696 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00553699 lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0055369D mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x005536A6);  // 005536A1 call 0x0011D640
    Push(c, c.ecx);  // 005536A6 push ecx
    c.eax = c.esp;  // 005536A7 mov eax, esp
    W32(c.eax, c.ebx);  // 005536A9 mov [eax], ebx
    W32(c.esp + 0x30u, c.esp);  // 005536AB mov [esp+0x30], esp
    Push(c, c.ecx);  // 005536AF push ecx
    c.eax = c.esp;  // 005536B0 mov eax, esp
    W32(c.eax, c.ebx);  // 005536B2 mov [eax], ebx
    c.edx = R32(0x921E04u);  // 005536B4 mov edx, [0x00921E04]
    W32(c.esp + 0x34u, c.esp);  // 005536BA mov [esp+0x34], esp
    c.eax = 0x199A4u;  // 005536BE mov eax, 0x199A4
    Push(c, c.eax);  // 005536C3 push eax
    c.ecx = 0xCE00786Eu;  // 005536C4 mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 005536C9 push ecx
    Push(c, c.ecx);  // 005536CA push ecx
    c.ecx = R32(c.edx + 0x890u);  // 005536CB mov ecx, [edx+0x890]
    c.eax = c.esp;  // 005536D1 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005536D3 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 005536D7 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x005536DE);  // 005536D9 call 0x0011E650
    Push(c, 0x4089999Au);  // 005536DE push 0x4089999A
    CallAt(c, 0x0011E4F0, 0x005536E8);  // 005536E3 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005536E8 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005536EE add esp, 0x18
    c.edx = c.esp + 0x10u;  // 005536F1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005536F5 push edx
    c.ecx = c.ecx + 0x890u;  // 005536F6 add ecx, 0x890
    CallAt(c, 0x0011A170, 0x00553701);  // 005536FC call 0x0011A170
    c.esi = c.eax;  // 00553701 mov esi, eax
    c.eax = c.esp + 0x2Cu;  // 00553703 lea eax, [esp+0x2C]
    Push(c, 0x804480u);  // 00553707 push 0x804480
    Push(c, c.eax);  // 0055370C push eax
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 0055370D mov byte ptr [esp+0x84], 0x04
    CallAt(c, 0x0011D890, 0x0055371A);  // 00553715 call 0x0011D890
    c.ecx = c.esp + 0x30u;  // 0055371A lea ecx, [esp+0x30]
    Push(c, c.esi);  // 0055371E push esi
    Push(c, c.ecx);  // 0055371F push ecx
    c.edi = c.eax;  // 00553720 mov edi, eax
    CallAt(c, 0x0011D8B0, 0x00553727);  // 00553722 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00553727 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055372D add esp, 0x10
    Push(c, c.eax);  // 00553730 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00553731 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0055373C);  // 00553737 call 0x004641E0
    c.esi = c.eax;  // 0055373C mov esi, eax
    Push(c, c.edi);  // 0055373E push edi
    c.edx = c.esp + 0x20u;  // 0055373F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00553743 push edx
    c.ecx = c.esi;  // 00553744 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0055374B);  // 00553746 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0055374B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x1Cu);  // 0055374E mov ecx, [esp+0x1C]
    if (c.ecx == c.eax) {  // 00553754 jnz 0x00553773
        c.eax = R32(c.edi);  // 00553756 mov eax, [edi]
        c.ecx = c.esp + 0x1Cu;  // 00553758 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0055375C push ecx
        c.edx = c.esp + 0x34u;  // 0055375D lea edx, [esp+0x34]
        Push(c, c.edx);  // 00553761 push edx
        c.ecx = c.esi;  // 00553762 mov ecx, esi
        W32(c.esp + 0x24u, c.eax);  // 00553764 mov [esp+0x24], eax
        W32(c.esp + 0x28u, c.ebx);  // 00553768 mov [esp+0x28], ebx
        CallAt(c, 0x004608A0, 0x00553771);  // 0055376C call 0x004608A0
        c.ecx = R32(c.eax);  // 00553771 mov ecx, [eax]
    }
    c.eax = R32(0x921E04u);  // 00553773 mov eax, [0x00921E04]
    c.esi = R32(c.ecx + 0xCu);  // 00553778 mov esi, [ecx+0x0C]
    c.ecx = R32(c.eax + 0x890u);  // 0055377B mov ecx, [eax+0x890]
    Push(c, c.ecx);  // 00553781 push ecx
    c.edx = c.esp + 0x60u;  // 00553782 lea edx, [esp+0x60]
    Push(c, c.edx);  // 00553786 push edx
    CallAt(c, R32(0x922BA0u), 0x0055378D);  // 00553787 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0055378D mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0055378F mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00553793 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 00553796 mov ecx, [0x00921E04]
    W32(c.esp + 0x5Cu, c.edx);  // 0055379C mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 005537A0 mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 005537A3 mov [esp+0x60], eax
    c.edx = R32(c.ecx + 0x890u);  // 005537A7 mov edx, [ecx+0x890]
    Push(c, c.edx);  // 005537AD push edx
    c.eax = c.esp + 0x74u;  // 005537AE lea eax, [esp+0x74]
    Push(c, c.eax);  // 005537B2 push eax
    CallAt(c, R32(0x922B20u), 0x005537B9);  // 005537B3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005537B9 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 005537BB mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 005537BF mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 005537C2 mov ecx, [0x00921E04]
    W32(c.esp + 0x58u, c.edx);  // 005537C8 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 005537CC mov eax, [eax+0x08]
    Push(c, c.esi);  // 005537CF push esi
    W32(c.esp + 0x60u, c.eax);  // 005537D0 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x890u);  // 005537D4 mov eax, [ecx+0x890]
    c.edx = c.esp + 0x64u;  // 005537DA lea edx, [esp+0x64]
    Push(c, c.edx);  // 005537DE push edx
    c.ecx = c.esp + 0x5Cu;  // 005537DF lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 005537E3 push ecx
    Push(c, 0xCE00786Eu);  // 005537E4 push 0xCE00786E
    Push(c, c.eax);  // 005537E9 push eax
    CallAt(c, R32(0x9224C0u), 0x005537F0);  // 005537EA call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005537F0 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 005537F3 lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 005537F7 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00553800);  // 005537FB call 0x0011D640
    Push(c, c.ecx);  // 00553800 push ecx
    c.eax = c.esp;  // 00553801 mov eax, esp
    W32(c.eax, c.ebx);  // 00553803 mov [eax], ebx
    W32(c.esp + 0x20u, c.esp);  // 00553805 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00553809 push ecx
    c.eax = c.esp;  // 0055380A mov eax, esp
    W32(c.eax, c.ebx);  // 0055380C mov [eax], ebx
    c.edx = R32(0x921E04u);  // 0055380E mov edx, [0x00921E04]
    W32(c.esp + 0x24u, c.esp);  // 00553814 mov [esp+0x24], esp
    c.eax = 0x199A4u;  // 00553818 mov eax, 0x199A4
    Push(c, c.eax);  // 0055381D push eax
    c.ecx = 0xCE00786Eu;  // 0055381E mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 00553823 push ecx
    Push(c, c.ecx);  // 00553824 push ecx
    c.ecx = R32(c.edx + 0x890u);  // 00553825 mov ecx, [edx+0x890]
    c.eax = c.esp;  // 0055382B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0055382D mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00553831 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x00553838);  // 00553833 call 0x0011E650
    Push(c, c.ebp);  // 00553838 push ebp
    W32(c.esp + 0x94u, 0xFFFFFFFFu);  // 00553839 mov dword ptr [esp+0x94], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00553849);  // 00553844 call 0x002F5E10
    c.ecx = R32(c.esp + 0x8Cu);  // 00553849 mov ecx, [esp+0x8C]
    c.esp = c.esp + 0x18u;  // 00553850 add esp, 0x18
    c.edi = Pop(c);  // 00553853 pop edi
    c.esi = Pop(c);  // 00553854 pop esi
    c.ebp = Pop(c);  // 00553855 pop ebp
    W32(c.fs_base, c.ecx);  // 00553856 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0055385D pop ebx
    c.esp = c.esp + 0x70u;  // 0055385E add esp, 0x70
    return Ret(c);  // 00553861 ret
}

// BroLvl_kassrine_Wait_TriggerOn_kasserine_curiosity_killed_t (005558B9): calls Scr_Wait, BroScr_TriggerOn, the script interface's Ent_SetTargetEnt, Scr_WaitTill, BroLvl_kasserine_Ev07PlayerClimbIntoHalftrack, the script interface's GScr_Delete, Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo (2 times), the script interface's G_CreateCodNote ("event8"), Scr_WaitTill, the script interface's Ent_PlaySoundAlias, Scr_WaitTill, the script interface's Ent_PlaySoundAlias, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's Scr_QueueNotify (4 times), BroLvl_kasserine_KeyStringCall9224F4 (4 times), the script interface's G_StartCodNote, the script interface's GScr_StopSound (2 times), the script interface's GScr_Vehicle_SetSpeed, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x3DCCCCCD, 0x2250C328, 0xE2A210CF, 0x5B1AF321, 0x25635B90, 0xAAA2606B, 0xF95C2FCF, 0x41700000, 0x41400000, 0x5B5BA628); sets to 1 the byte +0x98C of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_kassrine_Wait_TriggerOn_kasserine_curiosity_killed_t(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp;  // 005558B9 lea esp, [esp]
loc_005558C0:
    Push(c, 0x3DCCCCCDu);  // 005558C0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005558CA);  // 005558C5 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 005558CA mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x988u);  // 005558D0 mov eax, [edx+0x988]
    c.ecx = 0u;  // 005558D6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005558D8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 005558DE setl cl
    c.eax = c.ecx;  // 005558E1 mov eax, ecx
    if (c.eax != 0) goto loc_005558C0;  // 005558E5 jnz 0x005558C0
    Push(c, c.ecx);  // 005558E7 push ecx
    c.eax = c.esp;  // 005558E8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005558EA mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005558EE mov [eax], esi
    CallAt(c, 0x0019B940, 0x005558F5);  // 005558F0 call 0x0019B940
    Push(c, 0x2250C328u);  // 005558F5 push 0x2250C328
    Push(c, c.esi);  // 005558FA push esi
    CallAt(c, R32(0x9225C0u), 0x00555901);  // 005558FB call [0x009225C0]
    c.esp = c.esp + 0xCu;  // 00555901 add esp, 0x0C
    c.eax = 0xE2A210CFu;  // 00555904 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00555909 push eax
    Push(c, c.ecx);  // 0055590A push ecx
    c.eax = c.esp;  // 0055590B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0055590D mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00555911 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00555918);  // 00555913 call 0x0011E570
    c.edx = R32(0x921E04u);  // 00555918 mov edx, [0x00921E04]
    W8(c.edx + 0x98Cu, uint8_t(0x1u));  // 0055591E mov byte ptr [edx+0x98C], 0x01
    CallAt(c, 0x00545720, 0x0055592A);  // 00555925 call 0x00545720
    Push(c, c.esi);  // 0055592A push esi
    CallAt(c, R32(0x922540u), 0x00555931);  // 0055592B call [0x00922540]
    c.eax = c.esp + 0x30u;  // 00555931 lea eax, [esp+0x30]
    Push(c, 0x8025C8u);  // 00555935 push 0x8025C8
    Push(c, c.eax);  // 0055593A push eax
    CallAt(c, 0x0011D890, 0x00555940);  // 0055593B call 0x0011D890
    c.eax = R32(c.eax);  // 00555940 mov eax, [eax]
    Push(c, c.eax);  // 00555942 push eax
    Push(c, 0xE2A210CFu);  // 00555943 push 0xE2A210CF
    Push(c, c.ebp);  // 00555948 push ebp
    CallAt(c, R32(0x9221C0u), 0x0055594F);  // 00555949 call [0x009221C0]
    c.ecx = c.esp + 0x44u;  // 0055594F lea ecx, [esp+0x44]
    Push(c, 0x802618u);  // 00555953 push 0x802618
    Push(c, c.ecx);  // 00555958 push ecx
    CallAt(c, 0x0011D890, 0x0055595E);  // 00555959 call 0x0011D890
    c.eax = R32(c.eax);  // 0055595E mov eax, [eax]
    c.edx = R32(c.esp + 0x44u);  // 00555960 mov edx, [esp+0x44]
    Push(c, c.eax);  // 00555964 push eax
    Push(c, 0xE2A210CFu);  // 00555965 push 0xE2A210CF
    Push(c, c.edx);  // 0055596A push edx
    CallAt(c, R32(0x9221C0u), 0x00555971);  // 0055596B call [0x009221C0]
    c.esp = c.esp + 0x34u;  // 00555971 add esp, 0x34
    Push(c, 0x83AB88u);  // 00555974 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 00555979 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555982);  // 0055597D call 0x0011EB50
    c.eax = R32(0x921E18u);  // 00555982 mov eax, [0x00921E18]
    Push(c, c.eax);  // 00555987 push eax
    c.ecx = c.esp + 0x44u;  // 00555988 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0055598C push ecx
    W32(c.esp + 0x5Cu, 0x1Cu);  // 0055598D mov dword ptr [esp+0x5C], 0x1C
    CallAt(c, R32(0x922B20u), 0x0055599B);  // 00555995 call [0x00922B20]
    c.edx = R32(c.eax);  // 0055599B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0055599D mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 005559A0 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 005559A4 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 005559A7 movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 005559AD mov [esp+0x34], ecx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 005559B1 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7E5BF0u));  // 005559B7 addss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 005559BF push 0x00
    c.eax = c.esp + 0x40u;  // 005559C1 lea eax, [esp+0x40]
    W32(c.esp + 0x3Cu, c.edx);  // 005559C5 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005559C9 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 005559CF addss xmm0, [0x0083EB3C]
    Push(c, c.eax);  // 005559D7 push eax
    c.ecx = c.esp + 0x28u;  // 005559D8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005559DC push ecx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 005559DD movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 005559E3 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005559E9 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x005559F5);  // 005559EF call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005559F5 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005559F8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005559FB lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005559FF mov esi, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555A01 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555A0A);  // 00555A05 call 0x0011D640
    Push(c, 0x83AB88u);  // 00555A0A push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 00555A0F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555A18);  // 00555A13 call 0x0011EB50
    c.edx = R32(0x921E18u);  // 00555A18 mov edx, [0x00921E18]
    Push(c, c.edx);  // 00555A1E push edx
    c.eax = c.esp + 0x44u;  // 00555A1F lea eax, [esp+0x44]
    Push(c, c.eax);  // 00555A23 push eax
    W32(c.esp + 0x5Cu, 0x1Du);  // 00555A24 mov dword ptr [esp+0x5C], 0x1D
    CallAt(c, R32(0x922B20u), 0x00555A32);  // 00555A2C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00555A32 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00555A34 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00555A37 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 00555A3A mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00555A3E movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 00555A44 mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00555A48 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 00555A4E subss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 00555A56 push 0x00
    c.ecx = c.esp + 0x40u;  // 00555A58 lea ecx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 00555A5C mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00555A60 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 00555A66 addss xmm0, [0x0083EB3C]
    Push(c, c.ecx);  // 00555A6E push ecx
    c.edx = c.esp + 0x28u;  // 00555A6F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00555A73 push edx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00555A74 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00555A7A movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00555A80 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x00555A8C);  // 00555A86 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00555A8C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00555A8F lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00555A93 mov edi, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555A95 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555A9E);  // 00555A99 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00555A9E mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x7F8u);  // 00555AA3 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00555AA9 push eax
    Push(c, c.esi);  // 00555AAA push esi
    CallAt(c, R32(0x9224FCu), 0x00555AB1);  // 00555AAB call [0x009224FC]
    c.ecx = R32(0x921E04u);  // 00555AB1 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 00555AB7 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 00555ABD push eax
    Push(c, c.edi);  // 00555ABE push edi
    CallAt(c, R32(0x9224FCu), 0x00555AC5);  // 00555ABF call [0x009224FC]
    c.esp = c.esp + 0x10u;  // 00555AC5 add esp, 0x10
    Push(c, 0x7FCF38u);  // 00555AC8 push 0x7FCF38
    c.ecx = c.esp + 0x1Cu;  // 00555ACD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555AD6);  // 00555AD1 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 00555AD6 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x54u, 0x1Eu);  // 00555ADC mov dword ptr [esp+0x54], 0x1E
    if (ua != 0) {  // 00555AE4 jz 0x00555AEB
        c.eax = c.eax + 0x6u;  // 00555AE6 add eax, 0x06
        goto loc_00555AED;  // 00555AE9 jmp 0x00555AED
    }
    c.eax = 0u;  // 00555AEB xor eax, eax
loc_00555AED:
    Push(c, 0x1u);  // 00555AED push 0x01
    Push(c, 0x0u);  // 00555AEF push 0x00
    Push(c, 0x0u);  // 00555AF1 push 0x00
    Push(c, 0x5B1AF321u);  // 00555AF3 push 0x5B1AF321
    Push(c, c.eax);  // 00555AF8 push eax
    CallAt(c, R32(0x922A30u), 0x00555AFF);  // 00555AF9 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00555AFF add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00555B02 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 00555B06 mov [esp+0x1C], eax
    W32(c.esp + 0x54u, c.ebx);  // 00555B0A mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555B13);  // 00555B0E call 0x0011D640
    c.eax = R32(0x921E04u);  // 00555B13 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00555B1A jz 0x00555B21
        c.ecx = c.eax + 0x4u;  // 00555B1C lea ecx, [eax+0x04]
        goto loc_00555B23;  // 00555B1F jmp 0x00555B23
    }
    c.ecx = 0u;  // 00555B21 xor ecx, ecx
loc_00555B23:
    c.edx = R32(c.ecx);  // 00555B23 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 00555B25 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00555B2A push eax
    Push(c, c.ecx);  // 00555B2B push ecx
    c.eax = c.esp;  // 00555B2C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555B2E mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00555B32 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00555B39);  // 00555B34 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00555B39 add esp, 0x08
    Push(c, 0x804508u);  // 00555B3C push 0x804508
    c.ecx = c.esp + 0x1Cu;  // 00555B41 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555B4A);  // 00555B45 call 0x0011EB50
    Push(c, 0x0u);  // 00555B4A push 0x00
    Push(c, 0x25635B90u);  // 00555B4C push 0x25635B90
    c.eax = c.esp + 0x20u;  // 00555B51 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00555B55 push eax
    Push(c, c.esi);  // 00555B56 push esi
    W32(c.esp + 0x64u, 0x1Fu);  // 00555B57 mov dword ptr [esp+0x64], 0x1F
    CallAt(c, R32(0x9221E8u), 0x00555B65);  // 00555B5F call [0x009221E8]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00555B65 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00555B68 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00555B6B lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00555B6F mov ebp, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555B71 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555B7A);  // 00555B75 call 0x0011D640
    c.eax = 0x25635B90u;  // 00555B7A mov eax, 0x25635B90
    Push(c, c.eax);  // 00555B7F push eax
    Push(c, c.ecx);  // 00555B80 push ecx
    c.eax = c.esp;  // 00555B81 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555B83 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00555B87 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00555B8E);  // 00555B89 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00555B8E add esp, 0x08
    Push(c, 0x8044FCu);  // 00555B91 push 0x8044FC
    c.ecx = c.esp + 0x1Cu;  // 00555B96 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555B9F);  // 00555B9A call 0x0011EB50
    Push(c, 0x0u);  // 00555B9F push 0x00
    Push(c, 0x25635B90u);  // 00555BA1 push 0x25635B90
    c.ecx = c.esp + 0x20u;  // 00555BA6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00555BAA push ecx
    Push(c, c.edi);  // 00555BAB push edi
    W32(c.esp + 0x64u, 0x20u);  // 00555BAC mov dword ptr [esp+0x64], 0x20
    CallAt(c, R32(0x9221E8u), 0x00555BBA);  // 00555BB4 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 00555BBA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00555BBD lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00555BC1 mov esi, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555BC3 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555BCC);  // 00555BC7 call 0x0011D640
    c.eax = 0x25635B90u;  // 00555BCC mov eax, 0x25635B90
    Push(c, c.eax);  // 00555BD1 push eax
    Push(c, c.ecx);  // 00555BD2 push ecx
    c.eax = c.esp;  // 00555BD3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555BD5 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00555BD9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00555BE0);  // 00555BDB call 0x0011E570
    c.edx = R32(0x921E04u);  // 00555BE0 mov edx, [0x00921E04]
    W8(c.edx + 0x944u, uint8_t(0x0u));  // 00555BE6 mov byte ptr [edx+0x944], 0x00
    c.eax = R32(0x921E04u);  // 00555BED mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00555BF2 add esp, 0x08
    if (c.eax != 0) {  // 00555BF7 jz 0x00555BFE
        c.eax = c.eax + 0x4u;  // 00555BF9 add eax, 0x04
        goto loc_00555C00;  // 00555BFC jmp 0x00555C00
    }
    c.eax = 0u;  // 00555BFE xor eax, eax
loc_00555C00:
    c.edi = R32(c.eax);  // 00555C00 mov edi, [eax]
    Push(c, 0xCu);  // 00555C02 push 0x0C
    CallAt(c, R32(0x922928u), 0x00555C0A);  // 00555C04 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555C0A add esp, 0x04
    if (c.eax != 0) {  // 00555C0F jz 0x00555C23
        W32(c.eax, 0x7F5BA0u);  // 00555C11 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53B010u);  // 00555C17 mov dword ptr [eax+0x04], 0x53B010
        W32(c.eax + 0x8u, c.edi);  // 00555C1E mov [eax+0x08], edi
        goto loc_00555C25;  // 00555C21 jmp 0x00555C25
    }
    c.eax = 0u;  // 00555C23 xor eax, eax
loc_00555C25:
    Push(c, 0x0u);  // 00555C25 push 0x00
    Push(c, c.eax);  // 00555C27 push eax
    Push(c, c.edi);  // 00555C28 push edi
    Push(c, 0x0u);  // 00555C29 push 0x00
    Push(c, 0x0u);  // 00555C2B push 0x00
    Push(c, 0x0u);  // 00555C2D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00555C35);  // 00555C2F call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00555C35 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x944u)));  // 00555C3A mov cl, byte ptr [eax+0x944]
    c.esp = c.esp + 0x18u;  // 00555C40 add esp, 0x18
    if ((c.ecx & 0xFF) != 0) goto loc_00555C60;  // 00555C45 jnz 0x00555C60
loc_00555C47:
    Push(c, 0x0u);  // 00555C47 push 0x00
    CallAt(c, 0x0011E540, 0x00555C4E);  // 00555C49 call 0x0011E540
    c.eax = R32(0x921E04u);  // 00555C4E mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x944u)));  // 00555C53 mov cl, byte ptr [eax+0x944]
    c.esp = c.esp + 0x4u;  // 00555C59 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00555C47;  // 00555C5E jz 0x00555C47
loc_00555C60:
    c.eax = R32(c.eax + 0x890u);  // 00555C60 mov eax, [eax+0x890]
    Push(c, 0xAAA2606Bu);  // 00555C66 push 0xAAA2606B
    Push(c, c.eax);  // 00555C6B push eax
    CallAt(c, R32(0x9221A4u), 0x00555C72);  // 00555C6C call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00555C72 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x848u);  // 00555C77 mov eax, [eax+0x848]
    Push(c, 0xAAA2606Bu);  // 00555C7D push 0xAAA2606B
    Push(c, c.eax);  // 00555C82 push eax
    CallAt(c, R32(0x9221A4u), 0x00555C89);  // 00555C83 call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 00555C89 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x934u);  // 00555C8F mov eax, [ecx+0x934]
    Push(c, 0xAAA2606Bu);  // 00555C95 push 0xAAA2606B
    Push(c, c.eax);  // 00555C9A push eax
    CallAt(c, R32(0x9221A4u), 0x00555CA1);  // 00555C9B call [0x009221A4]
    c.edx = R32(0x921E04u);  // 00555CA1 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00555CA7 mov eax, [edx+0x860]
    Push(c, 0xAAA2606Bu);  // 00555CAD push 0xAAA2606B
    Push(c, c.eax);  // 00555CB2 push eax
    CallAt(c, R32(0x9221A4u), 0x00555CB9);  // 00555CB3 call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 00555CB9 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 00555CBF mov edx, [ecx+0x890]
    c.esp = c.esp + 0x1Cu;  // 00555CC5 add esp, 0x1C
    c.eax = c.esp;  // 00555CC8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555CCA mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00555CCE mov [eax], edx
    CallAt(c, 0x0053AF90, 0x00555CD5);  // 00555CD0 call 0x0053AF90
    c.ecx = R32(0x921E04u);  // 00555CD5 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 00555CDB mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00555CE1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555CE3 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00555CE7 mov [eax], edx
    CallAt(c, 0x0053AF90, 0x00555CEE);  // 00555CE9 call 0x0053AF90
    c.ecx = R32(0x921E04u);  // 00555CEE mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00555CF4 mov edx, [ecx+0x934]
    c.eax = c.esp;  // 00555CFA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555CFC mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00555D00 mov [eax], edx
    CallAt(c, 0x0053AF90, 0x00555D07);  // 00555D02 call 0x0053AF90
    c.ecx = R32(0x921E04u);  // 00555D07 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 00555D0D mov edx, [ecx+0x860]
    c.eax = c.esp;  // 00555D13 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555D15 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00555D19 mov [eax], edx
    CallAt(c, 0x0053AF90, 0x00555D20);  // 00555D1B call 0x0053AF90
    c.eax = R32(c.esp + 0x20u);  // 00555D20 mov eax, [esp+0x20]
    Push(c, 0x0u);  // 00555D24 push 0x00
    Push(c, 0xF95C2FCFu);  // 00555D26 push 0xF95C2FCF
    Push(c, c.eax);  // 00555D2B push eax
    CallAt(c, R32(0x922A34u), 0x00555D32);  // 00555D2C call [0x00922A34]
    Push(c, c.ebp);  // 00555D32 push ebp
    CallAt(c, R32(0x9221ECu), 0x00555D39);  // 00555D33 call [0x009221EC]
    Push(c, c.esi);  // 00555D39 push esi
    CallAt(c, R32(0x9221ECu), 0x00555D40);  // 00555D3A call [0x009221EC]
    c.ecx = R32(0x921E04u);  // 00555D40 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x898u);  // 00555D46 mov eax, [ecx+0x898]
    Push(c, 0x41700000u);  // 00555D4C push 0x41700000
    Push(c, 0x41400000u);  // 00555D51 push 0x41400000
    Push(c, c.eax);  // 00555D56 push eax
    CallAt(c, R32(0x922890u), 0x00555D5D);  // 00555D57 call [0x00922890]
    c.edx = R32(0x921E04u);  // 00555D5D mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x898u);  // 00555D63 mov esi, [edx+0x898]
    Push(c, 0xCu);  // 00555D69 push 0x0C
    CallAt(c, R32(0x922928u), 0x00555D71);  // 00555D6B call [0x00922928]
    c.esp = c.esp + 0x28u;  // 00555D71 add esp, 0x28
    if (c.eax != 0) {  // 00555D76 jz 0x00555D8A
        W32(c.eax, 0x7F5BA0u);  // 00555D78 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531360u);  // 00555D7E mov dword ptr [eax+0x04], 0x531360
        W32(c.eax + 0x8u, c.esi);  // 00555D85 mov [eax+0x08], esi
        goto loc_00555D8C;  // 00555D88 jmp 0x00555D8C
    }
    c.eax = 0u;  // 00555D8A xor eax, eax
loc_00555D8C:
    Push(c, 0x0u);  // 00555D8C push 0x00
    Push(c, c.eax);  // 00555D8E push eax
    Push(c, c.esi);  // 00555D8F push esi
    Push(c, 0x0u);  // 00555D90 push 0x00
    Push(c, 0x0u);  // 00555D92 push 0x00
    Push(c, 0x0u);  // 00555D94 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00555D9C);  // 00555D96 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00555D9C add esp, 0x18
    c.eax = 0x447332CDu;  // 00555D9F mov eax, 0x447332CD
    Push(c, c.eax);  // 00555DA4 push eax
    Push(c, c.ecx);  // 00555DA5 push ecx
    c.ecx = R32(0x921E04u);  // 00555DA6 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 00555DAC mov edx, [ecx+0x890]
    c.eax = c.esp;  // 00555DB2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555DB4 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00555DB8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00555DBF);  // 00555DBA call 0x0011E570
    c.eax = R32(0x921E04u);  // 00555DBF mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00555DC4 add esp, 0x08
    if (c.eax != 0) {  // 00555DC9 jz 0x00555DD0
        c.eax = c.eax + 0x4u;  // 00555DCB add eax, 0x04
        goto loc_00555DD2;  // 00555DCE jmp 0x00555DD2
    }
    c.eax = 0u;  // 00555DD0 xor eax, eax
loc_00555DD2:
    c.eax = R32(c.eax);  // 00555DD2 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00555DD4 push 0x5B5BA628
    Push(c, c.eax);  // 00555DD9 push eax
    CallAt(c, R32(0x9221A4u), 0x00555DE0);  // 00555DDA call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00555DE0 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00555DE5 add esp, 0x08
    if (c.eax != 0) {  // 00555DEA jz 0x00555DF1
        c.eax = c.eax + 0x4u;  // 00555DEC add eax, 0x04
        goto loc_00555DF3;  // 00555DEF jmp 0x00555DF3
    }
    c.eax = 0u;  // 00555DF1 xor eax, eax
loc_00555DF3:
    LoadSS(c, 0, R32(0x83EB20u));  // 00555DF3 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00555DFB mov esi, [eax]
    Push(c, 0x14u);  // 00555DFD push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00555DFF movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x00555E0B);  // 00555E05 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555E0B add esp, 0x04
    if (c.eax != 0) {  // 00555E10 jz 0x00555E2F
        c.ecx = R32(c.esp + 0x1Cu);  // 00555E12 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4BE4u);  // 00555E16 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00555E1C mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00555E23 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00555E26 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00555E29 mov byte ptr [eax+0x10], 0x00
        goto loc_00555E31;  // 00555E2D jmp 0x00555E31
    }
    c.eax = 0u;  // 00555E2F xor eax, eax
loc_00555E31:
    Push(c, 0x0u);  // 00555E31 push 0x00
    Push(c, c.eax);  // 00555E33 push eax
    Push(c, c.esi);  // 00555E34 push esi
    Push(c, 0x0u);  // 00555E35 push 0x00
    Push(c, 0x0u);  // 00555E37 push 0x00
    Push(c, 0x0u);  // 00555E39 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00555E41);  // 00555E3B call [0x0092216C]
    c.ecx = R32(c.esp + 0x64u);  // 00555E41 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 00555E45 add esp, 0x18
    c.edi = Pop(c);  // 00555E48 pop edi
    c.esi = Pop(c);  // 00555E49 pop esi
    c.ebp = Pop(c);  // 00555E4A pop ebp
    W32(c.fs_base, c.ecx);  // 00555E4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00555E52 pop ebx
    c.esp = c.esp + 0x48u;  // 00555E53 add esp, 0x48
    return Ret(c);  // 00555E56 ret
}

// BroLvl_kassrine_DynArray_Resize_IsSentient_targetname (0055A5A7): calls DynArray_Resize (2 times), the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "ev05_end_mg_buddies_gotonode0"), DynArray_Resize, Scr_StartThread_ent_ent_ent_KASSRINE, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroScr_DeleteFriendlyChainTrigger, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Checkpoint_SetValue (2 times), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kassrine_Wait_QueueNotify, DynArray_Resize (2 times), the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xD4843191, 0xD4853191); threads of BroLvl_kasserine_GoToNodeUntilNear, BroLvl_kasserine_Event2Dialogue, BroLvl_kasserine_MimiCharge; in an SEH frame, its script strings released
void BroLvl_kassrine_DynArray_Resize_IsSentient_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0055A5A7 lea esp, [esp]
    c.edi = c.edi;  // 0055A5AE mov edi, edi
loc_0055A5B0:
    c.ebp = R32(0x921E04u);  // 0055A5B0 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0055A5B6 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0055A5BC add ebp, 0x884
    if (c.esi >= c.eax) {  // 0055A5C4 jb 0x0055A5D5
        c.edx = c.esi + 0x4u;  // 0055A5C6 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0055A5C9 push edx
        c.eax = c.esi + 0x1u;  // 0055A5CA lea eax, [esi+0x01]
        Push(c, c.eax);  // 0055A5CD push eax
        c.ecx = c.ebp;  // 0055A5CE mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0055A5D5);  // 0055A5D0 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0055A5D5 mov eax, [ebp]
    c.edi = c.esi * 4;  // 0055A5D8 lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 0055A5DF mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0055A5E2 add eax, edi
    Push(c, c.ecx);  // 0055A5E4 push ecx
    CallAt(c, R32(0x922214u), 0x0055A5EB);  // 0055A5E5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0055A5EB add esp, 0x04
    if (c.eax == 0) goto loc_0055A732;  // 0055A5F0 jz 0x0055A732
    c.ebp = R32(0x921E04u);  // 0055A5F6 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0055A5FC mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0055A602 add ebp, 0x884
    if (c.esi >= c.eax) {  // 0055A60A jb 0x0055A61B
        c.edx = c.esi + 0x4u;  // 0055A60C lea edx, [esi+0x04]
        Push(c, c.edx);  // 0055A60F push edx
        c.eax = c.esi + 0x1u;  // 0055A610 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0055A613 push eax
        c.ecx = c.ebp;  // 0055A614 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0055A61B);  // 0055A616 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0055A61B mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0055A61E add eax, edi
    c.eax = R32(c.eax);  // 0055A620 mov eax, [eax]
    Push(c, c.eax);  // 0055A622 push eax
    CallAt(c, R32(0x922220u), 0x0055A629);  // 0055A623 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0055A629 add esp, 0x04
    if (c.eax == 0) goto loc_0055A732;  // 0055A62E jz 0x0055A732
    c.ebp = R32(0x921E04u);  // 0055A634 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0055A63A mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0055A640 add ebp, 0x884
    if (c.esi >= c.eax) {  // 0055A648 jb 0x0055A659
        c.ecx = c.esi + 0x4u;  // 0055A64A lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0055A64D push ecx
        c.edx = c.esi + 0x1u;  // 0055A64E lea edx, [esi+0x01]
        Push(c, c.edx);  // 0055A651 push edx
        c.ecx = c.ebp;  // 0055A652 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0055A659);  // 0055A654 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0055A659 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0055A65C add eax, edi
    c.eax = R32(c.eax);  // 0055A65E mov eax, [eax]
    Push(c, c.eax);  // 0055A660 push eax
    CallAt(c, R32(0x922210u), 0x0055A667);  // 0055A661 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0055A667 add esp, 0x04
    if (c.eax == 0) goto loc_0055A732;  // 0055A66C jz 0x0055A732
    Push(c, 0x82DDA8u);  // 0055A672 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0055A677 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0055A680);  // 0055A67B call 0x0011EB50
    Push(c, c.esi);  // 0055A680 push esi
    c.eax = c.esp + 0x30u;  // 0055A681 lea eax, [esp+0x30]
    Push(c, 0x8028A4u);  // 0055A685 push 0x8028A4
    Push(c, c.eax);  // 0055A68A push eax
    W32(c.esp + 0x48u, 0x2Du);  // 0055A68B mov dword ptr [esp+0x48], 0x2D
    CallAt(c, 0x0011A7D0, 0x0055A698);  // 0055A693 call 0x0011A7D0
    Push(c, c.ebx);  // 0055A698 push ebx
    Push(c, c.ebx);  // 0055A699 push ebx
    c.ecx = c.esp + 0x38u;  // 0055A69A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0055A69E push ecx
    Push(c, c.eax);  // 0055A69F push eax
    W8(c.esp + 0x58u, uint8_t(0x2Eu));  // 0055A6A0 mov byte ptr [esp+0x58], 0x2E
    W32(c.esp + 0x4Cu, 0x400u);  // 0055A6A5 mov dword ptr [esp+0x4C], 0x400
    CallAt(c, R32(0x9221CCu), 0x0055A6B3);  // 0055A6AD call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 0055A6B3 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x28u, c.eax);  // 0055A6B9 mov [esp+0x28], eax
    if (ua == ub) {  // 0055A6BD jnz 0x0055A6C3
        W32(c.esp + 0x28u, c.ebx);  // 0055A6BF mov [esp+0x28], ebx
    }
    c.ebp = R32(0x921E04u);  // 0055A6C3 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0055A6C9 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0055A6CF add ebp, 0x884
    if (c.esi >= c.eax) {  // 0055A6D7 jb 0x0055A6E8
        c.edx = c.esi + 0x4u;  // 0055A6D9 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0055A6DC push edx
        c.eax = c.esi + 0x1u;  // 0055A6DD lea eax, [esi+0x01]
        Push(c, c.eax);  // 0055A6E0 push eax
        c.ecx = c.ebp;  // 0055A6E1 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0055A6E8);  // 0055A6E3 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0055A6E8 mov eax, [ebp]
    c.ecx = c.esp + 0x30u;  // 0055A6EB lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0055A6EF push ecx
    c.edx = c.esp + 0x2Cu;  // 0055A6F0 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0055A6F4 push edx
    Push(c, c.ecx);  // 0055A6F5 push ecx
    c.ecx = c.esp;  // 0055A6F6 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0055A6F8 mov [esp+0x2C], esp
    Push(c, 0x531B70u);  // 0055A6FC push 0x531B70
    Push(c, c.ebx);  // 0055A701 push ebx
    Push(c, c.ebx);  // 0055A702 push ebx
    c.eax = c.eax + c.edi;  // 0055A703 add eax, edi
    c.eax = R32(c.eax);  // 0055A705 mov eax, [eax]
    Push(c, c.ebx);  // 0055A707 push ebx
    Push(c, c.ebx);  // 0055A708 push ebx
    W32(c.ecx, c.eax);  // 0055A709 mov [ecx], eax
    CallAt(c, 0x005652E0, 0x0055A710);  // 0055A70B call 0x005652E0
    c.esp = c.esp + 0x20u;  // 0055A710 add esp, 0x20
    c.ecx = c.esp + 0x2Cu;  // 0055A713 lea ecx, [esp+0x2C]
    W8(c.esp + 0x3Cu, uint8_t(0x2Du));  // 0055A717 mov byte ptr [esp+0x3C], 0x2D
    CallAt(c, 0x0011D640, 0x0055A721);  // 0055A71C call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0055A721 lea ecx, [esp+0x24]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0055A725 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055A732);  // 0055A72D call 0x0011D640
loc_0055A732:
    c.esi = c.esi + 1u;  // 0055A732 inc esi
    if (int32_t(c.esi) < int32_t(0x2u)) goto loc_0055A5B0;  // 0055A736 jl 0x0055A5B0
    Push(c, c.ecx);  // 0055A73C push ecx
    c.ecx = c.esp;  // 0055A73D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055A73F mov [esp+0x34], esp
    Push(c, 0x804714u);  // 0055A743 push 0x804714
    CallAt(c, 0x0011EB50, 0x0055A74D);  // 0055A748 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 0055A74D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0055A751 push ecx
    CallAt(c, 0x001AA3B0, 0x0055A757);  // 0055A752 call 0x001AA3B0
    c.edx = R32(c.eax);  // 0055A757 mov edx, [eax]
    c.ecx = R32(0x921E04u);  // 0055A759 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x18u;  // 0055A75F lea eax, [esp+0x18]
    W32(c.esp + 0x18u, c.edx);  // 0055A763 mov [esp+0x18], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 0055A767 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 0055A76D push eax
    Push(c, c.edx);  // 0055A76E push edx
    CallAt(c, R32(0x922618u), 0x0055A775);  // 0055A76F call [0x00922618]
    c.esp = c.esp + 0xCu;  // 0055A775 add esp, 0x0C
    c.ecx = c.esp;  // 0055A778 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055A77A mov [esp+0x34], esp
    Push(c, 0x8047B4u);  // 0055A77E push 0x8047B4
    CallAt(c, 0x0011EB50, 0x0055A788);  // 0055A783 call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x0055A78D);  // 0055A788 call 0x001A7D10
    c.eax = R32(0x921E04u);  // 0055A78D mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055A792 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A797 jz 0x0055A79E
        c.ecx = c.eax + 0x4u;  // 0055A799 lea ecx, [eax+0x04]
        goto loc_0055A7A0;  // 0055A79C jmp 0x0055A7A0
    }
    c.ecx = 0u;  // 0055A79E xor ecx, ecx
loc_0055A7A0:
    LoadSS(c, 0, R32(0x83EAF4u));  // 0055A7A0 movss xmm0, dword ptr [0x0083EAF4]
    c.esi = R32(c.ecx);  // 0055A7A8 mov esi, [ecx]
    Push(c, 0x18u);  // 0055A7AA push 0x18
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0055A7AC movss [esp+0x34], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055A7B2 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055A7BE);  // 0055A7B8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A7BE add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A7C3 jz 0x0055A7EA
        c.edx = R32(c.esp + 0x30u);  // 0055A7C5 mov edx, [esp+0x30]
        W32(c.eax, 0x8023D4u);  // 0055A7C9 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055A7CF mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055A7D6 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0055A7D9 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0055A7DB mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x6u);  // 0055A7DE mov dword ptr [eax+0x10], 0x06
        W32(c.eax + 0x14u, c.edx);  // 0055A7E5 mov [eax+0x14], edx
        goto loc_0055A7EC;  // 0055A7E8 jmp 0x0055A7EC
    }
    c.eax = 0u;  // 0055A7EA xor eax, eax
loc_0055A7EC:
    Push(c, c.ebx);  // 0055A7EC push ebx
    Push(c, c.eax);  // 0055A7ED push eax
    Push(c, c.esi);  // 0055A7EE push esi
    Push(c, c.ebx);  // 0055A7EF push ebx
    Push(c, c.ebx);  // 0055A7F0 push ebx
    Push(c, c.ebx);  // 0055A7F1 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A7F8);  // 0055A7F2 call [0x0092216C]
    Push(c, c.ebx);  // 0055A7F8 push ebx
    Push(c, 0xD4843191u);  // 0055A7F9 push 0xD4843191
    CallAt(c, R32(0x922338u), 0x0055A804);  // 0055A7FE call [0x00922338]
    Push(c, c.ebx);  // 0055A804 push ebx
    Push(c, 0xD4853191u);  // 0055A805 push 0xD4853191
    CallAt(c, R32(0x922338u), 0x0055A810);  // 0055A80A call [0x00922338]
    c.esi = R32(0x921E04u);  // 0055A810 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x8B8u);  // 0055A816 mov eax, [esi+0x8B8]
    c.esi = c.esi + 0x8B0u;  // 0055A81C add esi, 0x8B0
    c.esp = c.esp + 0x28u;  // 0055A822 add esp, 0x28
    if (c.eax <= c.ebx) {  // 0055A827 jnbe 0x0055A834
        Push(c, 0x4u);  // 0055A829 push 0x04
        Push(c, 0x1u);  // 0055A82B push 0x01
        c.ecx = c.esi;  // 0055A82D mov ecx, esi
        CallAt(c, 0x00015A90, 0x0055A834);  // 0055A82F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0055A834 mov esi, [esi]
    c.esi = R32(c.esi);  // 0055A836 mov esi, [esi]
    Push(c, 0x10u);  // 0055A838 push 0x10
    CallAt(c, R32(0x922928u), 0x0055A840);  // 0055A83A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A840 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.edi = 0x5391E0u;  // 0055A845 mov edi, 0x5391E0
    if (ua != ub) {  // 0055A84A jz 0x0055A85D
        W32(c.eax, 0x7F4A1Cu);  // 0055A84C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0055A852 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0055A855 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0055A858 mov [eax+0x0C], ebx
        goto loc_0055A85F;  // 0055A85B jmp 0x0055A85F
    }
    c.eax = 0u;  // 0055A85D xor eax, eax
loc_0055A85F:
    Push(c, c.ebx);  // 0055A85F push ebx
    Push(c, c.eax);  // 0055A860 push eax
    Push(c, c.esi);  // 0055A861 push esi
    Push(c, c.ebx);  // 0055A862 push ebx
    Push(c, c.ebx);  // 0055A863 push ebx
    Push(c, c.ebx);  // 0055A864 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A86B);  // 0055A865 call [0x0092216C]
    c.esi = R32(0x921E04u);  // 0055A86B mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x8B8u);  // 0055A871 mov eax, [esi+0x8B8]
    c.esi = c.esi + 0x8B0u;  // 0055A877 add esi, 0x8B0
    c.ebp = 0x1u;  // 0055A87D mov ebp, 0x01
    c.esp = c.esp + 0x18u;  // 0055A882 add esp, 0x18
    if (c.eax <= c.ebp) {  // 0055A887 jnbe 0x0055A894
        Push(c, 0x5u);  // 0055A889 push 0x05
        Push(c, 0x2u);  // 0055A88B push 0x02
        c.ecx = c.esi;  // 0055A88D mov ecx, esi
        CallAt(c, 0x00015A90, 0x0055A894);  // 0055A88F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0055A894 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 0055A896 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0055A899 add eax, 0x04
    Push(c, 0x10u);  // 0055A89C push 0x10
    CallAt(c, R32(0x922928u), 0x0055A8A4);  // 0055A89E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A8A4 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A8A9 jz 0x0055A8BC
        W32(c.eax, 0x7F4A1Cu);  // 0055A8AB mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0055A8B1 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0055A8B4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0055A8B7 mov [eax+0x0C], ebp
        goto loc_0055A8BE;  // 0055A8BA jmp 0x0055A8BE
    }
    c.eax = 0u;  // 0055A8BC xor eax, eax
loc_0055A8BE:
    Push(c, c.ebx);  // 0055A8BE push ebx
    Push(c, c.eax);  // 0055A8BF push eax
    Push(c, c.esi);  // 0055A8C0 push esi
    Push(c, c.ebx);  // 0055A8C1 push ebx
    Push(c, c.ebx);  // 0055A8C2 push ebx
    Push(c, c.ebx);  // 0055A8C3 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A8CA);  // 0055A8C4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055A8CA add esp, 0x18
    CallAt(c, 0x005424E0, 0x0055A8D2);  // 0055A8CD call 0x005424E0
    c.ebp = 0u;  // 0055A8D2 xor ebp, ebp
    c.esi = 0x1u;  // 0055A8D4 mov esi, 0x01
    W32(c.esp + 0x28u, 0x2u);  // 0055A8D9 mov dword ptr [esp+0x28], 0x02
loc_0055A8E1:
    c.edi = R32(0x921E04u);  // 0055A8E1 mov edi, [0x00921E04]
    c.ecx = R32(c.edi + 0x88Cu);  // 0055A8E7 mov ecx, [edi+0x88C]
    c.edi = c.edi + 0x884u;  // 0055A8ED add edi, 0x884
    c.eax = c.esi - 0x1u;  // 0055A8F3 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0055A8F8 jb 0x0055A906
        c.eax = c.esi + 0x3u;  // 0055A8FA lea eax, [esi+0x03]
        Push(c, c.eax);  // 0055A8FD push eax
        Push(c, c.esi);  // 0055A8FE push esi
        c.ecx = c.edi;  // 0055A8FF mov ecx, edi
        CallAt(c, 0x00015A90, 0x0055A906);  // 0055A901 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0055A906 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 0055A908 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0055A90B add eax, ebp
    Push(c, c.ecx);  // 0055A90D push ecx
    CallAt(c, R32(0x922214u), 0x0055A914);  // 0055A90E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0055A914 add esp, 0x04
    if (c.eax == 0) goto loc_0055A9F9;  // 0055A919 jz 0x0055A9F9
    c.edi = R32(0x921E04u);  // 0055A91F mov edi, [0x00921E04]
    c.ecx = R32(c.edi + 0x88Cu);  // 0055A925 mov ecx, [edi+0x88C]
    c.edi = c.edi + 0x884u;  // 0055A92B add edi, 0x884
    c.eax = c.esi - 0x1u;  // 0055A931 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0055A936 jb 0x0055A944
        c.edx = c.esi + 0x3u;  // 0055A938 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0055A93B push edx
        Push(c, c.esi);  // 0055A93C push esi
        c.ecx = c.edi;  // 0055A93D mov ecx, edi
        CallAt(c, 0x00015A90, 0x0055A944);  // 0055A93F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0055A944 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 0055A946 add eax, ebp
    c.eax = R32(c.eax);  // 0055A948 mov eax, [eax]
    Push(c, c.eax);  // 0055A94A push eax
    CallAt(c, R32(0x922220u), 0x0055A951);  // 0055A94B call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0055A951 add esp, 0x04
    if (c.eax == 0) goto loc_0055A9F9;  // 0055A956 jz 0x0055A9F9
    c.edi = R32(0x921E04u);  // 0055A95C mov edi, [0x00921E04]
    c.ecx = R32(c.edi + 0x88Cu);  // 0055A962 mov ecx, [edi+0x88C]
    c.edi = c.edi + 0x884u;  // 0055A968 add edi, 0x884
    c.eax = c.esi - 0x1u;  // 0055A96E lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0055A973 jb 0x0055A981
        c.eax = c.esi + 0x3u;  // 0055A975 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0055A978 push eax
        Push(c, c.esi);  // 0055A979 push esi
        c.ecx = c.edi;  // 0055A97A mov ecx, edi
        CallAt(c, 0x00015A90, 0x0055A981);  // 0055A97C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0055A981 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 0055A983 add eax, ebp
    c.eax = R32(c.eax);  // 0055A985 mov eax, [eax]
    Push(c, c.eax);  // 0055A987 push eax
    CallAt(c, R32(0x922210u), 0x0055A98E);  // 0055A988 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0055A98E add esp, 0x04
    if (c.eax == 0) goto loc_0055A9F9;  // 0055A993 jz 0x0055A9F9
    c.edi = R32(0x921E04u);  // 0055A995 mov edi, [0x00921E04]
    c.ecx = R32(c.edi + 0x88Cu);  // 0055A99B mov ecx, [edi+0x88C]
    c.edi = c.edi + 0x884u;  // 0055A9A1 add edi, 0x884
    c.eax = c.esi - 0x1u;  // 0055A9A7 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0055A9AC jb 0x0055A9BA
        c.ecx = c.esi + 0x3u;  // 0055A9AE lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0055A9B1 push ecx
        Push(c, c.esi);  // 0055A9B2 push esi
        c.ecx = c.edi;  // 0055A9B3 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0055A9BA);  // 0055A9B5 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0055A9BA mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 0055A9BC mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0055A9BF add eax, ebp
    Push(c, 0x10u);  // 0055A9C1 push 0x10
    CallAt(c, R32(0x922928u), 0x0055A9C9);  // 0055A9C3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A9C9 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A9CE jz 0x0055A9E8
        W32(c.eax, 0x7F4A1Cu);  // 0055A9D0 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5357F0u);  // 0055A9D6 mov dword ptr [eax+0x04], 0x5357F0
        c.ecx = c.esi - 0x1u;  // 0055A9DD lea ecx, [esi-0x01]
        W32(c.eax + 0x8u, c.edi);  // 0055A9E0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0055A9E3 mov [eax+0x0C], ecx
        goto loc_0055A9EA;  // 0055A9E6 jmp 0x0055A9EA
    }
    c.eax = 0u;  // 0055A9E8 xor eax, eax
loc_0055A9EA:
    Push(c, c.ebx);  // 0055A9EA push ebx
    Push(c, c.eax);  // 0055A9EB push eax
    Push(c, c.edi);  // 0055A9EC push edi
    Push(c, c.ebx);  // 0055A9ED push ebx
    Push(c, c.ebx);  // 0055A9EE push ebx
    Push(c, c.ebx);  // 0055A9EF push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A9F6);  // 0055A9F0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055A9F6 add esp, 0x18
loc_0055A9F9:
    c.eax = R32(c.esp + 0x28u);  // 0055A9F9 mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 0055A9FD inc esi
    c.ebp = c.ebp + 0x4u;  // 0055A9FE add ebp, 0x04
    c.eax = c.eax - 1u;  // 0055AA01 dec eax
    ua = c.eax;
    W32(c.esp + 0x28u, c.eax);  // 0055AA02 mov [esp+0x28], eax
    if (ua != 0) goto loc_0055A8E1;  // 0055AA06 jnz 0x0055A8E1
    c.eax = R32(0x921E04u);  // 0055AA0C mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0055AA13 jz 0x0055AA1A
        c.eax = c.eax + 0x4u;  // 0055AA15 add eax, 0x04
        goto loc_0055AA1C;  // 0055AA18 jmp 0x0055AA1C
    }
    c.eax = 0u;  // 0055AA1A xor eax, eax
loc_0055AA1C:
    c.esi = R32(c.eax);  // 0055AA1C mov esi, [eax]
    Push(c, 0xCu);  // 0055AA1E push 0x0C
    CallAt(c, R32(0x922928u), 0x0055AA26);  // 0055AA20 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055AA26 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055AA2B jz 0x0055AA3F
        W32(c.eax, 0x7F5BA0u);  // 0055AA2D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x558E60u);  // 0055AA33 mov dword ptr [eax+0x04], 0x558E60
        W32(c.eax + 0x8u, c.esi);  // 0055AA3A mov [eax+0x08], esi
        goto loc_0055AA41;  // 0055AA3D jmp 0x0055AA41
    }
    c.eax = 0u;  // 0055AA3F xor eax, eax
loc_0055AA41:
    Push(c, c.ebx);  // 0055AA41 push ebx
    Push(c, c.eax);  // 0055AA42 push eax
    Push(c, c.esi);  // 0055AA43 push esi
    Push(c, c.ebx);  // 0055AA44 push ebx
    Push(c, c.ebx);  // 0055AA45 push ebx
    Push(c, c.ebx);  // 0055AA46 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055AA4D);  // 0055AA47 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 0055AA4D mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 0055AA51 add esp, 0x18
    c.edi = Pop(c);  // 0055AA54 pop edi
    c.esi = Pop(c);  // 0055AA55 pop esi
    c.ebp = Pop(c);  // 0055AA56 pop ebp
    W32(c.fs_base, c.ecx);  // 0055AA57 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0055AA5E pop ebx
    c.esp = c.esp + 0x30u;  // 0055AA5F add esp, 0x30
    return Ret(c);  // 0055AA62 ret
}

// LevelScript_kasserine_InternalMain (00564800): calls the script interface's GameApi_SetFloat897954, the script interface's GameApi_SetFloat897958, the script interface's GameApi_SetFloat89795C, the script interface's GameApi_SetGlobal897960, ScrCall_GScr_GetCvar ("artist"), the script interface's GScr_GetCvarInt ("spl_files"), Scr_Wait, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("ev02_drone_path0_house1"), DynArray_ReserveString_PROLOGUE ("ev02_drone_path1_house1"), a tail jump to 0x5643D1 ("ev02_drone_path0_house2"), DynArray_ReserveString_PROLOGUE, a tail jump to 0x5643EB ("ev02_drone_path1_house2"), DynArray_AssignString_KASSPASS ("kasserine"), Array_ReleaseStrings, ScrCall_SendGameMessageBoldCStr_KASSPASS ("^3Spl files generated. Please restart and set spl_files to 0."), ScrStringVector_Free_PROLOGUE, the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, Bro__load_gmi__main, BroScr_Nop, BroLvl_kasserine_SetupM3A1Driver, a tail jump to 0x5644A4, the script interface's ScrIface_Alloc, a tail jump to 0x5644C9, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("player"), a tail jump to 0x564605, the script interface's ScrIface_Alloc, a tail jump to 0x56462A, the script interface's Scr_CreateThread, a tail jump to 0x564649, the script interface's ScrIface_Alloc, a tail jump to 0x56466E, the script interface's Scr_CreateThread, ScrCall_GScr_GetCvar ("checkpoint_test"), a tail jump to 0x5646EE, BroLvl_kasserine_CheckpointHash, BroLvl_kasserine_SkiptoNumber, a tail jump to 0x564724, Scr_StartThreadFunctor1, a tail jump to 0x564799, BroLvl_kasserine_Event2BuddiesGoto, BroLvl_kasserine_ObjectivesDone, a tail jump to 0x564768, the script interface's ScrIface_Alloc, a tail jump to 0x56478D, the script interface's Scr_CreateThread, a tail jump to 0x5647AC, the script interface's ScrIface_Alloc, a tail jump to 0x5647D1, the script interface's Scr_CreateThread, a tail jump to LevelScript_kasserine_InternalMain; sets to 1 the bytes +0x40, +0x930, +0x8DC, +0x922, +0x260 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_FriendlyChainTriggers; in an SEH frame, its script strings released
void LevelScript_kasserine_InternalMain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00564800;
loc_00564290:
    Push(c, 0xFFFFFFFFu);  // 00564290 push 0xFFFFFFFF
    Push(c, 0x34BEAFu);  // 00564292 push 0x34BEAF
    c.eax = R32(c.fs_base);  // 00564297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056429D push eax
    W32(c.fs_base, c.esp);  // 0056429E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005642A5 sub esp, 0x18
    Push(c, c.ebx);  // 005642A8 push ebx
    Push(c, c.esi);  // 005642A9 push esi
    Push(c, c.edi);  // 005642AA push edi
    Push(c, 0x3F4CCCCDu);  // 005642AB push 0x3F4CCCCD
    CallAt(c, R32(0x922A14u), 0x005642B6);  // 005642B0 call [0x00922A14]
    Push(c, 0x3F800000u);  // 005642B6 push 0x3F800000
    CallAt(c, R32(0x922A18u), 0x005642C1);  // 005642BB call [0x00922A18]
    Push(c, 0x3F933333u);  // 005642C1 push 0x3F933333
    CallAt(c, R32(0x922A1Cu), 0x005642CC);  // 005642C6 call [0x00922A1C]
    Push(c, 0x6u);  // 005642CC push 0x06
    CallAt(c, R32(0x922A20u), 0x005642D4);  // 005642CE call [0x00922A20]
    c.eax = c.esp + 0x20u;  // 005642D4 lea eax, [esp+0x20]
    Push(c, 0x7F4CC4u);  // 005642D8 push 0x7F4CC4
    Push(c, c.eax);  // 005642DD push eax
    CallAt(c, 0x0011A6B0, 0x005642E3);  // 005642DE call 0x0011A6B0
    Push(c, 0x1u);  // 005642E3 push 0x01
    c.ebx = 0u;  // 005642E5 xor ebx, ebx
    Push(c, c.eax);  // 005642E7 push eax
    W32(c.esp + 0x4Cu, c.ebx);  // 005642E8 mov [esp+0x4C], ebx
    CallAt(c, 0x00119A20, 0x005642F1);  // 005642EC call 0x00119A20
    c.edi = c.edi | 0xFFFFFFFFu;  // 005642F1 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 005642F4 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 005642F7 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 005642FB mov byte ptr [esp+0x0F], al
    W32(c.esp + 0x2Cu, c.edi);  // 005642FF mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00564308);  // 00564303 call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) != (c.ebx & 0xFF)) goto loc_005647E0;  // 0056430C jnz 0x005647E0
    Push(c, 0x8053F4u);  // 00564312 push 0x8053F4
    CallAt(c, R32(0x9222DCu), 0x0056431D);  // 00564317 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 0056431D add esp, 0x04
    if (c.eax != 0x1u) goto loc_0056445D;  // 00564323 jnz 0x0056445D
    Push(c, 0x3F800000u);  // 00564329 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00564333);  // 0056432E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00564333 add esp, 0x04
    W32(c.esp + 0x18u, c.ebx);  // 00564336 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0056433A mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0056433E mov [esp+0x20], ebx
    Push(c, 0x4u);  // 00564342 push 0x04
    Push(c, 0x1u);  // 00564344 push 0x01
    c.ecx = c.esp + 0x20u;  // 00564346 lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, 0x1u);  // 0056434A mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0045C2E0, 0x00564357);  // 00564352 call 0x0045C2E0
    c.esi = R32(c.esp + 0x18u);  // 00564357 mov esi, [esp+0x18]
    Push(c, 0x805148u);  // 0056435B push 0x805148
    c.ecx = c.esi;  // 00564360 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x00564367);  // 00564362 call 0x0011DD20
    if (R32(c.esp + 0x20u) <= 0x1u) {  // 0056436C jnbe 0x0056437F
        Push(c, 0x5u);  // 0056436E push 0x05
        Push(c, 0x2u);  // 00564370 push 0x02
        c.ecx = c.esp + 0x20u;  // 00564372 lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x0056437B);  // 00564376 call 0x0045C2E0
        c.esi = R32(c.esp + 0x18u);  // 0056437B mov esi, [esp+0x18]
    }
    c.ecx = c.esi + 0x4u;  // 0056437F lea ecx, [esi+0x04]
    Push(c, 0x805130u);  // 00564382 push 0x805130
    CallAt(c, 0x0011DD20, 0x0056438C);  // 00564387 call 0x0011DD20
    if (R32(c.esp + 0x20u) <= 0x2u) {  // 00564391 jnbe 0x005643A4
        Push(c, 0x6u);  // 00564393 push 0x06
        Push(c, 0x3u);  // 00564395 push 0x03
        c.ecx = c.esp + 0x20u;  // 00564397 lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x005643A0);  // 0056439B call 0x0045C2E0
        c.esi = R32(c.esp + 0x18u);  // 005643A0 mov esi, [esp+0x18]
    }
    c.ecx = c.esi + 0x8u;  // 005643A4 lea ecx, [esi+0x08]
    Push(c, 0x805094u);  // 005643A7 push 0x805094
    CallAt(c, 0x0011DD20, 0x005643B1);  // 005643AC call 0x0011DD20
    if (R32(c.esp + 0x20u) > 0x3u) {  // 005643B6 jbe 0x005643BD
        c.ecx = c.esi + 0xCu;  // 005643B8 lea ecx, [esi+0x0C]
        goto loc_005643D1;  // 005643BB jmp 0x005643D1
    }
    Push(c, 0x7u);  // 005643BD push 0x07
    Push(c, 0x4u);  // 005643BF push 0x04
    c.ecx = c.esp + 0x20u;  // 005643C1 lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x005643CA);  // 005643C5 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 005643CA mov ecx, [esp+0x18]
    c.ecx = c.ecx + 0xCu;  // 005643CE add ecx, 0x0C
loc_005643D1:
    Push(c, 0x80507Cu);  // 005643D1 push 0x80507C
    CallAt(c, 0x0011DD20, 0x005643DB);  // 005643D6 call 0x0011DD20
    c.eax = R32(0x921E04u);  // 005643DB mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 005643E2 jz 0x005643E9
        c.esi = c.eax + 0x4u;  // 005643E4 lea esi, [eax+0x04]
        goto loc_005643EB;  // 005643E7 jmp 0x005643EB
    }
    c.esi = 0u;  // 005643E9 xor esi, esi
loc_005643EB:
    Push(c, c.ecx);  // 005643EB push ecx
    c.ecx = c.esp;  // 005643EC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005643EE mov [esp+0x14], esp
    Push(c, 0x82BC3Cu);  // 005643F2 push 0x82BC3C
    CallAt(c, 0x0011EB50, 0x005643FC);  // 005643F7 call 0x0011EB50
    c.esp = c.esp - 0xCu;  // 005643FC sub esp, 0x0C
    c.ecx = c.esp;  // 005643FF mov ecx, esp
    c.edx = c.esp + 0x28u;  // 00564401 lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 00564405 mov [esp+0x24], esp
    Push(c, c.edx);  // 00564409 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0056440A mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 0056440F mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00564411 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00564414 mov [ecx+0x08], ebx
    CallAt(c, 0x0052D4A0, 0x0056441C);  // 00564417 call 0x0052D4A0
    Push(c, c.ecx);  // 0056441C push ecx
    c.ecx = R32(c.esi);  // 0056441D mov ecx, [esi]
    c.eax = c.esp;  // 0056441F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00564421 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00564425 mov [eax], ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00564427 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x00135FB0, 0x00564431);  // 0056442C call 0x00135FB0
    Push(c, 0x8022F4u);  // 00564431 push 0x8022F4
    CallAt(c, 0x0052CD50, 0x0056443B);  // 00564436 call 0x0052CD50
    c.esp = c.esp + 0x18u;  // 0056443B add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0056443E lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.edi);  // 00564442 mov [esp+0x2C], edi
    CallAt(c, 0x0045C9C0, 0x0056444B);  // 00564446 call 0x0045C9C0
    c.ecx = R32(c.esp + 0x24u);  // 0056444B mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 0056444F mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00564456 pop edi
    c.esi = Pop(c);  // 00564457 pop esi
    c.ebx = Pop(c);  // 00564458 pop ebx
    c.esp = c.esp + 0x24u;  // 00564459 add esp, 0x24
    return Ret(c);  // 0056445C ret
loc_0056445D:
    Push(c, 0x45FA0000u);  // 0056445D push 0x45FA0000
    Push(c, 0x43480000u);  // 00564462 push 0x43480000
    CallAt(c, R32(0x922A08u), 0x0056446D);  // 00564467 call [0x00922A08]
    Push(c, 0x3E6147AEu);  // 0056446D push 0x3E6147AE
    Push(c, 0x3EB0A3D7u);  // 00564472 push 0x3EB0A3D7
    Push(c, 0x3EE0C49Cu);  // 00564477 push 0x3EE0C49C
    CallAt(c, R32(0x922A10u), 0x00564482);  // 0056447C call [0x00922A10]
    c.esp = c.esp + 0x14u;  // 00564482 add esp, 0x14
    CallAt(c, 0x00148D10, 0x0056448A);  // 00564485 call 0x00148D10
    CallAt(c, 0x0011FF70, 0x0056448F);  // 0056448A call 0x0011FF70
    CallAt(c, 0x00554090, 0x00564494);  // 0056448F call 0x00554090
    c.eax = R32(0x921E04u);  // 00564494 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0056449B jz 0x005644A2
        c.eax = c.eax + 0x4u;  // 0056449D add eax, 0x04
        goto loc_005644A4;  // 005644A0 jmp 0x005644A4
    }
    c.eax = 0u;  // 005644A2 xor eax, eax
loc_005644A4:
    c.esi = R32(c.eax);  // 005644A4 mov esi, [eax]
    Push(c, 0xCu);  // 005644A6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005644AE);  // 005644A8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005644AE add esp, 0x04
    if (c.eax != c.ebx) {  // 005644B3 jz 0x005644C7
        W32(c.eax, 0x7F5BA0u);  // 005644B5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x533550u);  // 005644BB mov dword ptr [eax+0x04], 0x533550
        W32(c.eax + 0x8u, c.esi);  // 005644C2 mov [eax+0x08], esi
        goto loc_005644C9;  // 005644C5 jmp 0x005644C9
    }
    c.eax = 0u;  // 005644C7 xor eax, eax
loc_005644C9:
    Push(c, c.ebx);  // 005644C9 push ebx
    Push(c, c.eax);  // 005644CA push eax
    Push(c, c.esi);  // 005644CB push esi
    Push(c, c.ebx);  // 005644CC push ebx
    Push(c, c.ebx);  // 005644CD push ebx
    Push(c, c.ebx);  // 005644CE push ebx
    CallAt(c, R32(0x92216Cu), 0x005644D5);  // 005644CF call [0x0092216C]
    c.edx = R32(0x921E04u);  // 005644D5 mov edx, [0x00921E04]
    W32(c.edx + 0x874u, c.ebx);  // 005644DB mov [edx+0x874], ebx
    c.eax = R32(0x921E04u);  // 005644E1 mov eax, [0x00921E04]
    W32(c.eax + 0x8C0u, 0x1u);  // 005644E6 mov dword ptr [eax+0x8C0], 0x01
    c.ecx = R32(0x921E04u);  // 005644F0 mov ecx, [0x00921E04]
    W32(c.ecx + 0x858u, 0x9u);  // 005644F6 mov dword ptr [ecx+0x858], 0x09
    c.edx = R32(0x921E04u);  // 00564500 mov edx, [0x00921E04]
    W32(c.edx + 0x948u, c.ebx);  // 00564506 mov [edx+0x948], ebx
    c.eax = R32(0x921E04u);  // 0056450C mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00564511 add esp, 0x18
    Push(c, 0x83AC1Cu);  // 00564514 push 0x83AC1C
    c.ecx = c.esp + 0x14u;  // 00564519 lea ecx, [esp+0x14]
    W32(c.eax + 0x91Cu, c.edi);  // 0056451D mov [eax+0x91C], edi
    CallAt(c, 0x0011EB50, 0x00564528);  // 00564523 call 0x0011EB50
    Push(c, c.ebx);  // 00564528 push ebx
    Push(c, c.ebx);  // 00564529 push ebx
    Push(c, c.ebx);  // 0056452A push ebx
    c.ecx = c.esp + 0x1Cu;  // 0056452B lea ecx, [esp+0x1C]
    Push(c, 0xA106E9BDu);  // 0056452F push 0xA106E9BD
    Push(c, c.ecx);  // 00564534 push ecx
    W32(c.esp + 0x40u, 0x3u);  // 00564535 mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x00564543);  // 0056453D call [0x009221C4]
    c.edx = R32(0x921E04u);  // 00564543 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00564549 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0056454C lea ecx, [esp+0x10]
    W32(c.edx + 0x7F8u, c.eax);  // 00564550 mov [edx+0x7F8], eax
    W32(c.esp + 0x2Cu, c.edi);  // 00564556 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0056455F);  // 0056455A call 0x0011D640
    c.eax = R32(0x921E04u);  // 0056455F mov eax, [0x00921E04]
    W32(c.eax + 0x890u, c.ebx);  // 00564564 mov [eax+0x890], ebx
    c.ecx = R32(0x921E04u);  // 0056456A mov ecx, [0x00921E04]
    W32(c.ecx + 0x848u, c.ebx);  // 00564570 mov [ecx+0x848], ebx
    c.edx = R32(0x921E04u);  // 00564576 mov edx, [0x00921E04]
    W32(c.edx + 0x860u, c.ebx);  // 0056457C mov [edx+0x860], ebx
    c.eax = R32(0x921E04u);  // 00564582 mov eax, [0x00921E04]
    W32(c.eax + 0x934u, c.ebx);  // 00564587 mov [eax+0x934], ebx
    c.ecx = R32(0x921E04u);  // 0056458D mov ecx, [0x00921E04]
    W32(c.ecx + 0x984u, c.ebx);  // 00564593 mov [ecx+0x984], ebx
    c.edx = R32(0x921E04u);  // 00564599 mov edx, [0x00921E04]
    W8(c.edx + 0x928u, uint8_t((c.ebx & 0xFF)));  // 0056459F mov byte ptr [edx+0x928], bl
    c.eax = R32(0x921E04u);  // 005645A5 mov eax, [0x00921E04]
    W8(c.eax + 0x978u, uint8_t((c.ebx & 0xFF)));  // 005645AA mov byte ptr [eax+0x978], bl
    c.ecx = R32(0x921E04u);  // 005645B0 mov ecx, [0x00921E04]
    W8(c.ecx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 005645B6 mov byte ptr [ecx+0x84C], bl
    c.edx = R32(0x921E04u);  // 005645BC mov edx, [0x00921E04]
    W8(c.edx + 0x930u, uint8_t(0x1u));  // 005645C2 mov byte ptr [edx+0x930], 0x01
    c.eax = R32(0x921E04u);  // 005645C9 mov eax, [0x00921E04]
    W8(c.eax + 0x8DCu, uint8_t(0x1u));  // 005645CE mov byte ptr [eax+0x8DC], 0x01
    c.ecx = R32(0x921E04u);  // 005645D5 mov ecx, [0x00921E04]
    W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 005645DB mov byte ptr [ecx+0x954], bl
    W32(c.esp + 0x18u, c.ebx);  // 005645E1 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005645E5 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005645E9 mov [esp+0x20], ebx
    c.eax = R32(0x921E04u);  // 005645ED mov eax, [0x00921E04]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0x4u);  // 005645F4 mov dword ptr [esp+0x2C], 0x04
    if (ua != ub) {  // 005645FC jz 0x00564603
        c.eax = c.eax + 0x4u;  // 005645FE add eax, 0x04
        goto loc_00564605;  // 00564601 jmp 0x00564605
    }
    c.eax = 0u;  // 00564603 xor eax, eax
loc_00564605:
    c.esi = R32(c.eax);  // 00564605 mov esi, [eax]
    Push(c, 0xCu);  // 00564607 push 0x0C
    CallAt(c, R32(0x922928u), 0x0056460F);  // 00564609 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056460F add esp, 0x04
    if (c.eax != c.ebx) {  // 00564614 jz 0x00564628
        W32(c.eax, 0x7F5BA0u);  // 00564616 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53B080u);  // 0056461C mov dword ptr [eax+0x04], 0x53B080
        W32(c.eax + 0x8u, c.esi);  // 00564623 mov [eax+0x08], esi
        goto loc_0056462A;  // 00564626 jmp 0x0056462A
    }
    c.eax = 0u;  // 00564628 xor eax, eax
loc_0056462A:
    Push(c, c.ebx);  // 0056462A push ebx
    Push(c, c.eax);  // 0056462B push eax
    Push(c, c.esi);  // 0056462C push esi
    Push(c, c.ebx);  // 0056462D push ebx
    Push(c, c.ebx);  // 0056462E push ebx
    Push(c, c.ebx);  // 0056462F push ebx
    CallAt(c, R32(0x92216Cu), 0x00564636);  // 00564630 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00564636 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0056463B add esp, 0x18
    if (c.eax != c.ebx) {  // 00564640 jz 0x00564647
        c.eax = c.eax + 0x4u;  // 00564642 add eax, 0x04
        goto loc_00564649;  // 00564645 jmp 0x00564649
    }
    c.eax = 0u;  // 00564647 xor eax, eax
loc_00564649:
    c.esi = R32(c.eax);  // 00564649 mov esi, [eax]
    Push(c, 0xCu);  // 0056464B push 0x0C
    CallAt(c, R32(0x922928u), 0x00564653);  // 0056464D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00564653 add esp, 0x04
    if (c.eax != c.ebx) {  // 00564658 jz 0x0056466C
        W32(c.eax, 0x7F5BA0u);  // 0056465A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53B270u);  // 00564660 mov dword ptr [eax+0x04], 0x53B270
        W32(c.eax + 0x8u, c.esi);  // 00564667 mov [eax+0x08], esi
        goto loc_0056466E;  // 0056466A jmp 0x0056466E
    }
    c.eax = 0u;  // 0056466C xor eax, eax
loc_0056466E:
    Push(c, c.ebx);  // 0056466E push ebx
    Push(c, c.eax);  // 0056466F push eax
    Push(c, c.esi);  // 00564670 push esi
    Push(c, c.ebx);  // 00564671 push ebx
    Push(c, c.ebx);  // 00564672 push ebx
    Push(c, c.ebx);  // 00564673 push ebx
    CallAt(c, R32(0x92216Cu), 0x0056467A);  // 00564674 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0056467A mov edx, [0x00921E04]
    W32(c.edx + 0x87Cu, c.ebx);  // 00564680 mov [edx+0x87C], ebx
    c.eax = R32(0x921E04u);  // 00564686 mov eax, [0x00921E04]
    W32(c.eax + 0x89Cu, c.ebx);  // 0056468B mov [eax+0x89C], ebx
    c.ecx = R32(0x921E04u);  // 00564691 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x28u;  // 00564697 lea edx, [esp+0x28]
    Push(c, 0x8053E4u);  // 0056469B push 0x8053E4
    Push(c, c.edx);  // 005646A0 push edx
    W8(c.ecx + 0x84Du, uint8_t((c.ebx & 0xFF)));  // 005646A1 mov byte ptr [ecx+0x84D], bl
    CallAt(c, 0x0011A6B0, 0x005646AC);  // 005646A7 call 0x0011A6B0
    Push(c, 0x1u);  // 005646AC push 0x01
    Push(c, c.eax);  // 005646AE push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 005646AF mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x00119A20, 0x005646B9);  // 005646B4 call 0x00119A20
    c.esp = c.esp + 0x28u;  // 005646B9 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 005646BC lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 005646C0 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 005646C4 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x005646CE);  // 005646C9 call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) != (c.ebx & 0xFF)) {  // 005646D2 jz 0x005646E2
        c.eax = R32(0x921E04u);  // 005646D4 mov eax, [0x00921E04]
        W8(c.eax + 0x922u, uint8_t(0x1u));  // 005646D9 mov byte ptr [eax+0x922], 0x01
        goto loc_005646EE;  // 005646E0 jmp 0x005646EE
    }
    c.ecx = R32(0x921E04u);  // 005646E2 mov ecx, [0x00921E04]
    W8(c.ecx + 0x922u, uint8_t((c.ebx & 0xFF)));  // 005646E8 mov byte ptr [ecx+0x922], bl
loc_005646EE:
    CallAt(c, 0x00531690, 0x005646F3);  // 005646EE call 0x00531690
    CallAt(c, 0x005317C0, 0x005646F8);  // 005646F3 call 0x005317C0
    c.eax = R32(0x921E04u);  // 005646F8 mov eax, [0x00921E04]
    if (uint32_t(R8(c.eax + 0x84Du)) != (c.ebx & 0xFF)) goto loc_0056473F;  // 00564703 jnz 0x0056473F
    if (R32(c.eax + 0x89Cu) != c.ebx) goto loc_0056473F;  // 0056470B jnz 0x0056473F
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 0056470D mov byte ptr [eax+0x260], 0x01
    c.eax = R32(0x921E04u);  // 00564714 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0056471B jz 0x00564722
        c.eax = c.eax + 0x4u;  // 0056471D add eax, 0x04
        goto loc_00564724;  // 00564720 jmp 0x00564724
    }
    c.eax = 0u;  // 00564722 xor eax, eax
loc_00564724:
    c.edx = R32(c.eax);  // 00564724 mov edx, [eax]
    Push(c, c.ecx);  // 00564726 push ecx
    c.ecx = c.esp;  // 00564727 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00564729 mov [esp+0x18], esp
    Push(c, 0x5630C0u);  // 0056472D push 0x5630C0
    Push(c, c.ebx);  // 00564732 push ebx
    Push(c, c.ebx);  // 00564733 push ebx
    Push(c, c.ebx);  // 00564734 push ebx
    Push(c, c.ebx);  // 00564735 push ebx
    W32(c.ecx, c.edx);  // 00564736 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0056473D);  // 00564738 call 0x0011A910
    goto loc_00564799;  // 0056473D jmp 0x00564799
loc_0056473F:
    c.eax = R32(c.eax + 0x4u);  // 0056473F mov eax, [eax+0x04]
    Push(c, c.ecx);  // 00564742 push ecx
    c.ecx = c.esp;  // 00564743 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00564745 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 00564749 mov [ecx], eax
    CallAt(c, 0x005630F0, 0x00564750);  // 0056474B call 0x005630F0
    c.esp = c.esp + 0x4u;  // 00564750 add esp, 0x04
    CallAt(c, 0x00537940, 0x00564758);  // 00564753 call 0x00537940
    c.eax = R32(0x921E04u);  // 00564758 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0056475F jz 0x00564766
        c.eax = c.eax + 0x4u;  // 00564761 add eax, 0x04
        goto loc_00564768;  // 00564764 jmp 0x00564768
    }
    c.eax = 0u;  // 00564766 xor eax, eax
loc_00564768:
    c.esi = R32(c.eax);  // 00564768 mov esi, [eax]
    Push(c, 0xCu);  // 0056476A push 0x0C
    CallAt(c, R32(0x922928u), 0x00564772);  // 0056476C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00564772 add esp, 0x04
    if (c.eax != c.ebx) {  // 00564777 jz 0x0056478B
        W32(c.eax, 0x7F5BA0u);  // 00564779 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531660u);  // 0056477F mov dword ptr [eax+0x04], 0x531660
        W32(c.eax + 0x8u, c.esi);  // 00564786 mov [eax+0x08], esi
        goto loc_0056478D;  // 00564789 jmp 0x0056478D
    }
    c.eax = 0u;  // 0056478B xor eax, eax
loc_0056478D:
    Push(c, c.ebx);  // 0056478D push ebx
    Push(c, c.eax);  // 0056478E push eax
    Push(c, c.esi);  // 0056478F push esi
    Push(c, c.ebx);  // 00564790 push ebx
    Push(c, c.ebx);  // 00564791 push ebx
    Push(c, c.ebx);  // 00564792 push ebx
    CallAt(c, R32(0x92216Cu), 0x00564799);  // 00564793 call [0x0092216C]
loc_00564799:
    c.eax = R32(0x921E04u);  // 00564799 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0056479E add esp, 0x18
    if (c.eax != c.ebx) {  // 005647A3 jz 0x005647AA
        c.eax = c.eax + 0x4u;  // 005647A5 add eax, 0x04
        goto loc_005647AC;  // 005647A8 jmp 0x005647AC
    }
    c.eax = 0u;  // 005647AA xor eax, eax
loc_005647AC:
    c.esi = R32(c.eax);  // 005647AC mov esi, [eax]
    Push(c, 0xCu);  // 005647AE push 0x0C
    CallAt(c, R32(0x922928u), 0x005647B6);  // 005647B0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005647B6 add esp, 0x04
    if (c.eax != c.ebx) {  // 005647BB jz 0x005647CF
        W32(c.eax, 0x7F5BA0u);  // 005647BD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53C350u);  // 005647C3 mov dword ptr [eax+0x04], 0x53C350
        W32(c.eax + 0x8u, c.esi);  // 005647CA mov [eax+0x08], esi
        goto loc_005647D1;  // 005647CD jmp 0x005647D1
    }
    c.eax = 0u;  // 005647CF xor eax, eax
loc_005647D1:
    Push(c, c.ebx);  // 005647D1 push ebx
    Push(c, c.eax);  // 005647D2 push eax
    Push(c, c.esi);  // 005647D3 push esi
    Push(c, c.ebx);  // 005647D4 push ebx
    Push(c, c.ebx);  // 005647D5 push ebx
    Push(c, c.ebx);  // 005647D6 push ebx
    CallAt(c, R32(0x92216Cu), 0x005647DD);  // 005647D7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005647DD add esp, 0x18
loc_005647E0:
    c.ecx = R32(c.esp + 0x24u);  // 005647E0 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005647E4 pop edi
    c.esi = Pop(c);  // 005647E5 pop esi
    W32(c.fs_base, c.ecx);  // 005647E6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005647ED pop ebx
    c.esp = c.esp + 0x24u;  // 005647EE add esp, 0x24
    return Ret(c);  // 005647F1 ret
loc_00564800:
    goto loc_00564290;  // 00564800 jmp 0x00564290
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005339D0) { decomp::BroLvl_kasserine_Event1MedicScene(ctx); }
DECOMP_FUNC(00539AA0) { decomp::BroLvl_kassrine_ha1763cc1_EndOn(ctx); }
DECOMP_FUNC(0053C350) { decomp::BroLvl_kassrine_ObjectiveActive_SubObjective_objective(ctx); }
DECOMP_FUNC(005413B0) { decomp::BroLvl_kassrine_WaitTill_GetNode_targetname(ctx); }
DECOMP_FUNC(0054BAC0) { decomp::BroLvl_kasserine_Event6SquadPassengers(ctx); }
DECOMP_FUNC(0054F3B0) { decomp::BroLvl_kassrine_GetPlayerNumbers_ScrEnt_GetTarget(ctx); }
DECOMP_FUNC(00553380) { decomp::BroLvl_kasserine_HawkinsYap(ctx); }
DECOMP_FUNC(005558B9) { decomp::BroLvl_kassrine_Wait_TriggerOn_kasserine_curiosity_killed_t(ctx); }
DECOMP_FUNC(0055A5A7) { decomp::BroLvl_kassrine_DynArray_Resize_IsSentient_targetname(ctx); }
DECOMP_FUNC(00564800) { decomp::LevelScript_kasserine_InternalMain(ctx); }
