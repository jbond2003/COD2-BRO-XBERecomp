// script / KASSRINE mission section, agent 2 round 45: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasserine_HidingFromTank (00546F10): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_LinkToTagWithOffset ("tag_turret"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, _ftol, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's GScr_LocationalTraceSurface, the script interface's GScr_Vehicle_SetSpeed, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, the script interface's ScrIface_Alloc, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify, the script interface's Vehicle_GetSpeedMph, _ftol, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_SetSpeed, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetOrigin, the script interface's GScr_LocationalTraceSurface, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's GScr_PlaySound ("bldg_exp_a"), the script interface's GScr_PlaySound ("Building_explo"), Scr_Wait, the script interface's ScrEnt_GetMaxhealth, the script interface's GScr_DoDamage, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, Scr_Wait, the script interface's GScr_Vehicle_FireWeapon, the script interface's Scr_RandomFloatRange, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin (2 times), Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin (2 times), Scr_Wait, the script interface's GScr_MissionFailed (notify hashes 0xFFFFFFFF, 0x744FCCC2, 0x4A61E3FB, 0x40A00000, 0x5597AE36, 0x62B73B4D, 0xEB04625E, 0x41C80000, 0x3E99999A, 0x450CA000, 0x40000000, 0x3EB851EC, 0x3F000000, 0x40C00000, 0x40600000, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_kasserine_HidingFromTank(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00546F10 push 0xFFFFFFFF
    Push(c, 0x34AB2Fu);  // 00546F12 push 0x34AB2F
    c.eax = R32(c.fs_base);  // 00546F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00546F1D push eax
    W32(c.fs_base, c.esp);  // 00546F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28Cu;  // 00546F25 sub esp, 0x28C
    Push(c, c.ebx);  // 00546F2B push ebx
    Push(c, c.esi);  // 00546F2C push esi
    Push(c, c.edi);  // 00546F2D push edi
    Push(c, 0x83AB88u);  // 00546F2E push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00546F33 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00546F3C);  // 00546F37 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 00546F3C mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00546F41 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00546F47 push ecx
    c.edx = c.esp + 0x98u;  // 00546F48 lea edx, [esp+0x98]
    Push(c, c.edx);  // 00546F4F push edx
    W32(c.esp + 0x2A8u, 0x0u);  // 00546F50 mov dword ptr [esp+0x2A8], 0x00
    CallAt(c, R32(0x922B20u), 0x00546F61);  // 00546F5B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00546F61 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00546F63 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00546F67 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00546F6A mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00546F6E mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00546F71 push 0x00
    c.ecx = c.esp + 0x28u;  // 00546F73 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00546F77 push ecx
    c.edx = c.esp + 0x1Cu;  // 00546F78 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00546F7C push edx
    W32(c.esp + 0x38u, c.eax);  // 00546F7D mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x00546F87);  // 00546F81 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00546F87 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00546F8A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00546F8D lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.eax);  // 00546F91 mov [esp+0x44], eax
    W32(c.esp + 0x2A0u, c.edi);  // 00546F95 mov [esp+0x2A0], edi
    CallAt(c, 0x0011D640, 0x00546FA1);  // 00546F9C call 0x0011D640
    Push(c, 0x83AB88u);  // 00546FA1 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00546FA6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00546FAF);  // 00546FAA call 0x0011EB50
    c.esi = R32(c.esp + 0x2A8u);  // 00546FAF mov esi, [esp+0x2A8]
    c.eax = c.esp + 0x94u;  // 00546FB6 lea eax, [esp+0x94]
    Push(c, c.esi);  // 00546FBD push esi
    Push(c, c.eax);  // 00546FBE push eax
    W32(c.esp + 0x2A8u, 0x1u);  // 00546FBF mov dword ptr [esp+0x2A8], 0x01
    CallAt(c, R32(0x922B20u), 0x00546FD0);  // 00546FCA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00546FD0 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00546FD2 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00546FD6 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00546FD9 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00546FDD mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00546FE0 push 0x00
    c.ecx = c.esp + 0x28u;  // 00546FE2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00546FE6 push ecx
    c.edx = c.esp + 0x1Cu;  // 00546FE7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00546FEB push edx
    W32(c.esp + 0x38u, c.eax);  // 00546FEC mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x00546FF6);  // 00546FF0 call [0x009222F0]
    c.ebx = c.eax;  // 00546FF6 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00546FF8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00546FFB lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.ebx);  // 00546FFF mov [esp+0x48], ebx
    W32(c.esp + 0x2A0u, c.edi);  // 00547003 mov [esp+0x2A0], edi
    CallAt(c, 0x0011D640, 0x0054700F);  // 0054700A call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0054700F movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 00547017 push 0x00
    c.ecx = c.esp + 0x118u;  // 00547019 lea ecx, [esp+0x118]
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 00547020 movss [esp+0xFC], xmm0
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 00547029 movss [esp+0x100], xmm0
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 00547032 movss [esp+0x104], xmm0
    W32(c.esp + 0x108u, 0x0u);  // 0054703B mov dword ptr [esp+0x108], 0x00
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 00547046 movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 0054704F movss [esp+0x110], xmm0
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 00547058 movss [esp+0x114], xmm0
    CallAt(c, 0x0011D5D0, 0x00547066);  // 00547061 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 00547066 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x922EC0u);  // 0054706E mov eax, [0x00922EC0]
    Push(c, c.esi);  // 00547073 push esi
    W32(c.esp + 0x2A4u, 0x2u);  // 00547074 mov dword ptr [esp+0x2A4], 0x02
    W32(c.esp + 0x2Cu, c.eax);  // 0054707F mov [esp+0x2C], eax
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00547083 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00547089 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0054708F movss [esp+0x5C], xmm0
    CallAt(c, 0x0011DB20, 0x0054709A);  // 00547095 call 0x0011DB20
    c.edi = c.eax;  // 0054709A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054709C add esp, 0x04
    if (c.edi == 0) {  // 005470A1 jnz 0x005470A8
        c.edi = 0x922E94u;  // 005470A3 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005470A8 push 0x744FCCC2
    c.ecx = c.edi;  // 005470AD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005470B4);  // 005470AF call 0x0011DB70
    if (c.eax == 0) {  // 005470B6 jnz 0x005470D3
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005470B8 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 005470BE mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 005470C2 mov edx, [esp+0x14]
        Push(c, c.edx);  // 005470C6 push edx
        Push(c, 0x744FCCC2u);  // 005470C7 push 0x744FCCC2
        c.ecx = c.edi;  // 005470CC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005470D3);  // 005470CE call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 005470D3 mov byte ptr [eax], 0x00
    c.eax = R32(0x921E04u);  // 005470D6 mov eax, [0x00921E04]
    Push(c, 0x838A48u);  // 005470DB push 0x838A48
    c.ecx = c.esp + 0x10u;  // 005470E0 lea ecx, [esp+0x10]
    W8(c.eax + 0x96Cu, uint8_t(0x0u));  // 005470E4 mov byte ptr [eax+0x96C], 0x00
    CallAt(c, 0x0011EB50, 0x005470F0);  // 005470EB call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005470F0 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005470F3 push 0x00
    c.ecx = c.esp + 0x20u;  // 005470F5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005470F9 push ecx
    c.edx = c.esp + 0x40u;  // 005470FA lea edx, [esp+0x40]
    Push(c, c.edx);  // 005470FE push edx
    c.eax = c.esp + 0x18u;  // 005470FF lea eax, [esp+0x18]
    Push(c, c.eax);  // 00547103 push eax
    Push(c, c.esi);  // 00547104 push esi
    Push(c, c.ebx);  // 00547105 push ebx
    W8(c.esp + 0x2B8u, uint8_t(0x3u));  // 00547106 mov byte ptr [esp+0x2B8], 0x03
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0054710E movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00547114 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0054711A movss [esp+0x3C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00547120 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00547126 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0054712C movss [esp+0x58], xmm0
    CallAt(c, R32(0x9224F4u), 0x00547138);  // 00547132 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00547138 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0054713B lea ecx, [esp+0x0C]
    W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 0054713F mov byte ptr [esp+0x2A0], 0x02
    CallAt(c, 0x0011D640, 0x0054714C);  // 00547147 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054714C mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00547153 jz 0x0054715A
        c.eax = c.eax + 0x4u;  // 00547155 add eax, 0x04
        goto loc_0054715C;  // 00547158 jmp 0x0054715C
    }
    c.eax = 0u;  // 0054715A xor eax, eax
loc_0054715C:
    c.edi = R32(c.eax);  // 0054715C mov edi, [eax]
    Push(c, 0xCu);  // 0054715E push 0x0C
    CallAt(c, R32(0x922928u), 0x00547166);  // 00547160 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00547166 add esp, 0x04
    if (c.eax != 0) {  // 0054716B jz 0x0054717F
        W32(c.eax, 0x7F5BA0u);  // 0054716D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532D30u);  // 00547173 mov dword ptr [eax+0x04], 0x532D30
        W32(c.eax + 0x8u, c.edi);  // 0054717A mov [eax+0x08], edi
        goto loc_00547181;  // 0054717D jmp 0x00547181
    }
    c.eax = 0u;  // 0054717F xor eax, eax
loc_00547181:
    Push(c, 0x0u);  // 00547181 push 0x00
    Push(c, c.eax);  // 00547183 push eax
    Push(c, c.edi);  // 00547184 push edi
    Push(c, 0x0u);  // 00547185 push 0x00
    Push(c, 0x0u);  // 00547187 push 0x00
    Push(c, 0x0u);  // 00547189 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00547191);  // 0054718B call [0x0092216C]
    Push(c, 0x6730AE8u);  // 00547191 push 0x6730AE8
    Push(c, c.esi);  // 00547196 push esi
    CallAt(c, R32(0x922188u), 0x0054719D);  // 00547197 call [0x00922188]
    c.esp = c.esp + 0x20u;  // 0054719D add esp, 0x20
loc_005471A0:
    Push(c, c.esi);  // 005471A0 push esi
    CallAt(c, 0x0011DB20, 0x005471A6);  // 005471A1 call 0x0011DB20
    c.edi = c.eax;  // 005471A6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005471A8 add esp, 0x04
    if (c.edi == 0) {  // 005471AD jnz 0x005471B4
        c.edi = 0x922E94u;  // 005471AF mov edi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 005471B4 push 0x4A61E3FB
    c.ecx = c.edi;  // 005471B9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005471C0);  // 005471BB call 0x0011DB70
    if (c.eax == 0) {  // 005471C2 jnz 0x005471E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005471C4 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xBCu, uint8_t((c.ecx & 0xFF)));  // 005471CA mov byte ptr [esp+0xBC], cl
        c.edx = R32(c.esp + 0xBCu);  // 005471D1 mov edx, [esp+0xBC]
        Push(c, c.edx);  // 005471D8 push edx
        Push(c, 0x4A61E3FBu);  // 005471D9 push 0x4A61E3FB
        c.ecx = c.edi;  // 005471DE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005471E5);  // 005471E0 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 005471E8 jz 0x00547233
        c.eax = R32(0x921E04u);  // 005471EA mov eax, [0x00921E04]
        c.ecx = R32(c.eax + 0x7F8u);  // 005471EF mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 005471F5 push ecx
        c.edx = c.esp + 0x23Cu;  // 005471F6 lea edx, [esp+0x23C]
        Push(c, c.edx);  // 005471FD push edx
        CallAt(c, R32(0x922B20u), 0x00547204);  // 005471FE call [0x00922B20]
        c.ecx = R32(c.eax);  // 00547204 mov ecx, [eax]
        W32(c.esp + 0x198u, c.ecx);  // 00547206 mov [esp+0x198], ecx
        c.edx = R32(c.eax + 0x4u);  // 0054720D mov edx, [eax+0x04]
        c.ecx = c.esp + 0x198u;  // 00547210 lea ecx, [esp+0x198]
        W32(c.esp + 0x19Cu, c.edx);  // 00547217 mov [esp+0x19C], edx
        c.eax = R32(c.eax + 0x8u);  // 0054721E mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00547221 push ecx
        Push(c, c.esi);  // 00547222 push esi
        W32(c.esp + 0x1A8u, c.eax);  // 00547223 mov [esp+0x1A8], eax
        CallAt(c, R32(0x9228C8u), 0x00547230);  // 0054722A call [0x009228C8]
        c.esp = c.esp + 0x10u;  // 00547230 add esp, 0x10
    }
    c.edx = R32(0x921E04u);  // 00547233 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00547239 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0054723F push eax
    c.ecx = c.esp + 0x290u;  // 00547240 lea ecx, [esp+0x290]
    Push(c, c.ecx);  // 00547247 push ecx
    CallAt(c, R32(0x922B20u), 0x0054724E);  // 00547248 call [0x00922B20]
    c.edx = R32(c.eax);  // 0054724E mov edx, [eax]
    W32(c.esp + 0x120u, c.edx);  // 00547250 mov [esp+0x120], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547257 mov ecx, [eax+0x04]
    W32(c.esp + 0x124u, c.ecx);  // 0054725A mov [esp+0x124], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547261 mov edx, [eax+0x08]
    c.eax = c.esp + 0x288u;  // 00547264 lea eax, [esp+0x288]
    Push(c, c.esi);  // 0054726B push esi
    Push(c, c.eax);  // 0054726C push eax
    W32(c.esp + 0x130u, c.edx);  // 0054726D mov [esp+0x130], edx
    CallAt(c, R32(0x922B20u), 0x0054727A);  // 00547274 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054727A mov ecx, [eax]
    W32(c.esp + 0x17Cu, c.ecx);  // 0054727C mov [esp+0x17C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547283 mov edx, [eax+0x04]
    W32(c.esp + 0x180u, c.edx);  // 00547286 mov [esp+0x180], edx
    c.eax = R32(c.eax + 0x8u);  // 0054728D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x128u;  // 00547290 lea ecx, [esp+0x128]
    Push(c, c.ecx);  // 00547297 push ecx
    c.edx = c.esp + 0x180u;  // 00547298 lea edx, [esp+0x180]
    Push(c, c.edx);  // 0054729F push edx
    W32(c.esp + 0x18Cu, c.eax);  // 005472A0 mov [esp+0x18C], eax
    CallAt(c, R32(0x92226Cu), 0x005472AD);  // 005472A7 call [0x0092226C]
    CallAt(c, 0x001F0BF4, 0x005472B2);  // 005472AD call 0x001F0BF4
    c.ebx = c.eax;  // 005472B2 mov ebx, eax
    Push(c, c.esi);  // 005472B4 push esi
    W32(c.esp + 0x28u, c.ebx);  // 005472B5 mov [esp+0x28], ebx
    CallAt(c, 0x0011DB20, 0x005472BE);  // 005472B9 call 0x0011DB20
    c.edi = c.eax;  // 005472BE mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 005472C0 add esp, 0x1C
    if (c.edi == 0) {  // 005472C5 jnz 0x005472CC
        c.edi = 0x922E94u;  // 005472C7 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005472CC push 0x744FCCC2
    c.ecx = c.edi;  // 005472D1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005472D8);  // 005472D3 call 0x0011DB70
    if (c.eax == 0) {  // 005472DA jnz 0x005472FC
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005472DC mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xACu, uint8_t((c.eax & 0xFF)));  // 005472E1 mov byte ptr [esp+0xAC], al
        c.ecx = R32(c.esp + 0xACu);  // 005472E8 mov ecx, [esp+0xAC]
        Push(c, c.ecx);  // 005472EF push ecx
        Push(c, 0x744FCCC2u);  // 005472F0 push 0x744FCCC2
        c.ecx = c.edi;  // 005472F5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005472FC);  // 005472F7 call 0x0011EA10
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005472FC mov cl, byte ptr [eax]
    c.eax = 0u;  // 005472FE xor eax, eax
    if ((c.ecx & 0xFF) == 0) goto loc_005475BC;  // 00547302 jz 0x005475BC
    c.edx = R32(c.esp + 0xCu);  // 00547308 mov edx, [esp+0x0C]
    SetLow8(c.ebx, 0u);  // 0054730C xor bl, bl
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x15F900u)) ? 1u : 0u);  // 00547314 setnle al
    if (c.eax != 0) {  // 00547319 jz 0x00547365
        Push(c, c.esi);  // 0054731B push esi
        CallAt(c, 0x0011DB20, 0x00547321);  // 0054731C call 0x0011DB20
        c.edi = c.eax;  // 00547321 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00547323 add esp, 0x04
        if (c.edi == 0) {  // 00547328 jnz 0x0054732F
            c.edi = 0x922E94u;  // 0054732A mov edi, 0x922E94
        }
        Push(c, 0x744FCCC2u);  // 0054732F push 0x744FCCC2
        c.ecx = c.edi;  // 00547334 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0054733B);  // 00547336 call 0x0011DB70
        if (c.eax == 0) {  // 0054733D jnz 0x00547360
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0054733F mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0xDCu, uint8_t((c.edx & 0xFF)));  // 00547345 mov byte ptr [esp+0xDC], dl
            c.eax = R32(c.esp + 0xDCu);  // 0054734C mov eax, [esp+0xDC]
            Push(c, c.eax);  // 00547353 push eax
            Push(c, 0x744FCCC2u);  // 00547354 push 0x744FCCC2
            c.ecx = c.edi;  // 00547359 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00547360);  // 0054735B call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00547360 mov byte ptr [eax], 0x00
        SetLow8(c.ebx, 0x1u);  // 00547363 mov bl, 0x01
    }
    c.ecx = R32(c.esp + 0x48u);  // 00547365 mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 00547369 push ecx
    c.edx = c.esp + 0x1DCu;  // 0054736A lea edx, [esp+0x1DC]
    Push(c, c.edx);  // 00547371 push edx
    CallAt(c, R32(0x922B20u), 0x00547378);  // 00547372 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547378 mov ecx, [eax]
    W32(c.esp + 0x1B0u, c.ecx);  // 0054737A mov [esp+0x1B0], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547381 mov edx, [eax+0x04]
    Push(c, c.esi);  // 00547384 push esi
    W32(c.esp + 0x1B8u, c.edx);  // 00547385 mov [esp+0x1B8], edx
    c.eax = R32(c.eax + 0x8u);  // 0054738C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0054738F push 0x00
    c.ecx = c.esp + 0x1B8u;  // 00547391 lea ecx, [esp+0x1B8]
    Push(c, c.ecx);  // 00547398 push ecx
    c.edx = c.esp + 0x64u;  // 00547399 lea edx, [esp+0x64]
    W32(c.esp + 0x1C4u, c.eax);  // 0054739D mov [esp+0x1C4], eax
    Push(c, c.edx);  // 005473A4 push edx
    c.eax = c.esp + 0x10Cu;  // 005473A5 lea eax, [esp+0x10C]
    Push(c, c.eax);  // 005473AC push eax
    CallAt(c, R32(0x922414u), 0x005473B3);  // 005473AD call [0x00922414]
    LoadSS(c, 0, R32(0x83EB20u));  // 005473B3 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x1Cu;  // 005473BB add esp, 0x1C
    if (!(c.xmm[0].f[0] > F(c.esp + 0xF4u))) {  // 005473C6 jnbe 0x005473CC
        if ((c.ebx & 0xFF) == 0) goto loc_00547442;  // 005473CA jz 0x00547442
    }
    c.ecx = R32(c.esp + 0x28u);  // 005473CC mov ecx, [esp+0x28]
    ua = c.ecx; ub = R32(0x922EC0u);
    Push(c, 0x40A00000u);  // 005473D6 push 0x40A00000
    if (ua != ub) {  // 005473DB jz 0x005473EC
        { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005473DD fild [esp+0x2C]
        FstpF(c, c.esp + 0x14u);  // 005473E1 fstp [esp+0x14]
        c.edx = R32(c.esp + 0x14u);  // 005473E5 mov edx, [esp+0x14]
        Push(c, c.edx);  // 005473E9 push edx
        goto loc_005473F1;  // 005473EA jmp 0x005473F1
    }
    Push(c, 0x40A00000u);  // 005473EC push 0x40A00000
loc_005473F1:
    Push(c, c.esi);  // 005473F1 push esi
    CallAt(c, R32(0x922890u), 0x005473F8);  // 005473F2 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 005473F8 add esp, 0x0C
    Push(c, c.esi);  // 005473FB push esi
    CallAt(c, 0x0011DB20, 0x00547401);  // 005473FC call 0x0011DB20
    c.edi = c.eax;  // 00547401 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00547403 add esp, 0x04
    if (c.edi == 0) {  // 00547408 jnz 0x0054740F
        c.edi = 0x922E94u;  // 0054740A mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 0054740F push 0x5597AE36
    c.ecx = c.edi;  // 00547414 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0054741B);  // 00547416 call 0x0011DB70
    if (c.eax == 0) {  // 0054741D jnz 0x0054743F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054741F mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xECu, uint8_t((c.eax & 0xFF)));  // 00547424 mov byte ptr [esp+0xEC], al
        c.ecx = R32(c.esp + 0xECu);  // 0054742B mov ecx, [esp+0xEC]
        Push(c, c.ecx);  // 00547432 push ecx
        Push(c, 0x5597AE36u);  // 00547433 push 0x5597AE36
        c.ecx = c.edi;  // 00547438 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054743F);  // 0054743A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0054743F mov byte ptr [eax], 0x00
loc_00547442:
    c.ebx = R32(c.esp + 0xCu);  // 00547442 mov ebx, [esp+0x0C]
loc_00547446:
    Push(c, c.esi);  // 00547446 push esi
    CallAt(c, 0x0011DB20, 0x0054744C);  // 00547447 call 0x0011DB20
    c.edi = c.eax;  // 0054744C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054744E add esp, 0x04
    if (c.edi == 0) {  // 00547453 jnz 0x0054745A
        c.edi = 0x922E94u;  // 00547455 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 0054745A push 0x744FCCC2
    c.ecx = c.edi;  // 0054745F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547466);  // 00547461 call 0x0011DB70
    if (c.eax == 0) {  // 00547468 jnz 0x0054748A
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054746A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCCu, uint8_t((c.eax & 0xFF)));  // 0054746F mov byte ptr [esp+0xCC], al
        c.ecx = R32(c.esp + 0xCCu);  // 00547476 mov ecx, [esp+0xCC]
        Push(c, c.ecx);  // 0054747D push ecx
        Push(c, 0x744FCCC2u);  // 0054747E push 0x744FCCC2
        c.ecx = c.edi;  // 00547483 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054748A);  // 00547485 call 0x0011EA10
    }
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = R32(0x921E04u);  // 0054748D mov edx, [0x00921E04]
    if (ua == ub) goto loc_005479A1;  // 00547493 jz 0x005479A1
    c.eax = R32(c.edx + 0x7F8u);  // 00547499 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0054749F push eax
    c.ecx = c.esp + 0x1B8u;  // 005474A0 lea ecx, [esp+0x1B8]
    Push(c, c.ecx);  // 005474A7 push ecx
    CallAt(c, R32(0x922B20u), 0x005474AE);  // 005474A8 call [0x00922B20]
    c.edx = R32(c.eax);  // 005474AE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005474B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 005474B3 mov [esp+0x80], edx
    c.edx = R32(c.eax + 0x8u);  // 005474BA mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 005474BD movss xmm2, dword ptr [esp+0x80]
    W32(c.esp + 0x88u, c.edx);  // 005474C6 mov [esp+0x88], edx
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 005474CD movss xmm0, dword ptr [esp+0x88]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 005474D6 addss xmm0, [0x0083EB3C]
    W32(c.esp + 0x84u, c.ecx);  // 005474DE mov [esp+0x84], ecx
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 005474E5 movss xmm1, dword ptr [esp+0x84]
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 005474EE movss [esp+0x8C], xmm2
    c.eax = R32(c.esp + 0x8Cu);  // 005474F7 mov eax, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 005474FE movss [esp+0x90], xmm1
    c.ecx = R32(c.esp + 0x90u);  // 00547507 mov ecx, [esp+0x90]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0054750E movss [esp+0x94], xmm0
    c.edx = R32(c.esp + 0x94u);  // 00547517 mov edx, [esp+0x94]
    Push(c, 0x744FCCC2u);  // 0054751E push 0x744FCCC2
    Push(c, c.esi);  // 00547523 push esi
    W32(c.esp + 0x60u, c.eax);  // 00547524 mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 00547528 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 0054752C mov [esp+0x68], edx
    CallAt(c, R32(0x9221A4u), 0x00547536);  // 00547530 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00547536 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0054753B mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00547541 push ecx
    c.edx = c.esp + 0x204u;  // 00547542 lea edx, [esp+0x204]
    Push(c, c.edx);  // 00547549 push edx
    CallAt(c, R32(0x922B20u), 0x00547550);  // 0054754A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547550 mov ecx, [eax]
    W32(c.esp + 0x154u, c.ecx);  // 00547552 mov [esp+0x154], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547559 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x154u;  // 0054755C lea ecx, [esp+0x154]
    W32(c.esp + 0x158u, c.edx);  // 00547563 mov [esp+0x158], edx
    c.eax = R32(c.eax + 0x8u);  // 0054756A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0054756D push ecx
    Push(c, c.esi);  // 0054756E push esi
    W32(c.esp + 0x164u, c.eax);  // 0054756F mov [esp+0x164], eax
    CallAt(c, R32(0x9228C8u), 0x0054757C);  // 00547576 call [0x009228C8]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0054757C movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x10u);  // 00547584 push 0x10
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00547586 movss [esp+0x98], xmm0
    CallAt(c, R32(0x922928u), 0x00547595);  // 0054758F call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00547595 add esp, 0x24
    if (c.eax == 0) goto loc_005476DE;  // 0054759A jz 0x005476DE
    c.edx = R32(c.esp + 0x74u);  // 005475A0 mov edx, [esp+0x74]
    W32(c.eax, 0x7F4A70u);  // 005475A4 mov dword ptr [eax], 0x7F4A70
    W32(c.eax + 0x4u, 0x53BA70u);  // 005475AA mov dword ptr [eax+0x04], 0x53BA70
    W32(c.eax + 0x8u, c.esi);  // 005475B1 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.edx);  // 005475B4 mov [eax+0x0C], edx
    goto loc_005476E0;  // 005475B7 jmp 0x005476E0
loc_005475BC:
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0xC5C10u)) ? 1u : 0u);  // 005475C2 setl al
    if (c.eax == 0) goto loc_00547446;  // 005475C7 jz 0x00547446
    Push(c, c.esi);  // 005475CD push esi
    CallAt(c, 0x0011DB20, 0x005475D3);  // 005475CE call 0x0011DB20
    c.edi = c.eax;  // 005475D3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005475D5 add esp, 0x04
    if (c.edi == 0) {  // 005475DA jnz 0x005475E1
        c.edi = 0x922E94u;  // 005475DC mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005475E1 push 0x744FCCC2
    c.ecx = c.edi;  // 005475E6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005475ED);  // 005475E8 call 0x0011DB70
    if (c.eax == 0) {  // 005475EF jnz 0x00547612
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005475F1 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE0u, uint8_t((c.edx & 0xFF)));  // 005475F7 mov byte ptr [esp+0xE0], dl
        c.eax = R32(c.esp + 0xE0u);  // 005475FE mov eax, [esp+0xE0]
        Push(c, c.eax);  // 00547605 push eax
        Push(c, 0x744FCCC2u);  // 00547606 push 0x744FCCC2
        c.ecx = c.edi;  // 0054760B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00547612);  // 0054760D call 0x0011EA10
    }
    Push(c, c.esi);  // 00547612 push esi
    W8(c.eax, uint8_t(0x1u));  // 00547613 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0054761B);  // 00547616 call 0x0011DB20
    c.edi = c.eax;  // 0054761B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054761D add esp, 0x04
    if (c.edi == 0) {  // 00547622 jnz 0x00547629
        c.edi = 0x922E94u;  // 00547624 mov edi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 00547629 push 0x62B73B4D
    c.ecx = c.edi;  // 0054762E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547635);  // 00547630 call 0x0011DB70
    if (c.eax == 0) {  // 00547637 jnz 0x0054765A
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00547639 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE8u, uint8_t((c.ecx & 0xFF)));  // 0054763F mov byte ptr [esp+0xE8], cl
        c.edx = R32(c.esp + 0xE8u);  // 00547646 mov edx, [esp+0xE8]
        Push(c, c.edx);  // 0054764D push edx
        Push(c, 0x62B73B4Du);  // 0054764E push 0x62B73B4D
        c.ecx = c.edi;  // 00547653 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054765A);  // 00547655 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0054765A mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2ACu);  // 0054765D mov eax, [esp+0x2AC]
    Push(c, 0xEB04625Eu);  // 00547664 push 0xEB04625E
    Push(c, c.eax);  // 00547669 push eax
    CallAt(c, R32(0x9221A4u), 0x00547670);  // 0054766A call [0x009221A4]
    Push(c, c.esi);  // 00547670 push esi
    CallAt(c, R32(0x9228A4u), 0x00547677);  // 00547671 call [0x009228A4]
    CallAt(c, 0x001F0BF4, 0x0054767C);  // 00547677 call 0x001F0BF4
    Push(c, c.esi);  // 0054767C push esi
    W32(c.esp + 0x38u, c.eax);  // 0054767D mov [esp+0x38], eax
    CallAt(c, 0x0011DB20, 0x00547686);  // 00547681 call 0x0011DB20
    c.edi = c.eax;  // 00547686 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00547688 add esp, 0x10
    if (c.edi == 0) {  // 0054768D jnz 0x00547694
        c.edi = 0x922E94u;  // 0054768F mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 00547694 push 0x5597AE36
    c.ecx = c.edi;  // 00547699 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005476A0);  // 0054769B call 0x0011DB70
    if (c.eax == 0) {  // 005476A2 jnz 0x005476C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005476A4 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xF0u, uint8_t((c.ecx & 0xFF)));  // 005476AA mov byte ptr [esp+0xF0], cl
        c.edx = R32(c.esp + 0xF0u);  // 005476B1 mov edx, [esp+0xF0]
        Push(c, c.edx);  // 005476B8 push edx
        Push(c, 0x5597AE36u);  // 005476B9 push 0x5597AE36
        c.ecx = c.edi;  // 005476BE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005476C5);  // 005476C0 call 0x0011EA10
    }
    Push(c, 0x41C80000u);  // 005476C5 push 0x41C80000
    Push(c, 0x0u);  // 005476CA push 0x00
    Push(c, c.esi);  // 005476CC push esi
    W8(c.eax, uint8_t(0x1u));  // 005476CD mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922890u), 0x005476D6);  // 005476D0 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 005476D6 add esp, 0x0C
    goto loc_00547446;  // 005476D9 jmp 0x00547446
loc_005476DE:
    c.eax = 0u;  // 005476DE xor eax, eax
loc_005476E0:
    Push(c, 0x0u);  // 005476E0 push 0x00
    Push(c, c.eax);  // 005476E2 push eax
    Push(c, c.esi);  // 005476E3 push esi
    Push(c, 0x0u);  // 005476E4 push 0x00
    Push(c, 0x0u);  // 005476E6 push 0x00
    Push(c, 0x0u);  // 005476E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005476F0);  // 005476EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005476F0 add esp, 0x18
    c.eax = 0x9D0B017Du;  // 005476F3 mov eax, 0x9D0B017D
    Push(c, c.eax);  // 005476F8 push eax
    Push(c, c.ecx);  // 005476F9 push ecx
    c.eax = c.esp;  // 005476FA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005476FC mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00547700 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00547707);  // 00547702 call 0x0011E570
    Push(c, c.esi);  // 00547707 push esi
    CallAt(c, R32(0x9228D4u), 0x0054770E);  // 00547708 call [0x009228D4]
    c.eax = R32(c.esp + 0x54u);  // 0054770E mov eax, [esp+0x54]
    Push(c, c.eax);  // 00547712 push eax
    c.ecx = c.esp + 0x278u;  // 00547713 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 0054771A push ecx
    CallAt(c, R32(0x922B20u), 0x00547721);  // 0054771B call [0x00922B20]
    c.edx = R32(c.eax);  // 00547721 mov edx, [eax]
    W32(c.esp + 0x1B0u, c.edx);  // 00547723 mov [esp+0x1B0], edx
    c.ecx = R32(c.eax + 0x4u);  // 0054772A mov ecx, [eax+0x04]
    Push(c, c.esi);  // 0054772D push esi
    W32(c.esp + 0x1B8u, c.ecx);  // 0054772E mov [esp+0x1B8], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547735 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00547738 push 0x00
    c.eax = c.esp + 0x1B8u;  // 0054773A lea eax, [esp+0x1B8]
    Push(c, c.eax);  // 00547741 push eax
    c.ecx = c.esp + 0x70u;  // 00547742 lea ecx, [esp+0x70]
    W32(c.esp + 0x1C4u, c.edx);  // 00547746 mov [esp+0x1C4], edx
    Push(c, c.ecx);  // 0054774D push ecx
    c.edx = c.esp + 0x118u;  // 0054774E lea edx, [esp+0x118]
    Push(c, c.edx);  // 00547755 push edx
    CallAt(c, R32(0x922414u), 0x0054775C);  // 00547756 call [0x00922414]
    LoadSS(c, 0, R32(c.esp + 0x11Cu));  // 0054775C movss xmm0, dword ptr [esp+0x11C]
    c.esp = c.esp + 0x28u;  // 00547765 add esp, 0x28
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0054776F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00547773 jp 0x0054789D
        c.eax = R32(0x921E04u);  // 00547779 mov eax, [0x00921E04]
        c.ecx = R32(c.eax + 0x7F8u);  // 0054777E mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 00547784 push ecx
        c.edx = c.esp + 0x20Cu;  // 00547785 lea edx, [esp+0x20C]
        Push(c, c.edx);  // 0054778C push edx
        CallAt(c, R32(0x922B20u), 0x00547793);  // 0054778D call [0x00922B20]
        c.edx = R32(c.eax);  // 00547793 mov edx, [eax]
        c.edi = R32(c.esp + 0x4Cu);  // 00547795 mov edi, [esp+0x4C]
        Push(c, c.ecx);  // 00547799 push ecx
        c.ecx = c.esp;  // 0054779A mov ecx, esp
        W32(c.ecx, c.edx);  // 0054779C mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0054779E mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 005477A1 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 005477A4 mov [ecx+0x04], edx
        Push(c, c.edi);  // 005477A7 push edi
        W32(c.ecx + 0x8u, c.eax);  // 005477A8 mov [ecx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x005477B1);  // 005477AB call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 005477B1 add esp, 0x10
        Push(c, 0x803B98u);  // 005477B4 push 0x803B98
        c.ecx = c.esp + 0x50u;  // 005477B9 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x005477C2);  // 005477BD call 0x0011EB50
        Push(c, 0x0u);  // 005477C2 push 0x00
        Push(c, 0x0u);  // 005477C4 push 0x00
        Push(c, 0x0u);  // 005477C6 push 0x00
        c.ecx = c.esp + 0x58u;  // 005477C8 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 005477CC push ecx
        Push(c, c.edi);  // 005477CD push edi
        W8(c.esp + 0x2B4u, uint8_t(0x4u));  // 005477CE mov byte ptr [esp+0x2B4], 0x04
        CallAt(c, R32(0x9221DCu), 0x005477DC);  // 005477D6 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 005477DC add esp, 0x14
        c.ecx = c.esp + 0x4Cu;  // 005477DF lea ecx, [esp+0x4C]
        W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 005477E3 mov byte ptr [esp+0x2A0], 0x02
        CallAt(c, 0x0011D640, 0x005477F0);  // 005477EB call 0x0011D640
        Push(c, 0x802C68u);  // 005477F0 push 0x802C68
        c.ecx = c.esp + 0x18u;  // 005477F5 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005477FE);  // 005477F9 call 0x0011EB50
        Push(c, 0x0u);  // 005477FE push 0x00
        Push(c, 0x0u);  // 00547800 push 0x00
        Push(c, 0x0u);  // 00547802 push 0x00
        c.edx = c.esp + 0x20u;  // 00547804 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00547808 push edx
        Push(c, c.edi);  // 00547809 push edi
        W8(c.esp + 0x2B4u, uint8_t(0x5u));  // 0054780A mov byte ptr [esp+0x2B4], 0x05
        CallAt(c, R32(0x9221DCu), 0x00547818);  // 00547812 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00547818 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0054781B lea ecx, [esp+0x14]
        W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 0054781F mov byte ptr [esp+0x2A0], 0x02
        CallAt(c, 0x0011D640, 0x0054782C);  // 00547827 call 0x0011D640
        Push(c, 0x3E99999Au);  // 0054782C push 0x3E99999A
        CallAt(c, 0x0011E4F0, 0x00547836);  // 00547831 call 0x0011E4F0
        c.xmm[0] = X86Xmm{};  // 00547836 xorps xmm0, xmm0
        c.eax = R32(0x921E04u);  // 00547839 mov eax, [0x00921E04]
        W32(c.esp + 0x158u, c.xmm[0].u[0]);  // 0054783E movss [esp+0x158], xmm0
        W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 00547847 movss [esp+0x15C], xmm0
        W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 00547850 movss [esp+0x160], xmm0
        c.ecx = R32(c.eax + 0x7F8u);  // 00547859 mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 0054785F push ecx
        CallAt(c, R32(0x922C30u), 0x00547866);  // 00547860 call [0x00922C30]
        c.edx = R32(0x921E04u);  // 00547866 mov edx, [0x00921E04]
        W32(c.esp + 0x18u, c.eax);  // 0054786C mov [esp+0x18], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00547870 fild [esp+0x18]
        c.eax = R32(c.edx + 0x7F8u);  // 00547874 mov eax, [edx+0x7F8]
        c.ecx = c.esp + 0x15Cu;  // 0054787A lea ecx, [esp+0x15C]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00547881 fmul [0x0083EB24]
        Push(c, c.ecx);  // 00547887 push ecx
        FstpF(c, c.esp + 0x1Cu);  // 00547888 fstp [esp+0x1C]
        c.edx = R32(c.esp + 0x1Cu);  // 0054788C mov edx, [esp+0x1C]
        Push(c, c.edx);  // 00547890 push edx
        Push(c, c.eax);  // 00547891 push eax
        CallAt(c, R32(0x922558u), 0x00547898);  // 00547892 call [0x00922558]
        c.esp = c.esp + 0x14u;  // 00547898 add esp, 0x14
        goto loc_005478A1;  // 0054789B jmp 0x005478A1
    }
    c.edi = R32(c.esp + 0x44u);  // 0054789D mov edi, [esp+0x44]
loc_005478A1:
    c.eax = c.esp + 0x250u;  // 005478A1 lea eax, [esp+0x250]
    Push(c, c.edi);  // 005478A8 push edi
    Push(c, c.eax);  // 005478A9 push eax
    CallAt(c, R32(0x922B20u), 0x005478B0);  // 005478AA call [0x00922B20]
    c.ecx = R32(c.eax);  // 005478B0 mov ecx, [eax]
    W32(c.esp + 0x18Cu, c.ecx);  // 005478B2 mov [esp+0x18C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005478B9 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 005478BC push 0x450CA000
    c.ecx = c.esp + 0x190u;  // 005478C1 lea ecx, [esp+0x190]
    Push(c, c.ecx);  // 005478C8 push ecx
    W32(c.esp + 0x198u, c.edx);  // 005478C9 mov [esp+0x198], edx
    c.eax = R32(c.eax + 0x8u);  // 005478D0 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005478D3 push 0x40000000
    Push(c, 0x3EB851ECu);  // 005478D8 push 0x3EB851EC
    W32(c.esp + 0x1A4u, c.eax);  // 005478DD mov [esp+0x1A4], eax
    CallAt(c, R32(0x922444u), 0x005478EA);  // 005478E4 call [0x00922444]
    c.xmm[0] = X86Xmm{};  // 005478EA xorps xmm0, xmm0
    c.esp = c.esp + 0x18u;  // 005478ED add esp, 0x18
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005478F0 movss [esp+0x18], xmm0
    goto loc_00547900;  // 005478F6 jmp 0x00547900
loc_00547900:
    c.edx = R32(c.esp + 0x18u);  // 00547900 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EAF8u));  // 00547904 movss xmm0, dword ptr [0x0083EAF8]
    W32(c.esp + 0x10u, c.edx);  // 0054790C mov [esp+0x10], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00547915 jbe 0x0054791E
        c.eax = 0x1u;  // 00547917 mov eax, 0x01
        goto loc_00547920;  // 0054791C jmp 0x00547920
    }
    c.eax = 0u;  // 0054791E xor eax, eax
loc_00547920:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547920 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0054792B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547B79;  // 0054792F jnp 0x00547B79
    c.eax = R32(0x921E04u);  // 00547935 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0054793A mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00547940 push ecx
    c.edx = c.esp + 0x224u;  // 00547941 lea edx, [esp+0x224]
    Push(c, c.edx);  // 00547948 push edx
    CallAt(c, R32(0x922B20u), 0x0054794F);  // 00547949 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054794F mov ecx, [eax]
    W32(c.esp + 0x12Cu, c.ecx);  // 00547951 mov [esp+0x12C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547958 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x12Cu;  // 0054795B lea ecx, [esp+0x12C]
    W32(c.esp + 0x130u, c.edx);  // 00547962 mov [esp+0x130], edx
    c.eax = R32(c.eax + 0x8u);  // 00547969 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0054796C push ecx
    Push(c, c.esi);  // 0054796D push esi
    W32(c.esp + 0x13Cu, c.eax);  // 0054796E mov [esp+0x13C], eax
    CallAt(c, R32(0x9228C8u), 0x0054797B);  // 00547975 call [0x009228C8]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0054797B movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 00547981 addss xmm0, [0x0083EB24]
    Push(c, 0x3F000000u);  // 00547989 push 0x3F000000
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0054798E movss [esp+0x2C], xmm0
    CallAt(c, 0x0011E4F0, 0x00547999);  // 00547994 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00547999 add esp, 0x14
    goto loc_00547900;  // 0054799C jmp 0x00547900
loc_005479A1:
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x96Cu)));  // 005479A1 mov al, byte ptr [edx+0x96C]
    if ((c.eax & 0xFF) == 0) goto loc_00547B79;  // 005479A9 jz 0x00547B79
    c.eax = 0u;  // 005479AF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x371590u)) ? 1u : 0u);  // 005479B7 setl al
    if (c.eax == 0) goto loc_00547B79;  // 005479BC jz 0x00547B79
    Push(c, c.esi);  // 005479C2 push esi
    CallAt(c, R32(0x9228D4u), 0x005479C9);  // 005479C3 call [0x009228D4]
    c.xmm[0] = X86Xmm{};  // 005479C9 xorps xmm0, xmm0
    Push(c, 0x40C00000u);  // 005479CC push 0x40C00000
    Push(c, 0x40600000u);  // 005479D1 push 0x40600000
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005479D6 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922238u), 0x005479E2);  // 005479DC call [0x00922238]
    FstpF(c, c.esp + 0x9Cu);  // 005479E2 fstp [esp+0x9C]
    c.eax = R32(c.esp + 0x9Cu);  // 005479E9 mov eax, [esp+0x9C]
    c.esp = c.esp + 0xCu;  // 005479F0 add esp, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 005479F3 mov [esp+0x10], eax
    goto loc_00547A00;  // 005479F7 jmp 0x00547A00
loc_00547A00:
    c.ecx = R32(c.esp + 0x18u);  // 00547A00 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00547A04 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0xCu, c.ecx);  // 00547A0A mov [esp+0x0C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 00547A13 jbe 0x00547A1C
        c.eax = 0x1u;  // 00547A15 mov eax, 0x01
        goto loc_00547A1E;  // 00547A1A jmp 0x00547A1E
    }
    c.eax = 0u;  // 00547A1C xor eax, eax
loc_00547A1E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547A1E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00547A29 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547B79;  // 00547A2D jnp 0x00547B79
    Push(c, c.esi);  // 00547A33 push esi
    CallAt(c, 0x0011DB20, 0x00547A39);  // 00547A34 call 0x0011DB20
    c.edi = c.eax;  // 00547A39 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00547A3B add esp, 0x04
    if (c.edi == 0) {  // 00547A40 jnz 0x00547A47
        c.edi = 0x922E94u;  // 00547A42 mov edi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 00547A47 push 0x4A61E3FB
    c.ecx = c.edi;  // 00547A4C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547A53);  // 00547A4E call 0x0011DB70
    if (c.eax == 0) {  // 00547A55 jnz 0x00547A78
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00547A57 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE4u, uint8_t((c.edx & 0xFF)));  // 00547A5D mov byte ptr [esp+0xE4], dl
        c.eax = R32(c.esp + 0xE4u);  // 00547A64 mov eax, [esp+0xE4]
        Push(c, c.eax);  // 00547A6B push eax
        Push(c, 0x4A61E3FBu);  // 00547A6C push 0x4A61E3FB
        c.ecx = c.edi;  // 00547A71 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00547A78);  // 00547A73 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00547B79;  // 00547A7B jz 0x00547B79
    c.ecx = R32(0x921E04u);  // 00547A81 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 00547A87 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00547A8D push edx
    c.eax = c.esp + 0x1C4u;  // 00547A8E lea eax, [esp+0x1C4]
    Push(c, c.eax);  // 00547A95 push eax
    CallAt(c, R32(0x922B20u), 0x00547A9C);  // 00547A96 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547A9C mov ecx, [eax]
    W32(c.esp + 0x138u, c.ecx);  // 00547A9E mov [esp+0x138], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547AA5 mov edx, [eax+0x04]
    W32(c.esp + 0x13Cu, c.edx);  // 00547AA8 mov [esp+0x13C], edx
    c.eax = R32(c.eax + 0x8u);  // 00547AAF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1D4u;  // 00547AB2 lea ecx, [esp+0x1D4]
    Push(c, c.esi);  // 00547AB9 push esi
    Push(c, c.ecx);  // 00547ABA push ecx
    W32(c.esp + 0x148u, c.eax);  // 00547ABB mov [esp+0x148], eax
    CallAt(c, R32(0x922B20u), 0x00547AC8);  // 00547AC2 call [0x00922B20]
    c.edx = R32(c.eax);  // 00547AC8 mov edx, [eax]
    W32(c.esp + 0x158u, c.edx);  // 00547ACA mov [esp+0x158], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547AD1 mov ecx, [eax+0x04]
    W32(c.esp + 0x15Cu, c.ecx);  // 00547AD4 mov [esp+0x15C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547ADB mov edx, [eax+0x08]
    c.eax = c.esp + 0x140u;  // 00547ADE lea eax, [esp+0x140]
    Push(c, c.eax);  // 00547AE5 push eax
    c.ecx = c.esp + 0x15Cu;  // 00547AE6 lea ecx, [esp+0x15C]
    Push(c, c.ecx);  // 00547AED push ecx
    W32(c.esp + 0x168u, c.edx);  // 00547AEE mov [esp+0x168], edx
    CallAt(c, R32(0x92226Cu), 0x00547AFB);  // 00547AF5 call [0x0092226C]
    x87_push(c, double(F(0x803D70u)));  // 00547AFB fld [0x00803D70]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00547B01 fxch st1
    c.esp = c.esp + 0x18u;  // 00547B03 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00547B06 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00547B08 fstp st0
    if (!(da > db)) goto loc_00547B79;  // 00547B0A jbe 0x00547B79
    c.edx = R32(0x921E04u);  // 00547B0C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00547B12 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00547B18 push eax
    c.ecx = c.esp + 0x1E8u;  // 00547B19 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 00547B20 push ecx
    CallAt(c, R32(0x922B20u), 0x00547B27);  // 00547B21 call [0x00922B20]
    c.edx = R32(c.eax);  // 00547B27 mov edx, [eax]
    W32(c.esp + 0x168u, c.edx);  // 00547B29 mov [esp+0x168], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547B30 mov ecx, [eax+0x04]
    W32(c.esp + 0x16Cu, c.ecx);  // 00547B33 mov [esp+0x16C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547B3A mov edx, [eax+0x08]
    c.eax = c.esp + 0x168u;  // 00547B3D lea eax, [esp+0x168]
    Push(c, c.eax);  // 00547B44 push eax
    Push(c, c.esi);  // 00547B45 push esi
    W32(c.esp + 0x178u, c.edx);  // 00547B46 mov [esp+0x178], edx
    CallAt(c, R32(0x9228C8u), 0x00547B53);  // 00547B4D call [0x009228C8]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00547B53 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 00547B59 addss xmm0, [0x0083EB24]
    Push(c, 0x3F000000u);  // 00547B61 push 0x3F000000
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00547B66 movss [esp+0x2C], xmm0
    CallAt(c, 0x0011E4F0, 0x00547B71);  // 00547B6C call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00547B71 add esp, 0x14
    goto loc_00547A00;  // 00547B74 jmp 0x00547A00
loc_00547B79:
    c.eax = 0u;  // 00547B79 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x1DE840u)) ? 1u : 0u);  // 00547B81 setl al
    if (c.eax == 0) goto loc_00547E70;  // 00547B86 jz 0x00547E70
    c.ecx = c.esp + 0x1FCu;  // 00547B8C lea ecx, [esp+0x1FC]
    Push(c, c.esi);  // 00547B93 push esi
    Push(c, c.ecx);  // 00547B94 push ecx
    CallAt(c, R32(0x922BA0u), 0x00547B9B);  // 00547B95 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00547B9B mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00547B9D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x180u, c.edx);  // 00547BA5 mov [esp+0x180], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547BAC mov ecx, [eax+0x04]
    W32(c.esp + 0x184u, c.ecx);  // 00547BAF mov [esp+0x184], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547BB6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x180u;  // 00547BB9 lea eax, [esp+0x180]
    Push(c, c.eax);  // 00547BC0 push eax
    c.ecx = c.esp + 0x74u;  // 00547BC1 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00547BC5 push ecx
    W32(c.esp + 0x190u, c.edx);  // 00547BC6 mov [esp+0x190], edx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00547BCD movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00547BD3 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00547BD9 movss [esp+0x80], xmm0
    CallAt(c, R32(0x922290u), 0x00547BE8);  // 00547BE2 call [0x00922290]
    c.edx = R32(c.esp + 0x78u);  // 00547BE8 mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x7Cu);  // 00547BEC mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x80u);  // 00547BF0 mov ecx, [esp+0x80]
    W32(c.esp + 0x3Cu, c.edx);  // 00547BF7 mov [esp+0x3C], edx
    c.edx = c.esp + 0x224u;  // 00547BFB lea edx, [esp+0x224]
    Push(c, c.esi);  // 00547C02 push esi
    Push(c, c.edx);  // 00547C03 push edx
    W32(c.esp + 0x48u, c.eax);  // 00547C04 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 00547C08 mov [esp+0x4C], ecx
    CallAt(c, R32(0x922B20u), 0x00547C12);  // 00547C0C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547C12 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547C14 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547C17 mov eax, [eax+0x08]
    W32(c.esp + 0xC8u, c.ecx);  // 00547C1A mov [esp+0xC8], ecx
    c.ecx = R32(0x921E04u);  // 00547C21 mov ecx, [0x00921E04]
    W32(c.esp + 0xCCu, c.edx);  // 00547C27 mov [esp+0xCC], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00547C2E mov edx, [ecx+0x7F8]
    W32(c.esp + 0xD0u, c.eax);  // 00547C34 mov [esp+0xD0], eax
    Push(c, c.edx);  // 00547C3B push edx
    c.eax = c.esp + 0x248u;  // 00547C3C lea eax, [esp+0x248]
    Push(c, c.eax);  // 00547C43 push eax
    CallAt(c, R32(0x922B20u), 0x00547C4A);  // 00547C44 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00547C4A mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00547C4D mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00547C4F mov eax, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 00547C52 movss xmm3, dword ptr [esp+0x50]
    W32(c.esp + 0xC4u, c.edx);  // 00547C58 mov [esp+0xC4], edx
    LoadSS(c, 2, R32(c.esp + 0xC4u));  // 00547C5F movss xmm2, dword ptr [esp+0xC4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xD4u);  // 00547C68 subss xmm2, [esp+0xD4]
    W32(c.esp + 0xC0u, c.ecx);  // 00547C71 mov [esp+0xC0], ecx
    LoadSS(c, 0, R32(c.esp + 0xC0u));  // 00547C78 movss xmm0, dword ptr [esp+0xC0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xD0u);  // 00547C81 subss xmm0, [esp+0xD0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 00547C8A mulss xmm0, [esp+0x4C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00547C90 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 00547C94 movss xmm2, dword ptr [esp+0x54]
    W32(c.esp + 0xC8u, c.eax);  // 00547C9A mov [esp+0xC8], eax
    LoadSS(c, 1, R32(c.esp + 0xC8u));  // 00547CA1 movss xmm1, dword ptr [esp+0xC8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xD8u);  // 00547CAA subss xmm1, [esp+0xD8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00547CB3 mulss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 00547CB7 xorps xmm1, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00547CBA addss xmm0, xmm3
    c.esp = c.esp + 0x20u;  // 00547CBE add esp, 0x20
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00547CC1 addss xmm0, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00547CC8 jbe 0x00547CD1
        c.eax = 0x1u;  // 00547CCA mov eax, 0x01
        goto loc_00547CD3;  // 00547CCF jmp 0x00547CD3
    }
    c.eax = 0u;  // 00547CD1 xor eax, eax
loc_00547CD3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547CD3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00547CDA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547E70;  // 00547CDE jnp 0x00547E70
    Push(c, 0x40000000u);  // 00547CE4 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00547CEE);  // 00547CE9 call 0x0011E4F0
    c.ecx = c.esp + 0x248u;  // 00547CEE lea ecx, [esp+0x248]
    Push(c, c.esi);  // 00547CF5 push esi
    Push(c, c.ecx);  // 00547CF6 push ecx
    CallAt(c, R32(0x922BA0u), 0x00547CFD);  // 00547CF7 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00547CFD mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00547CFF movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0xA0u, c.edx);  // 00547D07 mov [esp+0xA0], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547D0E mov ecx, [eax+0x04]
    W32(c.esp + 0xA4u, c.ecx);  // 00547D11 mov [esp+0xA4], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547D18 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA0u;  // 00547D1B lea eax, [esp+0xA0]
    Push(c, c.eax);  // 00547D22 push eax
    c.ecx = c.esp + 0x6Cu;  // 00547D23 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00547D27 push ecx
    W32(c.esp + 0xB0u, c.edx);  // 00547D28 mov [esp+0xB0], edx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00547D2F movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00547D35 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00547D3B movss [esp+0x78], xmm0
    CallAt(c, R32(0x922290u), 0x00547D47);  // 00547D41 call [0x00922290]
    c.edx = R32(c.esp + 0x70u);  // 00547D47 mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 00547D4B mov eax, [esp+0x74]
    c.ecx = R32(c.esp + 0x78u);  // 00547D4F mov ecx, [esp+0x78]
    W32(c.esp + 0x40u, c.edx);  // 00547D53 mov [esp+0x40], edx
    c.edx = c.esp + 0x270u;  // 00547D57 lea edx, [esp+0x270]
    Push(c, c.esi);  // 00547D5E push esi
    Push(c, c.edx);  // 00547D5F push edx
    W32(c.esp + 0x4Cu, c.eax);  // 00547D60 mov [esp+0x4C], eax
    W32(c.esp + 0x50u, c.ecx);  // 00547D64 mov [esp+0x50], ecx
    CallAt(c, R32(0x922B20u), 0x00547D6E);  // 00547D68 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547D6E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547D70 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547D73 mov eax, [eax+0x08]
    W32(c.esp + 0xECu, c.ecx);  // 00547D76 mov [esp+0xEC], ecx
    c.ecx = R32(0x921E04u);  // 00547D7D mov ecx, [0x00921E04]
    W32(c.esp + 0xF0u, c.edx);  // 00547D83 mov [esp+0xF0], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00547D8A mov edx, [ecx+0x7F8]
    W32(c.esp + 0xF4u, c.eax);  // 00547D90 mov [esp+0xF4], eax
    Push(c, c.edx);  // 00547D97 push edx
    c.eax = c.esp + 0x294u;  // 00547D98 lea eax, [esp+0x294]
    Push(c, c.eax);  // 00547D9F push eax
    CallAt(c, R32(0x922B20u), 0x00547DA6);  // 00547DA0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547DA6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547DA8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547DAB mov eax, [eax+0x08]
    W32(c.esp + 0xE4u, c.ecx);  // 00547DAE mov [esp+0xE4], ecx
    LoadSS(c, 2, R32(c.esp + 0xE4u));  // 00547DB5 movss xmm2, dword ptr [esp+0xE4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xF4u);  // 00547DBE subss xmm2, [esp+0xF4]
    W32(c.esp + 0xECu, c.eax);  // 00547DC7 mov [esp+0xEC], eax
    LoadSS(c, 0, R32(c.esp + 0xECu));  // 00547DCE movss xmm0, dword ptr [esp+0xEC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xFCu);  // 00547DD7 subss xmm0, [esp+0xFC]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00547DE0 movss [esp+0x64], xmm0
    c.eax = R32(c.esp + 0x64u);  // 00547DE6 mov eax, [esp+0x64]
    W32(c.esp + 0xE8u, c.edx);  // 00547DEA mov [esp+0xE8], edx
    LoadSS(c, 1, R32(c.esp + 0xE8u));  // 00547DF1 movss xmm1, dword ptr [esp+0xE8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xF8u);  // 00547DFA subss xmm1, [esp+0xF8]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00547E03 movss [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00547E09 movss xmm1, dword ptr [esp+0x58]
    c.edx = R32(c.esp + 0x60u);  // 00547E0F mov edx, [esp+0x60]
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 00547E13 movss [esp+0x5C], xmm2
    c.ecx = R32(c.esp + 0x5Cu);  // 00547E19 mov ecx, [esp+0x5C]
    W32(c.esp + 0x40u, c.ecx);  // 00547E1D mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00547E21 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 00547E27 mulss xmm0, [esp+0x50]
    W32(c.esp + 0x48u, c.eax);  // 00547E2D mov [esp+0x48], eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 00547E31 mulss xmm1, [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00547E37 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00547E3B movss xmm1, dword ptr [esp+0x54]
    W32(c.esp + 0x44u, c.edx);  // 00547E41 mov [esp+0x44], edx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 00547E45 mulss xmm1, [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00547E4B addss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 00547E4F xorps xmm1, xmm1
    c.esp = c.esp + 0x24u;  // 00547E52 add esp, 0x24
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00547E58 jbe 0x00547E61
        c.eax = 0x1u;  // 00547E5A mov eax, 0x01
        goto loc_00547E63;  // 00547E5F jmp 0x00547E63
    }
    c.eax = 0u;  // 00547E61 xor eax, eax
loc_00547E63:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547E63 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00547E6A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547E82;  // 00547E6E jp 0x00547E82
loc_00547E70:
    Push(c, 0x3DCCCCCDu);  // 00547E70 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00547E7A);  // 00547E75 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00547E7A add esp, 0x04
    goto loc_005471A0;  // 00547E7D jmp 0x005471A0
loc_00547E82:
    Push(c, 0x803D54u);  // 00547E82 push 0x803D54
    c.ecx = c.esp + 0x18u;  // 00547E87 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00547E90);  // 00547E8B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00547E90 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00547E94 push ecx
    W8(c.esp + 0x2A4u, uint8_t(0x6u));  // 00547E95 mov byte ptr [esp+0x2A4], 0x06
    CallAt(c, R32(0x922438u), 0x00547EA3);  // 00547E9D call [0x00922438]
    c.esp = c.esp + 0x4u;  // 00547EA3 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00547EA6 lea ecx, [esp+0x14]
    W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 00547EAA mov byte ptr [esp+0x2A0], 0x02
    CallAt(c, 0x0011D640, 0x00547EB7);  // 00547EB2 call 0x0011D640
    c.ecx = c.esp + 0x114u;  // 00547EB7 lea ecx, [esp+0x114]
    W32(c.esp + 0x2A0u, 0xFFFFFFFFu);  // 00547EBE mov dword ptr [esp+0x2A0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00547ECE);  // 00547EC9 call 0x0011D640
    c.ecx = R32(c.esp + 0x298u);  // 00547ECE mov ecx, [esp+0x298]
    c.edi = Pop(c);  // 00547ED5 pop edi
    c.esi = Pop(c);  // 00547ED6 pop esi
    W32(c.fs_base, c.ecx);  // 00547ED7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00547EDE pop ebx
    c.esp = c.esp + 0x298u;  // 00547EDF add esp, 0x298
    return Ret(c);  // 00547EE5 ret
}

// BroLvl_kasserine_MedicScene (0054DE00): calls the script interface's GScr_GetEntArray ("medic_truck", "medic_truck"), BroScr_SpawnVehicleFromEnt, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("medic_wounded00"), BroLvl_kasserine_SpawnDroneModel (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("medic"), the script interface's ScrEnt_SetAnimname ("wounded_soldier"), DynArray_Resize (2 times), the script interface's GScr_GetEntArray ("medic_wounded01"), BroLvl_kasserine_SpawnDroneModel (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("medic"), the script interface's ScrEnt_SetAnimname ("wounded_soldier"), DynArray_Resize (2 times), the script interface's GScr_GetEntArray ("medic_wounded02"), BroLvl_kasserine_SpawnDroneModel (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("medic"), the script interface's ScrEnt_SetAnimname ("wounded_soldier"), DynArray_Resize (2 times), the script interface's GScr_GetEntArray ("wounded_prone00"), BroLvl_kasserine_SpawnDroneModel, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("wounded_soldier"), DynArray_Resize, the script interface's GScr_GetEntArray ("wounded_prone01"), BroLvl_kasserine_SpawnDroneModel, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("wounded_soldier"), DynArray_Resize, the script interface's GScr_GetEntArray ("test_loader0"), the script interface's GScr_GetEntArray ("test_loader1"), the script interface's GScr_GetEntArray ("test_loader2"), the script interface's GScr_GetEntArray ("test_loader3"), the script interface's GScr_GetEntArray ("test_truckground"), the script interface's GScr_GetEntArray ("test_truckbed"), BroLvl_kasserine_SpawnDroneModel (5 times), the script interface's GScr_ForceSpawn, BroScr_PutGunInHand, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("truck_loader") (3 times), the script interface's ScrEnt_SetAnimname ("truck_loader_end"), the script interface's ScrEnt_SetAnimname ("truck_loader_ground"), the script interface's ScrEnt_SetAnimname ("truck_loader_in_truck"), DynArray_Resize (3 times), the script interface's ScrEnt_GetAngles, DynArray_Resize, the script interface's ScrEnt_GetOrigin, Scr_HashName ("kass_woundedA"), Scr_StartThread_ent_arrent_hash_vec_vec_KASSRINE, DynArray_Resize, the script interface's ScrEnt_GetAngles, DynArray_Resize, the script interface's ScrEnt_GetOrigin, Scr_HashName ("kass_woundedC"), Scr_StartThread_ent_arrent_hash_vec_vec_KASSRINE, DynArray_Resize, the script interface's ScrEnt_GetAngles, DynArray_Resize, the script interface's ScrEnt_GetOrigin, Scr_HashName ("kass_woundedD"), Scr_StartThread_ent_arrent_hash_vec_vec_KASSRINE, a tail jump to 0x54EE22, Scr_StartThread_ent_ptrvec_ORAN, a tail jump to 0x54EE57, Scr_StartThread_ent_ptrvec_ORAN, a tail jump to 0x54EE8C, Scr_StartThread_ent_ptrvec_ORAN, a tail jump to 0x54EEC1, Scr_StartThread_ent_ptrvec_ORAN, a tail jump to 0x54EEF6, Scr_StartThread_ent_ptrvec_ORAN, a tail jump to 0x54EF2B, Scr_HashName ("load_chain"), the script interface's ScrIface_Alloc, a tail jump to 0x54EF6A, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x54EF9D, the script interface's Scr_CreateThread, Scr_WaitTill, a tail jump to 0x54EFD7, Scr_HashName ("load_chain"), the script interface's ScrIface_Alloc, a tail jump to 0x54F015, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x54F048, the script interface's Scr_CreateThread, Scr_WaitTill, a tail jump to 0x54F082, Scr_HashName ("load_chain"), the script interface's ScrIface_Alloc, a tail jump to 0x54F0C0, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x54F0F3, the script interface's Scr_CreateThread, Scr_WaitTill, a tail jump to 0x54F12D, Scr_HashName ("load_chain"), the script interface's ScrIface_Alloc, a tail jump to 0x54F16B, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x54F19E, the script interface's Scr_CreateThread, a tail jump to 0x54F1C1, Scr_HashName ("load_truck"), Scr_StartThread_ent_vec_str_KASSRINE, DynArray_Resize, the script interface's ScrIface_Alloc, a tail jump to 0x54F254, the script interface's Scr_CreateThread, a tail jump to 0x54F283, Scr_WaitTill, Scr_Free (5 times); sets to 1 the byte +0xA8 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShieldDefault, BroLvl_kasserine_WoundedProne; in an SEH frame, its script strings released
void BroLvl_kasserine_MedicScene(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0054DE00 push 0xFFFFFFFF
    Push(c, 0x34AF96u);  // 0054DE02 push 0x34AF96
    c.eax = R32(c.fs_base);  // 0054DE07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054DE0D push eax
    W32(c.fs_base, c.esp);  // 0054DE0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8Cu;  // 0054DE15 sub esp, 0x8C
    Push(c, c.ebx);  // 0054DE1B push ebx
    Push(c, c.ebp);  // 0054DE1C push ebp
    Push(c, c.esi);  // 0054DE1D push esi
    c.esi = 0u;  // 0054DE1E xor esi, esi
    Push(c, c.edi);  // 0054DE20 push edi
    W32(c.esp + 0x54u, c.esi);  // 0054DE21 mov [esp+0x54], esi
    W32(c.esp + 0x58u, c.esi);  // 0054DE25 mov [esp+0x58], esi
    W32(c.esp + 0x5Cu, c.esi);  // 0054DE29 mov [esp+0x5C], esi
    W32(c.esp + 0xA4u, c.esi);  // 0054DE2D mov [esp+0xA4], esi
    W32(c.esp + 0x48u, c.esi);  // 0054DE34 mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.esi);  // 0054DE38 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 0054DE3C mov [esp+0x50], esi
    W32(c.esp + 0x3Cu, c.esi);  // 0054DE40 mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 0054DE44 mov [esp+0x40], esi
    W32(c.esp + 0x44u, c.esi);  // 0054DE48 mov [esp+0x44], esi
    W32(c.esp + 0x78u, c.esi);  // 0054DE4C mov [esp+0x78], esi
    W32(c.esp + 0x7Cu, c.esi);  // 0054DE50 mov [esp+0x7C], esi
    W32(c.esp + 0x80u, c.esi);  // 0054DE54 mov [esp+0x80], esi
    W32(c.esp + 0x60u, c.esi);  // 0054DE5B mov [esp+0x60], esi
    W32(c.esp + 0x64u, c.esi);  // 0054DE5F mov [esp+0x64], esi
    W32(c.esp + 0x68u, c.esi);  // 0054DE63 mov [esp+0x68], esi
    c.ebx = 0x4u;  // 0054DE67 mov ebx, 0x04
    Push(c, 0x8041FCu);  // 0054DE6C push 0x8041FC
    c.ecx = c.esp + 0x14u;  // 0054DE71 lea ecx, [esp+0x14]
    W8(c.esp + 0xA8u, uint8_t((c.ebx & 0xFF)));  // 0054DE75 mov byte ptr [esp+0xA8], bl
    CallAt(c, 0x0011EB50, 0x0054DE81);  // 0054DE7C call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0054DE81 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x968u);  // 0054DE86 mov ecx, [eax+0x968]
    Push(c, c.ecx);  // 0054DE8C push ecx
    Push(c, c.ecx);  // 0054DE8D push ecx
    c.ecx = c.esp;  // 0054DE8E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0054DE90 mov [esp+0x20], esp
    Push(c, 0x8041FCu);  // 0054DE94 push 0x8041FC
    W8(c.esp + 0xB0u, uint8_t(0x5u));  // 0054DE99 mov byte ptr [esp+0xB0], 0x05
    CallAt(c, 0x0011EB50, 0x0054DEA6);  // 0054DEA1 call 0x0011EB50
    Push(c, c.ecx);  // 0054DEA6 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0054DEA7 mov [esp+0x20], esp
    c.edi = c.esp;  // 0054DEAB mov edi, esp
    Push(c, c.esi);  // 0054DEAD push esi
    Push(c, c.esi);  // 0054DEAE push esi
    Push(c, c.esi);  // 0054DEAF push esi
    c.edx = c.esp + 0x28u;  // 0054DEB0 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0054DEB4 push 0xD786B4C
    Push(c, c.edx);  // 0054DEB9 push edx
    W8(c.esp + 0xC4u, uint8_t(0x6u));  // 0054DEBA mov byte ptr [esp+0xC4], 0x06
    CallAt(c, R32(0x9221C4u), 0x0054DEC8);  // 0054DEC2 call [0x009221C4]
    W32(c.edi, c.eax);  // 0054DEC8 mov [edi], eax
    c.eax = c.esp + 0x40u;  // 0054DECA lea eax, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 0054DECE add esp, 0x14
    Push(c, c.eax);  // 0054DED1 push eax
    W8(c.esp + 0xB4u, uint8_t(0x5u));  // 0054DED2 mov byte ptr [esp+0xB4], 0x05
    CallAt(c, 0x00133EB0, 0x0054DEDF);  // 0054DEDA call 0x00133EB0
    c.edi = R32(c.eax);  // 0054DEDF mov edi, [eax]
    c.esp = c.esp + 0x10u;  // 0054DEE1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0054DEE4 lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054DEE8 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054DEF4);  // 0054DEEF call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0054DEF4 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EC64u));  // 0054DEF7 movss xmm1, dword ptr [0x0083EC64]
    c.esp = c.esp - 0xCu;  // 0054DEFF sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0054DF02 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 0054DF08 mov edx, [esp+0x3C]
    c.ecx = c.esp;  // 0054DF0C mov ecx, esp
    W32(c.ecx, c.edx);  // 0054DF0E mov [ecx], edx
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0054DF10 movss [esp+0x40], xmm1
    c.eax = R32(c.esp + 0x40u);  // 0054DF16 mov eax, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0054DF1A movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 0054DF20 mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 0054DF24 mov [ecx+0x04], eax
    Push(c, c.edi);  // 0054DF27 push edi
    W32(c.ecx + 0x8u, c.edx);  // 0054DF28 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0054DF31);  // 0054DF2B call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0054DF31 add esp, 0x10
    Push(c, 0x8041ECu);  // 0054DF34 push 0x8041EC
    c.ecx = c.esp + 0x14u;  // 0054DF39 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054DF42);  // 0054DF3D call 0x0011EB50
    Push(c, c.esi);  // 0054DF42 push esi
    Push(c, c.esi);  // 0054DF43 push esi
    Push(c, c.esi);  // 0054DF44 push esi
    c.eax = c.esp + 0x1Cu;  // 0054DF45 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054DF49 push 0xD786B4C
    Push(c, c.eax);  // 0054DF4E push eax
    W8(c.esp + 0xB8u, uint8_t(0x7u));  // 0054DF4F mov byte ptr [esp+0xB8], 0x07
    CallAt(c, R32(0x9221C4u), 0x0054DF5D);  // 0054DF57 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054DF5D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054DF60 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0054DF64 mov edi, eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054DF66 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054DF72);  // 0054DF6D call 0x0011D640
    Push(c, c.ecx);  // 0054DF72 push ecx
    c.eax = c.esp;  // 0054DF73 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054DF75 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054DF79 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0054DF7A mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0054DF7D mov eax, esp
    c.ecx = c.esp + 0x1Cu;  // 0054DF7F lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 0054DF83 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0054DF87 push ecx
    W32(c.eax, c.edi);  // 0054DF88 mov [eax], edi
    CallAt(c, 0x00532520, 0x0054DF8F);  // 0054DF8A call 0x00532520
    c.ebp = R32(c.eax);  // 0054DF8F mov ebp, [eax]
    c.esp = c.esp + 0x8u;  // 0054DF91 add esp, 0x08
    c.eax = c.esp;  // 0054DF94 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054DF96 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054DF9A push ecx
    W8(c.eax, uint8_t(0x0u));  // 0054DF9B mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0054DF9E mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 0054DFA0 lea edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 0054DFA4 mov [esp+0x20], esp
    Push(c, c.edx);  // 0054DFA8 push edx
    W32(c.eax, c.edi);  // 0054DFA9 mov [eax], edi
    CallAt(c, 0x00532520, 0x0054DFB0);  // 0054DFAB call 0x00532520
    c.edi = R32(c.eax);  // 0054DFB0 mov edi, [eax]
    Push(c, 0xCu);  // 0054DFB2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054DFBA);  // 0054DFB4 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0054DFBA add esp, 0x10
    if (c.eax != c.esi) {  // 0054DFBF jz 0x0054DFD3
        W32(c.eax, 0x7F5BA0u);  // 0054DFC1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532950u);  // 0054DFC7 mov dword ptr [eax+0x04], 0x532950
        W32(c.eax + 0x8u, c.ebp);  // 0054DFCE mov [eax+0x08], ebp
        goto loc_0054DFD5;  // 0054DFD1 jmp 0x0054DFD5
    }
    c.eax = 0u;  // 0054DFD3 xor eax, eax
loc_0054DFD5:
    Push(c, c.esi);  // 0054DFD5 push esi
    Push(c, c.eax);  // 0054DFD6 push eax
    Push(c, c.ebp);  // 0054DFD7 push ebp
    Push(c, c.esi);  // 0054DFD8 push esi
    Push(c, c.esi);  // 0054DFD9 push esi
    Push(c, c.esi);  // 0054DFDA push esi
    CallAt(c, R32(0x92216Cu), 0x0054DFE1);  // 0054DFDB call [0x0092216C]
    Push(c, 0xCu);  // 0054DFE1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054DFE9);  // 0054DFE3 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054DFE9 add esp, 0x1C
    if (c.eax != c.esi) {  // 0054DFEE jz 0x0054E002
        W32(c.eax, 0x7F5BA0u);  // 0054DFF0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532950u);  // 0054DFF6 mov dword ptr [eax+0x04], 0x532950
        W32(c.eax + 0x8u, c.edi);  // 0054DFFD mov [eax+0x08], edi
        goto loc_0054E004;  // 0054E000 jmp 0x0054E004
    }
    c.eax = 0u;  // 0054E002 xor eax, eax
loc_0054E004:
    Push(c, c.esi);  // 0054E004 push esi
    Push(c, c.eax);  // 0054E005 push eax
    Push(c, c.edi);  // 0054E006 push edi
    Push(c, c.esi);  // 0054E007 push esi
    Push(c, c.esi);  // 0054E008 push esi
    Push(c, c.esi);  // 0054E009 push esi
    CallAt(c, R32(0x92216Cu), 0x0054E010);  // 0054E00A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054E010 add esp, 0x18
    Push(c, 0x8041E4u);  // 0054E013 push 0x8041E4
    c.ecx = c.esp + 0x14u;  // 0054E018 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E021);  // 0054E01C call 0x0011EB50
    Push(c, c.ecx);  // 0054E021 push ecx
    c.eax = c.esp + 0x14u;  // 0054E022 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0054E026 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E028 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0054E02C push eax
    W8(c.esp + 0xACu, uint8_t(0x8u));  // 0054E02D mov byte ptr [esp+0xAC], 0x08
    CallAt(c, 0x0011D5E0, 0x0054E03A);  // 0054E035 call 0x0011D5E0
    Push(c, c.ebp);  // 0054E03A push ebp
    CallAt(c, R32(0x922C44u), 0x0054E041);  // 0054E03B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054E041 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054E044 lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E048 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E054);  // 0054E04F call 0x0011D640
    Push(c, 0x803DF4u);  // 0054E054 push 0x803DF4
    c.ecx = c.esp + 0x14u;  // 0054E059 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E062);  // 0054E05D call 0x0011EB50
    Push(c, c.ecx);  // 0054E062 push ecx
    c.edx = c.esp + 0x14u;  // 0054E063 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0054E067 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E069 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0054E06D push edx
    W8(c.esp + 0xACu, uint8_t(0x9u));  // 0054E06E mov byte ptr [esp+0xAC], 0x09
    CallAt(c, 0x0011D5E0, 0x0054E07B);  // 0054E076 call 0x0011D5E0
    Push(c, c.edi);  // 0054E07B push edi
    CallAt(c, R32(0x922C44u), 0x0054E082);  // 0054E07C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054E082 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054E085 lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E089 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E095);  // 0054E090 call 0x0011D640
    Push(c, c.ebx);  // 0054E095 push ebx
    Push(c, 0x1u);  // 0054E096 push 0x01
    c.ecx = c.esp + 0x5Cu;  // 0054E098 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x0054E0A1);  // 0054E09C call 0x00015A90
    ua = R32(c.esp + 0x5Cu); ub = 0x1u;
    c.eax = R32(c.esp + 0x54u);  // 0054E0A6 mov eax, [esp+0x54]
    W32(c.eax, c.ebp);  // 0054E0AA mov [eax], ebp
    if (ua <= ub) {  // 0054E0AC jnbe 0x0054E0BF
        Push(c, 0x5u);  // 0054E0AE push 0x05
        Push(c, 0x2u);  // 0054E0B0 push 0x02
        c.ecx = c.esp + 0x5Cu;  // 0054E0B2 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x0054E0BB);  // 0054E0B6 call 0x00015A90
        c.eax = R32(c.esp + 0x54u);  // 0054E0BB mov eax, [esp+0x54]
    }
    c.eax = c.eax + 0x4u;  // 0054E0BF add eax, 0x04
    Push(c, 0x8041D4u);  // 0054E0C2 push 0x8041D4
    c.ecx = c.esp + 0x14u;  // 0054E0C7 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 0054E0CB mov [eax], edi
    CallAt(c, 0x0011EB50, 0x0054E0D2);  // 0054E0CD call 0x0011EB50
    Push(c, c.esi);  // 0054E0D2 push esi
    Push(c, c.esi);  // 0054E0D3 push esi
    Push(c, c.esi);  // 0054E0D4 push esi
    c.eax = c.esp + 0x1Cu;  // 0054E0D5 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E0D9 push 0xD786B4C
    Push(c, c.eax);  // 0054E0DE push eax
    W8(c.esp + 0xB8u, uint8_t(0xAu));  // 0054E0DF mov byte ptr [esp+0xB8], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0054E0ED);  // 0054E0E7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E0ED add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E0F0 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0054E0F4 mov edi, eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E0F6 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E102);  // 0054E0FD call 0x0011D640
    Push(c, c.ecx);  // 0054E102 push ecx
    c.eax = c.esp;  // 0054E103 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E105 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054E109 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0054E10A mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0054E10D mov eax, esp
    c.ecx = c.esp + 0x1Cu;  // 0054E10F lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 0054E113 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0054E117 push ecx
    W32(c.eax, c.edi);  // 0054E118 mov [eax], edi
    CallAt(c, 0x00532520, 0x0054E11F);  // 0054E11A call 0x00532520
    c.ebp = R32(c.eax);  // 0054E11F mov ebp, [eax]
    c.esp = c.esp + 0x8u;  // 0054E121 add esp, 0x08
    c.eax = c.esp;  // 0054E124 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E126 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054E12A push ecx
    W8(c.eax, uint8_t(0x0u));  // 0054E12B mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0054E12E mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 0054E130 lea edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 0054E134 mov [esp+0x20], esp
    Push(c, c.edx);  // 0054E138 push edx
    W32(c.eax, c.edi);  // 0054E139 mov [eax], edi
    CallAt(c, 0x00532520, 0x0054E140);  // 0054E13B call 0x00532520
    c.edi = R32(c.eax);  // 0054E140 mov edi, [eax]
    Push(c, 0xCu);  // 0054E142 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E14A);  // 0054E144 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0054E14A add esp, 0x10
    if (c.eax != c.esi) {  // 0054E14F jz 0x0054E163
        W32(c.eax, 0x7F5BA0u);  // 0054E151 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532950u);  // 0054E157 mov dword ptr [eax+0x04], 0x532950
        W32(c.eax + 0x8u, c.ebp);  // 0054E15E mov [eax+0x08], ebp
        goto loc_0054E165;  // 0054E161 jmp 0x0054E165
    }
    c.eax = 0u;  // 0054E163 xor eax, eax
loc_0054E165:
    Push(c, c.esi);  // 0054E165 push esi
    Push(c, c.eax);  // 0054E166 push eax
    Push(c, c.ebp);  // 0054E167 push ebp
    Push(c, c.esi);  // 0054E168 push esi
    Push(c, c.esi);  // 0054E169 push esi
    Push(c, c.esi);  // 0054E16A push esi
    CallAt(c, R32(0x92216Cu), 0x0054E171);  // 0054E16B call [0x0092216C]
    Push(c, 0xCu);  // 0054E171 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E179);  // 0054E173 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E179 add esp, 0x1C
    if (c.eax != c.esi) {  // 0054E17E jz 0x0054E192
        W32(c.eax, 0x7F5BA0u);  // 0054E180 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532950u);  // 0054E186 mov dword ptr [eax+0x04], 0x532950
        W32(c.eax + 0x8u, c.edi);  // 0054E18D mov [eax+0x08], edi
        goto loc_0054E194;  // 0054E190 jmp 0x0054E194
    }
    c.eax = 0u;  // 0054E192 xor eax, eax
loc_0054E194:
    Push(c, c.esi);  // 0054E194 push esi
    Push(c, c.eax);  // 0054E195 push eax
    Push(c, c.edi);  // 0054E196 push edi
    Push(c, c.esi);  // 0054E197 push esi
    Push(c, c.esi);  // 0054E198 push esi
    Push(c, c.esi);  // 0054E199 push esi
    CallAt(c, R32(0x92216Cu), 0x0054E1A0);  // 0054E19A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054E1A0 add esp, 0x18
    Push(c, 0x8041E4u);  // 0054E1A3 push 0x8041E4
    c.ecx = c.esp + 0x14u;  // 0054E1A8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E1B1);  // 0054E1AC call 0x0011EB50
    Push(c, c.ecx);  // 0054E1B1 push ecx
    c.eax = c.esp + 0x14u;  // 0054E1B2 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0054E1B6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E1B8 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0054E1BC push eax
    W8(c.esp + 0xACu, uint8_t(0xBu));  // 0054E1BD mov byte ptr [esp+0xAC], 0x0B
    CallAt(c, 0x0011D5E0, 0x0054E1CA);  // 0054E1C5 call 0x0011D5E0
    Push(c, c.ebp);  // 0054E1CA push ebp
    CallAt(c, R32(0x922C44u), 0x0054E1D1);  // 0054E1CB call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054E1D1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054E1D4 lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E1D8 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E1E4);  // 0054E1DF call 0x0011D640
    Push(c, 0x803DF4u);  // 0054E1E4 push 0x803DF4
    c.ecx = c.esp + 0x14u;  // 0054E1E9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E1F2);  // 0054E1ED call 0x0011EB50
    Push(c, c.ecx);  // 0054E1F2 push ecx
    c.edx = c.esp + 0x14u;  // 0054E1F3 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0054E1F7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E1F9 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0054E1FD push edx
    W8(c.esp + 0xACu, uint8_t(0xCu));  // 0054E1FE mov byte ptr [esp+0xAC], 0x0C
    CallAt(c, 0x0011D5E0, 0x0054E20B);  // 0054E206 call 0x0011D5E0
    Push(c, c.edi);  // 0054E20B push edi
    CallAt(c, R32(0x922C44u), 0x0054E212);  // 0054E20C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054E212 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054E215 lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E219 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E225);  // 0054E220 call 0x0011D640
    Push(c, c.ebx);  // 0054E225 push ebx
    Push(c, 0x1u);  // 0054E226 push 0x01
    c.ecx = c.esp + 0x50u;  // 0054E228 lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0054E231);  // 0054E22C call 0x00015A90
    ua = R32(c.esp + 0x50u); ub = 0x1u;
    c.eax = R32(c.esp + 0x48u);  // 0054E236 mov eax, [esp+0x48]
    W32(c.eax, c.ebp);  // 0054E23A mov [eax], ebp
    if (ua <= ub) {  // 0054E23C jnbe 0x0054E24F
        Push(c, 0x5u);  // 0054E23E push 0x05
        Push(c, 0x2u);  // 0054E240 push 0x02
        c.ecx = c.esp + 0x50u;  // 0054E242 lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x0054E24B);  // 0054E246 call 0x00015A90
        c.eax = R32(c.esp + 0x48u);  // 0054E24B mov eax, [esp+0x48]
    }
    c.eax = c.eax + 0x4u;  // 0054E24F add eax, 0x04
    Push(c, 0x8041C4u);  // 0054E252 push 0x8041C4
    c.ecx = c.esp + 0x14u;  // 0054E257 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 0054E25B mov [eax], edi
    CallAt(c, 0x0011EB50, 0x0054E262);  // 0054E25D call 0x0011EB50
    Push(c, c.esi);  // 0054E262 push esi
    Push(c, c.esi);  // 0054E263 push esi
    Push(c, c.esi);  // 0054E264 push esi
    c.eax = c.esp + 0x1Cu;  // 0054E265 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E269 push 0xD786B4C
    Push(c, c.eax);  // 0054E26E push eax
    W8(c.esp + 0xB8u, uint8_t(0xDu));  // 0054E26F mov byte ptr [esp+0xB8], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0054E27D);  // 0054E277 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E27D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E280 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0054E284 mov edi, eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E286 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E292);  // 0054E28D call 0x0011D640
    Push(c, c.ecx);  // 0054E292 push ecx
    c.eax = c.esp;  // 0054E293 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E295 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054E299 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0054E29A mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0054E29D mov eax, esp
    c.ecx = c.esp + 0x1Cu;  // 0054E29F lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 0054E2A3 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0054E2A7 push ecx
    W32(c.eax, c.edi);  // 0054E2A8 mov [eax], edi
    CallAt(c, 0x00532520, 0x0054E2AF);  // 0054E2AA call 0x00532520
    c.ebp = R32(c.eax);  // 0054E2AF mov ebp, [eax]
    c.esp = c.esp + 0x8u;  // 0054E2B1 add esp, 0x08
    c.eax = c.esp;  // 0054E2B4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E2B6 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054E2BA push ecx
    W8(c.eax, uint8_t(0x0u));  // 0054E2BB mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0054E2BE mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 0054E2C0 lea edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 0054E2C4 mov [esp+0x20], esp
    Push(c, c.edx);  // 0054E2C8 push edx
    W32(c.eax, c.edi);  // 0054E2C9 mov [eax], edi
    CallAt(c, 0x00532520, 0x0054E2D0);  // 0054E2CB call 0x00532520
    c.edi = R32(c.eax);  // 0054E2D0 mov edi, [eax]
    Push(c, 0xCu);  // 0054E2D2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E2DA);  // 0054E2D4 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0054E2DA add esp, 0x10
    if (c.eax != c.esi) {  // 0054E2DF jz 0x0054E2F3
        W32(c.eax, 0x7F5BA0u);  // 0054E2E1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532950u);  // 0054E2E7 mov dword ptr [eax+0x04], 0x532950
        W32(c.eax + 0x8u, c.ebp);  // 0054E2EE mov [eax+0x08], ebp
        goto loc_0054E2F5;  // 0054E2F1 jmp 0x0054E2F5
    }
    c.eax = 0u;  // 0054E2F3 xor eax, eax
loc_0054E2F5:
    Push(c, c.esi);  // 0054E2F5 push esi
    Push(c, c.eax);  // 0054E2F6 push eax
    Push(c, c.ebp);  // 0054E2F7 push ebp
    Push(c, c.esi);  // 0054E2F8 push esi
    Push(c, c.esi);  // 0054E2F9 push esi
    Push(c, c.esi);  // 0054E2FA push esi
    CallAt(c, R32(0x92216Cu), 0x0054E301);  // 0054E2FB call [0x0092216C]
    Push(c, 0xCu);  // 0054E301 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E309);  // 0054E303 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E309 add esp, 0x1C
    if (c.eax != c.esi) {  // 0054E30E jz 0x0054E322
        W32(c.eax, 0x7F5BA0u);  // 0054E310 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532950u);  // 0054E316 mov dword ptr [eax+0x04], 0x532950
        W32(c.eax + 0x8u, c.edi);  // 0054E31D mov [eax+0x08], edi
        goto loc_0054E324;  // 0054E320 jmp 0x0054E324
    }
    c.eax = 0u;  // 0054E322 xor eax, eax
loc_0054E324:
    Push(c, c.esi);  // 0054E324 push esi
    Push(c, c.eax);  // 0054E325 push eax
    Push(c, c.edi);  // 0054E326 push edi
    Push(c, c.esi);  // 0054E327 push esi
    Push(c, c.esi);  // 0054E328 push esi
    Push(c, c.esi);  // 0054E329 push esi
    CallAt(c, R32(0x92216Cu), 0x0054E330);  // 0054E32A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054E330 add esp, 0x18
    Push(c, 0x8041E4u);  // 0054E333 push 0x8041E4
    c.ecx = c.esp + 0x14u;  // 0054E338 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E341);  // 0054E33C call 0x0011EB50
    Push(c, c.ecx);  // 0054E341 push ecx
    c.eax = c.esp + 0x14u;  // 0054E342 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0054E346 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E348 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0054E34C push eax
    W8(c.esp + 0xACu, uint8_t(0xEu));  // 0054E34D mov byte ptr [esp+0xAC], 0x0E
    CallAt(c, 0x0011D5E0, 0x0054E35A);  // 0054E355 call 0x0011D5E0
    Push(c, c.ebp);  // 0054E35A push ebp
    CallAt(c, R32(0x922C44u), 0x0054E361);  // 0054E35B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054E361 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054E364 lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E368 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E374);  // 0054E36F call 0x0011D640
    Push(c, 0x803DF4u);  // 0054E374 push 0x803DF4
    c.ecx = c.esp + 0x14u;  // 0054E379 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E382);  // 0054E37D call 0x0011EB50
    Push(c, c.ecx);  // 0054E382 push ecx
    c.edx = c.esp + 0x14u;  // 0054E383 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0054E387 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E389 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0054E38D push edx
    W8(c.esp + 0xACu, uint8_t(0xFu));  // 0054E38E mov byte ptr [esp+0xAC], 0x0F
    CallAt(c, 0x0011D5E0, 0x0054E39B);  // 0054E396 call 0x0011D5E0
    Push(c, c.edi);  // 0054E39B push edi
    CallAt(c, R32(0x922C44u), 0x0054E3A2);  // 0054E39C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054E3A2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054E3A5 lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E3A9 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E3B5);  // 0054E3B0 call 0x0011D640
    Push(c, c.ebx);  // 0054E3B5 push ebx
    Push(c, 0x1u);  // 0054E3B6 push 0x01
    c.ecx = c.esp + 0x44u;  // 0054E3B8 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0054E3C1);  // 0054E3BC call 0x00015A90
    ua = R32(c.esp + 0x44u); ub = 0x1u;
    c.eax = R32(c.esp + 0x3Cu);  // 0054E3C6 mov eax, [esp+0x3C]
    W32(c.eax, c.ebp);  // 0054E3CA mov [eax], ebp
    if (ua <= ub) {  // 0054E3CC jnbe 0x0054E3DF
        Push(c, 0x5u);  // 0054E3CE push 0x05
        Push(c, 0x2u);  // 0054E3D0 push 0x02
        c.ecx = c.esp + 0x44u;  // 0054E3D2 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x0054E3DB);  // 0054E3D6 call 0x00015A90
        c.eax = R32(c.esp + 0x3Cu);  // 0054E3DB mov eax, [esp+0x3C]
    }
    c.eax = c.eax + 0x4u;  // 0054E3DF add eax, 0x04
    Push(c, 0x8041B4u);  // 0054E3E2 push 0x8041B4
    c.ecx = c.esp + 0x14u;  // 0054E3E7 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 0054E3EB mov [eax], edi
    CallAt(c, 0x0011EB50, 0x0054E3F2);  // 0054E3ED call 0x0011EB50
    Push(c, c.esi);  // 0054E3F2 push esi
    Push(c, c.esi);  // 0054E3F3 push esi
    Push(c, c.esi);  // 0054E3F4 push esi
    c.eax = c.esp + 0x1Cu;  // 0054E3F5 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E3F9 push 0xD786B4C
    Push(c, c.eax);  // 0054E3FE push eax
    W8(c.esp + 0xB8u, uint8_t(0x10u));  // 0054E3FF mov byte ptr [esp+0xB8], 0x10
    CallAt(c, R32(0x9221C4u), 0x0054E40D);  // 0054E407 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E40D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E410 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0054E414 mov edi, eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E416 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E422);  // 0054E41D call 0x0011D640
    Push(c, c.ecx);  // 0054E422 push ecx
    c.eax = c.esp;  // 0054E423 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E425 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054E429 push ecx
    W8(c.eax, uint8_t(0x0u));  // 0054E42A mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0054E42D mov eax, esp
    c.ecx = c.esp + 0x1Cu;  // 0054E42F lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 0054E433 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0054E437 push ecx
    W32(c.eax, c.edi);  // 0054E438 mov [eax], edi
    CallAt(c, 0x00532520, 0x0054E43F);  // 0054E43A call 0x00532520
    c.edi = R32(c.eax);  // 0054E43F mov edi, [eax]
    Push(c, 0xCu);  // 0054E441 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E449);  // 0054E443 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0054E449 add esp, 0x10
    if (c.eax != c.esi) {  // 0054E44E jz 0x0054E462
        W32(c.eax, 0x7F5BA0u);  // 0054E450 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532950u);  // 0054E456 mov dword ptr [eax+0x04], 0x532950
        W32(c.eax + 0x8u, c.edi);  // 0054E45D mov [eax+0x08], edi
        goto loc_0054E464;  // 0054E460 jmp 0x0054E464
    }
    c.eax = 0u;  // 0054E462 xor eax, eax
loc_0054E464:
    Push(c, c.esi);  // 0054E464 push esi
    Push(c, c.eax);  // 0054E465 push eax
    Push(c, c.edi);  // 0054E466 push edi
    Push(c, c.esi);  // 0054E467 push esi
    Push(c, c.esi);  // 0054E468 push esi
    Push(c, c.esi);  // 0054E469 push esi
    CallAt(c, R32(0x92216Cu), 0x0054E470);  // 0054E46A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054E470 add esp, 0x18
    Push(c, 0x803DF4u);  // 0054E473 push 0x803DF4
    c.ecx = c.esp + 0x14u;  // 0054E478 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E481);  // 0054E47C call 0x0011EB50
    Push(c, c.ecx);  // 0054E481 push ecx
    c.edx = c.esp + 0x14u;  // 0054E482 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0054E486 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E488 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0054E48C push edx
    W8(c.esp + 0xACu, uint8_t(0x11u));  // 0054E48D mov byte ptr [esp+0xAC], 0x11
    CallAt(c, 0x0011D5E0, 0x0054E49A);  // 0054E495 call 0x0011D5E0
    Push(c, c.edi);  // 0054E49A push edi
    CallAt(c, R32(0x922C44u), 0x0054E4A1);  // 0054E49B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054E4A1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054E4A4 lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E4A8 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E4B4);  // 0054E4AF call 0x0011D640
    Push(c, c.ebx);  // 0054E4B4 push ebx
    Push(c, 0x1u);  // 0054E4B5 push 0x01
    c.ecx = c.esp + 0x80u;  // 0054E4B7 lea ecx, [esp+0x80]
    CallAt(c, 0x00015A90, 0x0054E4C3);  // 0054E4BE call 0x00015A90
    c.ebp = R32(c.esp + 0x78u);  // 0054E4C3 mov ebp, [esp+0x78]
    Push(c, 0x8041A4u);  // 0054E4C7 push 0x8041A4
    c.ecx = c.esp + 0x14u;  // 0054E4CC lea ecx, [esp+0x14]
    W32(c.ebp, c.edi);  // 0054E4D0 mov [ebp], edi
    CallAt(c, 0x0011EB50, 0x0054E4D8);  // 0054E4D3 call 0x0011EB50
    Push(c, c.esi);  // 0054E4D8 push esi
    Push(c, c.esi);  // 0054E4D9 push esi
    Push(c, c.esi);  // 0054E4DA push esi
    c.eax = c.esp + 0x1Cu;  // 0054E4DB lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E4DF push 0xD786B4C
    Push(c, c.eax);  // 0054E4E4 push eax
    W8(c.esp + 0xB8u, uint8_t(0x12u));  // 0054E4E5 mov byte ptr [esp+0xB8], 0x12
    CallAt(c, R32(0x9221C4u), 0x0054E4F3);  // 0054E4ED call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E4F3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E4F6 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0054E4FA mov edi, eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E4FC mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E508);  // 0054E503 call 0x0011D640
    Push(c, c.ecx);  // 0054E508 push ecx
    c.eax = c.esp;  // 0054E509 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E50B mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054E50F push ecx
    W8(c.eax, uint8_t(0x0u));  // 0054E510 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0054E513 mov eax, esp
    c.ecx = c.esp + 0x1Cu;  // 0054E515 lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 0054E519 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0054E51D push ecx
    W32(c.eax, c.edi);  // 0054E51E mov [eax], edi
    CallAt(c, 0x00532520, 0x0054E525);  // 0054E520 call 0x00532520
    c.edi = R32(c.eax);  // 0054E525 mov edi, [eax]
    Push(c, 0xCu);  // 0054E527 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E52F);  // 0054E529 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0054E52F add esp, 0x10
    if (c.eax != c.esi) {  // 0054E534 jz 0x0054E548
        W32(c.eax, 0x7F5BA0u);  // 0054E536 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532950u);  // 0054E53C mov dword ptr [eax+0x04], 0x532950
        W32(c.eax + 0x8u, c.edi);  // 0054E543 mov [eax+0x08], edi
        goto loc_0054E54A;  // 0054E546 jmp 0x0054E54A
    }
    c.eax = 0u;  // 0054E548 xor eax, eax
loc_0054E54A:
    Push(c, c.esi);  // 0054E54A push esi
    Push(c, c.eax);  // 0054E54B push eax
    Push(c, c.edi);  // 0054E54C push edi
    Push(c, c.esi);  // 0054E54D push esi
    Push(c, c.esi);  // 0054E54E push esi
    Push(c, c.esi);  // 0054E54F push esi
    CallAt(c, R32(0x92216Cu), 0x0054E556);  // 0054E550 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054E556 add esp, 0x18
    Push(c, 0x803DF4u);  // 0054E559 push 0x803DF4
    c.ecx = c.esp + 0x14u;  // 0054E55E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E567);  // 0054E562 call 0x0011EB50
    Push(c, c.ecx);  // 0054E567 push ecx
    c.edx = c.esp + 0x14u;  // 0054E568 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0054E56C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054E56E mov [esp+0x1C], esp
    Push(c, c.edx);  // 0054E572 push edx
    W8(c.esp + 0xACu, uint8_t(0x13u));  // 0054E573 mov byte ptr [esp+0xAC], 0x13
    CallAt(c, 0x0011D5E0, 0x0054E580);  // 0054E57B call 0x0011D5E0
    Push(c, c.edi);  // 0054E580 push edi
    CallAt(c, R32(0x922C44u), 0x0054E587);  // 0054E581 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054E587 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0054E58A lea ecx, [esp+0x10]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E58E mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E59A);  // 0054E595 call 0x0011D640
    if (R32(c.esp + 0x80u) > 0x1u) {  // 0054E5A2 jbe 0x0054E5A9
        c.eax = c.ebp + 0x4u;  // 0054E5A4 lea eax, [ebp+0x04]
        goto loc_0054E5C0;  // 0054E5A7 jmp 0x0054E5C0
    }
    Push(c, 0x5u);  // 0054E5A9 push 0x05
    Push(c, 0x2u);  // 0054E5AB push 0x02
    c.ecx = c.esp + 0x80u;  // 0054E5AD lea ecx, [esp+0x80]
    CallAt(c, 0x00015A90, 0x0054E5B9);  // 0054E5B4 call 0x00015A90
    c.eax = R32(c.esp + 0x78u);  // 0054E5B9 mov eax, [esp+0x78]
    c.eax = c.eax + 0x4u;  // 0054E5BD add eax, 0x04
loc_0054E5C0:
    Push(c, 0x804194u);  // 0054E5C0 push 0x804194
    c.ecx = c.esp + 0x14u;  // 0054E5C5 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 0054E5C9 mov [eax], edi
    CallAt(c, 0x0011EB50, 0x0054E5D0);  // 0054E5CB call 0x0011EB50
    Push(c, 0x0u);  // 0054E5D0 push 0x00
    Push(c, 0x0u);  // 0054E5D2 push 0x00
    Push(c, 0x0u);  // 0054E5D4 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0054E5D6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E5DA push 0xD786B4C
    Push(c, c.eax);  // 0054E5DF push eax
    W8(c.esp + 0xB8u, uint8_t(0x14u));  // 0054E5E0 mov byte ptr [esp+0xB8], 0x14
    CallAt(c, R32(0x9221C4u), 0x0054E5EE);  // 0054E5E8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E5EE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E5F1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0054E5F5 mov esi, eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E5F7 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E603);  // 0054E5FE call 0x0011D640
    Push(c, 0x804184u);  // 0054E603 push 0x804184
    c.ecx = c.esp + 0x14u;  // 0054E608 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E611);  // 0054E60C call 0x0011EB50
    Push(c, 0x0u);  // 0054E611 push 0x00
    Push(c, 0x0u);  // 0054E613 push 0x00
    Push(c, 0x0u);  // 0054E615 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0054E617 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E61B push 0xD786B4C
    Push(c, c.ecx);  // 0054E620 push ecx
    W8(c.esp + 0xB8u, uint8_t(0x15u));  // 0054E621 mov byte ptr [esp+0xB8], 0x15
    CallAt(c, R32(0x9221C4u), 0x0054E62F);  // 0054E629 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E62F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E632 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0054E636 mov edi, eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E638 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E644);  // 0054E63F call 0x0011D640
    Push(c, 0x804174u);  // 0054E644 push 0x804174
    c.ecx = c.esp + 0x14u;  // 0054E649 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E652);  // 0054E64D call 0x0011EB50
    Push(c, 0x0u);  // 0054E652 push 0x00
    Push(c, 0x0u);  // 0054E654 push 0x00
    Push(c, 0x0u);  // 0054E656 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0054E658 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E65C push 0xD786B4C
    Push(c, c.edx);  // 0054E661 push edx
    W8(c.esp + 0xB8u, uint8_t(0x16u));  // 0054E662 mov byte ptr [esp+0xB8], 0x16
    CallAt(c, R32(0x9221C4u), 0x0054E670);  // 0054E66A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E670 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E673 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0054E677 mov ebp, eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E679 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E685);  // 0054E680 call 0x0011D640
    Push(c, 0x804164u);  // 0054E685 push 0x804164
    c.ecx = c.esp + 0x14u;  // 0054E68A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E693);  // 0054E68E call 0x0011EB50
    Push(c, 0x0u);  // 0054E693 push 0x00
    Push(c, 0x0u);  // 0054E695 push 0x00
    Push(c, 0x0u);  // 0054E697 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0054E699 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E69D push 0xD786B4C
    Push(c, c.eax);  // 0054E6A2 push eax
    W8(c.esp + 0xB8u, uint8_t(0x17u));  // 0054E6A3 mov byte ptr [esp+0xB8], 0x17
    CallAt(c, R32(0x9221C4u), 0x0054E6B1);  // 0054E6AB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E6B1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E6B4 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 0054E6B8 mov [esp+0x28], eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E6BC mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E6C8);  // 0054E6C3 call 0x0011D640
    Push(c, 0x804150u);  // 0054E6C8 push 0x804150
    c.ecx = c.esp + 0x14u;  // 0054E6CD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E6D6);  // 0054E6D1 call 0x0011EB50
    Push(c, 0x0u);  // 0054E6D6 push 0x00
    Push(c, 0x0u);  // 0054E6D8 push 0x00
    Push(c, 0x0u);  // 0054E6DA push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0054E6DC lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E6E0 push 0xD786B4C
    Push(c, c.ecx);  // 0054E6E5 push ecx
    W8(c.esp + 0xB8u, uint8_t(0x18u));  // 0054E6E6 mov byte ptr [esp+0xB8], 0x18
    CallAt(c, R32(0x9221C4u), 0x0054E6F4);  // 0054E6EE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E6F4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E6F7 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0054E6FB mov [esp+0x14], eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E6FF mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E70B);  // 0054E706 call 0x0011D640
    Push(c, 0x804140u);  // 0054E70B push 0x804140
    c.ecx = c.esp + 0x14u;  // 0054E710 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054E719);  // 0054E714 call 0x0011EB50
    Push(c, 0x0u);  // 0054E719 push 0x00
    Push(c, 0x0u);  // 0054E71B push 0x00
    Push(c, 0x0u);  // 0054E71D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0054E71F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054E723 push 0xD786B4C
    Push(c, c.edx);  // 0054E728 push edx
    W8(c.esp + 0xB8u, uint8_t(0x19u));  // 0054E729 mov byte ptr [esp+0xB8], 0x19
    CallAt(c, R32(0x9221C4u), 0x0054E737);  // 0054E731 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054E737 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054E73A lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0054E73E mov [esp+0x18], eax
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054E742 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054E74E);  // 0054E749 call 0x0011D640
    Push(c, c.ecx);  // 0054E74E push ecx
    c.eax = c.esp;  // 0054E74F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0054E751 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0054E755 push ecx
    W8(c.eax, uint8_t(0x0u));  // 0054E756 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0054E759 mov eax, esp
    W32(c.eax, c.esi);  // 0054E75B mov [eax], esi
    c.eax = c.esp + 0x28u;  // 0054E75D lea eax, [esp+0x28]
    W32(c.esp + 0x18u, c.esp);  // 0054E761 mov [esp+0x18], esp
    Push(c, c.eax);  // 0054E765 push eax
    CallAt(c, 0x00532520, 0x0054E76B);  // 0054E766 call 0x00532520
    c.ecx = R32(c.eax);  // 0054E76B mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 0054E76D add esp, 0x08
    c.eax = c.esp;  // 0054E770 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054E772 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0054E776 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0054E777 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0054E77A mov eax, esp
    c.edx = c.esp + 0x34u;  // 0054E77C lea edx, [esp+0x34]
    W32(c.esp + 0x28u, c.esp);  // 0054E780 mov [esp+0x28], esp
    Push(c, c.edx);  // 0054E784 push edx
    W32(c.esp + 0x1Cu, c.ecx);  // 0054E785 mov [esp+0x1C], ecx
    W32(c.eax, c.edi);  // 0054E789 mov [eax], edi
    CallAt(c, 0x00532520, 0x0054E790);  // 0054E78B call 0x00532520
    c.eax = R32(c.eax);  // 0054E790 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0054E792 add esp, 0x08
    W32(c.esp + 0x30u, c.eax);  // 0054E795 mov [esp+0x30], eax
    c.eax = c.esp;  // 0054E799 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054E79B mov [esp+0x24], esp
    Push(c, c.ecx);  // 0054E79F push ecx
    W8(c.eax, uint8_t(0x1u));  // 0054E7A0 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0054E7A3 mov eax, esp
    c.ecx = c.esp + 0x2Cu;  // 0054E7A5 lea ecx, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 0054E7A9 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0054E7AD push ecx
    W32(c.eax, c.ebp);  // 0054E7AE mov [eax], ebp
    CallAt(c, 0x00532520, 0x0054E7B5);  // 0054E7B0 call 0x00532520
    c.edx = R32(c.eax);  // 0054E7B5 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 0054E7B7 add esp, 0x08
    c.eax = c.esp;  // 0054E7BA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0054E7BC mov [esp+0x28], esp
    Push(c, c.ecx);  // 0054E7C0 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0054E7C1 mov ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.edx);  // 0054E7C5 mov [esp+0x28], edx
    W8(c.eax, uint8_t(0x0u));  // 0054E7C9 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0054E7CC mov eax, esp
    c.edx = c.esp + 0x24u;  // 0054E7CE lea edx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.esp);  // 0054E7D2 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0054E7D6 push edx
    W32(c.eax, c.ecx);  // 0054E7D7 mov [eax], ecx
    CallAt(c, 0x00532520, 0x0054E7DE);  // 0054E7D9 call 0x00532520
    c.eax = R32(c.eax);  // 0054E7DE mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0054E7E0 add esp, 0x08
    W32(c.esp + 0x2Cu, c.eax);  // 0054E7E3 mov [esp+0x2C], eax
    W32(c.esp + 0x20u, c.esp);  // 0054E7E7 mov [esp+0x20], esp
    c.eax = c.esp;  // 0054E7EB mov eax, esp
    Push(c, c.ecx);  // 0054E7ED push ecx
    W8(c.eax, uint8_t(0x0u));  // 0054E7EE mov byte ptr [eax], 0x00
    W32(c.esp + 0x24u, c.esp);  // 0054E7F1 mov [esp+0x24], esp
    c.ecx = R32(c.esp + 0x1Cu);  // 0054E7F5 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 0054E7F9 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 0054E7FB lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0054E7FF push edx
    W32(c.eax, c.ecx);  // 0054E800 mov [eax], ecx
    CallAt(c, 0x00532520, 0x0054E807);  // 0054E802 call 0x00532520
    c.ebp = R32(c.eax);  // 0054E807 mov ebp, [eax]
    c.eax = R32(c.esp + 0x24u);  // 0054E809 mov eax, [esp+0x24]
    Push(c, 0x0u);  // 0054E80D push 0x00
    Push(c, c.eax);  // 0054E80F push eax
    CallAt(c, R32(0x922520u), 0x0054E816);  // 0054E810 call [0x00922520]
    c.esi = c.eax;  // 0054E816 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0054E818 add esp, 0x14
    c.eax = 0x36B1A5u;  // 0054E81B mov eax, 0x36B1A5
    Push(c, c.eax);  // 0054E820 push eax
    Push(c, c.ecx);  // 0054E821 push ecx
    c.eax = c.esp;  // 0054E822 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054E824 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0054E828 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x0054E82F);  // 0054E82A call 0x001AD3F0
    Push(c, 0xCu);  // 0054E82F push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E837);  // 0054E831 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0054E837 add esp, 0x0C
    if (c.eax != 0) {  // 0054E83C jz 0x0054E850
        W32(c.eax, 0x7F5BA0u);  // 0054E83E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 0054E844 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 0054E84B mov [eax+0x08], esi
        goto loc_0054E852;  // 0054E84E jmp 0x0054E852
    }
    c.eax = 0u;  // 0054E850 xor eax, eax
loc_0054E852:
    Push(c, 0x0u);  // 0054E852 push 0x00
    Push(c, c.eax);  // 0054E854 push eax
    Push(c, c.esi);  // 0054E855 push esi
    Push(c, 0x0u);  // 0054E856 push 0x00
    Push(c, 0x0u);  // 0054E858 push 0x00
    Push(c, 0x0u);  // 0054E85A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054E862);  // 0054E85C call [0x0092216C]
    Push(c, 0xCu);  // 0054E862 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E86A);  // 0054E864 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E86A add esp, 0x1C
    if (c.eax != 0) {  // 0054E86F jz 0x0054E883
        W32(c.eax, 0x7F5BA0u);  // 0054E871 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532980u);  // 0054E877 mov dword ptr [eax+0x04], 0x532980
        W32(c.eax + 0x8u, c.esi);  // 0054E87E mov [eax+0x08], esi
        goto loc_0054E885;  // 0054E881 jmp 0x0054E885
    }
    c.eax = 0u;  // 0054E883 xor eax, eax
loc_0054E885:
    Push(c, 0x0u);  // 0054E885 push 0x00
    Push(c, c.eax);  // 0054E887 push eax
    Push(c, c.esi);  // 0054E888 push esi
    Push(c, 0x0u);  // 0054E889 push 0x00
    Push(c, 0x0u);  // 0054E88B push 0x00
    Push(c, 0x0u);  // 0054E88D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054E895);  // 0054E88F call [0x0092216C]
    Push(c, 0xCu);  // 0054E895 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E89D);  // 0054E897 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E89D add esp, 0x1C
    ua = c.eax;
    c.edi = 0x532950u;  // 0054E8A2 mov edi, 0x532950
    if (ua != 0) {  // 0054E8A7 jz 0x0054E8BB
        c.ecx = R32(c.esp + 0x10u);  // 0054E8A9 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F5BA0u);  // 0054E8AD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054E8B3 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ecx);  // 0054E8B6 mov [eax+0x08], ecx
        goto loc_0054E8BD;  // 0054E8B9 jmp 0x0054E8BD
    }
    c.eax = 0u;  // 0054E8BB xor eax, eax
loc_0054E8BD:
    c.edx = R32(c.esp + 0x10u);  // 0054E8BD mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0054E8C1 push 0x00
    Push(c, c.eax);  // 0054E8C3 push eax
    Push(c, c.edx);  // 0054E8C4 push edx
    Push(c, 0x0u);  // 0054E8C5 push 0x00
    Push(c, 0x0u);  // 0054E8C7 push 0x00
    Push(c, 0x0u);  // 0054E8C9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054E8D1);  // 0054E8CB call [0x0092216C]
    Push(c, 0xCu);  // 0054E8D1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E8D9);  // 0054E8D3 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E8D9 add esp, 0x1C
    if (c.eax != 0) {  // 0054E8DE jz 0x0054E8F2
        c.ecx = R32(c.esp + 0x2Cu);  // 0054E8E0 mov ecx, [esp+0x2C]
        W32(c.eax, 0x7F5BA0u);  // 0054E8E4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054E8EA mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ecx);  // 0054E8ED mov [eax+0x08], ecx
        goto loc_0054E8F4;  // 0054E8F0 jmp 0x0054E8F4
    }
    c.eax = 0u;  // 0054E8F2 xor eax, eax
loc_0054E8F4:
    c.edx = R32(c.esp + 0x2Cu);  // 0054E8F4 mov edx, [esp+0x2C]
    Push(c, 0x0u);  // 0054E8F8 push 0x00
    Push(c, c.eax);  // 0054E8FA push eax
    Push(c, c.edx);  // 0054E8FB push edx
    Push(c, 0x0u);  // 0054E8FC push 0x00
    Push(c, 0x0u);  // 0054E8FE push 0x00
    Push(c, 0x0u);  // 0054E900 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054E908);  // 0054E902 call [0x0092216C]
    Push(c, 0xCu);  // 0054E908 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E910);  // 0054E90A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E910 add esp, 0x1C
    if (c.eax != 0) {  // 0054E915 jz 0x0054E929
        c.ecx = R32(c.esp + 0x20u);  // 0054E917 mov ecx, [esp+0x20]
        W32(c.eax, 0x7F5BA0u);  // 0054E91B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054E921 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ecx);  // 0054E924 mov [eax+0x08], ecx
        goto loc_0054E92B;  // 0054E927 jmp 0x0054E92B
    }
    c.eax = 0u;  // 0054E929 xor eax, eax
loc_0054E92B:
    c.edx = R32(c.esp + 0x20u);  // 0054E92B mov edx, [esp+0x20]
    Push(c, 0x0u);  // 0054E92F push 0x00
    Push(c, c.eax);  // 0054E931 push eax
    Push(c, c.edx);  // 0054E932 push edx
    Push(c, 0x0u);  // 0054E933 push 0x00
    Push(c, 0x0u);  // 0054E935 push 0x00
    Push(c, 0x0u);  // 0054E937 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054E93F);  // 0054E939 call [0x0092216C]
    Push(c, 0xCu);  // 0054E93F push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E947);  // 0054E941 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E947 add esp, 0x1C
    if (c.eax != 0) {  // 0054E94C jz 0x0054E960
        c.ecx = R32(c.esp + 0x28u);  // 0054E94E mov ecx, [esp+0x28]
        W32(c.eax, 0x7F5BA0u);  // 0054E952 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054E958 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ecx);  // 0054E95B mov [eax+0x08], ecx
        goto loc_0054E962;  // 0054E95E jmp 0x0054E962
    }
    c.eax = 0u;  // 0054E960 xor eax, eax
loc_0054E962:
    c.edx = R32(c.esp + 0x28u);  // 0054E962 mov edx, [esp+0x28]
    Push(c, 0x0u);  // 0054E966 push 0x00
    Push(c, c.eax);  // 0054E968 push eax
    Push(c, c.edx);  // 0054E969 push edx
    Push(c, 0x0u);  // 0054E96A push 0x00
    Push(c, 0x0u);  // 0054E96C push 0x00
    Push(c, 0x0u);  // 0054E96E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054E976);  // 0054E970 call [0x0092216C]
    Push(c, 0xCu);  // 0054E976 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E97E);  // 0054E978 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E97E add esp, 0x1C
    if (c.eax != 0) {  // 0054E983 jz 0x0054E993
        W32(c.eax, 0x7F5BA0u);  // 0054E985 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054E98B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ebp);  // 0054E98E mov [eax+0x08], ebp
        goto loc_0054E995;  // 0054E991 jmp 0x0054E995
    }
    c.eax = 0u;  // 0054E993 xor eax, eax
loc_0054E995:
    Push(c, 0x0u);  // 0054E995 push 0x00
    Push(c, c.eax);  // 0054E997 push eax
    Push(c, c.ebp);  // 0054E998 push ebp
    Push(c, 0x0u);  // 0054E999 push 0x00
    Push(c, 0x0u);  // 0054E99B push 0x00
    Push(c, 0x0u);  // 0054E99D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054E9A5);  // 0054E99F call [0x0092216C]
    Push(c, 0xCu);  // 0054E9A5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054E9AD);  // 0054E9A7 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054E9AD add esp, 0x1C
    if (c.eax != 0) {  // 0054E9B2 jz 0x0054E9C2
        W32(c.eax, 0x7F5BA0u);  // 0054E9B4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0054E9BA mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054E9BD mov [eax+0x08], esi
        goto loc_0054E9C4;  // 0054E9C0 jmp 0x0054E9C4
    }
    c.eax = 0u;  // 0054E9C2 xor eax, eax
loc_0054E9C4:
    Push(c, 0x0u);  // 0054E9C4 push 0x00
    Push(c, c.eax);  // 0054E9C6 push eax
    Push(c, c.esi);  // 0054E9C7 push esi
    Push(c, 0x0u);  // 0054E9C8 push 0x00
    Push(c, 0x0u);  // 0054E9CA push 0x00
    Push(c, 0x0u);  // 0054E9CC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054E9D4);  // 0054E9CE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054E9D4 add esp, 0x18
    Push(c, 0x801CD0u);  // 0054E9D7 push 0x801CD0
    c.ecx = c.esp + 0x18u;  // 0054E9DC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054E9E5);  // 0054E9E0 call 0x0011EB50
    Push(c, c.ecx);  // 0054E9E5 push ecx
    c.eax = c.esp + 0x18u;  // 0054E9E6 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0054E9EA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0054E9EC mov [esp+0x20], esp
    Push(c, c.eax);  // 0054E9F0 push eax
    W8(c.esp + 0xACu, uint8_t(0x1Au));  // 0054E9F1 mov byte ptr [esp+0xAC], 0x1A
    CallAt(c, 0x0011D5E0, 0x0054E9FE);  // 0054E9F9 call 0x0011D5E0
    c.edi = R32(c.esp + 0x14u);  // 0054E9FE mov edi, [esp+0x14]
    Push(c, c.edi);  // 0054EA02 push edi
    CallAt(c, R32(0x922C44u), 0x0054EA09);  // 0054EA03 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054EA09 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0054EA0C lea ecx, [esp+0x14]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054EA10 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054EA1C);  // 0054EA17 call 0x0011D640
    Push(c, 0x801CD0u);  // 0054EA1C push 0x801CD0
    c.ecx = c.esp + 0x18u;  // 0054EA21 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054EA2A);  // 0054EA25 call 0x0011EB50
    Push(c, c.ecx);  // 0054EA2A push ecx
    c.edx = c.esp + 0x18u;  // 0054EA2B lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0054EA2F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0054EA31 mov [esp+0x20], esp
    Push(c, c.edx);  // 0054EA35 push edx
    W8(c.esp + 0xACu, uint8_t(0x1Bu));  // 0054EA36 mov byte ptr [esp+0xAC], 0x1B
    CallAt(c, 0x0011D5E0, 0x0054EA43);  // 0054EA3E call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 0054EA43 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0054EA47 push eax
    CallAt(c, R32(0x922C44u), 0x0054EA4E);  // 0054EA48 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054EA4E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0054EA51 lea ecx, [esp+0x14]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054EA55 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054EA61);  // 0054EA5C call 0x0011D640
    Push(c, 0x801CD0u);  // 0054EA61 push 0x801CD0
    c.ecx = c.esp + 0x18u;  // 0054EA66 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054EA6F);  // 0054EA6A call 0x0011EB50
    Push(c, c.ecx);  // 0054EA6F push ecx
    c.edx = c.esp + 0x18u;  // 0054EA70 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0054EA74 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0054EA76 mov [esp+0x20], esp
    Push(c, c.edx);  // 0054EA7A push edx
    W8(c.esp + 0xACu, uint8_t(0x1Cu));  // 0054EA7B mov byte ptr [esp+0xAC], 0x1C
    CallAt(c, 0x0011D5E0, 0x0054EA88);  // 0054EA83 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 0054EA88 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0054EA8C push eax
    CallAt(c, R32(0x922C44u), 0x0054EA93);  // 0054EA8D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054EA93 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0054EA96 lea ecx, [esp+0x14]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054EA9A mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054EAA6);  // 0054EAA1 call 0x0011D640
    Push(c, 0x80412Cu);  // 0054EAA6 push 0x80412C
    c.ecx = c.esp + 0x18u;  // 0054EAAB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054EAB4);  // 0054EAAF call 0x0011EB50
    Push(c, c.ecx);  // 0054EAB4 push ecx
    c.edx = c.esp + 0x18u;  // 0054EAB5 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0054EAB9 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0054EABB mov [esp+0x20], esp
    Push(c, c.edx);  // 0054EABF push edx
    W8(c.esp + 0xACu, uint8_t(0x1Du));  // 0054EAC0 mov byte ptr [esp+0xAC], 0x1D
    CallAt(c, 0x0011D5E0, 0x0054EACD);  // 0054EAC8 call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 0054EACD mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0054EAD1 push eax
    CallAt(c, R32(0x922C44u), 0x0054EAD8);  // 0054EAD2 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054EAD8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0054EADB lea ecx, [esp+0x14]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054EADF mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054EAEB);  // 0054EAE6 call 0x0011D640
    Push(c, 0x804118u);  // 0054EAEB push 0x804118
    c.ecx = c.esp + 0x18u;  // 0054EAF0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054EAF9);  // 0054EAF4 call 0x0011EB50
    Push(c, c.ecx);  // 0054EAF9 push ecx
    c.edx = c.esp + 0x18u;  // 0054EAFA lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0054EAFE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0054EB00 mov [esp+0x20], esp
    Push(c, c.edx);  // 0054EB04 push edx
    W8(c.esp + 0xACu, uint8_t(0x1Eu));  // 0054EB05 mov byte ptr [esp+0xAC], 0x1E
    CallAt(c, 0x0011D5E0, 0x0054EB12);  // 0054EB0D call 0x0011D5E0
    Push(c, c.ebp);  // 0054EB12 push ebp
    CallAt(c, R32(0x922C44u), 0x0054EB19);  // 0054EB13 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054EB19 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0054EB1C lea ecx, [esp+0x14]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054EB20 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054EB2C);  // 0054EB27 call 0x0011D640
    Push(c, 0x804100u);  // 0054EB2C push 0x804100
    c.ecx = c.esp + 0x18u;  // 0054EB31 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054EB3A);  // 0054EB35 call 0x0011EB50
    Push(c, c.ecx);  // 0054EB3A push ecx
    c.eax = c.esp + 0x18u;  // 0054EB3B lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0054EB3F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0054EB41 mov [esp+0x20], esp
    Push(c, c.eax);  // 0054EB45 push eax
    W8(c.esp + 0xACu, uint8_t(0x1Fu));  // 0054EB46 mov byte ptr [esp+0xAC], 0x1F
    CallAt(c, 0x0011D5E0, 0x0054EB53);  // 0054EB4E call 0x0011D5E0
    Push(c, c.esi);  // 0054EB53 push esi
    CallAt(c, R32(0x922C44u), 0x0054EB5A);  // 0054EB54 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0054EB5A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0054EB5D lea ecx, [esp+0x14]
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 0054EB61 mov byte ptr [esp+0xA4], bl
    CallAt(c, 0x0011D640, 0x0054EB6D);  // 0054EB68 call 0x0011D640
    Push(c, c.ebx);  // 0054EB6D push ebx
    Push(c, 0x1u);  // 0054EB6E push 0x01
    c.ecx = c.esp + 0x68u;  // 0054EB70 lea ecx, [esp+0x68]
    CallAt(c, 0x00015A90, 0x0054EB79);  // 0054EB74 call 0x00015A90
    ua = R32(c.esp + 0x68u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x60u);  // 0054EB7E mov ecx, [esp+0x60]
    W32(c.ecx, c.ebp);  // 0054EB82 mov [ecx], ebp
    if (ua <= ub) {  // 0054EB84 jnbe 0x0054EB93
        Push(c, 0x5u);  // 0054EB86 push 0x05
        Push(c, 0x2u);  // 0054EB88 push 0x02
        c.ecx = c.esp + 0x68u;  // 0054EB8A lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x0054EB93);  // 0054EB8E call 0x00015A90
    }
    c.eax = R32(c.esp + 0x60u);  // 0054EB93 mov eax, [esp+0x60]
    c.eax = c.eax + 0x4u;  // 0054EB97 add eax, 0x04
    W32(c.eax, c.esi);  // 0054EB9A mov [eax], esi
    c.eax = R32(0x921E04u);  // 0054EB9C mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054EBA3 jz 0x0054EBAA
        c.esi = c.eax + 0x4u;  // 0054EBA5 lea esi, [eax+0x04]
        goto loc_0054EBAC;  // 0054EBA8 jmp 0x0054EBAC
    }
    c.esi = 0u;  // 0054EBAA xor esi, esi
loc_0054EBAC:
    c.eax = R32(c.esp + 0x5Cu);  // 0054EBAC mov eax, [esp+0x5C]
    if (int32_t(c.eax) == 0) {  // 0054EBB2 jnbe 0x0054EBC0
        Push(c, c.ebx);  // 0054EBB4 push ebx
        Push(c, 0x1u);  // 0054EBB5 push 0x01
        c.ecx = c.esp + 0x5Cu;  // 0054EBB7 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x0054EBC0);  // 0054EBBB call 0x00015A90
    }
    c.edx = R32(c.esp + 0x54u);  // 0054EBC0 mov edx, [esp+0x54]
    c.eax = R32(c.edx);  // 0054EBC4 mov eax, [edx]
    Push(c, c.eax);  // 0054EBC6 push eax
    c.ecx = c.esp + 0x88u;  // 0054EBC7 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0054EBCE push ecx
    CallAt(c, R32(0x922BA0u), 0x0054EBD5);  // 0054EBCF call [0x00922BA0]
    c.edx = R32(c.eax);  // 0054EBD5 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0054EBD7 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0054EBDA mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0054EBDE mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x64u);  // 0054EBE1 mov eax, [esp+0x64]
    c.esp = c.esp + 0x8u;  // 0054EBE5 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x34u, c.ecx);  // 0054EBEA mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 0054EBEE mov [esp+0x38], edx
    if (int32_t(ua) == 0) {  // 0054EBF2 jnbe 0x0054EC00
        Push(c, c.ebx);  // 0054EBF4 push ebx
        Push(c, 0x1u);  // 0054EBF5 push 0x01
        c.ecx = c.esp + 0x5Cu;  // 0054EBF7 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x0054EC00);  // 0054EBFB call 0x00015A90
    }
    c.eax = R32(c.esp + 0x54u);  // 0054EC00 mov eax, [esp+0x54]
    c.ecx = R32(c.eax);  // 0054EC04 mov ecx, [eax]
    Push(c, c.ecx);  // 0054EC06 push ecx
    c.edx = c.esp + 0x94u;  // 0054EC07 lea edx, [esp+0x94]
    Push(c, c.edx);  // 0054EC0E push edx
    CallAt(c, R32(0x922B20u), 0x0054EC15);  // 0054EC0F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054EC15 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0054EC17 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0054EC1A mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0054EC1D add esp, 0x08
    W32(c.esp + 0x6Cu, c.ecx);  // 0054EC20 mov [esp+0x6C], ecx
    c.ecx = c.esp + 0x30u;  // 0054EC24 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0054EC28 push ecx
    W32(c.esp + 0x74u, c.edx);  // 0054EC29 mov [esp+0x74], edx
    c.edx = c.esp + 0x70u;  // 0054EC2D lea edx, [esp+0x70]
    Push(c, c.edx);  // 0054EC31 push edx
    W32(c.esp + 0x7Cu, c.eax);  // 0054EC32 mov [esp+0x7C], eax
    c.eax = c.esp + 0x24u;  // 0054EC36 lea eax, [esp+0x24]
    Push(c, 0x8040F0u);  // 0054EC3A push 0x8040F0
    Push(c, c.eax);  // 0054EC3F push eax
    CallAt(c, 0x0011D890, 0x0054EC45);  // 0054EC40 call 0x0011D890
    c.edx = R32(c.esi);  // 0054EC45 mov edx, [esi]
    c.esp = c.esp + 0x8u;  // 0054EC47 add esp, 0x08
    Push(c, c.eax);  // 0054EC4A push eax
    c.ecx = c.esp + 0x60u;  // 0054EC4B lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0054EC4F push ecx
    Push(c, c.ecx);  // 0054EC50 push ecx
    c.eax = c.esp;  // 0054EC51 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0054EC53 mov [esp+0x38], esp
    Push(c, 0x546C60u);  // 0054EC57 push 0x546C60
    Push(c, 0x0u);  // 0054EC5C push 0x00
    Push(c, 0x0u);  // 0054EC5E push 0x00
    Push(c, 0x0u);  // 0054EC60 push 0x00
    Push(c, 0x0u);  // 0054EC62 push 0x00
    W32(c.eax, c.edx);  // 0054EC64 mov [eax], edx
    CallAt(c, 0x00565C10, 0x0054EC6B);  // 0054EC66 call 0x00565C10
    c.eax = R32(0x921E04u);  // 0054EC6B mov eax, [0x00921E04]
    c.esp = c.esp + 0x28u;  // 0054EC70 add esp, 0x28
    if (c.eax != 0) {  // 0054EC75 jz 0x0054EC7C
        c.esi = c.eax + 0x4u;  // 0054EC77 lea esi, [eax+0x04]
        goto loc_0054EC7E;  // 0054EC7A jmp 0x0054EC7E
    }
    c.esi = 0u;  // 0054EC7C xor esi, esi
loc_0054EC7E:
    c.eax = R32(c.esp + 0x50u);  // 0054EC7E mov eax, [esp+0x50]
    if (int32_t(c.eax) == 0) {  // 0054EC84 jnbe 0x0054EC92
        Push(c, c.ebx);  // 0054EC86 push ebx
        Push(c, 0x1u);  // 0054EC87 push 0x01
        c.ecx = c.esp + 0x50u;  // 0054EC89 lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x0054EC92);  // 0054EC8D call 0x00015A90
    }
    c.eax = R32(c.esp + 0x48u);  // 0054EC92 mov eax, [esp+0x48]
    c.ecx = R32(c.eax);  // 0054EC96 mov ecx, [eax]
    Push(c, c.ecx);  // 0054EC98 push ecx
    c.edx = c.esp + 0x94u;  // 0054EC99 lea edx, [esp+0x94]
    Push(c, c.edx);  // 0054ECA0 push edx
    CallAt(c, R32(0x922BA0u), 0x0054ECA7);  // 0054ECA1 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0054ECA7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0054ECA9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0054ECAC mov eax, [eax+0x08]
    W32(c.esp + 0x7Cu, c.eax);  // 0054ECAF mov [esp+0x7C], eax
    c.eax = R32(c.esp + 0x58u);  // 0054ECB3 mov eax, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 0054ECB7 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x6Cu, c.ecx);  // 0054ECBC mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 0054ECC0 mov [esp+0x70], edx
    if (int32_t(ua) == 0) {  // 0054ECC4 jnbe 0x0054ECD2
        Push(c, c.ebx);  // 0054ECC6 push ebx
        Push(c, 0x1u);  // 0054ECC7 push 0x01
        c.ecx = c.esp + 0x50u;  // 0054ECC9 lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x0054ECD2);  // 0054ECCD call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x48u);  // 0054ECD2 mov ecx, [esp+0x48]
    c.edx = R32(c.ecx);  // 0054ECD6 mov edx, [ecx]
    Push(c, c.edx);  // 0054ECD8 push edx
    c.eax = c.esp + 0x88u;  // 0054ECD9 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0054ECE0 push eax
    CallAt(c, R32(0x922B20u), 0x0054ECE7);  // 0054ECE1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054ECE7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0054ECE9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0054ECEC mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0054ECEF add esp, 0x08
    W32(c.esp + 0x30u, c.ecx);  // 0054ECF2 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x6Cu;  // 0054ECF6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0054ECFA push ecx
    W32(c.esp + 0x38u, c.edx);  // 0054ECFB mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 0054ECFF lea edx, [esp+0x34]
    Push(c, c.edx);  // 0054ED03 push edx
    W32(c.esp + 0x40u, c.eax);  // 0054ED04 mov [esp+0x40], eax
    c.eax = c.esp + 0x24u;  // 0054ED08 lea eax, [esp+0x24]
    Push(c, 0x8040E0u);  // 0054ED0C push 0x8040E0
    Push(c, c.eax);  // 0054ED11 push eax
    CallAt(c, 0x0011D890, 0x0054ED17);  // 0054ED12 call 0x0011D890
    c.edx = R32(c.esi);  // 0054ED17 mov edx, [esi]
    c.esp = c.esp + 0x8u;  // 0054ED19 add esp, 0x08
    Push(c, c.eax);  // 0054ED1C push eax
    c.ecx = c.esp + 0x54u;  // 0054ED1D lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0054ED21 push ecx
    Push(c, c.ecx);  // 0054ED22 push ecx
    c.eax = c.esp;  // 0054ED23 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0054ED25 mov [esp+0x38], esp
    Push(c, 0x546C60u);  // 0054ED29 push 0x546C60
    Push(c, 0x0u);  // 0054ED2E push 0x00
    Push(c, 0x0u);  // 0054ED30 push 0x00
    Push(c, 0x0u);  // 0054ED32 push 0x00
    Push(c, 0x0u);  // 0054ED34 push 0x00
    W32(c.eax, c.edx);  // 0054ED36 mov [eax], edx
    CallAt(c, 0x00565C10, 0x0054ED3D);  // 0054ED38 call 0x00565C10
    c.eax = R32(0x921E04u);  // 0054ED3D mov eax, [0x00921E04]
    c.esp = c.esp + 0x28u;  // 0054ED42 add esp, 0x28
    if (c.eax != 0) {  // 0054ED47 jz 0x0054ED4E
        c.esi = c.eax + 0x4u;  // 0054ED49 lea esi, [eax+0x04]
        goto loc_0054ED50;  // 0054ED4C jmp 0x0054ED50
    }
    c.esi = 0u;  // 0054ED4E xor esi, esi
loc_0054ED50:
    c.eax = R32(c.esp + 0x44u);  // 0054ED50 mov eax, [esp+0x44]
    if (int32_t(c.eax) == 0) {  // 0054ED56 jnbe 0x0054ED64
        Push(c, c.ebx);  // 0054ED58 push ebx
        Push(c, 0x1u);  // 0054ED59 push 0x01
        c.ecx = c.esp + 0x44u;  // 0054ED5B lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x0054ED64);  // 0054ED5F call 0x00015A90
    }
    c.eax = R32(c.esp + 0x3Cu);  // 0054ED64 mov eax, [esp+0x3C]
    c.ecx = R32(c.eax);  // 0054ED68 mov ecx, [eax]
    Push(c, c.ecx);  // 0054ED6A push ecx
    c.edx = c.esp + 0x94u;  // 0054ED6B lea edx, [esp+0x94]
    Push(c, c.edx);  // 0054ED72 push edx
    CallAt(c, R32(0x922BA0u), 0x0054ED79);  // 0054ED73 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0054ED79 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0054ED7B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0054ED7E mov eax, [eax+0x08]
    W32(c.esp + 0x7Cu, c.eax);  // 0054ED81 mov [esp+0x7C], eax
    c.eax = R32(c.esp + 0x4Cu);  // 0054ED85 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 0054ED89 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x6Cu, c.ecx);  // 0054ED8E mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 0054ED92 mov [esp+0x70], edx
    if (int32_t(ua) == 0) {  // 0054ED96 jnbe 0x0054EDA4
        Push(c, c.ebx);  // 0054ED98 push ebx
        Push(c, 0x1u);  // 0054ED99 push 0x01
        c.ecx = c.esp + 0x44u;  // 0054ED9B lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x0054EDA4);  // 0054ED9F call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0054EDA4 mov ecx, [esp+0x3C]
    c.edx = R32(c.ecx);  // 0054EDA8 mov edx, [ecx]
    Push(c, c.edx);  // 0054EDAA push edx
    c.eax = c.esp + 0x88u;  // 0054EDAB lea eax, [esp+0x88]
    Push(c, c.eax);  // 0054EDB2 push eax
    CallAt(c, R32(0x922B20u), 0x0054EDB9);  // 0054EDB3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054EDB9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0054EDBB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0054EDBE mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0054EDC1 add esp, 0x08
    W32(c.esp + 0x30u, c.ecx);  // 0054EDC4 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x6Cu;  // 0054EDC8 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0054EDCC push ecx
    W32(c.esp + 0x38u, c.edx);  // 0054EDCD mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 0054EDD1 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0054EDD5 push edx
    W32(c.esp + 0x40u, c.eax);  // 0054EDD6 mov [esp+0x40], eax
    c.eax = c.esp + 0x24u;  // 0054EDDA lea eax, [esp+0x24]
    Push(c, 0x8040D0u);  // 0054EDDE push 0x8040D0
    Push(c, c.eax);  // 0054EDE3 push eax
    CallAt(c, 0x0011D890, 0x0054EDE9);  // 0054EDE4 call 0x0011D890
    c.edx = R32(c.esi);  // 0054EDE9 mov edx, [esi]
    c.esp = c.esp + 0x8u;  // 0054EDEB add esp, 0x08
    Push(c, c.eax);  // 0054EDEE push eax
    c.ecx = c.esp + 0x48u;  // 0054EDEF lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0054EDF3 push ecx
    Push(c, c.ecx);  // 0054EDF4 push ecx
    c.eax = c.esp;  // 0054EDF5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0054EDF7 mov [esp+0x38], esp
    Push(c, 0x546C60u);  // 0054EDFB push 0x546C60
    Push(c, 0x0u);  // 0054EE00 push 0x00
    Push(c, 0x0u);  // 0054EE02 push 0x00
    Push(c, 0x0u);  // 0054EE04 push 0x00
    Push(c, 0x0u);  // 0054EE06 push 0x00
    W32(c.eax, c.edx);  // 0054EE08 mov [eax], edx
    CallAt(c, 0x00565C10, 0x0054EE0F);  // 0054EE0A call 0x00565C10
    c.eax = R32(0x921E04u);  // 0054EE0F mov eax, [0x00921E04]
    c.esp = c.esp + 0x28u;  // 0054EE14 add esp, 0x28
    if (c.eax != 0) {  // 0054EE19 jz 0x0054EE20
        c.ecx = c.eax + 0x4u;  // 0054EE1B lea ecx, [eax+0x04]
        goto loc_0054EE22;  // 0054EE1E jmp 0x0054EE22
    }
    c.ecx = 0u;  // 0054EE20 xor ecx, ecx
loc_0054EE22:
    c.eax = c.esp + 0x78u;  // 0054EE22 lea eax, [esp+0x78]
    Push(c, c.eax);  // 0054EE26 push eax
    Push(c, c.ecx);  // 0054EE27 push ecx
    c.ecx = R32(c.ecx);  // 0054EE28 mov ecx, [ecx]
    c.eax = c.esp;  // 0054EE2A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054EE2C mov [esp+0x24], esp
    Push(c, 0x549C70u);  // 0054EE30 push 0x549C70
    Push(c, 0x0u);  // 0054EE35 push 0x00
    Push(c, 0x0u);  // 0054EE37 push 0x00
    Push(c, 0x0u);  // 0054EE39 push 0x00
    Push(c, 0x0u);  // 0054EE3B push 0x00
    W32(c.eax, c.ecx);  // 0054EE3D mov [eax], ecx
    CallAt(c, 0x004B1850, 0x0054EE44);  // 0054EE3F call 0x004B1850
    c.eax = R32(0x921E04u);  // 0054EE44 mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0054EE49 add esp, 0x1C
    if (c.eax != 0) {  // 0054EE4E jz 0x0054EE55
        c.ecx = c.eax + 0x4u;  // 0054EE50 lea ecx, [eax+0x04]
        goto loc_0054EE57;  // 0054EE53 jmp 0x0054EE57
    }
    c.ecx = 0u;  // 0054EE55 xor ecx, ecx
loc_0054EE57:
    c.edx = c.esp + 0x54u;  // 0054EE57 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0054EE5B push edx
    Push(c, c.ecx);  // 0054EE5C push ecx
    c.ecx = R32(c.ecx);  // 0054EE5D mov ecx, [ecx]
    c.eax = c.esp;  // 0054EE5F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054EE61 mov [esp+0x24], esp
    Push(c, 0x53B860u);  // 0054EE65 push 0x53B860
    Push(c, 0x0u);  // 0054EE6A push 0x00
    Push(c, 0x0u);  // 0054EE6C push 0x00
    Push(c, 0x0u);  // 0054EE6E push 0x00
    Push(c, 0x0u);  // 0054EE70 push 0x00
    W32(c.eax, c.ecx);  // 0054EE72 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x0054EE79);  // 0054EE74 call 0x004B1850
    c.eax = R32(0x921E04u);  // 0054EE79 mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0054EE7E add esp, 0x1C
    if (c.eax != 0) {  // 0054EE83 jz 0x0054EE8A
        c.ecx = c.eax + 0x4u;  // 0054EE85 lea ecx, [eax+0x04]
        goto loc_0054EE8C;  // 0054EE88 jmp 0x0054EE8C
    }
    c.ecx = 0u;  // 0054EE8A xor ecx, ecx
loc_0054EE8C:
    c.edx = c.esp + 0x48u;  // 0054EE8C lea edx, [esp+0x48]
    Push(c, c.edx);  // 0054EE90 push edx
    Push(c, c.ecx);  // 0054EE91 push ecx
    c.ecx = R32(c.ecx);  // 0054EE92 mov ecx, [ecx]
    c.eax = c.esp;  // 0054EE94 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054EE96 mov [esp+0x24], esp
    Push(c, 0x53B860u);  // 0054EE9A push 0x53B860
    Push(c, 0x0u);  // 0054EE9F push 0x00
    Push(c, 0x0u);  // 0054EEA1 push 0x00
    Push(c, 0x0u);  // 0054EEA3 push 0x00
    Push(c, 0x0u);  // 0054EEA5 push 0x00
    W32(c.eax, c.ecx);  // 0054EEA7 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x0054EEAE);  // 0054EEA9 call 0x004B1850
    c.eax = R32(0x921E04u);  // 0054EEAE mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0054EEB3 add esp, 0x1C
    if (c.eax != 0) {  // 0054EEB8 jz 0x0054EEBF
        c.ecx = c.eax + 0x4u;  // 0054EEBA lea ecx, [eax+0x04]
        goto loc_0054EEC1;  // 0054EEBD jmp 0x0054EEC1
    }
    c.ecx = 0u;  // 0054EEBF xor ecx, ecx
loc_0054EEC1:
    c.edx = c.esp + 0x3Cu;  // 0054EEC1 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0054EEC5 push edx
    Push(c, c.ecx);  // 0054EEC6 push ecx
    c.ecx = R32(c.ecx);  // 0054EEC7 mov ecx, [ecx]
    c.eax = c.esp;  // 0054EEC9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054EECB mov [esp+0x24], esp
    Push(c, 0x53B860u);  // 0054EECF push 0x53B860
    Push(c, 0x0u);  // 0054EED4 push 0x00
    Push(c, 0x0u);  // 0054EED6 push 0x00
    Push(c, 0x0u);  // 0054EED8 push 0x00
    Push(c, 0x0u);  // 0054EEDA push 0x00
    W32(c.eax, c.ecx);  // 0054EEDC mov [eax], ecx
    CallAt(c, 0x004B1850, 0x0054EEE3);  // 0054EEDE call 0x004B1850
    c.eax = R32(0x921E04u);  // 0054EEE3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0054EEE8 add esp, 0x1C
    if (c.eax != 0) {  // 0054EEED jz 0x0054EEF4
        c.ecx = c.eax + 0x4u;  // 0054EEEF lea ecx, [eax+0x04]
        goto loc_0054EEF6;  // 0054EEF2 jmp 0x0054EEF6
    }
    c.ecx = 0u;  // 0054EEF4 xor ecx, ecx
loc_0054EEF6:
    c.edx = c.esp + 0x78u;  // 0054EEF6 lea edx, [esp+0x78]
    Push(c, c.edx);  // 0054EEFA push edx
    Push(c, c.ecx);  // 0054EEFB push ecx
    c.ecx = R32(c.ecx);  // 0054EEFC mov ecx, [ecx]
    c.eax = c.esp;  // 0054EEFE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054EF00 mov [esp+0x24], esp
    Push(c, 0x53B860u);  // 0054EF04 push 0x53B860
    Push(c, 0x0u);  // 0054EF09 push 0x00
    Push(c, 0x0u);  // 0054EF0B push 0x00
    Push(c, 0x0u);  // 0054EF0D push 0x00
    Push(c, 0x0u);  // 0054EF0F push 0x00
    W32(c.eax, c.ecx);  // 0054EF11 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x0054EF18);  // 0054EF13 call 0x004B1850
    c.eax = R32(0x921E04u);  // 0054EF18 mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0054EF1D add esp, 0x1C
    if (c.eax != 0) {  // 0054EF22 jz 0x0054EF29
        c.eax = c.eax + 0x4u;  // 0054EF24 add eax, 0x04
        goto loc_0054EF2B;  // 0054EF27 jmp 0x0054EF2B
    }
    c.eax = 0u;  // 0054EF29 xor eax, eax
loc_0054EF2B:
    c.esi = R32(c.eax);  // 0054EF2B mov esi, [eax]
    c.edx = c.esp + 0x1Cu;  // 0054EF2D lea edx, [esp+0x1C]
    Push(c, 0x8040C4u);  // 0054EF31 push 0x8040C4
    Push(c, c.edx);  // 0054EF36 push edx
    CallAt(c, 0x0011D890, 0x0054EF3C);  // 0054EF37 call 0x0011D890
    Push(c, 0x14u);  // 0054EF3C push 0x14
    c.ebx = c.eax;  // 0054EF3E mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0054EF46);  // 0054EF40 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0054EF46 add esp, 0x0C
    ua = c.eax;
    c.ebp = 0x546D40u;  // 0054EF4B mov ebp, 0x546D40
    if (ua != 0) {  // 0054EF50 jz 0x0054EF68
        W32(c.eax, 0x7F4A88u);  // 0054EF52 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, c.ebp);  // 0054EF58 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0054EF5B mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0054EF5E mov [eax+0x0C], edi
        c.ecx = R32(c.ebx);  // 0054EF61 mov ecx, [ebx]
        W32(c.eax + 0x10u, c.ecx);  // 0054EF63 mov [eax+0x10], ecx
        goto loc_0054EF6A;  // 0054EF66 jmp 0x0054EF6A
    }
    c.eax = 0u;  // 0054EF68 xor eax, eax
loc_0054EF6A:
    Push(c, 0x0u);  // 0054EF6A push 0x00
    Push(c, c.eax);  // 0054EF6C push eax
    Push(c, c.esi);  // 0054EF6D push esi
    Push(c, 0x0u);  // 0054EF6E push 0x00
    Push(c, 0x0u);  // 0054EF70 push 0x00
    Push(c, 0x0u);  // 0054EF72 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054EF7A);  // 0054EF74 call [0x0092216C]
    Push(c, 0xCu);  // 0054EF7A push 0x0C
    CallAt(c, R32(0x922928u), 0x0054EF82);  // 0054EF7C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054EF82 add esp, 0x1C
    if (c.eax != 0) {  // 0054EF87 jz 0x0054EF9B
        W32(c.eax, 0x7F5BA0u);  // 0054EF89 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5326B0u);  // 0054EF8F mov dword ptr [eax+0x04], 0x5326B0
        W32(c.eax + 0x8u, c.edi);  // 0054EF96 mov [eax+0x08], edi
        goto loc_0054EF9D;  // 0054EF99 jmp 0x0054EF9D
    }
    c.eax = 0u;  // 0054EF9B xor eax, eax
loc_0054EF9D:
    Push(c, 0x0u);  // 0054EF9D push 0x00
    Push(c, c.eax);  // 0054EF9F push eax
    Push(c, c.edi);  // 0054EFA0 push edi
    Push(c, 0x0u);  // 0054EFA1 push 0x00
    Push(c, 0x0u);  // 0054EFA3 push 0x00
    Push(c, 0x0u);  // 0054EFA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054EFAD);  // 0054EFA7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054EFAD add esp, 0x18
    c.eax = 0xD4730582u;  // 0054EFB0 mov eax, 0xD4730582
    Push(c, c.eax);  // 0054EFB5 push eax
    Push(c, c.ecx);  // 0054EFB6 push ecx
    c.eax = c.esp;  // 0054EFB7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054EFB9 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0054EFBD mov [eax], edi
    CallAt(c, 0x0011E570, 0x0054EFC4);  // 0054EFBF call 0x0011E570
    c.eax = R32(0x921E04u);  // 0054EFC4 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0054EFC9 add esp, 0x08
    if (c.eax != 0) {  // 0054EFCE jz 0x0054EFD5
        c.eax = c.eax + 0x4u;  // 0054EFD0 add eax, 0x04
        goto loc_0054EFD7;  // 0054EFD3 jmp 0x0054EFD7
    }
    c.eax = 0u;  // 0054EFD5 xor eax, eax
loc_0054EFD7:
    c.esi = R32(c.eax);  // 0054EFD7 mov esi, [eax]
    c.edx = c.esp + 0x1Cu;  // 0054EFD9 lea edx, [esp+0x1C]
    Push(c, 0x8040C4u);  // 0054EFDD push 0x8040C4
    Push(c, c.edx);  // 0054EFE2 push edx
    CallAt(c, 0x0011D890, 0x0054EFE8);  // 0054EFE3 call 0x0011D890
    Push(c, 0x14u);  // 0054EFE8 push 0x14
    c.ebx = c.eax;  // 0054EFEA mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0054EFF2);  // 0054EFEC call [0x00922928]
    c.edi = R32(c.esp + 0x38u);  // 0054EFF2 mov edi, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 0054EFF6 add esp, 0x0C
    if (c.eax != 0) {  // 0054EFFB jz 0x0054F013
        W32(c.eax, 0x7F4A88u);  // 0054EFFD mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, c.ebp);  // 0054F003 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0054F006 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0054F009 mov [eax+0x0C], edi
        c.ecx = R32(c.ebx);  // 0054F00C mov ecx, [ebx]
        W32(c.eax + 0x10u, c.ecx);  // 0054F00E mov [eax+0x10], ecx
        goto loc_0054F015;  // 0054F011 jmp 0x0054F015
    }
    c.eax = 0u;  // 0054F013 xor eax, eax
loc_0054F015:
    Push(c, 0x0u);  // 0054F015 push 0x00
    Push(c, c.eax);  // 0054F017 push eax
    Push(c, c.esi);  // 0054F018 push esi
    Push(c, 0x0u);  // 0054F019 push 0x00
    Push(c, 0x0u);  // 0054F01B push 0x00
    Push(c, 0x0u);  // 0054F01D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F025);  // 0054F01F call [0x0092216C]
    Push(c, 0xCu);  // 0054F025 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054F02D);  // 0054F027 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054F02D add esp, 0x1C
    if (c.eax != 0) {  // 0054F032 jz 0x0054F046
        W32(c.eax, 0x7F5BA0u);  // 0054F034 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5326B0u);  // 0054F03A mov dword ptr [eax+0x04], 0x5326B0
        W32(c.eax + 0x8u, c.edi);  // 0054F041 mov [eax+0x08], edi
        goto loc_0054F048;  // 0054F044 jmp 0x0054F048
    }
    c.eax = 0u;  // 0054F046 xor eax, eax
loc_0054F048:
    Push(c, 0x0u);  // 0054F048 push 0x00
    Push(c, c.eax);  // 0054F04A push eax
    Push(c, c.edi);  // 0054F04B push edi
    Push(c, 0x0u);  // 0054F04C push 0x00
    Push(c, 0x0u);  // 0054F04E push 0x00
    Push(c, 0x0u);  // 0054F050 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F058);  // 0054F052 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054F058 add esp, 0x18
    c.eax = 0xD4730582u;  // 0054F05B mov eax, 0xD4730582
    Push(c, c.eax);  // 0054F060 push eax
    Push(c, c.ecx);  // 0054F061 push ecx
    c.eax = c.esp;  // 0054F062 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054F064 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0054F068 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0054F06F);  // 0054F06A call 0x0011E570
    c.eax = R32(0x921E04u);  // 0054F06F mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0054F074 add esp, 0x08
    if (c.eax != 0) {  // 0054F079 jz 0x0054F080
        c.eax = c.eax + 0x4u;  // 0054F07B add eax, 0x04
        goto loc_0054F082;  // 0054F07E jmp 0x0054F082
    }
    c.eax = 0u;  // 0054F080 xor eax, eax
loc_0054F082:
    c.esi = R32(c.eax);  // 0054F082 mov esi, [eax]
    c.edx = c.esp + 0x1Cu;  // 0054F084 lea edx, [esp+0x1C]
    Push(c, 0x8040C4u);  // 0054F088 push 0x8040C4
    Push(c, c.edx);  // 0054F08D push edx
    CallAt(c, 0x0011D890, 0x0054F093);  // 0054F08E call 0x0011D890
    Push(c, 0x14u);  // 0054F093 push 0x14
    c.ebx = c.eax;  // 0054F095 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0054F09D);  // 0054F097 call [0x00922928]
    c.edi = R32(c.esp + 0x2Cu);  // 0054F09D mov edi, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 0054F0A1 add esp, 0x0C
    if (c.eax != 0) {  // 0054F0A6 jz 0x0054F0BE
        W32(c.eax, 0x7F4A88u);  // 0054F0A8 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, c.ebp);  // 0054F0AE mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0054F0B1 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0054F0B4 mov [eax+0x0C], edi
        c.ecx = R32(c.ebx);  // 0054F0B7 mov ecx, [ebx]
        W32(c.eax + 0x10u, c.ecx);  // 0054F0B9 mov [eax+0x10], ecx
        goto loc_0054F0C0;  // 0054F0BC jmp 0x0054F0C0
    }
    c.eax = 0u;  // 0054F0BE xor eax, eax
loc_0054F0C0:
    Push(c, 0x0u);  // 0054F0C0 push 0x00
    Push(c, c.eax);  // 0054F0C2 push eax
    Push(c, c.esi);  // 0054F0C3 push esi
    Push(c, 0x0u);  // 0054F0C4 push 0x00
    Push(c, 0x0u);  // 0054F0C6 push 0x00
    Push(c, 0x0u);  // 0054F0C8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F0D0);  // 0054F0CA call [0x0092216C]
    Push(c, 0xCu);  // 0054F0D0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054F0D8);  // 0054F0D2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054F0D8 add esp, 0x1C
    if (c.eax != 0) {  // 0054F0DD jz 0x0054F0F1
        W32(c.eax, 0x7F5BA0u);  // 0054F0DF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5326B0u);  // 0054F0E5 mov dword ptr [eax+0x04], 0x5326B0
        W32(c.eax + 0x8u, c.edi);  // 0054F0EC mov [eax+0x08], edi
        goto loc_0054F0F3;  // 0054F0EF jmp 0x0054F0F3
    }
    c.eax = 0u;  // 0054F0F1 xor eax, eax
loc_0054F0F3:
    Push(c, 0x0u);  // 0054F0F3 push 0x00
    Push(c, c.eax);  // 0054F0F5 push eax
    Push(c, c.edi);  // 0054F0F6 push edi
    Push(c, 0x0u);  // 0054F0F7 push 0x00
    Push(c, 0x0u);  // 0054F0F9 push 0x00
    Push(c, 0x0u);  // 0054F0FB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F103);  // 0054F0FD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054F103 add esp, 0x18
    c.eax = 0xD4730582u;  // 0054F106 mov eax, 0xD4730582
    Push(c, c.eax);  // 0054F10B push eax
    Push(c, c.ecx);  // 0054F10C push ecx
    c.eax = c.esp;  // 0054F10D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054F10F mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0054F113 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0054F11A);  // 0054F115 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0054F11A mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0054F11F add esp, 0x08
    if (c.eax != 0) {  // 0054F124 jz 0x0054F12B
        c.eax = c.eax + 0x4u;  // 0054F126 add eax, 0x04
        goto loc_0054F12D;  // 0054F129 jmp 0x0054F12D
    }
    c.eax = 0u;  // 0054F12B xor eax, eax
loc_0054F12D:
    c.esi = R32(c.eax);  // 0054F12D mov esi, [eax]
    c.edx = c.esp + 0x1Cu;  // 0054F12F lea edx, [esp+0x1C]
    Push(c, 0x8040C4u);  // 0054F133 push 0x8040C4
    Push(c, c.edx);  // 0054F138 push edx
    CallAt(c, 0x0011D890, 0x0054F13E);  // 0054F139 call 0x0011D890
    Push(c, 0x14u);  // 0054F13E push 0x14
    c.ebx = c.eax;  // 0054F140 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0054F148);  // 0054F142 call [0x00922928]
    c.edi = R32(c.esp + 0x34u);  // 0054F148 mov edi, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 0054F14C add esp, 0x0C
    if (c.eax != 0) {  // 0054F151 jz 0x0054F169
        W32(c.eax, 0x7F4A88u);  // 0054F153 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, c.ebp);  // 0054F159 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0054F15C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0054F15F mov [eax+0x0C], edi
        c.ecx = R32(c.ebx);  // 0054F162 mov ecx, [ebx]
        W32(c.eax + 0x10u, c.ecx);  // 0054F164 mov [eax+0x10], ecx
        goto loc_0054F16B;  // 0054F167 jmp 0x0054F16B
    }
    c.eax = 0u;  // 0054F169 xor eax, eax
loc_0054F16B:
    Push(c, 0x0u);  // 0054F16B push 0x00
    Push(c, c.eax);  // 0054F16D push eax
    Push(c, c.esi);  // 0054F16E push esi
    Push(c, 0x0u);  // 0054F16F push 0x00
    Push(c, 0x0u);  // 0054F171 push 0x00
    Push(c, 0x0u);  // 0054F173 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F17B);  // 0054F175 call [0x0092216C]
    Push(c, 0xCu);  // 0054F17B push 0x0C
    CallAt(c, R32(0x922928u), 0x0054F183);  // 0054F17D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054F183 add esp, 0x1C
    if (c.eax != 0) {  // 0054F188 jz 0x0054F19C
        W32(c.eax, 0x7F5BA0u);  // 0054F18A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5326B0u);  // 0054F190 mov dword ptr [eax+0x04], 0x5326B0
        W32(c.eax + 0x8u, c.edi);  // 0054F197 mov [eax+0x08], edi
        goto loc_0054F19E;  // 0054F19A jmp 0x0054F19E
    }
    c.eax = 0u;  // 0054F19C xor eax, eax
loc_0054F19E:
    Push(c, 0x0u);  // 0054F19E push 0x00
    Push(c, c.eax);  // 0054F1A0 push eax
    Push(c, c.edi);  // 0054F1A1 push edi
    Push(c, 0x0u);  // 0054F1A2 push 0x00
    Push(c, 0x0u);  // 0054F1A4 push 0x00
    Push(c, 0x0u);  // 0054F1A6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F1AE);  // 0054F1A8 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054F1AE mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054F1B3 add esp, 0x18
    if (c.eax != 0) {  // 0054F1B8 jz 0x0054F1BF
        c.esi = c.eax + 0x4u;  // 0054F1BA lea esi, [eax+0x04]
        goto loc_0054F1C1;  // 0054F1BD jmp 0x0054F1C1
    }
    c.esi = 0u;  // 0054F1BF xor esi, esi
loc_0054F1C1:
    c.edx = c.esp + 0x1Cu;  // 0054F1C1 lea edx, [esp+0x1C]
    Push(c, 0x8040B8u);  // 0054F1C5 push 0x8040B8
    Push(c, c.edx);  // 0054F1CA push edx
    CallAt(c, 0x0011D890, 0x0054F1D0);  // 0054F1CB call 0x0011D890
    c.esp = c.esp + 0x8u;  // 0054F1D0 add esp, 0x08
    Push(c, c.eax);  // 0054F1D3 push eax
    c.eax = c.esp + 0x64u;  // 0054F1D4 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0054F1D8 push eax
    Push(c, c.ecx);  // 0054F1D9 push ecx
    c.ecx = R32(c.esi);  // 0054F1DA mov ecx, [esi]
    c.eax = c.esp;  // 0054F1DC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0054F1DE mov [esp+0x30], esp
    Push(c, 0x546E40u);  // 0054F1E2 push 0x546E40
    Push(c, 0x0u);  // 0054F1E7 push 0x00
    Push(c, 0x0u);  // 0054F1E9 push 0x00
    Push(c, 0x0u);  // 0054F1EB push 0x00
    Push(c, 0x0u);  // 0054F1ED push 0x00
    W32(c.eax, c.ecx);  // 0054F1EF mov [eax], ecx
    CallAt(c, 0x00565CA0, 0x0054F1F6);  // 0054F1F1 call 0x00565CA0
    c.edi = R32(c.esp + 0x88u);  // 0054F1F6 mov edi, [esp+0x88]
    c.eax = 0u;  // 0054F1FD xor eax, eax
    c.esp = c.esp + 0x20u;  // 0054F1FF add esp, 0x20
    c.esi = 0u;  // 0054F202 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 0054F206 setnle al
    if (c.eax == 0) goto loc_0054F273;  // 0054F20B jz 0x0054F273
    c.ebp = 0x532840u;  // 0054F20D mov ebp, 0x532840
loc_0054F212:
    if (c.esi >= c.edi) {  // 0054F214 jb 0x0054F22B
        c.eax = c.esi + 0x1u;  // 0054F216 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0054F219 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0054F21C push ecx
        Push(c, c.eax);  // 0054F21D push eax
        c.ecx = c.esp + 0x68u;  // 0054F21E lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x0054F227);  // 0054F222 call 0x00015A90
        c.edi = R32(c.esp + 0x68u);  // 0054F227 mov edi, [esp+0x68]
    }
    c.edx = R32(c.esp + 0x60u);  // 0054F22B mov edx, [esp+0x60]
    c.ebx = R32(c.edx + c.esi * 4);  // 0054F22F mov ebx, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 0054F232 lea eax, [edx+esi*4]
    Push(c, 0xCu);  // 0054F235 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054F23D);  // 0054F237 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054F23D add esp, 0x04
    if (c.eax != 0) {  // 0054F242 jz 0x0054F252
        W32(c.eax, 0x7F5BA0u);  // 0054F244 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0054F24A mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.ebx);  // 0054F24D mov [eax+0x08], ebx
        goto loc_0054F254;  // 0054F250 jmp 0x0054F254
    }
    c.eax = 0u;  // 0054F252 xor eax, eax
loc_0054F254:
    Push(c, 0x0u);  // 0054F254 push 0x00
    Push(c, c.eax);  // 0054F256 push eax
    Push(c, c.ebx);  // 0054F257 push ebx
    Push(c, 0x0u);  // 0054F258 push 0x00
    Push(c, 0x0u);  // 0054F25A push 0x00
    Push(c, 0x0u);  // 0054F25C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F264);  // 0054F25E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054F264 add esp, 0x18
    c.esi = c.esi + 1u;  // 0054F267 inc esi
    c.eax = 0u;  // 0054F268 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0054F26C setl al
    if (c.eax != 0) goto loc_0054F212;  // 0054F271 jnz 0x0054F212
loc_0054F273:
    c.eax = R32(0x921E04u);  // 0054F273 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054F27A jz 0x0054F281
        c.ecx = c.eax + 0x4u;  // 0054F27C lea ecx, [eax+0x04]
        goto loc_0054F283;  // 0054F27F jmp 0x0054F283
    }
    c.ecx = 0u;  // 0054F281 xor ecx, ecx
loc_0054F283:
    c.eax = 0x6F5F7F2Au;  // 0054F283 mov eax, 0x6F5F7F2A
    Push(c, c.eax);  // 0054F288 push eax
    Push(c, c.ecx);  // 0054F289 push ecx
    c.ecx = R32(c.ecx);  // 0054F28A mov ecx, [ecx]
    c.eax = c.esp;  // 0054F28C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054F28E mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0054F292 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0054F299);  // 0054F294 call 0x0011E570
    c.eax = R32(c.esp + 0x68u);  // 0054F299 mov eax, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 0054F29D add esp, 0x08
    ua = c.eax;
    W8(c.esp + 0xA4u, uint8_t(0x3u));  // 0054F2A2 mov byte ptr [esp+0xA4], 0x03
    if (ua != 0) {  // 0054F2AA jz 0x0054F2B5
        Push(c, c.eax);  // 0054F2AC push eax
        CallAt(c, 0x002F5E10, 0x0054F2B2);  // 0054F2AD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054F2B2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x78u);  // 0054F2B5 mov eax, [esp+0x78]
    ua = c.eax;
    W8(c.esp + 0xA4u, uint8_t(0x2u));  // 0054F2BB mov byte ptr [esp+0xA4], 0x02
    if (ua != 0) {  // 0054F2C3 jz 0x0054F2CE
        Push(c, c.eax);  // 0054F2C5 push eax
        CallAt(c, 0x002F5E10, 0x0054F2CB);  // 0054F2C6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054F2CB add esp, 0x04
    }
    c.edx = R32(c.esp + 0x3Cu);  // 0054F2CE mov edx, [esp+0x3C]
    Push(c, c.edx);  // 0054F2D2 push edx
    W8(c.esp + 0xA8u, uint8_t(0x1u));  // 0054F2D3 mov byte ptr [esp+0xA8], 0x01
    CallAt(c, 0x002F5E10, 0x0054F2E0);  // 0054F2DB call 0x002F5E10
    c.eax = R32(c.esp + 0x4Cu);  // 0054F2E0 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 0054F2E4 push eax
    W8(c.esp + 0xACu, uint8_t(0x0u));  // 0054F2E5 mov byte ptr [esp+0xAC], 0x00
    CallAt(c, 0x002F5E10, 0x0054F2F2);  // 0054F2ED call 0x002F5E10
    c.ecx = R32(c.esp + 0x5Cu);  // 0054F2F2 mov ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0054F2F6 push ecx
    W32(c.esp + 0xB0u, 0xFFFFFFFFu);  // 0054F2F7 mov dword ptr [esp+0xB0], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x0054F307);  // 0054F302 call 0x002F5E10
    c.ecx = R32(c.esp + 0xA8u);  // 0054F307 mov ecx, [esp+0xA8]
    c.esp = c.esp + 0xCu;  // 0054F30E add esp, 0x0C
    c.edi = Pop(c);  // 0054F311 pop edi
    c.esi = Pop(c);  // 0054F312 pop esi
    c.ebp = Pop(c);  // 0054F313 pop ebp
    W32(c.fs_base, c.ecx);  // 0054F314 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054F31B pop ebx
    c.esp = c.esp + 0x98u;  // 0054F31C add esp, 0x98
    return Ret(c);  // 0054F322 ret
}

// BroLvl_kasserine_Event3Part2 (00558EC0): calls the script interface's GScr_GetEntArray ("ev03_cowardice_warning_trigger01"), Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev03_cowardice_fail_trigger01"), Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev04_cowardice_warning_trigger00"), the script interface's GScr_GetEntArray ("ev04_cowardice_fail_trigger00"), the script interface's GScr_GetEntArray ("ev04_cowardice_fail_trigger00b"), the script interface's GScr_GetEntArray ("ev01_cowardice_warning_trigger"), the script interface's GScr_GetEntArray ("ev01_cowardice_fail_trigger"), the script interface's GScr_GetEntArray ("ev04_cowardice_warning_trigger02"), the script interface's GScr_GetEntArray ("ev04_cowardice_fail_trigger02"), Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_SetEntVar, the script interface's GScr_GetEntArray ("zone03_unloading_preventer_clip"), BroScr_TriggerOff, the script interface's GScr_ConnectPaths, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("friendly_chain_2400"), BroLvl_kassrine_TriggerOn_WaitTill, the script interface's GScr_GetEntArray ("ev05_first_room_baddies_trigger"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_TriggerOn, the script interface's GScr_DisconnectPaths, Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev05_first_flood_spawner"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev05_first_kill_spawner"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev05_initial_battle_cleared_checker_new_way", "axis"), BroScr_WaitUntilTeamNotTouchingCall, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("friendly_chain_2600"), BroLvl_kassrine_TriggerOn_WaitTill, the script interface's GScr_GetEntArray ("friendly_chain_2650"), BroLvl_kassrine_TriggerOn_WaitTill, the script interface's GScr_GetEntArray ("friendly_chain_2700"), BroLvl_kassrine_TriggerOn_WaitTill, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("friendly_chain_2800"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev05_house_kill_spawner"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev05_from_hills_flood_spawner"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev05_flood_spawner_switcher"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev05_flood_spawner_switcher"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("friendly_chain_3200"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("friendly_chain_2800"), BroLvl_kassrine_TriggerOn_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_MoveFriendlyChainTrigger (3 times), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev05_first_ledge_delete_baddies"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("friendly_chain_3100"), BroLvl_kassrine_TriggerOn_WaitTill, a tail jump to 0x559F44, the script interface's ScrIface_Alloc, a tail jump to 0x559F8B, the script interface's Scr_CreateThread, BroScr_DeleteFriendlyChainTrigger (3 times), the script interface's GScr_GetEntArray ("friendly_chain_3200"), BroLvl_kassrine_TriggerOn_WaitTill, the script interface's GScr_GetEntArray ("friendly_chain_3300"), BroLvl_kassrine_TriggerOn_WaitTill, a tail jump to 0x55A0B9, the script interface's ScrIface_Alloc, a tail jump to 0x55A0DE, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev06_rear_guard_flood_spawner"), the script interface's ScrIface_Alloc, a tail jump to 0x55A151, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev05_rear_guard_killspawner"), the script interface's ScrIface_Alloc, a tail jump to 0x55A1AE, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("friendly_chain_3400"), BroLvl_kassrine_TriggerOn_WaitTill, the script interface's GScr_GetEntArray ("ev05_rear_guard_last_battle_checker", "axis"), BroScr_WaitUntilTeamNotTouchingCall, BroScr_KillSpawners, a tail jump to 0x55A2C8, the script interface's ScrIface_Alloc, a tail jump to 0x55A314, the script interface's Scr_CreateThread, Scr_Wait, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroScr_MoveFriendlyChainTrigger, Scr_Wait, the script interface's Scr_QueueNotify, Scr_WaitFrames, a tail jump to 0x55A3D4, the script interface's ScrIface_Alloc, a tail jump to 0x55A41B, the script interface's Scr_CreateThread, a tail jump to 0x55A43A, the script interface's ScrIface_Alloc, a tail jump to 0x55A45F, the script interface's Scr_CreateThread, a tail jump to 0x55A47E, the script interface's ScrIface_Alloc, a tail jump to 0x55A4A3, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("checkpoint5"), BroScr_TriggerOn, the script interface's Scr_QueueNotify (2 times), a tail jump to 0x55A577, the script interface's Scr_QueueNotify, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, a tail jump to 0x55A5B0, DynArray_Resize (2 times), the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "ev05_end_mg_buddies_gotonode0"), DynArray_Resize, Scr_StartThread_ent_ent_ent_KASSRINE, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroScr_DeleteFriendlyChainTrigger, a tail jump to 0x55A7A0, the script interface's ScrIface_Alloc, a tail jump to 0x55A7EC, the script interface's Scr_CreateThread, the script interface's Checkpoint_SetValue (2 times), DynArray_Resize, the script interface's ScrIface_Alloc, a tail jump to 0x55A85F, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, a tail jump to 0x55A8BE, the script interface's Scr_CreateThread, BroLvl_kassrine_Wait_QueueNotify, DynArray_Resize (2 times), the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrIface_Alloc, a tail jump to 0x55A9EA, the script interface's Scr_CreateThread, a tail jump to 0x55AA1C, the script interface's ScrIface_Alloc, a tail jump to 0x55AA41, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x2DAEFE40, 0x639E6AD3, 0x3F000000, 0x3E4CCCCD, 0x903F3474, 0x93C97595, 0xA55A4C0C, 0x5B5BA628, 0x42A40000, 0xC588E000, 0xC592D000, 0xD4843191, 0xD4853191); sets to 1 the bytes +0x10, +0x0C, +0x970 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_Event2Dialogue, BroScr_FloodSpawnerTriggerThink, BroScr_FloodSpawnerDeleteWatch, BroLvl_kasserine_Event5InitialBattleCleared, BroLvl_kasserine_Ev05FirstLedgeRoofy, BroLvl_kasserine_Event5Nebelwerfers, BroLvl_kasserine_GoToNodeUntilNear, BroLvl_kasserine_MimiCharge; in an SEH frame, its script strings released
void BroLvl_kasserine_Event3Part2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00558EC0 push 0xFFFFFFFF
    Push(c, 0x34B715u);  // 00558EC2 push 0x34B715
    c.eax = R32(c.fs_base);  // 00558EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00558ECD push eax
    W32(c.fs_base, c.esp);  // 00558ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00558ED5 sub esp, 0x24
    Push(c, c.ebx);  // 00558ED8 push ebx
    Push(c, c.ebp);  // 00558ED9 push ebp
    Push(c, c.esi);  // 00558EDA push esi
    Push(c, c.edi);  // 00558EDB push edi
    c.eax = R32(0x921E04u);  // 00558EDC mov eax, [0x00921E04]
    c.ebx = 0u;  // 00558EE1 xor ebx, ebx
    W32(c.esp + 0x10u, c.ebx);  // 00558EE3 mov [esp+0x10], ebx
    W8(c.eax + 0x970u, uint8_t((c.ebx & 0xFF)));  // 00558EE7 mov byte ptr [eax+0x970], bl
    c.ecx = R32(0x921E04u);  // 00558EED mov ecx, [0x00921E04]
    W32(c.ecx + 0x850u, c.ebx);  // 00558EF3 mov [ecx+0x850], ebx
    c.edx = R32(0x921E04u);  // 00558EF9 mov edx, [0x00921E04]
    W32(c.edx + 0x8F0u, c.ebx);  // 00558EFF mov [edx+0x8F0], ebx
    c.eax = R32(0x921E04u);  // 00558F05 mov eax, [0x00921E04]
    W8(c.eax + 0x938u, uint8_t((c.ebx & 0xFF)));  // 00558F0A mov byte ptr [eax+0x938], bl
    c.ecx = R32(0x921E04u);  // 00558F10 mov ecx, [0x00921E04]
    W8(c.ecx + 0x9A4u, uint8_t((c.ebx & 0xFF)));  // 00558F16 mov byte ptr [ecx+0x9A4], bl
    c.edx = R32(0x921E04u);  // 00558F1C mov edx, [0x00921E04]
    W8(c.edx + 0x945u, uint8_t((c.ebx & 0xFF)));  // 00558F22 mov byte ptr [edx+0x945], bl
    c.eax = R32(0x921E04u);  // 00558F28 mov eax, [0x00921E04]
    W8(c.eax + 0x920u, uint8_t((c.ebx & 0xFF)));  // 00558F2D mov byte ptr [eax+0x920], bl
    c.ecx = R32(0x921E04u);  // 00558F33 mov ecx, [0x00921E04]
    W8(c.ecx + 0x96Eu, uint8_t((c.ebx & 0xFF)));  // 00558F39 mov byte ptr [ecx+0x96E], bl
    c.edx = R32(0x921E04u);  // 00558F3F mov edx, [0x00921E04]
    Push(c, 0x804AE8u);  // 00558F45 push 0x804AE8
    c.ecx = c.esp + 0x18u;  // 00558F4A lea ecx, [esp+0x18]
    W8(c.edx + 0x960u, uint8_t((c.ebx & 0xFF)));  // 00558F4E mov byte ptr [edx+0x960], bl
    CallAt(c, 0x0011EB50, 0x00558F59);  // 00558F54 call 0x0011EB50
    Push(c, c.ebx);  // 00558F59 push ebx
    Push(c, c.ebx);  // 00558F5A push ebx
    Push(c, c.ebx);  // 00558F5B push ebx
    c.eax = c.esp + 0x20u;  // 00558F5C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00558F60 push 0xD786B4C
    Push(c, c.eax);  // 00558F65 push eax
    W32(c.esp + 0x50u, c.ebx);  // 00558F66 mov [esp+0x50], ebx
    CallAt(c, R32(0x9221C4u), 0x00558F70);  // 00558F6A call [0x009221C4]
    c.ecx = c.esp + 0x44u;  // 00558F70 lea ecx, [esp+0x44]
    Push(c, 0x8025C8u);  // 00558F74 push 0x8025C8
    Push(c, c.ecx);  // 00558F79 push ecx
    c.esi = c.eax;  // 00558F7A mov esi, eax
    CallAt(c, 0x0011D890, 0x00558F81);  // 00558F7C call 0x0011D890
    c.eax = R32(c.eax);  // 00558F81 mov eax, [eax]
    Push(c, c.eax);  // 00558F83 push eax
    Push(c, 0xE2A210CFu);  // 00558F84 push 0xE2A210CF
    Push(c, c.esi);  // 00558F89 push esi
    CallAt(c, R32(0x9221C0u), 0x00558F90);  // 00558F8A call [0x009221C0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00558F90 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 00558F93 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 00558F96 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 00558F9A mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00558FA3);  // 00558F9E call 0x0011D640
    Push(c, 0x804AC8u);  // 00558FA3 push 0x804AC8
    c.ecx = c.esp + 0x18u;  // 00558FA8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00558FB1);  // 00558FAC call 0x0011EB50
    Push(c, c.ebx);  // 00558FB1 push ebx
    Push(c, c.ebx);  // 00558FB2 push ebx
    Push(c, c.ebx);  // 00558FB3 push ebx
    c.edx = c.esp + 0x20u;  // 00558FB4 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00558FB8 push 0xD786B4C
    Push(c, c.edx);  // 00558FBD push edx
    W32(c.esp + 0x50u, 0x1u);  // 00558FBE mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x00558FCC);  // 00558FC6 call [0x009221C4]
    c.esi = c.eax;  // 00558FCC mov esi, eax
    c.eax = c.esp + 0x44u;  // 00558FCE lea eax, [esp+0x44]
    Push(c, 0x802618u);  // 00558FD2 push 0x802618
    Push(c, c.eax);  // 00558FD7 push eax
    CallAt(c, 0x0011D890, 0x00558FDD);  // 00558FD8 call 0x0011D890
    c.eax = R32(c.eax);  // 00558FDD mov eax, [eax]
    Push(c, c.eax);  // 00558FDF push eax
    Push(c, 0xE2A210CFu);  // 00558FE0 push 0xE2A210CF
    Push(c, c.esi);  // 00558FE5 push esi
    CallAt(c, R32(0x9221C0u), 0x00558FEC);  // 00558FE6 call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00558FEC add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 00558FEF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 00558FF3 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00558FFC);  // 00558FF7 call 0x0011D640
    Push(c, 0x804AA4u);  // 00558FFC push 0x804AA4
    c.ecx = c.esp + 0x18u;  // 00559001 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055900A);  // 00559005 call 0x0011EB50
    Push(c, c.ebx);  // 0055900A push ebx
    Push(c, c.ebx);  // 0055900B push ebx
    Push(c, c.ebx);  // 0055900C push ebx
    c.ecx = c.esp + 0x20u;  // 0055900D lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00559011 push 0xD786B4C
    Push(c, c.ecx);  // 00559016 push ecx
    W32(c.esp + 0x50u, 0x2u);  // 00559017 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x00559025);  // 0055901F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559025 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00559028 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0055902C mov edi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0055902E mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00559037);  // 00559032 call 0x0011D640
    Push(c, 0x80452Cu);  // 00559037 push 0x80452C
    c.ecx = c.esp + 0x18u;  // 0055903C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00559045);  // 00559040 call 0x0011EB50
    Push(c, c.ebx);  // 00559045 push ebx
    Push(c, c.ebx);  // 00559046 push ebx
    Push(c, c.ebx);  // 00559047 push ebx
    c.edx = c.esp + 0x20u;  // 00559048 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0055904C push 0xD786B4C
    Push(c, c.edx);  // 00559051 push edx
    W32(c.esp + 0x50u, 0x3u);  // 00559052 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221C4u), 0x00559060);  // 0055905A call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00559060 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00559063 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00559066 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0055906A mov ebp, eax
    W32(c.esp + 0x3Cu, c.esi);  // 0055906C mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x00559075);  // 00559070 call 0x0011D640
    Push(c, 0x804A84u);  // 00559075 push 0x804A84
    c.ecx = c.esp + 0x18u;  // 0055907A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00559083);  // 0055907E call 0x0011EB50
    Push(c, c.ebx);  // 00559083 push ebx
    Push(c, c.ebx);  // 00559084 push ebx
    Push(c, c.ebx);  // 00559085 push ebx
    c.eax = c.esp + 0x20u;  // 00559086 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0055908A push 0xD786B4C
    Push(c, c.eax);  // 0055908F push eax
    W32(c.esp + 0x50u, 0x4u);  // 00559090 mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221C4u), 0x0055909E);  // 00559098 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055909E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005590A1 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 005590A5 mov [esp+0x18], eax
    W32(c.esp + 0x3Cu, c.esi);  // 005590A9 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x005590B2);  // 005590AD call 0x0011D640
    Push(c, 0x804A64u);  // 005590B2 push 0x804A64
    c.ecx = c.esp + 0x18u;  // 005590B7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005590C0);  // 005590BB call 0x0011EB50
    Push(c, c.ebx);  // 005590C0 push ebx
    Push(c, c.ebx);  // 005590C1 push ebx
    Push(c, c.ebx);  // 005590C2 push ebx
    c.ecx = c.esp + 0x20u;  // 005590C3 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005590C7 push 0xD786B4C
    Push(c, c.ecx);  // 005590CC push ecx
    W32(c.esp + 0x50u, 0x5u);  // 005590CD mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221C4u), 0x005590DB);  // 005590D5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005590DB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005590DE lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 005590E2 mov [esp+0x1C], eax
    W32(c.esp + 0x3Cu, c.esi);  // 005590E6 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x005590EF);  // 005590EA call 0x0011D640
    Push(c, 0x804A48u);  // 005590EF push 0x804A48
    c.ecx = c.esp + 0x18u;  // 005590F4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005590FD);  // 005590F8 call 0x0011EB50
    Push(c, c.ebx);  // 005590FD push ebx
    Push(c, c.ebx);  // 005590FE push ebx
    Push(c, c.ebx);  // 005590FF push ebx
    c.edx = c.esp + 0x20u;  // 00559100 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00559104 push 0xD786B4C
    Push(c, c.edx);  // 00559109 push edx
    W32(c.esp + 0x50u, 0x6u);  // 0055910A mov dword ptr [esp+0x50], 0x06
    CallAt(c, R32(0x9221C4u), 0x00559118);  // 00559112 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559118 add esp, 0x14
    W32(c.esp + 0x20u, c.eax);  // 0055911B mov [esp+0x20], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0055911F mov [esp+0x3C], esi
    c.ecx = c.esp + 0x14u;  // 00559123 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0055912C);  // 00559127 call 0x0011D640
    Push(c, 0x804A24u);  // 0055912C push 0x804A24
    c.ecx = c.esp + 0x18u;  // 00559131 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055913A);  // 00559135 call 0x0011EB50
    Push(c, c.ebx);  // 0055913A push ebx
    Push(c, c.ebx);  // 0055913B push ebx
    Push(c, c.ebx);  // 0055913C push ebx
    c.eax = c.esp + 0x20u;  // 0055913D lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00559141 push 0xD786B4C
    Push(c, c.eax);  // 00559146 push eax
    W32(c.esp + 0x50u, 0x7u);  // 00559147 mov dword ptr [esp+0x50], 0x07
    CallAt(c, R32(0x9221C4u), 0x00559155);  // 0055914F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559155 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00559158 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.eax);  // 0055915C mov [esp+0x24], eax
    W32(c.esp + 0x3Cu, c.esi);  // 00559160 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x00559169);  // 00559164 call 0x0011D640
    Push(c, 0x804A04u);  // 00559169 push 0x804A04
    c.ecx = c.esp + 0x18u;  // 0055916E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00559177);  // 00559172 call 0x0011EB50
    Push(c, c.ebx);  // 00559177 push ebx
    Push(c, c.ebx);  // 00559178 push ebx
    Push(c, c.ebx);  // 00559179 push ebx
    c.ecx = c.esp + 0x20u;  // 0055917A lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0055917E push 0xD786B4C
    Push(c, c.ecx);  // 00559183 push ecx
    W32(c.esp + 0x50u, 0x8u);  // 00559184 mov dword ptr [esp+0x50], 0x08
    CallAt(c, R32(0x9221C4u), 0x00559192);  // 0055918C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559192 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00559195 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 00559199 mov [esp+0x28], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0055919D mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x005591A6);  // 005591A1 call 0x0011D640
    c.edx = c.esp + 0x30u;  // 005591A6 lea edx, [esp+0x30]
    Push(c, 0x8025C8u);  // 005591AA push 0x8025C8
    Push(c, c.edx);  // 005591AF push edx
    CallAt(c, 0x0011D890, 0x005591B5);  // 005591B0 call 0x0011D890
    c.eax = R32(c.eax);  // 005591B5 mov eax, [eax]
    Push(c, c.eax);  // 005591B7 push eax
    Push(c, 0xE2A210CFu);  // 005591B8 push 0xE2A210CF
    Push(c, c.edi);  // 005591BD push edi
    CallAt(c, R32(0x9221BCu), 0x005591C4);  // 005591BE call [0x009221BC]
    c.eax = c.esp + 0x44u;  // 005591C4 lea eax, [esp+0x44]
    Push(c, 0x802618u);  // 005591C8 push 0x802618
    Push(c, c.eax);  // 005591CD push eax
    CallAt(c, 0x0011D890, 0x005591D3);  // 005591CE call 0x0011D890
    c.eax = R32(c.eax);  // 005591D3 mov eax, [eax]
    Push(c, c.eax);  // 005591D5 push eax
    Push(c, 0xE2A210CFu);  // 005591D6 push 0xE2A210CF
    Push(c, c.ebp);  // 005591DB push ebp
    CallAt(c, R32(0x9221BCu), 0x005591E2);  // 005591DC call [0x009221BC]
    c.ecx = c.esp + 0x58u;  // 005591E2 lea ecx, [esp+0x58]
    Push(c, 0x802618u);  // 005591E6 push 0x802618
    Push(c, c.ecx);  // 005591EB push ecx
    CallAt(c, 0x0011D890, 0x005591F1);  // 005591EC call 0x0011D890
    c.eax = R32(c.eax);  // 005591F1 mov eax, [eax]
    c.edx = R32(c.esp + 0x48u);  // 005591F3 mov edx, [esp+0x48]
    Push(c, c.eax);  // 005591F7 push eax
    Push(c, 0xE2A210CFu);  // 005591F8 push 0xE2A210CF
    Push(c, c.edx);  // 005591FD push edx
    CallAt(c, R32(0x9221BCu), 0x00559204);  // 005591FE call [0x009221BC]
    c.eax = c.esp + 0x6Cu;  // 00559204 lea eax, [esp+0x6C]
    Push(c, 0x8025C8u);  // 00559208 push 0x8025C8
    Push(c, c.eax);  // 0055920D push eax
    CallAt(c, 0x0011D890, 0x00559213);  // 0055920E call 0x0011D890
    c.eax = R32(c.eax);  // 00559213 mov eax, [eax]
    c.ecx = R32(c.esp + 0x60u);  // 00559215 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x44u;  // 00559219 add esp, 0x44
    Push(c, c.eax);  // 0055921C push eax
    Push(c, 0xE2A210CFu);  // 0055921D push 0xE2A210CF
    Push(c, c.ecx);  // 00559222 push ecx
    CallAt(c, R32(0x9221BCu), 0x00559229);  // 00559223 call [0x009221BC]
    c.edx = c.esp + 0x3Cu;  // 00559229 lea edx, [esp+0x3C]
    Push(c, 0x802618u);  // 0055922D push 0x802618
    Push(c, c.edx);  // 00559232 push edx
    CallAt(c, 0x0011D890, 0x00559238);  // 00559233 call 0x0011D890
    c.eax = R32(c.eax);  // 00559238 mov eax, [eax]
    Push(c, c.eax);  // 0055923A push eax
    Push(c, 0xE2A210CFu);  // 0055923B push 0xE2A210CF
    c.eax = R32(c.esp + 0x3Cu);  // 00559240 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00559244 push eax
    CallAt(c, R32(0x9221BCu), 0x0055924B);  // 00559245 call [0x009221BC]
    c.ecx = c.esp + 0x50u;  // 0055924B lea ecx, [esp+0x50]
    Push(c, 0x8025C8u);  // 0055924F push 0x8025C8
    Push(c, c.ecx);  // 00559254 push ecx
    CallAt(c, 0x0011D890, 0x0055925A);  // 00559255 call 0x0011D890
    c.eax = R32(c.eax);  // 0055925A mov eax, [eax]
    c.edx = R32(c.esp + 0x4Cu);  // 0055925C mov edx, [esp+0x4C]
    Push(c, c.eax);  // 00559260 push eax
    Push(c, 0xE2A210CFu);  // 00559261 push 0xE2A210CF
    Push(c, c.edx);  // 00559266 push edx
    CallAt(c, R32(0x9221BCu), 0x0055926D);  // 00559267 call [0x009221BC]
    c.eax = c.esp + 0x64u;  // 0055926D lea eax, [esp+0x64]
    Push(c, 0x802618u);  // 00559271 push 0x802618
    Push(c, c.eax);  // 00559276 push eax
    CallAt(c, 0x0011D890, 0x0055927C);  // 00559277 call 0x0011D890
    c.eax = R32(c.eax);  // 0055927C mov eax, [eax]
    c.ecx = R32(c.esp + 0x64u);  // 0055927E mov ecx, [esp+0x64]
    Push(c, c.eax);  // 00559282 push eax
    Push(c, 0xE2A210CFu);  // 00559283 push 0xE2A210CF
    Push(c, c.ecx);  // 00559288 push ecx
    CallAt(c, R32(0x9221BCu), 0x0055928F);  // 00559289 call [0x009221BC]
    c.esp = c.esp + 0x48u;  // 0055928F add esp, 0x48
    Push(c, 0x8049E4u);  // 00559292 push 0x8049E4
    c.ecx = c.esp + 0x18u;  // 00559297 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005592A0);  // 0055929B call 0x0011EB50
    Push(c, c.ebx);  // 005592A0 push ebx
    Push(c, c.ebx);  // 005592A1 push ebx
    Push(c, c.ebx);  // 005592A2 push ebx
    c.edx = c.esp + 0x20u;  // 005592A3 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005592A7 push 0xD786B4C
    Push(c, c.edx);  // 005592AC push edx
    W32(c.esp + 0x50u, 0x9u);  // 005592AD mov dword ptr [esp+0x50], 0x09
    CallAt(c, R32(0x9221C4u), 0x005592BB);  // 005592B5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005592BB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005592BE lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005592C2 mov esi, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005592C4 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005592D1);  // 005592CC call 0x0011D640
    Push(c, c.ecx);  // 005592D1 push ecx
    c.eax = c.esp;  // 005592D2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005592D4 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 005592D8 mov [eax], esi
    CallAt(c, 0x0019B830, 0x005592DF);  // 005592DA call 0x0019B830
    Push(c, c.esi);  // 005592DF push esi
    CallAt(c, R32(0x922574u), 0x005592E6);  // 005592E0 call [0x00922574]
    c.esp = c.esp + 0x4u;  // 005592E6 add esp, 0x04
    c.ecx = c.esp;  // 005592E9 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005592EB mov [esp+0x34], esp
    Push(c, 0x8049DCu);  // 005592EF push 0x8049DC
    CallAt(c, 0x0011EB50, 0x005592F9);  // 005592F4 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 005592F9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005592FD push eax
    CallAt(c, 0x001AA3B0, 0x00559303);  // 005592FE call 0x001AA3B0
    c.ecx = R32(c.eax);  // 00559303 mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 00559305 mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.ecx);  // 0055930B mov [esp+0x18], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 0055930F mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 00559315 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00559319 push ecx
    Push(c, c.eax);  // 0055931A push eax
    CallAt(c, R32(0x922618u), 0x00559321);  // 0055931B call [0x00922618]
    c.eax = R32(0x921E04u);  // 00559321 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00559326 add esp, 0x10
    if (c.eax != c.ebx) {  // 0055932B jz 0x00559332
        c.eax = c.eax + 0x4u;  // 0055932D add eax, 0x04
        goto loc_00559334;  // 00559330 jmp 0x00559334
    }
    c.eax = 0u;  // 00559332 xor eax, eax
loc_00559334:
    c.edx = R32(c.eax);  // 00559334 mov edx, [eax]
    Push(c, 0xCu);  // 00559336 push 0x0C
    W32(c.esp + 0x18u, c.edx);  // 00559338 mov [esp+0x18], edx
    CallAt(c, R32(0x922928u), 0x00559342);  // 0055933C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00559342 add esp, 0x04
    if (c.eax != c.ebx) {  // 00559347 jz 0x0055935F
        c.ecx = R32(c.esp + 0x14u);  // 00559349 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F5BA0u);  // 0055934D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5490A0u);  // 00559353 mov dword ptr [eax+0x04], 0x5490A0
        W32(c.eax + 0x8u, c.ecx);  // 0055935A mov [eax+0x08], ecx
        goto loc_00559361;  // 0055935D jmp 0x00559361
    }
    c.eax = 0u;  // 0055935F xor eax, eax
loc_00559361:
    c.edx = R32(c.esp + 0x14u);  // 00559361 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 00559365 push ebx
    Push(c, c.eax);  // 00559366 push eax
    Push(c, c.edx);  // 00559367 push edx
    Push(c, c.ebx);  // 00559368 push ebx
    Push(c, c.ebx);  // 00559369 push ebx
    Push(c, c.ebx);  // 0055936A push ebx
    CallAt(c, R32(0x92216Cu), 0x00559371);  // 0055936B call [0x0092216C]
    Push(c, c.ebx);  // 00559371 push ebx
    CallAt(c, 0x0011E540, 0x00559377);  // 00559372 call 0x0011E540
    c.eax = R32(0x921E04u);  // 00559377 mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0055937C add esp, 0x1C
    if (c.eax != c.ebx) {  // 00559381 jz 0x00559388
        c.eax = c.eax + 0x4u;  // 00559383 add eax, 0x04
        goto loc_0055938A;  // 00559386 jmp 0x0055938A
    }
    c.eax = 0u;  // 00559388 xor eax, eax
loc_0055938A:
    c.eax = R32(c.eax);  // 0055938A mov eax, [eax]
    Push(c, 0x10u);  // 0055938C push 0x10
    W32(c.esp + 0x18u, c.eax);  // 0055938E mov [esp+0x18], eax
    CallAt(c, R32(0x922928u), 0x00559398);  // 00559392 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00559398 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055939D jz 0x005593B8
        c.ecx = R32(c.esp + 0x14u);  // 0055939F mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4ADCu);  // 005593A3 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x541810u);  // 005593A9 mov dword ptr [eax+0x04], 0x541810
        W32(c.eax + 0x8u, c.ecx);  // 005593B0 mov [eax+0x08], ecx
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 005593B3 mov byte ptr [eax+0x0C], bl
        goto loc_005593BA;  // 005593B6 jmp 0x005593BA
    }
    c.eax = 0u;  // 005593B8 xor eax, eax
loc_005593BA:
    c.edx = R32(c.esp + 0x14u);  // 005593BA mov edx, [esp+0x14]
    Push(c, c.ebx);  // 005593BE push ebx
    Push(c, c.eax);  // 005593BF push eax
    Push(c, c.edx);  // 005593C0 push edx
    Push(c, c.ebx);  // 005593C1 push ebx
    Push(c, c.ebx);  // 005593C2 push ebx
    Push(c, c.ebx);  // 005593C3 push ebx
    CallAt(c, R32(0x92216Cu), 0x005593CA);  // 005593C4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005593CA add esp, 0x18
    Push(c, 0x8049C8u);  // 005593CD push 0x8049C8
    c.ecx = c.esp + 0x18u;  // 005593D2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005593DB);  // 005593D6 call 0x0011EB50
    Push(c, c.ecx);  // 005593DB push ecx
    c.ecx = c.esp;  // 005593DC mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005593DE mov [esp+0x34], esp
    Push(c, 0x8049C0u);  // 005593E2 push 0x8049C0
    W32(c.esp + 0x44u, 0xAu);  // 005593E7 mov dword ptr [esp+0x44], 0x0A
    CallAt(c, 0x0011EB50, 0x005593F4);  // 005593EF call 0x0011EB50
    Push(c, c.ecx);  // 005593F4 push ecx
    W32(c.esp + 0x34u, c.esp);  // 005593F5 mov [esp+0x34], esp
    W32(c.esp + 0x34u, c.esp);  // 005593F9 mov [esp+0x34], esp
    Push(c, c.ebx);  // 005593FD push ebx
    Push(c, c.ebx);  // 005593FE push ebx
    Push(c, c.ebx);  // 005593FF push ebx
    c.eax = c.esp + 0x28u;  // 00559400 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00559404 push 0xD786B4C
    Push(c, c.eax);  // 00559409 push eax
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 0055940A mov byte ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00559415);  // 0055940F call [0x009221C4]
    c.ecx = R32(c.esp + 0x48u);  // 00559415 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 00559419 add esp, 0x14
    W32(c.ecx, c.eax);  // 0055941C mov [ecx], eax
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 0055941E mov byte ptr [esp+0x44], 0x0A
    CallAt(c, 0x00531E10, 0x00559428);  // 00559423 call 0x00531E10
    c.esp = c.esp + 0x8u;  // 00559428 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0055942B lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0055942F mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055943C);  // 00559437 call 0x0011D640
    Push(c, 0x8049A0u);  // 0055943C push 0x8049A0
    c.ecx = c.esp + 0x18u;  // 00559441 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055944A);  // 00559445 call 0x0011EB50
    Push(c, c.ebx);  // 0055944A push ebx
    Push(c, c.ebx);  // 0055944B push ebx
    Push(c, c.ebx);  // 0055944C push ebx
    c.edx = c.esp + 0x20u;  // 0055944D lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00559451 push 0xD786B4C
    Push(c, c.edx);  // 00559456 push edx
    W32(c.esp + 0x50u, 0xCu);  // 00559457 mov dword ptr [esp+0x50], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00559465);  // 0055945F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559465 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00559468 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.eax);  // 0055946C mov [esp+0x2C], eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00559470 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055947D);  // 00559478 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0055947D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00559482 push eax
    Push(c, c.ecx);  // 00559483 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00559484 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00559488 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0055948A mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0055948E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00559495);  // 00559490 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00559495 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055949A add esp, 0x08
    if (c.eax != c.ebx) {  // 0055949F jz 0x005594A6
        c.ecx = c.eax + 0x4u;  // 005594A1 lea ecx, [eax+0x04]
        goto loc_005594A8;  // 005594A4 jmp 0x005594A8
    }
    c.ecx = 0u;  // 005594A6 xor ecx, ecx
loc_005594A8:
    c.edx = R32(c.ecx);  // 005594A8 mov edx, [ecx]
    LoadSS(c, 0, R32(0x83F1FCu));  // 005594AA movss xmm0, dword ptr [0x0083F1FC]
    c.eax = c.eax + 0x8C0u;  // 005594B2 add eax, 0x8C0
    Push(c, 0x18u);  // 005594B7 push 0x18
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005594B9 movss [esp+0x34], xmm0
    W32(c.esp + 0x18u, c.edx);  // 005594BF mov [esp+0x18], edx
    W32(c.esp + 0x30u, c.eax);  // 005594C3 mov [esp+0x30], eax
    CallAt(c, R32(0x922928u), 0x005594CD);  // 005594C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005594CD add esp, 0x04
    if (c.eax != c.ebx) {  // 005594D2 jz 0x005594FD
        c.ecx = R32(c.esp + 0x14u);  // 005594D4 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x2Cu);  // 005594D8 mov edx, [esp+0x2C]
        W32(c.eax, 0x8023D4u);  // 005594DC mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 005594E2 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.ecx);  // 005594E9 mov [eax+0x08], ecx
        c.ecx = R32(c.edx);  // 005594EC mov ecx, [edx]
        c.edx = R32(c.esp + 0x30u);  // 005594EE mov edx, [esp+0x30]
        W32(c.eax + 0xCu, c.ecx);  // 005594F2 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebx);  // 005594F5 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.edx);  // 005594F8 mov [eax+0x14], edx
        goto loc_005594FF;  // 005594FB jmp 0x005594FF
    }
    c.eax = 0u;  // 005594FD xor eax, eax
loc_005594FF:
    Push(c, c.ebx);  // 005594FF push ebx
    Push(c, c.eax);  // 00559500 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00559501 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00559505 push eax
    Push(c, c.ebx);  // 00559506 push ebx
    Push(c, c.ebx);  // 00559507 push ebx
    Push(c, c.ebx);  // 00559508 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055950F);  // 00559509 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0055950F mov ecx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00559515 add esp, 0x14
    c.eax = c.esp;  // 00559518 mov eax, esp
    W8(c.ecx + 0x928u, uint8_t((c.ebx & 0xFF)));  // 0055951A mov byte ptr [ecx+0x928], bl
    W32(c.esp + 0x34u, c.esp);  // 00559520 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00559524 mov [eax], esi
    CallAt(c, 0x0019B940, 0x0055952B);  // 00559526 call 0x0019B940
    Push(c, c.esi);  // 0055952B push esi
    CallAt(c, R32(0x922570u), 0x00559532);  // 0055952C call [0x00922570]
    c.edx = c.esp + 0x38u;  // 00559532 lea edx, [esp+0x38]
    Push(c, 0x8025C8u);  // 00559536 push 0x8025C8
    Push(c, c.edx);  // 0055953B push edx
    CallAt(c, 0x0011D890, 0x00559541);  // 0055953C call 0x0011D890
    c.eax = R32(c.eax);  // 00559541 mov eax, [eax]
    Push(c, c.eax);  // 00559543 push eax
    Push(c, 0xE2A210CFu);  // 00559544 push 0xE2A210CF
    Push(c, c.edi);  // 00559549 push edi
    CallAt(c, R32(0x9221C0u), 0x00559550);  // 0055954A call [0x009221C0]
    c.eax = c.esp + 0x4Cu;  // 00559550 lea eax, [esp+0x4C]
    Push(c, 0x802618u);  // 00559554 push 0x802618
    Push(c, c.eax);  // 00559559 push eax
    CallAt(c, 0x0011D890, 0x0055955F);  // 0055955A call 0x0011D890
    c.eax = R32(c.eax);  // 0055955F mov eax, [eax]
    Push(c, c.eax);  // 00559561 push eax
    Push(c, 0xE2A210CFu);  // 00559562 push 0xE2A210CF
    Push(c, c.ebp);  // 00559567 push ebp
    CallAt(c, R32(0x9221C0u), 0x0055956E);  // 00559568 call [0x009221C0]
    c.ecx = c.esp + 0x60u;  // 0055956E lea ecx, [esp+0x60]
    Push(c, 0x802618u);  // 00559572 push 0x802618
    Push(c, c.ecx);  // 00559577 push ecx
    CallAt(c, 0x0011D890, 0x0055957D);  // 00559578 call 0x0011D890
    c.eax = R32(c.eax);  // 0055957D mov eax, [eax]
    c.edx = R32(c.esp + 0x50u);  // 0055957F mov edx, [esp+0x50]
    Push(c, c.eax);  // 00559583 push eax
    Push(c, 0xE2A210CFu);  // 00559584 push 0xE2A210CF
    Push(c, c.edx);  // 00559589 push edx
    CallAt(c, R32(0x9221C0u), 0x00559590);  // 0055958A call [0x009221C0]
    c.esp = c.esp + 0x44u;  // 00559590 add esp, 0x44
    c.eax = c.esp + 0x30u;  // 00559593 lea eax, [esp+0x30]
    Push(c, 0x8025C8u);  // 00559597 push 0x8025C8
    Push(c, c.eax);  // 0055959C push eax
    CallAt(c, 0x0011D890, 0x005595A2);  // 0055959D call 0x0011D890
    c.eax = R32(c.eax);  // 005595A2 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 005595A4 mov ecx, [esp+0x24]
    Push(c, c.eax);  // 005595A8 push eax
    Push(c, 0xE2A210CFu);  // 005595A9 push 0xE2A210CF
    Push(c, c.ecx);  // 005595AE push ecx
    CallAt(c, R32(0x9221C0u), 0x005595B5);  // 005595AF call [0x009221C0]
    c.edx = c.esp + 0x44u;  // 005595B5 lea edx, [esp+0x44]
    Push(c, 0x802618u);  // 005595B9 push 0x802618
    Push(c, c.edx);  // 005595BE push edx
    CallAt(c, 0x0011D890, 0x005595C4);  // 005595BF call 0x0011D890
    c.eax = R32(c.eax);  // 005595C4 mov eax, [eax]
    Push(c, c.eax);  // 005595C6 push eax
    c.eax = R32(c.esp + 0x40u);  // 005595C7 mov eax, [esp+0x40]
    Push(c, 0xE2A210CFu);  // 005595CB push 0xE2A210CF
    Push(c, c.eax);  // 005595D0 push eax
    CallAt(c, R32(0x9221C0u), 0x005595D7);  // 005595D1 call [0x009221C0]
    c.ecx = c.esp + 0x58u;  // 005595D7 lea ecx, [esp+0x58]
    Push(c, 0x8025C8u);  // 005595DB push 0x8025C8
    Push(c, c.ecx);  // 005595E0 push ecx
    CallAt(c, 0x0011D890, 0x005595E6);  // 005595E1 call 0x0011D890
    c.eax = R32(c.eax);  // 005595E6 mov eax, [eax]
    c.edx = R32(c.esp + 0x54u);  // 005595E8 mov edx, [esp+0x54]
    Push(c, c.eax);  // 005595EC push eax
    Push(c, 0xE2A210CFu);  // 005595ED push 0xE2A210CF
    Push(c, c.edx);  // 005595F2 push edx
    CallAt(c, R32(0x9221C0u), 0x005595F9);  // 005595F3 call [0x009221C0]
    c.eax = c.esp + 0x6Cu;  // 005595F9 lea eax, [esp+0x6C]
    Push(c, 0x802618u);  // 005595FD push 0x802618
    Push(c, c.eax);  // 00559602 push eax
    CallAt(c, 0x0011D890, 0x00559608);  // 00559603 call 0x0011D890
    c.esp = c.esp + 0x44u;  // 00559608 add esp, 0x44
    c.eax = R32(c.eax);  // 0055960B mov eax, [eax]
    c.ecx = R32(c.esp + 0x28u);  // 0055960D mov ecx, [esp+0x28]
    Push(c, c.eax);  // 00559611 push eax
    Push(c, 0xE2A210CFu);  // 00559612 push 0xE2A210CF
    Push(c, c.ecx);  // 00559617 push ecx
    CallAt(c, R32(0x9221C0u), 0x0055961E);  // 00559618 call [0x009221C0]
    c.esp = c.esp + 0xCu;  // 0055961E add esp, 0x0C
    Push(c, 0x8039DCu);  // 00559621 push 0x8039DC
    c.ecx = c.esp + 0x2Cu;  // 00559626 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0055962F);  // 0055962A call 0x0011EB50
    Push(c, c.ebx);  // 0055962F push ebx
    Push(c, c.ebx);  // 00559630 push ebx
    Push(c, c.ebx);  // 00559631 push ebx
    c.edx = c.esp + 0x34u;  // 00559632 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00559636 push 0xD786B4C
    Push(c, c.edx);  // 0055963B push edx
    W32(c.esp + 0x50u, 0xDu);  // 0055963C mov dword ptr [esp+0x50], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0055964A);  // 00559644 call [0x009221C4]
    Push(c, 0xCu);  // 0055964A push 0x0C
    c.esi = c.eax;  // 0055964C mov esi, eax
    CallAt(c, R32(0x922928u), 0x00559654);  // 0055964E call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00559654 add esp, 0x18
    if (c.eax != c.ebx) {  // 00559659 jz 0x0055966D
        W32(c.eax, 0x7F5BA0u);  // 0055965B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00559661 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.esi);  // 00559668 mov [eax+0x08], esi
        goto loc_0055966F;  // 0055966B jmp 0x0055966F
    }
    c.eax = 0u;  // 0055966D xor eax, eax
loc_0055966F:
    Push(c, c.ebx);  // 0055966F push ebx
    Push(c, c.eax);  // 00559670 push eax
    Push(c, c.esi);  // 00559671 push esi
    Push(c, c.ebx);  // 00559672 push ebx
    Push(c, c.ebx);  // 00559673 push ebx
    Push(c, c.ebx);  // 00559674 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055967B);  // 00559675 call [0x0092216C]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0055967B or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 0055967E add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00559681 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 00559685 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055968E);  // 00559689 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055968E mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00559695 jz 0x0055969C
        c.eax = c.eax + 0x4u;  // 00559697 add eax, 0x04
        goto loc_0055969E;  // 0055969A jmp 0x0055969E
    }
    c.eax = 0u;  // 0055969C xor eax, eax
loc_0055969E:
    c.esi = R32(c.eax);  // 0055969E mov esi, [eax]
    Push(c, 0xCu);  // 005596A0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005596A8);  // 005596A2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005596A8 add esp, 0x04
    if (c.eax != c.ebx) {  // 005596AD jz 0x005596C1
        W32(c.eax, 0x7F5BA0u);  // 005596AF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x541B00u);  // 005596B5 mov dword ptr [eax+0x04], 0x541B00
        W32(c.eax + 0x8u, c.esi);  // 005596BC mov [eax+0x08], esi
        goto loc_005596C3;  // 005596BF jmp 0x005596C3
    }
    c.eax = 0u;  // 005596C1 xor eax, eax
loc_005596C3:
    Push(c, c.ebx);  // 005596C3 push ebx
    Push(c, c.eax);  // 005596C4 push eax
    Push(c, c.esi);  // 005596C5 push esi
    Push(c, c.ebx);  // 005596C6 push ebx
    Push(c, c.ebx);  // 005596C7 push ebx
    Push(c, c.ebx);  // 005596C8 push ebx
    CallAt(c, R32(0x92216Cu), 0x005596CF);  // 005596C9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005596CF add esp, 0x18
    Push(c, 0x804988u);  // 005596D2 push 0x804988
    c.ecx = c.esp + 0x2Cu;  // 005596D7 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005596E0);  // 005596DB call 0x0011EB50
    Push(c, c.ebx);  // 005596E0 push ebx
    Push(c, c.ebx);  // 005596E1 push ebx
    Push(c, c.ebx);  // 005596E2 push ebx
    c.eax = c.esp + 0x34u;  // 005596E3 lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 005596E7 push 0xD786B4C
    Push(c, c.eax);  // 005596EC push eax
    W32(c.esp + 0x50u, 0xEu);  // 005596ED mov dword ptr [esp+0x50], 0x0E
    CallAt(c, R32(0x9221C4u), 0x005596FB);  // 005596F5 call [0x009221C4]
    Push(c, 0xCu);  // 005596FB push 0x0C
    c.esi = c.eax;  // 005596FD mov esi, eax
    CallAt(c, R32(0x922928u), 0x00559705);  // 005596FF call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00559705 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055970A jz 0x0055971E
        W32(c.eax, 0x7F5BA0u);  // 0055970C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A5F10u);  // 00559712 mov dword ptr [eax+0x04], 0x1A5F10
        W32(c.eax + 0x8u, c.esi);  // 00559719 mov [eax+0x08], esi
        goto loc_00559720;  // 0055971C jmp 0x00559720
    }
    c.eax = 0u;  // 0055971E xor eax, eax
loc_00559720:
    Push(c, c.ebx);  // 00559720 push ebx
    Push(c, c.eax);  // 00559721 push eax
    Push(c, c.esi);  // 00559722 push esi
    Push(c, c.ebx);  // 00559723 push ebx
    Push(c, c.ebx);  // 00559724 push ebx
    Push(c, c.ebx);  // 00559725 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055972C);  // 00559726 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055972C add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 0055972F lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 00559733 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055973C);  // 00559737 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055973C mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00559743 jz 0x0055974A
        c.eax = c.eax + 0x4u;  // 00559745 add eax, 0x04
        goto loc_0055974C;  // 00559748 jmp 0x0055974C
    }
    c.eax = 0u;  // 0055974A xor eax, eax
loc_0055974C:
    c.esi = R32(c.eax);  // 0055974C mov esi, [eax]
    Push(c, 0xCu);  // 0055974E push 0x0C
    CallAt(c, R32(0x922928u), 0x00559756);  // 00559750 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00559756 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055975B jz 0x0055976F
        W32(c.eax, 0x7F5BA0u);  // 0055975D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x542130u);  // 00559763 mov dword ptr [eax+0x04], 0x542130
        W32(c.eax + 0x8u, c.esi);  // 0055976A mov [eax+0x08], esi
        goto loc_00559771;  // 0055976D jmp 0x00559771
    }
    c.eax = 0u;  // 0055976F xor eax, eax
loc_00559771:
    Push(c, c.ebx);  // 00559771 push ebx
    Push(c, c.eax);  // 00559772 push eax
    Push(c, c.esi);  // 00559773 push esi
    Push(c, c.ebx);  // 00559774 push ebx
    Push(c, c.ebx);  // 00559775 push ebx
    Push(c, c.ebx);  // 00559776 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055977D);  // 00559777 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055977D add esp, 0x18
    Push(c, 0x80495Cu);  // 00559780 push 0x80495C
    c.ecx = c.esp + 0x2Cu;  // 00559785 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0055978E);  // 00559789 call 0x0011EB50
    Push(c, c.ecx);  // 0055978E push ecx
    c.ecx = c.esp;  // 0055978F mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559791 mov [esp+0x34], esp
    Push(c, 0x83208Cu);  // 00559795 push 0x83208C
    W32(c.esp + 0x44u, 0xFu);  // 0055979A mov dword ptr [esp+0x44], 0x0F
    CallAt(c, 0x0011EB50, 0x005597A7);  // 005597A2 call 0x0011EB50
    Push(c, c.ecx);  // 005597A7 push ecx
    W32(c.esp + 0x34u, c.esp);  // 005597A8 mov [esp+0x34], esp
    c.esi = c.esp;  // 005597AC mov esi, esp
    Push(c, c.ebx);  // 005597AE push ebx
    Push(c, c.ebx);  // 005597AF push ebx
    Push(c, c.ebx);  // 005597B0 push ebx
    c.ecx = c.esp + 0x3Cu;  // 005597B1 lea ecx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 005597B5 push 0xD786B4C
    Push(c, c.ecx);  // 005597BA push ecx
    W8(c.esp + 0x58u, uint8_t(0x10u));  // 005597BB mov byte ptr [esp+0x58], 0x10
    CallAt(c, R32(0x9221C4u), 0x005597C6);  // 005597C0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005597C6 add esp, 0x14
    W32(c.esi, c.eax);  // 005597C9 mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0xFu));  // 005597CB mov byte ptr [esp+0x44], 0x0F
    CallAt(c, 0x001C5BF0, 0x005597D5);  // 005597D0 call 0x001C5BF0
    c.esp = c.esp + 0x8u;  // 005597D5 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 005597D8 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 005597DC mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005597E5);  // 005597E0 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005597E5 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 005597EC jz 0x005597F3
        c.ecx = c.eax + 0x4u;  // 005597EE lea ecx, [eax+0x04]
        goto loc_005597F5;  // 005597F1 jmp 0x005597F5
    }
    c.ecx = 0u;  // 005597F3 xor ecx, ecx
loc_005597F5:
    LoadSS(c, 0, R32(0x83ED28u));  // 005597F5 movss xmm0, dword ptr [0x0083ED28]
    c.esi = R32(c.ecx);  // 005597FD mov esi, [ecx]
    Push(c, 0x18u);  // 005597FF push 0x18
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00559801 movss [esp+0x34], xmm0
    c.edi = c.eax + 0x8C0u;  // 00559807 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00559813);  // 0055980D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00559813 add esp, 0x04
    if (c.eax != c.ebx) {  // 00559818 jz 0x0055983F
        c.ecx = R32(c.esp + 0x30u);  // 0055981A mov ecx, [esp+0x30]
        W32(c.eax, 0x8023D4u);  // 0055981E mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00559824 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055982B mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 0055982E mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00559830 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1u);  // 00559833 mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ecx);  // 0055983A mov [eax+0x14], ecx
        goto loc_00559841;  // 0055983D jmp 0x00559841
    }
    c.eax = 0u;  // 0055983F xor eax, eax
loc_00559841:
    Push(c, c.ebx);  // 00559841 push ebx
    Push(c, c.eax);  // 00559842 push eax
    Push(c, c.esi);  // 00559843 push esi
    Push(c, c.ebx);  // 00559844 push ebx
    Push(c, c.ebx);  // 00559845 push ebx
    Push(c, c.ebx);  // 00559846 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055984D);  // 00559847 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055984D mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00559852 add esp, 0x18
    if (c.eax != c.ebx) {  // 00559857 jz 0x0055985E
        c.eax = c.eax + 0x4u;  // 00559859 add eax, 0x04
        goto loc_00559860;  // 0055985C jmp 0x00559860
    }
    c.eax = 0u;  // 0055985E xor eax, eax
loc_00559860:
    c.eax = R32(c.eax);  // 00559860 mov eax, [eax]
    Push(c, 0x2DAEFE40u);  // 00559862 push 0x2DAEFE40
    Push(c, c.eax);  // 00559867 push eax
    CallAt(c, R32(0x9221A4u), 0x0055986E);  // 00559868 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0055986E add esp, 0x04
    c.ecx = c.esp;  // 00559871 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559873 mov [esp+0x34], esp
    Push(c, 0x804954u);  // 00559877 push 0x804954
    CallAt(c, 0x0011EB50, 0x00559881);  // 0055987C call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00559881 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00559885 push edx
    CallAt(c, 0x001AA3B0, 0x0055988B);  // 00559886 call 0x001AA3B0
    c.eax = R32(c.eax);  // 0055988B mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 0055988D mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00559893 lea edx, [esp+0x18]
    W32(c.esp + 0x18u, c.eax);  // 00559897 mov [esp+0x18], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 0055989B mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 005598A1 push edx
    Push(c, c.eax);  // 005598A2 push eax
    CallAt(c, R32(0x922618u), 0x005598A9);  // 005598A3 call [0x00922618]
    c.eax = R32(0x921E04u);  // 005598A9 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x878u);  // 005598AE mov eax, [eax+0x878]
    c.eax = c.eax + 0xFFFFF63Cu;  // 005598B4 add eax, 0xFFFFF63C
    c.esp = c.esp + 0x10u;  // 005598B9 add esp, 0x10
    if (c.eax > 0xC8u) goto loc_00559A42;  // 005598C1 jnbe 0x00559A42
    c.ecx = uint32_t(R8(c.eax + 0x55AA78u));  // 005598C7 movzx ecx, byte ptr [eax+0x55AA78]
    switch (R32(c.ecx * 4 + 0x55AA64u)) {  // 005598CE jmp [ecx*4+0x55AA64]
    case 0x5598D5u: goto loc_005598D5;
    case 0x55993Au: goto loc_0055993A;
    case 0x55999Fu: goto loc_0055999F;
    case 0x559A06u: goto loc_00559A06;
    case 0x559A42u: goto loc_00559A42;
    default: return Jump(c, R32(c.ecx * 4 + 0x55AA64u));
    }
loc_005598D5:
    Push(c, 0x803A64u);  // 005598D5 push 0x803A64
    c.ecx = c.esp + 0x2Cu;  // 005598DA lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005598E3);  // 005598DE call 0x0011EB50
    Push(c, c.ecx);  // 005598E3 push ecx
    c.ecx = c.esp;  // 005598E4 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005598E6 mov [esp+0x34], esp
    Push(c, 0x80494Cu);  // 005598EA push 0x80494C
    W32(c.esp + 0x44u, 0x11u);  // 005598EF mov dword ptr [esp+0x44], 0x11
    CallAt(c, 0x0011EB50, 0x005598FC);  // 005598F7 call 0x0011EB50
    Push(c, c.ecx);  // 005598FC push ecx
    W32(c.esp + 0x34u, c.esp);  // 005598FD mov [esp+0x34], esp
    c.esi = c.esp;  // 00559901 mov esi, esp
    Push(c, c.ebx);  // 00559903 push ebx
    Push(c, c.ebx);  // 00559904 push ebx
    Push(c, c.ebx);  // 00559905 push ebx
    c.edx = c.esp + 0x3Cu;  // 00559906 lea edx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 0055990A push 0xD786B4C
    Push(c, c.edx);  // 0055990F push edx
    W8(c.esp + 0x58u, uint8_t(0x12u));  // 00559910 mov byte ptr [esp+0x58], 0x12
    CallAt(c, R32(0x9221C4u), 0x0055991B);  // 00559915 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055991B add esp, 0x14
    W32(c.esi, c.eax);  // 0055991E mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x11u));  // 00559920 mov byte ptr [esp+0x44], 0x11
    CallAt(c, 0x00531E10, 0x0055992A);  // 00559925 call 0x00531E10
    c.esp = c.esp + 0x8u;  // 0055992A add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0055992D lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 00559931 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055993A);  // 00559935 call 0x0011D640
loc_0055993A:
    Push(c, 0x803A50u);  // 0055993A push 0x803A50
    c.ecx = c.esp + 0x28u;  // 0055993F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00559948);  // 00559943 call 0x0011EB50
    Push(c, c.ecx);  // 00559948 push ecx
    c.ecx = c.esp;  // 00559949 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055994B mov [esp+0x34], esp
    Push(c, 0x804944u);  // 0055994F push 0x804944
    W32(c.esp + 0x44u, 0x13u);  // 00559954 mov dword ptr [esp+0x44], 0x13
    CallAt(c, 0x0011EB50, 0x00559961);  // 0055995C call 0x0011EB50
    Push(c, c.ecx);  // 00559961 push ecx
    W32(c.esp + 0x34u, c.esp);  // 00559962 mov [esp+0x34], esp
    c.esi = c.esp;  // 00559966 mov esi, esp
    Push(c, c.ebx);  // 00559968 push ebx
    Push(c, c.ebx);  // 00559969 push ebx
    Push(c, c.ebx);  // 0055996A push ebx
    c.eax = c.esp + 0x38u;  // 0055996B lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0055996F push 0xD786B4C
    Push(c, c.eax);  // 00559974 push eax
    W8(c.esp + 0x58u, uint8_t(0x14u));  // 00559975 mov byte ptr [esp+0x58], 0x14
    CallAt(c, R32(0x9221C4u), 0x00559980);  // 0055997A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559980 add esp, 0x14
    W32(c.esi, c.eax);  // 00559983 mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x13u));  // 00559985 mov byte ptr [esp+0x44], 0x13
    CallAt(c, 0x00531E10, 0x0055998F);  // 0055998A call 0x00531E10
    c.esp = c.esp + 0x8u;  // 0055998F add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00559992 lea ecx, [esp+0x24]
    W32(c.esp + 0x3Cu, c.ebp);  // 00559996 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055999F);  // 0055999A call 0x0011D640
loc_0055999F:
    Push(c, 0x803A3Cu);  // 0055999F push 0x803A3C
    c.ecx = c.esp + 0x24u;  // 005599A4 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005599AD);  // 005599A8 call 0x0011EB50
    Push(c, c.ecx);  // 005599AD push ecx
    c.ecx = c.esp;  // 005599AE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005599B0 mov [esp+0x34], esp
    Push(c, 0x80493Cu);  // 005599B4 push 0x80493C
    W32(c.esp + 0x44u, 0x15u);  // 005599B9 mov dword ptr [esp+0x44], 0x15
    CallAt(c, 0x0011EB50, 0x005599C6);  // 005599C1 call 0x0011EB50
    Push(c, c.ecx);  // 005599C6 push ecx
    W32(c.esp + 0x34u, c.esp);  // 005599C7 mov [esp+0x34], esp
    c.esi = c.esp;  // 005599CB mov esi, esp
    Push(c, c.ebx);  // 005599CD push ebx
    Push(c, c.ebx);  // 005599CE push ebx
    Push(c, c.ebx);  // 005599CF push ebx
    c.ecx = c.esp + 0x34u;  // 005599D0 lea ecx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 005599D4 push 0xD786B4C
    Push(c, c.ecx);  // 005599D9 push ecx
    W8(c.esp + 0x58u, uint8_t(0x16u));  // 005599DA mov byte ptr [esp+0x58], 0x16
    CallAt(c, R32(0x9221C4u), 0x005599E5);  // 005599DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005599E5 add esp, 0x14
    W32(c.esi, c.eax);  // 005599E8 mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x15u));  // 005599EA mov byte ptr [esp+0x44], 0x15
    CallAt(c, 0x00531E10, 0x005599F4);  // 005599EF call 0x00531E10
    c.esp = c.esp + 0x8u;  // 005599F4 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 005599F7 lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, c.ebp);  // 005599FB mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00559A04);  // 005599FF call 0x0011D640
    goto loc_00559A42;  // 00559A04 jmp 0x00559A42
loc_00559A06:
    Push(c, c.ecx);  // 00559A06 push ecx
    c.ecx = c.esp;  // 00559A07 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559A09 mov [esp+0x34], esp
    Push(c, 0x80493Cu);  // 00559A0D push 0x80493C
    CallAt(c, 0x0011EB50, 0x00559A17);  // 00559A12 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 00559A17 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00559A1B push edx
    CallAt(c, 0x001AA3B0, 0x00559A21);  // 00559A1C call 0x001AA3B0
    c.eax = R32(c.eax);  // 00559A21 mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 00559A23 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00559A29 lea edx, [esp+0x18]
    W32(c.esp + 0x18u, c.eax);  // 00559A2D mov [esp+0x18], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 00559A31 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 00559A37 push edx
    Push(c, c.eax);  // 00559A38 push eax
    CallAt(c, R32(0x922618u), 0x00559A3F);  // 00559A39 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 00559A3F add esp, 0x10
loc_00559A42:
    Push(c, 0x804928u);  // 00559A42 push 0x804928
    c.ecx = c.esp + 0x2Cu;  // 00559A47 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559A50);  // 00559A4B call 0x0011EB50
    Push(c, c.ebx);  // 00559A50 push ebx
    Push(c, c.ebx);  // 00559A51 push ebx
    Push(c, c.ebx);  // 00559A52 push ebx
    c.eax = c.esp + 0x34u;  // 00559A53 lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00559A57 push 0xD786B4C
    Push(c, c.eax);  // 00559A5C push eax
    W32(c.esp + 0x50u, 0x17u);  // 00559A5D mov dword ptr [esp+0x50], 0x17
    CallAt(c, R32(0x9221C4u), 0x00559A6B);  // 00559A65 call [0x009221C4]
    Push(c, 0xCu);  // 00559A6B push 0x0C
    c.esi = c.eax;  // 00559A6D mov esi, eax
    CallAt(c, R32(0x922928u), 0x00559A75);  // 00559A6F call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00559A75 add esp, 0x18
    if (c.eax != c.ebx) {  // 00559A7A jz 0x00559A8E
        W32(c.eax, 0x7F5BA0u);  // 00559A7C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00559A82 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.esi);  // 00559A89 mov [eax+0x08], esi
        goto loc_00559A90;  // 00559A8C jmp 0x00559A90
    }
    c.eax = 0u;  // 00559A8E xor eax, eax
loc_00559A90:
    Push(c, c.ebx);  // 00559A90 push ebx
    Push(c, c.eax);  // 00559A91 push eax
    Push(c, c.esi);  // 00559A92 push esi
    Push(c, c.ebx);  // 00559A93 push ebx
    Push(c, c.ebx);  // 00559A94 push ebx
    Push(c, c.ebx);  // 00559A95 push ebx
    CallAt(c, R32(0x92216Cu), 0x00559A9C);  // 00559A96 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00559A9C add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00559A9F lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 00559AA3 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00559AAC);  // 00559AA7 call 0x0011D640
    Push(c, 0x804910u);  // 00559AAC push 0x804910
    c.ecx = c.esp + 0x2Cu;  // 00559AB1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559ABA);  // 00559AB5 call 0x0011EB50
    Push(c, c.ebx);  // 00559ABA push ebx
    Push(c, c.ebx);  // 00559ABB push ebx
    Push(c, c.ebx);  // 00559ABC push ebx
    c.ecx = c.esp + 0x34u;  // 00559ABD lea ecx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00559AC1 push 0xD786B4C
    Push(c, c.ecx);  // 00559AC6 push ecx
    W32(c.esp + 0x50u, 0x18u);  // 00559AC7 mov dword ptr [esp+0x50], 0x18
    CallAt(c, R32(0x9221C4u), 0x00559AD5);  // 00559ACF call [0x009221C4]
    Push(c, 0xCu);  // 00559AD5 push 0x0C
    c.esi = c.eax;  // 00559AD7 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00559ADF);  // 00559AD9 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00559ADF add esp, 0x18
    if (c.eax != c.ebx) {  // 00559AE4 jz 0x00559AF8
        W32(c.eax, 0x7F5BA0u);  // 00559AE6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A5F10u);  // 00559AEC mov dword ptr [eax+0x04], 0x1A5F10
        W32(c.eax + 0x8u, c.esi);  // 00559AF3 mov [eax+0x08], esi
        goto loc_00559AFA;  // 00559AF6 jmp 0x00559AFA
    }
    c.eax = 0u;  // 00559AF8 xor eax, eax
loc_00559AFA:
    Push(c, c.ebx);  // 00559AFA push ebx
    Push(c, c.eax);  // 00559AFB push eax
    Push(c, c.esi);  // 00559AFC push esi
    Push(c, c.ebx);  // 00559AFD push ebx
    Push(c, c.ebx);  // 00559AFE push ebx
    Push(c, c.ebx);  // 00559AFF push ebx
    CallAt(c, R32(0x92216Cu), 0x00559B06);  // 00559B00 call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00559B06 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00559B09 add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00559B0C lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edi);  // 00559B10 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00559B19);  // 00559B14 call 0x0011D640
    Push(c, 0x8048F0u);  // 00559B19 push 0x8048F0
    c.ecx = c.esp + 0x2Cu;  // 00559B1E lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559B27);  // 00559B22 call 0x0011EB50
    Push(c, c.ebx);  // 00559B27 push ebx
    Push(c, c.ebx);  // 00559B28 push ebx
    Push(c, c.ebx);  // 00559B29 push ebx
    c.edx = c.esp + 0x34u;  // 00559B2A lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00559B2E push 0xD786B4C
    Push(c, c.edx);  // 00559B33 push edx
    W32(c.esp + 0x50u, 0x19u);  // 00559B34 mov dword ptr [esp+0x50], 0x19
    CallAt(c, R32(0x9221C4u), 0x00559B42);  // 00559B3C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559B42 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00559B45 lea ecx, [esp+0x28]
    c.ebp = c.eax;  // 00559B49 mov ebp, eax
    W32(c.esp + 0x3Cu, c.edi);  // 00559B4B mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00559B54);  // 00559B4F call 0x0011D640
    Push(c, 0x14u);  // 00559B54 push 0x14
    CallAt(c, R32(0x922928u), 0x00559B5C);  // 00559B56 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00559B5C add esp, 0x04
    if (c.eax != c.ebx) {  // 00559B61 jz 0x00559B7C
        W32(c.eax, 0x8023C8u);  // 00559B63 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 00559B69 mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.ebp);  // 00559B70 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebx);  // 00559B73 mov [eax+0x0C], ebx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00559B76 mov byte ptr [eax+0x10], 0x01
        goto loc_00559B7E;  // 00559B7A jmp 0x00559B7E
    }
    c.eax = 0u;  // 00559B7C xor eax, eax
loc_00559B7E:
    Push(c, c.ebx);  // 00559B7E push ebx
    Push(c, c.eax);  // 00559B7F push eax
    Push(c, c.ebp);  // 00559B80 push ebp
    Push(c, c.ebx);  // 00559B81 push ebx
    Push(c, c.ebx);  // 00559B82 push ebx
    Push(c, c.ebx);  // 00559B83 push ebx
    CallAt(c, R32(0x92216Cu), 0x00559B8A);  // 00559B84 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00559B8A add esp, 0x18
    Push(c, 0x8048D4u);  // 00559B8D push 0x8048D4
    c.ecx = c.esp + 0x2Cu;  // 00559B92 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559B9B);  // 00559B96 call 0x0011EB50
    Push(c, c.ebx);  // 00559B9B push ebx
    Push(c, c.ebx);  // 00559B9C push ebx
    Push(c, c.ebx);  // 00559B9D push ebx
    c.eax = c.esp + 0x34u;  // 00559B9E lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00559BA2 push 0xD786B4C
    Push(c, c.eax);  // 00559BA7 push eax
    W32(c.esp + 0x50u, 0x1Au);  // 00559BA8 mov dword ptr [esp+0x50], 0x1A
    CallAt(c, R32(0x9221C4u), 0x00559BB6);  // 00559BB0 call [0x009221C4]
    Push(c, 0xCu);  // 00559BB6 push 0x0C
    c.esi = c.eax;  // 00559BB8 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00559BC0);  // 00559BBA call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00559BC0 add esp, 0x18
    if (c.eax != c.ebx) {  // 00559BC5 jz 0x00559BD9
        W32(c.eax, 0x7F5BA0u);  // 00559BC7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A5F10u);  // 00559BCD mov dword ptr [eax+0x04], 0x1A5F10
        W32(c.eax + 0x8u, c.esi);  // 00559BD4 mov [eax+0x08], esi
        goto loc_00559BDB;  // 00559BD7 jmp 0x00559BDB
    }
    c.eax = 0u;  // 00559BD9 xor eax, eax
loc_00559BDB:
    Push(c, c.ebx);  // 00559BDB push ebx
    Push(c, c.eax);  // 00559BDC push eax
    Push(c, c.esi);  // 00559BDD push esi
    Push(c, c.ebx);  // 00559BDE push ebx
    Push(c, c.ebx);  // 00559BDF push ebx
    Push(c, c.ebx);  // 00559BE0 push ebx
    CallAt(c, R32(0x92216Cu), 0x00559BE7);  // 00559BE1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00559BE7 add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00559BEA lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edi);  // 00559BEE mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00559BF7);  // 00559BF2 call 0x0011D640
    Push(c, 0x8048D4u);  // 00559BF7 push 0x8048D4
    c.ecx = c.esp + 0x2Cu;  // 00559BFC lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559C05);  // 00559C00 call 0x0011EB50
    Push(c, c.ebx);  // 00559C05 push ebx
    Push(c, c.ebx);  // 00559C06 push ebx
    Push(c, c.ebx);  // 00559C07 push ebx
    c.ecx = c.esp + 0x34u;  // 00559C08 lea ecx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00559C0C push 0xD786B4C
    Push(c, c.ecx);  // 00559C11 push ecx
    W32(c.esp + 0x50u, 0x1Bu);  // 00559C12 mov dword ptr [esp+0x50], 0x1B
    CallAt(c, R32(0x9221C4u), 0x00559C20);  // 00559C1A call [0x009221C4]
    Push(c, 0xCu);  // 00559C20 push 0x0C
    c.esi = c.eax;  // 00559C22 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00559C2A);  // 00559C24 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00559C2A add esp, 0x18
    if (c.eax != c.ebx) {  // 00559C2F jz 0x00559C43
        W32(c.eax, 0x7F5BA0u);  // 00559C31 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00559C37 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.esi);  // 00559C3E mov [eax+0x08], esi
        goto loc_00559C45;  // 00559C41 jmp 0x00559C45
    }
    c.eax = 0u;  // 00559C43 xor eax, eax
loc_00559C45:
    Push(c, c.ebx);  // 00559C45 push ebx
    Push(c, c.eax);  // 00559C46 push eax
    Push(c, c.esi);  // 00559C47 push esi
    Push(c, c.ebx);  // 00559C48 push ebx
    Push(c, c.ebx);  // 00559C49 push ebx
    Push(c, c.ebx);  // 00559C4A push ebx
    CallAt(c, R32(0x92216Cu), 0x00559C51);  // 00559C4B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00559C51 add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00559C54 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edi);  // 00559C58 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00559C61);  // 00559C5C call 0x0011D640
    Push(c, 0x8048C0u);  // 00559C61 push 0x8048C0
    c.ecx = c.esp + 0x2Cu;  // 00559C66 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559C6F);  // 00559C6A call 0x0011EB50
    Push(c, c.ebx);  // 00559C6F push ebx
    Push(c, c.ebx);  // 00559C70 push ebx
    Push(c, c.ebx);  // 00559C71 push ebx
    c.edx = c.esp + 0x34u;  // 00559C72 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00559C76 push 0xD786B4C
    Push(c, c.edx);  // 00559C7B push edx
    W32(c.esp + 0x50u, 0x1Cu);  // 00559C7C mov dword ptr [esp+0x50], 0x1C
    CallAt(c, R32(0x9221C4u), 0x00559C8A);  // 00559C84 call [0x009221C4]
    Push(c, 0xCu);  // 00559C8A push 0x0C
    c.esi = c.eax;  // 00559C8C mov esi, eax
    CallAt(c, R32(0x922928u), 0x00559C94);  // 00559C8E call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00559C94 add esp, 0x18
    if (c.eax != c.ebx) {  // 00559C99 jz 0x00559CAD
        W32(c.eax, 0x7F5BA0u);  // 00559C9B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A5F10u);  // 00559CA1 mov dword ptr [eax+0x04], 0x1A5F10
        W32(c.eax + 0x8u, c.esi);  // 00559CA8 mov [eax+0x08], esi
        goto loc_00559CAF;  // 00559CAB jmp 0x00559CAF
    }
    c.eax = 0u;  // 00559CAD xor eax, eax
loc_00559CAF:
    Push(c, c.ebx);  // 00559CAF push ebx
    Push(c, c.eax);  // 00559CB0 push eax
    Push(c, c.esi);  // 00559CB1 push esi
    Push(c, c.ebx);  // 00559CB2 push ebx
    Push(c, c.ebx);  // 00559CB3 push ebx
    Push(c, c.ebx);  // 00559CB4 push ebx
    CallAt(c, R32(0x92216Cu), 0x00559CBB);  // 00559CB5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00559CBB add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00559CBE lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edi);  // 00559CC2 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00559CCB);  // 00559CC6 call 0x0011D640
    Push(c, 0x804928u);  // 00559CCB push 0x804928
    c.ecx = c.esp + 0x2Cu;  // 00559CD0 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559CD9);  // 00559CD4 call 0x0011EB50
    Push(c, c.ecx);  // 00559CD9 push ecx
    c.ecx = c.esp;  // 00559CDA mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559CDC mov [esp+0x34], esp
    Push(c, 0x8048B8u);  // 00559CE0 push 0x8048B8
    W32(c.esp + 0x44u, 0x1Du);  // 00559CE5 mov dword ptr [esp+0x44], 0x1D
    CallAt(c, 0x0011EB50, 0x00559CF2);  // 00559CED call 0x0011EB50
    Push(c, c.ecx);  // 00559CF2 push ecx
    W32(c.esp + 0x34u, c.esp);  // 00559CF3 mov [esp+0x34], esp
    c.esi = c.esp;  // 00559CF7 mov esi, esp
    Push(c, c.ebx);  // 00559CF9 push ebx
    Push(c, c.ebx);  // 00559CFA push ebx
    Push(c, c.ebx);  // 00559CFB push ebx
    c.eax = c.esp + 0x3Cu;  // 00559CFC lea eax, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 00559D00 push 0xD786B4C
    Push(c, c.eax);  // 00559D05 push eax
    W8(c.esp + 0x58u, uint8_t(0x1Eu));  // 00559D06 mov byte ptr [esp+0x58], 0x1E
    CallAt(c, R32(0x9221C4u), 0x00559D11);  // 00559D0B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559D11 add esp, 0x14
    W32(c.esi, c.eax);  // 00559D14 mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x1Du));  // 00559D16 mov byte ptr [esp+0x44], 0x1D
    CallAt(c, 0x00531E10, 0x00559D20);  // 00559D1B call 0x00531E10
    c.esp = c.esp + 0x8u;  // 00559D20 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00559D23 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edi);  // 00559D27 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00559D30);  // 00559D2B call 0x0011D640
    c.eax = R32(0x921E04u);  // 00559D30 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00559D37 jz 0x00559D3E
        c.ecx = c.eax + 0x4u;  // 00559D39 lea ecx, [eax+0x04]
        goto loc_00559D40;  // 00559D3C jmp 0x00559D40
    }
    c.ecx = 0u;  // 00559D3E xor ecx, ecx
loc_00559D40:
    LoadSS(c, 0, R32(0x83EC8Cu));  // 00559D40 movss xmm0, dword ptr [0x0083EC8C]
    c.esi = R32(c.ecx);  // 00559D48 mov esi, [ecx]
    Push(c, 0x18u);  // 00559D4A push 0x18
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00559D4C movss [esp+0x34], xmm0
    c.edi = c.eax + 0x8C0u;  // 00559D52 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00559D5E);  // 00559D58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00559D5E add esp, 0x04
    if (c.eax != c.ebx) {  // 00559D63 jz 0x00559D8A
        c.edx = R32(c.esp + 0x30u);  // 00559D65 mov edx, [esp+0x30]
        W32(c.eax, 0x8023D4u);  // 00559D69 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00559D6F mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00559D76 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00559D79 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00559D7B mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x2u);  // 00559D7E mov dword ptr [eax+0x10], 0x02
        W32(c.eax + 0x14u, c.edx);  // 00559D85 mov [eax+0x14], edx
        goto loc_00559D8C;  // 00559D88 jmp 0x00559D8C
    }
    c.eax = 0u;  // 00559D8A xor eax, eax
loc_00559D8C:
    Push(c, c.ebx);  // 00559D8C push ebx
    Push(c, c.eax);  // 00559D8D push eax
    Push(c, c.esi);  // 00559D8E push esi
    Push(c, c.ebx);  // 00559D8F push ebx
    Push(c, c.ebx);  // 00559D90 push ebx
    Push(c, c.ebx);  // 00559D91 push ebx
    CallAt(c, R32(0x92216Cu), 0x00559D98);  // 00559D92 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00559D98 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x934u);  // 00559D9D mov esi, [eax+0x934]
    Push(c, 0x10u);  // 00559DA3 push 0x10
    CallAt(c, R32(0x922928u), 0x00559DAB);  // 00559DA5 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00559DAB add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    c.edi = 0x5333B0u;  // 00559DB0 mov edi, 0x5333B0
    if (ua != ub) {  // 00559DB5 jz 0x00559DC9
        W32(c.eax, 0x7F4ADCu);  // 00559DB7 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, c.edi);  // 00559DBD mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00559DC0 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00559DC3 mov byte ptr [eax+0x0C], 0x01
        goto loc_00559DCB;  // 00559DC7 jmp 0x00559DCB
    }
    c.eax = 0u;  // 00559DC9 xor eax, eax
loc_00559DCB:
    Push(c, c.ebx);  // 00559DCB push ebx
    Push(c, c.eax);  // 00559DCC push eax
    Push(c, c.esi);  // 00559DCD push esi
    Push(c, c.ebx);  // 00559DCE push ebx
    Push(c, c.ebx);  // 00559DCF push ebx
    Push(c, c.ebx);  // 00559DD0 push ebx
    CallAt(c, R32(0x92216Cu), 0x00559DD7);  // 00559DD1 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00559DD7 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x860u);  // 00559DDD mov esi, [ecx+0x860]
    Push(c, 0x10u);  // 00559DE3 push 0x10
    CallAt(c, R32(0x922928u), 0x00559DEB);  // 00559DE5 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00559DEB add esp, 0x1C
    if (c.eax != c.ebx) {  // 00559DF0 jz 0x00559E03
        W32(c.eax, 0x7F4ADCu);  // 00559DF2 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, c.edi);  // 00559DF8 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00559DFB mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00559DFE mov byte ptr [eax+0x0C], bl
        goto loc_00559E05;  // 00559E01 jmp 0x00559E05
    }
    c.eax = 0u;  // 00559E03 xor eax, eax
loc_00559E05:
    Push(c, c.ebx);  // 00559E05 push ebx
    Push(c, c.eax);  // 00559E06 push eax
    Push(c, c.esi);  // 00559E07 push esi
    Push(c, c.ebx);  // 00559E08 push ebx
    Push(c, c.ebx);  // 00559E09 push ebx
    Push(c, c.ebx);  // 00559E0A push ebx
    CallAt(c, R32(0x92216Cu), 0x00559E11);  // 00559E0B call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00559E11 add esp, 0x14
    c.ecx = c.esp;  // 00559E14 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559E16 mov [esp+0x34], esp
    Push(c, 0x8048B0u);  // 00559E1A push 0x8048B0
    CallAt(c, 0x0011EB50, 0x00559E24);  // 00559E1F call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x00559E29);  // 00559E24 call 0x001A7B70
    c.ecx = c.esp;  // 00559E29 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559E2B mov [esp+0x34], esp
    Push(c, 0x8048A8u);  // 00559E2F push 0x8048A8
    CallAt(c, 0x0011EB50, 0x00559E39);  // 00559E34 call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x00559E3E);  // 00559E39 call 0x001A7B70
    c.ecx = c.esp;  // 00559E3E mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559E40 mov [esp+0x34], esp
    Push(c, 0x8048A0u);  // 00559E44 push 0x8048A0
    CallAt(c, 0x0011EB50, 0x00559E4E);  // 00559E49 call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x00559E53);  // 00559E4E call 0x001A7B70
    Push(c, 0x639E6AD3u);  // 00559E53 push 0x639E6AD3
    Push(c, c.ebp);  // 00559E58 push ebp
    CallAt(c, R32(0x9221A4u), 0x00559E5F);  // 00559E59 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 00559E5F add esp, 0x0C
    Push(c, 0x804880u);  // 00559E62 push 0x804880
    c.ecx = c.esp + 0x2Cu;  // 00559E67 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559E70);  // 00559E6B call 0x0011EB50
    Push(c, c.ebx);  // 00559E70 push ebx
    Push(c, c.ebx);  // 00559E71 push ebx
    Push(c, c.ebx);  // 00559E72 push ebx
    c.edx = c.esp + 0x34u;  // 00559E73 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00559E77 push 0xD786B4C
    Push(c, c.edx);  // 00559E7C push edx
    W32(c.esp + 0x50u, 0x1Fu);  // 00559E7D mov dword ptr [esp+0x50], 0x1F
    CallAt(c, R32(0x9221C4u), 0x00559E8B);  // 00559E85 call [0x009221C4]
    Push(c, 0xCu);  // 00559E8B push 0x0C
    c.esi = c.eax;  // 00559E8D mov esi, eax
    CallAt(c, R32(0x922928u), 0x00559E95);  // 00559E8F call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00559E95 add esp, 0x18
    if (c.eax != c.ebx) {  // 00559E9A jz 0x00559EAE
        W32(c.eax, 0x7F5BA0u);  // 00559E9C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x542850u);  // 00559EA2 mov dword ptr [eax+0x04], 0x542850
        W32(c.eax + 0x8u, c.esi);  // 00559EA9 mov [eax+0x08], esi
        goto loc_00559EB0;  // 00559EAC jmp 0x00559EB0
    }
    c.eax = 0u;  // 00559EAE xor eax, eax
loc_00559EB0:
    Push(c, c.ebx);  // 00559EB0 push ebx
    Push(c, c.eax);  // 00559EB1 push eax
    Push(c, c.esi);  // 00559EB2 push esi
    Push(c, c.ebx);  // 00559EB3 push ebx
    Push(c, c.ebx);  // 00559EB4 push ebx
    Push(c, c.ebx);  // 00559EB5 push ebx
    CallAt(c, R32(0x92216Cu), 0x00559EBC);  // 00559EB6 call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00559EBC or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00559EBF add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00559EC2 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edi);  // 00559EC6 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00559ECF);  // 00559ECA call 0x0011D640
    Push(c, 0x80486Cu);  // 00559ECF push 0x80486C
    c.ecx = c.esp + 0x2Cu;  // 00559ED4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559EDD);  // 00559ED8 call 0x0011EB50
    Push(c, c.ecx);  // 00559EDD push ecx
    c.ecx = c.esp;  // 00559EDE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559EE0 mov [esp+0x34], esp
    Push(c, 0x804864u);  // 00559EE4 push 0x804864
    W32(c.esp + 0x44u, 0x20u);  // 00559EE9 mov dword ptr [esp+0x44], 0x20
    CallAt(c, 0x0011EB50, 0x00559EF6);  // 00559EF1 call 0x0011EB50
    Push(c, c.ecx);  // 00559EF6 push ecx
    W32(c.esp + 0x34u, c.esp);  // 00559EF7 mov [esp+0x34], esp
    c.esi = c.esp;  // 00559EFB mov esi, esp
    Push(c, c.ebx);  // 00559EFD push ebx
    Push(c, c.ebx);  // 00559EFE push ebx
    Push(c, c.ebx);  // 00559EFF push ebx
    c.eax = c.esp + 0x3Cu;  // 00559F00 lea eax, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 00559F04 push 0xD786B4C
    Push(c, c.eax);  // 00559F09 push eax
    W8(c.esp + 0x58u, uint8_t(0x21u));  // 00559F0A mov byte ptr [esp+0x58], 0x21
    CallAt(c, R32(0x9221C4u), 0x00559F15);  // 00559F0F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00559F15 add esp, 0x14
    W32(c.esi, c.eax);  // 00559F18 mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x20u));  // 00559F1A mov byte ptr [esp+0x44], 0x20
    CallAt(c, 0x00531E10, 0x00559F24);  // 00559F1F call 0x00531E10
    c.esp = c.esp + 0x8u;  // 00559F24 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00559F27 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edi);  // 00559F2B mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00559F34);  // 00559F2F call 0x0011D640
    c.eax = R32(0x921E04u);  // 00559F34 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00559F3B jz 0x00559F42
        c.ecx = c.eax + 0x4u;  // 00559F3D lea ecx, [eax+0x04]
        goto loc_00559F44;  // 00559F40 jmp 0x00559F44
    }
    c.ecx = 0u;  // 00559F42 xor ecx, ecx
loc_00559F44:
    c.xmm[0] = X86Xmm{};  // 00559F44 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 00559F47 mov esi, [ecx]
    Push(c, 0x18u);  // 00559F49 push 0x18
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00559F4B movss [esp+0x34], xmm0
    c.edi = c.eax + 0x8C0u;  // 00559F51 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00559F5D);  // 00559F57 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00559F5D add esp, 0x04
    if (c.eax != c.ebx) {  // 00559F62 jz 0x00559F89
        c.edx = R32(c.esp + 0x30u);  // 00559F64 mov edx, [esp+0x30]
        W32(c.eax, 0x8023D4u);  // 00559F68 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00559F6E mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00559F75 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00559F78 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00559F7A mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x3u);  // 00559F7D mov dword ptr [eax+0x10], 0x03
        W32(c.eax + 0x14u, c.edx);  // 00559F84 mov [eax+0x14], edx
        goto loc_00559F8B;  // 00559F87 jmp 0x00559F8B
    }
    c.eax = 0u;  // 00559F89 xor eax, eax
loc_00559F8B:
    Push(c, c.ebx);  // 00559F8B push ebx
    Push(c, c.eax);  // 00559F8C push eax
    Push(c, c.esi);  // 00559F8D push esi
    Push(c, c.ebx);  // 00559F8E push ebx
    Push(c, c.ebx);  // 00559F8F push ebx
    Push(c, c.ebx);  // 00559F90 push ebx
    CallAt(c, R32(0x92216Cu), 0x00559F97);  // 00559F91 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00559F97 add esp, 0x14
    c.ecx = c.esp;  // 00559F9A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559F9C mov [esp+0x34], esp
    Push(c, 0x8048B0u);  // 00559FA0 push 0x8048B0
    CallAt(c, 0x0011EB50, 0x00559FAA);  // 00559FA5 call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x00559FAF);  // 00559FAA call 0x001A7D10
    c.ecx = c.esp;  // 00559FAF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559FB1 mov [esp+0x34], esp
    Push(c, 0x8048A8u);  // 00559FB5 push 0x8048A8
    CallAt(c, 0x0011EB50, 0x00559FBF);  // 00559FBA call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x00559FC4);  // 00559FBF call 0x001A7D10
    c.ecx = c.esp;  // 00559FC4 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559FC6 mov [esp+0x34], esp
    Push(c, 0x8048A0u);  // 00559FCA push 0x8048A0
    CallAt(c, 0x0011EB50, 0x00559FD4);  // 00559FCF call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x00559FD9);  // 00559FD4 call 0x001A7D10
    c.esp = c.esp + 0x4u;  // 00559FD9 add esp, 0x04
    Push(c, 0x8048C0u);  // 00559FDC push 0x8048C0
    c.ecx = c.esp + 0x2Cu;  // 00559FE1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00559FEA);  // 00559FE5 call 0x0011EB50
    Push(c, c.ecx);  // 00559FEA push ecx
    c.ecx = c.esp;  // 00559FEB mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00559FED mov [esp+0x34], esp
    Push(c, 0x80485Cu);  // 00559FF1 push 0x80485C
    W32(c.esp + 0x44u, 0x22u);  // 00559FF6 mov dword ptr [esp+0x44], 0x22
    CallAt(c, 0x0011EB50, 0x0055A003);  // 00559FFE call 0x0011EB50
    Push(c, c.ecx);  // 0055A003 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055A004 mov [esp+0x34], esp
    c.esi = c.esp;  // 0055A008 mov esi, esp
    Push(c, c.ebx);  // 0055A00A push ebx
    Push(c, c.ebx);  // 0055A00B push ebx
    Push(c, c.ebx);  // 0055A00C push ebx
    c.eax = c.esp + 0x3Cu;  // 0055A00D lea eax, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 0055A011 push 0xD786B4C
    Push(c, c.eax);  // 0055A016 push eax
    W8(c.esp + 0x58u, uint8_t(0x23u));  // 0055A017 mov byte ptr [esp+0x58], 0x23
    CallAt(c, R32(0x9221C4u), 0x0055A022);  // 0055A01C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055A022 add esp, 0x14
    W32(c.esi, c.eax);  // 0055A025 mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x22u));  // 0055A027 mov byte ptr [esp+0x44], 0x22
    CallAt(c, 0x00531E10, 0x0055A031);  // 0055A02C call 0x00531E10
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0055A031 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0055A034 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0055A037 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 0055A03B mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055A044);  // 0055A03F call 0x0011D640
    Push(c, 0x804848u);  // 0055A044 push 0x804848
    c.ecx = c.esp + 0x2Cu;  // 0055A049 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0055A052);  // 0055A04D call 0x0011EB50
    Push(c, c.ecx);  // 0055A052 push ecx
    c.ecx = c.esp;  // 0055A053 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055A055 mov [esp+0x34], esp
    Push(c, 0x804840u);  // 0055A059 push 0x804840
    W32(c.esp + 0x44u, 0x24u);  // 0055A05E mov dword ptr [esp+0x44], 0x24
    CallAt(c, 0x0011EB50, 0x0055A06B);  // 0055A066 call 0x0011EB50
    Push(c, c.ecx);  // 0055A06B push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055A06C mov [esp+0x34], esp
    c.esi = c.esp;  // 0055A070 mov esi, esp
    Push(c, c.ebx);  // 0055A072 push ebx
    Push(c, c.ebx);  // 0055A073 push ebx
    Push(c, c.ebx);  // 0055A074 push ebx
    c.ecx = c.esp + 0x3Cu;  // 0055A075 lea ecx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 0055A079 push 0xD786B4C
    Push(c, c.ecx);  // 0055A07E push ecx
    W8(c.esp + 0x58u, uint8_t(0x25u));  // 0055A07F mov byte ptr [esp+0x58], 0x25
    CallAt(c, R32(0x9221C4u), 0x0055A08A);  // 0055A084 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055A08A add esp, 0x14
    W32(c.esi, c.eax);  // 0055A08D mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x24u));  // 0055A08F mov byte ptr [esp+0x44], 0x24
    CallAt(c, 0x00531E10, 0x0055A099);  // 0055A094 call 0x00531E10
    c.esp = c.esp + 0x8u;  // 0055A099 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0055A09C lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 0055A0A0 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055A0A9);  // 0055A0A4 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055A0A9 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0055A0B0 jz 0x0055A0B7
        c.eax = c.eax + 0x4u;  // 0055A0B2 add eax, 0x04
        goto loc_0055A0B9;  // 0055A0B5 jmp 0x0055A0B9
    }
    c.eax = 0u;  // 0055A0B7 xor eax, eax
loc_0055A0B9:
    c.esi = R32(c.eax);  // 0055A0B9 mov esi, [eax]
    Push(c, 0xCu);  // 0055A0BB push 0x0C
    CallAt(c, R32(0x922928u), 0x0055A0C3);  // 0055A0BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A0C3 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A0C8 jz 0x0055A0DC
        W32(c.eax, 0x7F5BA0u);  // 0055A0CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5425C0u);  // 0055A0D0 mov dword ptr [eax+0x04], 0x5425C0
        W32(c.eax + 0x8u, c.esi);  // 0055A0D7 mov [eax+0x08], esi
        goto loc_0055A0DE;  // 0055A0DA jmp 0x0055A0DE
    }
    c.eax = 0u;  // 0055A0DC xor eax, eax
loc_0055A0DE:
    Push(c, c.ebx);  // 0055A0DE push ebx
    Push(c, c.eax);  // 0055A0DF push eax
    Push(c, c.esi);  // 0055A0E0 push esi
    Push(c, c.ebx);  // 0055A0E1 push ebx
    Push(c, c.ebx);  // 0055A0E2 push ebx
    Push(c, c.ebx);  // 0055A0E3 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A0EA);  // 0055A0E4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055A0EA add esp, 0x18
    Push(c, 0x804820u);  // 0055A0ED push 0x804820
    c.ecx = c.esp + 0x2Cu;  // 0055A0F2 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0055A0FB);  // 0055A0F6 call 0x0011EB50
    Push(c, c.ebx);  // 0055A0FB push ebx
    Push(c, c.ebx);  // 0055A0FC push ebx
    Push(c, c.ebx);  // 0055A0FD push ebx
    c.edx = c.esp + 0x34u;  // 0055A0FE lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0055A102 push 0xD786B4C
    Push(c, c.edx);  // 0055A107 push edx
    W32(c.esp + 0x50u, 0x26u);  // 0055A108 mov dword ptr [esp+0x50], 0x26
    CallAt(c, R32(0x9221C4u), 0x0055A116);  // 0055A110 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055A116 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0055A119 lea ecx, [esp+0x28]
    c.esi = c.eax;  // 0055A11D mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0055A11F mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055A128);  // 0055A123 call 0x0011D640
    Push(c, 0x14u);  // 0055A128 push 0x14
    CallAt(c, R32(0x922928u), 0x0055A130);  // 0055A12A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A130 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A135 jz 0x0055A14F
        W32(c.eax, 0x8023C8u);  // 0055A137 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0055A13D mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.esi);  // 0055A144 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0055A147 mov [eax+0x0C], ebx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0055A14A mov byte ptr [eax+0x10], bl
        goto loc_0055A151;  // 0055A14D jmp 0x0055A151
    }
    c.eax = 0u;  // 0055A14F xor eax, eax
loc_0055A151:
    Push(c, c.ebx);  // 0055A151 push ebx
    Push(c, c.eax);  // 0055A152 push eax
    Push(c, c.esi);  // 0055A153 push esi
    Push(c, c.ebx);  // 0055A154 push ebx
    Push(c, c.ebx);  // 0055A155 push ebx
    Push(c, c.ebx);  // 0055A156 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A15D);  // 0055A157 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055A15D add esp, 0x18
    Push(c, 0x804804u);  // 0055A160 push 0x804804
    c.ecx = c.esp + 0x2Cu;  // 0055A165 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0055A16E);  // 0055A169 call 0x0011EB50
    Push(c, c.ebx);  // 0055A16E push ebx
    Push(c, c.ebx);  // 0055A16F push ebx
    Push(c, c.ebx);  // 0055A170 push ebx
    c.eax = c.esp + 0x34u;  // 0055A171 lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0055A175 push 0xD786B4C
    Push(c, c.eax);  // 0055A17A push eax
    W32(c.esp + 0x50u, 0x27u);  // 0055A17B mov dword ptr [esp+0x50], 0x27
    CallAt(c, R32(0x9221C4u), 0x0055A189);  // 0055A183 call [0x009221C4]
    Push(c, 0xCu);  // 0055A189 push 0x0C
    c.edi = c.eax;  // 0055A18B mov edi, eax
    CallAt(c, R32(0x922928u), 0x0055A193);  // 0055A18D call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055A193 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055A198 jz 0x0055A1AC
        W32(c.eax, 0x7F5BA0u);  // 0055A19A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A5F10u);  // 0055A1A0 mov dword ptr [eax+0x04], 0x1A5F10
        W32(c.eax + 0x8u, c.edi);  // 0055A1A7 mov [eax+0x08], edi
        goto loc_0055A1AE;  // 0055A1AA jmp 0x0055A1AE
    }
    c.eax = 0u;  // 0055A1AC xor eax, eax
loc_0055A1AE:
    Push(c, c.ebx);  // 0055A1AE push ebx
    Push(c, c.eax);  // 0055A1AF push eax
    Push(c, c.edi);  // 0055A1B0 push edi
    Push(c, c.ebx);  // 0055A1B1 push ebx
    Push(c, c.ebx);  // 0055A1B2 push ebx
    Push(c, c.ebx);  // 0055A1B3 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A1BA);  // 0055A1B4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055A1BA add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 0055A1BD lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 0055A1C1 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055A1CA);  // 0055A1C5 call 0x0011D640
    Push(c, 0x639E6AD3u);  // 0055A1CA push 0x639E6AD3
    Push(c, c.esi);  // 0055A1CF push esi
    CallAt(c, R32(0x9221A4u), 0x0055A1D6);  // 0055A1D0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0055A1D6 add esp, 0x08
    Push(c, 0x8047F0u);  // 0055A1D9 push 0x8047F0
    c.ecx = c.esp + 0x2Cu;  // 0055A1DE lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0055A1E7);  // 0055A1E2 call 0x0011EB50
    Push(c, c.ecx);  // 0055A1E7 push ecx
    c.ecx = c.esp;  // 0055A1E8 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055A1EA mov [esp+0x34], esp
    Push(c, 0x8047E8u);  // 0055A1EE push 0x8047E8
    W32(c.esp + 0x44u, 0x28u);  // 0055A1F3 mov dword ptr [esp+0x44], 0x28
    CallAt(c, 0x0011EB50, 0x0055A200);  // 0055A1FB call 0x0011EB50
    Push(c, c.ecx);  // 0055A200 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055A201 mov [esp+0x34], esp
    c.esi = c.esp;  // 0055A205 mov esi, esp
    Push(c, c.ebx);  // 0055A207 push ebx
    Push(c, c.ebx);  // 0055A208 push ebx
    Push(c, c.ebx);  // 0055A209 push ebx
    c.ecx = c.esp + 0x3Cu;  // 0055A20A lea ecx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 0055A20E push 0xD786B4C
    Push(c, c.ecx);  // 0055A213 push ecx
    W8(c.esp + 0x58u, uint8_t(0x29u));  // 0055A214 mov byte ptr [esp+0x58], 0x29
    CallAt(c, R32(0x9221C4u), 0x0055A21F);  // 0055A219 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055A21F add esp, 0x14
    W32(c.esi, c.eax);  // 0055A222 mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x28u));  // 0055A224 mov byte ptr [esp+0x44], 0x28
    CallAt(c, 0x00531E10, 0x0055A22E);  // 0055A229 call 0x00531E10
    c.esp = c.esp + 0x8u;  // 0055A22E add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0055A231 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 0055A235 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055A23E);  // 0055A239 call 0x0011D640
    Push(c, 0x8047C4u);  // 0055A23E push 0x8047C4
    c.ecx = c.esp + 0x2Cu;  // 0055A243 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0055A24C);  // 0055A247 call 0x0011EB50
    Push(c, c.ecx);  // 0055A24C push ecx
    c.ecx = c.esp;  // 0055A24D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055A24F mov [esp+0x34], esp
    Push(c, 0x83208Cu);  // 0055A253 push 0x83208C
    W32(c.esp + 0x44u, 0x2Au);  // 0055A258 mov dword ptr [esp+0x44], 0x2A
    CallAt(c, 0x0011EB50, 0x0055A265);  // 0055A260 call 0x0011EB50
    Push(c, c.ecx);  // 0055A265 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055A266 mov [esp+0x34], esp
    c.esi = c.esp;  // 0055A26A mov esi, esp
    Push(c, c.ebx);  // 0055A26C push ebx
    Push(c, c.ebx);  // 0055A26D push ebx
    Push(c, c.ebx);  // 0055A26E push ebx
    c.edx = c.esp + 0x3Cu;  // 0055A26F lea edx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 0055A273 push 0xD786B4C
    Push(c, c.edx);  // 0055A278 push edx
    W8(c.esp + 0x58u, uint8_t(0x2Bu));  // 0055A279 mov byte ptr [esp+0x58], 0x2B
    CallAt(c, R32(0x9221C4u), 0x0055A284);  // 0055A27E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055A284 add esp, 0x14
    W32(c.esi, c.eax);  // 0055A287 mov [esi], eax
    W8(c.esp + 0x44u, uint8_t(0x2Au));  // 0055A289 mov byte ptr [esp+0x44], 0x2A
    CallAt(c, 0x001C5BF0, 0x0055A293);  // 0055A28E call 0x001C5BF0
    c.esp = c.esp + 0x8u;  // 0055A293 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0055A296 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 0055A29A mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055A2A3);  // 0055A29E call 0x0011D640
    Push(c, c.ecx);  // 0055A2A3 push ecx
    c.eax = c.esp;  // 0055A2A4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0055A2A6 mov [esp+0x34], esp
    W32(c.eax, 0x2EEu);  // 0055A2AA mov dword ptr [eax], 0x2EE
    CallAt(c, 0x001A61F0, 0x0055A2B5);  // 0055A2B0 call 0x001A61F0
    c.esp = c.esp + 0x4u;  // 0055A2B5 add esp, 0x04
    c.eax = R32(0x921E04u);  // 0055A2B8 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0055A2BF jz 0x0055A2C6
        c.ecx = c.eax + 0x4u;  // 0055A2C1 lea ecx, [eax+0x04]
        goto loc_0055A2C8;  // 0055A2C4 jmp 0x0055A2C8
    }
    c.ecx = 0u;  // 0055A2C6 xor ecx, ecx
loc_0055A2C8:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0055A2C8 movss xmm0, dword ptr [0x0083EC9C]
    c.esi = R32(c.ecx);  // 0055A2D0 mov esi, [ecx]
    Push(c, 0x18u);  // 0055A2D2 push 0x18
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0055A2D4 movss [esp+0x34], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055A2DA lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055A2E6);  // 0055A2E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A2E6 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A2EB jz 0x0055A312
        c.edx = R32(c.esp + 0x30u);  // 0055A2ED mov edx, [esp+0x30]
        W32(c.eax, 0x8023D4u);  // 0055A2F1 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055A2F7 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055A2FE mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0055A301 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0055A303 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x4u);  // 0055A306 mov dword ptr [eax+0x10], 0x04
        W32(c.eax + 0x14u, c.edx);  // 0055A30D mov [eax+0x14], edx
        goto loc_0055A314;  // 0055A310 jmp 0x0055A314
    }
    c.eax = 0u;  // 0055A312 xor eax, eax
loc_0055A314:
    Push(c, c.ebx);  // 0055A314 push ebx
    Push(c, c.eax);  // 0055A315 push eax
    Push(c, c.esi);  // 0055A316 push esi
    Push(c, c.ebx);  // 0055A317 push ebx
    Push(c, c.ebx);  // 0055A318 push ebx
    Push(c, c.ebx);  // 0055A319 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A320);  // 0055A31A call [0x0092216C]
    Push(c, 0x3F000000u);  // 0055A320 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055A32A);  // 0055A325 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 0055A32A add esp, 0x18
    c.ecx = c.esp;  // 0055A32D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055A32F mov [esp+0x34], esp
    Push(c, 0x8047BCu);  // 0055A333 push 0x8047BC
    CallAt(c, 0x0011EB50, 0x0055A33D);  // 0055A338 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 0055A33D lea eax, [esp+0x34]
    Push(c, c.eax);  // 0055A341 push eax
    CallAt(c, 0x001AA3B0, 0x0055A347);  // 0055A342 call 0x001AA3B0
    c.ecx = R32(c.eax);  // 0055A347 mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 0055A349 mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.ecx);  // 0055A34F mov [esp+0x18], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 0055A353 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 0055A359 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0055A35D push ecx
    Push(c, c.eax);  // 0055A35E push eax
    CallAt(c, R32(0x922618u), 0x0055A365);  // 0055A35F call [0x00922618]
    c.esp = c.esp + 0xCu;  // 0055A365 add esp, 0x0C
    c.ecx = c.esp;  // 0055A368 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055A36A mov [esp+0x34], esp
    Push(c, 0x8047B4u);  // 0055A36E push 0x8047B4
    CallAt(c, 0x0011EB50, 0x0055A378);  // 0055A373 call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x0055A37D);  // 0055A378 call 0x001A7B70
    c.eax = R32(0x921E04u);  // 0055A37D mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x945u)));  // 0055A382 mov cl, byte ptr [eax+0x945]
    c.esp = c.esp + 0x4u;  // 0055A388 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0055A3AC;  // 0055A38D jnz 0x0055A3AC
loc_0055A390:
    Push(c, 0x3E4CCCCDu);  // 0055A390 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0055A39A);  // 0055A395 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055A39A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x945u)));  // 0055A39F mov cl, byte ptr [eax+0x945]
    c.esp = c.esp + 0x4u;  // 0055A3A5 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0055A390;  // 0055A3AA jz 0x0055A390
loc_0055A3AC:
    c.eax = R32(c.eax + 0x4u);  // 0055A3AC mov eax, [eax+0x04]
    Push(c, 0x903F3474u);  // 0055A3AF push 0x903F3474
    Push(c, c.eax);  // 0055A3B4 push eax
    CallAt(c, R32(0x9221A4u), 0x0055A3BB);  // 0055A3B5 call [0x009221A4]
    Push(c, c.ebx);  // 0055A3BB push ebx
    CallAt(c, 0x0011E540, 0x0055A3C1);  // 0055A3BC call 0x0011E540
    c.eax = R32(0x921E04u);  // 0055A3C1 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0055A3C6 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0055A3CB jz 0x0055A3D2
        c.ecx = c.eax + 0x4u;  // 0055A3CD lea ecx, [eax+0x04]
        goto loc_0055A3D4;  // 0055A3D0 jmp 0x0055A3D4
    }
    c.ecx = 0u;  // 0055A3D2 xor ecx, ecx
loc_0055A3D4:
    c.xmm[0] = X86Xmm{};  // 0055A3D4 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 0055A3D7 mov esi, [ecx]
    Push(c, 0x18u);  // 0055A3D9 push 0x18
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0055A3DB movss [esp+0x34], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055A3E1 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055A3ED);  // 0055A3E7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A3ED add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A3F2 jz 0x0055A419
        c.ecx = R32(c.esp + 0x30u);  // 0055A3F4 mov ecx, [esp+0x30]
        W32(c.eax, 0x8023D4u);  // 0055A3F8 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055A3FE mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055A405 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 0055A408 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 0055A40A mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x5u);  // 0055A40D mov dword ptr [eax+0x10], 0x05
        W32(c.eax + 0x14u, c.ecx);  // 0055A414 mov [eax+0x14], ecx
        goto loc_0055A41B;  // 0055A417 jmp 0x0055A41B
    }
    c.eax = 0u;  // 0055A419 xor eax, eax
loc_0055A41B:
    Push(c, c.ebx);  // 0055A41B push ebx
    Push(c, c.eax);  // 0055A41C push eax
    Push(c, c.esi);  // 0055A41D push esi
    Push(c, c.ebx);  // 0055A41E push ebx
    Push(c, c.ebx);  // 0055A41F push ebx
    Push(c, c.ebx);  // 0055A420 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A427);  // 0055A421 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055A427 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055A42C add esp, 0x18
    if (c.eax != c.ebx) {  // 0055A431 jz 0x0055A438
        c.eax = c.eax + 0x4u;  // 0055A433 add eax, 0x04
        goto loc_0055A43A;  // 0055A436 jmp 0x0055A43A
    }
    c.eax = 0u;  // 0055A438 xor eax, eax
loc_0055A43A:
    c.esi = R32(c.eax);  // 0055A43A mov esi, [eax]
    Push(c, 0xCu);  // 0055A43C push 0x0C
    CallAt(c, R32(0x922928u), 0x0055A444);  // 0055A43E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A444 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A449 jz 0x0055A45D
        W32(c.eax, 0x7F5BA0u);  // 0055A44B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x549850u);  // 0055A451 mov dword ptr [eax+0x04], 0x549850
        W32(c.eax + 0x8u, c.esi);  // 0055A458 mov [eax+0x08], esi
        goto loc_0055A45F;  // 0055A45B jmp 0x0055A45F
    }
    c.eax = 0u;  // 0055A45D xor eax, eax
loc_0055A45F:
    Push(c, c.ebx);  // 0055A45F push ebx
    Push(c, c.eax);  // 0055A460 push eax
    Push(c, c.esi);  // 0055A461 push esi
    Push(c, c.ebx);  // 0055A462 push ebx
    Push(c, c.ebx);  // 0055A463 push ebx
    Push(c, c.ebx);  // 0055A464 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A46B);  // 0055A465 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055A46B mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055A470 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055A475 jz 0x0055A47C
        c.eax = c.eax + 0x4u;  // 0055A477 add eax, 0x04
        goto loc_0055A47E;  // 0055A47A jmp 0x0055A47E
    }
    c.eax = 0u;  // 0055A47C xor eax, eax
loc_0055A47E:
    c.esi = R32(c.eax);  // 0055A47E mov esi, [eax]
    Push(c, 0xCu);  // 0055A480 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055A488);  // 0055A482 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055A488 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055A48D jz 0x0055A4A1
        W32(c.eax, 0x7F5BA0u);  // 0055A48F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x542AD0u);  // 0055A495 mov dword ptr [eax+0x04], 0x542AD0
        W32(c.eax + 0x8u, c.esi);  // 0055A49C mov [eax+0x08], esi
        goto loc_0055A4A3;  // 0055A49F jmp 0x0055A4A3
    }
    c.eax = 0u;  // 0055A4A1 xor eax, eax
loc_0055A4A3:
    Push(c, c.ebx);  // 0055A4A3 push ebx
    Push(c, c.eax);  // 0055A4A4 push eax
    Push(c, c.esi);  // 0055A4A5 push esi
    Push(c, c.ebx);  // 0055A4A6 push ebx
    Push(c, c.ebx);  // 0055A4A7 push ebx
    Push(c, c.ebx);  // 0055A4A8 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055A4AF);  // 0055A4A9 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0055A4AF mov edx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x920u)));  // 0055A4B5 mov al, byte ptr [edx+0x920]
    c.esp = c.esp + 0x18u;  // 0055A4BB add esp, 0x18
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0055A4DE;  // 0055A4C0 jnz 0x0055A4DE
loc_0055A4C2:
    Push(c, 0x3E4CCCCDu);  // 0055A4C2 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0055A4CC);  // 0055A4C7 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055A4CC mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x920u)));  // 0055A4D1 mov cl, byte ptr [eax+0x920]
    c.esp = c.esp + 0x4u;  // 0055A4D7 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0055A4C2;  // 0055A4DC jz 0x0055A4C2
loc_0055A4DE:
    Push(c, 0x8047A8u);  // 0055A4DE push 0x8047A8
    c.ecx = c.esp + 0x2Cu;  // 0055A4E3 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0055A4EC);  // 0055A4E7 call 0x0011EB50
    Push(c, c.ecx);  // 0055A4EC push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055A4ED mov [esp+0x34], esp
    c.esi = c.esp;  // 0055A4F1 mov esi, esp
    Push(c, c.ebx);  // 0055A4F3 push ebx
    Push(c, c.ebx);  // 0055A4F4 push ebx
    Push(c, c.ebx);  // 0055A4F5 push ebx
    c.ecx = c.esp + 0x38u;  // 0055A4F6 lea ecx, [esp+0x38]
    Push(c, 0x93C97595u);  // 0055A4FA push 0x93C97595
    Push(c, c.ecx);  // 0055A4FF push ecx
    W32(c.esp + 0x54u, 0x2Cu);  // 0055A500 mov dword ptr [esp+0x54], 0x2C
    CallAt(c, R32(0x9221C4u), 0x0055A50E);  // 0055A508 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055A50E add esp, 0x14
    W32(c.esi, c.eax);  // 0055A511 mov [esi], eax
    CallAt(c, 0x0019B940, 0x0055A518);  // 0055A513 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0055A518 add esp, 0x04
    c.ecx = c.esp + 0x28u;  // 0055A51B lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebp);  // 0055A51F mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0055A528);  // 0055A523 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055A528 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055A52E mov eax, [edx+0x934]
    Push(c, 0xA55A4C0Cu);  // 0055A534 push 0xA55A4C0C
    Push(c, c.eax);  // 0055A539 push eax
    CallAt(c, R32(0x9221A4u), 0x0055A540);  // 0055A53A call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055A540 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 0055A545 mov eax, [eax+0x860]
    Push(c, 0xA55A4C0Cu);  // 0055A54B push 0xA55A4C0C
    Push(c, c.eax);  // 0055A550 push eax
    CallAt(c, R32(0x9221A4u), 0x0055A557);  // 0055A551 call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 0055A557 mov ecx, [0x00921E04]
    W8(c.ecx + 0x970u, uint8_t(0x1u));  // 0055A55D mov byte ptr [ecx+0x970], 0x01
    c.eax = R32(0x921E04u);  // 0055A564 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055A569 add esp, 0x10
    if (c.eax != c.ebx) {  // 0055A56E jz 0x0055A575
        c.eax = c.eax + 0x4u;  // 0055A570 add eax, 0x04
        goto loc_0055A577;  // 0055A573 jmp 0x0055A577
    }
    c.eax = 0u;  // 0055A575 xor eax, eax
loc_0055A577:
    c.eax = R32(c.eax);  // 0055A577 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055A579 push 0x5B5BA628
    Push(c, c.eax);  // 0055A57E push eax
    CallAt(c, R32(0x9221A4u), 0x0055A585);  // 0055A57F call [0x009221A4]
    Push(c, 0x42A40000u);  // 0055A585 push 0x42A40000
    Push(c, 0xC588E000u);  // 0055A58A push 0xC588E000
    Push(c, 0xC592D000u);  // 0055A58F push 0xC592D000
    CallAt(c, R32(0x92249Cu), 0x0055A59A);  // 0055A594 call [0x0092249C]
    Push(c, c.eax);  // 0055A59A push eax
    CallAt(c, 0x0011E780, 0x0055A5A0);  // 0055A59B call 0x0011E780
    c.esp = c.esp + 0x18u;  // 0055A5A0 add esp, 0x18
    c.esi = 0u;  // 0055A5A3 xor esi, esi
    goto loc_0055A5B0;  // 0055A5A5 jmp 0x0055A5B0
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

// BroLvl_kassrine_SetGoalPosFromNode_Wait_sniper_position (0055B979): calls the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's ScrPathNode_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_DistanceSquared, the script interface's Scr_QueueNotify, the script interface's Ent_SetSightFlags, the script interface's ScrPathNode_GetOrigin, BroLvl_kassrine_GetOrigin_Spawn_script_origin, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetEntArray ("sniper_position"), the script interface's GScr_PlayLoopSound ("sniper_fire"), Scr_WaitTill, the script interface's GScr_PlayLoopSound ("sniper_hit"), Scr_WaitTill, the script interface's GScr_Delete, the script interface's GScr_StopSound, Scr_Wait, the script interface's GScr_StopSound, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's GScr_GetEntArray ("ev03_medkit"), BroScr_TriggerOn, the script interface's GScr_GetEntArray ("ev03_medkit_pickup_trigger"), BroScr_TriggerOn, the script interface's GScr_GetEntArray ("ev03_medkit_pickup_trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("ev03_tower_sniper"), the script interface's GScr_ForceSpawn, the script interface's ScrSentient_SetInt_30, the script interface's Ent_SetSightFlags, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_IsAlive, Scr_Wait, the script interface's GScr_IsAlive, the script interface's Scr_QueueNotify (3 times), the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_HudSetTextByHash, Scr_Wait (2 times), the script interface's Scr_QueueNotify, the script interface's GScr_HudSetTextByHash, the script interface's GScr_GetEntArray ("ev03_use_medpack_on_hawkins"), BroScr_TriggerOn, the script interface's Ent_SetTargetEnt, Scr_WaitTill, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev03_end_shooting_gallery"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_last_house_killspawner", "ev03_stop_shooting_gallery"), Scr_StartThread_ent_str_str_u_u_KASSRINE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify (2 times), Scr_Wait, the script interface's Scr_QueueNotify, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, Scr_Wait, the script interface's Actor_SetAllowedStances (2 times), the script interface's Ent_SetSightFlags, the script interface's GScr_GetNode ("targetname", "ev03_hawkins_goto_node_after_heal"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify (2 times), the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_QueueNotify, the script interface's Scr_ActorStopUseTurret, the script interface's GScr_GetNode ("targetname", "ev03_end_hawkins_node"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev03_end_denley_node"), the script interface's ScrIface_Alloc, a tail jump to 0x55CA0F, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev03_end_kelly_node"), the script interface's ScrIface_Alloc, a tail jump to 0x55CACD, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev03_end_bloomfield_node"), the script interface's ScrIface_Alloc, a tail jump to 0x55CB8B, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev03_end_hawkins_node"), the script interface's ScrPathNode_GetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, a tail jump to 0x55CCC3, Scr_Wait, a tail jump to 0x55CBCF, the script interface's GScr_GetNode ("targetname", "ev03_end_hawkins_node", "targetname", "ev03_end_hawkins_node"), the script interface's ScrPathNode_GetAngles, the script interface's GScr_GetNode, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetEntArray ("ev03_get_back_into_that_house"), the script interface's GScr_IsTouching, Scr_Wait, the script interface's GScr_IsTouching, a tail jump to 0x55CF35, the script interface's Scr_QueueNotify, a tail jump to 0x55CF56, the script interface's ScrIface_Alloc, a tail jump to 0x55CF7B, the script interface's Scr_CreateThread, a tail jump to 0x55CF9F, BroLvl_kasserine_Event2Dialogue, a tail jump to 0x55CFF8, the script interface's Scr_QueueNotify, the script interface's GScr_ZoneClearField34, a tail jump to 0x55D02C, the script interface's ScrIface_Alloc, a tail jump to 0x55D051, the script interface's Scr_CreateThread, Scr_Free (2 times) (notify hashes 0x3F000000, 0x5DCE489B, 0xF08047C6, 0x40000000, 0x25635B90, 0x3DCCCCCD, 0x5B5BA628, 0xE1C947CC, 0xA00232DD, 0x3E4CCCCD, 0xCFD6973A, 0x3B09A27D, 0x109BDEA0, 0x639E6AD3, 0x40200000, 0x40400000, 0xC1165808, 0x623195FE, 0xAA8EC407, 0xD6ACD94C, 0x44FA0000, 0x5B5A6E37, 0xFFFFFFFF); sets to 1 the bytes +0x84, +0x84, +0x84, +0x84, +0x84, +0x84, +0x84, +0x84, +0x980, +0x84, +0x84, +0x84, +0x0C, +0x90, +0x84 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_Event2Dialogue, BroLvl_kasserine_GoToNodeUntilNear, BroLvl_kasserine_HawkinsYap; in an SEH frame, its script strings released
void BroLvl_kassrine_SetGoalPosFromNode_Wait_sniper_position(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp;  // 0055B979 lea esp, [esp]
loc_0055B980:
    c.ecx = R32(0x921E04u);  // 0055B980 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x994u);  // 0055B986 mov eax, [ecx+0x994]
    c.edx = c.esp + 0x10u;  // 0055B98C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0055B990 push edx
    Push(c, c.eax);  // 0055B991 push eax
    CallAt(c, R32(0x922688u), 0x0055B998);  // 0055B992 call [0x00922688]
    Push(c, 0x3F000000u);  // 0055B998 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055B9A2);  // 0055B99D call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 0055B9A2 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0055B9A6 push eax
    c.ecx = c.esp + 0x74u;  // 0055B9A7 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0055B9AB push ecx
    CallAt(c, R32(0x922AB8u), 0x0055B9B2);  // 0055B9AC call [0x00922AB8]
    c.edx = R32(c.eax);  // 0055B9B2 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0055B9B4 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.edx);  // 0055B9BC mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055B9C0 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0055B9C3 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055B9C7 mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0055B9CA mov eax, [0x00921E04]
    c.ecx = c.esp + 0x48u;  // 0055B9CF lea ecx, [esp+0x48]
    W32(c.esp + 0x38u, c.edx);  // 0055B9D3 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x994u);  // 0055B9D7 mov eax, [eax+0x994]
    Push(c, c.ecx);  // 0055B9DD push ecx
    Push(c, c.eax);  // 0055B9DE push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0055B9DF movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0055B9E5 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0055B9EB movss [esp+0x58], xmm0
    CallAt(c, R32(0x922524u), 0x0055B9F7);  // 0055B9F1 call [0x00922524]
    c.edx = R32(c.esp + 0x50u);  // 0055B9F7 mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 0055B9FB mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 0055B9FF mov ecx, [esp+0x58]
    W32(c.esp + 0x68u, c.edx);  // 0055BA03 mov [esp+0x68], edx
    c.edx = c.esp + 0x38u;  // 0055BA07 lea edx, [esp+0x38]
    W32(c.esp + 0x6Cu, c.eax);  // 0055BA0B mov [esp+0x6C], eax
    Push(c, c.edx);  // 0055BA0F push edx
    c.eax = c.esp + 0x6Cu;  // 0055BA10 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0055BA14 push eax
    W32(c.esp + 0x78u, c.ecx);  // 0055BA15 mov [esp+0x78], ecx
    CallAt(c, R32(0x92226Cu), 0x0055BA1F);  // 0055BA19 call [0x0092226C]
    x87_push(c, double(F(0x83EFF8u)));  // 0055BA1F fld [0x0083EFF8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0055BA25 fxch st1
    c.esp = c.esp + 0x24u;  // 0055BA27 add esp, 0x24
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0055BA2A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0055BA2C fstp st0
    if (da > db) goto loc_0055B980;  // 0055BA2E jnbe 0x0055B980
    c.ecx = R32(0x921E04u);  // 0055BA34 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x994u);  // 0055BA3A mov eax, [ecx+0x994]
    Push(c, 0x5DCE489Bu);  // 0055BA40 push 0x5DCE489B
    Push(c, c.eax);  // 0055BA45 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BA4C);  // 0055BA46 call [0x009221A4]
    c.edx = R32(0x921E04u);  // 0055BA4C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x994u);  // 0055BA52 mov eax, [edx+0x994]
    Push(c, 0x0u);  // 0055BA58 push 0x00
    Push(c, 0x0u);  // 0055BA5A push 0x00
    Push(c, 0x0u);  // 0055BA5C push 0x00
    Push(c, c.eax);  // 0055BA5E push eax
    CallAt(c, R32(0x9223A0u), 0x0055BA65);  // 0055BA5F call [0x009223A0]
    c.eax = R32(c.esp + 0x28u);  // 0055BA65 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0055BA69 push eax
    c.ecx = c.esp + 0x8Cu;  // 0055BA6A lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0055BA71 push ecx
    CallAt(c, R32(0x922AB8u), 0x0055BA78);  // 0055BA72 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055BA78 mov ecx, [eax]
    c.esp = c.esp + 0x14u;  // 0055BA7A add esp, 0x14
    c.edx = c.esp;  // 0055BA7D mov edx, esp
    W32(c.edx, c.ecx);  // 0055BA7F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0055BA81 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0055BA84 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0055BA87 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0055BA8A push ecx
    c.ecx = R32(0x921E04u);  // 0055BA8B mov ecx, [0x00921E04]
    W32(c.edx + 0x8u, c.eax);  // 0055BA91 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x994u);  // 0055BA94 mov edx, [ecx+0x994]
    c.eax = c.esp;  // 0055BA9A mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 0055BA9C mov [esp+0xA0], esp
    W32(c.eax, c.edx);  // 0055BAA3 mov [eax], edx
    CallAt(c, 0x00531AA0, 0x0055BAAA);  // 0055BAA5 call 0x00531AA0
    c.eax = R32(0x921E04u);  // 0055BAAA mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055BAAF add esp, 0x10
    if (c.eax != 0) {  // 0055BAB4 jz 0x0055BABB
        c.eax = c.eax + 0x4u;  // 0055BAB6 add eax, 0x04
        goto loc_0055BABD;  // 0055BAB9 jmp 0x0055BABD
    }
    c.eax = 0u;  // 0055BABB xor eax, eax
loc_0055BABD:
    c.eax = R32(c.eax);  // 0055BABD mov eax, [eax]
    Push(c, 0xF08047C6u);  // 0055BABF push 0xF08047C6
    Push(c, c.eax);  // 0055BAC4 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BACB);  // 0055BAC5 call [0x009221A4]
    Push(c, 0x40000000u);  // 0055BACB push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0055BAD5);  // 0055BAD0 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0055BAD5 add esp, 0x0C
    Push(c, 0x80273Cu);  // 0055BAD8 push 0x80273C
    c.ecx = c.esp + 0x94u;  // 0055BADD lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BAE9);  // 0055BAE4 call 0x0011EB50
    Push(c, 0x0u);  // 0055BAE9 push 0x00
    Push(c, 0x0u);  // 0055BAEB push 0x00
    Push(c, 0x0u);  // 0055BAED push 0x00
    c.eax = c.esp + 0x9Cu;  // 0055BAEF lea eax, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055BAF6 push 0xD786B4C
    Push(c, c.eax);  // 0055BAFB push eax
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0055BAFC mov byte ptr [esp+0x98], bl
    CallAt(c, R32(0x9221C4u), 0x0055BB09);  // 0055BB03 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055BB09 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055BB0C lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055BB13 mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BB15 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BB22);  // 0055BB1D call 0x0011D640
    Push(c, 0x80272Cu);  // 0055BB22 push 0x80272C
    c.ecx = c.esp + 0x94u;  // 0055BB27 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BB33);  // 0055BB2E call 0x0011EB50
    Push(c, 0x0u);  // 0055BB33 push 0x00
    Push(c, 0x1u);  // 0055BB35 push 0x01
    Push(c, 0x25635B90u);  // 0055BB37 push 0x25635B90
    c.ecx = c.esp + 0x9Cu;  // 0055BB3C lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0055BB43 push ecx
    c.ebx = 0x8u;  // 0055BB44 mov ebx, 0x08
    Push(c, c.esi);  // 0055BB49 push esi
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0055BB4A mov byte ptr [esp+0x98], bl
    CallAt(c, R32(0x9221E4u), 0x0055BB57);  // 0055BB51 call [0x009221E4]
    c.edx = R32(0x921E04u);  // 0055BB57 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055BB5D add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055BB60 lea ecx, [esp+0x90]
    W32(c.edx + 0x8F8u, c.eax);  // 0055BB67 mov [edx+0x8F8], eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BB6D mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BB7A);  // 0055BB75 call 0x0011D640
    c.eax = 0x25635B90u;  // 0055BB7A mov eax, 0x25635B90
    Push(c, c.eax);  // 0055BB7F push eax
    Push(c, c.ecx);  // 0055BB80 push ecx
    c.eax = c.esp;  // 0055BB81 mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055BB83 mov [esp+0x98], esp
    W32(c.eax, c.esi);  // 0055BB8A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055BB91);  // 0055BB8C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0055BB91 add esp, 0x08
    Push(c, 0x80048Cu);  // 0055BB94 push 0x80048C
    c.ecx = c.esp + 0x94u;  // 0055BB99 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BBA5);  // 0055BBA0 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0055BBA5 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x994u);  // 0055BBAA mov eax, [eax+0x994]
    Push(c, 0x0u);  // 0055BBB0 push 0x00
    Push(c, 0x1u);  // 0055BBB2 push 0x01
    Push(c, 0x25635B90u);  // 0055BBB4 push 0x25635B90
    c.ecx = c.esp + 0x9Cu;  // 0055BBB9 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0055BBC0 push ecx
    Push(c, c.eax);  // 0055BBC1 push eax
    W8(c.esp + 0x98u, uint8_t(0x9u));  // 0055BBC2 mov byte ptr [esp+0x98], 0x09
    CallAt(c, R32(0x9221E4u), 0x0055BBD0);  // 0055BBCA call [0x009221E4]
    c.edx = R32(0x921E04u);  // 0055BBD0 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055BBD6 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055BBD9 lea ecx, [esp+0x90]
    W32(c.edx + 0x964u, c.eax);  // 0055BBE0 mov [edx+0x964], eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BBE6 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BBF3);  // 0055BBEE call 0x0011D640
    c.eax = 0x25635B90u;  // 0055BBF3 mov eax, 0x25635B90
    Push(c, c.eax);  // 0055BBF8 push eax
    Push(c, c.ecx);  // 0055BBF9 push ecx
    c.ecx = R32(0x921E04u);  // 0055BBFA mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x994u);  // 0055BC00 mov edx, [ecx+0x994]
    c.eax = c.esp;  // 0055BC06 mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055BC08 mov [esp+0x98], esp
    W32(c.eax, c.edx);  // 0055BC0F mov [eax], edx
    CallAt(c, 0x0011E570, 0x0055BC16);  // 0055BC11 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0055BC16 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8BCu);  // 0055BC1B mov eax, [eax+0x8BC]
    Push(c, c.eax);  // 0055BC21 push eax
    CallAt(c, R32(0x922540u), 0x0055BC28);  // 0055BC22 call [0x00922540]
    c.ecx = R32(0x921E04u);  // 0055BC28 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8F8u);  // 0055BC2E mov eax, [ecx+0x8F8]
    Push(c, c.eax);  // 0055BC34 push eax
    CallAt(c, R32(0x9221ECu), 0x0055BC3B);  // 0055BC35 call [0x009221EC]
    Push(c, 0x3DCCCCCDu);  // 0055BC3B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0055BC45);  // 0055BC40 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 0055BC45 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x964u);  // 0055BC4B mov eax, [edx+0x964]
    Push(c, c.eax);  // 0055BC51 push eax
    CallAt(c, R32(0x9221ECu), 0x0055BC58);  // 0055BC52 call [0x009221EC]
    c.esi = R32(0x921E04u);  // 0055BC58 mov esi, [0x00921E04]
    c.eax = c.esp + 0xA8u;  // 0055BC5E lea eax, [esp+0xA8]
    Push(c, 0x7F64F4u);  // 0055BC65 push 0x7F64F4
    Push(c, c.eax);  // 0055BC6A push eax
    c.esi = c.esi + 0x994u;  // 0055BC6B add esi, 0x994
    CallAt(c, 0x0011D890, 0x0055BC76);  // 0055BC71 call 0x0011D890
    c.eax = R32(c.eax);  // 0055BC76 mov eax, [eax]
    c.esi = R32(c.esi);  // 0055BC78 mov esi, [esi]
    Push(c, c.eax);  // 0055BC7A push eax
    Push(c, c.esi);  // 0055BC7B push esi
    CallAt(c, R32(0x9221A4u), 0x0055BC82);  // 0055BC7C call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 0055BC82 xorps xmm0, xmm0
    c.ecx = R32(0x921E04u);  // 0055BC85 mov ecx, [0x00921E04]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0055BC8B movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0055BC94 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055BC9D movss [esp+0x94], xmm0
    c.edx = R32(c.ecx + 0x994u);  // 0055BCA6 mov edx, [ecx+0x994]
    Push(c, c.edx);  // 0055BCAC push edx
    CallAt(c, R32(0x922B90u), 0x0055BCB3);  // 0055BCAD call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0055BCB3 add eax, 0x32
    W32(c.esp + 0xBCu, c.eax);  // 0055BCB6 mov [esp+0xBC], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xBCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0055BCBD fild [esp+0xBC]
    c.eax = R32(0x921E04u);  // 0055BCC4 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x994u);  // 0055BCC9 mov eax, [eax+0x994]
    c.ecx = c.esp + 0x90u;  // 0055BCCF lea ecx, [esp+0x90]
    FstpF(c, c.esp + 0xBCu);  // 0055BCD6 fstp [esp+0xBC]
    c.edx = R32(c.esp + 0xBCu);  // 0055BCDD mov edx, [esp+0xBC]
    Push(c, c.ecx);  // 0055BCE4 push ecx
    Push(c, c.edx);  // 0055BCE5 push edx
    Push(c, c.eax);  // 0055BCE6 push eax
    CallAt(c, R32(0x922558u), 0x0055BCED);  // 0055BCE7 call [0x00922558]
    c.esp = c.esp + 0x38u;  // 0055BCED add esp, 0x38
    Push(c, 0x80279Cu);  // 0055BCF0 push 0x80279C
    c.ecx = c.esp + 0x94u;  // 0055BCF5 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BD01);  // 0055BCFC call 0x0011EB50
    Push(c, c.ecx);  // 0055BD01 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055BD02 mov [esp+0x34], esp
    c.esi = c.esp;  // 0055BD06 mov esi, esp
    Push(c, 0x0u);  // 0055BD08 push 0x00
    Push(c, 0x0u);  // 0055BD0A push 0x00
    Push(c, 0x0u);  // 0055BD0C push 0x00
    c.eax = c.esp + 0xA0u;  // 0055BD0E lea eax, [esp+0xA0]
    Push(c, 0xD786B4Cu);  // 0055BD15 push 0xD786B4C
    Push(c, c.eax);  // 0055BD1A push eax
    W8(c.esp + 0x9Cu, uint8_t(0xAu));  // 0055BD1B mov byte ptr [esp+0x9C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0055BD29);  // 0055BD23 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055BD29 add esp, 0x14
    W32(c.esi, c.eax);  // 0055BD2C mov [esi], eax
    CallAt(c, 0x0019B940, 0x0055BD33);  // 0055BD2E call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0055BD33 add esp, 0x04
    c.ecx = c.esp + 0x90u;  // 0055BD36 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BD3D mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BD4A);  // 0055BD45 call 0x0011D640
    Push(c, 0x804C38u);  // 0055BD4A push 0x804C38
    c.ecx = c.esp + 0x94u;  // 0055BD4F lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BD5B);  // 0055BD56 call 0x0011EB50
    Push(c, c.ecx);  // 0055BD5B push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055BD5C mov [esp+0x34], esp
    c.esi = c.esp;  // 0055BD60 mov esi, esp
    Push(c, 0x0u);  // 0055BD62 push 0x00
    Push(c, 0x0u);  // 0055BD64 push 0x00
    Push(c, 0x0u);  // 0055BD66 push 0x00
    Push(c, 0xD786B4Cu);  // 0055BD68 push 0xD786B4C
    c.ecx = c.esp + 0xA4u;  // 0055BD6D lea ecx, [esp+0xA4]
    W8(c.esp + 0x98u, uint8_t(0xBu));  // 0055BD74 mov byte ptr [esp+0x98], 0x0B
    Push(c, c.ecx);  // 0055BD7C push ecx
    CallAt(c, R32(0x9221C4u), 0x0055BD83);  // 0055BD7D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055BD83 add esp, 0x14
    W32(c.esi, c.eax);  // 0055BD86 mov [esi], eax
    CallAt(c, 0x0019B940, 0x0055BD8D);  // 0055BD88 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0055BD8D add esp, 0x04
    c.ecx = c.esp + 0x90u;  // 0055BD90 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BD97 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BDA4);  // 0055BD9F call 0x0011D640
    Push(c, 0x804C38u);  // 0055BDA4 push 0x804C38
    c.ecx = c.esp + 0x94u;  // 0055BDA9 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BDB5);  // 0055BDB0 call 0x0011EB50
    Push(c, 0x0u);  // 0055BDB5 push 0x00
    Push(c, 0x0u);  // 0055BDB7 push 0x00
    Push(c, 0x0u);  // 0055BDB9 push 0x00
    c.edx = c.esp + 0x9Cu;  // 0055BDBB lea edx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055BDC2 push 0xD786B4C
    Push(c, c.edx);  // 0055BDC7 push edx
    W8(c.esp + 0x98u, uint8_t(0xCu));  // 0055BDC8 mov byte ptr [esp+0x98], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0055BDD6);  // 0055BDD0 call [0x009221C4]
    Push(c, 0xCu);  // 0055BDD6 push 0x0C
    c.esi = c.eax;  // 0055BDD8 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0055BDE0);  // 0055BDDA call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055BDE0 add esp, 0x18
    if (c.eax != 0) {  // 0055BDE5 jz 0x0055BDF9
        W32(c.eax, 0x7F5BA0u);  // 0055BDE7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x535060u);  // 0055BDED mov dword ptr [eax+0x04], 0x535060
        W32(c.eax + 0x8u, c.esi);  // 0055BDF4 mov [eax+0x08], esi
        goto loc_0055BDFB;  // 0055BDF7 jmp 0x0055BDFB
    }
    c.eax = 0u;  // 0055BDF9 xor eax, eax
loc_0055BDFB:
    Push(c, 0x0u);  // 0055BDFB push 0x00
    Push(c, c.eax);  // 0055BDFD push eax
    Push(c, c.esi);  // 0055BDFE push esi
    Push(c, 0x0u);  // 0055BDFF push 0x00
    Push(c, 0x0u);  // 0055BE01 push 0x00
    Push(c, 0x0u);  // 0055BE03 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055BE0B);  // 0055BE05 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055BE0B add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055BE0E lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BE15 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BE22);  // 0055BE1D call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055BE22 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055BE29 jz 0x0055BE30
        c.eax = c.eax + 0x4u;  // 0055BE2B add eax, 0x04
        goto loc_0055BE32;  // 0055BE2E jmp 0x0055BE32
    }
    c.eax = 0u;  // 0055BE30 xor eax, eax
loc_0055BE32:
    c.eax = R32(c.eax);  // 0055BE32 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055BE34 push 0x5B5BA628
    Push(c, c.eax);  // 0055BE39 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BE40);  // 0055BE3A call [0x009221A4]
    Push(c, 0x40000000u);  // 0055BE40 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0055BE4A);  // 0055BE45 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055BE4A mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0055BE4F add esp, 0x0C
    if (c.eax != 0) {  // 0055BE54 jz 0x0055BE5B
        c.ecx = c.eax + 0x4u;  // 0055BE56 lea ecx, [eax+0x04]
        goto loc_0055BE5D;  // 0055BE59 jmp 0x0055BE5D
    }
    c.ecx = 0u;  // 0055BE5B xor ecx, ecx
loc_0055BE5D:
    c.xmm[0] = X86Xmm{};  // 0055BE5D xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 0055BE60 mov esi, [ecx]
    Push(c, 0x18u);  // 0055BE62 push 0x18
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055BE64 movss [esp+0x94], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055BE6D lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055BE79);  // 0055BE73 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055BE79 add esp, 0x04
    if (c.eax != 0) {  // 0055BE7E jz 0x0055BEA4
        c.edx = R32(c.esp + 0x90u);  // 0055BE80 mov edx, [esp+0x90]
        W32(c.eax, 0x8023D4u);  // 0055BE87 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055BE8D mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055BE94 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0055BE97 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0055BE99 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebx);  // 0055BE9C mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.edx);  // 0055BE9F mov [eax+0x14], edx
        goto loc_0055BEA6;  // 0055BEA2 jmp 0x0055BEA6
    }
    c.eax = 0u;  // 0055BEA4 xor eax, eax
loc_0055BEA6:
    Push(c, 0x0u);  // 0055BEA6 push 0x00
    Push(c, c.eax);  // 0055BEA8 push eax
    Push(c, c.esi);  // 0055BEA9 push esi
    Push(c, 0x0u);  // 0055BEAA push 0x00
    Push(c, 0x0u);  // 0055BEAC push 0x00
    Push(c, 0x0u);  // 0055BEAE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055BEB6);  // 0055BEB0 call [0x0092216C]
    Push(c, 0x40000000u);  // 0055BEB6 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0055BEC0);  // 0055BEBB call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0055BEC0 add esp, 0x1C
    Push(c, 0x804C24u);  // 0055BEC3 push 0x804C24
    c.ecx = c.esp + 0x94u;  // 0055BEC8 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BED4);  // 0055BECF call 0x0011EB50
    Push(c, 0x0u);  // 0055BED4 push 0x00
    Push(c, 0x0u);  // 0055BED6 push 0x00
    Push(c, 0x0u);  // 0055BED8 push 0x00
    c.eax = c.esp + 0x9Cu;  // 0055BEDA lea eax, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055BEE1 push 0xD786B4C
    Push(c, c.eax);  // 0055BEE6 push eax
    W8(c.esp + 0x98u, uint8_t(0xDu));  // 0055BEE7 mov byte ptr [esp+0x98], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0055BEF5);  // 0055BEEF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055BEF5 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055BEF8 lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055BEFF mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BF01 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BF0E);  // 0055BF09 call 0x0011D640
    Push(c, 0x0u);  // 0055BF0E push 0x00
    Push(c, c.esi);  // 0055BF10 push esi
    CallAt(c, R32(0x922520u), 0x0055BF17);  // 0055BF11 call [0x00922520]
    c.esi = c.eax;  // 0055BF17 mov esi, eax
    Push(c, 0x1u);  // 0055BF19 push 0x01
    Push(c, c.esi);  // 0055BF1B push esi
    CallAt(c, R32(0x922E0Cu), 0x0055BF22);  // 0055BF1C call [0x00922E0C]
    Push(c, 0x0u);  // 0055BF22 push 0x00
    Push(c, 0x1u);  // 0055BF24 push 0x01
    Push(c, 0x1u);  // 0055BF26 push 0x01
    Push(c, c.esi);  // 0055BF28 push esi
    CallAt(c, R32(0x9223A0u), 0x0055BF2F);  // 0055BF29 call [0x009223A0]
    Push(c, 0xCu);  // 0055BF2F push 0x0C
    CallAt(c, R32(0x922928u), 0x0055BF37);  // 0055BF31 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0055BF37 add esp, 0x24
    if (c.eax != 0) {  // 0055BF3C jz 0x0055BF50
        W32(c.eax, 0x7F5BA0u);  // 0055BF3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x538620u);  // 0055BF44 mov dword ptr [eax+0x04], 0x538620
        W32(c.eax + 0x8u, c.esi);  // 0055BF4B mov [eax+0x08], esi
        goto loc_0055BF52;  // 0055BF4E jmp 0x0055BF52
    }
    c.eax = 0u;  // 0055BF50 xor eax, eax
loc_0055BF52:
    Push(c, 0x0u);  // 0055BF52 push 0x00
    Push(c, c.eax);  // 0055BF54 push eax
    Push(c, c.esi);  // 0055BF55 push esi
    Push(c, 0x0u);  // 0055BF56 push 0x00
    Push(c, 0x0u);  // 0055BF58 push 0x00
    Push(c, 0x0u);  // 0055BF5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055BF62);  // 0055BF5C call [0x0092216C]
    Push(c, 0xCu);  // 0055BF62 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055BF6A);  // 0055BF64 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0055BF6A add esp, 0x1C
    if (c.eax != 0) {  // 0055BF6F jz 0x0055BF83
        W32(c.eax, 0x7F5BA0u);  // 0055BF71 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531FB0u);  // 0055BF77 mov dword ptr [eax+0x04], 0x531FB0
        W32(c.eax + 0x8u, c.esi);  // 0055BF7E mov [eax+0x08], esi
        goto loc_0055BF85;  // 0055BF81 jmp 0x0055BF85
    }
    c.eax = 0u;  // 0055BF83 xor eax, eax
loc_0055BF85:
    Push(c, 0x0u);  // 0055BF85 push 0x00
    Push(c, c.eax);  // 0055BF87 push eax
    Push(c, c.esi);  // 0055BF88 push esi
    Push(c, 0x0u);  // 0055BF89 push 0x00
    Push(c, 0x0u);  // 0055BF8B push 0x00
    Push(c, 0x0u);  // 0055BF8D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055BF95);  // 0055BF8F call [0x0092216C]
    Push(c, c.esi);  // 0055BF95 push esi
    CallAt(c, R32(0x922210u), 0x0055BF9C);  // 0055BF96 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 0055BF9C add esp, 0x1C
    if (c.eax == 0) goto loc_0055BFBB;  // 0055BFA1 jz 0x0055BFBB
loc_0055BFA3:
    Push(c, 0x3F000000u);  // 0055BFA3 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055BFAD);  // 0055BFA8 call 0x0011E4F0
    Push(c, c.esi);  // 0055BFAD push esi
    CallAt(c, R32(0x922210u), 0x0055BFB4);  // 0055BFAE call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0055BFB4 add esp, 0x08
    if (c.eax != 0) goto loc_0055BFA3;  // 0055BFB9 jnz 0x0055BFA3
loc_0055BFBB:
    c.eax = R32(0x921E04u);  // 0055BFBB mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055BFC2 jz 0x0055BFC9
        c.eax = c.eax + 0x4u;  // 0055BFC4 add eax, 0x04
        goto loc_0055BFCB;  // 0055BFC7 jmp 0x0055BFCB
    }
    c.eax = 0u;  // 0055BFC9 xor eax, eax
loc_0055BFCB:
    c.eax = R32(c.eax);  // 0055BFCB mov eax, [eax]
    Push(c, 0xE1C947CCu);  // 0055BFCD push 0xE1C947CC
    Push(c, c.eax);  // 0055BFD2 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BFD9);  // 0055BFD3 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055BFD9 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055BFDE add esp, 0x08
    if (c.eax != 0) {  // 0055BFE3 jz 0x0055BFEA
        c.eax = c.eax + 0x4u;  // 0055BFE5 add eax, 0x04
        goto loc_0055BFEC;  // 0055BFE8 jmp 0x0055BFEC
    }
    c.eax = 0u;  // 0055BFEA xor eax, eax
loc_0055BFEC:
    c.eax = R32(c.eax);  // 0055BFEC mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055BFEE push 0x5B5BA628
    Push(c, c.eax);  // 0055BFF3 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BFFA);  // 0055BFF4 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055BFFA mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055BFFF add esp, 0x08
    if (c.eax != 0) {  // 0055C004 jz 0x0055C00B
        c.eax = c.eax + 0x4u;  // 0055C006 add eax, 0x04
        goto loc_0055C00D;  // 0055C009 jmp 0x0055C00D
    }
    c.eax = 0u;  // 0055C00B xor eax, eax
loc_0055C00D:
    c.eax = R32(c.eax);  // 0055C00D mov eax, [eax]
    Push(c, 0xA00232DDu);  // 0055C00F push 0xA00232DD
    Push(c, c.eax);  // 0055C014 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C01B);  // 0055C015 call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 0055C01B mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 0055C021 mov edx, [ecx+0x934]
    Push(c, 0x0u);  // 0055C027 push 0x00
    Push(c, c.edx);  // 0055C029 push edx
    CallAt(c, R32(0x922D14u), 0x0055C030);  // 0055C02A call [0x00922D14]
    c.eax = R32(0x921E04u);  // 0055C030 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x934u);  // 0055C035 mov ecx, [eax+0x934]
    Push(c, 0x0u);  // 0055C03B push 0x00
    Push(c, c.ecx);  // 0055C03D push ecx
    CallAt(c, R32(0x922E0Cu), 0x0055C044);  // 0055C03E call [0x00922E0C]
    c.eax = R32(0x921E04u);  // 0055C044 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055C049 add esp, 0x18
    if (c.eax != 0) {  // 0055C04E jz 0x0055C055
        c.ecx = c.eax + 0x4u;  // 0055C050 lea ecx, [eax+0x04]
        goto loc_0055C057;  // 0055C053 jmp 0x0055C057
    }
    c.ecx = 0u;  // 0055C055 xor ecx, ecx
loc_0055C057:
    LoadSS(c, 0, R32(0x83EB20u));  // 0055C057 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx);  // 0055C05F mov esi, [ecx]
    Push(c, 0x18u);  // 0055C061 push 0x18
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055C063 movss [esp+0x94], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055C06C lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055C078);  // 0055C072 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C078 add esp, 0x04
    if (c.eax != 0) {  // 0055C07D jz 0x0055C0A7
        c.ecx = R32(c.esp + 0x90u);  // 0055C07F mov ecx, [esp+0x90]
        W32(c.eax, 0x8023D4u);  // 0055C086 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055C08C mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055C093 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 0055C096 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 0055C098 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x9u);  // 0055C09B mov dword ptr [eax+0x10], 0x09
        W32(c.eax + 0x14u, c.ecx);  // 0055C0A2 mov [eax+0x14], ecx
        goto loc_0055C0A9;  // 0055C0A5 jmp 0x0055C0A9
    }
    c.eax = 0u;  // 0055C0A7 xor eax, eax
loc_0055C0A9:
    Push(c, 0x0u);  // 0055C0A9 push 0x00
    Push(c, c.eax);  // 0055C0AB push eax
    Push(c, c.esi);  // 0055C0AC push esi
    Push(c, 0x0u);  // 0055C0AD push 0x00
    Push(c, 0x0u);  // 0055C0AF push 0x00
    Push(c, 0x0u);  // 0055C0B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055C0B9);  // 0055C0B3 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0055C0B9 mov edx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x96Fu)));  // 0055C0BF mov al, byte ptr [edx+0x96F]
    c.esp = c.esp + 0x18u;  // 0055C0C5 add esp, 0x18
    if ((c.eax & 0xFF) != 0) goto loc_0055C10D;  // 0055C0CA jnz 0x0055C10D
    Push(c, 0x1CF0332u);  // 0055C0CC push 0x1CF0332
    CallAt(c, R32(0x922364u), 0x0055C0D7);  // 0055C0D1 call [0x00922364]
    c.eax = R32(0x921E04u);  // 0055C0D7 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Fu)));  // 0055C0DC mov cl, byte ptr [eax+0x96F]
    c.esp = c.esp + 0x4u;  // 0055C0E2 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0055C10D;  // 0055C0E7 jnz 0x0055C10D
    c.esp = c.esp;  // 0055C0E9 lea esp, [esp]
loc_0055C0F0:
    Push(c, 0x3E4CCCCDu);  // 0055C0F0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0055C0FA);  // 0055C0F5 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0055C0FA mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x96Fu)));  // 0055C100 mov al, byte ptr [ecx+0x96F]
    c.esp = c.esp + 0x4u;  // 0055C106 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0055C0F0;  // 0055C10B jz 0x0055C0F0
loc_0055C10D:
    Push(c, 0x3DCCCCCDu);  // 0055C10D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0055C117);  // 0055C112 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055C117 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055C11C add esp, 0x04
    if (c.eax != 0) {  // 0055C121 jz 0x0055C128
        c.eax = c.eax + 0x4u;  // 0055C123 add eax, 0x04
        goto loc_0055C12A;  // 0055C126 jmp 0x0055C12A
    }
    c.eax = 0u;  // 0055C128 xor eax, eax
loc_0055C12A:
    c.eax = R32(c.eax);  // 0055C12A mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055C12C push 0x5B5BA628
    Push(c, c.eax);  // 0055C131 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C138);  // 0055C132 call [0x009221A4]
    Push(c, 0xCFD6973Au);  // 0055C138 push 0xCFD6973A
    CallAt(c, R32(0x922364u), 0x0055C143);  // 0055C13D call [0x00922364]
    c.esp = c.esp + 0xCu;  // 0055C143 add esp, 0x0C
    Push(c, 0x804C08u);  // 0055C146 push 0x804C08
    c.ecx = c.esp + 0x94u;  // 0055C14B lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055C157);  // 0055C152 call 0x0011EB50
    Push(c, 0x0u);  // 0055C157 push 0x00
    Push(c, 0x0u);  // 0055C159 push 0x00
    Push(c, 0x0u);  // 0055C15B push 0x00
    c.edx = c.esp + 0x9Cu;  // 0055C15D lea edx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055C164 push 0xD786B4C
    Push(c, c.edx);  // 0055C169 push edx
    W8(c.esp + 0x98u, uint8_t(0xEu));  // 0055C16A mov byte ptr [esp+0x98], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0055C178);  // 0055C172 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055C178 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055C17B lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055C182 mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055C184 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055C191);  // 0055C18C call 0x0011D640
    Push(c, c.ecx);  // 0055C191 push ecx
    c.eax = c.esp;  // 0055C192 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0055C194 mov [esp+0x94], esp
    W32(c.eax, c.esi);  // 0055C19B mov [eax], esi
    CallAt(c, 0x0019B940, 0x0055C1A2);  // 0055C19D call 0x0019B940
    Push(c, 0x3B09A27Du);  // 0055C1A2 push 0x3B09A27D
    Push(c, c.esi);  // 0055C1A7 push esi
    CallAt(c, R32(0x9225C0u), 0x0055C1AE);  // 0055C1A8 call [0x009225C0]
    c.esp = c.esp + 0xCu;  // 0055C1AE add esp, 0x0C
    c.eax = 0xE2A210CFu;  // 0055C1B1 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055C1B6 push eax
    Push(c, c.ecx);  // 0055C1B7 push ecx
    c.eax = c.esp;  // 0055C1B8 mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055C1BA mov [esp+0x98], esp
    W32(c.eax, c.esi);  // 0055C1C1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055C1C8);  // 0055C1C3 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0055C1C8 mov eax, [0x00921E04]
    Push(c, c.esi);  // 0055C1CD push esi
    W8(c.eax + 0x980u, uint8_t(0x1u));  // 0055C1CE mov byte ptr [eax+0x980], 0x01
    CallAt(c, R32(0x922540u), 0x0055C1DB);  // 0055C1D5 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0055C1DB add esp, 0x0C
    Push(c, 0x80423Cu);  // 0055C1DE push 0x80423C
    c.ecx = c.esp + 0x94u;  // 0055C1E3 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055C1EF);  // 0055C1EA call 0x0011EB50
    Push(c, 0x0u);  // 0055C1EF push 0x00
    Push(c, 0x0u);  // 0055C1F1 push 0x00
    Push(c, 0x0u);  // 0055C1F3 push 0x00
    c.ecx = c.esp + 0x9Cu;  // 0055C1F5 lea ecx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055C1FC push 0xD786B4C
    Push(c, c.ecx);  // 0055C201 push ecx
    W8(c.esp + 0x98u, uint8_t(0xFu));  // 0055C202 mov byte ptr [esp+0x98], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0055C210);  // 0055C20A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055C210 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055C213 lea ecx, [esp+0x90]
    c.edi = c.eax;  // 0055C21A mov edi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055C21C mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055C229);  // 0055C224 call 0x0011D640
    Push(c, 0x14u);  // 0055C229 push 0x14
    CallAt(c, R32(0x922928u), 0x0055C231);  // 0055C22B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C231 add esp, 0x04
    if (c.eax != 0) {  // 0055C236 jz 0x0055C255
        W32(c.eax, 0x8023C8u);  // 0055C238 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0055C23E mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.edi);  // 0055C245 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2u);  // 0055C248 mov dword ptr [eax+0x0C], 0x02
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0055C24F mov byte ptr [eax+0x10], 0x00
        goto loc_0055C257;  // 0055C253 jmp 0x0055C257
    }
    c.eax = 0u;  // 0055C255 xor eax, eax
loc_0055C257:
    Push(c, 0x0u);  // 0055C257 push 0x00
    Push(c, c.eax);  // 0055C259 push eax
    Push(c, c.edi);  // 0055C25A push edi
    Push(c, 0x0u);  // 0055C25B push 0x00
    Push(c, 0x0u);  // 0055C25D push 0x00
    Push(c, 0x0u);  // 0055C25F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055C267);  // 0055C261 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055C267 add esp, 0x18
    Push(c, 0x8042BCu);  // 0055C26A push 0x8042BC
    c.ecx = c.esp + 0x20u;  // 0055C26F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055C278);  // 0055C273 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0055C278 mov eax, [0x00921E04]
    ua = c.eax;
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 0055C27F mov byte ptr [esp+0x84], 0x10
    if (ua != 0) {  // 0055C287 jz 0x0055C28E
        c.ebp = c.eax + 0x4u;  // 0055C289 lea ebp, [eax+0x04]
        goto loc_0055C290;  // 0055C28C jmp 0x0055C290
    }
    c.ebp = 0u;  // 0055C28E xor ebp, ebp
loc_0055C290:
    Push(c, 0x804258u);  // 0055C290 push 0x804258
    c.ecx = c.esp + 0x34u;  // 0055C295 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0055C29E);  // 0055C299 call 0x0011EB50
    c.esi = c.eax;  // 0055C29E mov esi, eax
    Push(c, 0x0u);  // 0055C2A0 push 0x00
    Push(c, 0x0u);  // 0055C2A2 push 0x00
    Push(c, 0x0u);  // 0055C2A4 push 0x00
    c.edx = c.esp + 0x28u;  // 0055C2A6 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055C2AA push 0xD786B4C
    Push(c, c.edx);  // 0055C2AF push edx
    W8(c.esp + 0x98u, uint8_t(0x11u));  // 0055C2B0 mov byte ptr [esp+0x98], 0x11
    CallAt(c, R32(0x9221C4u), 0x0055C2BE);  // 0055C2B8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055C2BE add esp, 0x14
    W32(c.esp + 0x2Cu, c.eax);  // 0055C2C1 mov [esp+0x2C], eax
    c.eax = c.esp + 0x2Cu;  // 0055C2C5 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0055C2C9 push eax
    c.ecx = c.esp + 0x94u;  // 0055C2CA lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0055C2D1 push ecx
    Push(c, c.esi);  // 0055C2D2 push esi
    c.edx = c.esp + 0x34u;  // 0055C2D3 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0055C2D7 push edx
    Push(c, c.ecx);  // 0055C2D8 push ecx
    c.ecx = R32(c.ebp);  // 0055C2D9 mov ecx, [ebp]
    c.eax = c.esp;  // 0055C2DC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0055C2DE mov [esp+0x48], esp
    Push(c, 0x53B780u);  // 0055C2E2 push 0x53B780
    Push(c, 0x0u);  // 0055C2E7 push 0x00
    Push(c, 0x0u);  // 0055C2E9 push 0x00
    Push(c, 0x0u);  // 0055C2EB push 0x00
    Push(c, 0x0u);  // 0055C2ED push 0x00
    W8(c.esp + 0xB8u, uint8_t(0x0u));  // 0055C2EF mov byte ptr [esp+0xB8], 0x00
    W32(c.esp + 0x50u, 0x1DBu);  // 0055C2F7 mov dword ptr [esp+0x50], 0x1DB
    W32(c.eax, c.ecx);  // 0055C2FF mov [eax], ecx
    CallAt(c, 0x005655D0, 0x0055C306);  // 0055C301 call 0x005655D0
    c.esp = c.esp + 0x28u;  // 0055C306 add esp, 0x28
    c.ecx = c.esp + 0x30u;  // 0055C309 lea ecx, [esp+0x30]
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 0055C30D mov byte ptr [esp+0x84], 0x10
    CallAt(c, 0x0011D640, 0x0055C31A);  // 0055C315 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055C31A lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055C31E mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055C32B);  // 0055C326 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055C32B mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055C332 jz 0x0055C339
        c.eax = c.eax + 0x4u;  // 0055C334 add eax, 0x04
        goto loc_0055C33B;  // 0055C337 jmp 0x0055C33B
    }
    c.eax = 0u;  // 0055C339 xor eax, eax
loc_0055C33B:
    c.esi = R32(c.eax);  // 0055C33B mov esi, [eax]
    Push(c, 0xCu);  // 0055C33D push 0x0C
    CallAt(c, R32(0x922928u), 0x0055C345);  // 0055C33F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C345 add esp, 0x04
    if (c.eax != 0) {  // 0055C34A jz 0x0055C35E
        W32(c.eax, 0x7F5BA0u);  // 0055C34C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x553030u);  // 0055C352 mov dword ptr [eax+0x04], 0x553030
        W32(c.eax + 0x8u, c.esi);  // 0055C359 mov [eax+0x08], esi
        goto loc_0055C360;  // 0055C35C jmp 0x0055C360
    }
    c.eax = 0u;  // 0055C35E xor eax, eax
loc_0055C360:
    Push(c, 0x0u);  // 0055C360 push 0x00
    Push(c, c.eax);  // 0055C362 push eax
    Push(c, c.esi);  // 0055C363 push esi
    Push(c, 0x0u);  // 0055C364 push 0x00
    Push(c, 0x0u);  // 0055C366 push 0x00
    Push(c, 0x0u);  // 0055C368 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055C370);  // 0055C36A call [0x0092216C]
    Push(c, 0x3F000000u);  // 0055C370 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055C37A);  // 0055C375 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055C37A mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0055C37F add esp, 0x1C
    if (c.eax != 0) {  // 0055C384 jz 0x0055C38B
        c.eax = c.eax + 0x4u;  // 0055C386 add eax, 0x04
        goto loc_0055C38D;  // 0055C389 jmp 0x0055C38D
    }
    c.eax = 0u;  // 0055C38B xor eax, eax
loc_0055C38D:
    c.eax = R32(c.eax);  // 0055C38D mov eax, [eax]
    Push(c, 0x109BDEA0u);  // 0055C38F push 0x109BDEA0
    Push(c, c.eax);  // 0055C394 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C39B);  // 0055C395 call [0x009221A4]
    Push(c, 0x639E6AD3u);  // 0055C39B push 0x639E6AD3
    Push(c, c.edi);  // 0055C3A0 push edi
    CallAt(c, R32(0x9221A4u), 0x0055C3A7);  // 0055C3A1 call [0x009221A4]
    c.edx = R32(0x921E04u);  // 0055C3A7 mov edx, [0x00921E04]
    Push(c, 0x40200000u);  // 0055C3AD push 0x40200000
    W32(c.edx + 0x874u, 0x0u);  // 0055C3B2 mov dword ptr [edx+0x874], 0x00
    CallAt(c, 0x0011E4F0, 0x0055C3C1);  // 0055C3BC call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055C3C1 mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055C3C6 add esp, 0x14
    if (c.eax != 0) {  // 0055C3CB jz 0x0055C3D2
        c.eax = c.eax + 0x4u;  // 0055C3CD add eax, 0x04
        goto loc_0055C3D4;  // 0055C3D0 jmp 0x0055C3D4
    }
    c.eax = 0u;  // 0055C3D2 xor eax, eax
loc_0055C3D4:
    c.eax = R32(c.eax);  // 0055C3D4 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055C3D6 push 0x5B5BA628
    Push(c, c.eax);  // 0055C3DB push eax
    CallAt(c, R32(0x9221A4u), 0x0055C3E2);  // 0055C3DC call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055C3E2 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 0055C3E7 mov ecx, [eax+0x890]
    c.ebp = 0u;  // 0055C3ED xor ebp, ebp
    Push(c, c.ebp);  // 0055C3EF push ebp
    Push(c, c.ecx);  // 0055C3F0 push ecx
    CallAt(c, R32(0x922D14u), 0x0055C3F7);  // 0055C3F1 call [0x00922D14]
    c.edx = R32(0x921E04u);  // 0055C3F7 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055C3FD mov eax, [edx+0x890]
    Push(c, c.ebp);  // 0055C403 push ebp
    Push(c, c.eax);  // 0055C404 push eax
    CallAt(c, R32(0x922E0Cu), 0x0055C40B);  // 0055C405 call [0x00922E0C]
    Push(c, 0x40400000u);  // 0055C40B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0055C415);  // 0055C410 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0055C415 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x890u);  // 0055C41B mov eax, [ecx+0x890]
    Push(c, 0xC1165808u);  // 0055C421 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055C426 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055C42B push 0xC1165808
    Push(c, c.eax);  // 0055C430 push eax
    CallAt(c, R32(0x922710u), 0x0055C437);  // 0055C431 call [0x00922710]
    c.edx = R32(0x921E04u);  // 0055C437 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055C43D mov eax, [edx+0x934]
    Push(c, 0xC1165808u);  // 0055C443 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055C448 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055C44D push 0xC1165808
    Push(c, c.eax);  // 0055C452 push eax
    CallAt(c, R32(0x922710u), 0x0055C459);  // 0055C453 call [0x00922710]
    c.eax = R32(0x921E04u);  // 0055C459 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 0055C45E mov eax, [eax+0x890]
    Push(c, c.ebp);  // 0055C464 push ebp
    Push(c, 0x1u);  // 0055C465 push 0x01
    Push(c, 0x1u);  // 0055C467 push 0x01
    Push(c, c.eax);  // 0055C469 push eax
    CallAt(c, R32(0x9223A0u), 0x0055C470);  // 0055C46A call [0x009223A0]
    c.esp = c.esp + 0x4Cu;  // 0055C470 add esp, 0x4C
    Push(c, 0x82DDA8u);  // 0055C473 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055C478 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055C481);  // 0055C47C call 0x0011EB50
    SetLow8(c.ebx, 0x12u);  // 0055C481 mov bl, 0x12
    Push(c, 0x804BE4u);  // 0055C483 push 0x804BE4
    c.ecx = c.esp + 0x94u;  // 0055C488 lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055C48F mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055C49B);  // 0055C496 call 0x0011EB50
    Push(c, c.ebp);  // 0055C49B push ebp
    Push(c, c.ebp);  // 0055C49C push ebp
    c.ecx = c.esp + 0x24u;  // 0055C49D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055C4A1 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055C4A2 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055C4A9 push edx
    W8(c.esp + 0x94u, uint8_t(0x13u));  // 0055C4AA mov byte ptr [esp+0x94], 0x13
    CallAt(c, R32(0x9221CCu), 0x0055C4B8);  // 0055C4B2 call [0x009221CC]
    c.esi = c.eax;  // 0055C4B8 mov esi, eax
    c.eax = R32(0x921E04u);  // 0055C4BA mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x890u);  // 0055C4BF mov edi, [eax+0x890]
    c.esp = c.esp + 0x10u;  // 0055C4C5 add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 0055C4C8 cmp esi, 0xFFFFFFFF
    Push(c, 0x14u);  // 0055C4CB push 0x14
    if (zf) c.esi = c.ebp;  // 0055C4CD cmovz esi, ebp
    CallAt(c, R32(0x922928u), 0x0055C4D6);  // 0055C4D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C4D6 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055C4DB jz 0x0055C4F9
        W32(c.eax, 0x8023BCu);  // 0055C4DD mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055C4E3 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055C4EA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055C4ED mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x400u);  // 0055C4F0 mov dword ptr [eax+0x10], 0x400
        goto loc_0055C4FB;  // 0055C4F7 jmp 0x0055C4FB
    }
    c.eax = 0u;  // 0055C4F9 xor eax, eax
loc_0055C4FB:
    Push(c, c.ebp);  // 0055C4FB push ebp
    Push(c, c.eax);  // 0055C4FC push eax
    Push(c, c.edi);  // 0055C4FD push edi
    Push(c, c.ebp);  // 0055C4FE push ebp
    Push(c, c.ebp);  // 0055C4FF push ebp
    Push(c, c.ebp);  // 0055C500 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055C507);  // 0055C501 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055C507 add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055C50A lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055C511 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055C51D);  // 0055C518 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055C51D lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055C521 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055C52E);  // 0055C529 call 0x0011D640
    Push(c, c.ecx);  // 0055C52E push ecx
    c.eax = c.esp;  // 0055C52F mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0055C531 mov [esp+0x94], esp
    Push(c, c.ecx);  // 0055C538 push ecx
    W32(c.eax, 0x28u);  // 0055C539 mov dword ptr [eax], 0x28
    c.eax = c.esp;  // 0055C53F mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055C541 mov [esp+0x98], esp
    W32(c.eax, 0xFu);  // 0055C548 mov dword ptr [eax], 0x0F
    CallAt(c, 0x00537B20, 0x0055C553);  // 0055C54E call 0x00537B20
    c.eax = R32(0x921E04u);  // 0055C553 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055C558 add esp, 0x08
    if (c.eax != c.ebp) {  // 0055C55D jz 0x0055C564
        c.eax = c.eax + 0x4u;  // 0055C55F add eax, 0x04
        goto loc_0055C566;  // 0055C562 jmp 0x0055C566
    }
    c.eax = 0u;  // 0055C564 xor eax, eax
loc_0055C566:
    c.eax = R32(c.eax);  // 0055C566 mov eax, [eax]
    Push(c, 0x623195FEu);  // 0055C568 push 0x623195FE
    Push(c, c.eax);  // 0055C56D push eax
    CallAt(c, R32(0x9221A4u), 0x0055C574);  // 0055C56E call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055C574 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055C579 add esp, 0x08
    if (c.eax != c.ebp) {  // 0055C57E jz 0x0055C585
        c.eax = c.eax + 0x4u;  // 0055C580 add eax, 0x04
        goto loc_0055C587;  // 0055C583 jmp 0x0055C587
    }
    c.eax = 0u;  // 0055C585 xor eax, eax
loc_0055C587:
    c.esi = R32(c.eax);  // 0055C587 mov esi, [eax]
    Push(c, 0x10u);  // 0055C589 push 0x10
    CallAt(c, R32(0x922928u), 0x0055C591);  // 0055C58B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C591 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055C596 jz 0x0055C5AE
        W32(c.eax, 0x7F4ADCu);  // 0055C598 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x541810u);  // 0055C59E mov dword ptr [eax+0x04], 0x541810
        W32(c.eax + 0x8u, c.esi);  // 0055C5A5 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0055C5A8 mov byte ptr [eax+0x0C], 0x01
        goto loc_0055C5B0;  // 0055C5AC jmp 0x0055C5B0
    }
    c.eax = 0u;  // 0055C5AE xor eax, eax
loc_0055C5B0:
    Push(c, c.ebp);  // 0055C5B0 push ebp
    Push(c, c.eax);  // 0055C5B1 push eax
    Push(c, c.esi);  // 0055C5B2 push esi
    Push(c, c.ebp);  // 0055C5B3 push ebp
    Push(c, c.ebp);  // 0055C5B4 push ebp
    Push(c, c.ebp);  // 0055C5B5 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055C5BC);  // 0055C5B6 call [0x0092216C]
    Push(c, 0x40000000u);  // 0055C5BC push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0055C5C6);  // 0055C5C1 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055C5C6 mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0055C5CB add esp, 0x1C
    if (c.eax != c.ebp) {  // 0055C5D0 jz 0x0055C5D7
        c.eax = c.eax + 0x4u;  // 0055C5D2 add eax, 0x04
        goto loc_0055C5D9;  // 0055C5D5 jmp 0x0055C5D9
    }
    c.eax = 0u;  // 0055C5D7 xor eax, eax
loc_0055C5D9:
    c.eax = R32(c.eax);  // 0055C5D9 mov eax, [eax]
    Push(c, 0xAA8EC407u);  // 0055C5DB push 0xAA8EC407
    Push(c, c.eax);  // 0055C5E0 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C5E7);  // 0055C5E1 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055C5E7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055C5EC add esp, 0x08
    if (c.eax != c.ebp) {  // 0055C5F1 jz 0x0055C5F8
        c.eax = c.eax + 0x4u;  // 0055C5F3 add eax, 0x04
        goto loc_0055C5FA;  // 0055C5F6 jmp 0x0055C5FA
    }
    c.eax = 0u;  // 0055C5F8 xor eax, eax
loc_0055C5FA:
    c.eax = R32(c.eax);  // 0055C5FA mov eax, [eax]
    Push(c, 0xD6ACD94Cu);  // 0055C5FC push 0xD6ACD94C
    Push(c, c.eax);  // 0055C601 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C608);  // 0055C602 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0055C608 add esp, 0x08
    W32(c.esp + 0x40u, c.ebp);  // 0055C60B mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 0055C60F mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 0055C613 mov [esp+0x48], ebp
    Push(c, 0x83208Cu);  // 0055C617 push 0x83208C
    c.ecx = c.esp + 0x94u;  // 0055C61C lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t(0x14u));  // 0055C623 mov byte ptr [esp+0x88], 0x14
    CallAt(c, 0x0011EB50, 0x0055C630);  // 0055C62B call 0x0011EB50
    c.ecx = c.esp + 0x90u;  // 0055C630 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 0055C637 push ecx
    c.edx = c.esp + 0x44u;  // 0055C638 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0055C63C push edx
    W8(c.esp + 0x8Cu, uint8_t(0x15u));  // 0055C63D mov byte ptr [esp+0x8C], 0x15
    CallAt(c, R32(0x9223D0u), 0x0055C64B);  // 0055C645 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0055C64B add esp, 0x08
    c.ecx = c.esp + 0x90u;  // 0055C64E lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055C655 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055C662);  // 0055C65D call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 0055C662 mov eax, [esp+0x48]
    c.ecx = 0u;  // 0055C666 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0055C66A setnle cl
    if (c.ecx == c.ebp) goto loc_0055C71C;  // 0055C66F jz 0x0055C71C
    c.edi = 0u;  // 0055C675 xor edi, edi
    c.esi = 0x1u;  // 0055C677 mov esi, 0x01
    c.esp = c.esp;  // 0055C67C lea esp, [esp]
loc_0055C680:
    c.ebx = c.esi - 0x1u;  // 0055C680 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0055C685 jnb 0x0055C68F
        c.eax = R32(c.esp + 0x40u);  // 0055C687 mov eax, [esp+0x40]
        c.eax = c.eax + c.edi;  // 0055C68B add eax, edi
        goto loc_0055C6A4;  // 0055C68D jmp 0x0055C6A4
    }
    c.ecx = c.esi + 0x3u;  // 0055C68F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0055C692 push ecx
    Push(c, c.esi);  // 0055C693 push esi
    c.ecx = c.esp + 0x48u;  // 0055C694 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0055C69D);  // 0055C698 call 0x00015A90
    c.edx = R32(c.esp + 0x40u);  // 0055C69D mov edx, [esp+0x40]
    c.eax = c.edx + c.edi * 1;  // 0055C6A1 lea eax, [edx+edi*1]
loc_0055C6A4:
    c.eax = R32(c.eax);  // 0055C6A4 mov eax, [eax]
    Push(c, c.eax);  // 0055C6A6 push eax
    CallAt(c, R32(0x922210u), 0x0055C6AD);  // 0055C6A7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0055C6AD add esp, 0x04
    if (c.eax == 0) goto loc_0055C702;  // 0055C6B2 jz 0x0055C702
    c.xmm[0] = X86Xmm{};  // 0055C6B4 xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x48u);
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0055C6BB movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0055C6C1 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0055C6C7 movss [esp+0x6C], xmm0
    if (ua < ub) {  // 0055C6CD jnb 0x0055C6D7
        c.eax = R32(c.esp + 0x40u);  // 0055C6CF mov eax, [esp+0x40]
        c.eax = c.eax + c.edi;  // 0055C6D3 add eax, edi
        goto loc_0055C6EC;  // 0055C6D5 jmp 0x0055C6EC
    }
    c.ecx = c.esi + 0x3u;  // 0055C6D7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0055C6DA push ecx
    Push(c, c.esi);  // 0055C6DB push esi
    c.ecx = c.esp + 0x48u;  // 0055C6DC lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0055C6E5);  // 0055C6E0 call 0x00015A90
    c.edx = R32(c.esp + 0x40u);  // 0055C6E5 mov edx, [esp+0x40]
    c.eax = c.edx + c.edi * 1;  // 0055C6E9 lea eax, [edx+edi*1]
loc_0055C6EC:
    c.eax = R32(c.eax);  // 0055C6EC mov eax, [eax]
    c.ecx = c.esp + 0x64u;  // 0055C6EE lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0055C6F2 push ecx
    Push(c, 0x44FA0000u);  // 0055C6F3 push 0x44FA0000
    Push(c, c.eax);  // 0055C6F8 push eax
    CallAt(c, R32(0x922558u), 0x0055C6FF);  // 0055C6F9 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0055C6FF add esp, 0x0C
loc_0055C702:
    c.eax = R32(c.esp + 0x48u);  // 0055C702 mov eax, [esp+0x48]
    c.esi = c.esi + 1u;  // 0055C706 inc esi
    c.ecx = 0u;  // 0055C707 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 0055C709 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0055C70C lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0055C711 setl cl
    if (c.ecx != c.ebp) goto loc_0055C680;  // 0055C716 jnz 0x0055C680
loc_0055C71C:
    c.ecx = R32(0x921E04u);  // 0055C71C mov ecx, [0x00921E04]
    if (c.ecx != c.ebp) {  // 0055C724 jz 0x0055C72B
        c.eax = c.ecx + 0x4u;  // 0055C726 lea eax, [ecx+0x04]
        goto loc_0055C72D;  // 0055C729 jmp 0x0055C72D
    }
    c.eax = 0u;  // 0055C72B xor eax, eax
loc_0055C72D:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0055C72D movss xmm0, dword ptr [0x0083EC9C]
    c.esi = R32(c.eax);  // 0055C735 mov esi, [eax]
    Push(c, 0x18u);  // 0055C737 push 0x18
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055C739 movss [esp+0x94], xmm0
    c.edi = c.ecx + 0x8C0u;  // 0055C742 lea edi, [ecx+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055C74E);  // 0055C748 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C74E add esp, 0x04
    if (c.eax != c.ebp) {  // 0055C753 jz 0x0055C77D
        c.edx = R32(c.esp + 0x90u);  // 0055C755 mov edx, [esp+0x90]
        W32(c.eax, 0x8023D4u);  // 0055C75C mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055C762 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055C769 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0055C76C mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0055C76E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0xBu);  // 0055C771 mov dword ptr [eax+0x10], 0x0B
        W32(c.eax + 0x14u, c.edx);  // 0055C778 mov [eax+0x14], edx
        goto loc_0055C77F;  // 0055C77B jmp 0x0055C77F
    }
    c.eax = 0u;  // 0055C77D xor eax, eax
loc_0055C77F:
    Push(c, c.ebp);  // 0055C77F push ebp
    Push(c, c.eax);  // 0055C780 push eax
    Push(c, c.esi);  // 0055C781 push esi
    Push(c, c.ebp);  // 0055C782 push ebp
    Push(c, c.ebp);  // 0055C783 push ebp
    Push(c, c.ebp);  // 0055C784 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055C78B);  // 0055C785 call [0x0092216C]
    Push(c, 0x40400000u);  // 0055C78B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0055C795);  // 0055C790 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0055C795 add esp, 0x1C
    Push(c, 0x83208Cu);  // 0055C798 push 0x83208C
    c.ecx = c.esp + 0x94u;  // 0055C79D lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055C7A9);  // 0055C7A4 call 0x0011EB50
    c.eax = c.esp + 0x90u;  // 0055C7A9 lea eax, [esp+0x90]
    Push(c, c.eax);  // 0055C7B0 push eax
    c.ecx = c.esp + 0x44u;  // 0055C7B1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0055C7B5 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x16u));  // 0055C7B6 mov byte ptr [esp+0x8C], 0x16
    CallAt(c, R32(0x9223D0u), 0x0055C7C4);  // 0055C7BE call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0055C7C4 add esp, 0x08
    c.ecx = c.esp + 0x90u;  // 0055C7C7 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055C7CE mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055C7DB);  // 0055C7D6 call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 0055C7DB mov eax, [esp+0x48]
    c.ecx = 0u;  // 0055C7DF xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0055C7E3 setnle cl
    if (c.ecx == c.ebp) goto loc_0055C895;  // 0055C7E8 jz 0x0055C895
    c.edi = 0u;  // 0055C7EE xor edi, edi
    c.esi = 0x1u;  // 0055C7F0 mov esi, 0x01
loc_0055C7F5:
    c.ebx = c.esi - 0x1u;  // 0055C7F5 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0055C7FA jnb 0x0055C805
        c.edx = R32(c.esp + 0x40u);  // 0055C7FC mov edx, [esp+0x40]
        c.eax = c.edx + c.edi * 1;  // 0055C800 lea eax, [edx+edi*1]
        goto loc_0055C81A;  // 0055C803 jmp 0x0055C81A
    }
    c.eax = c.esi + 0x3u;  // 0055C805 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0055C808 push eax
    Push(c, c.esi);  // 0055C809 push esi
    c.ecx = c.esp + 0x48u;  // 0055C80A lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0055C813);  // 0055C80E call 0x00015A90
    c.ecx = R32(c.esp + 0x40u);  // 0055C813 mov ecx, [esp+0x40]
    c.eax = c.ecx + c.edi * 1;  // 0055C817 lea eax, [ecx+edi*1]
loc_0055C81A:
    c.eax = R32(c.eax);  // 0055C81A mov eax, [eax]
    Push(c, c.eax);  // 0055C81C push eax
    CallAt(c, R32(0x922210u), 0x0055C823);  // 0055C81D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0055C823 add esp, 0x04
    if (c.eax == 0) goto loc_0055C879;  // 0055C828 jz 0x0055C879
    c.xmm[0] = X86Xmm{};  // 0055C82A xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x48u);
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0055C831 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0055C837 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0055C83D movss [esp+0x6C], xmm0
    if (ua < ub) {  // 0055C843 jnb 0x0055C84E
        c.edx = R32(c.esp + 0x40u);  // 0055C845 mov edx, [esp+0x40]
        c.eax = c.edx + c.edi * 1;  // 0055C849 lea eax, [edx+edi*1]
        goto loc_0055C863;  // 0055C84C jmp 0x0055C863
    }
    c.eax = c.esi + 0x3u;  // 0055C84E lea eax, [esi+0x03]
    Push(c, c.eax);  // 0055C851 push eax
    Push(c, c.esi);  // 0055C852 push esi
    c.ecx = c.esp + 0x48u;  // 0055C853 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0055C85C);  // 0055C857 call 0x00015A90
    c.ecx = R32(c.esp + 0x40u);  // 0055C85C mov ecx, [esp+0x40]
    c.eax = c.ecx + c.edi * 1;  // 0055C860 lea eax, [ecx+edi*1]
loc_0055C863:
    c.eax = R32(c.eax);  // 0055C863 mov eax, [eax]
    c.edx = c.esp + 0x64u;  // 0055C865 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0055C869 push edx
    Push(c, 0x44FA0000u);  // 0055C86A push 0x44FA0000
    Push(c, c.eax);  // 0055C86F push eax
    CallAt(c, R32(0x922558u), 0x0055C876);  // 0055C870 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0055C876 add esp, 0x0C
loc_0055C879:
    c.eax = R32(c.esp + 0x48u);  // 0055C879 mov eax, [esp+0x48]
    c.esi = c.esi + 1u;  // 0055C87D inc esi
    c.edx = 0u;  // 0055C87E xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0055C880 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0055C883 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0055C888 setl dl
    c.ecx = c.edx;  // 0055C88B mov ecx, edx
    if (c.ecx != c.ebp) goto loc_0055C7F5;  // 0055C88F jnz 0x0055C7F5
loc_0055C895:
    c.eax = R32(0x921E04u);  // 0055C895 mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 0055C89C jz 0x0055C8A3
        c.eax = c.eax + 0x4u;  // 0055C89E add eax, 0x04
        goto loc_0055C8A5;  // 0055C8A1 jmp 0x0055C8A5
    }
    c.eax = 0u;  // 0055C8A3 xor eax, eax
loc_0055C8A5:
    c.eax = R32(c.eax);  // 0055C8A5 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055C8A7 push 0x5B5BA628
    Push(c, c.eax);  // 0055C8AC push eax
    CallAt(c, R32(0x9221A4u), 0x0055C8B3);  // 0055C8AD call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055C8B3 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 0055C8B8 mov eax, [eax+0x890]
    Push(c, c.eax);  // 0055C8BE push eax
    CallAt(c, R32(0x922730u), 0x0055C8C5);  // 0055C8BF call [0x00922730]
    c.esp = c.esp + 0xCu;  // 0055C8C5 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0055C8C8 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055C8CD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055C8D6);  // 0055C8D1 call 0x0011EB50
    SetLow8(c.ebx, 0x17u);  // 0055C8D6 mov bl, 0x17
    Push(c, 0x804BCCu);  // 0055C8D8 push 0x804BCC
    c.ecx = c.esp + 0x94u;  // 0055C8DD lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055C8E4 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055C8F0);  // 0055C8EB call 0x0011EB50
    Push(c, c.ebp);  // 0055C8F0 push ebp
    Push(c, c.ebp);  // 0055C8F1 push ebp
    c.ecx = c.esp + 0x24u;  // 0055C8F2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055C8F6 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055C8F7 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055C8FE push edx
    W8(c.esp + 0x94u, uint8_t(0x18u));  // 0055C8FF mov byte ptr [esp+0x94], 0x18
    CallAt(c, R32(0x9221CCu), 0x0055C90D);  // 0055C907 call [0x009221CC]
    c.esi = c.eax;  // 0055C90D mov esi, eax
    c.eax = R32(0x921E04u);  // 0055C90F mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x890u);  // 0055C914 mov edi, [eax+0x890]
    c.esp = c.esp + 0x10u;  // 0055C91A add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 0055C91D cmp esi, 0xFFFFFFFF
    Push(c, 0x14u);  // 0055C920 push 0x14
    if (zf) c.esi = c.ebp;  // 0055C922 cmovz esi, ebp
    CallAt(c, R32(0x922928u), 0x0055C92B);  // 0055C925 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C92B add esp, 0x04
    ua = c.eax;
    c.ebp = 0x1000u;  // 0055C930 mov ebp, 0x1000
    if (ua != 0) {  // 0055C935 jz 0x0055C94F
        W32(c.eax, 0x8023BCu);  // 0055C937 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055C93D mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055C944 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055C947 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0055C94A mov [eax+0x10], ebp
        goto loc_0055C951;  // 0055C94D jmp 0x0055C951
    }
    c.eax = 0u;  // 0055C94F xor eax, eax
loc_0055C951:
    Push(c, 0x0u);  // 0055C951 push 0x00
    Push(c, c.eax);  // 0055C953 push eax
    Push(c, c.edi);  // 0055C954 push edi
    Push(c, 0x0u);  // 0055C955 push 0x00
    Push(c, 0x0u);  // 0055C957 push 0x00
    Push(c, 0x0u);  // 0055C959 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055C961);  // 0055C95B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055C961 add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055C964 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055C96B mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055C977);  // 0055C972 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055C977 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055C97B mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055C988);  // 0055C983 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055C988 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055C98D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055C996);  // 0055C991 call 0x0011EB50
    SetLow8(c.ebx, 0x19u);  // 0055C996 mov bl, 0x19
    Push(c, 0x804BB4u);  // 0055C998 push 0x804BB4
    c.ecx = c.esp + 0x94u;  // 0055C99D lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055C9A4 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055C9B0);  // 0055C9AB call 0x0011EB50
    Push(c, 0x0u);  // 0055C9B0 push 0x00
    Push(c, 0x0u);  // 0055C9B2 push 0x00
    c.ecx = c.esp + 0x24u;  // 0055C9B4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055C9B8 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055C9B9 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055C9C0 push edx
    W8(c.esp + 0x94u, uint8_t(0x1Au));  // 0055C9C1 mov byte ptr [esp+0x94], 0x1A
    CallAt(c, R32(0x9221CCu), 0x0055C9CF);  // 0055C9C9 call [0x009221CC]
    c.esi = c.eax;  // 0055C9CF mov esi, eax
    c.esp = c.esp + 0x10u;  // 0055C9D1 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0055C9D7 jnz 0x0055C9DB
        c.esi = 0u;  // 0055C9D9 xor esi, esi
    }
    c.eax = R32(0x921E04u);  // 0055C9DB mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x934u);  // 0055C9E0 mov edi, [eax+0x934]
    Push(c, 0x14u);  // 0055C9E6 push 0x14
    CallAt(c, R32(0x922928u), 0x0055C9EE);  // 0055C9E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C9EE add esp, 0x04
    if (c.eax != 0) {  // 0055C9F3 jz 0x0055CA0D
        W32(c.eax, 0x8023BCu);  // 0055C9F5 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055C9FB mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055CA02 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055CA05 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0055CA08 mov [eax+0x10], ebp
        goto loc_0055CA0F;  // 0055CA0B jmp 0x0055CA0F
    }
    c.eax = 0u;  // 0055CA0D xor eax, eax
loc_0055CA0F:
    Push(c, 0x0u);  // 0055CA0F push 0x00
    Push(c, c.eax);  // 0055CA11 push eax
    Push(c, c.edi);  // 0055CA12 push edi
    Push(c, 0x0u);  // 0055CA13 push 0x00
    Push(c, 0x0u);  // 0055CA15 push 0x00
    Push(c, 0x0u);  // 0055CA17 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055CA1F);  // 0055CA19 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055CA1F add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055CA22 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055CA29 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055CA35);  // 0055CA30 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055CA35 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CA39 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CA46);  // 0055CA41 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055CA46 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055CA4B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055CA54);  // 0055CA4F call 0x0011EB50
    SetLow8(c.ebx, 0x1Bu);  // 0055CA54 mov bl, 0x1B
    Push(c, 0x804BA0u);  // 0055CA56 push 0x804BA0
    c.ecx = c.esp + 0x94u;  // 0055CA5B lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055CA62 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055CA6E);  // 0055CA69 call 0x0011EB50
    Push(c, 0x0u);  // 0055CA6E push 0x00
    Push(c, 0x0u);  // 0055CA70 push 0x00
    c.ecx = c.esp + 0x24u;  // 0055CA72 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055CA76 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055CA77 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055CA7E push edx
    W8(c.esp + 0x94u, uint8_t(0x1Cu));  // 0055CA7F mov byte ptr [esp+0x94], 0x1C
    CallAt(c, R32(0x9221CCu), 0x0055CA8D);  // 0055CA87 call [0x009221CC]
    c.esi = c.eax;  // 0055CA8D mov esi, eax
    c.esp = c.esp + 0x10u;  // 0055CA8F add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0055CA95 jnz 0x0055CA99
        c.esi = 0u;  // 0055CA97 xor esi, esi
    }
    c.eax = R32(0x921E04u);  // 0055CA99 mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x848u);  // 0055CA9E mov edi, [eax+0x848]
    Push(c, 0x14u);  // 0055CAA4 push 0x14
    CallAt(c, R32(0x922928u), 0x0055CAAC);  // 0055CAA6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055CAAC add esp, 0x04
    if (c.eax != 0) {  // 0055CAB1 jz 0x0055CACB
        W32(c.eax, 0x8023BCu);  // 0055CAB3 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055CAB9 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055CAC0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055CAC3 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0055CAC6 mov [eax+0x10], ebp
        goto loc_0055CACD;  // 0055CAC9 jmp 0x0055CACD
    }
    c.eax = 0u;  // 0055CACB xor eax, eax
loc_0055CACD:
    Push(c, 0x0u);  // 0055CACD push 0x00
    Push(c, c.eax);  // 0055CACF push eax
    Push(c, c.edi);  // 0055CAD0 push edi
    Push(c, 0x0u);  // 0055CAD1 push 0x00
    Push(c, 0x0u);  // 0055CAD3 push 0x00
    Push(c, 0x0u);  // 0055CAD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055CADD);  // 0055CAD7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055CADD add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055CAE0 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055CAE7 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055CAF3);  // 0055CAEE call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055CAF3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CAF7 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CB04);  // 0055CAFF call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055CB04 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055CB09 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055CB12);  // 0055CB0D call 0x0011EB50
    SetLow8(c.ebx, 0x1Du);  // 0055CB12 mov bl, 0x1D
    Push(c, 0x804B84u);  // 0055CB14 push 0x804B84
    c.ecx = c.esp + 0x94u;  // 0055CB19 lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055CB20 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055CB2C);  // 0055CB27 call 0x0011EB50
    Push(c, 0x0u);  // 0055CB2C push 0x00
    Push(c, 0x0u);  // 0055CB2E push 0x00
    c.ecx = c.esp + 0x24u;  // 0055CB30 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055CB34 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055CB35 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055CB3C push edx
    W8(c.esp + 0x94u, uint8_t(0x1Eu));  // 0055CB3D mov byte ptr [esp+0x94], 0x1E
    CallAt(c, R32(0x9221CCu), 0x0055CB4B);  // 0055CB45 call [0x009221CC]
    c.esi = c.eax;  // 0055CB4B mov esi, eax
    c.esp = c.esp + 0x10u;  // 0055CB4D add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0055CB53 jnz 0x0055CB57
        c.esi = 0u;  // 0055CB55 xor esi, esi
    }
    c.eax = R32(0x921E04u);  // 0055CB57 mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x860u);  // 0055CB5C mov edi, [eax+0x860]
    Push(c, 0x14u);  // 0055CB62 push 0x14
    CallAt(c, R32(0x922928u), 0x0055CB6A);  // 0055CB64 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055CB6A add esp, 0x04
    if (c.eax != 0) {  // 0055CB6F jz 0x0055CB89
        W32(c.eax, 0x8023BCu);  // 0055CB71 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055CB77 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055CB7E mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055CB81 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0055CB84 mov [eax+0x10], ebp
        goto loc_0055CB8B;  // 0055CB87 jmp 0x0055CB8B
    }
    c.eax = 0u;  // 0055CB89 xor eax, eax
loc_0055CB8B:
    Push(c, 0x0u);  // 0055CB8B push 0x00
    Push(c, c.eax);  // 0055CB8D push eax
    Push(c, c.edi);  // 0055CB8E push edi
    Push(c, 0x0u);  // 0055CB8F push 0x00
    Push(c, 0x0u);  // 0055CB91 push 0x00
    Push(c, 0x0u);  // 0055CB93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055CB9B);  // 0055CB95 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055CB9B add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055CB9E lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055CBA5 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055CBB1);  // 0055CBAC call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055CBB1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CBB5 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CBC2);  // 0055CBBD call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0055CBC2 xorps xmm0, xmm0
    c.edi = 0x20u;  // 0055CBC5 mov edi, 0x20
    c.ebp = 0x14u;  // 0055CBCA mov ebp, 0x14
loc_0055CBCF:
    Push(c, 0x82DDA8u);  // 0055CBCF push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 0055CBD4 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0055CBD8 movss [esp+0x30], xmm0
    CallAt(c, 0x0011EB50, 0x0055CBE3);  // 0055CBDE call 0x0011EB50
    c.ebx = R32(c.esp + 0x14u);  // 0055CBE3 mov ebx, [esp+0x14]
    c.ebx = c.ebx | 0x1u;  // 0055CBE7 or ebx, 0x01
    Push(c, 0x804BCCu);  // 0055CBEA push 0x804BCC
    c.ecx = c.esp + 0x20u;  // 0055CBEF lea ecx, [esp+0x20]
    W8(c.esp + 0x88u, uint8_t(0x1Fu));  // 0055CBF3 mov byte ptr [esp+0x88], 0x1F
    W32(c.esp + 0x18u, c.ebx);  // 0055CBFB mov [esp+0x18], ebx
    CallAt(c, 0x0011EB50, 0x0055CC04);  // 0055CBFF call 0x0011EB50
    Push(c, 0x0u);  // 0055CC04 push 0x00
    Push(c, 0x0u);  // 0055CC06 push 0x00
    c.ecx = c.esp + 0x30u;  // 0055CC08 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0055CC0C push ecx
    c.edx = c.esp + 0x28u;  // 0055CC0D lea edx, [esp+0x28]
    c.ebx = c.ebx | 0x2u;  // 0055CC11 or ebx, 0x02
    Push(c, c.edx);  // 0055CC14 push edx
    W32(c.esp + 0x94u, c.edi);  // 0055CC15 mov [esp+0x94], edi
    W32(c.esp + 0x24u, c.ebx);  // 0055CC1C mov [esp+0x24], ebx
    CallAt(c, R32(0x9221CCu), 0x0055CC26);  // 0055CC20 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055CC26 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0055CC2C jnz 0x0055CC30
        c.eax = 0u;  // 0055CC2E xor eax, eax
    }
    Push(c, c.eax);  // 0055CC30 push eax
    c.eax = c.esp + 0x74u;  // 0055CC31 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0055CC35 push eax
    CallAt(c, R32(0x922AB8u), 0x0055CC3C);  // 0055CC36 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055CC3C mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 0055CC3E mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055CC42 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055CC45 mov ecx, [0x00921E04]
    W32(c.esp + 0x70u, c.edx);  // 0055CC4B mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0055CC4F mov eax, [eax+0x08]
    W32(c.esp + 0x74u, c.eax);  // 0055CC52 mov [esp+0x74], eax
    c.edx = R32(c.ecx + 0x890u);  // 0055CC56 mov edx, [ecx+0x890]
    Push(c, c.edx);  // 0055CC5C push edx
    c.eax = c.esp + 0x40u;  // 0055CC5D lea eax, [esp+0x40]
    Push(c, c.eax);  // 0055CC61 push eax
    CallAt(c, R32(0x922B20u), 0x0055CC68);  // 0055CC62 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055CC68 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0055CC6A mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055CC6E mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0055CC71 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0055CC75 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 0055CC78 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0055CC7C push ecx
    c.edx = c.esp + 0x60u;  // 0055CC7D lea edx, [esp+0x60]
    Push(c, c.edx);  // 0055CC81 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 0055CC82 mov [esp+0x6C], eax
    CallAt(c, R32(0x92226Cu), 0x0055CC8C);  // 0055CC86 call [0x0092226C]
    x87_push(c, double(F(0x83ED4Cu)));  // 0055CC8C fld [0x0083ED4C]
    c.esi = R32(c.esp + 0x44u);  // 0055CC92 mov esi, [esp+0x44]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0055CC96 fxch st1
    c.esp = c.esp + 0x18u;  // 0055CC98 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0055CC9B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0055CC9D fstp st0
    if (!(da > db)) goto loc_0055CCDC;  // 0055CC9F jbe 0x0055CCDC
    LoadSS(c, 0, R32(0x83EC78u));  // 0055CCA1 movss xmm0, dword ptr [0x0083EC78]
    W32(c.esp + 0x90u, c.esi);  // 0055CCA9 mov [esp+0x90], esi
    if (c.xmm[0].f[0] > F(c.esp + 0x90u)) {  // 0055CCB8 jbe 0x0055CCC1
        c.eax = 0x1u;  // 0055CCBA mov eax, 0x01
        goto loc_0055CCC3;  // 0055CCBF jmp 0x0055CCC3
    }
    c.eax = 0u;  // 0055CCC1 xor eax, eax
loc_0055CCC3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0055CCC3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0055CCCE lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0055CCD2 mov byte ptr [esp+0x90], 0x01
    if (EvenParity(ua & ub)) goto loc_0055CCE4;  // 0055CCDA jp 0x0055CCE4
loc_0055CCDC:
    W8(c.esp + 0x90u, uint8_t(0x0u));  // 0055CCDC mov byte ptr [esp+0x90], 0x00
loc_0055CCE4:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x84u, 0x1Fu);  // 0055CCE7 mov dword ptr [esp+0x84], 0x1F
    if ((ua & ub) != 0) {  // 0055CCF2 jz 0x0055CD04
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0055CCF4 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 0055CCF7 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 0055CCFB mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0055CD04);  // 0055CCFF call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x84u, c.ebp);  // 0055CD07 mov [esp+0x84], ebp
    if ((ua & ub) != 0) {  // 0055CD0E jz 0x0055CD20
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0055CD10 and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x28u;  // 0055CD13 lea ecx, [esp+0x28]
        W32(c.esp + 0x14u, c.ebx);  // 0055CD17 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0055CD20);  // 0055CD1B call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x90u)));  // 0055CD20 mov al, byte ptr [esp+0x90]
    if ((c.eax & 0xFF) != 0) {  // 0055CD29 jz 0x0055CD55
        Push(c, 0x3E4CCCCDu);  // 0055CD2B push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x0055CD35);  // 0055CD30 call 0x0011E4F0
        W32(c.esp + 0x94u, c.esi);  // 0055CD35 mov [esp+0x94], esi
        LoadSS(c, 0, R32(c.esp + 0x94u));  // 0055CD3C movss xmm0, dword ptr [esp+0x94]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECA0u));  // 0055CD45 addss xmm0, [0x0083ECA0]
        c.esp = c.esp + 0x4u;  // 0055CD4D add esp, 0x04
        goto loc_0055CBCF;  // 0055CD50 jmp 0x0055CBCF
    }
    Push(c, 0x82DDA8u);  // 0055CD55 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055CD5A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055CD63);  // 0055CD5E call 0x0011EB50
    Push(c, 0x804BCCu);  // 0055CD63 push 0x804BCC
    c.ecx = c.esp + 0x2Cu;  // 0055CD68 lea ecx, [esp+0x2C]
    W8(c.esp + 0x88u, uint8_t(0x21u));  // 0055CD6C mov byte ptr [esp+0x88], 0x21
    CallAt(c, 0x0011EB50, 0x0055CD79);  // 0055CD74 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0055CD79 push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 0055CD7E lea ecx, [esp+0x30]
    W8(c.esp + 0x88u, uint8_t(0x22u));  // 0055CD82 mov byte ptr [esp+0x88], 0x22
    CallAt(c, 0x0011EB50, 0x0055CD8F);  // 0055CD8A call 0x0011EB50
    SetLow8(c.ebx, 0x23u);  // 0055CD8F mov bl, 0x23
    Push(c, 0x804BCCu);  // 0055CD91 push 0x804BCC
    c.ecx = c.esp + 0x94u;  // 0055CD96 lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055CD9D mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055CDA9);  // 0055CDA4 call 0x0011EB50
    Push(c, 0x0u);  // 0055CDA9 push 0x00
    Push(c, 0x0u);  // 0055CDAB push 0x00
    c.eax = c.esp + 0x24u;  // 0055CDAD lea eax, [esp+0x24]
    Push(c, c.eax);  // 0055CDB1 push eax
    c.ecx = c.esp + 0x34u;  // 0055CDB2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0055CDB6 push ecx
    W8(c.esp + 0x94u, uint8_t(0x24u));  // 0055CDB7 mov byte ptr [esp+0x94], 0x24
    CallAt(c, R32(0x9221CCu), 0x0055CDC5);  // 0055CDBF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055CDC5 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0055CDCB jnz 0x0055CDCF
        c.eax = 0u;  // 0055CDCD xor eax, eax
    }
    Push(c, c.eax);  // 0055CDCF push eax
    c.edx = c.esp + 0x74u;  // 0055CDD0 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0055CDD4 push edx
    CallAt(c, R32(0x922AC0u), 0x0055CDDB);  // 0055CDD5 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0055CDDB mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 0055CDDD mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055CDE1 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0055CDE4 push 0x00
    W32(c.esp + 0x74u, c.edx);  // 0055CDE6 mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 0055CDEA mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0055CDED push 0x00
    c.ecx = c.esp + 0x3Cu;  // 0055CDEF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0055CDF3 push ecx
    c.edx = c.esp + 0xA4u;  // 0055CDF4 lea edx, [esp+0xA4]
    Push(c, c.edx);  // 0055CDFB push edx
    W32(c.esp + 0x84u, c.eax);  // 0055CDFC mov [esp+0x84], eax
    CallAt(c, R32(0x9221CCu), 0x0055CE09);  // 0055CE03 call [0x009221CC]
    c.esp = c.esp + 0x18u;  // 0055CE09 add esp, 0x18
    if (c.eax == 0xFFFFFFFFu) {  // 0055CE0F jnz 0x0055CE13
        c.eax = 0u;  // 0055CE11 xor eax, eax
    }
    Push(c, c.eax);  // 0055CE13 push eax
    c.eax = c.esp + 0x38u;  // 0055CE14 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0055CE18 push eax
    CallAt(c, R32(0x922AB8u), 0x0055CE1F);  // 0055CE19 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055CE1F mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0055CE21 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055CE25 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055CE28 mov ecx, [0x00921E04]
    W32(c.esp + 0x58u, c.edx);  // 0055CE2E mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0055CE32 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0055CE35 push 0x01
    W32(c.esp + 0x60u, c.eax);  // 0055CE37 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x890u);  // 0055CE3B mov eax, [ecx+0x890]
    c.edx = c.esp + 0x70u;  // 0055CE41 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0055CE45 push edx
    c.ecx = c.esp + 0x5Cu;  // 0055CE46 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0055CE4A push ecx
    Push(c, c.eax);  // 0055CE4B push eax
    CallAt(c, R32(0x9226F8u), 0x0055CE52);  // 0055CE4C call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0055CE52 add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055CE55 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055CE5C mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055CE68);  // 0055CE63 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0055CE68 lea ecx, [esp+0x2C]
    W8(c.esp + 0x84u, uint8_t(0x22u));  // 0055CE6C mov byte ptr [esp+0x84], 0x22
    CallAt(c, 0x0011D640, 0x0055CE79);  // 0055CE74 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0055CE79 lea ecx, [esp+0x28]
    W8(c.esp + 0x84u, uint8_t(0x21u));  // 0055CE7D mov byte ptr [esp+0x84], 0x21
    CallAt(c, 0x0011D640, 0x0055CE8A);  // 0055CE85 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055CE8A lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CE8E mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CE9B);  // 0055CE96 call 0x0011D640
    Push(c, 0x804B64u);  // 0055CE9B push 0x804B64
    c.ecx = c.esp + 0x94u;  // 0055CEA0 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055CEAC);  // 0055CEA7 call 0x0011EB50
    Push(c, 0x0u);  // 0055CEAC push 0x00
    Push(c, 0x0u);  // 0055CEAE push 0x00
    Push(c, 0x0u);  // 0055CEB0 push 0x00
    c.edx = c.esp + 0x9Cu;  // 0055CEB2 lea edx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055CEB9 push 0xD786B4C
    Push(c, c.edx);  // 0055CEBE push edx
    W8(c.esp + 0x98u, uint8_t(0x25u));  // 0055CEBF mov byte ptr [esp+0x98], 0x25
    CallAt(c, R32(0x9221C4u), 0x0055CECD);  // 0055CEC7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055CECD add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055CED0 lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055CED7 mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CED9 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CEE6);  // 0055CEE1 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055CEE6 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x7F8u);  // 0055CEEB mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 0055CEF1 push esi
    Push(c, c.eax);  // 0055CEF2 push eax
    CallAt(c, R32(0x922530u), 0x0055CEF9);  // 0055CEF3 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0055CEF9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0055CF25;  // 0055CEFE jnz 0x0055CF25
loc_0055CF00:
    Push(c, 0x3DCCCCCDu);  // 0055CF00 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0055CF0A);  // 0055CF05 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0055CF0A mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0055CF10 mov eax, [ecx+0x7F8]
    Push(c, c.esi);  // 0055CF16 push esi
    Push(c, c.eax);  // 0055CF17 push eax
    CallAt(c, R32(0x922530u), 0x0055CF1E);  // 0055CF18 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 0055CF1E add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_0055CF00;  // 0055CF23 jz 0x0055CF00
loc_0055CF25:
    c.eax = R32(0x921E04u);  // 0055CF25 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055CF2C jz 0x0055CF33
        c.eax = c.eax + 0x4u;  // 0055CF2E add eax, 0x04
        goto loc_0055CF35;  // 0055CF31 jmp 0x0055CF35
    }
    c.eax = 0u;  // 0055CF33 xor eax, eax
loc_0055CF35:
    c.eax = R32(c.eax);  // 0055CF35 mov eax, [eax]
    Push(c, 0x5B5A6E37u);  // 0055CF37 push 0x5B5A6E37
    Push(c, c.eax);  // 0055CF3C push eax
    CallAt(c, R32(0x9221A4u), 0x0055CF43);  // 0055CF3D call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055CF43 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055CF48 add esp, 0x08
    if (c.eax != 0) {  // 0055CF4D jz 0x0055CF54
        c.eax = c.eax + 0x4u;  // 0055CF4F add eax, 0x04
        goto loc_0055CF56;  // 0055CF52 jmp 0x0055CF56
    }
    c.eax = 0u;  // 0055CF54 xor eax, eax
loc_0055CF56:
    c.esi = R32(c.eax);  // 0055CF56 mov esi, [eax]
    Push(c, 0xCu);  // 0055CF58 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055CF60);  // 0055CF5A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055CF60 add esp, 0x04
    if (c.eax != 0) {  // 0055CF65 jz 0x0055CF79
        W32(c.eax, 0x7F5BA0u);  // 0055CF67 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x553380u);  // 0055CF6D mov dword ptr [eax+0x04], 0x553380
        W32(c.eax + 0x8u, c.esi);  // 0055CF74 mov [eax+0x08], esi
        goto loc_0055CF7B;  // 0055CF77 jmp 0x0055CF7B
    }
    c.eax = 0u;  // 0055CF79 xor eax, eax
loc_0055CF7B:
    Push(c, 0x0u);  // 0055CF7B push 0x00
    Push(c, c.eax);  // 0055CF7D push eax
    Push(c, c.esi);  // 0055CF7E push esi
    Push(c, 0x0u);  // 0055CF7F push 0x00
    Push(c, 0x0u);  // 0055CF81 push 0x00
    Push(c, 0x0u);  // 0055CF83 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055CF8B);  // 0055CF85 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0055CF8B mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055CF91 add esp, 0x18
    if (c.ecx != 0) {  // 0055CF96 jz 0x0055CF9D
        c.ecx = c.ecx + 0x4u;  // 0055CF98 add ecx, 0x04
        goto loc_0055CF9F;  // 0055CF9B jmp 0x0055CF9F
    }
    c.ecx = 0u;  // 0055CF9D xor ecx, ecx
loc_0055CF9F:
    LoadSS(c, 0, R32(0x83EAF4u));  // 0055CF9F movss xmm0, dword ptr [0x0083EAF4]
    Push(c, c.ecx);  // 0055CFA7 push ecx
    c.eax = c.esp;  // 0055CFA8 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0055CFAA movss [eax], xmm0
    W32(c.esp + 0x94u, c.esp);  // 0055CFAE mov [esp+0x94], esp
    Push(c, c.ecx);  // 0055CFB5 push ecx
    c.eax = c.esp;  // 0055CFB6 mov eax, esp
    W32(c.eax, 0xCu);  // 0055CFB8 mov dword ptr [eax], 0x0C
    c.edx = R32(0x921E04u);  // 0055CFBE mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C0u);  // 0055CFC4 mov eax, [edx+0x8C0]
    W32(c.esp + 0x98u, c.esp);  // 0055CFCA mov [esp+0x98], esp
    Push(c, c.eax);  // 0055CFD1 push eax
    Push(c, c.ecx);  // 0055CFD2 push ecx
    c.ecx = R32(c.ecx);  // 0055CFD3 mov ecx, [ecx]
    c.eax = c.esp;  // 0055CFD5 mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 0055CFD7 mov [esp+0xA0], esp
    W32(c.eax, c.ecx);  // 0055CFDE mov [eax], ecx
    CallAt(c, 0x0053C8F0, 0x0055CFE5);  // 0055CFE0 call 0x0053C8F0
    c.eax = R32(0x921E04u);  // 0055CFE5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055CFEA add esp, 0x10
    if (c.eax != 0) {  // 0055CFEF jz 0x0055CFF6
        c.eax = c.eax + 0x4u;  // 0055CFF1 add eax, 0x04
        goto loc_0055CFF8;  // 0055CFF4 jmp 0x0055CFF8
    }
    c.eax = 0u;  // 0055CFF6 xor eax, eax
loc_0055CFF8:
    c.eax = R32(c.eax);  // 0055CFF8 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055CFFA push 0x5B5BA628
    Push(c, c.eax);  // 0055CFFF push eax
    CallAt(c, R32(0x9221A4u), 0x0055D006);  // 0055D000 call [0x009221A4]
    c.edx = R32(0x921E04u);  // 0055D006 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x94Cu);  // 0055D00C mov eax, [edx+0x94C]
    Push(c, c.eax);  // 0055D012 push eax
    CallAt(c, R32(0x9224A8u), 0x0055D019);  // 0055D013 call [0x009224A8]
    c.eax = R32(0x921E04u);  // 0055D019 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0055D01E add esp, 0x0C
    if (c.eax != 0) {  // 0055D023 jz 0x0055D02A
        c.eax = c.eax + 0x4u;  // 0055D025 add eax, 0x04
        goto loc_0055D02C;  // 0055D028 jmp 0x0055D02C
    }
    c.eax = 0u;  // 0055D02A xor eax, eax
loc_0055D02C:
    c.esi = R32(c.eax);  // 0055D02C mov esi, [eax]
    Push(c, 0xCu);  // 0055D02E push 0x0C
    CallAt(c, R32(0x922928u), 0x0055D036);  // 0055D030 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055D036 add esp, 0x04
    if (c.eax != 0) {  // 0055D03B jz 0x0055D04F
        W32(c.eax, 0x7F5BA0u);  // 0055D03D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x55AFE0u);  // 0055D043 mov dword ptr [eax+0x04], 0x55AFE0
        W32(c.eax + 0x8u, c.esi);  // 0055D04A mov [eax+0x08], esi
        goto loc_0055D051;  // 0055D04D jmp 0x0055D051
    }
    c.eax = 0u;  // 0055D04F xor eax, eax
loc_0055D051:
    Push(c, 0x0u);  // 0055D051 push 0x00
    Push(c, c.eax);  // 0055D053 push eax
    Push(c, c.esi);  // 0055D054 push esi
    Push(c, 0x0u);  // 0055D055 push 0x00
    Push(c, 0x0u);  // 0055D057 push 0x00
    Push(c, 0x0u);  // 0055D059 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055D061);  // 0055D05B call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 0055D061 mov eax, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 0055D065 add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055D06A mov byte ptr [esp+0x84], 0x01
    if (ua != 0) {  // 0055D072 jz 0x0055D07D
        Push(c, c.eax);  // 0055D074 push eax
        CallAt(c, 0x002F5E10, 0x0055D07A);  // 0055D075 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0055D07A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 0055D07D mov eax, [esp+0x58]
    Push(c, c.eax);  // 0055D081 push eax
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 0055D082 mov dword ptr [esp+0x88], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x0055D092);  // 0055D08D call 0x002F5E10
    c.ecx = R32(c.esp + 0x80u);  // 0055D092 mov ecx, [esp+0x80]
    c.esp = c.esp + 0x4u;  // 0055D099 add esp, 0x04
    c.edi = Pop(c);  // 0055D09C pop edi
    c.esi = Pop(c);  // 0055D09D pop esi
    c.ebp = Pop(c);  // 0055D09E pop ebp
    W32(c.fs_base, c.ecx);  // 0055D09F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0055D0A6 pop ebx
    c.esp = c.esp + 0x78u;  // 0055D0A7 add esp, 0x78
    return Ret(c);  // 0055D0AA ret
}

// BroLvl_kasserine_Event3 (0055D0B0): calls the script interface's GScr_GetEntArray ("door_from_ev02_to_ev03"), the script interface's Ent_RotateYaw, the script interface's GScr_ConnectPaths, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_FindZone ("kasserine_ev03_anims"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("ev03_cowardice_warning_trigger00"), the script interface's GScr_GetEntArray ("ev03_cowardice_fail_trigger00"), Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_SetEntVar, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's GScr_ActorTryTeleport (2 times), BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroScr_MoveFriendlyChainTrigger (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("checkpoint2"), BroScr_TriggerOn, the script interface's GScr_SetGoalEntity (2 times), BroScr_MoveFriendlyChainTrigger, the script interface's GScr_GetEntArray ("ev03_rooftop_mger_trigger"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_rooftop_mg"), the script interface's GScr_GetEntArray ("ev03_rooftop_mger"), the script interface's GScr_ForceSpawn, ScrField_hasweapon, BroScr_PutGunInHand, the script interface's ScrEnt_GetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrActor_SetFloat_7e4, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev03_rooftop_mg_target"), ScrField_manual_target, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_reached_intersection_trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetEntArray ("ev03_use_medpack_on_hawkins"), BroScr_TriggerOff, the script interface's GScr_GetEntArray ("ev03_medic_use_trigger"), BroScr_TriggerOff, the script interface's GScr_GetEntArray ("ev03_medkit"), BroScr_TriggerOff, the script interface's GScr_GetEntArray ("ev03_medkit_pickup_trigger"), BroScr_TriggerOff, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_RotateYaw, the script interface's GScr_DisconnectPaths, Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev03_cowardice_warning_trigger01"), the script interface's GScr_GetEntArray ("ev03_cowardice_fail_trigger01"), Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_SetEntVar, the script interface's Scr_QueueNotify, the script interface's Scr_ActorUseTurret, BroScr_DeleteFriendlyChainTrigger (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_first_house_raid_start"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_first_house_raid_flood_spawner00"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_first_house_raid_flood_spawner01"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroScr_DeleteFriendlyChainTrigger, the script interface's GScr_SetGoalEntity (2 times), the script interface's GScr_GetEntArray ("ev03_first_house_raid_flood_spawner_starter"), Scr_WaitTill, the script interface's Scr_QueueNotify (2 times), the script interface's GScr_GetEntArray ("ev03_first_house_exited"), BroScr_TriggerOff, the script interface's GScr_GetEntArray ("ev03_killspawner00", "ev03_killspawner00"), Scr_StartThread_ent_str_str_u_u_KASSRINE, the script interface's GScr_GetEntArray ("ev03_killspawner01", "ev03_killspawner01"), Scr_StartThread_ent_str_str_u_u_KASSRINE, the script interface's GScr_GetEntArray ("ev03_killspawner00", "ev03_killspawner00"), Scr_StartThread_ent_str_f_f_KASSRINE_565660, the script interface's GScr_GetEntArray ("ev03_killspawner01", "ev03_killspawner01"), Scr_StartThread_ent_str_f_f_KASSRINE_565660, the script interface's GScr_GetEntArray ("ev03_last_house_floodspawner"), the script interface's ScrIface_Alloc, a tail jump to 0x55E1FD, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_last_house_floodspawner_trigger"), the script interface's ScrIface_Alloc, a tail jump to 0x55E267, the script interface's Scr_CreateThread, a tail jump to 0x55E2AE ("ev03_last_house_killspawner"), the script interface's GScr_GetEntArray ("ev03_stop_shooting_gallery"), Scr_StartThread_ent_str_str_u_u_KASSRINE, a tail jump to 0x55E34B, Scr_StartThread_ent_str_f_f_KASSRINE ("ev03_stop_2f_shooting_gallery_guys"), a tail jump to 0x55E3B9, the script interface's ScrIface_Alloc, a tail jump to 0x55E3DE, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_first_house_raid_past_cover"), the script interface's ScrIface_Alloc, a tail jump to 0x55E45C, the script interface's Scr_CreateThread, Scr_WaitTill, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroScr_MoveFriendlyChainTrigger, a tail jump to 0x55E4FF ("ev03_first_house_delete_roof_baddies"), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, a tail jump to 0x55E53F, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_first_house_cleared"), BroLvl_kasserine_WaitLoop_546A00, a tail jump to 0x55E5BF, the script interface's Scr_QueueNotify, a tail jump to 0x55E5E0, the script interface's ScrIface_Alloc, a tail jump to 0x55E62C, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_first_house_cleared"), the script interface's GScr_IsTouching, a tail jump to 0x55E6A8, the script interface's ScrIface_Alloc, a tail jump to 0x55E6CD, the script interface's Scr_CreateThread, Scr_Wait, a tail jump to 0x55E729, the script interface's Scr_QueueNotify, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroScr_MoveFriendlyChainTrigger, BroScr_DeleteFriendlyChainTrigger, the script interface's GScr_GetEntArray ("ev03_second_house_cleared"), the script interface's ScrIface_Alloc, a tail jump to 0x55E7F6, the script interface's Scr_CreateThread, a tail jump to 0x55E826, the script interface's ScrIface_Alloc, a tail jump to 0x55E84B, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev03_second_house_cleared"), BroLvl_kasserine_WaitLoop_546A00, the script interface's GScr_GetEntArray ("ev03_second_house_cleared"), the script interface's GScr_Delete, a tail jump to 0x55E904, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify, a tail jump to 0x55E963, BroLvl_kasserine_Event2Dialogue, the script interface's GScr_GetNode ("targetname", "ev03_hawkins_get_shot_node00"), the script interface's GScr_GetNode ("targetname", "ev03_hawkins_get_shot_node01"), the script interface's ScrActor_SetFloat_7e4 (2 times), the script interface's Actor_SetAllowedStances (2 times), the script interface's ScrIface_Alloc, a tail jump to 0x55EB19, the script interface's Scr_CreateThread, BroLvl_kasserine_GoToNodeUntilNear_WaitLoop_531B70, the script interface's Actor_SetAllowedStances, the script interface's GScr_GetEntArray ("sniper_position"), the script interface's GScr_PlayLoopSound ("sniper_fire"), Scr_WaitTill, the script interface's GScr_PlayLoopSound ("sniper_hit"), Scr_WaitTill, Scr_Wait, the script interface's ScrPathNode_GetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, the script interface's ScrPathNode_GetOrigin, BroLvl_kassrine_GetOrigin_Spawn_script_origin, Scr_Wait, a tail jump to 0x55ED5D, Scr_StartThread_ent_str_f_ORAN_4B0950 ("KAS_E01_MXBG_HawkinsHit"), the script interface's ScrEnt_SetAnimname ("hawkins_wounded"), the script interface's ScrEnt_SetAnimname ("denley_scared"), a tail jump to 0x55EE53, the script interface's ScrIface_Alloc, a tail jump to 0x55EEA0, the script interface's Scr_CreateThread, the script interface's GScr_StopSound, Scr_Wait, the script interface's GScr_StopSound, a tail jump to 0x55EEF2, the script interface's ScrIface_Alloc, a tail jump to 0x55EF17, the script interface's Scr_CreateThread, ScrCall_ScrEnt_GetAnimname, Scr_HashName ("shot"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs, DynArray_Resize, a tail jump to 0x55F0B2, the script interface's ScrEnt_GetOrigin ("ev03_hawkins_healed"), Scr_HashName ("idle"), Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE, a tail jump to 0x55F1B6 ("chk3"), the script interface's GScr_SaveCheckpoint, a tail jump to 0x55F1DD, the script interface's ScrIface_Alloc, a tail jump to 0x55F206, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0x3E99999A, 0xC2B40000, 0xE2A210CF, 0x93C97595, 0x461C4000, 0xCB6A4B2A, 0x42B40000, 0xCAA6BEC3, 0x639E6AD3, 0x5B5BA628, 0x3F000000, 0x3D6AC69D, 0x4CCCA06E, 0x47C35000, 0xC1165808, 0x25635B90, 0x3F800000, 0x3FC00000, 0x3DCCCCCD, 0xCE00786E); sets to 1 the bytes +0x37, +0x921 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_Event2Dialogue, BroScr_MagicBulletShield, BroScr_MgBurstFireThink, BroScr_FloodSpawnerTriggerThink, BroLvl_kasserine_Event3LastHouse, BroLvl_kasserine_Ev03FirstHouseRoofy, BroLvl_kasserine_GoToNodeUntilNear, BroLvl_kasserine_RealMusic, BroLvl_kasserine_Event3HawkinsGetShot, BroLvl_kasserine_Ev03Medic; in an SEH frame, its script strings released
void BroLvl_kasserine_Event3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0055D0B0 push 0xFFFFFFFF
    Push(c, 0x34BA55u);  // 0055D0B2 push 0x34BA55
    c.eax = R32(c.fs_base);  // 0055D0B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0055D0BD push eax
    W32(c.fs_base, c.esp);  // 0055D0BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0055D0C5 sub esp, 0x58
    Push(c, c.ebx);  // 0055D0C8 push ebx
    Push(c, c.ebp);  // 0055D0C9 push ebp
    Push(c, c.esi);  // 0055D0CA push esi
    Push(c, c.edi);  // 0055D0CB push edi
    c.ebx = 0u;  // 0055D0CC xor ebx, ebx
    Push(c, 0x804FC4u);  // 0055D0CE push 0x804FC4
    c.ecx = c.esp + 0x1Cu;  // 0055D0D3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 0055D0D7 mov [esp+0x18], ebx
    CallAt(c, 0x0011EB50, 0x0055D0E0);  // 0055D0DB call 0x0011EB50
    Push(c, c.ebx);  // 0055D0E0 push ebx
    Push(c, c.ebx);  // 0055D0E1 push ebx
    Push(c, c.ebx);  // 0055D0E2 push ebx
    c.eax = c.esp + 0x24u;  // 0055D0E3 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0055D0E7 push 0xD786B4C
    Push(c, c.eax);  // 0055D0EC push eax
    W32(c.esp + 0x84u, c.ebx);  // 0055D0ED mov [esp+0x84], ebx
    CallAt(c, R32(0x9221C4u), 0x0055D0FA);  // 0055D0F4 call [0x009221C4]
    c.esi = c.eax;  // 0055D0FA mov esi, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 0055D0FC or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0055D0FF add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0055D102 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 0055D106 mov [esp+0x2C], esi
    W32(c.esp + 0x70u, c.edi);  // 0055D10A mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D113);  // 0055D10E call 0x0011D640
    Push(c, 0x3E99999Au);  // 0055D113 push 0x3E99999A
    Push(c, c.ebx);  // 0055D118 push ebx
    Push(c, 0x3E99999Au);  // 0055D119 push 0x3E99999A
    Push(c, 0xC2B40000u);  // 0055D11E push 0xC2B40000
    Push(c, c.esi);  // 0055D123 push esi
    CallAt(c, R32(0x9227B0u), 0x0055D12A);  // 0055D124 call [0x009227B0]
    Push(c, c.esi);  // 0055D12A push esi
    CallAt(c, R32(0x922574u), 0x0055D131);  // 0055D12B call [0x00922574]
    c.eax = R32(0x921E04u);  // 0055D131 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055D136 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055D13B jz 0x0055D142
        c.eax = c.eax + 0x4u;  // 0055D13D add eax, 0x04
        goto loc_0055D144;  // 0055D140 jmp 0x0055D144
    }
    c.eax = 0u;  // 0055D142 xor eax, eax
loc_0055D144:
    c.esi = R32(c.eax);  // 0055D144 mov esi, [eax]
    Push(c, 0xCu);  // 0055D146 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055D14E);  // 0055D148 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055D14E add esp, 0x04
    if (c.eax != c.ebx) {  // 0055D153 jz 0x0055D167
        W32(c.eax, 0x7F5BA0u);  // 0055D155 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x548740u);  // 0055D15B mov dword ptr [eax+0x04], 0x548740
        W32(c.eax + 0x8u, c.esi);  // 0055D162 mov [eax+0x08], esi
        goto loc_0055D169;  // 0055D165 jmp 0x0055D169
    }
    c.eax = 0u;  // 0055D167 xor eax, eax
loc_0055D169:
    Push(c, c.ebx);  // 0055D169 push ebx
    Push(c, c.eax);  // 0055D16A push eax
    Push(c, c.esi);  // 0055D16B push esi
    Push(c, c.ebx);  // 0055D16C push ebx
    Push(c, c.ebx);  // 0055D16D push ebx
    Push(c, c.ebx);  // 0055D16E push ebx
    CallAt(c, R32(0x92216Cu), 0x0055D175);  // 0055D16F call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055D175 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055D17A add esp, 0x18
    if (c.eax != c.ebx) {  // 0055D17F jz 0x0055D186
        c.ecx = c.eax + 0x4u;  // 0055D181 lea ecx, [eax+0x04]
        goto loc_0055D188;  // 0055D184 jmp 0x0055D188
    }
    c.ecx = 0u;  // 0055D186 xor ecx, ecx
loc_0055D188:
    c.eax = 0x5BD86D7Cu;  // 0055D188 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 0055D18D push eax
    Push(c, c.ecx);  // 0055D18E push ecx
    c.ecx = R32(c.ecx);  // 0055D18F mov ecx, [ecx]
    c.eax = c.esp;  // 0055D191 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0055D193 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0055D197 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0055D19E);  // 0055D199 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0055D19E add esp, 0x08
    Push(c, 0x804FACu);  // 0055D1A1 push 0x804FAC
    c.ecx = c.esp + 0x1Cu;  // 0055D1A6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055D1AF);  // 0055D1AA call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0055D1AF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0055D1B3 push edx
    W32(c.esp + 0x74u, 0x1u);  // 0055D1B4 mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x922494u), 0x0055D1C2);  // 0055D1BC call [0x00922494]
    c.ecx = R32(0x921E04u);  // 0055D1C2 mov ecx, [0x00921E04]
    W32(c.ecx + 0x94Cu, c.eax);  // 0055D1C8 mov [ecx+0x94C], eax
    c.esp = c.esp + 0x4u;  // 0055D1CE add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0055D1D1 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.edi);  // 0055D1D5 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D1DE);  // 0055D1D9 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055D1DE mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x94Cu);  // 0055D1E4 mov esi, [edx+0x94C]
    Push(c, 0x0u);  // 0055D1EA push 0x00
    Push(c, c.esi);  // 0055D1EC push esi
    CallAt(c, R32(0x9224A4u), 0x0055D1F3);  // 0055D1ED call [0x009224A4]
    Push(c, c.esi);  // 0055D1F3 push esi
    CallAt(c, 0x0011E780, 0x0055D1F9);  // 0055D1F4 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0055D1F9 add esp, 0x0C
    Push(c, 0x804F88u);  // 0055D1FC push 0x804F88
    c.ecx = c.esp + 0x1Cu;  // 0055D201 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055D20A);  // 0055D205 call 0x0011EB50
    Push(c, 0x0u);  // 0055D20A push 0x00
    Push(c, 0x0u);  // 0055D20C push 0x00
    Push(c, 0x0u);  // 0055D20E push 0x00
    c.eax = c.esp + 0x24u;  // 0055D210 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0055D214 push 0xD786B4C
    c.ebx = 0x2u;  // 0055D219 mov ebx, 0x02
    Push(c, c.eax);  // 0055D21E push eax
    W32(c.esp + 0x84u, c.ebx);  // 0055D21F mov [esp+0x84], ebx
    CallAt(c, R32(0x9221C4u), 0x0055D22C);  // 0055D226 call [0x009221C4]
    c.esi = c.eax;  // 0055D22C mov esi, eax
    c.esp = c.esp + 0x14u;  // 0055D22E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0055D231 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 0055D235 mov [esp+0x30], esi
    W32(c.esp + 0x70u, c.edi);  // 0055D239 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D242);  // 0055D23D call 0x0011D640
    Push(c, 0x804F68u);  // 0055D242 push 0x804F68
    c.ecx = c.esp + 0x20u;  // 0055D247 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D250);  // 0055D24B call 0x0011EB50
    Push(c, 0x0u);  // 0055D250 push 0x00
    Push(c, 0x0u);  // 0055D252 push 0x00
    Push(c, 0x0u);  // 0055D254 push 0x00
    c.ecx = c.esp + 0x28u;  // 0055D256 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055D25A push 0xD786B4C
    Push(c, c.ecx);  // 0055D25F push ecx
    W32(c.esp + 0x84u, 0x3u);  // 0055D260 mov dword ptr [esp+0x84], 0x03
    CallAt(c, R32(0x9221C4u), 0x0055D271);  // 0055D26B call [0x009221C4]
    c.ebp = c.eax;  // 0055D271 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 0055D273 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055D276 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebp);  // 0055D27A mov [esp+0x18], ebp
    W32(c.esp + 0x70u, c.edi);  // 0055D27E mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D287);  // 0055D282 call 0x0011D640
    c.edx = c.esp + 0x34u;  // 0055D287 lea edx, [esp+0x34]
    Push(c, 0x8025C8u);  // 0055D28B push 0x8025C8
    Push(c, c.edx);  // 0055D290 push edx
    CallAt(c, 0x0011D890, 0x0055D296);  // 0055D291 call 0x0011D890
    c.eax = R32(c.eax);  // 0055D296 mov eax, [eax]
    Push(c, c.eax);  // 0055D298 push eax
    Push(c, 0xE2A210CFu);  // 0055D299 push 0xE2A210CF
    Push(c, c.esi);  // 0055D29E push esi
    CallAt(c, R32(0x9221BCu), 0x0055D2A5);  // 0055D29F call [0x009221BC]
    c.eax = c.esp + 0x48u;  // 0055D2A5 lea eax, [esp+0x48]
    Push(c, 0x802618u);  // 0055D2A9 push 0x802618
    Push(c, c.eax);  // 0055D2AE push eax
    CallAt(c, 0x0011D890, 0x0055D2B4);  // 0055D2AF call 0x0011D890
    c.eax = R32(c.eax);  // 0055D2B4 mov eax, [eax]
    Push(c, c.eax);  // 0055D2B6 push eax
    Push(c, 0xE2A210CFu);  // 0055D2B7 push 0xE2A210CF
    Push(c, c.ebp);  // 0055D2BC push ebp
    CallAt(c, R32(0x9221BCu), 0x0055D2C3);  // 0055D2BD call [0x009221BC]
    c.ecx = R32(0x921E04u);  // 0055D2C3 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x87Cu);  // 0055D2C9 mov eax, [ecx+0x87C]
    c.esp = c.esp + 0x28u;  // 0055D2CF add esp, 0x28
    ua = c.eax; ub = c.ebx;
    Push(c, c.ecx);  // 0055D2D4 push ecx
    W32(c.esp + 0x38u, c.esp);  // 0055D2D5 mov [esp+0x38], esp
    c.ecx = c.esp;  // 0055D2D9 mov ecx, esp
    if (ua == ub) {  // 0055D2DB jnz 0x0055D3E5
        Push(c, 0x804F64u);  // 0055D2E1 push 0x804F64
        CallAt(c, 0x0011EB50, 0x0055D2EB);  // 0055D2E6 call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0055D2EB lea edx, [esp+0x38]
        Push(c, c.edx);  // 0055D2EF push edx
        CallAt(c, 0x001AA3B0, 0x0055D2F5);  // 0055D2F0 call 0x001AA3B0
        c.eax = R32(c.eax);  // 0055D2F5 mov eax, [eax]
        c.ecx = R32(0x921E04u);  // 0055D2F7 mov ecx, [0x00921E04]
        c.edx = c.esp + 0x1Cu;  // 0055D2FD lea edx, [esp+0x1C]
        W32(c.esp + 0x1Cu, c.eax);  // 0055D301 mov [esp+0x1C], eax
        c.eax = R32(c.ecx + 0x7F8u);  // 0055D305 mov eax, [ecx+0x7F8]
        Push(c, c.edx);  // 0055D30B push edx
        Push(c, c.eax);  // 0055D30C push eax
        CallAt(c, R32(0x922618u), 0x0055D313);  // 0055D30D call [0x00922618]
        c.xmm[0] = X86Xmm{};  // 0055D313 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 0055D316 movss xmm1, dword ptr [0x0083EB60]
        c.eax = R32(0x921E04u);  // 0055D31E mov eax, [0x00921E04]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0055D323 movss [esp+0x44], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0055D329 movss [esp+0x4C], xmm0
        LoadSS(c, 0, R32(0x804F60u));  // 0055D32F movss xmm0, dword ptr [0x00804F60]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0055D337 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(0x83EF04u));  // 0055D33D movss xmm0, dword ptr [0x0083EF04]
        Push(c, 0x1u);  // 0055D345 push 0x01
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0055D347 movss [esp+0x38], xmm0
        LoadSS(c, 0, R32(0x83F160u));  // 0055D34D movss xmm0, dword ptr [0x0083F160]
        c.ecx = c.esp + 0x48u;  // 0055D355 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0055D359 push ecx
        c.edx = c.esp + 0x38u;  // 0055D35A lea edx, [esp+0x38]
        W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0055D35E movss [esp+0x50], xmm1
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0055D364 movss [esp+0x40], xmm0
        c.eax = R32(c.eax + 0x860u);  // 0055D36A mov eax, [eax+0x860]
        Push(c, c.edx);  // 0055D370 push edx
        Push(c, c.eax);  // 0055D371 push eax
        CallAt(c, R32(0x9226F8u), 0x0055D378);  // 0055D372 call [0x009226F8]
        c.xmm[0] = X86Xmm{};  // 0055D378 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 0055D37B movss xmm1, dword ptr [0x0083EB60]
        c.eax = R32(0x921E04u);  // 0055D383 mov eax, [0x00921E04]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0055D388 movss [esp+0x54], xmm0
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0055D38E movss [esp+0x5C], xmm0
        LoadSS(c, 0, R32(0x804F5Cu));  // 0055D394 movss xmm0, dword ptr [0x00804F5C]
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0055D39C movss [esp+0x40], xmm0
        LoadSS(c, 0, R32(0x83EF10u));  // 0055D3A2 movss xmm0, dword ptr [0x0083EF10]
        Push(c, 0x1u);  // 0055D3AA push 0x01
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0055D3AC movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(0x83F160u));  // 0055D3B2 movss xmm0, dword ptr [0x0083F160]
        c.ecx = c.esp + 0x58u;  // 0055D3BA lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0055D3BE push ecx
        c.edx = c.esp + 0x48u;  // 0055D3BF lea edx, [esp+0x48]
        W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0055D3C3 movss [esp+0x60], xmm1
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0055D3C9 movss [esp+0x50], xmm0
        c.eax = R32(c.eax + 0x848u);  // 0055D3CF mov eax, [eax+0x848]
        Push(c, c.edx);  // 0055D3D5 push edx
        Push(c, c.eax);  // 0055D3D6 push eax
        CallAt(c, R32(0x9226F8u), 0x0055D3DD);  // 0055D3D7 call [0x009226F8]
        c.esp = c.esp + 0x30u;  // 0055D3DD add esp, 0x30
        goto loc_0055D4DF;  // 0055D3E0 jmp 0x0055D4DF
    }
    Push(c, 0x7F7680u);  // 0055D3E5 push 0x7F7680
    CallAt(c, 0x0011EB50, 0x0055D3EF);  // 0055D3EA call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 0055D3EF lea eax, [esp+0x38]
    Push(c, c.eax);  // 0055D3F3 push eax
    CallAt(c, 0x001AA3B0, 0x0055D3F9);  // 0055D3F4 call 0x001AA3B0
    c.ecx = R32(c.eax);  // 0055D3F9 mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 0055D3FB mov edx, [0x00921E04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0055D401 mov [esp+0x1C], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 0055D405 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x1Cu;  // 0055D40B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0055D40F push ecx
    Push(c, c.eax);  // 0055D410 push eax
    CallAt(c, R32(0x922618u), 0x0055D417);  // 0055D411 call [0x00922618]
    c.esp = c.esp + 0xCu;  // 0055D417 add esp, 0x0C
    c.ecx = c.esp;  // 0055D41A mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0055D41C mov [esp+0x38], esp
    Push(c, 0x832FE0u);  // 0055D420 push 0x832FE0
    CallAt(c, 0x0011EB50, 0x0055D42A);  // 0055D425 call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x0055D42F);  // 0055D42A call 0x001A7B70
    c.ecx = c.esp;  // 0055D42F mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0055D431 mov [esp+0x38], esp
    Push(c, 0x804F64u);  // 0055D435 push 0x804F64
    CallAt(c, 0x0011EB50, 0x0055D43F);  // 0055D43A call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x0055D444);  // 0055D43F call 0x001A7B70
    c.eax = R32(0x921E04u);  // 0055D444 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055D449 add esp, 0x04
    if (c.eax != 0) {  // 0055D44E jz 0x0055D455
        c.eax = c.eax + 0x4u;  // 0055D450 add eax, 0x04
        goto loc_0055D457;  // 0055D453 jmp 0x0055D457
    }
    c.eax = 0u;  // 0055D455 xor eax, eax
loc_0055D457:
    c.esi = R32(c.eax);  // 0055D457 mov esi, [eax]
    Push(c, 0xCu);  // 0055D459 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055D461);  // 0055D45B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055D461 add esp, 0x04
    if (c.eax != 0) {  // 0055D466 jz 0x0055D47A
        W32(c.eax, 0x7F5BA0u);  // 0055D468 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5411E0u);  // 0055D46E mov dword ptr [eax+0x04], 0x5411E0
        W32(c.eax + 0x8u, c.esi);  // 0055D475 mov [eax+0x08], esi
        goto loc_0055D47C;  // 0055D478 jmp 0x0055D47C
    }
    c.eax = 0u;  // 0055D47A xor eax, eax
loc_0055D47C:
    Push(c, 0x0u);  // 0055D47C push 0x00
    Push(c, c.eax);  // 0055D47E push eax
    Push(c, c.esi);  // 0055D47F push esi
    Push(c, 0x0u);  // 0055D480 push 0x00
    Push(c, 0x0u);  // 0055D482 push 0x00
    Push(c, 0x0u);  // 0055D484 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055D48C);  // 0055D486 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055D48C add esp, 0x18
    Push(c, 0x804F50u);  // 0055D48F push 0x804F50
    c.ecx = c.esp + 0x20u;  // 0055D494 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D49D);  // 0055D498 call 0x0011EB50
    Push(c, c.ecx);  // 0055D49D push ecx
    W32(c.esp + 0x38u, c.esp);  // 0055D49E mov [esp+0x38], esp
    c.esi = c.esp;  // 0055D4A2 mov esi, esp
    Push(c, 0x0u);  // 0055D4A4 push 0x00
    Push(c, 0x0u);  // 0055D4A6 push 0x00
    Push(c, 0x0u);  // 0055D4A8 push 0x00
    c.edx = c.esp + 0x2Cu;  // 0055D4AA lea edx, [esp+0x2C]
    Push(c, 0x93C97595u);  // 0055D4AE push 0x93C97595
    Push(c, c.edx);  // 0055D4B3 push edx
    W32(c.esp + 0x88u, 0x4u);  // 0055D4B4 mov dword ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9221C4u), 0x0055D4C5);  // 0055D4BF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D4C5 add esp, 0x14
    W32(c.esi, c.eax);  // 0055D4C8 mov [esi], eax
    CallAt(c, 0x0019B940, 0x0055D4CF);  // 0055D4CA call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0055D4CF add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055D4D2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055D4D6 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D4DF);  // 0055D4DA call 0x0011D640
loc_0055D4DF:
    c.eax = R32(0x921E04u);  // 0055D4DF mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0055D4E4 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x848u);  // 0055D4EA mov eax, [eax+0x848]
    Push(c, c.ecx);  // 0055D4F0 push ecx
    Push(c, c.eax);  // 0055D4F1 push eax
    CallAt(c, R32(0x92268Cu), 0x0055D4F8);  // 0055D4F2 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 0055D4F8 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0055D4FD mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x860u);  // 0055D503 mov eax, [eax+0x860]
    Push(c, c.ecx);  // 0055D509 push ecx
    Push(c, c.eax);  // 0055D50A push eax
    CallAt(c, R32(0x92268Cu), 0x0055D511);  // 0055D50B call [0x0092268C]
    c.esp = c.esp + 0xCu;  // 0055D511 add esp, 0x0C
    c.ecx = c.esp;  // 0055D514 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0055D516 mov [esp+0x38], esp
    Push(c, 0x8038A4u);  // 0055D51A push 0x8038A4
    CallAt(c, 0x0011EB50, 0x0055D524);  // 0055D51F call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x0055D529);  // 0055D524 call 0x001A7B70
    c.esp = c.esp + 0x4u;  // 0055D529 add esp, 0x04
    Push(c, 0x804F34u);  // 0055D52C push 0x804F34
    c.ecx = c.esp + 0x20u;  // 0055D531 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D53A);  // 0055D535 call 0x0011EB50
    Push(c, 0x0u);  // 0055D53A push 0x00
    Push(c, 0x0u);  // 0055D53C push 0x00
    Push(c, 0x0u);  // 0055D53E push 0x00
    c.eax = c.esp + 0x28u;  // 0055D540 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055D544 push 0xD786B4C
    Push(c, c.eax);  // 0055D549 push eax
    W32(c.esp + 0x84u, 0x5u);  // 0055D54A mov dword ptr [esp+0x84], 0x05
    CallAt(c, R32(0x9221C4u), 0x0055D55B);  // 0055D555 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D55B add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055D55E lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0055D562 mov esi, eax
    W32(c.esp + 0x70u, c.edi);  // 0055D564 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D56D);  // 0055D568 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0055D56D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055D572 push eax
    Push(c, c.ecx);  // 0055D573 push ecx
    c.eax = c.esp;  // 0055D574 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0055D576 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0055D57A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055D581);  // 0055D57C call 0x0011E570
    c.eax = R32(0x921E04u);  // 0055D581 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055D586 add esp, 0x08
    if (c.eax != 0) {  // 0055D58B jz 0x0055D592
        c.ecx = c.eax + 0x4u;  // 0055D58D lea ecx, [eax+0x04]
        goto loc_0055D594;  // 0055D590 jmp 0x0055D594
    }
    c.ecx = 0u;  // 0055D592 xor ecx, ecx
loc_0055D594:
    LoadSS(c, 0, R32(0x83EB20u));  // 0055D594 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx);  // 0055D59C mov esi, [ecx]
    Push(c, 0x18u);  // 0055D59E push 0x18
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0055D5A0 movss [esp+0x20], xmm0
    c.ebx = c.eax + 0x8C0u;  // 0055D5A6 lea ebx, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055D5B2);  // 0055D5AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055D5B2 add esp, 0x04
    if (c.eax != 0) {  // 0055D5B7 jz 0x0055D5DE
        c.edx = R32(c.esp + 0x1Cu);  // 0055D5B9 mov edx, [esp+0x1C]
        W32(c.eax, 0x8023D4u);  // 0055D5BD mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055D5C3 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055D5CA mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 0055D5CD mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 0055D5CF mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x0u);  // 0055D5D2 mov dword ptr [eax+0x10], 0x00
        W32(c.eax + 0x14u, c.edx);  // 0055D5D9 mov [eax+0x14], edx
        goto loc_0055D5E0;  // 0055D5DC jmp 0x0055D5E0
    }
    c.eax = 0u;  // 0055D5DE xor eax, eax
loc_0055D5E0:
    Push(c, 0x0u);  // 0055D5E0 push 0x00
    Push(c, c.eax);  // 0055D5E2 push eax
    Push(c, c.esi);  // 0055D5E3 push esi
    Push(c, 0x0u);  // 0055D5E4 push 0x00
    Push(c, 0x0u);  // 0055D5E6 push 0x00
    Push(c, 0x0u);  // 0055D5E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055D5F0);  // 0055D5EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055D5F0 add esp, 0x18
    Push(c, 0x804F24u);  // 0055D5F3 push 0x804F24
    c.ecx = c.esp + 0x20u;  // 0055D5F8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D601);  // 0055D5FC call 0x0011EB50
    Push(c, 0x0u);  // 0055D601 push 0x00
    Push(c, 0x0u);  // 0055D603 push 0x00
    Push(c, 0x0u);  // 0055D605 push 0x00
    c.eax = c.esp + 0x28u;  // 0055D607 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055D60B push 0xD786B4C
    Push(c, c.eax);  // 0055D610 push eax
    W32(c.esp + 0x84u, 0x6u);  // 0055D611 mov dword ptr [esp+0x84], 0x06
    CallAt(c, R32(0x9221C4u), 0x0055D622);  // 0055D61C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D622 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055D625 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 0055D629 mov ebp, eax
    W32(c.esp + 0x70u, c.edi);  // 0055D62B mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D634);  // 0055D62F call 0x0011D640
    Push(c, 0x804F10u);  // 0055D634 push 0x804F10
    c.ecx = c.esp + 0x20u;  // 0055D639 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D642);  // 0055D63D call 0x0011EB50
    Push(c, 0x0u);  // 0055D642 push 0x00
    Push(c, 0x0u);  // 0055D644 push 0x00
    Push(c, 0x0u);  // 0055D646 push 0x00
    c.ecx = c.esp + 0x28u;  // 0055D648 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055D64C push 0xD786B4C
    Push(c, c.ecx);  // 0055D651 push ecx
    W32(c.esp + 0x84u, 0x7u);  // 0055D652 mov dword ptr [esp+0x84], 0x07
    CallAt(c, R32(0x9221C4u), 0x0055D663);  // 0055D65D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D663 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055D666 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0055D66A mov esi, eax
    W32(c.esp + 0x70u, c.edi);  // 0055D66C mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D675);  // 0055D670 call 0x0011D640
    Push(c, 0x0u);  // 0055D675 push 0x00
    Push(c, c.esi);  // 0055D677 push esi
    CallAt(c, R32(0x922520u), 0x0055D67E);  // 0055D678 call [0x00922520]
    c.esp = c.esp + 0x4u;  // 0055D67E add esp, 0x04
    c.esi = c.eax;  // 0055D681 mov esi, eax
    c.eax = c.esp;  // 0055D683 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0055D685 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0055D689 mov [eax], esi
    CallAt(c, 0x001951F0, 0x0055D690);  // 0055D68B call 0x001951F0
    W32(c.eax, 0x0u);  // 0055D690 mov dword ptr [eax], 0x00
    c.esp = c.esp + 0x4u;  // 0055D696 add esp, 0x04
    c.eax = 0x36B1A5u;  // 0055D699 mov eax, 0x36B1A5
    Push(c, c.eax);  // 0055D69E push eax
    Push(c, c.ecx);  // 0055D69F push ecx
    c.eax = c.esp;  // 0055D6A0 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0055D6A2 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0055D6A6 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x0055D6AD);  // 0055D6A8 call 0x001AD3F0
    Push(c, c.esi);  // 0055D6AD push esi
    CallAt(c, R32(0x922B90u), 0x0055D6B4);  // 0055D6AE call [0x00922B90]
    LoadSS(c, 0, R32(0x83EB20u));  // 0055D6B4 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x1Cu);  // 0055D6BC push 0x1C
    c.ebx = c.eax;  // 0055D6BE mov ebx, eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0055D6C0 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x0055D6CC);  // 0055D6C6 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0055D6CC add esp, 0x10
    if (c.eax != 0) {  // 0055D6D1 jz 0x0055D6FD
        c.edx = R32(c.esp + 0x1Cu);  // 0055D6D3 mov edx, [esp+0x1C]
        W32(c.eax, 0x7F49F8u);  // 0055D6D7 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0055D6DD mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0055D6E4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2710u);  // 0055D6E7 mov dword ptr [eax+0x0C], 0x2710
        W32(c.eax + 0x10u, c.edx);  // 0055D6EE mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebx);  // 0055D6F1 mov [eax+0x14], ebx
        W32(c.eax + 0x18u, 0x1u);  // 0055D6F4 mov dword ptr [eax+0x18], 0x01
        goto loc_0055D6FF;  // 0055D6FB jmp 0x0055D6FF
    }
    c.eax = 0u;  // 0055D6FD xor eax, eax
loc_0055D6FF:
    Push(c, 0x0u);  // 0055D6FF push 0x00
    Push(c, c.eax);  // 0055D701 push eax
    Push(c, c.esi);  // 0055D702 push esi
    Push(c, 0x0u);  // 0055D703 push 0x00
    Push(c, 0x0u);  // 0055D705 push 0x00
    Push(c, 0x0u);  // 0055D707 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055D70F);  // 0055D709 call [0x0092216C]
    Push(c, 0x461C4000u);  // 0055D70F push 0x461C4000
    Push(c, c.esi);  // 0055D714 push esi
    CallAt(c, R32(0x922D0Cu), 0x0055D71B);  // 0055D715 call [0x00922D0C]
    Push(c, 0xCB6A4B2Au);  // 0055D71B push 0xCB6A4B2A
    Push(c, c.ebp);  // 0055D720 push ebp
    CallAt(c, R32(0x9221A4u), 0x0055D727);  // 0055D721 call [0x009221A4]
    c.esp = c.esp + 0x28u;  // 0055D727 add esp, 0x28
    Push(c, 0x804EF8u);  // 0055D72A push 0x804EF8
    c.ecx = c.esp + 0x20u;  // 0055D72F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D738);  // 0055D733 call 0x0011EB50
    Push(c, 0x0u);  // 0055D738 push 0x00
    Push(c, 0x0u);  // 0055D73A push 0x00
    Push(c, 0x0u);  // 0055D73C push 0x00
    c.eax = c.esp + 0x28u;  // 0055D73E lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055D742 push 0xD786B4C
    Push(c, c.eax);  // 0055D747 push eax
    W32(c.esp + 0x84u, 0x8u);  // 0055D748 mov dword ptr [esp+0x84], 0x08
    CallAt(c, R32(0x9221C4u), 0x0055D759);  // 0055D753 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D759 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055D75C lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 0055D760 mov ebx, eax
    W32(c.esp + 0x70u, c.edi);  // 0055D762 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D76B);  // 0055D766 call 0x0011D640
    Push(c, c.ecx);  // 0055D76B push ecx
    c.eax = c.esp;  // 0055D76C mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0055D76E mov [esp+0x38], esp
    W32(c.eax, c.ebp);  // 0055D772 mov [eax], ebp
    CallAt(c, 0x00195E70, 0x0055D779);  // 0055D774 call 0x00195E70
    Push(c, 0x14u);  // 0055D779 push 0x14
    W32(c.eax, c.ebx);  // 0055D77B mov [eax], ebx
    CallAt(c, R32(0x922928u), 0x0055D783);  // 0055D77D call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0055D783 add esp, 0x08
    if (c.eax != 0) {  // 0055D788 jz 0x0055D7A2
        W32(c.eax, 0x7F4A10u);  // 0055D78A mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x1A4D30u);  // 0055D790 mov dword ptr [eax+0x04], 0x1A4D30
        W32(c.eax + 0x8u, c.esi);  // 0055D797 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0055D79A mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ebx);  // 0055D79D mov [eax+0x10], ebx
        goto loc_0055D7A4;  // 0055D7A0 jmp 0x0055D7A4
    }
    c.eax = 0u;  // 0055D7A2 xor eax, eax
loc_0055D7A4:
    Push(c, 0x0u);  // 0055D7A4 push 0x00
    Push(c, c.eax);  // 0055D7A6 push eax
    Push(c, c.esi);  // 0055D7A7 push esi
    Push(c, 0x0u);  // 0055D7A8 push 0x00
    Push(c, 0x0u);  // 0055D7AA push 0x00
    Push(c, 0x0u);  // 0055D7AC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055D7B4);  // 0055D7AE call [0x0092216C]
    Push(c, 0xCu);  // 0055D7B4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055D7BC);  // 0055D7B6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0055D7BC add esp, 0x1C
    if (c.eax != 0) {  // 0055D7C1 jz 0x0055D7D5
        W32(c.eax, 0x7F5BA0u);  // 0055D7C3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534DC0u);  // 0055D7C9 mov dword ptr [eax+0x04], 0x534DC0
        W32(c.eax + 0x8u, c.esi);  // 0055D7D0 mov [eax+0x08], esi
        goto loc_0055D7D7;  // 0055D7D3 jmp 0x0055D7D7
    }
    c.eax = 0u;  // 0055D7D5 xor eax, eax
loc_0055D7D7:
    Push(c, 0x0u);  // 0055D7D7 push 0x00
    Push(c, c.eax);  // 0055D7D9 push eax
    Push(c, c.esi);  // 0055D7DA push esi
    Push(c, 0x0u);  // 0055D7DB push 0x00
    Push(c, 0x0u);  // 0055D7DD push 0x00
    Push(c, 0x0u);  // 0055D7DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055D7E7);  // 0055D7E1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055D7E7 add esp, 0x18
    Push(c, 0x804ED4u);  // 0055D7EA push 0x804ED4
    c.ecx = c.esp + 0x20u;  // 0055D7EF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D7F8);  // 0055D7F3 call 0x0011EB50
    Push(c, 0x0u);  // 0055D7F8 push 0x00
    Push(c, 0x0u);  // 0055D7FA push 0x00
    Push(c, 0x0u);  // 0055D7FC push 0x00
    c.ecx = c.esp + 0x28u;  // 0055D7FE lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055D802 push 0xD786B4C
    Push(c, c.ecx);  // 0055D807 push ecx
    W32(c.esp + 0x84u, 0x9u);  // 0055D808 mov dword ptr [esp+0x84], 0x09
    CallAt(c, R32(0x9221C4u), 0x0055D819);  // 0055D813 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D819 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055D81C lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 0055D820 mov ebx, eax
    W32(c.esp + 0x70u, c.edi);  // 0055D822 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D82B);  // 0055D826 call 0x0011D640
    Push(c, 0xCu);  // 0055D82B push 0x0C
    CallAt(c, R32(0x922928u), 0x0055D833);  // 0055D82D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055D833 add esp, 0x04
    if (c.eax != 0) {  // 0055D838 jz 0x0055D84C
        W32(c.eax, 0x7F5BA0u);  // 0055D83A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 0055D840 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.ebx);  // 0055D847 mov [eax+0x08], ebx
        goto loc_0055D84E;  // 0055D84A jmp 0x0055D84E
    }
    c.eax = 0u;  // 0055D84C xor eax, eax
loc_0055D84E:
    Push(c, 0x0u);  // 0055D84E push 0x00
    Push(c, c.eax);  // 0055D850 push eax
    Push(c, c.ebx);  // 0055D851 push ebx
    Push(c, 0x0u);  // 0055D852 push 0x00
    Push(c, 0x0u);  // 0055D854 push 0x00
    Push(c, 0x0u);  // 0055D856 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055D85E);  // 0055D858 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055D85E add esp, 0x18
    c.eax = 0xE2A210CFu;  // 0055D861 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055D866 push eax
    Push(c, c.ecx);  // 0055D867 push ecx
    c.eax = c.esp;  // 0055D868 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0055D86A mov [esp+0x3C], esp
    W32(c.eax, c.ebx);  // 0055D86E mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0055D875);  // 0055D870 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0055D875 add esp, 0x08
    Push(c, 0x804C08u);  // 0055D878 push 0x804C08
    c.ecx = c.esp + 0x20u;  // 0055D87D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D886);  // 0055D881 call 0x0011EB50
    Push(c, c.ecx);  // 0055D886 push ecx
    W32(c.esp + 0x38u, c.esp);  // 0055D887 mov [esp+0x38], esp
    c.ebx = c.esp;  // 0055D88B mov ebx, esp
    Push(c, 0x0u);  // 0055D88D push 0x00
    Push(c, 0x0u);  // 0055D88F push 0x00
    Push(c, 0x0u);  // 0055D891 push 0x00
    c.edx = c.esp + 0x2Cu;  // 0055D893 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055D897 push 0xD786B4C
    Push(c, c.edx);  // 0055D89C push edx
    W32(c.esp + 0x88u, 0xAu);  // 0055D89D mov dword ptr [esp+0x88], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0055D8AE);  // 0055D8A8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D8AE add esp, 0x14
    W32(c.ebx, c.eax);  // 0055D8B1 mov [ebx], eax
    CallAt(c, 0x0019B830, 0x0055D8B8);  // 0055D8B3 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055D8B8 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055D8BB lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055D8BF mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D8C8);  // 0055D8C3 call 0x0011D640
    Push(c, 0x804CE0u);  // 0055D8C8 push 0x804CE0
    c.ecx = c.esp + 0x20u;  // 0055D8CD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D8D6);  // 0055D8D1 call 0x0011EB50
    Push(c, c.ecx);  // 0055D8D6 push ecx
    W32(c.esp + 0x38u, c.esp);  // 0055D8D7 mov [esp+0x38], esp
    c.ebx = c.esp;  // 0055D8DB mov ebx, esp
    Push(c, 0x0u);  // 0055D8DD push 0x00
    Push(c, 0x0u);  // 0055D8DF push 0x00
    Push(c, 0x0u);  // 0055D8E1 push 0x00
    c.eax = c.esp + 0x2Cu;  // 0055D8E3 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055D8E7 push 0xD786B4C
    Push(c, c.eax);  // 0055D8EC push eax
    W32(c.esp + 0x88u, 0xBu);  // 0055D8ED mov dword ptr [esp+0x88], 0x0B
    CallAt(c, R32(0x9221C4u), 0x0055D8FE);  // 0055D8F8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D8FE add esp, 0x14
    W32(c.ebx, c.eax);  // 0055D901 mov [ebx], eax
    CallAt(c, 0x0019B830, 0x0055D908);  // 0055D903 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055D908 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055D90B lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055D90F mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D918);  // 0055D913 call 0x0011D640
    Push(c, 0x80279Cu);  // 0055D918 push 0x80279C
    c.ecx = c.esp + 0x20u;  // 0055D91D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D926);  // 0055D921 call 0x0011EB50
    Push(c, c.ecx);  // 0055D926 push ecx
    W32(c.esp + 0x38u, c.esp);  // 0055D927 mov [esp+0x38], esp
    c.ebx = c.esp;  // 0055D92B mov ebx, esp
    Push(c, 0x0u);  // 0055D92D push 0x00
    Push(c, 0x0u);  // 0055D92F push 0x00
    Push(c, 0x0u);  // 0055D931 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 0055D933 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055D937 push 0xD786B4C
    Push(c, c.ecx);  // 0055D93C push ecx
    W32(c.esp + 0x88u, 0xCu);  // 0055D93D mov dword ptr [esp+0x88], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0055D94E);  // 0055D948 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D94E add esp, 0x14
    W32(c.ebx, c.eax);  // 0055D951 mov [ebx], eax
    CallAt(c, 0x0019B830, 0x0055D958);  // 0055D953 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055D958 add esp, 0x04
    W32(c.esp + 0x70u, c.edi);  // 0055D95B mov [esp+0x70], edi
    c.ecx = c.esp + 0x1Cu;  // 0055D95F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0055D968);  // 0055D963 call 0x0011D640
    Push(c, 0x804C38u);  // 0055D968 push 0x804C38
    c.ecx = c.esp + 0x20u;  // 0055D96D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055D976);  // 0055D971 call 0x0011EB50
    Push(c, c.ecx);  // 0055D976 push ecx
    W32(c.esp + 0x38u, c.esp);  // 0055D977 mov [esp+0x38], esp
    c.ebx = c.esp;  // 0055D97B mov ebx, esp
    Push(c, 0x0u);  // 0055D97D push 0x00
    Push(c, 0x0u);  // 0055D97F push 0x00
    Push(c, 0x0u);  // 0055D981 push 0x00
    c.edx = c.esp + 0x2Cu;  // 0055D983 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055D987 push 0xD786B4C
    Push(c, c.edx);  // 0055D98C push edx
    W32(c.esp + 0x88u, 0xDu);  // 0055D98D mov dword ptr [esp+0x88], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0055D99E);  // 0055D998 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055D99E add esp, 0x14
    W32(c.ebx, c.eax);  // 0055D9A1 mov [ebx], eax
    CallAt(c, 0x0019B830, 0x0055D9A8);  // 0055D9A3 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055D9A8 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055D9AB lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055D9AF mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055D9B8);  // 0055D9B3 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055D9B8 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055D9BF jz 0x0055D9C6
        c.ecx = c.eax + 0x4u;  // 0055D9C1 lea ecx, [eax+0x04]
        goto loc_0055D9C8;  // 0055D9C4 jmp 0x0055D9C8
    }
    c.ecx = 0u;  // 0055D9C6 xor ecx, ecx
loc_0055D9C8:
    LoadSS(c, 0, R32(0x83ECE8u));  // 0055D9C8 movss xmm0, dword ptr [0x0083ECE8]
    c.ebx = R32(c.ecx);  // 0055D9D0 mov ebx, [ecx]
    c.eax = c.eax + 0x8C0u;  // 0055D9D2 add eax, 0x8C0
    Push(c, 0x18u);  // 0055D9D7 push 0x18
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0055D9D9 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.eax);  // 0055D9DF mov [esp+0x20], eax
    CallAt(c, R32(0x922928u), 0x0055D9E9);  // 0055D9E3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055D9E9 add esp, 0x04
    if (c.eax != 0) {  // 0055D9EE jz 0x0055DA19
        c.ecx = R32(c.esp + 0x1Cu);  // 0055D9F0 mov ecx, [esp+0x1C]
        W32(c.eax, 0x8023D4u);  // 0055D9F4 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055D9FA mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.ebx);  // 0055DA01 mov [eax+0x08], ebx
        c.edx = R32(c.ecx);  // 0055DA04 mov edx, [ecx]
        c.ecx = R32(c.esp + 0x20u);  // 0055DA06 mov ecx, [esp+0x20]
        W32(c.eax + 0xCu, c.edx);  // 0055DA0A mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1u);  // 0055DA0D mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ecx);  // 0055DA14 mov [eax+0x14], ecx
        goto loc_0055DA1B;  // 0055DA17 jmp 0x0055DA1B
    }
    c.eax = 0u;  // 0055DA19 xor eax, eax
loc_0055DA1B:
    Push(c, 0x0u);  // 0055DA1B push 0x00
    Push(c, c.eax);  // 0055DA1D push eax
    Push(c, c.ebx);  // 0055DA1E push ebx
    Push(c, 0x0u);  // 0055DA1F push 0x00
    Push(c, 0x0u);  // 0055DA21 push 0x00
    Push(c, 0x0u);  // 0055DA23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055DA2B);  // 0055DA25 call [0x0092216C]
    c.ebx = R32(c.esp + 0x44u);  // 0055DA2B mov ebx, [esp+0x44]
    Push(c, 0x3E99999Au);  // 0055DA2F push 0x3E99999A
    Push(c, 0x0u);  // 0055DA34 push 0x00
    Push(c, 0x3E99999Au);  // 0055DA36 push 0x3E99999A
    Push(c, 0x42B40000u);  // 0055DA3B push 0x42B40000
    Push(c, c.ebx);  // 0055DA40 push ebx
    CallAt(c, R32(0x9227B0u), 0x0055DA47);  // 0055DA41 call [0x009227B0]
    Push(c, c.ebx);  // 0055DA47 push ebx
    CallAt(c, R32(0x922570u), 0x0055DA4E);  // 0055DA48 call [0x00922570]
    c.edx = c.esp + 0x64u;  // 0055DA4E lea edx, [esp+0x64]
    Push(c, 0x8025C8u);  // 0055DA52 push 0x8025C8
    Push(c, c.edx);  // 0055DA57 push edx
    CallAt(c, 0x0011D890, 0x0055DA5D);  // 0055DA58 call 0x0011D890
    c.eax = R32(c.eax);  // 0055DA5D mov eax, [eax]
    Push(c, c.eax);  // 0055DA5F push eax
    c.eax = R32(c.esp + 0x6Cu);  // 0055DA60 mov eax, [esp+0x6C]
    Push(c, 0xE2A210CFu);  // 0055DA64 push 0xE2A210CF
    Push(c, c.eax);  // 0055DA69 push eax
    CallAt(c, R32(0x9221C0u), 0x0055DA70);  // 0055DA6A call [0x009221C0]
    c.esp = c.esp + 0x44u;  // 0055DA70 add esp, 0x44
    c.ecx = c.esp + 0x34u;  // 0055DA73 lea ecx, [esp+0x34]
    Push(c, 0x802618u);  // 0055DA77 push 0x802618
    Push(c, c.ecx);  // 0055DA7C push ecx
    CallAt(c, 0x0011D890, 0x0055DA82);  // 0055DA7D call 0x0011D890
    c.eax = R32(c.eax);  // 0055DA82 mov eax, [eax]
    c.edx = R32(c.esp + 0x20u);  // 0055DA84 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0055DA88 push eax
    Push(c, 0xE2A210CFu);  // 0055DA89 push 0xE2A210CF
    Push(c, c.edx);  // 0055DA8E push edx
    CallAt(c, R32(0x9221C0u), 0x0055DA95);  // 0055DA8F call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 0055DA95 add esp, 0x14
    Push(c, 0x804AE8u);  // 0055DA98 push 0x804AE8
    c.ecx = c.esp + 0x20u;  // 0055DA9D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DAA6);  // 0055DAA1 call 0x0011EB50
    Push(c, 0x0u);  // 0055DAA6 push 0x00
    Push(c, 0x0u);  // 0055DAA8 push 0x00
    Push(c, 0x0u);  // 0055DAAA push 0x00
    c.eax = c.esp + 0x28u;  // 0055DAAC lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055DAB0 push 0xD786B4C
    Push(c, c.eax);  // 0055DAB5 push eax
    W32(c.esp + 0x84u, 0xEu);  // 0055DAB6 mov dword ptr [esp+0x84], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0055DAC7);  // 0055DAC1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055DAC7 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055DACA lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 0055DACE mov ebx, eax
    W32(c.esp + 0x70u, c.edi);  // 0055DAD0 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055DAD9);  // 0055DAD4 call 0x0011D640
    Push(c, 0x804AC8u);  // 0055DAD9 push 0x804AC8
    c.ecx = c.esp + 0x20u;  // 0055DADE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DAE7);  // 0055DAE2 call 0x0011EB50
    Push(c, 0x0u);  // 0055DAE7 push 0x00
    Push(c, 0x0u);  // 0055DAE9 push 0x00
    Push(c, 0x0u);  // 0055DAEB push 0x00
    c.ecx = c.esp + 0x28u;  // 0055DAED lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055DAF1 push 0xD786B4C
    Push(c, c.ecx);  // 0055DAF6 push ecx
    W32(c.esp + 0x84u, 0xFu);  // 0055DAF7 mov dword ptr [esp+0x84], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0055DB08);  // 0055DB02 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055DB08 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055DB0B lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 0055DB0F mov [esp+0x18], eax
    W32(c.esp + 0x70u, c.edi);  // 0055DB13 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055DB1C);  // 0055DB17 call 0x0011D640
    c.edx = c.esp + 0x34u;  // 0055DB1C lea edx, [esp+0x34]
    Push(c, 0x8025C8u);  // 0055DB20 push 0x8025C8
    Push(c, c.edx);  // 0055DB25 push edx
    CallAt(c, 0x0011D890, 0x0055DB2B);  // 0055DB26 call 0x0011D890
    c.eax = R32(c.eax);  // 0055DB2B mov eax, [eax]
    Push(c, c.eax);  // 0055DB2D push eax
    Push(c, 0xE2A210CFu);  // 0055DB2E push 0xE2A210CF
    Push(c, c.ebx);  // 0055DB33 push ebx
    CallAt(c, R32(0x9221BCu), 0x0055DB3A);  // 0055DB34 call [0x009221BC]
    c.eax = c.esp + 0x48u;  // 0055DB3A lea eax, [esp+0x48]
    Push(c, 0x802618u);  // 0055DB3E push 0x802618
    Push(c, c.eax);  // 0055DB43 push eax
    CallAt(c, 0x0011D890, 0x0055DB49);  // 0055DB44 call 0x0011D890
    c.eax = R32(c.eax);  // 0055DB49 mov eax, [eax]
    c.ecx = R32(c.esp + 0x34u);  // 0055DB4B mov ecx, [esp+0x34]
    Push(c, c.eax);  // 0055DB4F push eax
    Push(c, 0xE2A210CFu);  // 0055DB50 push 0xE2A210CF
    Push(c, c.ecx);  // 0055DB55 push ecx
    CallAt(c, R32(0x9221BCu), 0x0055DB5C);  // 0055DB56 call [0x009221BC]
    Push(c, 0xCAA6BEC3u);  // 0055DB5C push 0xCAA6BEC3
    Push(c, c.ebp);  // 0055DB61 push ebp
    CallAt(c, R32(0x9221A4u), 0x0055DB68);  // 0055DB62 call [0x009221A4]
    Push(c, c.ebp);  // 0055DB68 push ebp
    Push(c, c.esi);  // 0055DB69 push esi
    CallAt(c, R32(0x92272Cu), 0x0055DB70);  // 0055DB6A call [0x0092272C]
    c.esp = c.esp + 0x34u;  // 0055DB70 add esp, 0x34
    c.ecx = c.esp;  // 0055DB73 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0055DB75 mov [esp+0x38], esp
    Push(c, 0x832FE0u);  // 0055DB79 push 0x832FE0
    CallAt(c, 0x0011EB50, 0x0055DB83);  // 0055DB7E call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x0055DB88);  // 0055DB83 call 0x001A7D10
    c.ecx = c.esp;  // 0055DB88 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0055DB8A mov [esp+0x38], esp
    Push(c, 0x804F64u);  // 0055DB8E push 0x804F64
    CallAt(c, 0x0011EB50, 0x0055DB98);  // 0055DB93 call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x0055DB9D);  // 0055DB98 call 0x001A7D10
    c.eax = R32(0x921E04u);  // 0055DB9D mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055DBA2 add esp, 0x04
    if (c.eax != 0) {  // 0055DBA7 jz 0x0055DBAE
        c.ecx = c.eax + 0x4u;  // 0055DBA9 lea ecx, [eax+0x04]
        goto loc_0055DBB0;  // 0055DBAC jmp 0x0055DBB0
    }
    c.ecx = 0u;  // 0055DBAE xor ecx, ecx
loc_0055DBB0:
    c.xmm[0] = X86Xmm{};  // 0055DBB0 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 0055DBB3 mov esi, [ecx]
    Push(c, 0x18u);  // 0055DBB5 push 0x18
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0055DBB7 movss [esp+0x34], xmm0
    c.ebx = c.eax + 0x8C0u;  // 0055DBBD lea ebx, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055DBC9);  // 0055DBC3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055DBC9 add esp, 0x04
    if (c.eax != 0) {  // 0055DBCE jz 0x0055DBF5
        c.ecx = R32(c.esp + 0x30u);  // 0055DBD0 mov ecx, [esp+0x30]
        W32(c.eax, 0x8023D4u);  // 0055DBD4 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055DBDA mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055DBE1 mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 0055DBE4 mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 0055DBE6 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x2u);  // 0055DBE9 mov dword ptr [eax+0x10], 0x02
        W32(c.eax + 0x14u, c.ecx);  // 0055DBF0 mov [eax+0x14], ecx
        goto loc_0055DBF7;  // 0055DBF3 jmp 0x0055DBF7
    }
    c.eax = 0u;  // 0055DBF5 xor eax, eax
loc_0055DBF7:
    Push(c, 0x0u);  // 0055DBF7 push 0x00
    Push(c, c.eax);  // 0055DBF9 push eax
    Push(c, c.esi);  // 0055DBFA push esi
    Push(c, 0x0u);  // 0055DBFB push 0x00
    Push(c, 0x0u);  // 0055DBFD push 0x00
    Push(c, 0x0u);  // 0055DBFF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055DC07);  // 0055DC01 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055DC07 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055DC0C add esp, 0x18
    if (c.eax != 0) {  // 0055DC11 jz 0x0055DC18
        c.eax = c.eax + 0x4u;  // 0055DC13 add eax, 0x04
        goto loc_0055DC1A;  // 0055DC16 jmp 0x0055DC1A
    }
    c.eax = 0u;  // 0055DC18 xor eax, eax
loc_0055DC1A:
    c.esi = R32(c.eax);  // 0055DC1A mov esi, [eax]
    Push(c, 0xCu);  // 0055DC1C push 0x0C
    CallAt(c, R32(0x922928u), 0x0055DC24);  // 0055DC1E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055DC24 add esp, 0x04
    if (c.eax != 0) {  // 0055DC29 jz 0x0055DC3D
        W32(c.eax, 0x7F5BA0u);  // 0055DC2B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x540DD0u);  // 0055DC31 mov dword ptr [eax+0x04], 0x540DD0
        W32(c.eax + 0x8u, c.esi);  // 0055DC38 mov [eax+0x08], esi
        goto loc_0055DC3F;  // 0055DC3B jmp 0x0055DC3F
    }
    c.eax = 0u;  // 0055DC3D xor eax, eax
loc_0055DC3F:
    Push(c, 0x0u);  // 0055DC3F push 0x00
    Push(c, c.eax);  // 0055DC41 push eax
    Push(c, c.esi);  // 0055DC42 push esi
    Push(c, 0x0u);  // 0055DC43 push 0x00
    Push(c, 0x0u);  // 0055DC45 push 0x00
    Push(c, 0x0u);  // 0055DC47 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055DC4F);  // 0055DC49 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055DC4F add esp, 0x18
    Push(c, 0x8038C4u);  // 0055DC52 push 0x8038C4
    c.ecx = c.esp + 0x20u;  // 0055DC57 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DC60);  // 0055DC5B call 0x0011EB50
    Push(c, 0x0u);  // 0055DC60 push 0x00
    Push(c, 0x0u);  // 0055DC62 push 0x00
    Push(c, 0x0u);  // 0055DC64 push 0x00
    c.edx = c.esp + 0x28u;  // 0055DC66 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055DC6A push 0xD786B4C
    Push(c, c.edx);  // 0055DC6F push edx
    W32(c.esp + 0x84u, 0x10u);  // 0055DC70 mov dword ptr [esp+0x84], 0x10
    CallAt(c, R32(0x9221C4u), 0x0055DC81);  // 0055DC7B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055DC81 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055DC84 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 0055DC88 mov ebp, eax
    W32(c.esp + 0x70u, c.edi);  // 0055DC8A mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055DC93);  // 0055DC8E call 0x0011D640
    Push(c, 0xCu);  // 0055DC93 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055DC9B);  // 0055DC95 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055DC9B add esp, 0x04
    if (c.eax != 0) {  // 0055DCA0 jz 0x0055DCB4
        W32(c.eax, 0x7F5BA0u);  // 0055DCA2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 0055DCA8 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.ebp);  // 0055DCAF mov [eax+0x08], ebp
        goto loc_0055DCB6;  // 0055DCB2 jmp 0x0055DCB6
    }
    c.eax = 0u;  // 0055DCB4 xor eax, eax
loc_0055DCB6:
    Push(c, 0x0u);  // 0055DCB6 push 0x00
    Push(c, c.eax);  // 0055DCB8 push eax
    Push(c, c.ebp);  // 0055DCB9 push ebp
    Push(c, 0x0u);  // 0055DCBA push 0x00
    Push(c, 0x0u);  // 0055DCBC push 0x00
    Push(c, 0x0u);  // 0055DCBE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055DCC6);  // 0055DCC0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055DCC6 add esp, 0x18
    Push(c, 0x804EACu);  // 0055DCC9 push 0x804EAC
    c.ecx = c.esp + 0x20u;  // 0055DCCE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DCD7);  // 0055DCD2 call 0x0011EB50
    Push(c, 0x0u);  // 0055DCD7 push 0x00
    Push(c, 0x0u);  // 0055DCD9 push 0x00
    Push(c, 0x0u);  // 0055DCDB push 0x00
    c.eax = c.esp + 0x28u;  // 0055DCDD lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055DCE1 push 0xD786B4C
    Push(c, c.eax);  // 0055DCE6 push eax
    W32(c.esp + 0x84u, 0x11u);  // 0055DCE7 mov dword ptr [esp+0x84], 0x11
    CallAt(c, R32(0x9221C4u), 0x0055DCF8);  // 0055DCF2 call [0x009221C4]
    c.ebx = c.eax;  // 0055DCF8 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 0055DCFA add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055DCFD lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 0055DD01 mov [esp+0x18], ebx
    W32(c.esp + 0x70u, c.edi);  // 0055DD05 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055DD0E);  // 0055DD09 call 0x0011D640
    Push(c, 0x14u);  // 0055DD0E push 0x14
    CallAt(c, R32(0x922928u), 0x0055DD16);  // 0055DD10 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055DD16 add esp, 0x04
    if (c.eax != 0) {  // 0055DD1B jz 0x0055DD3A
        W32(c.eax, 0x8023C8u);  // 0055DD1D mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0055DD23 mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.ebx);  // 0055DD2A mov [eax+0x08], ebx
        W32(c.eax + 0xCu, 0x0u);  // 0055DD2D mov dword ptr [eax+0x0C], 0x00
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0055DD34 mov byte ptr [eax+0x10], 0x00
        goto loc_0055DD3C;  // 0055DD38 jmp 0x0055DD3C
    }
    c.eax = 0u;  // 0055DD3A xor eax, eax
loc_0055DD3C:
    Push(c, 0x0u);  // 0055DD3C push 0x00
    Push(c, c.eax);  // 0055DD3E push eax
    Push(c, c.ebx);  // 0055DD3F push ebx
    Push(c, 0x0u);  // 0055DD40 push 0x00
    Push(c, 0x0u);  // 0055DD42 push 0x00
    Push(c, 0x0u);  // 0055DD44 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055DD4C);  // 0055DD46 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055DD4C add esp, 0x18
    Push(c, 0x804E84u);  // 0055DD4F push 0x804E84
    c.ecx = c.esp + 0x20u;  // 0055DD54 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DD5D);  // 0055DD58 call 0x0011EB50
    Push(c, 0x0u);  // 0055DD5D push 0x00
    Push(c, 0x0u);  // 0055DD5F push 0x00
    Push(c, 0x0u);  // 0055DD61 push 0x00
    c.ecx = c.esp + 0x28u;  // 0055DD63 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055DD67 push 0xD786B4C
    Push(c, c.ecx);  // 0055DD6C push ecx
    W32(c.esp + 0x84u, 0x12u);  // 0055DD6D mov dword ptr [esp+0x84], 0x12
    CallAt(c, R32(0x9221C4u), 0x0055DD7E);  // 0055DD78 call [0x009221C4]
    c.esi = c.eax;  // 0055DD7E mov esi, eax
    c.esp = c.esp + 0x14u;  // 0055DD80 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055DD83 lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.esi);  // 0055DD87 mov [esp+0x34], esi
    W32(c.esp + 0x70u, c.edi);  // 0055DD8B mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055DD94);  // 0055DD8F call 0x0011D640
    Push(c, 0x14u);  // 0055DD94 push 0x14
    CallAt(c, R32(0x922928u), 0x0055DD9C);  // 0055DD96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055DD9C add esp, 0x04
    if (c.eax != 0) {  // 0055DDA1 jz 0x0055DDC0
        W32(c.eax, 0x8023C8u);  // 0055DDA3 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0055DDA9 mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.esi);  // 0055DDB0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 0055DDB3 mov dword ptr [eax+0x0C], 0x00
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0055DDBA mov byte ptr [eax+0x10], 0x00
        goto loc_0055DDC2;  // 0055DDBE jmp 0x0055DDC2
    }
    c.eax = 0u;  // 0055DDC0 xor eax, eax
loc_0055DDC2:
    Push(c, 0x0u);  // 0055DDC2 push 0x00
    Push(c, c.eax);  // 0055DDC4 push eax
    Push(c, c.esi);  // 0055DDC5 push esi
    Push(c, 0x0u);  // 0055DDC6 push 0x00
    Push(c, 0x0u);  // 0055DDC8 push 0x00
    Push(c, 0x0u);  // 0055DDCA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055DDD2);  // 0055DDCC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055DDD2 add esp, 0x18
    c.eax = 0xE2A210CFu;  // 0055DDD5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055DDDA push eax
    Push(c, c.ecx);  // 0055DDDB push ecx
    c.eax = c.esp;  // 0055DDDC mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0055DDDE mov [esp+0x38], esp
    W32(c.eax, c.ebp);  // 0055DDE2 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0055DDE9);  // 0055DDE4 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0055DDE9 add esp, 0x04
    c.ecx = c.esp;  // 0055DDEC mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0055DDEE mov [esp+0x34], esp
    Push(c, 0x8038A4u);  // 0055DDF2 push 0x8038A4
    CallAt(c, 0x0011EB50, 0x0055DDFC);  // 0055DDF7 call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x0055DE01);  // 0055DDFC call 0x001A7D10
    c.eax = R32(0x921E04u);  // 0055DE01 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0055DE06 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x890u);  // 0055DE0C mov eax, [eax+0x890]
    Push(c, c.ecx);  // 0055DE12 push ecx
    Push(c, c.eax);  // 0055DE13 push eax
    CallAt(c, R32(0x92268Cu), 0x0055DE1A);  // 0055DE14 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 0055DE1A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0055DE1F mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x934u);  // 0055DE25 mov eax, [eax+0x934]
    Push(c, c.ecx);  // 0055DE2B push ecx
    Push(c, c.eax);  // 0055DE2C push eax
    CallAt(c, R32(0x92268Cu), 0x0055DE33);  // 0055DE2D call [0x0092268C]
    c.esp = c.esp + 0x14u;  // 0055DE33 add esp, 0x14
    Push(c, 0x804E58u);  // 0055DE36 push 0x804E58
    c.ecx = c.esp + 0x20u;  // 0055DE3B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DE44);  // 0055DE3F call 0x0011EB50
    Push(c, 0x0u);  // 0055DE44 push 0x00
    Push(c, 0x0u);  // 0055DE46 push 0x00
    Push(c, 0x0u);  // 0055DE48 push 0x00
    c.edx = c.esp + 0x28u;  // 0055DE4A lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055DE4E push 0xD786B4C
    Push(c, c.edx);  // 0055DE53 push edx
    W32(c.esp + 0x84u, 0x13u);  // 0055DE54 mov dword ptr [esp+0x84], 0x13
    CallAt(c, R32(0x9221C4u), 0x0055DE65);  // 0055DE5F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055DE65 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055DE68 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 0055DE6C mov ebp, eax
    W32(c.esp + 0x70u, c.edi);  // 0055DE6E mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055DE77);  // 0055DE72 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0055DE77 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055DE7C push eax
    Push(c, c.ecx);  // 0055DE7D push ecx
    c.eax = c.esp;  // 0055DE7E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0055DE80 mov [esp+0x38], esp
    W32(c.eax, c.ebp);  // 0055DE84 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0055DE8B);  // 0055DE86 call 0x0011E570
    Push(c, 0x639E6AD3u);  // 0055DE8B push 0x639E6AD3
    Push(c, c.ebx);  // 0055DE90 push ebx
    CallAt(c, R32(0x9221A4u), 0x0055DE97);  // 0055DE91 call [0x009221A4]
    Push(c, 0x639E6AD3u);  // 0055DE97 push 0x639E6AD3
    Push(c, c.esi);  // 0055DE9C push esi
    CallAt(c, R32(0x9221A4u), 0x0055DEA3);  // 0055DE9D call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 0055DEA3 add esp, 0x18
    Push(c, 0x803908u);  // 0055DEA6 push 0x803908
    c.ecx = c.esp + 0x20u;  // 0055DEAB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DEB4);  // 0055DEAF call 0x0011EB50
    Push(c, c.ecx);  // 0055DEB4 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055DEB5 mov [esp+0x34], esp
    c.esi = c.esp;  // 0055DEB9 mov esi, esp
    Push(c, 0x0u);  // 0055DEBB push 0x00
    Push(c, 0x0u);  // 0055DEBD push 0x00
    Push(c, 0x0u);  // 0055DEBF push 0x00
    c.eax = c.esp + 0x2Cu;  // 0055DEC1 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055DEC5 push 0xD786B4C
    Push(c, c.eax);  // 0055DECA push eax
    W32(c.esp + 0x88u, 0x14u);  // 0055DECB mov dword ptr [esp+0x88], 0x14
    CallAt(c, R32(0x9221C4u), 0x0055DEDC);  // 0055DED6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055DEDC add esp, 0x14
    W32(c.esi, c.eax);  // 0055DEDF mov [esi], eax
    CallAt(c, 0x0019B830, 0x0055DEE6);  // 0055DEE1 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055DEE6 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055DEE9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055DEED mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055DEF6);  // 0055DEF1 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0055DEF6 mov ecx, [0x00921E04]
    W8(c.ecx + 0x921u, uint8_t(0x0u));  // 0055DEFC mov byte ptr [ecx+0x921], 0x00
    Push(c, 0x804E44u);  // 0055DF03 push 0x804E44
    c.ecx = c.esp + 0x20u;  // 0055DF08 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DF11);  // 0055DF0C call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0055DF11 mov eax, [0x00921E04]
    ua = c.eax;
    c.ebx = 0x15u;  // 0055DF18 mov ebx, 0x15
    W32(c.esp + 0x70u, c.ebx);  // 0055DF1D mov [esp+0x70], ebx
    if (ua != 0) {  // 0055DF21 jz 0x0055DF28
        c.ebp = c.eax + 0x4u;  // 0055DF23 lea ebp, [eax+0x04]
        goto loc_0055DF2A;  // 0055DF26 jmp 0x0055DF2A
    }
    c.ebp = 0u;  // 0055DF28 xor ebp, ebp
loc_0055DF2A:
    Push(c, 0x804E44u);  // 0055DF2A push 0x804E44
    c.ecx = c.esp + 0x24u;  // 0055DF2F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0055DF38);  // 0055DF33 call 0x0011EB50
    c.esi = c.eax;  // 0055DF38 mov esi, eax
    Push(c, 0x0u);  // 0055DF3A push 0x00
    Push(c, 0x0u);  // 0055DF3C push 0x00
    Push(c, 0x0u);  // 0055DF3E push 0x00
    c.edx = c.esp + 0x28u;  // 0055DF40 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055DF44 push 0xD786B4C
    Push(c, c.edx);  // 0055DF49 push edx
    W8(c.esp + 0x84u, uint8_t(0x16u));  // 0055DF4A mov byte ptr [esp+0x84], 0x16
    CallAt(c, R32(0x9221C4u), 0x0055DF58);  // 0055DF52 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055DF58 add esp, 0x14
    W32(c.esp + 0x30u, c.eax);  // 0055DF5B mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 0055DF5F lea eax, [esp+0x30]
    Push(c, c.eax);  // 0055DF63 push eax
    c.ecx = c.esp + 0x17u;  // 0055DF64 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 0055DF68 push ecx
    Push(c, c.esi);  // 0055DF69 push esi
    c.edx = c.esp + 0x38u;  // 0055DF6A lea edx, [esp+0x38]
    Push(c, c.edx);  // 0055DF6E push edx
    Push(c, c.ecx);  // 0055DF6F push ecx
    c.ecx = R32(c.ebp);  // 0055DF70 mov ecx, [ebp]
    c.eax = c.esp;  // 0055DF73 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0055DF75 mov [esp+0x54], esp
    Push(c, 0x53B780u);  // 0055DF79 push 0x53B780
    Push(c, 0x0u);  // 0055DF7E push 0x00
    Push(c, 0x0u);  // 0055DF80 push 0x00
    Push(c, 0x0u);  // 0055DF82 push 0x00
    Push(c, 0x0u);  // 0055DF84 push 0x00
    W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 0055DF86 mov byte ptr [esp+0x3B], 0x00
    W32(c.esp + 0x54u, 0xC8u);  // 0055DF8B mov dword ptr [esp+0x54], 0xC8
    W32(c.eax, c.ecx);  // 0055DF93 mov [eax], ecx
    CallAt(c, 0x005655D0, 0x0055DF9A);  // 0055DF95 call 0x005655D0
    c.esp = c.esp + 0x28u;  // 0055DF9A add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 0055DF9D lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0055DFA1 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0055DFAA);  // 0055DFA5 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055DFAA lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055DFAE mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055DFB7);  // 0055DFB2 call 0x0011D640
    Push(c, 0x804E30u);  // 0055DFB7 push 0x804E30
    c.ecx = c.esp + 0x20u;  // 0055DFBC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055DFC5);  // 0055DFC0 call 0x0011EB50
    c.ebp = R32(0x921E04u);  // 0055DFC5 mov ebp, [0x00921E04]
    ua = c.ebp;
    c.ebx = 0x17u;  // 0055DFCD mov ebx, 0x17
    W32(c.esp + 0x70u, c.ebx);  // 0055DFD2 mov [esp+0x70], ebx
    if (ua != 0) {  // 0055DFD6 jz 0x0055DFDD
        c.ebp = c.ebp + 0x4u;  // 0055DFD8 add ebp, 0x04
        goto loc_0055DFDF;  // 0055DFDB jmp 0x0055DFDF
    }
    c.ebp = 0u;  // 0055DFDD xor ebp, ebp
loc_0055DFDF:
    Push(c, 0x804E30u);  // 0055DFDF push 0x804E30
    c.ecx = c.esp + 0x24u;  // 0055DFE4 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0055DFED);  // 0055DFE8 call 0x0011EB50
    c.esi = c.eax;  // 0055DFED mov esi, eax
    Push(c, 0x0u);  // 0055DFEF push 0x00
    Push(c, 0x0u);  // 0055DFF1 push 0x00
    Push(c, 0x0u);  // 0055DFF3 push 0x00
    c.edx = c.esp + 0x28u;  // 0055DFF5 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055DFF9 push 0xD786B4C
    Push(c, c.edx);  // 0055DFFE push edx
    W8(c.esp + 0x84u, uint8_t(0x18u));  // 0055DFFF mov byte ptr [esp+0x84], 0x18
    CallAt(c, R32(0x9221C4u), 0x0055E00D);  // 0055E007 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055E00D add esp, 0x14
    W32(c.esp + 0x30u, c.eax);  // 0055E010 mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 0055E014 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0055E018 push eax
    c.ecx = c.esp + 0x17u;  // 0055E019 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 0055E01D push ecx
    Push(c, c.esi);  // 0055E01E push esi
    c.edx = c.esp + 0x38u;  // 0055E01F lea edx, [esp+0x38]
    Push(c, c.edx);  // 0055E023 push edx
    Push(c, c.ecx);  // 0055E024 push ecx
    c.ecx = R32(c.ebp);  // 0055E025 mov ecx, [ebp]
    c.eax = c.esp;  // 0055E028 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0055E02A mov [esp+0x54], esp
    Push(c, 0x53B780u);  // 0055E02E push 0x53B780
    Push(c, 0x0u);  // 0055E033 push 0x00
    Push(c, 0x0u);  // 0055E035 push 0x00
    Push(c, 0x0u);  // 0055E037 push 0x00
    Push(c, 0x0u);  // 0055E039 push 0x00
    W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 0055E03B mov byte ptr [esp+0x3B], 0x00
    W32(c.esp + 0x54u, 0x12Cu);  // 0055E040 mov dword ptr [esp+0x54], 0x12C
    W32(c.eax, c.ecx);  // 0055E048 mov [eax], ecx
    CallAt(c, 0x005655D0, 0x0055E04F);  // 0055E04A call 0x005655D0
    c.esp = c.esp + 0x28u;  // 0055E04F add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 0055E052 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0055E056 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0055E05F);  // 0055E05A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055E05F lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E063 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E06C);  // 0055E067 call 0x0011D640
    Push(c, 0x804E44u);  // 0055E06C push 0x804E44
    c.ecx = c.esp + 0x20u;  // 0055E071 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E07A);  // 0055E075 call 0x0011EB50
    c.ebx = 0x19u;  // 0055E07A mov ebx, 0x19
    Push(c, 0x804E44u);  // 0055E07F push 0x804E44
    c.ecx = c.esp + 0x30u;  // 0055E084 lea ecx, [esp+0x30]
    W32(c.esp + 0x74u, c.ebx);  // 0055E088 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0055E091);  // 0055E08C call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0055E091 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0055E095 push edx
    Push(c, c.eax);  // 0055E096 push eax
    c.eax = c.esp + 0x38u;  // 0055E097 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0055E09B push eax
    Push(c, c.ecx);  // 0055E09C push ecx
    W32(c.esp + 0x50u, c.esp);  // 0055E09D mov [esp+0x50], esp
    c.esi = c.esp;  // 0055E0A1 mov esi, esp
    Push(c, 0x0u);  // 0055E0A3 push 0x00
    Push(c, 0x0u);  // 0055E0A5 push 0x00
    Push(c, 0x0u);  // 0055E0A7 push 0x00
    c.ecx = c.esp + 0x38u;  // 0055E0A9 lea ecx, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0055E0AD push 0xD786B4C
    Push(c, c.ecx);  // 0055E0B2 push ecx
    W8(c.esp + 0x94u, uint8_t(0x1Au));  // 0055E0B3 mov byte ptr [esp+0x94], 0x1A
    W32(c.esp + 0x54u, 0xC8u);  // 0055E0BB mov dword ptr [esp+0x54], 0xC8
    CallAt(c, R32(0x9221C4u), 0x0055E0C9);  // 0055E0C3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055E0C9 add esp, 0x14
    Push(c, 0x54F7D0u);  // 0055E0CC push 0x54F7D0
    Push(c, 0x0u);  // 0055E0D1 push 0x00
    Push(c, 0x0u);  // 0055E0D3 push 0x00
    Push(c, 0x0u);  // 0055E0D5 push 0x00
    Push(c, 0x0u);  // 0055E0D7 push 0x00
    W32(c.esi, c.eax);  // 0055E0D9 mov [esi], eax
    CallAt(c, 0x00565660, 0x0055E0E0);  // 0055E0DB call 0x00565660
    c.esp = c.esp + 0x24u;  // 0055E0E0 add esp, 0x24
    c.ecx = c.esp + 0x2Cu;  // 0055E0E3 lea ecx, [esp+0x2C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0055E0E7 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0055E0F0);  // 0055E0EB call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055E0F0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E0F4 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E0FD);  // 0055E0F8 call 0x0011D640
    Push(c, 0x804E30u);  // 0055E0FD push 0x804E30
    c.ecx = c.esp + 0x20u;  // 0055E102 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E10B);  // 0055E106 call 0x0011EB50
    c.ebx = 0x1Bu;  // 0055E10B mov ebx, 0x1B
    Push(c, 0x804E30u);  // 0055E110 push 0x804E30
    c.ecx = c.esp + 0x30u;  // 0055E115 lea ecx, [esp+0x30]
    W32(c.esp + 0x74u, c.ebx);  // 0055E119 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0055E122);  // 0055E11D call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 0055E122 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0055E126 push edx
    Push(c, c.eax);  // 0055E127 push eax
    c.eax = c.esp + 0x38u;  // 0055E128 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0055E12C push eax
    Push(c, c.ecx);  // 0055E12D push ecx
    W32(c.esp + 0x50u, c.esp);  // 0055E12E mov [esp+0x50], esp
    c.esi = c.esp;  // 0055E132 mov esi, esp
    Push(c, 0x0u);  // 0055E134 push 0x00
    Push(c, 0x0u);  // 0055E136 push 0x00
    Push(c, 0x0u);  // 0055E138 push 0x00
    c.ecx = c.esp + 0x38u;  // 0055E13A lea ecx, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0055E13E push 0xD786B4C
    Push(c, c.ecx);  // 0055E143 push ecx
    W8(c.esp + 0x94u, uint8_t(0x1Cu));  // 0055E144 mov byte ptr [esp+0x94], 0x1C
    W32(c.esp + 0x54u, 0x12Cu);  // 0055E14C mov dword ptr [esp+0x54], 0x12C
    CallAt(c, R32(0x9221C4u), 0x0055E15A);  // 0055E154 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055E15A add esp, 0x14
    Push(c, 0x54F7D0u);  // 0055E15D push 0x54F7D0
    Push(c, 0x0u);  // 0055E162 push 0x00
    Push(c, 0x0u);  // 0055E164 push 0x00
    Push(c, 0x0u);  // 0055E166 push 0x00
    Push(c, 0x0u);  // 0055E168 push 0x00
    W32(c.esi, c.eax);  // 0055E16A mov [esi], eax
    CallAt(c, 0x00565660, 0x0055E171);  // 0055E16C call 0x00565660
    c.esp = c.esp + 0x24u;  // 0055E171 add esp, 0x24
    c.ecx = c.esp + 0x2Cu;  // 0055E174 lea ecx, [esp+0x2C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0055E178 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0055E181);  // 0055E17C call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055E181 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E185 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E18E);  // 0055E189 call 0x0011D640
    Push(c, 0x804274u);  // 0055E18E push 0x804274
    c.ecx = c.esp + 0x20u;  // 0055E193 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E19C);  // 0055E197 call 0x0011EB50
    Push(c, 0x0u);  // 0055E19C push 0x00
    Push(c, 0x0u);  // 0055E19E push 0x00
    Push(c, 0x0u);  // 0055E1A0 push 0x00
    c.edx = c.esp + 0x28u;  // 0055E1A2 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055E1A6 push 0xD786B4C
    Push(c, c.edx);  // 0055E1AB push edx
    W32(c.esp + 0x84u, 0x1Du);  // 0055E1AC mov dword ptr [esp+0x84], 0x1D
    CallAt(c, R32(0x9221C4u), 0x0055E1BD);  // 0055E1B7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055E1BD add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055E1C0 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0055E1C4 mov esi, eax
    W32(c.esp + 0x70u, c.edi);  // 0055E1C6 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E1CF);  // 0055E1CA call 0x0011D640
    Push(c, 0x14u);  // 0055E1CF push 0x14
    CallAt(c, R32(0x922928u), 0x0055E1D7);  // 0055E1D1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055E1D7 add esp, 0x04
    if (c.eax != 0) {  // 0055E1DC jz 0x0055E1FB
        W32(c.eax, 0x8023C8u);  // 0055E1DE mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0055E1E4 mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.esi);  // 0055E1EB mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 0055E1EE mov dword ptr [eax+0x0C], 0x02
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0055E1F5 mov byte ptr [eax+0x10], 0x00
        goto loc_0055E1FD;  // 0055E1F9 jmp 0x0055E1FD
    }
    c.eax = 0u;  // 0055E1FB xor eax, eax
loc_0055E1FD:
    Push(c, 0x0u);  // 0055E1FD push 0x00
    Push(c, c.eax);  // 0055E1FF push eax
    Push(c, c.esi);  // 0055E200 push esi
    Push(c, 0x0u);  // 0055E201 push 0x00
    Push(c, 0x0u);  // 0055E203 push 0x00
    Push(c, 0x0u);  // 0055E205 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E20D);  // 0055E207 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055E20D add esp, 0x18
    Push(c, 0x804E08u);  // 0055E210 push 0x804E08
    c.ecx = c.esp + 0x20u;  // 0055E215 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E21E);  // 0055E219 call 0x0011EB50
    Push(c, 0x0u);  // 0055E21E push 0x00
    Push(c, 0x0u);  // 0055E220 push 0x00
    Push(c, 0x0u);  // 0055E222 push 0x00
    c.eax = c.esp + 0x28u;  // 0055E224 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055E228 push 0xD786B4C
    Push(c, c.eax);  // 0055E22D push eax
    W32(c.esp + 0x84u, 0x1Eu);  // 0055E22E mov dword ptr [esp+0x84], 0x1E
    CallAt(c, R32(0x9221C4u), 0x0055E23F);  // 0055E239 call [0x009221C4]
    Push(c, 0x10u);  // 0055E23F push 0x10
    c.ebx = c.eax;  // 0055E241 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0055E249);  // 0055E243 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055E249 add esp, 0x18
    if (c.eax != 0) {  // 0055E24E jz 0x0055E265
        W32(c.eax, 0x7F4A28u);  // 0055E250 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x534ED0u);  // 0055E256 mov dword ptr [eax+0x04], 0x534ED0
        W32(c.eax + 0x8u, c.ebx);  // 0055E25D mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.esi);  // 0055E260 mov [eax+0x0C], esi
        goto loc_0055E267;  // 0055E263 jmp 0x0055E267
    }
    c.eax = 0u;  // 0055E265 xor eax, eax
loc_0055E267:
    Push(c, 0x0u);  // 0055E267 push 0x00
    Push(c, c.eax);  // 0055E269 push eax
    Push(c, c.ebx);  // 0055E26A push ebx
    Push(c, 0x0u);  // 0055E26B push 0x00
    Push(c, 0x0u);  // 0055E26D push 0x00
    Push(c, 0x0u);  // 0055E26F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E277);  // 0055E271 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055E277 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0055E27A lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E27E mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E287);  // 0055E282 call 0x0011D640
    Push(c, 0x8042BCu);  // 0055E287 push 0x8042BC
    c.ecx = c.esp + 0x20u;  // 0055E28C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E295);  // 0055E290 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0055E295 mov eax, [0x00921E04]
    ua = c.eax;
    c.ebx = 0x1Fu;  // 0055E29C mov ebx, 0x1F
    W32(c.esp + 0x70u, c.ebx);  // 0055E2A1 mov [esp+0x70], ebx
    if (ua != 0) {  // 0055E2A5 jz 0x0055E2AC
        c.ebp = c.eax + 0x4u;  // 0055E2A7 lea ebp, [eax+0x04]
        goto loc_0055E2AE;  // 0055E2AA jmp 0x0055E2AE
    }
    c.ebp = 0u;  // 0055E2AC xor ebp, ebp
loc_0055E2AE:
    Push(c, 0x804258u);  // 0055E2AE push 0x804258
    c.ecx = c.esp + 0x30u;  // 0055E2B3 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0055E2BC);  // 0055E2B7 call 0x0011EB50
    c.esi = c.eax;  // 0055E2BC mov esi, eax
    Push(c, 0x0u);  // 0055E2BE push 0x00
    Push(c, 0x0u);  // 0055E2C0 push 0x00
    Push(c, 0x0u);  // 0055E2C2 push 0x00
    c.ecx = c.esp + 0x28u;  // 0055E2C4 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055E2C8 push 0xD786B4C
    Push(c, c.ecx);  // 0055E2CD push ecx
    W8(c.esp + 0x84u, uint8_t(0x20u));  // 0055E2CE mov byte ptr [esp+0x84], 0x20
    CallAt(c, R32(0x9221C4u), 0x0055E2DC);  // 0055E2D6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055E2DC add esp, 0x14
    W32(c.esp + 0x34u, c.eax);  // 0055E2DF mov [esp+0x34], eax
    c.edx = c.esp + 0x34u;  // 0055E2E3 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0055E2E7 push edx
    c.edx = R32(c.ebp);  // 0055E2E8 mov edx, [ebp]
    c.eax = c.esp + 0x17u;  // 0055E2EB lea eax, [esp+0x17]
    Push(c, c.eax);  // 0055E2EF push eax
    Push(c, c.esi);  // 0055E2F0 push esi
    c.ecx = c.esp + 0x3Cu;  // 0055E2F1 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0055E2F5 push ecx
    Push(c, c.ecx);  // 0055E2F6 push ecx
    c.eax = c.esp;  // 0055E2F7 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0055E2F9 mov [esp+0x54], esp
    Push(c, 0x53B780u);  // 0055E2FD push 0x53B780
    Push(c, 0x0u);  // 0055E302 push 0x00
    Push(c, 0x0u);  // 0055E304 push 0x00
    Push(c, 0x0u);  // 0055E306 push 0x00
    Push(c, 0x0u);  // 0055E308 push 0x00
    W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 0055E30A mov byte ptr [esp+0x3B], 0x00
    W32(c.esp + 0x58u, 0x1C2u);  // 0055E30F mov dword ptr [esp+0x58], 0x1C2
    W32(c.eax, c.edx);  // 0055E317 mov [eax], edx
    CallAt(c, 0x005655D0, 0x0055E31E);  // 0055E319 call 0x005655D0
    c.esp = c.esp + 0x28u;  // 0055E31E add esp, 0x28
    c.ecx = c.esp + 0x2Cu;  // 0055E321 lea ecx, [esp+0x2C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0055E325 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0055E32E);  // 0055E329 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055E32E lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E332 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E33B);  // 0055E336 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055E33B mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055E342 jz 0x0055E349
        c.esi = c.eax + 0x4u;  // 0055E344 lea esi, [eax+0x04]
        goto loc_0055E34B;  // 0055E347 jmp 0x0055E34B
    }
    c.esi = 0u;  // 0055E349 xor esi, esi
loc_0055E34B:
    Push(c, 0x804DE4u);  // 0055E34B push 0x804DE4
    c.ecx = c.esp + 0x34u;  // 0055E350 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0055E359);  // 0055E354 call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 0055E359 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0055E35D push ecx
    Push(c, c.eax);  // 0055E35E push eax
    c.edx = c.esp + 0x3Cu;  // 0055E35F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0055E363 push edx
    Push(c, c.ecx);  // 0055E364 push ecx
    c.ecx = R32(c.esi);  // 0055E365 mov ecx, [esi]
    c.eax = c.esp;  // 0055E367 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0055E369 mov [esp+0x50], esp
    Push(c, 0x53B4E0u);  // 0055E36D push 0x53B4E0
    Push(c, 0x0u);  // 0055E372 push 0x00
    Push(c, 0x0u);  // 0055E374 push 0x00
    Push(c, 0x0u);  // 0055E376 push 0x00
    Push(c, 0x0u);  // 0055E378 push 0x00
    W32(c.esp + 0x94u, 0x21u);  // 0055E37A mov dword ptr [esp+0x94], 0x21
    W8(c.esp + 0x37u, uint8_t(0x1u));  // 0055E385 mov byte ptr [esp+0x37], 0x01
    W32(c.esp + 0x58u, 0x1DCu);  // 0055E38A mov dword ptr [esp+0x58], 0x1DC
    W32(c.eax, c.ecx);  // 0055E392 mov [eax], ecx
    CallAt(c, 0x00565250, 0x0055E399);  // 0055E394 call 0x00565250
    c.esp = c.esp + 0x24u;  // 0055E399 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0055E39C lea ecx, [esp+0x30]
    W32(c.esp + 0x70u, c.edi);  // 0055E3A0 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E3A9);  // 0055E3A4 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055E3A9 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055E3B0 jz 0x0055E3B7
        c.eax = c.eax + 0x4u;  // 0055E3B2 add eax, 0x04
        goto loc_0055E3B9;  // 0055E3B5 jmp 0x0055E3B9
    }
    c.eax = 0u;  // 0055E3B7 xor eax, eax
loc_0055E3B9:
    c.esi = R32(c.eax);  // 0055E3B9 mov esi, [eax]
    Push(c, 0xCu);  // 0055E3BB push 0x0C
    CallAt(c, R32(0x922928u), 0x0055E3C3);  // 0055E3BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055E3C3 add esp, 0x04
    if (c.eax != 0) {  // 0055E3C8 jz 0x0055E3DC
        W32(c.eax, 0x7F5BA0u);  // 0055E3CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54FAF0u);  // 0055E3D0 mov dword ptr [eax+0x04], 0x54FAF0
        W32(c.eax + 0x8u, c.esi);  // 0055E3D7 mov [eax+0x08], esi
        goto loc_0055E3DE;  // 0055E3DA jmp 0x0055E3DE
    }
    c.eax = 0u;  // 0055E3DC xor eax, eax
loc_0055E3DE:
    Push(c, 0x0u);  // 0055E3DE push 0x00
    Push(c, c.eax);  // 0055E3E0 push eax
    Push(c, c.esi);  // 0055E3E1 push esi
    Push(c, 0x0u);  // 0055E3E2 push 0x00
    Push(c, 0x0u);  // 0055E3E4 push 0x00
    Push(c, 0x0u);  // 0055E3E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E3EE);  // 0055E3E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055E3EE add esp, 0x18
    Push(c, 0x804DC0u);  // 0055E3F1 push 0x804DC0
    c.ecx = c.esp + 0x20u;  // 0055E3F6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E3FF);  // 0055E3FA call 0x0011EB50
    Push(c, 0x0u);  // 0055E3FF push 0x00
    Push(c, 0x0u);  // 0055E401 push 0x00
    Push(c, 0x0u);  // 0055E403 push 0x00
    c.edx = c.esp + 0x28u;  // 0055E405 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055E409 push 0xD786B4C
    Push(c, c.edx);  // 0055E40E push edx
    W32(c.esp + 0x84u, 0x22u);  // 0055E40F mov dword ptr [esp+0x84], 0x22
    CallAt(c, R32(0x9221C4u), 0x0055E420);  // 0055E41A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055E420 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055E423 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0055E427 mov esi, eax
    W32(c.esp + 0x70u, c.edi);  // 0055E429 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E432);  // 0055E42D call 0x0011D640
    Push(c, 0x10u);  // 0055E432 push 0x10
    CallAt(c, R32(0x922928u), 0x0055E43A);  // 0055E434 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055E43A add esp, 0x04
    if (c.eax != 0) {  // 0055E43F jz 0x0055E45A
        W32(c.eax, 0x7F4A1Cu);  // 0055E441 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x540F20u);  // 0055E447 mov dword ptr [eax+0x04], 0x540F20
        W32(c.eax + 0x8u, c.esi);  // 0055E44E mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xAu);  // 0055E451 mov dword ptr [eax+0x0C], 0x0A
        goto loc_0055E45C;  // 0055E458 jmp 0x0055E45C
    }
    c.eax = 0u;  // 0055E45A xor eax, eax
loc_0055E45C:
    Push(c, 0x0u);  // 0055E45C push 0x00
    Push(c, c.eax);  // 0055E45E push eax
    Push(c, c.esi);  // 0055E45F push esi
    Push(c, 0x0u);  // 0055E460 push 0x00
    Push(c, 0x0u);  // 0055E462 push 0x00
    Push(c, 0x0u);  // 0055E464 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E46C);  // 0055E466 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055E46C add esp, 0x18
    c.eax = 0x83DB64C4u;  // 0055E46F mov eax, 0x83DB64C4
    Push(c, c.eax);  // 0055E474 push eax
    Push(c, c.ecx);  // 0055E475 push ecx
    c.eax = c.esp;  // 0055E476 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0055E478 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0055E47C mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055E483);  // 0055E47E call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0055E483 add esp, 0x04
    c.ecx = c.esp;  // 0055E486 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0055E488 mov [esp+0x44], esp
    Push(c, 0x833668u);  // 0055E48C push 0x833668
    CallAt(c, 0x0011EB50, 0x0055E496);  // 0055E491 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 0055E496 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0055E49A push eax
    CallAt(c, 0x001AA3B0, 0x0055E4A0);  // 0055E49B call 0x001AA3B0
    c.ecx = R32(c.eax);  // 0055E4A0 mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 0055E4A2 mov edx, [0x00921E04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0055E4A8 mov [esp+0x1C], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 0055E4AC mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x1Cu;  // 0055E4B2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0055E4B6 push ecx
    Push(c, c.eax);  // 0055E4B7 push eax
    CallAt(c, R32(0x922618u), 0x0055E4BE);  // 0055E4B8 call [0x00922618]
    c.esp = c.esp + 0xCu;  // 0055E4BE add esp, 0x0C
    c.ecx = c.esp;  // 0055E4C1 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0055E4C3 mov [esp+0x44], esp
    Push(c, 0x804DBCu);  // 0055E4C7 push 0x804DBC
    CallAt(c, 0x0011EB50, 0x0055E4D1);  // 0055E4CC call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x0055E4D6);  // 0055E4D1 call 0x001A7B70
    c.esp = c.esp + 0x4u;  // 0055E4D6 add esp, 0x04
    Push(c, 0x804D94u);  // 0055E4D9 push 0x804D94
    c.ecx = c.esp + 0x20u;  // 0055E4DE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E4E7);  // 0055E4E2 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0055E4E7 mov eax, [0x00921E04]
    ua = c.eax;
    W32(c.esp + 0x70u, 0x23u);  // 0055E4EE mov dword ptr [esp+0x70], 0x23
    if (ua != 0) {  // 0055E4F6 jz 0x0055E4FD
        c.esi = c.eax + 0x4u;  // 0055E4F8 lea esi, [eax+0x04]
        goto loc_0055E4FF;  // 0055E4FB jmp 0x0055E4FF
    }
    c.esi = 0u;  // 0055E4FD xor esi, esi
loc_0055E4FF:
    Push(c, 0x0u);  // 0055E4FF push 0x00
    Push(c, 0x0u);  // 0055E501 push 0x00
    Push(c, 0x0u);  // 0055E503 push 0x00
    c.edx = c.esp + 0x28u;  // 0055E505 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055E509 push 0xD786B4C
    Push(c, c.edx);  // 0055E50E push edx
    CallAt(c, R32(0x9221C4u), 0x0055E515);  // 0055E50F call [0x009221C4]
    c.esi = R32(c.esi);  // 0055E515 mov esi, [esi]
    Push(c, 0x10u);  // 0055E517 push 0x10
    c.ebx = c.eax;  // 0055E519 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0055E521);  // 0055E51B call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055E521 add esp, 0x18
    if (c.eax != 0) {  // 0055E526 jz 0x0055E53D
        W32(c.eax, 0x7F4A28u);  // 0055E528 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x540F60u);  // 0055E52E mov dword ptr [eax+0x04], 0x540F60
        W32(c.eax + 0x8u, c.esi);  // 0055E535 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0055E538 mov [eax+0x0C], ebx
        goto loc_0055E53F;  // 0055E53B jmp 0x0055E53F
    }
    c.eax = 0u;  // 0055E53D xor eax, eax
loc_0055E53F:
    Push(c, 0x0u);  // 0055E53F push 0x00
    Push(c, c.eax);  // 0055E541 push eax
    Push(c, c.esi);  // 0055E542 push esi
    Push(c, 0x0u);  // 0055E543 push 0x00
    Push(c, 0x0u);  // 0055E545 push 0x00
    Push(c, 0x0u);  // 0055E547 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E54F);  // 0055E549 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055E54F add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0055E552 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E556 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E55F);  // 0055E55A call 0x0011D640
    Push(c, 0x8038A8u);  // 0055E55F push 0x8038A8
    c.ecx = c.esp + 0x20u;  // 0055E564 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E56D);  // 0055E568 call 0x0011EB50
    Push(c, c.ecx);  // 0055E56D push ecx
    W32(c.esp + 0x44u, c.esp);  // 0055E56E mov [esp+0x44], esp
    c.esi = c.esp;  // 0055E572 mov esi, esp
    Push(c, 0x0u);  // 0055E574 push 0x00
    Push(c, 0x0u);  // 0055E576 push 0x00
    Push(c, 0x0u);  // 0055E578 push 0x00
    c.eax = c.esp + 0x2Cu;  // 0055E57A lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055E57E push 0xD786B4C
    Push(c, c.eax);  // 0055E583 push eax
    W32(c.esp + 0x88u, 0x24u);  // 0055E584 mov dword ptr [esp+0x88], 0x24
    CallAt(c, R32(0x9221C4u), 0x0055E595);  // 0055E58F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055E595 add esp, 0x14
    W32(c.esi, c.eax);  // 0055E598 mov [esi], eax
    CallAt(c, 0x00546A00, 0x0055E59F);  // 0055E59A call 0x00546A00
    c.esp = c.esp + 0x4u;  // 0055E59F add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055E5A2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E5A6 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E5AF);  // 0055E5AA call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055E5AF mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055E5B6 jz 0x0055E5BD
        c.eax = c.eax + 0x4u;  // 0055E5B8 add eax, 0x04
        goto loc_0055E5BF;  // 0055E5BB jmp 0x0055E5BF
    }
    c.eax = 0u;  // 0055E5BD xor eax, eax
loc_0055E5BF:
    c.eax = R32(c.eax);  // 0055E5BF mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055E5C1 push 0x5B5BA628
    Push(c, c.eax);  // 0055E5C6 push eax
    CallAt(c, R32(0x9221A4u), 0x0055E5CD);  // 0055E5C7 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055E5CD mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055E5D2 add esp, 0x08
    if (c.eax != 0) {  // 0055E5D7 jz 0x0055E5DE
        c.ecx = c.eax + 0x4u;  // 0055E5D9 lea ecx, [eax+0x04]
        goto loc_0055E5E0;  // 0055E5DC jmp 0x0055E5E0
    }
    c.ecx = 0u;  // 0055E5DE xor ecx, ecx
loc_0055E5E0:
    LoadSS(c, 0, R32(0x83EB24u));  // 0055E5E0 movss xmm0, dword ptr [0x0083EB24]
    c.esi = R32(c.ecx);  // 0055E5E8 mov esi, [ecx]
    Push(c, 0x18u);  // 0055E5EA push 0x18
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0055E5EC movss [esp+0x38], xmm0
    c.ebx = c.eax + 0x8C0u;  // 0055E5F2 lea ebx, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055E5FE);  // 0055E5F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055E5FE add esp, 0x04
    if (c.eax != 0) {  // 0055E603 jz 0x0055E62A
        c.edx = R32(c.esp + 0x34u);  // 0055E605 mov edx, [esp+0x34]
        W32(c.eax, 0x8023D4u);  // 0055E609 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055E60F mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055E616 mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 0055E619 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 0055E61B mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x3u);  // 0055E61E mov dword ptr [eax+0x10], 0x03
        W32(c.eax + 0x14u, c.edx);  // 0055E625 mov [eax+0x14], edx
        goto loc_0055E62C;  // 0055E628 jmp 0x0055E62C
    }
    c.eax = 0u;  // 0055E62A xor eax, eax
loc_0055E62C:
    Push(c, 0x0u);  // 0055E62C push 0x00
    Push(c, c.eax);  // 0055E62E push eax
    Push(c, c.esi);  // 0055E62F push esi
    Push(c, 0x0u);  // 0055E630 push 0x00
    Push(c, 0x0u);  // 0055E632 push 0x00
    Push(c, 0x0u);  // 0055E634 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E63C);  // 0055E636 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055E63C add esp, 0x18
    Push(c, 0x8038A8u);  // 0055E63F push 0x8038A8
    c.ecx = c.esp + 0x20u;  // 0055E644 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E64D);  // 0055E648 call 0x0011EB50
    Push(c, 0x0u);  // 0055E64D push 0x00
    Push(c, 0x0u);  // 0055E64F push 0x00
    Push(c, 0x0u);  // 0055E651 push 0x00
    c.eax = c.esp + 0x28u;  // 0055E653 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055E657 push 0xD786B4C
    Push(c, c.eax);  // 0055E65C push eax
    W32(c.esp + 0x84u, 0x25u);  // 0055E65D mov dword ptr [esp+0x84], 0x25
    CallAt(c, R32(0x9221C4u), 0x0055E66E);  // 0055E668 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0055E66E mov ecx, [0x00921E04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0055E674 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 0055E67A push eax
    Push(c, c.ecx);  // 0055E67B push ecx
    CallAt(c, R32(0x922530u), 0x0055E682);  // 0055E67C call [0x00922530]
    c.esp = c.esp + 0x1Cu;  // 0055E682 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 0055E685 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0055E689 mov bl, al
    W32(c.esp + 0x70u, c.edi);  // 0055E68B mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E694);  // 0055E68F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0055E70C;  // 0055E696 jz 0x0055E70C
    c.eax = R32(0x921E04u);  // 0055E698 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055E69F jz 0x0055E6A6
        c.eax = c.eax + 0x4u;  // 0055E6A1 add eax, 0x04
        goto loc_0055E6A8;  // 0055E6A4 jmp 0x0055E6A8
    }
    c.eax = 0u;  // 0055E6A6 xor eax, eax
loc_0055E6A8:
    c.esi = R32(c.eax);  // 0055E6A8 mov esi, [eax]
    Push(c, 0xCu);  // 0055E6AA push 0x0C
    CallAt(c, R32(0x922928u), 0x0055E6B2);  // 0055E6AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055E6B2 add esp, 0x04
    if (c.eax != 0) {  // 0055E6B7 jz 0x0055E6CB
        W32(c.eax, 0x7F5BA0u);  // 0055E6B9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5412D0u);  // 0055E6BF mov dword ptr [eax+0x04], 0x5412D0
        W32(c.eax + 0x8u, c.esi);  // 0055E6C6 mov [eax+0x08], esi
        goto loc_0055E6CD;  // 0055E6C9 jmp 0x0055E6CD
    }
    c.eax = 0u;  // 0055E6CB xor eax, eax
loc_0055E6CD:
    Push(c, 0x0u);  // 0055E6CD push 0x00
    Push(c, c.eax);  // 0055E6CF push eax
    Push(c, c.esi);  // 0055E6D0 push esi
    Push(c, 0x0u);  // 0055E6D1 push 0x00
    Push(c, 0x0u);  // 0055E6D3 push 0x00
    Push(c, 0x0u);  // 0055E6D5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E6DD);  // 0055E6D7 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0055E6DD mov edx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x910u)));  // 0055E6E3 mov al, byte ptr [edx+0x910]
    c.esp = c.esp + 0x18u;  // 0055E6E9 add esp, 0x18
    if ((c.eax & 0xFF) != 0) goto loc_0055E70C;  // 0055E6EE jnz 0x0055E70C
loc_0055E6F0:
    Push(c, 0x3F000000u);  // 0055E6F0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055E6FA);  // 0055E6F5 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055E6FA mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x910u)));  // 0055E6FF mov cl, byte ptr [eax+0x910]
    c.esp = c.esp + 0x4u;  // 0055E705 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0055E6F0;  // 0055E70A jz 0x0055E6F0
loc_0055E70C:
    c.ecx = R32(0x921E04u);  // 0055E70C mov ecx, [0x00921E04]
    W8(c.ecx + 0x921u, uint8_t(0x1u));  // 0055E712 mov byte ptr [ecx+0x921], 0x01
    c.eax = R32(0x921E04u);  // 0055E719 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055E720 jz 0x0055E727
        c.eax = c.eax + 0x4u;  // 0055E722 add eax, 0x04
        goto loc_0055E729;  // 0055E725 jmp 0x0055E729
    }
    c.eax = 0u;  // 0055E727 xor eax, eax
loc_0055E729:
    c.eax = R32(c.eax);  // 0055E729 mov eax, [eax]
    Push(c, 0x3D6AC69Du);  // 0055E72B push 0x3D6AC69D
    Push(c, c.eax);  // 0055E730 push eax
    CallAt(c, R32(0x9221A4u), 0x0055E737);  // 0055E731 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0055E737 add esp, 0x04
    c.ecx = c.esp;  // 0055E73A mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0055E73C mov [esp+0x44], esp
    Push(c, 0x83B5F4u);  // 0055E740 push 0x83B5F4
    CallAt(c, 0x0011EB50, 0x0055E74A);  // 0055E745 call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 0055E74A lea edx, [esp+0x44]
    Push(c, c.edx);  // 0055E74E push edx
    CallAt(c, 0x001AA3B0, 0x0055E754);  // 0055E74F call 0x001AA3B0
    c.eax = R32(c.eax);  // 0055E754 mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 0055E756 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x1Cu;  // 0055E75C lea edx, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.eax);  // 0055E760 mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 0055E764 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 0055E76A push edx
    Push(c, c.eax);  // 0055E76B push eax
    CallAt(c, R32(0x922618u), 0x0055E772);  // 0055E76C call [0x00922618]
    c.esp = c.esp + 0xCu;  // 0055E772 add esp, 0x0C
    c.ecx = c.esp;  // 0055E775 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0055E777 mov [esp+0x44], esp
    Push(c, 0x832FE4u);  // 0055E77B push 0x832FE4
    CallAt(c, 0x0011EB50, 0x0055E785);  // 0055E780 call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x0055E78A);  // 0055E785 call 0x001A7B70
    c.ecx = c.esp;  // 0055E78A mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0055E78C mov [esp+0x44], esp
    Push(c, 0x804DBCu);  // 0055E790 push 0x804DBC
    CallAt(c, 0x0011EB50, 0x0055E79A);  // 0055E795 call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x0055E79F);  // 0055E79A call 0x001A7D10
    c.esp = c.esp + 0x4u;  // 0055E79F add esp, 0x04
    Push(c, 0x804D78u);  // 0055E7A2 push 0x804D78
    c.ecx = c.esp + 0x20u;  // 0055E7A7 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E7B0);  // 0055E7AB call 0x0011EB50
    Push(c, 0x0u);  // 0055E7B0 push 0x00
    Push(c, 0x0u);  // 0055E7B2 push 0x00
    Push(c, 0x0u);  // 0055E7B4 push 0x00
    c.eax = c.esp + 0x28u;  // 0055E7B6 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055E7BA push 0xD786B4C
    Push(c, c.eax);  // 0055E7BF push eax
    W32(c.esp + 0x84u, 0x26u);  // 0055E7C0 mov dword ptr [esp+0x84], 0x26
    CallAt(c, R32(0x9221C4u), 0x0055E7D1);  // 0055E7CB call [0x009221C4]
    Push(c, 0xCu);  // 0055E7D1 push 0x0C
    c.esi = c.eax;  // 0055E7D3 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0055E7DB);  // 0055E7D5 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055E7DB add esp, 0x18
    if (c.eax != 0) {  // 0055E7E0 jz 0x0055E7F4
        W32(c.eax, 0x7F5BA0u);  // 0055E7E2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534E90u);  // 0055E7E8 mov dword ptr [eax+0x04], 0x534E90
        W32(c.eax + 0x8u, c.esi);  // 0055E7EF mov [eax+0x08], esi
        goto loc_0055E7F6;  // 0055E7F2 jmp 0x0055E7F6
    }
    c.eax = 0u;  // 0055E7F4 xor eax, eax
loc_0055E7F6:
    Push(c, 0x0u);  // 0055E7F6 push 0x00
    Push(c, c.eax);  // 0055E7F8 push eax
    Push(c, c.esi);  // 0055E7F9 push esi
    Push(c, 0x0u);  // 0055E7FA push 0x00
    Push(c, 0x0u);  // 0055E7FC push 0x00
    Push(c, 0x0u);  // 0055E7FE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E806);  // 0055E800 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055E806 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0055E809 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E80D mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E816);  // 0055E811 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055E816 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055E81D jz 0x0055E824
        c.eax = c.eax + 0x4u;  // 0055E81F add eax, 0x04
        goto loc_0055E826;  // 0055E822 jmp 0x0055E826
    }
    c.eax = 0u;  // 0055E824 xor eax, eax
loc_0055E826:
    c.esi = R32(c.eax);  // 0055E826 mov esi, [eax]
    Push(c, 0xCu);  // 0055E828 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055E830);  // 0055E82A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055E830 add esp, 0x04
    if (c.eax != 0) {  // 0055E835 jz 0x0055E849
        W32(c.eax, 0x7F5BA0u);  // 0055E837 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5413B0u);  // 0055E83D mov dword ptr [eax+0x04], 0x5413B0
        W32(c.eax + 0x8u, c.esi);  // 0055E844 mov [eax+0x08], esi
        goto loc_0055E84B;  // 0055E847 jmp 0x0055E84B
    }
    c.eax = 0u;  // 0055E849 xor eax, eax
loc_0055E84B:
    Push(c, 0x0u);  // 0055E84B push 0x00
    Push(c, c.eax);  // 0055E84D push eax
    Push(c, c.esi);  // 0055E84E push esi
    Push(c, 0x0u);  // 0055E84F push 0x00
    Push(c, 0x0u);  // 0055E851 push 0x00
    Push(c, 0x0u);  // 0055E853 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055E85B);  // 0055E855 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055E85B add esp, 0x18
    Push(c, 0x804D78u);  // 0055E85E push 0x804D78
    c.ecx = c.esp + 0x20u;  // 0055E863 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E86C);  // 0055E867 call 0x0011EB50
    Push(c, c.ecx);  // 0055E86C push ecx
    W32(c.esp + 0x44u, c.esp);  // 0055E86D mov [esp+0x44], esp
    c.esi = c.esp;  // 0055E871 mov esi, esp
    Push(c, 0x0u);  // 0055E873 push 0x00
    Push(c, 0x0u);  // 0055E875 push 0x00
    Push(c, 0x0u);  // 0055E877 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 0055E879 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055E87D push 0xD786B4C
    Push(c, c.ecx);  // 0055E882 push ecx
    W32(c.esp + 0x88u, 0x27u);  // 0055E883 mov dword ptr [esp+0x88], 0x27
    CallAt(c, R32(0x9221C4u), 0x0055E894);  // 0055E88E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055E894 add esp, 0x14
    W32(c.esi, c.eax);  // 0055E897 mov [esi], eax
    CallAt(c, 0x00546A00, 0x0055E89E);  // 0055E899 call 0x00546A00
    c.esp = c.esp + 0x4u;  // 0055E89E add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055E8A1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E8A5 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E8AE);  // 0055E8A9 call 0x0011D640
    Push(c, 0x804D78u);  // 0055E8AE push 0x804D78
    c.ecx = c.esp + 0x20u;  // 0055E8B3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055E8BC);  // 0055E8B7 call 0x0011EB50
    Push(c, 0x0u);  // 0055E8BC push 0x00
    Push(c, 0x0u);  // 0055E8BE push 0x00
    Push(c, 0x0u);  // 0055E8C0 push 0x00
    c.edx = c.esp + 0x28u;  // 0055E8C2 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055E8C6 push 0xD786B4C
    Push(c, c.edx);  // 0055E8CB push edx
    W32(c.esp + 0x84u, 0x28u);  // 0055E8CC mov dword ptr [esp+0x84], 0x28
    CallAt(c, R32(0x9221C4u), 0x0055E8DD);  // 0055E8D7 call [0x009221C4]
    Push(c, c.eax);  // 0055E8DD push eax
    CallAt(c, R32(0x922540u), 0x0055E8E4);  // 0055E8DE call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0055E8E4 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0055E8E7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055E8EB mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055E8F4);  // 0055E8EF call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055E8F4 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055E8FB jz 0x0055E902
        c.eax = c.eax + 0x4u;  // 0055E8FD add eax, 0x04
        goto loc_0055E904;  // 0055E900 jmp 0x0055E904
    }
    c.eax = 0u;  // 0055E902 xor eax, eax
loc_0055E904:
    c.eax = R32(c.eax);  // 0055E904 mov eax, [eax]
    Push(c, 0x4CCCA06Eu);  // 0055E906 push 0x4CCCA06E
    Push(c, c.eax);  // 0055E90B push eax
    CallAt(c, R32(0x9221A4u), 0x0055E912);  // 0055E90C call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055E912 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x872u)));  // 0055E917 mov cl, byte ptr [eax+0x872]
    c.esp = c.esp + 0x8u;  // 0055E91D add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0055E940;  // 0055E922 jnz 0x0055E940
loc_0055E924:
    Push(c, 0x3E99999Au);  // 0055E924 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0055E92E);  // 0055E929 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055E92E mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x872u)));  // 0055E933 mov cl, byte ptr [eax+0x872]
    c.esp = c.esp + 0x4u;  // 0055E939 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0055E924;  // 0055E93E jz 0x0055E924
loc_0055E940:
    c.eax = R32(c.eax + 0x4u);  // 0055E940 mov eax, [eax+0x04]
    Push(c, 0x5B5BA628u);  // 0055E943 push 0x5B5BA628
    Push(c, c.eax);  // 0055E948 push eax
    CallAt(c, R32(0x9221A4u), 0x0055E94F);  // 0055E949 call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 0055E94F mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055E955 add esp, 0x08
    if (c.ecx != 0) {  // 0055E95A jz 0x0055E961
        c.ecx = c.ecx + 0x4u;  // 0055E95C add ecx, 0x04
        goto loc_0055E963;  // 0055E95F jmp 0x0055E963
    }
    c.ecx = 0u;  // 0055E961 xor ecx, ecx
loc_0055E963:
    LoadSS(c, 0, R32(0x83EB24u));  // 0055E963 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 0055E96B push ecx
    c.eax = c.esp;  // 0055E96C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0055E96E movss [eax], xmm0
    W32(c.esp + 0x44u, c.esp);  // 0055E972 mov [esp+0x44], esp
    Push(c, c.ecx);  // 0055E976 push ecx
    c.eax = c.esp;  // 0055E977 mov eax, esp
    W32(c.eax, 0x4u);  // 0055E979 mov dword ptr [eax], 0x04
    c.eax = R32(0x921E04u);  // 0055E97F mov eax, [0x00921E04]
    c.edx = R32(c.eax + 0x8C0u);  // 0055E984 mov edx, [eax+0x8C0]
    W32(c.esp + 0x48u, c.esp);  // 0055E98A mov [esp+0x48], esp
    Push(c, c.edx);  // 0055E98E push edx
    Push(c, c.ecx);  // 0055E98F push ecx
    c.ecx = R32(c.ecx);  // 0055E990 mov ecx, [ecx]
    c.eax = c.esp;  // 0055E992 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0055E994 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0055E998 mov [eax], ecx
    CallAt(c, 0x0053C8F0, 0x0055E99F);  // 0055E99A call 0x0053C8F0
    c.esp = c.esp + 0x10u;  // 0055E99F add esp, 0x10
    Push(c, 0x82DDA8u);  // 0055E9A2 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0055E9A7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055E9B0);  // 0055E9AB call 0x0011EB50
    Push(c, 0x804D58u);  // 0055E9B0 push 0x804D58
    c.ecx = c.esp + 0x20u;  // 0055E9B5 lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, 0x29u);  // 0055E9B9 mov dword ptr [esp+0x74], 0x29
    CallAt(c, 0x0011EB50, 0x0055E9C6);  // 0055E9C1 call 0x0011EB50
    Push(c, 0x0u);  // 0055E9C6 push 0x00
    Push(c, 0x0u);  // 0055E9C8 push 0x00
    c.edx = c.esp + 0x20u;  // 0055E9CA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0055E9CE push edx
    c.eax = c.esp + 0x28u;  // 0055E9CF lea eax, [esp+0x28]
    Push(c, c.eax);  // 0055E9D3 push eax
    W8(c.esp + 0x80u, uint8_t(0x2Au));  // 0055E9D4 mov byte ptr [esp+0x80], 0x2A
    CallAt(c, R32(0x9221CCu), 0x0055E9E2);  // 0055E9DC call [0x009221CC]
    c.ebx = c.eax;  // 0055E9E2 mov ebx, eax
    c.esp = c.esp + 0x10u;  // 0055E9E4 add esp, 0x10
    if (c.ebx == c.edi) {  // 0055E9E9 jnz 0x0055E9ED
        c.ebx = 0u;  // 0055E9EB xor ebx, ebx
    }
    c.ecx = c.esp + 0x1Cu;  // 0055E9ED lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x29u));  // 0055E9F1 mov byte ptr [esp+0x70], 0x29
    CallAt(c, 0x0011D640, 0x0055E9FB);  // 0055E9F6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0055E9FB lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.edi);  // 0055E9FF mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055EA08);  // 0055EA03 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055EA08 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0055EA0D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055EA16);  // 0055EA11 call 0x0011EB50
    Push(c, 0x804448u);  // 0055EA16 push 0x804448
    c.ecx = c.esp + 0x20u;  // 0055EA1B lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, 0x2Bu);  // 0055EA1F mov dword ptr [esp+0x74], 0x2B
    CallAt(c, 0x0011EB50, 0x0055EA2C);  // 0055EA27 call 0x0011EB50
    Push(c, 0x0u);  // 0055EA2C push 0x00
    Push(c, 0x0u);  // 0055EA2E push 0x00
    c.ecx = c.esp + 0x20u;  // 0055EA30 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0055EA34 push ecx
    c.edx = c.esp + 0x28u;  // 0055EA35 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0055EA39 push edx
    W8(c.esp + 0x80u, uint8_t(0x2Cu));  // 0055EA3A mov byte ptr [esp+0x80], 0x2C
    CallAt(c, R32(0x9221CCu), 0x0055EA48);  // 0055EA42 call [0x009221CC]
    c.ebp = c.eax;  // 0055EA48 mov ebp, eax
    c.esp = c.esp + 0x10u;  // 0055EA4A add esp, 0x10
    if (c.ebp == c.edi) {  // 0055EA4F jnz 0x0055EA53
        c.ebp = 0u;  // 0055EA51 xor ebp, ebp
    }
    c.ecx = c.esp + 0x1Cu;  // 0055EA53 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x2Bu));  // 0055EA57 mov byte ptr [esp+0x70], 0x2B
    CallAt(c, 0x0011D640, 0x0055EA61);  // 0055EA5C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0055EA61 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.edi);  // 0055EA65 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055EA6E);  // 0055EA69 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055EA6E mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 0055EA73 mov ecx, [eax+0x890]
    Push(c, 0x47C35000u);  // 0055EA79 push 0x47C35000
    Push(c, c.ecx);  // 0055EA7E push ecx
    CallAt(c, R32(0x922D0Cu), 0x0055EA85);  // 0055EA7F call [0x00922D0C]
    c.edx = R32(0x921E04u);  // 0055EA85 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055EA8B mov eax, [edx+0x934]
    Push(c, 0x47C35000u);  // 0055EA91 push 0x47C35000
    Push(c, c.eax);  // 0055EA96 push eax
    CallAt(c, R32(0x922D0Cu), 0x0055EA9D);  // 0055EA97 call [0x00922D0C]
    c.ecx = R32(0x921E04u);  // 0055EA9D mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x890u);  // 0055EAA3 mov eax, [ecx+0x890]
    Push(c, 0xC1165808u);  // 0055EAA9 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055EAAE push 0xC1165808
    Push(c, 0xC1165808u);  // 0055EAB3 push 0xC1165808
    Push(c, c.eax);  // 0055EAB8 push eax
    CallAt(c, R32(0x922710u), 0x0055EABF);  // 0055EAB9 call [0x00922710]
    c.edx = R32(0x921E04u);  // 0055EABF mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055EAC5 mov eax, [edx+0x934]
    Push(c, 0xC1165808u);  // 0055EACB push 0xC1165808
    Push(c, 0xC1165808u);  // 0055EAD0 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055EAD5 push 0xC1165808
    Push(c, c.eax);  // 0055EADA push eax
    CallAt(c, R32(0x922710u), 0x0055EAE1);  // 0055EADB call [0x00922710]
    c.eax = R32(0x921E04u);  // 0055EAE1 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x934u);  // 0055EAE6 mov esi, [eax+0x934]
    Push(c, 0x14u);  // 0055EAEC push 0x14
    CallAt(c, R32(0x922928u), 0x0055EAF4);  // 0055EAEE call [0x00922928]
    c.esp = c.esp + 0x34u;  // 0055EAF4 add esp, 0x34
    if (c.eax != 0) {  // 0055EAF9 jz 0x0055EB17
        W32(c.eax, 0x8023BCu);  // 0055EAFB mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055EB01 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.esi);  // 0055EB08 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0055EB0B mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, 0x1000u);  // 0055EB0E mov dword ptr [eax+0x10], 0x1000
        goto loc_0055EB19;  // 0055EB15 jmp 0x0055EB19
    }
    c.eax = 0u;  // 0055EB17 xor eax, eax
loc_0055EB19:
    Push(c, 0x0u);  // 0055EB19 push 0x00
    Push(c, c.eax);  // 0055EB1B push eax
    Push(c, c.esi);  // 0055EB1C push esi
    Push(c, 0x0u);  // 0055EB1D push 0x00
    Push(c, 0x0u);  // 0055EB1F push 0x00
    Push(c, 0x0u);  // 0055EB21 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055EB29);  // 0055EB23 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0055EB29 add esp, 0x14
    c.eax = c.esp;  // 0055EB2C mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0055EB2E mov [esp+0x44], esp
    W32(c.eax, 0x1000u);  // 0055EB32 mov dword ptr [eax], 0x1000
    Push(c, c.ebx);  // 0055EB38 push ebx
    Push(c, c.ecx);  // 0055EB39 push ecx
    c.ecx = R32(0x921E04u);  // 0055EB3A mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 0055EB40 mov edx, [ecx+0x890]
    c.eax = c.esp;  // 0055EB46 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0055EB48 mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 0055EB4C mov [eax], edx
    CallAt(c, 0x00531B70, 0x0055EB53);  // 0055EB4E call 0x00531B70
    c.eax = R32(0x921E04u);  // 0055EB53 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 0055EB58 mov eax, [eax+0x890]
    Push(c, 0x70B89A4u);  // 0055EB5E push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0055EB63 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0055EB68 push 0x70B89A4
    Push(c, c.eax);  // 0055EB6D push eax
    CallAt(c, R32(0x922710u), 0x0055EB74);  // 0055EB6E call [0x00922710]
    c.esp = c.esp + 0x1Cu;  // 0055EB74 add esp, 0x1C
    Push(c, 0x80273Cu);  // 0055EB77 push 0x80273C
    c.ecx = c.esp + 0x20u;  // 0055EB7C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055EB85);  // 0055EB80 call 0x0011EB50
    Push(c, 0x0u);  // 0055EB85 push 0x00
    Push(c, 0x0u);  // 0055EB87 push 0x00
    Push(c, 0x0u);  // 0055EB89 push 0x00
    c.ecx = c.esp + 0x28u;  // 0055EB8B lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055EB8F push 0xD786B4C
    Push(c, c.ecx);  // 0055EB94 push ecx
    W32(c.esp + 0x84u, 0x2Du);  // 0055EB95 mov dword ptr [esp+0x84], 0x2D
    CallAt(c, R32(0x9221C4u), 0x0055EBA6);  // 0055EBA0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055EBA6 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055EBA9 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0055EBAD mov esi, eax
    W32(c.esp + 0x70u, c.edi);  // 0055EBAF mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055EBB8);  // 0055EBB3 call 0x0011D640
    Push(c, 0x80272Cu);  // 0055EBB8 push 0x80272C
    c.ecx = c.esp + 0x20u;  // 0055EBBD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055EBC6);  // 0055EBC1 call 0x0011EB50
    Push(c, 0x0u);  // 0055EBC6 push 0x00
    Push(c, 0x1u);  // 0055EBC8 push 0x01
    Push(c, 0x25635B90u);  // 0055EBCA push 0x25635B90
    c.edx = c.esp + 0x28u;  // 0055EBCF lea edx, [esp+0x28]
    Push(c, c.edx);  // 0055EBD3 push edx
    Push(c, c.esi);  // 0055EBD4 push esi
    W32(c.esp + 0x84u, 0x2Eu);  // 0055EBD5 mov dword ptr [esp+0x84], 0x2E
    CallAt(c, R32(0x9221E4u), 0x0055EBE6);  // 0055EBE0 call [0x009221E4]
    c.ecx = R32(0x921E04u);  // 0055EBE6 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8F8u, c.eax);  // 0055EBEC mov [ecx+0x8F8], eax
    c.esp = c.esp + 0x14u;  // 0055EBF2 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055EBF5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055EBF9 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055EC02);  // 0055EBFD call 0x0011D640
    c.eax = 0x25635B90u;  // 0055EC02 mov eax, 0x25635B90
    Push(c, c.eax);  // 0055EC07 push eax
    Push(c, c.ecx);  // 0055EC08 push ecx
    c.eax = c.esp;  // 0055EC09 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0055EC0B mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0055EC0F mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055EC16);  // 0055EC11 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0055EC16 add esp, 0x08
    Push(c, 0x80048Cu);  // 0055EC19 push 0x80048C
    c.ecx = c.esp + 0x20u;  // 0055EC1E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055EC27);  // 0055EC22 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 0055EC27 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055EC2D mov eax, [edx+0x890]
    Push(c, 0x0u);  // 0055EC33 push 0x00
    Push(c, 0x1u);  // 0055EC35 push 0x01
    W32(c.esp + 0x78u, 0x2Fu);  // 0055EC37 mov dword ptr [esp+0x78], 0x2F
    Push(c, 0x25635B90u);  // 0055EC3F push 0x25635B90
    c.ecx = c.esp + 0x28u;  // 0055EC44 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0055EC48 push ecx
    Push(c, c.eax);  // 0055EC49 push eax
    CallAt(c, R32(0x9221E4u), 0x0055EC50);  // 0055EC4A call [0x009221E4]
    c.edx = R32(0x921E04u);  // 0055EC50 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055EC56 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055EC59 lea ecx, [esp+0x1C]
    W32(c.edx + 0x964u, c.eax);  // 0055EC5D mov [edx+0x964], eax
    W32(c.esp + 0x70u, c.edi);  // 0055EC63 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055EC6C);  // 0055EC67 call 0x0011D640
    c.eax = 0x25635B90u;  // 0055EC6C mov eax, 0x25635B90
    Push(c, c.eax);  // 0055EC71 push eax
    Push(c, c.ecx);  // 0055EC72 push ecx
    c.ecx = R32(0x921E04u);  // 0055EC73 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 0055EC79 mov edx, [ecx+0x890]
    c.eax = c.esp;  // 0055EC7F mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0055EC81 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 0055EC85 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0055EC8C);  // 0055EC87 call 0x0011E570
    Push(c, 0x3F800000u);  // 0055EC8C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0055EC96);  // 0055EC91 call 0x0011E4F0
    c.eax = c.esp + 0x5Cu;  // 0055EC96 lea eax, [esp+0x5C]
    Push(c, c.ebp);  // 0055EC9A push ebp
    Push(c, c.eax);  // 0055EC9B push eax
    CallAt(c, R32(0x922AB8u), 0x0055ECA2);  // 0055EC9C call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055ECA2 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0055ECA4 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055ECA8 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055ECAB mov ecx, [0x00921E04]
    W32(c.esp + 0x4Cu, c.edx);  // 0055ECB1 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0055ECB5 mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 0055ECB8 mov [esp+0x50], eax
    c.edx = R32(c.ecx + 0x934u);  // 0055ECBC mov edx, [ecx+0x934]
    Push(c, c.edx);  // 0055ECC2 push edx
    c.eax = c.esp + 0x5Cu;  // 0055ECC3 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0055ECC7 push eax
    CallAt(c, R32(0x922B20u), 0x0055ECCE);  // 0055ECC8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055ECCE mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0055ECD0 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055ECD4 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0055ECD7 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0055ECDB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 0055ECDE lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0055ECE2 push ecx
    c.edx = c.esp + 0x40u;  // 0055ECE3 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0055ECE7 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0055ECE8 mov [esp+0x4C], eax
    CallAt(c, R32(0x92226Cu), 0x0055ECF2);  // 0055ECEC call [0x0092226C]
    x87_push(c, double(F(0x83ED4Cu)));  // 0055ECF2 fld [0x0083ED4C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0055ECF8 fxch st1
    c.esp = c.esp + 0x24u;  // 0055ECFA add esp, 0x24
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0055ECFD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0055ECFF fstp st0
    if (da > db) {  // 0055ED01 jbe 0x0055ED3F
        c.eax = c.esp + 0x50u;  // 0055ED03 lea eax, [esp+0x50]
        Push(c, c.ebp);  // 0055ED07 push ebp
        Push(c, c.eax);  // 0055ED08 push eax
        CallAt(c, R32(0x922AB8u), 0x0055ED0F);  // 0055ED09 call [0x00922AB8]
        c.edx = R32(c.eax);  // 0055ED0F mov edx, [eax]
        Push(c, c.ecx);  // 0055ED11 push ecx
        c.ecx = c.esp;  // 0055ED12 mov ecx, esp
        W32(c.ecx, c.edx);  // 0055ED14 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0055ED16 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0055ED19 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 0055ED1C mov [ecx+0x04], edx
        Push(c, c.ecx);  // 0055ED1F push ecx
        W32(c.ecx + 0x8u, c.eax);  // 0055ED20 mov [ecx+0x08], eax
        c.ecx = R32(0x921E04u);  // 0055ED23 mov ecx, [0x00921E04]
        c.edx = R32(c.ecx + 0x934u);  // 0055ED29 mov edx, [ecx+0x934]
        c.eax = c.esp;  // 0055ED2F mov eax, esp
        W32(c.esp + 0x50u, c.esp);  // 0055ED31 mov [esp+0x50], esp
        W32(c.eax, c.edx);  // 0055ED35 mov [eax], edx
        CallAt(c, 0x00531AA0, 0x0055ED3C);  // 0055ED37 call 0x00531AA0
        c.esp = c.esp + 0x10u;  // 0055ED3C add esp, 0x10
    }
    Push(c, 0x3FC00000u);  // 0055ED3F push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0055ED49);  // 0055ED44 call 0x0011E4F0
    c.esi = R32(0x921E04u);  // 0055ED49 mov esi, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055ED4F add esp, 0x04
    if (c.esi != 0) {  // 0055ED54 jz 0x0055ED5B
        c.esi = c.esi + 0x4u;  // 0055ED56 add esi, 0x04
        goto loc_0055ED5D;  // 0055ED59 jmp 0x0055ED5D
    }
    c.esi = 0u;  // 0055ED5B xor esi, esi
loc_0055ED5D:
    Push(c, 0x804D40u);  // 0055ED5D push 0x804D40
    c.ecx = c.esp + 0x34u;  // 0055ED62 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0055ED6B);  // 0055ED66 call 0x0011EB50
    c.edx = R32(c.esi);  // 0055ED6B mov edx, [esi]
    c.ecx = 0x30u;  // 0055ED6D mov ecx, 0x30
    W32(c.esp + 0x70u, c.ecx);  // 0055ED72 mov [esp+0x70], ecx
    W32(c.esp + 0x34u, c.ecx);  // 0055ED76 mov [esp+0x34], ecx
    c.ecx = c.esp + 0x34u;  // 0055ED7A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0055ED7E push ecx
    Push(c, c.eax);  // 0055ED7F push eax
    Push(c, c.ecx);  // 0055ED80 push ecx
    c.eax = c.esp;  // 0055ED81 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0055ED83 mov [esp+0x4C], esp
    Push(c, 0x5335F0u);  // 0055ED87 push 0x5335F0
    Push(c, 0x0u);  // 0055ED8C push 0x00
    Push(c, 0x0u);  // 0055ED8E push 0x00
    Push(c, 0x0u);  // 0055ED90 push 0x00
    Push(c, 0x0u);  // 0055ED92 push 0x00
    W32(c.eax, c.edx);  // 0055ED94 mov [eax], edx
    CallAt(c, 0x004B0950, 0x0055ED9B);  // 0055ED96 call 0x004B0950
    c.esp = c.esp + 0x20u;  // 0055ED9B add esp, 0x20
    c.ecx = c.esp + 0x30u;  // 0055ED9E lea ecx, [esp+0x30]
    W32(c.esp + 0x70u, c.edi);  // 0055EDA2 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055EDAB);  // 0055EDA6 call 0x0011D640
    Push(c, 0x804D30u);  // 0055EDAB push 0x804D30
    c.ecx = c.esp + 0x20u;  // 0055EDB0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055EDB9);  // 0055EDB4 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 0055EDB9 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 0055EDBF push ecx
    c.eax = c.esp + 0x20u;  // 0055EDC0 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0055EDC4 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0055EDC6 mov [esp+0x44], esp
    Push(c, c.eax);  // 0055EDCA push eax
    W32(c.esp + 0x78u, 0x31u);  // 0055EDCB mov dword ptr [esp+0x78], 0x31
    c.esi = c.esi + 0x890u;  // 0055EDD3 add esi, 0x890
    CallAt(c, 0x0011D5E0, 0x0055EDDE);  // 0055EDD9 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 0055EDDE mov ecx, [esi]
    Push(c, c.ecx);  // 0055EDE0 push ecx
    CallAt(c, R32(0x922C44u), 0x0055EDE7);  // 0055EDE1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0055EDE7 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0055EDEA lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055EDEE mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055EDF7);  // 0055EDF2 call 0x0011D640
    Push(c, 0x804D20u);  // 0055EDF7 push 0x804D20
    c.ecx = c.esp + 0x20u;  // 0055EDFC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055EE05);  // 0055EE00 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 0055EE05 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 0055EE0B push ecx
    c.edx = c.esp + 0x20u;  // 0055EE0C lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0055EE10 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0055EE12 mov [esp+0x44], esp
    Push(c, c.edx);  // 0055EE16 push edx
    W32(c.esp + 0x78u, 0x32u);  // 0055EE17 mov dword ptr [esp+0x78], 0x32
    c.esi = c.esi + 0x934u;  // 0055EE1F add esi, 0x934
    CallAt(c, 0x0011D5E0, 0x0055EE2A);  // 0055EE25 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0055EE2A mov eax, [esi]
    Push(c, c.eax);  // 0055EE2C push eax
    CallAt(c, R32(0x922C44u), 0x0055EE33);  // 0055EE2D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0055EE33 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0055EE36 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0055EE3A mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055EE43);  // 0055EE3E call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055EE43 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055EE4A jz 0x0055EE51
        c.ecx = c.eax + 0x4u;  // 0055EE4C lea ecx, [eax+0x04]
        goto loc_0055EE53;  // 0055EE4F jmp 0x0055EE53
    }
    c.ecx = 0u;  // 0055EE51 xor ecx, ecx
loc_0055EE53:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0055EE53 movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.ecx);  // 0055EE5B mov esi, [ecx]
    Push(c, 0x18u);  // 0055EE5D push 0x18
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0055EE5F movss [esp+0x38], xmm0
    c.ebp = c.eax + 0x8C0u;  // 0055EE65 lea ebp, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055EE71);  // 0055EE6B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055EE71 add esp, 0x04
    if (c.eax != 0) {  // 0055EE76 jz 0x0055EE9E
        c.edx = R32(c.esp + 0x34u);  // 0055EE78 mov edx, [esp+0x34]
        W32(c.eax, 0x8023D4u);  // 0055EE7C mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055EE82 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055EE89 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 0055EE8C mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 0055EE8F mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x5u);  // 0055EE92 mov dword ptr [eax+0x10], 0x05
        W32(c.eax + 0x14u, c.edx);  // 0055EE99 mov [eax+0x14], edx
        goto loc_0055EEA0;  // 0055EE9C jmp 0x0055EEA0
    }
    c.eax = 0u;  // 0055EE9E xor eax, eax
loc_0055EEA0:
    Push(c, 0x0u);  // 0055EEA0 push 0x00
    Push(c, c.eax);  // 0055EEA2 push eax
    Push(c, c.esi);  // 0055EEA3 push esi
    Push(c, 0x0u);  // 0055EEA4 push 0x00
    Push(c, 0x0u);  // 0055EEA6 push 0x00
    Push(c, 0x0u);  // 0055EEA8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055EEB0);  // 0055EEAA call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055EEB0 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8F8u);  // 0055EEB5 mov eax, [eax+0x8F8]
    Push(c, c.eax);  // 0055EEBB push eax
    CallAt(c, R32(0x9221ECu), 0x0055EEC2);  // 0055EEBC call [0x009221EC]
    Push(c, 0x3DCCCCCDu);  // 0055EEC2 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0055EECC);  // 0055EEC7 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0055EECC mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x964u);  // 0055EED2 mov eax, [ecx+0x964]
    Push(c, c.eax);  // 0055EED8 push eax
    CallAt(c, R32(0x9221ECu), 0x0055EEDF);  // 0055EED9 call [0x009221EC]
    c.eax = R32(0x921E04u);  // 0055EEDF mov eax, [0x00921E04]
    c.esp = c.esp + 0x24u;  // 0055EEE4 add esp, 0x24
    if (c.eax != 0) {  // 0055EEE9 jz 0x0055EEF0
        c.eax = c.eax + 0x4u;  // 0055EEEB add eax, 0x04
        goto loc_0055EEF2;  // 0055EEEE jmp 0x0055EEF2
    }
    c.eax = 0u;  // 0055EEF0 xor eax, eax
loc_0055EEF2:
    c.esi = R32(c.eax);  // 0055EEF2 mov esi, [eax]
    Push(c, 0xCu);  // 0055EEF4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055EEFC);  // 0055EEF6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055EEFC add esp, 0x04
    if (c.eax != 0) {  // 0055EF01 jz 0x0055EF15
        W32(c.eax, 0x7F5BA0u);  // 0055EF03 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x552AD0u);  // 0055EF09 mov dword ptr [eax+0x04], 0x552AD0
        W32(c.eax + 0x8u, c.esi);  // 0055EF10 mov [eax+0x08], esi
        goto loc_0055EF17;  // 0055EF13 jmp 0x0055EF17
    }
    c.eax = 0u;  // 0055EF15 xor eax, eax
loc_0055EF17:
    Push(c, 0x0u);  // 0055EF17 push 0x00
    Push(c, c.eax);  // 0055EF19 push eax
    Push(c, c.esi);  // 0055EF1A push esi
    Push(c, 0x0u);  // 0055EF1B push 0x00
    Push(c, 0x0u);  // 0055EF1D push 0x00
    Push(c, 0x0u);  // 0055EF1F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055EF27);  // 0055EF21 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0055EF27 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055EF2D add esp, 0x18
    c.edx = c.esp + 0x30u;  // 0055EF30 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0055EF34 push edx
    c.ecx = c.ecx + 0x890u;  // 0055EF35 add ecx, 0x890
    CallAt(c, 0x0011A170, 0x0055EF40);  // 0055EF3B call 0x0011A170
    c.esi = c.eax;  // 0055EF40 mov esi, eax
    c.eax = c.esp + 0x40u;  // 0055EF42 lea eax, [esp+0x40]
    Push(c, 0x804D18u);  // 0055EF46 push 0x804D18
    Push(c, c.eax);  // 0055EF4B push eax
    W32(c.esp + 0x78u, 0x33u);  // 0055EF4C mov dword ptr [esp+0x78], 0x33
    CallAt(c, 0x0011D890, 0x0055EF59);  // 0055EF54 call 0x0011D890
    c.ecx = c.esp + 0x34u;  // 0055EF59 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 0055EF5D push esi
    Push(c, c.ecx);  // 0055EF5E push ecx
    c.ebp = c.eax;  // 0055EF5F mov ebp, eax
    CallAt(c, 0x0011D8B0, 0x0055EF66);  // 0055EF61 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 0055EF66 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055EF6C add esp, 0x10
    Push(c, c.eax);  // 0055EF6F push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055EF70 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0055EF7B);  // 0055EF76 call 0x004641E0
    c.esi = c.eax;  // 0055EF7B mov esi, eax
    Push(c, c.ebp);  // 0055EF7D push ebp
    c.edx = c.esp + 0x38u;  // 0055EF7E lea edx, [esp+0x38]
    Push(c, c.edx);  // 0055EF82 push edx
    c.ecx = c.esi;  // 0055EF83 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0055EF8A);  // 0055EF85 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0055EF8A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x34u);  // 0055EF8D mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 0055EF93 jnz 0x0055EFB7
        c.eax = R32(c.ebp);  // 0055EF95 mov eax, [ebp]
        c.ecx = c.esp + 0x34u;  // 0055EF98 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0055EF9C push ecx
        c.edx = c.esp + 0x24u;  // 0055EF9D lea edx, [esp+0x24]
        Push(c, c.edx);  // 0055EFA1 push edx
        c.ecx = c.esi;  // 0055EFA2 mov ecx, esi
        W32(c.esp + 0x3Cu, c.eax);  // 0055EFA4 mov [esp+0x3C], eax
        W32(c.esp + 0x40u, 0x0u);  // 0055EFA8 mov dword ptr [esp+0x40], 0x00
        CallAt(c, 0x004608A0, 0x0055EFB5);  // 0055EFB0 call 0x004608A0
        c.eax = R32(c.eax);  // 0055EFB5 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 0055EFB7 mov esi, [eax+0x0C]
    c.eax = c.esp + 0x34u;  // 0055EFBA lea eax, [esp+0x34]
    Push(c, c.ebx);  // 0055EFBE push ebx
    Push(c, c.eax);  // 0055EFBF push eax
    CallAt(c, R32(0x922AC0u), 0x0055EFC6);  // 0055EFC0 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0055EFC6 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0055EFC8 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055EFCC mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0055EFCF mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0055EFD3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 0055EFD6 lea ecx, [esp+0x64]
    Push(c, c.ebx);  // 0055EFDA push ebx
    Push(c, c.ecx);  // 0055EFDB push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 0055EFDC mov [esp+0x5C], eax
    CallAt(c, R32(0x922AB8u), 0x0055EFE6);  // 0055EFE0 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0055EFE6 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 0055EFE8 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055EFEC mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 0055EFEF mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055EFF3 mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0055EFF6 mov eax, [0x00921E04]
    Push(c, c.esi);  // 0055EFFB push esi
    W32(c.esp + 0x6Cu, c.edx);  // 0055EFFC mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x890u);  // 0055F000 mov eax, [eax+0x890]
    c.ecx = c.esp + 0x58u;  // 0055F006 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0055F00A push ecx
    c.edx = c.esp + 0x68u;  // 0055F00B lea edx, [esp+0x68]
    Push(c, c.edx);  // 0055F00F push edx
    Push(c, 0xCE00786Eu);  // 0055F010 push 0xCE00786E
    Push(c, c.eax);  // 0055F015 push eax
    CallAt(c, R32(0x9224C0u), 0x0055F01C);  // 0055F016 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0055F01C add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0055F01F lea ecx, [esp+0x30]
    W32(c.esp + 0x70u, c.edi);  // 0055F023 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0055F02C);  // 0055F027 call 0x0011D640
    Push(c, c.ecx);  // 0055F02C push ecx
    c.eax = c.esp;  // 0055F02D mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0055F02F mov [esp+0x44], esp
    Push(c, c.ecx);  // 0055F033 push ecx
    c.esi = 0u;  // 0055F034 xor esi, esi
    W32(c.eax, c.esi);  // 0055F036 mov [eax], esi
    c.eax = c.esp;  // 0055F038 mov eax, esp
    W32(c.eax, c.esi);  // 0055F03A mov [eax], esi
    W32(c.esp + 0x48u, c.esp);  // 0055F03C mov [esp+0x48], esp
    c.eax = 0x199A4u;  // 0055F040 mov eax, 0x199A4
    Push(c, c.eax);  // 0055F045 push eax
    c.ecx = 0xCE00786Eu;  // 0055F046 mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 0055F04B push ecx
    Push(c, c.ecx);  // 0055F04C push ecx
    c.ecx = R32(0x921E04u);  // 0055F04D mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 0055F053 mov edx, [ecx+0x890]
    c.eax = c.esp;  // 0055F059 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0055F05B mov [esp+0x54], esp
    W32(c.eax, c.edx);  // 0055F05F mov [eax], edx
    CallAt(c, 0x0011E650, 0x0055F066);  // 0055F061 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 0055F066 add esp, 0x14
    W32(c.esp + 0x20u, c.esi);  // 0055F069 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 0055F06D mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 0055F071 mov [esp+0x28], esi
    Push(c, 0x4u);  // 0055F075 push 0x04
    c.ebx = 0x34u;  // 0055F077 mov ebx, 0x34
    Push(c, 0x1u);  // 0055F07C push 0x01
    c.ecx = c.esp + 0x28u;  // 0055F07E lea ecx, [esp+0x28]
    W32(c.esp + 0x78u, c.ebx);  // 0055F082 mov [esp+0x78], ebx
    CallAt(c, 0x00015A90, 0x0055F08B);  // 0055F086 call 0x00015A90
    c.eax = R32(0x921E04u);  // 0055F08B mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 0055F090 mov ecx, [eax+0x890]
    c.edx = R32(c.esp + 0x20u);  // 0055F096 mov edx, [esp+0x20]
    W32(c.edx, c.ecx);  // 0055F09A mov [edx], ecx
    c.eax = R32(0x921E04u);  // 0055F09C mov eax, [0x00921E04]
    if (c.eax != c.esi) {  // 0055F0A3 jz 0x0055F0AE
        c.eax = c.eax + 0x4u;  // 0055F0A5 add eax, 0x04
        W32(c.esp + 0x1Cu, c.eax);  // 0055F0A8 mov [esp+0x1C], eax
        goto loc_0055F0B2;  // 0055F0AC jmp 0x0055F0B2
    }
    W32(c.esp + 0x1Cu, c.esi);  // 0055F0AE mov [esp+0x1C], esi
loc_0055F0B2:
    Push(c, 0x804D04u);  // 0055F0B2 push 0x804D04
    c.ecx = c.esp + 0x38u;  // 0055F0B7 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0055F0C0);  // 0055F0BB call 0x0011EB50
    c.ebp = c.eax;  // 0055F0C0 mov ebp, eax
    c.eax = R32(0x921E04u);  // 0055F0C2 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 0055F0C7 mov ecx, [eax+0x890]
    c.xmm[0] = X86Xmm{};  // 0055F0CD xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 0055F0D0 movss xmm1, dword ptr [0x0083EFCC]
    Push(c, c.ecx);  // 0055F0D8 push ecx
    c.edx = c.esp + 0x60u;  // 0055F0D9 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0055F0DD push edx
    W8(c.esp + 0x78u, uint8_t(0x35u));  // 0055F0DE mov byte ptr [esp+0x78], 0x35
    W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 0055F0E3 mov byte ptr [esp+0x1B], 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0055F0E8 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0055F0EE movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0055F0F4 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922B20u), 0x0055F100);  // 0055F0FA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055F100 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0055F102 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0055F105 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0055F108 add esp, 0x08
    W32(c.esp + 0x50u, c.ecx);  // 0055F10B mov [esp+0x50], ecx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0055F10F movss xmm0, dword ptr [esp+0x50]
    Push(c, c.ebp);  // 0055F115 push ebp
    W32(c.esp + 0x58u, c.edx);  // 0055F116 mov [esp+0x58], edx
    c.ecx = c.esp + 0x17u;  // 0055F11A lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 0055F11E push ecx
    W32(c.esp + 0x60u, c.eax);  // 0055F11F mov [esp+0x60], eax
    c.edx = c.esp + 0x4Cu;  // 0055F123 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0055F127 push edx
    c.eax = c.esp + 0x5Cu;  // 0055F128 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0055F12C push eax
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0055F12D movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x804D00u));  // 0055F133 movss xmm0, dword ptr [0x00804D00]
    c.ecx = c.esp + 0x50u;  // 0055F13B lea ecx, [esp+0x50]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0055F13F movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x804430u));  // 0055F145 movss xmm0, dword ptr [0x00804430]
    Push(c, 0x804310u);  // 0055F14D push 0x804310
    Push(c, c.ecx);  // 0055F152 push ecx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0055F153 movss [esp+0x70], xmm0
    CallAt(c, 0x0011D890, 0x0055F15E);  // 0055F159 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 0055F15E add esp, 0x08
    Push(c, c.eax);  // 0055F161 push eax
    c.edx = c.esp + 0x34u;  // 0055F162 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0055F166 push edx
    Push(c, c.ecx);  // 0055F167 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 0055F168 mov ecx, [esp+0x38]
    c.edx = R32(c.ecx);  // 0055F16C mov edx, [ecx]
    c.eax = c.esp;  // 0055F16E mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0055F170 mov [esp+0x4C], esp
    Push(c, 0x53B920u);  // 0055F174 push 0x53B920
    Push(c, c.esi);  // 0055F179 push esi
    Push(c, c.esi);  // 0055F17A push esi
    Push(c, c.esi);  // 0055F17B push esi
    Push(c, c.esi);  // 0055F17C push esi
    W32(c.eax, c.edx);  // 0055F17D mov [eax], edx
    CallAt(c, 0x00565D30, 0x0055F184);  // 0055F17F call 0x00565D30
    c.esp = c.esp + 0x30u;  // 0055F184 add esp, 0x30
    c.ecx = c.esp + 0x34u;  // 0055F187 lea ecx, [esp+0x34]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0055F18B mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0055F194);  // 0055F18F call 0x0011D640
    Push(c, 0x800E5Cu);  // 0055F194 push 0x800E5C
    c.ecx = c.esp + 0x20u;  // 0055F199 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055F1A2);  // 0055F19D call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 0055F1A2 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x70u, uint8_t(0x36u));  // 0055F1A8 mov byte ptr [esp+0x70], 0x36
    if (ua != ub) {  // 0055F1AD jz 0x0055F1B4
        c.eax = c.eax + 0x6u;  // 0055F1AF add eax, 0x06
        goto loc_0055F1B6;  // 0055F1B2 jmp 0x0055F1B6
    }
    c.eax = 0u;  // 0055F1B4 xor eax, eax
loc_0055F1B6:
    Push(c, c.eax);  // 0055F1B6 push eax
    CallAt(c, R32(0x922320u), 0x0055F1BD);  // 0055F1B7 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0055F1BD add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055F1C0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0055F1C4 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0055F1CD);  // 0055F1C8 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055F1CD mov eax, [0x00921E04]
    if (c.eax != c.esi) {  // 0055F1D4 jz 0x0055F1DB
        c.eax = c.eax + 0x4u;  // 0055F1D6 add eax, 0x04
        goto loc_0055F1DD;  // 0055F1D9 jmp 0x0055F1DD
    }
    c.eax = 0u;  // 0055F1DB xor eax, eax
loc_0055F1DD:
    c.ebp = R32(c.eax);  // 0055F1DD mov ebp, [eax]
    Push(c, 0x10u);  // 0055F1DF push 0x10
    CallAt(c, R32(0x922928u), 0x0055F1E7);  // 0055F1E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055F1E7 add esp, 0x04
    if (c.eax != c.esi) {  // 0055F1EC jz 0x0055F204
        W32(c.eax, 0x7F4ADCu);  // 0055F1EE mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x55B020u);  // 0055F1F4 mov dword ptr [eax+0x04], 0x55B020
        W32(c.eax + 0x8u, c.ebp);  // 0055F1FB mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0055F1FE mov byte ptr [eax+0x0C], 0x00
        goto loc_0055F206;  // 0055F202 jmp 0x0055F206
    }
    c.eax = 0u;  // 0055F204 xor eax, eax
loc_0055F206:
    Push(c, c.esi);  // 0055F206 push esi
    Push(c, c.eax);  // 0055F207 push eax
    Push(c, c.ebp);  // 0055F208 push ebp
    Push(c, c.esi);  // 0055F209 push esi
    Push(c, c.esi);  // 0055F20A push esi
    Push(c, c.esi);  // 0055F20B push esi
    CallAt(c, R32(0x92216Cu), 0x0055F212);  // 0055F20C call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 0055F212 mov eax, [esp+0x38]
    Push(c, c.eax);  // 0055F216 push eax
    W32(c.esp + 0x8Cu, c.edi);  // 0055F217 mov [esp+0x8C], edi
    CallAt(c, 0x002F5E10, 0x0055F223);  // 0055F21E call 0x002F5E10
    c.ecx = R32(c.esp + 0x84u);  // 0055F223 mov ecx, [esp+0x84]
    c.esp = c.esp + 0x1Cu;  // 0055F22A add esp, 0x1C
    c.edi = Pop(c);  // 0055F22D pop edi
    c.esi = Pop(c);  // 0055F22E pop esi
    c.ebp = Pop(c);  // 0055F22F pop ebp
    W32(c.fs_base, c.ecx);  // 0055F230 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0055F237 pop ebx
    c.esp = c.esp + 0x64u;  // 0055F238 add esp, 0x64
    return Ret(c);  // 0055F23B ret
}

// BroLvl_kasserine_Event2 (00560500): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev02_buddies_go"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev02_phase1_buddy_cover_node00"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev02_phase1_kelly_cover_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev02_phase1_bloomfield_cover_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev02_first_flood_trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_f_f_KASSRINE ("ev02_stop_flood_trigger"), the script interface's GScr_GetEntArray ("ev02_start_trigger"), Scr_WaitTill, the script interface's GScr_ZoneClearField34 (2 times), the script interface's GScr_FindZone ("kasserine_hanomag"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, a tail jump to BroLvl_kasserine_Ev02GermanTruck, the script interface's GScr_GetEntArray ("ev01_cowardice_warning_trigger"), Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev01_cowardice_fail_trigger"), Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev02_cowardice_warning_trigger"), the script interface's GScr_GetEntArray ("ev02_cowardice_fail_trigger"), Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_SetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_SetEntVar, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev02_roof_mg"), the script interface's GScr_Turret_MakeUnusable, the script interface's GScr_GetEntArray ("ev02_drone_path0_house1"), DynArray_Resize, the script interface's GScr_GetEntArray ("ev02_drone_path1_house1"), DynArray_Resize, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("ev02_drones"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetNode ("targetname", "ev02_phase1_buddy_cover_node01"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev02_phase1_buddy_cover_node01"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill, the script interface's GScr_SpawnVehicle ("halftrack", "ev02_german_truck00", "v_hanomag_desert"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_Clear200, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_GetVehicleNode ("targetname", "ev02_german_truck_path"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_DisconnectPaths, the script interface's Scr_QueueNotify (3 times), BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill, DynArray_Resize, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev02_other_house_flood_trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_f_f_KASSRINE ("ev02_stop_flood_trigger"), the script interface's GScr_GetEntArray ("ev02_drone_path0_house2"), DynArray_Resize, the script interface's GScr_GetEntArray ("ev02_drone_path1_house2"), a tail jump to 0x56154C, DynArray_Resize, a tail jump to 0x56156C, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("ev02_drones"), the script interface's Scr_QueueNotify, Scr_Wait, a tail jump to 0x561614, the script interface's ScrIface_Alloc, a tail jump to 0x561640, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetNode ("targetname", "ev02_phase2_buddy_cover_node00"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev02_phase2_kelly_cover_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev02_phase2_bloomfield_cover_node"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, a tail jump to 0x56181E, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev02_roof_mg") (2 times), the script interface's Turret_SetFlag10, the script interface's ScrIface_Alloc, a tail jump to 0x5618DB, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x56190A, the script interface's Scr_CreateThread, BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill, a tail jump to 0x56194A, the script interface's ScrIface_Alloc, a tail jump to 0x561996, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x5619D4, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, a tail jump to 0x5619FF, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("ev02_drones"), a tail jump to 0x561A8E, the script interface's ScrIface_Alloc, a tail jump to 0x561AB6, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetNode ("targetname", "ev02_phase1_bloomfield_cover_node"), the script interface's GScr_SetGoalPosFromNode, BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill, a tail jump to 0x561B86, the script interface's Scr_QueueNotify, a tail jump to 0x561BA7, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev02_cavalry_bazooker_goto_node"), the script interface's GScr_GetNode ("targetname", "ev02_cavalry_goto_node"), the script interface's ScrIface_Alloc, a tail jump to 0x561CD2, the script interface's Scr_CreateThread, BroLvl_kasserine_WaitLoop_531C60, the script interface's Scr_QueueNotify (2 times), BroLvl_kasserine_BazookerFire_WaitLoop_552020, a tail jump to 0x561D5C, the script interface's Scr_QueueNotify, the script interface's GScr_GetAI ("axis"), a tail jump to 0x561DF6, DynArray_Resize, the script interface's ScrActor_SetRef_12a0, a tail jump to 0x561E38, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, a tail jump to 0x561E6B, DynArray_Resize, the script interface's ScrSentient_SetInt_30, a tail jump to 0x561E9D, DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_kasserine_Ev02SeekPlayer, the script interface's Actor_SetAllowedStances, a tail jump to 0x561F16, the script interface's ScrIface_Alloc, a tail jump to 0x561F62, the script interface's Scr_CreateThread, a tail jump to 0x561F81, the script interface's Scr_QueueNotify, a tail jump to 0x561FA2, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify, a tail jump to 0x561FEE, the script interface's Scr_QueueNotify, Scr_Wait, a tail jump to 0x562019, the script interface's Scr_QueueNotify, Scr_HashName ("kasserine::curiosity_killed_the_cat_mother_huffer"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn"), the script interface's GScr_GetEntVar, Scr_Wait, a tail jump to 0x562088, the script interface's ScrIface_Alloc, a tail jump to 0x5620AD, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrIface_Alloc, a tail jump to 0x5621AE, the script interface's Scr_CreateThread, the script interface's Actor_SetAllowedStances, Scr_Free (3 times) (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x6F5F7F2A, 0x639E6AD3, 0x40800000, 0x25635B90, 0xC71D5D97, 0x4FFB5781, 0x834EF0C2, 0x78B19DE2, 0x40A00000, 0x3F800000, 0x40400000, 0x5B5BA628, 0x2D105F2C, 0x8B10F44D, 0xE0B1A1C5, 0xC1165808, 0x40000000, 0x2D297AA6, 0x3F000000); sets to 1 the bytes +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x43, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x37, +0x7C, +0x7C, +0x7C, +0x43, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C, +0x43, +0x7C, +0x7C, +0x7C, +0x7C, +0x7C of an object it holds (the level object for a notify); threads of BroLvl_kasserine_Ev02Buddies, BroLvl_kasserine_Event2Dialogue, BroScr_DronePathsStartAllCall_6, BroLvl_kasserine_HanomagDudePassengers, BroLvl_kasserine_HanomagMg42, BroLvl_kasserine_GoToNodeUntilNear; in an SEH frame, its script strings released
void BroLvl_kasserine_Event2(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00560500 push 0xFFFFFFFF
    Push(c, 0x34BD29u);  // 00560502 push 0x34BD29
    c.eax = R32(c.fs_base);  // 00560507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056050D push eax
    W32(c.fs_base, c.esp);  // 0056050E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00560515 sub esp, 0x64
    Push(c, c.ebx);  // 00560518 push ebx
    Push(c, c.ebp);  // 00560519 push ebp
    c.ebp = 0u;  // 0056051A xor ebp, ebp
    Push(c, c.esi);  // 0056051C push esi
    Push(c, c.edi);  // 0056051D push edi
    W32(c.esp + 0x38u, c.ebp);  // 0056051E mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 00560522 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 00560526 mov [esp+0x40], ebp
    W32(c.esp + 0x7Cu, c.ebp);  // 0056052A mov [esp+0x7C], ebp
    W32(c.esp + 0x50u, c.ebp);  // 0056052E mov [esp+0x50], ebp
    W32(c.esp + 0x54u, c.ebp);  // 00560532 mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 00560536 mov [esp+0x58], ebp
    c.eax = R32(0x921E04u);  // 0056053A mov eax, [0x00921E04]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560541 mov byte ptr [esp+0x7C], 0x01
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00560546 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 0056054E jz 0x00560555
        c.eax = c.eax + 0x4u;  // 00560550 add eax, 0x04
        goto loc_00560557;  // 00560553 jmp 0x00560557
    }
    c.eax = 0u;  // 00560555 xor eax, eax
loc_00560557:
    c.esi = R32(c.eax);  // 00560557 mov esi, [eax]
    Push(c, 0xCu);  // 00560559 push 0x0C
    CallAt(c, R32(0x922928u), 0x00560561);  // 0056055B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00560561 add esp, 0x04
    if (c.eax != c.ebp) {  // 00560566 jz 0x0056057A
        W32(c.eax, 0x7F5BA0u);  // 00560568 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53F700u);  // 0056056E mov dword ptr [eax+0x04], 0x53F700
        W32(c.eax + 0x8u, c.esi);  // 00560575 mov [eax+0x08], esi
        goto loc_0056057C;  // 00560578 jmp 0x0056057C
    }
    c.eax = 0u;  // 0056057A xor eax, eax
loc_0056057C:
    Push(c, c.ebp);  // 0056057C push ebp
    Push(c, c.eax);  // 0056057D push eax
    Push(c, c.esi);  // 0056057E push esi
    Push(c, c.ebp);  // 0056057F push ebp
    Push(c, c.ebp);  // 00560580 push ebp
    Push(c, c.ebp);  // 00560581 push ebp
    CallAt(c, R32(0x92216Cu), 0x00560588);  // 00560582 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00560588 add esp, 0x18
    Push(c, 0x805224u);  // 0056058B push 0x805224
    c.ecx = c.esp + 0x18u;  // 00560590 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00560599);  // 00560594 call 0x0011EB50
    Push(c, c.ebp);  // 00560599 push ebp
    Push(c, c.ebp);  // 0056059A push ebp
    Push(c, c.ebp);  // 0056059B push ebp
    c.eax = c.esp + 0x20u;  // 0056059C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005605A0 push 0xD786B4C
    Push(c, c.eax);  // 005605A5 push eax
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 005605A6 mov byte ptr [esp+0x90], 0x02
    CallAt(c, R32(0x9221C4u), 0x005605B4);  // 005605AE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005605B4 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005605B7 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005605BB mov esi, eax
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005605BD mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005605C7);  // 005605C2 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 005605C7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005605CC push eax
    Push(c, c.ecx);  // 005605CD push ecx
    c.eax = c.esp;  // 005605CE mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005605D0 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005605D4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005605DB);  // 005605D6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005605DB add esp, 0x08
    Push(c, 0x82DDA8u);  // 005605DE push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005605E3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005605EC);  // 005605E7 call 0x0011EB50
    Push(c, 0x805204u);  // 005605EC push 0x805204
    c.ecx = c.esp + 0x1Cu;  // 005605F1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 005605F5 mov byte ptr [esp+0x80], 0x03
    CallAt(c, 0x0011EB50, 0x00560602);  // 005605FD call 0x0011EB50
    Push(c, c.ebp);  // 00560602 push ebp
    Push(c, c.ebp);  // 00560603 push ebp
    c.ecx = c.esp + 0x24u;  // 00560604 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00560608 push ecx
    c.edx = c.esp + 0x24u;  // 00560609 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0056060D push edx
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 0056060E mov byte ptr [esp+0x8C], 0x04
    CallAt(c, R32(0x9221CCu), 0x0056061C);  // 00560616 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0056061C add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00560622 mov [esp+0x14], eax
    if (ua == ub) {  // 00560626 jnz 0x0056062C
        W32(c.esp + 0x14u, c.ebp);  // 00560628 mov [esp+0x14], ebp
    }
    c.esi = R32(0x921E04u);  // 0056062C mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 00560632 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 00560638 add esi, 0x884
    if (c.eax <= c.ebp) {  // 00560640 jnbe 0x0056064D
        Push(c, 0x4u);  // 00560642 push 0x04
        Push(c, 0x1u);  // 00560644 push 0x01
        c.ecx = c.esi;  // 00560646 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0056064D);  // 00560648 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0056064D mov eax, [esi]
    c.eax = R32(c.eax);  // 0056064F mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 00560651 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00560655 push ecx
    Push(c, c.eax);  // 00560656 push eax
    CallAt(c, R32(0x922688u), 0x0056065D);  // 00560657 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0056065D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00560660 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00560664 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011D640, 0x0056066E);  // 00560669 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0056066E lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560672 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x0056067C);  // 00560677 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0056067C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00560681 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0056068A);  // 00560685 call 0x0011EB50
    Push(c, 0x8051E4u);  // 0056068A push 0x8051E4
    c.ecx = c.esp + 0x1Cu;  // 0056068F lea ecx, [esp+0x1C]
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 00560693 mov byte ptr [esp+0x80], 0x05
    CallAt(c, 0x0011EB50, 0x005606A0);  // 0056069B call 0x0011EB50
    Push(c, c.ebp);  // 005606A0 push ebp
    Push(c, c.ebp);  // 005606A1 push ebp
    c.edx = c.esp + 0x1Cu;  // 005606A2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005606A6 push edx
    c.eax = c.esp + 0x24u;  // 005606A7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005606AB push eax
    W8(c.esp + 0x8Cu, uint8_t(0x6u));  // 005606AC mov byte ptr [esp+0x8C], 0x06
    CallAt(c, R32(0x9221CCu), 0x005606BA);  // 005606B4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005606BA add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 005606C0 mov [esp+0x1C], eax
    if (ua == ub) {  // 005606C4 jnz 0x005606CA
        W32(c.esp + 0x1Cu, c.ebp);  // 005606C6 mov [esp+0x1C], ebp
    }
    c.ecx = R32(0x921E04u);  // 005606CA mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 005606D0 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x1Cu;  // 005606D6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005606DA push edx
    Push(c, c.eax);  // 005606DB push eax
    CallAt(c, R32(0x922688u), 0x005606E2);  // 005606DC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005606E2 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 005606E5 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 005606E9 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x0011D640, 0x005606F3);  // 005606EE call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005606F3 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005606F7 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560701);  // 005606FC call 0x0011D640
    Push(c, 0x82DDA8u);  // 00560701 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00560706 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0056070F);  // 0056070A call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 0056070F mov bl, 0x07
    Push(c, 0x802A90u);  // 00560711 push 0x802A90
    c.ecx = c.esp + 0x1Cu;  // 00560716 lea ecx, [esp+0x1C]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0056071A mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x00560726);  // 00560721 call 0x0011EB50
    Push(c, c.ebp);  // 00560726 push ebp
    Push(c, c.ebp);  // 00560727 push ebp
    c.eax = c.esp + 0x1Cu;  // 00560728 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0056072C push eax
    c.ecx = c.esp + 0x24u;  // 0056072D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00560731 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x8u));  // 00560732 mov byte ptr [esp+0x8C], 0x08
    CallAt(c, R32(0x9221CCu), 0x00560740);  // 0056073A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00560740 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00560746 mov [esp+0x1C], eax
    if (ua == ub) {  // 0056074A jnz 0x00560750
        W32(c.esp + 0x1Cu, c.ebp);  // 0056074C mov [esp+0x1C], ebp
    }
    c.edx = R32(0x921E04u);  // 00560750 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00560756 mov eax, [edx+0x860]
    c.ecx = c.esp + 0x1Cu;  // 0056075C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00560760 push ecx
    Push(c, c.eax);  // 00560761 push eax
    CallAt(c, R32(0x922688u), 0x00560768);  // 00560762 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00560768 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0056076B lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0056076F mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00560778);  // 00560773 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00560778 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0056077C mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560786);  // 00560781 call 0x0011D640
    Push(c, 0x8051C8u);  // 00560786 push 0x8051C8
    c.ecx = c.esp + 0x20u;  // 0056078B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560794);  // 0056078F call 0x0011EB50
    Push(c, c.ebp);  // 00560794 push ebp
    Push(c, c.ebp);  // 00560795 push ebp
    Push(c, c.ebp);  // 00560796 push ebp
    c.edx = c.esp + 0x28u;  // 00560797 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0056079B push 0xD786B4C
    Push(c, c.edx);  // 005607A0 push edx
    W8(c.esp + 0x90u, uint8_t(0x9u));  // 005607A1 mov byte ptr [esp+0x90], 0x09
    CallAt(c, R32(0x9221C4u), 0x005607AF);  // 005607A9 call [0x009221C4]
    c.esi = c.eax;  // 005607AF mov esi, eax
    c.esp = c.esp + 0x14u;  // 005607B1 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005607B4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.esi);  // 005607B8 mov [esp+0x14], esi
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005607BC mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005607C6);  // 005607C1 call 0x0011D640
    Push(c, 0x14u);  // 005607C6 push 0x14
    CallAt(c, R32(0x922928u), 0x005607CE);  // 005607C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005607CE add esp, 0x04
    if (c.eax != c.ebp) {  // 005607D3 jz 0x005607F2
        W32(c.eax, 0x8023C8u);  // 005607D5 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 005607DB mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.esi);  // 005607E2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 005607E5 mov dword ptr [eax+0x0C], 0x01
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 005607EC mov byte ptr [eax+0x10], 0x00
        goto loc_005607F4;  // 005607F0 jmp 0x005607F4
    }
    c.eax = 0u;  // 005607F2 xor eax, eax
loc_005607F4:
    Push(c, c.ebp);  // 005607F4 push ebp
    Push(c, c.eax);  // 005607F5 push eax
    Push(c, c.esi);  // 005607F6 push esi
    Push(c, c.ebp);  // 005607F7 push ebp
    Push(c, c.ebp);  // 005607F8 push ebp
    Push(c, c.ebp);  // 005607F9 push ebp
    CallAt(c, R32(0x92216Cu), 0x00560800);  // 005607FA call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00560800 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00560805 add esp, 0x18
    if (c.eax != c.ebp) {  // 0056080A jz 0x00560811
        c.esi = c.eax + 0x4u;  // 0056080C lea esi, [eax+0x04]
        goto loc_00560813;  // 0056080F jmp 0x00560813
    }
    c.esi = 0u;  // 00560811 xor esi, esi
loc_00560813:
    Push(c, 0x8051B0u);  // 00560813 push 0x8051B0
    c.ecx = c.esp + 0x20u;  // 00560818 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560821);  // 0056081C call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 00560821 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 00560825 push ecx
    Push(c, c.eax);  // 00560826 push eax
    c.edx = c.esp + 0x28u;  // 00560827 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0056082B push edx
    Push(c, c.ecx);  // 0056082C push ecx
    c.ecx = R32(c.esi);  // 0056082D mov ecx, [esi]
    c.eax = c.esp;  // 0056082F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00560831 mov [esp+0x40], esp
    Push(c, 0x53B4E0u);  // 00560835 push 0x53B4E0
    Push(c, c.ebp);  // 0056083A push ebp
    Push(c, c.ebp);  // 0056083B push ebp
    Push(c, c.ebp);  // 0056083C push ebp
    Push(c, c.ebp);  // 0056083D push ebp
    W8(c.esp + 0xA0u, uint8_t(0xAu));  // 0056083E mov byte ptr [esp+0xA0], 0x0A
    W8(c.esp + 0x37u, uint8_t(0x0u));  // 00560846 mov byte ptr [esp+0x37], 0x00
    W32(c.esp + 0x44u, 0x64u);  // 0056084B mov dword ptr [esp+0x44], 0x64
    W32(c.eax, c.ecx);  // 00560853 mov [eax], ecx
    CallAt(c, 0x00565250, 0x0056085A);  // 00560855 call 0x00565250
    c.esp = c.esp + 0x24u;  // 0056085A add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0056085D lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560861 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x0056086B);  // 00560866 call 0x0011D640
    Push(c, 0x80519Cu);  // 0056086B push 0x80519C
    c.ecx = c.esp + 0x20u;  // 00560870 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560879);  // 00560874 call 0x0011EB50
    Push(c, c.ebp);  // 00560879 push ebp
    Push(c, c.ebp);  // 0056087A push ebp
    Push(c, c.ebp);  // 0056087B push ebp
    c.edx = c.esp + 0x28u;  // 0056087C lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00560880 push 0xD786B4C
    Push(c, c.edx);  // 00560885 push edx
    W8(c.esp + 0x90u, uint8_t(0xBu));  // 00560886 mov byte ptr [esp+0x90], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00560894);  // 0056088E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00560894 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00560897 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0056089B mov esi, eax
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0056089D mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005608A7);  // 005608A2 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 005608A7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005608AC push eax
    Push(c, c.ecx);  // 005608AD push ecx
    c.eax = c.esp;  // 005608AE mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005608B0 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005608B4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005608BB);  // 005608B6 call 0x0011E570
    c.ecx = R32(0x921E04u);  // 005608BB mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x89Cu);  // 005608C1 mov eax, [ecx+0x89C]
    c.edx = 0u;  // 005608C7 xor edx, edx
    c.esp = c.esp + 0x8u;  // 005608C9 add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005608CF setl dl
    c.eax = c.edx;  // 005608D2 mov eax, edx
    if (c.eax != c.ebp) {  // 005608D6 jz 0x005608FA
        c.ecx = R32(c.ecx + 0x968u);  // 005608D8 mov ecx, [ecx+0x968]
        Push(c, c.ecx);  // 005608DE push ecx
        CallAt(c, R32(0x9224A8u), 0x005608E5);  // 005608DF call [0x009224A8]
        c.eax = R32(0x921E04u);  // 005608E5 mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x8A8u);  // 005608EA mov eax, [eax+0x8A8]
        Push(c, c.eax);  // 005608F0 push eax
        CallAt(c, R32(0x9224A8u), 0x005608F7);  // 005608F1 call [0x009224A8]
        c.esp = c.esp + 0x8u;  // 005608F7 add esp, 0x08
    }
    Push(c, 0x8028D4u);  // 005608FA push 0x8028D4
    c.ecx = c.esp + 0x20u;  // 005608FF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560908);  // 00560903 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00560908 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0056090C push ecx
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 0056090D mov byte ptr [esp+0x80], 0x0C
    CallAt(c, R32(0x922494u), 0x0056091B);  // 00560915 call [0x00922494]
    c.edx = R32(0x921E04u);  // 0056091B mov edx, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00560921 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 00560924 lea ecx, [esp+0x1C]
    W32(c.edx + 0x900u, c.eax);  // 00560928 mov [edx+0x900], eax
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0056092E mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560938);  // 00560933 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00560938 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x900u);  // 0056093D mov esi, [eax+0x900]
    Push(c, c.ebp);  // 00560943 push ebp
    Push(c, c.esi);  // 00560944 push esi
    CallAt(c, R32(0x9224A4u), 0x0056094B);  // 00560945 call [0x009224A4]
    Push(c, c.esi);  // 0056094B push esi
    CallAt(c, 0x0011E780, 0x00560951);  // 0056094C call 0x0011E780
    c.ecx = R32(0x921E04u);  // 00560951 mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x978u)));  // 00560957 mov al, byte ptr [ecx+0x978]
    c.esp = c.esp + 0xCu;  // 0056095D add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 00560962 jz 0x00560969
        return Jump(c, 0x00552480);  // 00560964 jmp 0x00552480
    }
    Push(c, 0x804A64u);  // 00560969 push 0x804A64
    c.ecx = c.esp + 0x20u;  // 0056096E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560977);  // 00560972 call 0x0011EB50
    Push(c, c.ebp);  // 00560977 push ebp
    Push(c, c.ebp);  // 00560978 push ebp
    Push(c, c.ebp);  // 00560979 push ebp
    c.edx = c.esp + 0x28u;  // 0056097A lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0056097E push 0xD786B4C
    Push(c, c.edx);  // 00560983 push edx
    W8(c.esp + 0x90u, uint8_t(0xDu));  // 00560984 mov byte ptr [esp+0x90], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00560992);  // 0056098C call [0x009221C4]
    c.esi = c.eax;  // 00560992 mov esi, eax
    c.eax = c.esp + 0x44u;  // 00560994 lea eax, [esp+0x44]
    Push(c, 0x8025C8u);  // 00560998 push 0x8025C8
    Push(c, c.eax);  // 0056099D push eax
    CallAt(c, 0x0011D890, 0x005609A3);  // 0056099E call 0x0011D890
    c.eax = R32(c.eax);  // 005609A3 mov eax, [eax]
    Push(c, c.eax);  // 005609A5 push eax
    Push(c, 0xE2A210CFu);  // 005609A6 push 0xE2A210CF
    Push(c, c.esi);  // 005609AB push esi
    CallAt(c, R32(0x9221C0u), 0x005609B2);  // 005609AC call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 005609B2 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 005609B5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005609B9 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005609C3);  // 005609BE call 0x0011D640
    Push(c, 0x804A48u);  // 005609C3 push 0x804A48
    c.ecx = c.esp + 0x20u;  // 005609C8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005609D1);  // 005609CC call 0x0011EB50
    Push(c, c.ebp);  // 005609D1 push ebp
    Push(c, c.ebp);  // 005609D2 push ebp
    Push(c, c.ebp);  // 005609D3 push ebp
    c.ecx = c.esp + 0x28u;  // 005609D4 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005609D8 push 0xD786B4C
    Push(c, c.ecx);  // 005609DD push ecx
    W8(c.esp + 0x90u, uint8_t(0xEu));  // 005609DE mov byte ptr [esp+0x90], 0x0E
    CallAt(c, R32(0x9221C4u), 0x005609EC);  // 005609E6 call [0x009221C4]
    c.edx = c.esp + 0x44u;  // 005609EC lea edx, [esp+0x44]
    Push(c, 0x802618u);  // 005609F0 push 0x802618
    Push(c, c.edx);  // 005609F5 push edx
    c.esi = c.eax;  // 005609F6 mov esi, eax
    CallAt(c, 0x0011D890, 0x005609FD);  // 005609F8 call 0x0011D890
    c.eax = R32(c.eax);  // 005609FD mov eax, [eax]
    Push(c, c.eax);  // 005609FF push eax
    Push(c, 0xE2A210CFu);  // 00560A00 push 0xE2A210CF
    Push(c, c.esi);  // 00560A05 push esi
    CallAt(c, R32(0x9221C0u), 0x00560A0C);  // 00560A06 call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00560A0C add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 00560A0F lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560A13 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560A1D);  // 00560A18 call 0x0011D640
    Push(c, 0x80517Cu);  // 00560A1D push 0x80517C
    c.ecx = c.esp + 0x20u;  // 00560A22 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560A2B);  // 00560A26 call 0x0011EB50
    Push(c, c.ebp);  // 00560A2B push ebp
    Push(c, c.ebp);  // 00560A2C push ebp
    Push(c, c.ebp);  // 00560A2D push ebp
    c.eax = c.esp + 0x28u;  // 00560A2E lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00560A32 push 0xD786B4C
    Push(c, c.eax);  // 00560A37 push eax
    W8(c.esp + 0x90u, uint8_t(0xFu));  // 00560A38 mov byte ptr [esp+0x90], 0x0F
    CallAt(c, R32(0x9221C4u), 0x00560A46);  // 00560A40 call [0x009221C4]
    c.esi = c.eax;  // 00560A46 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00560A48 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00560A4B lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esi);  // 00560A4F mov [esp+0x2C], esi
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560A53 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560A5D);  // 00560A58 call 0x0011D640
    Push(c, 0x805160u);  // 00560A5D push 0x805160
    c.ecx = c.esp + 0x20u;  // 00560A62 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560A6B);  // 00560A66 call 0x0011EB50
    Push(c, c.ebp);  // 00560A6B push ebp
    Push(c, c.ebp);  // 00560A6C push ebp
    Push(c, c.ebp);  // 00560A6D push ebp
    Push(c, 0xD786B4Cu);  // 00560A6E push 0xD786B4C
    c.ecx = c.esp + 0x2Cu;  // 00560A73 lea ecx, [esp+0x2C]
    W8(c.esp + 0x8Cu, uint8_t(0x10u));  // 00560A77 mov byte ptr [esp+0x8C], 0x10
    Push(c, c.ecx);  // 00560A7F push ecx
    CallAt(c, R32(0x9221C4u), 0x00560A86);  // 00560A80 call [0x009221C4]
    c.edi = c.eax;  // 00560A86 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00560A88 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00560A8B lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.edi);  // 00560A8F mov [esp+0x30], edi
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560A93 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560A9D);  // 00560A98 call 0x0011D640
    c.edx = c.esp + 0x28u;  // 00560A9D lea edx, [esp+0x28]
    Push(c, 0x8025C8u);  // 00560AA1 push 0x8025C8
    Push(c, c.edx);  // 00560AA6 push edx
    CallAt(c, 0x0011D890, 0x00560AAC);  // 00560AA7 call 0x0011D890
    c.eax = R32(c.eax);  // 00560AAC mov eax, [eax]
    Push(c, c.eax);  // 00560AAE push eax
    Push(c, 0xE2A210CFu);  // 00560AAF push 0xE2A210CF
    Push(c, c.esi);  // 00560AB4 push esi
    CallAt(c, R32(0x9221BCu), 0x00560ABB);  // 00560AB5 call [0x009221BC]
    c.eax = c.esp + 0x3Cu;  // 00560ABB lea eax, [esp+0x3C]
    Push(c, 0x802618u);  // 00560ABF push 0x802618
    Push(c, c.eax);  // 00560AC4 push eax
    CallAt(c, 0x0011D890, 0x00560ACA);  // 00560AC5 call 0x0011D890
    c.eax = R32(c.eax);  // 00560ACA mov eax, [eax]
    Push(c, c.eax);  // 00560ACC push eax
    Push(c, 0xE2A210CFu);  // 00560ACD push 0xE2A210CF
    Push(c, c.edi);  // 00560AD2 push edi
    CallAt(c, R32(0x9221BCu), 0x00560AD9);  // 00560AD3 call [0x009221BC]
    c.eax = R32(0x921E04u);  // 00560AD9 mov eax, [0x00921E04]
    c.esp = c.esp + 0x28u;  // 00560ADE add esp, 0x28
    if (c.eax != c.ebp) {  // 00560AE3 jz 0x00560AEA
        c.eax = c.eax + 0x4u;  // 00560AE5 add eax, 0x04
        goto loc_00560AEC;  // 00560AE8 jmp 0x00560AEC
    }
    c.eax = 0u;  // 00560AEA xor eax, eax
loc_00560AEC:
    c.eax = R32(c.eax);  // 00560AEC mov eax, [eax]
    Push(c, 0x6F5F7F2Au);  // 00560AEE push 0x6F5F7F2A
    Push(c, c.eax);  // 00560AF3 push eax
    CallAt(c, R32(0x9221A4u), 0x00560AFA);  // 00560AF4 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00560AFA mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00560AFF add esp, 0x08
    if (c.eax != c.ebp) {  // 00560B04 jz 0x00560B0B
        c.ecx = c.eax + 0x4u;  // 00560B06 lea ecx, [eax+0x04]
        goto loc_00560B0D;  // 00560B09 jmp 0x00560B0D
    }
    c.ecx = 0u;  // 00560B0B xor ecx, ecx
loc_00560B0D:
    LoadSS(c, 0, R32(0x83EB20u));  // 00560B0D movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx);  // 00560B15 mov esi, [ecx]
    Push(c, 0x18u);  // 00560B17 push 0x18
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00560B19 movss [esp+0x24], xmm0
    c.edi = c.eax + 0x8C0u;  // 00560B1F lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00560B2B);  // 00560B25 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00560B2B add esp, 0x04
    if (c.eax != c.ebp) {  // 00560B30 jz 0x00560B53
        c.edx = R32(c.esp + 0x20u);  // 00560B32 mov edx, [esp+0x20]
        W32(c.eax, 0x8023D4u);  // 00560B36 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00560B3C mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00560B43 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00560B46 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00560B48 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebp);  // 00560B4B mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.edx);  // 00560B4E mov [eax+0x14], edx
        goto loc_00560B55;  // 00560B51 jmp 0x00560B55
    }
    c.eax = 0u;  // 00560B53 xor eax, eax
loc_00560B55:
    Push(c, c.ebp);  // 00560B55 push ebp
    Push(c, c.eax);  // 00560B56 push eax
    Push(c, c.esi);  // 00560B57 push esi
    Push(c, c.ebp);  // 00560B58 push ebp
    Push(c, c.ebp);  // 00560B59 push ebp
    Push(c, c.ebp);  // 00560B5A push ebp
    CallAt(c, R32(0x92216Cu), 0x00560B61);  // 00560B5B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00560B61 add esp, 0x18
    Push(c, 0x802700u);  // 00560B64 push 0x802700
    c.ecx = c.esp + 0x20u;  // 00560B69 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560B72);  // 00560B6D call 0x0011EB50
    Push(c, c.ebp);  // 00560B72 push ebp
    Push(c, c.ebp);  // 00560B73 push ebp
    Push(c, c.ebp);  // 00560B74 push ebp
    c.eax = c.esp + 0x28u;  // 00560B75 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00560B79 push 0xD786B4C
    Push(c, c.eax);  // 00560B7E push eax
    W8(c.esp + 0x90u, uint8_t(0x11u));  // 00560B7F mov byte ptr [esp+0x90], 0x11
    CallAt(c, R32(0x9221C4u), 0x00560B8D);  // 00560B87 call [0x009221C4]
    Push(c, c.eax);  // 00560B8D push eax
    CallAt(c, R32(0x9225A0u), 0x00560B94);  // 00560B8E call [0x009225A0]
    c.esp = c.esp + 0x18u;  // 00560B94 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00560B97 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560B9B mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560BA5);  // 00560BA0 call 0x0011D640
    Push(c, 0x805148u);  // 00560BA5 push 0x805148
    c.ecx = c.esp + 0x20u;  // 00560BAA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560BB3);  // 00560BAE call 0x0011EB50
    Push(c, c.ebp);  // 00560BB3 push ebp
    Push(c, c.ebp);  // 00560BB4 push ebp
    Push(c, c.ebp);  // 00560BB5 push ebp
    c.ecx = c.esp + 0x28u;  // 00560BB6 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00560BBA push 0xD786B4C
    Push(c, c.ecx);  // 00560BBF push ecx
    W8(c.esp + 0x90u, uint8_t(0x12u));  // 00560BC0 mov byte ptr [esp+0x90], 0x12
    CallAt(c, R32(0x9221C4u), 0x00560BCE);  // 00560BC8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00560BCE add esp, 0x14
    Push(c, 0x4u);  // 00560BD1 push 0x04
    Push(c, 0x1u);  // 00560BD3 push 0x01
    c.ecx = c.esp + 0x40u;  // 00560BD5 lea ecx, [esp+0x40]
    c.esi = c.eax;  // 00560BD9 mov esi, eax
    CallAt(c, 0x00015A90, 0x00560BE0);  // 00560BDB call 0x00015A90
    c.edi = R32(c.esp + 0x38u);  // 00560BE0 mov edi, [esp+0x38]
    c.ecx = c.esp + 0x1Cu;  // 00560BE4 lea ecx, [esp+0x1C]
    W32(c.edi, c.esi);  // 00560BE8 mov [edi], esi
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560BEA mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560BF4);  // 00560BEF call 0x0011D640
    Push(c, 0x805130u);  // 00560BF4 push 0x805130
    c.ecx = c.esp + 0x20u;  // 00560BF9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560C02);  // 00560BFD call 0x0011EB50
    Push(c, c.ebp);  // 00560C02 push ebp
    Push(c, c.ebp);  // 00560C03 push ebp
    Push(c, c.ebp);  // 00560C04 push ebp
    c.edx = c.esp + 0x28u;  // 00560C05 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00560C09 push 0xD786B4C
    Push(c, c.edx);  // 00560C0E push edx
    W8(c.esp + 0x90u, uint8_t(0x13u));  // 00560C0F mov byte ptr [esp+0x90], 0x13
    CallAt(c, R32(0x9221C4u), 0x00560C1D);  // 00560C17 call [0x009221C4]
    c.esi = c.eax;  // 00560C1D mov esi, eax
    c.eax = R32(c.esp + 0x54u);  // 00560C1F mov eax, [esp+0x54]
    c.esp = c.esp + 0x14u;  // 00560C23 add esp, 0x14
    if (c.eax > 0x1u) {  // 00560C29 jbe 0x00560C30
        c.eax = c.edi + 0x4u;  // 00560C2B lea eax, [edi+0x04]
        goto loc_00560C44;  // 00560C2E jmp 0x00560C44
    }
    Push(c, 0x5u);  // 00560C30 push 0x05
    Push(c, 0x2u);  // 00560C32 push 0x02
    c.ecx = c.esp + 0x40u;  // 00560C34 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00560C3D);  // 00560C38 call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 00560C3D mov eax, [esp+0x38]
    c.eax = c.eax + 0x4u;  // 00560C41 add eax, 0x04
loc_00560C44:
    c.ecx = c.esp + 0x1Cu;  // 00560C44 lea ecx, [esp+0x1C]
    W32(c.eax, c.esi);  // 00560C48 mov [eax], esi
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560C4A mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560C54);  // 00560C4F call 0x0011D640
    c.eax = R32(0x921E04u);  // 00560C54 mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00560C5B jz 0x00560C62
        c.esi = c.eax + 0x4u;  // 00560C5D lea esi, [eax+0x04]
        goto loc_00560C64;  // 00560C60 jmp 0x00560C64
    }
    c.esi = 0u;  // 00560C62 xor esi, esi
loc_00560C64:
    Push(c, 0x805124u);  // 00560C64 push 0x805124
    c.ecx = c.esp + 0x2Cu;  // 00560C69 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00560C72);  // 00560C6D call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 00560C72 movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0x13u;  // 00560C7A lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 00560C7E push ecx
    c.edx = c.esp + 0x24u;  // 00560C7F lea edx, [esp+0x24]
    Push(c, c.edx);  // 00560C83 push edx
    c.ecx = c.esp + 0x24u;  // 00560C84 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00560C88 push ecx
    c.edx = c.esp + 0x24u;  // 00560C89 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00560C8D push edx
    Push(c, c.eax);  // 00560C8E push eax
    c.eax = c.esp + 0x4Cu;  // 00560C8F lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00560C93 push eax
    Push(c, c.ecx);  // 00560C94 push ecx
    c.ecx = R32(c.esi);  // 00560C95 mov ecx, [esi]
    c.eax = c.esp;  // 00560C97 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00560C99 mov [esp+0x50], esp
    Push(c, 0x173710u);  // 00560C9D push 0x173710
    Push(c, c.ebp);  // 00560CA2 push ebp
    Push(c, c.ebp);  // 00560CA3 push ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00560CA4 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00560CAA movss xmm0, dword ptr [0x007BD0C8]
    Push(c, c.ebp);  // 00560CB2 push ebp
    Push(c, c.ebp);  // 00560CB3 push ebp
    W8(c.esp + 0xACu, uint8_t(0x14u));  // 00560CB4 mov byte ptr [esp+0xAC], 0x14
    W8(c.esp + 0x43u, uint8_t(0x1u));  // 00560CBC mov byte ptr [esp+0x43], 0x01
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00560CC1 movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.ebp);  // 00560CC7 mov [esp+0x48], ebp
    W32(c.eax, c.ecx);  // 00560CCB mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00560CD2);  // 00560CCD call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00560CD2 add esp, 0x30
    c.ecx = c.esp + 0x28u;  // 00560CD5 lea ecx, [esp+0x28]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560CD9 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560CE3);  // 00560CDE call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 00560CE3 mov edx, [esp+0x14]
    Push(c, 0x639E6AD3u);  // 00560CE7 push 0x639E6AD3
    Push(c, c.edx);  // 00560CEC push edx
    CallAt(c, R32(0x9221A4u), 0x00560CF3);  // 00560CED call [0x009221A4]
    Push(c, 0x40800000u);  // 00560CF3 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00560CFD);  // 00560CF8 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00560CFD add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00560D00 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 00560D05 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00560D0E);  // 00560D09 call 0x0011EB50
    SetLow8(c.ebx, 0x15u);  // 00560D0E mov bl, 0x15
    Push(c, 0x805104u);  // 00560D10 push 0x805104
    c.ecx = c.esp + 0x1Cu;  // 00560D15 lea ecx, [esp+0x1C]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00560D19 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x00560D25);  // 00560D20 call 0x0011EB50
    Push(c, c.ebp);  // 00560D25 push ebp
    Push(c, c.ebp);  // 00560D26 push ebp
    c.eax = c.esp + 0x28u;  // 00560D27 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00560D2B push eax
    c.ecx = c.esp + 0x24u;  // 00560D2C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00560D30 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x16u));  // 00560D31 mov byte ptr [esp+0x8C], 0x16
    CallAt(c, R32(0x9221CCu), 0x00560D3F);  // 00560D39 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00560D3F add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00560D45 mov [esp+0x1C], eax
    if (ua == ub) {  // 00560D49 jnz 0x00560D4F
        W32(c.esp + 0x1Cu, c.ebp);  // 00560D4B mov [esp+0x1C], ebp
    }
    c.esi = R32(0x921E04u);  // 00560D4F mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 00560D55 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 00560D5B add esi, 0x884
    if (c.eax <= 0x1u) {  // 00560D64 jnbe 0x00560D71
        Push(c, 0x5u);  // 00560D66 push 0x05
        Push(c, 0x2u);  // 00560D68 push 0x02
        c.ecx = c.esi;  // 00560D6A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00560D71);  // 00560D6C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00560D71 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00560D73 add eax, 0x04
    c.eax = R32(c.eax);  // 00560D76 mov eax, [eax]
    c.edx = c.esp + 0x1Cu;  // 00560D78 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00560D7C push edx
    Push(c, c.eax);  // 00560D7D push eax
    CallAt(c, R32(0x922688u), 0x00560D84);  // 00560D7E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00560D84 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00560D87 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00560D8B mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00560D94);  // 00560D8F call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00560D94 lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560D98 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560DA2);  // 00560D9D call 0x0011D640
    Push(c, 0x82DDA8u);  // 00560DA2 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00560DA7 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560DB0);  // 00560DAB call 0x0011EB50
    SetLow8(c.ebx, 0x17u);  // 00560DB0 mov bl, 0x17
    Push(c, 0x805104u);  // 00560DB2 push 0x805104
    c.ecx = c.esp + 0x24u;  // 00560DB7 lea ecx, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00560DBB mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x00560DC7);  // 00560DC2 call 0x0011EB50
    Push(c, c.ebp);  // 00560DC7 push ebp
    Push(c, c.ebp);  // 00560DC8 push ebp
    c.eax = c.esp + 0x24u;  // 00560DC9 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00560DCD push eax
    c.ecx = c.esp + 0x2Cu;  // 00560DCE lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00560DD2 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x18u));  // 00560DD3 mov byte ptr [esp+0x8C], 0x18
    CallAt(c, R32(0x9221CCu), 0x00560DE1);  // 00560DDB call [0x009221CC]
    c.edi = R32(0x921E04u);  // 00560DE1 mov edi, [0x00921E04]
    c.esi = c.eax;  // 00560DE7 mov esi, eax
    c.eax = R32(c.edi + 0x88Cu);  // 00560DE9 mov eax, [edi+0x88C]
    c.esp = c.esp + 0x10u;  // 00560DEF add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 00560DF2 cmp esi, 0xFFFFFFFF
    if (zf) c.esi = c.ebp;  // 00560DF5 cmovz esi, ebp
    c.edi = c.edi + 0x884u;  // 00560DF8 add edi, 0x884
    if (c.eax <= 0x1u) {  // 00560E01 jnbe 0x00560E0E
        Push(c, 0x5u);  // 00560E03 push 0x05
        Push(c, 0x2u);  // 00560E05 push 0x02
        c.ecx = c.edi;  // 00560E07 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00560E0E);  // 00560E09 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00560E0E mov eax, [edi]
    c.edi = R32(c.eax + 0x4u);  // 00560E10 mov edi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00560E13 add eax, 0x04
    Push(c, 0x10u);  // 00560E16 push 0x10
    CallAt(c, R32(0x922928u), 0x00560E1E);  // 00560E18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00560E1E add esp, 0x04
    if (c.eax != c.ebp) {  // 00560E23 jz 0x00560E3A
        W32(c.eax, 0x7F4AACu);  // 00560E25 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x534300u);  // 00560E2B mov dword ptr [eax+0x04], 0x534300
        W32(c.eax + 0x8u, c.edi);  // 00560E32 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00560E35 mov [eax+0x0C], esi
        goto loc_00560E3C;  // 00560E38 jmp 0x00560E3C
    }
    c.eax = 0u;  // 00560E3A xor eax, eax
loc_00560E3C:
    Push(c, c.ebp);  // 00560E3C push ebp
    Push(c, c.eax);  // 00560E3D push eax
    Push(c, c.edi);  // 00560E3E push edi
    Push(c, c.ebp);  // 00560E3F push ebp
    Push(c, c.ebp);  // 00560E40 push ebp
    Push(c, c.ebp);  // 00560E41 push ebp
    CallAt(c, R32(0x92216Cu), 0x00560E48);  // 00560E42 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00560E48 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 00560E4B lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00560E4F mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00560E58);  // 00560E53 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00560E58 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560E5C mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560E66);  // 00560E61 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00560E66 mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00560E6D jz 0x00560E74
        c.eax = c.eax + 0x4u;  // 00560E6F add eax, 0x04
        goto loc_00560E76;  // 00560E72 jmp 0x00560E76
    }
    c.eax = 0u;  // 00560E74 xor eax, eax
loc_00560E76:
    c.esi = R32(c.eax);  // 00560E76 mov esi, [eax]
    Push(c, 0x10u);  // 00560E78 push 0x10
    CallAt(c, R32(0x922928u), 0x00560E80);  // 00560E7A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00560E80 add esp, 0x04
    if (c.eax != c.ebp) {  // 00560E85 jz 0x00560E9C
        W32(c.eax, 0x7F4A1Cu);  // 00560E87 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x54F330u);  // 00560E8D mov dword ptr [eax+0x04], 0x54F330
        W32(c.eax + 0x8u, c.esi);  // 00560E94 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00560E97 mov [eax+0x0C], ebp
        goto loc_00560E9E;  // 00560E9A jmp 0x00560E9E
    }
    c.eax = 0u;  // 00560E9C xor eax, eax
loc_00560E9E:
    Push(c, c.ebp);  // 00560E9E push ebp
    Push(c, c.eax);  // 00560E9F push eax
    Push(c, c.esi);  // 00560EA0 push esi
    Push(c, c.ebp);  // 00560EA1 push ebp
    Push(c, c.ebp);  // 00560EA2 push ebp
    Push(c, c.ebp);  // 00560EA3 push ebp
    CallAt(c, R32(0x92216Cu), 0x00560EAA);  // 00560EA4 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00560EAA add esp, 0x14
    c.eax = c.esp;  // 00560EAD mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00560EAF mov [esp+0x38], esp
    Push(c, c.ecx);  // 00560EB3 push ecx
    W32(c.eax, 0xFu);  // 00560EB4 mov dword ptr [eax], 0x0F
    c.eax = c.esp;  // 00560EBA mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00560EBC mov [esp+0x3C], esp
    W32(c.eax, 0x5u);  // 00560EC0 mov dword ptr [eax], 0x05
    CallAt(c, 0x00537B20, 0x00560ECB);  // 00560EC6 call 0x00537B20
    c.esp = c.esp + 0x8u;  // 00560ECB add esp, 0x08
    Push(c, 0x803CC4u);  // 00560ECE push 0x803CC4
    c.ecx = c.esp + 0x1Cu;  // 00560ED3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00560EDC);  // 00560ED7 call 0x0011EB50
    Push(c, 0x8043F4u);  // 00560EDC push 0x8043F4
    c.ecx = c.esp + 0x20u;  // 00560EE1 lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t(0x19u));  // 00560EE5 mov byte ptr [esp+0x80], 0x19
    CallAt(c, 0x0011EB50, 0x00560EF2);  // 00560EED call 0x0011EB50
    SetLow8(c.ebx, 0x1Au);  // 00560EF2 mov bl, 0x1A
    Push(c, 0x803CA0u);  // 00560EF4 push 0x803CA0
    c.ecx = c.esp + 0x24u;  // 00560EF9 lea ecx, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00560EFD mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x00560F09);  // 00560F04 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00560F09 xorps xmm0, xmm0
    c.edx = R32(0x921E04u);  // 00560F0C mov edx, [0x00921E04]
    LoadSS(c, 1, R32(0x83EF30u));  // 00560F12 movss xmm1, dword ptr [0x0083EF30]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00560F1A movss [esp+0x5C], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00560F20 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x8043F0u));  // 00560F26 movss xmm0, dword ptr [0x008043F0]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00560F2E movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x8043ECu));  // 00560F34 movss xmm0, dword ptr [0x008043EC]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00560F3C movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x8043E8u));  // 00560F42 movss xmm0, dword ptr [0x008043E8]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00560F4A movss [esp+0x60], xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00560F50 movss [esp+0x70], xmm0
    c.eax = R32(c.edx + 0x900u);  // 00560F56 mov eax, [edx+0x900]
    Push(c, c.eax);  // 00560F5C push eax
    c.eax = c.esp + 0x60u;  // 00560F5D lea eax, [esp+0x60]
    Push(c, c.eax);  // 00560F61 push eax
    c.ecx = c.esp + 0x70u;  // 00560F62 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00560F66 push ecx
    c.edx = c.esp + 0x24u;  // 00560F67 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00560F6B push edx
    c.eax = c.esp + 0x2Cu;  // 00560F6C lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00560F70 push eax
    c.ecx = c.esp + 0x34u;  // 00560F71 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00560F75 push ecx
    W8(c.esp + 0x94u, uint8_t(0x1Bu));  // 00560F76 mov byte ptr [esp+0x94], 0x1B
    CallAt(c, R32(0x9222FCu), 0x00560F84);  // 00560F7E call [0x009222FC]
    c.edx = R32(0x921E04u);  // 00560F84 mov edx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00560F8A add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 00560F8D lea ecx, [esp+0x20]
    W32(c.edx + 0x8E0u, c.eax);  // 00560F91 mov [edx+0x8E0], eax
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00560F97 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00560FA0);  // 00560F9B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00560FA0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x19u));  // 00560FA4 mov byte ptr [esp+0x7C], 0x19
    CallAt(c, 0x0011D640, 0x00560FAE);  // 00560FA9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00560FAE lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00560FB2 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00560FBC);  // 00560FB7 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00560FBC mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x8E0u);  // 00560FC1 mov esi, [eax+0x8E0]
    Push(c, 0xCu);  // 00560FC7 push 0x0C
    CallAt(c, R32(0x922928u), 0x00560FCF);  // 00560FC9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00560FCF add esp, 0x04
    if (c.eax != c.ebp) {  // 00560FD4 jz 0x00560FE8
        W32(c.eax, 0x7F5BA0u);  // 00560FD6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x553C10u);  // 00560FDC mov dword ptr [eax+0x04], 0x553C10
        W32(c.eax + 0x8u, c.esi);  // 00560FE3 mov [eax+0x08], esi
        goto loc_00560FEA;  // 00560FE6 jmp 0x00560FEA
    }
    c.eax = 0u;  // 00560FE8 xor eax, eax
loc_00560FEA:
    Push(c, c.ebp);  // 00560FEA push ebp
    Push(c, c.eax);  // 00560FEB push eax
    Push(c, c.esi);  // 00560FEC push esi
    Push(c, c.ebp);  // 00560FED push ebp
    Push(c, c.ebp);  // 00560FEE push ebp
    Push(c, c.ebp);  // 00560FEF push ebp
    CallAt(c, R32(0x92216Cu), 0x00560FF6);  // 00560FF0 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00560FF6 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8E0u);  // 00560FFC mov eax, [ecx+0x8E0]
    Push(c, c.eax);  // 00561002 push eax
    CallAt(c, R32(0x9228B0u), 0x00561009);  // 00561003 call [0x009228B0]
    c.esp = c.esp + 0x1Cu;  // 00561009 add esp, 0x1C
    Push(c, 0x8050E8u);  // 0056100C push 0x8050E8
    c.ecx = c.esp + 0x24u;  // 00561011 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0056101A);  // 00561015 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 0056101A mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8E0u);  // 00561020 mov eax, [edx+0x8E0]
    Push(c, c.ebp);  // 00561026 push ebp
    Push(c, c.ebp);  // 00561027 push ebp
    Push(c, 0x25635B90u);  // 00561028 push 0x25635B90
    c.ecx = c.esp + 0x2Cu;  // 0056102D lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00561031 push ecx
    Push(c, c.eax);  // 00561032 push eax
    W8(c.esp + 0x90u, uint8_t(0x1Cu));  // 00561033 mov byte ptr [esp+0x90], 0x1C
    CallAt(c, R32(0x9221E4u), 0x00561041);  // 0056103B call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00561041 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00561044 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 00561048 mov edi, eax
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0056104A mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00561054);  // 0056104F call 0x0011D640
    c.edx = R32(0x921E04u);  // 00561054 mov edx, [0x00921E04]
    c.eax = 0x25635B90u;  // 0056105A mov eax, 0x25635B90
    Push(c, c.eax);  // 0056105F push eax
    Push(c, c.ecx);  // 00561060 push ecx
    c.ecx = R32(c.edx + 0x8E0u);  // 00561061 mov ecx, [edx+0x8E0]
    c.eax = c.esp;  // 00561067 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00561069 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0056106D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00561074);  // 0056106F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00561074 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00561077 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0056107C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00561085);  // 00561080 call 0x0011EB50
    SetLow8(c.ebx, 0x1Du);  // 00561085 mov bl, 0x1D
    Push(c, 0x8050D0u);  // 00561087 push 0x8050D0
    c.ecx = c.esp + 0x24u;  // 0056108C lea ecx, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00561090 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x0056109C);  // 00561097 call 0x0011EB50
    Push(c, c.ebp);  // 0056109C push ebp
    Push(c, c.ebp);  // 0056109D push ebp
    c.edx = c.esp + 0x24u;  // 0056109E lea edx, [esp+0x24]
    Push(c, c.edx);  // 005610A2 push edx
    c.eax = c.esp + 0x2Cu;  // 005610A3 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005610A7 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x1Eu));  // 005610A8 mov byte ptr [esp+0x8C], 0x1E
    CallAt(c, R32(0x9221D0u), 0x005610B6);  // 005610B0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005610B6 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 005610B9 lea ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 005610BD mov [esp+0x24], eax
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 005610C1 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x005610CA);  // 005610C5 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005610CA lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005610CE mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005610D8);  // 005610D3 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 005610D8 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8E0u);  // 005610DE mov eax, [ecx+0x8E0]
    c.edx = c.esp + 0x24u;  // 005610E4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005610E8 push edx
    Push(c, c.eax);  // 005610E9 push eax
    CallAt(c, R32(0x92287Cu), 0x005610F0);  // 005610EA call [0x0092287C]
    c.eax = R32(0x921E04u);  // 005610F0 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8E0u);  // 005610F5 mov eax, [eax+0x8E0]
    Push(c, c.eax);  // 005610FB push eax
    CallAt(c, R32(0x922880u), 0x00561102);  // 005610FC call [0x00922880]
    c.ecx = R32(0x921E04u);  // 00561102 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x8E0u);  // 00561108 mov esi, [ecx+0x8E0]
    Push(c, 0x10u);  // 0056110E push 0x10
    CallAt(c, R32(0x922928u), 0x00561116);  // 00561110 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00561116 add esp, 0x10
    if (c.eax != c.ebp) {  // 0056111B jz 0x00561132
        W32(c.eax, 0x7F4A1Cu);  // 0056111D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5342C0u);  // 00561123 mov dword ptr [eax+0x04], 0x5342C0
        W32(c.eax + 0x8u, c.esi);  // 0056112A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0056112D mov [eax+0x0C], edi
        goto loc_00561134;  // 00561130 jmp 0x00561134
    }
    c.eax = 0u;  // 00561132 xor eax, eax
loc_00561134:
    Push(c, c.ebp);  // 00561134 push ebp
    Push(c, c.eax);  // 00561135 push eax
    Push(c, c.esi);  // 00561136 push esi
    Push(c, c.ebp);  // 00561137 push ebp
    Push(c, c.ebp);  // 00561138 push ebp
    Push(c, c.ebp);  // 00561139 push ebp
    CallAt(c, R32(0x92216Cu), 0x00561140);  // 0056113A call [0x0092216C]
    c.edx = R32(0x921E04u);  // 00561140 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x8E0u);  // 00561146 mov esi, [edx+0x8E0]
    Push(c, 0x10u);  // 0056114C push 0x10
    CallAt(c, R32(0x922928u), 0x00561154);  // 0056114E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00561154 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00561159 jz 0x00561174
        W32(c.eax, 0x7F4A1Cu);  // 0056115B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x53BEE0u);  // 00561161 mov dword ptr [eax+0x04], 0x53BEE0
        W32(c.eax + 0x8u, c.esi);  // 00561168 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x14u);  // 0056116B mov dword ptr [eax+0x0C], 0x14
        goto loc_00561176;  // 00561172 jmp 0x00561176
    }
    c.eax = 0u;  // 00561174 xor eax, eax
loc_00561176:
    Push(c, c.ebp);  // 00561176 push ebp
    Push(c, c.eax);  // 00561177 push eax
    Push(c, c.esi);  // 00561178 push esi
    Push(c, c.ebp);  // 00561179 push ebp
    Push(c, c.ebp);  // 0056117A push ebp
    Push(c, c.ebp);  // 0056117B push ebp
    CallAt(c, R32(0x92216Cu), 0x00561182);  // 0056117C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00561182 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00561187 add esp, 0x18
    if (c.eax != c.ebp) {  // 0056118C jz 0x00561193
        c.ecx = c.eax + 0x4u;  // 0056118E lea ecx, [eax+0x04]
        goto loc_00561195;  // 00561191 jmp 0x00561195
    }
    c.ecx = 0u;  // 00561193 xor ecx, ecx
loc_00561195:
    LoadSS(c, 0, R32(0x83ECD0u));  // 00561195 movss xmm0, dword ptr [0x0083ECD0]
    c.esi = R32(c.ecx);  // 0056119D mov esi, [ecx]
    Push(c, 0x18u);  // 0056119F push 0x18
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005611A1 movss [esp+0x2C], xmm0
    c.edi = c.eax + 0x8C0u;  // 005611A7 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x005611B3);  // 005611AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005611B3 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x53C8F0u;  // 005611B8 mov ebx, 0x53C8F0
    if (ua != ub) {  // 005611BD jz 0x005611E0
        c.edx = R32(c.esp + 0x28u);  // 005611BF mov edx, [esp+0x28]
        W32(c.eax, 0x8023D4u);  // 005611C3 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, c.ebx);  // 005611C9 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005611CC mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 005611CF mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 005611D1 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x1u);  // 005611D4 mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.edx);  // 005611DB mov [eax+0x14], edx
        goto loc_005611E2;  // 005611DE jmp 0x005611E2
    }
    c.eax = 0u;  // 005611E0 xor eax, eax
loc_005611E2:
    Push(c, c.ebp);  // 005611E2 push ebp
    Push(c, c.eax);  // 005611E3 push eax
    Push(c, c.esi);  // 005611E4 push esi
    Push(c, c.ebp);  // 005611E5 push ebp
    Push(c, c.ebp);  // 005611E6 push ebp
    Push(c, c.ebp);  // 005611E7 push ebp
    CallAt(c, R32(0x92216Cu), 0x005611EE);  // 005611E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005611EE add esp, 0x18
    c.eax = 0x485DE552u;  // 005611F1 mov eax, 0x485DE552
    Push(c, c.eax);  // 005611F6 push eax
    Push(c, c.ecx);  // 005611F7 push ecx
    c.ecx = R32(0x921E04u);  // 005611F8 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x8E0u);  // 005611FE mov edx, [ecx+0x8E0]
    c.eax = c.esp;  // 00561204 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00561206 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 0056120A mov [eax], edx
    CallAt(c, 0x0011E570, 0x00561211);  // 0056120C call 0x0011E570
    c.eax = R32(0x921E04u);  // 00561211 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8E0u);  // 00561216 mov eax, [eax+0x8E0]
    Push(c, c.eax);  // 0056121C push eax
    CallAt(c, R32(0x922570u), 0x00561223);  // 0056121D call [0x00922570]
    c.eax = R32(0x921E04u);  // 00561223 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 00561228 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0056122D jz 0x00561234
        c.eax = c.eax + 0x4u;  // 0056122F add eax, 0x04
        goto loc_00561236;  // 00561232 jmp 0x00561236
    }
    c.eax = 0u;  // 00561234 xor eax, eax
loc_00561236:
    c.eax = R32(c.eax);  // 00561236 mov eax, [eax]
    Push(c, 0xC71D5D97u);  // 00561238 push 0xC71D5D97
    Push(c, c.eax);  // 0056123D push eax
    CallAt(c, R32(0x9221A4u), 0x00561244);  // 0056123E call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00561244 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00561249 add esp, 0x08
    if (c.eax != c.ebp) {  // 0056124E jz 0x00561255
        c.eax = c.eax + 0x4u;  // 00561250 add eax, 0x04
        goto loc_00561257;  // 00561253 jmp 0x00561257
    }
    c.eax = 0u;  // 00561255 xor eax, eax
loc_00561257:
    c.eax = R32(c.eax);  // 00561257 mov eax, [eax]
    Push(c, 0x4FFB5781u);  // 00561259 push 0x4FFB5781
    Push(c, c.eax);  // 0056125E push eax
    CallAt(c, R32(0x9221A4u), 0x00561265);  // 0056125F call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 00561265 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8E0u);  // 0056126B mov eax, [ecx+0x8E0]
    Push(c, 0x834EF0C2u);  // 00561271 push 0x834EF0C2
    Push(c, c.eax);  // 00561276 push eax
    CallAt(c, R32(0x9221A4u), 0x0056127D);  // 00561277 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0056127D add esp, 0x0C
    c.eax = c.esp;  // 00561280 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00561282 mov [esp+0x38], esp
    Push(c, c.ecx);  // 00561286 push ecx
    W32(c.eax, 0xFu);  // 00561287 mov dword ptr [eax], 0x0F
    c.eax = c.esp;  // 0056128D mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0056128F mov [esp+0x3C], esp
    W32(c.eax, 0xCu);  // 00561293 mov dword ptr [eax], 0x0C
    CallAt(c, 0x00537B20, 0x0056129E);  // 00561299 call 0x00537B20
    c.eax = R32(c.esp + 0x48u);  // 0056129E mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 005612A2 add esp, 0x08
    if (c.eax <= c.ebp) {  // 005612A7 jnbe 0x005612B6
        Push(c, 0x4u);  // 005612A9 push 0x04
        Push(c, 0x1u);  // 005612AB push 0x01
        c.ecx = c.esp + 0x40u;  // 005612AD lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x005612B6);  // 005612B1 call 0x00015A90
    }
    c.esi = R32(c.esp + 0x38u);  // 005612B6 mov esi, [esp+0x38]
    c.eax = R32(c.esi);  // 005612BA mov eax, [esi]
    Push(c, 0x78B19DE2u);  // 005612BC push 0x78B19DE2
    Push(c, c.eax);  // 005612C1 push eax
    CallAt(c, R32(0x9221A4u), 0x005612C8);  // 005612C2 call [0x009221A4]
    c.eax = R32(c.esp + 0x48u);  // 005612C8 mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 005612CC add esp, 0x08
    if (c.eax > 0x1u) {  // 005612D2 jbe 0x005612D9
        c.eax = c.esi + 0x4u;  // 005612D4 lea eax, [esi+0x04]
        goto loc_005612ED;  // 005612D7 jmp 0x005612ED
    }
    Push(c, 0x5u);  // 005612D9 push 0x05
    Push(c, 0x2u);  // 005612DB push 0x02
    c.ecx = c.esp + 0x40u;  // 005612DD lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x005612E6);  // 005612E1 call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 005612E6 mov eax, [esp+0x38]
    c.eax = c.eax + 0x4u;  // 005612EA add eax, 0x04
loc_005612ED:
    c.eax = R32(c.eax);  // 005612ED mov eax, [eax]
    Push(c, 0x78B19DE2u);  // 005612EF push 0x78B19DE2
    Push(c, c.eax);  // 005612F4 push eax
    CallAt(c, R32(0x9221A4u), 0x005612FB);  // 005612F5 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 005612FB mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00561300 add esp, 0x08
    if (c.eax != c.ebp) {  // 00561305 jz 0x0056130C
        c.ecx = c.eax + 0x4u;  // 00561307 lea ecx, [eax+0x04]
        goto loc_0056130E;  // 0056130A jmp 0x0056130E
    }
    c.ecx = 0u;  // 0056130C xor ecx, ecx
loc_0056130E:
    LoadSS(c, 0, R32(0x83ECD0u));  // 0056130E movss xmm0, dword ptr [0x0083ECD0]
    c.esi = R32(c.ecx);  // 00561316 mov esi, [ecx]
    Push(c, 0x18u);  // 00561318 push 0x18
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056131A movss [esp+0x2C], xmm0
    c.edi = c.eax + 0x8C0u;  // 00561320 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0056132C);  // 00561326 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056132C add esp, 0x04
    if (c.eax != c.ebp) {  // 00561331 jz 0x00561354
        c.ecx = R32(c.esp + 0x28u);  // 00561333 mov ecx, [esp+0x28]
        W32(c.eax, 0x8023D4u);  // 00561337 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, c.ebx);  // 0056133D mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00561340 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00561343 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00561345 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x2u);  // 00561348 mov dword ptr [eax+0x10], 0x02
        W32(c.eax + 0x14u, c.ecx);  // 0056134F mov [eax+0x14], ecx
        goto loc_00561356;  // 00561352 jmp 0x00561356
    }
    c.eax = 0u;  // 00561354 xor eax, eax
loc_00561356:
    Push(c, c.ebp);  // 00561356 push ebp
    Push(c, c.eax);  // 00561357 push eax
    Push(c, c.esi);  // 00561358 push esi
    Push(c, c.ebp);  // 00561359 push ebp
    Push(c, c.ebp);  // 0056135A push ebp
    Push(c, c.ebp);  // 0056135B push ebp
    CallAt(c, R32(0x92216Cu), 0x00561362);  // 0056135C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00561362 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00561367 add esp, 0x18
    if (c.eax != c.ebp) {  // 0056136C jz 0x00561373
        c.ecx = c.eax + 0x4u;  // 0056136E lea ecx, [eax+0x04]
        goto loc_00561375;  // 00561371 jmp 0x00561375
    }
    c.ecx = 0u;  // 00561373 xor ecx, ecx
loc_00561375:
    LoadSS(c, 0, R32(0x8050CCu));  // 00561375 movss xmm0, dword ptr [0x008050CC]
    c.esi = R32(c.ecx);  // 0056137D mov esi, [ecx]
    Push(c, 0x18u);  // 0056137F push 0x18
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00561381 movss [esp+0x2C], xmm0
    c.edi = c.eax + 0x8C0u;  // 00561387 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00561393);  // 0056138D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00561393 add esp, 0x04
    if (c.eax != c.ebp) {  // 00561398 jz 0x005613BB
        c.ecx = R32(c.esp + 0x28u);  // 0056139A mov ecx, [esp+0x28]
        W32(c.eax, 0x8023D4u);  // 0056139E mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, c.ebx);  // 005613A4 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005613A7 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 005613AA mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 005613AC mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x3u);  // 005613AF mov dword ptr [eax+0x10], 0x03
        W32(c.eax + 0x14u, c.ecx);  // 005613B6 mov [eax+0x14], ecx
        goto loc_005613BD;  // 005613B9 jmp 0x005613BD
    }
    c.eax = 0u;  // 005613BB xor eax, eax
loc_005613BD:
    Push(c, c.ebp);  // 005613BD push ebp
    Push(c, c.eax);  // 005613BE push eax
    Push(c, c.esi);  // 005613BF push esi
    Push(c, c.ebp);  // 005613C0 push ebp
    Push(c, c.ebp);  // 005613C1 push ebp
    Push(c, c.ebp);  // 005613C2 push ebp
    CallAt(c, R32(0x92216Cu), 0x005613C9);  // 005613C3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005613C9 add esp, 0x18
    Push(c, 0x8050ACu);  // 005613CC push 0x8050AC
    c.ecx = c.esp + 0x24u;  // 005613D1 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005613DA);  // 005613D5 call 0x0011EB50
    Push(c, c.ebp);  // 005613DA push ebp
    Push(c, c.ebp);  // 005613DB push ebp
    Push(c, c.ebp);  // 005613DC push ebp
    c.edx = c.esp + 0x2Cu;  // 005613DD lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 005613E1 push 0xD786B4C
    Push(c, c.edx);  // 005613E6 push edx
    W8(c.esp + 0x90u, uint8_t(0x1Fu));  // 005613E7 mov byte ptr [esp+0x90], 0x1F
    CallAt(c, R32(0x9221C4u), 0x005613F5);  // 005613EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005613F5 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 005613F8 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 005613FC mov edi, eax
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005613FE mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00561408);  // 00561403 call 0x0011D640
    Push(c, 0x14u);  // 00561408 push 0x14
    CallAt(c, R32(0x922928u), 0x00561410);  // 0056140A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00561410 add esp, 0x04
    if (c.eax != c.ebp) {  // 00561415 jz 0x00561434
        W32(c.eax, 0x8023C8u);  // 00561417 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0056141D mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.edi);  // 00561424 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x1u);  // 00561427 mov dword ptr [eax+0x0C], 0x01
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0056142E mov byte ptr [eax+0x10], 0x00
        goto loc_00561436;  // 00561432 jmp 0x00561436
    }
    c.eax = 0u;  // 00561434 xor eax, eax
loc_00561436:
    Push(c, c.ebp);  // 00561436 push ebp
    Push(c, c.eax);  // 00561437 push eax
    Push(c, c.edi);  // 00561438 push edi
    Push(c, c.ebp);  // 00561439 push ebp
    Push(c, c.ebp);  // 0056143A push ebp
    Push(c, c.ebp);  // 0056143B push ebp
    CallAt(c, R32(0x92216Cu), 0x00561442);  // 0056143C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00561442 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00561447 add esp, 0x18
    if (c.eax != c.ebp) {  // 0056144C jz 0x00561453
        c.esi = c.eax + 0x4u;  // 0056144E lea esi, [eax+0x04]
        goto loc_00561455;  // 00561451 jmp 0x00561455
    }
    c.esi = 0u;  // 00561453 xor esi, esi
loc_00561455:
    Push(c, 0x8051B0u);  // 00561455 push 0x8051B0
    c.ecx = c.esp + 0x24u;  // 0056145A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00561463);  // 0056145E call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 00561463 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 00561467 push ecx
    Push(c, c.eax);  // 00561468 push eax
    c.edx = c.esp + 0x30u;  // 00561469 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0056146D push edx
    Push(c, c.ecx);  // 0056146E push ecx
    c.ecx = R32(c.esi);  // 0056146F mov ecx, [esi]
    c.eax = c.esp;  // 00561471 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00561473 mov [esp+0x44], esp
    Push(c, 0x53B4E0u);  // 00561477 push 0x53B4E0
    Push(c, c.ebp);  // 0056147C push ebp
    Push(c, c.ebp);  // 0056147D push ebp
    Push(c, c.ebp);  // 0056147E push ebp
    Push(c, c.ebp);  // 0056147F push ebp
    W8(c.esp + 0xA0u, uint8_t(0x20u));  // 00561480 mov byte ptr [esp+0xA0], 0x20
    W8(c.esp + 0x37u, uint8_t(0x1u));  // 00561488 mov byte ptr [esp+0x37], 0x01
    W32(c.esp + 0x4Cu, 0x64u);  // 0056148D mov dword ptr [esp+0x4C], 0x64
    W32(c.eax, c.ecx);  // 00561495 mov [eax], ecx
    CallAt(c, 0x00565250, 0x0056149C);  // 00561497 call 0x00565250
    c.esp = c.esp + 0x24u;  // 0056149C add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 0056149F lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005614A3 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005614AD);  // 005614A8 call 0x0011D640
    Push(c, 0x805094u);  // 005614AD push 0x805094
    c.ecx = c.esp + 0x24u;  // 005614B2 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005614BB);  // 005614B6 call 0x0011EB50
    Push(c, c.ebp);  // 005614BB push ebp
    Push(c, c.ebp);  // 005614BC push ebp
    Push(c, c.ebp);  // 005614BD push ebp
    c.edx = c.esp + 0x2Cu;  // 005614BE lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 005614C2 push 0xD786B4C
    Push(c, c.edx);  // 005614C7 push edx
    W8(c.esp + 0x90u, uint8_t(0x21u));  // 005614C8 mov byte ptr [esp+0x90], 0x21
    CallAt(c, R32(0x9221C4u), 0x005614D6);  // 005614D0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005614D6 add esp, 0x14
    Push(c, 0x4u);  // 005614D9 push 0x04
    Push(c, 0x1u);  // 005614DB push 0x01
    c.ecx = c.esp + 0x58u;  // 005614DD lea ecx, [esp+0x58]
    c.esi = c.eax;  // 005614E1 mov esi, eax
    CallAt(c, 0x00015A90, 0x005614E8);  // 005614E3 call 0x00015A90
    c.ebx = R32(c.esp + 0x50u);  // 005614E8 mov ebx, [esp+0x50]
    c.ecx = c.esp + 0x20u;  // 005614EC lea ecx, [esp+0x20]
    W32(c.ebx, c.esi);  // 005614F0 mov [ebx], esi
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005614F2 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005614FC);  // 005614F7 call 0x0011D640
    Push(c, 0x80507Cu);  // 005614FC push 0x80507C
    c.ecx = c.esp + 0x24u;  // 00561501 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0056150A);  // 00561505 call 0x0011EB50
    Push(c, c.ebp);  // 0056150A push ebp
    Push(c, c.ebp);  // 0056150B push ebp
    Push(c, c.ebp);  // 0056150C push ebp
    c.eax = c.esp + 0x2Cu;  // 0056150D lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00561511 push 0xD786B4C
    Push(c, c.eax);  // 00561516 push eax
    W8(c.esp + 0x90u, uint8_t(0x22u));  // 00561517 mov byte ptr [esp+0x90], 0x22
    CallAt(c, R32(0x9221C4u), 0x00561525);  // 0056151F call [0x009221C4]
    c.esi = c.eax;  // 00561525 mov esi, eax
    c.eax = R32(c.esp + 0x6Cu);  // 00561527 mov eax, [esp+0x6C]
    c.esp = c.esp + 0x14u;  // 0056152B add esp, 0x14
    if (c.eax > 0x1u) {  // 00561531 jbe 0x00561538
        c.eax = c.ebx + 0x4u;  // 00561533 lea eax, [ebx+0x04]
        goto loc_0056154C;  // 00561536 jmp 0x0056154C
    }
    Push(c, 0x5u);  // 00561538 push 0x05
    Push(c, 0x2u);  // 0056153A push 0x02
    c.ecx = c.esp + 0x58u;  // 0056153C lea ecx, [esp+0x58]
    CallAt(c, 0x00015A90, 0x00561545);  // 00561540 call 0x00015A90
    c.eax = R32(c.esp + 0x50u);  // 00561545 mov eax, [esp+0x50]
    c.eax = c.eax + 0x4u;  // 00561549 add eax, 0x04
loc_0056154C:
    c.ecx = c.esp + 0x20u;  // 0056154C lea ecx, [esp+0x20]
    W32(c.eax, c.esi);  // 00561550 mov [eax], esi
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00561552 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x0056155C);  // 00561557 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0056155C mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00561563 jz 0x0056156A
        c.esi = c.eax + 0x4u;  // 00561565 lea esi, [eax+0x04]
        goto loc_0056156C;  // 00561568 jmp 0x0056156C
    }
    c.esi = 0u;  // 0056156A xor esi, esi
loc_0056156C:
    Push(c, 0x805124u);  // 0056156C push 0x805124
    c.ecx = c.esp + 0x1Cu;  // 00561571 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0056157A);  // 00561575 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 0056157A movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0x13u;  // 00561582 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 00561586 push ecx
    c.edx = c.esp + 0x2Cu;  // 00561587 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0056158B push edx
    c.ecx = c.esp + 0x28u;  // 0056158C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00561590 push ecx
    c.edx = c.esp + 0x28u;  // 00561591 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00561595 push edx
    Push(c, c.eax);  // 00561596 push eax
    c.eax = c.esp + 0x64u;  // 00561597 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0056159B push eax
    Push(c, c.ecx);  // 0056159C push ecx
    c.ecx = R32(c.esi);  // 0056159D mov ecx, [esi]
    c.eax = c.esp;  // 0056159F mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005615A1 mov [esp+0x50], esp
    Push(c, 0x173710u);  // 005615A5 push 0x173710
    Push(c, c.ebp);  // 005615AA push ebp
    Push(c, c.ebp);  // 005615AB push ebp
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005615AC movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005615B2 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, c.ebp);  // 005615BA push ebp
    Push(c, c.ebp);  // 005615BB push ebp
    W8(c.esp + 0xACu, uint8_t(0x23u));  // 005615BC mov byte ptr [esp+0xAC], 0x23
    W8(c.esp + 0x43u, uint8_t(0x1u));  // 005615C4 mov byte ptr [esp+0x43], 0x01
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005615C9 movss [esp+0x50], xmm0
    W32(c.esp + 0x4Cu, c.ebp);  // 005615CF mov [esp+0x4C], ebp
    W32(c.eax, c.ecx);  // 005615D3 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x005615DA);  // 005615D5 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 005615DA add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 005615DD lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005615E1 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005615EB);  // 005615E6 call 0x0011D640
    Push(c, 0x639E6AD3u);  // 005615EB push 0x639E6AD3
    Push(c, c.edi);  // 005615F0 push edi
    CallAt(c, R32(0x9221A4u), 0x005615F7);  // 005615F1 call [0x009221A4]
    Push(c, 0x40A00000u);  // 005615F7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00561601);  // 005615FC call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00561601 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 00561606 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0056160B jz 0x00561612
        c.eax = c.eax + 0x4u;  // 0056160D add eax, 0x04
        goto loc_00561614;  // 00561610 jmp 0x00561614
    }
    c.eax = 0u;  // 00561612 xor eax, eax
loc_00561614:
    c.esi = R32(c.eax);  // 00561614 mov esi, [eax]
    Push(c, 0x10u);  // 00561616 push 0x10
    CallAt(c, R32(0x922928u), 0x0056161E);  // 00561618 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056161E add esp, 0x04
    if (c.eax != c.ebp) {  // 00561623 jz 0x0056163E
        W32(c.eax, 0x7F4A1Cu);  // 00561625 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x54F330u);  // 0056162B mov dword ptr [eax+0x04], 0x54F330
        W32(c.eax + 0x8u, c.esi);  // 00561632 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 00561635 mov dword ptr [eax+0x0C], 0x01
        goto loc_00561640;  // 0056163C jmp 0x00561640
    }
    c.eax = 0u;  // 0056163E xor eax, eax
loc_00561640:
    Push(c, c.ebp);  // 00561640 push ebp
    Push(c, c.eax);  // 00561641 push eax
    Push(c, c.esi);  // 00561642 push esi
    Push(c, c.ebp);  // 00561643 push ebp
    Push(c, c.ebp);  // 00561644 push ebp
    Push(c, c.ebp);  // 00561645 push ebp
    CallAt(c, R32(0x92216Cu), 0x0056164C);  // 00561646 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0056164C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00561656);  // 00561651 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00561656 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 00561659 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0056165E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00561667);  // 00561662 call 0x0011EB50
    SetLow8(c.ebx, 0x24u);  // 00561667 mov bl, 0x24
    Push(c, 0x80505Cu);  // 00561669 push 0x80505C
    c.ecx = c.esp + 0x20u;  // 0056166E lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00561672 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x0056167E);  // 00561679 call 0x0011EB50
    Push(c, c.ebp);  // 0056167E push ebp
    Push(c, c.ebp);  // 0056167F push ebp
    c.edx = c.esp + 0x20u;  // 00561680 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00561684 push edx
    c.eax = c.esp + 0x28u;  // 00561685 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00561689 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x25u));  // 0056168A mov byte ptr [esp+0x8C], 0x25
    CallAt(c, R32(0x9221CCu), 0x00561698);  // 00561692 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00561698 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0056169E mov [esp+0x20], eax
    if (ua == ub) {  // 005616A2 jnz 0x005616A8
        W32(c.esp + 0x20u, c.ebp);  // 005616A4 mov [esp+0x20], ebp
    }
    c.esi = R32(0x921E04u);  // 005616A8 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 005616AE mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 005616B4 add esi, 0x884
    if (c.eax <= c.ebp) {  // 005616BC jnbe 0x005616C9
        Push(c, 0x4u);  // 005616BE push 0x04
        Push(c, 0x1u);  // 005616C0 push 0x01
        c.ecx = c.esi;  // 005616C2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005616C9);  // 005616C4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005616C9 mov esi, [esi]
    c.eax = R32(c.esi);  // 005616CB mov eax, [esi]
    c.ecx = c.esp + 0x20u;  // 005616CD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005616D1 push ecx
    Push(c, c.eax);  // 005616D2 push eax
    CallAt(c, R32(0x922688u), 0x005616D9);  // 005616D3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005616D9 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005616DC lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 005616E0 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x005616E9);  // 005616E4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005616E9 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005616ED mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005616F7);  // 005616F2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005616F7 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005616FC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00561705);  // 00561700 call 0x0011EB50
    SetLow8(c.ebx, 0x26u);  // 00561705 mov bl, 0x26
    Push(c, 0x80503Cu);  // 00561707 push 0x80503C
    c.ecx = c.esp + 0x20u;  // 0056170C lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00561710 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x0056171C);  // 00561717 call 0x0011EB50
    Push(c, c.ebp);  // 0056171C push ebp
    Push(c, c.ebp);  // 0056171D push ebp
    c.edx = c.esp + 0x20u;  // 0056171E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00561722 push edx
    c.eax = c.esp + 0x28u;  // 00561723 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00561727 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x27u));  // 00561728 mov byte ptr [esp+0x8C], 0x27
    CallAt(c, R32(0x9221CCu), 0x00561736);  // 00561730 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00561736 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0056173C mov [esp+0x20], eax
    if (ua == ub) {  // 00561740 jnz 0x00561746
        W32(c.esp + 0x20u, c.ebp);  // 00561742 mov [esp+0x20], ebp
    }
    c.ecx = R32(0x921E04u);  // 00561746 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 0056174C mov eax, [ecx+0x848]
    c.edx = c.esp + 0x20u;  // 00561752 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00561756 push edx
    Push(c, c.eax);  // 00561757 push eax
    CallAt(c, R32(0x922688u), 0x0056175E);  // 00561758 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0056175E add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00561761 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00561765 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x0056176E);  // 00561769 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0056176E lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00561772 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x0056177C);  // 00561777 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0056177C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00561781 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0056178A);  // 00561785 call 0x0011EB50
    SetLow8(c.ebx, 0x28u);  // 0056178A mov bl, 0x28
    Push(c, 0x805018u);  // 0056178C push 0x805018
    c.ecx = c.esp + 0x20u;  // 00561791 lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00561795 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x005617A1);  // 0056179C call 0x0011EB50
    Push(c, c.ebp);  // 005617A1 push ebp
    Push(c, c.ebp);  // 005617A2 push ebp
    c.eax = c.esp + 0x20u;  // 005617A3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005617A7 push eax
    c.ecx = c.esp + 0x28u;  // 005617A8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005617AC push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x29u));  // 005617AD mov byte ptr [esp+0x8C], 0x29
    CallAt(c, R32(0x9221CCu), 0x005617BB);  // 005617B5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005617BB add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 005617C1 mov [esp+0x20], eax
    if (ua == ub) {  // 005617C5 jnz 0x005617CB
        W32(c.esp + 0x20u, c.ebp);  // 005617C7 mov [esp+0x20], ebp
    }
    c.edx = R32(0x921E04u);  // 005617CB mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 005617D1 mov eax, [edx+0x860]
    c.ecx = c.esp + 0x20u;  // 005617D7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005617DB push ecx
    Push(c, c.eax);  // 005617DC push eax
    CallAt(c, R32(0x922688u), 0x005617E3);  // 005617DD call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005617E3 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005617E6 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 005617EA mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x005617F3);  // 005617EE call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005617F3 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005617F7 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00561801);  // 005617FC call 0x0011D640
    Push(c, 0x40400000u);  // 00561801 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0056180B);  // 00561806 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0056180B mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00561810 add esp, 0x04
    if (c.eax != c.ebp) {  // 00561815 jz 0x0056181C
        c.eax = c.eax + 0x4u;  // 00561817 add eax, 0x04
        goto loc_0056181E;  // 0056181A jmp 0x0056181E
    }
    c.eax = 0u;  // 0056181C xor eax, eax
loc_0056181E:
    c.eax = R32(c.eax);  // 0056181E mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00561820 push 0x5B5BA628
    Push(c, c.eax);  // 00561825 push eax
    CallAt(c, R32(0x9221A4u), 0x0056182C);  // 00561826 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0056182C add esp, 0x08
    Push(c, 0x802700u);  // 0056182F push 0x802700
    c.ecx = c.esp + 0x24u;  // 00561834 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0056183D);  // 00561838 call 0x0011EB50
    Push(c, c.ebp);  // 0056183D push ebp
    Push(c, c.ebp);  // 0056183E push ebp
    Push(c, c.ebp);  // 0056183F push ebp
    c.edx = c.esp + 0x2Cu;  // 00561840 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00561844 push 0xD786B4C
    Push(c, c.edx);  // 00561849 push edx
    W8(c.esp + 0x90u, uint8_t(0x2Au));  // 0056184A mov byte ptr [esp+0x90], 0x2A
    CallAt(c, R32(0x9221C4u), 0x00561858);  // 00561852 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00561858 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0056185B lea ecx, [esp+0x20]
    c.esi = c.eax;  // 0056185F mov esi, eax
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00561861 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x0056186B);  // 00561866 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0056186B mov eax, [0x00921E04]
    Push(c, 0x802700u);  // 00561870 push 0x802700
    c.ecx = c.esp + 0x24u;  // 00561875 lea ecx, [esp+0x24]
    W8(c.eax + 0x96Du, uint8_t(0x0u));  // 00561879 mov byte ptr [eax+0x96D], 0x00
    CallAt(c, 0x0011EB50, 0x00561885);  // 00561880 call 0x0011EB50
    Push(c, c.ebp);  // 00561885 push ebp
    Push(c, c.ebp);  // 00561886 push ebp
    Push(c, c.ebp);  // 00561887 push ebp
    c.ecx = c.esp + 0x2Cu;  // 00561888 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0056188C push 0xD786B4C
    Push(c, c.ecx);  // 00561891 push ecx
    W8(c.esp + 0x90u, uint8_t(0x2Bu));  // 00561892 mov byte ptr [esp+0x90], 0x2B
    CallAt(c, R32(0x9221C4u), 0x005618A0);  // 0056189A call [0x009221C4]
    Push(c, c.eax);  // 005618A0 push eax
    CallAt(c, R32(0x92259Cu), 0x005618A7);  // 005618A1 call [0x0092259C]
    c.esp = c.esp + 0x18u;  // 005618A7 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 005618AA lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005618AE mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x005618B8);  // 005618B3 call 0x0011D640
    Push(c, 0xCu);  // 005618B8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005618C0);  // 005618BA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005618C0 add esp, 0x04
    if (c.eax != c.ebp) {  // 005618C5 jz 0x005618D9
        W32(c.eax, 0x7F5BA0u);  // 005618C7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x548590u);  // 005618CD mov dword ptr [eax+0x04], 0x548590
        W32(c.eax + 0x8u, c.esi);  // 005618D4 mov [eax+0x08], esi
        goto loc_005618DB;  // 005618D7 jmp 0x005618DB
    }
    c.eax = 0u;  // 005618D9 xor eax, eax
loc_005618DB:
    Push(c, c.ebp);  // 005618DB push ebp
    Push(c, c.eax);  // 005618DC push eax
    Push(c, c.esi);  // 005618DD push esi
    Push(c, c.ebp);  // 005618DE push ebp
    Push(c, c.ebp);  // 005618DF push ebp
    Push(c, c.ebp);  // 005618E0 push ebp
    CallAt(c, R32(0x92216Cu), 0x005618E7);  // 005618E1 call [0x0092216C]
    Push(c, 0xCu);  // 005618E7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005618EF);  // 005618E9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005618EF add esp, 0x1C
    if (c.eax != c.ebp) {  // 005618F4 jz 0x00561908
        W32(c.eax, 0x7F5BA0u);  // 005618F6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5343B0u);  // 005618FC mov dword ptr [eax+0x04], 0x5343B0
        W32(c.eax + 0x8u, c.esi);  // 00561903 mov [eax+0x08], esi
        goto loc_0056190A;  // 00561906 jmp 0x0056190A
    }
    c.eax = 0u;  // 00561908 xor eax, eax
loc_0056190A:
    Push(c, c.ebp);  // 0056190A push ebp
    Push(c, c.eax);  // 0056190B push eax
    Push(c, c.esi);  // 0056190C push esi
    Push(c, c.ebp);  // 0056190D push ebp
    Push(c, c.ebp);  // 0056190E push ebp
    Push(c, c.ebp);  // 0056190F push ebp
    CallAt(c, R32(0x92216Cu), 0x00561916);  // 00561910 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00561916 add esp, 0x14
    c.eax = c.esp;  // 00561919 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0056191B mov [esp+0x38], esp
    Push(c, c.ecx);  // 0056191F push ecx
    W32(c.eax, 0x14u);  // 00561920 mov dword ptr [eax], 0x14
    c.eax = c.esp;  // 00561926 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00561928 mov [esp+0x3C], esp
    W32(c.eax, 0x16u);  // 0056192C mov dword ptr [eax], 0x16
    CallAt(c, 0x00537B20, 0x00561937);  // 00561932 call 0x00537B20
    c.eax = R32(0x921E04u);  // 00561937 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0056193C add esp, 0x08
    if (c.eax != c.ebp) {  // 00561941 jz 0x00561948
        c.ecx = c.eax + 0x4u;  // 00561943 lea ecx, [eax+0x04]
        goto loc_0056194A;  // 00561946 jmp 0x0056194A
    }
    c.ecx = 0u;  // 00561948 xor ecx, ecx
loc_0056194A:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0056194A movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.ecx);  // 00561952 mov esi, [ecx]
    Push(c, 0x18u);  // 00561954 push 0x18
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00561956 movss [esp+0x2C], xmm0
    c.edi = c.eax + 0x8C0u;  // 0056195C lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00561968);  // 00561962 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00561968 add esp, 0x04
    if (c.eax != c.ebp) {  // 0056196D jz 0x00561994
        c.ecx = R32(c.esp + 0x28u);  // 0056196F mov ecx, [esp+0x28]
        W32(c.eax, 0x8023D4u);  // 00561973 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00561979 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00561980 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00561983 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00561985 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x4u);  // 00561988 mov dword ptr [eax+0x10], 0x04
        W32(c.eax + 0x14u, c.ecx);  // 0056198F mov [eax+0x14], ecx
        goto loc_00561996;  // 00561992 jmp 0x00561996
    }
    c.eax = 0u;  // 00561994 xor eax, eax
loc_00561996:
    Push(c, c.ebp);  // 00561996 push ebp
    Push(c, c.eax);  // 00561997 push eax
    Push(c, c.esi);  // 00561998 push esi
    Push(c, c.ebp);  // 00561999 push ebp
    Push(c, c.ebp);  // 0056199A push ebp
    Push(c, c.ebp);  // 0056199B push ebp
    CallAt(c, R32(0x92216Cu), 0x005619A2);  // 0056199C call [0x0092216C]
    Push(c, 0x14u);  // 005619A2 push 0x14
    CallAt(c, R32(0x922928u), 0x005619AA);  // 005619A4 call [0x00922928]
    c.esi = R32(c.esp + 0x30u);  // 005619AA mov esi, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 005619AE add esp, 0x1C
    if (c.eax != c.ebp) {  // 005619B3 jz 0x005619D2
        W32(c.eax, 0x8023C8u);  // 005619B5 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 005619BB mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.esi);  // 005619C2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 005619C5 mov dword ptr [eax+0x0C], 0x01
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 005619CC mov byte ptr [eax+0x10], 0x00
        goto loc_005619D4;  // 005619D0 jmp 0x005619D4
    }
    c.eax = 0u;  // 005619D2 xor eax, eax
loc_005619D4:
    Push(c, c.ebp);  // 005619D4 push ebp
    Push(c, c.eax);  // 005619D5 push eax
    Push(c, c.esi);  // 005619D6 push esi
    Push(c, c.ebp);  // 005619D7 push ebp
    Push(c, c.ebp);  // 005619D8 push ebp
    Push(c, c.ebp);  // 005619D9 push ebp
    CallAt(c, R32(0x92216Cu), 0x005619E0);  // 005619DA call [0x0092216C]
    Push(c, 0x639E6AD3u);  // 005619E0 push 0x639E6AD3
    Push(c, c.esi);  // 005619E5 push esi
    CallAt(c, R32(0x9221A4u), 0x005619EC);  // 005619E6 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 005619EC mov eax, [0x00921E04]
    c.esp = c.esp + 0x20u;  // 005619F1 add esp, 0x20
    if (c.eax != c.ebp) {  // 005619F6 jz 0x005619FD
        c.esi = c.eax + 0x4u;  // 005619F8 lea esi, [eax+0x04]
        goto loc_005619FF;  // 005619FB jmp 0x005619FF
    }
    c.esi = 0u;  // 005619FD xor esi, esi
loc_005619FF:
    Push(c, 0x805124u);  // 005619FF push 0x805124
    c.ecx = c.esp + 0x1Cu;  // 00561A04 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00561A0D);  // 00561A08 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 00561A0D movss xmm0, dword ptr [0x0083ECE8]
    c.edx = c.esp + 0x13u;  // 00561A15 lea edx, [esp+0x13]
    Push(c, c.edx);  // 00561A19 push edx
    c.ecx = c.esp + 0x2Cu;  // 00561A1A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00561A1E push ecx
    c.edx = c.esp + 0x28u;  // 00561A1F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00561A23 push edx
    c.ecx = c.esp + 0x28u;  // 00561A24 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00561A28 push ecx
    Push(c, c.eax);  // 00561A29 push eax
    c.edx = c.esp + 0x4Cu;  // 00561A2A lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00561A2E push edx
    Push(c, c.ecx);  // 00561A2F push ecx
    c.ecx = R32(c.esi);  // 00561A30 mov ecx, [esi]
    c.eax = c.esp;  // 00561A32 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00561A34 mov [esp+0x50], esp
    Push(c, 0x173710u);  // 00561A38 push 0x173710
    Push(c, c.ebp);  // 00561A3D push ebp
    Push(c, c.ebp);  // 00561A3E push ebp
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00561A3F movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00561A45 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, c.ebp);  // 00561A4D push ebp
    Push(c, c.ebp);  // 00561A4E push ebp
    W8(c.esp + 0xACu, uint8_t(0x2Cu));  // 00561A4F mov byte ptr [esp+0xAC], 0x2C
    W8(c.esp + 0x43u, uint8_t(0x1u));  // 00561A57 mov byte ptr [esp+0x43], 0x01
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00561A5C movss [esp+0x50], xmm0
    W32(c.esp + 0x4Cu, c.ebp);  // 00561A62 mov [esp+0x4C], ebp
    W32(c.eax, c.ecx);  // 00561A66 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00561A6D);  // 00561A68 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00561A6D add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 00561A70 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00561A74 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00561A7E);  // 00561A79 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00561A7E mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00561A85 jz 0x00561A8C
        c.eax = c.eax + 0x4u;  // 00561A87 add eax, 0x04
        goto loc_00561A8E;  // 00561A8A jmp 0x00561A8E
    }
    c.eax = 0u;  // 00561A8C xor eax, eax
loc_00561A8E:
    c.esi = R32(c.eax);  // 00561A8E mov esi, [eax]
    Push(c, 0x10u);  // 00561A90 push 0x10
    CallAt(c, R32(0x922928u), 0x00561A98);  // 00561A92 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00561A98 add esp, 0x04
    if (c.eax != c.ebp) {  // 00561A9D jz 0x00561AB4
        W32(c.eax, 0x7F4A1Cu);  // 00561A9F mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x54F330u);  // 00561AA5 mov dword ptr [eax+0x04], 0x54F330
        W32(c.eax + 0x8u, c.esi);  // 00561AAC mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00561AAF mov [eax+0x0C], ebp
        goto loc_00561AB6;  // 00561AB2 jmp 0x00561AB6
    }
    c.eax = 0u;  // 00561AB4 xor eax, eax
loc_00561AB6:
    Push(c, c.ebp);  // 00561AB6 push ebp
    Push(c, c.eax);  // 00561AB7 push eax
    Push(c, c.esi);  // 00561AB8 push esi
    Push(c, c.ebp);  // 00561AB9 push ebp
    Push(c, c.ebp);  // 00561ABA push ebp
    Push(c, c.ebp);  // 00561ABB push ebp
    CallAt(c, R32(0x92216Cu), 0x00561AC2);  // 00561ABC call [0x0092216C]
    Push(c, 0x40A00000u);  // 00561AC2 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00561ACC);  // 00561AC7 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00561ACC add esp, 0x1C
    Push(c, 0x82DDA8u);  // 00561ACF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00561AD4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00561ADD);  // 00561AD8 call 0x0011EB50
    SetLow8(c.ebx, 0x2Du);  // 00561ADD mov bl, 0x2D
    Push(c, 0x802A90u);  // 00561ADF push 0x802A90
    c.ecx = c.esp + 0x20u;  // 00561AE4 lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00561AE8 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x00561AF4);  // 00561AEF call 0x0011EB50
    Push(c, c.ebp);  // 00561AF4 push ebp
    Push(c, c.ebp);  // 00561AF5 push ebp
    c.edx = c.esp + 0x20u;  // 00561AF6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00561AFA push edx
    c.eax = c.esp + 0x28u;  // 00561AFB lea eax, [esp+0x28]
    Push(c, c.eax);  // 00561AFF push eax
    W8(c.esp + 0x8Cu, uint8_t(0x2Eu));  // 00561B00 mov byte ptr [esp+0x8C], 0x2E
    CallAt(c, R32(0x9221CCu), 0x00561B0E);  // 00561B08 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00561B0E add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 00561B14 mov [esp+0x20], eax
    if (ua == ub) {  // 00561B18 jnz 0x00561B1E
        W32(c.esp + 0x20u, c.ebp);  // 00561B1A mov [esp+0x20], ebp
    }
    c.ecx = R32(0x921E04u);  // 00561B1E mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x860u);  // 00561B24 mov eax, [ecx+0x860]
    c.edx = c.esp + 0x20u;  // 00561B2A lea edx, [esp+0x20]
    Push(c, c.edx);  // 00561B2E push edx
    Push(c, c.eax);  // 00561B2F push eax
    CallAt(c, R32(0x922688u), 0x00561B36);  // 00561B30 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00561B36 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00561B39 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00561B3D mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00561B46);  // 00561B41 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00561B46 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00561B4A mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00561B54);  // 00561B4F call 0x0011D640
    Push(c, c.ecx);  // 00561B54 push ecx
    c.eax = c.esp;  // 00561B55 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00561B57 mov [esp+0x38], esp
    Push(c, c.ecx);  // 00561B5B push ecx
    W32(c.eax, 0x14u);  // 00561B5C mov dword ptr [eax], 0x14
    c.eax = c.esp;  // 00561B62 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00561B64 mov [esp+0x3C], esp
    W32(c.eax, 0x1Eu);  // 00561B68 mov dword ptr [eax], 0x1E
    CallAt(c, 0x00537B20, 0x00561B73);  // 00561B6E call 0x00537B20
    c.eax = R32(0x921E04u);  // 00561B73 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00561B78 add esp, 0x08
    if (c.eax != c.ebp) {  // 00561B7D jz 0x00561B84
        c.eax = c.eax + 0x4u;  // 00561B7F add eax, 0x04
        goto loc_00561B86;  // 00561B82 jmp 0x00561B86
    }
    c.eax = 0u;  // 00561B84 xor eax, eax
loc_00561B86:
    c.eax = R32(c.eax);  // 00561B86 mov eax, [eax]
    Push(c, 0x2D105F2Cu);  // 00561B88 push 0x2D105F2C
    Push(c, c.eax);  // 00561B8D push eax
    CallAt(c, R32(0x9221A4u), 0x00561B94);  // 00561B8E call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00561B94 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00561B99 add esp, 0x08
    if (c.eax != c.ebp) {  // 00561B9E jz 0x00561BA5
        c.ecx = c.eax + 0x4u;  // 00561BA0 lea ecx, [eax+0x04]
        goto loc_00561BA7;  // 00561BA3 jmp 0x00561BA7
    }
    c.ecx = 0u;  // 00561BA5 xor ecx, ecx
loc_00561BA7:
    c.eax = 0x5BD86D7Cu;  // 00561BA7 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 00561BAC push eax
    Push(c, c.ecx);  // 00561BAD push ecx
    c.ecx = R32(c.ecx);  // 00561BAE mov ecx, [ecx]
    c.eax = c.esp;  // 00561BB0 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00561BB2 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00561BB6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00561BBD);  // 00561BB8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00561BBD add esp, 0x08
    Push(c, 0x82DDA8u);  // 00561BC0 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00561BC5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00561BCE);  // 00561BC9 call 0x0011EB50
    SetLow8(c.ebx, 0x2Fu);  // 00561BCE mov bl, 0x2F
    Push(c, 0x804FF8u);  // 00561BD0 push 0x804FF8
    c.ecx = c.esp + 0x24u;  // 00561BD5 lea ecx, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00561BD9 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x00561BE5);  // 00561BE0 call 0x0011EB50
    Push(c, c.ebp);  // 00561BE5 push ebp
    Push(c, c.ebp);  // 00561BE6 push ebp
    c.edx = c.esp + 0x24u;  // 00561BE7 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00561BEB push edx
    c.eax = c.esp + 0x2Cu;  // 00561BEC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00561BF0 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x30u));  // 00561BF1 mov byte ptr [esp+0x8C], 0x30
    CallAt(c, R32(0x9221CCu), 0x00561BFF);  // 00561BF9 call [0x009221CC]
    c.edi = c.eax;  // 00561BFF mov edi, eax
    c.esp = c.esp + 0x10u;  // 00561C01 add esp, 0x10
    zf = c.edi == 0xFFFFFFFFu;  // 00561C04 cmp edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x20u;  // 00561C07 lea ecx, [esp+0x20]
    if (zf) c.edi = c.ebp;  // 00561C0B cmovz edi, ebp
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00561C0E mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00561C17);  // 00561C12 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00561C17 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00561C1B mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00561C25);  // 00561C20 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00561C25 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00561C2A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00561C33);  // 00561C2E call 0x0011EB50
    SetLow8(c.ebx, 0x31u);  // 00561C33 mov bl, 0x31
    Push(c, 0x804FE0u);  // 00561C35 push 0x804FE0
    c.ecx = c.esp + 0x24u;  // 00561C3A lea ecx, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00561C3E mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x00561C4A);  // 00561C45 call 0x0011EB50
    Push(c, c.ebp);  // 00561C4A push ebp
    Push(c, c.ebp);  // 00561C4B push ebp
    c.ecx = c.esp + 0x24u;  // 00561C4C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00561C50 push ecx
    c.edx = c.esp + 0x2Cu;  // 00561C51 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00561C55 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x32u));  // 00561C56 mov byte ptr [esp+0x8C], 0x32
    CallAt(c, R32(0x9221CCu), 0x00561C64);  // 00561C5E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00561C64 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00561C6A mov [esp+0x14], eax
    if (ua == ub) {  // 00561C6E jnz 0x00561C74
        W32(c.esp + 0x14u, c.ebp);  // 00561C70 mov [esp+0x14], ebp
    }
    c.ecx = c.esp + 0x20u;  // 00561C74 lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00561C78 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00561C81);  // 00561C7C call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00561C81 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00561C85 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x00561C8F);  // 00561C8A call 0x0011D640
    c.eax = R32(0x921E04u);  // 00561C8F mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x86Cu);  // 00561C94 mov esi, [eax+0x86C]
    Push(c, 0x18u);  // 00561C9A push 0x18
    CallAt(c, R32(0x922928u), 0x00561CA2);  // 00561C9C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00561CA2 add esp, 0x04
    if (c.eax != c.ebp) {  // 00561CA7 jz 0x00561CD0
        c.ecx = R32(c.esp + 0x14u);  // 00561CA9 mov ecx, [esp+0x14]
        W32(c.eax, 0x8023E0u);  // 00561CAD mov dword ptr [eax], 0x8023E0
        W32(c.eax + 0x4u, 0x531C60u);  // 00561CB3 mov dword ptr [eax+0x04], 0x531C60
        W32(c.eax + 0x8u, c.esi);  // 00561CBA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00561CBD mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x1000u);  // 00561CC0 mov dword ptr [eax+0x10], 0x1000
        W32(c.eax + 0x14u, 0x19u);  // 00561CC7 mov dword ptr [eax+0x14], 0x19
        goto loc_00561CD2;  // 00561CCE jmp 0x00561CD2
    }
    c.eax = 0u;  // 00561CD0 xor eax, eax
loc_00561CD2:
    Push(c, c.ebp);  // 00561CD2 push ebp
    Push(c, c.eax);  // 00561CD3 push eax
    Push(c, c.esi);  // 00561CD4 push esi
    Push(c, c.ebp);  // 00561CD5 push ebp
    Push(c, c.ebp);  // 00561CD6 push ebp
    Push(c, c.ebp);  // 00561CD7 push ebp
    CallAt(c, R32(0x92216Cu), 0x00561CDE);  // 00561CD8 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00561CDE add esp, 0x14
    c.eax = c.esp;  // 00561CE1 mov eax, esp
    W32(c.eax, 0x19u);  // 00561CE3 mov dword ptr [eax], 0x19
    W32(c.esp + 0x38u, c.esp);  // 00561CE9 mov [esp+0x38], esp
    Push(c, c.ecx);  // 00561CED push ecx
    c.eax = c.esp;  // 00561CEE mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00561CF0 mov [esp+0x3C], esp
    W32(c.eax, 0x1000u);  // 00561CF4 mov dword ptr [eax], 0x1000
    c.edx = R32(0x921E04u);  // 00561CFA mov edx, [0x00921E04]
    Push(c, c.edi);  // 00561D00 push edi
    Push(c, c.ecx);  // 00561D01 push ecx
    c.ecx = R32(c.edx + 0x894u);  // 00561D02 mov ecx, [edx+0x894]
    c.eax = c.esp;  // 00561D08 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00561D0A mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 00561D0E mov [eax], ecx
    CallAt(c, 0x00531C60, 0x00561D15);  // 00561D10 call 0x00531C60
    c.edx = R32(0x921E04u);  // 00561D15 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x86Cu);  // 00561D1B mov eax, [edx+0x86C]
    Push(c, 0x8B10F44Du);  // 00561D21 push 0x8B10F44D
    Push(c, c.eax);  // 00561D26 push eax
    CallAt(c, R32(0x9221A4u), 0x00561D2D);  // 00561D27 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00561D2D mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x894u);  // 00561D32 mov eax, [eax+0x894]
    Push(c, 0x8B10F44Du);  // 00561D38 push 0x8B10F44D
    Push(c, c.eax);  // 00561D3D push eax
    CallAt(c, R32(0x9221A4u), 0x00561D44);  // 00561D3E call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 00561D44 add esp, 0x20
    CallAt(c, 0x00552020, 0x00561D4C);  // 00561D47 call 0x00552020
    c.eax = R32(0x921E04u);  // 00561D4C mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00561D53 jz 0x00561D5A
        c.eax = c.eax + 0x4u;  // 00561D55 add eax, 0x04
        goto loc_00561D5C;  // 00561D58 jmp 0x00561D5C
    }
    c.eax = 0u;  // 00561D5A xor eax, eax
loc_00561D5C:
    c.eax = R32(c.eax);  // 00561D5C mov eax, [eax]
    Push(c, 0xE0B1A1C5u);  // 00561D5E push 0xE0B1A1C5
    Push(c, c.eax);  // 00561D63 push eax
    CallAt(c, R32(0x9221A4u), 0x00561D6A);  // 00561D64 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00561D6A add esp, 0x08
    W32(c.esp + 0x44u, c.ebp);  // 00561D6D mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 00561D71 mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 00561D75 mov [esp+0x4C], ebp
    SetLow8(c.ebx, 0x33u);  // 00561D79 mov bl, 0x33
    Push(c, 0x83208Cu);  // 00561D7B push 0x83208C
    c.ecx = c.esp + 0x24u;  // 00561D80 lea ecx, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00561D84 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011EB50, 0x00561D90);  // 00561D8B call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 00561D90 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00561D94 push ecx
    c.edx = c.esp + 0x48u;  // 00561D95 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00561D99 push edx
    W8(c.esp + 0x84u, uint8_t(0x34u));  // 00561D9A mov byte ptr [esp+0x84], 0x34
    CallAt(c, R32(0x9223D0u), 0x00561DA8);  // 00561DA2 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00561DA8 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00561DAB lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00561DAF mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00561DB8);  // 00561DB3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 00561DB8 mov ecx, [esp+0x4C]
    c.eax = 0u;  // 00561DBC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00561DC0 setnle al
    if (c.eax == c.ebp) goto loc_00561EC8;  // 00561DC5 jz 0x00561EC8
    c.edi = 0u;  // 00561DCB xor edi, edi
    c.esi = 0x1u;  // 00561DCD mov esi, 0x01
loc_00561DD2:
    c.ebx = c.esi - 0x1u;  // 00561DD2 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00561DD7 jnb 0x00561DE1
        c.eax = R32(c.esp + 0x44u);  // 00561DD9 mov eax, [esp+0x44]
        c.eax = c.eax + c.edi;  // 00561DDD add eax, edi
        goto loc_00561DF6;  // 00561DDF jmp 0x00561DF6
    }
    c.ecx = c.esi + 0x3u;  // 00561DE1 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00561DE4 push ecx
    Push(c, c.esi);  // 00561DE5 push esi
    c.ecx = c.esp + 0x4Cu;  // 00561DE6 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00561DEF);  // 00561DEA call 0x00015A90
    c.edx = R32(c.esp + 0x44u);  // 00561DEF mov edx, [esp+0x44]
    c.eax = c.edx + c.edi * 1;  // 00561DF3 lea eax, [edx+edi*1]
loc_00561DF6:
    c.edx = R32(0x921E04u);  // 00561DF6 mov edx, [0x00921E04]
    c.edx = R32(c.edx + 0x7F8u);  // 00561DFC mov edx, [edx+0x7F8]
    Push(c, c.ecx);  // 00561E02 push ecx
    c.ecx = c.esp;  // 00561E03 mov ecx, esp
    W32(c.ecx, c.edx);  // 00561E05 mov [ecx], edx
    c.eax = R32(c.eax);  // 00561E07 mov eax, [eax]
    Push(c, c.eax);  // 00561E09 push eax
    CallAt(c, R32(0x922D74u), 0x00561E10);  // 00561E0A call [0x00922D74]
    c.eax = R32(c.esp + 0x54u);  // 00561E10 mov eax, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 00561E14 add esp, 0x08
    if (c.ebx < c.eax) {  // 00561E19 jnb 0x00561E24
        c.ecx = R32(c.esp + 0x44u);  // 00561E1B mov ecx, [esp+0x44]
        c.eax = c.ecx + c.edi * 1;  // 00561E1F lea eax, [ecx+edi*1]
        goto loc_00561E38;  // 00561E22 jmp 0x00561E38
    }
    c.edx = c.esi + 0x3u;  // 00561E24 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00561E27 push edx
    Push(c, c.esi);  // 00561E28 push esi
    c.ecx = c.esp + 0x4Cu;  // 00561E29 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00561E32);  // 00561E2D call 0x00015A90
    c.eax = R32(c.esp + 0x44u);  // 00561E32 mov eax, [esp+0x44]
    c.eax = c.eax + c.edi;  // 00561E36 add eax, edi
loc_00561E38:
    c.ecx = R32(c.eax);  // 00561E38 mov ecx, [eax]
    Push(c, c.ebp);  // 00561E3A push ebp
    Push(c, c.ecx);  // 00561E3B push ecx
    CallAt(c, R32(0x922D14u), 0x00561E42);  // 00561E3C call [0x00922D14]
    c.eax = R32(c.esp + 0x54u);  // 00561E42 mov eax, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 00561E46 add esp, 0x08
    if (c.ebx < c.eax) {  // 00561E4B jnb 0x00561E56
        c.edx = R32(c.esp + 0x44u);  // 00561E4D mov edx, [esp+0x44]
        c.eax = c.edx + c.edi * 1;  // 00561E51 lea eax, [edx+edi*1]
        goto loc_00561E6B;  // 00561E54 jmp 0x00561E6B
    }
    c.eax = c.esi + 0x3u;  // 00561E56 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00561E59 push eax
    Push(c, c.esi);  // 00561E5A push esi
    c.ecx = c.esp + 0x4Cu;  // 00561E5B lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00561E64);  // 00561E5F call 0x00015A90
    c.ecx = R32(c.esp + 0x44u);  // 00561E64 mov ecx, [esp+0x44]
    c.eax = c.ecx + c.edi * 1;  // 00561E68 lea eax, [ecx+edi*1]
loc_00561E6B:
    c.edx = R32(c.eax);  // 00561E6B mov edx, [eax]
    Push(c, c.ebp);  // 00561E6D push ebp
    Push(c, c.edx);  // 00561E6E push edx
    CallAt(c, R32(0x922E0Cu), 0x00561E75);  // 00561E6F call [0x00922E0C]
    c.eax = R32(c.esp + 0x54u);  // 00561E75 mov eax, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 00561E79 add esp, 0x08
    if (c.ebx < c.eax) {  // 00561E7E jnb 0x00561E88
        c.eax = R32(c.esp + 0x44u);  // 00561E80 mov eax, [esp+0x44]
        c.eax = c.eax + c.edi;  // 00561E84 add eax, edi
        goto loc_00561E9D;  // 00561E86 jmp 0x00561E9D
    }
    c.ecx = c.esi + 0x3u;  // 00561E88 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00561E8B push ecx
    Push(c, c.esi);  // 00561E8C push esi
    c.ecx = c.esp + 0x4Cu;  // 00561E8D lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00561E96);  // 00561E91 call 0x00015A90
    c.edx = R32(c.esp + 0x44u);  // 00561E96 mov edx, [esp+0x44]
    c.eax = c.edx + c.edi * 1;  // 00561E9A lea eax, [edx+edi*1]
loc_00561E9D:
    c.eax = R32(c.eax);  // 00561E9D mov eax, [eax]
    Push(c, c.ebp);  // 00561E9F push ebp
    Push(c, c.ebp);  // 00561EA0 push ebp
    Push(c, c.ebp);  // 00561EA1 push ebp
    Push(c, c.eax);  // 00561EA2 push eax
    CallAt(c, R32(0x9223A0u), 0x00561EA9);  // 00561EA3 call [0x009223A0]
    c.ecx = R32(c.esp + 0x5Cu);  // 00561EA9 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x10u;  // 00561EAD add esp, 0x10
    c.esi = c.esi + 1u;  // 00561EB0 inc esi
    c.edx = 0u;  // 00561EB1 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00561EB3 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00561EB6 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00561EBB setl dl
    c.eax = c.edx;  // 00561EBE mov eax, edx
    if (c.eax != c.ebp) goto loc_00561DD2;  // 00561EC2 jnz 0x00561DD2
loc_00561EC8:
    Push(c, c.ecx);  // 00561EC8 push ecx
    c.ecx = R32(0x921E04u);  // 00561EC9 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x86Cu);  // 00561ECF mov edx, [ecx+0x86C]
    c.eax = c.esp;  // 00561ED5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00561ED7 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00561EDB mov [eax], edx
    CallAt(c, 0x005405D0, 0x00561EE2);  // 00561EDD call 0x005405D0
    c.eax = R32(0x921E04u);  // 00561EE2 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x86Cu);  // 00561EE7 mov eax, [eax+0x86C]
    Push(c, 0xC1165808u);  // 00561EED push 0xC1165808
    Push(c, 0xC1165808u);  // 00561EF2 push 0xC1165808
    Push(c, 0xC1165808u);  // 00561EF7 push 0xC1165808
    Push(c, c.eax);  // 00561EFC push eax
    CallAt(c, R32(0x922710u), 0x00561F03);  // 00561EFD call [0x00922710]
    c.eax = R32(0x921E04u);  // 00561F03 mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00561F08 add esp, 0x14
    if (c.eax != c.ebp) {  // 00561F0D jz 0x00561F14
        c.ecx = c.eax + 0x4u;  // 00561F0F lea ecx, [eax+0x04]
        goto loc_00561F16;  // 00561F12 jmp 0x00561F16
    }
    c.ecx = 0u;  // 00561F14 xor ecx, ecx
loc_00561F16:
    LoadSS(c, 0, R32(0x83EB20u));  // 00561F16 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx);  // 00561F1E mov esi, [ecx]
    Push(c, 0x18u);  // 00561F20 push 0x18
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00561F22 movss [esp+0x2C], xmm0
    c.edi = c.eax + 0x8C0u;  // 00561F28 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00561F34);  // 00561F2E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00561F34 add esp, 0x04
    if (c.eax != c.ebp) {  // 00561F39 jz 0x00561F60
        c.edx = R32(c.esp + 0x28u);  // 00561F3B mov edx, [esp+0x28]
        W32(c.eax, 0x8023D4u);  // 00561F3F mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00561F45 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00561F4C mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00561F4F mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00561F51 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x6u);  // 00561F54 mov dword ptr [eax+0x10], 0x06
        W32(c.eax + 0x14u, c.edx);  // 00561F5B mov [eax+0x14], edx
        goto loc_00561F62;  // 00561F5E jmp 0x00561F62
    }
    c.eax = 0u;  // 00561F60 xor eax, eax
loc_00561F62:
    Push(c, c.ebp);  // 00561F62 push ebp
    Push(c, c.eax);  // 00561F63 push eax
    Push(c, c.esi);  // 00561F64 push esi
    Push(c, c.ebp);  // 00561F65 push ebp
    Push(c, c.ebp);  // 00561F66 push ebp
    Push(c, c.ebp);  // 00561F67 push ebp
    CallAt(c, R32(0x92216Cu), 0x00561F6E);  // 00561F68 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00561F6E mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00561F73 add esp, 0x18
    if (c.eax != c.ebp) {  // 00561F78 jz 0x00561F7F
        c.eax = c.eax + 0x4u;  // 00561F7A add eax, 0x04
        goto loc_00561F81;  // 00561F7D jmp 0x00561F81
    }
    c.eax = 0u;  // 00561F7F xor eax, eax
loc_00561F81:
    c.eax = R32(c.eax);  // 00561F81 mov eax, [eax]
    Push(c, 0x4FFB5781u);  // 00561F83 push 0x4FFB5781
    Push(c, c.eax);  // 00561F88 push eax
    CallAt(c, R32(0x9221A4u), 0x00561F8F);  // 00561F89 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00561F8F mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00561F94 add esp, 0x08
    if (c.eax != c.ebp) {  // 00561F99 jz 0x00561FA0
        c.eax = c.eax + 0x4u;  // 00561F9B add eax, 0x04
        goto loc_00561FA2;  // 00561F9E jmp 0x00561FA2
    }
    c.eax = 0u;  // 00561FA0 xor eax, eax
loc_00561FA2:
    c.eax = R32(c.eax);  // 00561FA2 mov eax, [eax]
    Push(c, 0xC71D5D97u);  // 00561FA4 push 0xC71D5D97
    Push(c, c.eax);  // 00561FA9 push eax
    CallAt(c, R32(0x9221A4u), 0x00561FB0);  // 00561FAA call [0x009221A4]
    Push(c, 0x40000000u);  // 00561FB0 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00561FBA);  // 00561FB5 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00561FBA mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8C4u)));  // 00561FBF mov cl, byte ptr [eax+0x8C4]
    c.esp = c.esp + 0xCu;  // 00561FC5 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_0056200E;  // 00561FCA jnz 0x0056200E
    c.eax = R32(c.eax + 0x4u);  // 00561FCC mov eax, [eax+0x04]
    Push(c, 0x2D297AA6u);  // 00561FCF push 0x2D297AA6
    Push(c, c.eax);  // 00561FD4 push eax
    CallAt(c, R32(0x9221A4u), 0x00561FDB);  // 00561FD5 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00561FDB mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00561FE0 add esp, 0x08
    if (c.eax != c.ebp) {  // 00561FE5 jz 0x00561FEC
        c.eax = c.eax + 0x4u;  // 00561FE7 add eax, 0x04
        goto loc_00561FEE;  // 00561FEA jmp 0x00561FEE
    }
    c.eax = 0u;  // 00561FEC xor eax, eax
loc_00561FEE:
    c.eax = R32(c.eax);  // 00561FEE mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00561FF0 push 0x5B5BA628
    Push(c, c.eax);  // 00561FF5 push eax
    CallAt(c, R32(0x9221A4u), 0x00561FFC);  // 00561FF6 call [0x009221A4]
    Push(c, 0x3F000000u);  // 00561FFC push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00562006);  // 00562001 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00562006 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0056200B add esp, 0x0C
loc_0056200E:
    if (c.eax != c.ebp) {  // 00562010 jz 0x00562017
        c.eax = c.eax + 0x4u;  // 00562012 add eax, 0x04
        goto loc_00562019;  // 00562015 jmp 0x00562019
    }
    c.eax = 0u;  // 00562017 xor eax, eax
loc_00562019:
    c.eax = R32(c.eax);  // 00562019 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0056201B push 0x5B5BA628
    Push(c, c.eax);  // 00562020 push eax
    CallAt(c, R32(0x9221A4u), 0x00562027);  // 00562021 call [0x009221A4]
    c.eax = c.esp + 0x3Cu;  // 00562027 lea eax, [esp+0x3C]
    Push(c, 0x8025C8u);  // 0056202B push 0x8025C8
    Push(c, c.eax);  // 00562030 push eax
    CallAt(c, 0x0011D890, 0x00562036);  // 00562031 call 0x0011D890
    c.eax = R32(c.eax);  // 00562036 mov eax, [eax]
    c.ecx = R32(c.esp + 0x3Cu);  // 00562038 mov ecx, [esp+0x3C]
    Push(c, c.eax);  // 0056203C push eax
    Push(c, 0xE2A210CFu);  // 0056203D push 0xE2A210CF
    Push(c, c.ecx);  // 00562042 push ecx
    CallAt(c, R32(0x9221C0u), 0x00562049);  // 00562043 call [0x009221C0]
    c.edx = c.esp + 0x50u;  // 00562049 lea edx, [esp+0x50]
    Push(c, 0x802618u);  // 0056204D push 0x802618
    Push(c, c.edx);  // 00562052 push edx
    CallAt(c, 0x0011D890, 0x00562058);  // 00562053 call 0x0011D890
    c.eax = R32(c.eax);  // 00562058 mov eax, [eax]
    Push(c, c.eax);  // 0056205A push eax
    c.eax = R32(c.esp + 0x58u);  // 0056205B mov eax, [esp+0x58]
    Push(c, 0xE2A210CFu);  // 0056205F push 0xE2A210CF
    Push(c, c.eax);  // 00562064 push eax
    CallAt(c, R32(0x9221C0u), 0x0056206B);  // 00562065 call [0x009221C0]
    Push(c, 0x40A00000u);  // 0056206B push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00562075);  // 00562070 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00562075 mov eax, [0x00921E04]
    c.esp = c.esp + 0x34u;  // 0056207A add esp, 0x34
    if (c.eax != c.ebp) {  // 0056207F jz 0x00562086
        c.eax = c.eax + 0x4u;  // 00562081 add eax, 0x04
        goto loc_00562088;  // 00562084 jmp 0x00562088
    }
    c.eax = 0u;  // 00562086 xor eax, eax
loc_00562088:
    c.esi = R32(c.eax);  // 00562088 mov esi, [eax]
    Push(c, 0xCu);  // 0056208A push 0x0C
    CallAt(c, R32(0x922928u), 0x00562092);  // 0056208C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00562092 add esp, 0x04
    if (c.eax != c.ebp) {  // 00562097 jz 0x005620AB
        W32(c.eax, 0x7F5BA0u);  // 00562099 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x560490u);  // 0056209F mov dword ptr [eax+0x04], 0x560490
        W32(c.eax + 0x8u, c.esi);  // 005620A6 mov [eax+0x08], esi
        goto loc_005620AD;  // 005620A9 jmp 0x005620AD
    }
    c.eax = 0u;  // 005620AB xor eax, eax
loc_005620AD:
    Push(c, c.ebp);  // 005620AD push ebp
    Push(c, c.eax);  // 005620AE push eax
    Push(c, c.esi);  // 005620AF push esi
    Push(c, c.ebp);  // 005620B0 push ebp
    Push(c, c.ebp);  // 005620B1 push ebp
    Push(c, c.ebp);  // 005620B2 push ebp
    CallAt(c, R32(0x92216Cu), 0x005620B9);  // 005620B3 call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 005620B9 mov eax, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 005620BD add esp, 0x18
    if (c.eax <= c.ebp) {  // 005620C2 jnbe 0x005620D1
        Push(c, 0x4u);  // 005620C4 push 0x04
        Push(c, 0x1u);  // 005620C6 push 0x01
        c.ecx = c.esp + 0x40u;  // 005620C8 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x005620D1);  // 005620CC call 0x00015A90
    }
    c.ebx = R32(c.esp + 0x38u);  // 005620D1 mov ebx, [esp+0x38]
    c.eax = R32(c.ebx);  // 005620D5 mov eax, [ebx]
    Push(c, 0x78B19DE2u);  // 005620D7 push 0x78B19DE2
    Push(c, c.eax);  // 005620DC push eax
    CallAt(c, R32(0x9221A4u), 0x005620E3);  // 005620DD call [0x009221A4]
    c.eax = R32(c.esp + 0x48u);  // 005620E3 mov eax, [esp+0x48]
    c.esi = 0x1u;  // 005620E7 mov esi, 0x01
    c.esp = c.esp + 0x8u;  // 005620EC add esp, 0x08
    if (c.eax <= c.esi) {  // 005620F1 jnbe 0x00562104
        Push(c, 0x5u);  // 005620F3 push 0x05
        Push(c, 0x2u);  // 005620F5 push 0x02
        c.ecx = c.esp + 0x40u;  // 005620F7 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00562100);  // 005620FB call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 00562100 mov ebx, [esp+0x38]
    }
    c.eax = R32(c.ebx + 0x4u);  // 00562104 mov eax, [ebx+0x04]
    Push(c, 0x78B19DE2u);  // 00562107 push 0x78B19DE2
    Push(c, c.eax);  // 0056210C push eax
    CallAt(c, R32(0x9221A4u), 0x00562113);  // 0056210D call [0x009221A4]
    c.eax = R32(c.esp + 0x60u);  // 00562113 mov eax, [esp+0x60]
    c.esp = c.esp + 0x8u;  // 00562117 add esp, 0x08
    if (c.eax <= c.ebp) {  // 0056211C jnbe 0x0056212A
        Push(c, 0x4u);  // 0056211E push 0x04
        Push(c, c.esi);  // 00562120 push esi
        c.ecx = c.esp + 0x58u;  // 00562121 lea ecx, [esp+0x58]
        CallAt(c, 0x00015A90, 0x0056212A);  // 00562125 call 0x00015A90
    }
    c.edi = R32(c.esp + 0x50u);  // 0056212A mov edi, [esp+0x50]
    c.eax = R32(c.edi);  // 0056212E mov eax, [edi]
    Push(c, 0x78B19DE2u);  // 00562130 push 0x78B19DE2
    Push(c, c.eax);  // 00562135 push eax
    CallAt(c, R32(0x9221A4u), 0x0056213C);  // 00562136 call [0x009221A4]
    c.eax = R32(c.esp + 0x60u);  // 0056213C mov eax, [esp+0x60]
    c.esp = c.esp + 0x8u;  // 00562140 add esp, 0x08
    if (c.eax <= c.esi) {  // 00562145 jnbe 0x00562158
        Push(c, 0x5u);  // 00562147 push 0x05
        Push(c, 0x2u);  // 00562149 push 0x02
        c.ecx = c.esp + 0x58u;  // 0056214B lea ecx, [esp+0x58]
        CallAt(c, 0x00015A90, 0x00562154);  // 0056214F call 0x00015A90
        c.edi = R32(c.esp + 0x50u);  // 00562154 mov edi, [esp+0x50]
    }
    c.eax = R32(c.edi + 0x4u);  // 00562158 mov eax, [edi+0x04]
    Push(c, 0x78B19DE2u);  // 0056215B push 0x78B19DE2
    Push(c, c.eax);  // 00562160 push eax
    CallAt(c, R32(0x9221A4u), 0x00562167);  // 00562161 call [0x009221A4]
    Push(c, 0x40400000u);  // 00562167 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00562171);  // 0056216C call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 00562171 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x86Cu);  // 00562177 mov esi, [ecx+0x86C]
    Push(c, 0x14u);  // 0056217D push 0x14
    CallAt(c, R32(0x922928u), 0x00562185);  // 0056217F call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00562185 add esp, 0x10
    if (c.eax != c.ebp) {  // 0056218A jz 0x005621AC
        c.edx = R32(c.esp + 0x14u);  // 0056218C mov edx, [esp+0x14]
        W32(c.eax, 0x8023BCu);  // 00562190 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 00562196 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.esi);  // 0056219D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005621A0 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1000u);  // 005621A3 mov dword ptr [eax+0x10], 0x1000
        goto loc_005621AE;  // 005621AA jmp 0x005621AE
    }
    c.eax = 0u;  // 005621AC xor eax, eax
loc_005621AE:
    Push(c, c.ebp);  // 005621AE push ebp
    Push(c, c.eax);  // 005621AF push eax
    Push(c, c.esi);  // 005621B0 push esi
    Push(c, c.ebp);  // 005621B1 push ebp
    Push(c, c.ebp);  // 005621B2 push ebp
    Push(c, c.ebp);  // 005621B3 push ebp
    CallAt(c, R32(0x92216Cu), 0x005621BA);  // 005621B4 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005621BA mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x86Cu);  // 005621BF mov eax, [eax+0x86C]
    Push(c, 0x738B1A5u);  // 005621C5 push 0x738B1A5
    Push(c, 0xC1165808u);  // 005621CA push 0xC1165808
    Push(c, 0x70B89A4u);  // 005621CF push 0x70B89A4
    Push(c, c.eax);  // 005621D4 push eax
    CallAt(c, R32(0x922710u), 0x005621DB);  // 005621D5 call [0x00922710]
    c.eax = R32(c.esp + 0x6Cu);  // 005621DB mov eax, [esp+0x6C]
    c.esp = c.esp + 0x28u;  // 005621DF add esp, 0x28
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 005621E4 mov byte ptr [esp+0x7C], 0x01
    if (ua != ub) {  // 005621E9 jz 0x005621F4
        Push(c, c.eax);  // 005621EB push eax
        CallAt(c, 0x002F5E10, 0x005621F1);  // 005621EC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005621F1 add esp, 0x04
    }
    ua = c.edi; ub = c.ebp;
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 005621F6 mov byte ptr [esp+0x7C], 0x00
    if (ua != ub) {  // 005621FB jz 0x00562206
        Push(c, c.edi);  // 005621FD push edi
        CallAt(c, 0x002F5E10, 0x00562203);  // 005621FE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00562203 add esp, 0x04
    }
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 00562208 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    if (ua != ub) {  // 00562210 jz 0x0056221B
        Push(c, c.ebx);  // 00562212 push ebx
        CallAt(c, 0x002F5E10, 0x00562218);  // 00562213 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00562218 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x74u);  // 0056221B mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 0056221F pop edi
    c.esi = Pop(c);  // 00562220 pop esi
    c.ebp = Pop(c);  // 00562221 pop ebp
    W32(c.fs_base, c.ecx);  // 00562222 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00562229 pop ebx
    c.esp = c.esp + 0x70u;  // 0056222A add esp, 0x70
    return Ret(c);  // 0056222D ret
}

// BroLvl_kasserine_Event2BuddiesGoto (005630F0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (2 times), Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's GScr_RestorePlayerLoadout, Scr_StartThreadFunctor1 (2 times), the script interface's Player_Teleport, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's Player_Teleport, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, Scr_StartThreadFunctor1 (2 times), the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, Scr_StartThreadFunctor1, the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, Scr_StartThreadFunctor1, Scr_WaitTill, BroLvl_kassrine_GetOrigin_Spawn_script_origin (2 times), Scr_Wait, the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, Scr_StartThreadFunctor1, the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, Scr_StartThreadFunctor1, Scr_WaitTill, BroLvl_kassrine_GetOrigin_Spawn_script_origin (2 times), BroLvl_prologue_DynArray_At_Resize, BroLvl_kassrine_GetOrigin_Spawn_script_origin, BroLvl_prologue_DynArray_At_Resize, BroLvl_kassrine_GetOrigin_Spawn_script_origin, Scr_Wait, the script interface's Player_Teleport, Scr_StartThreadFunctor1, the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, Scr_StartThreadFunctor1, Scr_WaitTill, BroLvl_kassrine_GetOrigin_Spawn_script_origin (4 times), the script interface's Player_Teleport, ScrIface_CallVec3_49C, Scr_WaitOnObject, Scr_StartThreadFunctor1, Scr_Wait, ScrIface_Call1CC ("targetname", "ev02_bloomfield_goto_node"), ScrObj_GetVec3_AB8, BroLvl_kassrine_GetOrigin_Spawn_script_origin, ScrIface_Call1CC ("targetname", "ev02_kelly_goto_node"), ScrObj_GetVec3_AB8, BroLvl_kassrine_GetOrigin_Spawn_script_origin, ScrIface_Call1CC ("targetname", "ev02_buddies_goto_node00"), ScrObj_GetVec3_AB8, BroLvl_prologue_DynArray_At_Resize, BroLvl_kassrine_GetOrigin_Spawn_script_origin, ScrIface_Call1CC ("targetname", "ev02_buddies_goto_node01"), ScrObj_GetVec3_AB8, BroLvl_prologue_DynArray_At_Resize, BroLvl_kassrine_GetOrigin_Spawn_script_origin; sets to 1 the bytes +0x84D, +0x84D, +0x84D, +0x84D, +0x84D, +0x928, +0x84D, +0x84C, +0x978, +0x54 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_Event2BuddiesGoto(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005630F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005630F6 push 0xFFFFFFFF
    Push(c, 0x34BE75u);  // 005630F8 push 0x34BE75
    Push(c, c.eax);  // 005630FD push eax
    c.eax = R32(0x921E04u);  // 005630FE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00563103 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Du)));  // 0056310A mov cl, byte ptr [eax+0x84D]
    c.esp = c.esp - 0x34u;  // 00563110 sub esp, 0x34
    Push(c, c.ebx);  // 00563113 push ebx
    c.ebx = 0u;  // 00563114 xor ebx, ebx
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.esi);  // 00563118 push esi
    if (ua == ub) goto loc_00563219;  // 00563119 jz 0x00563219
    c.ecx = R32(c.eax + 0x87Cu);  // 0056311F mov ecx, [eax+0x87C]
    if (c.ecx == 0x1u) {  // 00563128 jnz 0x0056316D
        c.esi = R32(c.eax + 0x4u);  // 0056312A mov esi, [eax+0x04]
        Push(c, 0xCu);  // 0056312D push 0x0C
        CallAt(c, R32(0x922928u), 0x00563135);  // 0056312F call [0x00922928]
        c.esp = c.esp + 0x4u;  // 00563135 add esp, 0x04
        if (c.eax != c.ebx) {  // 0056313A jz 0x0056315D
            Push(c, c.ebx);  // 0056313C push ebx
            Push(c, c.eax);  // 0056313D push eax
            Push(c, c.esi);  // 0056313E push esi
            Push(c, c.ebx);  // 0056313F push ebx
            Push(c, c.ebx);  // 00563140 push ebx
            W32(c.eax, 0x7F5BA0u);  // 00563141 mov dword ptr [eax], 0x7F5BA0
            W32(c.eax + 0x4u, 0x5630C0u);  // 00563147 mov dword ptr [eax+0x04], 0x5630C0
            Push(c, c.ebx);  // 0056314E push ebx
            W32(c.eax + 0x8u, c.esi);  // 0056314F mov [eax+0x08], esi
            CallAt(c, R32(0x92216Cu), 0x00563158);  // 00563152 call [0x0092216C]
            goto loc_005631E2;  // 00563158 jmp 0x005631E2
        }
        Push(c, c.ebx);  // 0056315D push ebx
        c.eax = 0u;  // 0056315E xor eax, eax
        Push(c, c.eax);  // 00563160 push eax
        Push(c, c.esi);  // 00563161 push esi
        Push(c, c.ebx);  // 00563162 push ebx
        Push(c, c.ebx);  // 00563163 push ebx
        Push(c, c.ebx);  // 00563164 push ebx
        CallAt(c, R32(0x92216Cu), 0x0056316B);  // 00563165 call [0x0092216C]
        goto loc_005631E2;  // 0056316B jmp 0x005631E2
    }
    if (c.ecx == 0x2u) {  // 00563170 jnz 0x00563180
        Push(c, c.ecx);  // 00563172 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00563173 mov [esp+0x10], esp
        c.ecx = c.esp;  // 00563177 mov ecx, esp
        Push(c, 0x560490u);  // 00563179 push 0x560490
        goto loc_005631D4;  // 0056317E jmp 0x005631D4
    }
    if (c.ecx == 0x3u) {  // 00563183 jnz 0x00563198
        c.edx = R32(c.eax + 0x4u);  // 00563185 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 00563188 push ecx
        c.ecx = c.esp;  // 00563189 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 0056318B mov [esp+0x10], esp
        W32(c.ecx, c.edx);  // 0056318F mov [ecx], edx
        Push(c, 0x560490u);  // 00563191 push 0x560490
        goto loc_005631D9;  // 00563196 jmp 0x005631D9
    }
    if (c.ecx == 0x4u) {  // 0056319B jnz 0x005631AB
        Push(c, c.ecx);  // 0056319D push ecx
        W32(c.esp + 0x10u, c.esp);  // 0056319E mov [esp+0x10], esp
        c.ecx = c.esp;  // 005631A2 mov ecx, esp
        Push(c, 0x55AFE0u);  // 005631A4 push 0x55AFE0
        goto loc_005631D4;  // 005631A9 jmp 0x005631D4
    }
    if (c.ecx == 0x5u) {  // 005631AE jnz 0x005631C3
        c.edx = R32(c.eax + 0x4u);  // 005631B0 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 005631B3 push ecx
        c.ecx = c.esp;  // 005631B4 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 005631B6 mov [esp+0x10], esp
        W32(c.ecx, c.edx);  // 005631BA mov [ecx], edx
        Push(c, 0x558E60u);  // 005631BC push 0x558E60
        goto loc_005631D9;  // 005631C1 jmp 0x005631D9
    }
    if (c.ecx != 0x6u) goto loc_005631EA;  // 005631C6 jnz 0x005631EA
    Push(c, c.ecx);  // 005631C8 push ecx
    W32(c.esp + 0x10u, c.esp);  // 005631C9 mov [esp+0x10], esp
    c.ecx = c.esp;  // 005631CD mov ecx, esp
    Push(c, 0x558E60u);  // 005631CF push 0x558E60
loc_005631D4:
    c.eax = R32(c.eax + 0x4u);  // 005631D4 mov eax, [eax+0x04]
    W32(c.ecx, c.eax);  // 005631D7 mov [ecx], eax
loc_005631D9:
    Push(c, c.ebx);  // 005631D9 push ebx
    Push(c, c.ebx);  // 005631DA push ebx
    Push(c, c.ebx);  // 005631DB push ebx
    Push(c, c.ebx);  // 005631DC push ebx
    CallAt(c, 0x0011A910, 0x005631E2);  // 005631DD call 0x0011A910
loc_005631E2:
    c.eax = R32(0x921E04u);  // 005631E2 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005631E7 add esp, 0x18
loc_005631EA:
    if (c.eax != c.ebx) {  // 005631EC jz 0x005631F3
        c.ecx = c.eax + 0x4u;  // 005631EE lea ecx, [eax+0x04]
        goto loc_005631F5;  // 005631F1 jmp 0x005631F5
    }
    c.ecx = 0u;  // 005631F3 xor ecx, ecx
loc_005631F5:
    c.eax = 0x5BD86D7Cu;  // 005631F5 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 005631FA push eax
    Push(c, c.ecx);  // 005631FB push ecx
    c.ecx = R32(c.ecx);  // 005631FC mov ecx, [ecx]
    c.eax = c.esp;  // 005631FE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00563200 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00563204 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056320B);  // 00563206 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056320B add esp, 0x08
    CallAt(c, R32(0x922324u), 0x00563214);  // 0056320E call [0x00922324]
    c.eax = R32(0x921E04u);  // 00563214 mov eax, [0x00921E04]
loc_00563219:
    c.ecx = R32(c.eax + 0x89Cu);  // 00563219 mov ecx, [eax+0x89C]
    if (c.ecx == c.ebx) goto loc_00564275;  // 00563221 jz 0x00564275
    if (c.ecx == 0x1u) {  // 0056322A jnz 0x005632A8
        ua = uint32_t(R8(c.eax + 0x922u)); ub = (c.ebx & 0xFF);
        Push(c, c.ecx);  // 00563232 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00563233 mov [esp+0x10], esp
        if (ua != ub) {  // 00563237 jz 0x0056327F
            W8(c.eax + 0x84Du, uint8_t(0x1u));  // 00563239 mov byte ptr [eax+0x84D], 0x01
            c.edx = R32(0x921E04u);  // 00563240 mov edx, [0x00921E04]
            c.eax = c.esp;  // 00563246 mov eax, esp
            Push(c, 0x5630C0u);  // 00563248 push 0x5630C0
            Push(c, c.ebx);  // 0056324D push ebx
            W32(c.edx + 0x87Cu, 0x1u);  // 0056324E mov dword ptr [edx+0x87C], 0x01
            c.ecx = R32(0x921E04u);  // 00563258 mov ecx, [0x00921E04]
            c.edx = R32(c.ecx + 0x4u);  // 0056325E mov edx, [ecx+0x04]
            Push(c, c.ebx);  // 00563261 push ebx
            Push(c, c.ebx);  // 00563262 push ebx
            Push(c, c.ebx);  // 00563263 push ebx
            W32(c.eax, c.edx);  // 00563264 mov [eax], edx
            CallAt(c, 0x0011A910, 0x0056326B);  // 00563266 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 0056326B add esp, 0x18
            c.ecx = R32(c.esp + 0x3Cu);  // 0056326E mov ecx, [esp+0x3C]
            W32(c.fs_base, c.ecx);  // 00563272 mov fs:[0x00000000], ecx
            c.esi = Pop(c);  // 00563279 pop esi
            c.ebx = Pop(c);  // 0056327A pop ebx
            c.esp = c.esp + 0x40u;  // 0056327B add esp, 0x40
            return Ret(c);  // 0056327E ret
        }
        c.eax = R32(c.eax + 0x4u);  // 0056327F mov eax, [eax+0x04]
        c.ecx = c.esp;  // 00563282 mov ecx, esp
        Push(c, 0x5630C0u);  // 00563284 push 0x5630C0
        Push(c, c.ebx);  // 00563289 push ebx
        Push(c, c.ebx);  // 0056328A push ebx
        Push(c, c.ebx);  // 0056328B push ebx
        Push(c, c.ebx);  // 0056328C push ebx
        W32(c.ecx, c.eax);  // 0056328D mov [ecx], eax
        CallAt(c, 0x0011A910, 0x00563294);  // 0056328F call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00563294 add esp, 0x18
        c.ecx = R32(c.esp + 0x3Cu);  // 00563297 mov ecx, [esp+0x3C]
        W32(c.fs_base, c.ecx);  // 0056329B mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 005632A2 pop esi
        c.ebx = Pop(c);  // 005632A3 pop ebx
        c.esp = c.esp + 0x40u;  // 005632A4 add esp, 0x40
        return Ret(c);  // 005632A7 ret
    }
    if (c.ecx == 0x2u) {  // 005632AB jnz 0x0056341C
        if (uint32_t(R8(c.eax + 0x922u)) != (c.ebx & 0xFF)) {  // 005632B7 jz 0x0056335A
            LoadSS(c, 0, R32(0x7FA934u));  // 005632BD movss xmm0, dword ptr [0x007FA934]
            W8(c.eax + 0x84Du, uint8_t(0x1u));  // 005632C5 mov byte ptr [eax+0x84D], 0x01
            c.ecx = R32(0x921E04u);  // 005632CC mov ecx, [0x00921E04]
            W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005632D2 movss [esp+0x24], xmm0
            LoadSS(c, 0, R32(0x83EDD4u));  // 005632D8 movss xmm0, dword ptr [0x0083EDD4]
            W32(c.ecx + 0x87Cu, 0x2u);  // 005632E0 mov dword ptr [ecx+0x87C], 0x02
            c.eax = R32(0x921E04u);  // 005632EA mov eax, [0x00921E04]
            W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005632EF movss [esp+0x28], xmm0
            LoadSS(c, 0, R32(0x8053E0u));  // 005632F5 movss xmm0, dword ptr [0x008053E0]
            c.edx = c.esp + 0x24u;  // 005632FD lea edx, [esp+0x24]
            W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563301 movss [esp+0x2C], xmm0
            c.ecx = R32(c.eax + 0x7F8u);  // 00563307 mov ecx, [eax+0x7F8]
            Push(c, c.edx);  // 0056330D push edx
            Push(c, c.ecx);  // 0056330E push ecx
            CallAt(c, R32(0x9227F4u), 0x00563315);  // 0056330F call [0x009227F4]
            Push(c, 0x42540000u);  // 00563315 push 0x42540000
            Push(c, 0x41B00000u);  // 0056331A push 0x41B00000
            Push(c, 0x439B8000u);  // 0056331F push 0x439B8000
            CallAt(c, R32(0x92249Cu), 0x0056332A);  // 00563324 call [0x0092249C]
            Push(c, c.eax);  // 0056332A push eax
            CallAt(c, 0x0011E780, 0x00563330);  // 0056332B call 0x0011E780
            c.eax = R32(0x921E04u);  // 00563330 mov eax, [0x00921E04]
            c.esp = c.esp + 0x18u;  // 00563335 add esp, 0x18
            if (c.eax != c.ebx) {  // 0056333A jz 0x0056334C
                c.edx = R32(c.eax + 0x4u);  // 0056333C mov edx, [eax+0x04]
                c.ecx = c.eax + 0x4u;  // 0056333F lea ecx, [eax+0x04]
                Push(c, c.ecx);  // 00563342 push ecx
                c.eax = c.esp;  // 00563343 mov eax, esp
                W32(c.eax, c.edx);  // 00563345 mov [eax], edx
                goto loc_005634DD;  // 00563347 jmp 0x005634DD
            }
            c.ecx = 0u;  // 0056334C xor ecx, ecx
            c.edx = R32(c.ecx);  // 0056334E mov edx, [ecx]
            Push(c, c.ecx);  // 00563350 push ecx
            c.eax = c.esp;  // 00563351 mov eax, esp
            W32(c.eax, c.edx);  // 00563353 mov [eax], edx
            goto loc_005634DD;  // 00563355 jmp 0x005634DD
        }
        LoadSS(c, 0, R32(0x8053DCu));  // 0056335A movss xmm0, dword ptr [0x008053DC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00563362 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x8053D8u));  // 00563368 movss xmm0, dword ptr [0x008053D8]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00563370 movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x8053D4u));  // 00563376 movss xmm0, dword ptr [0x008053D4]
        c.ecx = c.esp + 0x24u;  // 0056337E lea ecx, [esp+0x24]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563382 movss [esp+0x2C], xmm0
        c.edx = R32(c.eax + 0x7F8u);  // 00563388 mov edx, [eax+0x7F8]
        Push(c, c.ecx);  // 0056338E push ecx
        Push(c, c.edx);  // 0056338F push edx
        CallAt(c, R32(0x9227F4u), 0x00563396);  // 00563390 call [0x009227F4]
        Push(c, 0x42280000u);  // 00563396 push 0x42280000
        Push(c, 0x43520000u);  // 0056339B push 0x43520000
        Push(c, 0x44884000u);  // 005633A0 push 0x44884000
        CallAt(c, R32(0x92249Cu), 0x005633AB);  // 005633A5 call [0x0092249C]
        Push(c, c.eax);  // 005633AB push eax
        CallAt(c, 0x0011E780, 0x005633B1);  // 005633AC call 0x0011E780
        c.eax = R32(0x921E04u);  // 005633B1 mov eax, [0x00921E04]
        c.esp = c.esp + 0x18u;  // 005633B6 add esp, 0x18
        if (c.eax != c.ebx) {  // 005633BB jz 0x005633ED
            Push(c, c.ecx);  // 005633BD push ecx
            c.ecx = c.esp;  // 005633BE mov ecx, esp
            W32(c.esp + 0x10u, c.esp);  // 005633C0 mov [esp+0x10], esp
            Push(c, 0x562230u);  // 005633C4 push 0x562230
            Push(c, c.ebx);  // 005633C9 push ebx
            Push(c, c.ebx);  // 005633CA push ebx
            c.eax = c.eax + 0x4u;  // 005633CB add eax, 0x04
            c.eax = R32(c.eax);  // 005633CE mov eax, [eax]
            Push(c, c.ebx);  // 005633D0 push ebx
            Push(c, c.ebx);  // 005633D1 push ebx
            W32(c.ecx, c.eax);  // 005633D2 mov [ecx], eax
            CallAt(c, 0x0011A910, 0x005633D9);  // 005633D4 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 005633D9 add esp, 0x18
            c.ecx = R32(c.esp + 0x3Cu);  // 005633DC mov ecx, [esp+0x3C]
            W32(c.fs_base, c.ecx);  // 005633E0 mov fs:[0x00000000], ecx
            c.esi = Pop(c);  // 005633E7 pop esi
            c.ebx = Pop(c);  // 005633E8 pop ebx
            c.esp = c.esp + 0x40u;  // 005633E9 add esp, 0x40
            return Ret(c);  // 005633EC ret
        }
        Push(c, c.ecx);  // 005633ED push ecx
        c.ecx = c.esp;  // 005633EE mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 005633F0 mov [esp+0x10], esp
        Push(c, 0x562230u);  // 005633F4 push 0x562230
        Push(c, c.ebx);  // 005633F9 push ebx
        Push(c, c.ebx);  // 005633FA push ebx
        c.eax = 0u;  // 005633FB xor eax, eax
        c.eax = R32(c.eax);  // 005633FD mov eax, [eax]
        Push(c, c.ebx);  // 005633FF push ebx
        Push(c, c.ebx);  // 00563400 push ebx
        W32(c.ecx, c.eax);  // 00563401 mov [ecx], eax
        CallAt(c, 0x0011A910, 0x00563408);  // 00563403 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00563408 add esp, 0x18
        c.ecx = R32(c.esp + 0x3Cu);  // 0056340B mov ecx, [esp+0x3C]
        W32(c.fs_base, c.ecx);  // 0056340F mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00563416 pop esi
        c.ebx = Pop(c);  // 00563417 pop ebx
        c.esp = c.esp + 0x40u;  // 00563418 add esp, 0x40
        return Ret(c);  // 0056341B ret
    }
    if (c.ecx != 0x3u) goto loc_0056369F;  // 0056341F jnz 0x0056369F
    ua = uint32_t(R8(c.eax + 0x922u)); ub = (c.ebx & 0xFF);
    c.edx = c.esp + 0x24u;  // 0056342B lea edx, [esp+0x24]
    Push(c, c.edx);  // 0056342F push edx
    if (ua == ub) goto loc_00563503;  // 00563430 jz 0x00563503
    LoadSS(c, 0, R32(0x8053D0u));  // 00563436 movss xmm0, dword ptr [0x008053D0]
    W8(c.eax + 0x84Du, uint8_t(0x1u));  // 0056343E mov byte ptr [eax+0x84D], 0x01
    c.ecx = R32(0x921E04u);  // 00563445 mov ecx, [0x00921E04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056344B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8053CCu));  // 00563451 movss xmm0, dword ptr [0x008053CC]
    W32(c.ecx + 0x87Cu, 0x3u);  // 00563459 mov dword ptr [ecx+0x87C], 0x03
    c.eax = R32(0x921E04u);  // 00563463 mov eax, [0x00921E04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563468 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8053C8u));  // 0056346E movss xmm0, dword ptr [0x008053C8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563476 movss [esp+0x30], xmm0
    c.ecx = R32(c.eax + 0x7F8u);  // 0056347C mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00563482 push ecx
    CallAt(c, R32(0x9227F4u), 0x00563489);  // 00563483 call [0x009227F4]
    LoadSS(c, 0, R32(0x8053D0u));  // 00563489 movss xmm0, dword ptr [0x008053D0]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563491 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8053CCu));  // 00563497 movss xmm0, dword ptr [0x008053CC]
    c.edx = c.esp + 0x2Cu;  // 0056349F lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005634A3 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8053C8u));  // 005634A9 movss xmm0, dword ptr [0x008053C8]
    Push(c, c.edx);  // 005634B1 push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005634B2 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x005634BD);  // 005634B8 call 0x0011B430
    Push(c, c.eax);  // 005634BD push eax
    CallAt(c, 0x0011E780, 0x005634C3);  // 005634BE call 0x0011E780
    c.eax = R32(0x921E04u);  // 005634C3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 005634C8 add esp, 0x10
    if (c.eax != c.ebx) {  // 005634CD jz 0x005634D4
        c.ecx = c.eax + 0x4u;  // 005634CF lea ecx, [eax+0x04]
        goto loc_005634D6;  // 005634D2 jmp 0x005634D6
    }
    c.ecx = 0u;  // 005634D4 xor ecx, ecx
loc_005634D6:
    Push(c, c.ecx);  // 005634D6 push ecx
    c.ecx = R32(c.ecx);  // 005634D7 mov ecx, [ecx]
    c.eax = c.esp;  // 005634D9 mov eax, esp
    W32(c.eax, c.ecx);  // 005634DB mov [eax], ecx
loc_005634DD:
    W32(c.esp + 0x10u, c.esp);  // 005634DD mov [esp+0x10], esp
    Push(c, 0x560490u);  // 005634E1 push 0x560490
    Push(c, c.ebx);  // 005634E6 push ebx
    Push(c, c.ebx);  // 005634E7 push ebx
    Push(c, c.ebx);  // 005634E8 push ebx
    Push(c, c.ebx);  // 005634E9 push ebx
    CallAt(c, 0x0011A910, 0x005634EF);  // 005634EA call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005634EF add esp, 0x18
    c.ecx = R32(c.esp + 0x3Cu);  // 005634F2 mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 005634F6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005634FD pop esi
    c.ebx = Pop(c);  // 005634FE pop ebx
    c.esp = c.esp + 0x40u;  // 005634FF add esp, 0x40
    return Ret(c);  // 00563502 ret
loc_00563503:
    LoadSS(c, 0, R32(0x8053C4u));  // 00563503 movss xmm0, dword ptr [0x008053C4]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056350B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F896Cu));  // 00563511 movss xmm0, dword ptr [0x007F896C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563519 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8053C0u));  // 0056351F movss xmm0, dword ptr [0x008053C0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563527 movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0x7F8u);  // 0056352D mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00563533 push eax
    CallAt(c, R32(0x9227F4u), 0x0056353A);  // 00563534 call [0x009227F4]
    LoadSS(c, 0, R32(0x8053C4u));  // 0056353A movss xmm0, dword ptr [0x008053C4]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563542 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7F896Cu));  // 00563548 movss xmm0, dword ptr [0x007F896C]
    c.eax = c.esp + 0x2Cu;  // 00563550 lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563554 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8053C0u));  // 0056355A movss xmm0, dword ptr [0x008053C0]
    Push(c, c.eax);  // 00563562 push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563563 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x0056356E);  // 00563569 call 0x0011B430
    Push(c, c.eax);  // 0056356E push eax
    CallAt(c, 0x0011E780, 0x00563574);  // 0056356F call 0x0011E780
    c.eax = R32(0x921E04u);  // 00563574 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00563579 add esp, 0x10
    if (c.eax != c.ebx) {  // 0056357E jz 0x00563585
        c.ecx = c.eax + 0x4u;  // 00563580 lea ecx, [eax+0x04]
        goto loc_00563587;  // 00563583 jmp 0x00563587
    }
    c.ecx = 0u;  // 00563585 xor ecx, ecx
loc_00563587:
    Push(c, c.ecx);  // 00563587 push ecx
    c.ecx = R32(c.ecx);  // 00563588 mov ecx, [ecx]
    c.eax = c.esp;  // 0056358A mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0056358C mov [esp+0x10], esp
    Push(c, 0x560490u);  // 00563590 push 0x560490
    Push(c, c.ebx);  // 00563595 push ebx
    Push(c, c.ebx);  // 00563596 push ebx
    Push(c, c.ebx);  // 00563597 push ebx
    Push(c, c.ebx);  // 00563598 push ebx
    W32(c.eax, c.ecx);  // 00563599 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005635A0);  // 0056359B call 0x0011A910
    c.eax = R32(0x921E04u);  // 005635A0 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005635A5 add esp, 0x18
    if (c.eax != c.ebx) {  // 005635AA jz 0x005635B1
        c.ecx = c.eax + 0x4u;  // 005635AC lea ecx, [eax+0x04]
        goto loc_005635B3;  // 005635AF jmp 0x005635B3
    }
    c.ecx = 0u;  // 005635B1 xor ecx, ecx
loc_005635B3:
    c.edx = R32(c.ecx);  // 005635B3 mov edx, [ecx]
    c.eax = 0x5BD86D7Cu;  // 005635B5 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 005635BA push eax
    Push(c, c.ecx);  // 005635BB push ecx
    c.eax = c.esp;  // 005635BC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005635BE mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005635C2 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005635C9);  // 005635C4 call 0x0011E570
    LoadSS(c, 0, R32(0x8053BCu));  // 005635C9 movss xmm0, dword ptr [0x008053BC]
    Push(c, c.ecx);  // 005635D1 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005635D2 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8053B8u));  // 005635D8 movss xmm0, dword ptr [0x008053B8]
    c.ecx = R32(c.esp + 0x30u);  // 005635E0 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005635E4 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 005635EA movss xmm0, dword ptr [0x0083EB68]
    c.edx = R32(c.esp + 0x34u);  // 005635F2 mov edx, [esp+0x34]
    c.eax = c.esp;  // 005635F6 mov eax, esp
    W32(c.eax, c.ecx);  // 005635F8 mov [eax], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005635FA movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 00563600 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00563604 mov [eax+0x04], edx
    c.edx = R32(0x921E04u);  // 00563607 mov edx, [0x00921E04]
    Push(c, c.ecx);  // 0056360D push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0056360E mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x860u);  // 00563611 mov ecx, [edx+0x860]
    c.eax = c.esp;  // 00563617 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563619 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0056361D mov [eax], ecx
    CallAt(c, 0x00531AA0, 0x00563624);  // 0056361F call 0x00531AA0
    LoadSS(c, 0, R32(0x8053B4u));  // 00563624 movss xmm0, dword ptr [0x008053B4]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0056362C movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x8053B0u));  // 00563632 movss xmm0, dword ptr [0x008053B0]
    c.eax = R32(c.esp + 0x34u);  // 0056363A mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0056363E add esp, 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563641 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 00563647 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x83EB68u));  // 0056364B movss xmm0, dword ptr [0x0083EB68]
    c.edx = c.esp;  // 00563653 mov edx, esp
    W32(c.edx, c.eax);  // 00563655 mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 00563657 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0056365A push ecx
    c.ecx = R32(0x921E04u);  // 0056365B mov ecx, [0x00921E04]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00563661 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 00563667 mov eax, [esp+0x3C]
    W32(c.edx + 0x8u, c.eax);  // 0056366B mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x848u);  // 0056366E mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00563674 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563676 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0056367A mov [eax], edx
    CallAt(c, 0x00531AA0, 0x00563681);  // 0056367C call 0x00531AA0
    Push(c, 0x3F000000u);  // 00563681 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0056368B);  // 00563686 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0056368B add esp, 0x14
    c.ecx = R32(c.esp + 0x3Cu);  // 0056368E mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 00563692 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00563699 pop esi
    c.ebx = Pop(c);  // 0056369A pop ebx
    c.esp = c.esp + 0x40u;  // 0056369B add esp, 0x40
    return Ret(c);  // 0056369E ret
loc_0056369F:
    if (c.ecx != 0x4u) goto loc_00563820;  // 005636A2 jnz 0x00563820
    ua = uint32_t(R8(c.eax + 0x922u)); ub = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x24u;  // 005636AE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005636B2 push ecx
    if (ua == ub) goto loc_00563786;  // 005636B3 jz 0x00563786
    LoadSS(c, 0, R32(0x8053ACu));  // 005636B9 movss xmm0, dword ptr [0x008053AC]
    W8(c.eax + 0x84Du, uint8_t(0x1u));  // 005636C1 mov byte ptr [eax+0x84D], 0x01
    c.eax = R32(0x921E04u);  // 005636C8 mov eax, [0x00921E04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005636CD movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8053A8u));  // 005636D3 movss xmm0, dword ptr [0x008053A8]
    W32(c.eax + 0x87Cu, 0x4u);  // 005636DB mov dword ptr [eax+0x87C], 0x04
    c.edx = R32(0x921E04u);  // 005636E5 mov edx, [0x00921E04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005636EB movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8053A4u));  // 005636F1 movss xmm0, dword ptr [0x008053A4]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005636F9 movss [esp+0x30], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 005636FF mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00563705 push eax
    CallAt(c, R32(0x9227F4u), 0x0056370C);  // 00563706 call [0x009227F4]
    LoadSS(c, 0, R32(0x8053ACu));  // 0056370C movss xmm0, dword ptr [0x008053AC]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563714 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8053A8u));  // 0056371A movss xmm0, dword ptr [0x008053A8]
    c.ecx = c.esp + 0x2Cu;  // 00563722 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563726 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8053A4u));  // 0056372C movss xmm0, dword ptr [0x008053A4]
    Push(c, c.ecx);  // 00563734 push ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563735 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x00563740);  // 0056373B call 0x0011B430
    Push(c, c.eax);  // 00563740 push eax
    CallAt(c, 0x0011E780, 0x00563746);  // 00563741 call 0x0011E780
    c.eax = R32(0x921E04u);  // 00563746 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0056374B add esp, 0x10
    if (c.eax != c.ebx) {  // 00563750 jz 0x00563757
        c.ecx = c.eax + 0x4u;  // 00563752 lea ecx, [eax+0x04]
        goto loc_00563759;  // 00563755 jmp 0x00563759
    }
    c.ecx = 0u;  // 00563757 xor ecx, ecx
loc_00563759:
    c.edx = R32(c.ecx);  // 00563759 mov edx, [ecx]
    Push(c, c.ecx);  // 0056375B push ecx
    c.eax = c.esp;  // 0056375C mov eax, esp
    W32(c.eax, c.edx);  // 0056375E mov [eax], edx
loc_00563760:
    W32(c.esp + 0x10u, c.esp);  // 00563760 mov [esp+0x10], esp
    Push(c, 0x55AFE0u);  // 00563764 push 0x55AFE0
    Push(c, c.ebx);  // 00563769 push ebx
    Push(c, c.ebx);  // 0056376A push ebx
    Push(c, c.ebx);  // 0056376B push ebx
    Push(c, c.ebx);  // 0056376C push ebx
    CallAt(c, 0x0011A910, 0x00563772);  // 0056376D call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00563772 add esp, 0x18
    c.ecx = R32(c.esp + 0x3Cu);  // 00563775 mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 00563779 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00563780 pop esi
    c.ebx = Pop(c);  // 00563781 pop ebx
    c.esp = c.esp + 0x40u;  // 00563782 add esp, 0x40
    return Ret(c);  // 00563785 ret
loc_00563786:
    LoadSS(c, 0, R32(0x8053A0u));  // 00563786 movss xmm0, dword ptr [0x008053A0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056378E movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x80539Cu));  // 00563794 movss xmm0, dword ptr [0x0080539C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056379C movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83F160u));  // 005637A2 movss xmm0, dword ptr [0x0083F160]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005637AA movss [esp+0x30], xmm0
    c.edx = R32(c.eax + 0x7F8u);  // 005637B0 mov edx, [eax+0x7F8]
    Push(c, c.edx);  // 005637B6 push edx
    CallAt(c, R32(0x9227F4u), 0x005637BD);  // 005637B7 call [0x009227F4]
    LoadSS(c, 0, R32(0x8053A0u));  // 005637BD movss xmm0, dword ptr [0x008053A0]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005637C5 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x80539Cu));  // 005637CB movss xmm0, dword ptr [0x0080539C]
    c.eax = c.esp + 0x2Cu;  // 005637D3 lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005637D7 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83F160u));  // 005637DD movss xmm0, dword ptr [0x0083F160]
    Push(c, c.eax);  // 005637E5 push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005637E6 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x005637F1);  // 005637EC call 0x0011B430
    Push(c, c.eax);  // 005637F1 push eax
    CallAt(c, 0x0011E780, 0x005637F7);  // 005637F2 call 0x0011E780
    c.eax = R32(0x921E04u);  // 005637F7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 005637FC add esp, 0x10
    if (c.eax != c.ebx) {  // 00563801 jz 0x00563812
        c.ecx = c.eax + 0x4u;  // 00563803 lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 00563806 push ecx
        c.ecx = R32(c.ecx);  // 00563807 mov ecx, [ecx]
        c.eax = c.esp;  // 00563809 mov eax, esp
        W32(c.eax, c.ecx);  // 0056380B mov [eax], ecx
        goto loc_00563760;  // 0056380D jmp 0x00563760
    }
    c.ecx = 0u;  // 00563812 xor ecx, ecx
    Push(c, c.ecx);  // 00563814 push ecx
    c.ecx = R32(c.ecx);  // 00563815 mov ecx, [ecx]
    c.eax = c.esp;  // 00563817 mov eax, esp
    W32(c.eax, c.ecx);  // 00563819 mov [eax], ecx
    goto loc_00563760;  // 0056381B jmp 0x00563760
loc_00563820:
    if (c.ecx != 0x5u) goto loc_00563B58;  // 00563823 jnz 0x00563B58
    if (uint32_t(R8(c.eax + 0x922u)) == (c.ebx & 0xFF)) goto loc_005638E0;  // 0056382F jz 0x005638E0
    LoadSS(c, 0, R32(0x804710u));  // 00563835 movss xmm0, dword ptr [0x00804710]
    W8(c.eax + 0x84Du, uint8_t(0x1u));  // 0056383D mov byte ptr [eax+0x84D], 0x01
    c.edx = R32(0x921E04u);  // 00563844 mov edx, [0x00921E04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0056384A movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x80470Cu));  // 00563850 movss xmm0, dword ptr [0x0080470C]
    W32(c.edx + 0x87Cu, 0x5u);  // 00563858 mov dword ptr [edx+0x87C], 0x05
    c.ecx = R32(0x921E04u);  // 00563862 mov ecx, [0x00921E04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00563868 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F5CE4u));  // 0056386E movss xmm0, dword ptr [0x007F5CE4]
    c.eax = c.esp + 0x24u;  // 00563876 lea eax, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056387A movss [esp+0x2C], xmm0
    c.edx = R32(c.ecx + 0x7F8u);  // 00563880 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 00563886 push eax
    Push(c, c.edx);  // 00563887 push edx
    CallAt(c, R32(0x9227F4u), 0x0056388E);  // 00563888 call [0x009227F4]
    LoadSS(c, 0, R32(0x804710u));  // 0056388E movss xmm0, dword ptr [0x00804710]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563896 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x80470Cu));  // 0056389C movss xmm0, dword ptr [0x0080470C]
    c.eax = c.esp + 0x2Cu;  // 005638A4 lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005638A8 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7F5CE4u));  // 005638AE movss xmm0, dword ptr [0x007F5CE4]
    Push(c, c.eax);  // 005638B6 push eax
loc_005638B7:
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005638B7 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x005638C2);  // 005638BD call 0x0011B430
    Push(c, c.eax);  // 005638C2 push eax
    CallAt(c, 0x0011E780, 0x005638C8);  // 005638C3 call 0x0011E780
    c.eax = R32(0x921E04u);  // 005638C8 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 005638CD add esp, 0x10
    if (c.eax == c.ebx) goto loc_00563BF3;  // 005638D2 jz 0x00563BF3
    c.ecx = c.eax + 0x4u;  // 005638D8 lea ecx, [eax+0x04]
    goto loc_00563BF5;  // 005638DB jmp 0x00563BF5
loc_005638E0:
    LoadSS(c, 0, R32(0x805398u));  // 005638E0 movss xmm0, dword ptr [0x00805398]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005638E8 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x805394u));  // 005638EE movss xmm0, dword ptr [0x00805394]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005638F6 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83F160u));  // 005638FC movss xmm0, dword ptr [0x0083F160]
    c.edx = c.esp + 0x24u;  // 00563904 lea edx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563908 movss [esp+0x2C], xmm0
    c.eax = R32(c.eax + 0x7F8u);  // 0056390E mov eax, [eax+0x7F8]
    Push(c, c.edx);  // 00563914 push edx
    Push(c, c.eax);  // 00563915 push eax
    CallAt(c, R32(0x9227F4u), 0x0056391C);  // 00563916 call [0x009227F4]
    LoadSS(c, 0, R32(0x805398u));  // 0056391C movss xmm0, dword ptr [0x00805398]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563924 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x805394u));  // 0056392A movss xmm0, dword ptr [0x00805394]
    c.eax = c.esp + 0x2Cu;  // 00563932 lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563936 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83F160u));  // 0056393C movss xmm0, dword ptr [0x0083F160]
    Push(c, c.eax);  // 00563944 push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563945 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x00563950);  // 0056394B call 0x0011B430
    Push(c, c.eax);  // 00563950 push eax
    CallAt(c, 0x0011E780, 0x00563956);  // 00563951 call 0x0011E780
    c.eax = R32(0x921E04u);  // 00563956 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0056395B add esp, 0x10
    if (c.eax != c.ebx) {  // 00563960 jz 0x00563967
        c.ecx = c.eax + 0x4u;  // 00563962 lea ecx, [eax+0x04]
        goto loc_00563969;  // 00563965 jmp 0x00563969
    }
    c.ecx = 0u;  // 00563967 xor ecx, ecx
loc_00563969:
    Push(c, c.ecx);  // 00563969 push ecx
    c.ecx = R32(c.ecx);  // 0056396A mov ecx, [ecx]
    c.eax = c.esp;  // 0056396C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0056396E mov [esp+0x10], esp
    Push(c, 0x55AB50u);  // 00563972 push 0x55AB50
    Push(c, c.ebx);  // 00563977 push ebx
    Push(c, c.ebx);  // 00563978 push ebx
    Push(c, c.ebx);  // 00563979 push ebx
    Push(c, c.ebx);  // 0056397A push ebx
    W32(c.eax, c.ecx);  // 0056397B mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00563982);  // 0056397D call 0x0011A910
    c.eax = R32(0x921E04u);  // 00563982 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00563987 add esp, 0x18
    if (c.eax != c.ebx) {  // 0056398C jz 0x00563993
        c.ecx = c.eax + 0x4u;  // 0056398E lea ecx, [eax+0x04]
        goto loc_00563995;  // 00563991 jmp 0x00563995
    }
    c.ecx = 0u;  // 00563993 xor ecx, ecx
loc_00563995:
    c.edx = R32(c.ecx);  // 00563995 mov edx, [ecx]
    c.eax = 0x5BD86D7Cu;  // 00563997 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 0056399C push eax
    Push(c, c.ecx);  // 0056399D push ecx
    c.eax = c.esp;  // 0056399E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005639A0 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005639A4 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005639AB);  // 005639A6 call 0x0011E570
    LoadSS(c, 0, R32(0x805390u));  // 005639AB movss xmm0, dword ptr [0x00805390]
    Push(c, c.ecx);  // 005639B3 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005639B4 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7F7E18u));  // 005639BA movss xmm0, dword ptr [0x007F7E18]
    c.ecx = R32(c.esp + 0x30u);  // 005639C2 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005639C6 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 005639CC movss xmm0, dword ptr [0x0083EB5C]
    c.edx = R32(c.esp + 0x34u);  // 005639D4 mov edx, [esp+0x34]
    c.eax = c.esp;  // 005639D8 mov eax, esp
    W32(c.eax, c.ecx);  // 005639DA mov [eax], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005639DC movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 005639E2 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 005639E6 mov [eax+0x04], edx
    c.edx = R32(0x921E04u);  // 005639E9 mov edx, [0x00921E04]
    Push(c, c.ecx);  // 005639EF push ecx
    W32(c.eax + 0x8u, c.ecx);  // 005639F0 mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x860u);  // 005639F3 mov ecx, [edx+0x860]
    c.eax = c.esp;  // 005639F9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005639FB mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005639FF mov [eax], ecx
    CallAt(c, 0x00531AA0, 0x00563A06);  // 00563A01 call 0x00531AA0
    LoadSS(c, 0, R32(0x80538Cu));  // 00563A06 movss xmm0, dword ptr [0x0080538C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563A0E movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x805388u));  // 00563A14 movss xmm0, dword ptr [0x00805388]
    c.eax = R32(c.esp + 0x34u);  // 00563A1C mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00563A20 add esp, 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563A23 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 00563A29 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00563A2D movss xmm0, dword ptr [0x0083EB5C]
    c.edx = c.esp;  // 00563A35 mov edx, esp
    W32(c.edx, c.eax);  // 00563A37 mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 00563A39 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00563A3C push ecx
    c.ecx = R32(0x921E04u);  // 00563A3D mov ecx, [0x00921E04]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00563A43 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 00563A49 mov eax, [esp+0x3C]
    W32(c.edx + 0x8u, c.eax);  // 00563A4D mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x934u);  // 00563A50 mov edx, [ecx+0x934]
    c.eax = c.esp;  // 00563A56 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563A58 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00563A5C mov [eax], edx
    CallAt(c, 0x00531AA0, 0x00563A63);  // 00563A5E call 0x00531AA0
    LoadSS(c, 0, R32(0x805384u));  // 00563A63 movss xmm0, dword ptr [0x00805384]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563A6B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x805380u));  // 00563A71 movss xmm0, dword ptr [0x00805380]
    c.ecx = R32(c.esp + 0x34u);  // 00563A79 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00563A7D add esp, 0x04
    c.eax = c.esp;  // 00563A80 mov eax, esp
    W32(c.eax, c.ecx);  // 00563A82 mov [eax], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563A84 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00563A8A movss xmm0, dword ptr [0x0083EB5C]
    c.edx = R32(c.esp + 0x34u);  // 00563A92 mov edx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563A96 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 00563A9C mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00563AA0 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00563AA3 mov [eax+0x08], ecx
    c.ecx = R32(0x921E04u);  // 00563AA6 mov ecx, [0x00921E04]
    Push(c, c.ebx);  // 00563AAC push ebx
    c.ecx = c.ecx + 0x884u;  // 00563AAD add ecx, 0x884
    CallAt(c, 0x0045CB70, 0x00563AB8);  // 00563AB3 call 0x0045CB70
    c.edx = R32(c.eax);  // 00563AB8 mov edx, [eax]
    Push(c, c.ecx);  // 00563ABA push ecx
    c.ecx = c.esp;  // 00563ABB mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563ABD mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00563AC1 mov [ecx], edx
    CallAt(c, 0x00531AA0, 0x00563AC8);  // 00563AC3 call 0x00531AA0
    LoadSS(c, 0, R32(0x80537Cu));  // 00563AC8 movss xmm0, dword ptr [0x0080537C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563AD0 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x805378u));  // 00563AD6 movss xmm0, dword ptr [0x00805378]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563ADE movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00563AE4 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00563AEC movss [esp+0x3C], xmm0
    c.esp = c.esp + 0x4u;  // 00563AF2 add esp, 0x04
    c.ecx = R32(c.esp + 0x30u);  // 00563AF5 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00563AF9 mov edx, [esp+0x34]
    c.eax = c.esp;  // 00563AFD mov eax, esp
    W32(c.eax, c.ecx);  // 00563AFF mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00563B01 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00563B05 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00563B08 mov [eax+0x08], ecx
    c.ecx = R32(0x921E04u);  // 00563B0B mov ecx, [0x00921E04]
    Push(c, 0x1u);  // 00563B11 push 0x01
    c.ecx = c.ecx + 0x884u;  // 00563B13 add ecx, 0x884
    CallAt(c, 0x0045CB70, 0x00563B1E);  // 00563B19 call 0x0045CB70
    c.edx = R32(c.eax);  // 00563B1E mov edx, [eax]
    Push(c, c.ecx);  // 00563B20 push ecx
    c.ecx = c.esp;  // 00563B21 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563B23 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00563B27 mov [ecx], edx
    CallAt(c, 0x00531AA0, 0x00563B2E);  // 00563B29 call 0x00531AA0
    Push(c, 0x3F800000u);  // 00563B2E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00563B38);  // 00563B33 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00563B38 mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00563B3D add esp, 0x14
    W8(c.eax + 0x928u, uint8_t(0x1u));  // 00563B40 mov byte ptr [eax+0x928], 0x01
    c.ecx = R32(c.esp + 0x3Cu);  // 00563B47 mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 00563B4B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00563B52 pop esi
    c.ebx = Pop(c);  // 00563B53 pop ebx
    c.esp = c.esp + 0x40u;  // 00563B54 add esp, 0x40
    return Ret(c);  // 00563B57 ret
loc_00563B58:
    if (c.ecx != 0x6u) goto loc_00563CBD;  // 00563B5B jnz 0x00563CBD
    ua = uint32_t(R8(c.eax + 0x922u)); ub = (c.ebx & 0xFF);
    c.edx = c.esp + 0x24u;  // 00563B67 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00563B6B push edx
    if (ua == ub) goto loc_00563C22;  // 00563B6C jz 0x00563C22
    LoadSS(c, 0, R32(0x805374u));  // 00563B72 movss xmm0, dword ptr [0x00805374]
    W8(c.eax + 0x84Du, uint8_t(0x1u));  // 00563B7A mov byte ptr [eax+0x84D], 0x01
    c.ecx = R32(0x921E04u);  // 00563B81 mov ecx, [0x00921E04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00563B87 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x805370u));  // 00563B8D movss xmm0, dword ptr [0x00805370]
    W32(c.ecx + 0x87Cu, 0x6u);  // 00563B95 mov dword ptr [ecx+0x87C], 0x06
    c.eax = R32(0x921E04u);  // 00563B9F mov eax, [0x00921E04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563BA4 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83F0A8u));  // 00563BAA movss xmm0, dword ptr [0x0083F0A8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563BB2 movss [esp+0x30], xmm0
    c.ecx = R32(c.eax + 0x7F8u);  // 00563BB8 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00563BBE push ecx
    CallAt(c, R32(0x9227F4u), 0x00563BC5);  // 00563BBF call [0x009227F4]
    LoadSS(c, 0, R32(0x805374u));  // 00563BC5 movss xmm0, dword ptr [0x00805374]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563BCD movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x805370u));  // 00563BD3 movss xmm0, dword ptr [0x00805370]
    c.edx = c.esp + 0x2Cu;  // 00563BDB lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563BDF movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83F0A8u));  // 00563BE5 movss xmm0, dword ptr [0x0083F0A8]
    Push(c, c.edx);  // 00563BED push edx
    goto loc_005638B7;  // 00563BEE jmp 0x005638B7
loc_00563BF3:
    c.ecx = 0u;  // 00563BF3 xor ecx, ecx
loc_00563BF5:
    Push(c, c.ecx);  // 00563BF5 push ecx
    c.ecx = R32(c.ecx);  // 00563BF6 mov ecx, [ecx]
    c.eax = c.esp;  // 00563BF8 mov eax, esp
    W32(c.eax, c.ecx);  // 00563BFA mov [eax], ecx
loc_00563BFC:
    W32(c.esp + 0x10u, c.esp);  // 00563BFC mov [esp+0x10], esp
    Push(c, 0x558E60u);  // 00563C00 push 0x558E60
    Push(c, c.ebx);  // 00563C05 push ebx
    Push(c, c.ebx);  // 00563C06 push ebx
    Push(c, c.ebx);  // 00563C07 push ebx
    Push(c, c.ebx);  // 00563C08 push ebx
    CallAt(c, 0x0011A910, 0x00563C0E);  // 00563C09 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00563C0E add esp, 0x18
    c.ecx = R32(c.esp + 0x3Cu);  // 00563C11 mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 00563C15 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00563C1C pop esi
    c.ebx = Pop(c);  // 00563C1D pop ebx
    c.esp = c.esp + 0x40u;  // 00563C1E add esp, 0x40
    return Ret(c);  // 00563C21 ret
loc_00563C22:
    LoadSS(c, 0, R32(0x804710u));  // 00563C22 movss xmm0, dword ptr [0x00804710]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00563C2A movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x80470Cu));  // 00563C30 movss xmm0, dword ptr [0x0080470C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563C38 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7F5CE4u));  // 00563C3E movss xmm0, dword ptr [0x007F5CE4]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563C46 movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0x7F8u);  // 00563C4C mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00563C52 push eax
    CallAt(c, R32(0x9227F4u), 0x00563C59);  // 00563C53 call [0x009227F4]
    LoadSS(c, 0, R32(0x804710u));  // 00563C59 movss xmm0, dword ptr [0x00804710]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563C61 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x80470Cu));  // 00563C67 movss xmm0, dword ptr [0x0080470C]
    c.ecx = c.esp + 0x2Cu;  // 00563C6F lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563C73 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7F5CE4u));  // 00563C79 movss xmm0, dword ptr [0x007F5CE4]
    Push(c, c.ecx);  // 00563C81 push ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563C82 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x00563C8D);  // 00563C88 call 0x0011B430
    Push(c, c.eax);  // 00563C8D push eax
    CallAt(c, 0x0011E780, 0x00563C93);  // 00563C8E call 0x0011E780
    c.eax = R32(0x921E04u);  // 00563C93 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00563C98 add esp, 0x10
    if (c.eax != c.ebx) {  // 00563C9D jz 0x00563CAF
        c.edx = R32(c.eax + 0x4u);  // 00563C9F mov edx, [eax+0x04]
        c.ecx = c.eax + 0x4u;  // 00563CA2 lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 00563CA5 push ecx
        c.eax = c.esp;  // 00563CA6 mov eax, esp
        W32(c.eax, c.edx);  // 00563CA8 mov [eax], edx
        goto loc_00563BFC;  // 00563CAA jmp 0x00563BFC
    }
    c.ecx = 0u;  // 00563CAF xor ecx, ecx
    c.edx = R32(c.ecx);  // 00563CB1 mov edx, [ecx]
    Push(c, c.ecx);  // 00563CB3 push ecx
    c.eax = c.esp;  // 00563CB4 mov eax, esp
    W32(c.eax, c.edx);  // 00563CB6 mov [eax], edx
    goto loc_00563BFC;  // 00563CB8 jmp 0x00563BFC
loc_00563CBD:
    if (c.ecx != 0x7u) goto loc_00563F3B;  // 00563CC0 jnz 0x00563F3B
    LoadSS(c, 0, R32(0x80536Cu));  // 00563CC6 movss xmm0, dword ptr [0x0080536C]
    W8(c.eax + 0x84Cu, uint8_t(0x1u));  // 00563CCE mov byte ptr [eax+0x84C], 0x01
    c.eax = R32(0x921E04u);  // 00563CD5 mov eax, [0x00921E04]
    W8(c.eax + 0x930u, uint8_t((c.ebx & 0xFF)));  // 00563CDA mov byte ptr [eax+0x930], bl
    c.ecx = R32(0x921E04u);  // 00563CE0 mov ecx, [0x00921E04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00563CE6 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x805368u));  // 00563CEC movss xmm0, dword ptr [0x00805368]
    W8(c.ecx + 0x8DCu, uint8_t((c.ebx & 0xFF)));  // 00563CF4 mov byte ptr [ecx+0x8DC], bl
    c.edx = R32(0x921E04u);  // 00563CFA mov edx, [0x00921E04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00563D00 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x805364u));  // 00563D06 movss xmm0, dword ptr [0x00805364]
    c.ecx = c.esp + 0x24u;  // 00563D0E lea ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563D12 movss [esp+0x2C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 00563D18 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 00563D1E push ecx
    Push(c, c.eax);  // 00563D1F push eax
    CallAt(c, R32(0x9227F4u), 0x00563D26);  // 00563D20 call [0x009227F4]
    LoadSS(c, 0, R32(0x80536Cu));  // 00563D26 movss xmm0, dword ptr [0x0080536C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563D2E movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x805368u));  // 00563D34 movss xmm0, dword ptr [0x00805368]
    c.edx = c.esp + 0x2Cu;  // 00563D3C lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563D40 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x805364u));  // 00563D46 movss xmm0, dword ptr [0x00805364]
    Push(c, c.edx);  // 00563D4E push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563D4F movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x00563D5A);  // 00563D55 call 0x0011B430
    Push(c, c.eax);  // 00563D5A push eax
    CallAt(c, 0x0011E780, 0x00563D60);  // 00563D5B call 0x0011E780
    c.eax = R32(0x921E04u);  // 00563D60 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00563D65 add esp, 0x10
    if (c.eax != c.ebx) {  // 00563D6A jz 0x00563D71
        c.ecx = c.eax + 0x4u;  // 00563D6C lea ecx, [eax+0x04]
        goto loc_00563D73;  // 00563D6F jmp 0x00563D73
    }
    c.ecx = 0u;  // 00563D71 xor ecx, ecx
loc_00563D73:
    Push(c, c.ecx);  // 00563D73 push ecx
    c.ecx = R32(c.ecx);  // 00563D74 mov ecx, [ecx]
    c.eax = c.esp;  // 00563D76 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00563D78 mov [esp+0x10], esp
    Push(c, 0x555E60u);  // 00563D7C push 0x555E60
    Push(c, c.ebx);  // 00563D81 push ebx
    Push(c, c.ebx);  // 00563D82 push ebx
    Push(c, c.ebx);  // 00563D83 push ebx
    Push(c, c.ebx);  // 00563D84 push ebx
    W32(c.eax, c.ecx);  // 00563D85 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00563D8C);  // 00563D87 call 0x0011A910
    c.eax = R32(0x921E04u);  // 00563D8C mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00563D91 add esp, 0x18
    if (c.eax != c.ebx) {  // 00563D96 jz 0x00563D9D
        c.ecx = c.eax + 0x4u;  // 00563D98 lea ecx, [eax+0x04]
        goto loc_00563D9F;  // 00563D9B jmp 0x00563D9F
    }
    c.ecx = 0u;  // 00563D9D xor ecx, ecx
loc_00563D9F:
    c.edx = R32(c.ecx);  // 00563D9F mov edx, [ecx]
    c.eax = 0x5BD86D7Cu;  // 00563DA1 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 00563DA6 push eax
    Push(c, c.ecx);  // 00563DA7 push ecx
    c.eax = c.esp;  // 00563DA8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00563DAA mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00563DAE mov [eax], edx
    CallAt(c, 0x0011E570, 0x00563DB5);  // 00563DB0 call 0x0011E570
    LoadSS(c, 0, R32(0x805360u));  // 00563DB5 movss xmm0, dword ptr [0x00805360]
    Push(c, c.ecx);  // 00563DBD push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563DBE movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x80535Cu));  // 00563DC4 movss xmm0, dword ptr [0x0080535C]
    c.ecx = R32(c.esp + 0x30u);  // 00563DCC mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563DD0 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4E18u));  // 00563DD6 movss xmm0, dword ptr [0x007F4E18]
    c.edx = R32(c.esp + 0x34u);  // 00563DDE mov edx, [esp+0x34]
    c.eax = c.esp;  // 00563DE2 mov eax, esp
    W32(c.eax, c.ecx);  // 00563DE4 mov [eax], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563DE6 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 00563DEC mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00563DF0 mov [eax+0x04], edx
    c.edx = R32(0x921E04u);  // 00563DF3 mov edx, [0x00921E04]
    Push(c, c.ecx);  // 00563DF9 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00563DFA mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x860u);  // 00563DFD mov ecx, [edx+0x860]
    c.eax = c.esp;  // 00563E03 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563E05 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00563E09 mov [eax], ecx
    CallAt(c, 0x00531AA0, 0x00563E10);  // 00563E0B call 0x00531AA0
    LoadSS(c, 0, R32(0x805358u));  // 00563E10 movss xmm0, dword ptr [0x00805358]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563E18 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x805354u));  // 00563E1E movss xmm0, dword ptr [0x00805354]
    c.eax = R32(c.esp + 0x34u);  // 00563E26 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00563E2A add esp, 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563E2D movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 00563E33 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x7F4E18u));  // 00563E37 movss xmm0, dword ptr [0x007F4E18]
    c.edx = c.esp;  // 00563E3F mov edx, esp
    W32(c.edx, c.eax);  // 00563E41 mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 00563E43 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00563E46 push ecx
    c.ecx = R32(0x921E04u);  // 00563E47 mov ecx, [0x00921E04]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00563E4D movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 00563E53 mov eax, [esp+0x3C]
    W32(c.edx + 0x8u, c.eax);  // 00563E57 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x934u);  // 00563E5A mov edx, [ecx+0x934]
    c.eax = c.esp;  // 00563E60 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563E62 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00563E66 mov [eax], edx
    CallAt(c, 0x00531AA0, 0x00563E6D);  // 00563E68 call 0x00531AA0
    LoadSS(c, 0, R32(0x805350u));  // 00563E6D movss xmm0, dword ptr [0x00805350]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563E75 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x80534Cu));  // 00563E7B movss xmm0, dword ptr [0x0080534C]
    c.ecx = R32(c.esp + 0x34u);  // 00563E83 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00563E87 add esp, 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563E8A movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4E18u));  // 00563E90 movss xmm0, dword ptr [0x007F4E18]
    c.edx = R32(c.esp + 0x34u);  // 00563E98 mov edx, [esp+0x34]
    c.eax = c.esp;  // 00563E9C mov eax, esp
    W32(c.eax, c.ecx);  // 00563E9E mov [eax], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563EA0 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 00563EA6 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00563EAA mov [eax+0x04], edx
    c.edx = R32(0x921E04u);  // 00563EAD mov edx, [0x00921E04]
    Push(c, c.ecx);  // 00563EB3 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00563EB4 mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x890u);  // 00563EB7 mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00563EBD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563EBF mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00563EC3 mov [eax], ecx
    CallAt(c, 0x00531AA0, 0x00563ECA);  // 00563EC5 call 0x00531AA0
    LoadSS(c, 0, R32(0x805348u));  // 00563ECA movss xmm0, dword ptr [0x00805348]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563ED2 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x805344u));  // 00563ED8 movss xmm0, dword ptr [0x00805344]
    c.eax = R32(c.esp + 0x34u);  // 00563EE0 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00563EE4 add esp, 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00563EE7 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4E18u));  // 00563EED movss xmm0, dword ptr [0x007F4E18]
    c.edx = c.esp;  // 00563EF5 mov edx, esp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563EF7 movss [esp+0x38], xmm0
    W32(c.edx, c.eax);  // 00563EFD mov [edx], eax
    c.ecx = R32(c.esp + 0x34u);  // 00563EFF mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00563F03 mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 00563F07 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00563F0A push ecx
    c.ecx = R32(0x921E04u);  // 00563F0B mov ecx, [0x00921E04]
    W32(c.edx + 0x8u, c.eax);  // 00563F11 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x848u);  // 00563F14 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00563F1A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00563F1C mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00563F20 mov [eax], edx
    CallAt(c, 0x00531AA0, 0x00563F27);  // 00563F22 call 0x00531AA0
    c.esp = c.esp + 0x10u;  // 00563F27 add esp, 0x10
    c.ecx = R32(c.esp + 0x3Cu);  // 00563F2A mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 00563F2E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00563F35 pop esi
    c.ebx = Pop(c);  // 00563F36 pop ebx
    c.esp = c.esp + 0x40u;  // 00563F37 add esp, 0x40
    return Ret(c);  // 00563F3A ret
loc_00563F3B:
    if (c.ecx != 0x29Au) goto loc_00564275;  // 00563F41 jnz 0x00564275
    LoadSS(c, 0, R32(0x8053DCu));  // 00563F47 movss xmm0, dword ptr [0x008053DC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00563F4F movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x8053D8u));  // 00563F55 movss xmm0, dword ptr [0x008053D8]
    W8(c.eax + 0x978u, uint8_t(0x1u));  // 00563F5D mov byte ptr [eax+0x978], 0x01
    c.eax = R32(0x921E04u);  // 00563F64 mov eax, [0x00921E04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00563F69 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8053D4u));  // 00563F6F movss xmm0, dword ptr [0x008053D4]
    c.ecx = c.esp + 0x24u;  // 00563F77 lea ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563F7B movss [esp+0x2C], xmm0
    c.eax = R32(c.eax + 0x7F8u);  // 00563F81 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 00563F87 push ecx
    Push(c, c.eax);  // 00563F88 push eax
    CallAt(c, R32(0x9227F4u), 0x00563F8F);  // 00563F89 call [0x009227F4]
    LoadSS(c, 0, R32(0x8053DCu));  // 00563F8F movss xmm0, dword ptr [0x008053DC]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00563F97 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8053D8u));  // 00563F9D movss xmm0, dword ptr [0x008053D8]
    c.edx = c.esp + 0x2Cu;  // 00563FA5 lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00563FA9 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8053D4u));  // 00563FAF movss xmm0, dword ptr [0x008053D4]
    Push(c, c.edx);  // 00563FB7 push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00563FB8 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B430, 0x00563FC3);  // 00563FBE call 0x0011B430
    Push(c, c.eax);  // 00563FC3 push eax
    CallAt(c, 0x0011E780, 0x00563FC9);  // 00563FC4 call 0x0011E780
    c.eax = R32(0x921E04u);  // 00563FC9 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00563FCE add esp, 0x10
    if (c.eax != c.ebx) {  // 00563FD3 jz 0x00563FDA
        c.ecx = c.eax + 0x4u;  // 00563FD5 lea ecx, [eax+0x04]
        goto loc_00563FDC;  // 00563FD8 jmp 0x00563FDC
    }
    c.ecx = 0u;  // 00563FDA xor ecx, ecx
loc_00563FDC:
    Push(c, c.ecx);  // 00563FDC push ecx
    c.ecx = R32(c.ecx);  // 00563FDD mov ecx, [ecx]
    c.eax = c.esp;  // 00563FDF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00563FE1 mov [esp+0x10], esp
    Push(c, 0x562230u);  // 00563FE5 push 0x562230
    Push(c, c.ebx);  // 00563FEA push ebx
    Push(c, c.ebx);  // 00563FEB push ebx
    Push(c, c.ebx);  // 00563FEC push ebx
    Push(c, c.ebx);  // 00563FED push ebx
    W32(c.eax, c.ecx);  // 00563FEE mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00563FF5);  // 00563FF0 call 0x0011A910
    Push(c, 0x3F000000u);  // 00563FF5 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00563FFF);  // 00563FFA call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00563FFF add esp, 0x1C
    Push(c, 0x82DDA8u);  // 00564002 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00564007 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00564010);  // 0056400B call 0x0011EB50
    Push(c, 0x8037CCu);  // 00564010 push 0x8037CC
    c.ecx = c.esp + 0xCu;  // 00564015 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.ebx);  // 00564019 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x00564022);  // 0056401D call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00564022 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00564026 push edx
    c.eax = c.esp + 0x10u;  // 00564027 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0056402B push eax
    c.ecx = c.esp + 0x10u;  // 0056402C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00564030 push ecx
    c.edx = c.esp + 0x24u;  // 00564031 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00564035 push edx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00564036 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011A310, 0x00564040);  // 0056403B call 0x0011A310
    c.esp = c.esp + 0xCu;  // 00564040 add esp, 0x0C
    c.ecx = c.eax;  // 00564043 mov ecx, eax
    CallAt(c, 0x00119AF0, 0x0056404A);  // 00564045 call 0x00119AF0
    c.edx = R32(c.eax);  // 0056404A mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 0056404C sub esp, 0x0C
    c.ecx = c.esp;  // 0056404F mov ecx, esp
    W32(c.ecx, c.edx);  // 00564051 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00564053 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00564056 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00564059 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0056405C push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0056405D mov [ecx+0x08], eax
    c.ecx = R32(0x921E04u);  // 00564060 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 00564066 mov edx, [ecx+0x860]
    c.eax = c.esp;  // 0056406C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0056406E mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00564072 mov [eax], edx
    CallAt(c, 0x00531AA0, 0x00564079);  // 00564074 call 0x00531AA0
    c.esp = c.esp + 0x10u;  // 00564079 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0056407C lea ecx, [esp+0x08]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00564080 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00564089);  // 00564084 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 00564089 or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 0056408C lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.esi);  // 00564090 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x00564099);  // 00564094 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00564099 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0056409E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005640A7);  // 005640A2 call 0x0011EB50
    Push(c, 0x8037E8u);  // 005640A7 push 0x8037E8
    c.ecx = c.esp + 0x10u;  // 005640AC lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0x2u);  // 005640B0 mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x005640BD);  // 005640B8 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 005640BD lea eax, [esp+0x24]
    Push(c, c.eax);  // 005640C1 push eax
    c.ecx = c.esp + 0xCu;  // 005640C2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005640C6 push ecx
    c.edx = c.esp + 0x14u;  // 005640C7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005640CB push edx
    c.eax = c.esp + 0x28u;  // 005640CC lea eax, [esp+0x28]
    Push(c, c.eax);  // 005640D0 push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005640D1 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011A310, 0x005640DB);  // 005640D6 call 0x0011A310
    c.esp = c.esp + 0xCu;  // 005640DB add esp, 0x0C
    c.ecx = c.eax;  // 005640DE mov ecx, eax
    CallAt(c, 0x00119AF0, 0x005640E5);  // 005640E0 call 0x00119AF0
    c.edx = R32(c.eax);  // 005640E5 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 005640E7 sub esp, 0x0C
    c.ecx = c.esp;  // 005640EA mov ecx, esp
    W32(c.ecx, c.edx);  // 005640EC mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005640EE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005640F1 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005640F4 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 005640F7 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 005640F8 mov [ecx+0x08], eax
    c.ecx = R32(0x921E04u);  // 005640FB mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 00564101 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00564107 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00564109 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0056410D mov [eax], edx
    CallAt(c, 0x00531AA0, 0x00564114);  // 0056410F call 0x00531AA0
    c.esp = c.esp + 0x10u;  // 00564114 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00564117 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0056411B mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x00564125);  // 00564120 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00564125 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, c.esi);  // 00564129 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x00564132);  // 0056412D call 0x0011D640
    Push(c, 0x82DDA8u);  // 00564132 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00564137 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00564140);  // 0056413B call 0x0011EB50
    Push(c, 0x805328u);  // 00564140 push 0x805328
    c.ecx = c.esp + 0x10u;  // 00564145 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0x4u);  // 00564149 mov dword ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x00564156);  // 00564151 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 00564156 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0056415A push eax
    c.ecx = c.esp + 0xCu;  // 0056415B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0056415F push ecx
    c.edx = c.esp + 0x14u;  // 00564160 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00564164 push edx
    c.eax = c.esp + 0x28u;  // 00564165 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00564169 push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0056416A mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011A310, 0x00564174);  // 0056416F call 0x0011A310
    c.esp = c.esp + 0xCu;  // 00564174 add esp, 0x0C
    c.ecx = c.eax;  // 00564177 mov ecx, eax
    CallAt(c, 0x00119AF0, 0x0056417E);  // 00564179 call 0x00119AF0
    c.edx = R32(c.eax);  // 0056417E mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 00564180 sub esp, 0x0C
    c.ecx = c.esp;  // 00564183 mov ecx, esp
    W32(c.ecx, c.edx);  // 00564185 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00564187 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056418A mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0056418D mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00564190 mov [ecx+0x08], eax
    c.ecx = R32(0x921E04u);  // 00564193 mov ecx, [0x00921E04]
    Push(c, c.ebx);  // 00564199 push ebx
    c.ecx = c.ecx + 0x884u;  // 0056419A add ecx, 0x884
    CallAt(c, 0x0045CB70, 0x005641A5);  // 005641A0 call 0x0045CB70
    c.edx = R32(c.eax);  // 005641A5 mov edx, [eax]
    Push(c, c.ecx);  // 005641A7 push ecx
    c.ecx = c.esp;  // 005641A8 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005641AA mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005641AE mov [ecx], edx
    CallAt(c, 0x00531AA0, 0x005641B5);  // 005641B0 call 0x00531AA0
    c.esp = c.esp + 0x10u;  // 005641B5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005641B8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005641BC mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005641C6);  // 005641C1 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005641C6 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, c.esi);  // 005641CA mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x005641D3);  // 005641CE call 0x0011D640
    Push(c, 0x82DDA8u);  // 005641D3 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005641D8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005641E1);  // 005641DC call 0x0011EB50
    Push(c, 0x80530Cu);  // 005641E1 push 0x80530C
    c.ecx = c.esp + 0x14u;  // 005641E6 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x6u);  // 005641EA mov dword ptr [esp+0x48], 0x06
    CallAt(c, 0x0011EB50, 0x005641F7);  // 005641F2 call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 005641F7 lea eax, [esp+0x30]
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 005641FB mov byte ptr [esp+0x44], 0x07
    Push(c, c.eax);  // 00564200 push eax
    c.ecx = c.esp + 0x18u;  // 00564201 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00564205 push ecx
    c.edx = c.esp + 0x18u;  // 00564206 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0056420A push edx
    c.eax = c.esp + 0x2Cu;  // 0056420B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0056420F push eax
    CallAt(c, 0x0011A310, 0x00564215);  // 00564210 call 0x0011A310
    c.esp = c.esp + 0xCu;  // 00564215 add esp, 0x0C
    c.ecx = c.eax;  // 00564218 mov ecx, eax
    CallAt(c, 0x00119AF0, 0x0056421F);  // 0056421A call 0x00119AF0
    c.edx = R32(c.eax);  // 0056421F mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 00564221 sub esp, 0x0C
    c.ecx = c.esp;  // 00564224 mov ecx, esp
    W32(c.ecx, c.edx);  // 00564226 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00564228 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056422B mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0056422E mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00564231 mov [ecx+0x08], eax
    c.ecx = R32(0x921E04u);  // 00564234 mov ecx, [0x00921E04]
    Push(c, 0x1u);  // 0056423A push 0x01
    c.ecx = c.ecx + 0x884u;  // 0056423C add ecx, 0x884
    CallAt(c, 0x0045CB70, 0x00564247);  // 00564242 call 0x0045CB70
    c.edx = R32(c.eax);  // 00564247 mov edx, [eax]
    Push(c, c.ecx);  // 00564249 push ecx
    c.ecx = c.esp;  // 0056424A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0056424C mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 00564250 mov [ecx], edx
    CallAt(c, 0x00531AA0, 0x00564257);  // 00564252 call 0x00531AA0
    c.esp = c.esp + 0x10u;  // 00564257 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0056425A lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 0056425E mov byte ptr [esp+0x44], 0x06
    CallAt(c, 0x0011D640, 0x00564268);  // 00564263 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00564268 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 0056426C mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x00564275);  // 00564270 call 0x0011D640
loc_00564275:
    c.ecx = R32(c.esp + 0x3Cu);  // 00564275 mov ecx, [esp+0x3C]
    c.esi = Pop(c);  // 00564279 pop esi
    W32(c.fs_base, c.ecx);  // 0056427A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00564281 pop ebx
    c.esp = c.esp + 0x40u;  // 00564282 add esp, 0x40
    return Ret(c);  // 00564285 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00546F10) { decomp::BroLvl_kasserine_HidingFromTank(ctx); }
DECOMP_FUNC(0054DE00) { decomp::BroLvl_kasserine_MedicScene(ctx); }
DECOMP_FUNC(00558EC0) { decomp::BroLvl_kasserine_Event3Part2(ctx); }
DECOMP_FUNC(0055B979) { decomp::BroLvl_kassrine_SetGoalPosFromNode_Wait_sniper_position(ctx); }
DECOMP_FUNC(0055D0B0) { decomp::BroLvl_kasserine_Event3(ctx); }
DECOMP_FUNC(00560500) { decomp::BroLvl_kasserine_Event2(ctx); }
DECOMP_FUNC(005630F0) { decomp::BroLvl_kasserine_Event2BuddiesGoto(ctx); }
