// script / KASSPASS mission section, agent 2 round 38: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasspass_GetTagOrigin_Spawn_tag_flash (004F1D00): calls the script interface's GScr_GetTagOrigin ("tag_flash", "script_origin"), the script interface's GScr_Spawn, the script interface's GScr_GetTagAngles ("tag_flash"), the script interface's ScrEnt_SetAngles, the script interface's GScr_LinkToTagWithOffset ("tag_flash"), the script interface's GScr_PlaySound ("sniper_muzzle_flash"), Scr_Wait, the script interface's GScr_Delete; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_GetTagOrigin_Spawn_tag_flash(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F1D00 push 0xFFFFFFFF
    Push(c, 0x3463D6u);  // 004F1D02 push 0x3463D6
    c.eax = R32(c.fs_base);  // 004F1D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F1D0D push eax
    W32(c.fs_base, c.esp);  // 004F1D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 004F1D15 sub esp, 0x24
    Push(c, c.ebp);  // 004F1D18 push ebp
    Push(c, c.esi);  // 004F1D19 push esi
    Push(c, c.edi);  // 004F1D1A push edi
    Push(c, 0x8389C0u);  // 004F1D1B push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 004F1D20 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F1D29);  // 004F1D24 call 0x0011EB50
    Push(c, 0x83AB88u);  // 004F1D29 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 004F1D2E lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0x0u);  // 004F1D32 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011EB50, 0x004F1D3F);  // 004F1D3A call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004F1D3F movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x40u);  // 004F1D47 mov edi, [esp+0x40]
    c.eax = c.esp + 0x10u;  // 004F1D4B lea eax, [esp+0x10]
    Push(c, c.eax);  // 004F1D4F push eax
    c.ecx = c.esp + 0x1Cu;  // 004F1D50 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004F1D54 push ecx
    Push(c, c.edi);  // 004F1D55 push edi
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 004F1D56 mov byte ptr [esp+0x44], 0x01
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F1D5B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F1D61 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F1D67 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x004F1D73);  // 004F1D6D call [0x0092261C]
    c.edx = R32(c.esp + 0x24u);  // 004F1D73 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 004F1D77 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 004F1D7B mov ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004F1D7F mov [esp+0x30], edx
    Push(c, 0x0u);  // 004F1D83 push 0x00
    c.edx = c.esp + 0x34u;  // 004F1D85 lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.eax);  // 004F1D89 mov [esp+0x38], eax
    Push(c, c.edx);  // 004F1D8D push edx
    c.eax = c.esp + 0x20u;  // 004F1D8E lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F1D92 push eax
    W32(c.esp + 0x44u, c.ecx);  // 004F1D93 mov [esp+0x44], ecx
    CallAt(c, R32(0x9222F0u), 0x004F1D9D);  // 004F1D97 call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 004F1D9D add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 004F1DA0 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004F1DA4 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004F1DA6 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004F1DB0);  // 004F1DAB call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004F1DB0 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 004F1DB3 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 004F1DB7 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x004F1DC0);  // 004F1DBB call 0x0011D640
    Push(c, 0x8389C0u);  // 004F1DC0 push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 004F1DC5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F1DCE);  // 004F1DC9 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004F1DCE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 004F1DD6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004F1DDA push ecx
    c.edx = c.esp + 0x1Cu;  // 004F1DDB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004F1DDF push edx
    Push(c, c.edi);  // 004F1DE0 push edi
    W32(c.esp + 0x44u, 0x2u);  // 004F1DE1 mov dword ptr [esp+0x44], 0x02
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F1DE9 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F1DEF movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F1DF5 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x004F1E01);  // 004F1DFB call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 004F1E01 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 004F1E05 mov edx, [esp+0x28]
    c.eax = c.esp;  // 004F1E09 mov eax, esp
    W32(c.eax, c.ecx);  // 004F1E0B mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 004F1E0D mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 004F1E11 mov [eax+0x04], edx
    Push(c, c.esi);  // 004F1E14 push esi
    W32(c.eax + 0x8u, c.ecx);  // 004F1E15 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x004F1E1E);  // 004F1E18 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004F1E1E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004F1E21 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 004F1E25 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x004F1E2E);  // 004F1E29 call 0x0011D640
    Push(c, 0x8389C0u);  // 004F1E2E push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 004F1E33 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F1E3C);  // 004F1E37 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004F1E3C xorps xmm0, xmm0
    W32(c.esp + 0x38u, 0x3u);  // 004F1E3F mov dword ptr [esp+0x38], 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F1E47 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F1E4D movss [esp+0x28], xmm0
    Push(c, 0x0u);  // 004F1E53 push 0x00
    c.edx = c.esp + 0x28u;  // 004F1E55 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004F1E59 push edx
    c.eax = c.esp + 0x20u;  // 004F1E5A lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F1E5E push eax
    c.ecx = c.esp + 0x1Cu;  // 004F1E5F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004F1E63 push ecx
    Push(c, c.edi);  // 004F1E64 push edi
    Push(c, c.esi);  // 004F1E65 push esi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F1E66 movss [esp+0x44], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F1E6C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004F1E72 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004F1E78 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9224F4u), 0x004F1E84);  // 004F1E7E call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 004F1E84 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 004F1E87 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 004F1E8B mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x004F1E94);  // 004F1E8F call 0x0011D640
    Push(c, 0x800010u);  // 004F1E94 push 0x800010
    c.ecx = c.esp + 0x18u;  // 004F1E99 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F1EA2);  // 004F1E9D call 0x0011EB50
    Push(c, 0x0u);  // 004F1EA2 push 0x00
    Push(c, 0x0u);  // 004F1EA4 push 0x00
    Push(c, 0x0u);  // 004F1EA6 push 0x00
    c.edx = c.esp + 0x20u;  // 004F1EA8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004F1EAC push edx
    Push(c, c.esi);  // 004F1EAD push esi
    W32(c.esp + 0x4Cu, 0x4u);  // 004F1EAE mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9221DCu), 0x004F1EBC);  // 004F1EB6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004F1EBC add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F1EBF lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebp);  // 004F1EC3 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x004F1ECC);  // 004F1EC7 call 0x0011D640
    Push(c, 0x3F800000u);  // 004F1ECC push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F1ED6);  // 004F1ED1 call 0x0011E4F0
    Push(c, c.esi);  // 004F1ED6 push esi
    CallAt(c, R32(0x922540u), 0x004F1EDD);  // 004F1ED7 call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 004F1EDD mov ecx, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 004F1EE1 add esp, 0x08
    c.edi = Pop(c);  // 004F1EE4 pop edi
    c.esi = Pop(c);  // 004F1EE5 pop esi
    W32(c.fs_base, c.ecx);  // 004F1EE6 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004F1EED pop ebp
    c.esp = c.esp + 0x30u;  // 004F1EEE add esp, 0x30
    return Ret(c);  // 004F1EF1 ret
}

// Bro_kasserine_pass_ev6__SniperKillPlayer (004F1F00): calls Scr_HashName ("kasserine_pass_ev6::SniperKillPlayer"), the script interface's GScr_GetEntVar, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's GScr_IsTouching, the script interface's GScr_PlayLoopSound ("Sniper_fire"), Scr_WaitTill, the script interface's GScr_StopSound, the script interface's Scr_RandomInt (2 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, Scr_Wait, the script interface's GScr_IsTouching, Scr_HashName ("kasserine_pass_ev6::SniperKillPlayer"), the script interface's GScr_SetEntVar; in an SEH frame, its script strings released
void Bro_kasserine_pass_ev6__SniperKillPlayer(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004F1F00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F1F06 push 0xFFFFFFFF
    Push(c, 0x3463E8u);  // 004F1F08 push 0x3463E8
    Push(c, c.eax);  // 004F1F0D push eax
    W32(c.fs_base, c.esp);  // 004F1F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004F1F15 sub esp, 0x3C
    Push(c, c.ebx);  // 004F1F18 push ebx
    Push(c, c.esi);  // 004F1F19 push esi
    Push(c, c.edi);  // 004F1F1A push edi
    c.eax = c.esp + 0xCu;  // 004F1F1B lea eax, [esp+0x0C]
    Push(c, 0x800030u);  // 004F1F1F push 0x800030
    Push(c, c.eax);  // 004F1F24 push eax
    CallAt(c, 0x0011D890, 0x004F1F2A);  // 004F1F25 call 0x0011D890
    c.eax = R32(c.eax);  // 004F1F2A mov eax, [eax]
    c.edi = R32(c.esp + 0x60u);  // 004F1F2C mov edi, [esp+0x60]
    Push(c, c.eax);  // 004F1F30 push eax
    Push(c, 0xE2A210CFu);  // 004F1F31 push 0xE2A210CF
    Push(c, c.edi);  // 004F1F36 push edi
    CallAt(c, R32(0x9221C0u), 0x004F1F3D);  // 004F1F37 call [0x009221C0]
    Push(c, 0x71453A16u);  // 004F1F3D push 0x71453A16
    CallAt(c, R32(0x922364u), 0x004F1F48);  // 004F1F42 call [0x00922364]
    Push(c, 0x3FC00000u);  // 004F1F48 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004F1F52);  // 004F1F4D call 0x0011E4F0
    c.ecx = R32(0x921DD0u);  // 004F1F52 mov ecx, [0x00921DD0]
    Push(c, c.edi);  // 004F1F58 push edi
    Push(c, c.ecx);  // 004F1F59 push ecx
    CallAt(c, R32(0x922530u), 0x004F1F60);  // 004F1F5A call [0x00922530]
    c.esp = c.esp + 0x24u;  // 004F1F60 add esp, 0x24
    if ((c.eax & 0xFF) == 0) goto loc_004F208B;  // 004F1F65 jz 0x004F208B
    c.ebx = 0xED34C1BCu;  // 004F1F6B mov ebx, 0xED34C1BC
loc_004F1F70:
    Push(c, 0x800024u);  // 004F1F70 push 0x800024
    c.ecx = c.esp + 0x10u;  // 004F1F75 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F1F7E);  // 004F1F79 call 0x0011EB50
    c.eax = R32(0x921DD0u);  // 004F1F7E mov eax, [0x00921DD0]
    Push(c, 0x0u);  // 004F1F83 push 0x00
    Push(c, 0x0u);  // 004F1F85 push 0x00
    Push(c, 0xED34C1BCu);  // 004F1F87 push 0xED34C1BC
    c.edx = c.esp + 0x18u;  // 004F1F8C lea edx, [esp+0x18]
    Push(c, c.edx);  // 004F1F90 push edx
    Push(c, c.eax);  // 004F1F91 push eax
    W32(c.esp + 0x64u, 0x0u);  // 004F1F92 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221E4u), 0x004F1FA0);  // 004F1F9A call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 004F1FA0 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004F1FA3 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004F1FA7 mov esi, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 004F1FA9 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F1FB6);  // 004F1FB1 call 0x0011D640
    Push(c, c.ebx);  // 004F1FB6 push ebx
    Push(c, c.ecx);  // 004F1FB7 push ecx
    c.ecx = R32(0x921DD0u);  // 004F1FB8 mov ecx, [0x00921DD0]
    c.eax = c.esp;  // 004F1FBE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004F1FC0 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004F1FC4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F1FCB);  // 004F1FC6 call 0x0011E570
    Push(c, c.esi);  // 004F1FCB push esi
    CallAt(c, R32(0x9221ECu), 0x004F1FD2);  // 004F1FCC call [0x009221EC]
    Push(c, 0xAu);  // 004F1FD2 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x004F1FDA);  // 004F1FD4 call [0x0092222C]
    c.eax = c.eax + 0xFFFFFFFBu;  // 004F1FDA add eax, 0xFFFFFFFB
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004F1FDD cvtsi2ss xmm0, eax
    Push(c, 0xAu);  // 004F1FE1 push 0x0A
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004F1FE3 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92222Cu), 0x004F1FEF);  // 004F1FE9 call [0x0092222C]
    c.edx = R32(0x921DD0u);  // 004F1FEF mov edx, [0x00921DD0]
    c.eax = c.eax - 0x5u;  // 004F1FF5 sub eax, 0x05
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004F1FF8 cvtsi2ss xmm0, eax
    Push(c, c.edx);  // 004F1FFC push edx
    c.eax = c.esp + 0x54u;  // 004F1FFD lea eax, [esp+0x54]
    Push(c, c.eax);  // 004F2001 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F2002 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922B20u), 0x004F200E);  // 004F2008 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F200E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004F2010 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F2013 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 004F2016 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 004F201A movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 004F2020 addss xmm0, [esp+0x40]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004F2026 movss [esp+0x4C], xmm0
    c.ecx = c.esp + 0x4Cu;  // 004F202C lea ecx, [esp+0x4C]
    W32(c.esp + 0x38u, c.edx);  // 004F2030 mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 004F2034 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 004F203A addss xmm0, [esp+0x44]
    c.edx = R32(0x921DD0u);  // 004F2040 mov edx, [0x00921DD0]
    Push(c, c.ecx);  // 004F2046 push ecx
    W32(c.esp + 0x40u, c.eax);  // 004F2047 mov [esp+0x40], eax
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004F204B movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 004F2051 movss xmm0, dword ptr [esp+0x40]
    Push(c, 0x43960000u);  // 004F2057 push 0x43960000
    Push(c, c.edx);  // 004F205C push edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004F205D movss [esp+0x60], xmm0
    CallAt(c, R32(0x922558u), 0x004F2069);  // 004F2063 call [0x00922558]
    Push(c, 0x40000000u);  // 004F2069 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004F2073);  // 004F206E call 0x0011E4F0
    c.eax = R32(0x921DD0u);  // 004F2073 mov eax, [0x00921DD0]
    Push(c, c.edi);  // 004F2078 push edi
    Push(c, c.eax);  // 004F2079 push eax
    CallAt(c, R32(0x922530u), 0x004F2080);  // 004F207A call [0x00922530]
    c.esp = c.esp + 0x34u;  // 004F2080 add esp, 0x34
    if ((c.eax & 0xFF) != 0) goto loc_004F1F70;  // 004F2085 jnz 0x004F1F70
loc_004F208B:
    c.ecx = c.esp + 0x14u;  // 004F208B lea ecx, [esp+0x14]
    Push(c, 0x800030u);  // 004F208F push 0x800030
    Push(c, c.ecx);  // 004F2094 push ecx
    CallAt(c, 0x0011D890, 0x004F209A);  // 004F2095 call 0x0011D890
    c.eax = R32(c.eax);  // 004F209A mov eax, [eax]
    Push(c, c.eax);  // 004F209C push eax
    Push(c, 0xE2A210CFu);  // 004F209D push 0xE2A210CF
    Push(c, c.edi);  // 004F20A2 push edi
    CallAt(c, R32(0x9221BCu), 0x004F20A9);  // 004F20A3 call [0x009221BC]
    c.ecx = R32(c.esp + 0x5Cu);  // 004F20A9 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x14u;  // 004F20AD add esp, 0x14
    c.edi = Pop(c);  // 004F20B0 pop edi
    c.esi = Pop(c);  // 004F20B1 pop esi
    W32(c.fs_base, c.ecx);  // 004F20B2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F20B9 pop ebx
    c.esp = c.esp + 0x48u;  // 004F20BA add esp, 0x48
    return Ret(c);  // 004F20BD ret
}

// BroLvl_kasspass_LocationalTraceSurface_Distance_fire_trail_rocket_p38 (004F37C9): calls the script interface's GScr_LocationalTraceSurface, the script interface's Scr_Distance, the script interface's GScr_Unlink, the script interface's GScr_PlaySound ("fire_trail_rocket_p38"), the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x90 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_LocationalTraceSurface_Distance_fire_trail_rocket_p38(X86Context& c) {
    c.esp = c.esp;  // 004F37C9 lea esp, [esp]
