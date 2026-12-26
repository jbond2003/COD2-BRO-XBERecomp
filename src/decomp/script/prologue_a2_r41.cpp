// script / PROLOGUE mission section, agent 2 round 41: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_Event4FlakFireFx (0041E060): calls the script interface's GScr_GetEntArray ("event4_flak_fire_effect_and_sound"), the script interface's GScr_GetEntArray ("event4_flak_fire_effect_and_sound2"), the script interface's GScr_GetEntArray ("event4_flak_fire_effect_and_sound3"), the script interface's GScr_GetEntArray ("event4_flak_fire_effect_and_sound4"), Scr_Wait, the script interface's GScr_PlayLoopSound ("Event4_Flak_Fire"), Scr_WaitTill, Scr_Wait, the script interface's GScr_StopSound, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_Delete (4 times); in an SEH frame, its script strings released
void BroLvl_prologue_Event4FlakFireFx(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041E060 push 0xFFFFFFFF
    Push(c, 0x33B3ACu);  // 0041E062 push 0x33B3AC
    c.eax = R32(c.fs_base);  // 0041E067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041E06D push eax
    W32(c.fs_base, c.esp);  // 0041E06E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0041E075 sub esp, 0x10
    Push(c, c.ebx);  // 0041E078 push ebx
    Push(c, c.ebp);  // 0041E079 push ebp
    Push(c, c.esi);  // 0041E07A push esi
    Push(c, c.edi);  // 0041E07B push edi
    Push(c, 0x7F503Cu);  // 0041E07C push 0x7F503C
    c.ecx = c.esp + 0x14u;  // 0041E081 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0041E08A);  // 0041E085 call 0x0011EB50
    Push(c, 0x0u);  // 0041E08A push 0x00
    Push(c, 0x0u);  // 0041E08C push 0x00
    Push(c, 0x0u);  // 0041E08E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0041E090 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0041E094 push 0xD786B4C
    Push(c, c.eax);  // 0041E099 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0041E09A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0041E0A8);  // 0041E0A2 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0041E0A8 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0041E0AB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0041E0AE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0041E0B2 mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 0041E0B4 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E0BD);  // 0041E0B8 call 0x0011D640
    Push(c, 0x7F5018u);  // 0041E0BD push 0x7F5018
    c.ecx = c.esp + 0x14u;  // 0041E0C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0041E0CB);  // 0041E0C6 call 0x0011EB50
    Push(c, 0x0u);  // 0041E0CB push 0x00
    Push(c, 0x0u);  // 0041E0CD push 0x00
    Push(c, 0x0u);  // 0041E0CF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0041E0D1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0041E0D5 push 0xD786B4C
    Push(c, c.ecx);  // 0041E0DA push ecx
    W32(c.esp + 0x3Cu, 0x1u);  // 0041E0DB mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0041E0E9);  // 0041E0E3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041E0E9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0041E0EC lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0041E0F0 mov ebx, eax
    W32(c.esp + 0x28u, c.edi);  // 0041E0F2 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E0FB);  // 0041E0F6 call 0x0011D640
    Push(c, 0x7F4FF4u);  // 0041E0FB push 0x7F4FF4
    c.ecx = c.esp + 0x14u;  // 0041E100 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0041E109);  // 0041E104 call 0x0011EB50
    Push(c, 0x0u);  // 0041E109 push 0x00
    Push(c, 0x0u);  // 0041E10B push 0x00
    Push(c, 0x0u);  // 0041E10D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0041E10F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0041E113 push 0xD786B4C
    Push(c, c.edx);  // 0041E118 push edx
    W32(c.esp + 0x3Cu, 0x2u);  // 0041E119 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0041E127);  // 0041E121 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041E127 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0041E12A lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0041E12E mov ebp, eax
    W32(c.esp + 0x28u, c.edi);  // 0041E130 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E139);  // 0041E134 call 0x0011D640
    Push(c, 0x7F4FD0u);  // 0041E139 push 0x7F4FD0
    c.ecx = c.esp + 0x18u;  // 0041E13E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E147);  // 0041E142 call 0x0011EB50
    Push(c, 0x0u);  // 0041E147 push 0x00
    Push(c, 0x0u);  // 0041E149 push 0x00
    Push(c, 0x0u);  // 0041E14B push 0x00
    c.eax = c.esp + 0x20u;  // 0041E14D lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0041E151 push 0xD786B4C
    Push(c, c.eax);  // 0041E156 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 0041E157 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0041E165);  // 0041E15F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041E165 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E168 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0041E16C mov [esp+0x10], eax
    W32(c.esp + 0x28u, c.edi);  // 0041E170 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E179);  // 0041E174 call 0x0011D640
    Push(c, 0x4114CCCDu);  // 0041E179 push 0x4114CCCD
    CallAt(c, 0x0011E4F0, 0x0041E183);  // 0041E17E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E183 add esp, 0x04
    Push(c, 0x7F4FBCu);  // 0041E186 push 0x7F4FBC
    c.ecx = c.esp + 0x18u;  // 0041E18B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E194);  // 0041E18F call 0x0011EB50
    W32(c.esp + 0x28u, 0x4u);  // 0041E194 mov dword ptr [esp+0x28], 0x04
    Push(c, 0x0u);  // 0041E19C push 0x00
    Push(c, 0x0u);  // 0041E19E push 0x00
    Push(c, 0x25635B90u);  // 0041E1A0 push 0x25635B90
    c.ecx = c.esp + 0x20u;  // 0041E1A5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0041E1A9 push ecx
    Push(c, c.esi);  // 0041E1AA push esi
    CallAt(c, R32(0x9221E4u), 0x0041E1B1);  // 0041E1AB call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0041E1B1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E1B4 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 0041E1B8 mov [esp+0x1C], eax
    W32(c.esp + 0x28u, c.edi);  // 0041E1BC mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E1C5);  // 0041E1C0 call 0x0011D640
    c.eax = 0x25635B90u;  // 0041E1C5 mov eax, 0x25635B90
    Push(c, c.eax);  // 0041E1CA push eax
    Push(c, c.ecx);  // 0041E1CB push ecx
    c.eax = c.esp;  // 0041E1CC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0041E1CE mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0041E1D2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041E1D9);  // 0041E1D4 call 0x0011E570
    Push(c, 0x40000000u);  // 0041E1D9 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0041E1E3);  // 0041E1DE call 0x0011E4F0
    c.edx = R32(c.esp + 0x28u);  // 0041E1E3 mov edx, [esp+0x28]
    Push(c, c.edx);  // 0041E1E7 push edx
    CallAt(c, R32(0x9221ECu), 0x0041E1EE);  // 0041E1E8 call [0x009221EC]
    c.esp = c.esp + 0x10u;  // 0041E1EE add esp, 0x10
    Push(c, 0x7F4FACu);  // 0041E1F1 push 0x7F4FAC
    c.ecx = c.esp + 0x18u;  // 0041E1F6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E1FF);  // 0041E1FA call 0x0011EB50
    Push(c, 0x0u);  // 0041E1FF push 0x00
    Push(c, 0x0u);  // 0041E201 push 0x00
    Push(c, 0x0u);  // 0041E203 push 0x00
    c.eax = c.esp + 0x20u;  // 0041E205 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0041E209 push eax
    Push(c, c.esi);  // 0041E20A push esi
    W32(c.esp + 0x3Cu, 0x5u);  // 0041E20B mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221DCu), 0x0041E219);  // 0041E213 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E219 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E21C lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0041E220 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E229);  // 0041E224 call 0x0011D640
    Push(c, 0x3E800000u);  // 0041E229 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0041E233);  // 0041E22E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E233 add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041E236 push 0x7F4FAC
    c.ecx = c.esp + 0x18u;  // 0041E23B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E244);  // 0041E23F call 0x0011EB50
    Push(c, 0x0u);  // 0041E244 push 0x00
    Push(c, 0x0u);  // 0041E246 push 0x00
    Push(c, 0x0u);  // 0041E248 push 0x00
    c.ecx = c.esp + 0x20u;  // 0041E24A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0041E24E push ecx
    Push(c, c.ebx);  // 0041E24F push ebx
    W32(c.esp + 0x3Cu, 0x6u);  // 0041E250 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9221DCu), 0x0041E25E);  // 0041E258 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E25E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E261 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0041E265 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E26E);  // 0041E269 call 0x0011D640
    Push(c, 0x3E800000u);  // 0041E26E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0041E278);  // 0041E273 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E278 add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041E27B push 0x7F4FAC
    c.ecx = c.esp + 0x18u;  // 0041E280 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E289);  // 0041E284 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0041E289 mov eax, [esp+0x10]
    Push(c, 0x0u);  // 0041E28D push 0x00
    Push(c, 0x0u);  // 0041E28F push 0x00
    Push(c, 0x0u);  // 0041E291 push 0x00
    c.edx = c.esp + 0x20u;  // 0041E293 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0041E297 push edx
    Push(c, c.eax);  // 0041E298 push eax
    W32(c.esp + 0x3Cu, 0x7u);  // 0041E299 mov dword ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221DCu), 0x0041E2A7);  // 0041E2A1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E2A7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E2AA lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0041E2AE mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E2B7);  // 0041E2B2 call 0x0011D640
    Push(c, 0x3F000000u);  // 0041E2B7 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0041E2C1);  // 0041E2BC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E2C1 add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041E2C4 push 0x7F4FAC
    c.ecx = c.esp + 0x18u;  // 0041E2C9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E2D2);  // 0041E2CD call 0x0011EB50
    Push(c, 0x0u);  // 0041E2D2 push 0x00
    Push(c, 0x0u);  // 0041E2D4 push 0x00
    Push(c, 0x0u);  // 0041E2D6 push 0x00
    c.ecx = c.esp + 0x20u;  // 0041E2D8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0041E2DC push ecx
    Push(c, c.esi);  // 0041E2DD push esi
    W32(c.esp + 0x3Cu, 0x8u);  // 0041E2DE mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221DCu), 0x0041E2EC);  // 0041E2E6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E2EC add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E2EF lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0041E2F3 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E2FC);  // 0041E2F7 call 0x0011D640
    Push(c, 0x3F000000u);  // 0041E2FC push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0041E306);  // 0041E301 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E306 add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041E309 push 0x7F4FAC
    c.ecx = c.esp + 0x18u;  // 0041E30E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E317);  // 0041E312 call 0x0011EB50
    Push(c, 0x0u);  // 0041E317 push 0x00
    Push(c, 0x0u);  // 0041E319 push 0x00
    Push(c, 0x0u);  // 0041E31B push 0x00
    c.edx = c.esp + 0x20u;  // 0041E31D lea edx, [esp+0x20]
    Push(c, c.edx);  // 0041E321 push edx
    Push(c, c.ebp);  // 0041E322 push ebp
    W32(c.esp + 0x3Cu, 0x9u);  // 0041E323 mov dword ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221DCu), 0x0041E331);  // 0041E32B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E331 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E334 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0041E338 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E341);  // 0041E33C call 0x0011D640
    Push(c, 0x3E800000u);  // 0041E341 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0041E34B);  // 0041E346 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E34B add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041E34E push 0x7F4FAC
    c.ecx = c.esp + 0x18u;  // 0041E353 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E35C);  // 0041E357 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 0041E35C mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 0041E360 push 0x00
    Push(c, 0x0u);  // 0041E362 push 0x00
    Push(c, 0x0u);  // 0041E364 push 0x00
    c.eax = c.esp + 0x20u;  // 0041E366 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0041E36A push eax
    Push(c, c.ecx);  // 0041E36B push ecx
    W32(c.esp + 0x3Cu, 0xAu);  // 0041E36C mov dword ptr [esp+0x3C], 0x0A
    CallAt(c, R32(0x9221DCu), 0x0041E37A);  // 0041E374 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E37A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E37D lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0041E381 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E38A);  // 0041E385 call 0x0011D640
    Push(c, 0x3F000000u);  // 0041E38A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0041E394);  // 0041E38F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E394 add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041E397 push 0x7F4FAC
    c.ecx = c.esp + 0x18u;  // 0041E39C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E3A5);  // 0041E3A0 call 0x0011EB50
    Push(c, 0x0u);  // 0041E3A5 push 0x00
    Push(c, 0x0u);  // 0041E3A7 push 0x00
    Push(c, 0x0u);  // 0041E3A9 push 0x00
    c.edx = c.esp + 0x20u;  // 0041E3AB lea edx, [esp+0x20]
    Push(c, c.edx);  // 0041E3AF push edx
    Push(c, c.ebx);  // 0041E3B0 push ebx
    W32(c.esp + 0x3Cu, 0xBu);  // 0041E3B1 mov dword ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221DCu), 0x0041E3BF);  // 0041E3B9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E3BF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E3C2 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0041E3C6 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E3CF);  // 0041E3CA call 0x0011D640
    Push(c, 0x3F000000u);  // 0041E3CF push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0041E3D9);  // 0041E3D4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E3D9 add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041E3DC push 0x7F4FAC
    c.ecx = c.esp + 0x18u;  // 0041E3E1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041E3EA);  // 0041E3E5 call 0x0011EB50
    Push(c, 0x0u);  // 0041E3EA push 0x00
    Push(c, 0x0u);  // 0041E3EC push 0x00
    Push(c, 0x0u);  // 0041E3EE push 0x00
    c.eax = c.esp + 0x20u;  // 0041E3F0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0041E3F4 push eax
    Push(c, c.esi);  // 0041E3F5 push esi
    W32(c.esp + 0x3Cu, 0xCu);  // 0041E3F6 mov dword ptr [esp+0x3C], 0x0C
    CallAt(c, R32(0x9221DCu), 0x0041E404);  // 0041E3FE call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E404 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E407 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0041E40B mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E414);  // 0041E40F call 0x0011D640
    Push(c, 0x3E800000u);  // 0041E414 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0041E41E);  // 0041E419 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E41E add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041E421 push 0x7F4FAC
    c.ecx = c.esp + 0x1Cu;  // 0041E426 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0041E42F);  // 0041E42A call 0x0011EB50
    Push(c, 0x0u);  // 0041E42F push 0x00
    Push(c, 0x0u);  // 0041E431 push 0x00
    Push(c, 0x0u);  // 0041E433 push 0x00
    c.ecx = c.esp + 0x24u;  // 0041E435 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0041E439 push ecx
    Push(c, c.ebp);  // 0041E43A push ebp
    W32(c.esp + 0x3Cu, 0xDu);  // 0041E43B mov dword ptr [esp+0x3C], 0x0D
    CallAt(c, R32(0x9221DCu), 0x0041E449);  // 0041E443 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E449 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0041E44C lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 0041E450 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0041E459);  // 0041E454 call 0x0011D640
    Push(c, 0x40A00000u);  // 0041E459 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0041E463);  // 0041E45E call 0x0011E4F0
    Push(c, c.esi);  // 0041E463 push esi
    CallAt(c, R32(0x922540u), 0x0041E46A);  // 0041E464 call [0x00922540]
    Push(c, c.ebx);  // 0041E46A push ebx
    CallAt(c, R32(0x922540u), 0x0041E471);  // 0041E46B call [0x00922540]
    Push(c, c.ebp);  // 0041E471 push ebp
    CallAt(c, R32(0x922540u), 0x0041E478);  // 0041E472 call [0x00922540]
    c.edx = R32(c.esp + 0x20u);  // 0041E478 mov edx, [esp+0x20]
    Push(c, c.edx);  // 0041E47C push edx
    CallAt(c, R32(0x922540u), 0x0041E483);  // 0041E47D call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 0041E483 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 0041E487 add esp, 0x14
    c.edi = Pop(c);  // 0041E48A pop edi
    c.esi = Pop(c);  // 0041E48B pop esi
    c.ebp = Pop(c);  // 0041E48C pop ebp
    W32(c.fs_base, c.ecx);  // 0041E48D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0041E494 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0041E495 add esp, 0x1C
    return Ret(c);  // 0041E498 ret
}

// BroLvl_prologue_Event1Jeep2Mount (00423B50): calls the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "event1_jeep2_back_spot"), the script interface's GScr_GetNode ("event1_jeep2_driver_spot"), the script interface's GScr_GetNode ("event1_jeep2_passenger_spot"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetTagAngles ("tag_enter_driver", "tag_enter_passenger", "tag_popout"), the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrField_hasweapon ("tag_passenger2", "tag_driver"), BroScr_PutGunInHand, the script interface's GScr_LinkToTagWithOffset ("tag_passenger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x40800000, 0x54E3B2B6, 0x3F800000, 0x408E5187, 0xEBCE156C); sets to 1 the byte +0x60 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_Event1Jeep2Mount(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00423B50 push 0xFFFFFFFF
    Push(c, 0x33B6DBu);  // 00423B52 push 0x33B6DB
    c.eax = R32(c.fs_base);  // 00423B57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00423B5D push eax
    W32(c.fs_base, c.esp);  // 00423B5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00423B65 sub esp, 0x38
    Push(c, c.ebx);  // 00423B68 push ebx
    Push(c, c.ebp);  // 00423B69 push ebp
    Push(c, c.esi);  // 00423B6A push esi
    c.esi = R32(c.esp + 0x58u);  // 00423B6B mov esi, [esp+0x58]
    Push(c, c.edi);  // 00423B6F push edi
    Push(c, 0x40800000u);  // 00423B70 push 0x40800000
    Push(c, c.esi);  // 00423B75 push esi
    CallAt(c, R32(0x922DF4u), 0x00423B7C);  // 00423B76 call [0x00922DF4]
    c.ebx = R32(c.esp + 0x68u);  // 00423B7C mov ebx, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 00423B80 add esp, 0x08
    c.ebp = 0u;  // 00423B83 xor ebp, ebp
    c.ecx = c.esp + 0x14u;  // 00423B85 lea ecx, [esp+0x14]
    Push(c, 0x82DDA8u);  // 00423B89 push 0x82DDA8
    W32(c.esp + 0x14u, c.ebp);  // 00423B8E mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x00423B97);  // 00423B92 call 0x0011EB50
    if (c.ebx == 0x26C750FBu) {  // 00423B9D jnz 0x00423BCF
        Push(c, 0x7F5C94u);  // 00423B9F push 0x7F5C94
        c.ecx = c.esp + 0x64u;  // 00423BA4 lea ecx, [esp+0x64]
        W32(c.esp + 0x54u, c.ebp);  // 00423BA8 mov [esp+0x54], ebp
        CallAt(c, 0x0011EB50, 0x00423BB1);  // 00423BAC call 0x0011EB50
        Push(c, c.ebp);  // 00423BB1 push ebp
        Push(c, c.ebp);  // 00423BB2 push ebp
        c.eax = c.esp + 0x1Cu;  // 00423BB3 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00423BB7 push eax
        c.ecx = c.esp + 0x6Cu;  // 00423BB8 lea ecx, [esp+0x6C]
        Push(c, c.ecx);  // 00423BBC push ecx
        W8(c.esp + 0x60u, uint8_t(0x1u));  // 00423BBD mov byte ptr [esp+0x60], 0x01
        CallAt(c, R32(0x9221CCu), 0x00423BC8);  // 00423BC2 call [0x009221CC]
        W8(c.esp + 0x60u, uint8_t(0x0u));  // 00423BC8 mov byte ptr [esp+0x60], 0x00
        goto loc_00423C3D;  // 00423BCD jmp 0x00423C3D
    }
    if (c.ebx == 0xCC200ADEu) {  // 00423BD5 jnz 0x00423C0B
        Push(c, 0x7F5C78u);  // 00423BD7 push 0x7F5C78
        c.ecx = c.esp + 0x64u;  // 00423BDC lea ecx, [esp+0x64]
        W32(c.esp + 0x54u, 0x2u);  // 00423BE0 mov dword ptr [esp+0x54], 0x02
        CallAt(c, 0x0011EB50, 0x00423BED);  // 00423BE8 call 0x0011EB50
        Push(c, c.ebp);  // 00423BED push ebp
        Push(c, c.ebp);  // 00423BEE push ebp
        c.edx = c.esp + 0x1Cu;  // 00423BEF lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00423BF3 push edx
        c.eax = c.esp + 0x6Cu;  // 00423BF4 lea eax, [esp+0x6C]
        Push(c, c.eax);  // 00423BF8 push eax
        W8(c.esp + 0x60u, uint8_t(0x3u));  // 00423BF9 mov byte ptr [esp+0x60], 0x03
        CallAt(c, R32(0x9221CCu), 0x00423C04);  // 00423BFE call [0x009221CC]
        W8(c.esp + 0x60u, uint8_t(0x2u));  // 00423C04 mov byte ptr [esp+0x60], 0x02
        goto loc_00423C3D;  // 00423C09 jmp 0x00423C3D
    }
    Push(c, 0x7F5C5Cu);  // 00423C0B push 0x7F5C5C
    c.ecx = c.esp + 0x64u;  // 00423C10 lea ecx, [esp+0x64]
    W32(c.esp + 0x54u, 0x4u);  // 00423C14 mov dword ptr [esp+0x54], 0x04
    CallAt(c, 0x0011EB50, 0x00423C21);  // 00423C1C call 0x0011EB50
    Push(c, c.ebp);  // 00423C21 push ebp
    Push(c, c.ebp);  // 00423C22 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00423C23 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00423C27 push ecx
    c.edx = c.esp + 0x6Cu;  // 00423C28 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00423C2C push edx
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 00423C2D mov byte ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9221CCu), 0x00423C38);  // 00423C32 call [0x009221CC]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00423C38 mov byte ptr [esp+0x60], 0x04
loc_00423C3D:
    c.esp = c.esp + 0x10u;  // 00423C3D add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 00423C40 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebp;  // 00423C43 cmovz eax, ebp
    c.ecx = c.esp + 0x60u;  // 00423C46 lea ecx, [esp+0x60]
    W32(c.esp + 0x10u, c.eax);  // 00423C4A mov [esp+0x10], eax
    CallAt(c, 0x0011D640, 0x00423C53);  // 00423C4E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00423C53 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00423C57 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00423C64);  // 00423C5F call 0x0011D640
    c.eax = c.esp + 0x10u;  // 00423C64 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00423C68 push eax
    Push(c, c.esi);  // 00423C69 push esi
    CallAt(c, R32(0x922688u), 0x00423C70);  // 00423C6A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00423C70 add esp, 0x08
    c.eax = 0x32304Cu;  // 00423C73 mov eax, 0x32304C
    Push(c, c.eax);  // 00423C78 push eax
    Push(c, c.ecx);  // 00423C79 push ecx
    c.eax = c.esp;  // 00423C7A mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 00423C7C mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 00423C80 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00423C87);  // 00423C82 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00423C87 add esp, 0x08
    Push(c, c.ebp);  // 00423C8A push ebp
    c.ecx = c.esp + 0x60u;  // 00423C8B lea ecx, [esp+0x60]
    CallAt(c, 0x0011D5D0, 0x00423C94);  // 00423C8F call 0x0011D5D0
    ua = c.ebx; ub = 0xCC200ADEu;
    W32(c.esp + 0x50u, 0x6u);  // 00423C9A mov dword ptr [esp+0x50], 0x06
    if (ua == ub) {  // 00423CA2 jnz 0x00423CBA
        Push(c, 0x7F5C48u);  // 00423CA4 push 0x7F5C48
        c.ecx = c.esp + 0x60u;  // 00423CA9 lea ecx, [esp+0x60]
        CallAt(c, 0x0011DD20, 0x00423CB2);  // 00423CAD call 0x0011DD20
        c.ebp = R32(0x8C58F0u);  // 00423CB2 mov ebp, [0x008C58F0]
        goto loc_00423CF4;  // 00423CB8 jmp 0x00423CF4
    }
    if (c.ebx == 0x8F60E25Cu) {  // 00423CC0 jnz 0x00423CD8
        Push(c, 0x7F5C34u);  // 00423CC2 push 0x7F5C34
        c.ecx = c.esp + 0x60u;  // 00423CC7 lea ecx, [esp+0x60]
        CallAt(c, 0x0011DD20, 0x00423CD0);  // 00423CCB call 0x0011DD20
        c.ebp = R32(0x8C5974u);  // 00423CD0 mov ebp, [0x008C5974]
        goto loc_00423CF4;  // 00423CD6 jmp 0x00423CF4
    }
    if (c.ebx != 0x26C750FBu) goto loc_00423CF4;  // 00423CDE jnz 0x00423CF4
    Push(c, 0x839FD4u);  // 00423CE0 push 0x839FD4
    c.ecx = c.esp + 0x60u;  // 00423CE5 lea ecx, [esp+0x60]
    CallAt(c, 0x0011DD20, 0x00423CEE);  // 00423CE9 call 0x0011DD20
    c.ebp = R32(0x8C595Cu);  // 00423CEE mov ebp, [0x008C595C]
