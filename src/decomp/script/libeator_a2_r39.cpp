// script / LIBEATOR mission section, agent 2 round 39: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_libeator_EndOn_RandomFloat_med_shake (00568310): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Earthquake, the script interface's GScr_PlaySound ("med_shake"), Scr_Wait, the script interface's GScr_Earthquake, the script interface's GScr_PlaySound ("med_shake"), Scr_Wait, the script interface's GScr_Earthquake, the script interface's GScr_PlaySound ("big_shake"), Scr_Wait; in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_RandomFloat_med_shake(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00568310 push 0xFFFFFFFF
    Push(c, 0x34C0AEu);  // 00568312 push 0x34C0AE
    c.eax = R32(c.fs_base);  // 00568317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056831D push eax
    W32(c.fs_base, c.esp);  // 0056831E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00568325 sub esp, 0x28
    LoadSS(c, 0, R32(0x922EB8u));  // 00568328 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921E54u);  // 00568330 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 00568337 push esi
    Push(c, c.edi);  // 00568338 push edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00568339 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0056833F movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00568345 movss [esp+0x20], xmm0
    if (ua != 0) {  // 0056834B jz 0x00568352
        c.eax = c.eax + 0x4u;  // 0056834D add eax, 0x04
        goto loc_00568354;  // 00568350 jmp 0x00568354
    }
    c.eax = 0u;  // 00568352 xor eax, eax
loc_00568354:
    c.eax = R32(c.eax);  // 00568354 mov eax, [eax]
    Push(c, 0xA581DEA3u);  // 00568356 push 0xA581DEA3
    Push(c, c.eax);  // 0056835B push eax
    CallAt(c, R32(0x922188u), 0x00568362);  // 0056835C call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00568362 add esp, 0x08
    c.edi = c.edi | 0xFFFFFFFFu;  // 00568365 or edi, 0xFFFFFFFF
    goto loc_00568370;  // 00568368 jmp 0x00568370
loc_00568370:
    Push(c, 0x41A00000u);  // 00568370 push 0x41A00000
    CallAt(c, R32(0x922230u), 0x0056837B);  // 00568375 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 0056837B fstp [esp+0x18]
    c.eax = R32(c.esp + 0x18u);  // 0056837F mov eax, [esp+0x18]
    Push(c, c.eax);  // 00568383 push eax
    CallAt(c, 0x0011E4F0, 0x00568389);  // 00568384 call 0x0011E4F0
    Push(c, 0x5u);  // 00568389 push 0x05
    CallAt(c, R32(0x92222Cu), 0x00568391);  // 0056838B call [0x0092222C]
    c.ecx = R32(0x921E68u);  // 00568391 mov ecx, [0x00921E68]
    Push(c, c.ecx);  // 00568397 push ecx
    c.edx = c.esp + 0x34u;  // 00568398 lea edx, [esp+0x34]
    c.esi = c.eax;  // 0056839C mov esi, eax
    Push(c, c.edx);  // 0056839E push edx
    c.esi = c.esi + 1u;  // 0056839F inc esi
    CallAt(c, R32(0x922B20u), 0x005683A6);  // 005683A0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005683A6 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 005683A8 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005683AC mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 005683AF mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 005683B3 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 005683B6 mov [esp+0x34], eax
    c.eax = c.esi - 0x1u;  // 005683BA lea eax, [esi-0x01]
    c.esp = c.esp + 0x14u;  // 005683BD add esp, 0x14
    if (c.eax > 0x4u) goto loc_00568370;  // 005683C3 jnbe 0x00568370
    switch (R32(c.eax * 4 + 0x568580u)) {  // 005683C5 jmp [eax*4+0x568580]
    case 0x5683CCu: goto loc_005683CC;
    case 0x5683F8u: goto loc_005683F8;
    case 0x568424u: goto loc_00568424;
    case 0x568497u: goto loc_00568497;
    case 0x56850Au: goto loc_0056850A;
    default: return Jump(c, R32(c.eax * 4 + 0x568580u));
    }
loc_005683CC:
    Push(c, 0x47C35000u);  // 005683CC push 0x47C35000
    c.ecx = c.esp + 0x1Cu;  // 005683D1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005683D5 push ecx
    Push(c, 0x40000000u);  // 005683D6 push 0x40000000
    Push(c, 0x3D4CCCCDu);  // 005683DB push 0x3D4CCCCD
    CallAt(c, R32(0x922444u), 0x005683E6);  // 005683E0 call [0x00922444]
    Push(c, 0x40000000u);  // 005683E6 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005683F0);  // 005683EB call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 005683F0 add esp, 0x14
    goto loc_00568370;  // 005683F3 jmp 0x00568370
loc_005683F8:
    Push(c, 0x47C35000u);  // 005683F8 push 0x47C35000
    c.edx = c.esp + 0x1Cu;  // 005683FD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00568401 push edx
    Push(c, 0x3FC00000u);  // 00568402 push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 00568407 push 0x3DCCCCCD
    CallAt(c, R32(0x922444u), 0x00568412);  // 0056840C call [0x00922444]
    Push(c, 0x3FC00000u);  // 00568412 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0056841C);  // 00568417 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0056841C add esp, 0x14
    goto loc_00568370;  // 0056841F jmp 0x00568370
loc_00568424:
    Push(c, 0x47C35000u);  // 00568424 push 0x47C35000
    c.eax = c.esp + 0x1Cu;  // 00568429 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0056842D push eax
    Push(c, 0x3FA00000u);  // 0056842E push 0x3FA00000
    Push(c, 0x3E19999Au);  // 00568433 push 0x3E19999A
    CallAt(c, R32(0x922444u), 0x0056843E);  // 00568438 call [0x00922444]
    c.esp = c.esp + 0x10u;  // 0056843E add esp, 0x10
    Push(c, 0x8054C4u);  // 00568441 push 0x8054C4
    c.ecx = c.esp + 0xCu;  // 00568446 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0056844F);  // 0056844A call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 0056844F mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 00568455 mov eax, [ecx+0xA20]
    Push(c, 0x0u);  // 0056845B push 0x00
    Push(c, 0x0u);  // 0056845D push 0x00
    Push(c, 0x0u);  // 0056845F push 0x00
    c.edx = c.esp + 0x14u;  // 00568461 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00568465 push edx
    Push(c, c.eax);  // 00568466 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00568467 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00568475);  // 0056846F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00568475 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00568478 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, c.edi);  // 0056847C mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00568485);  // 00568480 call 0x0011D640
    Push(c, 0x3FA00000u);  // 00568485 push 0x3FA00000
    CallAt(c, 0x0011E4F0, 0x0056848F);  // 0056848A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0056848F add esp, 0x04
    goto loc_00568370;  // 00568492 jmp 0x00568370
loc_00568497:
    Push(c, 0x47C35000u);  // 00568497 push 0x47C35000
    c.eax = c.esp + 0x1Cu;  // 0056849C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005684A0 push eax
    Push(c, 0x3F000000u);  // 005684A1 push 0x3F000000
    Push(c, 0x3E4CCCCDu);  // 005684A6 push 0x3E4CCCCD
    CallAt(c, R32(0x922444u), 0x005684B1);  // 005684AB call [0x00922444]
    c.esp = c.esp + 0x10u;  // 005684B1 add esp, 0x10
    Push(c, 0x8054C4u);  // 005684B4 push 0x8054C4
    c.ecx = c.esp + 0x10u;  // 005684B9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005684C2);  // 005684BD call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005684C2 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 005684C8 mov eax, [ecx+0xA20]
    Push(c, 0x0u);  // 005684CE push 0x00
    Push(c, 0x0u);  // 005684D0 push 0x00
    Push(c, 0x0u);  // 005684D2 push 0x00
    c.edx = c.esp + 0x18u;  // 005684D4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005684D8 push edx
    Push(c, c.eax);  // 005684D9 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 005684DA mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221DCu), 0x005684E8);  // 005684E2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005684E8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005684EB lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 005684EF mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005684F8);  // 005684F3 call 0x0011D640
    Push(c, 0x3F000000u);  // 005684F8 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00568502);  // 005684FD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00568502 add esp, 0x04
    goto loc_00568370;  // 00568505 jmp 0x00568370
loc_0056850A:
    Push(c, 0x47C35000u);  // 0056850A push 0x47C35000
    c.eax = c.esp + 0x1Cu;  // 0056850F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00568513 push eax
    Push(c, 0x3F4CCCCDu);  // 00568514 push 0x3F4CCCCD
    Push(c, 0x3F000000u);  // 00568519 push 0x3F000000
    CallAt(c, R32(0x922444u), 0x00568524);  // 0056851E call [0x00922444]
    c.esp = c.esp + 0x10u;  // 00568524 add esp, 0x10
    Push(c, 0x8054B8u);  // 00568527 push 0x8054B8
    c.ecx = c.esp + 0x14u;  // 0056852C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00568535);  // 00568530 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00568535 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 0056853B mov eax, [ecx+0xA20]
    Push(c, 0x0u);  // 00568541 push 0x00
    Push(c, 0x0u);  // 00568543 push 0x00
    Push(c, 0x0u);  // 00568545 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00568547 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0056854B push edx
    Push(c, c.eax);  // 0056854C push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 0056854D mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221DCu), 0x0056855B);  // 00568555 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0056855B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0056855E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 00568562 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0056856B);  // 00568566 call 0x0011D640
    Push(c, 0x3F4CCCCDu);  // 0056856B push 0x3F4CCCCD
    CallAt(c, 0x0011E4F0, 0x00568575);  // 00568570 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00568575 add esp, 0x04
    goto loc_00568370;  // 00568578 jmp 0x00568370
}

// BroLvl_libeator_EndOn_GetOrigin (00569330): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin (3 times), the script interface's GScr_Unlink, the script interface's ScrEnt_GetOrigin (3 times), the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, Scr_WaitFrames
void BroLvl_libeator_EndOn_GetOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x921E54u);  // 00569330 mov eax, [0x00921E54]
    c.esp = c.esp - 0x84u;  // 00569335 sub esp, 0x84
    ua = c.eax;
    Push(c, c.esi);  // 0056933D push esi
    if (ua != 0) {  // 0056933E jz 0x00569345
        c.eax = c.eax + 0x4u;  // 00569340 add eax, 0x04
        goto loc_00569347;  // 00569343 jmp 0x00569347
    }
    c.eax = 0u;  // 00569345 xor eax, eax
loc_00569347:
    c.eax = R32(c.eax);  // 00569347 mov eax, [eax]
    Push(c, 0x647548A5u);  // 00569349 push 0x647548A5
    Push(c, c.eax);  // 0056934E push eax
    CallAt(c, R32(0x922188u), 0x00569355);  // 0056934F call [0x00922188]
    c.esi = R32(c.esp + 0x94u);  // 00569355 mov esi, [esp+0x94]
    c.eax = c.esp + 0x18u;  // 0056935C lea eax, [esp+0x18]
    Push(c, c.esi);  // 00569360 push esi
    Push(c, c.eax);  // 00569361 push eax
    CallAt(c, R32(0x922B20u), 0x00569368);  // 00569362 call [0x00922B20]
    c.ecx = R32(0x921E54u);  // 00569368 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 0056936E mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 00569374 push edx
    c.eax = c.esp + 0x24u;  // 00569375 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00569379 push eax
    CallAt(c, R32(0x922B20u), 0x00569380);  // 0056937A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00569380 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00569382 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00569385 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 00569388 mov [esp+0x1C], ecx
    c.ecx = c.esp + 0x4Cu;  // 0056938C lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00569390 push esi
    Push(c, c.ecx);  // 00569391 push ecx
    W32(c.esp + 0x28u, c.edx);  // 00569392 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 00569396 mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x005693A0);  // 0056939A call [0x00922B20]
    c.edx = R32(c.eax);  // 005693A0 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005693A2 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 005693A5 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 005693A9 mov edx, [eax+0x08]
    Push(c, c.esi);  // 005693AC push esi
    W32(c.esp + 0x38u, c.ecx);  // 005693AD mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 005693B1 mov [esp+0x3C], edx
    CallAt(c, R32(0x92250Cu), 0x005693BB);  // 005693B5 call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 005693BB add esp, 0x24
    c.edi = c.edi;  // 005693BE mov edi, edi
loc_005693C0:
    c.eax = R32(0x921E54u);  // 005693C0 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005693C5 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 005693CB push ecx
    c.edx = c.esp + 0x50u;  // 005693CC lea edx, [esp+0x50]
    Push(c, c.edx);  // 005693D0 push edx
    CallAt(c, R32(0x922B20u), 0x005693D7);  // 005693D1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005693D7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005693D9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005693DC mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 005693DF movss xmm0, dword ptr [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 005693E5 add esp, 0x08
    W32(c.esp + 0x28u, c.ecx);  // 005693E8 mov [esp+0x28], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x28u);
    W32(c.esp + 0x30u, c.eax);  // 005693F1 mov [esp+0x30], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 005693F5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x2Cu, c.edx);  // 005693F9 mov [esp+0x2C], edx
    if (EvenParity(ua & ub)) goto loc_00569425;  // 005693FD jp 0x00569425
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 005693FF movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0x2Cu)));  // 0056940A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00569425;  // 0056940E jp 0x00569425
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00569410 movss xmm0, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0x30u)));  // 0056941B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005694D0;  // 0056941F jnp 0x005694D0
loc_00569425:
    c.ecx = R32(0x921E54u);  // 00569425 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 0056942B mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 00569431 push edx
    c.eax = c.esp + 0x74u;  // 00569432 lea eax, [esp+0x74]
    Push(c, c.eax);  // 00569436 push eax
    CallAt(c, R32(0x922B20u), 0x0056943D);  // 00569437 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056943D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056943F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00569442 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00569445 mov [esp+0x48], ecx
    c.ecx = R32(0x921E54u);  // 00569449 mov ecx, [0x00921E54]
    W32(c.esp + 0x4Cu, c.edx);  // 0056944F mov [esp+0x4C], edx
    c.edx = R32(c.ecx + 0xA20u);  // 00569453 mov edx, [ecx+0xA20]
    W32(c.esp + 0x50u, c.eax);  // 00569459 mov [esp+0x50], eax
    Push(c, c.edx);  // 0056945D push edx
    c.eax = c.esp + 0x64u;  // 0056945E lea eax, [esp+0x64]
    Push(c, c.eax);  // 00569462 push eax
    CallAt(c, R32(0x922B20u), 0x00569469);  // 00569463 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00569469 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 0056946C mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0056946E movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 00569474 subss xmm0, [esp+0x14]
    c.eax = R32(c.eax + 0x8u);  // 0056947A mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056947D movss [esp+0x2C], xmm0
    W32(c.esp + 0x48u, c.edx);  // 00569483 mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00569487 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0056948D subss xmm0, [esp+0x18]
    c.edx = R32(c.esp + 0x2Cu);  // 00569493 mov edx, [esp+0x2C]
    W32(c.esp + 0x44u, c.ecx);  // 00569497 mov [esp+0x44], ecx
    c.esp = c.esp + 0x4u;  // 0056949B add esp, 0x04
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056949E movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 005694A4 movss xmm0, dword ptr [esp+0x24]
    c.ecx = c.esp;  // 005694AA mov ecx, esp
    W32(c.ecx, c.edx);  // 005694AC mov [ecx], edx
    W32(c.esp + 0x48u, c.eax);  // 005694AE mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x2Cu);  // 005694B2 mov eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005694B6 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 005694BC mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 005694C0 mov [ecx+0x04], eax
    Push(c, c.esi);  // 005694C3 push esi
    W32(c.ecx + 0x8u, c.edx);  // 005694C4 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x005694CD);  // 005694C7 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 005694CD add esp, 0x10
loc_005694D0:
    c.eax = R32(0x921E54u);  // 005694D0 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005694D5 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 005694DB push ecx
    c.edx = c.esp + 0x68u;  // 005694DC lea edx, [esp+0x68]
    Push(c, c.edx);  // 005694E0 push edx
    CallAt(c, R32(0x922B20u), 0x005694E7);  // 005694E1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005694E7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005694E9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005694EC mov eax, [eax+0x08]
    W32(c.esp + 0xCu, c.ecx);  // 005694EF mov [esp+0x0C], ecx
    c.ecx = R32(0x921E54u);  // 005694F3 mov ecx, [0x00921E54]
    W32(c.esp + 0x10u, c.edx);  // 005694F9 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0xCD4u);  // 005694FD mov edx, [ecx+0xCD4]
    W32(c.esp + 0x14u, c.eax);  // 00569503 mov [esp+0x14], eax
    Push(c, c.edx);  // 00569507 push edx
    c.eax = c.esp + 0x88u;  // 00569508 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0056950F push eax
    CallAt(c, R32(0x922BA0u), 0x00569516);  // 00569510 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00569516 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00569518 add esp, 0x04
    c.ecx = c.esp;  // 0056951B mov ecx, esp
    W32(c.ecx, c.edx);  // 0056951D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0056951F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00569522 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00569525 mov [ecx+0x04], edx
    Push(c, c.esi);  // 00569528 push esi
    W32(c.ecx + 0x8u, c.eax);  // 00569529 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00569532);  // 0056952C call [0x00922BA4]
    Push(c, 0x0u);  // 00569532 push 0x00
    CallAt(c, 0x0011E540, 0x00569539);  // 00569534 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 00569539 add esp, 0x14
    goto loc_005693C0;  // 0056953C jmp 0x005693C0
}