loc_004F37D0:
    if (R32(c.esp + 0x60u) == c.edi) {  // 004F37D4 jnz 0x004F385A
        LoadSS(c, 3, R32(0x83EB98u));  // 004F37DA movss xmm3, dword ptr [0x0083EB98]
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004F37E2 movss xmm1, dword ptr [esp+0x1C]
        LoadSS(c, 2, R32(c.esp + 0x18u));  // 004F37E8 movss xmm2, dword ptr [esp+0x18]
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 004F37EE movss xmm0, dword ptr [esp+0x14]
        Push(c, c.esi);  // 004F37F4 push esi
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 004F37F5 mulss xmm1, xmm3
        Push(c, 0x0u);  // 004F37F9 push 0x00
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 004F37FB mulss xmm2, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 004F37FF mulss xmm0, xmm3
        LoadSS(c, 3, R32(c.esp + 0x64u));  // 004F3803 movss xmm3, dword ptr [esp+0x64]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x5Cu));  // 004F3809 addss xmm0, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 004F380F lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004F3813 push ecx
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 004F3814 addss xmm3, xmm1
        LoadSS(c, 1, R32(c.esp + 0x64u));  // 004F3818 movss xmm1, dword ptr [esp+0x64]
        c.edx = c.esp + 0x38u;  // 004F381E lea edx, [esp+0x38]
        Push(c, c.edx);  // 004F3822 push edx
        c.eax = c.esp + 0x60u;  // 004F3823 lea eax, [esp+0x60]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 004F3827 addss xmm1, xmm2
        Push(c, c.eax);  // 004F382B push eax
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004F382C movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 004F3832 movss [esp+0x44], xmm1
        W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 004F3838 movss [esp+0x48], xmm3
        CallAt(c, R32(0x922414u), 0x004F3844);  // 004F383E call [0x00922414]
        c.ecx = R32(c.esp + 0x74u);  // 004F3844 mov ecx, [esp+0x74]
        Push(c, c.ecx);  // 004F3848 push ecx
        CallAt(c, R32(0x922214u), 0x004F384F);  // 004F3849 call [0x00922214]
        c.esp = c.esp + 0x18u;  // 004F384F add esp, 0x18
        if (c.eax != 0) goto loc_004F37D0;  // 004F3854 jnz 0x004F37D0
    }
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 004F385A movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F3860 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004F386B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004F388F;  // 004F386F jp 0x004F388F
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 004F3871 movss xmm1, dword ptr [esp+0x58]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004F387A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004F388F;  // 004F387E jp 0x004F388F
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 004F3880 movss xmm1, dword ptr [esp+0x5C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004F3889 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004F38A7;  // 004F388D jnp 0x004F38A7
loc_004F388F:
    c.edx = R32(c.esp + 0x54u);  // 004F388F mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 004F3893 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 004F3897 mov ecx, [esp+0x5C]
    W32(c.esp + 0x8u, c.edx);  // 004F389B mov [esp+0x08], edx
    W32(c.esp + 0xCu, c.eax);  // 004F389F mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.ecx);  // 004F38A3 mov [esp+0x10], ecx
loc_004F38A7:
    c.edx = c.esp + 0x8u;  // 004F38A7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004F38AB push edx
    c.eax = c.esp + 0x24u;  // 004F38AC lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F38B0 push eax
    CallAt(c, R32(0x922268u), 0x004F38B7);  // 004F38B1 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F38B7 fdiv [esp+0x94]
    Push(c, c.esi);  // 004F38BE push esi
    FstpF(c, c.esp + 0xA0u);  // 004F38BF fstp [esp+0xA0]
    CallAt(c, R32(0x92250Cu), 0x004F38CC);  // 004F38C6 call [0x0092250C]
    c.esp = c.esp + 0xCu;  // 004F38CC add esp, 0x0C
    Push(c, 0x8000E4u);  // 004F38CF push 0x8000E4
    c.ecx = c.esp + 0x88u;  // 004F38D4 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x004F38E0);  // 004F38DB call 0x0011EB50
    Push(c, 0x0u);  // 004F38E0 push 0x00
    Push(c, 0x0u);  // 004F38E2 push 0x00
    Push(c, 0x0u);  // 004F38E4 push 0x00
    c.ecx = c.esp + 0x90u;  // 004F38E6 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 004F38ED push ecx
    Push(c, c.esi);  // 004F38EE push esi
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 004F38EF mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221DCu), 0x004F38FD);  // 004F38F7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004F38FD add esp, 0x14
    c.ecx = c.esp + 0x84u;  // 004F3900 lea ecx, [esp+0x84]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 004F3907 mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x004F3911);  // 004F390C call 0x0011D640
    c.edx = R32(c.esp + 0x90u);  // 004F3911 mov edx, [esp+0x90]
    c.eax = R32(c.esp + 0x94u);  // 004F3918 mov eax, [esp+0x94]
    Push(c, 0x0u);  // 004F391F push 0x00
    Push(c, c.edx);  // 004F3921 push edx
    Push(c, c.eax);  // 004F3922 push eax
    c.ecx = c.esp + 0x14u;  // 004F3923 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F3927 push ecx
    Push(c, c.esi);  // 004F3928 push esi
    CallAt(c, R32(0x922794u), 0x004F392F);  // 004F3929 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 004F392F add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 004F3932 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 004F3937 push eax
    Push(c, c.ecx);  // 004F3938 push ecx
    c.eax = c.esp;  // 004F3939 mov eax, esp
    W32(c.esp + 0x8Cu, c.esp);  // 004F393B mov [esp+0x8C], esp
    W32(c.eax, c.esi);  // 004F3942 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F3949);  // 004F3944 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F3949 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F394E add esp, 0x08
    if (c.eax != 0) {  // 004F3953 jz 0x004F395A
        c.eax = c.eax + 0x4u;  // 004F3955 add eax, 0x04
        goto loc_004F395C;  // 004F3958 jmp 0x004F395C
    }
    c.eax = 0u;  // 004F395A xor eax, eax
loc_004F395C:
    c.edi = R32(c.eax);  // 004F395C mov edi, [eax]
    Push(c, 0x1Cu);  // 004F395E push 0x1C
    CallAt(c, R32(0x922928u), 0x004F3966);  // 004F3960 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F3966 add esp, 0x04
    if (c.eax != 0) {  // 004F396B jz 0x004F39A0
        c.edx = R32(c.esp + 0x98u);  // 004F396D mov edx, [esp+0x98]
        c.ecx = R32(c.esp + 0x9Cu);  // 004F3974 mov ecx, [esp+0x9C]
        W32(c.eax, 0x7FFB24u);  // 004F397B mov dword ptr [eax], 0x7FFB24
        W32(c.eax + 0x4u, 0x4ED870u);  // 004F3981 mov dword ptr [eax+0x04], 0x4ED870
        W32(c.eax + 0x8u, c.edi);  // 004F3988 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004F398B mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edx);  // 004F398E mov [eax+0x10], edx
        c.edx = R32(c.esp + 0xA0u);  // 004F3991 mov edx, [esp+0xA0]
        W32(c.eax + 0x14u, c.ecx);  // 004F3998 mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.edx);  // 004F399B mov [eax+0x18], edx
        goto loc_004F39A2;  // 004F399E jmp 0x004F39A2
    }
    c.eax = 0u;  // 004F39A0 xor eax, eax
loc_004F39A2:
    Push(c, 0x0u);  // 004F39A2 push 0x00
    Push(c, c.eax);  // 004F39A4 push eax
    Push(c, c.edi);  // 004F39A5 push edi
    Push(c, 0x0u);  // 004F39A6 push 0x00
    Push(c, 0x0u);  // 004F39A8 push 0x00
    Push(c, 0x0u);  // 004F39AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F39B2);  // 004F39AC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F39B2 add esp, 0x18
    c.ecx = c.esp + 0x70u;  // 004F39B5 lea ecx, [esp+0x70]
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 004F39B9 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F39C6);  // 004F39C1 call 0x0011D640
    c.ecx = R32(c.esp + 0x74u);  // 004F39C6 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 004F39CA pop edi
    W32(c.fs_base, c.ecx);  // 004F39CB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F39D2 pop esi
    c.esp = c.esp + 0x78u;  // 004F39D3 add esp, 0x78
    return Ret(c);  // 004F39D6 ret
}

// BroLvl_kasserine_pass_Event4SecondMgNest (004F5BE0): calls the script interface's GScr_GetEntArray ("e4_second_mg_nest_germans_0"), ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, ScrCall_ScrPathNode_GetTarget, the script interface's GScr_GetEntArray, BroScr_SpawnerGroupParams_Init, Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS, Scr_WaitTill, Mission_Call13BE00_Level, BroLvl_kasspass_ReleaseStringB970; sets to 1 the bytes +0x100, +0xFC of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManagerCall_4; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event4SecondMgNest(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    Push(c, 0xFFFFFFFFu);  // 004F5BE0 push 0xFFFFFFFF
    Push(c, 0x3466A2u);  // 004F5BE2 push 0x3466A2
    c.eax = R32(c.fs_base);  // 004F5BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F5BED push eax
    W32(c.fs_base, c.esp);  // 004F5BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xF0u;  // 004F5BF5 sub esp, 0xF0
    Push(c, c.ebx);  // 004F5BFB push ebx
    Push(c, 0x800430u);  // 004F5BFC push 0x800430
    c.ecx = c.esp + 0xCu;  // 004F5C01 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F5C0A);  // 004F5C05 call 0x0011EB50
    c.ebx = 0u;  // 004F5C0A xor ebx, ebx
    Push(c, c.ebx);  // 004F5C0C push ebx
    Push(c, c.ebx);  // 004F5C0D push ebx
    Push(c, c.ebx);  // 004F5C0E push ebx
    c.eax = c.esp + 0x14u;  // 004F5C0F lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F5C13 push 0xD786B4C
    Push(c, c.eax);  // 004F5C18 push eax
    W32(c.esp + 0x110u, c.ebx);  // 004F5C19 mov [esp+0x110], ebx
    CallAt(c, R32(0x9221C4u), 0x004F5C26);  // 004F5C20 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F5C26 add esp, 0x14
    Push(c, 0x82DDA8u);  // 004F5C29 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004F5C2E lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, c.eax);  // 004F5C32 mov [esp+0x08], eax
    CallAt(c, 0x0011EB50, 0x004F5C3B);  // 004F5C36 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 004F5C3B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004F5C3F push ecx
    c.ecx = c.esp + 0x8u;  // 004F5C40 lea ecx, [esp+0x08]
    W8(c.esp + 0x100u, uint8_t(0x1u));  // 004F5C44 mov byte ptr [esp+0x100], 0x01
    CallAt(c, 0x00119E50, 0x004F5C51);  // 004F5C4C call 0x00119E50
    Push(c, c.ebx);  // 004F5C51 push ebx
    Push(c, c.ebx);  // 004F5C52 push ebx
    c.edx = c.esp + 0x18u;  // 004F5C53 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004F5C57 push edx
    Push(c, c.eax);  // 004F5C58 push eax
    W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 004F5C59 mov byte ptr [esp+0x10C], 0x02
    CallAt(c, R32(0x9221CCu), 0x004F5C67);  // 004F5C61 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004F5C67 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 004F5C6A cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 004F5C6D cmovz eax, ebx
    c.ecx = c.esp + 0xCu;  // 004F5C70 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4u, c.eax);  // 004F5C74 mov [esp+0x04], eax
    W8(c.esp + 0xFCu, uint8_t(0x1u));  // 004F5C78 mov byte ptr [esp+0xFC], 0x01
    CallAt(c, 0x0011D640, 0x004F5C85);  // 004F5C80 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004F5C85 lea ecx, [esp+0x10]
    W8(c.esp + 0xFCu, uint8_t((c.ebx & 0xFF)));  // 004F5C89 mov byte ptr [esp+0xFC], bl
    CallAt(c, 0x0011D640, 0x004F5C95);  // 004F5C90 call 0x0011D640
    c.eax = c.esp + 0xCu;  // 004F5C95 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004F5C99 push eax
    c.ecx = c.esp + 0x8u;  // 004F5C9A lea ecx, [esp+0x08]
    CallAt(c, 0x00119A80, 0x004F5CA3);  // 004F5C9E call 0x00119A80
    Push(c, c.ebx);  // 004F5CA3 push ebx
    Push(c, c.ebx);  // 004F5CA4 push ebx
    Push(c, c.ebx);  // 004F5CA5 push ebx
    Push(c, 0xD786B4Cu);  // 004F5CA6 push 0xD786B4C
    Push(c, c.eax);  // 004F5CAB push eax
    W8(c.esp + 0x110u, uint8_t(0x3u));  // 004F5CAC mov byte ptr [esp+0x110], 0x03
    CallAt(c, R32(0x9221C4u), 0x004F5CBA);  // 004F5CB4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F5CBA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004F5CBD lea ecx, [esp+0x0C]
    W8(c.esp + 0xFCu, uint8_t((c.ebx & 0xFF)));  // 004F5CC1 mov byte ptr [esp+0xFC], bl
    CallAt(c, 0x0011D640, 0x004F5CCD);  // 004F5CC8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004F5CCD lea ecx, [esp+0x14]
    CallAt(c, 0x0011BAC0, 0x004F5CD6);  // 004F5CD1 call 0x0011BAC0
    c.ecx = R32(0x921DD0u);  // 004F5CD6 mov ecx, [0x00921DD0]
    LoadSS(c, 0, R32(0x83F0DCu));  // 004F5CDC movss xmm0, dword ptr [0x0083F0DC]
    c.edx = c.esp + 0x14u;  // 004F5CE4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F5CE8 push edx
    c.eax = c.esp + 0xCu;  // 004F5CE9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004F5CED push eax
    Push(c, c.ecx);  // 004F5CEE push ecx
    c.eax = c.esp;  // 004F5CEF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F5CF1 mov [esp+0x10], esp
    Push(c, 0x1596A0u);  // 004F5CF5 push 0x1596A0
    W32(c.esp + 0xC4u, c.ecx);  // 004F5CFA mov [esp+0xC4], ecx
    c.ecx = R32(c.esp + 0x114u);  // 004F5D01 mov ecx, [esp+0x114]
    Push(c, c.ebx);  // 004F5D08 push ebx
    W32(c.esp + 0xA8u, c.ebx);  // 004F5D09 mov [esp+0xA8], ebx
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004F5D10 movss [esp+0x9C], xmm0
    W32(c.esp + 0xF8u, 0x96u);  // 004F5D19 mov dword ptr [esp+0xF8], 0x96
    W8(c.esp + 0x110u, uint8_t(0x4u));  // 004F5D24 mov byte ptr [esp+0x110], 0x04
    W32(c.eax, c.ecx);  // 004F5D2C mov [eax], ecx
    Push(c, c.ebx);  // 004F5D2E push ebx
    Push(c, c.ebx);  // 004F5D2F push ebx
    Push(c, c.ebx);  // 004F5D30 push ebx
    CallAt(c, 0x0052CAD0, 0x004F5D36);  // 004F5D31 call 0x0052CAD0
    c.eax = R32(0x921DBCu);  // 004F5D36 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 004F5D3B add esp, 0x20
    if (c.eax != c.ebx) {  // 004F5D40 jz 0x004F5D47
        c.ecx = c.eax + 0x4u;  // 004F5D42 lea ecx, [eax+0x04]
        goto loc_004F5D49;  // 004F5D45 jmp 0x004F5D49
    }
    c.ecx = 0u;  // 004F5D47 xor ecx, ecx
loc_004F5D49:
    c.edx = R32(c.ecx);  // 004F5D49 mov edx, [ecx]
    c.eax = 0xF59758F2u;  // 004F5D4B mov eax, 0xF59758F2
    Push(c, c.eax);  // 004F5D50 push eax
    Push(c, c.ecx);  // 004F5D51 push ecx
    c.eax = c.esp;  // 004F5D52 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F5D54 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F5D58 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F5D5F);  // 004F5D5A call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004F5D5F add esp, 0x04
    c.eax = c.esp + 0xCu;  // 004F5D62 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 004F5D66 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F5D68 mov [esp+0x08], esp
    Push(c, c.eax);  // 004F5D6C push eax
    CallAt(c, 0x0011D5E0, 0x004F5D72);  // 004F5D6D call 0x0011D5E0
    CallAt(c, 0x0013BFC0, 0x004F5D77);  // 004F5D72 call 0x0013BFC0
    c.esp = c.esp + 0x4u;  // 004F5D77 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 004F5D7A lea ecx, [esp+0x14]
    W8(c.esp + 0xFCu, uint8_t((c.ebx & 0xFF)));  // 004F5D7E mov byte ptr [esp+0xFC], bl
    CallAt(c, 0x0052B970, 0x004F5D8A);  // 004F5D85 call 0x0052B970
    c.ecx = c.esp + 0x8u;  // 004F5D8A lea ecx, [esp+0x08]
    W32(c.esp + 0xFCu, 0xFFFFFFFFu);  // 004F5D8E mov dword ptr [esp+0xFC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F5D9E);  // 004F5D99 call 0x0011D640
    c.ecx = R32(c.esp + 0xF4u);  // 004F5D9E mov ecx, [esp+0xF4]
    W32(c.fs_base, c.ecx);  // 004F5DA5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F5DAC pop ebx
    c.esp = c.esp + 0xFCu;  // 004F5DAD add esp, 0xFC
    return Ret(c);  // 004F5DB3 ret
}

// BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_Howitzer_m2a1 (004F6D20): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_UseAnimTree ("Howitzer_m2a1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's Ent_StopScriptedAnim (notify hashes 0xFFFFFFFF, 0x54E3B2B6, 0x9D0BE85E, 0x629D3737); threads of BroLvl_kasserine_pass_HowitzerFire; in an SEH frame, its script strings released
void BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_Howitzer_m2a1(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004F6D20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F6D26 push 0xFFFFFFFF
    Push(c, 0x346770u);  // 004F6D28 push 0x346770
    Push(c, c.eax);  // 004F6D2D push eax
    W32(c.fs_base, c.esp);  // 004F6D2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004F6D35 sub esp, 0x34
    Push(c, c.esi);  // 004F6D38 push esi
    c.esi = R32(c.esp + 0x48u);  // 004F6D39 mov esi, [esp+0x48]
    Push(c, c.edi);  // 004F6D3D push edi
    Push(c, c.esi);  // 004F6D3E push esi
    CallAt(c, 0x0011DB20, 0x004F6D44);  // 004F6D3F call 0x0011DB20
    c.edi = c.eax;  // 004F6D44 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004F6D46 add esp, 0x04
    if (c.edi == 0) {  // 004F6D4B jnz 0x004F6D52
        c.edi = 0x922E94u;  // 004F6D4D mov edi, 0x922E94
    }
    Push(c, 0xB086F30u);  // 004F6D52 push 0xB086F30
    c.ecx = c.edi;  // 004F6D57 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004F6D5E);  // 004F6D59 call 0x0011DB70
    if (c.eax == 0) {  // 004F6D60 jnz 0x004F6D7C
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F6D62 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x4Cu, uint8_t((c.eax & 0xFF)));  // 004F6D67 mov byte ptr [esp+0x4C], al
        c.ecx = R32(c.esp + 0x4Cu);  // 004F6D6B mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 004F6D6F push ecx
        Push(c, 0xB086F30u);  // 004F6D70 push 0xB086F30
        c.ecx = c.edi;  // 004F6D75 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004F6D7C);  // 004F6D77 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 004F6D7C mov byte ptr [eax], 0x01
    c.edi = R32(0x8C8720u);  // 004F6D7F mov edi, [0x008C8720]
    Push(c, 0x7FFAF8u);  // 004F6D85 push 0x7FFAF8
    c.ecx = c.esp + 0x50u;  // 004F6D8A lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x004F6D93);  // 004F6D8E call 0x0011EB50
    c.edx = c.esp + 0x4Cu;  // 004F6D93 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004F6D97 push edx
    Push(c, c.esi);  // 004F6D98 push esi
    W32(c.esp + 0x4Cu, 0x0u);  // 004F6D99 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9225F0u), 0x004F6DA7);  // 004F6DA1 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004F6DA7 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 004F6DAA lea ecx, [esp+0x4C]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 004F6DAE mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F6DBB);  // 004F6DB6 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 004F6DBB lea eax, [esp+0x24]
    Push(c, c.esi);  // 004F6DBF push esi
    Push(c, c.eax);  // 004F6DC0 push eax
    CallAt(c, R32(0x922BA0u), 0x004F6DC7);  // 004F6DC1 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F6DC7 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 004F6DC9 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F6DCD mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 004F6DD0 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 004F6DD4 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 004F6DD7 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 004F6DDB push esi
    Push(c, c.ecx);  // 004F6DDC push ecx
    W32(c.esp + 0x24u, c.eax);  // 004F6DDD mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x004F6DE7);  // 004F6DE1 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F6DE7 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 004F6DE9 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F6DED mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 004F6DF0 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F6DF4 mov edx, [eax+0x08]
    Push(c, c.edi);  // 004F6DF7 push edi
    c.eax = c.esp + 0x20u;  // 004F6DF8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F6DFC push eax
    c.ecx = c.esp + 0x30u;  // 004F6DFD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004F6E01 push ecx
    Push(c, 0x54E3B2B6u);  // 004F6E02 push 0x54E3B2B6
    Push(c, c.esi);  // 004F6E07 push esi
    W32(c.esp + 0x44u, c.edx);  // 004F6E08 mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x004F6E12);  // 004F6E0C call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004F6E12 add esp, 0x24
loc_004F6E15:
    Push(c, c.esi);  // 004F6E15 push esi
    CallAt(c, 0x0011DB20, 0x004F6E1B);  // 004F6E16 call 0x0011DB20
    c.edi = c.eax;  // 004F6E1B mov edi, eax
    c.esp = c.esp + 0x4u;  // 004F6E1D add esp, 0x04
    if (c.edi == 0) {  // 004F6E22 jnz 0x004F6E29
        c.edi = 0x922E94u;  // 004F6E24 mov edi, 0x922E94
    }
    Push(c, 0xB086F30u);  // 004F6E29 push 0xB086F30
    c.ecx = c.edi;  // 004F6E2E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004F6E35);  // 004F6E30 call 0x0011DB70
    if (c.eax == 0) {  // 004F6E37 jnz 0x004F6E54
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004F6E39 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4Cu, uint8_t((c.edx & 0xFF)));  // 004F6E3F mov byte ptr [esp+0x4C], dl
        c.eax = R32(c.esp + 0x4Cu);  // 004F6E43 mov eax, [esp+0x4C]
        Push(c, c.eax);  // 004F6E47 push eax
        Push(c, 0xB086F30u);  // 004F6E48 push 0xB086F30
        c.ecx = c.edi;  // 004F6E4D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004F6E54);  // 004F6E4F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_004F6EB7;  // 004F6E57 jz 0x004F6EB7
    Push(c, 0x9D0BE85Eu);  // 004F6E59 push 0x9D0BE85E
    Push(c, c.esi);  // 004F6E5E push esi
    CallAt(c, R32(0x9221A4u), 0x004F6E65);  // 004F6E5F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F6E65 add esp, 0x08
    c.eax = 0x54E3B2B6u;  // 004F6E68 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004F6E6D push eax
    Push(c, c.ecx);  // 004F6E6E push ecx
    c.eax = c.esp;  // 004F6E6F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F6E71 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004F6E75 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F6E7C);  // 004F6E77 call 0x0011E570
    Push(c, 0xCu);  // 004F6E7C push 0x0C
    CallAt(c, R32(0x922928u), 0x004F6E84);  // 004F6E7E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004F6E84 add esp, 0x0C
    if (c.eax != 0) {  // 004F6E89 jz 0x004F6E9D
        W32(c.eax, 0x7F5BA0u);  // 004F6E8B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EADE0u);  // 004F6E91 mov dword ptr [eax+0x04], 0x4EADE0
        W32(c.eax + 0x8u, c.esi);  // 004F6E98 mov [eax+0x08], esi
        goto loc_004F6E9F;  // 004F6E9B jmp 0x004F6E9F
    }
    c.eax = 0u;  // 004F6E9D xor eax, eax
loc_004F6E9F:
    Push(c, 0x0u);  // 004F6E9F push 0x00
    Push(c, c.eax);  // 004F6EA1 push eax
    Push(c, c.esi);  // 004F6EA2 push esi
    Push(c, 0x0u);  // 004F6EA3 push 0x00
    Push(c, 0x0u);  // 004F6EA5 push 0x00
    Push(c, 0x0u);  // 004F6EA7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F6EAF);  // 004F6EA9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F6EAF add esp, 0x18
    goto loc_004F6E15;  // 004F6EB2 jmp 0x004F6E15
loc_004F6EB7:
    c.eax = R32(0x921DBCu);  // 004F6EB7 mov eax, [0x00921DBC]
    W32(c.eax + 0x9D0u, R32(c.eax + 0x9D0u) - 1u);  // 004F6EBC dec [eax+0x9D0]
    c.eax = R32(0x921DBCu);  // 004F6EC2 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F6EC9 jz 0x004F6ED0
        c.eax = c.eax + 0x4u;  // 004F6ECB add eax, 0x04
        goto loc_004F6ED2;  // 004F6ECE jmp 0x004F6ED2
    }
    c.eax = 0u;  // 004F6ED0 xor eax, eax
loc_004F6ED2:
    c.ecx = R32(c.eax);  // 004F6ED2 mov ecx, [eax]
    Push(c, 0x629D3737u);  // 004F6ED4 push 0x629D3737
    Push(c, c.ecx);  // 004F6ED9 push ecx
    CallAt(c, R32(0x9221A4u), 0x004F6EE0);  // 004F6EDA call [0x009221A4]
    Push(c, c.esi);  // 004F6EE0 push esi
    CallAt(c, R32(0x9224C8u), 0x004F6EE7);  // 004F6EE1 call [0x009224C8]
    c.ecx = R32(c.esp + 0x48u);  // 004F6EE7 mov ecx, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 004F6EEB add esp, 0x0C
    c.edi = Pop(c);  // 004F6EEE pop edi
    W32(c.fs_base, c.ecx);  // 004F6EEF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F6EF6 pop esi
    c.esp = c.esp + 0x40u;  // 004F6EF7 add esp, 0x40
    return Ret(c);  // 004F6EFA ret
}

// BroLvl_kasspass_Start_TurretStutterCall (004FF800): calls Scr_StartThreadFunctor1 (2 times), Scr_WaitTill, Scr_HashName ("get to foxholes complete"), the script interface's Scr_QueueNotify, Scr_HashName ("player in foxhole"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_StartThread_ent_f_f_PROLOGUE, Scr_StartThreadFunctor1 (notify hash 0x40A00000); threads of BroScr_TurretStutterCall
void BroLvl_kasspass_Start_TurretStutterCall(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 004FF800 mov eax, [0x00921DBC]
    c.esp = c.esp - 0x8u;  // 004FF805 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004FF80A push esi
    if (ua != 0) {  // 004FF80B jz 0x004FF812
        c.ecx = c.eax + 0x4u;  // 004FF80D lea ecx, [eax+0x04]
        goto loc_004FF814;  // 004FF810 jmp 0x004FF814
    }
    c.ecx = 0u;  // 004FF812 xor ecx, ecx
loc_004FF814:
    Push(c, c.ecx);  // 004FF814 push ecx
    c.ecx = R32(c.ecx);  // 004FF815 mov ecx, [ecx]
    c.eax = c.esp;  // 004FF817 mov eax, esp
    Push(c, 0x4F0210u);  // 004FF819 push 0x4F0210
    Push(c, 0x0u);  // 004FF81E push 0x00
    Push(c, 0x0u);  // 004FF820 push 0x00
    Push(c, 0x0u);  // 004FF822 push 0x00
    Push(c, 0x0u);  // 004FF824 push 0x00
    W32(c.eax, c.ecx);  // 004FF826 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004FF82D);  // 004FF828 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 004FF82D mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 004FF832 add esp, 0x18
    if (c.eax != 0) {  // 004FF837 jz 0x004FF83E
        c.ecx = c.eax + 0x4u;  // 004FF839 lea ecx, [eax+0x04]
        goto loc_004FF840;  // 004FF83C jmp 0x004FF840
    }
    c.ecx = 0u;  // 004FF83E xor ecx, ecx
loc_004FF840:
    c.edx = R32(c.ecx);  // 004FF840 mov edx, [ecx]
    Push(c, c.ecx);  // 004FF842 push ecx
    c.eax = c.esp;  // 004FF843 mov eax, esp
    Push(c, 0x4F0270u);  // 004FF845 push 0x4F0270
    Push(c, 0x0u);  // 004FF84A push 0x00
    Push(c, 0x0u);  // 004FF84C push 0x00
    Push(c, 0x0u);  // 004FF84E push 0x00
    Push(c, 0x0u);  // 004FF850 push 0x00
    W32(c.eax, c.edx);  // 004FF852 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004FF859);  // 004FF854 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 004FF859 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 004FF85E add esp, 0x18
    if (c.eax != 0) {  // 004FF863 jz 0x004FF86A
        c.ecx = c.eax + 0x4u;  // 004FF865 lea ecx, [eax+0x04]
        goto loc_004FF86C;  // 004FF868 jmp 0x004FF86C
    }
    c.ecx = 0u;  // 004FF86A xor ecx, ecx
loc_004FF86C:
    c.eax = 0x16F32A11u;  // 004FF86C mov eax, 0x16F32A11
    Push(c, c.eax);  // 004FF871 push eax
    Push(c, c.ecx);  // 004FF872 push ecx
    c.ecx = R32(c.ecx);  // 004FF873 mov ecx, [ecx]
    c.eax = c.esp;  // 004FF875 mov eax, esp
    W32(c.eax, c.ecx);  // 004FF877 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004FF87E);  // 004FF879 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004FF87E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004FF883 add esp, 0x08
    if (c.eax != 0) {  // 004FF888 jz 0x004FF88F
        c.esi = c.eax + 0x4u;  // 004FF88A lea esi, [eax+0x04]
        goto loc_004FF891;  // 004FF88D jmp 0x004FF891
    }
    c.esi = 0u;  // 004FF88F xor esi, esi
loc_004FF891:
    c.edx = c.esp + 0x8u;  // 004FF891 lea edx, [esp+0x08]
    Push(c, 0x7FF85Cu);  // 004FF895 push 0x7FF85C
    Push(c, c.edx);  // 004FF89A push edx
    CallAt(c, 0x0011D890, 0x004FF8A0);  // 004FF89B call 0x0011D890
    c.eax = R32(c.eax);  // 004FF8A0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004FF8A2 mov ecx, [esi]
    Push(c, c.eax);  // 004FF8A4 push eax
    Push(c, c.ecx);  // 004FF8A5 push ecx
    CallAt(c, R32(0x9221A4u), 0x004FF8AC);  // 004FF8A6 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 004FF8AC mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 004FF8B1 add esp, 0x10
    if (c.eax != 0) {  // 004FF8B6 jz 0x004FF8BD
        c.esi = c.eax + 0x4u;  // 004FF8B8 lea esi, [eax+0x04]
        goto loc_004FF8BF;  // 004FF8BB jmp 0x004FF8BF
    }
    c.esi = 0u;  // 004FF8BD xor esi, esi
loc_004FF8BF:
    c.eax = c.esp + 0x8u;  // 004FF8BF lea eax, [esp+0x08]
    Push(c, 0x8003B0u);  // 004FF8C3 push 0x8003B0
    Push(c, c.eax);  // 004FF8C8 push eax
    CallAt(c, 0x0011D890, 0x004FF8CE);  // 004FF8C9 call 0x0011D890
    c.eax = R32(c.eax);  // 004FF8CE mov eax, [eax]
    c.ecx = R32(c.esi);  // 004FF8D0 mov ecx, [esi]
    Push(c, c.eax);  // 004FF8D2 push eax
    Push(c, c.ecx);  // 004FF8D3 push ecx
    CallAt(c, R32(0x9221A4u), 0x004FF8DA);  // 004FF8D4 call [0x009221A4]
    Push(c, 0x40A00000u);  // 004FF8DA push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004FF8E4);  // 004FF8DF call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EAF4u));  // 004FF8E4 movss xmm0, dword ptr [0x0083EAF4]
    c.esp = c.esp + 0x14u;  // 004FF8EC add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004FF8EF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 004FF8F3 push ecx
    c.edx = c.esp + 0xCu;  // 004FF8F4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004FF8F8 push edx
    Push(c, c.ecx);  // 004FF8F9 push ecx
    c.ecx = R32(0x921DBCu);  // 004FF8FA mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9B4u);  // 004FF900 mov edx, [ecx+0x9B4]
    c.eax = c.esp;  // 004FF906 mov eax, esp
    Push(c, 0x13F550u);  // 004FF908 push 0x13F550
    Push(c, 0x0u);  // 004FF90D push 0x00
    Push(c, 0x0u);  // 004FF90F push 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004FF911 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 004FF917 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x0u);  // 004FF91F push 0x00
    Push(c, 0x0u);  // 004FF921 push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004FF923 movss [esp+0x28], xmm0
    W32(c.eax, c.edx);  // 004FF929 mov [eax], edx
    CallAt(c, 0x0045A8C0, 0x004FF930);  // 004FF92B call 0x0045A8C0
    c.eax = R32(0x921DBCu);  // 004FF930 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 004FF935 add esp, 0x20
    if (c.eax != 0) {  // 004FF93A jz 0x004FF941
        c.eax = c.eax + 0x4u;  // 004FF93C add eax, 0x04
        goto loc_004FF943;  // 004FF93F jmp 0x004FF943
    }
    c.eax = 0u;  // 004FF941 xor eax, eax
loc_004FF943:
    c.eax = R32(c.eax);  // 004FF943 mov eax, [eax]
    Push(c, c.ecx);  // 004FF945 push ecx
    c.ecx = c.esp;  // 004FF946 mov ecx, esp
    Push(c, 0x4F5380u);  // 004FF948 push 0x4F5380
    Push(c, 0x0u);  // 004FF94D push 0x00
    Push(c, 0x0u);  // 004FF94F push 0x00
    Push(c, 0x0u);  // 004FF951 push 0x00
    Push(c, 0x0u);  // 004FF953 push 0x00
    W32(c.ecx, c.eax);  // 004FF955 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x004FF95C);  // 004FF957 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FF95C add esp, 0x18
    c.esi = Pop(c);  // 004FF95F pop esi
    c.esp = c.esp + 0x8u;  // 004FF960 add esp, 0x08
    return Ret(c);  // 004FF963 ret
}

// BroLvl_kasserine_pass_StopPacifism (005032F0): calls the script interface's GScr_GetAI ("allies"), DynArray_Resize, Scr_HashName ("stop_pacifism"), the script interface's Scr_QueueNotify, Scr_Wait, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrSentient_SetInt_30, Scr_Free (notify hash 0xFFFFFFFF); sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_StopPacifism(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005032F0 push 0xFFFFFFFF
    Push(c, 0x3473CCu);  // 005032F2 push 0x3473CC
    c.eax = R32(c.fs_base);  // 005032F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005032FD push eax
    W32(c.fs_base, c.esp);  // 005032FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00503305 sub esp, 0x10
    Push(c, c.edi);  // 00503308 push edi
    c.edi = 0u;  // 00503309 xor edi, edi
    W32(c.esp + 0x8u, c.edi);  // 0050330B mov [esp+0x08], edi
    W32(c.esp + 0xCu, c.edi);  // 0050330F mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 00503313 mov [esp+0x10], edi
    Push(c, 0x832084u);  // 00503317 push 0x832084
    c.ecx = c.esp + 0x8u;  // 0050331C lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.edi);  // 00503320 mov [esp+0x20], edi
    CallAt(c, 0x0011EB50, 0x00503329);  // 00503324 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00503329 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0050332D push eax
    c.ecx = c.esp + 0xCu;  // 0050332E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00503332 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00503333 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9223D0u), 0x0050333E);  // 00503338 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0050333E add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00503341 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00503345 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0050334F);  // 0050334A call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0050334F mov ecx, [esp+0x10]
    c.eax = 0u;  // 00503353 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00503357 setnle al
    if (c.eax == c.edi) goto loc_00503440;  // 0050335C jz 0x00503440
    Push(c, c.ebx);  // 00503362 push ebx
    Push(c, c.ebp);  // 00503363 push ebp
    Push(c, c.esi);  // 00503364 push esi
    c.esi = 0x1u;  // 00503365 mov esi, 0x01
    c.ebx = c.ebx;  // 0050336A lea ebx, [ebx]
loc_00503370:
    c.ebx = c.esi - 0x1u;  // 00503370 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00503375 jnb 0x00503380
        c.edx = R32(c.esp + 0x14u);  // 00503377 mov edx, [esp+0x14]
        c.ebp = c.edi + c.edx * 1;  // 0050337B lea ebp, [edi+edx*1]
        goto loc_00503395;  // 0050337E jmp 0x00503395
    }
    c.eax = c.esi + 0x3u;  // 00503380 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00503383 push eax
    Push(c, c.esi);  // 00503384 push esi
    c.ecx = c.esp + 0x1Cu;  // 00503385 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0050338E);  // 00503389 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0050338E mov ecx, [esp+0x14]
    c.ebp = c.edi + c.ecx * 1;  // 00503392 lea ebp, [edi+ecx*1]
loc_00503395:
    c.edx = c.esp + 0x10u;  // 00503395 lea edx, [esp+0x10]
    Push(c, 0x800EB4u);  // 00503399 push 0x800EB4
    Push(c, c.edx);  // 0050339E push edx
    CallAt(c, 0x0011D890, 0x005033A4);  // 0050339F call 0x0011D890
    c.eax = R32(c.eax);  // 005033A4 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 005033A6 mov ecx, [ebp]
    Push(c, c.eax);  // 005033A9 push eax
    Push(c, c.ecx);  // 005033AA push ecx
    CallAt(c, R32(0x9221A4u), 0x005033B1);  // 005033AB call [0x009221A4]
    Push(c, 0x0u);  // 005033B1 push 0x00
    CallAt(c, 0x0011E4F0, 0x005033B8);  // 005033B3 call 0x0011E4F0
    c.eax = R32(c.esp + 0x30u);  // 005033B8 mov eax, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 005033BC add esp, 0x14
    if (c.ebx < c.eax) {  // 005033C1 jnb 0x005033CB
        c.eax = R32(c.esp + 0x14u);  // 005033C3 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005033C7 add eax, edi
        goto loc_005033E0;  // 005033C9 jmp 0x005033E0
    }
    c.ecx = c.esi + 0x3u;  // 005033CB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005033CE push ecx
    Push(c, c.esi);  // 005033CF push esi
    c.ecx = c.esp + 0x1Cu;  // 005033D0 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005033D9);  // 005033D4 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005033D9 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005033DD lea eax, [edi+edx*1]