loc_00423CF4:
    LoadSS(c, 0, R32(0x922EB8u));  // 00423CF4 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x64u);  // 00423CFC mov edi, [esp+0x64]
    c.ecx = c.esp + 0x5Cu;  // 00423D00 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00423D04 push ecx
    c.edx = c.esp + 0x1Cu;  // 00423D05 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00423D09 push edx
    Push(c, c.edi);  // 00423D0A push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00423D0B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00423D11 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00423D17 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00423D23);  // 00423D1D call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 00423D23 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00423D27 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00423D2B mov edx, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00423D2F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.eax);  // 00423D37 mov [esp+0x30], eax
    c.eax = c.esp + 0x68u;  // 00423D3B lea eax, [esp+0x68]
    W32(c.esp + 0x34u, c.ecx);  // 00423D3F mov [esp+0x34], ecx
    Push(c, c.eax);  // 00423D43 push eax
    c.ecx = c.esp + 0x28u;  // 00423D44 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00423D48 push ecx
    Push(c, c.edi);  // 00423D49 push edi
    W32(c.esp + 0x44u, c.edx);  // 00423D4A mov [esp+0x44], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00423D4E movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00423D54 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00423D5A movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00423D66);  // 00423D60 call [0x0092261C]
    c.edx = R32(c.esp + 0x30u);  // 00423D66 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00423D6A mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00423D6E mov ecx, [esp+0x38]
    Push(c, c.ebp);  // 00423D72 push ebp
    W32(c.esp + 0x4Cu, c.edx);  // 00423D73 mov [esp+0x4C], edx
    c.edx = c.esp + 0x40u;  // 00423D77 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00423D7B push edx
    W32(c.esp + 0x54u, c.eax);  // 00423D7C mov [esp+0x54], eax
    c.eax = c.esp + 0x50u;  // 00423D80 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00423D84 push eax
    Push(c, 0x54E3B2B6u);  // 00423D85 push 0x54E3B2B6
    Push(c, c.esi);  // 00423D8A push esi
    W32(c.esp + 0x64u, c.ecx);  // 00423D8B mov [esp+0x64], ecx
    CallAt(c, R32(0x9224C0u), 0x00423D95);  // 00423D8F call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00423D95 add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 00423D98 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00423D9D push eax
    Push(c, c.ecx);  // 00423D9E push ecx
    c.eax = c.esp;  // 00423D9F mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 00423DA1 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 00423DA5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00423DAC);  // 00423DA7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00423DAC add esp, 0x08
    ua = c.ebx; ub = 0x26C750FBu;
    c.ecx = c.esp + 0x5Cu;  // 00423DB5 lea ecx, [esp+0x5C]
    if (ua == ub) {  // 00423DB9 jnz 0x00423DCC
        Push(c, 0x7F5C08u);  // 00423DBB push 0x7F5C08
        CallAt(c, 0x0011DD20, 0x00423DC5);  // 00423DC0 call 0x0011DD20
        c.ebx = 0x2E207818u;  // 00423DC5 mov ebx, 0x2E207818
        goto loc_00423E22;  // 00423DCA jmp 0x00423E22
    }
    if (c.ebx == 0xCC200ADEu) {  // 00423DD2 jnz 0x00423E13
        Push(c, 0x7F5C28u);  // 00423DD4 push 0x7F5C28
        CallAt(c, 0x0011DD20, 0x00423DDE);  // 00423DD9 call 0x0011DD20
        Push(c, c.ecx);  // 00423DDE push ecx
        c.eax = c.esp;  // 00423DDF mov eax, esp
        c.ebx = 0xF1BB6FDu;  // 00423DE1 mov ebx, 0xF1BB6FD
        W32(c.esp + 0x64u, c.esp);  // 00423DE6 mov [esp+0x64], esp
        W32(c.eax, c.esi);  // 00423DEA mov [eax], esi
        CallAt(c, 0x001951F0, 0x00423DF1);  // 00423DEC call 0x001951F0
        W32(c.eax, 0x0u);  // 00423DF1 mov dword ptr [eax], 0x00
        c.esp = c.esp + 0x4u;  // 00423DF7 add esp, 0x04
        c.eax = 0x36B1A5u;  // 00423DFA mov eax, 0x36B1A5
        Push(c, c.eax);  // 00423DFF push eax
        Push(c, c.ecx);  // 00423E00 push ecx
        c.eax = c.esp;  // 00423E01 mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 00423E03 mov [esp+0x68], esp
        W32(c.eax, c.esi);  // 00423E07 mov [eax], esi
        CallAt(c, 0x001AD3F0, 0x00423E0E);  // 00423E09 call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 00423E0E add esp, 0x08
        goto loc_00423E22;  // 00423E11 jmp 0x00423E22
    }
    Push(c, 0x7F5C18u);  // 00423E13 push 0x7F5C18
    CallAt(c, 0x0011DD20, 0x00423E1D);  // 00423E18 call 0x0011DD20
    c.ebx = 0x517103C1u;  // 00423E1D mov ebx, 0x517103C1
loc_00423E22:
    c.xmm[0] = X86Xmm{};  // 00423E22 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00423E25 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00423E27 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00423E2B push ecx
    c.edx = c.esp + 0x44u;  // 00423E2C lea edx, [esp+0x44]
    Push(c, c.edx);  // 00423E30 push edx
    c.eax = c.esp + 0x68u;  // 00423E31 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00423E35 push eax
    Push(c, c.edi);  // 00423E36 push edi
    Push(c, c.esi);  // 00423E37 push esi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00423E38 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00423E3E movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00423E44 movss [esp+0x38], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00423E4A movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00423E50 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00423E56 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9224F4u), 0x00423E62);  // 00423E5C call [0x009224F4]
    Push(c, 0x14u);  // 00423E62 push 0x14
    CallAt(c, R32(0x922928u), 0x00423E6A);  // 00423E64 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00423E6A add esp, 0x1C
    if (c.eax != 0) {  // 00423E6F jz 0x00423E89
        W32(c.eax, 0x7F4A88u);  // 00423E71 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x423240u);  // 00423E77 mov dword ptr [eax+0x04], 0x423240
        W32(c.eax + 0x8u, c.esi);  // 00423E7E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00423E81 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebx);  // 00423E84 mov [eax+0x10], ebx
        goto loc_00423E8B;  // 00423E87 jmp 0x00423E8B
    }
    c.eax = 0u;  // 00423E89 xor eax, eax
loc_00423E8B:
    Push(c, 0x0u);  // 00423E8B push 0x00
    Push(c, c.eax);  // 00423E8D push eax
    Push(c, c.esi);  // 00423E8E push esi
    Push(c, 0x0u);  // 00423E8F push 0x00
    Push(c, 0x0u);  // 00423E91 push 0x00
    Push(c, 0x0u);  // 00423E93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00423E9B);  // 00423E95 call [0x0092216C]
    Push(c, 0x3F800000u);  // 00423E9B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00423EA5);  // 00423EA0 call 0x0011E4F0
    c.edi = R32(c.esp + 0x74u);  // 00423EA5 mov edi, [esp+0x74]
    Push(c, c.edi);  // 00423EA9 push edi
    CallAt(c, 0x0011DB20, 0x00423EAF);  // 00423EAA call 0x0011DB20
    c.esi = c.eax;  // 00423EAF mov esi, eax
    c.esp = c.esp + 0x20u;  // 00423EB1 add esp, 0x20
    if (c.esi == 0) {  // 00423EB6 jnz 0x00423EBD
        c.esi = 0x922E94u;  // 00423EB8 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00423EBD push 0x408E5187
    c.ecx = c.esi;  // 00423EC2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00423EC9);  // 00423EC4 call 0x0011DB70
    if (c.eax == 0) {  // 00423ECB jnz 0x00423EDF
        c.eax = R32(0x922EC0u);  // 00423ECD mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00423ED2 push eax
        Push(c, 0x408E5187u);  // 00423ED3 push 0x408E5187
        c.ecx = c.esi;  // 00423ED8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00423EDF);  // 00423EDA call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00423EDF mov esi, [eax]
    c.esi = c.esi - 1u;  // 00423EE1 dec esi
    Push(c, c.edi);  // 00423EE2 push edi
    W32(c.eax, c.esi);  // 00423EE3 mov [eax], esi
    CallAt(c, 0x0011DB20, 0x00423EEA);  // 00423EE5 call 0x0011DB20
    c.esi = c.eax;  // 00423EEA mov esi, eax
    c.esp = c.esp + 0x4u;  // 00423EEC add esp, 0x04
    if (c.esi == 0) {  // 00423EF1 jnz 0x00423EF8
        c.esi = 0x922E94u;  // 00423EF3 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00423EF8 push 0x408E5187
    c.ecx = c.esi;  // 00423EFD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00423F04);  // 00423EFF call 0x0011DB70
    if (c.eax == 0) {  // 00423F06 jnz 0x00423F1A
        c.eax = R32(0x922EC0u);  // 00423F08 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00423F0D push eax
        Push(c, 0x408E5187u);  // 00423F0E push 0x408E5187
        c.ecx = c.esi;  // 00423F13 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00423F1A);  // 00423F15 call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_00423F51;  // 00423F1D jnz 0x00423F51
    c.eax = R32(0x921CBCu);  // 00423F1F mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00423F26 jz 0x00423F2D
        c.eax = c.eax + 0x4u;  // 00423F28 add eax, 0x04
        goto loc_00423F2F;  // 00423F2B jmp 0x00423F2F
    }
    c.eax = 0u;  // 00423F2D xor eax, eax
loc_00423F2F:
    c.eax = R32(c.eax);  // 00423F2F mov eax, [eax]
    Push(c, 0xEBCE156Cu);  // 00423F31 push 0xEBCE156C
    Push(c, c.eax);  // 00423F36 push eax
    CallAt(c, R32(0x9221A4u), 0x00423F3D);  // 00423F37 call [0x009221A4]
    Push(c, 0x3F800000u);  // 00423F3D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00423F47);  // 00423F42 call 0x0011E4F0
    Push(c, c.edi);  // 00423F47 push edi
    CallAt(c, R32(0x922540u), 0x00423F4E);  // 00423F48 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 00423F4E add esp, 0x10
loc_00423F51:
    c.ecx = c.esp + 0x5Cu;  // 00423F51 lea ecx, [esp+0x5C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00423F55 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00423F62);  // 00423F5D call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00423F62 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00423F66 pop edi
    c.esi = Pop(c);  // 00423F67 pop esi
    c.ebp = Pop(c);  // 00423F68 pop ebp
    W32(c.fs_base, c.ecx);  // 00423F69 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00423F70 pop ebx
    c.esp = c.esp + 0x44u;  // 00423F71 add esp, 0x44
    return Ret(c);  // 00423F74 ret
}

// BroLvl_prologue_PlaneCrash (00426500): calls the script interface's GScr_PlaySound ("plane_explode_a"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's 0x170E0, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Unlink, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_RotateVelocity, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_MoverMoveGravity, BroScr_DeleteUndroppedBombs, the script interface's GScr_PlaySound ("plane_fire_trail"), the script interface's GScr_GetVehicleNode ("targetname", "md_47"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_FreeSound, the script interface's GScr_PlaySound ("plane_explode_ground_a"), Scr_WaitTill, the script interface's GScr_FreeSound (notify hashes 0xFFFFFFFF, 0x40A00000, 0x22A5E972, 0x44FA0000, 0x40000000, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_prologue_PlaneCrash(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00426500 push 0xFFFFFFFF
    Push(c, 0x33B813u);  // 00426502 push 0x33B813
    c.eax = R32(c.fs_base);  // 00426507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042650D push eax
    W32(c.fs_base, c.esp);  // 0042650E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00426515 sub esp, 0x48
    Push(c, c.ebp);  // 00426518 push ebp
    Push(c, c.esi);  // 00426519 push esi
    Push(c, c.edi);  // 0042651A push edi
    Push(c, 0x7F5E28u);  // 0042651B push 0x7F5E28
    c.ecx = c.esp + 0x10u;  // 00426520 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00426529);  // 00426524 call 0x0011EB50
    c.esi = R32(c.esp + 0x64u);  // 00426529 mov esi, [esp+0x64]
    Push(c, 0x0u);  // 0042652D push 0x00
    Push(c, 0x0u);  // 0042652F push 0x00
    Push(c, 0x0u);  // 00426531 push 0x00
    c.eax = c.esp + 0x18u;  // 00426533 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00426537 push eax
    Push(c, c.esi);  // 00426538 push esi
    W32(c.esp + 0x70u, 0x0u);  // 00426539 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221DCu), 0x00426547);  // 00426541 call [0x009221DC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00426547 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0042654A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0042654D lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, c.ebp);  // 00426551 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x0042655A);  // 00426555 call 0x0011D640
    LoadSS(c, 0, R32(0x7C6490u));  // 0042655A movss xmm0, dword ptr [0x007C6490]
    Push(c, 0x10u);  // 00426562 push 0x10
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00426564 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922928u), 0x00426570);  // 0042656A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00426570 add esp, 0x04
    if (c.eax != 0) {  // 00426575 jz 0x00426590
        c.ecx = R32(c.esp + 0x64u);  // 00426577 mov ecx, [esp+0x64]
        W32(c.eax, 0x7F4A70u);  // 0042657B mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x420850u);  // 00426581 mov dword ptr [eax+0x04], 0x420850
        W32(c.eax + 0x8u, c.esi);  // 00426588 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0042658B mov [eax+0x0C], ecx
        goto loc_00426592;  // 0042658E jmp 0x00426592
    }
    c.eax = 0u;  // 00426590 xor eax, eax
