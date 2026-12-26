// script / EILEDORF mission section, agent 2 round 41: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_eilendorf_SetupEventTriggers1 (00740270): calls Scr_WaitOnObject, the script interface's GScr_GetEntArray ("event2_rally_area"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("start_mortar_walk"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("event3_rally_area"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("t_e6_spawn_cemetary_guys"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("bridge_pontoon1"), the script interface's GScr_RotateTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_GetEntArray ("bridge_pontoon2"), the script interface's GScr_RotateTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_GetEntArray ("bridge_pontoon3"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("bridge_pontoon4"), the script interface's GScr_RotateTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo; in an SEH frame, its script strings released
void BroLvl_eilendorf_SetupEventTriggers1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00740270 push 0xFFFFFFFF
    Push(c, 0x36583Au);  // 00740272 push 0x36583A
    c.eax = R32(c.fs_base);  // 00740277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074027D push eax
    W32(c.fs_base, c.esp);  // 0074027E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00740285 sub esp, 0x40
    c.eax = R32(0x922030u);  // 00740288 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x94Cu);  // 0074028D mov ecx, [eax+0x94C]
    Push(c, c.esi);  // 00740293 push esi
    Push(c, c.edi);  // 00740294 push edi
    Push(c, c.ecx);  // 00740295 push ecx
    CallAt(c, 0x0011E780, 0x0074029B);  // 00740296 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0074029B add esp, 0x04
    Push(c, 0x81E608u);  // 0074029E push 0x81E608
    c.ecx = c.esp + 0xCu;  // 007402A3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007402AC);  // 007402A7 call 0x0011EB50
    Push(c, 0x0u);  // 007402AC push 0x00
    Push(c, 0x0u);  // 007402AE push 0x00
    Push(c, 0x0u);  // 007402B0 push 0x00
    c.edx = c.esp + 0x14u;  // 007402B2 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 007402B6 push 0xD786B4C
    Push(c, c.edx);  // 007402BB push edx
    W32(c.esp + 0x64u, 0x0u);  // 007402BC mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x007402CA);  // 007402C4 call [0x009221C4]
    Push(c, c.eax);  // 007402CA push eax
    CallAt(c, R32(0x922540u), 0x007402D1);  // 007402CB call [0x00922540]
    c.edi = c.edi | 0xFFFFFFFFu;  // 007402D1 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 007402D4 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 007402D7 lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, c.edi);  // 007402DB mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x007402E4);  // 007402DF call 0x0011D640
    Push(c, 0x81E5F4u);  // 007402E4 push 0x81E5F4
    c.ecx = c.esp + 0xCu;  // 007402E9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007402F2);  // 007402ED call 0x0011EB50
    Push(c, 0x0u);  // 007402F2 push 0x00
    Push(c, 0x0u);  // 007402F4 push 0x00
    Push(c, 0x0u);  // 007402F6 push 0x00
    c.eax = c.esp + 0x14u;  // 007402F8 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 007402FC push 0xD786B4C
    Push(c, c.eax);  // 00740301 push eax
    W32(c.esp + 0x64u, 0x1u);  // 00740302 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x00740310);  // 0074030A call [0x009221C4]
    Push(c, c.eax);  // 00740310 push eax
    CallAt(c, R32(0x922540u), 0x00740317);  // 00740311 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740317 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0074031A lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, c.edi);  // 0074031E mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00740327);  // 00740322 call 0x0011D640
    Push(c, 0x81E5E0u);  // 00740327 push 0x81E5E0
    c.ecx = c.esp + 0xCu;  // 0074032C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00740335);  // 00740330 call 0x0011EB50
    Push(c, 0x0u);  // 00740335 push 0x00
    Push(c, 0x0u);  // 00740337 push 0x00
    Push(c, 0x0u);  // 00740339 push 0x00
    c.ecx = c.esp + 0x14u;  // 0074033B lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074033F push 0xD786B4C
    Push(c, c.ecx);  // 00740344 push ecx
    W32(c.esp + 0x64u, 0x2u);  // 00740345 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x00740353);  // 0074034D call [0x009221C4]
    Push(c, c.eax);  // 00740353 push eax
    CallAt(c, R32(0x922540u), 0x0074035A);  // 00740354 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074035A add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0074035D lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, c.edi);  // 00740361 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0074036A);  // 00740365 call 0x0011D640
    Push(c, 0x81E5C4u);  // 0074036A push 0x81E5C4
    c.ecx = c.esp + 0xCu;  // 0074036F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00740378);  // 00740373 call 0x0011EB50
    Push(c, 0x0u);  // 00740378 push 0x00
    Push(c, 0x0u);  // 0074037A push 0x00
    Push(c, 0x0u);  // 0074037C push 0x00
    c.edx = c.esp + 0x14u;  // 0074037E lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00740382 push 0xD786B4C
    Push(c, c.edx);  // 00740387 push edx
    W32(c.esp + 0x64u, 0x3u);  // 00740388 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x00740396);  // 00740390 call [0x009221C4]
    Push(c, c.eax);  // 00740396 push eax
    CallAt(c, R32(0x922540u), 0x0074039D);  // 00740397 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074039D add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 007403A0 lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, c.edi);  // 007403A4 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x007403AD);  // 007403A8 call 0x0011D640
    Push(c, 0x81E5B4u);  // 007403AD push 0x81E5B4
    c.ecx = c.esp + 0xCu;  // 007403B2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007403BB);  // 007403B6 call 0x0011EB50
    Push(c, 0x0u);  // 007403BB push 0x00
    Push(c, 0x0u);  // 007403BD push 0x00
    Push(c, 0x0u);  // 007403BF push 0x00
    c.eax = c.esp + 0x14u;  // 007403C1 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 007403C5 push 0xD786B4C
    Push(c, c.eax);  // 007403CA push eax
    W32(c.esp + 0x64u, 0x4u);  // 007403CB mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x007403D9);  // 007403D3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007403D9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007403DC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 007403E0 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 007403E2 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x007403EB);  // 007403E6 call 0x0011D640
    LoadSS(c, 0, R32(0x83F1A0u));  // 007403EB movss xmm0, dword ptr [0x0083F1A0]
    Push(c, 0x0u);  // 007403F3 push 0x00
    Push(c, 0x0u);  // 007403F5 push 0x00
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007403F7 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81E5B0u));  // 007403FD movss xmm0, dword ptr [0x0081E5B0]
    Push(c, 0x3D4CCCCDu);  // 00740405 push 0x3D4CCCCD
    c.ecx = c.esp + 0x18u;  // 0074040A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074040E push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0074040F movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83ED10u));  // 00740415 movss xmm0, dword ptr [0x0083ED10]
    Push(c, c.esi);  // 0074041D push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074041E movss [esp+0x28], xmm0
    CallAt(c, R32(0x9227A8u), 0x0074042A);  // 00740424 call [0x009227A8]
    c.edx = c.esp + 0x44u;  // 0074042A lea edx, [esp+0x44]
    Push(c, c.esi);  // 0074042E push esi
    Push(c, c.edx);  // 0074042F push edx
    CallAt(c, R32(0x922B20u), 0x00740436);  // 00740430 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00740436 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00740438 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0074043B mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0074043E push 0x00
    Push(c, 0x0u);  // 00740440 push 0x00
    W32(c.esp + 0x30u, c.ecx);  // 00740442 mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00740446 movss xmm2, dword ptr [esp+0x30]
    Push(c, 0x3D4CCCCDu);  // 0074044C push 0x3D4CCCCD
    c.ecx = c.esp + 0x40u;  // 00740451 lea ecx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 00740455 mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00740459 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83F294u);  // 0074045F subss xmm0, [0x0083F294]
    Push(c, c.ecx);  // 00740467 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00740468 mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0074046C movss xmm1, dword ptr [esp+0x3C]
    Push(c, c.esi);  // 00740472 push esi
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00740473 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00740479 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0074047F movss [esp+0x50], xmm0
    CallAt(c, R32(0x922794u), 0x0074048B);  // 00740485 call [0x00922794]
    c.esp = c.esp + 0x30u;  // 0074048B add esp, 0x30
    Push(c, 0x81E5A0u);  // 0074048E push 0x81E5A0
    c.ecx = c.esp + 0xCu;  // 00740493 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074049C);  // 00740497 call 0x0011EB50
    Push(c, 0x0u);  // 0074049C push 0x00
    Push(c, 0x0u);  // 0074049E push 0x00
    Push(c, 0x0u);  // 007404A0 push 0x00
    c.edx = c.esp + 0x14u;  // 007404A2 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 007404A6 push 0xD786B4C
    Push(c, c.edx);  // 007404AB push edx
    W32(c.esp + 0x64u, 0x5u);  // 007404AC mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x007404BA);  // 007404B4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007404BA add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007404BD lea ecx, [esp+0x08]
    c.esi = c.eax;  // 007404C1 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 007404C3 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x007404CC);  // 007404C7 call 0x0011D640
    LoadSS(c, 0, R32(0x83ECE8u));  // 007404CC movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007404D4 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83ED04u));  // 007404DA movss xmm0, dword ptr [0x0083ED04]
    Push(c, 0x0u);  // 007404E2 push 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007404E4 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 007404EA movss xmm0, dword ptr [0x0083EBC4]
    Push(c, 0x0u);  // 007404F2 push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007404F4 movss [esp+0x28], xmm0
    Push(c, 0x3D4CCCCDu);  // 007404FA push 0x3D4CCCCD
    c.eax = c.esp + 0x24u;  // 007404FF lea eax, [esp+0x24]
    Push(c, c.eax);  // 00740503 push eax
    Push(c, c.esi);  // 00740504 push esi
    CallAt(c, R32(0x9227A8u), 0x0074050B);  // 00740505 call [0x009227A8]
    c.ecx = c.esp + 0x44u;  // 0074050B lea ecx, [esp+0x44]
    Push(c, c.esi);  // 0074050F push esi
    Push(c, c.ecx);  // 00740510 push ecx
    CallAt(c, R32(0x922B20u), 0x00740517);  // 00740511 call [0x00922B20]
    c.edx = R32(c.eax);  // 00740517 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00740519 mov ecx, [eax+0x04]
    LoadSS(c, 2, R32(0x83ECCCu));  // 0074051C movss xmm2, dword ptr [0x0083ECCC]
    Push(c, 0x0u);  // 00740524 push 0x00
    W32(c.esp + 0x2Cu, c.edx);  // 00740526 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 0074052A mov edx, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 0074052D movss xmm3, dword ptr [esp+0x2C]
    Push(c, 0x0u);  // 00740533 push 0x00
    Push(c, 0x3D4CCCCDu);  // 00740535 push 0x3D4CCCCD
    c.eax = c.esp + 0x40u;  // 0074053A lea eax, [esp+0x40]
    W32(c.esp + 0x38u, c.ecx);  // 0074053E mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00740542 movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 00740548 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0074054C movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x7F8040u);  // 00740552 subss xmm0, [0x007F8040]
    Push(c, c.eax);  // 0074055A push eax
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0074055B addss xmm1, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0074055F addss xmm3, xmm2
    Push(c, c.esi);  // 00740563 push esi
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 00740564 movss [esp+0x48], xmm3
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0074056A movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00740570 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922794u), 0x0074057C);  // 00740576 call [0x00922794]
    c.esp = c.esp + 0x30u;  // 0074057C add esp, 0x30
    Push(c, 0x81E590u);  // 0074057F push 0x81E590
    c.ecx = c.esp + 0xCu;  // 00740584 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074058D);  // 00740588 call 0x0011EB50
    Push(c, 0x0u);  // 0074058D push 0x00
    Push(c, 0x0u);  // 0074058F push 0x00
    Push(c, 0x0u);  // 00740591 push 0x00
    c.ecx = c.esp + 0x14u;  // 00740593 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00740597 push 0xD786B4C
    Push(c, c.ecx);  // 0074059C push ecx
    W32(c.esp + 0x64u, 0x6u);  // 0074059D mov dword ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x007405AB);  // 007405A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007405AB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007405AE lea ecx, [esp+0x08]
    c.esi = c.eax;  // 007405B2 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 007405B4 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x007405BD);  // 007405B8 call 0x0011D640
    Push(c, c.esi);  // 007405BD push esi
    CallAt(c, R32(0x922540u), 0x007405C4);  // 007405BE call [0x00922540]
    c.esp = c.esp + 0x4u;  // 007405C4 add esp, 0x04
    Push(c, 0x81E580u);  // 007405C7 push 0x81E580
    c.ecx = c.esp + 0xCu;  // 007405CC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007405D5);  // 007405D0 call 0x0011EB50
    Push(c, 0x0u);  // 007405D5 push 0x00
    Push(c, 0x0u);  // 007405D7 push 0x00
    Push(c, 0x0u);  // 007405D9 push 0x00
    c.edx = c.esp + 0x14u;  // 007405DB lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 007405DF push 0xD786B4C
    Push(c, c.edx);  // 007405E4 push edx
    W32(c.esp + 0x64u, 0x7u);  // 007405E5 mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221C4u), 0x007405F3);  // 007405ED call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007405F3 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007405F6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 007405FA mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 007405FC mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00740605);  // 00740600 call 0x0011D640
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00740605 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x0u);  // 0074060D push 0x00
    Push(c, 0x0u);  // 0074060F push 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00740611 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x81E5B0u));  // 00740617 movss xmm0, dword ptr [0x0081E5B0]
    Push(c, 0x3D4CCCCDu);  // 0074061F push 0x3D4CCCCD
    c.eax = c.esp + 0x24u;  // 00740624 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00740628 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00740629 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83F294u));  // 0074062F movss xmm0, dword ptr [0x0083F294]
    Push(c, c.esi);  // 00740637 push esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00740638 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9227A8u), 0x00740644);  // 0074063E call [0x009227A8]
    c.ecx = c.esp + 0x50u;  // 00740644 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 00740648 push esi
    Push(c, c.ecx);  // 00740649 push ecx
    CallAt(c, R32(0x922B20u), 0x00740650);  // 0074064A call [0x00922B20]
    c.edx = R32(c.eax);  // 00740650 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00740652 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 00740655 push 0x00
    W32(c.esp + 0x2Cu, c.edx);  // 00740657 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 0074065B mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0074065E movss xmm0, dword ptr [esp+0x2C]
    Push(c, 0x0u);  // 00740664 push 0x00
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00740666 movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.ecx);  // 0074066C mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00740670 movss xmm0, dword ptr [esp+0x34]
    Push(c, 0x3D4CCCCDu);  // 00740676 push 0x3D4CCCCD
    c.eax = c.esp + 0x4Cu;  // 0074067B lea eax, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0074067F movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.edx);  // 00740685 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00740689 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB00u);  // 0074068F subss xmm0, [0x0083EB00]
    Push(c, c.eax);  // 00740697 push eax
    Push(c, c.esi);  // 00740698 push esi
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00740699 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922794u), 0x007406A5);  // 0074069F call [0x00922794]
    c.ecx = R32(c.esp + 0x78u);  // 007406A5 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x30u;  // 007406A9 add esp, 0x30
    c.edi = Pop(c);  // 007406AC pop edi
    c.esi = Pop(c);  // 007406AD pop esi
    W32(c.fs_base, c.ecx);  // 007406AE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x4Cu;  // 007406B5 add esp, 0x4C
    return Ret(c);  // 007406B8 ret
}