loc_005033E0:
    c.eax = R32(c.eax);  // 005033E0 mov eax, [eax]
    Push(c, 0x0u);  // 005033E2 push 0x00
    Push(c, c.eax);  // 005033E4 push eax
    CallAt(c, R32(0x922D14u), 0x005033EB);  // 005033E5 call [0x00922D14]
    c.eax = R32(c.esp + 0x24u);  // 005033EB mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005033EF add esp, 0x08
    if (c.ebx < c.eax) {  // 005033F4 jnb 0x005033FF
        c.ecx = R32(c.esp + 0x14u);  // 005033F6 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 005033FA lea eax, [edi+ecx*1]
        goto loc_00503413;  // 005033FD jmp 0x00503413
    }
    c.edx = c.esi + 0x3u;  // 005033FF lea edx, [esi+0x03]
    Push(c, c.edx);  // 00503402 push edx
    Push(c, c.esi);  // 00503403 push esi
    c.ecx = c.esp + 0x1Cu;  // 00503404 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0050340D);  // 00503408 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0050340D mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00503411 add eax, edi
loc_00503413:
    c.ecx = R32(c.eax);  // 00503413 mov ecx, [eax]
    Push(c, 0x0u);  // 00503415 push 0x00
    Push(c, c.ecx);  // 00503417 push ecx
    CallAt(c, R32(0x922E0Cu), 0x0050341E);  // 00503418 call [0x00922E0C]
    c.ecx = R32(c.esp + 0x24u);  // 0050341E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00503422 add esp, 0x08
    c.esi = c.esi + 1u;  // 00503425 inc esi
    c.eax = 0u;  // 00503426 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00503428 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0050342B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00503430 setl al
    if (c.eax != 0) goto loc_00503370;  // 00503435 jnz 0x00503370
    c.esi = Pop(c);  // 0050343B pop esi
    c.ebp = Pop(c);  // 0050343C pop ebp
    c.edi = 0u;  // 0050343D xor edi, edi
    c.ebx = Pop(c);  // 0050343F pop ebx
loc_00503440:
    c.eax = R32(c.esp + 0x8u);  // 00503440 mov eax, [esp+0x08]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00503446 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.edi = Pop(c);  // 0050344E pop edi
    if (ua != ub) {  // 0050344F jz 0x0050345A
        Push(c, c.eax);  // 00503451 push eax
        CallAt(c, 0x002F5E10, 0x00503457);  // 00503452 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00503457 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0050345A mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0050345E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00503465 add esp, 0x1C
    return Ret(c);  // 00503468 ret
}

// BroLvl_kasserine_pass_SniperJeep (00503600): calls the script interface's ScrEnt_GetAngles ("willyjeep", "sniper_jeep", "v_willysjeep_desert"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_SpawnVehicle, Scr_Wait, the script interface's GScr_LinkTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Vehicle_MakeUsable, the script interface's ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, the script interface's ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, the script interface's GScr_Delete; sets to 1 the bytes +0x68, +0x64 of an object it holds (the level object for a notify); threads of BroScr_WillyJeepSetup; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_SniperJeep(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00503600 push 0xFFFFFFFF
    Push(c, 0x3473EEu);  // 00503602 push 0x3473EE
    c.eax = R32(c.fs_base);  // 00503607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050360D push eax
    W32(c.fs_base, c.esp);  // 0050360E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 00503615 sub esp, 0x54
    Push(c, c.esi);  // 00503618 push esi
    Push(c, c.edi);  // 00503619 push edi
    Push(c, 0x7F4948u);  // 0050361A push 0x7F4948
    c.ecx = c.esp + 0x14u;  // 0050361F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00503628);  // 00503623 call 0x0011EB50
    Push(c, 0x8009B0u);  // 00503628 push 0x8009B0
    c.ecx = c.esp + 0x10u;  // 0050362D lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, 0x0u);  // 00503631 mov dword ptr [esp+0x68], 0x00
    CallAt(c, 0x0011EB50, 0x0050363E);  // 00503639 call 0x0011EB50
    Push(c, 0x80099Cu);  // 0050363E push 0x80099C
    c.ecx = c.esp + 0xCu;  // 00503643 lea ecx, [esp+0x0C]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00503647 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011EB50, 0x00503651);  // 0050364C call 0x0011EB50
    c.edi = R32(c.esp + 0x6Cu);  // 00503651 mov edi, [esp+0x6C]
    c.eax = c.esp + 0x38u;  // 00503655 lea eax, [esp+0x38]
    Push(c, c.edi);  // 00503659 push edi
    Push(c, c.eax);  // 0050365A push eax
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0050365B mov byte ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x922BA0u), 0x00503666);  // 00503660 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00503666 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00503668 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050366C mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0050366F mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00503673 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 00503676 lea ecx, [esp+0x4C]
    Push(c, c.edi);  // 0050367A push edi
    Push(c, c.ecx);  // 0050367B push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 0050367C mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x00503686);  // 00503680 call [0x00922B20]
    c.edx = R32(c.eax);  // 00503686 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00503688 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050368C mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0050368F mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00503693 mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 00503696 mov eax, [0x00921DBC]
    W32(c.esp + 0x38u, c.edx);  // 0050369B mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x844u);  // 0050369F mov eax, [eax+0x844]
    Push(c, c.eax);  // 005036A5 push eax
    c.ecx = c.esp + 0x28u;  // 005036A6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005036AA push ecx
    c.edx = c.esp + 0x38u;  // 005036AB lea edx, [esp+0x38]
    Push(c, c.edx);  // 005036AF push edx
    c.eax = c.esp + 0x2Cu;  // 005036B0 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005036B4 push eax
    c.ecx = c.esp + 0x2Cu;  // 005036B5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005036B9 push ecx
    c.edx = c.esp + 0x2Cu;  // 005036BA lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005036BE push edx
    CallAt(c, R32(0x9222FCu), 0x005036C5);  // 005036BF call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 005036C5 add esp, 0x28
    c.ecx = c.esp + 0x8u;  // 005036C8 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005036CC mov esi, eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005036CE mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x005036D8);  // 005036D3 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005036D8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 005036DC mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x005036E6);  // 005036E1 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005036E6 lea ecx, [esp+0x10]
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 005036EA mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005036F7);  // 005036F2 call 0x0011D640
    Push(c, 0x0u);  // 005036F7 push 0x00
    CallAt(c, 0x0011E4F0, 0x005036FE);  // 005036F9 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 005036FE mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x998u);  // 00503703 mov ecx, [eax+0x998]
    Push(c, c.esi);  // 00503709 push esi
    Push(c, c.ecx);  // 0050370A push ecx
    CallAt(c, R32(0x9224FCu), 0x00503711);  // 0050370B call [0x009224FC]
    Push(c, 0xCu);  // 00503711 push 0x0C
    CallAt(c, R32(0x922928u), 0x00503719);  // 00503713 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00503719 add esp, 0x10
    if (c.eax != 0) {  // 0050371E jz 0x00503732
        W32(c.eax, 0x7F5BA0u);  // 00503720 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x145D60u);  // 00503726 mov dword ptr [eax+0x04], 0x145D60
        W32(c.eax + 0x8u, c.esi);  // 0050372D mov [eax+0x08], esi
        goto loc_00503734;  // 00503730 jmp 0x00503734
    }
    c.eax = 0u;  // 00503732 xor eax, eax
loc_00503734:
    Push(c, 0x0u);  // 00503734 push 0x00
    Push(c, c.eax);  // 00503736 push eax
    Push(c, c.esi);  // 00503737 push esi
    Push(c, 0x0u);  // 00503738 push 0x00
    Push(c, 0x0u);  // 0050373A push 0x00
    Push(c, 0x0u);  // 0050373C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00503744);  // 0050373E call [0x0092216C]
    Push(c, 0x0u);  // 00503744 push 0x00
    CallAt(c, 0x0011E4F0, 0x0050374B);  // 00503746 call 0x0011E4F0
    Push(c, c.esi);  // 0050374B push esi
    CallAt(c, R32(0x9228B4u), 0x00503752);  // 0050374C call [0x009228B4]
    c.edx = R32(0x921DBCu);  // 00503752 mov edx, [0x00921DBC]
    c.eax = c.esp + 0x64u;  // 00503758 lea eax, [esp+0x64]
    Push(c, c.esi);  // 0050375C push esi
    Push(c, c.eax);  // 0050375D push eax
    W32(c.edx + 0x884u, c.esi);  // 0050375E mov [edx+0x884], esi
    CallAt(c, R32(0x922B20u), 0x0050376A);  // 00503764 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050376A mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0050376C mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00503770 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x48u;  // 00503773 lea ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 00503777 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0050377B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0050377E push ecx
    Push(c, 0x193C8314u);  // 0050377F push 0x193C8314
    W32(c.esp + 0x58u, c.eax);  // 00503784 mov [esp+0x58], eax
    CallAt(c, R32(0x922334u), 0x0050378E);  // 00503788 call [0x00922334]
    c.edx = c.esp + 0x80u;  // 0050378E lea edx, [esp+0x80]
    Push(c, c.esi);  // 00503795 push esi
    Push(c, c.edx);  // 00503796 push edx
    CallAt(c, R32(0x922BA0u), 0x0050379D);  // 00503797 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0050379D mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0050379F mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 005037A3 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x64u;  // 005037A6 lea ecx, [esp+0x64]
    W32(c.esp + 0x68u, c.edx);  // 005037AA mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 005037AE mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005037B1 push ecx
    Push(c, 0x4FBAE89u);  // 005037B2 push 0x4FBAE89
    W32(c.esp + 0x74u, c.eax);  // 005037B7 mov [esp+0x74], eax
    CallAt(c, R32(0x922334u), 0x005037C1);  // 005037BB call [0x00922334]
    c.esp = c.esp + 0x40u;  // 005037C1 add esp, 0x40
    Push(c, c.edi);  // 005037C4 push edi
    CallAt(c, R32(0x922540u), 0x005037CB);  // 005037C5 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 005037CB mov ecx, [esp+0x60]
    c.esp = c.esp + 0x4u;  // 005037CF add esp, 0x04
    c.edi = Pop(c);  // 005037D2 pop edi
    c.esi = Pop(c);  // 005037D3 pop esi
    W32(c.fs_base, c.ecx);  // 005037D4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x60u;  // 005037DB add esp, 0x60
    return Ret(c);  // 005037DE ret
}

// BroLvl_kasspass_DynArray_Resize_Vehicle_SetSpeed (00503E50): calls DynArray_Resize, the script interface's GScr_Vehicle_SetSpeed, DynArray_Resize, the script interface's GScr_DisconnectPaths, Scr_Wait (2 times), DynArray_Resize, the script interface's GScr_Vehicle_SetSpeedMode2, DynArray_Resize, the script interface's GScr_ConnectPaths, Scr_Wait
void BroLvl_kasspass_DynArray_Resize_Vehicle_SetSpeed(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 00503E50 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x920u);  // 00503E55 mov ecx, [eax+0x920]
    if (int32_t(c.ecx) <= 0) goto loc_00503FDC;  // 00503E5D jle 0x00503FDC
    c.ecx = R32(c.eax + 0x968u);  // 00503E63 mov ecx, [eax+0x968]
    ua = c.ecx;
    Push(c, c.ebx);  // 00503E6B push ebx
    Push(c, c.ebp);  // 00503E6C push ebp
    Push(c, c.esi);  // 00503E6D push esi
    Push(c, c.edi);  // 00503E6E push edi
    if (int32_t(ua) <= 0) goto loc_00503F0A;  // 00503E6F jle 0x00503F0A
    c.ebx = 0u;  // 00503E75 xor ebx, ebx
    c.esi = 0x1u;  // 00503E77 mov esi, 0x01
    c.esp = c.esp;  // 00503E7C lea esp, [esp]