loc_00426592:
    Push(c, 0x0u);  // 00426592 push 0x00
    Push(c, c.eax);  // 00426594 push eax
    Push(c, c.esi);  // 00426595 push esi
    Push(c, 0x0u);  // 00426596 push 0x00
    Push(c, 0x0u);  // 00426598 push 0x00
    Push(c, 0x0u);  // 0042659A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004265A2);  // 0042659C call [0x0092216C]
    c.edx = c.esp + 0x60u;  // 004265A2 lea edx, [esp+0x60]
    Push(c, c.esi);  // 004265A6 push esi
    Push(c, c.edx);  // 004265A7 push edx
    CallAt(c, R32(0x922BA0u), 0x004265AE);  // 004265A8 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004265AE mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 004265B0 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x44u, c.ecx);  // 004265B8 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 004265BC mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 004265BF mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 004265C3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 004265C6 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004265CA push ecx
    c.edx = c.esp + 0x3Cu;  // 004265CB lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004265CF push edx
    W32(c.esp + 0x54u, c.eax);  // 004265D0 mov [esp+0x54], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004265D4 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004265DA movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004265E0 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922290u), 0x004265EC);  // 004265E6 call [0x00922290]
    c.eax = R32(c.esp + 0x40u);  // 004265EC mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 004265F0 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 004265F4 mov edx, [esp+0x48]
    Push(c, c.esi);  // 004265F8 push esi
    W32(c.esp + 0x50u, c.eax);  // 004265F9 mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 004265FD mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 00426601 mov [esp+0x58], edx
    CallAt(c, R32(0x922B38u), 0x0042660B);  // 00426605 call [0x00922B38]
    FstpF(c, c.esp + 0x90u);  // 0042660B fstp [esp+0x90]
    LoadSS(c, 3, R32(c.esp + 0x90u));  // 00426612 movss xmm3, dword ptr [esp+0x90]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0042661B movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00426621 movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 00426627 movss xmm2, dword ptr [esp+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0042662D mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00426631 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00426635 mulss xmm2, xmm3
    LoadSS(c, 3, R32(0x83EC24u));  // 00426639 movss xmm3, dword ptr [0x0083EC24]
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 00426641 movss [esp+0x68], xmm2
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 00426647 movss [esp+0x6C], xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0042664D movss [esp+0x70], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00426653 mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00426657 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0042665B mulss xmm2, xmm3
    Push(c, c.esi);  // 0042665F push esi
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00426660 movss [esp+0x60], xmm2
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00426666 movss [esp+0x64], xmm1
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0042666C movss [esp+0x68], xmm0
    CallAt(c, 0x0011DB20, 0x00426677);  // 00426672 call 0x0011DB20
    c.edi = c.eax;  // 00426677 mov edi, eax
    c.esp = c.esp + 0x30u;  // 00426679 add esp, 0x30
    if (c.edi == 0) {  // 0042667E jnz 0x00426685
        c.edi = 0x922E94u;  // 00426680 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 00426685 push 0x7C43E15
    c.ecx = c.edi;  // 0042668A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00426691);  // 0042668C call 0x0011DB70
    if (c.eax == 0) {  // 00426693 jnz 0x004266A2
        Push(c, c.eax);  // 00426695 push eax
        Push(c, 0x7C43E15u);  // 00426696 push 0x7C43E15
        c.ecx = c.edi;  // 0042669B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004266A2);  // 0042669D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004266A2 mov eax, [eax]
    Push(c, c.eax);  // 004266A4 push eax
    CallAt(c, R32(0x92250Cu), 0x004266AB);  // 004266A5 call [0x0092250C]
    Push(c, c.esi);  // 004266AB push esi
    CallAt(c, 0x0011DB20, 0x004266B1);  // 004266AC call 0x0011DB20
    c.edi = c.eax;  // 004266B1 mov edi, eax
    c.esp = c.esp + 0x8u;  // 004266B3 add esp, 0x08
    if (c.edi == 0) {  // 004266B8 jnz 0x004266BF
        c.edi = 0x922E94u;  // 004266BA mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 004266BF push 0x7C43E15
    c.ecx = c.edi;  // 004266C4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004266CB);  // 004266C6 call 0x0011DB70
    if (c.eax == 0) {  // 004266CD jnz 0x004266DC
        Push(c, c.eax);  // 004266CF push eax
        Push(c, 0x7C43E15u);  // 004266D0 push 0x7C43E15
        c.ecx = c.edi;  // 004266D5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004266DC);  // 004266D7 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004266DC mov eax, [eax]
    Push(c, 0x0u);  // 004266DE push 0x00
    Push(c, 0x0u);  // 004266E0 push 0x00
    Push(c, 0x40A00000u);  // 004266E2 push 0x40A00000
    c.ecx = c.esp + 0x3Cu;  // 004266E7 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004266EB push ecx
    Push(c, c.eax);  // 004266EC push eax
    CallAt(c, R32(0x9227B8u), 0x004266F3);  // 004266ED call [0x009227B8]
    Push(c, c.esi);  // 004266F3 push esi
    CallAt(c, 0x0011DB20, 0x004266F9);  // 004266F4 call 0x0011DB20
    c.edi = c.eax;  // 004266F9 mov edi, eax
    c.esp = c.esp + 0x18u;  // 004266FB add esp, 0x18
    if (c.edi == 0) {  // 00426700 jnz 0x00426707
        c.edi = 0x922E94u;  // 00426702 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 00426707 push 0x7C43E15
    c.ecx = c.edi;  // 0042670C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00426713);  // 0042670E call 0x0011DB70
    if (c.eax == 0) {  // 00426715 jnz 0x00426724
        Push(c, c.eax);  // 00426717 push eax
        Push(c, 0x7C43E15u);  // 00426718 push 0x7C43E15
        c.ecx = c.edi;  // 0042671D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00426724);  // 0042671F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00426724 mov eax, [eax]
    Push(c, 0x40A00000u);  // 00426726 push 0x40A00000
    c.edx = c.esp + 0x40u;  // 0042672B lea edx, [esp+0x40]
    Push(c, c.edx);  // 0042672F push edx
    Push(c, c.eax);  // 00426730 push eax
    CallAt(c, R32(0x9227A4u), 0x00426737);  // 00426731 call [0x009227A4]
    c.esp = c.esp + 0x8u;  // 00426737 add esp, 0x08
    c.eax = c.esp;  // 0042673A mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0042673C mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 00426740 mov [eax], esi
    CallAt(c, 0x0014B780, 0x00426747);  // 00426742 call 0x0014B780
    c.esp = c.esp + 0x4u;  // 00426747 add esp, 0x04
    Push(c, 0x7F5E14u);  // 0042674A push 0x7F5E14
    c.ecx = c.esp + 0x68u;  // 0042674F lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x00426758);  // 00426753 call 0x0011EB50
    Push(c, 0x0u);  // 00426758 push 0x00
    Push(c, 0x0u);  // 0042675A push 0x00
    Push(c, 0x0u);  // 0042675C push 0x00
    c.eax = c.esp + 0x70u;  // 0042675E lea eax, [esp+0x70]
    Push(c, c.eax);  // 00426762 push eax
    Push(c, c.esi);  // 00426763 push esi
    W32(c.esp + 0x70u, 0x1u);  // 00426764 mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221DCu), 0x00426772);  // 0042676C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00426772 add esp, 0x14
    c.ecx = c.esp + 0x64u;  // 00426775 lea ecx, [esp+0x64]
    c.edi = c.eax;  // 00426779 mov edi, eax
    W32(c.esp + 0x5Cu, c.ebp);  // 0042677B mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x00426784);  // 0042677F call 0x0011D640
    Push(c, 0x82DDA8u);  // 00426784 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00426789 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00426792);  // 0042678D call 0x0011EB50
    Push(c, 0x7F5E0Cu);  // 00426792 push 0x7F5E0C
    c.ecx = c.esp + 0x68u;  // 00426797 lea ecx, [esp+0x68]
    W32(c.esp + 0x60u, 0x2u);  // 0042679B mov dword ptr [esp+0x60], 0x02
    CallAt(c, 0x0011EB50, 0x004267A8);  // 004267A3 call 0x0011EB50
    Push(c, 0x0u);  // 004267A8 push 0x00
    Push(c, 0x0u);  // 004267AA push 0x00
    c.ecx = c.esp + 0x14u;  // 004267AC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004267B0 push ecx
    c.edx = c.esp + 0x70u;  // 004267B1 lea edx, [esp+0x70]
    Push(c, c.edx);  // 004267B5 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 004267B6 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221D0u), 0x004267C1);  // 004267BB call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004267C1 add esp, 0x10
    c.ecx = c.esp + 0x64u;  // 004267C4 lea ecx, [esp+0x64]
    W32(c.esp + 0x14u, c.eax);  // 004267C8 mov [esp+0x14], eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 004267CC mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x004267D6);  // 004267D1 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004267D6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, c.ebp);  // 004267DA mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x004267E3);  // 004267DE call 0x0011D640
    c.eax = c.esp + 0x14u;  // 004267E3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004267E7 push eax
    Push(c, c.esi);  // 004267E8 push esi
    CallAt(c, R32(0x922888u), 0x004267EF);  // 004267E9 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004267EF add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004267F2 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004267F7 push eax
    Push(c, c.ecx);  // 004267F8 push ecx
    c.eax = c.esp;  // 004267F9 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 004267FB mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 004267FF mov [eax], esi
    CallAt(c, 0x0011E570, 0x00426806);  // 00426801 call 0x0011E570
    Push(c, 0x22A5E972u);  // 00426806 push 0x22A5E972
    Push(c, c.esi);  // 0042680B push esi
    CallAt(c, R32(0x9221A4u), 0x00426812);  // 0042680C call [0x009221A4]
    c.ecx = c.esp + 0x58u;  // 00426812 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00426816 push esi
    Push(c, c.ecx);  // 00426817 push ecx
    CallAt(c, R32(0x922B20u), 0x0042681E);  // 00426818 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042681E mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00426820 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00426824 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00426827 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0042682B mov edx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 0042682E mov [esp+0x44], edx
    Push(c, 0x44FA0000u);  // 00426832 push 0x44FA0000
    c.eax = c.esp + 0x40u;  // 00426837 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0042683B push eax
    Push(c, 0x40000000u);  // 0042683C push 0x40000000
    Push(c, 0x3F800000u);  // 00426841 push 0x3F800000
    CallAt(c, R32(0x922444u), 0x0042684C);  // 00426846 call [0x00922444]
    Push(c, c.edi);  // 0042684C push edi
    CallAt(c, R32(0x9221F4u), 0x00426853);  // 0042684D call [0x009221F4]
    c.esp = c.esp + 0x2Cu;  // 00426853 add esp, 0x2C
    Push(c, 0x7F5DF4u);  // 00426856 push 0x7F5DF4
    c.ecx = c.esp + 0x14u;  // 0042685B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00426864);  // 0042685F call 0x0011EB50
    Push(c, 0x0u);  // 00426864 push 0x00
    Push(c, 0x0u);  // 00426866 push 0x00
    Push(c, 0x0u);  // 00426868 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0042686A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0042686E push ecx
    Push(c, c.esi);  // 0042686F push esi
    W32(c.esp + 0x70u, 0x4u);  // 00426870 mov dword ptr [esp+0x70], 0x04
    CallAt(c, R32(0x9221DCu), 0x0042687E);  // 00426878 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0042687E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00426881 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00426885 mov edi, eax
    W32(c.esp + 0x5Cu, c.ebp);  // 00426887 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x00426890);  // 0042688B call 0x0011D640
    c.eax = 0x485DE552u;  // 00426890 mov eax, 0x485DE552
    Push(c, c.eax);  // 00426895 push eax
    Push(c, c.ecx);  // 00426896 push ecx
    c.eax = c.esp;  // 00426897 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00426899 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 0042689D mov [eax], esi
    CallAt(c, 0x0011E570, 0x004268A4);  // 0042689F call 0x0011E570
    Push(c, c.edi);  // 004268A4 push edi
    CallAt(c, R32(0x9221F4u), 0x004268AB);  // 004268A5 call [0x009221F4]
    c.ecx = R32(c.esp + 0x60u);  // 004268AB mov ecx, [esp+0x60]
    c.esp = c.esp + 0xCu;  // 004268AF add esp, 0x0C
    c.edi = Pop(c);  // 004268B2 pop edi
    c.esi = Pop(c);  // 004268B3 pop esi
    W32(c.fs_base, c.ecx);  // 004268B4 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004268BB pop ebp
    c.esp = c.esp + 0x54u;  // 004268BC add esp, 0x54
    return Ret(c);  // 004268BF ret
}

// BroLvl_prologue_StartDroneGroups (00434570): calls Scr_GetEntArray ("event3_drones1"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event3_drones1"), Scr_GetEntArray ("event3_drones3"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_StartThread_ent_str_PROLOGUE ("event4_drones1"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event3_drones3"), Scr_Free; sets to 1 the bytes +0x44, +0x3B, +0x3B of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAllCall_6, BroScr_NotifyEntsByTargetname, BroScr_SpawnEventDronesCall_1; in an SEH frame, its script strings released
void BroLvl_prologue_StartDroneGroups(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00434570 push 0xFFFFFFFF
    Push(c, 0x33C484u);  // 00434572 push 0x33C484
    c.eax = R32(c.fs_base);  // 00434577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043457D push eax
    W32(c.fs_base, c.esp);  // 0043457E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00434585 sub esp, 0x24
    Push(c, c.ebx);  // 00434588 push ebx
    c.ebx = 0u;  // 00434589 xor ebx, ebx
    Push(c, c.esi);  // 0043458B push esi
    W32(c.esp + 0x20u, c.ebx);  // 0043458C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00434590 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00434594 mov [esp+0x28], ebx
    Push(c, 0x7F6788u);  // 00434598 push 0x7F6788
    c.ecx = c.esp + 0x10u;  // 0043459D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 004345A1 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x004345AA);  // 004345A5 call 0x0011EB50
    Push(c, c.ebx);  // 004345AA push ebx
    c.ecx = c.esp + 0x24u;  // 004345AB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004345AF push ecx
    c.eax = 0xD786B4Cu;  // 004345B0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004345B5 push eax
    c.edx = c.esp + 0x18u;  // 004345B6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004345BA push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 004345BB mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x004345C5);  // 004345C0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004345C5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004345C8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004345CC mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x004345D5);  // 004345D0 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004345D5 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 004345DC jz 0x004345E3
        c.esi = c.eax + 0x4u;  // 004345DE lea esi, [eax+0x04]
        goto loc_004345E5;  // 004345E1 jmp 0x004345E5
    }
    c.esi = 0u;  // 004345E3 xor esi, esi
loc_004345E5:
    Push(c, 0x7F6644u);  // 004345E5 push 0x7F6644
    c.ecx = c.esp + 0x1Cu;  // 004345EA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004345F3);  // 004345EE call 0x0011EB50
    LoadSS(c, 0, R32(0x83ED78u));  // 004345F3 movss xmm0, dword ptr [0x0083ED78]
    c.ecx = c.esp + 0xBu;  // 004345FB lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 004345FF push ecx
    c.edx = c.esp + 0x10u;  // 00434600 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00434604 push edx
    c.ecx = c.esp + 0x18u;  // 00434605 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00434609 push ecx
    c.edx = c.esp + 0x20u;  // 0043460A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0043460E push edx
    Push(c, c.eax);  // 0043460F push eax
    c.eax = c.esp + 0x34u;  // 00434610 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00434614 push eax
    Push(c, c.ecx);  // 00434615 push ecx
    c.ecx = R32(c.esi);  // 00434616 mov ecx, [esi]
    c.eax = c.esp;  // 00434618 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0043461A mov [esp+0x38], esp
    Push(c, 0x173710u);  // 0043461E push 0x173710
    Push(c, c.ebx);  // 00434623 push ebx
    Push(c, c.ebx);  // 00434624 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00434625 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0043462B movss xmm0, dword ptr [0x007BD0C8]
    Push(c, c.ebx);  // 00434633 push ebx
    Push(c, c.ebx);  // 00434634 push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00434635 mov byte ptr [esp+0x64], 0x02
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 0043463A mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043463F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 00434645 mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 00434649 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00434650);  // 0043464B call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00434650 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 00434653 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00434657 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00434660);  // 0043465B call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00434660 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00434667 jz 0x0043466E
        c.ecx = c.eax + 0x4u;  // 00434669 lea ecx, [eax+0x04]
        goto loc_00434670;  // 0043466C jmp 0x00434670
    }
    c.ecx = 0u;  // 0043466E xor ecx, ecx
loc_00434670:
    c.edx = R32(c.ecx);  // 00434670 mov edx, [ecx]
    c.eax = 0x546F1B91u;  // 00434672 mov eax, 0x546F1B91
    Push(c, c.eax);  // 00434677 push eax
    Push(c, c.ecx);  // 00434678 push ecx
    c.eax = c.esp;  // 00434679 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0043467B mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0043467F mov [eax], edx
    CallAt(c, 0x0011E570, 0x00434686);  // 00434681 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00434686 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043468B add esp, 0x08
    if (c.eax != c.ebx) {  // 00434690 jz 0x00434697
        c.esi = c.eax + 0x4u;  // 00434692 lea esi, [eax+0x04]
        goto loc_00434699;  // 00434695 jmp 0x00434699
    }
    c.esi = 0u;  // 00434697 xor esi, esi
loc_00434699:
    Push(c, 0x7F6788u);  // 00434699 push 0x7F6788
    c.ecx = c.esp + 0x1Cu;  // 0043469E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004346A7);  // 004346A2 call 0x0011EB50
    Push(c, c.eax);  // 004346A7 push eax
    Push(c, c.ecx);  // 004346A8 push ecx
    c.ecx = R32(c.esi);  // 004346A9 mov ecx, [esi]
    c.eax = c.esp;  // 004346AB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004346AD mov [esp+0x24], esp
    Push(c, 0x135ED0u);  // 004346B1 push 0x135ED0
    Push(c, c.ebx);  // 004346B6 push ebx
    Push(c, c.ebx);  // 004346B7 push ebx
    Push(c, c.ebx);  // 004346B8 push ebx
    Push(c, c.ebx);  // 004346B9 push ebx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 004346BA mov byte ptr [esp+0x50], 0x03
    W32(c.eax, c.ecx);  // 004346BF mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x004346C6);  // 004346C1 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004346C6 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004346C9 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004346CD mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x004346D6);  // 004346D1 call 0x0011D640
    Push(c, 0x7F6778u);  // 004346D6 push 0x7F6778
    c.ecx = c.esp + 0x10u;  // 004346DB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004346E4);  // 004346DF call 0x0011EB50
    Push(c, c.ebx);  // 004346E4 push ebx
    c.edx = c.esp + 0x24u;  // 004346E5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004346E9 push edx
    c.eax = 0xD786B4Cu;  // 004346EA mov eax, 0xD786B4C
    Push(c, c.eax);  // 004346EF push eax
    c.eax = c.esp + 0x18u;  // 004346F0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004346F4 push eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 004346F5 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011F5D0, 0x004346FF);  // 004346FA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004346FF add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00434702 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00434706 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0043470F);  // 0043470A call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0043470F mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00434716 jz 0x0043471D
        c.esi = c.eax + 0x4u;  // 00434718 lea esi, [eax+0x04]
        goto loc_0043471F;  // 0043471B jmp 0x0043471F
    }
    c.esi = 0u;  // 0043471D xor esi, esi
loc_0043471F:
    Push(c, 0x7F6644u);  // 0043471F push 0x7F6644
    c.ecx = c.esp + 0x10u;  // 00434724 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0043472D);  // 00434728 call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 0043472D movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0xBu;  // 00434735 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 00434739 push ecx
    c.edx = c.esp + 0x1Cu;  // 0043473A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0043473E push edx
    c.ecx = c.esp + 0x1Cu;  // 0043473F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00434743 push ecx
    c.edx = c.esp + 0x1Cu;  // 00434744 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00434748 push edx
    Push(c, c.eax);  // 00434749 push eax
    c.eax = c.esp + 0x34u;  // 0043474A lea eax, [esp+0x34]
    Push(c, c.eax);  // 0043474E push eax
    Push(c, c.ecx);  // 0043474F push ecx
    c.ecx = R32(c.esi);  // 00434750 mov ecx, [esi]
    c.eax = c.esp;  // 00434752 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00434754 mov [esp+0x38], esp
    Push(c, 0x173710u);  // 00434758 push 0x173710
    Push(c, c.ebx);  // 0043475D push ebx
    Push(c, c.ebx);  // 0043475E push ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043475F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00434765 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 0043476D push ebx
    Push(c, c.ebx);  // 0043476E push ebx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0043476F mov byte ptr [esp+0x64], 0x05
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 00434774 mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00434779 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.ebx);  // 0043477F mov [esp+0x40], ebx
    W32(c.eax, c.ecx);  // 00434783 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x0043478A);  // 00434785 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 0043478A add esp, 0x30
    c.ecx = c.esp + 0xCu;  // 0043478D lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00434791 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0043479A);  // 00434795 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0043479A mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 004347A1 jz 0x004347A8
        c.esi = c.eax + 0x4u;  // 004347A3 lea esi, [eax+0x04]
        goto loc_004347AA;  // 004347A6 jmp 0x004347AA
    }
    c.esi = 0u;  // 004347A8 xor esi, esi
loc_004347AA:
    Push(c, 0x7F6768u);  // 004347AA push 0x7F6768
    c.ecx = c.esp + 0x1Cu;  // 004347AF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004347B8);  // 004347B3 call 0x0011EB50
    c.edx = R32(c.esi);  // 004347B8 mov edx, [esi]
    Push(c, c.eax);  // 004347BA push eax
    Push(c, c.ecx);  // 004347BB push ecx
    c.eax = c.esp;  // 004347BC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004347BE mov [esp+0x24], esp
    Push(c, 0x174F60u);  // 004347C2 push 0x174F60
    Push(c, c.ebx);  // 004347C7 push ebx
    Push(c, c.ebx);  // 004347C8 push ebx
    Push(c, c.ebx);  // 004347C9 push ebx
    Push(c, c.ebx);  // 004347CA push ebx
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 004347CB mov byte ptr [esp+0x50], 0x06
    W32(c.eax, c.edx);  // 004347D0 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x004347D7);  // 004347D2 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004347D7 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004347DA lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004347DE mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x004347E7);  // 004347E2 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004347E7 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 004347EE jz 0x004347F5
        c.ecx = c.eax + 0x4u;  // 004347F0 lea ecx, [eax+0x04]
        goto loc_004347F7;  // 004347F3 jmp 0x004347F7
    }
    c.ecx = 0u;  // 004347F5 xor ecx, ecx
loc_004347F7:
    c.eax = 0x91C34BF2u;  // 004347F7 mov eax, 0x91C34BF2
    Push(c, c.eax);  // 004347FC push eax
    Push(c, c.ecx);  // 004347FD push ecx
    c.ecx = R32(c.ecx);  // 004347FE mov ecx, [ecx]
    c.eax = c.esp;  // 00434800 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00434802 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00434806 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0043480D);  // 00434808 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0043480D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00434812 add esp, 0x08
    if (c.eax != c.ebx) {  // 00434817 jz 0x0043481E
        c.esi = c.eax + 0x4u;  // 00434819 lea esi, [eax+0x04]
        goto loc_00434820;  // 0043481C jmp 0x00434820
    }
    c.esi = 0u;  // 0043481E xor esi, esi
loc_00434820:
    Push(c, 0x7F6778u);  // 00434820 push 0x7F6778
    c.ecx = c.esp + 0x1Cu;  // 00434825 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0043482E);  // 00434829 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043482E mov edx, [esi]
    Push(c, c.eax);  // 00434830 push eax
    Push(c, c.ecx);  // 00434831 push ecx
    c.eax = c.esp;  // 00434832 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00434834 mov [esp+0x24], esp
    Push(c, 0x135ED0u);  // 00434838 push 0x135ED0
    Push(c, c.ebx);  // 0043483D push ebx
    Push(c, c.ebx);  // 0043483E push ebx
    Push(c, c.ebx);  // 0043483F push ebx
    Push(c, c.ebx);  // 00434840 push ebx
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 00434841 mov byte ptr [esp+0x50], 0x07
    W32(c.eax, c.edx);  // 00434846 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0043484D);  // 00434848 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0043484D add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00434850 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00434854 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0043485D);  // 00434858 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0043485D mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00434863 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 0043486B jz 0x00434876
        Push(c, c.eax);  // 0043486D push eax
        CallAt(c, 0x002F5E10, 0x00434873);  // 0043486E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00434873 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00434876 mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 0043487A pop esi
    W32(c.fs_base, c.ecx);  // 0043487B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00434882 pop ebx
    c.esp = c.esp + 0x30u;  // 00434883 add esp, 0x30
    return Ret(c);  // 00434886 ret
}