// BroLvl_eiledorf_GetCvarInt_RadiusDamage_g_player_maxhealth (00747580): calls the script interface's GScr_GetCvarInt ("g_player_maxhealth"), the script interface's GScr_RadiusDamage, the script interface's GScr_GetAIAll, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize (2 times), the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, DynArray_Resize, ScrCall_ScrEnt_GetOrigin, ScrIface_GetVec3_280, DynArray_Resize, Mission_Call128430_Undef, Scr_Free; in an SEH frame, its script strings released
void BroLvl_eiledorf_GetCvarInt_RadiusDamage_g_player_maxhealth(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00747580 push 0xFFFFFFFF
    Push(c, 0x366194u);  // 00747582 push 0x366194
    c.eax = R32(c.fs_base);  // 00747587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074758D push eax
    W32(c.fs_base, c.esp);  // 0074758E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 00747595 sub esp, 0x70
    Push(c, c.ebx);  // 00747598 push ebx
    Push(c, c.ebp);  // 00747599 push ebp
    Push(c, c.esi);  // 0074759A push esi
    Push(c, c.edi);  // 0074759B push edi
    c.edi = 0u;  // 0074759C xor edi, edi
    W32(c.esp + 0x20u, c.edi);  // 0074759E mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 007475A2 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 007475A6 mov [esp+0x28], edi
    LoadSS(c, 0, R32(0x81CB34u));  // 007475AA movss xmm0, dword ptr [0x0081CB34]
    Push(c, 0x832FF8u);  // 007475B2 push 0x832FF8
    W32(c.esp + 0x8Cu, c.edi);  // 007475B7 mov [esp+0x8C], edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007475BE movss [esp+0x14], xmm0
    CallAt(c, R32(0x9222DCu), 0x007475CA);  // 007475C4 call [0x009222DC]
    c.ecx = R32(0x922EC0u);  // 007475CA mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 007475D0 add esp, 0x04
    if (c.eax != c.ecx) {  // 007475D5 jz 0x007475DB
        if (int32_t(c.eax) > int32_t(c.edi)) goto loc_007475E0;  // 007475D9 jnle 0x007475E0
    }
    c.eax = 0x258u;  // 007475DB mov eax, 0x258
loc_007475E0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007475E0 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 007475E4 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007475EC movss [esp+0x18], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC68u));  // 007475F2 mulss xmm0, [0x0083EC68]
    c.ecx = R32(c.esp + 0x18u);  // 007475FA mov ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007475FE movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 00747604 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00747608 push eax
    Push(c, c.ecx);  // 00747609 push ecx
    c.edx = c.esp + 0x98u;  // 0074760A lea edx, [esp+0x98]
    Push(c, 0x438B0000u);  // 00747611 push 0x438B0000
    Push(c, c.edx);  // 00747616 push edx
    CallAt(c, R32(0x922428u), 0x0074761D);  // 00747617 call [0x00922428]
    c.eax = R32(c.esp + 0x20u);  // 0074761D mov eax, [esp+0x20]
    W32(c.esp + 0x28u, c.eax);  // 00747621 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00747625 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 0074762B mov [esp+0x24], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0074762F mulss xmm0, [esp+0x24]
    c.eax = c.esp + 0x30u;  // 00747635 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00747639 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074763A movss [esp+0x24], xmm0
    c.ebp = 0u;  // 00747640 xor ebp, ebp
    CallAt(c, R32(0x9223D4u), 0x00747648);  // 00747642 call [0x009223D4]
    c.ecx = R32(c.esp + 0x3Cu);  // 00747648 mov ecx, [esp+0x3C]
    c.eax = 0u;  // 0074764C xor eax, eax
    c.esp = c.esp + 0x14u;  // 0074764E add esp, 0x14
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00747653 setnle al
    if (c.eax == c.edi) goto loc_007478AD;  // 00747658 jz 0x007478AD
    c.esi = 0x1u;  // 0074765E mov esi, 0x01