loc_00503E80:
    c.edi = c.eax + 0x960u;  // 00503E80 lea edi, [eax+0x960]
    c.eax = R32(c.edi + 0x8u);  // 00503E86 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00503E89 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00503E8E jb 0x00503E9C
        c.eax = c.esi + 0x3u;  // 00503E90 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00503E93 push eax
        Push(c, c.esi);  // 00503E94 push esi
        c.ecx = c.edi;  // 00503E95 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00503E9C);  // 00503E97 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00503E9C mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00503E9E mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00503EA1 add eax, ebx
    Push(c, 0x40A00000u);  // 00503EA3 push 0x40A00000
    Push(c, 0x0u);  // 00503EA8 push 0x00
    Push(c, c.ecx);  // 00503EAA push ecx
    CallAt(c, R32(0x922890u), 0x00503EB1);  // 00503EAB call [0x00922890]
    c.edi = R32(0x921DBCu);  // 00503EB1 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00503EB7 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00503EBD add edi, 0x960
    c.esp = c.esp + 0xCu;  // 00503EC3 add esp, 0x0C
    if (c.ebp >= c.eax) {  // 00503EC8 jb 0x00503ED6
        c.edx = c.esi + 0x3u;  // 00503ECA lea edx, [esi+0x03]
        Push(c, c.edx);  // 00503ECD push edx
        Push(c, c.esi);  // 00503ECE push esi
        c.ecx = c.edi;  // 00503ECF mov ecx, edi
        CallAt(c, 0x00015A90, 0x00503ED6);  // 00503ED1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00503ED6 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00503ED8 add eax, ebx
    c.eax = R32(c.eax);  // 00503EDA mov eax, [eax]
    Push(c, c.eax);  // 00503EDC push eax
    CallAt(c, R32(0x922570u), 0x00503EE3);  // 00503EDD call [0x00922570]
    Push(c, 0x3E4CCCCDu);  // 00503EE3 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00503EED);  // 00503EE8 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00503EED mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x968u);  // 00503EF2 mov edx, [eax+0x968]
    c.esp = c.esp + 0x8u;  // 00503EF8 add esp, 0x08
    c.esi = c.esi + 1u;  // 00503EFB inc esi
    c.ecx = c.esi - 0x1u;  // 00503EFC lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00503EFF add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00503E80;  // 00503F04 jl 0x00503E80
loc_00503F0A:
    c.ecx = R32(c.eax + 0x920u);  // 00503F0A mov ecx, [eax+0x920]
    if (int32_t(c.ecx) <= 0) goto loc_00503F30;  // 00503F12 jle 0x00503F30
loc_00503F14:
    Push(c, 0x3F000000u);  // 00503F14 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00503F1E);  // 00503F19 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00503F1E mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x920u);  // 00503F23 mov ecx, [eax+0x920]
    c.esp = c.esp + 0x4u;  // 00503F29 add esp, 0x04
    if (int32_t(c.ecx) > 0) goto loc_00503F14;  // 00503F2E jnle 0x00503F14
loc_00503F30:
    c.ecx = R32(c.eax + 0x968u);  // 00503F30 mov ecx, [eax+0x968]
    if (int32_t(c.ecx) <= 0) goto loc_00503FD8;  // 00503F38 jle 0x00503FD8
    c.ebx = 0u;  // 00503F3E xor ebx, ebx
    c.esi = 0x1u;  // 00503F40 mov esi, 0x01
    goto loc_00503F50;  // 00503F45 jmp 0x00503F50
loc_00503F50:
    c.edi = c.eax + 0x960u;  // 00503F50 lea edi, [eax+0x960]
    c.eax = R32(c.edi + 0x8u);  // 00503F56 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00503F59 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00503F5E jb 0x00503F6C
        c.edx = c.esi + 0x3u;  // 00503F60 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00503F63 push edx
        Push(c, c.esi);  // 00503F64 push esi
        c.ecx = c.edi;  // 00503F65 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00503F6C);  // 00503F67 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00503F6C mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00503F6E add eax, ebx
    c.eax = R32(c.eax);  // 00503F70 mov eax, [eax]
    Push(c, 0x40A00000u);  // 00503F72 push 0x40A00000
    Push(c, c.eax);  // 00503F77 push eax
    CallAt(c, R32(0x922894u), 0x00503F7E);  // 00503F78 call [0x00922894]
    c.edi = R32(0x921DBCu);  // 00503F7E mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00503F84 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00503F8A add edi, 0x960
    c.esp = c.esp + 0x8u;  // 00503F90 add esp, 0x08
    if (c.ebp >= c.eax) {  // 00503F95 jb 0x00503FA3
        c.ecx = c.esi + 0x3u;  // 00503F97 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00503F9A push ecx
        Push(c, c.esi);  // 00503F9B push esi
        c.ecx = c.edi;  // 00503F9C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00503FA3);  // 00503F9E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00503FA3 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00503FA5 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00503FA8 add eax, ebx
    Push(c, c.edx);  // 00503FAA push edx
    CallAt(c, R32(0x922574u), 0x00503FB1);  // 00503FAB call [0x00922574]
    Push(c, 0x3F800000u);  // 00503FB1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00503FBB);  // 00503FB6 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00503FBB mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x968u);  // 00503FC0 mov edx, [eax+0x968]
    c.esp = c.esp + 0x8u;  // 00503FC6 add esp, 0x08
    c.esi = c.esi + 1u;  // 00503FC9 inc esi
    c.ecx = c.esi - 0x1u;  // 00503FCA lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00503FCD add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00503F50;  // 00503FD2 jl 0x00503F50
loc_00503FD8:
    c.edi = Pop(c);  // 00503FD8 pop edi
    c.esi = Pop(c);  // 00503FD9 pop esi
    c.ebp = Pop(c);  // 00503FDA pop ebp
    c.ebx = Pop(c);  // 00503FDB pop ebx
loc_00503FDC:
    return Ret(c);  // 00503FDC ret
}

// BroLvl_kasspass_GetEntArray_Vehicle_Clear200_e5_panzeriv_1 (005045D0): calls the script interface's GScr_GetEntArray ("e5_panzeriv_1"), the script interface's GScr_Vehicle_Clear200, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, Scr_Wait, Scr_CallThread_ent_hash_KASSPASS_52D080 (3 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake; in an SEH frame, its script strings released
void BroLvl_kasspass_GetEntArray_Vehicle_Clear200_e5_panzeriv_1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005045D0 push 0xFFFFFFFF
    Push(c, 0x3474DEu);  // 005045D2 push 0x3474DE
    c.eax = R32(c.fs_base);  // 005045D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005045DD push eax
    W32(c.fs_base, c.esp);  // 005045DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005045E5 sub esp, 0x28
    c.eax = R32(0x8C85E8u);  // 005045E8 mov eax, [0x008C85E8]
    Push(c, c.esi);  // 005045ED push esi
    W32(c.esp + 0xCu, c.eax);  // 005045EE mov [esp+0x0C], eax
    c.eax = R32(0x8C8540u);  // 005045F2 mov eax, [0x008C8540]
    Push(c, 0x801080u);  // 005045F7 push 0x801080
    c.ecx = c.esp + 0x8u;  // 005045FC lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.eax);  // 00504600 mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.eax);  // 00504604 mov [esp+0x14], eax
    CallAt(c, 0x0011EB50, 0x0050460D);  // 00504608 call 0x0011EB50
    Push(c, 0x0u);  // 0050460D push 0x00
    Push(c, 0x0u);  // 0050460F push 0x00
    Push(c, 0x0u);  // 00504611 push 0x00
    c.ecx = c.esp + 0x10u;  // 00504613 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00504617 push 0xD786B4C
    Push(c, c.ecx);  // 0050461C push ecx
    W32(c.esp + 0x48u, 0x0u);  // 0050461D mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x0050462B);  // 00504625 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0050462B add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0050462E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00504632 mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00504634 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00504641);  // 0050463C call 0x0011D640
    Push(c, c.esi);  // 00504641 push esi
    CallAt(c, R32(0x9228B0u), 0x00504648);  // 00504642 call [0x009228B0]
    Push(c, 0x41200000u);  // 00504648 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00504652);  // 0050464D call 0x0011E4F0
    Push(c, 0xCu);  // 00504652 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050465A);  // 00504654 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0050465A add esp, 0x0C
    if (c.eax != 0) {  // 0050465F jz 0x00504673
        W32(c.eax, 0x7F5BA0u);  // 00504661 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2370u);  // 00504667 mov dword ptr [eax+0x04], 0x4F2370
        W32(c.eax + 0x8u, c.esi);  // 0050466E mov [eax+0x08], esi
        goto loc_00504675;  // 00504671 jmp 0x00504675
    }
    c.eax = 0u;  // 00504673 xor eax, eax
loc_00504675:
    Push(c, 0x0u);  // 00504675 push 0x00
    Push(c, c.eax);  // 00504677 push eax
    Push(c, c.esi);  // 00504678 push esi
    Push(c, 0x0u);  // 00504679 push 0x00
    Push(c, 0x0u);  // 0050467B push 0x00
    Push(c, 0x0u);  // 0050467D push 0x00
    CallAt(c, R32(0x922168u), 0x00504685);  // 0050467F call [0x00922168]
    c.esp = c.esp + 0x18u;  // 00504685 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0050468E);  // 00504688 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 00504690 jz 0x0050469C
        Push(c, 0x0u);  // 00504692 push 0x00
        CallAt(c, 0x0011E540, 0x00504699);  // 00504694 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 00504699 add esp, 0x04
    }
    Push(c, 0x3ECCCCCDu);  // 0050469C push 0x3ECCCCCD
    CallAt(c, 0x0011E4F0, 0x005046A6);  // 005046A1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005046A6 add esp, 0x04
    c.edx = c.esp + 0x8u;  // 005046A9 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005046AD push edx
    Push(c, c.ecx);  // 005046AE push ecx
    c.ecx = R32(0x921DBCu);  // 005046AF mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 005046B5 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 005046BB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005046BD mov [esp+0x0C], esp
    Push(c, 0x4F23F0u);  // 005046C1 push 0x4F23F0
    Push(c, 0x0u);  // 005046C6 push 0x00
    Push(c, 0x0u);  // 005046C8 push 0x00
    Push(c, 0x0u);  // 005046CA push 0x00
    Push(c, 0x0u);  // 005046CC push 0x00
    W32(c.eax, c.edx);  // 005046CE mov [eax], edx
    CallAt(c, 0x0052D080, 0x005046D5);  // 005046D0 call 0x0052D080
    c.esp = c.esp + 0x1Cu;  // 005046D5 add esp, 0x1C
    c.eax = c.esp + 0xCu;  // 005046D8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005046DC push eax
    Push(c, c.ecx);  // 005046DD push ecx
    c.ecx = R32(0x921DBCu);  // 005046DE mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 005046E4 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 005046EA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005046EC mov [esp+0x10], esp
    Push(c, 0x4F23F0u);  // 005046F0 push 0x4F23F0
    Push(c, 0x0u);  // 005046F5 push 0x00
    Push(c, 0x0u);  // 005046F7 push 0x00
    Push(c, 0x0u);  // 005046F9 push 0x00
    Push(c, 0x0u);  // 005046FB push 0x00
    W32(c.eax, c.edx);  // 005046FD mov [eax], edx
    CallAt(c, 0x0052D080, 0x00504704);  // 005046FF call 0x0052D080
    c.esp = c.esp + 0x1Cu;  // 00504704 add esp, 0x1C
    c.eax = c.esp + 0x10u;  // 00504707 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0050470B push eax
    Push(c, c.ecx);  // 0050470C push ecx
    c.ecx = R32(0x921DBCu);  // 0050470D mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 00504713 mov edx, [ecx+0x9E8]
    c.eax = c.esp;  // 00504719 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0050471B mov [esp+0x14], esp
    Push(c, 0x4F23F0u);  // 0050471F push 0x4F23F0
    Push(c, 0x0u);  // 00504724 push 0x00
    Push(c, 0x0u);  // 00504726 push 0x00
    Push(c, 0x0u);  // 00504728 push 0x00
    Push(c, 0x0u);  // 0050472A push 0x00
    W32(c.eax, c.edx);  // 0050472C mov [eax], edx
    CallAt(c, 0x0052D080, 0x00504733);  // 0050472E call 0x0052D080
    c.eax = c.esp + 0x3Cu;  // 00504733 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 00504737 push esi
    Push(c, c.eax);  // 00504738 push eax
    CallAt(c, R32(0x922B20u), 0x0050473F);  // 00504739 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050473F mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00504741 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00504745 mov edx, [eax+0x04]
    Push(c, 0x459C4000u);  // 00504748 push 0x459C4000
    c.ecx = c.esp + 0x3Cu;  // 0050474D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00504751 push ecx
    W32(c.esp + 0x44u, c.edx);  // 00504752 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00504756 mov eax, [eax+0x08]
    Push(c, 0x3F800000u);  // 00504759 push 0x3F800000
    Push(c, 0x3ECCCCCDu);  // 0050475E push 0x3ECCCCCD
    W32(c.esp + 0x50u, c.eax);  // 00504763 mov [esp+0x50], eax
    CallAt(c, R32(0x922444u), 0x0050476D);  // 00504767 call [0x00922444]
    c.ecx = R32(c.esp + 0x60u);  // 0050476D mov ecx, [esp+0x60]
    c.esp = c.esp + 0x34u;  // 00504771 add esp, 0x34
    W32(c.fs_base, c.ecx);  // 00504774 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0050477B pop esi
    c.esp = c.esp + 0x34u;  // 0050477C add esp, 0x34
    return Ret(c);  // 0050477F ret
}

// BroLvl_kasspass_EndOn_ScrIface_Jump9E8_tag_driver (00506E90): calls the script interface's Scr_EndOn, ScrIface_Jump9E8 ("tag_driver", "tag_passenger"), ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0 ("end"), ScrField_801B0287_KASSPASS ("end"); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_ScrIface_Jump9E8_tag_driver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00506E90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00506E96 push 0xFFFFFFFF
    Push(c, 0x347793u);  // 00506E98 push 0x347793
    Push(c, c.eax);  // 00506E9D push eax
    c.eax = R32(0x921DBCu);  // 00506E9E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00506EA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00506EAA sub esp, 0x3C
    ua = c.eax;
    Push(c, c.ebp);  // 00506EAF push ebp
    Push(c, c.esi);  // 00506EB0 push esi
    Push(c, c.edi);  // 00506EB1 push edi
    if (ua != 0) {  // 00506EB2 jz 0x00506EB9
        c.eax = c.eax + 0x4u;  // 00506EB4 add eax, 0x04
        goto loc_00506EBB;  // 00506EB7 jmp 0x00506EBB
    }
    c.eax = 0u;  // 00506EB9 xor eax, eax
loc_00506EBB:
    c.eax = R32(c.eax);  // 00506EBB mov eax, [eax]
    Push(c, 0xD54B3B42u);  // 00506EBD push 0xD54B3B42
    Push(c, c.eax);  // 00506EC2 push eax
    CallAt(c, R32(0x922188u), 0x00506EC9);  // 00506EC3 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00506EC9 add esp, 0x08
    Push(c, 0x0u);  // 00506ECC push 0x00
    c.ecx = c.esp + 0x10u;  // 00506ECE lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x00506ED7);  // 00506ED2 call 0x0011D5D0
    Push(c, 0x0u);  // 00506ED7 push 0x00
    c.ecx = c.esp + 0x14u;  // 00506ED9 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x0u);  // 00506EDD mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D5D0, 0x00506EEA);  // 00506EE5 call 0x0011D5D0
    c.eax = R32(0x921DBCu);  // 00506EEA mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 00506EEF mov eax, [eax+0x880]
    c.esi = R32(c.esp + 0x58u);  // 00506EF5 mov esi, [esp+0x58]
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00506EFB mov byte ptr [esp+0x50], 0x01
    c.ecx = c.esp + 0x10u;  // 00506F00 lea ecx, [esp+0x10]
    if (ua == ub) {  // 00506F04 jnz 0x00506F0D
        Push(c, 0x7F5C28u);  // 00506F06 push 0x7F5C28
        goto loc_00506F12;  // 00506F0B jmp 0x00506F12
    }
    Push(c, 0x7F5C18u);  // 00506F0D push 0x7F5C18
loc_00506F12:
    CallAt(c, 0x0011DD20, 0x00506F17);  // 00506F12 call 0x0011DD20
    c.ebp = R32(c.esp + 0x5Cu);  // 00506F17 mov ebp, [esp+0x5C]
    goto loc_00506F20;  // 00506F1B jmp 0x00506F20
loc_00506F20:
    Push(c, c.esi);  // 00506F20 push esi
    CallAt(c, 0x0011DB20, 0x00506F26);  // 00506F21 call 0x0011DB20
    c.edi = c.eax;  // 00506F26 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00506F28 add esp, 0x04
    if (c.edi == 0) {  // 00506F2D jnz 0x00506F34
        c.edi = 0x922E94u;  // 00506F2F mov edi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 00506F34 push 0xC5DC77E2
    c.ecx = c.edi;  // 00506F39 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00506F40);  // 00506F3B call 0x0011DB70
    if (c.eax == 0) {  // 00506F42 jnz 0x00506F5F
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00506F44 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x58u, uint8_t((c.ecx & 0xFF)));  // 00506F4A mov byte ptr [esp+0x58], cl
        c.edx = R32(c.esp + 0x58u);  // 00506F4E mov edx, [esp+0x58]
        Push(c, c.edx);  // 00506F52 push edx
        Push(c, 0xC5DC77E2u);  // 00506F53 push 0xC5DC77E2
        c.ecx = c.edi;  // 00506F58 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00506F5F);  // 00506F5A call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0050701F;  // 00506F62 jnz 0x0050701F
    c.eax = c.esp + 0x30u;  // 00506F68 lea eax, [esp+0x30]
    Push(c, c.esi);  // 00506F6C push esi
    Push(c, c.eax);  // 00506F6D push eax
    CallAt(c, R32(0x922BA0u), 0x00506F74);  // 00506F6E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00506F74 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00506F76 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00506F7A mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00506F7D mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00506F81 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 00506F84 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 00506F88 push esi
    Push(c, c.ecx);  // 00506F89 push ecx
    W32(c.esp + 0x30u, c.eax);  // 00506F8A mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x00506F94);  // 00506F8E call [0x00922B20]
    c.edx = R32(c.eax);  // 00506F94 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00506F96 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00506F9A mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00506F9D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00506FA1 mov edx, [eax+0x08]
    Push(c, c.ebp);  // 00506FA4 push ebp
    c.eax = c.esp + 0x2Cu;  // 00506FA5 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00506FA9 push eax
    c.ecx = c.esp + 0x3Cu;  // 00506FAA lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00506FAE push ecx
    Push(c, 0x59C142F9u);  // 00506FAF push 0x59C142F9
    Push(c, c.esi);  // 00506FB4 push esi
    W32(c.esp + 0x50u, c.edx);  // 00506FB5 mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x00506FBF);  // 00506FB9 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00506FBF add esp, 0x24
    Push(c, 0x82DFEBu);  // 00506FC2 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 00506FC7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011DD20, 0x00506FD0);  // 00506FCB call 0x0011DD20
    c.edx = c.esp + 0xCu;  // 00506FD0 lea edx, [esp+0x0C]
    Push(c, 0x832B28u);  // 00506FD4 push 0x832B28
    Push(c, c.edx);  // 00506FD9 push edx
    CallAt(c, 0x0011D7C0, 0x00506FDF);  // 00506FDA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00506FDF add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00506F20;  // 00506FE4 jnz 0x00506F20
    c.edi = 0x59C142F9u;  // 00506FEA mov edi, 0x59C142F9
loc_00506FF0:
    c.eax = c.esp + 0xCu;  // 00506FF0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00506FF4 push eax
    Push(c, c.edi);  // 00506FF5 push edi
    Push(c, c.ecx);  // 00506FF6 push ecx
    c.eax = c.esp;  // 00506FF7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00506FF9 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00506FFD mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00507004);  // 00506FFF call 0x004B14F0
    c.ecx = c.esp + 0x18u;  // 00507004 lea ecx, [esp+0x18]
    Push(c, 0x832B28u);  // 00507008 push 0x832B28
    Push(c, c.ecx);  // 0050700D push ecx
    CallAt(c, 0x0011D7C0, 0x00507013);  // 0050700E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00507013 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_00506FF0;  // 00507018 jz 0x00506FF0
    goto loc_00506F20;  // 0050701A jmp 0x00506F20
loc_0050701F:
    Push(c, c.ecx);  // 0050701F push ecx
    c.eax = c.esp;  // 00507020 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00507022 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 00507026 mov [eax], esi
    CallAt(c, 0x004F2EE0, 0x0050702D);  // 00507028 call 0x004F2EE0
    c.esp = c.esp + 0x4u;  // 0050702D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00507030 lea ecx, [esp+0x10]
    W8(c.eax, uint8_t(0x1u));  // 00507034 mov byte ptr [eax], 0x01
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00507037 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x00507041);  // 0050703C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00507041 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00507045 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00507052);  // 0050704D call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00507052 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00507056 pop edi
    c.esi = Pop(c);  // 00507057 pop esi
    W32(c.fs_base, c.ecx);  // 00507058 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0050705F pop ebp
    c.esp = c.esp + 0x48u;  // 00507060 add esp, 0x48
    return Ret(c);  // 00507063 ret
}