// BroLvl_prologue_Event4Chains (00434890): calls the script interface's GScr_GetNode ("targetname", "event4_chain4"), the script interface's GScr_SetGoalNode, Scr_WaitTill, BroLvl_prologue_Event4DoorBash, the script interface's GScr_GetNode ("targetname", "event4_chain6a"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("event4_charge_tank"), Scr_WaitTill, BroLvl_prologue_FriendlyChainThink, the script interface's GScr_GetEntArray ("event5_killspawner"), BroScr_TriggerOn, the script interface's GScr_GetNode ("targetname", "event4_chain7"), the script interface's GScr_SetGoalNode, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("event5_axis_group1"), the script interface's GScr_GetEntArray ("event4_use_bomb"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "event4_chain8"), the script interface's GScr_SetGoalNode; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManagerCall_3; in an SEH frame, its script strings released
void BroLvl_prologue_Event4Chains(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00434890 push 0xFFFFFFFF
    Push(c, 0x33C4EEu);  // 00434892 push 0x33C4EE
    c.eax = R32(c.fs_base);  // 00434897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043489D push eax
    W32(c.fs_base, c.esp);  // 0043489E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004348A5 sub esp, 0x18
    c.eax = R32(0x921CBCu);  // 004348A8 mov eax, [0x00921CBC]
    Push(c, c.ebx);  // 004348AD push ebx
    Push(c, c.esi);  // 004348AE push esi
    W32(c.esp + 0x8u, 0x0u);  // 004348AF mov dword ptr [esp+0x08], 0x00
    c.ecx = R32(c.eax + 0x844u);  // 004348B7 mov ecx, [eax+0x844]
    Push(c, c.edi);  // 004348BD push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 004348BE or edi, 0xFFFFFFFF
    if (c.ecx != 0x4E43DFD6u) {  // 004348C7 jz 0x00434947
        Push(c, 0x82DDA8u);  // 004348C9 push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 004348CE lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004348D7);  // 004348D2 call 0x0011EB50
        Push(c, 0x7F6804u);  // 004348D7 push 0x7F6804
        c.ecx = c.esp + 0x14u;  // 004348DC lea ecx, [esp+0x14]
        W32(c.esp + 0x30u, 0x0u);  // 004348E0 mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x0011EB50, 0x004348ED);  // 004348E8 call 0x0011EB50
        Push(c, 0x0u);  // 004348ED push 0x00
        Push(c, 0x0u);  // 004348EF push 0x00
        c.eax = c.esp + 0x1Cu;  // 004348F1 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 004348F5 push eax
        c.ecx = c.esp + 0x1Cu;  // 004348F6 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004348FA push ecx
        W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004348FB mov byte ptr [esp+0x3C], 0x01
        CallAt(c, R32(0x9221CCu), 0x00434906);  // 00434900 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00434906 add esp, 0x10
        if (c.eax == c.edi) {  // 0043490B jnz 0x0043490F
            c.eax = 0u;  // 0043490D xor eax, eax
        }
        c.ecx = c.esp + 0x10u;  // 0043490F lea ecx, [esp+0x10]
        W32(c.esp + 0xCu, c.eax);  // 00434913 mov [esp+0x0C], eax
        W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00434917 mov byte ptr [esp+0x2C], 0x00
        CallAt(c, 0x0011D640, 0x00434921);  // 0043491C call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00434921 lea ecx, [esp+0x14]
        W32(c.esp + 0x2Cu, c.edi);  // 00434925 mov [esp+0x2C], edi
        CallAt(c, 0x0011D640, 0x0043492E);  // 00434929 call 0x0011D640
        c.eax = R32(0x921CD0u);  // 0043492E mov eax, [0x00921CD0]
        c.edx = c.esp + 0xCu;  // 00434933 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 00434937 push edx
        Push(c, c.eax);  // 00434938 push eax
        CallAt(c, R32(0x922618u), 0x0043493F);  // 00434939 call [0x00922618]
        c.eax = R32(0x921CBCu);  // 0043493F mov eax, [0x00921CBC]
        c.esp = c.esp + 0x8u;  // 00434944 add esp, 0x08
    }
    if (c.eax != 0) {  // 00434949 jz 0x00434950
        c.ecx = c.eax + 0x4u;  // 0043494B lea ecx, [eax+0x04]
        goto loc_00434952;  // 0043494E jmp 0x00434952
    }
    c.ecx = 0u;  // 00434950 xor ecx, ecx
loc_00434952:
    c.eax = 0x47845E90u;  // 00434952 mov eax, 0x47845E90
    Push(c, c.eax);  // 00434957 push eax
    Push(c, c.ecx);  // 00434958 push ecx
    c.ecx = R32(c.ecx);  // 00434959 mov ecx, [ecx]
    c.eax = c.esp;  // 0043495B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0043495D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00434961 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00434968);  // 00434963 call 0x0011E570
    c.ecx = R32(0x921CBCu);  // 00434968 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043496E add esp, 0x08
    if (c.ecx != 0) {  // 00434973 jz 0x0043497A
        c.ecx = c.ecx + 0x4u;  // 00434975 add ecx, 0x04
        goto loc_0043497C;  // 00434978 jmp 0x0043497C
    }
    c.ecx = 0u;  // 0043497A xor ecx, ecx
loc_0043497C:
    c.edx = R32(c.ecx);  // 0043497C mov edx, [ecx]
    Push(c, c.ecx);  // 0043497E push ecx
    c.eax = c.esp;  // 0043497F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00434981 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00434985 mov [eax], edx
    CallAt(c, 0x0042D3A0, 0x0043498C);  // 00434987 call 0x0042D3A0
    c.esp = c.esp + 0x4u;  // 0043498C add esp, 0x04
    Push(c, 0x82DDA8u);  // 0043498F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00434994 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0043499D);  // 00434998 call 0x0011EB50
    c.ebx = 0x2u;  // 0043499D mov ebx, 0x02
    Push(c, 0x7F67F4u);  // 004349A2 push 0x7F67F4
    c.ecx = c.esp + 0x18u;  // 004349A7 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 004349AB mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x004349B4);  // 004349AF call 0x0011EB50
    Push(c, 0x0u);  // 004349B4 push 0x00
    Push(c, 0x0u);  // 004349B6 push 0x00
    c.eax = c.esp + 0x18u;  // 004349B8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004349BC push eax
    c.ecx = c.esp + 0x20u;  // 004349BD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004349C1 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 004349C2 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x004349CD);  // 004349C7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004349CD add esp, 0x10
    if (c.eax == c.edi) {  // 004349D2 jnz 0x004349D6
        c.eax = 0u;  // 004349D4 xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 004349D6 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 004349DA mov [esp+0x0C], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004349DE mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004349E7);  // 004349E2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004349E7 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 004349EB mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004349F4);  // 004349EF call 0x0011D640
    c.eax = R32(0x921CD0u);  // 004349F4 mov eax, [0x00921CD0]
    c.edx = c.esp + 0xCu;  // 004349F9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004349FD push edx
    Push(c, c.eax);  // 004349FE push eax
    CallAt(c, R32(0x922618u), 0x00434A05);  // 004349FF call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00434A05 add esp, 0x08
    Push(c, 0x7F67E0u);  // 00434A08 push 0x7F67E0
    c.ecx = c.esp + 0x18u;  // 00434A0D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00434A16);  // 00434A11 call 0x0011EB50
    Push(c, 0x0u);  // 00434A16 push 0x00
    Push(c, 0x0u);  // 00434A18 push 0x00
    Push(c, 0x0u);  // 00434A1A push 0x00
    c.ecx = c.esp + 0x20u;  // 00434A1C lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00434A20 push 0xD786B4C
    Push(c, c.ecx);  // 00434A25 push ecx
    W32(c.esp + 0x40u, 0x4u);  // 00434A26 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x00434A34);  // 00434A2E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00434A34 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00434A37 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00434A3B mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00434A3D mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00434A46);  // 00434A41 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00434A46 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00434A4B push eax
    Push(c, c.ecx);  // 00434A4C push ecx
    c.eax = c.esp;  // 00434A4D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00434A4F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00434A53 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00434A5A);  // 00434A55 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00434A5A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00434A5F add esp, 0x08
    if (c.eax != 0) {  // 00434A64 jz 0x00434A6B
        c.ecx = c.eax + 0x4u;  // 00434A66 lea ecx, [eax+0x04]
        goto loc_00434A6D;  // 00434A69 jmp 0x00434A6D
    }
    c.ecx = 0u;  // 00434A6B xor ecx, ecx
loc_00434A6D:
    LoadSS(c, 0, R32(0x7F4D60u));  // 00434A6D movss xmm0, dword ptr [0x007F4D60]
    Push(c, c.ecx);  // 00434A75 push ecx
    c.eax = c.esp;  // 00434A76 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00434A78 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00434A7C movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00434A80 mov edx, [ecx]
    Push(c, c.ecx);  // 00434A82 push ecx
    c.eax = c.esp;  // 00434A83 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00434A85 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00434A89 mov [eax], edx
    CallAt(c, 0x0041BE80, 0x00434A90);  // 00434A8B call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 00434A90 add esp, 0x08
    Push(c, 0x7F67CCu);  // 00434A93 push 0x7F67CC
    c.ecx = c.esp + 0x18u;  // 00434A98 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00434AA1);  // 00434A9C call 0x0011EB50
    Push(c, 0x0u);  // 00434AA1 push 0x00
    Push(c, 0x0u);  // 00434AA3 push 0x00
    Push(c, 0x0u);  // 00434AA5 push 0x00
    c.eax = c.esp + 0x20u;  // 00434AA7 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00434AAB push 0xD786B4C
    Push(c, c.eax);  // 00434AB0 push eax
    W32(c.esp + 0x40u, 0x5u);  // 00434AB1 mov dword ptr [esp+0x40], 0x05
    CallAt(c, R32(0x9221C4u), 0x00434ABF);  // 00434AB9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00434ABF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00434AC2 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00434AC6 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00434AC8 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00434AD1);  // 00434ACC call 0x0011D640
    Push(c, c.ecx);  // 00434AD1 push ecx
    c.eax = c.esp;  // 00434AD2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00434AD4 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00434AD8 mov [eax], esi
    CallAt(c, 0x0019B940, 0x00434ADF);  // 00434ADA call 0x0019B940
    c.esp = c.esp + 0x4u;  // 00434ADF add esp, 0x04
    Push(c, 0x82DDA8u);  // 00434AE2 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00434AE7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00434AF0);  // 00434AEB call 0x0011EB50
    c.ebx = 0x6u;  // 00434AF0 mov ebx, 0x06
    Push(c, 0x7F67BCu);  // 00434AF5 push 0x7F67BC
    c.ecx = c.esp + 0x18u;  // 00434AFA lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00434AFE mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00434B07);  // 00434B02 call 0x0011EB50
    Push(c, 0x0u);  // 00434B07 push 0x00
    Push(c, 0x0u);  // 00434B09 push 0x00
    c.ecx = c.esp + 0x18u;  // 00434B0B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00434B0F push ecx
    c.edx = c.esp + 0x20u;  // 00434B10 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00434B14 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 00434B15 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x00434B20);  // 00434B1A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00434B20 add esp, 0x10
    if (c.eax == c.edi) {  // 00434B25 jnz 0x00434B29
        c.eax = 0u;  // 00434B27 xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 00434B29 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 00434B2D mov [esp+0x0C], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00434B31 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00434B3A);  // 00434B35 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00434B3A lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 00434B3E mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00434B47);  // 00434B42 call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 00434B47 mov ecx, [0x00921CD0]
    c.eax = c.esp + 0xCu;  // 00434B4D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00434B51 push eax
    Push(c, c.ecx);  // 00434B52 push ecx
    CallAt(c, R32(0x922618u), 0x00434B59);  // 00434B53 call [0x00922618]
    c.esi = R32(0x921CBCu);  // 00434B59 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00434B5F add esp, 0x08
    if (c.esi != 0) {  // 00434B64 jz 0x00434B6B
        c.esi = c.esi + 0x4u;  // 00434B66 add esi, 0x04
        goto loc_00434B6D;  // 00434B69 jmp 0x00434B6D
    }
    c.esi = 0u;  // 00434B6B xor esi, esi
loc_00434B6D:
    Push(c, 0x7F67A8u);  // 00434B6D push 0x7F67A8
    c.ecx = c.esp + 0x14u;  // 00434B72 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00434B7B);  // 00434B76 call 0x0011EB50
    Push(c, 0x922E90u);  // 00434B7B push 0x922E90
    Push(c, 0x922E90u);  // 00434B80 push 0x922E90
    c.edx = c.esp + 0x1Cu;  // 00434B85 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00434B89 push edx
    Push(c, 0x922E90u);  // 00434B8A push 0x922E90
    Push(c, c.eax);  // 00434B8F push eax
    Push(c, c.ecx);  // 00434B90 push ecx
    c.ecx = R32(c.esi);  // 00434B91 mov ecx, [esi]
    c.eax = c.esp;  // 00434B93 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00434B95 mov [esp+0x38], esp
    Push(c, 0x159530u);  // 00434B99 push 0x159530
    Push(c, 0x0u);  // 00434B9E push 0x00
    Push(c, 0x0u);  // 00434BA0 push 0x00
    Push(c, 0x0u);  // 00434BA2 push 0x00
    Push(c, 0x0u);  // 00434BA4 push 0x00
    W32(c.esp + 0x58u, 0x8u);  // 00434BA6 mov dword ptr [esp+0x58], 0x08
    W32(c.esp + 0x40u, 0x3u);  // 00434BAE mov dword ptr [esp+0x40], 0x03
    W32(c.eax, c.ecx);  // 00434BB6 mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x00434BBD);  // 00434BB8 call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 00434BBD add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 00434BC0 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 00434BC4 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00434BCD);  // 00434BC8 call 0x0011D640
    Push(c, 0x7F4D9Cu);  // 00434BCD push 0x7F4D9C
    c.ecx = c.esp + 0x18u;  // 00434BD2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00434BDB);  // 00434BD6 call 0x0011EB50
    Push(c, 0x0u);  // 00434BDB push 0x00
    Push(c, 0x0u);  // 00434BDD push 0x00
    Push(c, 0x0u);  // 00434BDF push 0x00
    c.edx = c.esp + 0x20u;  // 00434BE1 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00434BE5 push 0xD786B4C
    Push(c, c.edx);  // 00434BEA push edx
    W32(c.esp + 0x40u, 0x9u);  // 00434BEB mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221C4u), 0x00434BF9);  // 00434BF3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00434BF9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00434BFC lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00434C00 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00434C02 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00434C0B);  // 00434C06 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00434C0B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00434C10 push eax
    Push(c, c.ecx);  // 00434C11 push ecx
    c.eax = c.esp;  // 00434C12 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00434C14 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00434C18 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00434C1F);  // 00434C1A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00434C1F add esp, 0x08
    Push(c, 0x82DDA8u);  // 00434C22 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00434C27 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00434C30);  // 00434C2B call 0x0011EB50
    c.ebx = 0xAu;  // 00434C30 mov ebx, 0x0A
    Push(c, 0x7F6798u);  // 00434C35 push 0x7F6798
    c.ecx = c.esp + 0x1Cu;  // 00434C3A lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 00434C3E mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00434C47);  // 00434C42 call 0x0011EB50
    Push(c, 0x0u);  // 00434C47 push 0x00
    Push(c, 0x0u);  // 00434C49 push 0x00
    c.eax = c.esp + 0x24u;  // 00434C4B lea eax, [esp+0x24]
    Push(c, c.eax);  // 00434C4F push eax
    c.ecx = c.esp + 0x24u;  // 00434C50 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00434C54 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 00434C55 mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x00434C60);  // 00434C5A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00434C60 add esp, 0x10
    if (c.eax == c.edi) {  // 00434C65 jnz 0x00434C69
        c.eax = 0u;  // 00434C67 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 00434C69 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, c.eax);  // 00434C6D mov [esp+0x0C], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00434C71 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00434C7A);  // 00434C75 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00434C7A lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edi);  // 00434C7E mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00434C87);  // 00434C82 call 0x0011D640
    c.eax = R32(0x921CD0u);  // 00434C87 mov eax, [0x00921CD0]
    c.edx = c.esp + 0xCu;  // 00434C8C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00434C90 push edx
    Push(c, c.eax);  // 00434C91 push eax
    CallAt(c, R32(0x922618u), 0x00434C98);  // 00434C92 call [0x00922618]
    c.ecx = R32(c.esp + 0x2Cu);  // 00434C98 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00434C9C add esp, 0x08
    c.edi = Pop(c);  // 00434C9F pop edi
    c.esi = Pop(c);  // 00434CA0 pop esi
    W32(c.fs_base, c.ecx);  // 00434CA1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00434CA8 pop ebx
    c.esp = c.esp + 0x24u;  // 00434CA9 add esp, 0x24
    return Ret(c);  // 00434CAC ret
}

// BroLvl_prologue_BomberCrash (00436650): calls ScrIface_Jump9E8, BroLvl_prologue_KeyTable_GetArrayOrAdd, DynArray_Resize4_PROLOGUE, the script interface's GScr_StopSound, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's GScr_MoveTo, the script interface's GScr_PlaySound ("plane_explode_a_effect"), the script interface's GScr_PlaySound ("plane_fire_trail"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlaySound ("plane_fire_trail"), the script interface's Scr_QueueNotify, the script interface's Ent_RotateRoll, Scr_WaitTill, ScrIface_Jump9E8 ("Bomber_Crash"), BroLvl_prologue_KeyTable_GetArrayOrAdd, DynArray_Resize4_PROLOGUE, the script interface's GScr_PlayLoopSound, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetArrayCopy, DynArray_Resize4_PROLOGUE, the script interface's GScr_StopSound, Scr_Wait, the script interface's GScr_FreeSound, the script interface's GScr_Delete (2 times) (notify hashes 0xFFFFFFFF, 0x78250ED9, 0x976FE5A7, 0x40400000); in an SEH frame, its script strings released
void BroLvl_prologue_BomberCrash(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00436650 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00436656 push 0xFFFFFFFF
    Push(c, 0x33C6D4u);  // 00436658 push 0x33C6D4
    Push(c, c.eax);  // 0043665D push eax
    W32(c.fs_base, c.esp);  // 0043665E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00436665 sub esp, 0x3C
    Push(c, c.ebx);  // 00436668 push ebx
    Push(c, c.ebp);  // 00436669 push ebp
    Push(c, c.esi);  // 0043666A push esi
    c.esi = R32(c.esp + 0x58u);  // 0043666B mov esi, [esp+0x58]
    Push(c, c.edi);  // 0043666F push edi
    Push(c, c.esi);  // 00436670 push esi
    CallAt(c, 0x0011DB20, 0x00436676);  // 00436671 call 0x0011DB20
    c.ebx = 0u;  // 00436676 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00436678 add esp, 0x04
    if (c.eax == c.ebx) {  // 0043667D jnz 0x00436684
        c.eax = 0x922E94u;  // 0043667F mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 00436684 push 0x78250ED9
    c.ecx = c.eax;  // 00436689 mov ecx, eax
    CallAt(c, 0x0045CC20, 0x00436690);  // 0043668B call 0x0045CC20
    c.edi = c.eax;  // 00436690 mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebx) {  // 00436695 jnbe 0x004366A2
        Push(c, 0x4u);  // 00436697 push 0x04
        Push(c, 0x1u);  // 00436699 push 0x01
        c.ecx = c.edi;  // 0043669B mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x004366A2);  // 0043669D call 0x0045CAD0
    }
    c.edi = R32(c.edi);  // 004366A2 mov edi, [edi]
    c.eax = R32(c.edi);  // 004366A4 mov eax, [edi]
    Push(c, c.eax);  // 004366A6 push eax
    CallAt(c, R32(0x9221ECu), 0x004366AD);  // 004366A7 call [0x009221EC]
    c.eax = c.esp + 0x38u;  // 004366AD lea eax, [esp+0x38]
    Push(c, c.esi);  // 004366B1 push esi
    Push(c, c.eax);  // 004366B2 push eax
    CallAt(c, R32(0x922B20u), 0x004366B9);  // 004366B3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004366B9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004366BB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004366BE mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 004366C1 mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004366C5 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7F6A60u));  // 004366CB addss xmm1, [0x007F6A60]
    W32(c.esp + 0x2Cu, c.edx);  // 004366D3 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 004366D7 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 004366DD addss xmm0, [0x0083EB9C]
    c.ecx = c.esp + 0x40u;  // 004366E5 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004366E9 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 004366EF movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.esi);  // 004366F7 push esi
    Push(c, c.ecx);  // 004366F8 push ecx
    W32(c.esp + 0x38u, c.eax);  // 004366F9 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 004366FD movss [esp+0x3C], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00436703 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922B20u), 0x0043670F);  // 00436709 call [0x00922B20]
    c.edx = R32(c.eax);  // 0043670F mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00436711 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00436715 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00436718 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043671C mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 0043671F lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00436723 push eax
    c.ecx = c.esp + 0x34u;  // 00436724 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00436728 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00436729 mov [esp+0x40], edx
    CallAt(c, R32(0x922268u), 0x00436733);  // 0043672D call [0x00922268]
    FstpF(c, c.esp + 0x78u);  // 00436733 fstp [esp+0x78]
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00436737 movss xmm0, dword ptr [esp+0x78]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x7Cu);  // 0043673D divss xmm0, [esp+0x7C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F278u));  // 00436743 mulss xmm0, [0x0083F278]
    Push(c, c.ebx);  // 0043674B push ebx
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0043674C movss [esp+0x80], xmm0
    c.edx = R32(c.esp + 0x80u);  // 00436755 mov edx, [esp+0x80]
    Push(c, c.ebx);  // 0043675C push ebx
    Push(c, c.edx);  // 0043675D push edx
    c.eax = c.esp + 0x50u;  // 0043675E lea eax, [esp+0x50]
    Push(c, c.eax);  // 00436762 push eax
    Push(c, c.esi);  // 00436763 push esi
    CallAt(c, R32(0x922794u), 0x0043676A);  // 00436764 call [0x00922794]
    c.esp = c.esp + 0x30u;  // 0043676A add esp, 0x30
    Push(c, 0x7F6A48u);  // 0043676D push 0x7F6A48
    c.ecx = c.esp + 0x60u;  // 00436772 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x0043677B);  // 00436776 call 0x0011EB50
    Push(c, c.ebx);  // 0043677B push ebx
    Push(c, c.ebx);  // 0043677C push ebx
    Push(c, c.ebx);  // 0043677D push ebx
    c.ecx = c.esp + 0x68u;  // 0043677E lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00436782 push ecx
    Push(c, c.esi);  // 00436783 push esi
    W32(c.esp + 0x68u, c.ebx);  // 00436784 mov [esp+0x68], ebx
    CallAt(c, R32(0x9221DCu), 0x0043678E);  // 00436788 call [0x009221DC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0043678E or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00436791 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 00436794 lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.ebp);  // 00436798 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x004367A1);  // 0043679C call 0x0011D640
    Push(c, 0x7F5E14u);  // 004367A1 push 0x7F5E14
    c.ecx = c.esp + 0x60u;  // 004367A6 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x004367AF);  // 004367AA call 0x0011EB50
    Push(c, c.ebx);  // 004367AF push ebx
    Push(c, c.ebx);  // 004367B0 push ebx
    Push(c, c.ebx);  // 004367B1 push ebx
    c.edx = c.esp + 0x68u;  // 004367B2 lea edx, [esp+0x68]
    Push(c, c.edx);  // 004367B6 push edx
    Push(c, c.esi);  // 004367B7 push esi
    W32(c.esp + 0x68u, 0x1u);  // 004367B8 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221DCu), 0x004367C6);  // 004367C0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004367C6 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 004367C9 lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.ebp);  // 004367CD mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x004367D6);  // 004367D1 call 0x0011D640
    Push(c, 0x83AB88u);  // 004367D6 push 0x83AB88
    c.ecx = c.esp + 0x60u;  // 004367DB lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x004367E4);  // 004367DF call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 004367E4 lea eax, [esp+0x40]
    Push(c, c.esi);  // 004367E8 push esi
    Push(c, c.eax);  // 004367E9 push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 004367EA mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x922B20u), 0x004367F8);  // 004367F2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004367F8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004367FA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004367FD mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00436800 mov [esp+0x24], ecx
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00436804 movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EC30u));  // 0043680A addss xmm2, [0x0083EC30]
    W32(c.esp + 0x28u, c.edx);  // 00436812 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00436816 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBF0u));  // 0043681C addss xmm0, [0x0083EBF0]
    Push(c, c.ebx);  // 00436824 push ebx
    c.ecx = c.esp + 0x40u;  // 00436825 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00436829 push ecx
    c.edx = c.esp + 0x6Cu;  // 0043682A lea edx, [esp+0x6C]
    W32(c.esp + 0x34u, c.eax);  // 0043682E mov [esp+0x34], eax
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00436832 movss xmm1, dword ptr [esp+0x34]
    Push(c, c.edx);  // 00436838 push edx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00436839 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0043683F movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00436845 movss [esp+0x50], xmm1
    CallAt(c, R32(0x9222F0u), 0x00436851);  // 0043684B call [0x009222F0]
    c.edi = c.eax;  // 00436851 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00436853 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 00436856 lea ecx, [esp+0x5C]
    W32(c.esp + 0x18u, c.edi);  // 0043685A mov [esp+0x18], edi
    W32(c.esp + 0x54u, c.ebp);  // 0043685E mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00436867);  // 00436862 call 0x0011D640
    Push(c, c.esi);  // 00436867 push esi
    Push(c, c.edi);  // 00436868 push edi
    CallAt(c, R32(0x9224FCu), 0x0043686F);  // 00436869 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0043686F add esp, 0x08
    Push(c, 0x7F5E14u);  // 00436872 push 0x7F5E14
    c.ecx = c.esp + 0x60u;  // 00436877 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x00436880);  // 0043687B call 0x0011EB50
    Push(c, c.ebx);  // 00436880 push ebx
    Push(c, c.ebx);  // 00436881 push ebx
    Push(c, c.ebx);  // 00436882 push ebx
    c.eax = c.esp + 0x68u;  // 00436883 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00436887 push eax
    Push(c, c.edi);  // 00436888 push edi
    W32(c.esp + 0x68u, 0x3u);  // 00436889 mov dword ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221DCu), 0x00436897);  // 00436891 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00436897 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 0043689A lea ecx, [esp+0x5C]
    W32(c.esp + 0x14u, c.eax);  // 0043689E mov [esp+0x14], eax
    W32(c.esp + 0x54u, c.ebp);  // 004368A2 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x004368AB);  // 004368A6 call 0x0011D640
    Push(c, 0x976FE5A7u);  // 004368AB push 0x976FE5A7
    Push(c, c.esi);  // 004368B0 push esi
    CallAt(c, R32(0x9221A4u), 0x004368B7);  // 004368B1 call [0x009221A4]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 004368B7 movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7F6A44u));  // 004368BD mulss xmm0, [0x007F6A44]
    c.esp = c.esp + 0x8u;  // 004368C5 add esp, 0x08
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004368C8 movss [esp+0x10], xmm0
    c.edi = c.edi;  // 004368CE mov edi, edi
loc_004368D0:
    c.edx = R32(c.esp + 0x10u);  // 004368D0 mov edx, [esp+0x10]
    c.ecx = c.ebx;  // 004368D4 mov ecx, ebx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x5Au));  // 004368D6 imul ecx, ecx, 0x5A
    W32(c.esp + 0x60u, c.ecx);  // 004368D9 mov [esp+0x60], ecx
    Push(c, 0x0u);  // 004368DD push 0x00
    Push(c, 0x0u);  // 004368DF push 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004368E1 fild [esp+0x68]
    Push(c, c.edx);  // 004368E5 push edx
    FstpF(c, c.esp + 0x6Cu);  // 004368E6 fstp [esp+0x6C]
    c.eax = R32(c.esp + 0x6Cu);  // 004368EA mov eax, [esp+0x6C]
    Push(c, c.eax);  // 004368EE push eax
    Push(c, c.esi);  // 004368EF push esi
    CallAt(c, R32(0x9227B4u), 0x004368F6);  // 004368F0 call [0x009227B4]
    c.esp = c.esp + 0x14u;  // 004368F6 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 004368F9 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 004368FE push eax
    Push(c, c.ecx);  // 004368FF push ecx
    c.eax = c.esp;  // 00436900 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 00436902 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 00436906 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0043690D);  // 00436908 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0043690D add esp, 0x08
    if (c.ebx == 0x4u) {  // 00436913 jnz 0x00436981
        Push(c, 0x7F6A34u);  // 00436915 push 0x7F6A34
        c.ecx = c.esp + 0x60u;  // 0043691A lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00436923);  // 0043691E call 0x0011EB50
        Push(c, c.esi);  // 00436923 push esi
        W32(c.esp + 0x58u, c.ebx);  // 00436924 mov [esp+0x58], ebx
        CallAt(c, 0x0011DB20, 0x0043692D);  // 00436928 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0043692D add esp, 0x04
        if (c.eax == 0) {  // 00436932 jnz 0x00436939
            c.eax = 0x922E94u;  // 00436934 mov eax, 0x922E94
        }
        Push(c, 0x78250ED9u);  // 00436939 push 0x78250ED9
        c.ecx = c.eax;  // 0043693E mov ecx, eax
        CallAt(c, 0x0045CC20, 0x00436945);  // 00436940 call 0x0045CC20
        c.edi = c.eax;  // 00436945 mov edi, eax
        if (R32(c.edi + 0x8u) <= 0x1u) {  // 0043694B jnbe 0x00436958
            Push(c, 0x5u);  // 0043694D push 0x05
            Push(c, 0x2u);  // 0043694F push 0x02
            c.ecx = c.edi;  // 00436951 mov ecx, edi
            CallAt(c, 0x0045CAD0, 0x00436958);  // 00436953 call 0x0045CAD0
        }
        c.edi = R32(c.edi);  // 00436958 mov edi, [edi]
        Push(c, 0x0u);  // 0043695A push 0x00
        Push(c, 0x0u);  // 0043695C push 0x00
        Push(c, 0x0u);  // 0043695E push 0x00
        c.ecx = c.esp + 0x68u;  // 00436960 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00436964 push ecx
        Push(c, c.esi);  // 00436965 push esi
        c.edi = c.edi + 0x4u;  // 00436966 add edi, 0x04
        CallAt(c, R32(0x9221E4u), 0x0043696F);  // 00436969 call [0x009221E4]
        c.esp = c.esp + 0x14u;  // 0043696F add esp, 0x14
        c.ecx = c.esp + 0x5Cu;  // 00436972 lea ecx, [esp+0x5C]
        W32(c.edi, c.eax);  // 00436976 mov [edi], eax
        W32(c.esp + 0x54u, c.ebp);  // 00436978 mov [esp+0x54], ebp
        CallAt(c, 0x0011D640, 0x00436981);  // 0043697C call 0x0011D640
    }
    c.ebx = c.ebx + 1u;  // 00436981 inc ebx
    c.eax = 0u;  // 00436982 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x7u)) ? 1u : 0u);  // 00436987 setl al
    if (c.eax != 0) goto loc_004368D0;  // 0043698C jnz 0x004368D0
    Push(c, c.esi);  // 00436992 push esi
    CallAt(c, 0x0011DB20, 0x00436998);  // 00436993 call 0x0011DB20
    c.edi = c.eax;  // 00436998 mov edi, eax
    c.ebx = 0u;  // 0043699A xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0043699C add esp, 0x04
    if (c.edi == c.ebx) {  // 004369A1 jnz 0x004369A8
        c.edi = 0x922E94u;  // 004369A3 mov edi, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004369A8 push 0x78250ED9
    c.ecx = c.edi;  // 004369AD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004369B4);  // 004369AF call 0x0011DB70
    if (c.eax == c.ebx) {  // 004369B6 jnz 0x004369E1
        W32(c.esp + 0x34u, c.ebx);  // 004369B8 mov [esp+0x34], ebx
        W32(c.esp + 0x38u, c.ebx);  // 004369BC mov [esp+0x38], ebx
        W32(c.esp + 0x3Cu, c.ebx);  // 004369C0 mov [esp+0x3C], ebx
        c.edx = c.esp + 0x34u;  // 004369C4 lea edx, [esp+0x34]
        Push(c, c.edx);  // 004369C8 push edx
        Push(c, 0x78250ED9u);  // 004369C9 push 0x78250ED9
        c.ecx = c.edi;  // 004369CE mov ecx, edi
        W32(c.esp + 0x5Cu, 0x5u);  // 004369D0 mov dword ptr [esp+0x5C], 0x05
        CallAt(c, 0x0045CBA0, 0x004369DD);  // 004369D8 call 0x0045CBA0
        W32(c.esp + 0x54u, c.ebp);  // 004369DD mov [esp+0x54], ebp
    }
    c.edi = R32(c.eax);  // 004369E1 mov edi, [eax]
    if (R32(c.edi + 0x8u) <= 0x1u) {  // 004369E7 jnbe 0x004369F4
        Push(c, 0x5u);  // 004369E9 push 0x05
        Push(c, 0x2u);  // 004369EB push 0x02
        c.ecx = c.edi;  // 004369ED mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x004369F4);  // 004369EF call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 004369F4 mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 004369F6 add eax, 0x04
    c.eax = R32(c.eax);  // 004369F9 mov eax, [eax]
    Push(c, c.eax);  // 004369FB push eax
    CallAt(c, R32(0x9221ECu), 0x00436A02);  // 004369FC call [0x009221EC]
    Push(c, 0x40400000u);  // 00436A02 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00436A0C);  // 00436A07 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x1Cu);  // 00436A0C mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00436A10 push ecx
    CallAt(c, R32(0x9221F4u), 0x00436A17);  // 00436A11 call [0x009221F4]
    c.edx = R32(c.esp + 0x24u);  // 00436A17 mov edx, [esp+0x24]
    Push(c, c.edx);  // 00436A1B push edx
    CallAt(c, R32(0x922540u), 0x00436A22);  // 00436A1C call [0x00922540]
    Push(c, c.esi);  // 00436A22 push esi
    CallAt(c, R32(0x922540u), 0x00436A29);  // 00436A23 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 00436A29 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x14u;  // 00436A2D add esp, 0x14
    c.edi = Pop(c);  // 00436A30 pop edi
    c.esi = Pop(c);  // 00436A31 pop esi
    c.ebp = Pop(c);  // 00436A32 pop ebp
    W32(c.fs_base, c.ecx);  // 00436A33 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00436A3A pop ebx
    c.esp = c.esp + 0x48u;  // 00436A3B add esp, 0x48
    return Ret(c);  // 00436A3E ret
}

// BroLvl_prologue_StukaBombDrop (0043F090): calls the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, Scr_WaitFrames, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("stuka_bomb"), the script interface's GScr_PlaySound ("Bomb_Whistle"), the script interface's GScr_MoverMoveGravity, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, ScrField_hce29c482, BroLvl_prologue_BomberCrash; in an SEH frame, its script strings released
void BroLvl_prologue_StukaBombDrop(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0043F090 push 0xFFFFFFFF
    Push(c, 0x33C9D5u);  // 0043F092 push 0x33C9D5
    c.eax = R32(c.fs_base);  // 0043F097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043F09D push eax
    W32(c.fs_base, c.esp);  // 0043F09E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 0043F0A5 sub esp, 0x6C
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x88u)));  // 0043F0A8 cvtsi2ss xmm0, [esp+0x88]
    Push(c, c.ebx);  // 0043F0B1 push ebx
    Push(c, c.ebp);  // 0043F0B2 push ebp
    c.ebp = R32(c.esp + 0x84u);  // 0043F0B3 mov ebp, [esp+0x84]
    Push(c, c.esi);  // 0043F0BA push esi
    Push(c, c.edi);  // 0043F0BB push edi
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0043F0BC movss [esp+0x98], xmm0
loc_0043F0C5:
    c.eax = c.esp + 0x58u;  // 0043F0C5 lea eax, [esp+0x58]
    Push(c, c.ebp);  // 0043F0C9 push ebp
    Push(c, c.eax);  // 0043F0CA push eax
    CallAt(c, R32(0x922B20u), 0x0043F0D1);  // 0043F0CB call [0x00922B20]
    c.ecx = R32(c.eax);  // 0043F0D1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0043F0D3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0043F0D6 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 0043F0D9 movss xmm0, dword ptr [esp+0xA0]
    c.esp = c.esp + 0x8u;  // 0043F0E2 add esp, 0x08
    W32(c.esp + 0x40u, c.ecx);  // 0043F0E5 mov [esp+0x40], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x40u);
    W32(c.esp + 0x44u, c.edx);  // 0043F0EE mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 0043F0F2 mov [esp+0x48], eax
    if (fa > fb) {  // 0043F0F6 jbe 0x0043F0FF
        c.eax = 0x1u;  // 0043F0F8 mov eax, 0x01
        goto loc_0043F101;  // 0043F0FD jmp 0x0043F101
    }
    c.eax = 0u;  // 0043F0FF xor eax, eax