// BroLvl_libeator_RandomFloat_GetAngles (0056C569): calls the script interface's Scr_RandomFloat (5 times), the script interface's ScrEnt_GetAngles (3 times), the script interface's GScr_RotateTo, Scr_WaitTill, Scr_Wait, the script interface's ScrEnt_GetAngles (3 times), the script interface's GScr_RotateTo, Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0x40A00000, 0x40400000, 0x41100000, 0x40000000, 0x3F000000, 0x3F800000, 0x1EF3B22E)
void BroLvl_libeator_RandomFloat_GetAngles(X86Context& c) {
    c.esp = c.esp;  // 0056C569 lea esp, [esp]
loc_0056C570:
    Push(c, 0x40A00000u);  // 0056C570 push 0x40A00000
    CallAt(c, R32(0x922230u), 0x0056C57B);  // 0056C575 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C57B fsubr [0x0083EBA8]
    Push(c, 0x40400000u);  // 0056C581 push 0x40400000
    FstpF(c, c.esp + 0x20u);  // 0056C586 fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0056C590);  // 0056C58A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C590 fsubr [0x0083EB20]
    Push(c, 0x41100000u);  // 0056C596 push 0x41100000
    FstpF(c, c.esp + 0x20u);  // 0056C59B fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0056C5A5);  // 0056C59F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C5A5 fsubr [0x007BD0C8]
    Push(c, 0x40000000u);  // 0056C5AB push 0x40000000
    FstpF(c, c.esp + 0x2Cu);  // 0056C5B0 fstp [esp+0x2C]
    CallAt(c, R32(0x922230u), 0x0056C5BA);  // 0056C5B4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C5BA fadd [0x0083EC9C]
    Push(c, 0x3F000000u);  // 0056C5C0 push 0x3F000000
    FstpF(c, c.esp + 0x38u);  // 0056C5C5 fstp [esp+0x38]
    CallAt(c, R32(0x922230u), 0x0056C5CF);  // 0056C5C9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C5CF fadd [0x0083EB24]
    c.ecx = c.esp + 0xA4u;  // 0056C5D5 lea ecx, [esp+0xA4]
    Push(c, c.esi);  // 0056C5DC push esi
    FstpF(c, c.esp + 0x40u);  // 0056C5DD fstp [esp+0x40]
    Push(c, c.ecx);  // 0056C5E1 push ecx
    CallAt(c, R32(0x922BA0u), 0x0056C5E8);  // 0056C5E2 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C5E8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C5EA mov ecx, [eax+0x04]
    W32(c.esp + 0xA0u, c.edx);  // 0056C5ED mov [esp+0xA0], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C5F4 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x38u);  // 0056C5F7 mov eax, [esp+0x38]
    W32(c.esp + 0xA4u, c.ecx);  // 0056C5FB mov [esp+0xA4], ecx
    W32(c.esp + 0xA8u, c.edx);  // 0056C602 mov [esp+0xA8], edx
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 0056C609 movss xmm0, dword ptr [esp+0xA8]
    c.ecx = c.esp + 0xC4u;  // 0056C612 lea ecx, [esp+0xC4]
    W32(c.esp + 0x2Cu, c.eax);  // 0056C619 mov [esp+0x2C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0056C61D addss xmm0, [esp+0x2C]
    Push(c, c.esi);  // 0056C623 push esi
    Push(c, c.ecx);  // 0056C624 push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0056C625 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056C631);  // 0056C62B call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C631 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C633 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 0056C636 mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C63A mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x38u);  // 0056C63D mov eax, [esp+0x38]
    W32(c.esp + 0x70u, c.ecx);  // 0056C641 mov [esp+0x70], ecx
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0056C645 movss xmm0, dword ptr [esp+0x70]
    c.ecx = c.esp + 0xE4u;  // 0056C64B lea ecx, [esp+0xE4]
    W32(c.esp + 0x34u, c.eax);  // 0056C652 mov [esp+0x34], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 0056C656 addss xmm0, [esp+0x34]
    Push(c, c.esi);  // 0056C65C push esi
    Push(c, c.ecx);  // 0056C65D push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 0056C65E mov [esp+0x7C], edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0056C662 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056C66E);  // 0056C668 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C66E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C670 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 0056C673 mov [esp+0x68], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C677 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x44u);  // 0056C67A mov eax, [esp+0x44]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0056C67E movss xmm0, dword ptr [esp+0x68]
    W32(c.esp + 0x3Cu, c.eax);  // 0056C684 mov [esp+0x3C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0056C688 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0056C68E movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0056C697 movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0056C69D movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0056C6A6 movss xmm0, dword ptr [esp+0x58]
    Push(c, 0x3F000000u);  // 0056C6AC push 0x3F000000
    W32(c.esp + 0x70u, c.ecx);  // 0056C6B1 mov [esp+0x70], ecx
    W32(c.esp + 0x74u, c.edx);  // 0056C6B5 mov [esp+0x74], edx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0056C6B9 movss [esp+0x98], xmm0
    Push(c, 0x3F800000u);  // 0056C6C2 push 0x3F800000
    c.edi = R32(c.esp + 0x58u);  // 0056C6C7 mov edi, [esp+0x58]
    Push(c, c.edi);  // 0056C6CB push edi
    c.ecx = c.esp + 0x98u;  // 0056C6CC lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0056C6D3 push ecx
    Push(c, c.esi);  // 0056C6D4 push esi
    CallAt(c, R32(0x9227A8u), 0x0056C6DB);  // 0056C6D5 call [0x009227A8]
    c.esp = c.esp + 0x40u;  // 0056C6DB add esp, 0x40
    Push(c, c.ebx);  // 0056C6DE push ebx
    Push(c, c.ecx);  // 0056C6DF push ecx
    c.eax = c.esp;  // 0056C6E0 mov eax, esp
    W32(c.eax, c.esi);  // 0056C6E2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056C6E9);  // 0056C6E4 call 0x0011E570
    c.edx = R32(c.esp + 0x30u);  // 0056C6E9 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0056C6ED push edx
    CallAt(c, 0x0011E4F0, 0x0056C6F3);  // 0056C6EE call 0x0011E4F0
    c.eax = c.esp + 0xA8u;  // 0056C6F3 lea eax, [esp+0xA8]
    Push(c, c.esi);  // 0056C6FA push esi
    Push(c, c.eax);  // 0056C6FB push eax
    CallAt(c, R32(0x922BA0u), 0x0056C702);  // 0056C6FC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056C702 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C704 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C707 mov eax, [eax+0x08]
    W32(c.esp + 0x8Cu, c.ecx);  // 0056C70A mov [esp+0x8C], ecx
    c.ecx = c.esp + 0xC8u;  // 0056C711 lea ecx, [esp+0xC8]
    Push(c, c.esi);  // 0056C718 push esi
    Push(c, c.ecx);  // 0056C719 push ecx
    W32(c.esp + 0x98u, c.edx);  // 0056C71A mov [esp+0x98], edx
    W32(c.esp + 0x9Cu, c.eax);  // 0056C721 mov [esp+0x9C], eax
    CallAt(c, R32(0x922BA0u), 0x0056C72E);  // 0056C728 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C72E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C730 mov ecx, [eax+0x04]
    W32(c.esp + 0x70u, c.edx);  // 0056C733 mov [esp+0x70], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C737 mov edx, [eax+0x08]
    c.eax = c.esp + 0xE8u;  // 0056C73A lea eax, [esp+0xE8]
    Push(c, c.esi);  // 0056C741 push esi
    Push(c, c.eax);  // 0056C742 push eax
    W32(c.esp + 0x7Cu, c.ecx);  // 0056C743 mov [esp+0x7C], ecx
    W32(c.esp + 0x80u, c.edx);  // 0056C747 mov [esp+0x80], edx
    CallAt(c, R32(0x922BA0u), 0x0056C754);  // 0056C74E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056C754 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C756 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C759 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 0056C75C movss xmm0, dword ptr [esp+0xA4]
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 0056C765 movss xmm1, dword ptr [esp+0x7C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 0056C76B subss xmm0, [esp+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 0056C771 subss xmm1, [esp+0x38]
    Push(c, 0x3F800000u);  // 0056C777 push 0x3F800000
    Push(c, 0x3F000000u);  // 0056C77C push 0x3F000000
    W32(c.esp + 0x98u, c.ecx);  // 0056C781 mov [esp+0x98], ecx
    LoadSS(c, 2, R32(c.esp + 0x98u));  // 0056C788 movss xmm2, dword ptr [esp+0x98]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x44u);  // 0056C791 subss xmm2, [esp+0x44]
    Push(c, c.edi);  // 0056C797 push edi
    c.ecx = c.esp + 0x60u;  // 0056C798 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0056C79C push ecx
    Push(c, c.esi);  // 0056C79D push esi
    W32(c.esp + 0xA8u, c.edx);  // 0056C79E mov [esp+0xA8], edx
    W32(c.esp + 0xACu, c.eax);  // 0056C7A5 mov [esp+0xAC], eax
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0056C7AC movss [esp+0x68], xmm2
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 0056C7B2 movss [esp+0x6C], xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0056C7B8 movss [esp+0x70], xmm0
    CallAt(c, R32(0x9227A8u), 0x0056C7C4);  // 0056C7BE call [0x009227A8]
    c.esp = c.esp + 0x38u;  // 0056C7C4 add esp, 0x38
    Push(c, c.ebp);  // 0056C7C7 push ebp
    Push(c, c.ecx);  // 0056C7C8 push ecx
    c.eax = c.esp;  // 0056C7C9 mov eax, esp
    W32(c.eax, c.esi);  // 0056C7CB mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056C7D2);  // 0056C7CD call 0x0011E570
    Push(c, 0x1EF3B22Eu);  // 0056C7D2 push 0x1EF3B22E
    Push(c, c.esi);  // 0056C7D7 push esi
    CallAt(c, R32(0x9221A4u), 0x0056C7DE);  // 0056C7D8 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0056C7DE add esp, 0x10
    goto loc_0056C570;  // 0056C7E1 jmp 0x0056C570
}

// BroLvl_libeator_EndOn_WaitTill (0056E8F0): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_SetHudMode, the script interface's Player_Call24EBF0, Scr_WaitFrames, the script interface's GScr_SetEntFlag400, ScrCall_ScrEnt_GetModel, the script interface's GScr_SetModel, the script interface's Turret_SetTopArc, the script interface's Turret_SetBottomArc, the script interface's Turret_SetLeftArcNeg, the script interface's Turret_SetRightArc, the script interface's ScrEnt_GetAngles, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's GScr_SetHudMode, the script interface's Ent_ClearFlag400, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_SetModel, the script interface's Turret_SetTopArc, the script interface's Turret_SetBottomArc, the script interface's Turret_SetLeftArcNeg, the script interface's Turret_SetRightArc (notify hashes 0xFFFFFFFF, 0xF0CF45DD, 0xC28D0000, 0x428D0000, 0xB6369017, 0x42A00000, 0xC1200000, 0x42F00000); in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_WaitTill(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0056E8F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0056E8F6 push 0xFFFFFFFF
    Push(c, 0x34C333u);  // 0056E8F8 push 0x34C333
    Push(c, c.eax);  // 0056E8FD push eax
    c.eax = R32(0x921E54u);  // 0056E8FE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 0056E903 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0056E90A sub esp, 0x10
    if (c.eax != 0) {  // 0056E90F jz 0x0056E916
        c.eax = c.eax + 0x4u;  // 0056E911 add eax, 0x04
        goto loc_0056E918;  // 0056E914 jmp 0x0056E918
    }
    c.eax = 0u;  // 0056E916 xor eax, eax
loc_0056E918:
    c.eax = R32(c.eax);  // 0056E918 mov eax, [eax]
    Push(c, 0xF0CF45DDu);  // 0056E91A push 0xF0CF45DD
    Push(c, c.eax);  // 0056E91F push eax
    CallAt(c, R32(0x922188u), 0x0056E926);  // 0056E920 call [0x00922188]
    c.eax = R32(0x921E54u);  // 0056E926 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0056E92B add esp, 0x08
    if (c.eax != 0) {  // 0056E930 jz 0x0056E937
        c.ecx = c.eax + 0x4u;  // 0056E932 lea ecx, [eax+0x04]
        goto loc_0056E939;  // 0056E935 jmp 0x0056E939
    }
    c.ecx = 0u;  // 0056E937 xor ecx, ecx
loc_0056E939:
    c.eax = 0xC8DE08F3u;  // 0056E939 mov eax, 0xC8DE08F3
    Push(c, c.eax);  // 0056E93E push eax
    Push(c, c.ecx);  // 0056E93F push ecx
    c.ecx = R32(c.ecx);  // 0056E940 mov ecx, [ecx]
    c.eax = c.esp;  // 0056E942 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0056E944 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0056E948 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056E94F);  // 0056E94A call 0x0011E570
    Push(c, 0x1u);  // 0056E94F push 0x01
    CallAt(c, R32(0x922360u), 0x0056E957);  // 0056E951 call [0x00922360]
    LoadSS(c, 0, R32(0x83ECDCu));  // 0056E957 movss xmm0, dword ptr [0x0083ECDC]
    c.eax = R32(0x921E68u);  // 0056E95F mov eax, [0x00921E68]
    c.edx = c.esp + 0x10u;  // 0056E964 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0056E968 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0056E969 movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 0056E96F xorps xmm0, xmm0
    Push(c, c.eax);  // 0056E972 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0056E973 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0056E979 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9227FCu), 0x0056E985);  // 0056E97F call [0x009227FC]
    Push(c, 0x0u);  // 0056E985 push 0x00
    CallAt(c, 0x0011E540, 0x0056E98C);  // 0056E987 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 0056E98C mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 0056E992 mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 0056E998 push eax
    CallAt(c, R32(0x922568u), 0x0056E99F);  // 0056E999 call [0x00922568]
    c.ecx = R32(0x921E54u);  // 0056E99F mov ecx, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 0056E9A5 add esp, 0x1C
    c.edx = c.esp;  // 0056E9A8 lea edx, [esp]
    Push(c, c.edx);  // 0056E9AB push edx
    c.ecx = c.ecx + 0xBA0u;  // 0056E9AC add ecx, 0xBA0
    CallAt(c, 0x00119DE0, 0x0056E9B7);  // 0056E9B2 call 0x00119DE0
    c.ecx = R32(0x921E54u);  // 0056E9B7 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xCD4u);  // 0056E9BD mov ecx, [ecx+0xCD4]
    Push(c, 0x0u);  // 0056E9C3 push 0x00
    Push(c, c.eax);  // 0056E9C5 push eax
    Push(c, c.ecx);  // 0056E9C6 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 0056E9C7 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x922548u), 0x0056E9D5);  // 0056E9CF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0056E9D5 add esp, 0x0C
    c.ecx = c.esp;  // 0056E9D8 lea ecx, [esp]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0056E9DB mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056E9E8);  // 0056E9E3 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0056E9E8 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056E9EE mov eax, [edx+0xCD4]
    Push(c, 0x0u);  // 0056E9F4 push 0x00
    Push(c, c.eax);  // 0056E9F6 push eax
    CallAt(c, R32(0x922660u), 0x0056E9FD);  // 0056E9F7 call [0x00922660]
    c.eax = R32(0x921E54u);  // 0056E9FD mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 0056EA02 mov eax, [eax+0xCD4]
    Push(c, 0x0u);  // 0056EA08 push 0x00
    Push(c, c.eax);  // 0056EA0A push eax
    CallAt(c, R32(0x92265Cu), 0x0056EA11);  // 0056EA0B call [0x0092265C]
    c.ecx = R32(0x921E54u);  // 0056EA11 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 0056EA17 mov eax, [ecx+0xCD4]
    Push(c, 0xC28D0000u);  // 0056EA1D push 0xC28D0000
    Push(c, c.eax);  // 0056EA22 push eax
    CallAt(c, R32(0x922664u), 0x0056EA29);  // 0056EA23 call [0x00922664]
    c.edx = R32(0x921E54u);  // 0056EA29 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056EA2F mov eax, [edx+0xCD4]
    Push(c, 0x428D0000u);  // 0056EA35 push 0x428D0000
    Push(c, c.eax);  // 0056EA3A push eax
    CallAt(c, R32(0x922668u), 0x0056EA41);  // 0056EA3B call [0x00922668]
    c.eax = R32(0x921E68u);  // 0056EA41 mov eax, [0x00921E68]
    Push(c, c.eax);  // 0056EA46 push eax
    c.ecx = c.esp + 0x28u;  // 0056EA47 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0056EA4B push ecx
    CallAt(c, R32(0x922BA0u), 0x0056EA52);  // 0056EA4C call [0x00922BA0]
    c.eax = R32(0x921E54u);  // 0056EA52 mov eax, [0x00921E54]
    c.esp = c.esp + 0x28u;  // 0056EA57 add esp, 0x28
    if (c.eax != 0) {  // 0056EA5C jz 0x0056EA63
        c.eax = c.eax + 0x4u;  // 0056EA5E add eax, 0x04
        goto loc_0056EA65;  // 0056EA61 jmp 0x0056EA65
    }
    c.eax = 0u;  // 0056EA63 xor eax, eax
loc_0056EA65:
    c.eax = R32(c.eax);  // 0056EA65 mov eax, [eax]
    Push(c, 0xB6369017u);  // 0056EA67 push 0xB6369017
    Push(c, c.eax);  // 0056EA6C push eax
    CallAt(c, R32(0x9221A4u), 0x0056EA73);  // 0056EA6D call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0056EA73 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0056EA78 add esp, 0x08
    if (c.eax != 0) {  // 0056EA7D jz 0x0056EA84
        c.ecx = c.eax + 0x4u;  // 0056EA7F lea ecx, [eax+0x04]
        goto loc_0056EA86;  // 0056EA82 jmp 0x0056EA86
    }
    c.ecx = 0u;  // 0056EA84 xor ecx, ecx
loc_0056EA86:
    c.edx = R32(c.ecx);  // 0056EA86 mov edx, [ecx]
    c.eax = 0xDADE08F3u;  // 0056EA88 mov eax, 0xDADE08F3
    Push(c, c.eax);  // 0056EA8D push eax
    Push(c, c.ecx);  // 0056EA8E push ecx
    c.eax = c.esp;  // 0056EA8F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0056EA91 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0056EA95 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0056EA9C);  // 0056EA97 call 0x0011E570
    Push(c, 0x2u);  // 0056EA9C push 0x02
    CallAt(c, R32(0x922360u), 0x0056EAA4);  // 0056EA9E call [0x00922360]
    c.eax = R32(0x921E54u);  // 0056EAA4 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCD4u);  // 0056EAA9 mov ecx, [eax+0xCD4]
    Push(c, c.ecx);  // 0056EAAF push ecx
    CallAt(c, R32(0x922564u), 0x0056EAB6);  // 0056EAB0 call [0x00922564]
    c.edx = R32(0x921E54u);  // 0056EAB6 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056EABC mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 0056EAC2 push eax
    CallAt(c, 0x0011DB20, 0x0056EAC8);  // 0056EAC3 call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 0056EAC8 add esp, 0x14
    if (c.eax == 0) {  // 0056EACD jnz 0x0056EAD4
        c.eax = 0x922E94u;  // 0056EACF mov eax, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 0056EAD4 push 0xCE67DD8
    c.ecx = c.eax;  // 0056EAD9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056EAE0);  // 0056EADB call 0x00458DA0
    Push(c, 0x0u);  // 0056EAE0 push 0x00
    Push(c, c.eax);  // 0056EAE2 push eax
    c.eax = R32(0x921E54u);  // 0056EAE3 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCD4u);  // 0056EAE8 mov ecx, [eax+0xCD4]
    Push(c, c.ecx);  // 0056EAEE push ecx
    CallAt(c, R32(0x922548u), 0x0056EAF5);  // 0056EAEF call [0x00922548]
    c.edx = R32(0x921E54u);  // 0056EAF5 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056EAFB mov eax, [edx+0xCD4]
    Push(c, 0x42A00000u);  // 0056EB01 push 0x42A00000
    Push(c, c.eax);  // 0056EB06 push eax
    CallAt(c, R32(0x922660u), 0x0056EB0D);  // 0056EB07 call [0x00922660]
    c.ecx = R32(0x921E54u);  // 0056EB0D mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD4u);  // 0056EB13 mov edx, [ecx+0xCD4]
    Push(c, 0x42A00000u);  // 0056EB19 push 0x42A00000
    Push(c, c.edx);  // 0056EB1E push edx
    CallAt(c, R32(0x92265Cu), 0x0056EB25);  // 0056EB1F call [0x0092265C]
    c.eax = R32(0x921E54u);  // 0056EB25 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCD4u);  // 0056EB2A mov ecx, [eax+0xCD4]
    Push(c, 0xC1200000u);  // 0056EB30 push 0xC1200000
    Push(c, c.ecx);  // 0056EB35 push ecx
    CallAt(c, R32(0x922664u), 0x0056EB3C);  // 0056EB36 call [0x00922664]
    c.edx = R32(0x921E54u);  // 0056EB3C mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056EB42 mov eax, [edx+0xCD4]
    Push(c, 0x42F00000u);  // 0056EB48 push 0x42F00000
    Push(c, c.eax);  // 0056EB4D push eax
    CallAt(c, R32(0x922668u), 0x0056EB54);  // 0056EB4E call [0x00922668]
    c.ecx = R32(c.esp + 0x3Cu);  // 0056EB54 mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 0056EB58 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 0056EB5F add esp, 0x48
    return Ret(c);  // 0056EB62 ret
}

// BroLvl_libeator_Turret_SetRightArc_WaitFrames (0057693A): calls the script interface's Turret_SetRightArc, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Turret_SetRightArc, the script interface's Turret_SetTopArc, the script interface's Turret_SetBottomArc, the script interface's GScr_PlayerSetInt_58c, DynArray_Resize, the script interface's GScr_SetEntFlag400, the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x42B40000, 0x43340000, 0x4BEBC305); in an SEH frame, its script strings released
void BroLvl_libeator_Turret_SetRightArc_WaitFrames(X86Context& c) {
    c.ebx = c.ebx;  // 0057693A lea ebx, [ebx]
loc_00576940:
    c.eax = R32(0x921E54u);  // 00576940 mov eax, [0x00921E54]
    Push(c, c.ecx);  // 00576945 push ecx
    c.ecx = R32(c.eax + 0x8E8u);  // 00576946 mov ecx, [eax+0x8E8]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0057694C cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 00576950 movss [esp], xmm0
    Push(c, c.ecx);  // 00576955 push ecx
    CallAt(c, R32(0x922668u), 0x0057695C);  // 00576956 call [0x00922668]
    Push(c, 0x0u);  // 0057695C push 0x00
    CallAt(c, 0x0011E540, 0x00576963);  // 0057695E call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00576963 add esp, 0x0C
    if (c.edi != 0x14u) goto loc_005769C8;  // 00576969 jnz 0x005769C8
    c.eax = R32(0x921E54u);  // 0057696B mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00576972 jz 0x00576979
        c.eax = c.eax + 0x4u;  // 00576974 add eax, 0x04
        goto loc_0057697B;  // 00576977 jmp 0x0057697B
    }
    c.eax = 0u;  // 00576979 xor eax, eax
loc_0057697B:
    LoadSS(c, 0, R32(0x83EB24u));  // 0057697B movss xmm0, dword ptr [0x0083EB24]
    c.esi = R32(c.eax);  // 00576983 mov esi, [eax]
    Push(c, 0x14u);  // 00576985 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00576987 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00576993);  // 0057698D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00576993 add esp, 0x04
    if (c.eax != 0) {  // 00576998 jz 0x005769B3
        c.edx = R32(c.esp + 0x10u);  // 0057699A mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0057699E mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, c.ebx);  // 005769A4 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005769A7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005769AA mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 005769AD mov byte ptr [eax+0x10], 0x00
        goto loc_005769B5;  // 005769B1 jmp 0x005769B5
    }
    c.eax = 0u;  // 005769B3 xor eax, eax
loc_005769B5:
    Push(c, 0x0u);  // 005769B5 push 0x00
    Push(c, c.eax);  // 005769B7 push eax
    Push(c, c.esi);  // 005769B8 push esi
    Push(c, 0x0u);  // 005769B9 push 0x00
    Push(c, 0x0u);  // 005769BB push 0x00
    Push(c, 0x0u);  // 005769BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005769C5);  // 005769BF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005769C5 add esp, 0x18
loc_005769C8:
    c.edi = c.edi - 1u;  // 005769C8 dec edi
    if (int32_t(c.edi) > 0) goto loc_00576940;  // 005769CB jnle 0x00576940
    c.eax = R32(0x921E54u);  // 005769D1 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 005769D6 mov ecx, [eax+0x8E8]
    Push(c, 0x42B40000u);  // 005769DC push 0x42B40000
    Push(c, c.ecx);  // 005769E1 push ecx
    CallAt(c, R32(0x922668u), 0x005769E8);  // 005769E2 call [0x00922668]
    c.edx = R32(0x921E54u);  // 005769E8 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8E8u);  // 005769EE mov eax, [edx+0x8E8]
    Push(c, 0x43340000u);  // 005769F4 push 0x43340000
    Push(c, c.eax);  // 005769F9 push eax
    CallAt(c, R32(0x922660u), 0x00576A00);  // 005769FA call [0x00922660]
    c.ecx = R32(0x921E54u);  // 00576A00 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8E8u);  // 00576A06 mov edx, [ecx+0x8E8]
    Push(c, 0x43340000u);  // 00576A0C push 0x43340000
    Push(c, c.edx);  // 00576A11 push edx
    CallAt(c, R32(0x92265Cu), 0x00576A18);  // 00576A12 call [0x0092265C]
    c.eax = R32(0x921E68u);  // 00576A18 mov eax, [0x00921E68]
    Push(c, 0x0u);  // 00576A1D push 0x00
    Push(c, c.eax);  // 00576A1F push eax
    CallAt(c, R32(0x922844u), 0x00576A26);  // 00576A20 call [0x00922844]
    c.esp = c.esp + 0x20u;  // 00576A26 add esp, 0x20
    c.esi = 0u;  // 00576A29 xor esi, esi
    goto loc_00576A30;  // 00576A2B jmp 0x00576A30
loc_00576A30:
    if (c.esi != 0x2u) {  // 00576A33 jz 0x00576A3A
        if (c.esi != 0x3u) goto loc_00576A41;  // 00576A38 jnz 0x00576A41
    }
    c.esi = 0x4u;  // 00576A3A mov esi, 0x04
    goto loc_00576A4B;  // 00576A3F jmp 0x00576A4B
loc_00576A41:
    if (c.esi != 0xAu) goto loc_00576A4B;  // 00576A44 jnz 0x00576A4B
    c.esi = 0xBu;  // 00576A46 mov esi, 0x0B
loc_00576A4B:
    c.edi = R32(0x921E54u);  // 00576A4B mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00576A51 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 00576A57 add edi, 0xAE0
    if (c.esi >= c.eax) {  // 00576A5F jb 0x00576A70
        c.edx = c.esi + 0x4u;  // 00576A61 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00576A64 push edx
        c.eax = c.esi + 0x1u;  // 00576A65 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00576A68 push eax
        c.ecx = c.edi;  // 00576A69 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00576A70);  // 00576A6B call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 00576A70 mov ecx, [edi]
    c.edx = R32(c.ecx + c.esi * 4);  // 00576A72 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 00576A75 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 00576A78 push edx
    CallAt(c, R32(0x922568u), 0x00576A7F);  // 00576A79 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 00576A7F add esp, 0x04
    c.esi = c.esi + 1u;  // 00576A82 inc esi
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_00576A30;  // 00576A86 jl 0x00576A30
    c.eax = R32(0x921E54u);  // 00576A88 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00576A8F jz 0x00576A96
        c.eax = c.eax + 0x4u;  // 00576A91 add eax, 0x04
        goto loc_00576A98;  // 00576A94 jmp 0x00576A98
    }
    c.eax = 0u;  // 00576A96 xor eax, eax
loc_00576A98:
    c.eax = R32(c.eax);  // 00576A98 mov eax, [eax]
    Push(c, 0xBDC1533u);  // 00576A9A push 0xBDC1533
    Push(c, c.eax);  // 00576A9F push eax
    CallAt(c, R32(0x9221A4u), 0x00576AA6);  // 00576AA0 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00576AA6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00576AAB add esp, 0x08
    if (c.eax != 0) {  // 00576AB0 jz 0x00576AB7
        c.eax = c.eax + 0x4u;  // 00576AB2 add eax, 0x04
        goto loc_00576AB9;  // 00576AB5 jmp 0x00576AB9
    }
    c.eax = 0u;  // 00576AB7 xor eax, eax
loc_00576AB9:
    c.ecx = R32(c.eax);  // 00576AB9 mov ecx, [eax]
    Push(c, 0x4BEBC305u);  // 00576ABB push 0x4BEBC305
    Push(c, c.ecx);  // 00576AC0 push ecx
    CallAt(c, R32(0x9221A4u), 0x00576AC7);  // 00576AC1 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00576AC7 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00576ACC add esp, 0x08
    if (c.eax != 0) {  // 00576AD1 jz 0x00576AD8
        c.eax = c.eax + 0x4u;  // 00576AD3 add eax, 0x04
        goto loc_00576ADA;  // 00576AD6 jmp 0x00576ADA
    }
    c.eax = 0u;  // 00576AD8 xor eax, eax
loc_00576ADA:
    c.esi = R32(c.eax);  // 00576ADA mov esi, [eax]
    Push(c, 0xCu);  // 00576ADC push 0x0C
    CallAt(c, R32(0x922928u), 0x00576AE4);  // 00576ADE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00576AE4 add esp, 0x04
    if (c.eax != 0) {  // 00576AE9 jz 0x00576AFD
        W32(c.eax, 0x7F5BA0u);  // 00576AEB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567E50u);  // 00576AF1 mov dword ptr [eax+0x04], 0x567E50
        W32(c.eax + 0x8u, c.esi);  // 00576AF8 mov [eax+0x08], esi
        goto loc_00576AFF;  // 00576AFB jmp 0x00576AFF
    }
    c.eax = 0u;  // 00576AFD xor eax, eax
loc_00576AFF:
    Push(c, 0x0u);  // 00576AFF push 0x00
    Push(c, c.eax);  // 00576B01 push eax
    Push(c, c.esi);  // 00576B02 push esi
    Push(c, 0x0u);  // 00576B03 push 0x00
    Push(c, 0x0u);  // 00576B05 push 0x00
    Push(c, 0x0u);  // 00576B07 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00576B0F);  // 00576B09 call [0x0092216C]
    c.ecx = R32(c.esp + 0x5Cu);  // 00576B0F mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 00576B13 add esp, 0x18
    c.edi = Pop(c);  // 00576B16 pop edi
    c.esi = Pop(c);  // 00576B17 pop esi
    c.ebp = Pop(c);  // 00576B18 pop ebp
    W32(c.fs_base, c.ecx);  // 00576B19 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00576B20 pop ebx
    c.esp = c.esp + 0x40u;  // 00576B21 add esp, 0x40
    return Ret(c);  // 00576B24 ret
}

// BroLvl_libeator_EndOn_ScrIface_Jump9E8 (0057D090): calls the script interface's Scr_EndOn (4 times), ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomInt, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomInt, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0x7D1E69ED, 0x485DE552, 0xA00E4A02, 0xAE2893A2, 0x43960000, 0x43160000, 0x3E19999A, 0xE1764D54)
void BroLvl_libeator_EndOn_ScrIface_Jump9E8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921E54u);  // 0057D090 mov eax, [0x00921E54]
    c.esp = c.esp - 0x34u;  // 0057D095 sub esp, 0x34
    Push(c, c.ebx);  // 0057D098 push ebx
    Push(c, c.ebp);  // 0057D099 push ebp
    c.ebx = 0u;  // 0057D09A xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0057D09E push esi
    Push(c, c.edi);  // 0057D09F push edi
    if (ua != ub) {  // 0057D0A0 jz 0x0057D0A7
        c.eax = c.eax + 0x4u;  // 0057D0A2 add eax, 0x04
        goto loc_0057D0A9;  // 0057D0A5 jmp 0x0057D0A9
    }
    c.eax = 0u;  // 0057D0A7 xor eax, eax