// BroLvl_kasspass_WaitTill_ScrIface_Jump9E8 (0050B9C0): calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThreadFunctor1, the script interface's Scr_QueueNotify (notify hash 0xE2C020D4)
void BroLvl_kasspass_WaitTill_ScrIface_Jump9E8(X86Context& c) {
    Push(c, c.ebx);  // 0050B9C0 push ebx
    Push(c, c.ebp);  // 0050B9C1 push ebp
    Push(c, c.esi);  // 0050B9C2 push esi
    c.esi = R32(c.esp + 0x10u);  // 0050B9C3 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0050B9C7 push edi
    c.eax = 0x485DE552u;  // 0050B9C8 mov eax, 0x485DE552
    Push(c, c.eax);  // 0050B9CD push eax
    Push(c, c.ecx);  // 0050B9CE push ecx
    c.eax = c.esp;  // 0050B9CF mov eax, esp
    W32(c.eax, c.esi);  // 0050B9D1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0050B9D8);  // 0050B9D3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0050B9D8 add esp, 0x08
    c.ebp = 0u;  // 0050B9DB xor ebp, ebp
    c.edi = 0x1u;  // 0050B9DD mov edi, 0x01
loc_0050B9E2:
    Push(c, c.esi);  // 0050B9E2 push esi
    CallAt(c, 0x0011DB20, 0x0050B9E8);  // 0050B9E3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050B9E8 add esp, 0x04
    if (c.eax == 0) {  // 0050B9ED jnz 0x0050B9F4
        c.eax = 0x922E94u;  // 0050B9EF mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050B9F4 push 0xE2C020D4
    c.ecx = c.eax;  // 0050B9F9 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050BA00);  // 0050B9FB call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0050BA00 mov eax, [eax+0x08]
    c.edx = 0u;  // 0050BA03 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 0050BA05 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0050BA0A setl dl
    c.eax = c.edx;  // 0050BA0D mov eax, edx
    if (c.eax == 0) goto loc_0050BB3E;  // 0050BA11 jz 0x0050BB3E
    Push(c, c.esi);  // 0050BA17 push esi
    CallAt(c, 0x0011DB20, 0x0050BA1D);  // 0050BA18 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050BA1D add esp, 0x04
    if (c.eax == 0) {  // 0050BA22 jnz 0x0050BA29
        c.eax = 0x922E94u;  // 0050BA24 mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050BA29 push 0xE2C020D4
    c.ecx = c.eax;  // 0050BA2E mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050BA35);  // 0050BA30 call 0x0045CD50
    c.esi = c.eax;  // 0050BA35 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0050BA37 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 0050BA3A lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 0050BA3F jb 0x0050BA4D
        c.eax = c.edi + 0x3u;  // 0050BA41 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0050BA44 push eax
        Push(c, c.edi);  // 0050BA45 push edi
        c.ecx = c.esi;  // 0050BA46 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050BA4D);  // 0050BA48 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050BA4D mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 0050BA4F mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0050BA52 add eax, ebp
    Push(c, c.ecx);  // 0050BA54 push ecx
    CallAt(c, R32(0x922214u), 0x0050BA5B);  // 0050BA55 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050BA5B add esp, 0x04
    if (c.eax == 0) goto loc_0050BB31;  // 0050BA60 jz 0x0050BB31
    c.edx = R32(c.esp + 0x14u);  // 0050BA66 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0050BA6A push edx
    CallAt(c, 0x0011DB20, 0x0050BA70);  // 0050BA6B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050BA70 add esp, 0x04
    if (c.eax == 0) {  // 0050BA75 jnz 0x0050BA7C
        c.eax = 0x922E94u;  // 0050BA77 mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050BA7C push 0xE2C020D4
    c.ecx = c.eax;  // 0050BA81 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050BA88);  // 0050BA83 call 0x0045CD50
    c.esi = c.eax;  // 0050BA88 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0050BA8D jb 0x0050BA9B
        c.eax = c.edi + 0x3u;  // 0050BA8F lea eax, [edi+0x03]
        Push(c, c.eax);  // 0050BA92 push eax
        Push(c, c.edi);  // 0050BA93 push edi
        c.ecx = c.esi;  // 0050BA94 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050BA9B);  // 0050BA96 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050BA9B mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 0050BA9D add eax, ebp
    c.eax = R32(c.eax);  // 0050BA9F mov eax, [eax]
    Push(c, c.eax);  // 0050BAA1 push eax
    CallAt(c, 0x0011DB20, 0x0050BAA7);  // 0050BAA2 call 0x0011DB20
    c.esi = c.eax;  // 0050BAA7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050BAA9 add esp, 0x04
    if (c.esi == 0) {  // 0050BAAE jnz 0x0050BAB5
        c.esi = 0x922E94u;  // 0050BAB0 mov esi, 0x922E94
    }
    Push(c, 0x65544C4u);  // 0050BAB5 push 0x65544C4
    c.ecx = c.esi;  // 0050BABA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050BAC1);  // 0050BABC call 0x0011DB70
    if (c.eax == 0) {  // 0050BAC3 jnz 0x0050BAD7
        c.eax = R32(0x922EC0u);  // 0050BAC5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0050BACA push eax
        Push(c, 0x65544C4u);  // 0050BACB push 0x65544C4
        c.ecx = c.esi;  // 0050BAD0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050BAD7);  // 0050BAD2 call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_0050BB31;  // 0050BADA jnz 0x0050BB31
    c.ecx = R32(c.esp + 0x14u);  // 0050BADC mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0050BAE0 push ecx
    CallAt(c, 0x0011DB20, 0x0050BAE6);  // 0050BAE1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050BAE6 add esp, 0x04
    if (c.eax == 0) {  // 0050BAEB jnz 0x0050BAF2
        c.eax = 0x922E94u;  // 0050BAED mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050BAF2 push 0xE2C020D4
    c.ecx = c.eax;  // 0050BAF7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050BAFE);  // 0050BAF9 call 0x0045CD50
    c.esi = c.eax;  // 0050BAFE mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0050BB03 jb 0x0050BB11
        c.edx = c.edi + 0x3u;  // 0050BB05 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0050BB08 push edx
        Push(c, c.edi);  // 0050BB09 push edi
        c.ecx = c.esi;  // 0050BB0A mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050BB11);  // 0050BB0C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050BB11 mov eax, [esi]
    Push(c, c.ecx);  // 0050BB13 push ecx
    c.ecx = c.esp;  // 0050BB14 mov ecx, esp
    Push(c, 0x4ED850u);  // 0050BB16 push 0x4ED850
    Push(c, 0x0u);  // 0050BB1B push 0x00
    Push(c, 0x0u);  // 0050BB1D push 0x00
    c.eax = c.eax + c.ebp;  // 0050BB1F add eax, ebp
    c.eax = R32(c.eax);  // 0050BB21 mov eax, [eax]
    Push(c, 0x0u);  // 0050BB23 push 0x00
    Push(c, 0x0u);  // 0050BB25 push 0x00
    W32(c.ecx, c.eax);  // 0050BB27 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0050BB2E);  // 0050BB29 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0050BB2E add esp, 0x18
loc_0050BB31:
    c.esi = R32(c.esp + 0x14u);  // 0050BB31 mov esi, [esp+0x14]
    c.edi = c.edi + 1u;  // 0050BB35 inc edi
    c.ebp = c.ebp + 0x4u;  // 0050BB36 add ebp, 0x04
    goto loc_0050B9E2;  // 0050BB39 jmp 0x0050B9E2
loc_0050BB3E:
    Push(c, 0x75180FFu);  // 0050BB3E push 0x75180FF
    Push(c, c.esi);  // 0050BB43 push esi
    CallAt(c, R32(0x9221A4u), 0x0050BB4A);  // 0050BB44 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0050BB4A add esp, 0x08
    c.edi = Pop(c);  // 0050BB4D pop edi
    c.esi = Pop(c);  // 0050BB4E pop esi
    c.ebp = Pop(c);  // 0050BB4F pop ebp
    c.ebx = Pop(c);  // 0050BB50 pop ebx
    return Ret(c);  // 0050BB51 ret
}

// BroLvl_kasspass_Start_pass_Event4EscortObjective (0050D0C0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_HashName ("activate follow denley to engineers objective"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "e4_denley_lead_path"), 0x507C40, the script interface's GScr_GetNode ("targetname", "e4_denley_meet_hassler"), the script interface's GScr_SetGoalPosFromNode (notify hash 0xFFFFFFFF); sets to 1 the byte +0x30 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event4EscortObjective; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_pass_Event4EscortObjective(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0050D0C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0050D0C6 push 0xFFFFFFFF
    Push(c, 0x347C31u);  // 0050D0C8 push 0x347C31
    Push(c, c.eax);  // 0050D0CD push eax
    c.eax = R32(0x921DBCu);  // 0050D0CE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 0050D0D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0050D0DA sub esp, 0x14
    ua = c.eax;
    Push(c, c.esi);  // 0050D0DF push esi
    if (ua != 0) {  // 0050D0E0 jz 0x0050D0E7
        c.eax = c.eax + 0x4u;  // 0050D0E2 add eax, 0x04
        goto loc_0050D0E9;  // 0050D0E5 jmp 0x0050D0E9
    }
    c.eax = 0u;  // 0050D0E7 xor eax, eax
loc_0050D0E9:
    c.esi = R32(c.eax);  // 0050D0E9 mov esi, [eax]
    Push(c, 0xCu);  // 0050D0EB push 0x0C
    CallAt(c, R32(0x922928u), 0x0050D0F3);  // 0050D0ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050D0F3 add esp, 0x04
    if (c.eax != 0) {  // 0050D0F8 jz 0x0050D10C
        W32(c.eax, 0x7F5BA0u);  // 0050D0FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5094F0u);  // 0050D100 mov dword ptr [eax+0x04], 0x5094F0
        W32(c.eax + 0x8u, c.esi);  // 0050D107 mov [eax+0x08], esi
        goto loc_0050D10E;  // 0050D10A jmp 0x0050D10E
    }
    c.eax = 0u;  // 0050D10C xor eax, eax
loc_0050D10E:
    Push(c, 0x0u);  // 0050D10E push 0x00
    Push(c, c.eax);  // 0050D110 push eax
    Push(c, c.esi);  // 0050D111 push esi
    Push(c, 0x0u);  // 0050D112 push 0x00
    Push(c, 0x0u);  // 0050D114 push 0x00
    Push(c, 0x0u);  // 0050D116 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050D11E);  // 0050D118 call [0x0092216C]
    Push(c, 0x0u);  // 0050D11E push 0x00
    CallAt(c, 0x0011E4F0, 0x0050D125);  // 0050D120 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0050D125 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 0050D12A add esp, 0x1C
    if (c.eax != 0) {  // 0050D12F jz 0x0050D136
        c.esi = c.eax + 0x4u;  // 0050D131 lea esi, [eax+0x04]
        goto loc_0050D138;  // 0050D134 jmp 0x0050D138
    }
    c.esi = 0u;  // 0050D136 xor esi, esi
loc_0050D138:
    c.eax = c.esp + 0xCu;  // 0050D138 lea eax, [esp+0x0C]
    Push(c, 0x7FF920u);  // 0050D13C push 0x7FF920
    Push(c, c.eax);  // 0050D141 push eax
    CallAt(c, 0x0011D890, 0x0050D147);  // 0050D142 call 0x0011D890
    c.eax = R32(c.eax);  // 0050D147 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0050D149 mov ecx, [esi]
    Push(c, c.eax);  // 0050D14B push eax
    Push(c, c.ecx);  // 0050D14C push ecx
    CallAt(c, R32(0x9221A4u), 0x0050D153);  // 0050D14D call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0050D153 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0050D156 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0050D15B lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, 0x0u);  // 0050D15F mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011EB50, 0x0050D16C);  // 0050D167 call 0x0011EB50
    Push(c, 0x801618u);  // 0050D16C push 0x801618
    c.ecx = c.esp + 0xCu;  // 0050D171 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 0050D175 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0050D182);  // 0050D17D call 0x0011EB50
    Push(c, 0x0u);  // 0050D182 push 0x00
    Push(c, 0x0u);  // 0050D184 push 0x00
    c.ecx = c.esp + 0x14u;  // 0050D186 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0050D18A push ecx
    c.edx = c.esp + 0x14u;  // 0050D18B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0050D18F push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0050D190 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221CCu), 0x0050D19B);  // 0050D195 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0050D19B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0050D19E add esp, 0x10
    if (c.eax == c.esi) {  // 0050D1A3 jnz 0x0050D1A7
        c.eax = 0u;  // 0050D1A5 xor eax, eax
    }
    c.ecx = c.esp + 0x8u;  // 0050D1A7 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, c.eax);  // 0050D1AB mov [esp+0x04], eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0050D1AF mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0050D1B9);  // 0050D1B4 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0050D1B9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 0050D1BD mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x0050D1C6);  // 0050D1C1 call 0x0011D640
    Push(c, c.ecx);  // 0050D1C6 push ecx
    c.eax = c.esp;  // 0050D1C7 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0050D1C9 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x8u);  // 0050D1CC mov eax, [esp+0x08]
    W32(c.esp + 0x10u, c.esp);  // 0050D1D0 mov [esp+0x10], esp
    Push(c, c.eax);  // 0050D1D4 push eax
    Push(c, c.ecx);  // 0050D1D5 push ecx
    c.ecx = R32(0x921DBCu);  // 0050D1D6 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0050D1DC mov edx, [ecx+0x974]
    c.eax = c.esp;  // 0050D1E2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050D1E4 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0050D1E8 mov [eax], edx
    CallAt(c, 0x00507C40, 0x0050D1EF);  // 0050D1EA call 0x00507C40
    c.esp = c.esp + 0xCu;  // 0050D1EF add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0050D1F2 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050D1F7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050D200);  // 0050D1FB call 0x0011EB50
    Push(c, 0x801600u);  // 0050D200 push 0x801600
    c.ecx = c.esp + 0x14u;  // 0050D205 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x2u);  // 0050D209 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x0050D216);  // 0050D211 call 0x0011EB50
    Push(c, 0x0u);  // 0050D216 push 0x00
    Push(c, 0x0u);  // 0050D218 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0050D21A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0050D21E push eax
    c.ecx = c.esp + 0x1Cu;  // 0050D21F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050D223 push ecx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 0050D224 mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221CCu), 0x0050D22F);  // 0050D229 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0050D22F add esp, 0x10
    if (c.eax == c.esi) {  // 0050D234 jnz 0x0050D238
        c.eax = 0u;  // 0050D236 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0050D238 lea ecx, [esp+0x10]
    W32(c.esp + 0x4u, c.eax);  // 0050D23C mov [esp+0x04], eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0050D240 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x0050D24A);  // 0050D245 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0050D24A lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 0050D24E mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x0050D257);  // 0050D252 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0050D257 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 0050D25C mov ecx, [eax+0x974]
    c.edx = c.esp + 0x4u;  // 0050D262 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0050D266 push edx
    Push(c, c.ecx);  // 0050D267 push ecx
    CallAt(c, R32(0x922688u), 0x0050D26E);  // 0050D268 call [0x00922688]
    c.ecx = R32(c.esp + 0x20u);  // 0050D26E mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0050D272 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 0050D275 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0050D27C pop esi
    c.esp = c.esp + 0x20u;  // 0050D27D add esp, 0x20
    return Ret(c);  // 0050D280 ret
}

// BroLvl_kasspass_SetEntFlag4000000_Delete_e4_convoy_0 (00510AD0): calls the script interface's GScr_SetEntFlag4000000, the script interface's GScr_Delete (2 times), Scr_StartThread_ent_str_PROLOGUE ("e4_convoy_0"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("e4_convoy_1"), Scr_WaitTill, PtrVector_Assign_PROLOGUE_45C270 (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_kasspass_SetEntFlag4000000_Delete_e4_convoy_0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00510AD0 push 0xFFFFFFFF
    Push(c, 0x347F8Au);  // 00510AD2 push 0x347F8A
    c.eax = R32(c.fs_base);  // 00510AD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00510ADD push eax
    W32(c.fs_base, c.esp);  // 00510ADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00510AE5 sub esp, 0x14
    c.eax = R32(0x921DBCu);  // 00510AE8 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 00510AED mov eax, [eax+0x880]
    Push(c, c.esi);  // 00510AF3 push esi
    Push(c, c.edi);  // 00510AF4 push edi
    Push(c, c.eax);  // 00510AF5 push eax
    CallAt(c, R32(0x922A40u), 0x00510AFC);  // 00510AF6 call [0x00922A40]
    c.ecx = R32(0x921DBCu);  // 00510AFC mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x86Cu);  // 00510B02 mov eax, [ecx+0x86C]
    Push(c, c.eax);  // 00510B08 push eax
    CallAt(c, R32(0x922540u), 0x00510B0F);  // 00510B09 call [0x00922540]
    c.edx = R32(0x921DBCu);  // 00510B0F mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00510B15 mov eax, [edx+0x880]
    Push(c, c.eax);  // 00510B1B push eax
    CallAt(c, R32(0x922540u), 0x00510B22);  // 00510B1C call [0x00922540]
    c.esp = c.esp + 0xCu;  // 00510B22 add esp, 0x0C
    Push(c, 0x8017DCu);  // 00510B25 push 0x8017DC
    c.ecx = c.esp + 0xCu;  // 00510B2A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00510B33);  // 00510B2E call 0x0011EB50
    c.edi = R32(c.esp + 0x2Cu);  // 00510B33 mov edi, [esp+0x2C]
    Push(c, c.eax);  // 00510B37 push eax
    Push(c, c.ecx);  // 00510B38 push ecx
    c.eax = c.esp;  // 00510B39 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00510B3B mov [esp+0x14], esp
    c.esi = 0u;  // 00510B3F xor esi, esi
    Push(c, 0x50FCE0u);  // 00510B41 push 0x50FCE0
    Push(c, c.esi);  // 00510B46 push esi
    Push(c, c.esi);  // 00510B47 push esi
    Push(c, c.esi);  // 00510B48 push esi
    Push(c, c.esi);  // 00510B49 push esi
    W32(c.esp + 0x40u, c.esi);  // 00510B4A mov [esp+0x40], esi
    W32(c.eax, c.edi);  // 00510B4E mov [eax], edi
    CallAt(c, 0x0045A7C0, 0x00510B55);  // 00510B50 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00510B55 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 00510B58 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00510B5C mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00510B69);  // 00510B64 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00510B69 mov eax, [0x00921DBC]
    if (c.eax != c.esi) {  // 00510B70 jz 0x00510B77
        c.ecx = c.eax + 0x4u;  // 00510B72 lea ecx, [eax+0x04]
        goto loc_00510B79;  // 00510B75 jmp 0x00510B79
    }
    c.ecx = 0u;  // 00510B77 xor ecx, ecx
loc_00510B79:
    c.eax = 0x423C7949u;  // 00510B79 mov eax, 0x423C7949
    Push(c, c.eax);  // 00510B7E push eax
    Push(c, c.ecx);  // 00510B7F push ecx
    c.ecx = R32(c.ecx);  // 00510B80 mov ecx, [ecx]
    c.eax = c.esp;  // 00510B82 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00510B84 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 00510B88 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00510B8F);  // 00510B8A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00510B8F add esp, 0x08
    Push(c, 0x8017D0u);  // 00510B92 push 0x8017D0
    c.ecx = c.esp + 0x30u;  // 00510B97 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00510BA0);  // 00510B9B call 0x0011EB50
    Push(c, c.eax);  // 00510BA0 push eax
    Push(c, c.ecx);  // 00510BA1 push ecx
    c.eax = c.esp;  // 00510BA2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00510BA4 mov [esp+0x14], esp
    Push(c, 0x50FCE0u);  // 00510BA8 push 0x50FCE0
    Push(c, c.esi);  // 00510BAD push esi
    Push(c, c.esi);  // 00510BAE push esi
    Push(c, c.esi);  // 00510BAF push esi
    Push(c, c.esi);  // 00510BB0 push esi
    W32(c.esp + 0x40u, 0x1u);  // 00510BB1 mov dword ptr [esp+0x40], 0x01
    W32(c.eax, c.edi);  // 00510BB9 mov [eax], edi
    CallAt(c, 0x0045A7C0, 0x00510BC0);  // 00510BBB call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00510BC0 add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 00510BC3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00510BC7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00510BD4);  // 00510BCF call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00510BD4 mov eax, [0x00921DBC]
    if (c.eax != c.esi) {  // 00510BDB jz 0x00510BE2
        c.ecx = c.eax + 0x4u;  // 00510BDD lea ecx, [eax+0x04]
        goto loc_00510BE4;  // 00510BE0 jmp 0x00510BE4
    }
    c.ecx = 0u;  // 00510BE2 xor ecx, ecx
loc_00510BE4:
    c.edx = R32(c.ecx);  // 00510BE4 mov edx, [ecx]
    c.eax = 0x423C7949u;  // 00510BE6 mov eax, 0x423C7949
    Push(c, c.eax);  // 00510BEB push eax
    Push(c, c.ecx);  // 00510BEC push ecx
    c.eax = c.esp;  // 00510BED mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00510BEF mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 00510BF3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00510BFA);  // 00510BF5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00510BFA add esp, 0x08
    W32(c.esp + 0x10u, c.esi);  // 00510BFD mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.esi);  // 00510C01 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 00510C05 mov [esp+0x18], esi
    c.ecx = R32(0x921DBCu);  // 00510C09 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x10u;  // 00510C0F lea eax, [esp+0x10]
    Push(c, c.eax);  // 00510C13 push eax
    c.ecx = c.ecx + 0x960u;  // 00510C14 add ecx, 0x960
    W32(c.esp + 0x28u, 0x2u);  // 00510C1A mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0045C270, 0x00510C27);  // 00510C22 call 0x0045C270
    W32(c.esp + 0x10u, c.esi);  // 00510C27 mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.esi);  // 00510C2B mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 00510C2F mov [esp+0x18], esi
    c.ecx = c.esp + 0x10u;  // 00510C33 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00510C37 push ecx
    c.ecx = R32(0x921DBCu);  // 00510C38 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x888u;  // 00510C3E add ecx, 0x888
    W32(c.esp + 0x28u, 0x3u);  // 00510C44 mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0045C270, 0x00510C51);  // 00510C4C call 0x0045C270
    c.eax = R32(0x921DBCu);  // 00510C51 mov eax, [0x00921DBC]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00510C58 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 00510C60 jz 0x00510C67
        c.eax = c.eax + 0x4u;  // 00510C62 add eax, 0x04
        goto loc_00510C69;  // 00510C65 jmp 0x00510C69
    }
    c.eax = 0u;  // 00510C67 xor eax, eax
loc_00510C69:
    c.edi = R32(c.eax);  // 00510C69 mov edi, [eax]
    Push(c, 0xCu);  // 00510C6B push 0x0C
    CallAt(c, R32(0x922928u), 0x00510C73);  // 00510C6D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00510C73 add esp, 0x04
    if (c.eax != c.esi) {  // 00510C78 jz 0x00510C8C
        W32(c.eax, 0x7F5BA0u);  // 00510C7A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDC40u);  // 00510C80 mov dword ptr [eax+0x04], 0x4EDC40
        W32(c.eax + 0x8u, c.edi);  // 00510C87 mov [eax+0x08], edi
        goto loc_00510C8E;  // 00510C8A jmp 0x00510C8E
    }
    c.eax = 0u;  // 00510C8C xor eax, eax
loc_00510C8E:
    Push(c, c.esi);  // 00510C8E push esi
    Push(c, c.eax);  // 00510C8F push eax
    Push(c, c.edi);  // 00510C90 push edi
    Push(c, c.esi);  // 00510C91 push esi
    Push(c, c.esi);  // 00510C92 push esi
    Push(c, c.esi);  // 00510C93 push esi
    CallAt(c, R32(0x92216Cu), 0x00510C9A);  // 00510C94 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00510C9A mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00510C9E add esp, 0x18
    c.edi = Pop(c);  // 00510CA1 pop edi
    W32(c.fs_base, c.ecx);  // 00510CA2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00510CA9 pop esi
    c.esp = c.esp + 0x20u;  // 00510CAA add esp, 0x20
    return Ret(c);  // 00510CAD ret
}

// BroLvl_kasspass_pass_ObjectivesMeetCommander_pass_WaitOnObject_4FB4F0 (00516E30): calls BroLvl_kasserine_pass_ObjectivesMeetCommander, BroLvl_kasserine_pass_WaitOnObject_4FB4F0, Scr_StartThreadFunctor1 (2 times), Scr_WaitTill, Scr_StartThreadFunctor1 (2 times), the script interface's GScr_SetGoalEntity, Scr_StartThreadFunctor1, Scr_Wait; threads of BroLvl_kasserine_pass_Event4SpawnEngineers, BroLvl_kasserine_pass_Event4DenleyLeadPath
void BroLvl_kasspass_pass_ObjectivesMeetCommander_pass_WaitOnObject_4FB4F0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00516E30 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00516E37 jz 0x00516E3E
        c.ecx = c.eax + 0x4u;  // 00516E39 lea ecx, [eax+0x04]
        goto loc_00516E40;  // 00516E3C jmp 0x00516E40
    }
    c.ecx = 0u;  // 00516E3E xor ecx, ecx
loc_00516E40:
    Push(c, c.ecx);  // 00516E40 push ecx
    c.ecx = R32(c.ecx);  // 00516E41 mov ecx, [ecx]
    c.eax = c.esp;  // 00516E43 mov eax, esp
    W32(c.eax, c.ecx);  // 00516E45 mov [eax], ecx
    CallAt(c, 0x004EEB40, 0x00516E4C);  // 00516E47 call 0x004EEB40
    c.eax = c.esp;  // 00516E4C mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00516E4E mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 00516E51 push ecx
    c.eax = c.esp;  // 00516E52 mov eax, esp
    W32(c.eax, 0x1u);  // 00516E54 mov dword ptr [eax], 0x01
    CallAt(c, 0x004FB4F0, 0x00516E5F);  // 00516E5A call 0x004FB4F0
    c.eax = R32(0x921DBCu);  // 00516E5F mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00516E64 add esp, 0x08
    if (c.eax != 0) {  // 00516E69 jz 0x00516E70
        c.ecx = c.eax + 0x4u;  // 00516E6B lea ecx, [eax+0x04]
        goto loc_00516E72;  // 00516E6E jmp 0x00516E72
    }
    c.ecx = 0u;  // 00516E70 xor ecx, ecx
loc_00516E72:
    c.edx = R32(c.ecx);  // 00516E72 mov edx, [ecx]
    Push(c, c.ecx);  // 00516E74 push ecx
    c.eax = c.esp;  // 00516E75 mov eax, esp
    Push(c, 0x5080A0u);  // 00516E77 push 0x5080A0
    Push(c, 0x0u);  // 00516E7C push 0x00
    Push(c, 0x0u);  // 00516E7E push 0x00
    Push(c, 0x0u);  // 00516E80 push 0x00
    Push(c, 0x0u);  // 00516E82 push 0x00
    W32(c.eax, c.edx);  // 00516E84 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00516E8B);  // 00516E86 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00516E8B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00516E90 add esp, 0x18
    if (c.eax != 0) {  // 00516E95 jz 0x00516E9C
        c.ecx = c.eax + 0x4u;  // 00516E97 lea ecx, [eax+0x04]
        goto loc_00516E9E;  // 00516E9A jmp 0x00516E9E
    }
    c.ecx = 0u;  // 00516E9C xor ecx, ecx
loc_00516E9E:
    Push(c, c.ecx);  // 00516E9E push ecx
    c.ecx = R32(c.ecx);  // 00516E9F mov ecx, [ecx]
    c.eax = c.esp;  // 00516EA1 mov eax, esp
    Push(c, 0x501DD0u);  // 00516EA3 push 0x501DD0
    Push(c, 0x0u);  // 00516EA8 push 0x00
    Push(c, 0x0u);  // 00516EAA push 0x00
    Push(c, 0x0u);  // 00516EAC push 0x00
    Push(c, 0x0u);  // 00516EAE push 0x00
    W32(c.eax, c.ecx);  // 00516EB0 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00516EB7);  // 00516EB2 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00516EB7 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00516EBC add esp, 0x18
    if (c.eax != 0) {  // 00516EC1 jz 0x00516EC8
        c.ecx = c.eax + 0x4u;  // 00516EC3 lea ecx, [eax+0x04]
        goto loc_00516ECA;  // 00516EC6 jmp 0x00516ECA
    }
    c.ecx = 0u;  // 00516EC8 xor ecx, ecx
loc_00516ECA:
    c.edx = R32(c.ecx);  // 00516ECA mov edx, [ecx]
    c.eax = 0x404E5193u;  // 00516ECC mov eax, 0x404E5193
    Push(c, c.eax);  // 00516ED1 push eax
    Push(c, c.ecx);  // 00516ED2 push ecx
    c.eax = c.esp;  // 00516ED3 mov eax, esp
    W32(c.eax, c.edx);  // 00516ED5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00516EDC);  // 00516ED7 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 00516EDC mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00516EE1 add esp, 0x08
    if (c.eax != 0) {  // 00516EE6 jz 0x00516EED
        c.ecx = c.eax + 0x4u;  // 00516EE8 lea ecx, [eax+0x04]
        goto loc_00516EEF;  // 00516EEB jmp 0x00516EEF
    }
    c.ecx = 0u;  // 00516EED xor ecx, ecx
loc_00516EEF:
    Push(c, c.ecx);  // 00516EEF push ecx
    c.ecx = R32(c.ecx);  // 00516EF0 mov ecx, [ecx]
    c.eax = c.esp;  // 00516EF2 mov eax, esp
    Push(c, 0x516B40u);  // 00516EF4 push 0x516B40
    Push(c, 0x0u);  // 00516EF9 push 0x00
    Push(c, 0x0u);  // 00516EFB push 0x00
    Push(c, 0x0u);  // 00516EFD push 0x00
    Push(c, 0x0u);  // 00516EFF push 0x00
    W32(c.eax, c.ecx);  // 00516F01 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00516F08);  // 00516F03 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00516F08 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00516F0D add esp, 0x18
    if (c.eax != 0) {  // 00516F12 jz 0x00516F19
        c.ecx = c.eax + 0x4u;  // 00516F14 lea ecx, [eax+0x04]
        goto loc_00516F1B;  // 00516F17 jmp 0x00516F1B
    }
    c.ecx = 0u;  // 00516F19 xor ecx, ecx
loc_00516F1B:
    c.edx = R32(c.ecx);  // 00516F1B mov edx, [ecx]
    Push(c, c.ecx);  // 00516F1D push ecx
    c.eax = c.esp;  // 00516F1E mov eax, esp
    Push(c, 0x4EDD90u);  // 00516F20 push 0x4EDD90
    Push(c, 0x0u);  // 00516F25 push 0x00
    Push(c, 0x0u);  // 00516F27 push 0x00
    Push(c, 0x0u);  // 00516F29 push 0x00
    Push(c, 0x0u);  // 00516F2B push 0x00
    W32(c.eax, c.edx);  // 00516F2D mov [eax], edx
    CallAt(c, 0x0011A910, 0x00516F34);  // 00516F2F call 0x0011A910
    c.eax = R32(0x921DD0u);  // 00516F34 mov eax, [0x00921DD0]
    c.ecx = R32(0x921DBCu);  // 00516F39 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x848u);  // 00516F3F mov edx, [ecx+0x848]
    Push(c, c.eax);  // 00516F45 push eax
    Push(c, c.edx);  // 00516F46 push edx
    CallAt(c, R32(0x92268Cu), 0x00516F4D);  // 00516F47 call [0x0092268C]
    c.eax = R32(0x921DBCu);  // 00516F4D mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 00516F52 add esp, 0x20
    if (c.eax != 0) {  // 00516F57 jz 0x00516F5E
        c.eax = c.eax + 0x4u;  // 00516F59 add eax, 0x04
        goto loc_00516F60;  // 00516F5C jmp 0x00516F60
    }
    c.eax = 0u;  // 00516F5E xor eax, eax
loc_00516F60:
    c.eax = R32(c.eax);  // 00516F60 mov eax, [eax]
    Push(c, c.ecx);  // 00516F62 push ecx
    c.ecx = c.esp;  // 00516F63 mov ecx, esp
    Push(c, 0x5080D0u);  // 00516F65 push 0x5080D0
    Push(c, 0x0u);  // 00516F6A push 0x00
    Push(c, 0x0u);  // 00516F6C push 0x00
    Push(c, 0x0u);  // 00516F6E push 0x00
    Push(c, 0x0u);  // 00516F70 push 0x00
    W32(c.ecx, c.eax);  // 00516F72 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00516F79);  // 00516F74 call 0x0011A910
    Push(c, 0x40400000u);  // 00516F79 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00516F83);  // 00516F7E call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00516F83 add esp, 0x1C
    return Ret(c);  // 00516F86 ret
}

// BroLvl_kasserine_pass_SpawnHawkinsDriver (0051D750): calls BroLvl_kasserine_pass_SpawnLevelJeep, the script interface's GScr_GetEntArray ("hawkins1"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_kasspass_CheckWeaponFlash ("tag_driver"), Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0 ("tag_driver"); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_SpawnHawkinsDriver(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0051D750 push 0xFFFFFFFF
    Push(c, 0x348686u);  // 0051D752 push 0x348686
    c.eax = R32(c.fs_base);  // 0051D757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051D75D push eax
    W32(c.fs_base, c.esp);  // 0051D75E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0051D765 sub esp, 0x0C
    Push(c, c.esi);  // 0051D768 push esi
    CallAt(c, 0x004FC1D0, 0x0051D76E);  // 0051D769 call 0x004FC1D0
    Push(c, 0x801CC4u);  // 0051D76E push 0x801CC4
    c.ecx = c.esp + 0xCu;  // 0051D773 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0051D77C);  // 0051D777 call 0x0011EB50
    Push(c, 0x0u);  // 0051D77C push 0x00
    Push(c, 0x0u);  // 0051D77E push 0x00
    Push(c, 0x0u);  // 0051D780 push 0x00
    c.eax = c.esp + 0x14u;  // 0051D782 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0051D786 push 0xD786B4C
    Push(c, c.eax);  // 0051D78B push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0051D78C mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0051D79A);  // 0051D794 call [0x009221C4]
    Push(c, 0x0u);  // 0051D79A push 0x00
    Push(c, c.eax);  // 0051D79C push eax
    CallAt(c, R32(0x922520u), 0x0051D7A3);  // 0051D79D call [0x00922520]
    c.ecx = R32(0x921DBCu);  // 0051D7A3 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x880u, c.eax);  // 0051D7A9 mov [ecx+0x880], eax
    c.esp = c.esp + 0x1Cu;  // 0051D7AF add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 0051D7B2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0051D7B6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051D7C3);  // 0051D7BE call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0051D7C3 mov edx, [0x00921DBC]
    Push(c, 0x7F6000u);  // 0051D7C9 push 0x7F6000
    Push(c, c.ecx);  // 0051D7CE push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0051D7CF mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0051D7D5 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0051D7D7 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0051D7DB mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0051D7E2);  // 0051D7DD call 0x0011E750
    c.edx = R32(0x921DBCu);  // 0051D7E2 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 0051D7E8 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0051D7EE push 0x00
    Push(c, c.eax);  // 0051D7F0 push eax
    CallAt(c, R32(0x92255Cu), 0x0051D7F7);  // 0051D7F1 call [0x0092255C]
    c.eax = R32(0x921DBCu);  // 0051D7F7 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 0051D7FC mov eax, [eax+0x880]
    Push(c, c.eax);  // 0051D802 push eax
    CallAt(c, 0x0011DB20, 0x0051D808);  // 0051D803 call 0x0011DB20
    c.esi = c.eax;  // 0051D808 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0051D80A add esp, 0x14
    if (c.esi == 0) {  // 0051D80F jnz 0x0051D816
        c.esi = 0x922E94u;  // 0051D811 mov esi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051D816 push 0x65A4B507
    c.ecx = c.esi;  // 0051D81B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0051D822);  // 0051D81D call 0x0011DB70
    if (c.eax == 0) {  // 0051D824 jnz 0x0051D838
        c.eax = R32(0x922EB4u);  // 0051D826 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D82B push eax
        Push(c, 0x65A4B507u);  // 0051D82C push 0x65A4B507
        c.ecx = c.esi;  // 0051D831 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0051D838);  // 0051D833 call 0x0011EA10
    }
    W32(c.eax, 0xB1319281u);  // 0051D838 mov dword ptr [eax], 0xB1319281
    c.ecx = R32(0x921DBCu);  // 0051D83E mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x898u);  // 0051D844 mov eax, [ecx+0x898]
    Push(c, c.eax);  // 0051D84A push eax
    CallAt(c, 0x0011DB20, 0x0051D850);  // 0051D84B call 0x0011DB20
    c.esi = c.eax;  // 0051D850 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0051D852 add esp, 0x04
    if (c.esi == 0) {  // 0051D857 jnz 0x0051D85E
        c.esi = 0x922E94u;  // 0051D859 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051D85E push 0xF895A04C
    c.ecx = c.esi;  // 0051D863 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0051D86A);  // 0051D865 call 0x0011DB70
    if (c.eax == 0) {  // 0051D86C jnz 0x0051D880
        c.eax = R32(0x922EB4u);  // 0051D86E mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D873 push eax
        Push(c, 0xF895A04Cu);  // 0051D874 push 0xF895A04C
        c.ecx = c.esi;  // 0051D879 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0051D880);  // 0051D87B call 0x0011EA10
    }
    Push(c, c.ecx);  // 0051D880 push ecx
    c.ecx = c.esp;  // 0051D881 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0051D883 mov [esp+0x0C], esp
    Push(c, 0x7F5C28u);  // 0051D887 push 0x7F5C28
    W32(c.eax, 0x351DE5u);  // 0051D88C mov dword ptr [eax], 0x351DE5
    CallAt(c, 0x0011EB50, 0x0051D897);  // 0051D892 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0051D897 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 0051D89D push ecx
    c.ecx = R32(c.edx + 0x898u);  // 0051D89E mov ecx, [edx+0x898]
    c.eax = c.esp;  // 0051D8A4 mov eax, esp
    W32(c.eax, c.ecx);  // 0051D8A6 mov [eax], ecx
    c.edx = R32(0x921DBCu);  // 0051D8A8 mov edx, [0x00921DBC]
    W32(c.esp + 0x10u, c.esp);  // 0051D8AE mov [esp+0x10], esp
    Push(c, c.ecx);  // 0051D8B2 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0051D8B3 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0051D8B9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0051D8BB mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0051D8BF mov [eax], ecx
    CallAt(c, 0x004EB0E0, 0x0051D8C6);  // 0051D8C1 call 0x004EB0E0
    c.esp = c.esp + 0xCu;  // 0051D8C6 add esp, 0x0C
    Push(c, 0x7F5C28u);  // 0051D8C9 push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 0051D8CE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0051D8D7);  // 0051D8D2 call 0x0011EB50
    c.edx = c.esp + 0x7u;  // 0051D8D7 lea edx, [esp+0x07]
    Push(c, c.edx);  // 0051D8DB push edx
    Push(c, c.eax);  // 0051D8DC push eax
    c.eax = R32(0x921DBCu);  // 0051D8DD mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x880u);  // 0051D8E2 mov edx, [eax+0x880]
    c.ecx = c.eax + 0x898u;  // 0051D8E8 lea ecx, [eax+0x898]
    Push(c, c.ecx);  // 0051D8EE push ecx
    Push(c, c.ecx);  // 0051D8EF push ecx
    c.ecx = c.esp;  // 0051D8F0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0051D8F2 mov [esp+0x18], esp
    Push(c, 0x51CD30u);  // 0051D8F6 push 0x51CD30
    Push(c, 0x0u);  // 0051D8FB push 0x00
    Push(c, 0x0u);  // 0051D8FD push 0x00
    Push(c, 0x0u);  // 0051D8FF push 0x00
    Push(c, 0x0u);  // 0051D901 push 0x00
    W32(c.esp + 0x3Cu, 0x1u);  // 0051D903 mov dword ptr [esp+0x3C], 0x01
    W8(c.esp + 0x2Bu, uint8_t(0x0u));  // 0051D90B mov byte ptr [esp+0x2B], 0x00
    W32(c.ecx, c.edx);  // 0051D910 mov [ecx], edx
    CallAt(c, 0x0052C9B0, 0x0051D917);  // 0051D912 call 0x0052C9B0
    c.esp = c.esp + 0x24u;  // 0051D917 add esp, 0x24
    c.ecx = c.esp + 0xCu;  // 0051D91A lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0051D91E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051D92B);  // 0051D926 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0051D92B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0051D92F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0051D936 pop esi
    c.esp = c.esp + 0x18u;  // 0051D937 add esp, 0x18
    return Ret(c);  // 0051D93A ret
}

// BroLvl_kasspass_GetEntArray_DynArray_Resize_event2_wounded_51E400 (0051E400): calls Scr_GetEntArray ("event2_wounded"), DynArray_Resize, ScrField_hce29c482, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_Free; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_prologue_GetEntArray_DynArray_Resize_event2_wounded, 0x00433940, of PROLOGUE)
void BroLvl_kasspass_GetEntArray_DynArray_Resize_event2_wounded_51E400(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0051E400 push 0xFFFFFFFF
    Push(c, 0x34873Cu);  // 0051E402 push 0x34873C
    c.eax = R32(c.fs_base);  // 0051E407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051E40D push eax
    W32(c.fs_base, c.esp);  // 0051E40E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0051E415 sub esp, 0x10
    Push(c, c.ebx);  // 0051E418 push ebx
    Push(c, c.ebp);  // 0051E419 push ebp
    c.ebp = 0u;  // 0051E41A xor ebp, ebp
    Push(c, c.esi);  // 0051E41C push esi
    Push(c, c.edi);  // 0051E41D push edi
    W32(c.esp + 0x14u, c.ebp);  // 0051E41E mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0051E422 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0051E426 mov [esp+0x1C], ebp
    Push(c, 0x7F66BCu);  // 0051E42A push 0x7F66BC
    c.ecx = c.esp + 0x14u;  // 0051E42F lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0051E433 mov [esp+0x2C], ebp
    CallAt(c, 0x0011EB50, 0x0051E43C);  // 0051E437 call 0x0011EB50
    Push(c, c.ebp);  // 0051E43C push ebp
    c.ecx = c.esp + 0x18u;  // 0051E43D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051E441 push ecx
    c.eax = 0xD786B4Cu;  // 0051E442 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0051E447 push eax
    c.edx = c.esp + 0x1Cu;  // 0051E448 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051E44C push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0051E44D mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x0051E457);  // 0051E452 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0051E457 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0051E45A lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0051E45E mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0051E468);  // 0051E463 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0051E468 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0051E46C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0051E470 setnle al
    if (c.eax == c.ebp) goto loc_0051E541;  // 0051E475 jz 0x0051E541
    c.esi = 0x1u;  // 0051E47B mov esi, 0x01
loc_0051E480:
    c.edi = c.esi - 0x1u;  // 0051E480 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 0051E485 jnb 0x0051E48F
        c.eax = R32(c.esp + 0x14u);  // 0051E487 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 0051E48B add eax, ebp
        goto loc_0051E4A4;  // 0051E48D jmp 0x0051E4A4
    }
    c.ecx = c.esi + 0x3u;  // 0051E48F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0051E492 push ecx
    Push(c, c.esi);  // 0051E493 push esi
    c.ecx = c.esp + 0x1Cu;  // 0051E494 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0051E49D);  // 0051E498 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0051E49D mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 0051E4A1 lea eax, [edx+ebp*1]
loc_0051E4A4:
    c.eax = R32(c.eax);  // 0051E4A4 mov eax, [eax]
    Push(c, c.ecx);  // 0051E4A6 push ecx
    c.ecx = c.esp;  // 0051E4A7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0051E4A9 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0051E4AD mov [ecx], eax
    CallAt(c, 0x0018F890, 0x0051E4B4);  // 0051E4AF call 0x0018F890
    c.ebx = c.eax;  // 0051E4B4 mov ebx, eax
    c.eax = R32(c.esp + 0x20u);  // 0051E4B6 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0051E4BA add esp, 0x04
    if (c.edi < c.eax) {  // 0051E4BF jnb 0x0051E4CA
        c.ecx = R32(c.esp + 0x14u);  // 0051E4C1 mov ecx, [esp+0x14]
        c.eax = c.ecx + c.ebp * 1;  // 0051E4C5 lea eax, [ecx+ebp*1]
        goto loc_0051E4DE;  // 0051E4C8 jmp 0x0051E4DE
    }
    c.edx = c.esi + 0x3u;  // 0051E4CA lea edx, [esi+0x03]
    Push(c, c.edx);  // 0051E4CD push edx
    Push(c, c.esi);  // 0051E4CE push esi
    c.ecx = c.esp + 0x1Cu;  // 0051E4CF lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0051E4D8);  // 0051E4D3 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0051E4D8 mov eax, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 0051E4DC add eax, ebp
loc_0051E4DE:
    c.edi = R32(c.eax);  // 0051E4DE mov edi, [eax]
    Push(c, 0x10u);  // 0051E4E0 push 0x10
    CallAt(c, R32(0x922928u), 0x0051E4E8);  // 0051E4E2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051E4E8 add esp, 0x04
    if (c.eax != 0) {  // 0051E4ED jz 0x0051E506
        W32(c.eax, 0x7F4A1Cu);  // 0051E4EF mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x51C390u);  // 0051E4F5 mov dword ptr [eax+0x04], 0x51C390
        W32(c.eax + 0x8u, c.edi);  // 0051E4FC mov [eax+0x08], edi
        c.ecx = R32(c.ebx);  // 0051E4FF mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 0051E501 mov [eax+0x0C], ecx
        goto loc_0051E508;  // 0051E504 jmp 0x0051E508
    }
    c.eax = 0u;  // 0051E506 xor eax, eax
loc_0051E508:
    Push(c, 0x0u);  // 0051E508 push 0x00
    Push(c, c.eax);  // 0051E50A push eax
    Push(c, c.edi);  // 0051E50B push edi
    Push(c, 0x0u);  // 0051E50C push 0x00
    Push(c, 0x0u);  // 0051E50E push 0x00
    Push(c, 0x0u);  // 0051E510 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051E518);  // 0051E512 call [0x0092216C]
    Push(c, 0x3F000000u);  // 0051E518 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0051E522);  // 0051E51D call 0x0011E4F0
    c.ecx = R32(c.esp + 0x38u);  // 0051E522 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 0051E526 add esp, 0x1C
    c.esi = c.esi + 1u;  // 0051E529 inc esi
    c.eax = 0u;  // 0051E52A xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0051E52C add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0051E52F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0051E534 setl al
    if (c.eax != 0) goto loc_0051E480;  // 0051E539 jnz 0x0051E480
    c.ebp = 0u;  // 0051E53F xor ebp, ebp
loc_0051E541:
    c.eax = R32(c.esp + 0x14u);  // 0051E541 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0051E547 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 0051E54F jz 0x0051E55A
        Push(c, c.eax);  // 0051E551 push eax
        CallAt(c, 0x002F5E10, 0x0051E557);  // 0051E552 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0051E557 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0051E55A mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0051E55E pop edi
    c.esi = Pop(c);  // 0051E55F pop esi
    c.ebp = Pop(c);  // 0051E560 pop ebp
    W32(c.fs_base, c.ecx);  // 0051E561 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051E568 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0051E569 add esp, 0x1C
    return Ret(c);  // 0051E56C ret
}

// BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait_GetFriendlyChainNode_event_8_gooo (005202E0): calls BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait, BroScr_GetFriendlyChainNode ("event_8_gooo"), the script interface's GScr_SetGoalNode, BroLvl_kasserine_pass_Event5Fences_2, 0x5085A0, BroLvl_kasserine_pass_SpawnEvent2Stuarts_2, the script interface's GScr_SetGoalEntity, BroLvl_kasserine_pass_SpawnHawkinsDriver, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait_GetFriendlyChainNode_event_8_gooo(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 005202E0 mov eax, [0x00921DBC]
    c.esp = c.esp - 0x8u;  // 005202E5 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005202EA push esi
    if (ua != 0) {  // 005202EB jz 0x005202F2
        c.ecx = c.eax + 0x4u;  // 005202ED lea ecx, [eax+0x04]
        goto loc_005202F4;  // 005202F0 jmp 0x005202F4
    }
    c.ecx = 0u;  // 005202F2 xor ecx, ecx
loc_005202F4:
    Push(c, c.ecx);  // 005202F4 push ecx
    W32(c.esp + 0x8u, c.esp);  // 005202F5 mov [esp+0x08], esp
    c.ecx = R32(c.ecx);  // 005202F9 mov ecx, [ecx]
    c.eax = c.esp;  // 005202FB mov eax, esp
    W32(c.eax, c.ecx);  // 005202FD mov [eax], ecx
    CallAt(c, 0x004EEFF0, 0x00520304);  // 005202FF call 0x004EEFF0
    c.ecx = c.esp;  // 00520304 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00520306 mov [esp+0x0C], esp
    Push(c, 0x801D28u);  // 0052030A push 0x801D28
    CallAt(c, 0x0011EB50, 0x00520314);  // 0052030F call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00520314 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00520318 push edx
    CallAt(c, 0x001AA3B0, 0x0052031E);  // 00520319 call 0x001AA3B0
    c.ecx = R32(0x921DD0u);  // 0052031E mov ecx, [0x00921DD0]
    c.eax = c.esp + 0xCu;  // 00520324 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00520328 push eax
    Push(c, c.ecx);  // 00520329 push ecx
    CallAt(c, R32(0x922618u), 0x00520330);  // 0052032A call [0x00922618]
    CallAt(c, 0x00508310, 0x00520335);  // 00520330 call 0x00508310
    CallAt(c, 0x005085A0, 0x0052033A);  // 00520335 call 0x005085A0
    CallAt(c, 0x004FDA70, 0x0052033F);  // 0052033A call 0x004FDA70
    c.edx = R32(0x921DD0u);  // 0052033F mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 00520345 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 0052034A mov ecx, [eax+0x974]
    Push(c, c.edx);  // 00520350 push edx
    Push(c, c.ecx);  // 00520351 push ecx
    CallAt(c, R32(0x92268Cu), 0x00520358);  // 00520352 call [0x0092268C]
    c.esp = c.esp + 0x18u;  // 00520358 add esp, 0x18
    CallAt(c, 0x0051D750, 0x00520360);  // 0052035B call 0x0051D750
    c.eax = R32(0x921DBCu);  // 00520360 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00520367 jz 0x0052036E
        c.eax = c.eax + 0x4u;  // 00520369 add eax, 0x04
        goto loc_00520370;  // 0052036C jmp 0x00520370
    }
    c.eax = 0u;  // 0052036E xor eax, eax