loc_0043F101:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0043F101 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0043F10C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0043F110 jnp 0x0043F121
        Push(c, 0x3F000000u);  // 0043F112 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x0043F11C);  // 0043F117 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0043F11C add esp, 0x04
        goto loc_0043F0C5;  // 0043F11F jmp 0x0043F0C5
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0043F121 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x58u;  // 0043F129 lea ecx, [esp+0x58]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0043F12D movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0043F133 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0043F139 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83F178u));  // 0043F13F movss xmm0, dword ptr [0x0083F178]
    Push(c, c.ebp);  // 0043F147 push ebp
    Push(c, c.ecx);  // 0043F148 push ecx
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0043F149 movss [esp+0xA0], xmm0
    CallAt(c, R32(0x922B20u), 0x0043F158);  // 0043F152 call [0x00922B20]
    c.edx = R32(c.eax);  // 0043F158 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0043F15A mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 0043F15D mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 0043F161 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0xA0u);  // 0043F164 mov eax, [esp+0xA0]
    W32(c.esp + 0xA0u, c.eax);  // 0043F16B mov [esp+0xA0], eax
    W32(c.esp + 0x50u, c.edx);  // 0043F172 mov [esp+0x50], edx
    c.edx = R32(c.esp + 0x98u);  // 0043F176 mov edx, [esp+0x98]
    c.eax = 0u;  // 0043F17D xor eax, eax
    c.esp = c.esp + 0x8u;  // 0043F17F add esp, 0x08
    c.ebx = 0u;  // 0043F182 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0043F186 setnle al
    W32(c.esp + 0x44u, c.ecx);  // 0043F189 mov [esp+0x44], ecx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0043F18D movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x7F767Cu);  // 0043F193 subss xmm0, [0x007F767C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7F7678u));  // 0043F19B mulss xmm0, [0x007F7678]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x98u));  // 0043F1A3 mulss xmm0, [esp+0x98]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0043F1AC movss [esp+0x14], xmm0
    if (c.eax == 0) goto loc_0043F445;  // 0043F1B4 jz 0x0043F445
    c.ebx = c.ebx;  // 0043F1BA lea ebx, [ebx]
loc_0043F1C0:
    c.ecx = c.esp + 0x64u;  // 0043F1C0 lea ecx, [esp+0x64]
    Push(c, c.ebp);  // 0043F1C4 push ebp
    Push(c, c.ecx);  // 0043F1C5 push ecx
    CallAt(c, R32(0x922BA0u), 0x0043F1CC);  // 0043F1C6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0043F1CC mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0043F1CE movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x54u, c.edx);  // 0043F1D6 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043F1DA mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0043F1DD mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043F1E1 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0043F1E4 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0043F1E8 push eax
    c.ecx = c.esp + 0x28u;  // 0043F1E9 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0043F1ED push ecx
    W32(c.esp + 0x64u, c.edx);  // 0043F1EE mov [esp+0x64], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0043F1F2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0043F1F8 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0043F1FE movss [esp+0x34], xmm0
    CallAt(c, R32(0x922290u), 0x0043F20A);  // 0043F204 call [0x00922290]
    c.eax = R32(c.esp + 0x30u);  // 0043F20A mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 0043F20E mov ecx, [esp+0x34]
    LoadSS(c, 2, R32(c.esp + 0xA4u));  // 0043F212 movss xmm2, dword ptr [esp+0xA4]
    c.edx = R32(c.esp + 0x2Cu);  // 0043F21B mov edx, [esp+0x2C]
    W32(c.esp + 0x48u, c.eax);  // 0043F21F mov [esp+0x48], eax
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0043F223 movss xmm1, dword ptr [esp+0x48]
    W32(c.esp + 0x4Cu, c.ecx);  // 0043F229 mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0043F22D movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x44u, c.edx);  // 0043F233 mov [esp+0x44], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0043F237 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0043F23B mulss xmm1, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 0043F23F mulss xmm2, [esp+0x44]
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0043F245 movss [esp+0x50], xmm2
    c.edx = R32(c.esp + 0x50u);  // 0043F24B mov edx, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0043F24F movss [esp+0x54], xmm1
    c.eax = R32(c.esp + 0x54u);  // 0043F255 mov eax, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0043F259 movss [esp+0x58], xmm0
    c.ecx = R32(c.esp + 0x58u);  // 0043F25F mov ecx, [esp+0x58]
    Push(c, 0x0u);  // 0043F263 push 0x00
    W32(c.esp + 0x3Cu, c.edx);  // 0043F265 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 0043F269 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.ecx);  // 0043F26D mov [esp+0x44], ecx
    CallAt(c, 0x0011E540, 0x0043F276);  // 0043F271 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 0043F276 add esp, 0x14
    Push(c, 0x83AB98u);  // 0043F279 push 0x83AB98
    c.ecx = c.esp + 0x9Cu;  // 0043F27E lea ecx, [esp+0x9C]
    CallAt(c, 0x0011EB50, 0x0043F28A);  // 0043F285 call 0x0011EB50
    c.edx = c.esp + 0x70u;  // 0043F28A lea edx, [esp+0x70]
    Push(c, c.ebp);  // 0043F28E push ebp
    Push(c, c.edx);  // 0043F28F push edx
    W32(c.esp + 0x8Cu, 0x0u);  // 0043F290 mov dword ptr [esp+0x8C], 0x00
    CallAt(c, R32(0x922B20u), 0x0043F2A1);  // 0043F29B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0043F2A1 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0043F2A3 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0043F2A7 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0043F2AA mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 0043F2AE mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0043F2B1 push 0x00
    c.ecx = c.esp + 0x64u;  // 0043F2B3 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0043F2B7 push ecx
    c.edx = c.esp + 0xA8u;  // 0043F2B8 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 0043F2BF push edx
    W32(c.esp + 0x74u, c.eax);  // 0043F2C0 mov [esp+0x74], eax
    CallAt(c, R32(0x9222F0u), 0x0043F2CA);  // 0043F2C4 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0043F2CA or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0043F2CD add esp, 0x14
    c.ecx = c.esp + 0x98u;  // 0043F2D0 lea ecx, [esp+0x98]
    c.esi = c.eax;  // 0043F2D7 mov esi, eax
    W32(c.esp + 0x84u, c.edi);  // 0043F2D9 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x0043F2E5);  // 0043F2E0 call 0x0011D640
    Push(c, 0x7F766Cu);  // 0043F2E5 push 0x7F766C
    c.ecx = c.esp + 0x90u;  // 0043F2EA lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x0043F2F6);  // 0043F2F1 call 0x0011EB50
    Push(c, 0x0u);  // 0043F2F6 push 0x00
    c.eax = c.esp + 0x90u;  // 0043F2F8 lea eax, [esp+0x90]
    Push(c, c.eax);  // 0043F2FF push eax
    Push(c, c.esi);  // 0043F300 push esi
    W32(c.esp + 0x90u, 0x1u);  // 0043F301 mov dword ptr [esp+0x90], 0x01
    CallAt(c, R32(0x922548u), 0x0043F312);  // 0043F30C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0043F312 add esp, 0x0C
    c.ecx = c.esp + 0x8Cu;  // 0043F315 lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, c.edi);  // 0043F31C mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x0043F328);  // 0043F323 call 0x0011D640
    if (c.ebx != 0) {  // 0043F32A jz 0x0043F338
        c.ecx = R32(c.esp + 0x90u);  // 0043F32C mov ecx, [esp+0x90]
        c.ecx = c.ecx - 1u;  // 0043F333 dec ecx
        if (c.ebx != c.ecx) goto loc_0043F376;  // 0043F336 jnz 0x0043F376
    }
    Push(c, 0x7F765Cu);  // 0043F338 push 0x7F765C
    c.ecx = c.esp + 0x14u;  // 0043F33D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0043F346);  // 0043F341 call 0x0011EB50
    Push(c, 0x0u);  // 0043F346 push 0x00
    Push(c, 0x0u);  // 0043F348 push 0x00
    Push(c, 0x0u);  // 0043F34A push 0x00
    c.edx = c.esp + 0x1Cu;  // 0043F34C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0043F350 push edx
    Push(c, c.esi);  // 0043F351 push esi
    W32(c.esp + 0x98u, 0x2u);  // 0043F352 mov dword ptr [esp+0x98], 0x02
    CallAt(c, R32(0x9221DCu), 0x0043F363);  // 0043F35D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0043F363 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0043F366 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.edi);  // 0043F36A mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x0043F376);  // 0043F371 call 0x0011D640
loc_0043F376:
    Push(c, 0x41200000u);  // 0043F376 push 0x41200000
    c.eax = c.esp + 0x2Cu;  // 0043F37B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0043F37F push eax
    Push(c, c.esi);  // 0043F380 push esi
    CallAt(c, R32(0x9227A4u), 0x0043F387);  // 0043F381 call [0x009227A4]
    c.eax = R32(0x921CBCu);  // 0043F387 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0043F38C add esp, 0x0C
    if (c.eax != 0) {  // 0043F391 jz 0x0043F398
        c.eax = c.eax + 0x4u;  // 0043F393 add eax, 0x04
        goto loc_0043F39A;  // 0043F396 jmp 0x0043F39A
    }
    c.eax = 0u;  // 0043F398 xor eax, eax
loc_0043F39A:
    c.edi = R32(c.eax);  // 0043F39A mov edi, [eax]
    Push(c, 0x14u);  // 0043F39C push 0x14
    CallAt(c, R32(0x922928u), 0x0043F3A4);  // 0043F39E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043F3A4 add esp, 0x04
    if (c.eax != 0) {  // 0043F3A9 jz 0x0043F3C7
        c.ecx = R32(c.esp + 0x14u);  // 0043F3AB mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4BCCu);  // 0043F3AF mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x41EC30u);  // 0043F3B5 mov dword ptr [eax+0x04], 0x41EC30
        W32(c.eax + 0x8u, c.edi);  // 0043F3BC mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0043F3BF mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ecx);  // 0043F3C2 mov [eax+0x10], ecx
        goto loc_0043F3C9;  // 0043F3C5 jmp 0x0043F3C9
    }
    c.eax = 0u;  // 0043F3C7 xor eax, eax
loc_0043F3C9:
    Push(c, 0x0u);  // 0043F3C9 push 0x00
    Push(c, c.eax);  // 0043F3CB push eax
    Push(c, c.edi);  // 0043F3CC push edi
    Push(c, 0x0u);  // 0043F3CD push 0x00
    Push(c, 0x0u);  // 0043F3CF push 0x00
    Push(c, 0x0u);  // 0043F3D1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0043F3D9);  // 0043F3D3 call [0x0092216C]
    Push(c, 0xCu);  // 0043F3D9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0043F3E1);  // 0043F3DB call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0043F3E1 add esp, 0x1C
    if (c.eax != 0) {  // 0043F3E6 jz 0x0043F3FA
        W32(c.eax, 0x7F5BA0u);  // 0043F3E8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x424FC0u);  // 0043F3EE mov dword ptr [eax+0x04], 0x424FC0
        W32(c.eax + 0x8u, c.esi);  // 0043F3F5 mov [eax+0x08], esi
        goto loc_0043F3FC;  // 0043F3F8 jmp 0x0043F3FC
    }
    c.eax = 0u;  // 0043F3FA xor eax, eax
loc_0043F3FC:
    Push(c, 0x0u);  // 0043F3FC push 0x00
    Push(c, c.eax);  // 0043F3FE push eax
    Push(c, c.esi);  // 0043F3FF push esi
    Push(c, 0x0u);  // 0043F400 push 0x00
    Push(c, 0x0u);  // 0043F402 push 0x00
    Push(c, 0x0u);  // 0043F404 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0043F40C);  // 0043F406 call [0x0092216C]
    Push(c, 0x3E800000u);  // 0043F40C push 0x3E800000
    CallAt(c, R32(0x922230u), 0x0043F417);  // 0043F411 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0043F417 fadd [0x0083EBF8]
    FstpF(c, c.esp + 0x34u);  // 0043F41D fstp [esp+0x34]
    c.edx = R32(c.esp + 0x34u);  // 0043F421 mov edx, [esp+0x34]
    Push(c, c.edx);  // 0043F425 push edx
    CallAt(c, 0x0011E4F0, 0x0043F42B);  // 0043F426 call 0x0011E4F0
    c.edx = R32(c.esp + 0xB0u);  // 0043F42B mov edx, [esp+0xB0]
    c.esp = c.esp + 0x20u;  // 0043F432 add esp, 0x20
    c.ebx = c.ebx + 1u;  // 0043F435 inc ebx
    c.eax = 0u;  // 0043F436 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edx)) ? 1u : 0u);  // 0043F43A setl al
    if (c.eax != 0) goto loc_0043F1C0;  // 0043F43F jnz 0x0043F1C0
loc_0043F445:
    Push(c, c.ecx);  // 0043F445 push ecx
    c.eax = c.esp;  // 0043F446 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0043F448 mov [esp+0x94], esp
    W32(c.eax, c.ebp);  // 0043F44F mov [eax], ebp
    CallAt(c, 0x0018F890, 0x0043F456);  // 0043F451 call 0x0018F890
    c.ecx = R32(c.eax);  // 0043F456 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0043F458 add esp, 0x04
    if (c.ecx == 0x10u) {  // 0043F45E jnz 0x0043F47C
        c.eax = R32(c.esp + 0x94u);  // 0043F460 mov eax, [esp+0x94]
        Push(c, c.eax);  // 0043F467 push eax
        Push(c, c.ecx);  // 0043F468 push ecx
        c.eax = c.esp;  // 0043F469 mov eax, esp
        W32(c.esp + 0x98u, c.esp);  // 0043F46B mov [esp+0x98], esp
        W32(c.eax, c.ebp);  // 0043F472 mov [eax], ebp
        CallAt(c, 0x00436650, 0x0043F479);  // 0043F474 call 0x00436650
        c.esp = c.esp + 0x8u;  // 0043F479 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 0043F47C mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 0043F480 pop edi
    c.esi = Pop(c);  // 0043F481 pop esi
    c.ebp = Pop(c);  // 0043F482 pop ebp
    W32(c.fs_base, c.ecx);  // 0043F483 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043F48A pop ebx
    c.esp = c.esp + 0x78u;  // 0043F48B add esp, 0x78
    return Ret(c);  // 0043F48E ret
}