loc_00747663:
    c.eax = 0u;  // 00747663 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(0x5u)) ? 1u : 0u);  // 00747668 setnle al
    if (c.eax != 0) goto loc_007478AD;  // 0074766D jnz 0x007478AD
    c.ebx = c.esi - 0x1u;  // 00747673 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00747678 jnb 0x00747683
        c.ecx = R32(c.esp + 0x20u);  // 0074767A mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 0074767E lea eax, [edi+ecx*1]
        goto loc_00747697;  // 00747681 jmp 0x00747697
    }
    c.edx = c.esi + 0x3u;  // 00747683 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00747686 push edx
    Push(c, c.esi);  // 00747687 push esi
    c.ecx = c.esp + 0x28u;  // 00747688 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00747691);  // 0074768C call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00747691 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 00747695 add eax, edi
loc_00747697:
    c.eax = R32(c.eax);  // 00747697 mov eax, [eax]
    Push(c, c.eax);  // 00747699 push eax
    CallAt(c, R32(0x922210u), 0x007476A0);  // 0074769A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007476A0 add esp, 0x04
    if (c.eax != 0) goto loc_00747893;  // 007476A5 jnz 0x00747893
    if (c.ebx < R32(c.esp + 0x28u)) {  // 007476AF jnb 0x007476BA
        c.ecx = R32(c.esp + 0x20u);  // 007476B1 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 007476B5 lea eax, [edi+ecx*1]
        goto loc_007476CE;  // 007476B8 jmp 0x007476CE
    }
    c.edx = c.esi + 0x3u;  // 007476BA lea edx, [esi+0x03]
    Push(c, c.edx);  // 007476BD push edx
    Push(c, c.esi);  // 007476BE push esi
    c.ecx = c.esp + 0x28u;  // 007476BF lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x007476C8);  // 007476C3 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 007476C8 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 007476CC add eax, edi
loc_007476CE:
    c.ecx = R32(c.eax);  // 007476CE mov ecx, [eax]
    Push(c, c.ecx);  // 007476D0 push ecx
    CallAt(c, R32(0x922214u), 0x007476D7);  // 007476D1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007476D7 add esp, 0x04
    if (c.eax == 0) goto loc_00747893;  // 007476DC jz 0x00747893
    if (c.ebx < R32(c.esp + 0x28u)) {  // 007476E6 jnb 0x007476F1
        c.edx = R32(c.esp + 0x20u);  // 007476E8 mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 007476EC lea eax, [edi+edx*1]
        goto loc_00747706;  // 007476EF jmp 0x00747706
    }
    c.eax = c.esi + 0x3u;  // 007476F1 lea eax, [esi+0x03]
    Push(c, c.eax);  // 007476F4 push eax
    Push(c, c.esi);  // 007476F5 push esi
    c.ecx = c.esp + 0x28u;  // 007476F6 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x007476FF);  // 007476FA call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 007476FF mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 00747703 lea eax, [edi+ecx*1]
loc_00747706:
    c.edx = R32(c.eax);  // 00747706 mov edx, [eax]
    Push(c, c.edx);  // 00747708 push edx
    c.eax = c.esp + 0x60u;  // 00747709 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0074770D push eax
    CallAt(c, R32(0x922B20u), 0x00747714);  // 0074770E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00747714 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00747716 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0074771A mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0074771D mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00747721 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x98u;  // 00747724 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0074772B push ecx
    c.edx = c.esp + 0x50u;  // 0074772C lea edx, [esp+0x50]
    Push(c, c.edx);  // 00747730 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 00747731 mov [esp+0x5C], eax
    CallAt(c, R32(0x92226Cu), 0x0074773B);  // 00747735 call [0x0092226C]
    c.eax = R32(c.esp + 0x20u);  // 0074773B mov eax, [esp+0x20]
    FstpF(c, c.esp + 0x28u);  // 0074773F fstp [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 00747743 mov ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.ecx);  // 00747747 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0074774B movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00747751 add esp, 0x10
    W32(c.esp + 0x1Cu, c.eax);  // 00747754 mov [esp+0x1C], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 0074775D jbe 0x00747766
        c.eax = 0x1u;  // 0074775F mov eax, 0x01
        goto loc_00747768;  // 00747764 jmp 0x00747768
    }
    c.eax = 0u;  // 00747766 xor eax, eax
loc_00747768:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00747768 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00747773 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00747893;  // 00747777 jp 0x00747893
    if (c.ebx < R32(c.esp + 0x28u)) {  // 00747781 jnb 0x0074778C
        c.edx = R32(c.esp + 0x20u);  // 00747783 mov edx, [esp+0x20]
        c.ecx = c.edi + c.edx * 1;  // 00747787 lea ecx, [edi+edx*1]
        goto loc_007477A0;  // 0074778A jmp 0x007477A0
    }
    c.eax = c.esi + 0x3u;  // 0074778C lea eax, [esi+0x03]
    Push(c, c.eax);  // 0074778F push eax
    Push(c, c.esi);  // 00747790 push esi
    c.ecx = c.esp + 0x28u;  // 00747791 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0074779A);  // 00747795 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 0074779A mov ecx, [esp+0x20]
    c.ecx = c.ecx + c.edi;  // 0074779E add ecx, edi