loc_00520370:
    c.esi = R32(c.eax);  // 00520370 mov esi, [eax]
    Push(c, 0xCu);  // 00520372 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052037A);  // 00520374 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052037A add esp, 0x04
    if (c.eax != 0) {  // 0052037F jz 0x00520393
        W32(c.eax, 0x7F5BA0u);  // 00520381 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2240u);  // 00520387 mov dword ptr [eax+0x04], 0x4F2240
        W32(c.eax + 0x8u, c.esi);  // 0052038E mov [eax+0x08], esi
        goto loc_00520395;  // 00520391 jmp 0x00520395
    }
    c.eax = 0u;  // 00520393 xor eax, eax
loc_00520395:
    Push(c, 0x0u);  // 00520395 push 0x00
    Push(c, c.eax);  // 00520397 push eax
    Push(c, c.esi);  // 00520398 push esi
    Push(c, 0x0u);  // 00520399 push 0x00
    Push(c, 0x0u);  // 0052039B push 0x00
    Push(c, 0x0u);  // 0052039D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005203A5);  // 0052039F call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005203A5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005203AA add esp, 0x18
    if (c.eax != 0) {  // 005203AF jz 0x005203B6
        c.eax = c.eax + 0x4u;  // 005203B1 add eax, 0x04
        goto loc_005203B8;  // 005203B4 jmp 0x005203B8
    }
    c.eax = 0u;  // 005203B6 xor eax, eax