// BroLvl_prologue_Event3BacktrackMortar (00446150): calls StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), the script interface's GScr_GetEntArray ("event3_backtrack_trigger"), the script interface's GScr_GetEntArray ("event3_backtrack_mortar"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_FindZone ("prologue_zone05"), Scr_WaitTill, the script interface's GScr_IsZoneLoaded, Scr_Wait, BroLvl_prologue_AllSquadBelowHeight, BroScr_MortarThinkWithDefaults, the script interface's ScrEnt_GetOrigin, BroLvl_prologue_GetTime_shellshocked_default, the script interface's GScr_IsZoneLoaded, Scr_Wait, the script interface's GScr_IsZoneLoaded, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_MortarThinkWithDefaults, the script interface's ScrEnt_GetOrigin, BroLvl_prologue_GetTime_shellshocked_default; threads of BroLvl_prologue_CeilingDust; in an SEH frame, its script strings released
void BroLvl_prologue_Event3BacktrackMortar(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00446150 push 0xFFFFFFFF
    Push(c, 0x33CEE6u);  // 00446152 push 0x33CEE6
    c.eax = R32(c.fs_base);  // 00446157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044615D push eax
    W32(c.fs_base, c.esp);  // 0044615E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00446165 sub esp, 0x48
    c.ecx = R32(0x921CBCu);  // 00446168 mov ecx, [0x00921CBC]
    Push(c, c.ebx);  // 0044616E push ebx
    Push(c, c.ebp);  // 0044616F push ebp
    Push(c, c.esi);  // 00446170 push esi
    Push(c, c.edi);  // 00446171 push edi
    Push(c, 0x7F7C7Cu);  // 00446172 push 0x7F7C7C
    c.eax = c.esp + 0x18u;  // 00446177 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044617B push eax
    c.ecx = c.ecx + 0x488u;  // 0044617C add ecx, 0x488
    W32(c.esp + 0x1Cu, 0xD4F7F8B4u);  // 00446182 mov dword ptr [esp+0x1C], 0xD4F7F8B4
    CallAt(c, 0x00461120, 0x0044618F);  // 0044618A call 0x00461120
    c.ecx = c.eax;  // 0044618F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00446196);  // 00446191 call 0x0011DD20
    Push(c, 0x7F7CB4u);  // 00446196 push 0x7F7CB4
    c.ecx = c.esp + 0x18u;  // 0044619B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004461A4);  // 0044619F call 0x0011EB50
    Push(c, 0x0u);  // 004461A4 push 0x00
    Push(c, 0x0u);  // 004461A6 push 0x00
    Push(c, 0x0u);  // 004461A8 push 0x00
    c.ecx = c.esp + 0x20u;  // 004461AA lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004461AE push 0xD786B4C
    Push(c, c.ecx);  // 004461B3 push ecx
    W32(c.esp + 0x74u, 0x0u);  // 004461B4 mov dword ptr [esp+0x74], 0x00
    CallAt(c, R32(0x9221C4u), 0x004461C2);  // 004461BC call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004461C2 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004461C5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004461C8 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 004461CC mov [esp+0x18], eax
    W32(c.esp + 0x60u, c.esi);  // 004461D0 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x004461D9);  // 004461D4 call 0x0011D640
    Push(c, 0x7F7C9Cu);  // 004461D9 push 0x7F7C9C
    c.ecx = c.esp + 0x18u;  // 004461DE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004461E7);  // 004461E2 call 0x0011EB50
    Push(c, 0x0u);  // 004461E7 push 0x00
    Push(c, 0x0u);  // 004461E9 push 0x00
    Push(c, 0x0u);  // 004461EB push 0x00
    c.edx = c.esp + 0x20u;  // 004461ED lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004461F1 push 0xD786B4C
    Push(c, c.edx);  // 004461F6 push edx
    W32(c.esp + 0x74u, 0x1u);  // 004461F7 mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221C4u), 0x00446205);  // 004461FF call [0x009221C4]
    c.edi = c.eax;  // 00446205 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00446207 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0044620A lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 0044620E mov [esp+0x2C], edi
    W32(c.esp + 0x60u, c.esi);  // 00446212 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0044621B);  // 00446216 call 0x0011D640
    Push(c, 0x83AB88u);  // 0044621B push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00446220 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00446229);  // 00446224 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 00446229 lea eax, [esp+0x40]
    Push(c, c.edi);  // 0044622D push edi
    Push(c, c.eax);  // 0044622E push eax
    W32(c.esp + 0x68u, 0x2u);  // 0044622F mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x922B20u), 0x0044623D);  // 00446237 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0044623D mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0044623F mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00446243 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00446246 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0044624A mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0044624D push 0x00
    c.ecx = c.esp + 0x40u;  // 0044624F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00446253 push ecx
    c.edx = c.esp + 0x24u;  // 00446254 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00446258 push edx
    W32(c.esp + 0x50u, c.eax);  // 00446259 mov [esp+0x50], eax
    CallAt(c, R32(0x9222F0u), 0x00446263);  // 0044625D call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00446263 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00446266 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0044626A mov ebp, eax
    W32(c.esp + 0x60u, c.esi);  // 0044626C mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00446275);  // 00446270 call 0x0011D640
    Push(c, 0x7F66F8u);  // 00446275 push 0x7F66F8
    c.ecx = c.esp + 0x18u;  // 0044627A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00446283);  // 0044627E call 0x0011EB50
    W32(c.esp + 0x60u, 0x3u);  // 00446283 mov dword ptr [esp+0x60], 0x03
    c.eax = c.esp + 0x14u;  // 0044628B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0044628F push eax
    CallAt(c, R32(0x922494u), 0x00446296);  // 00446290 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 00446296 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00446299 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 0044629D mov ebx, eax
    W32(c.esp + 0x60u, c.esi);  // 0044629F mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x004462A8);  // 004462A3 call 0x0011D640
loc_004462A8:
    c.eax = 0xE2A210CFu;  // 004462A8 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004462AD push eax
    Push(c, c.ecx);  // 004462AE push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004462AF mov ecx, [esp+0x20]
    c.eax = c.esp;  // 004462B3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004462B5 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 004462B9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004462C0);  // 004462BB call 0x0011E570
    Push(c, c.ebx);  // 004462C0 push ebx
    CallAt(c, R32(0x9224A0u), 0x004462C7);  // 004462C1 call [0x009224A0]
    c.esp = c.esp + 0xCu;  // 004462C7 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 004462CC jz 0x004462DD
        Push(c, 0x3DCCCCCDu);  // 004462CE push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x004462D8);  // 004462D3 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004462D8 add esp, 0x04
        goto loc_004462A8;  // 004462DB jmp 0x004462A8
    }
    c.edx = c.esp + 0x13u;  // 004462DD lea edx, [esp+0x13]
    Push(c, c.edx);  // 004462E1 push edx
    CallAt(c, 0x0042C220, 0x004462E7);  // 004462E2 call 0x0042C220
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004462E7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004462E9 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_004463F1;  // 004462EE jnz 0x004463F1
    LoadSS(c, 0, R32(0x83EB20u));  // 004462F4 movss xmm0, dword ptr [0x0083EB20]
    c.eax = 0xD4F7F8B4u;  // 004462FC mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00446301 push eax
    c.eax = R32(0x922EA4u);  // 00446302 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00446307 push eax
    Push(c, c.eax);  // 00446308 push eax
    Push(c, c.eax);  // 00446309 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0044630A movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 00446310 movss xmm0, dword ptr [0x0083EC30]
    c.eax = R32(c.esp + 0x24u);  // 00446318 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0044631C push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044631D movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 00446323 mov ecx, [esp+0x30]
    LoadSS(c, 0, R32(0x7F7684u));  // 00446327 movss xmm0, dword ptr [0x007F7684]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044632F movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00446335 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00446339 push ecx
    Push(c, c.edx);  // 0044633A push edx
    Push(c, c.ecx);  // 0044633B push ecx
    c.eax = c.esp;  // 0044633C mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0044633E mov [esp+0x50], esp
    W32(c.eax, c.ebp);  // 00446342 mov [eax], ebp
    CallAt(c, 0x0016FA40, 0x00446349);  // 00446344 call 0x0016FA40
    c.eax = R32(0x921CBCu);  // 00446349 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x20u;  // 0044634E add esp, 0x20
    if (c.eax != 0) {  // 00446353 jz 0x0044635A
        c.esi = c.eax + 0x4u;  // 00446355 lea esi, [eax+0x04]
        goto loc_0044635C;  // 00446358 jmp 0x0044635C
    }
    c.esi = 0u;  // 0044635A xor esi, esi
loc_0044635C:
    c.eax = R32(0x921CD0u);  // 0044635C mov eax, [0x00921CD0]
    LoadSS(c, 0, R32(0x83EBA8u));  // 00446361 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.eax);  // 00446369 push eax
    c.ecx = c.esp + 0x50u;  // 0044636A lea ecx, [esp+0x50]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0044636E movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 00446374 movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.ecx);  // 0044637C push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044637D movss [esp+0x30], xmm0
    CallAt(c, R32(0x922B20u), 0x00446389);  // 00446383 call [0x00922B20]
    c.ecx = R32(c.esi);  // 00446389 mov ecx, [esi]
    c.edx = R32(c.eax);  // 0044638B mov edx, [eax]
    c.esi = R32(c.eax + 0x4u);  // 0044638D mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00446390 mov eax, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 00446393 add esp, 0x04
    c.edi = c.esp;  // 00446396 mov edi, esp
    W8(c.edi, uint8_t(0x0u));  // 00446398 mov byte ptr [edi], 0x00
    Push(c, c.ecx);  // 0044639B push ecx
    c.edi = c.esp;  // 0044639C mov edi, esp
    W8(c.edi, uint8_t(0x0u));  // 0044639E mov byte ptr [edi], 0x00
    c.edi = R32(c.esp + 0x2Cu);  // 004463A1 mov edi, [esp+0x2C]
    Push(c, c.edi);  // 004463A5 push edi
    c.edi = R32(c.esp + 0x34u);  // 004463A6 mov edi, [esp+0x34]
    Push(c, c.edi);  // 004463AA push edi
    c.esp = c.esp - 0xCu;  // 004463AB sub esp, 0x0C
    c.edi = c.esp;  // 004463AE mov edi, esp
    W32(c.edi, c.edx);  // 004463B0 mov [edi], edx
    W32(c.edi + 0x4u, c.esi);  // 004463B2 mov [edi+0x04], esi
    Push(c, c.ecx);  // 004463B5 push ecx
    W32(c.edi + 0x8u, c.eax);  // 004463B6 mov [edi+0x08], eax
    c.eax = c.esp;  // 004463B9 mov eax, esp
    W32(c.eax, c.ecx);  // 004463BB mov [eax], ecx
    CallAt(c, 0x0041FEC0, 0x004463C2);  // 004463BD call 0x0041FEC0
    Push(c, c.ebx);  // 004463C2 push ebx
    CallAt(c, R32(0x9224A0u), 0x004463C9);  // 004463C3 call [0x009224A0]
    c.esp = c.esp + 0x24u;  // 004463C9 add esp, 0x24
    if ((c.eax & 0xFF) != 0) goto loc_004462A8;  // 004463CE jnz 0x004462A8
loc_004463D4:
    Push(c, 0x3DCCCCCDu);  // 004463D4 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004463DE);  // 004463D9 call 0x0011E4F0
    Push(c, c.ebx);  // 004463DE push ebx
    CallAt(c, R32(0x9224A0u), 0x004463E5);  // 004463DF call [0x009224A0]
    c.esp = c.esp + 0x8u;  // 004463E5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004463D4;  // 004463EA jz 0x004463D4
    goto loc_004462A8;  // 004463EC jmp 0x004462A8
loc_004463F1:
    c.eax = R32(0x921CBCu);  // 004463F1 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004463F8 jz 0x004463FF
        c.eax = c.eax + 0x4u;  // 004463FA add eax, 0x04
        goto loc_00446401;  // 004463FD jmp 0x00446401
    }
    c.eax = 0u;  // 004463FF xor eax, eax
loc_00446401:
    c.esi = R32(c.eax);  // 00446401 mov esi, [eax]
    Push(c, 0xCu);  // 00446403 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044640B);  // 00446405 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044640B add esp, 0x04
    if (c.eax != 0) {  // 00446410 jz 0x00446424
        W32(c.eax, 0x7F5BA0u);  // 00446412 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42BEF0u);  // 00446418 mov dword ptr [eax+0x04], 0x42BEF0
        W32(c.eax + 0x8u, c.esi);  // 0044641F mov [eax+0x08], esi
        goto loc_00446426;  // 00446422 jmp 0x00446426
    }
    c.eax = 0u;  // 00446424 xor eax, eax
loc_00446426:
    Push(c, 0x0u);  // 00446426 push 0x00
    Push(c, c.eax);  // 00446428 push eax
    Push(c, c.esi);  // 00446429 push esi
    Push(c, 0x0u);  // 0044642A push 0x00
    Push(c, 0x0u);  // 0044642C push 0x00
    Push(c, 0x0u);  // 0044642E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00446436);  // 00446430 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB20u));  // 00446436 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 0044643E add esp, 0x18
    c.eax = 0xD4F7F8B4u;  // 00446441 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00446446 push eax
    c.eax = R32(0x922EA4u);  // 00446447 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0044644C push eax
    Push(c, c.eax);  // 0044644D push eax
    Push(c, c.eax);  // 0044644E push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044644F movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 00446455 movss xmm0, dword ptr [0x0083EC30]
    c.edx = R32(c.esp + 0x38u);  // 0044645D mov edx, [esp+0x38]
    Push(c, c.edx);  // 00446461 push edx
    c.edx = R32(c.esp + 0x40u);  // 00446462 mov edx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00446466 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F7684u));  // 0044646C movss xmm0, dword ptr [0x007F7684]
    c.eax = R32(c.esp + 0x38u);  // 00446474 mov eax, [esp+0x38]
    Push(c, c.eax);  // 00446478 push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00446479 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 0044647F mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00446483 push ecx
    Push(c, c.ecx);  // 00446484 push ecx
    c.eax = c.esp;  // 00446485 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00446487 mov [esp+0x50], esp
    W32(c.eax, c.edx);  // 0044648B mov [eax], edx
    CallAt(c, 0x0016FA40, 0x00446492);  // 0044648D call 0x0016FA40
    c.eax = R32(0x921CBCu);  // 00446492 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x20u;  // 00446497 add esp, 0x20
    if (c.eax != 0) {  // 0044649C jz 0x004464A3
        c.esi = c.eax + 0x4u;  // 0044649E lea esi, [eax+0x04]
        goto loc_004464A5;  // 004464A1 jmp 0x004464A5
    }
    c.esi = 0u;  // 004464A3 xor esi, esi
loc_004464A5:
    c.eax = R32(0x921CD0u);  // 004464A5 mov eax, [0x00921CD0]
    LoadSS(c, 0, R32(0x83EBA8u));  // 004464AA movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.eax);  // 004464B2 push eax
    c.ecx = c.esp + 0x44u;  // 004464B3 lea ecx, [esp+0x44]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004464B7 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 004464BD movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.ecx);  // 004464C5 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004464C6 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922B20u), 0x004464D2);  // 004464CC call [0x00922B20]
    c.ecx = R32(c.esi);  // 004464D2 mov ecx, [esi]
    c.edx = R32(c.eax);  // 004464D4 mov edx, [eax]
    c.esi = R32(c.eax + 0x4u);  // 004464D6 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004464D9 mov eax, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 004464DC add esp, 0x04
    c.edi = c.esp;  // 004464DF mov edi, esp
    W8(c.edi, uint8_t(0x0u));  // 004464E1 mov byte ptr [edi], 0x00
    Push(c, c.ecx);  // 004464E4 push ecx
    c.edi = c.esp;  // 004464E5 mov edi, esp
    W8(c.edi, uint8_t(0x0u));  // 004464E7 mov byte ptr [edi], 0x00
    c.edi = R32(c.esp + 0x34u);  // 004464EA mov edi, [esp+0x34]
    Push(c, c.edi);  // 004464EE push edi
    c.edi = R32(c.esp + 0x34u);  // 004464EF mov edi, [esp+0x34]
    Push(c, c.edi);  // 004464F3 push edi
    c.esp = c.esp - 0xCu;  // 004464F4 sub esp, 0x0C
    c.edi = c.esp;  // 004464F7 mov edi, esp
    W32(c.edi, c.edx);  // 004464F9 mov [edi], edx
    W32(c.edi + 0x4u, c.esi);  // 004464FB mov [edi+0x04], esi
    Push(c, c.ecx);  // 004464FE push ecx
    W32(c.edi + 0x8u, c.eax);  // 004464FF mov [edi+0x08], eax
    c.eax = c.esp;  // 00446502 mov eax, esp
    W32(c.eax, c.ecx);  // 00446504 mov [eax], ecx
    CallAt(c, 0x0041FEC0, 0x0044650B);  // 00446506 call 0x0041FEC0
    c.ecx = R32(c.esp + 0x78u);  // 0044650B mov ecx, [esp+0x78]
    c.esp = c.esp + 0x20u;  // 0044650F add esp, 0x20
    c.edi = Pop(c);  // 00446512 pop edi
    c.esi = Pop(c);  // 00446513 pop esi
    c.ebp = Pop(c);  // 00446514 pop ebp
    W32(c.fs_base, c.ecx);  // 00446515 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044651C pop ebx
    c.esp = c.esp + 0x54u;  // 0044651D add esp, 0x54
    return Ret(c);  // 00446520 ret
}