loc_007477A0:
    c.edx = c.esp + 0x68u;  // 007477A0 lea edx, [esp+0x68]
    Push(c, c.edx);  // 007477A4 push edx
    CallAt(c, 0x00119DA0, 0x007477AA);  // 007477A5 call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 007477AA movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 007477AF movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 007477B4 movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x98u);  // 007477B8 subss xmm0, [esp+0x98]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x94u);  // 007477C1 subss xmm1, [esp+0x94]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x90u);  // 007477CA subss xmm2, [esp+0x90]
    c.eax = c.esp + 0x50u;  // 007477D3 lea eax, [esp+0x50]
    Push(c, c.eax);  // 007477D7 push eax
    c.ecx = c.esp + 0x78u;  // 007477D8 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 007477DC push ecx
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 007477DD movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 007477E3 movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007477E9 movss [esp+0x60], xmm0
    CallAt(c, 0x0011B340, 0x007477F4);  // 007477EF call 0x0011B340
    c.edx = R32(c.eax);  // 007477F4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 007477F6 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x83EF38u));  // 007477F9 movss xmm0, dword ptr [0x0083EF38]
    c.esp = c.esp + 0x4u;  // 00747801 add esp, 0x04
    W32(c.esp + 0x3Cu, c.edx);  // 00747804 mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 00747808 mov edx, [eax+0x08]
    c.eax = c.esp;  // 0074780B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0074780D movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00747811 movss xmm0, dword ptr [esp+0x3C]
    ua = c.ebx; ub = R32(c.esp + 0x2Cu);
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0074781B movss [esp+0x30], xmm0
    W32(c.esp + 0x40u, c.ecx);  // 00747821 mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00747825 movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0074782B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EC18u));  // 00747831 movss xmm0, dword ptr [0x0083EC18]
    W32(c.esp + 0x44u, c.edx);  // 00747839 mov [esp+0x44], edx
    W32(c.esp + 0x20u, c.esp);  // 0074783D mov [esp+0x20], esp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00747841 movss [esp+0x38], xmm0
    if (ua < ub) {  // 00747847 jnb 0x00747851
        c.eax = R32(c.esp + 0x24u);  // 00747849 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 0074784D add eax, edi
        goto loc_00747866;  // 0074784F jmp 0x00747866
    }
    c.ecx = c.esi + 0x3u;  // 00747851 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00747854 push ecx
    Push(c, c.esi);  // 00747855 push esi
    c.ecx = c.esp + 0x2Cu;  // 00747856 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0074785F);  // 0074785A call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0074785F mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 00747863 lea eax, [edi+edx*1]
loc_00747866:
    c.edx = R32(c.esp + 0x30u);  // 00747866 mov edx, [esp+0x30]
    c.eax = R32(c.eax);  // 0074786A mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 0074786C sub esp, 0x0C
    c.ecx = c.esp;  // 0074786F mov ecx, esp
    W32(c.ecx, c.edx);  // 00747871 mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 00747873 mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.edx);  // 00747877 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x44u);  // 0074787A mov edx, [esp+0x44]
    Push(c, c.ecx);  // 0074787E push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0074787F mov [ecx+0x08], edx
    c.ecx = c.esp;  // 00747882 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00747884 mov [esp+0x30], esp
    W32(c.ecx, c.eax);  // 00747888 mov [ecx], eax
    CallAt(c, 0x00132B40, 0x0074788F);  // 0074788A call 0x00132B40
    c.esp = c.esp + 0x14u;  // 0074788F add esp, 0x14
    c.ebp = c.ebp + 1u;  // 00747892 inc ebp
loc_00747893:
    c.ecx = R32(c.esp + 0x28u);  // 00747893 mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 00747897 inc esi
    c.eax = 0u;  // 00747898 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0074789A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0074789D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 007478A2 setl al
    if (c.eax != 0) goto loc_00747663;  // 007478A7 jnz 0x00747663
loc_007478AD:
    c.eax = R32(c.esp + 0x20u);  // 007478AD mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 007478B3 mov dword ptr [esp+0x88], 0xFFFFFFFF
    if (ua != 0) {  // 007478BE jz 0x007478C9
        Push(c, c.eax);  // 007478C0 push eax
        CallAt(c, 0x002F5E10, 0x007478C6);  // 007478C1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007478C6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x80u);  // 007478C9 mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 007478D0 pop edi
    c.esi = Pop(c);  // 007478D1 pop esi
    c.ebp = Pop(c);  // 007478D2 pop ebp
    W32(c.fs_base, c.ecx);  // 007478D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007478DA pop ebx
    c.esp = c.esp + 0x7Cu;  // 007478DB add esp, 0x7C
    return Ret(c);  // 007478DE ret
}

// BroLvl_eilendorf_NebelsKilled (0074EDF0): calls the script interface's Scr_SetStringByName ("active"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_SetOrigin, ScrWait_NotifyName ("center_nebel_killed"), the script interface's Objective_SetOrigin, ScrWait_NotifyName ("left_nebel_killed"), the script interface's Objective_SetOrigin, ScrWait_NotifyName ("right_nebel_killed"), Scr_Wait, BroLvl_eiledorf_DamageAliveInArray ("nb_left_germans1"), Scr_Wait, BroLvl_eiledorf_DamageAliveInArray ("nb_left_germans2"), Scr_Wait, BroLvl_eiledorf_DamageAliveInArray ("nb_right_germans1"), Scr_Wait, BroLvl_eiledorf_DamageAliveInArray ("nb_right_germans2"), Scr_Wait, BroLvl_eiledorf_DamageAliveInArray ("center_nb_germans1"), Scr_Wait, BroLvl_eiledorf_DamageAliveInArray ("center_nb_germans2"), Scr_Wait, BroLvl_eilendorf_SpawnGroupByTargetname ("ending_swarm"), Scr_Wait, BroLvl_eiledorf_AlliesLoop, the script interface's Scr_Call2FE3B0ByName, the script interface's Objective_SetOrigin, Scr_Wait, the script interface's GScr_GetNode ("targetname", "ending_redshirt_chain"), the script interface's GScr_SetGoalNode, Scr_WaitTill, the script interface's Scr_Call2FE3B0ByName, the script interface's Scr_SetObjectiveState ("done"), BroLvl_eilendorf_Outro, the script interface's Level_EndMission ("buchholz"); sets to 1 the byte +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_NebelsKilled(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074EDF0 push 0xFFFFFFFF
    Push(c, 0x3669A4u);  // 0074EDF2 push 0x3669A4
    c.eax = R32(c.fs_base);  // 0074EDF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074EDFD push eax
    W32(c.fs_base, c.esp);  // 0074EDFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0074EE05 sub esp, 0x1C
    Push(c, c.edi);  // 0074EE08 push edi
    Push(c, 0x83AECCu);  // 0074EE09 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 0074EE0E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0074EE17);  // 0074EE12 call 0x0011EB50
    Push(c, 0x8AF1742Au);  // 0074EE17 push 0x8AF1742A
    c.eax = c.esp + 0x8u;  // 0074EE1C lea eax, [esp+0x08]
    Push(c, c.eax);  // 0074EE20 push eax
    Push(c, 0x5u);  // 0074EE21 push 0x05
    W32(c.esp + 0x34u, 0x0u);  // 0074EE23 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9222B0u), 0x0074EE31);  // 0074EE2B call [0x009222B0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0074EE31 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0074EE34 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0074EE37 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, c.edi);  // 0074EE3B mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0074EE44);  // 0074EE3F call 0x0011D640
    Push(c, 0x5u);  // 0074EE44 push 0x05
    CallAt(c, R32(0x9222D0u), 0x0074EE4C);  // 0074EE46 call [0x009222D0]
    c.ecx = R32(0x922030u);  // 0074EE4C mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x88Du)));  // 0074EE52 mov al, byte ptr [ecx+0x88D]
    c.esp = c.esp + 0x4u;  // 0074EE58 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_0074EEC1;  // 0074EE5D jnz 0x0074EEC1
    LoadSS(c, 0, R32(0x81F7A8u));  // 0074EE5F movss xmm0, dword ptr [0x0081F7A8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0074EE67 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81F7A4u));  // 0074EE6D movss xmm0, dword ptr [0x0081F7A4]
    c.edx = c.esp + 0x14u;  // 0074EE75 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0074EE79 push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0074EE7A movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x81F7A0u));  // 0074EE80 movss xmm0, dword ptr [0x0081F7A0]
    Push(c, 0x5u);  // 0074EE88 push 0x05
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074EE8A movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222CCu), 0x0074EE96);  // 0074EE90 call [0x009222CC]
    c.eax = R32(0x922030u);  // 0074EE96 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074EE9B add esp, 0x08
    if (c.eax != 0) {  // 0074EEA0 jz 0x0074EEA7
        c.eax = c.eax + 0x4u;  // 0074EEA2 add eax, 0x04
        goto loc_0074EEA9;  // 0074EEA5 jmp 0x0074EEA9
    }
    c.eax = 0u;  // 0074EEA7 xor eax, eax