loc_0057D0A9:
    c.eax = R32(c.eax);  // 0057D0A9 mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 0057D0AB push 0x7D1E69ED
    Push(c, c.eax);  // 0057D0B0 push eax
    CallAt(c, R32(0x922188u), 0x0057D0B7);  // 0057D0B1 call [0x00922188]
    c.ebp = R32(c.esp + 0x50u);  // 0057D0B7 mov ebp, [esp+0x50]
    Push(c, 0x6730AE8u);  // 0057D0BB push 0x6730AE8
    Push(c, c.ebp);  // 0057D0C0 push ebp
    CallAt(c, R32(0x922188u), 0x0057D0C7);  // 0057D0C1 call [0x00922188]
    Push(c, 0x485DE552u);  // 0057D0C7 push 0x485DE552
    Push(c, c.ebp);  // 0057D0CC push ebp
    CallAt(c, R32(0x922188u), 0x0057D0D3);  // 0057D0CD call [0x00922188]
    c.eax = R32(0x921E54u);  // 0057D0D3 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0057D0D8 add esp, 0x18
    if (c.eax != c.ebx) {  // 0057D0DD jz 0x0057D0E4
        c.eax = c.eax + 0x4u;  // 0057D0DF add eax, 0x04
        goto loc_0057D0E6;  // 0057D0E2 jmp 0x0057D0E6
    }
    c.eax = 0u;  // 0057D0E4 xor eax, eax
loc_0057D0E6:
    c.eax = R32(c.eax);  // 0057D0E6 mov eax, [eax]
    Push(c, 0xA00E4A02u);  // 0057D0E8 push 0xA00E4A02
    Push(c, c.eax);  // 0057D0ED push eax
    CallAt(c, R32(0x922188u), 0x0057D0F4);  // 0057D0EE call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0057D0F4 add esp, 0x08
    W32(c.esp + 0x48u, 0x5u);  // 0057D0F7 mov dword ptr [esp+0x48], 0x05
loc_0057D100:
    c.eax = R32(0x921E54u);  // 0057D100 mov eax, [0x00921E54]
    ua = R32(c.eax + 0xC7Cu); ub = 0x1u;
    Push(c, c.ebp);  // 0057D10C push ebp
    if (int32_t(ua) > int32_t(ub)) {  // 0057D10D jle 0x0057D1AB
        CallAt(c, 0x0011DB20, 0x0057D118);  // 0057D113 call 0x0011DB20
        c.esi = c.eax;  // 0057D118 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057D11A add esp, 0x04
        if (c.esi == c.ebx) {  // 0057D11F jnz 0x0057D126
            c.esi = 0x922E94u;  // 0057D121 mov esi, 0x922E94
        }
        Push(c, 0xAE2893A2u);  // 0057D126 push 0xAE2893A2
        c.ecx = c.esi;  // 0057D12B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057D132);  // 0057D12D call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057D134 jnz 0x0057D14B
            c.ecx = c.esp + 0x10u;  // 0057D136 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 0057D13A push ecx
            Push(c, 0xAE2893A2u);  // 0057D13B push 0xAE2893A2
            c.ecx = c.esi;  // 0057D140 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057D142 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057D14B);  // 0057D146 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0057D14B mov edx, [eax]
        Push(c, c.edx);  // 0057D14D push edx
        c.eax = c.esp + 0x30u;  // 0057D14E lea eax, [esp+0x30]
        Push(c, c.eax);  // 0057D152 push eax
        CallAt(c, R32(0x922B20u), 0x0057D159);  // 0057D153 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0057D159 mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 0057D15B mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0057D15F mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.edx);  // 0057D162 mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 0057D166 mov eax, [eax+0x08]
        Push(c, 0xAu);  // 0057D169 push 0x0A
        W32(c.esp + 0x28u, c.eax);  // 0057D16B mov [esp+0x28], eax
        CallAt(c, R32(0x92222Cu), 0x0057D175);  // 0057D16F call [0x0092222C]
        c.edi = R32(0x921E54u);  // 0057D175 mov edi, [0x00921E54]
        c.edi = c.edi + 0xDB4u;  // 0057D17B add edi, 0xDB4
        c.esi = c.eax;  // 0057D181 mov esi, eax
        c.eax = R32(c.edi + 0x8u);  // 0057D183 mov eax, [edi+0x08]
        c.esp = c.esp + 0xCu;  // 0057D186 add esp, 0x0C
        if (c.esi >= c.eax) {  // 0057D18B jb 0x0057D19C
            c.edx = c.esi + 0x4u;  // 0057D18D lea edx, [esi+0x04]
            Push(c, c.edx);  // 0057D190 push edx
            c.eax = c.esi + 0x1u;  // 0057D191 lea eax, [esi+0x01]
            Push(c, c.eax);  // 0057D194 push eax
            c.ecx = c.edi;  // 0057D195 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0057D19C);  // 0057D197 call 0x00015A90
        }
        c.edx = c.esp + 0x14u;  // 0057D19C lea edx, [esp+0x14]
        Push(c, c.edx);  // 0057D1A0 push edx
        Push(c, 0x43960000u);  // 0057D1A1 push 0x43960000
        goto loc_0057D23E;  // 0057D1A6 jmp 0x0057D23E
    }
    CallAt(c, 0x0011DB20, 0x0057D1B0);  // 0057D1AB call 0x0011DB20
    c.esi = c.eax;  // 0057D1B0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057D1B2 add esp, 0x04
    if (c.esi == c.ebx) {  // 0057D1B7 jnz 0x0057D1BE
        c.esi = 0x922E94u;  // 0057D1B9 mov esi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 0057D1BE push 0xAE2893A2
    c.ecx = c.esi;  // 0057D1C3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057D1CA);  // 0057D1C5 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0057D1CC jnz 0x0057D1E3
        c.ecx = c.esp + 0x10u;  // 0057D1CE lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0057D1D2 push ecx
        Push(c, 0xAE2893A2u);  // 0057D1D3 push 0xAE2893A2
        c.ecx = c.esi;  // 0057D1D8 mov ecx, esi
        W32(c.esp + 0x18u, c.ebx);  // 0057D1DA mov [esp+0x18], ebx
        CallAt(c, 0x00458E10, 0x0057D1E3);  // 0057D1DE call 0x00458E10
    }
    c.edx = R32(c.eax);  // 0057D1E3 mov edx, [eax]
    Push(c, c.edx);  // 0057D1E5 push edx
    c.eax = c.esp + 0x3Cu;  // 0057D1E6 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0057D1EA push eax
    CallAt(c, R32(0x922B20u), 0x0057D1F1);  // 0057D1EB call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057D1F1 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0057D1F3 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057D1F7 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0057D1FA mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0057D1FE mov eax, [eax+0x08]
    Push(c, 0xAu);  // 0057D201 push 0x0A
    W32(c.esp + 0x34u, c.eax);  // 0057D203 mov [esp+0x34], eax
    CallAt(c, R32(0x92222Cu), 0x0057D20D);  // 0057D207 call [0x0092222C]
    c.edi = R32(0x921E54u);  // 0057D20D mov edi, [0x00921E54]
    c.edi = c.edi + 0xDB4u;  // 0057D213 add edi, 0xDB4
    c.esi = c.eax;  // 0057D219 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 0057D21B mov eax, [edi+0x08]
    c.esp = c.esp + 0xCu;  // 0057D21E add esp, 0x0C
    if (c.esi >= c.eax) {  // 0057D223 jb 0x0057D234
        c.edx = c.esi + 0x4u;  // 0057D225 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0057D228 push edx
        c.eax = c.esi + 0x1u;  // 0057D229 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0057D22C push eax
        c.ecx = c.edi;  // 0057D22D mov ecx, edi
        CallAt(c, 0x00015A90, 0x0057D234);  // 0057D22F call 0x00015A90
    }
    c.edx = c.esp + 0x20u;  // 0057D234 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0057D238 push edx
    Push(c, 0x43160000u);  // 0057D239 push 0x43160000
loc_0057D23E:
    c.ecx = R32(c.edi);  // 0057D23E mov ecx, [edi]
    c.eax = c.ecx + c.esi * 4;  // 0057D240 lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 0057D243 mov eax, [eax]
    Push(c, c.eax);  // 0057D245 push eax
    CallAt(c, R32(0x922558u), 0x0057D24C);  // 0057D246 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0057D24C add esp, 0x0C
    Push(c, 0x3E19999Au);  // 0057D24F push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0057D259);  // 0057D254 call 0x0011E4F0
    c.eax = R32(c.esp + 0x4Cu);  // 0057D259 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 0057D25D add esp, 0x04
    c.eax = c.eax - 1u;  // 0057D260 dec eax
    ua = c.eax;
    W32(c.esp + 0x48u, c.eax);  // 0057D261 mov [esp+0x48], eax
    if (ua != 0) goto loc_0057D100;  // 0057D265 jnz 0x0057D100
    Push(c, 0xE1764D54u);  // 0057D26B push 0xE1764D54
    Push(c, c.ebp);  // 0057D270 push ebp
    CallAt(c, R32(0x9221A4u), 0x0057D277);  // 0057D271 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0057D277 add esp, 0x08
    c.edi = Pop(c);  // 0057D27A pop edi
    c.esi = Pop(c);  // 0057D27B pop esi
    c.ebp = Pop(c);  // 0057D27C pop ebp
    c.ebx = Pop(c);  // 0057D27D pop ebx
    c.esp = c.esp + 0x34u;  // 0057D27E add esp, 0x34
    return Ret(c);  // 0057D281 ret
}

// BroLvl_libeator_DynArray_ReserveString_PROLOGUE_SetObjectiveString_active (0057D290): calls DynArray_ReserveString_PROLOGUE ("active"), the script interface's Scr_SetObjectiveString, the script interface's GScr_ObjectiveCurrent, the script interface's Objective_ToggleRing, the script interface's ScrIface_Alloc (3 times), the script interface's Scr_CreateThread, the script interface's HudApi_ResetObjectiveFade, Scr_HashScriptString ("update_objective_"), Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"); sets to 1 the byte +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_libeator_DynArray_ReserveString_PROLOGUE_SetObjectiveString_active(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0057D290 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0057D296 push 0xFFFFFFFF
    Push(c, 0x34CA10u);  // 0057D298 push 0x34CA10
    Push(c, c.eax);  // 0057D29D push eax
    c.eax = R32(0x921E54u);  // 0057D29E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 0057D2A3 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0xBD8u);  // 0057D2AA mov eax, [eax+0xBD8]
    c.esp = c.esp - 0x14u;  // 0057D2B0 sub esp, 0x14
    c.ecx = 0u;  // 0057D2B3 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xEu)) ? 1u : 0u);  // 0057D2B8 setl cl
    Push(c, c.ebx);  // 0057D2BB push ebx
    Push(c, c.esi);  // 0057D2BC push esi
    Push(c, c.edi);  // 0057D2BD push edi
    c.eax = c.ecx;  // 0057D2BE mov eax, ecx
    if (c.eax == 0) goto loc_0057D4D0;  // 0057D2C2 jz 0x0057D4D0
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0057D2C8 or ebx, 0xFFFFFFFF
    goto loc_0057D2D0;  // 0057D2CB jmp 0x0057D2D0