loc_005203B8:
    c.esi = R32(c.eax);  // 005203B8 mov esi, [eax]
    Push(c, 0xCu);  // 005203BA push 0x0C
    CallAt(c, R32(0x922928u), 0x005203C2);  // 005203BC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005203C2 add esp, 0x04
    if (c.eax != 0) {  // 005203C7 jz 0x005203DB
        W32(c.eax, 0x7F5BA0u);  // 005203C9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5044D0u);  // 005203CF mov dword ptr [eax+0x04], 0x5044D0
        W32(c.eax + 0x8u, c.esi);  // 005203D6 mov [eax+0x08], esi
        goto loc_005203DD;  // 005203D9 jmp 0x005203DD
    }
    c.eax = 0u;  // 005203DB xor eax, eax
loc_005203DD:
    Push(c, 0x0u);  // 005203DD push 0x00
    Push(c, c.eax);  // 005203DF push eax
    Push(c, c.esi);  // 005203E0 push esi
    Push(c, 0x0u);  // 005203E1 push 0x00
    Push(c, 0x0u);  // 005203E3 push 0x00
    Push(c, 0x0u);  // 005203E5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005203ED);  // 005203E7 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005203ED mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005203F2 add esp, 0x18
    if (c.eax != 0) {  // 005203F7 jz 0x005203FE
        c.eax = c.eax + 0x4u;  // 005203F9 add eax, 0x04
        goto loc_00520400;  // 005203FC jmp 0x00520400
    }
    c.eax = 0u;  // 005203FE xor eax, eax
loc_00520400:
    c.esi = R32(c.eax);  // 00520400 mov esi, [eax]
    Push(c, 0xCu);  // 00520402 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052040A);  // 00520404 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052040A add esp, 0x04
    if (c.eax != 0) {  // 0052040F jz 0x00520423
        W32(c.eax, 0x7F5BA0u);  // 00520411 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 00520417 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.esi);  // 0052041E mov [eax+0x08], esi
        goto loc_00520425;  // 00520421 jmp 0x00520425
    }
    c.eax = 0u;  // 00520423 xor eax, eax
loc_00520425:
    Push(c, 0x0u);  // 00520425 push 0x00
    Push(c, c.eax);  // 00520427 push eax
    Push(c, c.esi);  // 00520428 push esi
    Push(c, 0x0u);  // 00520429 push 0x00
    Push(c, 0x0u);  // 0052042B push 0x00
    Push(c, 0x0u);  // 0052042D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00520435);  // 0052042F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00520435 add esp, 0x18
    c.esi = Pop(c);  // 00520438 pop esi
    c.esp = c.esp + 0x8u;  // 00520439 add esp, 0x08
    return Ret(c);  // 0052043C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F1D00) { decomp::BroLvl_kasspass_GetTagOrigin_Spawn_tag_flash(ctx); }
DECOMP_FUNC(004F1F00) { decomp::Bro_kasserine_pass_ev6__SniperKillPlayer(ctx); }
DECOMP_FUNC(004F37C9) { decomp::BroLvl_kasspass_LocationalTraceSurface_Distance_fire_trail_rocket_p38(ctx); }
DECOMP_FUNC(004F5BE0) { decomp::BroLvl_kasserine_pass_Event4SecondMgNest(ctx); }
DECOMP_FUNC(004F6D20) { decomp::BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_Howitzer_m2a1(ctx); }
DECOMP_FUNC(004FF800) { decomp::BroLvl_kasspass_Start_TurretStutterCall(ctx); }
DECOMP_FUNC(005032F0) { decomp::BroLvl_kasserine_pass_StopPacifism(ctx); }
DECOMP_FUNC(00503600) { decomp::BroLvl_kasserine_pass_SniperJeep(ctx); }
DECOMP_FUNC(00503E50) { decomp::BroLvl_kasspass_DynArray_Resize_Vehicle_SetSpeed(ctx); }
DECOMP_FUNC(005045D0) { decomp::BroLvl_kasspass_GetEntArray_Vehicle_Clear200_e5_panzeriv_1(ctx); }
DECOMP_FUNC(00506E90) { decomp::BroLvl_kasspass_EndOn_ScrIface_Jump9E8_tag_driver(ctx); }
DECOMP_FUNC(0050B9C0) { decomp::BroLvl_kasspass_WaitTill_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(0050D0C0) { decomp::BroLvl_kasspass_Start_pass_Event4EscortObjective(ctx); }
DECOMP_FUNC(00510AD0) { decomp::BroLvl_kasspass_SetEntFlag4000000_Delete_e4_convoy_0(ctx); }
DECOMP_FUNC(00516E30) { decomp::BroLvl_kasspass_pass_ObjectivesMeetCommander_pass_WaitOnObject_4FB4F0(ctx); }
DECOMP_FUNC(0051D750) { decomp::BroLvl_kasserine_pass_SpawnHawkinsDriver(ctx); }
DECOMP_FUNC(0051E400) { decomp::BroLvl_kasspass_GetEntArray_DynArray_Resize_event2_wounded_51E400(ctx); }
DECOMP_FUNC(005202E0) { decomp::BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait_GetFriendlyChainNode_event_8_gooo(ctx); }