// BroLvl_prologue_Event1StukaFlyby (00451DC0): calls the script interface's GScr_GetNode ("targetname", "event1_chain1"), the script interface's GScr_SetGoalNode, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize, the script interface's GScr_SetGoalEntity, BroLvl_prologue_SpawnVehicleDrone ("ARPL_StukaBy_New_1", "event1_stuka1_path"), the script interface's GScr_GetEntArray ("event1_aa_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("event1_drones1b"), Scr_Wait, BroLvl_prologue_Event1Mortars; sets to 1 the bytes +0x3C, +0x14 of an object it holds (the level object for a notify); threads of BroScr_NotifyEntsByTargetname; in an SEH frame, its script strings released
void BroLvl_prologue_Event1StukaFlyby(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00451DC0 push 0xFFFFFFFF
    Push(c, 0x33D756u);  // 00451DC2 push 0x33D756
    c.eax = R32(c.fs_base);  // 00451DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00451DCD push eax
    W32(c.fs_base, c.esp);  // 00451DCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00451DD5 sub esp, 0x14
    Push(c, c.ebx);  // 00451DD8 push ebx
    Push(c, c.ebp);  // 00451DD9 push ebp
    Push(c, c.esi);  // 00451DDA push esi
    Push(c, c.edi);  // 00451DDB push edi
    Push(c, 0x82DDA8u);  // 00451DDC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00451DE1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00451DEA);  // 00451DE5 call 0x0011EB50
    c.esi = 0u;  // 00451DEA xor esi, esi
    Push(c, 0x7F86ECu);  // 00451DEC push 0x7F86EC
    c.ecx = c.esp + 0x14u;  // 00451DF1 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 00451DF5 mov [esp+0x30], esi
    CallAt(c, 0x0011EB50, 0x00451DFE);  // 00451DF9 call 0x0011EB50
    Push(c, c.esi);  // 00451DFE push esi
    Push(c, c.esi);  // 00451DFF push esi
    c.eax = c.esp + 0x1Cu;  // 00451E00 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00451E04 push eax
    c.ecx = c.esp + 0x1Cu;  // 00451E05 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00451E09 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00451E0A mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00451E15);  // 00451E0F call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00451E15 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00451E18 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 00451E1D mov [esp+0x18], eax
    if (ua == ub) {  // 00451E21 jnz 0x00451E27
        W32(c.esp + 0x18u, c.esi);  // 00451E23 mov [esp+0x18], esi
    }
    c.ecx = c.esp + 0x10u;  // 00451E27 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00451E2B mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00451E35);  // 00451E30 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00451E35 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 00451E39 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00451E42);  // 00451E3D call 0x0011D640
    c.edx = R32(0x921CBCu);  // 00451E42 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x7F8u);  // 00451E48 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 00451E4E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00451E52 push ecx
    Push(c, c.eax);  // 00451E53 push eax
    CallAt(c, R32(0x922618u), 0x00451E5A);  // 00451E54 call [0x00922618]
    c.eax = R32(0x921CBCu);  // 00451E5A mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x888u);  // 00451E5F mov ecx, [eax+0x888]
    c.edx = 0u;  // 00451E65 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00451E67 add esp, 0x08
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 00451E6C setnle dl
    c.ecx = c.edx;  // 00451E6F mov ecx, edx
    if (c.ecx == c.esi) goto loc_00451F2A;  // 00451E73 jz 0x00451F2A
    c.edi = 0u;  // 00451E79 xor edi, edi
    c.esi = 0x1u;  // 00451E7B mov esi, 0x01
loc_00451E80:
    c.ebp = c.eax + 0x880u;  // 00451E80 lea ebp, [eax+0x880]
    c.eax = R32(c.ebp + 0x8u);  // 00451E86 mov eax, [ebp+0x08]
    c.ebx = c.esi - 0x1u;  // 00451E89 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 00451E8E jb 0x00451E9C
        c.eax = c.esi + 0x3u;  // 00451E90 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00451E93 push eax
        Push(c, c.esi);  // 00451E94 push esi
        c.ecx = c.ebp;  // 00451E95 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00451E9C);  // 00451E97 call 0x00015A90
    }
    c.ecx = R32(c.ebp);  // 00451E9C mov ecx, [ebp]
    c.edx = c.esp + 0x14u;  // 00451E9F lea edx, [esp+0x14]
    c.ecx = c.ecx + c.edi;  // 00451EA3 add ecx, edi
    Push(c, c.edx);  // 00451EA5 push edx
    CallAt(c, 0x00119EF0, 0x00451EAB);  // 00451EA6 call 0x00119EF0
    c.ebp = R32(0x921CBCu);  // 00451EAB mov ebp, [0x00921CBC]
    c.eax = R32(c.ebp + 0x888u);  // 00451EB1 mov eax, [ebp+0x888]
    c.ebp = c.ebp + 0x880u;  // 00451EB7 add ebp, 0x880
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x2Cu, 0x2u);  // 00451EBF mov dword ptr [esp+0x2C], 0x02
    if (ua >= ub) {  // 00451EC7 jb 0x00451ED5
        c.eax = c.esi + 0x3u;  // 00451EC9 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00451ECC push eax
        Push(c, c.esi);  // 00451ECD push esi
        c.ecx = c.ebp;  // 00451ECE mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00451ED5);  // 00451ED0 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 00451ED5 mov eax, [ebp]
    c.ecx = R32(0x921CBCu);  // 00451ED8 mov ecx, [0x00921CBC]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00451EDE mov ecx, [ecx+0x7F8]
    c.eax = c.eax + c.edi;  // 00451EE4 add eax, edi
    c.eax = R32(c.eax);  // 00451EE6 mov eax, [eax]
    Push(c, c.ecx);  // 00451EE8 push ecx
    Push(c, c.eax);  // 00451EE9 push eax
    CallAt(c, R32(0x92268Cu), 0x00451EF0);  // 00451EEA call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 00451EF0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00451EF3 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00451EF7 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00451F04);  // 00451EFF call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00451F04 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x888u);  // 00451F09 mov ecx, [eax+0x888]
    c.esi = c.esi + 1u;  // 00451F0F inc esi
    c.ebx = 0u;  // 00451F10 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 00451F12 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00451F15 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00451F1A setl bl
    c.ecx = c.ebx;  // 00451F1D mov ecx, ebx
    if (c.ecx != 0) goto loc_00451E80;  // 00451F21 jnz 0x00451E80
    c.edi = c.edi | 0xFFFFFFFFu;  // 00451F27 or edi, 0xFFFFFFFF
loc_00451F2A:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00451F2A movss xmm0, dword ptr [0x0083EBA8]
    c.esi = c.eax + 0x4u;  // 00451F32 lea esi, [eax+0x04]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00451F35 mov byte ptr [esp+0x14], 0x01
    c.eax = R32(c.esp + 0x14u);  // 00451F3A mov eax, [esp+0x14]
    Push(c, c.eax);  // 00451F3E push eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00451F3F mov byte ptr [esp+0x18], 0x00
    c.ecx = R32(c.esp + 0x18u);  // 00451F44 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00451F48 push ecx
    Push(c, c.ecx);  // 00451F49 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00451F4A mov [esp+0x28], esp
    c.eax = c.esp;  // 00451F4E mov eax, esp
    Push(c, c.ecx);  // 00451F50 push ecx
    c.ecx = c.esp;  // 00451F51 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00451F53 mov [esp+0x2C], esp
    Push(c, 0x7F4ED4u);  // 00451F57 push 0x7F4ED4
    W32(c.eax, c.xmm[0].u[0]);  // 00451F5C movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00451F65);  // 00451F60 call 0x0011EB50
    Push(c, c.ecx);  // 00451F65 push ecx
    c.eax = c.esp;  // 00451F66 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00451F68 mov [esp+0x28], esp
    W32(c.eax, 0x2710u);  // 00451F6C mov dword ptr [eax], 0x2710
    c.edx = R32(0x922EA4u);  // 00451F72 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 00451F78 push edx
    Push(c, c.ecx);  // 00451F79 push ecx
    c.ecx = c.esp;  // 00451F7A mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00451F7C mov [esp+0x30], esp
    Push(c, 0x7F86D8u);  // 00451F80 push 0x7F86D8
    W32(c.esp + 0x4Cu, 0x3u);  // 00451F85 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011EB50, 0x00451F92);  // 00451F8D call 0x0011EB50
    c.eax = 0x229C91ACu;  // 00451F92 mov eax, 0x229C91AC
    Push(c, c.eax);  // 00451F97 push eax
    Push(c, c.ecx);  // 00451F98 push ecx
    c.ecx = R32(c.esi);  // 00451F99 mov ecx, [esi]
    c.eax = c.esp;  // 00451F9B mov eax, esp
    c.edx = c.esp + 0x34u;  // 00451F9D lea edx, [esp+0x34]
    W32(c.esp + 0x40u, c.esp);  // 00451FA1 mov [esp+0x40], esp
    Push(c, c.edx);  // 00451FA5 push edx
    W32(c.eax, c.ecx);  // 00451FA6 mov [eax], ecx
    W32(c.esp + 0x54u, c.edi);  // 00451FA8 mov [esp+0x54], edi
    CallAt(c, 0x0044E120, 0x00451FB1);  // 00451FAC call 0x0044E120
    c.esp = c.esp + 0x28u;  // 00451FB1 add esp, 0x28
    Push(c, 0x7F65C0u);  // 00451FB4 push 0x7F65C0
    c.ecx = c.esp + 0x18u;  // 00451FB9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00451FC2);  // 00451FBD call 0x0011EB50
    Push(c, 0x0u);  // 00451FC2 push 0x00
    Push(c, 0x0u);  // 00451FC4 push 0x00
    Push(c, 0x0u);  // 00451FC6 push 0x00
    c.eax = c.esp + 0x20u;  // 00451FC8 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00451FCC push 0xD786B4C
    Push(c, c.eax);  // 00451FD1 push eax
    W32(c.esp + 0x40u, 0x4u);  // 00451FD2 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x00451FE0);  // 00451FDA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00451FE0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00451FE3 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00451FE7 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00451FE9 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00451FF2);  // 00451FED call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00451FF2 xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00451FF5 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00451FFB movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x18u);  // 00452003 push 0x18
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00452005 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00452011);  // 0045200B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00452011 add esp, 0x04
    if (c.eax != 0) {  // 00452016 jz 0x0045203F
        c.ecx = R32(c.esp + 0x10u);  // 00452018 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 0045201C mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A4Cu);  // 00452020 mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x425ED0u);  // 00452026 mov dword ptr [eax+0x04], 0x425ED0
        W32(c.eax + 0x8u, c.esi);  // 0045202D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00452030 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 00452033 mov ecx, [esp+0x1C]
        W32(c.eax + 0x10u, c.edx);  // 00452037 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0045203A mov [eax+0x14], ecx
        goto loc_00452041;  // 0045203D jmp 0x00452041
    }
    c.eax = 0u;  // 0045203F xor eax, eax
loc_00452041:
    Push(c, 0x0u);  // 00452041 push 0x00
    Push(c, c.eax);  // 00452043 push eax
    Push(c, c.esi);  // 00452044 push esi
    Push(c, 0x0u);  // 00452045 push 0x00
    Push(c, 0x0u);  // 00452047 push 0x00
    Push(c, 0x0u);  // 00452049 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00452051);  // 0045204B call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00452051 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00452056 add esp, 0x18
    if (c.eax != 0) {  // 0045205B jz 0x00452062
        c.esi = c.eax + 0x4u;  // 0045205D lea esi, [eax+0x04]
        goto loc_00452064;  // 00452060 jmp 0x00452064
    }
    c.esi = 0u;  // 00452062 xor esi, esi
loc_00452064:
    Push(c, 0x7F72A4u);  // 00452064 push 0x7F72A4
    c.ecx = c.esp + 0x24u;  // 00452069 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00452072);  // 0045206D call 0x0011EB50
    c.edx = R32(c.esi);  // 00452072 mov edx, [esi]
    Push(c, c.eax);  // 00452074 push eax
    Push(c, c.ecx);  // 00452075 push ecx
    c.eax = c.esp;  // 00452076 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00452078 mov [esp+0x24], esp
    Push(c, 0x135ED0u);  // 0045207C push 0x135ED0
    Push(c, 0x0u);  // 00452081 push 0x00
    Push(c, 0x0u);  // 00452083 push 0x00
    Push(c, 0x0u);  // 00452085 push 0x00
    Push(c, 0x0u);  // 00452087 push 0x00
    W32(c.esp + 0x48u, 0x5u);  // 00452089 mov dword ptr [esp+0x48], 0x05
    W32(c.eax, c.edx);  // 00452091 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00452098);  // 00452093 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00452098 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0045209B lea ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.edi);  // 0045209F mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004520A8);  // 004520A3 call 0x0011D640
    Push(c, 0x40E00000u);  // 004520A8 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x004520B2);  // 004520AD call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 004520B2 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 004520B7 add esp, 0x04
    if (c.eax != 0) {  // 004520BC jz 0x004520C3
        c.eax = c.eax + 0x4u;  // 004520BE add eax, 0x04
        goto loc_004520C5;  // 004520C1 jmp 0x004520C5
    }
    c.eax = 0u;  // 004520C3 xor eax, eax
loc_004520C5:
    c.eax = R32(c.eax);  // 004520C5 mov eax, [eax]
    Push(c, c.ecx);  // 004520C7 push ecx
    c.ecx = c.esp;  // 004520C8 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004520CA mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 004520CE mov [ecx], eax
    CallAt(c, 0x00445C60, 0x004520D5);  // 004520D0 call 0x00445C60
    c.ecx = R32(c.esp + 0x28u);  // 004520D5 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 004520D9 add esp, 0x04
    c.edi = Pop(c);  // 004520DC pop edi
    c.esi = Pop(c);  // 004520DD pop esi
    c.ebp = Pop(c);  // 004520DE pop ebp
    W32(c.fs_base, c.ecx);  // 004520DF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004520E6 pop ebx
    c.esp = c.esp + 0x20u;  // 004520E7 add esp, 0x20
    return Ret(c);  // 004520EA ret
}

// BroLvl_prologue_SpawnVehicleDrone_Wait_Stuka_FlyBy_2 (004523A0): calls BroLvl_prologue_SpawnVehicleDrone ("Stuka_FlyBy_2", "event2_stuka1_path"), BroLvl_prologue_SpawnVehicleDrone ("Stuka_FlyBy_1", "event2_stuka2_path"), Scr_Wait, the script interface's GScr_GetEntArray ("event2_wall_explosion"), Scr_StartThread_ent_f_f_f_f_f_f_hash_PROLOGUE, the script interface's GScr_PlaySound ("wall_explo"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event2_ceiling_dust"), the script interface's Scr_RandomInt, DynArray_Resize ("dust_ceiling_lg", "dust_ceiling_md", "dust_ceiling_sm"), the script interface's GScr_PlaySound, the script interface's Scr_RandomFloat, Scr_Wait (2 times), the script interface's GScr_Delete, Scr_Free; sets to 1 the bytes +0x14, +0x14 of an object it holds (the level object for a notify); threads of BroScr_MortarThinkWithDefaults; in an SEH frame, its script strings released
void BroLvl_prologue_SpawnVehicleDrone_Wait_Stuka_FlyBy_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004523A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004523A6 push 0xFFFFFFFF
    Push(c, 0x33D7D2u);  // 004523A8 push 0x33D7D2
    Push(c, c.eax);  // 004523AD push eax
    c.eax = R32(0x921CBCu);  // 004523AE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 004523B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004523BA sub esp, 0x28
    Push(c, c.ebx);  // 004523BD push ebx
    Push(c, c.ebp);  // 004523BE push ebp
    c.ebx = 0u;  // 004523BF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 004523C3 push esi
    Push(c, c.edi);  // 004523C4 push edi
    if (ua != ub) {  // 004523C5 jz 0x004523CC
        c.esi = c.eax + 0x4u;  // 004523C7 lea esi, [eax+0x04]
        goto loc_004523CE;  // 004523CA jmp 0x004523CE
    }
    c.esi = 0u;  // 004523CC xor esi, esi
loc_004523CE:
    c.xmm[0] = X86Xmm{};  // 004523CE xorps xmm0, xmm0
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004523D1 mov byte ptr [esp+0x14], 0x01
    c.eax = R32(c.esp + 0x14u);  // 004523D6 mov eax, [esp+0x14]
    Push(c, c.eax);  // 004523DA push eax
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004523DB mov byte ptr [esp+0x18], bl
    c.ecx = R32(c.esp + 0x18u);  // 004523DF mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 004523E3 push ecx
    Push(c, c.ecx);  // 004523E4 push ecx
    W32(c.esp + 0x30u, c.esp);  // 004523E5 mov [esp+0x30], esp
    c.eax = c.esp;  // 004523E9 mov eax, esp
    Push(c, c.ecx);  // 004523EB push ecx
    c.ecx = c.esp;  // 004523EC mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004523EE mov [esp+0x34], esp
    Push(c, 0x7F608Cu);  // 004523F2 push 0x7F608C
    W32(c.eax, c.xmm[0].u[0]);  // 004523F7 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00452400);  // 004523FB call 0x0011EB50
    Push(c, c.ecx);  // 00452400 push ecx
    c.eax = c.esp;  // 00452401 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00452403 mov [esp+0x34], esp
    W32(c.eax, 0x2710u);  // 00452407 mov dword ptr [eax], 0x2710
    c.edx = R32(0x922EA4u);  // 0045240D mov edx, [0x00922EA4]
    Push(c, c.edx);  // 00452413 push edx
    Push(c, c.ecx);  // 00452414 push ecx
    c.ecx = c.esp;  // 00452415 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00452417 mov [esp+0x3C], esp
    Push(c, 0x7F8758u);  // 0045241B push 0x7F8758
    W32(c.esp + 0x60u, c.ebx);  // 00452420 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x00452429);  // 00452424 call 0x0011EB50
    c.eax = 0x229C91ACu;  // 00452429 mov eax, 0x229C91AC
    Push(c, c.eax);  // 0045242E push eax
    Push(c, c.ecx);  // 0045242F push ecx
    c.ecx = R32(c.esi);  // 00452430 mov ecx, [esi]
    c.eax = c.esp;  // 00452432 mov eax, esp
    c.edx = c.esp + 0x48u;  // 00452434 lea edx, [esp+0x48]
    W32(c.esp + 0x48u, c.esp);  // 00452438 mov [esp+0x48], esp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0045243C or ebp, 0xFFFFFFFF
    Push(c, c.edx);  // 0045243F push edx
    W32(c.eax, c.ecx);  // 00452440 mov [eax], ecx
    W32(c.esp + 0x68u, c.ebp);  // 00452442 mov [esp+0x68], ebp
    CallAt(c, 0x0044E120, 0x0045244B);  // 00452446 call 0x0044E120
    c.eax = R32(0x921CBCu);  // 0045244B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x28u;  // 00452450 add esp, 0x28
    if (c.eax != c.ebx) {  // 00452455 jz 0x0045245C
        c.esi = c.eax + 0x4u;  // 00452457 lea esi, [eax+0x04]
        goto loc_0045245E;  // 0045245A jmp 0x0045245E
    }
    c.esi = 0u;  // 0045245C xor esi, esi
loc_0045245E:
    LoadSS(c, 0, R32(0x83EAF4u));  // 0045245E movss xmm0, dword ptr [0x0083EAF4]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00452466 mov byte ptr [esp+0x14], 0x01
    c.eax = R32(c.esp + 0x14u);  // 0045246B mov eax, [esp+0x14]
    Push(c, c.eax);  // 0045246F push eax
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00452470 mov byte ptr [esp+0x18], bl
    c.ecx = R32(c.esp + 0x18u);  // 00452474 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00452478 push ecx
    Push(c, c.ecx);  // 00452479 push ecx
    W32(c.esp + 0x30u, c.esp);  // 0045247A mov [esp+0x30], esp
    c.eax = c.esp;  // 0045247E mov eax, esp
    Push(c, c.ecx);  // 00452480 push ecx
    c.ecx = c.esp;  // 00452481 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00452483 mov [esp+0x34], esp
    Push(c, 0x7F4F38u);  // 00452487 push 0x7F4F38
    W32(c.eax, c.xmm[0].u[0]);  // 0045248C movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00452495);  // 00452490 call 0x0011EB50
    Push(c, c.ecx);  // 00452495 push ecx
    c.eax = c.esp;  // 00452496 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00452498 mov [esp+0x34], esp
    W32(c.eax, 0x2710u);  // 0045249C mov dword ptr [eax], 0x2710
    c.edx = R32(0x922EA4u);  // 004524A2 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 004524A8 push edx
    Push(c, c.ecx);  // 004524A9 push ecx
    c.ecx = c.esp;  // 004524AA mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004524AC mov [esp+0x3C], esp
    Push(c, 0x7F8744u);  // 004524B0 push 0x7F8744
    W32(c.esp + 0x60u, 0x1u);  // 004524B5 mov dword ptr [esp+0x60], 0x01
    CallAt(c, 0x0011EB50, 0x004524C2);  // 004524BD call 0x0011EB50
    c.eax = 0x229C91ACu;  // 004524C2 mov eax, 0x229C91AC
    Push(c, c.eax);  // 004524C7 push eax
    Push(c, c.ecx);  // 004524C8 push ecx
    c.ecx = R32(c.esi);  // 004524C9 mov ecx, [esi]
    c.eax = c.esp;  // 004524CB mov eax, esp
    c.edx = c.esp + 0x48u;  // 004524CD lea edx, [esp+0x48]
    W32(c.esp + 0x48u, c.esp);  // 004524D1 mov [esp+0x48], esp
    Push(c, c.edx);  // 004524D5 push edx
    W32(c.eax, c.ecx);  // 004524D6 mov [eax], ecx
    W32(c.esp + 0x68u, c.ebp);  // 004524D8 mov [esp+0x68], ebp
    CallAt(c, 0x0044E120, 0x004524E1);  // 004524DC call 0x0044E120
    Push(c, 0x3F800000u);  // 004524E1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004524EB);  // 004524E6 call 0x0011E4F0
    c.esp = c.esp + 0x2Cu;  // 004524EB add esp, 0x2C
    Push(c, 0x7F872Cu);  // 004524EE push 0x7F872C
    c.ecx = c.esp + 0x18u;  // 004524F3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004524FC);  // 004524F7 call 0x0011EB50
    Push(c, c.ebx);  // 004524FC push ebx
    Push(c, c.ebx);  // 004524FD push ebx
    Push(c, c.ebx);  // 004524FE push ebx
    c.eax = c.esp + 0x20u;  // 004524FF lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00452503 push 0xD786B4C
    Push(c, c.eax);  // 00452508 push eax
    W32(c.esp + 0x54u, 0x2u);  // 00452509 mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x00452517);  // 00452511 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00452517 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0045251A lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0045251E mov edi, eax
    W32(c.esp + 0x40u, c.ebp);  // 00452520 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00452529);  // 00452524 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF8u));  // 00452529 movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp + 0x14u;  // 00452531 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00452535 push ecx
    Push(c, 0x922EA4u);  // 00452536 push 0x922EA4
    Push(c, 0x922EA4u);  // 0045253B push 0x922EA4
    Push(c, 0x922EA4u);  // 00452540 push 0x922EA4
    c.edx = c.esp + 0x2Cu;  // 00452545 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00452549 push edx
    c.eax = c.esp + 0x34u;  // 0045254A lea eax, [esp+0x34]
    Push(c, c.eax);  // 0045254E push eax
    c.ecx = c.esp + 0x3Cu;  // 0045254F lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00452553 push ecx
    Push(c, c.ecx);  // 00452554 push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00452555 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0045255B movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 00452561 movss xmm0, dword ptr [0x0083EB98]
    c.eax = c.esp;  // 00452569 mov eax, esp
    W32(c.esp + 0x34u, 0xD4F7F8B4u);  // 0045256B mov dword ptr [esp+0x34], 0xD4F7F8B4
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00452573 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.esp);  // 00452579 mov [esp+0x48], esp
    W32(c.eax, c.edi);  // 0045257D mov [eax], edi
    Push(c, 0x16FA40u);  // 0045257F push 0x16FA40
    Push(c, c.ebx);  // 00452584 push ebx
    Push(c, c.ebx);  // 00452585 push ebx
    Push(c, c.ebx);  // 00452586 push ebx
    Push(c, c.ebx);  // 00452587 push ebx
    CallAt(c, 0x0045AE40, 0x0045258D);  // 00452588 call 0x0045AE40
    c.esp = c.esp + 0x34u;  // 0045258D add esp, 0x34
    Push(c, 0x7F4F68u);  // 00452590 push 0x7F4F68
    c.ecx = c.esp + 0x18u;  // 00452595 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0045259E);  // 00452599 call 0x0011EB50
    Push(c, c.ebx);  // 0045259E push ebx
    Push(c, c.ebx);  // 0045259F push ebx
    Push(c, c.ebx);  // 004525A0 push ebx
    c.edx = c.esp + 0x20u;  // 004525A1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004525A5 push edx
    c.ebp = 0x3u;  // 004525A6 mov ebp, 0x03
    Push(c, c.edi);  // 004525AB push edi
    W32(c.esp + 0x54u, c.ebp);  // 004525AC mov [esp+0x54], ebp
    CallAt(c, R32(0x9221DCu), 0x004525B6);  // 004525B0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004525B6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004525B9 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004525BD mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004525CA);  // 004525C5 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004525CA mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 004525D1 jz 0x004525D8
        c.eax = c.eax + 0x4u;  // 004525D3 add eax, 0x04
        goto loc_004525DA;  // 004525D6 jmp 0x004525DA
    }
    c.eax = 0u;  // 004525D8 xor eax, eax
loc_004525DA:
    c.esi = R32(c.eax);  // 004525DA mov esi, [eax]
    Push(c, 0x10u);  // 004525DC push 0x10
    CallAt(c, R32(0x922928u), 0x004525E4);  // 004525DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004525E4 add esp, 0x04
    if (c.eax != c.ebx) {  // 004525E9 jz 0x00452600
        W32(c.eax, 0x7F4A1Cu);  // 004525EB mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4230C0u);  // 004525F1 mov dword ptr [eax+0x04], 0x4230C0
        W32(c.eax + 0x8u, c.esi);  // 004525F8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 004525FB mov [eax+0x0C], ebp
        goto loc_00452602;  // 004525FE jmp 0x00452602
    }
    c.eax = 0u;  // 00452600 xor eax, eax