loc_0074EEA9:
    c.eax = R32(c.eax);  // 0074EEA9 mov eax, [eax]
    Push(c, 0x81F78Cu);  // 0074EEAB push 0x81F78C
    Push(c, c.ecx);  // 0074EEB0 push ecx
    c.ecx = c.esp;  // 0074EEB1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0074EEB3 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0074EEB7 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x0074EEBE);  // 0074EEB9 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0074EEBE add esp, 0x08
loc_0074EEC1:
    c.ecx = R32(0x922030u);  // 0074EEC1 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x968u)));  // 0074EEC7 mov al, byte ptr [ecx+0x968]
    if ((c.eax & 0xFF) != 0) goto loc_0074EF33;  // 0074EECF jnz 0x0074EF33
    LoadSS(c, 0, R32(0x81F788u));  // 0074EED1 movss xmm0, dword ptr [0x0081F788]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0074EED9 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81F784u));  // 0074EEDF movss xmm0, dword ptr [0x0081F784]
    c.edx = c.esp + 0x14u;  // 0074EEE7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0074EEEB push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0074EEEC movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x81F780u));  // 0074EEF2 movss xmm0, dword ptr [0x0081F780]
    Push(c, 0x5u);  // 0074EEFA push 0x05
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074EEFC movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222CCu), 0x0074EF08);  // 0074EF02 call [0x009222CC]
    c.eax = R32(0x922030u);  // 0074EF08 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074EF0D add esp, 0x08
    if (c.eax != 0) {  // 0074EF12 jz 0x0074EF19
        c.eax = c.eax + 0x4u;  // 0074EF14 add eax, 0x04
        goto loc_0074EF1B;  // 0074EF17 jmp 0x0074EF1B
    }
    c.eax = 0u;  // 0074EF19 xor eax, eax
loc_0074EF1B:
    c.eax = R32(c.eax);  // 0074EF1B mov eax, [eax]
    Push(c, 0x81F76Cu);  // 0074EF1D push 0x81F76C
    Push(c, c.ecx);  // 0074EF22 push ecx
    c.ecx = c.esp;  // 0074EF23 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0074EF25 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0074EF29 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x0074EF30);  // 0074EF2B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0074EF30 add esp, 0x08
loc_0074EF33:
    c.ecx = R32(0x922030u);  // 0074EF33 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x994u)));  // 0074EF39 mov al, byte ptr [ecx+0x994]
    if ((c.eax & 0xFF) != 0) goto loc_0074EFA5;  // 0074EF41 jnz 0x0074EFA5
    LoadSS(c, 0, R32(0x81F768u));  // 0074EF43 movss xmm0, dword ptr [0x0081F768]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0074EF4B movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81F764u));  // 0074EF51 movss xmm0, dword ptr [0x0081F764]
    c.edx = c.esp + 0x14u;  // 0074EF59 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0074EF5D push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0074EF5E movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x81F760u));  // 0074EF64 movss xmm0, dword ptr [0x0081F760]
    Push(c, 0x5u);  // 0074EF6C push 0x05
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074EF6E movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222CCu), 0x0074EF7A);  // 0074EF74 call [0x009222CC]
    c.eax = R32(0x922030u);  // 0074EF7A mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074EF7F add esp, 0x08
    if (c.eax != 0) {  // 0074EF84 jz 0x0074EF8B
        c.eax = c.eax + 0x4u;  // 0074EF86 add eax, 0x04
        goto loc_0074EF8D;  // 0074EF89 jmp 0x0074EF8D
    }
    c.eax = 0u;  // 0074EF8B xor eax, eax
loc_0074EF8D:
    c.eax = R32(c.eax);  // 0074EF8D mov eax, [eax]
    Push(c, 0x81F74Cu);  // 0074EF8F push 0x81F74C
    Push(c, c.ecx);  // 0074EF94 push ecx
    c.ecx = c.esp;  // 0074EF95 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0074EF97 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0074EF9B mov [ecx], eax
    CallAt(c, 0x0011E750, 0x0074EFA2);  // 0074EF9D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0074EFA2 add esp, 0x08
loc_0074EFA5:
    Push(c, 0x3FC00000u);  // 0074EFA5 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0074EFAF);  // 0074EFAA call 0x0011E4F0
    c.ecx = c.esp;  // 0074EFAF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0074EFB1 mov [esp+0x10], esp
    Push(c, 0x81F4F0u);  // 0074EFB5 push 0x81F4F0
    CallAt(c, 0x0011EB50, 0x0074EFBF);  // 0074EFBA call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074EFC4);  // 0074EFBF call 0x00749AE0
    Push(c, 0x3DCCCCCDu);  // 0074EFC4 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074EFCE);  // 0074EFC9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074EFCE add esp, 0x04
    c.ecx = c.esp;  // 0074EFD1 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0074EFD3 mov [esp+0x10], esp
    Push(c, 0x81F738u);  // 0074EFD7 push 0x81F738
    CallAt(c, 0x0011EB50, 0x0074EFE1);  // 0074EFDC call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074EFE6);  // 0074EFE1 call 0x00749AE0
    Push(c, 0x3DCCCCCDu);  // 0074EFE6 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074EFF0);  // 0074EFEB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074EFF0 add esp, 0x04
    c.ecx = c.esp;  // 0074EFF3 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0074EFF5 mov [esp+0x10], esp
    Push(c, 0x81F56Cu);  // 0074EFF9 push 0x81F56C
    CallAt(c, 0x0011EB50, 0x0074F003);  // 0074EFFE call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074F008);  // 0074F003 call 0x00749AE0
    Push(c, 0x3DCCCCCDu);  // 0074F008 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074F012);  // 0074F00D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074F012 add esp, 0x04
    c.ecx = c.esp;  // 0074F015 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0074F017 mov [esp+0x10], esp
    Push(c, 0x81F548u);  // 0074F01B push 0x81F548
    CallAt(c, 0x0011EB50, 0x0074F025);  // 0074F020 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074F02A);  // 0074F025 call 0x00749AE0
    Push(c, 0x3DCCCCCDu);  // 0074F02A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074F034);  // 0074F02F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074F034 add esp, 0x04
    c.ecx = c.esp;  // 0074F037 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0074F039 mov [esp+0x10], esp
    Push(c, 0x81F724u);  // 0074F03D push 0x81F724
    CallAt(c, 0x0011EB50, 0x0074F047);  // 0074F042 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074F04C);  // 0074F047 call 0x00749AE0
    Push(c, 0x3DCCCCCDu);  // 0074F04C push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074F056);  // 0074F051 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074F056 add esp, 0x04
    c.ecx = c.esp;  // 0074F059 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0074F05B mov [esp+0x10], esp
    Push(c, 0x81F710u);  // 0074F05F push 0x81F710
    CallAt(c, 0x0011EB50, 0x0074F069);  // 0074F064 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074F06E);  // 0074F069 call 0x00749AE0
    Push(c, 0x3DCCCCCDu);  // 0074F06E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074F078);  // 0074F073 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074F078 add esp, 0x04
    W32(c.esp + 0x10u, c.esp);  // 0074F07B mov [esp+0x10], esp
    c.eax = c.esp;  // 0074F07F mov eax, esp
    Push(c, c.ecx);  // 0074F081 push ecx
    c.ecx = c.esp;  // 0074F082 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0074F084 mov [esp+0x14], esp
    Push(c, 0x81F700u);  // 0074F088 push 0x81F700
    W8(c.eax, uint8_t(0x1u));  // 0074F08D mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0074F095);  // 0074F090 call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x0074F09A);  // 0074F095 call 0x0074A5D0
    Push(c, 0x3DCCCCCDu);  // 0074F09A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074F0A4);  // 0074F09F call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0074F0A4 mov eax, [0x00922030]
    c.esp = c.esp + 0xCu;  // 0074F0A9 add esp, 0x0C
    if (c.eax != 0) {  // 0074F0AE jz 0x0074F0B5
        c.ecx = c.eax + 0x4u;  // 0074F0B0 lea ecx, [eax+0x04]
        goto loc_0074F0B7;  // 0074F0B3 jmp 0x0074F0B7
    }
    c.ecx = 0u;  // 0074F0B5 xor ecx, ecx