loc_0057D2D0:
    Push(c, 0x83AECCu);  // 0057D2D0 push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 0057D2D5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0057D2DE);  // 0057D2D9 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 0057D2DE mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xBD8u);  // 0057D2E3 mov esi, [eax+0xBD8]
    c.ecx = R32(c.eax + 0x880u);  // 0057D2E9 mov ecx, [eax+0x880]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x878u;  // 0057D2F1 lea edi, [eax+0x878]
    W32(c.esp + 0x28u, 0x0u);  // 0057D2F7 mov dword ptr [esp+0x28], 0x00
    if (ua >= ub) {  // 0057D2FF jb 0x0057D315
        c.eax = c.esi + 0x4u;  // 0057D301 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0057D304 push eax
        c.ecx = c.esi + 0x1u;  // 0057D305 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0057D308 push ecx
        c.ecx = c.edi;  // 0057D309 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0057D310);  // 0057D30B call 0x0045C2E0
        c.eax = R32(0x921E54u);  // 0057D310 mov eax, [0x00921E54]
    }
    c.edx = R32(c.edi);  // 0057D315 mov edx, [edi]
    c.eax = R32(c.eax + 0xBD8u);  // 0057D317 mov eax, [eax+0xBD8]
    c.ecx = c.edx + c.esi * 4;  // 0057D31D lea ecx, [edx+esi*4]
    Push(c, c.ecx);  // 0057D320 push ecx
    c.ecx = c.esp + 0x10u;  // 0057D321 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0057D325 push ecx
    Push(c, c.eax);  // 0057D326 push eax
    CallAt(c, R32(0x9222A4u), 0x0057D32D);  // 0057D327 call [0x009222A4]
    c.esp = c.esp + 0xCu;  // 0057D32D add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0057D330 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 0057D334 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x0057D33D);  // 0057D338 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0057D33D mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBD8u);  // 0057D343 mov eax, [edx+0xBD8]
    Push(c, c.eax);  // 0057D349 push eax
    CallAt(c, R32(0x9222D0u), 0x0057D350);  // 0057D34A call [0x009222D0]
    c.eax = R32(0x921E54u);  // 0057D350 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xBD8u);  // 0057D355 mov eax, [eax+0xBD8]
    Push(c, c.eax);  // 0057D35B push eax
    CallAt(c, R32(0x9222D4u), 0x0057D362);  // 0057D35C call [0x009222D4]
    c.ecx = R32(0x921E54u);  // 0057D362 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xBD8u);  // 0057D368 mov eax, [ecx+0xBD8]
    c.esp = c.esp + 0x8u;  // 0057D36E add esp, 0x08
    c.eax = c.eax - 1u;  // 0057D371 dec eax
    if (c.eax > 0xCu) goto loc_0057D40B;  // 0057D375 jnbe 0x0057D40B
    switch (R32(c.eax * 4 + 0x57D4E4u)) {  // 0057D37B jmp [eax*4+0x57D4E4]
    case 0x57D382u: goto loc_0057D382;
    case 0x57D405u: goto loc_0057D405;
    case 0x57D3A6u: goto loc_0057D3A6;
    case 0x57D40Bu: goto loc_0057D40B;
    case 0x57D3CAu: goto loc_0057D3CA;
    default: return Jump(c, R32(c.eax * 4 + 0x57D4E4u));
    }
loc_0057D382:
    c.esi = R32(c.ecx + 0x4u);  // 0057D382 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0057D385 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057D38D);  // 0057D387 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057D38D add esp, 0x04
    if (c.eax == 0) goto loc_0057D3EE;  // 0057D392 jz 0x0057D3EE
    W32(c.eax, 0x7F5BA0u);  // 0057D394 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5673A0u);  // 0057D39A mov dword ptr [eax+0x04], 0x5673A0
    W32(c.eax + 0x8u, c.esi);  // 0057D3A1 mov [eax+0x08], esi
    goto loc_0057D3F0;  // 0057D3A4 jmp 0x0057D3F0
loc_0057D3A6:
    c.esi = R32(c.ecx + 0x4u);  // 0057D3A6 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0057D3A9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057D3B1);  // 0057D3AB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057D3B1 add esp, 0x04
    if (c.eax == 0) goto loc_0057D3EE;  // 0057D3B6 jz 0x0057D3EE
    W32(c.eax, 0x7F5BA0u);  // 0057D3B8 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x567390u);  // 0057D3BE mov dword ptr [eax+0x04], 0x567390
    W32(c.eax + 0x8u, c.esi);  // 0057D3C5 mov [eax+0x08], esi
    goto loc_0057D3F0;  // 0057D3C8 jmp 0x0057D3F0
loc_0057D3CA:
    c.esi = R32(c.ecx + 0x4u);  // 0057D3CA mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0057D3CD push 0x0C
    CallAt(c, R32(0x922928u), 0x0057D3D5);  // 0057D3CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057D3D5 add esp, 0x04
    if (c.eax == 0) goto loc_0057D3EE;  // 0057D3DA jz 0x0057D3EE
    W32(c.eax, 0x7F5BA0u);  // 0057D3DC mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5673B0u);  // 0057D3E2 mov dword ptr [eax+0x04], 0x5673B0
    W32(c.eax + 0x8u, c.esi);  // 0057D3E9 mov [eax+0x08], esi
    goto loc_0057D3F0;  // 0057D3EC jmp 0x0057D3F0
loc_0057D3EE:
    c.eax = 0u;  // 0057D3EE xor eax, eax
loc_0057D3F0:
    Push(c, 0x0u);  // 0057D3F0 push 0x00
    Push(c, c.eax);  // 0057D3F2 push eax
    Push(c, c.esi);  // 0057D3F3 push esi
    Push(c, 0x0u);  // 0057D3F4 push 0x00
    Push(c, 0x0u);  // 0057D3F6 push 0x00
    Push(c, 0x0u);  // 0057D3F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057D400);  // 0057D3FA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0057D400 add esp, 0x18
    goto loc_0057D40B;  // 0057D403 jmp 0x0057D40B
loc_0057D405:
    CallAt(c, R32(0x92239Cu), 0x0057D40B);  // 0057D405 call [0x0092239C]
loc_0057D40B:
    c.ecx = R32(0x921E54u);  // 0057D40B mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xBD8u);  // 0057D411 mov edx, [ecx+0xBD8]
    Push(c, c.edx);  // 0057D417 push edx
    c.eax = c.esp + 0x18u;  // 0057D418 lea eax, [esp+0x18]
    Push(c, 0x805518u);  // 0057D41C push 0x805518
    Push(c, c.eax);  // 0057D421 push eax
    CallAt(c, 0x0011A7D0, 0x0057D427);  // 0057D422 call 0x0011A7D0
    c.ecx = c.esp + 0x20u;  // 0057D427 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0057D42B push ecx
    c.edx = c.esp + 0x28u;  // 0057D42C lea edx, [esp+0x28]
    Push(c, c.edx);  // 0057D430 push edx
    W32(c.esp + 0x3Cu, 0x1u);  // 0057D431 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D8B0, 0x0057D43E);  // 0057D439 call 0x0011D8B0
    c.eax = R32(0x921E54u);  // 0057D43E mov eax, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 0057D443 add esp, 0x14
    if (c.eax != 0) {  // 0057D448 jz 0x0057D44F
        c.ecx = c.eax + 0x4u;  // 0057D44A lea ecx, [eax+0x04]
        goto loc_0057D451;  // 0057D44D jmp 0x0057D451
    }
    c.ecx = 0u;  // 0057D44F xor ecx, ecx
loc_0057D451:
    c.eax = R32(c.esp + 0x18u);  // 0057D451 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0057D455 push eax
    Push(c, c.ecx);  // 0057D456 push ecx
    c.ecx = R32(c.ecx);  // 0057D457 mov ecx, [ecx]
    c.eax = c.esp;  // 0057D459 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0057D45B mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0057D45F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0057D466);  // 0057D461 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057D466 add esp, 0x08
    Push(c, 0x83AE34u);  // 0057D469 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 0057D46E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0057D477);  // 0057D472 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 0057D477 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBD8u);  // 0057D47D mov eax, [edx+0xBD8]
    c.ecx = c.esp + 0x10u;  // 0057D483 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0057D487 push ecx
    Push(c, c.eax);  // 0057D488 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0057D489 mov byte ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9222BCu), 0x0057D494);  // 0057D48E call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0057D494 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0057D497 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0057D49B mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x0057D4A5);  // 0057D4A0 call 0x0011D640
    c.eax = R32(0x921E54u);  // 0057D4A5 mov eax, [0x00921E54]
    W32(c.eax + 0xBD8u, R32(c.eax + 0xBD8u) + 1u);  // 0057D4AA inc [eax+0xBD8]
    c.ecx = c.esp + 0x14u;  // 0057D4B0 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 0057D4B4 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x0057D4BD);  // 0057D4B8 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0057D4BD mov edx, [0x00921E54]
    if (int32_t(R32(c.edx + 0xBD8u)) < int32_t(0xEu)) goto loc_0057D2D0;  // 0057D4CA jl 0x0057D2D0
loc_0057D4D0:
    c.ecx = R32(c.esp + 0x20u);  // 0057D4D0 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0057D4D4 pop edi
    c.esi = Pop(c);  // 0057D4D5 pop esi
    W32(c.fs_base, c.ecx);  // 0057D4D6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057D4DD pop ebx
    c.esp = c.esp + 0x20u;  // 0057D4DE add esp, 0x20
    return Ret(c);  // 0057D4E1 ret
}