loc_00452602:
    Push(c, c.ebx);  // 00452602 push ebx
    Push(c, c.eax);  // 00452603 push eax
    Push(c, c.esi);  // 00452604 push esi
    Push(c, c.ebx);  // 00452605 push ebx
    Push(c, c.ebx);  // 00452606 push ebx
    Push(c, c.ebx);  // 00452607 push ebx
    CallAt(c, R32(0x92216Cu), 0x0045260E);  // 00452608 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045260E add esp, 0x18
    W32(c.esp + 0x2Cu, c.ebx);  // 00452611 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00452615 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00452619 mov [esp+0x34], ebx
    Push(c, 0x7F6144u);  // 0045261D push 0x7F6144
    c.ecx = c.esp + 0x1Cu;  // 00452622 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, 0x4u);  // 00452626 mov dword ptr [esp+0x44], 0x04
    CallAt(c, 0x0011EB50, 0x00452633);  // 0045262E call 0x0011EB50
    Push(c, c.ebx);  // 00452633 push ebx
    c.ecx = c.esp + 0x30u;  // 00452634 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00452638 push ecx
    c.eax = 0xD786B4Cu;  // 00452639 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0045263E push eax
    c.edx = c.esp + 0x24u;  // 0045263F lea edx, [esp+0x24]
    Push(c, c.edx);  // 00452643 push edx
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 00452644 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011F5D0, 0x0045264E);  // 00452649 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0045264E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00452651 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 00452655 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x0045265F);  // 0045265A call 0x0011D640
    Push(c, c.ebx);  // 0045265F push ebx
    c.ecx = c.esp + 0x14u;  // 00452660 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x00452669);  // 00452664 call 0x0011D5D0
    c.edx = R32(c.esp + 0x34u);  // 00452669 mov edx, [esp+0x34]
    c.eax = 0u;  // 0045266D xor eax, eax
    c.esi = 0u;  // 0045266F xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00452673 setnle al
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00452676 mov byte ptr [esp+0x40], 0x06
    if (c.eax == c.ebx) goto loc_00452719;  // 0045267D jz 0x00452719
loc_00452683:
    Push(c, 0x2u);  // 00452683 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0045268B);  // 00452685 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0045268B add esp, 0x04
    if (c.eax == c.ebx) {  // 00452690 jnz 0x00452699
        Push(c, 0x7F6134u);  // 00452692 push 0x7F6134
        goto loc_004526AA;  // 00452697 jmp 0x004526AA
    }
    if (c.eax == 0x1u) {  // 0045269C jnz 0x004526A5
        Push(c, 0x7F6124u);  // 0045269E push 0x7F6124
        goto loc_004526AA;  // 004526A3 jmp 0x004526AA
    }
    Push(c, 0x7F6114u);  // 004526A5 push 0x7F6114
loc_004526AA:
    c.ecx = c.esp + 0x14u;  // 004526AA lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x004526B3);  // 004526AE call 0x0011DD20
    if (c.esi < R32(c.esp + 0x34u)) {  // 004526B7 jnb 0x004526C2
        c.eax = R32(c.esp + 0x2Cu);  // 004526B9 mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi * 4;  // 004526BD lea eax, [eax+esi*4]
        goto loc_004526DA;  // 004526C0 jmp 0x004526DA
    }
    c.eax = c.esi + 0x1u;  // 004526C2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004526C5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004526C8 push ecx
    Push(c, c.eax);  // 004526C9 push eax
    c.ecx = c.esp + 0x34u;  // 004526CA lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x004526D3);  // 004526CE call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 004526D3 mov edx, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 004526D7 lea eax, [edx+esi*4]
loc_004526DA:
    c.eax = R32(c.eax);  // 004526DA mov eax, [eax]
    Push(c, c.ebx);  // 004526DC push ebx
    Push(c, c.ebx);  // 004526DD push ebx
    Push(c, c.ebx);  // 004526DE push ebx
    c.ecx = c.esp + 0x1Cu;  // 004526DF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004526E3 push ecx
    Push(c, c.eax);  // 004526E4 push eax
    CallAt(c, R32(0x9221DCu), 0x004526EB);  // 004526E5 call [0x009221DC]
    Push(c, 0x3E800000u);  // 004526EB push 0x3E800000
    CallAt(c, R32(0x922230u), 0x004526F6);  // 004526F0 call [0x00922230]
    FstpF(c, c.esp + 0x14u);  // 004526F6 fstp [esp+0x14]
    c.esp = c.esp + 0x14u;  // 004526FA add esp, 0x14
    CallAt(c, 0x0011E4F0, 0x00452702);  // 004526FD call 0x0011E4F0
    c.edx = R32(c.esp + 0x38u);  // 00452702 mov edx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00452706 add esp, 0x04
    c.esi = c.esi + 1u;  // 00452709 inc esi
    c.eax = 0u;  // 0045270A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0045270E setl al
    if (c.eax != c.ebx) goto loc_00452683;  // 00452713 jnz 0x00452683
loc_00452719:
    Push(c, 0x40A00000u);  // 00452719 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00452723);  // 0045271E call 0x0011E4F0
    Push(c, c.edi);  // 00452723 push edi
    CallAt(c, R32(0x922540u), 0x0045272A);  // 00452724 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0045272A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0045272D lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 00452731 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x0045273B);  // 00452736 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 0045273B mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00452741 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 00452749 jz 0x00452754
        Push(c, c.eax);  // 0045274B push eax
        CallAt(c, 0x002F5E10, 0x00452751);  // 0045274C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00452751 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 00452754 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00452758 pop edi
    c.esi = Pop(c);  // 00452759 pop esi
    c.ebp = Pop(c);  // 0045275A pop ebp
    W32(c.fs_base, c.ecx);  // 0045275B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00452762 pop ebx
    c.esp = c.esp + 0x34u;  // 00452763 add esp, 0x34
    return Ret(c);  // 00452766 ret
}

// BroLvl_prologue_Event2Sherman (00452770): calls the script interface's GScr_SpawnVehicle ("ShermanPrologue", "event2_sherman1", "v_sherman"), ScrField_vehicletype ("ShermanPrologue"), ScrField_Default_1E46F957, the script interface's ScrEnt_SetHealth, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's GScr_GetVehicleNode ("targetname", "event2_sheman1_path"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, Scr_StartThread_ent_str_str_PROLOGUE ("artillery_generic", "event2_wall_right_explode"), BroScr_Exploder, the script interface's Scr_RandomFloat, Scr_Wait, Scr_StartThread_ent_str_str_PROLOGUE ("artillery_generic", "event2_wall_left_explode"), Scr_StartThread_ent_str_f_PROLOGUE ("PRO_E02LAC_ALL_LookaSherm"); threads of BroScr_TankInit_2; in an SEH frame, its script strings released
void BroLvl_prologue_Event2Sherman(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00452770 push 0xFFFFFFFF
    Push(c, 0x33D834u);  // 00452772 push 0x33D834
    c.eax = R32(c.fs_base);  // 00452777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045277D push eax
    W32(c.fs_base, c.esp);  // 0045277E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00452785 sub esp, 0x2C
    Push(c, c.ebx);  // 00452788 push ebx
    Push(c, c.ebp);  // 00452789 push ebp
    Push(c, c.esi);  // 0045278A push esi
    Push(c, c.edi);  // 0045278B push edi
    Push(c, 0x7F87D4u);  // 0045278C push 0x7F87D4
    c.ecx = c.esp + 0x1Cu;  // 00452791 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0045279A);  // 00452795 call 0x0011EB50
    Push(c, 0x7F61C0u);  // 0045279A push 0x7F61C0
    c.ecx = c.esp + 0x18u;  // 0045279F lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, 0x0u);  // 004527A3 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x004527B0);  // 004527AB call 0x0011EB50
    SetLow8(c.ebx, 0x1u);  // 004527B0 mov bl, 0x01
    Push(c, 0x7F790Cu);  // 004527B2 push 0x7F790C
    c.ecx = c.esp + 0x14u;  // 004527B7 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004527BB mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x004527C4);  // 004527BF call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004527C4 xorps xmm0, xmm0
    Push(c, 0x0u);  // 004527C7 push 0x00
    c.eax = c.esp + 0x28u;  // 004527C9 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004527CD push eax
    c.ecx = c.esp + 0x38u;  // 004527CE lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004527D2 push ecx
    c.edx = c.esp + 0x24u;  // 004527D3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004527D7 push edx
    c.eax = c.esp + 0x24u;  // 004527D8 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004527DC push eax
    c.ecx = c.esp + 0x24u;  // 004527DD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004527E1 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 004527E2 mov byte ptr [esp+0x5C], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004527E7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004527ED movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004527F3 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004527F9 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004527FF movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00452805 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222FCu), 0x00452811);  // 0045280B call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00452811 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00452814 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00452818 mov esi, eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0045281A mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00452823);  // 0045281E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00452823 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 00452827 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x00452831);  // 0045282C call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00452831 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00452834 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebp);  // 00452838 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00452841);  // 0045283C call 0x0011D640
    Push(c, 0x7F87D4u);  // 00452841 push 0x7F87D4
    Push(c, c.ecx);  // 00452846 push ecx
    c.eax = c.esp;  // 00452847 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00452849 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0045284D mov [eax], esi
    CallAt(c, 0x0018EC80, 0x00452854);  // 0045284F call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 00452854 add esp, 0x04
    c.ecx = c.eax;  // 00452857 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0045285E);  // 00452859 call 0x0011DD20
    Push(c, c.ecx);  // 0045285E push ecx
    c.eax = c.esp;  // 0045285F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00452861 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00452865 mov [eax], esi
    CallAt(c, 0x0012DBE0, 0x0045286C);  // 00452867 call 0x0012DBE0
    Push(c, 0x186A0u);  // 0045286C push 0x186A0
    Push(c, c.esi);  // 00452871 push esi
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00452872 mov byte ptr [eax], bl
    CallAt(c, R32(0x922B94u), 0x0045287A);  // 00452874 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 0045287A add esp, 0x0C
    Push(c, 0x7F7820u);  // 0045287D push 0x7F7820
    c.ecx = c.esp + 0x1Cu;  // 00452882 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0045288B);  // 00452886 call 0x0011EB50
    Push(c, c.eax);  // 0045288B push eax
    Push(c, c.ecx);  // 0045288C push ecx
    c.eax = c.esp;  // 0045288D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045288F mov [esp+0x1C], esp
    W32(c.esp + 0x4Cu, 0x3u);  // 00452893 mov dword ptr [esp+0x4C], 0x03
    W32(c.eax, c.esi);  // 0045289B mov [eax], esi
    Push(c, 0x1673C0u);  // 0045289D push 0x1673C0
    Push(c, 0x0u);  // 004528A2 push 0x00
    Push(c, 0x0u);  // 004528A4 push 0x00
    Push(c, 0x0u);  // 004528A6 push 0x00
    Push(c, 0x0u);  // 004528A8 push 0x00
    CallAt(c, 0x0045A7C0, 0x004528AF);  // 004528AA call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004528AF add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004528B2 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebp);  // 004528B6 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004528BF);  // 004528BA call 0x0011D640
    Push(c, 0xCu);  // 004528BF push 0x0C
    CallAt(c, R32(0x922928u), 0x004528C7);  // 004528C1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004528C7 add esp, 0x04
    if (c.eax != 0) {  // 004528CC jz 0x004528E0
        W32(c.eax, 0x7F5BA0u);  // 004528CE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41CD70u);  // 004528D4 mov dword ptr [eax+0x04], 0x41CD70
        W32(c.eax + 0x8u, c.esi);  // 004528DB mov [eax+0x08], esi
        goto loc_004528E2;  // 004528DE jmp 0x004528E2
    }
    c.eax = 0u;  // 004528E0 xor eax, eax
loc_004528E2:
    Push(c, c.eax);  // 004528E2 push eax
    Push(c, 0x6730AE8u);  // 004528E3 push 0x6730AE8
    Push(c, c.esi);  // 004528E8 push esi
    Push(c, c.esi);  // 004528E9 push esi
    Push(c, 0x0u);  // 004528EA push 0x00
    Push(c, 0x0u);  // 004528EC push 0x00
    Push(c, 0x0u);  // 004528EE push 0x00
    CallAt(c, R32(0x922170u), 0x004528F6);  // 004528F0 call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 004528F6 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 004528F9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004528FE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00452907);  // 00452902 call 0x0011EB50
    c.ebx = 0x4u;  // 00452907 mov ebx, 0x04
    Push(c, 0x7F87C0u);  // 0045290C push 0x7F87C0
    c.ecx = c.esp + 0x1Cu;  // 00452911 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebx);  // 00452915 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0045291E);  // 00452919 call 0x0011EB50
    Push(c, 0x0u);  // 0045291E push 0x00
    Push(c, 0x0u);  // 00452920 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00452922 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00452926 push edx
    c.eax = c.esp + 0x24u;  // 00452927 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0045292B push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0045292C mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221D0u), 0x00452937);  // 00452931 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00452937 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0045293A lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 0045293E mov [esp+0x1C], eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00452942 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0045294B);  // 00452946 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0045294B lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 0045294F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00452958);  // 00452953 call 0x0011D640
    Push(c, 0xCu);  // 00452958 push 0x0C
    CallAt(c, R32(0x922928u), 0x00452960);  // 0045295A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00452960 add esp, 0x04
    if (c.eax != 0) {  // 00452965 jz 0x00452979
        W32(c.eax, 0x7F5BA0u);  // 00452967 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x44ECE0u);  // 0045296D mov dword ptr [eax+0x04], 0x44ECE0
        W32(c.eax + 0x8u, c.esi);  // 00452974 mov [eax+0x08], esi
        goto loc_0045297B;  // 00452977 jmp 0x0045297B
    }
    c.eax = 0u;  // 00452979 xor eax, eax
loc_0045297B:
    Push(c, 0x0u);  // 0045297B push 0x00
    Push(c, c.eax);  // 0045297D push eax
    Push(c, c.esi);  // 0045297E push esi
    Push(c, 0x0u);  // 0045297F push 0x00
    Push(c, 0x0u);  // 00452981 push 0x00
    Push(c, 0x0u);  // 00452983 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045298B);  // 00452985 call [0x0092216C]
    Push(c, c.esi);  // 0045298B push esi
    CallAt(c, 0x0011DB20, 0x00452991);  // 0045298C call 0x0011DB20
    c.edi = c.eax;  // 00452991 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 00452993 add esp, 0x1C
    if (c.edi == 0) {  // 00452998 jnz 0x0045299F
        c.edi = 0x922E94u;  // 0045299A mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0045299F push 0xFD2768EA
    c.ecx = c.edi;  // 004529A4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004529AB);  // 004529A6 call 0x0011DB70
    if (c.eax == 0) {  // 004529AD jnz 0x004529BC
        Push(c, c.ebp);  // 004529AF push ebp
        Push(c, 0xFD2768EAu);  // 004529B0 push 0xFD2768EA
        c.ecx = c.edi;  // 004529B5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004529BC);  // 004529B7 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 004529BC mov ecx, [esp+0x1C]
    c.edx = c.esp + 0x1Cu;  // 004529C0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004529C4 push edx
    Push(c, c.esi);  // 004529C5 push esi
    W32(c.eax, c.ecx);  // 004529C6 mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x004529CE);  // 004529C8 call [0x0092287C]
    Push(c, c.esi);  // 004529CE push esi
    CallAt(c, R32(0x922880u), 0x004529D5);  // 004529CF call [0x00922880]
    c.edi = R32(0x921CBCu);  // 004529D5 mov edi, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 004529DB add esp, 0x0C
    if (c.edi != 0) {  // 004529E0 jz 0x004529E7
        c.edi = c.edi + 0x4u;  // 004529E2 add edi, 0x04
        goto loc_004529E9;  // 004529E5 jmp 0x004529E9
    }
    c.edi = 0u;  // 004529E7 xor edi, edi
loc_004529E9:
    Push(c, 0x7F50F0u);  // 004529E9 push 0x7F50F0
    c.ecx = c.esp + 0x18u;  // 004529EE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004529F7);  // 004529F2 call 0x0011EB50
    c.esi = c.eax;  // 004529F7 mov esi, eax
    c.ebx = 0x6u;  // 004529F9 mov ebx, 0x06
    Push(c, 0x7F87A4u);  // 004529FE push 0x7F87A4
    c.ecx = c.esp + 0x1Cu;  // 00452A03 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebx);  // 00452A07 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x00452A10);  // 00452A0B call 0x0011EB50
    Push(c, c.esi);  // 00452A10 push esi
    Push(c, c.eax);  // 00452A11 push eax
    Push(c, c.ecx);  // 00452A12 push ecx
    c.ecx = R32(c.edi);  // 00452A13 mov ecx, [edi]
    c.eax = c.esp;  // 00452A15 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00452A17 mov [esp+0x1C], esp
    Push(c, 0x4201D0u);  // 00452A1B push 0x4201D0
    Push(c, 0x0u);  // 00452A20 push 0x00
    Push(c, 0x0u);  // 00452A22 push 0x00
    Push(c, 0x0u);  // 00452A24 push 0x00
    Push(c, 0x0u);  // 00452A26 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 00452A28 mov byte ptr [esp+0x64], 0x07
    W32(c.eax, c.ecx);  // 00452A2D mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x00452A34);  // 00452A2F call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 00452A34 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00452A37 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00452A3B mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00452A44);  // 00452A3F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00452A44 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 00452A48 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00452A51);  // 00452A4C call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00452A51 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00452A58 jz 0x00452A5F
        c.eax = c.eax + 0x4u;  // 00452A5A add eax, 0x04
        goto loc_00452A61;  // 00452A5D jmp 0x00452A61
    }
    c.eax = 0u;  // 00452A5F xor eax, eax
loc_00452A61:
    Push(c, c.ecx);  // 00452A61 push ecx
    c.ecx = c.esp;  // 00452A62 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00452A64 mov [esp+0x1C], esp
    W32(c.ecx, 0xCCu);  // 00452A68 mov dword ptr [ecx], 0xCC
    c.edx = R32(c.eax);  // 00452A6E mov edx, [eax]
    Push(c, c.ecx);  // 00452A70 push ecx
    c.ecx = c.esp;  // 00452A71 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00452A73 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00452A77 mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x00452A7E);  // 00452A79 call 0x001A9BF0
    Push(c, 0x3F800000u);  // 00452A7E push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00452A89);  // 00452A83 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00452A89 fadd [0x0083EB24]
    c.esp = c.esp + 0x8u;  // 00452A8F add esp, 0x08
    FstpF(c, c.esp);  // 00452A92 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00452A9A);  // 00452A95 call 0x0011E4F0
    c.edi = R32(0x921CBCu);  // 00452A9A mov edi, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00452AA0 add esp, 0x04
    if (c.edi != 0) {  // 00452AA5 jz 0x00452AAC
        c.edi = c.edi + 0x4u;  // 00452AA7 add edi, 0x04
        goto loc_00452AAE;  // 00452AAA jmp 0x00452AAE
    }
    c.edi = 0u;  // 00452AAC xor edi, edi
loc_00452AAE:
    Push(c, 0x7F50F0u);  // 00452AAE push 0x7F50F0
    c.ecx = c.esp + 0x18u;  // 00452AB3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00452ABC);  // 00452AB7 call 0x0011EB50
    c.esi = c.eax;  // 00452ABC mov esi, eax
    c.ebx = 0x8u;  // 00452ABE mov ebx, 0x08
    Push(c, 0x7F8788u);  // 00452AC3 push 0x7F8788
    c.ecx = c.esp + 0x1Cu;  // 00452AC8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebx);  // 00452ACC mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x00452AD5);  // 00452AD0 call 0x0011EB50
    Push(c, c.esi);  // 00452AD5 push esi
    Push(c, c.eax);  // 00452AD6 push eax
    Push(c, c.ecx);  // 00452AD7 push ecx
    c.ecx = R32(c.edi);  // 00452AD8 mov ecx, [edi]
    c.eax = c.esp;  // 00452ADA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00452ADC mov [esp+0x1C], esp
    Push(c, 0x4201D0u);  // 00452AE0 push 0x4201D0
    Push(c, 0x0u);  // 00452AE5 push 0x00
    Push(c, 0x0u);  // 00452AE7 push 0x00
    Push(c, 0x0u);  // 00452AE9 push 0x00
    Push(c, 0x0u);  // 00452AEB push 0x00
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 00452AED mov byte ptr [esp+0x64], 0x09
    W32(c.eax, c.ecx);  // 00452AF2 mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x00452AF9);  // 00452AF4 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 00452AF9 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00452AFC lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00452B00 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00452B09);  // 00452B04 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00452B09 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 00452B0D mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00452B16);  // 00452B11 call 0x0011D640
    Push(c, 0x7F876Cu);  // 00452B16 push 0x7F876C
    c.ecx = c.esp + 0x24u;  // 00452B1B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00452B24);  // 00452B1F call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 00452B24 movss xmm0, dword ptr [0x0083EB24]
    c.edx = c.esp + 0x18u;  // 00452B2C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00452B30 push edx
    Push(c, c.eax);  // 00452B31 push eax
    Push(c, c.ecx);  // 00452B32 push ecx
    c.ecx = R32(0x921CBCu);  // 00452B33 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 00452B39 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 00452B3F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00452B41 mov [esp+0x20], esp
    Push(c, 0x41FE40u);  // 00452B45 push 0x41FE40
    Push(c, 0x0u);  // 00452B4A push 0x00
    Push(c, 0x0u);  // 00452B4C push 0x00
    Push(c, 0x0u);  // 00452B4E push 0x00
    Push(c, 0x0u);  // 00452B50 push 0x00
    W32(c.esp + 0x64u, 0xAu);  // 00452B52 mov dword ptr [esp+0x64], 0x0A
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00452B5A movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 00452B60 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00452B67);  // 00452B62 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00452B67 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00452B6A lea ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.ebp);  // 00452B6E mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00452B77);  // 00452B72 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 00452B77 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00452B7B pop edi
    c.esi = Pop(c);  // 00452B7C pop esi
    c.ebp = Pop(c);  // 00452B7D pop ebp
    W32(c.fs_base, c.ecx);  // 00452B7E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00452B85 pop ebx
    c.esp = c.esp + 0x38u;  // 00452B86 add esp, 0x38
    return Ret(c);  // 00452B89 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041E060) { decomp::BroLvl_prologue_Event4FlakFireFx(ctx); }
DECOMP_FUNC(00423B50) { decomp::BroLvl_prologue_Event1Jeep2Mount(ctx); }
DECOMP_FUNC(00426500) { decomp::BroLvl_prologue_PlaneCrash(ctx); }
DECOMP_FUNC(00434570) { decomp::BroLvl_prologue_StartDroneGroups(ctx); }
DECOMP_FUNC(00434890) { decomp::BroLvl_prologue_Event4Chains(ctx); }
DECOMP_FUNC(00436650) { decomp::BroLvl_prologue_BomberCrash(ctx); }
DECOMP_FUNC(0043F090) { decomp::BroLvl_prologue_StukaBombDrop(ctx); }
DECOMP_FUNC(00446150) { decomp::BroLvl_prologue_Event3BacktrackMortar(ctx); }
DECOMP_FUNC(00451DC0) { decomp::BroLvl_prologue_Event1StukaFlyby(ctx); }
DECOMP_FUNC(004523A0) { decomp::BroLvl_prologue_SpawnVehicleDrone_Wait_Stuka_FlyBy_2(ctx); }
DECOMP_FUNC(00452770) { decomp::BroLvl_prologue_Event2Sherman(ctx); }