loc_0074F0B7:
    Push(c, c.ecx);  // 0074F0B7 push ecx
    c.ecx = R32(c.ecx);  // 0074F0B8 mov ecx, [ecx]
    c.eax = c.esp;  // 0074F0BA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0074F0BC mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0074F0C0 mov [eax], ecx
    CallAt(c, 0x00749150, 0x0074F0C7);  // 0074F0C2 call 0x00749150
    Push(c, 0x0u);  // 0074F0C7 push 0x00
    Push(c, 0x8AF1742Fu);  // 0074F0C9 push 0x8AF1742F
    Push(c, 0x5u);  // 0074F0CE push 0x05
    CallAt(c, R32(0x9222C4u), 0x0074F0D6);  // 0074F0D0 call [0x009222C4]
    LoadSS(c, 0, R32(0x81F6FCu));  // 0074F0D6 movss xmm0, dword ptr [0x0081F6FC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074F0DE movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x81F6F8u));  // 0074F0E4 movss xmm0, dword ptr [0x0081F6F8]
    c.edx = c.esp + 0x24u;  // 0074F0EC lea edx, [esp+0x24]
    Push(c, c.edx);  // 0074F0F0 push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074F0F1 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x81F6F4u));  // 0074F0F7 movss xmm0, dword ptr [0x0081F6F4]
    Push(c, 0x5u);  // 0074F0FF push 0x05
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0074F101 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222CCu), 0x0074F10D);  // 0074F107 call [0x009222CC]
    Push(c, 0x3F800000u);  // 0074F10D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074F117);  // 0074F112 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0074F117 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 0074F11A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0074F11F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F128);  // 0074F123 call 0x0011EB50
    Push(c, 0x81F6DCu);  // 0074F128 push 0x81F6DC
    c.ecx = c.esp + 0xCu;  // 0074F12D lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, 0x1u);  // 0074F131 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x0074F13E);  // 0074F139 call 0x0011EB50
    Push(c, 0x0u);  // 0074F13E push 0x00
    Push(c, 0x0u);  // 0074F140 push 0x00
    c.eax = c.esp + 0x14u;  // 0074F142 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0074F146 push eax
    c.ecx = c.esp + 0x14u;  // 0074F147 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0074F14B push ecx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0074F14C mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221CCu), 0x0074F157);  // 0074F151 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074F157 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x4u, c.eax);  // 0074F15C mov [esp+0x04], eax
    if (ua == ub) {  // 0074F160 jnz 0x0074F16A
        W32(c.esp + 0x4u, 0x0u);  // 0074F162 mov dword ptr [esp+0x04], 0x00
    }
    c.eax = R32(0x922044u);  // 0074F16A mov eax, [0x00922044]
    c.edx = c.esp + 0x4u;  // 0074F16F lea edx, [esp+0x04]
    Push(c, c.edx);  // 0074F173 push edx
    Push(c, c.eax);  // 0074F174 push eax
    CallAt(c, R32(0x922618u), 0x0074F17B);  // 0074F175 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074F17B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0074F17E lea ecx, [esp+0x08]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0074F182 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x0074F18C);  // 0074F187 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0074F18C lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0074F190 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0074F199);  // 0074F194 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074F199 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074F1A0 jz 0x0074F1A7
        c.ecx = c.eax + 0x4u;  // 0074F1A2 lea ecx, [eax+0x04]
        goto loc_0074F1A9;  // 0074F1A5 jmp 0x0074F1A9
    }
    c.ecx = 0u;  // 0074F1A7 xor ecx, ecx
loc_0074F1A9:
    c.eax = 0x60CF69FFu;  // 0074F1A9 mov eax, 0x60CF69FF
    Push(c, c.eax);  // 0074F1AE push eax
    Push(c, c.ecx);  // 0074F1AF push ecx
    c.ecx = R32(c.ecx);  // 0074F1B0 mov ecx, [ecx]
    c.eax = c.esp;  // 0074F1B2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0074F1B4 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0074F1B8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074F1BF);  // 0074F1BA call 0x0011E570
    Push(c, 0x0u);  // 0074F1BF push 0x00
    Push(c, 0x5C578BA2u);  // 0074F1C1 push 0x5C578BA2
    Push(c, 0x5u);  // 0074F1C6 push 0x05
    CallAt(c, R32(0x9222C4u), 0x0074F1CE);  // 0074F1C8 call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 0074F1CE add esp, 0x14
    Push(c, 0x83AE34u);  // 0074F1D1 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 0074F1D6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F1DF);  // 0074F1DA call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0074F1DF lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0074F1E3 push edx
    Push(c, 0x5u);  // 0074F1E4 push 0x05
    W32(c.esp + 0x30u, 0x3u);  // 0074F1E6 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9222BCu), 0x0074F1F4);  // 0074F1EE call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0074F1F4 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0074F1F7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0074F1FB mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0074F204);  // 0074F1FF call 0x0011D640
    c.eax = R32(0x922030u);  // 0074F204 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074F20B jz 0x0074F212
        c.eax = c.eax + 0x4u;  // 0074F20D add eax, 0x04
        goto loc_0074F214;  // 0074F210 jmp 0x0074F214
    }
    c.eax = 0u;  // 0074F212 xor eax, eax
loc_0074F214:
    c.eax = R32(c.eax);  // 0074F214 mov eax, [eax]
    Push(c, c.ecx);  // 0074F216 push ecx
    c.ecx = c.esp;  // 0074F217 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0074F219 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 0074F21D mov [ecx], eax
    CallAt(c, 0x0074E870, 0x0074F224);  // 0074F21F call 0x0074E870
    c.esp = c.esp + 0x4u;  // 0074F224 add esp, 0x04
    Push(c, 0x82BCA0u);  // 0074F227 push 0x82BCA0
    c.ecx = c.esp + 0x14u;  // 0074F22C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074F235);  // 0074F230 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0074F235 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0074F239 push ecx
    W32(c.esp + 0x2Cu, 0x4u);  // 0074F23A mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x922434u), 0x0074F248);  // 0074F242 call [0x00922434]
    c.esp = c.esp + 0x4u;  // 0074F248 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0074F24B lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 0074F24F mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0074F258);  // 0074F253 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0074F258 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0074F25C mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0074F263 pop edi
    c.esp = c.esp + 0x28u;  // 0074F264 add esp, 0x28
    return Ret(c);  // 0074F267 ret
}