// BroLvl_libeator_SetEntFlag400_Ent_ClearFlag400_582357 (00582357): calls the script interface's GScr_SetEntFlag400, the script interface's Ent_ClearFlag400, a tail jump to 0x582291, DynArray_Resize, the script interface's GScr_SetEntFlag400, DynArray_Resize, the script interface's GScr_SetEntFlag400, DynArray_Resize, the script interface's GScr_SetEntFlag400, a tail jump to 0x582318, BroLvl_liberator_Call922568, the script interface's Scr_GetTurretTarget, Scr_WaitFrames, the script interface's Scr_GetTurretTarget, DynArray_Resize, the script interface's Ent_ClearFlag400, DynArray_Resize, the script interface's Ent_ClearFlag400, DynArray_Resize, the script interface's Ent_ClearFlag400 (2 times), the script interface's GScr_SetEntFlag400, BroLvl_liberator_Call922568_LIBEATOR, the script interface's Scr_GetTurretTarget, Scr_WaitFrames, the script interface's Scr_GetTurretTarget, a tail jump to 0x582230
void BroLvl_libeator_SetEntFlag400_Ent_ClearFlag400_582357(X86Context& c) {
    goto loc_00582357;
loc_00582230:
    c.eax = R32(0x921E54u);  // 00582230 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xAA4u);  // 00582235 mov ecx, [eax+0xAA4]
    Push(c, c.ecx);  // 0058223B push ecx
    CallAt(c, R32(0x922568u), 0x00582242);  // 0058223C call [0x00922568]
    c.edx = R32(0x921E54u);  // 00582242 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 00582248 mov eax, [edx+0xBA4]
    Push(c, c.eax);  // 0058224E push eax
    CallAt(c, R32(0x922564u), 0x00582255);  // 0058224F call [0x00922564]
    c.esp = c.esp + 0x8u;  // 00582255 add esp, 0x08
    c.esi = 0u;  // 00582258 xor esi, esi
    c.ebx = c.ebx;  // 0058225A lea ebx, [ebx]
loc_00582260:
    c.edi = R32(0x921E54u);  // 00582260 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00582266 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 0058226C add edi, 0xAE0
    if (c.esi < c.eax) {  // 00582274 jnb 0x0058227D
        c.ecx = R32(c.edi);  // 00582276 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00582278 lea eax, [ecx+esi*4]
        goto loc_00582291;  // 0058227B jmp 0x00582291
    }
    c.eax = c.esi + 0x1u;  // 0058227D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00582280 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00582283 push edx
    Push(c, c.eax);  // 00582284 push eax
    c.ecx = c.edi;  // 00582285 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0058228C);  // 00582287 call 0x00015A90
    c.eax = R32(c.edi);  // 0058228C mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0058228E lea eax, [eax+esi*4]
loc_00582291:
    c.ecx = R32(c.eax);  // 00582291 mov ecx, [eax]
    Push(c, c.ecx);  // 00582293 push ecx
    CallAt(c, R32(0x922568u), 0x0058229A);  // 00582294 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0058229A add esp, 0x04
    c.esi = c.esi + 1u;  // 0058229D inc esi
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_00582260;  // 005822A1 jl 0x00582260
    c.esi = R32(0x921E54u);  // 005822A3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005822A9 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005822AF add esi, 0xAE0
    if (c.eax <= 0xBu) {  // 005822B8 jnbe 0x005822C4
        Push(c, 0xFu);  // 005822BA push 0x0F
        Push(c, c.ebp);  // 005822BC push ebp
        c.ecx = c.esi;  // 005822BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005822C4);  // 005822BF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005822C4 mov eax, [esi]
    c.edx = R32(c.eax + 0x2Cu);  // 005822C6 mov edx, [eax+0x2C]
    c.eax = c.eax + 0x2Cu;  // 005822C9 add eax, 0x2C
    Push(c, c.edx);  // 005822CC push edx
    CallAt(c, R32(0x922568u), 0x005822D3);  // 005822CD call [0x00922568]
    c.esi = R32(0x921E54u);  // 005822D3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005822D9 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005822DF add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 005822E5 add esp, 0x04
    if (c.eax <= c.ebp) {  // 005822EA jnbe 0x005822F7
        Push(c, 0x10u);  // 005822EC push 0x10
        Push(c, 0xDu);  // 005822EE push 0x0D
        c.ecx = c.esi;  // 005822F0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005822F7);  // 005822F2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005822F7 mov eax, [esi]
    c.eax = c.eax + 0x30u;  // 005822F9 add eax, 0x30
    c.eax = R32(c.eax);  // 005822FC mov eax, [eax]
    Push(c, c.eax);  // 005822FE push eax
    CallAt(c, R32(0x922568u), 0x00582305);  // 005822FF call [0x00922568]
    c.eax = R32(0x921E54u);  // 00582305 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0058230A add esp, 0x04
    if (c.eax != 0) {  // 0058230F jz 0x00582316
        c.ecx = c.eax + 0x4u;  // 00582311 lea ecx, [eax+0x04]
        goto loc_00582318;  // 00582314 jmp 0x00582318
    }
    c.ecx = 0u;  // 00582316 xor ecx, ecx
loc_00582318:
    Push(c, c.ecx);  // 00582318 push ecx
    c.ecx = R32(c.ecx);  // 00582319 mov ecx, [ecx]
    c.eax = c.esp;  // 0058231B mov eax, esp
    W32(c.eax, c.ecx);  // 0058231D mov [eax], ecx
    CallAt(c, 0x0057F150, 0x00582324);  // 0058231F call 0x0057F150
    Push(c, c.ebx);  // 00582324 push ebx
    CallAt(c, R32(0x922588u), 0x0058232B);  // 00582325 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058232B mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582331 add esp, 0x08
    if (c.eax != c.ecx) goto loc_00582353;  // 00582336 jnz 0x00582353
loc_00582338:
    Push(c, 0x0u);  // 00582338 push 0x00
    CallAt(c, 0x0011E540, 0x0058233F);  // 0058233A call 0x0011E540
    Push(c, c.ebx);  // 0058233F push ebx
    CallAt(c, R32(0x922588u), 0x00582346);  // 00582340 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00582346 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0058234C add esp, 0x08
    if (c.eax == c.ecx) goto loc_00582338;  // 00582351 jz 0x00582338
loc_00582353:
    c.esi = 0u;  // 00582353 xor esi, esi
    goto loc_00582360;  // 00582355 jmp 0x00582360
loc_00582357:
    c.esp = c.esp;  // 00582357 lea esp, [esp]
    c.edi = c.edi;  // 0058235E mov edi, edi
loc_00582360:
    c.edi = R32(0x921E54u);  // 00582360 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00582366 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 0058236C add edi, 0xAE0
    if (c.esi >= c.eax) {  // 00582374 jb 0x00582385
        c.eax = c.esi + 0x1u;  // 00582376 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00582379 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0058237C push ecx
        Push(c, c.eax);  // 0058237D push eax
        c.ecx = c.edi;  // 0058237E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00582385);  // 00582380 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00582385 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00582387 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0058238A mov eax, [eax]
    Push(c, c.eax);  // 0058238C push eax
    CallAt(c, R32(0x922564u), 0x00582393);  // 0058238D call [0x00922564]
    c.esp = c.esp + 0x4u;  // 00582393 add esp, 0x04
    c.esi = c.esi + 1u;  // 00582396 inc esi
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_00582360;  // 0058239A jl 0x00582360
    c.esi = R32(0x921E54u);  // 0058239C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005823A2 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005823A8 add esi, 0xAE0
    if (c.eax <= 0xBu) {  // 005823B1 jnbe 0x005823BD
        Push(c, 0xFu);  // 005823B3 push 0x0F
        Push(c, c.ebp);  // 005823B5 push ebp
        c.ecx = c.esi;  // 005823B6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005823BD);  // 005823B8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005823BD mov eax, [esi]
    c.ecx = R32(c.eax + 0x2Cu);  // 005823BF mov ecx, [eax+0x2C]
    c.eax = c.eax + 0x2Cu;  // 005823C2 add eax, 0x2C
    Push(c, c.ecx);  // 005823C5 push ecx
    CallAt(c, R32(0x922564u), 0x005823CC);  // 005823C6 call [0x00922564]
    c.esi = R32(0x921E54u);  // 005823CC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005823D2 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005823D8 add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 005823DE add esp, 0x04
    if (c.eax <= c.ebp) {  // 005823E3 jnbe 0x005823F0
        Push(c, 0x10u);  // 005823E5 push 0x10
        Push(c, 0xDu);  // 005823E7 push 0x0D
        c.ecx = c.esi;  // 005823E9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005823F0);  // 005823EB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005823F0 mov eax, [esi]
    c.edx = R32(c.eax + 0x30u);  // 005823F2 mov edx, [eax+0x30]
    c.eax = c.eax + 0x30u;  // 005823F5 add eax, 0x30
    Push(c, c.edx);  // 005823F8 push edx
    CallAt(c, R32(0x922564u), 0x005823FF);  // 005823F9 call [0x00922564]
    c.eax = R32(0x921E54u);  // 005823FF mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xAA4u);  // 00582404 mov ecx, [eax+0xAA4]
    Push(c, c.ecx);  // 0058240A push ecx
    CallAt(c, R32(0x922564u), 0x00582411);  // 0058240B call [0x00922564]
    c.edx = R32(0x921E54u);  // 00582411 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 00582417 mov eax, [edx+0xBA4]
    Push(c, c.eax);  // 0058241D push eax
    CallAt(c, R32(0x922568u), 0x00582424);  // 0058241E call [0x00922568]
    c.eax = R32(0x921E54u);  // 00582424 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 00582429 add esp, 0x0C
    if (c.eax != 0) {  // 0058242E jz 0x00582435
        c.ecx = c.eax + 0x4u;  // 00582430 lea ecx, [eax+0x04]
        goto loc_00582437;  // 00582433 jmp 0x00582437
    }
    c.ecx = 0u;  // 00582435 xor ecx, ecx
loc_00582437:
    Push(c, c.ecx);  // 00582437 push ecx
    c.ecx = R32(c.ecx);  // 00582438 mov ecx, [ecx]
    c.eax = c.esp;  // 0058243A mov eax, esp
    W32(c.eax, c.ecx);  // 0058243C mov [eax], ecx
    CallAt(c, 0x0057F290, 0x00582443);  // 0058243E call 0x0057F290
    Push(c, c.ebx);  // 00582443 push ebx
    CallAt(c, R32(0x922588u), 0x0058244A);  // 00582444 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058244A mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582450 add esp, 0x08
    if (c.eax == c.ecx) goto loc_00582230;  // 00582455 jz 0x00582230
    goto loc_00582460;  // 0058245B jmp 0x00582460
loc_00582460:
    Push(c, 0x0u);  // 00582460 push 0x00
    CallAt(c, 0x0011E540, 0x00582467);  // 00582462 call 0x0011E540
    Push(c, c.ebx);  // 00582467 push ebx
    CallAt(c, R32(0x922588u), 0x0058246E);  // 00582468 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058246E mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582474 add esp, 0x08
    if (c.eax != c.ecx) goto loc_00582460;  // 00582479 jnz 0x00582460
    goto loc_00582230;  // 0058247B jmp 0x00582230
}

// BroLvl_libeator_SetEntFlag400_Ent_ClearFlag400 (0058245D): calls the script interface's GScr_SetEntFlag400, the script interface's Ent_ClearFlag400, a tail jump to 0x582291, DynArray_Resize, the script interface's GScr_SetEntFlag400, DynArray_Resize, the script interface's GScr_SetEntFlag400, DynArray_Resize, the script interface's GScr_SetEntFlag400, a tail jump to 0x582318, BroLvl_liberator_Call922568, the script interface's Scr_GetTurretTarget, Scr_WaitFrames, the script interface's Scr_GetTurretTarget, a tail jump to 0x582360, DynArray_Resize, the script interface's Ent_ClearFlag400, DynArray_Resize, the script interface's Ent_ClearFlag400, DynArray_Resize, the script interface's Ent_ClearFlag400 (2 times), the script interface's GScr_SetEntFlag400, a tail jump to 0x582437, BroLvl_liberator_Call922568_LIBEATOR, the script interface's Scr_GetTurretTarget, Scr_WaitFrames, the script interface's Scr_GetTurretTarget, a tail jump to 0x582230
void BroLvl_libeator_SetEntFlag400_Ent_ClearFlag400(X86Context& c) {
    goto loc_0058245D;
loc_00582230:
    c.eax = R32(0x921E54u);  // 00582230 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xAA4u);  // 00582235 mov ecx, [eax+0xAA4]
    Push(c, c.ecx);  // 0058223B push ecx
    CallAt(c, R32(0x922568u), 0x00582242);  // 0058223C call [0x00922568]
    c.edx = R32(0x921E54u);  // 00582242 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 00582248 mov eax, [edx+0xBA4]
    Push(c, c.eax);  // 0058224E push eax
    CallAt(c, R32(0x922564u), 0x00582255);  // 0058224F call [0x00922564]
    c.esp = c.esp + 0x8u;  // 00582255 add esp, 0x08
    c.esi = 0u;  // 00582258 xor esi, esi
    c.ebx = c.ebx;  // 0058225A lea ebx, [ebx]
loc_00582260:
    c.edi = R32(0x921E54u);  // 00582260 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00582266 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 0058226C add edi, 0xAE0
    if (c.esi < c.eax) {  // 00582274 jnb 0x0058227D
        c.ecx = R32(c.edi);  // 00582276 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00582278 lea eax, [ecx+esi*4]
        goto loc_00582291;  // 0058227B jmp 0x00582291
    }
    c.eax = c.esi + 0x1u;  // 0058227D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00582280 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00582283 push edx
    Push(c, c.eax);  // 00582284 push eax
    c.ecx = c.edi;  // 00582285 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0058228C);  // 00582287 call 0x00015A90
    c.eax = R32(c.edi);  // 0058228C mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0058228E lea eax, [eax+esi*4]
loc_00582291:
    c.ecx = R32(c.eax);  // 00582291 mov ecx, [eax]
    Push(c, c.ecx);  // 00582293 push ecx
    CallAt(c, R32(0x922568u), 0x0058229A);  // 00582294 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0058229A add esp, 0x04
    c.esi = c.esi + 1u;  // 0058229D inc esi
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_00582260;  // 005822A1 jl 0x00582260
    c.esi = R32(0x921E54u);  // 005822A3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005822A9 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005822AF add esi, 0xAE0
    if (c.eax <= 0xBu) {  // 005822B8 jnbe 0x005822C4
        Push(c, 0xFu);  // 005822BA push 0x0F
        Push(c, c.ebp);  // 005822BC push ebp
        c.ecx = c.esi;  // 005822BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005822C4);  // 005822BF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005822C4 mov eax, [esi]
    c.edx = R32(c.eax + 0x2Cu);  // 005822C6 mov edx, [eax+0x2C]
    c.eax = c.eax + 0x2Cu;  // 005822C9 add eax, 0x2C
    Push(c, c.edx);  // 005822CC push edx
    CallAt(c, R32(0x922568u), 0x005822D3);  // 005822CD call [0x00922568]
    c.esi = R32(0x921E54u);  // 005822D3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005822D9 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005822DF add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 005822E5 add esp, 0x04
    if (c.eax <= c.ebp) {  // 005822EA jnbe 0x005822F7
        Push(c, 0x10u);  // 005822EC push 0x10
        Push(c, 0xDu);  // 005822EE push 0x0D
        c.ecx = c.esi;  // 005822F0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005822F7);  // 005822F2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005822F7 mov eax, [esi]
    c.eax = c.eax + 0x30u;  // 005822F9 add eax, 0x30
    c.eax = R32(c.eax);  // 005822FC mov eax, [eax]
    Push(c, c.eax);  // 005822FE push eax
    CallAt(c, R32(0x922568u), 0x00582305);  // 005822FF call [0x00922568]
    c.eax = R32(0x921E54u);  // 00582305 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0058230A add esp, 0x04
    if (c.eax != 0) {  // 0058230F jz 0x00582316
        c.ecx = c.eax + 0x4u;  // 00582311 lea ecx, [eax+0x04]
        goto loc_00582318;  // 00582314 jmp 0x00582318
    }
    c.ecx = 0u;  // 00582316 xor ecx, ecx
loc_00582318:
    Push(c, c.ecx);  // 00582318 push ecx
    c.ecx = R32(c.ecx);  // 00582319 mov ecx, [ecx]
    c.eax = c.esp;  // 0058231B mov eax, esp
    W32(c.eax, c.ecx);  // 0058231D mov [eax], ecx
    CallAt(c, 0x0057F150, 0x00582324);  // 0058231F call 0x0057F150
    Push(c, c.ebx);  // 00582324 push ebx
    CallAt(c, R32(0x922588u), 0x0058232B);  // 00582325 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058232B mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582331 add esp, 0x08
    if (c.eax != c.ecx) goto loc_00582353;  // 00582336 jnz 0x00582353
loc_00582338:
    Push(c, 0x0u);  // 00582338 push 0x00
    CallAt(c, 0x0011E540, 0x0058233F);  // 0058233A call 0x0011E540
    Push(c, c.ebx);  // 0058233F push ebx
    CallAt(c, R32(0x922588u), 0x00582346);  // 00582340 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00582346 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0058234C add esp, 0x08
    if (c.eax == c.ecx) goto loc_00582338;  // 00582351 jz 0x00582338
loc_00582353:
    c.esi = 0u;  // 00582353 xor esi, esi
    goto loc_00582360;  // 00582355 jmp 0x00582360
loc_00582360:
    c.edi = R32(0x921E54u);  // 00582360 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00582366 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 0058236C add edi, 0xAE0
    if (c.esi >= c.eax) {  // 00582374 jb 0x00582385
        c.eax = c.esi + 0x1u;  // 00582376 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00582379 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0058237C push ecx
        Push(c, c.eax);  // 0058237D push eax
        c.ecx = c.edi;  // 0058237E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00582385);  // 00582380 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00582385 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00582387 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0058238A mov eax, [eax]
    Push(c, c.eax);  // 0058238C push eax
    CallAt(c, R32(0x922564u), 0x00582393);  // 0058238D call [0x00922564]
    c.esp = c.esp + 0x4u;  // 00582393 add esp, 0x04
    c.esi = c.esi + 1u;  // 00582396 inc esi
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_00582360;  // 0058239A jl 0x00582360
    c.esi = R32(0x921E54u);  // 0058239C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005823A2 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005823A8 add esi, 0xAE0
    if (c.eax <= 0xBu) {  // 005823B1 jnbe 0x005823BD
        Push(c, 0xFu);  // 005823B3 push 0x0F
        Push(c, c.ebp);  // 005823B5 push ebp
        c.ecx = c.esi;  // 005823B6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005823BD);  // 005823B8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005823BD mov eax, [esi]
    c.ecx = R32(c.eax + 0x2Cu);  // 005823BF mov ecx, [eax+0x2C]
    c.eax = c.eax + 0x2Cu;  // 005823C2 add eax, 0x2C
    Push(c, c.ecx);  // 005823C5 push ecx
    CallAt(c, R32(0x922564u), 0x005823CC);  // 005823C6 call [0x00922564]
    c.esi = R32(0x921E54u);  // 005823CC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005823D2 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005823D8 add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 005823DE add esp, 0x04
    if (c.eax <= c.ebp) {  // 005823E3 jnbe 0x005823F0
        Push(c, 0x10u);  // 005823E5 push 0x10
        Push(c, 0xDu);  // 005823E7 push 0x0D
        c.ecx = c.esi;  // 005823E9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005823F0);  // 005823EB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005823F0 mov eax, [esi]
    c.edx = R32(c.eax + 0x30u);  // 005823F2 mov edx, [eax+0x30]
    c.eax = c.eax + 0x30u;  // 005823F5 add eax, 0x30
    Push(c, c.edx);  // 005823F8 push edx
    CallAt(c, R32(0x922564u), 0x005823FF);  // 005823F9 call [0x00922564]
    c.eax = R32(0x921E54u);  // 005823FF mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xAA4u);  // 00582404 mov ecx, [eax+0xAA4]
    Push(c, c.ecx);  // 0058240A push ecx
    CallAt(c, R32(0x922564u), 0x00582411);  // 0058240B call [0x00922564]
    c.edx = R32(0x921E54u);  // 00582411 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 00582417 mov eax, [edx+0xBA4]
    Push(c, c.eax);  // 0058241D push eax
    CallAt(c, R32(0x922568u), 0x00582424);  // 0058241E call [0x00922568]
    c.eax = R32(0x921E54u);  // 00582424 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 00582429 add esp, 0x0C
    if (c.eax != 0) {  // 0058242E jz 0x00582435
        c.ecx = c.eax + 0x4u;  // 00582430 lea ecx, [eax+0x04]
        goto loc_00582437;  // 00582433 jmp 0x00582437
    }
    c.ecx = 0u;  // 00582435 xor ecx, ecx
loc_00582437:
    Push(c, c.ecx);  // 00582437 push ecx
    c.ecx = R32(c.ecx);  // 00582438 mov ecx, [ecx]
    c.eax = c.esp;  // 0058243A mov eax, esp
    W32(c.eax, c.ecx);  // 0058243C mov [eax], ecx
    CallAt(c, 0x0057F290, 0x00582443);  // 0058243E call 0x0057F290
    Push(c, c.ebx);  // 00582443 push ebx
    CallAt(c, R32(0x922588u), 0x0058244A);  // 00582444 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058244A mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582450 add esp, 0x08
    if (c.eax == c.ecx) goto loc_00582230;  // 00582455 jz 0x00582230
    goto loc_00582460;  // 0058245B jmp 0x00582460
loc_0058245D:
    c.ecx = c.ecx;  // 0058245D lea ecx, [ecx]
loc_00582460:
    Push(c, 0x0u);  // 00582460 push 0x00
    CallAt(c, 0x0011E540, 0x00582467);  // 00582462 call 0x0011E540
    Push(c, c.ebx);  // 00582467 push ebx
    CallAt(c, R32(0x922588u), 0x0058246E);  // 00582468 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058246E mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582474 add esp, 0x08
    if (c.eax != c.ecx) goto loc_00582460;  // 00582479 jnz 0x00582460
    goto loc_00582230;  // 0058247B jmp 0x00582230
}

// BroLvl_libeator_EndOn_WaitTill_589DE0 (00589DE0): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_ClearFlag400, the script interface's Scr_SetHintString, the script interface's Ent_SetTargetEnt, the script interface's GScr_IsTouching, the script interface's ScrEnt_GetAngles (2 times), Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's GScr_SetEntFlag400, the script interface's Scr_SetHintString, the script interface's Ent_SetTargetEnt, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xB731ABAC, 0x6BE7CC00, 0x2B53C51B); in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_WaitTill_589DE0(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 00589DE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00589DE6 push 0xFFFFFFFF
    Push(c, 0x34CDABu);  // 00589DE8 push 0x34CDAB
    Push(c, c.eax);  // 00589DED push eax
    c.eax = R32(0x921E54u);  // 00589DEE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00589DF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00589DFA sub esp, 0x34
    ua = c.eax;
    Push(c, c.ebx);  // 00589DFF push ebx
    Push(c, c.esi);  // 00589E00 push esi
    Push(c, c.edi);  // 00589E01 push edi
    if (ua != 0) {  // 00589E02 jz 0x00589E09
        c.eax = c.eax + 0x4u;  // 00589E04 add eax, 0x04
        goto loc_00589E0B;  // 00589E07 jmp 0x00589E0B
    }
    c.eax = 0u;  // 00589E09 xor eax, eax
loc_00589E0B:
    c.eax = R32(c.eax);  // 00589E0B mov eax, [eax]
    Push(c, 0xB731ABACu);  // 00589E0D push 0xB731ABAC
    Push(c, c.eax);  // 00589E12 push eax
    CallAt(c, R32(0x922188u), 0x00589E19);  // 00589E13 call [0x00922188]
    c.edi = R32(c.esp + 0x58u);  // 00589E19 mov edi, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 00589E1D add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00589E20 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00589E25 push eax
    Push(c, c.ecx);  // 00589E26 push ecx
    c.eax = c.esp;  // 00589E27 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00589E29 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00589E2D mov [eax], edi
    CallAt(c, 0x0011E570, 0x00589E34);  // 00589E2F call 0x0011E570
    c.eax = R32(0x921E54u);  // 00589E34 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00589E39 add esp, 0x08
    if (c.eax != 0) {  // 00589E3E jz 0x00589E45
        c.eax = c.eax + 0x4u;  // 00589E40 add eax, 0x04
        goto loc_00589E47;  // 00589E43 jmp 0x00589E47
    }
    c.eax = 0u;  // 00589E45 xor eax, eax
loc_00589E47:
    c.esi = R32(c.eax);  // 00589E47 mov esi, [eax]
    Push(c, 0xCu);  // 00589E49 push 0x0C
    CallAt(c, R32(0x922928u), 0x00589E51);  // 00589E4B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00589E51 add esp, 0x04
    if (c.eax != 0) {  // 00589E56 jz 0x00589E6A
        W32(c.eax, 0x7F5BA0u);  // 00589E58 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5825A0u);  // 00589E5E mov dword ptr [eax+0x04], 0x5825A0
        W32(c.eax + 0x8u, c.esi);  // 00589E65 mov [eax+0x08], esi
        goto loc_00589E6C;  // 00589E68 jmp 0x00589E6C
    }
    c.eax = 0u;  // 00589E6A xor eax, eax
loc_00589E6C:
    Push(c, 0x0u);  // 00589E6C push 0x00
    Push(c, c.eax);  // 00589E6E push eax
    Push(c, c.esi);  // 00589E6F push esi
    Push(c, 0x0u);  // 00589E70 push 0x00
    Push(c, 0x0u);  // 00589E72 push 0x00
    Push(c, 0x0u);  // 00589E74 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00589E7C);  // 00589E76 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 00589E7C mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 00589E81 mov eax, [eax+0xA40]
    Push(c, c.eax);  // 00589E87 push eax
    CallAt(c, R32(0x922564u), 0x00589E8E);  // 00589E88 call [0x00922564]
    c.esp = c.esp + 0x1Cu;  // 00589E8E add esp, 0x1C
    Push(c, 0x83B124u);  // 00589E91 push 0x83B124
    c.ecx = c.esp + 0x54u;  // 00589E96 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00589E9F);  // 00589E9A call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00589E9F mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA40u);  // 00589EA5 mov eax, [ecx+0xA40]
    c.edx = c.esp + 0x50u;  // 00589EAB lea edx, [esp+0x50]
    Push(c, c.edx);  // 00589EAF push edx
    Push(c, c.eax);  // 00589EB0 push eax
    W32(c.esp + 0x50u, 0x0u);  // 00589EB1 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9225B4u), 0x00589EBF);  // 00589EB9 call [0x009225B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00589EBF or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00589EC2 add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 00589EC5 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.esi);  // 00589EC9 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00589ED2);  // 00589ECD call 0x0011D640
    c.eax = R32(0x921E54u);  // 00589ED2 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 00589ED7 mov eax, [eax+0xA40]
    Push(c, 0x6BE7CC00u);  // 00589EDD push 0x6BE7CC00
    Push(c, c.eax);  // 00589EE2 push eax
    CallAt(c, R32(0x9225C0u), 0x00589EE9);  // 00589EE3 call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 00589EE9 add esp, 0x08
    SetLow8(c.ebx, 0x1u);  // 00589EEC mov bl, 0x01
    c.edi = c.edi;  // 00589EEE mov edi, edi
loc_00589EF0:
    c.ecx = R32(0x921E68u);  // 00589EF0 mov ecx, [0x00921E68]
    Push(c, c.edi);  // 00589EF6 push edi
    Push(c, c.ecx);  // 00589EF7 push ecx
    CallAt(c, R32(0x922530u), 0x00589EFE);  // 00589EF8 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00589EFE add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00589F03 jnz 0x00589F07
        SetLow8(c.ebx, 0u);  // 00589F05 xor bl, bl
    }
    c.edx = R32(0x921E68u);  // 00589F07 mov edx, [0x00921E68]
    Push(c, c.edx);  // 00589F0D push edx
    c.eax = c.esp + 0x2Cu;  // 00589F0E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00589F12 push eax
    CallAt(c, R32(0x922BA0u), 0x00589F19);  // 00589F13 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00589F19 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00589F1B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00589F1E mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.eax);  // 00589F21 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00589F25 movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00589F2B add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x83EB5Cu);
    W32(c.esp + 0x10u, c.ecx);  // 00589F35 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 00589F39 mov [esp+0x14], edx
    if (!(fa > fb)) {  // 00589F3D jnbe 0x00589F77
        c.ecx = R32(0x921E68u);  // 00589F3F mov ecx, [0x00921E68]
        Push(c, c.ecx);  // 00589F45 push ecx
        c.edx = c.esp + 0x38u;  // 00589F46 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00589F4A push edx
        CallAt(c, R32(0x922BA0u), 0x00589F51);  // 00589F4B call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00589F51 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00589F53 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00589F56 mov eax, [eax+0x08]
        LoadSS(c, 0, R32(0x83F198u));  // 00589F59 movss xmm0, dword ptr [0x0083F198]
        c.esp = c.esp + 0x8u;  // 00589F61 add esp, 0x08
        W32(c.esp + 0x24u, c.eax);  // 00589F64 mov [esp+0x24], eax
        fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
        W32(c.esp + 0x1Cu, c.ecx);  // 00589F6D mov [esp+0x1C], ecx
        W32(c.esp + 0x20u, c.edx);  // 00589F71 mov [esp+0x20], edx
        if (!(fa > fb)) goto loc_00589F79;  // 00589F75 jbe 0x00589F79
    }
    SetLow8(c.ebx, 0u);  // 00589F77 xor bl, bl
loc_00589F79:
    Push(c, 0x0u);  // 00589F79 push 0x00
    CallAt(c, 0x0011E540, 0x00589F80);  // 00589F7B call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00589F80 add esp, 0x04
    if ((c.ebx & 0xFF) != 0) goto loc_00589EF0;  // 00589F85 jnz 0x00589EF0
    c.ecx = R32(0x921E54u);  // 00589F8B mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA40u);  // 00589F91 mov eax, [ecx+0xA40]
    Push(c, 0x6D65A05u);  // 00589F97 push 0x6D65A05
    Push(c, c.eax);  // 00589F9C push eax
    CallAt(c, R32(0x9221A4u), 0x00589FA3);  // 00589F9D call [0x009221A4]
    c.edx = R32(0x921E54u);  // 00589FA3 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA40u);  // 00589FA9 mov eax, [edx+0xA40]
    Push(c, c.eax);  // 00589FAF push eax
    CallAt(c, R32(0x922568u), 0x00589FB6);  // 00589FB0 call [0x00922568]
    c.esp = c.esp + 0xCu;  // 00589FB6 add esp, 0x0C
    Push(c, 0x83B134u);  // 00589FB9 push 0x83B134
    c.ecx = c.esp + 0x54u;  // 00589FBE lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00589FC7);  // 00589FC2 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00589FC7 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 00589FCC mov eax, [eax+0xA40]
    c.ecx = c.esp + 0x50u;  // 00589FD2 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00589FD6 push ecx
    Push(c, c.eax);  // 00589FD7 push eax
    W32(c.esp + 0x50u, 0x1u);  // 00589FD8 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9225B4u), 0x00589FE6);  // 00589FE0 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 00589FE6 add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 00589FE9 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.esi);  // 00589FED mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00589FF6);  // 00589FF1 call 0x0011D640
    c.edx = R32(0x921E54u);  // 00589FF6 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA40u);  // 00589FFC mov eax, [edx+0xA40]
    Push(c, 0x2B53C51Bu);  // 0058A002 push 0x2B53C51B
    Push(c, c.eax);  // 0058A007 push eax
    CallAt(c, R32(0x9225C0u), 0x0058A00E);  // 0058A008 call [0x009225C0]
    Push(c, 0xCu);  // 0058A00E push 0x0C
    CallAt(c, R32(0x922928u), 0x0058A016);  // 0058A010 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0058A016 add esp, 0x0C
    if (c.eax != 0) {  // 0058A01B jz 0x0058A02F
        W32(c.eax, 0x7F5BA0u);  // 0058A01D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x589DE0u);  // 0058A023 mov dword ptr [eax+0x04], 0x589DE0
        W32(c.eax + 0x8u, c.edi);  // 0058A02A mov [eax+0x08], edi
        goto loc_0058A031;  // 0058A02D jmp 0x0058A031
    }
    c.eax = 0u;  // 0058A02F xor eax, eax
loc_0058A031:
    Push(c, 0x0u);  // 0058A031 push 0x00
    Push(c, c.eax);  // 0058A033 push eax
    Push(c, c.edi);  // 0058A034 push edi
    Push(c, 0x0u);  // 0058A035 push 0x00
    Push(c, 0x0u);  // 0058A037 push 0x00
    Push(c, 0x0u);  // 0058A039 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0058A041);  // 0058A03B call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 0058A041 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 0058A045 add esp, 0x18
    c.edi = Pop(c);  // 0058A048 pop edi
    c.esi = Pop(c);  // 0058A049 pop esi
    W32(c.fs_base, c.ecx);  // 0058A04A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0058A051 pop ebx
    c.esp = c.esp + 0x40u;  // 0058A052 add esp, 0x40
    return Ret(c);  // 0058A055 ret
}

// BroLvl_libeator_GetOrigin_GetAngles (00599DD0): calls the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetAngles, Scr_Wait, Scr_StartThreadFunctor1, Scr_Wait, the script interface's GScr_MoveTo, the script interface's GScr_RotateTo, Scr_Wait, DynArray_Resize, Scr_StartThread_ent_ent_ent_KASSPASS, Scr_WaitTill, Scr_Wait, the script interface's GScr_MoveTo, the script interface's GScr_RotateTo, Scr_WaitTill
void BroLvl_libeator_GetOrigin_GetAngles(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x2Cu;  // 00599DD0 sub esp, 0x2C
    c.eax = R32(0x921E54u);  // 00599DD3 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 00599DD8 mov ecx, [eax+0xA20]
    Push(c, c.esi);  // 00599DDE push esi
    Push(c, c.ecx);  // 00599DDF push ecx
    c.edx = c.esp + 0x28u;  // 00599DE0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00599DE4 push edx
    CallAt(c, R32(0x922B20u), 0x00599DEB);  // 00599DE5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00599DEB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00599DED mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00599DF0 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00599DF3 mov [esp+0x14], ecx
    c.ecx = R32(0x921E54u);  // 00599DF7 mov ecx, [0x00921E54]
    W32(c.esp + 0x18u, c.edx);  // 00599DFD mov [esp+0x18], edx
    c.edx = R32(c.ecx + 0xA20u);  // 00599E01 mov edx, [ecx+0xA20]
    W32(c.esp + 0x1Cu, c.eax);  // 00599E07 mov [esp+0x1C], eax
    Push(c, c.edx);  // 00599E0B push edx
    c.eax = c.esp + 0x30u;  // 00599E0C lea eax, [esp+0x30]
    Push(c, c.eax);  // 00599E10 push eax
    CallAt(c, R32(0x922BA0u), 0x00599E17);  // 00599E11 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00599E17 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00599E19 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00599E1C mov eax, [eax+0x08]
    Push(c, 0x3F000000u);  // 00599E1F push 0x3F000000
    W32(c.esp + 0x2Cu, c.ecx);  // 00599E24 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 00599E28 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 00599E2C mov [esp+0x34], eax
    CallAt(c, 0x0011E4F0, 0x00599E35);  // 00599E30 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 00599E35 mov eax, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 00599E3A add esp, 0x14
    if (c.eax != 0) {  // 00599E3F jz 0x00599E46
        c.ecx = c.eax + 0x4u;  // 00599E41 lea ecx, [eax+0x04]
        goto loc_00599E48;  // 00599E44 jmp 0x00599E48
    }
    c.ecx = 0u;  // 00599E46 xor ecx, ecx
loc_00599E48:
    Push(c, c.ecx);  // 00599E48 push ecx
    c.ecx = R32(c.ecx);  // 00599E49 mov ecx, [ecx]
    c.eax = c.esp;  // 00599E4B mov eax, esp
    Push(c, 0x5692C0u);  // 00599E4D push 0x5692C0
    Push(c, 0x0u);  // 00599E52 push 0x00
    Push(c, 0x0u);  // 00599E54 push 0x00
    Push(c, 0x0u);  // 00599E56 push 0x00
    Push(c, 0x0u);  // 00599E58 push 0x00
    W32(c.eax, c.ecx);  // 00599E5A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00599E61);  // 00599E5C call 0x0011A910
    Push(c, 0x3F000000u);  // 00599E61 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00599E6B);  // 00599E66 call 0x0011E4F0
    LoadSS(c, 2, R32(0x83ED04u));  // 00599E6B movss xmm2, dword ptr [0x0083ED04]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00599E73 movss xmm0, dword ptr [esp+0x30]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00599E79 movss xmm1, dword ptr [esp+0x2C]
    c.edx = R32(0x921E54u);  // 00599E7F mov edx, [0x00921E54]
    Push(c, 0x3F800000u);  // 00599E85 push 0x3F800000
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00599E8A addss xmm0, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00599E8E addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00599E92 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83F27Cu);  // 00599E98 subss xmm2, [0x0083F27C]
    Push(c, 0x40000000u);  // 00599EA0 push 0x40000000
    Push(c, 0x40400000u);  // 00599EA5 push 0x40400000
    c.ecx = c.esp + 0x4Cu;  // 00599EAA lea ecx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00599EAE movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00599EB4 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00599EBA movss [esp+0x54], xmm0
    c.eax = R32(c.edx + 0xA20u);  // 00599EC0 mov eax, [edx+0xA20]
    Push(c, c.ecx);  // 00599EC6 push ecx
    Push(c, c.eax);  // 00599EC7 push eax
    CallAt(c, R32(0x922794u), 0x00599ECE);  // 00599EC8 call [0x00922794]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00599ECE movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7BD0C8u);  // 00599ED4 subss xmm1, [0x007BD0C8]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00599EDC movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECCCu);  // 00599EE2 subss xmm0, [0x0083ECCC]
    c.edx = R32(0x921E54u);  // 00599EEA mov edx, [0x00921E54]
    Push(c, 0x40000000u);  // 00599EF0 push 0x40000000
    Push(c, 0x3F800000u);  // 00599EF5 push 0x3F800000
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00599EFA movss [esp+0x5C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00599F00 movss xmm1, dword ptr [esp+0x54]
    Push(c, 0x40400000u);  // 00599F06 push 0x40400000
    c.ecx = c.esp + 0x60u;  // 00599F0B lea ecx, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00599F0F movss [esp+0x64], xmm1
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00599F15 movss [esp+0x68], xmm0
    c.eax = R32(c.edx + 0xA20u);  // 00599F1B mov eax, [edx+0xA20]
    Push(c, c.ecx);  // 00599F21 push ecx
    Push(c, c.eax);  // 00599F22 push eax
    CallAt(c, R32(0x9227A8u), 0x00599F29);  // 00599F23 call [0x009227A8]
    c.esp = c.esp + 0x44u;  // 00599F29 add esp, 0x44
    Push(c, 0x3FC00000u);  // 00599F2C push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00599F36);  // 00599F31 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00599F36 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 00599F3C mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 00599F42 add esi, 0xC94
    c.esp = c.esp + 0x4u;  // 00599F48 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x4u, 0x11u);  // 00599F4D mov dword ptr [esp+0x04], 0x11
    W32(c.esp + 0x8u, 0x3u);  // 00599F55 mov dword ptr [esp+0x08], 0x03
    if (int32_t(ua) == 0) {  // 00599F5D jnbe 0x00599F6A
        Push(c, 0x4u);  // 00599F5F push 0x04
        Push(c, 0x1u);  // 00599F61 push 0x01
        c.ecx = c.esi;  // 00599F63 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00599F6A);  // 00599F65 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00599F6A mov esi, [esi]
    c.edx = c.esp + 0x4u;  // 00599F6C lea edx, [esp+0x04]
    Push(c, c.edx);  // 00599F70 push edx
    c.eax = c.esp + 0xCu;  // 00599F71 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00599F75 push eax
    Push(c, c.ecx);  // 00599F76 push ecx
    c.ecx = R32(c.esi);  // 00599F77 mov ecx, [esi]
    c.eax = c.esp;  // 00599F79 mov eax, esp
    Push(c, 0x597C00u);  // 00599F7B push 0x597C00
    Push(c, 0x0u);  // 00599F80 push 0x00
    Push(c, 0x0u);  // 00599F82 push 0x00
    Push(c, 0x0u);  // 00599F84 push 0x00
    Push(c, 0x0u);  // 00599F86 push 0x00
    W32(c.eax, c.ecx);  // 00599F88 mov [eax], ecx
    CallAt(c, 0x0052CBD0, 0x00599F8F);  // 00599F8A call 0x0052CBD0
    c.edx = R32(0x921E54u);  // 00599F8F mov edx, [0x00921E54]
    c.esp = c.esp + 0x20u;  // 00599F95 add esp, 0x20
    c.eax = 0x2A63B2D6u;  // 00599F98 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00599F9D push eax
    Push(c, c.ecx);  // 00599F9E push ecx
    c.ecx = R32(c.edx + 0xA20u);  // 00599F9F mov ecx, [edx+0xA20]
    c.eax = c.esp;  // 00599FA5 mov eax, esp
    W32(c.eax, c.ecx);  // 00599FA7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00599FAE);  // 00599FA9 call 0x0011E570
    Push(c, 0x3E800000u);  // 00599FAE push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00599FB8);  // 00599FB3 call 0x0011E4F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00599FB8 movss xmm0, dword ptr [esp+0x18]
    c.edx = R32(0x921E54u);  // 00599FBE mov edx, [0x00921E54]
    Push(c, 0x40000000u);  // 00599FC4 push 0x40000000
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00599FC9 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00599FCF movss xmm0, dword ptr [esp+0x20]
    Push(c, 0x3F800000u);  // 00599FD5 push 0x3F800000
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00599FDA movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00599FE0 movss xmm0, dword ptr [esp+0x28]
    Push(c, 0x40400000u);  // 00599FE6 push 0x40400000
    c.ecx = c.esp + 0x3Cu;  // 00599FEB lea ecx, [esp+0x3C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00599FEF movss [esp+0x44], xmm0
    c.eax = R32(c.edx + 0xA20u);  // 00599FF5 mov eax, [edx+0xA20]
    Push(c, c.ecx);  // 00599FFB push ecx
    Push(c, c.eax);  // 00599FFC push eax
    CallAt(c, R32(0x922794u), 0x0059A003);  // 00599FFD call [0x00922794]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0059A003 movss xmm0, dword ptr [esp+0x38]
    c.edx = R32(0x921E54u);  // 0059A009 mov edx, [0x00921E54]
    Push(c, 0x3F800000u);  // 0059A00F push 0x3F800000
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0059A014 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0059A01A movss xmm0, dword ptr [esp+0x40]
    Push(c, 0x40000000u);  // 0059A020 push 0x40000000
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0059A025 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0059A02B movss xmm0, dword ptr [esp+0x48]
    Push(c, 0x40400000u);  // 0059A031 push 0x40400000
    c.ecx = c.esp + 0x50u;  // 0059A036 lea ecx, [esp+0x50]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0059A03A movss [esp+0x58], xmm0
    c.eax = R32(c.edx + 0xA20u);  // 0059A040 mov eax, [edx+0xA20]
    Push(c, c.ecx);  // 0059A046 push ecx
    Push(c, c.eax);  // 0059A047 push eax
    CallAt(c, R32(0x9227A8u), 0x0059A04E);  // 0059A048 call [0x009227A8]
    c.edx = R32(0x921E54u);  // 0059A04E mov edx, [0x00921E54]
    c.esp = c.esp + 0x34u;  // 0059A054 add esp, 0x34
    c.eax = 0x2A63B2D6u;  // 0059A057 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0059A05C push eax
    Push(c, c.ecx);  // 0059A05D push ecx
    c.ecx = R32(c.edx + 0xA20u);  // 0059A05E mov ecx, [edx+0xA20]
    c.eax = c.esp;  // 0059A064 mov eax, esp
    W32(c.eax, c.ecx);  // 0059A066 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0059A06D);  // 0059A068 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0059A06D add esp, 0x08
    c.esi = Pop(c);  // 0059A070 pop esi
    c.esp = c.esp + 0x2Cu;  // 0059A071 add esp, 0x2C
    return Ret(c);  // 0059A074 ret
}

// BroLvl_libeator_Player_Call24EBF0_Turret_SetLeftArcNeg_Ball_Turret_Stuck (0059A080): calls the script interface's Player_Call24EBF0, the script interface's Turret_SetLeftArcNeg, the script interface's Turret_SetRightArc, the script interface's Turret_SetTopArc, the script interface's Turret_SetBottomArc, DynArray_Resize, BroLvl_liberator_PlayDialogArray, DynArray_Resize, BroLvl_liberator_PlayDialogArray, the script interface's GScr_PlaySound ("Ball_Turret_Stuck"), Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray, the script interface's GScr_PlaySound ("Ball_Turret_Stuck"), Scr_Wait, the script interface's GScr_FreeSound; in an SEH frame, its script strings released
void BroLvl_libeator_Player_Call24EBF0_Turret_SetLeftArcNeg_Ball_Turret_Stuck(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0059A080 push 0xFFFFFFFF
    Push(c, 0x34CF8Eu);  // 0059A082 push 0x34CF8E
    c.eax = R32(c.fs_base);  // 0059A087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059A08D push eax
    W32(c.fs_base, c.esp);  // 0059A08E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0059A095 sub esp, 0x14
    LoadSS(c, 0, R32(0x83EB64u));  // 0059A098 movss xmm0, dword ptr [0x0083EB64]
    c.ecx = R32(0x921E68u);  // 0059A0A0 mov ecx, [0x00921E68]
    Push(c, c.ebx);  // 0059A0A6 push ebx
    Push(c, c.esi);  // 0059A0A7 push esi
    Push(c, c.edi);  // 0059A0A8 push edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0059A0A9 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 0059A0AF movss xmm0, dword ptr [0x0083EB60]
    c.eax = c.esp + 0x14u;  // 0059A0B7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0059A0BB push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0059A0BC movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 0059A0C2 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0059A0C5 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0059A0C6 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9227FCu), 0x0059A0D2);  // 0059A0CC call [0x009227FC]
    c.edx = R32(0x921E54u);  // 0059A0D2 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8E8u);  // 0059A0D8 mov eax, [edx+0x8E8]
    Push(c, 0xC2B40000u);  // 0059A0DE push 0xC2B40000
    Push(c, c.eax);  // 0059A0E3 push eax
    CallAt(c, R32(0x922664u), 0x0059A0EA);  // 0059A0E4 call [0x00922664]
    c.eax = R32(0x921E54u);  // 0059A0EA mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x8E8u);  // 0059A0EF mov eax, [eax+0x8E8]
    Push(c, 0x42B40000u);  // 0059A0F5 push 0x42B40000
    Push(c, c.eax);  // 0059A0FA push eax
    CallAt(c, R32(0x922668u), 0x0059A101);  // 0059A0FB call [0x00922668]
    c.ecx = R32(0x921E54u);  // 0059A101 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0x8E8u);  // 0059A107 mov eax, [ecx+0x8E8]
    Push(c, 0x0u);  // 0059A10D push 0x00
    Push(c, c.eax);  // 0059A10F push eax
    CallAt(c, R32(0x922660u), 0x0059A116);  // 0059A110 call [0x00922660]
    c.edx = R32(0x921E54u);  // 0059A116 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8E8u);  // 0059A11C mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0059A122 push 0x00
    Push(c, c.eax);  // 0059A124 push eax
    CallAt(c, R32(0x92265Cu), 0x0059A12B);  // 0059A125 call [0x0092265C]
    c.esi = R32(0x921E54u);  // 0059A12B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A131 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A137 add esi, 0xC94
    c.esp = c.esp + 0x28u;  // 0059A13D add esp, 0x28
    ua = c.eax; ub = 0x3u;
    c.edi = 0x4u;  // 0059A143 mov edi, 0x04
    c.ebx = 0x2u;  // 0059A148 mov ebx, 0x02
    if (ua <= ub) {  // 0059A14D jnbe 0x0059A159
        Push(c, 0x7u);  // 0059A14F push 0x07
        Push(c, c.edi);  // 0059A151 push edi
        c.ecx = c.esi;  // 0059A152 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A159);  // 0059A154 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A159 mov esi, [esi]
    Push(c, c.ecx);  // 0059A15B push ecx
    c.eax = c.esp;  // 0059A15C mov eax, esp
    Push(c, c.edi);  // 0059A15E push edi
    c.esi = c.esi + 0xCu;  // 0059A15F add esi, 0x0C
    c.esi = R32(c.esi);  // 0059A162 mov esi, [esi]
    Push(c, c.ebx);  // 0059A164 push ebx
    W8(c.eax, uint8_t(0x1u));  // 0059A165 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 0059A168 push ecx
    c.eax = c.esp;  // 0059A169 mov eax, esp
    W32(c.eax, c.esi);  // 0059A16B mov [eax], esi
    CallAt(c, 0x00593690, 0x0059A172);  // 0059A16D call 0x00593690
    c.esi = R32(0x921E54u);  // 0059A172 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A178 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A17E add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 0059A184 add esp, 0x10
    ua = c.eax; ub = 0x3u;
    c.edi = 0x5u;  // 0059A18A mov edi, 0x05
    c.ebx = 0x2u;  // 0059A18F mov ebx, 0x02
    if (ua <= ub) {  // 0059A194 jnbe 0x0059A1A1
        Push(c, 0x7u);  // 0059A196 push 0x07
        Push(c, 0x4u);  // 0059A198 push 0x04
        c.ecx = c.esi;  // 0059A19A mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A1A1);  // 0059A19C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0059A1A1 mov eax, [esi]
    Push(c, c.ecx);  // 0059A1A3 push ecx
    c.ecx = c.esp;  // 0059A1A4 mov ecx, esp
    Push(c, c.edi);  // 0059A1A6 push edi
    c.eax = c.eax + 0xCu;  // 0059A1A7 add eax, 0x0C
    c.eax = R32(c.eax);  // 0059A1AA mov eax, [eax]
    Push(c, c.ebx);  // 0059A1AC push ebx
    W8(c.ecx, uint8_t(0x1u));  // 0059A1AD mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059A1B0 push ecx
    c.ecx = c.esp;  // 0059A1B1 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A1B3 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A1BA);  // 0059A1B5 call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059A1BA add esp, 0x10
    Push(c, 0x807514u);  // 0059A1BD push 0x807514
    c.ecx = c.esp + 0x10u;  // 0059A1C2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0059A1CB);  // 0059A1C6 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 0059A1CB mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x8E8u);  // 0059A1D0 mov eax, [eax+0x8E8]
    Push(c, 0x0u);  // 0059A1D6 push 0x00
    Push(c, 0x0u);  // 0059A1D8 push 0x00
    Push(c, 0x0u);  // 0059A1DA push 0x00
    c.ecx = c.esp + 0x18u;  // 0059A1DC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059A1E0 push ecx
    Push(c, c.eax);  // 0059A1E1 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0059A1E2 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x0059A1F0);  // 0059A1EA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0059A1F0 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0059A1F3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0059A1F7 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059A204);  // 0059A1FF call 0x0011D640
    Push(c, 0x404CCCCDu);  // 0059A204 push 0x404CCCCD
    CallAt(c, 0x0011E4F0, 0x0059A20E);  // 0059A209 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 0059A20E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A214 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A21A add esi, 0xC94
    c.esp = c.esp + 0x4u;  // 0059A220 add esp, 0x04
    ua = c.eax;
    c.edi = 0x6u;  // 0059A225 mov edi, 0x06
    c.ebx = 0x2u;  // 0059A22A mov ebx, 0x02
    if (int32_t(ua) == 0) {  // 0059A22F jnbe 0x0059A23C
        Push(c, 0x4u);  // 0059A231 push 0x04
        Push(c, 0x1u);  // 0059A233 push 0x01
        c.ecx = c.esi;  // 0059A235 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A23C);  // 0059A237 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A23C mov esi, [esi]
    c.eax = R32(c.esi);  // 0059A23E mov eax, [esi]
    Push(c, c.ecx);  // 0059A240 push ecx
    c.ecx = c.esp;  // 0059A241 mov ecx, esp
    Push(c, c.edi);  // 0059A243 push edi
    Push(c, c.ebx);  // 0059A244 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 0059A245 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059A248 push ecx
    c.ecx = c.esp;  // 0059A249 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A24B mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A252);  // 0059A24D call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059A252 add esp, 0x10
    Push(c, 0x807514u);  // 0059A255 push 0x807514
    c.ecx = c.esp + 0x14u;  // 0059A25A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0059A263);  // 0059A25E call 0x0011EB50
    c.edx = R32(0x921E54u);  // 0059A263 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8E8u);  // 0059A269 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0059A26F push 0x00
    Push(c, 0x0u);  // 0059A271 push 0x00
    Push(c, 0x0u);  // 0059A273 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0059A275 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0059A279 push ecx
    Push(c, c.eax);  // 0059A27A push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0059A27B mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0059A289);  // 0059A283 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0059A289 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0059A28C lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0059A290 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0059A292 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059A29F);  // 0059A29A call 0x0011D640
    Push(c, 0x3F8CCCCDu);  // 0059A29F push 0x3F8CCCCD
    CallAt(c, 0x0011E4F0, 0x0059A2A9);  // 0059A2A4 call 0x0011E4F0
    Push(c, c.esi);  // 0059A2A9 push esi
    CallAt(c, R32(0x9221F4u), 0x0059A2B0);  // 0059A2AA call [0x009221F4]
    c.ecx = R32(c.esp + 0x28u);  // 0059A2B0 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0059A2B4 add esp, 0x08
    c.edi = Pop(c);  // 0059A2B7 pop edi
    c.esi = Pop(c);  // 0059A2B8 pop esi
    W32(c.fs_base, c.ecx);  // 0059A2B9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059A2C0 pop ebx
    c.esp = c.esp + 0x20u;  // 0059A2C1 add esp, 0x20
    return Ret(c);  // 0059A2C4 ret
}

// BroLvl_libeator_GetOrigin_SetOrigin_5AA570 (005AA570): calls the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's Scr_RandomInt (2 times), the script interface's ScrEnt_GetOrigin (2 times), the script interface's GScr_MoveTo, Scr_StartThreadFunctor1, the script interface's ScrEnt_GetOrigin, Scr_StartThreadFunctor1, Scr_WaitFrames
void BroLvl_libeator_GetOrigin_SetOrigin_5AA570(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x3Cu;  // 005AA570 sub esp, 0x3C
    c.eax = R32(0x921E54u);  // 005AA573 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD50u);  // 005AA578 mov ecx, [eax+0xD50]
    ua = c.ecx;
    LoadSS(c, 0, R32(0x83EC84u));  // 005AA580 movss xmm0, dword ptr [0x0083EC84]
    Push(c, c.ebx);  // 005AA588 push ebx
    Push(c, c.esi);  // 005AA589 push esi
    Push(c, c.edi);  // 005AA58A push edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005AA58B movss [esp+0x18], xmm0
    if (ua == 0) {  // 005AA591 jnz 0x005AA5C9
        LoadSS(c, 0, R32(0x83EF10u));  // 005AA593 movss xmm0, dword ptr [0x0083EF10]
        c.ecx = R32(c.esp + 0x18u);  // 005AA59B mov ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005AA59F movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x83EB38u));  // 005AA5A5 movss xmm0, dword ptr [0x0083EB38]
        c.edx = R32(c.esp + 0x1Cu);  // 005AA5AD mov edx, [esp+0x1C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005AA5B1 movss [esp+0x20], xmm0
        W32(c.esp + 0xCu, c.ecx);  // 005AA5B7 mov [esp+0x0C], ecx
        c.ecx = R32(c.esp + 0x20u);  // 005AA5BB mov ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.edx);  // 005AA5BF mov [esp+0x10], edx
        W32(c.esp + 0x14u, c.ecx);  // 005AA5C3 mov [esp+0x14], ecx
        goto loc_005AA5FD;  // 005AA5C7 jmp 0x005AA5FD
    }
    LoadSS(c, 0, R32(0x83F0D8u));  // 005AA5C9 movss xmm0, dword ptr [0x0083F0D8]
    c.edx = R32(c.esp + 0x18u);  // 005AA5D1 mov edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005AA5D5 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB38u));  // 005AA5DB movss xmm0, dword ptr [0x0083EB38]
    c.ecx = R32(c.esp + 0x1Cu);  // 005AA5E3 mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005AA5E7 movss [esp+0x20], xmm0
    W32(c.esp + 0xCu, c.edx);  // 005AA5ED mov [esp+0x0C], edx
    c.edx = R32(c.esp + 0x20u);  // 005AA5F1 mov edx, [esp+0x20]
    W32(c.esp + 0x10u, c.ecx);  // 005AA5F5 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 005AA5F9 mov [esp+0x14], edx
loc_005AA5FD:
    c.eax = R32(c.eax + 0xCD4u);  // 005AA5FD mov eax, [eax+0xCD4]
    Push(c, c.eax);  // 005AA603 push eax
    c.ecx = c.esp + 0x34u;  // 005AA604 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005AA608 push ecx
    CallAt(c, R32(0x922B20u), 0x005AA60F);  // 005AA609 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AA60F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AA611 mov ecx, [eax+0x04]
    c.esi = R32(c.esp + 0x54u);  // 005AA614 mov esi, [esp+0x54]
    W32(c.esp + 0x20u, c.edx);  // 005AA618 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 005AA61C mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005AA61F movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 005AA625 addss xmm0, [esp+0x14]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005AA62B movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.ecx);  // 005AA631 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 005AA635 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 005AA63B addss xmm0, [esp+0x18]
    Push(c, c.ecx);  // 005AA641 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 005AA642 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005AA646 movss [esp+0x34], xmm0
    W32(c.esp + 0x2Cu, c.edx);  // 005AA64C mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 005AA650 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 005AA656 addss xmm0, [esp+0x20]
    c.edx = R32(c.esp + 0x34u);  // 005AA65C mov edx, [esp+0x34]
    c.eax = c.esp;  // 005AA660 mov eax, esp
    W32(c.eax, c.ecx);  // 005AA662 mov [eax], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005AA664 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 005AA66A mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 005AA66E mov [eax+0x04], edx
    Push(c, c.esi);  // 005AA671 push esi
    W32(c.eax + 0x8u, c.ecx);  // 005AA672 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x005AA67B);  // 005AA675 call [0x00922B24]
    c.xmm[0] = X86Xmm{};  // 005AA67B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005AA67E movss xmm1, dword ptr [0x0083EB60]
    c.esp = c.esp + 0x4u;  // 005AA686 add esp, 0x04
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005AA689 movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 005AA68F mov eax, [esp+0x30]
    c.edx = c.esp;  // 005AA693 mov edx, esp
    W32(c.edx, c.eax);  // 005AA695 mov [edx], eax
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005AA697 movss [esp+0x34], xmm1
    c.ecx = R32(c.esp + 0x34u);  // 005AA69D mov ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005AA6A1 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 005AA6A7 mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 005AA6AB mov [edx+0x04], ecx
    Push(c, c.esi);  // 005AA6AE push esi
    W32(c.edx + 0x8u, c.eax);  // 005AA6AF mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005AA6B8);  // 005AA6B2 call [0x00922BA4]
    Push(c, 0x190u);  // 005AA6B8 push 0x190
    CallAt(c, R32(0x92222Cu), 0x005AA6C3);  // 005AA6BD call [0x0092222C]
    c.edi = 0x4B00u;  // 005AA6C3 mov edi, 0x4B00
    Push(c, 0x190u);  // 005AA6C8 push 0x190
    c.edi = c.edi - c.eax;  // 005AA6CD sub edi, eax
    CallAt(c, R32(0x92222Cu), 0x005AA6D5);  // 005AA6CF call [0x0092222C]
    c.ecx = c.esp + 0x48u;  // 005AA6D5 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 005AA6D9 push esi
    c.ebx = 0xC8u;  // 005AA6DA mov ebx, 0xC8
    Push(c, c.ecx);  // 005AA6DF push ecx
    c.ebx = c.ebx - c.eax;  // 005AA6E0 sub ebx, eax
    CallAt(c, R32(0x922B20u), 0x005AA6E8);  // 005AA6E2 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AA6E8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AA6EA mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 005AA6ED mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 005AA6F1 mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 005AA6F4 lea eax, [esp+0x5C]
    Push(c, c.esi);  // 005AA6F8 push esi
    Push(c, c.eax);  // 005AA6F9 push eax
    W32(c.esp + 0x44u, c.ecx);  // 005AA6FA mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 005AA6FE mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x005AA708);  // 005AA702 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AA708 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AA70A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AA70D mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 005AA710 mov [esp+0x4C], ecx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 005AA714 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 005AA718 addss xmm0, [esp+0x4C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005AA71E movss [esp+0x34], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 005AA724 cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 005AA728 addss xmm0, [esp+0x44]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005AA72E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80826Cu));  // 005AA734 movss xmm0, dword ptr [0x0080826C]
    W32(c.esp + 0x50u, c.edx);  // 005AA73C mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.eax);  // 005AA740 mov [esp+0x54], eax
    Push(c, 0x0u);  // 005AA744 push 0x00
    Push(c, 0x40FCCCCDu);  // 005AA746 push 0x40FCCCCD
    Push(c, 0x41000000u);  // 005AA74B push 0x41000000
    c.ecx = c.esp + 0x40u;  // 005AA750 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005AA754 push ecx
    Push(c, c.esi);  // 005AA755 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005AA756 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922794u), 0x005AA762);  // 005AA75C call [0x00922794]
    c.esp = c.esp + 0x38u;  // 005AA762 add esp, 0x38
    c.eax = c.esp;  // 005AA765 mov eax, esp
    Push(c, 0x578600u);  // 005AA767 push 0x578600
    Push(c, 0x0u);  // 005AA76C push 0x00
    Push(c, 0x0u);  // 005AA76E push 0x00
    Push(c, 0x0u);  // 005AA770 push 0x00
    Push(c, 0x0u);  // 005AA772 push 0x00
    W32(c.eax, c.esi);  // 005AA774 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005AA77B);  // 005AA776 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005AA77B add esp, 0x18
    SetLow8(c.ebx, 0x1u);  // 005AA77E mov bl, 0x01
loc_005AA780:
    c.edx = c.esp + 0x3Cu;  // 005AA780 lea edx, [esp+0x3C]
    Push(c, c.esi);  // 005AA784 push esi
    Push(c, c.edx);  // 005AA785 push edx
    CallAt(c, R32(0x922B20u), 0x005AA78C);  // 005AA786 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AA78C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AA78E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AA791 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x8075BCu));  // 005AA794 movss xmm0, dword ptr [0x008075BC]
    c.esp = c.esp + 0x8u;  // 005AA79C add esp, 0x08
    W32(c.esp + 0x2Cu, c.eax);  // 005AA79F mov [esp+0x2C], eax
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x2Cu);
    W32(c.esp + 0x24u, c.ecx);  // 005AA7A8 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 005AA7AC mov [esp+0x28], edx
    if (fa > fb) {  // 005AA7B0 jbe 0x005AA7B9
        c.eax = 0x1u;  // 005AA7B2 mov eax, 0x01
        goto loc_005AA7BB;  // 005AA7B7 jmp 0x005AA7BB
    }
    c.eax = 0u;  // 005AA7B9 xor eax, eax
loc_005AA7BB:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005AA7BB cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005AA7C6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005AA7CA jnp 0x005AA7E8
        Push(c, c.ecx);  // 005AA7CC push ecx
        c.eax = c.esp;  // 005AA7CD mov eax, esp
        Push(c, 0x59FE90u);  // 005AA7CF push 0x59FE90
        Push(c, 0x0u);  // 005AA7D4 push 0x00
        Push(c, 0x0u);  // 005AA7D6 push 0x00
        Push(c, 0x0u);  // 005AA7D8 push 0x00
        Push(c, 0x0u);  // 005AA7DA push 0x00
        W32(c.eax, c.esi);  // 005AA7DC mov [eax], esi
        CallAt(c, 0x0011A910, 0x005AA7E3);  // 005AA7DE call 0x0011A910
        c.esp = c.esp + 0x18u;  // 005AA7E3 add esp, 0x18
        SetLow8(c.ebx, 0u);  // 005AA7E6 xor bl, bl
    }
    Push(c, 0x0u);  // 005AA7E8 push 0x00
    CallAt(c, 0x0011E540, 0x005AA7EF);  // 005AA7EA call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005AA7EF add esp, 0x04
    if ((c.ebx & 0xFF) != 0) goto loc_005AA780;  // 005AA7F4 jnz 0x005AA780
    c.edi = Pop(c);  // 005AA7F6 pop edi
    c.esi = Pop(c);  // 005AA7F7 pop esi
    c.ebx = Pop(c);  // 005AA7F8 pop ebx
    c.esp = c.esp + 0x3Cu;  // 005AA7F9 add esp, 0x3C
    return Ret(c);  // 005AA7FC ret
}

// BroLvl_libeator_GetOrigin_SetOrigin (005AD490): calls the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's Scr_RandomInt (2 times), the script interface's ScrEnt_GetOrigin (2 times), the script interface's GScr_MoveTo, Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_vec_PROLOGUE
void BroLvl_libeator_GetOrigin_SetOrigin(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 005AD490 sub esp, 0x30
    c.eax = R32(0x921E54u);  // 005AD493 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD50u);  // 005AD498 mov ecx, [eax+0xD50]
    ua = c.ecx;
    LoadSS(c, 0, R32(0x83EC84u));  // 005AD4A0 movss xmm0, dword ptr [0x0083EC84]
    Push(c, c.ebx);  // 005AD4A8 push ebx
    Push(c, c.ebp);  // 005AD4A9 push ebp
    Push(c, c.esi);  // 005AD4AA push esi
    Push(c, c.edi);  // 005AD4AB push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005AD4AC movss [esp+0x1C], xmm0
    if (ua == 0) {  // 005AD4B2 jnz 0x005AD4EA
        LoadSS(c, 0, R32(0x83EF10u));  // 005AD4B4 movss xmm0, dword ptr [0x0083EF10]
        c.ecx = R32(c.esp + 0x1Cu);  // 005AD4BC mov ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005AD4C0 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x83EB38u));  // 005AD4C6 movss xmm0, dword ptr [0x0083EB38]
        c.edx = R32(c.esp + 0x20u);  // 005AD4CE mov edx, [esp+0x20]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005AD4D2 movss [esp+0x24], xmm0
        W32(c.esp + 0x10u, c.ecx);  // 005AD4D8 mov [esp+0x10], ecx
        c.ecx = R32(c.esp + 0x24u);  // 005AD4DC mov ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.edx);  // 005AD4E0 mov [esp+0x14], edx
        W32(c.esp + 0x18u, c.ecx);  // 005AD4E4 mov [esp+0x18], ecx
        goto loc_005AD51E;  // 005AD4E8 jmp 0x005AD51E
    }
    LoadSS(c, 0, R32(0x83F0D8u));  // 005AD4EA movss xmm0, dword ptr [0x0083F0D8]
    c.edx = R32(c.esp + 0x1Cu);  // 005AD4F2 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005AD4F6 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EB38u));  // 005AD4FC movss xmm0, dword ptr [0x0083EB38]
    c.ecx = R32(c.esp + 0x20u);  // 005AD504 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005AD508 movss [esp+0x24], xmm0
    W32(c.esp + 0x10u, c.edx);  // 005AD50E mov [esp+0x10], edx
    c.edx = R32(c.esp + 0x24u);  // 005AD512 mov edx, [esp+0x24]
    W32(c.esp + 0x14u, c.ecx);  // 005AD516 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 005AD51A mov [esp+0x18], edx
loc_005AD51E:
    c.eax = R32(c.eax + 0xCD4u);  // 005AD51E mov eax, [eax+0xCD4]
    Push(c, c.eax);  // 005AD524 push eax
    c.ecx = c.esp + 0x2Cu;  // 005AD525 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005AD529 push ecx
    CallAt(c, R32(0x922B20u), 0x005AD530);  // 005AD52A call [0x00922B20]
    c.edx = R32(c.eax);  // 005AD530 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AD532 mov ecx, [eax+0x04]
    c.esi = R32(c.esp + 0x4Cu);  // 005AD535 mov esi, [esp+0x4C]
    W32(c.esp + 0x24u, c.edx);  // 005AD539 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 005AD53D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 005AD540 movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x18u));  // 005AD546 addss xmm2, [esp+0x18]
    W32(c.esp + 0x28u, c.ecx);  // 005AD54C mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 005AD550 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 005AD556 addss xmm1, [esp+0x1C]
    Push(c, c.ecx);  // 005AD55C push ecx
    W32(c.esp + 0x30u, c.edx);  // 005AD55D mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 005AD561 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 005AD567 addss xmm0, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 005AD56D movss [esp+0x28], xmm2
    c.ecx = R32(c.esp + 0x28u);  // 005AD573 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 005AD577 mov eax, esp
    W32(c.eax, c.ecx);  // 005AD579 mov [eax], ecx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 005AD57B movss [esp+0x2C], xmm1
    c.edx = R32(c.esp + 0x2Cu);  // 005AD581 mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005AD585 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 005AD58B mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 005AD58F mov [eax+0x04], edx
    Push(c, c.esi);  // 005AD592 push esi
    W32(c.eax + 0x8u, c.ecx);  // 005AD593 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x005AD59C);  // 005AD596 call [0x00922B24]
    c.xmm[0] = X86Xmm{};  // 005AD59C xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005AD59F movss xmm1, dword ptr [0x0083EB60]
    c.esp = c.esp + 0x4u;  // 005AD5A7 add esp, 0x04
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005AD5AA movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 005AD5B0 mov eax, [esp+0x28]
    c.edx = c.esp;  // 005AD5B4 mov edx, esp
    W32(c.edx, c.eax);  // 005AD5B6 mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 005AD5B8 movss [esp+0x2C], xmm1
    c.ecx = R32(c.esp + 0x2Cu);  // 005AD5BE mov ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005AD5C2 movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 005AD5C8 mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 005AD5CC mov [edx+0x04], ecx
    Push(c, c.esi);  // 005AD5CF push esi
    W32(c.edx + 0x8u, c.eax);  // 005AD5D0 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005AD5D9);  // 005AD5D3 call [0x00922BA4]
    Push(c, 0x259u);  // 005AD5D9 push 0x259
    CallAt(c, R32(0x92222Cu), 0x005AD5E4);  // 005AD5DE call [0x0092222C]
    c.edi = 0x12Cu;  // 005AD5E4 mov edi, 0x12C
    Push(c, 0x190u);  // 005AD5E9 push 0x190
    c.edi = c.edi - c.eax;  // 005AD5EE sub edi, eax
    CallAt(c, R32(0x92222Cu), 0x005AD5F6);  // 005AD5F0 call [0x0092222C]
    c.ecx = R32(0x921E54u);  // 005AD5F6 mov ecx, [0x00921E54]
    c.ebp = R32(c.ecx + 0xCD0u);  // 005AD5FC mov ebp, [ecx+0xCD0]
    c.edx = c.esp + 0x40u;  // 005AD602 lea edx, [esp+0x40]
    Push(c, c.esi);  // 005AD606 push esi
    c.ebx = 0x27D8u;  // 005AD607 mov ebx, 0x27D8
    Push(c, c.edx);  // 005AD60C push edx
    c.ebx = c.ebx - c.eax;  // 005AD60D sub ebx, eax
    CallAt(c, R32(0x922B20u), 0x005AD615);  // 005AD60F call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AD615 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AD617 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AD61A mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 005AD61D mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x54u;  // 005AD621 lea ecx, [esp+0x54]
    W32(c.esp + 0x40u, c.edx);  // 005AD625 mov [esp+0x40], edx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 005AD629 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 005AD62D addss xmm0, [esp+0x40]
    Push(c, c.esi);  // 005AD633 push esi
    Push(c, c.ecx);  // 005AD634 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 005AD635 mov [esp+0x4C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005AD639 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x922B20u), 0x005AD645);  // 005AD63F call [0x00922B20]
    c.edx = R32(c.eax);  // 005AD645 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AD647 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 005AD64A mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 005AD64E mov edx, [eax+0x08]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 005AD651 cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 005AD655 addss xmm0, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005AD65B mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 005AD65F mov [esp+0x4C], edx
    Push(c, 0x0u);  // 005AD663 push 0x00
    Push(c, 0x4089999Au);  // 005AD665 push 0x4089999A
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005AD66A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 005AD670 movss xmm0, dword ptr [esp+0x74]
    Push(c, 0x408CCCCDu);  // 005AD676 push 0x408CCCCD
    c.eax = c.esp + 0x44u;  // 005AD67B lea eax, [esp+0x44]
    Push(c, c.eax);  // 005AD67F push eax
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005AD680 movss [esp+0x4C], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 005AD686 cvtsi2ss xmm0, ebp
    Push(c, c.esi);  // 005AD68A push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005AD68B movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x005AD697);  // 005AD691 call [0x00922794]
    c.esp = c.esp + 0x38u;  // 005AD697 add esp, 0x38
    c.eax = c.esp;  // 005AD69A mov eax, esp
    Push(c, 0x57A1C0u);  // 005AD69C push 0x57A1C0
    Push(c, 0x0u);  // 005AD6A1 push 0x00
    Push(c, 0x0u);  // 005AD6A3 push 0x00
    Push(c, 0x0u);  // 005AD6A5 push 0x00
    Push(c, 0x0u);  // 005AD6A7 push 0x00
    W32(c.eax, c.esi);  // 005AD6A9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005AD6B0);  // 005AD6AB call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005AD6B0 add esp, 0x18
    c.eax = 0x2A63B2D6u;  // 005AD6B3 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 005AD6B8 push eax
    Push(c, c.ecx);  // 005AD6B9 push ecx
    c.eax = c.esp;  // 005AD6BA mov eax, esp
    W32(c.eax, c.esi);  // 005AD6BC mov [eax], esi
    CallAt(c, 0x0011E570, 0x005AD6C3);  // 005AD6BE call 0x0011E570
    c.ecx = c.esp + 0x3Cu;  // 005AD6C3 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 005AD6C7 push esi
    Push(c, c.ecx);  // 005AD6C8 push ecx
    CallAt(c, R32(0x922B20u), 0x005AD6CF);  // 005AD6C9 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AD6CF mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AD6D1 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x10u;  // 005AD6D4 add esp, 0x10
    W32(c.esp + 0x1Cu, c.edx);  // 005AD6D7 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AD6DB mov edx, [eax+0x08]
    c.eax = c.esp + 0x1Cu;  // 005AD6DE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005AD6E2 push eax
    Push(c, c.ecx);  // 005AD6E3 push ecx
    c.eax = c.esp;  // 005AD6E4 mov eax, esp
    Push(c, 0x5AB760u);  // 005AD6E6 push 0x5AB760
    Push(c, 0x0u);  // 005AD6EB push 0x00
    Push(c, 0x0u);  // 005AD6ED push 0x00
    Push(c, 0x0u);  // 005AD6EF push 0x00
    Push(c, 0x0u);  // 005AD6F1 push 0x00
    W32(c.esp + 0x3Cu, c.ecx);  // 005AD6F3 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 005AD6F7 mov [esp+0x40], edx
    W32(c.eax, c.esi);  // 005AD6FB mov [eax], esi
    CallAt(c, 0x0045A540, 0x005AD702);  // 005AD6FD call 0x0045A540
    c.esp = c.esp + 0x1Cu;  // 005AD702 add esp, 0x1C
    c.edi = Pop(c);  // 005AD705 pop edi
    c.esi = Pop(c);  // 005AD706 pop esi
    c.ebp = Pop(c);  // 005AD707 pop ebp
    c.ebx = Pop(c);  // 005AD708 pop ebx
    c.esp = c.esp + 0x30u;  // 005AD709 add esp, 0x30
    return Ret(c);  // 005AD70C ret
}

// BroLvl_libeator_Client_GetFlag20_ScrIface_Alloc_Bomb_Not_Ready (005B0840): calls the script interface's Client_GetFlag20, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("Bomb_Not_Ready"), Scr_Wait, DynArray_Resize, the script interface's HudApi_SetMeterCount, the script interface's GScr_PlaySound ("B24_BombRelease"), the script interface's GScr_Unlink, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0xA14 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_libeator_Client_GetFlag20_ScrIface_Alloc_Bomb_Not_Ready(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005B0840 push 0xFFFFFFFF
    Push(c, 0x34DE69u);  // 005B0842 push 0x34DE69
    c.eax = R32(c.fs_base);  // 005B0847 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B084D push eax
    W32(c.fs_base, c.esp);  // 005B084E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B0855 push ecx
    c.eax = R32(0x921E68u);  // 005B0856 mov eax, [0x00921E68]
    Push(c, c.eax);  // 005B085B push eax
    CallAt(c, R32(0x922810u), 0x005B0862);  // 005B085C call [0x00922810]
    c.esp = c.esp + 0x4u;  // 005B0862 add esp, 0x04
    if (c.eax == 0) goto loc_005B0AAB;  // 005B0867 jz 0x005B0AAB
    c.eax = R32(0x921E54u);  // 005B086D mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8FCu);  // 005B0872 mov ecx, [eax+0x8FC]
    c.edx = 0u;  // 005B0878 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x2u)) ? 1u : 0u);  // 005B087D setl dl
    Push(c, c.esi);  // 005B0880 push esi
    c.ecx = c.edx;  // 005B0881 mov ecx, edx
    if (c.ecx == 0) goto loc_005B08C5;  // 005B0885 jz 0x005B08C5
    c.esi = R32(c.eax + 0x4u);  // 005B0887 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005B088A push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0892);  // 005B088C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0892 add esp, 0x04
    if (c.eax != 0) {  // 005B0897 jz 0x005B08AB
        W32(c.eax, 0x7F5BA0u);  // 005B0899 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5A0060u);  // 005B089F mov dword ptr [eax+0x04], 0x5A0060
        W32(c.eax + 0x8u, c.esi);  // 005B08A6 mov [eax+0x08], esi
        goto loc_005B08AD;  // 005B08A9 jmp 0x005B08AD
    }
    c.eax = 0u;  // 005B08AB xor eax, eax
loc_005B08AD:
    Push(c, 0x0u);  // 005B08AD push 0x00
    Push(c, c.eax);  // 005B08AF push eax
    Push(c, c.esi);  // 005B08B0 push esi
    Push(c, 0x0u);  // 005B08B1 push 0x00
    Push(c, 0x0u);  // 005B08B3 push 0x00
    Push(c, 0x0u);  // 005B08B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B08BD);  // 005B08B7 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B08BD mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B08C2 add esp, 0x18
loc_005B08C5:
    c.ecx = R32(c.eax + 0x8FCu);  // 005B08C5 mov ecx, [eax+0x8FC]
    c.edx = 0u;  // 005B08CB xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x1u)) ? 1u : 0u);  // 005B08D0 setl dl
    c.ecx = c.edx;  // 005B08D3 mov ecx, edx
    if (c.ecx != 0) {  // 005B08D7 jz 0x005B0938
        Push(c, 0x80830Cu);  // 005B08D9 push 0x80830C
        c.ecx = c.esp + 0x8u;  // 005B08DE lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x005B08E7);  // 005B08E2 call 0x0011EB50
        c.ecx = R32(0x921E68u);  // 005B08E7 mov ecx, [0x00921E68]
        Push(c, 0x0u);  // 005B08ED push 0x00
        Push(c, 0x0u);  // 005B08EF push 0x00
        Push(c, 0x0u);  // 005B08F1 push 0x00
        c.eax = c.esp + 0x10u;  // 005B08F3 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005B08F7 push eax
        Push(c, c.ecx);  // 005B08F8 push ecx
        W32(c.esp + 0x24u, 0x0u);  // 005B08F9 mov dword ptr [esp+0x24], 0x00
        CallAt(c, R32(0x9221DCu), 0x005B0907);  // 005B0901 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 005B0907 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 005B090A lea ecx, [esp+0x04]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B090E mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x005B091B);  // 005B0916 call 0x0011D640
        Push(c, 0x3E19999Au);  // 005B091B push 0x3E19999A
        CallAt(c, 0x0011E4F0, 0x005B0925);  // 005B0920 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005B0925 add esp, 0x04
        c.esi = Pop(c);  // 005B0928 pop esi
        c.ecx = R32(c.esp + 0x4u);  // 005B0929 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 005B092D mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 005B0934 add esp, 0x10
        return Ret(c);  // 005B0937 ret
    }
    c.ecx = R32(c.eax + 0xD50u);  // 005B0938 mov ecx, [eax+0xD50]
    if (c.ecx == R32(0x922EC0u)) {  // 005B0944 jnz 0x005B0952
        W32(c.eax + 0xD50u, 0x0u);  // 005B0946 mov dword ptr [eax+0xD50], 0x00
        goto loc_005B0971;  // 005B0950 jmp 0x005B0971
    }
    if (c.ecx == 0x1u) {  // 005B0955 jnz 0x005B0963
        W32(c.eax + 0xD50u, 0x0u);  // 005B0957 mov dword ptr [eax+0xD50], 0x00
        goto loc_005B0971;  // 005B0961 jmp 0x005B0971
    }
    if (c.ecx != 0) goto loc_005B0976;  // 005B0965 jnz 0x005B0976
    W32(c.eax + 0xD50u, 0x1u);  // 005B0967 mov dword ptr [eax+0xD50], 0x01
loc_005B0971:
    c.eax = R32(0x921E54u);  // 005B0971 mov eax, [0x00921E54]
loc_005B0976:
    W32(c.eax + 0xD3Cu, R32(c.eax + 0xD3Cu) + 1u);  // 005B0976 inc [eax+0xD3C]
    c.eax = R32(0x921E54u);  // 005B097C mov eax, [0x00921E54]
    W32(c.eax + 0x8FCu, R32(c.eax + 0x8FCu) - 1u);  // 005B0981 dec [eax+0x8FC]
    c.edx = R32(0x921E54u);  // 005B0987 mov edx, [0x00921E54]
    W8(c.edx + 0xA14u, uint8_t(0x0u));  // 005B098D mov byte ptr [edx+0xA14], 0x00
    c.eax = R32(0x921E54u);  // 005B0994 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD3Cu);  // 005B0999 mov ecx, [eax+0xD3C]
    Push(c, c.edi);  // 005B099F push edi
    c.esi = c.ecx - 0x1u;  // 005B09A0 lea esi, [ecx-0x01]
    c.ecx = R32(c.eax + 0xAC8u);  // 005B09A3 mov ecx, [eax+0xAC8]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0xAC0u;  // 005B09AB lea edi, [eax+0xAC0]
    if (ua >= ub) {  // 005B09B1 jb 0x005B09C7
        c.edx = c.esi + 0x4u;  // 005B09B3 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005B09B6 push edx
        c.eax = c.esi + 0x1u;  // 005B09B7 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005B09BA push eax
        c.ecx = c.edi;  // 005B09BB mov ecx, edi
        CallAt(c, 0x00015A90, 0x005B09C2);  // 005B09BD call 0x00015A90
        c.eax = R32(0x921E54u);  // 005B09C2 mov eax, [0x00921E54]
    }
    c.ecx = R32(c.edi);  // 005B09C7 mov ecx, [edi]
    c.eax = R32(c.eax + 0xD3Cu);  // 005B09C9 mov eax, [eax+0xD3C]
    c.ecx = c.ecx + c.esi * 4;  // 005B09CF lea ecx, [ecx+esi*4]
    c.esi = R32(c.ecx);  // 005B09D2 mov esi, [ecx]
    Push(c, c.eax);  // 005B09D4 push eax
    CallAt(c, R32(0x922368u), 0x005B09DB);  // 005B09D5 call [0x00922368]
    c.esp = c.esp + 0x4u;  // 005B09DB add esp, 0x04
    Push(c, 0x8082FCu);  // 005B09DE push 0x8082FC
    c.ecx = c.esp + 0xCu;  // 005B09E3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B09EC);  // 005B09E7 call 0x0011EB50
    Push(c, 0x0u);  // 005B09EC push 0x00
    Push(c, 0x0u);  // 005B09EE push 0x00
    Push(c, 0x0u);  // 005B09F0 push 0x00
    c.edx = c.esp + 0x14u;  // 005B09F2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005B09F6 push edx
    Push(c, c.esi);  // 005B09F7 push esi
    W32(c.esp + 0x28u, 0x1u);  // 005B09F8 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x005B0A06);  // 005B0A00 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B0A06 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005B0A09 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B0A0D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B0A1A);  // 005B0A15 call 0x0011D640
    Push(c, c.esi);  // 005B0A1A push esi
    CallAt(c, R32(0x92250Cu), 0x005B0A21);  // 005B0A1B call [0x0092250C]
    Push(c, 0xCu);  // 005B0A21 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0A29);  // 005B0A23 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005B0A29 add esp, 0x08
    ua = c.eax;
    c.edi = Pop(c);  // 005B0A2E pop edi
    if (ua != 0) {  // 005B0A2F jz 0x005B0A43
        W32(c.eax, 0x7F5BA0u);  // 005B0A31 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5AD490u);  // 005B0A37 mov dword ptr [eax+0x04], 0x5AD490
        W32(c.eax + 0x8u, c.esi);  // 005B0A3E mov [eax+0x08], esi
        goto loc_005B0A45;  // 005B0A41 jmp 0x005B0A45
    }
    c.eax = 0u;  // 005B0A43 xor eax, eax
loc_005B0A45:
    Push(c, 0x0u);  // 005B0A45 push 0x00
    Push(c, c.eax);  // 005B0A47 push eax
    Push(c, c.esi);  // 005B0A48 push esi
    Push(c, 0x0u);  // 005B0A49 push 0x00
    Push(c, 0x0u);  // 005B0A4B push 0x00
    Push(c, 0x0u);  // 005B0A4D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0A55);  // 005B0A4F call [0x0092216C]
    Push(c, 0x3E19999Au);  // 005B0A55 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x005B0A5F);  // 005B0A5A call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005B0A5F mov eax, [0x00921E54]
    W8(c.eax + 0xA14u, uint8_t(0x1u));  // 005B0A64 mov byte ptr [eax+0xA14], 0x01
    c.ecx = R32(0x921E54u);  // 005B0A6B mov ecx, [0x00921E54]
    c.esi = R32(c.ecx + 0x4u);  // 005B0A71 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 005B0A74 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0A7C);  // 005B0A76 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 005B0A7C add esp, 0x20
    if (c.eax != 0) {  // 005B0A81 jz 0x005B0A95
        W32(c.eax, 0x7F5BA0u);  // 005B0A83 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x599610u);  // 005B0A89 mov dword ptr [eax+0x04], 0x599610
        W32(c.eax + 0x8u, c.esi);  // 005B0A90 mov [eax+0x08], esi
        goto loc_005B0A97;  // 005B0A93 jmp 0x005B0A97
    }
    c.eax = 0u;  // 005B0A95 xor eax, eax
loc_005B0A97:
    Push(c, 0x0u);  // 005B0A97 push 0x00
    Push(c, c.eax);  // 005B0A99 push eax
    Push(c, c.esi);  // 005B0A9A push esi
    Push(c, 0x0u);  // 005B0A9B push 0x00
    Push(c, 0x0u);  // 005B0A9D push 0x00
    Push(c, 0x0u);  // 005B0A9F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0AA7);  // 005B0AA1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005B0AA7 add esp, 0x18
    c.esi = Pop(c);  // 005B0AAA pop esi
loc_005B0AAB:
    c.ecx = R32(c.esp + 0x4u);  // 005B0AAB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B0AAF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B0AB6 add esp, 0x10
    return Ret(c);  // 005B0AB9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00568310) { decomp::BroLvl_libeator_EndOn_RandomFloat_med_shake(ctx); }
DECOMP_FUNC(00569330) { decomp::BroLvl_libeator_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(0056C569) { decomp::BroLvl_libeator_RandomFloat_GetAngles(ctx); }
DECOMP_FUNC(0056E8F0) { decomp::BroLvl_libeator_EndOn_WaitTill(ctx); }
DECOMP_FUNC(0057693A) { decomp::BroLvl_libeator_Turret_SetRightArc_WaitFrames(ctx); }
DECOMP_FUNC(0057D090) { decomp::BroLvl_libeator_EndOn_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(0057D290) { decomp::BroLvl_libeator_DynArray_ReserveString_PROLOGUE_SetObjectiveString_active(ctx); }
DECOMP_FUNC(00582357) { decomp::BroLvl_libeator_SetEntFlag400_Ent_ClearFlag400_582357(ctx); }
DECOMP_FUNC(0058245D) { decomp::BroLvl_libeator_SetEntFlag400_Ent_ClearFlag400(ctx); }
DECOMP_FUNC(00589DE0) { decomp::BroLvl_libeator_EndOn_WaitTill_589DE0(ctx); }
DECOMP_FUNC(00599DD0) { decomp::BroLvl_libeator_GetOrigin_GetAngles(ctx); }
DECOMP_FUNC(0059A080) { decomp::BroLvl_libeator_Player_Call24EBF0_Turret_SetLeftArcNeg_Ball_Turret_Stuck(ctx); }
DECOMP_FUNC(005AA570) { decomp::BroLvl_libeator_GetOrigin_SetOrigin_5AA570(ctx); }
DECOMP_FUNC(005AD490) { decomp::BroLvl_libeator_GetOrigin_SetOrigin(ctx); }
DECOMP_FUNC(005B0840) { decomp::BroLvl_libeator_Client_GetFlag20_ScrIface_Alloc_Bomb_Not_Ready(ctx); }