// BroLvl_eilendorf_Event4SquadSpots (0075C680): calls the script interface's Player_Teleport, the script interface's Player_Call24EBF0, Scr_WaitOnObject (2 times), the script interface's GScr_GetNode ("targetname", "kelly_event4_spot"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "smith_event4_spot"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_SetStringByName ("done"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the bytes +0x90C, +0x44, +0x90C of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_BridgeShermans, BroLvl_eilendorf_Event6Cemetery, BroLvl_eilendorf_Event4RallyArea; in an SEH frame, its script strings released
void BroLvl_eilendorf_Event4SquadSpots(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0075C680 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0075C686 push 0xFFFFFFFF
    Push(c, 0x36779Au);  // 0075C688 push 0x36779A
    Push(c, c.eax);  // 0075C68D push eax
    c.eax = R32(0x922030u);  // 0075C68E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0075C693 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x84Cu)));  // 0075C69A mov al, byte ptr [eax+0x84C]
    c.esp = c.esp - 0x2Cu;  // 0075C6A0 sub esp, 0x2C
    if ((c.eax & 0xFF) == 0) {  // 0075C6A5 jnz 0x0075C715
        LoadSS(c, 0, R32(0x820508u));  // 0075C6A7 movss xmm0, dword ptr [0x00820508]
        c.edx = R32(0x922044u);  // 0075C6AF mov edx, [0x00922044]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0075C6B5 movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(0x808C18u));  // 0075C6BB movss xmm0, dword ptr [0x00808C18]
        c.ecx = c.esp + 0x8u;  // 0075C6C3 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0075C6C7 push ecx
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0075C6C8 movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x83EF08u));  // 0075C6CE movss xmm0, dword ptr [0x0083EF08]
        Push(c, c.edx);  // 0075C6D6 push edx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0075C6D7 movss [esp+0x18], xmm0
        CallAt(c, R32(0x9227F4u), 0x0075C6E3);  // 0075C6DD call [0x009227F4]
        c.ecx = R32(0x922044u);  // 0075C6E3 mov ecx, [0x00922044]
        c.xmm[0] = X86Xmm{};  // 0075C6E9 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x8053D8u));  // 0075C6EC movss xmm1, dword ptr [0x008053D8]
        c.eax = c.esp + 0x10u;  // 0075C6F4 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0075C6F8 push eax
        Push(c, c.ecx);  // 0075C6F9 push ecx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0075C6FA movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0075C700 movss [esp+0x1C], xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0075C706 movss [esp+0x20], xmm0
        CallAt(c, R32(0x9227FCu), 0x0075C712);  // 0075C70C call [0x009227FC]
        c.esp = c.esp + 0x10u;  // 0075C712 add esp, 0x10
    }
    c.edx = R32(0x922030u);  // 0075C715 mov edx, [0x00922030]
    W8(c.edx + 0x90Cu, uint8_t(0x1u));  // 0075C71B mov byte ptr [edx+0x90C], 0x01
    c.eax = R32(0x922030u);  // 0075C722 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x984u);  // 0075C727 mov ecx, [eax+0x984]
    Push(c, c.ecx);  // 0075C72D push ecx
    CallAt(c, 0x0011E780, 0x0075C733);  // 0075C72E call 0x0011E780
    c.edx = R32(0x922030u);  // 0075C733 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x900u);  // 0075C739 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0075C73F push eax
    CallAt(c, 0x0011E780, 0x0075C745);  // 0075C740 call 0x0011E780
    c.ecx = R32(0x922030u);  // 0075C745 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x84Cu)));  // 0075C74B mov al, byte ptr [ecx+0x84C]
    c.esp = c.esp + 0x8u;  // 0075C751 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0075C756 jnz 0x0075C8E9
        Push(c, 0x82DDA8u);  // 0075C75C push 0x82DDA8
        c.ecx = c.esp + 0x8u;  // 0075C761 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0075C76A);  // 0075C765 call 0x0011EB50
        Push(c, 0x81EAE0u);  // 0075C76A push 0x81EAE0
        c.ecx = c.esp + 0x4u;  // 0075C76F lea ecx, [esp+0x04]
        W32(c.esp + 0x38u, 0x0u);  // 0075C773 mov dword ptr [esp+0x38], 0x00
        CallAt(c, 0x0011EB50, 0x0075C780);  // 0075C77B call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0075C780 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 0075C783 movss xmm1, dword ptr [0x0083EB60]
        Push(c, 0x0u);  // 0075C78B push 0x00
        Push(c, 0x0u);  // 0075C78D push 0x00
        c.ecx = c.esp + 0xCu;  // 0075C78F lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0075C793 push ecx
        c.edx = c.esp + 0xCu;  // 0075C794 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0075C798 push edx
        W8(c.esp + 0x44u, uint8_t(0x1u));  // 0075C799 mov byte ptr [esp+0x44], 0x01
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0075C79E movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0075C7A4 movss [esp+0x1C], xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0075C7AA movss [esp+0x20], xmm0
        CallAt(c, R32(0x9221CCu), 0x0075C7B6);  // 0075C7B0 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0075C7B6 add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) {  // 0075C7BC jnz 0x0075C7C0
            c.eax = 0u;  // 0075C7BE xor eax, eax
        }
        Push(c, c.eax);  // 0075C7C0 push eax
        c.eax = c.esp + 0x24u;  // 0075C7C1 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0075C7C5 push eax
        CallAt(c, R32(0x922AB8u), 0x0075C7CC);  // 0075C7C6 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0075C7CC mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 0075C7CE mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0075C7D2 mov edx, [eax+0x04]
        c.ecx = R32(0x922030u);  // 0075C7D5 mov ecx, [0x00922030]
        W32(c.esp + 0x20u, c.edx);  // 0075C7DB mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 0075C7DF mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0075C7E2 push 0x01
        W32(c.esp + 0x28u, c.eax);  // 0075C7E4 mov [esp+0x28], eax
        c.eax = R32(c.ecx + 0x848u);  // 0075C7E8 mov eax, [ecx+0x848]
        c.edx = c.esp + 0x14u;  // 0075C7EE lea edx, [esp+0x14]
        Push(c, c.edx);  // 0075C7F2 push edx
        c.ecx = c.esp + 0x24u;  // 0075C7F3 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0075C7F7 push ecx
        Push(c, c.eax);  // 0075C7F8 push eax
        CallAt(c, R32(0x9226F8u), 0x0075C7FF);  // 0075C7F9 call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0075C7FF add esp, 0x18
        c.ecx = c.esp;  // 0075C802 lea ecx, [esp]
        W8(c.esp + 0x34u, uint8_t(0x0u));  // 0075C805 mov byte ptr [esp+0x34], 0x00
        CallAt(c, 0x0011D640, 0x0075C80F);  // 0075C80A call 0x0011D640
        c.ecx = c.esp + 0x4u;  // 0075C80F lea ecx, [esp+0x04]
        W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0075C813 mov dword ptr [esp+0x34], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0075C820);  // 0075C81B call 0x0011D640
        Push(c, 0x82DDA8u);  // 0075C820 push 0x82DDA8
        c.ecx = c.esp + 0x4u;  // 0075C825 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0075C82E);  // 0075C829 call 0x0011EB50
        Push(c, 0x81EACCu);  // 0075C82E push 0x81EACC
        c.ecx = c.esp + 0x8u;  // 0075C833 lea ecx, [esp+0x08]
        W32(c.esp + 0x38u, 0x2u);  // 0075C837 mov dword ptr [esp+0x38], 0x02
        CallAt(c, 0x0011EB50, 0x0075C844);  // 0075C83F call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0075C844 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 0075C847 movss xmm1, dword ptr [0x0083EB60]
        Push(c, 0x0u);  // 0075C84F push 0x00
        Push(c, 0x0u);  // 0075C851 push 0x00
        c.edx = c.esp + 0x8u;  // 0075C853 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0075C857 push edx
        c.eax = c.esp + 0x10u;  // 0075C858 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0075C85C push eax
        W8(c.esp + 0x44u, uint8_t(0x3u));  // 0075C85D mov byte ptr [esp+0x44], 0x03
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0075C862 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0075C868 movss [esp+0x28], xmm1
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0075C86E movss [esp+0x2C], xmm0
        CallAt(c, R32(0x9221CCu), 0x0075C87A);  // 0075C874 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0075C87A add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) {  // 0075C880 jnz 0x0075C884
            c.eax = 0u;  // 0075C882 xor eax, eax
        }
        Push(c, c.eax);  // 0075C884 push eax
        c.ecx = c.esp + 0x24u;  // 0075C885 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0075C889 push ecx
        CallAt(c, R32(0x922AB8u), 0x0075C890);  // 0075C88A call [0x00922AB8]
        c.edx = R32(c.eax);  // 0075C890 mov edx, [eax]
        W32(c.esp + 0x10u, c.edx);  // 0075C892 mov [esp+0x10], edx
        c.ecx = R32(c.eax + 0x4u);  // 0075C896 mov ecx, [eax+0x04]
        W32(c.esp + 0x14u, c.ecx);  // 0075C899 mov [esp+0x14], ecx
        c.edx = R32(c.eax + 0x8u);  // 0075C89D mov edx, [eax+0x08]
        c.eax = R32(0x922030u);  // 0075C8A0 mov eax, [0x00922030]
        Push(c, 0x1u);  // 0075C8A5 push 0x01
        W32(c.esp + 0x1Cu, c.edx);  // 0075C8A7 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x908u);  // 0075C8AB mov eax, [eax+0x908]
        c.ecx = c.esp + 0x20u;  // 0075C8B1 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0075C8B5 push ecx
        c.edx = c.esp + 0x18u;  // 0075C8B6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0075C8BA push edx
        Push(c, c.eax);  // 0075C8BB push eax
        CallAt(c, R32(0x9226F8u), 0x0075C8C2);  // 0075C8BC call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0075C8C2 add esp, 0x18
        c.ecx = c.esp + 0x4u;  // 0075C8C5 lea ecx, [esp+0x04]
        W8(c.esp + 0x34u, uint8_t(0x2u));  // 0075C8C9 mov byte ptr [esp+0x34], 0x02
        CallAt(c, 0x0011D640, 0x0075C8D3);  // 0075C8CE call 0x0011D640
        c.ecx = c.esp;  // 0075C8D3 lea ecx, [esp]
        W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0075C8D6 mov dword ptr [esp+0x34], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0075C8E3);  // 0075C8DE call 0x0011D640
        c.ecx = R32(0x922030u);  // 0075C8E3 mov ecx, [0x00922030]
    }
    if (c.ecx != 0) {  // 0075C8EB jz 0x0075C8F2
        c.eax = c.ecx + 0x4u;  // 0075C8ED lea eax, [ecx+0x04]
        goto loc_0075C8F4;  // 0075C8F0 jmp 0x0075C8F4
    }
    c.eax = 0u;  // 0075C8F2 xor eax, eax
loc_0075C8F4:
    Push(c, c.esi);  // 0075C8F4 push esi
    c.esi = R32(c.eax);  // 0075C8F5 mov esi, [eax]
    Push(c, 0xCu);  // 0075C8F7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075C8FF);  // 0075C8F9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075C8FF add esp, 0x04
    if (c.eax != 0) {  // 0075C904 jz 0x0075C918
        W32(c.eax, 0x7F5BA0u);  // 0075C906 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7413F0u);  // 0075C90C mov dword ptr [eax+0x04], 0x7413F0
        W32(c.eax + 0x8u, c.esi);  // 0075C913 mov [eax+0x08], esi
        goto loc_0075C91A;  // 0075C916 jmp 0x0075C91A
    }
    c.eax = 0u;  // 0075C918 xor eax, eax
loc_0075C91A:
    Push(c, 0x0u);  // 0075C91A push 0x00
    Push(c, c.eax);  // 0075C91C push eax
    Push(c, c.esi);  // 0075C91D push esi
    Push(c, 0x0u);  // 0075C91E push 0x00
    Push(c, 0x0u);  // 0075C920 push 0x00
    Push(c, 0x0u);  // 0075C922 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075C92A);  // 0075C924 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0075C92A add esp, 0x18
    Push(c, 0x83AE34u);  // 0075C92D push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0075C932 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0075C93B);  // 0075C936 call 0x0011EB50
    Push(c, 0x5C578BA7u);  // 0075C93B push 0x5C578BA7
    c.eax = c.esp + 0xCu;  // 0075C940 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0075C944 push eax
    Push(c, 0x1u);  // 0075C945 push 0x01
    W32(c.esp + 0x44u, 0x4u);  // 0075C947 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9222B0u), 0x0075C955);  // 0075C94F call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 0075C955 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0075C958 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0075C95C mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0075C969);  // 0075C964 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075C969 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075C970 jz 0x0075C977
        c.eax = c.eax + 0x4u;  // 0075C972 add eax, 0x04
        goto loc_0075C979;  // 0075C975 jmp 0x0075C979
    }
    c.eax = 0u;  // 0075C977 xor eax, eax
loc_0075C979:
    c.esi = R32(c.eax);  // 0075C979 mov esi, [eax]
    Push(c, 0xCu);  // 0075C97B push 0x0C
    CallAt(c, R32(0x922928u), 0x0075C983);  // 0075C97D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075C983 add esp, 0x04
    if (c.eax != 0) {  // 0075C988 jz 0x0075C99C
        W32(c.eax, 0x7F5BA0u);  // 0075C98A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x75BD10u);  // 0075C990 mov dword ptr [eax+0x04], 0x75BD10
        W32(c.eax + 0x8u, c.esi);  // 0075C997 mov [eax+0x08], esi
        goto loc_0075C99E;  // 0075C99A jmp 0x0075C99E
    }
    c.eax = 0u;  // 0075C99C xor eax, eax
loc_0075C99E:
    Push(c, 0x0u);  // 0075C99E push 0x00
    Push(c, c.eax);  // 0075C9A0 push eax
    Push(c, c.esi);  // 0075C9A1 push esi
    Push(c, 0x0u);  // 0075C9A2 push 0x00
    Push(c, 0x0u);  // 0075C9A4 push 0x00
    Push(c, 0x0u);  // 0075C9A6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075C9AE);  // 0075C9A8 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075C9AE mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075C9B3 add esp, 0x18
    if (c.eax != 0) {  // 0075C9B8 jz 0x0075C9BF
        c.eax = c.eax + 0x4u;  // 0075C9BA add eax, 0x04
        goto loc_0075C9C1;  // 0075C9BD jmp 0x0075C9C1
    }
    c.eax = 0u;  // 0075C9BF xor eax, eax
loc_0075C9C1:
    c.esi = R32(c.eax);  // 0075C9C1 mov esi, [eax]
    Push(c, 0xCu);  // 0075C9C3 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075C9CB);  // 0075C9C5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075C9CB add esp, 0x04
    if (c.eax != 0) {  // 0075C9D0 jz 0x0075C9E4
        W32(c.eax, 0x7F5BA0u);  // 0075C9D2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x743610u);  // 0075C9D8 mov dword ptr [eax+0x04], 0x743610
        W32(c.eax + 0x8u, c.esi);  // 0075C9DF mov [eax+0x08], esi
        goto loc_0075C9E6;  // 0075C9E2 jmp 0x0075C9E6
    }
    c.eax = 0u;  // 0075C9E4 xor eax, eax
loc_0075C9E6:
    Push(c, 0x0u);  // 0075C9E6 push 0x00
    Push(c, c.eax);  // 0075C9E8 push eax
    Push(c, c.esi);  // 0075C9E9 push esi
    Push(c, 0x0u);  // 0075C9EA push 0x00
    Push(c, 0x0u);  // 0075C9EC push 0x00
    Push(c, 0x0u);  // 0075C9EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075C9F6);  // 0075C9F0 call [0x0092216C]
    c.ecx = R32(0x922030u);  // 0075C9F6 mov ecx, [0x00922030]
    W8(c.ecx + 0x90Cu, uint8_t(0x1u));  // 0075C9FC mov byte ptr [ecx+0x90C], 0x01
    c.ecx = R32(c.esp + 0x48u);  // 0075CA03 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0075CA07 add esp, 0x18
    c.esi = Pop(c);  // 0075CA0A pop esi
    W32(c.fs_base, c.ecx);  // 0075CA0B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 0075CA12 add esp, 0x38
    return Ret(c);  // 0075CA15 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00740270) { decomp::BroLvl_eilendorf_SetupEventTriggers1(ctx); }
DECOMP_FUNC(00747580) { decomp::BroLvl_eiledorf_GetCvarInt_RadiusDamage_g_player_maxhealth(ctx); }
DECOMP_FUNC(0074EDF0) { decomp::BroLvl_eilendorf_NebelsKilled(ctx); }
DECOMP_FUNC(0075C680) { decomp::BroLvl_eilendorf_Event4SquadSpots(ctx); }
