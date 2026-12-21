// script / MONS1 mission section, agent 1 round 82: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_mons1_Event5Battle2P47Flybys_Wait_6E31C0 (006E31C0): the texts targetname, event5_battle2_planeFlyby1, p47, v_p47, mons1_dvehicle_mill, Mons1_event5_P47By_1, event5_battle2_p47_1, Mons1_event5_P47By_2, event5_battle2_p47_2, stop firing; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScriptString_SetText, BroScr_PlaneSpawnWingTurrets_P47, ScriptString_Copy, Scr_HashName; the script interface's 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x9221DC, 0x92287C, 0x922880, 0x922B54, 0x922928, 0x92216C, 0x922214, 0x9221A4; an SEH frame
void BroLvl_mons1_Event5Battle2P47Flybys_Wait_6E31C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006E31C0 push 0xFFFFFFFF
    Push(c, 0x360723u);  // 006E31C2 push 0x360723
    c.eax = R32(c.fs_base);  // 006E31C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E31CD push eax
    W32(c.fs_base, c.esp);  // 006E31CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006E31D5 sub esp, 0x44
    Push(c, c.ebx);  // 006E31D8 push ebx
    Push(c, c.ebp);  // 006E31D9 push ebp
    Push(c, c.esi);  // 006E31DA push esi
    Push(c, c.edi);  // 006E31DB push edi
    Push(c, 0x40800000u);  // 006E31DC push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006E31E6);  // 006E31E1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E31E6 add esp, 0x04
    Push(c, 0x82DDA8u);  // 006E31E9 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006E31EE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E31F7);  // 006E31F2 call 0x0011EB50
    Push(c, 0x81ABD0u);  // 006E31F7 push 0x81ABD0
    c.ecx = c.esp + 0x18u;  // 006E31FC lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, 0x0u);  // 006E3200 mov dword ptr [esp+0x60], 0x00
    CallAt(c, 0x0011EB50, 0x006E320D);  // 006E3208 call 0x0011EB50
    Push(c, 0x0u);  // 006E320D push 0x00
    Push(c, 0x0u);  // 006E320F push 0x00
    c.eax = c.esp + 0x20u;  // 006E3211 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006E3215 push eax
    c.ecx = c.esp + 0x20u;  // 006E3216 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006E321A push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 006E321B mov byte ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221D0u), 0x006E3226);  // 006E3220 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006E3226 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006E3229 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 006E322D mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 006E3231 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x006E323B);  // 006E3236 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006E323B or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 006E323E lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebp);  // 006E3242 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x006E324B);  // 006E3246 call 0x0011D640
    Push(c, 0x7F82B4u);  // 006E324B push 0x7F82B4
    c.ecx = c.esp + 0x20u;  // 006E3250 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E3259);  // 006E3254 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006E3259 push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 006E325E lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, 0x2u);  // 006E3262 mov dword ptr [esp+0x60], 0x02
    CallAt(c, 0x0011EB50, 0x006E326F);  // 006E326A call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 006E326F mov bl, 0x03
    Push(c, 0x7F82ACu);  // 006E3271 push 0x7F82AC
    c.ecx = c.esp + 0x1Cu;  // 006E3276 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 006E327A mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011EB50, 0x006E3283);  // 006E327E call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 006E3283 mov edx, [esp+0x10]
    Push(c, c.edx);  // 006E3287 push edx
    c.eax = c.esp + 0x40u;  // 006E3288 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006E328C push eax
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 006E328D mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x922AF8u), 0x006E3298);  // 006E3292 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 006E3298 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006E329A mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E329E mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 006E32A1 mov ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edx);  // 006E32A5 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006E32A9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006E32AC push ecx
    c.edx = c.esp + 0x54u;  // 006E32AD lea edx, [esp+0x54]
    Push(c, c.edx);  // 006E32B1 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 006E32B2 mov [esp+0x3C], eax
    CallAt(c, R32(0x922AF0u), 0x006E32BC);  // 006E32B6 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 006E32BC mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006E32BE mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E32C2 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 006E32C5 mov ecx, [0x00921FDC]
    W32(c.esp + 0x44u, c.edx);  // 006E32CB mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006E32CF mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 006E32D2 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0xA54u);  // 006E32D6 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 006E32DC push eax
    c.edx = c.esp + 0x38u;  // 006E32DD lea edx, [esp+0x38]
    Push(c, c.edx);  // 006E32E1 push edx
    c.eax = c.esp + 0x48u;  // 006E32E2 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006E32E6 push eax
    c.ecx = c.esp + 0x38u;  // 006E32E7 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006E32EB push ecx
    c.edx = c.esp + 0x34u;  // 006E32EC lea edx, [esp+0x34]
    Push(c, c.edx);  // 006E32F0 push edx
    c.eax = c.esp + 0x3Cu;  // 006E32F1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006E32F5 push eax
    CallAt(c, R32(0x9222FCu), 0x006E32FC);  // 006E32F6 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 006E32FC add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006E32FF lea ecx, [esp+0x18]
    c.esi = c.eax;  // 006E3303 mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006E3305 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006E330E);  // 006E3309 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E330E lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 006E3312 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x006E331C);  // 006E3317 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006E331C lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebp);  // 006E3320 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x006E3329);  // 006E3324 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006E3329 mov ecx, [0x00921FDC]
    Push(c, 0x81A20Cu);  // 006E332F push 0x81A20C
    c.ecx = c.ecx + 0x480u;  // 006E3334 add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x006E333F);  // 006E333A call 0x0011DD20
    Push(c, c.ecx);  // 006E333F push ecx
    c.eax = c.esp;  // 006E3340 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006E3342 mov [esp+0x20], esp
    Push(c, c.ecx);  // 006E3346 push ecx
    W32(c.eax, 0x0u);  // 006E3347 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006E334D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006E334F mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006E3353 mov [eax], esi
    CallAt(c, 0x00155E50, 0x006E335A);  // 006E3355 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006E335A add esp, 0x08
    Push(c, 0x81A67Cu);  // 006E335D push 0x81A67C
    c.ecx = c.esp + 0x20u;  // 006E3362 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E336B);  // 006E3366 call 0x0011EB50
    Push(c, 0x0u);  // 006E336B push 0x00
    Push(c, 0x0u);  // 006E336D push 0x00
    Push(c, 0x0u);  // 006E336F push 0x00
    c.ecx = c.esp + 0x28u;  // 006E3371 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E3375 push ecx
    Push(c, c.esi);  // 006E3376 push esi
    W32(c.esp + 0x70u, 0x5u);  // 006E3377 mov dword ptr [esp+0x70], 0x05
    CallAt(c, R32(0x9221DCu), 0x006E3385);  // 006E337F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E3385 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006E3388 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebp);  // 006E338C mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x006E3395);  // 006E3390 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006E3395 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006E339F);  // 006E339A call 0x0011E4F0
    c.edx = c.esp + 0x14u;  // 006E339F lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E33A3 push edx
    Push(c, c.esi);  // 006E33A4 push esi
    CallAt(c, R32(0x92287Cu), 0x006E33AB);  // 006E33A5 call [0x0092287C]
    Push(c, c.esi);  // 006E33AB push esi
    CallAt(c, R32(0x922880u), 0x006E33B2);  // 006E33AC call [0x00922880]
    c.esp = c.esp + 0x10u;  // 006E33B2 add esp, 0x10
    Push(c, 0x81A664u);  // 006E33B5 push 0x81A664
    c.ecx = c.esp + 0x20u;  // 006E33BA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E33C3);  // 006E33BE call 0x0011EB50
    Push(c, c.ecx);  // 006E33C3 push ecx
    c.eax = c.esp + 0x20u;  // 006E33C4 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 006E33C8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E33CA mov [esp+0x1C], esp
    Push(c, c.eax);  // 006E33CE push eax
    W32(c.esp + 0x64u, 0x6u);  // 006E33CF mov dword ptr [esp+0x64], 0x06
    CallAt(c, 0x0011D5E0, 0x006E33DC);  // 006E33D7 call 0x0011D5E0
    Push(c, c.esi);  // 006E33DC push esi
    CallAt(c, R32(0x922B54u), 0x006E33E3);  // 006E33DD call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006E33E3 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006E33E6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebp);  // 006E33EA mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x006E33F3);  // 006E33EE call 0x0011D640
    Push(c, 0x3FD9999Au);  // 006E33F3 push 0x3FD9999A
    CallAt(c, 0x0011E4F0, 0x006E33FD);  // 006E33F8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E33FD add esp, 0x04
    Push(c, 0x7F82B4u);  // 006E3400 push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 006E3405 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006E340E);  // 006E3409 call 0x0011EB50
    W32(c.esp + 0x5Cu, 0x7u);  // 006E340E mov dword ptr [esp+0x5C], 0x07
    Push(c, 0x7F82B4u);  // 006E3416 push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 006E341B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E3424);  // 006E341F call 0x0011EB50
    SetLow8(c.ebx, 0x8u);  // 006E3424 mov bl, 0x08
    Push(c, 0x7F82ACu);  // 006E3426 push 0x7F82AC
    c.ecx = c.esp + 0x20u;  // 006E342B lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 006E342F mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011EB50, 0x006E3438);  // 006E3433 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 006E3438 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E343C push ecx
    c.edx = c.esp + 0x4Cu;  // 006E343D lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006E3441 push edx
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006E3442 mov byte ptr [esp+0x64], 0x09
    CallAt(c, R32(0x922AF8u), 0x006E344D);  // 006E3447 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 006E344D mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 006E344F mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E3453 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 006E3456 mov ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edx);  // 006E345A mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006E345E mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006E3461 push ecx
    c.edx = c.esp + 0x48u;  // 006E3462 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006E3466 push edx
    W32(c.esp + 0x48u, c.eax);  // 006E3467 mov [esp+0x48], eax
    CallAt(c, R32(0x922AF0u), 0x006E3471);  // 006E346B call [0x00922AF0]
    c.ecx = R32(c.eax);  // 006E3471 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 006E3473 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E3477 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 006E347A mov ecx, [0x00921FDC]
    W32(c.esp + 0x38u, c.edx);  // 006E3480 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 006E3484 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.eax);  // 006E3487 mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0xA54u);  // 006E348B mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 006E3491 push eax
    c.edx = c.esp + 0x44u;  // 006E3492 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006E3496 push edx
    c.eax = c.esp + 0x3Cu;  // 006E3497 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006E349B push eax
    c.ecx = c.esp + 0x30u;  // 006E349C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006E34A0 push ecx
    c.edx = c.esp + 0x38u;  // 006E34A1 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006E34A5 push edx
    c.eax = c.esp + 0x40u;  // 006E34A6 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006E34AA push eax
    CallAt(c, R32(0x9222FCu), 0x006E34B1);  // 006E34AB call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 006E34B1 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 006E34B4 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 006E34B8 mov edi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006E34BA mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006E34C3);  // 006E34BE call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006E34C3 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 006E34C7 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011D640, 0x006E34D1);  // 006E34CC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E34D1 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebp);  // 006E34D5 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x006E34DE);  // 006E34D9 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006E34DE mov ecx, [0x00921FDC]
    Push(c, 0x81A20Cu);  // 006E34E4 push 0x81A20C
    c.ecx = c.ecx + 0x480u;  // 006E34E9 add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x006E34F4);  // 006E34EF call 0x0011DD20
    Push(c, c.ecx);  // 006E34F4 push ecx
    c.eax = c.esp;  // 006E34F5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006E34F7 mov [esp+0x20], esp
    Push(c, c.ecx);  // 006E34FB push ecx
    W32(c.eax, 0x0u);  // 006E34FC mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006E3502 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006E3504 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006E3508 mov [eax], edi
    CallAt(c, 0x00155E50, 0x006E350F);  // 006E350A call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006E350F add esp, 0x08
    Push(c, 0x81ABB8u);  // 006E3512 push 0x81ABB8
    c.ecx = c.esp + 0x20u;  // 006E3517 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E3520);  // 006E351B call 0x0011EB50
    Push(c, 0x0u);  // 006E3520 push 0x00
    Push(c, 0x0u);  // 006E3522 push 0x00
    Push(c, 0x0u);  // 006E3524 push 0x00
    c.ecx = c.esp + 0x28u;  // 006E3526 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E352A push ecx
    W32(c.esp + 0x6Cu, 0xAu);  // 006E352B mov dword ptr [esp+0x6C], 0x0A
    Push(c, c.edi);  // 006E3533 push edi
    CallAt(c, R32(0x9221DCu), 0x006E353A);  // 006E3534 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E353A add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006E353D lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebp);  // 006E3541 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x006E354A);  // 006E3545 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006E354A push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006E3554);  // 006E354F call 0x0011E4F0
    c.edx = c.esp + 0x14u;  // 006E3554 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E3558 push edx
    Push(c, c.edi);  // 006E3559 push edi
    CallAt(c, R32(0x92287Cu), 0x006E3560);  // 006E355A call [0x0092287C]
    Push(c, c.edi);  // 006E3560 push edi
    CallAt(c, R32(0x922880u), 0x006E3567);  // 006E3561 call [0x00922880]
    c.esp = c.esp + 0x10u;  // 006E3567 add esp, 0x10
    Push(c, 0x81ABA0u);  // 006E356A push 0x81ABA0
    c.ecx = c.esp + 0x20u;  // 006E356F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E3578);  // 006E3573 call 0x0011EB50
    Push(c, c.ecx);  // 006E3578 push ecx
    c.eax = c.esp + 0x20u;  // 006E3579 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 006E357D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E357F mov [esp+0x1C], esp
    Push(c, c.eax);  // 006E3583 push eax
    W32(c.esp + 0x64u, 0xBu);  // 006E3584 mov dword ptr [esp+0x64], 0x0B
    CallAt(c, 0x0011D5E0, 0x006E3591);  // 006E358C call 0x0011D5E0
    Push(c, c.edi);  // 006E3591 push edi
    CallAt(c, R32(0x922B54u), 0x006E3598);  // 006E3592 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006E3598 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006E359B lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebp);  // 006E359F mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x006E35A8);  // 006E35A3 call 0x0011D640
    Push(c, 0x3F800000u);  // 006E35A8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006E35B2);  // 006E35AD call 0x0011E4F0
    Push(c, 0x10u);  // 006E35B2 push 0x10
    CallAt(c, R32(0x922928u), 0x006E35BA);  // 006E35B4 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006E35BA add esp, 0x08
    ua = c.eax;
    c.ebx = 0x132280u;  // 006E35BF mov ebx, 0x132280
    if (ua != 0) {  // 006E35C4 jz 0x006E35D8
        W32(c.eax, 0x7F4ADCu);  // 006E35C6 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, c.ebx);  // 006E35CC mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 006E35CF mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006E35D2 mov byte ptr [eax+0x0C], 0x01
        goto loc_006E35DA;  // 006E35D6 jmp 0x006E35DA
    }
    c.eax = 0u;  // 006E35D8 xor eax, eax
loc_006E35DA:
    Push(c, 0x0u);  // 006E35DA push 0x00
    Push(c, c.eax);  // 006E35DC push eax
    Push(c, c.esi);  // 006E35DD push esi
    Push(c, 0x0u);  // 006E35DE push 0x00
    Push(c, 0x0u);  // 006E35E0 push 0x00
    Push(c, 0x0u);  // 006E35E2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E35EA);  // 006E35E4 call [0x0092216C]
    Push(c, 0x10u);  // 006E35EA push 0x10
    CallAt(c, R32(0x922928u), 0x006E35F2);  // 006E35EC call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006E35F2 add esp, 0x1C
    if (c.eax != 0) {  // 006E35F7 jz 0x006E360B
        W32(c.eax, 0x7F4ADCu);  // 006E35F9 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, c.ebx);  // 006E35FF mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 006E3602 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006E3605 mov byte ptr [eax+0x0C], 0x01
        goto loc_006E360D;  // 006E3609 jmp 0x006E360D
    }
    c.eax = 0u;  // 006E360B xor eax, eax
loc_006E360D:
    Push(c, 0x0u);  // 006E360D push 0x00
    Push(c, c.eax);  // 006E360F push eax
    Push(c, c.edi);  // 006E3610 push edi
    Push(c, 0x0u);  // 006E3611 push 0x00
    Push(c, 0x0u);  // 006E3613 push 0x00
    Push(c, 0x0u);  // 006E3615 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E361D);  // 006E3617 call [0x0092216C]
    Push(c, 0x40400000u);  // 006E361D push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006E3627);  // 006E3622 call 0x0011E4F0
    Push(c, c.esi);  // 006E3627 push esi
    CallAt(c, R32(0x922214u), 0x006E362E);  // 006E3628 call [0x00922214]
    c.esp = c.esp + 0x20u;  // 006E362E add esp, 0x20
    if (c.eax != 0) {  // 006E3633 jz 0x006E3651
        c.ecx = c.esp + 0x1Cu;  // 006E3635 lea ecx, [esp+0x1C]
        Push(c, 0x819AE4u);  // 006E3639 push 0x819AE4
        Push(c, c.ecx);  // 006E363E push ecx
        CallAt(c, 0x0011D890, 0x006E3644);  // 006E363F call 0x0011D890
        c.edx = R32(c.eax);  // 006E3644 mov edx, [eax]
        Push(c, c.edx);  // 006E3646 push edx
        Push(c, c.esi);  // 006E3647 push esi
        CallAt(c, R32(0x9221A4u), 0x006E364E);  // 006E3648 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 006E364E add esp, 0x10
    }
    Push(c, c.esi);  // 006E3651 push esi
    CallAt(c, R32(0x922214u), 0x006E3658);  // 006E3652 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3658 add esp, 0x04
    if (c.eax != 0) {  // 006E365D jz 0x006E367B
        c.eax = c.esp + 0x20u;  // 006E365F lea eax, [esp+0x20]
        Push(c, 0x819AE4u);  // 006E3663 push 0x819AE4
        Push(c, c.eax);  // 006E3668 push eax
        CallAt(c, 0x0011D890, 0x006E366E);  // 006E3669 call 0x0011D890
        c.ecx = R32(c.eax);  // 006E366E mov ecx, [eax]
        Push(c, c.ecx);  // 006E3670 push ecx
        Push(c, c.edi);  // 006E3671 push edi
        CallAt(c, R32(0x9221A4u), 0x006E3678);  // 006E3672 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 006E3678 add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x54u);  // 006E367B mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 006E367F pop edi
    c.esi = Pop(c);  // 006E3680 pop esi
    c.ebp = Pop(c);  // 006E3681 pop ebp
    W32(c.fs_base, c.ecx);  // 006E3682 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E3689 pop ebx
    c.esp = c.esp + 0x50u;  // 006E368A add esp, 0x50
    return Ret(c);  // 006E368D ret
}

// BroLvl_mons1_FlakDeath_WaitFramesLoop_6F3730 (006F3730): the texts flak88_d1, vehicle_explode; calls Scr_WaitFrames, ScrField_5E241A2A_IsDefined_MONS1, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Mission_Call128430_Undef, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221A4, 0x922210, 0x922E0C, 0x922B94, 0x92250C, 0x922B20, 0x922280, 0x922B90, 0x922558, 0x922548, 0x9221DC, 0x922444; a loop; an SEH frame
void BroLvl_mons1_FlakDeath_WaitFramesLoop_6F3730(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F3730 push 0xFFFFFFFF
    Push(c, 0x361774u);  // 006F3732 push 0x361774
    c.eax = R32(c.fs_base);  // 006F3737 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F373D push eax
    W32(c.fs_base, c.esp);  // 006F373E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 006F3745 sub esp, 0x6C
    Push(c, c.ebx);  // 006F3748 push ebx
    c.ebx = R32(c.esp + 0x80u);  // 006F3749 mov ebx, [esp+0x80]
    Push(c, c.ebp);  // 006F3750 push ebp
    Push(c, c.esi);  // 006F3751 push esi
    Push(c, c.edi);  // 006F3752 push edi
    Push(c, 0xA79D83C5u);  // 006F3753 push 0xA79D83C5
    Push(c, c.ebx);  // 006F3758 push ebx
    CallAt(c, R32(0x9221A4u), 0x006F375F);  // 006F3759 call [0x009221A4]
    Push(c, 0x0u);  // 006F375F push 0x00
    CallAt(c, 0x0011E540, 0x006F3766);  // 006F3761 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 006F3766 add esp, 0x08
    c.eax = c.esp;  // 006F3769 mov eax, esp
    W32(c.esp + 0x90u, c.esp);  // 006F376B mov [esp+0x90], esp
    c.esi = c.esp + 0x90u;  // 006F3772 lea esi, [esp+0x90]
    W32(c.eax, c.ebx);  // 006F3779 mov [eax], ebx
    CallAt(c, 0x006F3220, 0x006F3780);  // 006F377B call 0x006F3220
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006F3780 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006F3782 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006F3A8A;  // 006F3787 jz 0x006F3A8A
    LoadSS(c, 0, R32(0x922EB8u));  // 006F378D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006F3795 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006F379B movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006F37A1 movss [esp+0x18], xmm0
    c.ebp = 0u;  // 006F37A7 xor ebp, ebp
    c.esi = 0x1u;  // 006F37A9 mov esi, 0x01
    c.edi = c.edi;  // 006F37AE mov edi, edi
loc_006F37B0:
    Push(c, c.ebx);  // 006F37B0 push ebx
    CallAt(c, 0x0011DB20, 0x006F37B6);  // 006F37B1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F37B6 add esp, 0x04
    if (c.eax == 0) {  // 006F37BB jnz 0x006F37C2
        c.eax = 0x922E94u;  // 006F37BD mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006F37C2 push 0x5E241A2A
    c.ecx = c.eax;  // 006F37C7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F37CE);  // 006F37C9 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006F37CE mov eax, [eax+0x08]
    c.edx = 0u;  // 006F37D1 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006F37D3 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006F37D8 setl dl
    c.eax = c.edx;  // 006F37DB mov eax, edx
    if (c.eax == 0) goto loc_006F3A8A;  // 006F37DF jz 0x006F3A8A
    Push(c, c.ebx);  // 006F37E5 push ebx
    CallAt(c, 0x0011DB20, 0x006F37EB);  // 006F37E6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F37EB add esp, 0x04
    if (c.eax == 0) {  // 006F37F0 jnz 0x006F37F7
        c.eax = 0x922E94u;  // 006F37F2 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006F37F7 push 0x5E241A2A
    c.ecx = c.eax;  // 006F37FC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F3803);  // 006F37FE call 0x0045CD50
    c.edi = c.eax;  // 006F3803 mov edi, eax
    c.ecx = R32(c.edi + 0x8u);  // 006F3805 mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 006F3808 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006F380D jb 0x006F381B
        c.eax = c.esi + 0x3u;  // 006F380F lea eax, [esi+0x03]
        Push(c, c.eax);  // 006F3812 push eax
        Push(c, c.esi);  // 006F3813 push esi
        c.ecx = c.edi;  // 006F3814 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006F381B);  // 006F3816 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006F381B mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 006F381D add eax, ebp
    c.eax = R32(c.eax);  // 006F381F mov eax, [eax]
    Push(c, c.eax);  // 006F3821 push eax
    CallAt(c, R32(0x922210u), 0x006F3828);  // 006F3822 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F3828 add esp, 0x04
    if (c.eax != 0) {  // 006F382D jz 0x006F3A81
        Push(c, c.ebx);  // 006F3833 push ebx
        CallAt(c, 0x0011DB20, 0x006F3839);  // 006F3834 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006F3839 add esp, 0x04
        if (c.eax == 0) {  // 006F383E jnz 0x006F3845
            c.eax = 0x922E94u;  // 006F3840 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006F3845 push 0x5E241A2A
        c.ecx = c.eax;  // 006F384A mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006F3851);  // 006F384C call 0x0045CD50
        c.edi = c.eax;  // 006F3851 mov edi, eax
        c.ecx = R32(c.edi + 0x8u);  // 006F3853 mov ecx, [edi+0x08]
        c.eax = c.esi - 0x1u;  // 006F3856 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006F385B jb 0x006F3869
            c.ecx = c.esi + 0x3u;  // 006F385D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006F3860 push ecx
            Push(c, c.esi);  // 006F3861 push esi
            c.ecx = c.edi;  // 006F3862 mov ecx, edi
            CallAt(c, 0x00015A90, 0x006F3869);  // 006F3864 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 006F3869 mov eax, [edi]
        c.edx = R32(c.eax + c.ebp * 1);  // 006F386B mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 006F386E add eax, ebp
        Push(c, 0x0u);  // 006F3870 push 0x00
        Push(c, c.edx);  // 006F3872 push edx
        CallAt(c, R32(0x922E0Cu), 0x006F3879);  // 006F3873 call [0x00922E0C]
        Push(c, c.ebx);  // 006F3879 push ebx
        CallAt(c, 0x0011DB20, 0x006F387F);  // 006F387A call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 006F387F add esp, 0x0C
        if (c.eax == 0) {  // 006F3884 jnz 0x006F388B
            c.eax = 0x922E94u;  // 006F3886 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006F388B push 0x5E241A2A
        c.ecx = c.eax;  // 006F3890 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006F3897);  // 006F3892 call 0x0045CD50
        c.edi = c.eax;  // 006F3897 mov edi, eax
        c.ecx = R32(c.edi + 0x8u);  // 006F3899 mov ecx, [edi+0x08]
        c.eax = c.esi - 0x1u;  // 006F389C lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006F38A1 jb 0x006F38AF
            c.eax = c.esi + 0x3u;  // 006F38A3 lea eax, [esi+0x03]
            Push(c, c.eax);  // 006F38A6 push eax
            Push(c, c.esi);  // 006F38A7 push esi
            c.ecx = c.edi;  // 006F38A8 mov ecx, edi
            CallAt(c, 0x00015A90, 0x006F38AF);  // 006F38AA call 0x00015A90
        }
        c.eax = R32(c.edi);  // 006F38AF mov eax, [edi]
        c.ecx = R32(c.eax + c.ebp * 1);  // 006F38B1 mov ecx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 006F38B4 add eax, ebp
        Push(c, 0x19u);  // 006F38B6 push 0x19
        Push(c, c.ecx);  // 006F38B8 push ecx
        CallAt(c, R32(0x922B94u), 0x006F38BF);  // 006F38B9 call [0x00922B94]
        Push(c, c.ebx);  // 006F38BF push ebx
        CallAt(c, 0x0011DB20, 0x006F38C5);  // 006F38C0 call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 006F38C5 add esp, 0x0C
        if (c.eax == 0) {  // 006F38CA jnz 0x006F38D1
            c.eax = 0x922E94u;  // 006F38CC mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006F38D1 push 0x5E241A2A
        c.ecx = c.eax;  // 006F38D6 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006F38DD);  // 006F38D8 call 0x0045CD50
        c.edi = c.eax;  // 006F38DD mov edi, eax
        c.ecx = R32(c.edi + 0x8u);  // 006F38DF mov ecx, [edi+0x08]
        c.eax = c.esi - 0x1u;  // 006F38E2 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006F38E7 jb 0x006F38F5
            c.edx = c.esi + 0x3u;  // 006F38E9 lea edx, [esi+0x03]
            Push(c, c.edx);  // 006F38EC push edx
            Push(c, c.esi);  // 006F38ED push esi
            c.ecx = c.edi;  // 006F38EE mov ecx, edi
            CallAt(c, 0x00015A90, 0x006F38F5);  // 006F38F0 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 006F38F5 mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 006F38F7 add eax, ebp
        c.eax = R32(c.eax);  // 006F38F9 mov eax, [eax]
        Push(c, c.eax);  // 006F38FB push eax
        CallAt(c, R32(0x92250Cu), 0x006F3902);  // 006F38FC call [0x0092250C]
        c.eax = c.esp + 0x5Cu;  // 006F3902 lea eax, [esp+0x5C]
        Push(c, c.ebx);  // 006F3906 push ebx
        Push(c, c.eax);  // 006F3907 push eax
        CallAt(c, R32(0x922B20u), 0x006F390E);  // 006F3908 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006F390E mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 006F3910 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 006F3913 mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006F3916 push ebx
        W32(c.esp + 0x38u, c.ecx);  // 006F3917 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 006F391B mov [esp+0x3C], edx
        W32(c.esp + 0x40u, c.eax);  // 006F391F mov [esp+0x40], eax
        CallAt(c, 0x0011DB20, 0x006F3928);  // 006F3923 call 0x0011DB20
        c.esp = c.esp + 0x10u;  // 006F3928 add esp, 0x10
        if (c.eax == 0) {  // 006F392D jnz 0x006F3934
            c.eax = 0x922E94u;  // 006F392F mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006F3934 push 0x5E241A2A
        c.ecx = c.eax;  // 006F3939 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006F3940);  // 006F393B call 0x0045CD50
        c.edi = c.eax;  // 006F3940 mov edi, eax
        c.ecx = R32(c.edi + 0x8u);  // 006F3942 mov ecx, [edi+0x08]
        c.eax = c.esi - 0x1u;  // 006F3945 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006F394A jb 0x006F3958
            c.ecx = c.esi + 0x3u;  // 006F394C lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006F394F push ecx
            Push(c, c.esi);  // 006F3950 push esi
            c.ecx = c.edi;  // 006F3951 mov ecx, edi
            CallAt(c, 0x00015A90, 0x006F3958);  // 006F3953 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 006F3958 mov eax, [edi]
        c.edx = R32(c.eax + c.ebp * 1);  // 006F395A mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 006F395D add eax, ebp
        Push(c, c.edx);  // 006F395F push edx
        c.eax = c.esp + 0x68u;  // 006F3960 lea eax, [esp+0x68]
        Push(c, c.eax);  // 006F3964 push eax
        CallAt(c, R32(0x922B20u), 0x006F396B);  // 006F3965 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006F396B mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 006F396D mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 006F3970 mov eax, [eax+0x08]
        W32(c.esp + 0x24u, c.ecx);  // 006F3973 mov [esp+0x24], ecx
        LoadSS(c, 2, R32(c.esp + 0x24u));  // 006F3977 movss xmm2, dword ptr [esp+0x24]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 006F397D subss xmm2, [esp+0x30]
        W32(c.esp + 0x28u, c.edx);  // 006F3983 mov [esp+0x28], edx
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 006F3987 movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 006F398D subss xmm1, [esp+0x34]
        W32(c.esp + 0x2Cu, c.eax);  // 006F3993 mov [esp+0x2C], eax
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 006F3997 movss xmm0, dword ptr [esp+0x2C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 006F399D subss xmm0, [esp+0x38]
        W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 006F39A3 movss [esp+0x3C], xmm2
        c.ecx = R32(c.esp + 0x3Cu);  // 006F39A9 mov ecx, [esp+0x3C]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006F39AD movss [esp+0x44], xmm0
        c.eax = R32(c.esp + 0x44u);  // 006F39B3 mov eax, [esp+0x44]
        c.xmm[0] = X86Xmm{};  // 006F39B7 xorps xmm0, xmm0
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 006F39BA movss [esp+0x40], xmm1
        c.edx = R32(c.esp + 0x40u);  // 006F39C0 mov edx, [esp+0x40]
        W32(c.esp + 0x18u, c.ecx);  // 006F39C4 mov [esp+0x18], ecx
        c.ecx = c.esp + 0x18u;  // 006F39C8 lea ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.edx);  // 006F39CC mov [esp+0x1C], edx
        W32(c.esp + 0x20u, c.eax);  // 006F39D0 mov [esp+0x20], eax
        Push(c, c.ecx);  // 006F39D4 push ecx
        c.edx = c.esp + 0x4Cu;  // 006F39D5 lea edx, [esp+0x4C]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006F39D9 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 006F39DF movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 006F39E7 push edx
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006F39E8 movss [esp+0x50], xmm0
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006F39EE movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006F39F4 movss [esp+0x58], xmm0
        CallAt(c, R32(0x922280u), 0x006F3A00);  // 006F39FA call [0x00922280]
        LoadSS(c, 0, R32(0x7F6180u));  // 006F3A00 movss xmm0, dword ptr [0x007F6180]
        c.esp = c.esp + 0xCu;  // 006F3A08 add esp, 0x0C
        c.eax = c.esp;  // 006F3A0B mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 006F3A0D movss [eax], xmm0
        c.ecx = R32(c.esp + 0x14u);  // 006F3A11 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x18u);  // 006F3A15 mov edx, [esp+0x18]
        W32(c.esp + 0x90u, c.esp);  // 006F3A19 mov [esp+0x90], esp
        c.esp = c.esp - 0xCu;  // 006F3A20 sub esp, 0x0C
        c.eax = c.esp;  // 006F3A23 mov eax, esp
        W32(c.eax, c.ecx);  // 006F3A25 mov [eax], ecx
        c.ecx = R32(c.esp + 0x28u);  // 006F3A27 mov ecx, [esp+0x28]
        W32(c.eax + 0x4u, c.edx);  // 006F3A2B mov [eax+0x04], edx
        Push(c, c.ebx);  // 006F3A2E push ebx
        W32(c.eax + 0x8u, c.ecx);  // 006F3A2F mov [eax+0x08], ecx
        CallAt(c, 0x0011DB20, 0x006F3A37);  // 006F3A32 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006F3A37 add esp, 0x04
        if (c.eax == 0) {  // 006F3A3C jnz 0x006F3A43
            c.eax = 0x922E94u;  // 006F3A3E mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006F3A43 push 0x5E241A2A
        c.ecx = c.eax;  // 006F3A48 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006F3A4F);  // 006F3A4A call 0x0045CD50
        c.edi = c.eax;  // 006F3A4F mov edi, eax
        c.ecx = R32(c.edi + 0x8u);  // 006F3A51 mov ecx, [edi+0x08]
        c.eax = c.esi - 0x1u;  // 006F3A54 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006F3A59 jb 0x006F3A67
            c.edx = c.esi + 0x3u;  // 006F3A5B lea edx, [esi+0x03]
            Push(c, c.edx);  // 006F3A5E push edx
            Push(c, c.esi);  // 006F3A5F push esi
            c.ecx = c.edi;  // 006F3A60 mov ecx, edi
            CallAt(c, 0x00015A90, 0x006F3A67);  // 006F3A62 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 006F3A67 mov eax, [edi]
        Push(c, c.ecx);  // 006F3A69 push ecx
        c.eax = c.eax + c.ebp;  // 006F3A6A add eax, ebp
        c.eax = R32(c.eax);  // 006F3A6C mov eax, [eax]
        c.ecx = c.esp;  // 006F3A6E mov ecx, esp
        W32(c.esp + 0xA0u, c.esp);  // 006F3A70 mov [esp+0xA0], esp
        W32(c.ecx, c.eax);  // 006F3A77 mov [ecx], eax
        CallAt(c, 0x00132B40, 0x006F3A7E);  // 006F3A79 call 0x00132B40
        c.esp = c.esp + 0x14u;  // 006F3A7E add esp, 0x14
    }
    c.esi = c.esi + 1u;  // 006F3A81 inc esi
    c.ebp = c.ebp + 0x4u;  // 006F3A82 add ebp, 0x04
    goto loc_006F37B0;  // 006F3A85 jmp 0x006F37B0
loc_006F3A8A:
    c.ecx = c.esp + 0x64u;  // 006F3A8A lea ecx, [esp+0x64]
    Push(c, c.ebx);  // 006F3A8E push ebx
    Push(c, c.ecx);  // 006F3A8F push ecx
    CallAt(c, R32(0x922B20u), 0x006F3A96);  // 006F3A90 call [0x00922B20]
    c.edx = R32(c.eax);  // 006F3A96 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 006F3A98 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 006F3A9C mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 006F3A9F mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006F3AA3 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 006F3AA6 push ebx
    W32(c.esp + 0x54u, c.edx);  // 006F3AA7 mov [esp+0x54], edx
    CallAt(c, R32(0x922B90u), 0x006F3AB1);  // 006F3AAB call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 006F3AB1 add eax, 0x32
    W32(c.esp + 0x98u, c.eax);  // 006F3AB4 mov [esp+0x98], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x98u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006F3ABB fild [esp+0x98]
    c.eax = c.esp + 0x4Cu;  // 006F3AC2 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006F3AC6 push eax
    FstpF(c, c.esp + 0x9Cu);  // 006F3AC7 fstp [esp+0x9C]
    c.ecx = R32(c.esp + 0x9Cu);  // 006F3ACE mov ecx, [esp+0x9C]
    Push(c, c.ecx);  // 006F3AD5 push ecx
    Push(c, c.ebx);  // 006F3AD6 push ebx
    CallAt(c, R32(0x922558u), 0x006F3ADD);  // 006F3AD7 call [0x00922558]
    c.esp = c.esp + 0x18u;  // 006F3ADD add esp, 0x18
    Push(c, 0x7FDE28u);  // 006F3AE0 push 0x7FDE28
    c.ecx = c.esp + 0x90u;  // 006F3AE5 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x006F3AF1);  // 006F3AEC call 0x0011EB50
    Push(c, 0x0u);  // 006F3AF1 push 0x00
    c.edx = c.esp + 0x90u;  // 006F3AF3 lea edx, [esp+0x90]
    Push(c, c.edx);  // 006F3AFA push edx
    Push(c, c.ebx);  // 006F3AFB push ebx
    W32(c.esp + 0x90u, 0x0u);  // 006F3AFC mov dword ptr [esp+0x90], 0x00
    CallAt(c, R32(0x922548u), 0x006F3B0D);  // 006F3B07 call [0x00922548]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006F3B0D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 006F3B10 add esp, 0x0C
    c.ecx = c.esp + 0x8Cu;  // 006F3B13 lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, c.esi);  // 006F3B1A mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006F3B26);  // 006F3B21 call 0x0011D640
    Push(c, 0x7F4E40u);  // 006F3B26 push 0x7F4E40
    c.ecx = c.esp + 0x90u;  // 006F3B2B lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x006F3B37);  // 006F3B32 call 0x0011EB50
    Push(c, 0x0u);  // 006F3B37 push 0x00
    Push(c, 0x0u);  // 006F3B39 push 0x00
    Push(c, 0x0u);  // 006F3B3B push 0x00
    c.eax = c.esp + 0x98u;  // 006F3B3D lea eax, [esp+0x98]
    Push(c, c.eax);  // 006F3B44 push eax
    Push(c, c.ebx);  // 006F3B45 push ebx
    W32(c.esp + 0x98u, 0x1u);  // 006F3B46 mov dword ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221DCu), 0x006F3B57);  // 006F3B51 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006F3B57 add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 006F3B5A lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, c.esi);  // 006F3B61 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006F3B6D);  // 006F3B68 call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 006F3B6D lea ecx, [esp+0x70]
    Push(c, c.ebx);  // 006F3B71 push ebx
    Push(c, c.ecx);  // 006F3B72 push ecx
    CallAt(c, R32(0x922B20u), 0x006F3B79);  // 006F3B73 call [0x00922B20]
    c.edx = R32(c.eax);  // 006F3B79 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 006F3B7B mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 006F3B7F mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 006F3B82 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 006F3B86 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 006F3B89 push 0x44834000
    c.eax = c.esp + 0x58u;  // 006F3B8E lea eax, [esp+0x58]
    Push(c, c.eax);  // 006F3B92 push eax
    Push(c, 0x40400000u);  // 006F3B93 push 0x40400000
    Push(c, 0x3E800000u);  // 006F3B98 push 0x3E800000
    W32(c.esp + 0x6Cu, c.edx);  // 006F3B9D mov [esp+0x6C], edx
    CallAt(c, R32(0x922444u), 0x006F3BA7);  // 006F3BA1 call [0x00922444]
    c.ecx = R32(c.esp + 0x94u);  // 006F3BA7 mov ecx, [esp+0x94]
    c.esp = c.esp + 0x18u;  // 006F3BAE add esp, 0x18
    c.edi = Pop(c);  // 006F3BB1 pop edi
    c.esi = Pop(c);  // 006F3BB2 pop esi
    c.ebp = Pop(c);  // 006F3BB3 pop ebp
    W32(c.fs_base, c.ecx);  // 006F3BB4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F3BBB pop ebx
    c.esp = c.esp + 0x78u;  // 006F3BBC add esp, 0x78
    return Ret(c);  // 006F3BBF ret
}

// BroLvl_mons1_WaitLoop_6F5BD0 (006F5BD0): calls DynArray_Resize, ScrHandle_GetString2B50, ScriptString_Release, ScriptString_EqualsString, ScrHandle_GetString2C18, Scr_Free, Scr_StartThread_ent_str_str_f_f_b_MONS1_73B060, Scr_Wait; the script interface's 0x922928, 0x92216C, 0x9223D4, 0x922210; a loop; an SEH frame
void BroLvl_mons1_WaitLoop_6F5BD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F5BD0 push 0xFFFFFFFF
    Push(c, 0x361A0Bu);  // 006F5BD2 push 0x361A0B
    c.eax = R32(c.fs_base);  // 006F5BD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F5BDD push eax
    W32(c.fs_base, c.esp);  // 006F5BDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006F5BE5 sub esp, 0x28
    Push(c, c.ebx);  // 006F5BE8 push ebx
    Push(c, c.ebp);  // 006F5BE9 push ebp
    Push(c, c.esi);  // 006F5BEA push esi
    c.ebx = 0u;  // 006F5BEB xor ebx, ebx
    Push(c, c.edi);  // 006F5BED push edi
    W32(c.esp + 0x10u, c.ebx);  // 006F5BEE mov [esp+0x10], ebx
    c.eax = R32(0x921FDCu);  // 006F5BF2 mov eax, [0x00921FDC]
    c.edi = R32(c.esp + 0x5Cu);  // 006F5BF7 mov edi, [esp+0x5C]
    W8(c.eax + 0x981u, uint8_t((c.ebx & 0xFF)));  // 006F5BFB mov byte ptr [eax+0x981], bl
    c.ecx = R32(0x921FDCu);  // 006F5C01 mov ecx, [0x00921FDC]
    W32(c.esp + 0x5Cu, c.edi);  // 006F5C07 mov [esp+0x5C], edi
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 006F5C0B movss xmm0, dword ptr [esp+0x5C]
    W8(c.ecx + 0x87Cu, uint8_t((c.ebx & 0xFF)));  // 006F5C11 mov byte ptr [ecx+0x87C], bl
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006F5C1E lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x40u, 0x1u);  // 006F5C22 mov dword ptr [esp+0x40], 0x01
    if (!EvenParity(ua & ub)) goto loc_006F5C78;  // 006F5C2A jnp 0x006F5C78
    c.eax = R32(0x921FDCu);  // 006F5C2C mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006F5C33 jz 0x006F5C3A
        c.eax = c.eax + 0x4u;  // 006F5C35 add eax, 0x04
        goto loc_006F5C3C;  // 006F5C38 jmp 0x006F5C3C
    }
    c.eax = 0u;  // 006F5C3A xor eax, eax
loc_006F5C3C:
    c.esi = R32(c.eax);  // 006F5C3C mov esi, [eax]
    Push(c, 0x10u);  // 006F5C3E push 0x10
    CallAt(c, R32(0x922928u), 0x006F5C46);  // 006F5C40 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F5C46 add esp, 0x04
    if (c.eax != c.ebx) {  // 006F5C4B jz 0x006F5C62
        W32(c.eax, 0x7F4A70u);  // 006F5C4D mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x6DEA10u);  // 006F5C53 mov dword ptr [eax+0x04], 0x6DEA10
        W32(c.eax + 0x8u, c.esi);  // 006F5C5A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 006F5C5D mov [eax+0x0C], edi
        goto loc_006F5C64;  // 006F5C60 jmp 0x006F5C64
    }
    c.eax = 0u;  // 006F5C62 xor eax, eax
loc_006F5C64:
    Push(c, c.ebx);  // 006F5C64 push ebx
    Push(c, c.eax);  // 006F5C65 push eax
    Push(c, c.esi);  // 006F5C66 push esi
    Push(c, c.ebx);  // 006F5C67 push ebx
    Push(c, c.ebx);  // 006F5C68 push ebx
    Push(c, c.ebx);  // 006F5C69 push ebx
    CallAt(c, R32(0x92216Cu), 0x006F5C70);  // 006F5C6A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F5C70 add esp, 0x18
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 006F5C73 mov byte ptr [esp+0x58], 0x01
loc_006F5C78:
    W32(c.esp + 0x20u, c.ebx);  // 006F5C78 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006F5C7C mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006F5C80 mov [esp+0x28], ebx
    c.edx = c.esp + 0x20u;  // 006F5C84 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006F5C88 push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006F5C89 mov byte ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9223D4u), 0x006F5C94);  // 006F5C8E call [0x009223D4]
    c.edx = 0u;  // 006F5C94 xor edx, edx
    c.esp = c.esp + 0x4u;  // 006F5C96 add esp, 0x04
    W32(c.esp + 0x2Cu, c.edx);  // 006F5C99 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.ebx);  // 006F5C9D mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006F5CA1 mov [esp+0x34], ebx
    c.ecx = R32(c.esp + 0x28u);  // 006F5CA5 mov ecx, [esp+0x28]
    c.eax = 0u;  // 006F5CA9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006F5CAD setnle al
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 006F5CB0 mov byte ptr [esp+0x40], 0x03
    if (c.eax == c.ebx) goto loc_006F5F35;  // 006F5CB7 jz 0x006F5F35
    c.edi = 0u;  // 006F5CBD xor edi, edi
    c.esi = 0x1u;  // 006F5CBF mov esi, 0x01
loc_006F5CC4:
    if (R32(c.esp + 0x4Cu) == c.ebx) goto loc_006F5DDD;  // 006F5CC8 jz 0x006F5DDD
    c.ebp = c.esi - 0x1u;  // 006F5CCE lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006F5CD3 jnb 0x006F5CDE
        c.eax = R32(c.esp + 0x20u);  // 006F5CD5 mov eax, [esp+0x20]
        c.ecx = c.edi + c.eax * 1;  // 006F5CD9 lea ecx, [edi+eax*1]
        goto loc_006F5CF3;  // 006F5CDC jmp 0x006F5CF3
    }
    c.ecx = c.esi + 0x3u;  // 006F5CDE lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006F5CE1 push ecx
    Push(c, c.esi);  // 006F5CE2 push esi
    c.ecx = c.esp + 0x28u;  // 006F5CE3 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006F5CEC);  // 006F5CE7 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006F5CEC mov edx, [esp+0x20]
    c.ecx = c.edi + c.edx * 1;  // 006F5CF0 lea ecx, [edi+edx*1]
loc_006F5CF3:
    c.eax = c.esp + 0x5Cu;  // 006F5CF3 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 006F5CF7 push eax
    CallAt(c, 0x00119EF0, 0x006F5CFD);  // 006F5CF8 call 0x00119EF0
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x5Cu;  // 006F5CFF lea ecx, [esp+0x5C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 006F5D03 setz bl
    CallAt(c, 0x0011D640, 0x006F5D0B);  // 006F5D06 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_006F5F0D;  // 006F5D0D jnz 0x006F5F0D
    if (c.ebp < R32(c.esp + 0x28u)) {  // 006F5D17 jnb 0x006F5D21
        c.ecx = R32(c.esp + 0x20u);  // 006F5D19 mov ecx, [esp+0x20]
        c.ecx = c.ecx + c.edi;  // 006F5D1D add ecx, edi
        goto loc_006F5D36;  // 006F5D1F jmp 0x006F5D36
    }
    c.edx = c.esi + 0x3u;  // 006F5D21 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F5D24 push edx
    Push(c, c.esi);  // 006F5D25 push esi
    c.ecx = c.esp + 0x28u;  // 006F5D26 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006F5D2F);  // 006F5D2A call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006F5D2F mov eax, [esp+0x20]
    c.ecx = c.edi + c.eax * 1;  // 006F5D33 lea ecx, [edi+eax*1]
loc_006F5D36:
    c.edx = c.esp + 0x14u;  // 006F5D36 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006F5D3A push edx
    CallAt(c, 0x00119EF0, 0x006F5D40);  // 006F5D3B call 0x00119EF0
    c.ebx = R32(c.esp + 0x10u);  // 006F5D40 mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x4Cu;  // 006F5D44 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006F5D48 push ecx
    c.ebx = c.ebx | 0x1u;  // 006F5D49 or ebx, 0x01
    Push(c, c.eax);  // 006F5D4C push eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 006F5D4D mov byte ptr [esp+0x48], 0x04
    W32(c.esp + 0x18u, c.ebx);  // 006F5D52 mov [esp+0x18], ebx
    CallAt(c, 0x0011D820, 0x006F5D5B);  // 006F5D56 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 006F5D5B add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006F5D9A;  // 006F5D60 jz 0x006F5D9A
    if (c.ebp < R32(c.esp + 0x28u)) {  // 006F5D66 jnb 0x006F5D71
        c.edx = R32(c.esp + 0x20u);  // 006F5D68 mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 006F5D6C lea eax, [edi+edx*1]
        goto loc_006F5D86;  // 006F5D6F jmp 0x006F5D86
    }
    c.eax = c.esi + 0x3u;  // 006F5D71 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F5D74 push eax
    Push(c, c.esi);  // 006F5D75 push esi
    c.ecx = c.esp + 0x28u;  // 006F5D76 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006F5D7F);  // 006F5D7A call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 006F5D7F mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 006F5D83 lea eax, [edi+ecx*1]
loc_006F5D86:
    c.eax = R32(c.eax);  // 006F5D86 mov eax, [eax]
    Push(c, c.eax);  // 006F5D88 push eax
    CallAt(c, R32(0x922210u), 0x006F5D8F);  // 006F5D89 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F5D8F add esp, 0x04
    if (c.eax == 0) goto loc_006F5D9A;  // 006F5D94 jz 0x006F5D9A
    SetLow8(c.ebx, 0x1u);  // 006F5D96 mov bl, 0x01
    goto loc_006F5D9C;  // 006F5D98 jmp 0x006F5D9C
loc_006F5D9A:
    SetLow8(c.ebx, 0u);  // 006F5D9A xor bl, bl
loc_006F5D9C:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x40u, 0x3u);  // 006F5DA1 mov dword ptr [esp+0x40], 0x03
    if ((ua & ub) == 0) goto loc_006F5DBF;  // 006F5DA9 jz 0x006F5DBF
    c.eax = R32(c.esp + 0x10u);  // 006F5DAB mov eax, [esp+0x10]
    c.eax = c.eax & 0xFFFFFFFEu;  // 006F5DAF and eax, 0xFFFFFFFE
    c.ecx = c.esp + 0x14u;  // 006F5DB2 lea ecx, [esp+0x14]
loc_006F5DB6:
    W32(c.esp + 0x10u, c.eax);  // 006F5DB6 mov [esp+0x10], eax
    CallAt(c, 0x0011D640, 0x006F5DBF);  // 006F5DBA call 0x0011D640
loc_006F5DBF:
    if ((c.ebx & 0xFF) == 0) goto loc_006F5F0D;  // 006F5DC1 jz 0x006F5F0D
    if (c.ebp >= R32(c.esp + 0x28u)) goto loc_006F5ED8;  // 006F5DCB jnb 0x006F5ED8
    c.edx = R32(c.esp + 0x20u);  // 006F5DD1 mov edx, [esp+0x20]
    c.ebx = c.edi + c.edx * 1;  // 006F5DD5 lea ebx, [edi+edx*1]
    goto loc_006F5EED;  // 006F5DD8 jmp 0x006F5EED
loc_006F5DDD:
    if (R32(c.esp + 0x50u) == c.ebx) goto loc_006F5F0D;  // 006F5DE1 jz 0x006F5F0D
    c.ebp = c.esi - 0x1u;  // 006F5DE7 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006F5DEC jnb 0x006F5DF7
        c.edx = R32(c.esp + 0x20u);  // 006F5DEE mov edx, [esp+0x20]
        c.ecx = c.edi + c.edx * 1;  // 006F5DF2 lea ecx, [edi+edx*1]
        goto loc_006F5E0B;  // 006F5DF5 jmp 0x006F5E0B
    }
    c.eax = c.esi + 0x3u;  // 006F5DF7 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F5DFA push eax
    Push(c, c.esi);  // 006F5DFB push esi
    c.ecx = c.esp + 0x28u;  // 006F5DFC lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006F5E05);  // 006F5E00 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 006F5E05 mov ecx, [esp+0x20]
    c.ecx = c.ecx + c.edi;  // 006F5E09 add ecx, edi
loc_006F5E0B:
    c.edx = c.esp + 0x18u;  // 006F5E0B lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F5E0F push edx
    CallAt(c, 0x0011A030, 0x006F5E15);  // 006F5E10 call 0x0011A030
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x18u;  // 006F5E17 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 006F5E1B setz bl
    CallAt(c, 0x0011D640, 0x006F5E23);  // 006F5E1E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_006F5F0D;  // 006F5E25 jnz 0x006F5F0D
    if (c.ebp < R32(c.esp + 0x28u)) {  // 006F5E2F jnb 0x006F5E3A
        c.eax = R32(c.esp + 0x20u);  // 006F5E31 mov eax, [esp+0x20]
        c.ecx = c.edi + c.eax * 1;  // 006F5E35 lea ecx, [edi+eax*1]
        goto loc_006F5E4F;  // 006F5E38 jmp 0x006F5E4F
    }
    c.ecx = c.esi + 0x3u;  // 006F5E3A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006F5E3D push ecx
    Push(c, c.esi);  // 006F5E3E push esi
    c.ecx = c.esp + 0x28u;  // 006F5E3F lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006F5E48);  // 006F5E43 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006F5E48 mov edx, [esp+0x20]
    c.ecx = c.edi + c.edx * 1;  // 006F5E4C lea ecx, [edi+edx*1]
loc_006F5E4F:
    c.eax = c.esp + 0x1Cu;  // 006F5E4F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F5E53 push eax
    CallAt(c, 0x0011A030, 0x006F5E59);  // 006F5E54 call 0x0011A030
    c.ebx = R32(c.esp + 0x10u);  // 006F5E59 mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x50u;  // 006F5E5D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006F5E61 push ecx
    c.ebx = c.ebx | 0x2u;  // 006F5E62 or ebx, 0x02
    Push(c, c.eax);  // 006F5E65 push eax
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 006F5E66 mov byte ptr [esp+0x48], 0x05
    W32(c.esp + 0x18u, c.ebx);  // 006F5E6B mov [esp+0x18], ebx
    CallAt(c, 0x0011D820, 0x006F5E74);  // 006F5E6F call 0x0011D820
    c.esp = c.esp + 0x8u;  // 006F5E74 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006F5EB3;  // 006F5E79 jz 0x006F5EB3
    if (c.ebp < R32(c.esp + 0x28u)) {  // 006F5E7F jnb 0x006F5E8A
        c.edx = R32(c.esp + 0x20u);  // 006F5E81 mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 006F5E85 lea eax, [edi+edx*1]
        goto loc_006F5E9F;  // 006F5E88 jmp 0x006F5E9F
    }
    c.eax = c.esi + 0x3u;  // 006F5E8A lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F5E8D push eax
    Push(c, c.esi);  // 006F5E8E push esi
    c.ecx = c.esp + 0x28u;  // 006F5E8F lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006F5E98);  // 006F5E93 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 006F5E98 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 006F5E9C lea eax, [edi+ecx*1]
loc_006F5E9F:
    c.eax = R32(c.eax);  // 006F5E9F mov eax, [eax]
    Push(c, c.eax);  // 006F5EA1 push eax
    CallAt(c, R32(0x922210u), 0x006F5EA8);  // 006F5EA2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F5EA8 add esp, 0x04
    if (c.eax == 0) goto loc_006F5EB3;  // 006F5EAD jz 0x006F5EB3
    SetLow8(c.ebx, 0x1u);  // 006F5EAF mov bl, 0x01
    goto loc_006F5EB5;  // 006F5EB1 jmp 0x006F5EB5
loc_006F5EB3:
    SetLow8(c.ebx, 0u);  // 006F5EB3 xor bl, bl
loc_006F5EB5:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x2u;
    W32(c.esp + 0x40u, 0x3u);  // 006F5EBA mov dword ptr [esp+0x40], 0x03
    if ((ua & ub) == 0) goto loc_006F5DBF;  // 006F5EC2 jz 0x006F5DBF
    c.eax = R32(c.esp + 0x10u);  // 006F5EC8 mov eax, [esp+0x10]
    c.eax = c.eax & 0xFFFFFFFDu;  // 006F5ECC and eax, 0xFFFFFFFD
    c.ecx = c.esp + 0x1Cu;  // 006F5ECF lea ecx, [esp+0x1C]
    goto loc_006F5DB6;  // 006F5ED3 jmp 0x006F5DB6
loc_006F5ED8:
    c.eax = c.esi + 0x3u;  // 006F5ED8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F5EDB push eax
    c.ecx = c.esp + 0x24u;  // 006F5EDC lea ecx, [esp+0x24]
    Push(c, c.esi);  // 006F5EE0 push esi
    CallAt(c, 0x00015A90, 0x006F5EE6);  // 006F5EE1 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 006F5EE6 mov ecx, [esp+0x20]
    c.ebx = c.edi + c.ecx * 1;  // 006F5EEA lea ebx, [edi+ecx*1]
loc_006F5EED:
    c.eax = R32(c.esp + 0x34u);  // 006F5EED mov eax, [esp+0x34]
    c.ebp = R32(c.esp + 0x34u);  // 006F5EF1 mov ebp, [esp+0x34]
    c.edx = c.eax + 0x4u;  // 006F5EF5 lea edx, [eax+0x04]
    c.eax = c.eax + 1u;  // 006F5EF8 inc eax
    Push(c, c.edx);  // 006F5EF9 push edx
    c.ecx = c.esp + 0x30u;  // 006F5EFA lea ecx, [esp+0x30]
    Push(c, c.eax);  // 006F5EFE push eax
    CallAt(c, 0x00015A90, 0x006F5F04);  // 006F5EFF call 0x00015A90
    c.eax = R32(c.ebx);  // 006F5F04 mov eax, [ebx]
    c.ecx = R32(c.esp + 0x2Cu);  // 006F5F06 mov ecx, [esp+0x2C]
    W32(c.ecx + c.ebp * 4, c.eax);  // 006F5F0A mov [ecx+ebp*4], eax
loc_006F5F0D:
    c.ecx = R32(c.esp + 0x28u);  // 006F5F0D mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 006F5F11 inc esi
    c.eax = 0u;  // 006F5F12 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006F5F14 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006F5F17 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006F5F1C setl al
    c.ebx = 0u;  // 006F5F1F xor ebx, ebx
    if (c.eax != c.ebx) goto loc_006F5CC4;  // 006F5F23 jnz 0x006F5CC4
    c.eax = R32(c.esp + 0x34u);  // 006F5F29 mov eax, [esp+0x34]
    if (int32_t(c.eax) > int32_t(c.ebx)) goto loc_006F5F52;  // 006F5F2F jnle 0x006F5F52
    c.edx = R32(c.esp + 0x2Cu);  // 006F5F31 mov edx, [esp+0x2C]
loc_006F5F35:
    ua = c.edx; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006F5F37 mov byte ptr [esp+0x40], 0x02
    if (ua != ub) {  // 006F5F3C jz 0x006F5F47
        Push(c, c.edx);  // 006F5F3E push edx
        CallAt(c, 0x002F5E10, 0x006F5F44);  // 006F5F3F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F5F44 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006F5F47 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;  // 006F5F4B cmp eax, ebx
    goto loc_006F6082;  // 006F5F4D jmp 0x006F6082
loc_006F5F52:
    c.ecx = R32(0x921FDCu);  // 006F5F52 mov ecx, [0x00921FDC]
    c.edx = 0u;  // 006F5F58 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006F5F5C setnle dl
    W32(c.ecx + 0x994u, c.eax);  // 006F5F5F mov [ecx+0x994], eax
    c.eax = c.edx;  // 006F5F65 mov eax, edx
    if (c.eax == c.ebx) goto loc_006F602D;  // 006F5F69 jz 0x006F602D
    c.esi = 0x1u;  // 006F5F6F mov esi, 0x01
loc_006F5F74:
    c.ecx = R32(c.esp + 0x34u);  // 006F5F74 mov ecx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 006F5F78 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006F5F7D jnb 0x006F5F88
        c.eax = R32(c.esp + 0x2Cu);  // 006F5F7F mov eax, [esp+0x2C]
        c.edi = c.ebx + c.eax * 1;  // 006F5F83 lea edi, [ebx+eax*1]
        goto loc_006F5F9D;  // 006F5F86 jmp 0x006F5F9D
    }
    c.ecx = c.esi + 0x3u;  // 006F5F88 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006F5F8B push ecx
    Push(c, c.esi);  // 006F5F8C push esi
    c.ecx = c.esp + 0x34u;  // 006F5F8D lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006F5F96);  // 006F5F91 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006F5F96 mov edx, [esp+0x2C]
    c.edi = c.ebx + c.edx * 1;  // 006F5F9A lea edi, [ebx+edx*1]
loc_006F5F9D:
    c.eax = R32(c.edi);  // 006F5F9D mov eax, [edi]
    Push(c, c.eax);  // 006F5F9F push eax
    CallAt(c, R32(0x922210u), 0x006F5FA6);  // 006F5FA0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F5FA6 add esp, 0x04
    if (c.eax == 0) goto loc_006F6013;  // 006F5FAB jz 0x006F6013
    c.eax = R32(0x921FDCu);  // 006F5FAD mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006F5FB4 jz 0x006F5FBB
        c.ebp = c.eax + 0x4u;  // 006F5FB6 lea ebp, [eax+0x04]
        goto loc_006F5FBD;  // 006F5FB9 jmp 0x006F5FBD
    }
    c.ebp = 0u;  // 006F5FBB xor ebp, ebp
loc_006F5FBD:
    c.ecx = R32(c.esp + 0x34u);  // 006F5FBD mov ecx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 006F5FC1 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006F5FC6 jb 0x006F5FDD
        c.eax = c.esi + 0x3u;  // 006F5FC8 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006F5FCB push eax
        Push(c, c.esi);  // 006F5FCC push esi
        c.ecx = c.esp + 0x34u;  // 006F5FCD lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006F5FD6);  // 006F5FD1 call 0x00015A90
        c.ecx = R32(c.esp + 0x2Cu);  // 006F5FD6 mov ecx, [esp+0x2C]
        c.edi = c.ebx + c.ecx * 1;  // 006F5FDA lea edi, [ebx+ecx*1]
    }
    c.edx = c.esp + 0x50u;  // 006F5FDD lea edx, [esp+0x50]
    Push(c, c.edx);  // 006F5FE1 push edx
    c.eax = c.esp + 0x50u;  // 006F5FE2 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006F5FE6 push eax
    c.ecx = c.esp + 0x60u;  // 006F5FE7 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006F5FEB push ecx
    c.edx = c.esp + 0x60u;  // 006F5FEC lea edx, [esp+0x60]
    Push(c, c.edx);  // 006F5FF0 push edx
    Push(c, c.edi);  // 006F5FF1 push edi
    Push(c, c.ecx);  // 006F5FF2 push ecx
    c.ecx = R32(c.ebp);  // 006F5FF3 mov ecx, [ebp]
    c.eax = c.esp;  // 006F5FF6 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 006F5FF8 mov [esp+0x74], esp
    Push(c, 0x6F1900u);  // 006F5FFC push 0x6F1900
    Push(c, 0x0u);  // 006F6001 push 0x00
    Push(c, 0x0u);  // 006F6003 push 0x00
    Push(c, 0x0u);  // 006F6005 push 0x00
    Push(c, 0x0u);  // 006F6007 push 0x00
    W32(c.eax, c.ecx);  // 006F6009 mov [eax], ecx
    CallAt(c, 0x0073B060, 0x006F6010);  // 006F600B call 0x0073B060
    c.esp = c.esp + 0x2Cu;  // 006F6010 add esp, 0x2C
loc_006F6013:
    c.edi = R32(c.esp + 0x34u);  // 006F6013 mov edi, [esp+0x34]
    c.esi = c.esi + 1u;  // 006F6017 inc esi
    c.eax = 0u;  // 006F6018 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006F601A add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 006F601D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 006F6022 setl al
    if (c.eax != 0) goto loc_006F5F74;  // 006F6027 jnz 0x006F5F74
loc_006F602D:
    c.eax = R32(0x921FDCu);  // 006F602D mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x981u)));  // 006F6032 mov cl, byte ptr [eax+0x981]
    if ((c.ecx & 0xFF) != 0) goto loc_006F6066;  // 006F603A jnz 0x006F6066
    c.esp = c.esp;  // 006F603C lea esp, [esp]
loc_006F6040:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x87Cu)));  // 006F6040 mov cl, byte ptr [eax+0x87C]
    if ((c.ecx & 0xFF) != 0) goto loc_006F6066;  // 006F6048 jnz 0x006F6066
    Push(c, 0x3E800000u);  // 006F604A push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006F6054);  // 006F604F call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F6054 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x981u)));  // 006F6059 mov cl, byte ptr [eax+0x981]
    c.esp = c.esp + 0x4u;  // 006F605F add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006F6040;  // 006F6064 jz 0x006F6040
loc_006F6066:
    c.eax = R32(c.esp + 0x2Cu);  // 006F6066 mov eax, [esp+0x2C]
    ua = c.eax;
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006F606C mov byte ptr [esp+0x40], 0x02
    if (ua != 0) {  // 006F6071 jz 0x006F607C
        Push(c, c.eax);  // 006F6073 push eax
        CallAt(c, 0x002F5E10, 0x006F6079);  // 006F6074 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F6079 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006F607C mov eax, [esp+0x20]
    ua = c.eax; ub = 0u;  // 006F6080 test eax, eax
loc_006F6082:
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006F6082 mov byte ptr [esp+0x40], 0x01
    if (ua == ub) goto loc_006F6092;  // 006F6087 jz 0x006F6092 (the flags of the cmp or test before each way in)
    Push(c, c.eax);  // 006F6089 push eax
    CallAt(c, 0x002F5E10, 0x006F608F);  // 006F608A call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006F608F add esp, 0x04
loc_006F6092:
    c.ecx = c.esp + 0x4Cu;  // 006F6092 lea ecx, [esp+0x4C]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006F6096 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006F60A0);  // 006F609B call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 006F60A0 lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006F60A4 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F60B1);  // 006F60AC call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 006F60B1 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006F60B5 pop edi
    c.esi = Pop(c);  // 006F60B6 pop esi
    c.ebp = Pop(c);  // 006F60B7 pop ebp
    W32(c.fs_base, c.ecx);  // 006F60B8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F60BF pop ebx
    c.esp = c.esp + 0x34u;  // 006F60C0 add esp, 0x34
    return Ret(c);  // 006F60C3 ret
}

// BroLvl_mons1_KickOpenFence_WaitNotify_6F9720 (006F9720): the texts kick_open, fence_kick, kick, single_anim, rotatedone; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C40, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, BroLvl_mons1_RunWithOneEntryArray, BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50, BroLvl_mons1_RunWithOneEntryArray_6F3080, Scr_WaitTillTimeout, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName, Scr_WaitTillArgs, ScrWait_NotifyName; the script interface's 0x922C44, 0x922214, 0x9221E4, 0x9221A4, 0x922574, 0x9227B0, 0x9221EC; an SEH frame
void BroLvl_mons1_KickOpenFence_WaitNotify_6F9720(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006F9720 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F9726 push 0xFFFFFFFF
    Push(c, 0x361DA5u);  // 006F9728 push 0x361DA5
    Push(c, c.eax);  // 006F972D push eax
    W32(c.fs_base, c.esp);  // 006F972E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F9735 sub esp, 0x0C
    Push(c, c.ebx);  // 006F9738 push ebx
    Push(c, c.ebp);  // 006F9739 push ebp
    Push(c, c.esi);  // 006F973A push esi
    c.esi = R32(c.esp + 0x2Cu);  // 006F973B mov esi, [esp+0x2C]
    Push(c, c.edi);  // 006F973F push edi
    Push(c, c.esi);  // 006F9740 push esi
    CallAt(c, 0x0011DB20, 0x006F9746);  // 006F9741 call 0x0011DB20
    c.edi = c.eax;  // 006F9746 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006F9748 add esp, 0x04
    if (c.edi == 0) {  // 006F974D jnz 0x006F9754
        c.edi = 0x922E94u;  // 006F974F mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006F9754 push 0x4C202FDE
    c.ecx = c.edi;  // 006F9759 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006F9760);  // 006F975B call 0x0011DB70
    if (c.eax == 0) {  // 006F9762 jnz 0x006F977E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006F9764 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 006F9769 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 006F976D mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 006F9771 push ecx
        Push(c, 0x4C202FDEu);  // 006F9772 push 0x4C202FDE
        c.ecx = c.edi;  // 006F9777 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006F977E);  // 006F9779 call 0x0011EA10
    }
    c.edx = c.esp + 0x14u;  // 006F977E lea edx, [esp+0x14]
    Push(c, c.edx);  // 006F9782 push edx
    c.ecx = c.esp + 0x14u;  // 006F9783 lea ecx, [esp+0x14]
    W8(c.eax, uint8_t(0x1u));  // 006F9787 mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esi);  // 006F978A mov [esp+0x14], esi
    CallAt(c, 0x0011A170, 0x006F9793);  // 006F978E call 0x0011A170
    Push(c, c.eax);  // 006F9793 push eax
    Push(c, c.esi);  // 006F9794 push esi
    W32(c.esp + 0x2Cu, 0x0u);  // 006F9795 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x006F97A2);  // 006F979D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F97A2 add esp, 0x04
    if (c.eax == 0) {  // 006F97A7 jnz 0x006F97AE
        c.eax = 0x922E94u;  // 006F97A9 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006F97AE push 0x555635D6
    c.ecx = c.eax;  // 006F97B3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006F97BA);  // 006F97B5 call 0x00458DA0
    c.ecx = c.eax;  // 006F97BA mov ecx, eax
    CallAt(c, 0x0011D600, 0x006F97C1);  // 006F97BC call 0x0011D600
    c.edi = c.edi | 0xFFFFFFFFu;  // 006F97C1 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 006F97C4 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 006F97C8 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006F97D1);  // 006F97CC call 0x0011D640
    Push(c, 0x814AD8u);  // 006F97D1 push 0x814AD8
    c.ecx = c.esp + 0x14u;  // 006F97D6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F97DF);  // 006F97DA call 0x0011EB50
    Push(c, c.ecx);  // 006F97DF push ecx
    c.eax = c.esp + 0x14u;  // 006F97E0 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006F97E4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006F97E6 mov [esp+0x18], esp
    Push(c, c.eax);  // 006F97EA push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 006F97EB mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5E0, 0x006F97F8);  // 006F97F3 call 0x0011D5E0
    Push(c, c.esi);  // 006F97F8 push esi
    CallAt(c, R32(0x922C44u), 0x006F97FF);  // 006F97F9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F97FF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006F9802 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 006F9806 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006F980F);  // 006F980A call 0x0011D640
    Push(c, 0x81BA60u);  // 006F980F push 0x81BA60
    c.ecx = c.esp + 0x34u;  // 006F9814 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x006F981D);  // 006F9818 call 0x0011EB50
    c.eax = R32(0x922EC0u);  // 006F981D mov eax, [0x00922EC0]
    Push(c, c.ecx);  // 006F9822 push ecx
    c.ebp = c.eax;  // 006F9823 mov ebp, eax
    W32(c.esp + 0x14u, c.eax);  // 006F9825 mov [esp+0x14], eax
    c.eax = c.esp;  // 006F9829 mov eax, esp
    W32(c.esp + 0x28u, 0x2u);  // 006F982B mov dword ptr [esp+0x28], 0x02
    W32(c.esp + 0x18u, c.esp);  // 006F9833 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006F9837 mov [eax], esi
    CallAt(c, 0x006F2FF0, 0x006F983E);  // 006F9839 call 0x006F2FF0
    c.ecx = R32(c.esp + 0x38u);  // 006F983E mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 006F9842 add esp, 0x04
    Push(c, c.ecx);  // 006F9845 push ecx
    Push(c, c.ecx);  // 006F9846 push ecx
    c.ecx = c.esp;  // 006F9847 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F9849 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 006F984D push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006F9857);  // 006F9852 call 0x0011D5E0
    c.eax = 0x13C3D9C2u;  // 006F9857 mov eax, 0x13C3D9C2
    Push(c, c.eax);  // 006F985C push eax
    Push(c, c.ecx);  // 006F985D push ecx
    c.eax = c.esp;  // 006F985E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006F9860 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006F9864 mov [eax], esi
    CallAt(c, 0x006F2D50, 0x006F986B);  // 006F9866 call 0x006F2D50
    c.esp = c.esp + 0xCu;  // 006F986B add esp, 0x0C
    c.eax = c.esp;  // 006F986E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F9870 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006F9874 mov [eax], esi
    CallAt(c, 0x006F3080, 0x006F987B);  // 006F9876 call 0x006F3080
    c.edi = R32(c.esp + 0x40u);  // 006F987B mov edi, [esp+0x40]
    Push(c, c.edi);  // 006F987F push edi
    CallAt(c, R32(0x922214u), 0x006F9886);  // 006F9880 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 006F9886 add esp, 0x08
    if (c.eax != 0) {  // 006F988B jz 0x006F98C3
        Push(c, 0x0u);  // 006F988D push 0x00
        Push(c, 0x0u);  // 006F988F push 0x00
        Push(c, 0x25635B90u);  // 006F9891 push 0x25635B90
        c.edx = c.esp + 0x3Cu;  // 006F9896 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 006F989A push edx
        Push(c, c.edi);  // 006F989B push edi
        CallAt(c, R32(0x9221E4u), 0x006F98A2);  // 006F989C call [0x009221E4]
        c.esp = c.esp + 0x14u;  // 006F98A2 add esp, 0x14
        c.ebp = c.eax;  // 006F98A5 mov ebp, eax
        c.eax = 0x25635B90u;  // 006F98A7 mov eax, 0x25635B90
        Push(c, 0x3E4CCCCDu);  // 006F98AC push 0x3E4CCCCD
        Push(c, c.eax);  // 006F98B1 push eax
        Push(c, c.ecx);  // 006F98B2 push ecx
        c.eax = c.esp;  // 006F98B3 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006F98B5 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 006F98B9 mov [eax], edi
        CallAt(c, 0x0011E5E0, 0x006F98C0);  // 006F98BB call 0x0011E5E0
        c.esp = c.esp + 0xCu;  // 006F98C0 add esp, 0x0C
    }
    c.ebx = R32(c.esp + 0x38u);  // 006F98C3 mov ebx, [esp+0x38]
    Push(c, c.ebx);  // 006F98C7 push ebx
    CallAt(c, R32(0x922214u), 0x006F98CE);  // 006F98C8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F98CE add esp, 0x04
    if (c.eax != 0) {  // 006F98D3 jz 0x006F990D
        Push(c, 0x0u);  // 006F98D5 push 0x00
        Push(c, 0x0u);  // 006F98D7 push 0x00
        Push(c, 0x25635B90u);  // 006F98D9 push 0x25635B90
        c.eax = c.esp + 0x3Cu;  // 006F98DE lea eax, [esp+0x3C]
        Push(c, c.eax);  // 006F98E2 push eax
        Push(c, c.ebx);  // 006F98E3 push ebx
        CallAt(c, R32(0x9221E4u), 0x006F98EA);  // 006F98E4 call [0x009221E4]
        c.esp = c.esp + 0x14u;  // 006F98EA add esp, 0x14
        W32(c.esp + 0x10u, c.eax);  // 006F98ED mov [esp+0x10], eax
        c.eax = 0x25635B90u;  // 006F98F1 mov eax, 0x25635B90
        Push(c, 0x3E4CCCCDu);  // 006F98F6 push 0x3E4CCCCD
        Push(c, c.eax);  // 006F98FB push eax
        Push(c, c.ecx);  // 006F98FC push ecx
        c.eax = c.esp;  // 006F98FD mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006F98FF mov [esp+0x20], esp
        W32(c.eax, c.ebx);  // 006F9903 mov [eax], ebx
        CallAt(c, 0x0011E5E0, 0x006F990A);  // 006F9905 call 0x0011E5E0
        c.esp = c.esp + 0xCu;  // 006F990A add esp, 0x0C
    }
    c.ecx = c.esp + 0x34u;  // 006F990D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006F9911 push ecx
    Push(c, 0x922E90u);  // 006F9912 push 0x922E90
    c.edx = c.esp + 0x1Cu;  // 006F9917 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006F991B push edx
    Push(c, c.ecx);  // 006F991C push ecx
    c.eax = c.esp;  // 006F991D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F991F mov [esp+0x28], esp
    Push(c, 0x6EE880u);  // 006F9923 push 0x6EE880
    Push(c, 0x0u);  // 006F9928 push 0x00
    Push(c, 0x0u);  // 006F992A push 0x00
    Push(c, 0x0u);  // 006F992C push 0x00
    Push(c, 0x0u);  // 006F992E push 0x00
    W32(c.esp + 0x38u, 0x13C3D9C2u);  // 006F9930 mov dword ptr [esp+0x38], 0x13C3D9C2
    W32(c.eax, c.esi);  // 006F9938 mov [eax], esi
    CallAt(c, 0x004B05C0, 0x006F993F);  // 006F993A call 0x004B05C0
    c.esp = c.esp + 0x20u;  // 006F993F add esp, 0x20
    c.eax = c.esp;  // 006F9942 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F9944 mov [esp+0x38], esp
    Push(c, c.ecx);  // 006F9948 push ecx
    W32(c.eax, 0x0u);  // 006F9949 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006F994F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006F9951 mov [esp+0x3C], esp
    W32(c.eax, 0x0u);  // 006F9955 mov dword ptr [eax], 0x00
    c.eax = c.esp + 0x20u;  // 006F995B lea eax, [esp+0x20]
    Push(c, 0x7FADECu);  // 006F995F push 0x7FADEC
    Push(c, c.eax);  // 006F9964 push eax
    CallAt(c, 0x0011D890, 0x006F996A);  // 006F9965 call 0x0011D890
    c.ecx = R32(c.eax);  // 006F996A mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 006F996C add esp, 0x08
    Push(c, c.ecx);  // 006F996F push ecx
    c.edx = c.esp + 0x20u;  // 006F9970 lea edx, [esp+0x20]
    Push(c, 0x83CE88u);  // 006F9974 push 0x83CE88
    Push(c, c.edx);  // 006F9979 push edx
    CallAt(c, 0x0011D890, 0x006F997F);  // 006F997A call 0x0011D890
    c.eax = R32(c.eax);  // 006F997F mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 006F9981 add esp, 0x08
    Push(c, c.eax);  // 006F9984 push eax
    Push(c, c.ecx);  // 006F9985 push ecx
    c.eax = c.esp;  // 006F9986 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006F9988 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006F998C mov [eax], esi
    CallAt(c, 0x0011E650, 0x006F9993);  // 006F998E call 0x0011E650
    c.eax = R32(0x921FDCu);  // 006F9993 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F9998 add esp, 0x14
    if (c.eax != 0) {  // 006F999D jz 0x006F99A4
        c.eax = c.eax + 0x4u;  // 006F999F add eax, 0x04
        goto loc_006F99A6;  // 006F99A2 jmp 0x006F99A6
    }
    c.eax = 0u;  // 006F99A4 xor eax, eax
loc_006F99A6:
    c.eax = R32(c.eax);  // 006F99A6 mov eax, [eax]
    Push(c, 0xF3E42C21u);  // 006F99A8 push 0xF3E42C21
    Push(c, c.eax);  // 006F99AD push eax
    CallAt(c, R32(0x9221A4u), 0x006F99B4);  // 006F99AE call [0x009221A4]
    Push(c, c.esi);  // 006F99B4 push esi
    CallAt(c, 0x0011DB20, 0x006F99BA);  // 006F99B5 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 006F99BA add esp, 0x0C
    if (c.eax == 0) {  // 006F99BF jnz 0x006F99C6
        c.eax = 0x922E94u;  // 006F99C1 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006F99C6 push 0x555635D6
    c.ecx = c.eax;  // 006F99CB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006F99D2);  // 006F99CD call 0x00458DA0
    Push(c, c.ecx);  // 006F99D2 push ecx
    c.ecx = c.esp;  // 006F99D3 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 006F99D5 mov [esp+0x38], esp
    Push(c, c.eax);  // 006F99D9 push eax
    CallAt(c, 0x0011D5E0, 0x006F99DF);  // 006F99DA call 0x0011D5E0
    Push(c, c.esi);  // 006F99DF push esi
    CallAt(c, R32(0x922C44u), 0x006F99E6);  // 006F99E0 call [0x00922C44]
    Push(c, c.esi);  // 006F99E6 push esi
    CallAt(c, 0x0011DB20, 0x006F99EC);  // 006F99E7 call 0x0011DB20
    c.esi = c.eax;  // 006F99EC mov esi, eax
    c.esp = c.esp + 0xCu;  // 006F99EE add esp, 0x0C
    if (c.esi == 0) {  // 006F99F3 jnz 0x006F99FA
        c.esi = 0x922E94u;  // 006F99F5 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006F99FA push 0x4C202FDE
    c.ecx = c.esi;  // 006F99FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F9A06);  // 006F9A01 call 0x0011DB70
    if (c.eax == 0) {  // 006F9A08 jnz 0x006F9A25
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006F9A0A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x34u, uint8_t((c.ecx & 0xFF)));  // 006F9A10 mov byte ptr [esp+0x34], cl
        c.edx = R32(c.esp + 0x34u);  // 006F9A14 mov edx, [esp+0x34]
        Push(c, c.edx);  // 006F9A18 push edx
        Push(c, 0x4C202FDEu);  // 006F9A19 push 0x4C202FDE
        c.ecx = c.esi;  // 006F9A1E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F9A25);  // 006F9A20 call 0x0011EA10
    }
    Push(c, c.edi);  // 006F9A25 push edi
    W8(c.eax, uint8_t(0x0u));  // 006F9A26 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922214u), 0x006F9A2F);  // 006F9A29 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9A2F add esp, 0x04
    if (c.eax != 0) {  // 006F9A34 jz 0x006F9A40
        Push(c, c.edi);  // 006F9A36 push edi
        CallAt(c, R32(0x922574u), 0x006F9A3D);  // 006F9A37 call [0x00922574]
        c.esp = c.esp + 0x4u;  // 006F9A3D add esp, 0x04
    }
    Push(c, c.ebx);  // 006F9A40 push ebx
    CallAt(c, R32(0x922214u), 0x006F9A47);  // 006F9A41 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9A47 add esp, 0x04
    if (c.eax != 0) {  // 006F9A4C jz 0x006F9A58
        Push(c, c.ebx);  // 006F9A4E push ebx
        CallAt(c, R32(0x922574u), 0x006F9A55);  // 006F9A4F call [0x00922574]
        c.esp = c.esp + 0x4u;  // 006F9A55 add esp, 0x04
    }
    Push(c, c.edi);  // 006F9A58 push edi
    CallAt(c, R32(0x922214u), 0x006F9A5F);  // 006F9A59 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9A5F add esp, 0x04
    if (c.eax != 0) {  // 006F9A64 jz 0x006F9A85
        Push(c, 0x0u);  // 006F9A66 push 0x00
        Push(c, 0x0u);  // 006F9A68 push 0x00
        Push(c, 0x3F000000u);  // 006F9A6A push 0x3F000000
        Push(c, 0xC2B40000u);  // 006F9A6F push 0xC2B40000
        Push(c, c.edi);  // 006F9A74 push edi
        CallAt(c, R32(0x9227B0u), 0x006F9A7B);  // 006F9A75 call [0x009227B0]
        Push(c, c.ebp);  // 006F9A7B push ebp
        CallAt(c, R32(0x9221ECu), 0x006F9A82);  // 006F9A7C call [0x009221EC]
        c.esp = c.esp + 0x18u;  // 006F9A82 add esp, 0x18
    }
    Push(c, c.ebx);  // 006F9A85 push ebx
    CallAt(c, R32(0x922214u), 0x006F9A8C);  // 006F9A86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9A8C add esp, 0x04
    if (c.eax != 0) {  // 006F9A91 jz 0x006F9AB6
        Push(c, 0x0u);  // 006F9A93 push 0x00
        Push(c, 0x0u);  // 006F9A95 push 0x00
        Push(c, 0x3F000000u);  // 006F9A97 push 0x3F000000
        Push(c, 0x42B40000u);  // 006F9A9C push 0x42B40000
        Push(c, c.ebx);  // 006F9AA1 push ebx
        CallAt(c, R32(0x9227B0u), 0x006F9AA8);  // 006F9AA2 call [0x009227B0]
        c.eax = R32(c.esp + 0x24u);  // 006F9AA8 mov eax, [esp+0x24]
        Push(c, c.eax);  // 006F9AAC push eax
        CallAt(c, R32(0x9221ECu), 0x006F9AB3);  // 006F9AAD call [0x009221EC]
        c.esp = c.esp + 0x18u;  // 006F9AB3 add esp, 0x18
    }
    Push(c, c.edi);  // 006F9AB6 push edi
    CallAt(c, R32(0x922214u), 0x006F9ABD);  // 006F9AB7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9ABD add esp, 0x04
    if (c.eax != 0) {  // 006F9AC2 jz 0x006F9AD2
        Push(c, c.ebx);  // 006F9AC4 push ebx
        CallAt(c, R32(0x922214u), 0x006F9ACB);  // 006F9AC5 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 006F9ACB add esp, 0x04
        if (c.eax != 0) goto loc_006F9AE0;  // 006F9AD0 jnz 0x006F9AE0
    }
    Push(c, c.edi);  // 006F9AD2 push edi
    CallAt(c, R32(0x922214u), 0x006F9AD9);  // 006F9AD3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9AD9 add esp, 0x04
    if (c.eax == 0) goto loc_006F9AEC;  // 006F9ADE jz 0x006F9AEC
loc_006F9AE0:
    Push(c, 0x83ABC8u);  // 006F9AE0 push 0x83ABC8
    Push(c, c.ecx);  // 006F9AE5 push ecx
    c.eax = c.esp;  // 006F9AE6 mov eax, esp
    W32(c.eax, c.edi);  // 006F9AE8 mov [eax], edi
    goto loc_006F9B04;  // 006F9AEA jmp 0x006F9B04
loc_006F9AEC:
    Push(c, c.ebx);  // 006F9AEC push ebx
    CallAt(c, R32(0x922214u), 0x006F9AF3);  // 006F9AED call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9AF3 add esp, 0x04
    if (c.eax == 0) goto loc_006F9B10;  // 006F9AF8 jz 0x006F9B10
    Push(c, 0x83ABC8u);  // 006F9AFA push 0x83ABC8
    Push(c, c.ecx);  // 006F9AFF push ecx
    c.eax = c.esp;  // 006F9B00 mov eax, esp
    W32(c.eax, c.ebx);  // 006F9B02 mov [eax], ebx
loc_006F9B04:
    W32(c.esp + 0x3Cu, c.esp);  // 006F9B04 mov [esp+0x3C], esp
    CallAt(c, 0x0011E750, 0x006F9B0D);  // 006F9B08 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006F9B0D add esp, 0x08
loc_006F9B10:
    c.ecx = c.esp + 0x30u;  // 006F9B10 lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006F9B14 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F9B21);  // 006F9B1C call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006F9B21 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006F9B25 pop edi
    c.esi = Pop(c);  // 006F9B26 pop esi
    c.ebp = Pop(c);  // 006F9B27 pop ebp
    W32(c.fs_base, c.ecx);  // 006F9B28 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F9B2F pop ebx
    c.esp = c.esp + 0x18u;  // 006F9B30 add esp, 0x18
    return Ret(c);  // 006F9B33 ret
}

// BroLvl_mons1_KickOpenDoor_WaitNotify_6F9B40 (006F9B40): the texts kick_open, Door_Kick_wood, kick, single_anim, rotatedone; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C40, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, BroLvl_mons1_RunWithOneEntryArray, BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50, BroLvl_mons1_RunWithOneEntryArray_6F3080, Scr_WaitTillTimeout, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName, Scr_WaitTillArgs, ScrWait_NotifyName; the script interface's 0x922C44, 0x922214, 0x9221E4, 0x922574, 0x9227B0, 0x9221EC, 0x9221A4; an SEH frame
void BroLvl_mons1_KickOpenDoor_WaitNotify_6F9B40(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006F9B40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F9B46 push 0xFFFFFFFF
    Push(c, 0x361DC7u);  // 006F9B48 push 0x361DC7
    Push(c, c.eax);  // 006F9B4D push eax
    W32(c.fs_base, c.esp);  // 006F9B4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F9B55 sub esp, 0x0C
    Push(c, c.ebx);  // 006F9B58 push ebx
    Push(c, c.ebp);  // 006F9B59 push ebp
    Push(c, c.esi);  // 006F9B5A push esi
    c.esi = R32(c.esp + 0x2Cu);  // 006F9B5B mov esi, [esp+0x2C]
    Push(c, c.edi);  // 006F9B5F push edi
    Push(c, c.esi);  // 006F9B60 push esi
    CallAt(c, 0x0011DB20, 0x006F9B66);  // 006F9B61 call 0x0011DB20
    c.edi = c.eax;  // 006F9B66 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006F9B68 add esp, 0x04
    if (c.edi == 0) {  // 006F9B6D jnz 0x006F9B74
        c.edi = 0x922E94u;  // 006F9B6F mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006F9B74 push 0x4C202FDE
    c.ecx = c.edi;  // 006F9B79 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006F9B80);  // 006F9B7B call 0x0011DB70
    if (c.eax == 0) {  // 006F9B82 jnz 0x006F9B9E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006F9B84 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 006F9B89 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 006F9B8D mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 006F9B91 push ecx
        Push(c, 0x4C202FDEu);  // 006F9B92 push 0x4C202FDE
        c.ecx = c.edi;  // 006F9B97 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006F9B9E);  // 006F9B99 call 0x0011EA10
    }
    c.edx = c.esp + 0x14u;  // 006F9B9E lea edx, [esp+0x14]
    Push(c, c.edx);  // 006F9BA2 push edx
    c.ecx = c.esp + 0x14u;  // 006F9BA3 lea ecx, [esp+0x14]
    W8(c.eax, uint8_t(0x1u));  // 006F9BA7 mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esi);  // 006F9BAA mov [esp+0x14], esi
    CallAt(c, 0x0011A170, 0x006F9BB3);  // 006F9BAE call 0x0011A170
    Push(c, c.eax);  // 006F9BB3 push eax
    Push(c, c.esi);  // 006F9BB4 push esi
    W32(c.esp + 0x2Cu, 0x0u);  // 006F9BB5 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x006F9BC2);  // 006F9BBD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F9BC2 add esp, 0x04
    if (c.eax == 0) {  // 006F9BC7 jnz 0x006F9BCE
        c.eax = 0x922E94u;  // 006F9BC9 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006F9BCE push 0x555635D6
    c.ecx = c.eax;  // 006F9BD3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006F9BDA);  // 006F9BD5 call 0x00458DA0
    c.ecx = c.eax;  // 006F9BDA mov ecx, eax
    CallAt(c, 0x0011D600, 0x006F9BE1);  // 006F9BDC call 0x0011D600
    c.edi = c.edi | 0xFFFFFFFFu;  // 006F9BE1 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 006F9BE4 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 006F9BE8 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006F9BF1);  // 006F9BEC call 0x0011D640
    Push(c, 0x814AD8u);  // 006F9BF1 push 0x814AD8
    c.ecx = c.esp + 0x14u;  // 006F9BF6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F9BFF);  // 006F9BFA call 0x0011EB50
    Push(c, c.ecx);  // 006F9BFF push ecx
    c.eax = c.esp + 0x14u;  // 006F9C00 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006F9C04 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006F9C06 mov [esp+0x18], esp
    Push(c, c.eax);  // 006F9C0A push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 006F9C0B mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5E0, 0x006F9C18);  // 006F9C13 call 0x0011D5E0
    Push(c, c.esi);  // 006F9C18 push esi
    CallAt(c, R32(0x922C44u), 0x006F9C1F);  // 006F9C19 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F9C1F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006F9C22 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 006F9C26 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006F9C2F);  // 006F9C2A call 0x0011D640
    c.eax = R32(0x922EC0u);  // 006F9C2F mov eax, [0x00922EC0]
    Push(c, 0x7F62BCu);  // 006F9C34 push 0x7F62BC
    c.ecx = c.esp + 0x34u;  // 006F9C39 lea ecx, [esp+0x34]
    c.ebp = c.eax;  // 006F9C3D mov ebp, eax
    W32(c.esp + 0x14u, c.eax);  // 006F9C3F mov [esp+0x14], eax
    CallAt(c, 0x0011EB50, 0x006F9C48);  // 006F9C43 call 0x0011EB50
    Push(c, c.ecx);  // 006F9C48 push ecx
    c.eax = c.esp;  // 006F9C49 mov eax, esp
    W32(c.esp + 0x28u, 0x2u);  // 006F9C4B mov dword ptr [esp+0x28], 0x02
    W32(c.esp + 0x18u, c.esp);  // 006F9C53 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006F9C57 mov [eax], esi
    CallAt(c, 0x006F2FF0, 0x006F9C5E);  // 006F9C59 call 0x006F2FF0
    c.ecx = R32(c.esp + 0x38u);  // 006F9C5E mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 006F9C62 add esp, 0x04
    Push(c, c.ecx);  // 006F9C65 push ecx
    Push(c, c.ecx);  // 006F9C66 push ecx
    c.ecx = c.esp;  // 006F9C67 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F9C69 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 006F9C6D push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006F9C77);  // 006F9C72 call 0x0011D5E0
    c.eax = 0x13C3D9C2u;  // 006F9C77 mov eax, 0x13C3D9C2
    Push(c, c.eax);  // 006F9C7C push eax
    Push(c, c.ecx);  // 006F9C7D push ecx
    c.eax = c.esp;  // 006F9C7E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006F9C80 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006F9C84 mov [eax], esi
    CallAt(c, 0x006F2D50, 0x006F9C8B);  // 006F9C86 call 0x006F2D50
    c.esp = c.esp + 0xCu;  // 006F9C8B add esp, 0x0C
    c.eax = c.esp;  // 006F9C8E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F9C90 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006F9C94 mov [eax], esi
    CallAt(c, 0x006F3080, 0x006F9C9B);  // 006F9C96 call 0x006F3080
    c.edi = R32(c.esp + 0x40u);  // 006F9C9B mov edi, [esp+0x40]
    Push(c, c.edi);  // 006F9C9F push edi
    CallAt(c, R32(0x922214u), 0x006F9CA6);  // 006F9CA0 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 006F9CA6 add esp, 0x08
    if (c.eax != 0) {  // 006F9CAB jz 0x006F9CE3
        Push(c, 0x0u);  // 006F9CAD push 0x00
        Push(c, 0x0u);  // 006F9CAF push 0x00
        Push(c, 0x25635B90u);  // 006F9CB1 push 0x25635B90
        c.edx = c.esp + 0x3Cu;  // 006F9CB6 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 006F9CBA push edx
        Push(c, c.edi);  // 006F9CBB push edi
        CallAt(c, R32(0x9221E4u), 0x006F9CC2);  // 006F9CBC call [0x009221E4]
        c.esp = c.esp + 0x14u;  // 006F9CC2 add esp, 0x14
        c.ebp = c.eax;  // 006F9CC5 mov ebp, eax
        c.eax = 0x25635B90u;  // 006F9CC7 mov eax, 0x25635B90
        Push(c, 0x3E4CCCCDu);  // 006F9CCC push 0x3E4CCCCD
        Push(c, c.eax);  // 006F9CD1 push eax
        Push(c, c.ecx);  // 006F9CD2 push ecx
        c.eax = c.esp;  // 006F9CD3 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006F9CD5 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 006F9CD9 mov [eax], edi
        CallAt(c, 0x0011E5E0, 0x006F9CE0);  // 006F9CDB call 0x0011E5E0
        c.esp = c.esp + 0xCu;  // 006F9CE0 add esp, 0x0C
    }
    c.ebx = R32(c.esp + 0x38u);  // 006F9CE3 mov ebx, [esp+0x38]
    Push(c, c.ebx);  // 006F9CE7 push ebx
    CallAt(c, R32(0x922214u), 0x006F9CEE);  // 006F9CE8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9CEE add esp, 0x04
    if (c.eax != 0) {  // 006F9CF3 jz 0x006F9D2D
        Push(c, 0x0u);  // 006F9CF5 push 0x00
        Push(c, 0x0u);  // 006F9CF7 push 0x00
        Push(c, 0x25635B90u);  // 006F9CF9 push 0x25635B90
        c.eax = c.esp + 0x3Cu;  // 006F9CFE lea eax, [esp+0x3C]
        Push(c, c.eax);  // 006F9D02 push eax
        Push(c, c.ebx);  // 006F9D03 push ebx
        CallAt(c, R32(0x9221E4u), 0x006F9D0A);  // 006F9D04 call [0x009221E4]
        c.esp = c.esp + 0x14u;  // 006F9D0A add esp, 0x14
        W32(c.esp + 0x10u, c.eax);  // 006F9D0D mov [esp+0x10], eax
        c.eax = 0x25635B90u;  // 006F9D11 mov eax, 0x25635B90
        Push(c, 0x3E4CCCCDu);  // 006F9D16 push 0x3E4CCCCD
        Push(c, c.eax);  // 006F9D1B push eax
        Push(c, c.ecx);  // 006F9D1C push ecx
        c.eax = c.esp;  // 006F9D1D mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006F9D1F mov [esp+0x20], esp
        W32(c.eax, c.ebx);  // 006F9D23 mov [eax], ebx
        CallAt(c, 0x0011E5E0, 0x006F9D2A);  // 006F9D25 call 0x0011E5E0
        c.esp = c.esp + 0xCu;  // 006F9D2A add esp, 0x0C
    }
    c.ecx = c.esp + 0x34u;  // 006F9D2D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006F9D31 push ecx
    Push(c, 0x922E90u);  // 006F9D32 push 0x922E90
    c.edx = c.esp + 0x1Cu;  // 006F9D37 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006F9D3B push edx
    Push(c, c.ecx);  // 006F9D3C push ecx
    c.eax = c.esp;  // 006F9D3D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F9D3F mov [esp+0x28], esp
    Push(c, 0x6EE880u);  // 006F9D43 push 0x6EE880
    Push(c, 0x0u);  // 006F9D48 push 0x00
    Push(c, 0x0u);  // 006F9D4A push 0x00
    Push(c, 0x0u);  // 006F9D4C push 0x00
    Push(c, 0x0u);  // 006F9D4E push 0x00
    W32(c.esp + 0x38u, 0x13C3D9C2u);  // 006F9D50 mov dword ptr [esp+0x38], 0x13C3D9C2
    W32(c.eax, c.esi);  // 006F9D58 mov [eax], esi
    CallAt(c, 0x004B05C0, 0x006F9D5F);  // 006F9D5A call 0x004B05C0
    c.esp = c.esp + 0x20u;  // 006F9D5F add esp, 0x20
    c.eax = c.esp;  // 006F9D62 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F9D64 mov [esp+0x38], esp
    Push(c, c.ecx);  // 006F9D68 push ecx
    W32(c.eax, 0x0u);  // 006F9D69 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006F9D6F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006F9D71 mov [esp+0x3C], esp
    W32(c.eax, 0x0u);  // 006F9D75 mov dword ptr [eax], 0x00
    c.eax = c.esp + 0x20u;  // 006F9D7B lea eax, [esp+0x20]
    Push(c, 0x7FADECu);  // 006F9D7F push 0x7FADEC
    Push(c, c.eax);  // 006F9D84 push eax
    CallAt(c, 0x0011D890, 0x006F9D8A);  // 006F9D85 call 0x0011D890
    c.ecx = R32(c.eax);  // 006F9D8A mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 006F9D8C add esp, 0x08
    Push(c, c.ecx);  // 006F9D8F push ecx
    c.edx = c.esp + 0x20u;  // 006F9D90 lea edx, [esp+0x20]
    Push(c, 0x83CE88u);  // 006F9D94 push 0x83CE88
    Push(c, c.edx);  // 006F9D99 push edx
    CallAt(c, 0x0011D890, 0x006F9D9F);  // 006F9D9A call 0x0011D890
    c.eax = R32(c.eax);  // 006F9D9F mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 006F9DA1 add esp, 0x08
    Push(c, c.eax);  // 006F9DA4 push eax
    Push(c, c.ecx);  // 006F9DA5 push ecx
    c.eax = c.esp;  // 006F9DA6 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006F9DA8 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006F9DAC mov [eax], esi
    CallAt(c, 0x0011E650, 0x006F9DB3);  // 006F9DAE call 0x0011E650
    Push(c, c.esi);  // 006F9DB3 push esi
    CallAt(c, 0x0011DB20, 0x006F9DB9);  // 006F9DB4 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 006F9DB9 add esp, 0x18
    if (c.eax == 0) {  // 006F9DBE jnz 0x006F9DC5
        c.eax = 0x922E94u;  // 006F9DC0 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006F9DC5 push 0x555635D6
    c.ecx = c.eax;  // 006F9DCA mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006F9DD1);  // 006F9DCC call 0x00458DA0
    Push(c, c.ecx);  // 006F9DD1 push ecx
    c.ecx = c.esp;  // 006F9DD2 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 006F9DD4 mov [esp+0x38], esp
    Push(c, c.eax);  // 006F9DD8 push eax
    CallAt(c, 0x0011D5E0, 0x006F9DDE);  // 006F9DD9 call 0x0011D5E0
    Push(c, c.esi);  // 006F9DDE push esi
    CallAt(c, R32(0x922C44u), 0x006F9DE5);  // 006F9DDF call [0x00922C44]
    Push(c, c.esi);  // 006F9DE5 push esi
    CallAt(c, 0x0011DB20, 0x006F9DEB);  // 006F9DE6 call 0x0011DB20
    c.esi = c.eax;  // 006F9DEB mov esi, eax
    c.esp = c.esp + 0xCu;  // 006F9DED add esp, 0x0C
    if (c.esi == 0) {  // 006F9DF2 jnz 0x006F9DF9
        c.esi = 0x922E94u;  // 006F9DF4 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006F9DF9 push 0x4C202FDE
    c.ecx = c.esi;  // 006F9DFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F9E05);  // 006F9E00 call 0x0011DB70
    if (c.eax == 0) {  // 006F9E07 jnz 0x006F9E24
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006F9E09 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x34u, uint8_t((c.ecx & 0xFF)));  // 006F9E0F mov byte ptr [esp+0x34], cl
        c.edx = R32(c.esp + 0x34u);  // 006F9E13 mov edx, [esp+0x34]
        Push(c, c.edx);  // 006F9E17 push edx
        Push(c, 0x4C202FDEu);  // 006F9E18 push 0x4C202FDE
        c.ecx = c.esi;  // 006F9E1D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F9E24);  // 006F9E1F call 0x0011EA10
    }
    Push(c, c.edi);  // 006F9E24 push edi
    W8(c.eax, uint8_t(0x0u));  // 006F9E25 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922214u), 0x006F9E2E);  // 006F9E28 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9E2E add esp, 0x04
    if (c.eax != 0) {  // 006F9E33 jz 0x006F9E3F
        Push(c, c.edi);  // 006F9E35 push edi
        CallAt(c, R32(0x922574u), 0x006F9E3C);  // 006F9E36 call [0x00922574]
        c.esp = c.esp + 0x4u;  // 006F9E3C add esp, 0x04
    }
    Push(c, c.ebx);  // 006F9E3F push ebx
    CallAt(c, R32(0x922214u), 0x006F9E46);  // 006F9E40 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9E46 add esp, 0x04
    if (c.eax != 0) {  // 006F9E4B jz 0x006F9E57
        Push(c, c.ebx);  // 006F9E4D push ebx
        CallAt(c, R32(0x922574u), 0x006F9E54);  // 006F9E4E call [0x00922574]
        c.esp = c.esp + 0x4u;  // 006F9E54 add esp, 0x04
    }
    Push(c, c.edi);  // 006F9E57 push edi
    CallAt(c, R32(0x922214u), 0x006F9E5E);  // 006F9E58 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9E5E add esp, 0x04
    if (c.eax != 0) {  // 006F9E63 jz 0x006F9E84
        Push(c, 0x0u);  // 006F9E65 push 0x00
        Push(c, 0x0u);  // 006F9E67 push 0x00
        Push(c, 0x3E800000u);  // 006F9E69 push 0x3E800000
        Push(c, 0xC2B40000u);  // 006F9E6E push 0xC2B40000
        Push(c, c.edi);  // 006F9E73 push edi
        CallAt(c, R32(0x9227B0u), 0x006F9E7A);  // 006F9E74 call [0x009227B0]
        Push(c, c.ebp);  // 006F9E7A push ebp
        CallAt(c, R32(0x9221ECu), 0x006F9E81);  // 006F9E7B call [0x009221EC]
        c.esp = c.esp + 0x18u;  // 006F9E81 add esp, 0x18
    }
    Push(c, c.ebx);  // 006F9E84 push ebx
    CallAt(c, R32(0x922214u), 0x006F9E8B);  // 006F9E85 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9E8B add esp, 0x04
    if (c.eax != 0) {  // 006F9E90 jz 0x006F9EB5
        Push(c, 0x0u);  // 006F9E92 push 0x00
        Push(c, 0x0u);  // 006F9E94 push 0x00
        Push(c, 0x3E800000u);  // 006F9E96 push 0x3E800000
        Push(c, 0x42B40000u);  // 006F9E9B push 0x42B40000
        Push(c, c.ebx);  // 006F9EA0 push ebx
        CallAt(c, R32(0x9227B0u), 0x006F9EA7);  // 006F9EA1 call [0x009227B0]
        c.eax = R32(c.esp + 0x24u);  // 006F9EA7 mov eax, [esp+0x24]
        Push(c, c.eax);  // 006F9EAB push eax
        CallAt(c, R32(0x9221ECu), 0x006F9EB2);  // 006F9EAC call [0x009221EC]
        c.esp = c.esp + 0x18u;  // 006F9EB2 add esp, 0x18
    }
    Push(c, c.edi);  // 006F9EB5 push edi
    CallAt(c, R32(0x922214u), 0x006F9EBC);  // 006F9EB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9EBC add esp, 0x04
    if (c.eax == 0) goto loc_006F9EDD;  // 006F9EC1 jz 0x006F9EDD
    Push(c, c.ebx);  // 006F9EC3 push ebx
    CallAt(c, R32(0x922214u), 0x006F9ECA);  // 006F9EC4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9ECA add esp, 0x04
    if (c.eax == 0) goto loc_006F9EDD;  // 006F9ECF jz 0x006F9EDD
    Push(c, 0x83ABC8u);  // 006F9ED1 push 0x83ABC8
    Push(c, c.ecx);  // 006F9ED6 push ecx
    c.eax = c.esp;  // 006F9ED7 mov eax, esp
    W32(c.eax, c.edi);  // 006F9ED9 mov [eax], edi
    goto loc_006F9F0F;  // 006F9EDB jmp 0x006F9F0F
loc_006F9EDD:
    Push(c, c.edi);  // 006F9EDD push edi
    CallAt(c, R32(0x922214u), 0x006F9EE4);  // 006F9EDE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9EE4 add esp, 0x04
    if (c.eax != 0) {  // 006F9EE9 jz 0x006F9EF7
        Push(c, 0x83ABC8u);  // 006F9EEB push 0x83ABC8
        Push(c, c.ecx);  // 006F9EF0 push ecx
        c.eax = c.esp;  // 006F9EF1 mov eax, esp
        W32(c.eax, c.edi);  // 006F9EF3 mov [eax], edi
        goto loc_006F9F0F;  // 006F9EF5 jmp 0x006F9F0F
    }
    Push(c, c.ebx);  // 006F9EF7 push ebx
    CallAt(c, R32(0x922214u), 0x006F9EFE);  // 006F9EF8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F9EFE add esp, 0x04
    if (c.eax == 0) goto loc_006F9F1B;  // 006F9F03 jz 0x006F9F1B
    Push(c, 0x83ABC8u);  // 006F9F05 push 0x83ABC8
    Push(c, c.ecx);  // 006F9F0A push ecx
    c.eax = c.esp;  // 006F9F0B mov eax, esp
    W32(c.eax, c.ebx);  // 006F9F0D mov [eax], ebx
loc_006F9F0F:
    W32(c.esp + 0x3Cu, c.esp);  // 006F9F0F mov [esp+0x3C], esp
    CallAt(c, 0x0011E750, 0x006F9F18);  // 006F9F13 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006F9F18 add esp, 0x08
loc_006F9F1B:
    c.eax = R32(0x921FDCu);  // 006F9F1B mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006F9F22 jz 0x006F9F29
        c.eax = c.eax + 0x4u;  // 006F9F24 add eax, 0x04
        goto loc_006F9F2B;  // 006F9F27 jmp 0x006F9F2B
    }
    c.eax = 0u;  // 006F9F29 xor eax, eax
loc_006F9F2B:
    c.eax = R32(c.eax);  // 006F9F2B mov eax, [eax]
    Push(c, 0x83E43796u);  // 006F9F2D push 0x83E43796
    Push(c, c.eax);  // 006F9F32 push eax
    CallAt(c, R32(0x9221A4u), 0x006F9F39);  // 006F9F33 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006F9F39 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 006F9F3C lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006F9F40 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F9F4D);  // 006F9F48 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006F9F4D mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006F9F51 pop edi
    c.esi = Pop(c);  // 006F9F52 pop esi
    c.ebp = Pop(c);  // 006F9F53 pop ebp
    W32(c.fs_base, c.ecx);  // 006F9F54 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F9F5B pop ebx
    c.esp = c.esp + 0x18u;  // 006F9F5C add esp, 0x18
    return Ret(c);  // 006F9F5F ret
}

// BroLvl_mons1_Event5MillBackDoor_WaitTillLoop_6FD4F0 (006FD4F0): the texts event5_mill_backDoor, targetname, event5_mill_backDoorKickNode, MON_E06L02_HAW_BrooklynCo, event5_axis_group3, md_200, event5_inside_mill, md_196; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_GetArgStrings, DynArray_Resize, BroLvl_mons1_KickOpenDoor_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, BroLvl_mons1_Ent_SetSightFlags_SetGoalPosFromNode, Scr_Free; the script interface's 0x9221C4, 0x9221CC, 0x92220C, 0x922220, 0x9221A4, 0x922DF4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_mons1_Event5MillBackDoor_WaitTillLoop_6FD4F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006FD4F0 push 0xFFFFFFFF
    Push(c, 0x3620CCu);  // 006FD4F2 push 0x3620CC
    c.eax = R32(c.fs_base);  // 006FD4F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FD4FD push eax
    W32(c.fs_base, c.esp);  // 006FD4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006FD505 sub esp, 0x28
    Push(c, c.ebx);  // 006FD508 push ebx
    Push(c, c.ebp);  // 006FD509 push ebp
    Push(c, c.esi);  // 006FD50A push esi
    Push(c, c.edi);  // 006FD50B push edi
    Push(c, 0x81A788u);  // 006FD50C push 0x81A788
    c.ecx = c.esp + 0x14u;  // 006FD511 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FD51A);  // 006FD515 call 0x0011EB50
    c.ebx = 0u;  // 006FD51A xor ebx, ebx
    Push(c, c.ebx);  // 006FD51C push ebx
    Push(c, c.ebx);  // 006FD51D push ebx
    Push(c, c.ebx);  // 006FD51E push ebx
    c.eax = c.esp + 0x1Cu;  // 006FD51F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006FD523 push 0xD786B4C
    Push(c, c.eax);  // 006FD528 push eax
    W32(c.esp + 0x54u, c.ebx);  // 006FD529 mov [esp+0x54], ebx
    CallAt(c, R32(0x9221C4u), 0x006FD533);  // 006FD52D call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006FD533 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006FD536 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006FD539 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 006FD53D mov [esp+0x1C], eax
    W32(c.esp + 0x40u, c.edi);  // 006FD541 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FD54A);  // 006FD545 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006FD54A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006FD54F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006FD558);  // 006FD553 call 0x0011EB50
    c.esi = 0x1u;  // 006FD558 mov esi, 0x01
    Push(c, 0x81BE04u);  // 006FD55D push 0x81BE04
    c.ecx = c.esp + 0x14u;  // 006FD562 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 006FD566 mov [esp+0x44], esi
    CallAt(c, 0x0011EB50, 0x006FD56F);  // 006FD56A call 0x0011EB50
    Push(c, c.ebx);  // 006FD56F push ebx
    Push(c, c.ebx);  // 006FD570 push ebx
    c.ecx = c.esp + 0x1Cu;  // 006FD571 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FD575 push ecx
    c.edx = c.esp + 0x1Cu;  // 006FD576 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006FD57A push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006FD57B mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221CCu), 0x006FD586);  // 006FD580 call [0x009221CC]
    c.ebp = c.eax;  // 006FD586 mov ebp, eax
    c.esp = c.esp + 0x10u;  // 006FD588 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006FD58D lea ecx, [esp+0x10]
    if (c.ebp == c.edi) c.ebp = c.ebx;  // 006FD591 cmovz ebp, ebx (flags of 006FD58B cmp ebp, edi)
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006FD594 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x006FD59E);  // 006FD599 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006FD59E lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edi);  // 006FD5A2 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FD5AB);  // 006FD5A6 call 0x0011D640
    Push(c, 0x81BDE8u);  // 006FD5AB push 0x81BDE8
    c.ecx = c.esp + 0x18u;  // 006FD5B0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006FD5B9);  // 006FD5B4 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006FD5B9 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006FD5BE mov eax, [eax+0xA78]
    Push(c, c.ebx);  // 006FD5C4 push ebx
    Push(c, 0xF7458E42u);  // 006FD5C5 push 0xF7458E42
    c.ecx = c.esp + 0x1Cu;  // 006FD5CA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FD5CE push ecx
    Push(c, c.eax);  // 006FD5CF push eax
    W32(c.esp + 0x50u, 0x3u);  // 006FD5D0 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x92220Cu), 0x006FD5DE);  // 006FD5D8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006FD5DE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006FD5E1 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edi);  // 006FD5E5 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FD5EE);  // 006FD5E9 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006FD5EE mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006FD5F4 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006FD5F9 push eax
    Push(c, c.ecx);  // 006FD5FA push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006FD5FB mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006FD601 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FD603 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006FD607 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006FD60E);  // 006FD609 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006FD60E add esp, 0x08
    W32(c.esp + 0x2Cu, c.ebx);  // 006FD611 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006FD615 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006FD619 mov [esp+0x34], ebx
    Push(c, 0x81BDD4u);  // 006FD61D push 0x81BDD4
    c.ecx = c.esp + 0x18u;  // 006FD622 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, 0x4u);  // 006FD626 mov dword ptr [esp+0x44], 0x04
    CallAt(c, 0x0011EB50, 0x006FD633);  // 006FD62E call 0x0011EB50
    Push(c, c.ebx);  // 006FD633 push ebx
    c.edx = c.esp + 0x30u;  // 006FD634 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FD638 push edx
    c.eax = 0x2D36ED4Eu;  // 006FD639 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006FD63E push eax
    c.eax = c.esp + 0x20u;  // 006FD63F lea eax, [esp+0x20]
    Push(c, c.eax);  // 006FD643 push eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 006FD644 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011F5D0, 0x006FD64E);  // 006FD649 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FD64E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006FD651 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006FD655 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006FD65F);  // 006FD65A call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 006FD65F mov eax, [esp+0x34]
    c.ecx = 0u;  // 006FD663 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006FD667 setnle cl
    if (c.ecx == c.ebx) goto loc_006FD6F9;  // 006FD66C jz 0x006FD6F9
    c.edi = 0u;  // 006FD672 xor edi, edi
loc_006FD674:
    c.ebx = c.esi - 0x1u;  // 006FD674 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 006FD679 jnb 0x006FD684
        c.ecx = R32(c.esp + 0x2Cu);  // 006FD67B mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006FD67F lea eax, [edi+ecx*1]
        goto loc_006FD698;  // 006FD682 jmp 0x006FD698
    }
    c.edx = c.esi + 0x3u;  // 006FD684 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006FD687 push edx
    Push(c, c.esi);  // 006FD688 push esi
    c.ecx = c.esp + 0x34u;  // 006FD689 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006FD692);  // 006FD68D call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006FD692 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006FD696 add eax, edi
loc_006FD698:
    c.eax = R32(c.eax);  // 006FD698 mov eax, [eax]
    Push(c, c.eax);  // 006FD69A push eax
    CallAt(c, R32(0x922220u), 0x006FD6A1);  // 006FD69B call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006FD6A1 add esp, 0x04
    if (c.eax == 0) goto loc_006FD6DC;  // 006FD6A6 jz 0x006FD6DC
    if (c.ebx < R32(c.esp + 0x34u)) {  // 006FD6AC jnb 0x006FD6B7
        c.ecx = R32(c.esp + 0x2Cu);  // 006FD6AE mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006FD6B2 lea eax, [edi+ecx*1]
        goto loc_006FD6CB;  // 006FD6B5 jmp 0x006FD6CB
    }
    c.edx = c.esi + 0x3u;  // 006FD6B7 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006FD6BA push edx
    Push(c, c.esi);  // 006FD6BB push esi
    c.ecx = c.esp + 0x34u;  // 006FD6BC lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006FD6C5);  // 006FD6C0 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006FD6C5 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006FD6C9 add eax, edi
loc_006FD6CB:
    c.eax = R32(c.eax);  // 006FD6CB mov eax, [eax]
    Push(c, 0xB91D07AAu);  // 006FD6CD push 0xB91D07AA
    Push(c, c.eax);  // 006FD6D2 push eax
    CallAt(c, R32(0x9221A4u), 0x006FD6D9);  // 006FD6D3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006FD6D9 add esp, 0x08
loc_006FD6DC:
    c.eax = R32(c.esp + 0x34u);  // 006FD6DC mov eax, [esp+0x34]
    c.esi = c.esi + 1u;  // 006FD6E0 inc esi
    c.edx = 0u;  // 006FD6E1 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006FD6E3 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006FD6E6 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006FD6EB setl dl
    c.ecx = c.edx;  // 006FD6EE mov ecx, edx
    if (c.ecx != 0) goto loc_006FD674;  // 006FD6F2 jnz 0x006FD674
    c.edi = c.edi | 0xFFFFFFFFu;  // 006FD6F4 or edi, 0xFFFFFFFF
    c.ebx = 0u;  // 006FD6F7 xor ebx, ebx
loc_006FD6F9:
    c.eax = R32(0x921FDCu);  // 006FD6F9 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006FD700 jz 0x006FD707
        c.ecx = c.eax + 0x4u;  // 006FD702 lea ecx, [eax+0x04]
        goto loc_006FD709;  // 006FD705 jmp 0x006FD709
    }
    c.ecx = 0u;  // 006FD707 xor ecx, ecx
loc_006FD709:
    c.edx = R32(c.esp + 0x1Cu);  // 006FD709 mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 006FD70D push ecx
    c.eax = c.esp;  // 006FD70E mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 006FD710 mov byte ptr [eax], 0x01
    W32(c.esp + 0x18u, c.esp);  // 006FD713 mov [esp+0x18], esp
    Push(c, c.ecx);  // 006FD717 push ecx
    c.eax = c.esp;  // 006FD718 mov eax, esp
    W32(c.eax, c.edx);  // 006FD71A mov [eax], edx
    c.edx = R32(0x921FDCu);  // 006FD71C mov edx, [0x00921FDC]
    c.edx = R32(c.edx + 0x9FCu);  // 006FD722 mov edx, [edx+0x9FC]
    W32(c.esp + 0x1Cu, c.esp);  // 006FD728 mov [esp+0x1C], esp
    Push(c, c.ebp);  // 006FD72C push ebp
    Push(c, c.ecx);  // 006FD72D push ecx
    c.eax = c.esp;  // 006FD72E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006FD730 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 006FD734 push ecx
    W32(c.eax, c.edx);  // 006FD735 mov [eax], edx
    c.ecx = R32(c.ecx);  // 006FD737 mov ecx, [ecx]
    c.eax = c.esp;  // 006FD739 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006FD73B mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006FD73F mov [eax], ecx
    CallAt(c, 0x006F9F60, 0x006FD746);  // 006FD741 call 0x006F9F60
    c.edx = R32(0x921FDCu);  // 006FD746 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006FD74C mov eax, [edx+0x9FC]
    Push(c, 0x40800000u);  // 006FD752 push 0x40800000
    Push(c, c.eax);  // 006FD757 push eax
    CallAt(c, R32(0x922DF4u), 0x006FD75E);  // 006FD758 call [0x00922DF4]
    c.ecx = R32(0x921FDCu);  // 006FD75E mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x928u);  // 006FD764 mov eax, [ecx+0x928]
    c.esi = c.ecx + 0x928u;  // 006FD76A lea esi, [ecx+0x928]
    c.esp = c.esp + 0x1Cu;  // 006FD770 add esp, 0x1C
    if (c.eax == c.ebx) goto loc_006FD7CF;  // 006FD775 jz 0x006FD7CF
    if (c.eax == c.edi) goto loc_006FD7CF;  // 006FD779 jz 0x006FD7CF
    c.edi = R32(c.ecx + 0x9FCu);  // 006FD77B mov edi, [ecx+0x9FC]
    Push(c, 0x10u);  // 006FD781 push 0x10
    CallAt(c, R32(0x922928u), 0x006FD789);  // 006FD783 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FD789 add esp, 0x04
    if (c.eax != c.ebx) {  // 006FD78E jz 0x006FD7B9
        Push(c, c.ebx);  // 006FD790 push ebx
        Push(c, c.eax);  // 006FD791 push eax
        Push(c, c.edi);  // 006FD792 push edi
        W32(c.eax, 0x7F4AACu);  // 006FD793 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6DF3E0u);  // 006FD799 mov dword ptr [eax+0x04], 0x6DF3E0
        Push(c, c.ebx);  // 006FD7A0 push ebx
        W32(c.eax + 0x8u, c.edi);  // 006FD7A1 mov [eax+0x08], edi
        c.ecx = R32(c.esi);  // 006FD7A4 mov ecx, [esi]
        Push(c, c.ebx);  // 006FD7A6 push ebx
        Push(c, c.ebx);  // 006FD7A7 push ebx
        W32(c.eax + 0xCu, c.ecx);  // 006FD7A8 mov [eax+0x0C], ecx
        CallAt(c, R32(0x92216Cu), 0x006FD7B1);  // 006FD7AB call [0x0092216C]
        c.esp = c.esp + 0x18u;  // 006FD7B1 add esp, 0x18
        goto loc_006FD878;  // 006FD7B4 jmp 0x006FD878
    }
    Push(c, c.ebx);  // 006FD7B9 push ebx
    c.eax = 0u;  // 006FD7BA xor eax, eax
    Push(c, c.eax);  // 006FD7BC push eax
    Push(c, c.edi);  // 006FD7BD push edi
    Push(c, c.ebx);  // 006FD7BE push ebx
    Push(c, c.ebx);  // 006FD7BF push ebx
    Push(c, c.ebx);  // 006FD7C0 push ebx
    CallAt(c, R32(0x92216Cu), 0x006FD7C7);  // 006FD7C1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006FD7C7 add esp, 0x18
    goto loc_006FD878;  // 006FD7CA jmp 0x006FD878
loc_006FD7CF:
    Push(c, 0x82DDA8u);  // 006FD7CF push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006FD7D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FD7DD);  // 006FD7D8 call 0x0011EB50
    SetLow8(c.ebx, 0x6u);  // 006FD7DD mov bl, 0x06
    Push(c, 0x81BDCCu);  // 006FD7DF push 0x81BDCC
    c.ecx = c.esp + 0x18u;  // 006FD7E4 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006FD7E8 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x006FD7F1);  // 006FD7EC call 0x0011EB50
    Push(c, 0x0u);  // 006FD7F1 push 0x00
    Push(c, 0x0u);  // 006FD7F3 push 0x00
    c.edx = c.esp + 0x18u;  // 006FD7F5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FD7F9 push edx
    c.eax = c.esp + 0x20u;  // 006FD7FA lea eax, [esp+0x20]
    Push(c, c.eax);  // 006FD7FE push eax
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 006FD7FF mov byte ptr [esp+0x50], 0x07
    CallAt(c, R32(0x9221CCu), 0x006FD80A);  // 006FD804 call [0x009221CC]
    c.esi = c.eax;  // 006FD80A mov esi, eax
    c.esp = c.esp + 0x10u;  // 006FD80C add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 006FD812 jnz 0x006FD816
        c.esi = 0u;  // 006FD814 xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 006FD816 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006FD81A mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006FD823);  // 006FD81E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006FD823 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006FD827 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006FD831);  // 006FD82C call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006FD831 mov ecx, [0x00921FDC]
    c.edi = R32(c.ecx + 0x9FCu);  // 006FD837 mov edi, [ecx+0x9FC]
    Push(c, 0x10u);  // 006FD83D push 0x10
    CallAt(c, R32(0x922928u), 0x006FD845);  // 006FD83F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FD845 add esp, 0x04
    if (c.eax != 0) {  // 006FD84A jz 0x006FD861
        W32(c.eax, 0x7F4AACu);  // 006FD84C mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6DF3E0u);  // 006FD852 mov dword ptr [eax+0x04], 0x6DF3E0
        W32(c.eax + 0x8u, c.edi);  // 006FD859 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 006FD85C mov [eax+0x0C], esi
        goto loc_006FD863;  // 006FD85F jmp 0x006FD863
    }
    c.eax = 0u;  // 006FD861 xor eax, eax
loc_006FD863:
    Push(c, 0x0u);  // 006FD863 push 0x00
    Push(c, c.eax);  // 006FD865 push eax
    Push(c, c.edi);  // 006FD866 push edi
    Push(c, 0x0u);  // 006FD867 push 0x00
    Push(c, 0x0u);  // 006FD869 push 0x00
    Push(c, 0x0u);  // 006FD86B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FD873);  // 006FD86D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006FD873 add esp, 0x18
    c.ebx = 0u;  // 006FD876 xor ebx, ebx
loc_006FD878:
    c.esi = R32(0x921FDCu);  // 006FD878 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x1Cu;  // 006FD87E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006FD882 push edx
    c.eax = c.esp + 0x18u;  // 006FD883 lea eax, [esp+0x18]
    c.esi = c.esi + 0x32Cu;  // 006FD887 add esi, 0x32C
    c.edi = 0xFC8EDA7Au;  // 006FD88D mov edi, 0xFC8EDA7A
    Push(c, c.eax);  // 006FD892 push eax
    c.ecx = c.esi;  // 006FD893 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 006FD895 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x006FD89E);  // 006FD899 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FD89E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 006FD8A1 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 006FD8A7 jnz 0x006FD8CA
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006FD8A9 mov cl, byte ptr [0x00922ED0]
        c.edx = c.esp + 0x1Cu;  // 006FD8AF lea edx, [esp+0x1C]
        Push(c, c.edx);  // 006FD8B3 push edx
        c.eax = c.esp + 0x18u;  // 006FD8B4 lea eax, [esp+0x18]
        W8(c.esp + 0x24u, uint8_t((c.ecx & 0xFF)));  // 006FD8B8 mov byte ptr [esp+0x24], cl
        Push(c, c.eax);  // 006FD8BC push eax
        c.ecx = c.esi;  // 006FD8BD mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 006FD8BF mov [esp+0x24], edi
        CallAt(c, 0x004608A0, 0x006FD8C8);  // 006FD8C3 call 0x004608A0
        c.eax = R32(c.eax);  // 006FD8C8 mov eax, [eax]
    }
    W8(c.eax + 0xCu, uint8_t(0x1u));  // 006FD8CA mov byte ptr [eax+0x0C], 0x01
    c.eax = R32(0x921FDCu);  // 006FD8CE mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006FD8D5 jz 0x006FD8DC
        c.eax = c.eax + 0x4u;  // 006FD8D7 add eax, 0x04
        goto loc_006FD8DE;  // 006FD8DA jmp 0x006FD8DE
    }
    c.eax = 0u;  // 006FD8DC xor eax, eax
loc_006FD8DE:
    c.eax = R32(c.eax);  // 006FD8DE mov eax, [eax]
    Push(c, c.edi);  // 006FD8E0 push edi
    Push(c, c.eax);  // 006FD8E1 push eax
    CallAt(c, R32(0x9221A4u), 0x006FD8E8);  // 006FD8E2 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006FD8E8 add esp, 0x08
    Push(c, 0x81BDB8u);  // 006FD8EB push 0x81BDB8
    c.ecx = c.esp + 0x18u;  // 006FD8F0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006FD8F9);  // 006FD8F4 call 0x0011EB50
    Push(c, c.ebx);  // 006FD8F9 push ebx
    Push(c, c.ebx);  // 006FD8FA push ebx
    Push(c, c.ebx);  // 006FD8FB push ebx
    c.ecx = c.esp + 0x20u;  // 006FD8FC lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006FD900 push 0xD786B4C
    Push(c, c.ecx);  // 006FD905 push ecx
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 006FD906 mov byte ptr [esp+0x54], 0x08
    CallAt(c, R32(0x9221C4u), 0x006FD911);  // 006FD90B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FD911 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006FD914 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006FD918 mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006FD91A mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006FD924);  // 006FD91F call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006FD924 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006FD929 push eax
    Push(c, c.ecx);  // 006FD92A push ecx
    c.eax = c.esp;  // 006FD92B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006FD92D mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006FD931 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006FD938);  // 006FD933 call 0x0011E570
    c.edx = R32(0x921FDCu);  // 006FD938 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006FD93E mov eax, [edx+0x9FC]
    Push(c, 0x40800000u);  // 006FD944 push 0x40800000
    Push(c, c.eax);  // 006FD949 push eax
    CallAt(c, R32(0x922DF4u), 0x006FD950);  // 006FD94A call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 006FD950 add esp, 0x10
    Push(c, 0x82DDA8u);  // 006FD953 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006FD958 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FD961);  // 006FD95C call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 006FD961 mov bl, 0x09
    Push(c, 0x81BDB0u);  // 006FD963 push 0x81BDB0
    c.ecx = c.esp + 0x18u;  // 006FD968 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006FD96C mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x006FD975);  // 006FD970 call 0x0011EB50
    Push(c, 0x0u);  // 006FD975 push 0x00
    Push(c, 0x0u);  // 006FD977 push 0x00
    c.ecx = c.esp + 0x18u;  // 006FD979 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006FD97D push ecx
    c.edx = c.esp + 0x20u;  // 006FD97E lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FD982 push edx
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 006FD983 mov byte ptr [esp+0x50], 0x0A
    CallAt(c, R32(0x9221CCu), 0x006FD98E);  // 006FD988 call [0x009221CC]
    c.esi = c.eax;  // 006FD98E mov esi, eax
    c.esp = c.esp + 0x10u;  // 006FD990 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 006FD996 jnz 0x006FD99A
        c.esi = 0u;  // 006FD998 xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 006FD99A lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006FD99E mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006FD9A7);  // 006FD9A2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006FD9A7 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006FD9AB mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006FD9B5);  // 006FD9B0 call 0x0011D640
    Push(c, c.esi);  // 006FD9B5 push esi
    Push(c, c.ecx);  // 006FD9B6 push ecx
    c.ecx = R32(0x921FDCu);  // 006FD9B7 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9FCu);  // 006FD9BD mov edx, [ecx+0x9FC]
    c.eax = c.esp;  // 006FD9C3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006FD9C5 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 006FD9C9 mov [eax], edx
    CallAt(c, 0x006DF3E0, 0x006FD9D0);  // 006FD9CB call 0x006DF3E0
    c.esi = R32(0x921FDCu);  // 006FD9D0 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FD9D6 add esp, 0x08
    c.eax = c.esp + 0x1Cu;  // 006FD9D9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006FD9DD push eax
    c.ecx = c.esp + 0x18u;  // 006FD9DE lea ecx, [esp+0x18]
    c.esi = c.esi + 0x32Cu;  // 006FD9E2 add esi, 0x32C
    Push(c, c.ecx);  // 006FD9E8 push ecx
    c.edi = 0xD457A20Bu;  // 006FD9E9 mov edi, 0xD457A20B
    c.ecx = c.esi;  // 006FD9EE mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 006FD9F0 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x006FD9F9);  // 006FD9F4 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 006FD9F9 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 006FD9FC mov ecx, [esp+0x14]
    if (c.ecx == c.eax) {  // 006FDA02 jnz 0x006FDA25
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006FDA04 mov dl, byte ptr [0x00922ED0]
        c.eax = c.esp + 0x1Cu;  // 006FDA0A lea eax, [esp+0x1C]
        Push(c, c.eax);  // 006FDA0E push eax
        c.ecx = c.esp + 0x28u;  // 006FDA0F lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 006FDA13 push ecx
        c.ecx = c.esi;  // 006FDA14 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 006FDA16 mov [esp+0x24], edi
        W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 006FDA1A mov byte ptr [esp+0x28], dl
        CallAt(c, 0x004608A0, 0x006FDA23);  // 006FDA1E call 0x004608A0
        c.ecx = R32(c.eax);  // 006FDA23 mov ecx, [eax]
    }
    W8(c.ecx + 0xCu, uint8_t(0x1u));  // 006FDA25 mov byte ptr [ecx+0x0C], 0x01
    c.eax = R32(0x921FDCu);  // 006FDA29 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FDA30 jz 0x006FDA37
        c.eax = c.eax + 0x4u;  // 006FDA32 add eax, 0x04
        goto loc_006FDA39;  // 006FDA35 jmp 0x006FDA39
    }
    c.eax = 0u;  // 006FDA37 xor eax, eax
loc_006FDA39:
    c.eax = R32(c.eax);  // 006FDA39 mov eax, [eax]
    Push(c, c.edi);  // 006FDA3B push edi
    Push(c, c.eax);  // 006FDA3C push eax
    CallAt(c, R32(0x9221A4u), 0x006FDA43);  // 006FDA3D call [0x009221A4]
    c.eax = R32(c.esp + 0x34u);  // 006FDA43 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006FDA47 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006FDA4C mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != 0) {  // 006FDA54 jz 0x006FDA5F
        Push(c, c.eax);  // 006FDA56 push eax
        CallAt(c, 0x002F5E10, 0x006FDA5C);  // 006FDA57 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FDA5C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 006FDA5F mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006FDA63 pop edi
    c.esi = Pop(c);  // 006FDA64 pop esi
    c.ebp = Pop(c);  // 006FDA65 pop ebp
    W32(c.fs_base, c.ecx);  // 006FDA66 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FDA6D pop ebx
    c.esp = c.esp + 0x34u;  // 006FDA6E add esp, 0x34
    return Ret(c);  // 006FDA71 ret
}

// BroLvl_mons1_Event1MillingDrones_WaitNotify_71B390 (0071B390): the texts ev1_milling1, script_model, ev1_milling2, ev1_milling3, c_1stInffall_Multi_4M, millers, delete intro drones; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScrWait_NotifyName; the script interface's 0x9221C4, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922674, 0x922C44, 0x9225F0, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_mons1_Event1MillingDrones_WaitNotify_71B390(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071B390 push 0xFFFFFFFF
    Push(c, 0x363602u);  // 0071B392 push 0x363602
    c.eax = R32(c.fs_base);  // 0071B397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071B39D push eax
    W32(c.fs_base, c.esp);  // 0071B39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0071B3A5 sub esp, 0x38
    Push(c, c.ebx);  // 0071B3A8 push ebx
    Push(c, c.ebp);  // 0071B3A9 push ebp
    Push(c, c.esi);  // 0071B3AA push esi
    Push(c, c.edi);  // 0071B3AB push edi
    Push(c, 0x81C724u);  // 0071B3AC push 0x81C724
    c.ecx = c.esp + 0x14u;  // 0071B3B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B3BA);  // 0071B3B5 call 0x0011EB50
    Push(c, 0x0u);  // 0071B3BA push 0x00
    Push(c, 0x0u);  // 0071B3BC push 0x00
    Push(c, 0x0u);  // 0071B3BE push 0x00
    c.eax = c.esp + 0x1Cu;  // 0071B3C0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0071B3C4 push 0xD786B4C
    Push(c, c.eax);  // 0071B3C9 push eax
    W32(c.esp + 0x64u, 0x0u);  // 0071B3CA mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x0071B3D8);  // 0071B3D2 call [0x009221C4]
    c.edi = c.eax;  // 0071B3D8 mov edi, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 0071B3DA or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0071B3DD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071B3E0 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 0071B3E4 mov [esp+0x24], edi
    W32(c.esp + 0x50u, c.esi);  // 0071B3E8 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B3F1);  // 0071B3EC call 0x0011D640
    Push(c, 0x83AB98u);  // 0071B3F1 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071B3F6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B3FF);  // 0071B3FA call 0x0011EB50
    c.ecx = c.esp + 0x3Cu;  // 0071B3FF lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 0071B403 push edi
    Push(c, c.ecx);  // 0071B404 push ecx
    W32(c.esp + 0x58u, 0x1u);  // 0071B405 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x922B20u), 0x0071B413);  // 0071B40D call [0x00922B20]
    c.edx = R32(c.eax);  // 0071B413 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0071B415 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071B419 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0071B41C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071B420 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0071B423 push 0x00
    c.eax = c.esp + 0x3Cu;  // 0071B425 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0071B429 push eax
    c.ecx = c.esp + 0x20u;  // 0071B42A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071B42E push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0071B42F mov [esp+0x4C], edx
    CallAt(c, R32(0x9222F0u), 0x0071B439);  // 0071B433 call [0x009222F0]
    c.ebx = c.eax;  // 0071B439 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 0071B43B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071B43E lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebx);  // 0071B442 mov [esp+0x18], ebx
    W32(c.esp + 0x50u, c.esi);  // 0071B446 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B44F);  // 0071B44A call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 0071B44F lea edx, [esp+0x3C]
    Push(c, c.edi);  // 0071B453 push edi
    Push(c, c.edx);  // 0071B454 push edx
    CallAt(c, R32(0x922BA0u), 0x0071B45B);  // 0071B455 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0071B45B mov edx, [eax]
    Push(c, c.ecx);  // 0071B45D push ecx
    c.ecx = c.esp;  // 0071B45E mov ecx, esp
    W32(c.ecx, c.edx);  // 0071B460 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0071B462 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071B465 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0071B468 mov [ecx+0x04], edx
    Push(c, c.ebx);  // 0071B46B push ebx
    W32(c.ecx + 0x8u, c.eax);  // 0071B46C mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0071B475);  // 0071B46F call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071B475 add esp, 0x10
    Push(c, 0x81C714u);  // 0071B478 push 0x81C714
    c.ecx = c.esp + 0x14u;  // 0071B47D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B486);  // 0071B481 call 0x0011EB50
    Push(c, 0x0u);  // 0071B486 push 0x00
    Push(c, 0x0u);  // 0071B488 push 0x00
    Push(c, 0x0u);  // 0071B48A push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0071B48C lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0071B490 push 0xD786B4C
    Push(c, c.ecx);  // 0071B495 push ecx
    W32(c.esp + 0x64u, 0x2u);  // 0071B496 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x0071B4A4);  // 0071B49E call [0x009221C4]
    c.edi = c.eax;  // 0071B4A4 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0071B4A6 add esp, 0x14
    W32(c.esp + 0x28u, c.edi);  // 0071B4A9 mov [esp+0x28], edi
    W32(c.esp + 0x50u, c.esi);  // 0071B4AD mov [esp+0x50], esi
    c.ecx = c.esp + 0x10u;  // 0071B4B1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0071B4BA);  // 0071B4B5 call 0x0011D640
    Push(c, 0x83AB98u);  // 0071B4BA push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071B4BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B4C8);  // 0071B4C3 call 0x0011EB50
    c.edx = c.esp + 0x3Cu;  // 0071B4C8 lea edx, [esp+0x3C]
    Push(c, c.edi);  // 0071B4CC push edi
    Push(c, c.edx);  // 0071B4CD push edx
    W32(c.esp + 0x58u, 0x3u);  // 0071B4CE mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x922B20u), 0x0071B4DC);  // 0071B4D6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071B4DC mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0071B4DE mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071B4E2 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0071B4E5 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0071B4E9 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0071B4EC push 0x00
    c.ecx = c.esp + 0x3Cu;  // 0071B4EE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0071B4F2 push ecx
    c.edx = c.esp + 0x20u;  // 0071B4F3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071B4F7 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0071B4F8 mov [esp+0x4C], eax
    CallAt(c, R32(0x9222F0u), 0x0071B502);  // 0071B4FC call [0x009222F0]
    c.ebp = c.eax;  // 0071B502 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 0071B504 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071B507 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 0071B50B mov [esp+0x1C], ebp
    W32(c.esp + 0x50u, c.esi);  // 0071B50F mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B518);  // 0071B513 call 0x0011D640
    c.eax = c.esp + 0x3Cu;  // 0071B518 lea eax, [esp+0x3C]
    Push(c, c.edi);  // 0071B51C push edi
    Push(c, c.eax);  // 0071B51D push eax
    CallAt(c, R32(0x922BA0u), 0x0071B524);  // 0071B51E call [0x00922BA0]
    c.edx = R32(c.eax);  // 0071B524 mov edx, [eax]
    Push(c, c.ecx);  // 0071B526 push ecx
    c.ecx = c.esp;  // 0071B527 mov ecx, esp
    W32(c.ecx, c.edx);  // 0071B529 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0071B52B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071B52E mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0071B531 mov [ecx+0x04], edx
    Push(c, c.ebp);  // 0071B534 push ebp
    W32(c.ecx + 0x8u, c.eax);  // 0071B535 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0071B53E);  // 0071B538 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071B53E add esp, 0x10
    Push(c, 0x81C704u);  // 0071B541 push 0x81C704
    c.ecx = c.esp + 0x14u;  // 0071B546 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B54F);  // 0071B54A call 0x0011EB50
    Push(c, 0x0u);  // 0071B54F push 0x00
    Push(c, 0x0u);  // 0071B551 push 0x00
    Push(c, 0x0u);  // 0071B553 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0071B555 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0071B559 push 0xD786B4C
    Push(c, c.ecx);  // 0071B55E push ecx
    W32(c.esp + 0x64u, 0x4u);  // 0071B55F mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x0071B56D);  // 0071B567 call [0x009221C4]
    c.edi = c.eax;  // 0071B56D mov edi, eax
    c.esp = c.esp + 0x14u;  // 0071B56F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071B572 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 0071B576 mov [esp+0x14], edi
    W32(c.esp + 0x50u, c.esi);  // 0071B57A mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B583);  // 0071B57E call 0x0011D640
    Push(c, 0x83AB98u);  // 0071B583 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071B588 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B591);  // 0071B58C call 0x0011EB50
    c.edx = c.esp + 0x3Cu;  // 0071B591 lea edx, [esp+0x3C]
    Push(c, c.edi);  // 0071B595 push edi
    Push(c, c.edx);  // 0071B596 push edx
    W32(c.esp + 0x58u, 0x5u);  // 0071B597 mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x922B20u), 0x0071B5A5);  // 0071B59F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071B5A5 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0071B5A7 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071B5AB mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0071B5AE mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0071B5B2 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0071B5B5 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 0071B5B7 lea ecx, [esp+0x3C]
    W32(c.esp + 0x44u, c.eax);  // 0071B5BB mov [esp+0x44], eax
    Push(c, c.ecx);  // 0071B5BF push ecx
    c.edx = c.esp + 0x20u;  // 0071B5C0 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071B5C4 push edx
    CallAt(c, R32(0x9222F0u), 0x0071B5CB);  // 0071B5C5 call [0x009222F0]
    c.edi = c.eax;  // 0071B5CB mov edi, eax
    c.esp = c.esp + 0x14u;  // 0071B5CD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071B5D0 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 0071B5D4 mov [esp+0x20], edi
    W32(c.esp + 0x50u, c.esi);  // 0071B5D8 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B5E1);  // 0071B5DC call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0071B5E1 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0071B5E5 push eax
    c.ecx = c.esp + 0x40u;  // 0071B5E6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0071B5EA push ecx
    CallAt(c, R32(0x922BA0u), 0x0071B5F1);  // 0071B5EB call [0x00922BA0]
    Push(c, c.ecx);  // 0071B5F1 push ecx
    c.ecx = R32(c.eax);  // 0071B5F2 mov ecx, [eax]
    c.edx = c.esp;  // 0071B5F4 mov edx, esp
    W32(c.edx, c.ecx);  // 0071B5F6 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0071B5F8 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071B5FB mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0071B5FE mov [edx+0x04], ecx
    Push(c, c.edi);  // 0071B601 push edi
    W32(c.edx + 0x8u, c.eax);  // 0071B602 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0071B60B);  // 0071B605 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071B60B add esp, 0x10
    Push(c, 0x81BE5Cu);  // 0071B60E push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0071B613 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B61C);  // 0071B617 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0071B61C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0071B620 push ecx
    Push(c, c.ebx);  // 0071B621 push ebx
    W32(c.esp + 0x58u, 0x6u);  // 0071B622 mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x922674u), 0x0071B630);  // 0071B62A call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071B630 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071B633 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 0071B637 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B640);  // 0071B63B call 0x0011D640
    Push(c, 0x81BE5Cu);  // 0071B640 push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0071B645 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B64E);  // 0071B649 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0071B64E lea edx, [esp+0x10]
    Push(c, c.edx);  // 0071B652 push edx
    Push(c, c.ebp);  // 0071B653 push ebp
    W32(c.esp + 0x58u, 0x7u);  // 0071B654 mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x922674u), 0x0071B662);  // 0071B65C call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071B662 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071B665 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 0071B669 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B672);  // 0071B66D call 0x0011D640
    Push(c, 0x81BE5Cu);  // 0071B672 push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0071B677 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B680);  // 0071B67B call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0071B680 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071B684 push eax
    Push(c, c.edi);  // 0071B685 push edi
    W32(c.esp + 0x58u, 0x8u);  // 0071B686 mov dword ptr [esp+0x58], 0x08
    CallAt(c, R32(0x922674u), 0x0071B694);  // 0071B68E call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071B694 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071B697 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 0071B69B mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B6A4);  // 0071B69F call 0x0011D640
    Push(c, 0x81C6FCu);  // 0071B6A4 push 0x81C6FC
    c.ecx = c.esp + 0x14u;  // 0071B6A9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B6B2);  // 0071B6AD call 0x0011EB50
    Push(c, c.ecx);  // 0071B6B2 push ecx
    c.edx = c.esp + 0x14u;  // 0071B6B3 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0071B6B7 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0071B6B9 mov [esp+0x30], esp
    Push(c, c.edx);  // 0071B6BD push edx
    W32(c.esp + 0x58u, 0x9u);  // 0071B6BE mov dword ptr [esp+0x58], 0x09
    CallAt(c, 0x0011D5E0, 0x0071B6CB);  // 0071B6C6 call 0x0011D5E0
    Push(c, c.ebx);  // 0071B6CB push ebx
    CallAt(c, R32(0x922C44u), 0x0071B6D2);  // 0071B6CC call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071B6D2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071B6D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 0071B6D9 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B6E2);  // 0071B6DD call 0x0011D640
    Push(c, 0x81C6FCu);  // 0071B6E2 push 0x81C6FC
    c.ecx = c.esp + 0x14u;  // 0071B6E7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B6F0);  // 0071B6EB call 0x0011EB50
    Push(c, c.ecx);  // 0071B6F0 push ecx
    c.eax = c.esp + 0x14u;  // 0071B6F1 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0071B6F5 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0071B6F7 mov [esp+0x30], esp
    Push(c, c.eax);  // 0071B6FB push eax
    W32(c.esp + 0x58u, 0xAu);  // 0071B6FC mov dword ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011D5E0, 0x0071B709);  // 0071B704 call 0x0011D5E0
    Push(c, c.ebp);  // 0071B709 push ebp
    CallAt(c, R32(0x922C44u), 0x0071B710);  // 0071B70A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071B710 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071B713 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 0071B717 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B720);  // 0071B71B call 0x0011D640
    Push(c, 0x81C6FCu);  // 0071B720 push 0x81C6FC
    c.ecx = c.esp + 0x14u;  // 0071B725 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B72E);  // 0071B729 call 0x0011EB50
    Push(c, c.ecx);  // 0071B72E push ecx
    c.edx = c.esp + 0x14u;  // 0071B72F lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0071B733 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0071B735 mov [esp+0x30], esp
    Push(c, c.edx);  // 0071B739 push edx
    W32(c.esp + 0x58u, 0xBu);  // 0071B73A mov dword ptr [esp+0x58], 0x0B
    CallAt(c, 0x0011D5E0, 0x0071B747);  // 0071B742 call 0x0011D5E0
    Push(c, c.edi);  // 0071B747 push edi
    CallAt(c, R32(0x922C44u), 0x0071B74E);  // 0071B748 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071B74E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071B751 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 0071B755 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B75E);  // 0071B759 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0071B75E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071B762 push eax
    c.ecx = c.esp + 0x1Cu;  // 0071B763 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x0071B76C);  // 0071B767 call 0x0011A170
    Push(c, c.eax);  // 0071B76C push eax
    c.ecx = c.esp + 0x30u;  // 0071B76D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0071B771 push ecx
    W32(c.esp + 0x58u, 0xCu);  // 0071B772 mov dword ptr [esp+0x58], 0x0C
    CallAt(c, 0x0011D8B0, 0x0071B77F);  // 0071B77A call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071B77F mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071B785 add esp, 0x08
    Push(c, c.eax);  // 0071B788 push eax
    c.ecx = c.ecx + 0x238u;  // 0071B789 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071B794);  // 0071B78F call 0x00461120
    Push(c, c.eax);  // 0071B794 push eax
    Push(c, c.ebx);  // 0071B795 push ebx
    CallAt(c, R32(0x9225F0u), 0x0071B79C);  // 0071B796 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071B79C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071B79F lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 0071B7A3 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B7AC);  // 0071B7A7 call 0x0011D640
    c.edx = c.esp + 0x18u;  // 0071B7AC lea edx, [esp+0x18]
    Push(c, c.edx);  // 0071B7B0 push edx
    c.ecx = c.esp + 0x20u;  // 0071B7B1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011A170, 0x0071B7BA);  // 0071B7B5 call 0x0011A170
    Push(c, c.eax);  // 0071B7BA push eax
    c.eax = c.esp + 0x30u;  // 0071B7BB lea eax, [esp+0x30]
    Push(c, c.eax);  // 0071B7BF push eax
    W32(c.esp + 0x58u, 0xDu);  // 0071B7C0 mov dword ptr [esp+0x58], 0x0D
    CallAt(c, 0x0011D8B0, 0x0071B7CD);  // 0071B7C8 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071B7CD mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071B7D3 add esp, 0x08
    Push(c, c.eax);  // 0071B7D6 push eax
    c.ecx = c.ecx + 0x238u;  // 0071B7D7 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071B7E2);  // 0071B7DD call 0x00461120
    Push(c, c.eax);  // 0071B7E2 push eax
    Push(c, c.ebp);  // 0071B7E3 push ebp
    CallAt(c, R32(0x9225F0u), 0x0071B7EA);  // 0071B7E4 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071B7EA add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0071B7ED lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.esi);  // 0071B7F1 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B7FA);  // 0071B7F5 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0071B7FA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071B7FE push ecx
    c.ecx = c.esp + 0x24u;  // 0071B7FF lea ecx, [esp+0x24]
    CallAt(c, 0x0011A170, 0x0071B808);  // 0071B803 call 0x0011A170
    Push(c, c.eax);  // 0071B808 push eax
    c.edx = c.esp + 0x30u;  // 0071B809 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0071B80D push edx
    W32(c.esp + 0x58u, 0xEu);  // 0071B80E mov dword ptr [esp+0x58], 0x0E
    CallAt(c, 0x0011D8B0, 0x0071B81B);  // 0071B816 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071B81B mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071B821 add esp, 0x08
    Push(c, c.eax);  // 0071B824 push eax
    c.ecx = c.ecx + 0x238u;  // 0071B825 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071B830);  // 0071B82B call 0x00461120
    Push(c, c.eax);  // 0071B830 push eax
    Push(c, c.edi);  // 0071B831 push edi
    CallAt(c, R32(0x9225F0u), 0x0071B838);  // 0071B832 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071B838 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0071B83B lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.esi);  // 0071B83F mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0071B848);  // 0071B843 call 0x0011D640
    Push(c, 0xCu);  // 0071B848 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071B850);  // 0071B84A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071B850 add esp, 0x04
    if (c.eax != 0) {  // 0071B855 jz 0x0071B869
        W32(c.eax, 0x7F5BA0u);  // 0071B857 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7086D0u);  // 0071B85D mov dword ptr [eax+0x04], 0x7086D0
        W32(c.eax + 0x8u, c.ebx);  // 0071B864 mov [eax+0x08], ebx
        goto loc_0071B86B;  // 0071B867 jmp 0x0071B86B
    }
    c.eax = 0u;  // 0071B869 xor eax, eax
loc_0071B86B:
    Push(c, 0x0u);  // 0071B86B push 0x00
    Push(c, c.eax);  // 0071B86D push eax
    Push(c, c.ebx);  // 0071B86E push ebx
    Push(c, 0x0u);  // 0071B86F push 0x00
    Push(c, 0x0u);  // 0071B871 push 0x00
    Push(c, 0x0u);  // 0071B873 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071B87B);  // 0071B875 call [0x0092216C]
    Push(c, 0xCu);  // 0071B87B push 0x0C
    CallAt(c, R32(0x922928u), 0x0071B883);  // 0071B87D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071B883 add esp, 0x1C
    if (c.eax != 0) {  // 0071B888 jz 0x0071B89C
        W32(c.eax, 0x7F5BA0u);  // 0071B88A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x708800u);  // 0071B890 mov dword ptr [eax+0x04], 0x708800
        W32(c.eax + 0x8u, c.ebp);  // 0071B897 mov [eax+0x08], ebp
        goto loc_0071B89E;  // 0071B89A jmp 0x0071B89E
    }
    c.eax = 0u;  // 0071B89C xor eax, eax
loc_0071B89E:
    Push(c, 0x0u);  // 0071B89E push 0x00
    Push(c, c.eax);  // 0071B8A0 push eax
    Push(c, c.ebp);  // 0071B8A1 push ebp
    Push(c, 0x0u);  // 0071B8A2 push 0x00
    Push(c, 0x0u);  // 0071B8A4 push 0x00
    Push(c, 0x0u);  // 0071B8A6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071B8AE);  // 0071B8A8 call [0x0092216C]
    Push(c, 0xCu);  // 0071B8AE push 0x0C
    CallAt(c, R32(0x922928u), 0x0071B8B6);  // 0071B8B0 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071B8B6 add esp, 0x1C
    if (c.eax != 0) {  // 0071B8BB jz 0x0071B8CF
        W32(c.eax, 0x7F5BA0u);  // 0071B8BD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x708930u);  // 0071B8C3 mov dword ptr [eax+0x04], 0x708930
        W32(c.eax + 0x8u, c.edi);  // 0071B8CA mov [eax+0x08], edi
        goto loc_0071B8D1;  // 0071B8CD jmp 0x0071B8D1
    }
    c.eax = 0u;  // 0071B8CF xor eax, eax
loc_0071B8D1:
    Push(c, 0x0u);  // 0071B8D1 push 0x00
    Push(c, c.eax);  // 0071B8D3 push eax
    Push(c, c.edi);  // 0071B8D4 push edi
    Push(c, 0x0u);  // 0071B8D5 push 0x00
    Push(c, 0x0u);  // 0071B8D7 push 0x00
    Push(c, 0x0u);  // 0071B8D9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071B8E1);  // 0071B8DB call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 0071B8E1 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 0071B8E5 push eax
    CallAt(c, R32(0x922540u), 0x0071B8EC);  // 0071B8E6 call [0x00922540]
    c.ecx = R32(c.esp + 0x44u);  // 0071B8EC mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 0071B8F0 push ecx
    CallAt(c, R32(0x922540u), 0x0071B8F7);  // 0071B8F1 call [0x00922540]
    c.edx = R32(c.esp + 0x34u);  // 0071B8F7 mov edx, [esp+0x34]
    Push(c, c.edx);  // 0071B8FB push edx
    CallAt(c, R32(0x922540u), 0x0071B902);  // 0071B8FC call [0x00922540]
    c.eax = R32(0x921FDCu);  // 0071B902 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0071B907 add esp, 0x24
    if (c.eax != 0) {  // 0071B90C jz 0x0071B913
        c.ecx = c.eax + 0x4u;  // 0071B90E lea ecx, [eax+0x04]
        goto loc_0071B915;  // 0071B911 jmp 0x0071B915
    }
    c.ecx = 0u;  // 0071B913 xor ecx, ecx
loc_0071B915:
    Push(c, 0x81C6E8u);  // 0071B915 push 0x81C6E8
    Push(c, c.ecx);  // 0071B91A push ecx
    c.ecx = R32(c.ecx);  // 0071B91B mov ecx, [ecx]
    c.eax = c.esp;  // 0071B91D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0071B91F mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0071B923 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0071B92A);  // 0071B925 call 0x0011E750
    Push(c, c.ebx);  // 0071B92A push ebx
    CallAt(c, R32(0x922540u), 0x0071B931);  // 0071B92B call [0x00922540]
    Push(c, c.ebp);  // 0071B931 push ebp
    CallAt(c, R32(0x922540u), 0x0071B938);  // 0071B932 call [0x00922540]
    Push(c, c.edi);  // 0071B938 push edi
    CallAt(c, R32(0x922540u), 0x0071B93F);  // 0071B939 call [0x00922540]
    c.ecx = R32(c.esp + 0x5Cu);  // 0071B93F mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x14u;  // 0071B943 add esp, 0x14
    c.edi = Pop(c);  // 0071B946 pop edi
    c.esi = Pop(c);  // 0071B947 pop esi
    c.ebp = Pop(c);  // 0071B948 pop ebp
    W32(c.fs_base, c.ecx);  // 0071B949 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071B950 pop ebx
    c.esp = c.esp + 0x44u;  // 0071B951 add esp, 0x44
    return Ret(c);  // 0071B954 ret
}

// BroLvl_mons1_Truck2Driver_Wait_71BDD0 (0071BDD0): the texts truck2, script_model, c_1stInffall_Multi_4M, driver, tag_driver, targetname, skipto, rail, checkpoint, chk_rail, truck; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScrHandle_GetString2B48, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrValue_GetString22D8, ScriptString_Equals, Scr_Wait; the script interface's 0x9221C4, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922674, 0x922C44, 0x9225F0, 0x9224F4, 0x922928, 0x92216C, 0x9221D0, 0x92287C, 0x922880, 0x922540; an SEH frame
void BroLvl_mons1_Truck2Driver_Wait_71BDD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0071BDD0 push 0xFFFFFFFF
    Push(c, 0x3636E8u);  // 0071BDD2 push 0x3636E8
    c.eax = R32(c.fs_base);  // 0071BDD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071BDDD push eax
    W32(c.fs_base, c.esp);  // 0071BDDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0071BDE5 sub esp, 0x2C
    Push(c, c.ebx);  // 0071BDE8 push ebx
    Push(c, c.ebp);  // 0071BDE9 push ebp
    Push(c, c.esi);  // 0071BDEA push esi
    Push(c, c.edi);  // 0071BDEB push edi
    c.ebx = 0u;  // 0071BDEC xor ebx, ebx
    Push(c, 0x81C744u);  // 0071BDEE push 0x81C744
    c.ecx = c.esp + 0x18u;  // 0071BDF3 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.ebx);  // 0071BDF7 mov [esp+0x18], ebx
    CallAt(c, 0x0011EB50, 0x0071BE00);  // 0071BDFB call 0x0011EB50
    Push(c, c.ebx);  // 0071BE00 push ebx
    Push(c, c.ebx);  // 0071BE01 push ebx
    Push(c, c.ebx);  // 0071BE02 push ebx
    c.eax = c.esp + 0x20u;  // 0071BE03 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0071BE07 push 0xD786B4C
    Push(c, c.eax);  // 0071BE0C push eax
    W32(c.esp + 0x58u, c.ebx);  // 0071BE0D mov [esp+0x58], ebx
    CallAt(c, R32(0x9221C4u), 0x0071BE17);  // 0071BE11 call [0x009221C4]
    c.ecx = R32(0x921FDCu);  // 0071BE17 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x868u, c.eax);  // 0071BE1D mov [ecx+0x868], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 0071BE23 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0071BE26 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0071BE29 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071BE2D mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071BE36);  // 0071BE31 call 0x0011D640
    Push(c, 0x83AB98u);  // 0071BE36 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 0071BE3B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071BE44);  // 0071BE3F call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0071BE44 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x868u);  // 0071BE4A mov eax, [edx+0x868]
    Push(c, c.eax);  // 0071BE50 push eax
    c.ecx = c.esp + 0x34u;  // 0071BE51 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0071BE55 push ecx
    W32(c.esp + 0x4Cu, 0x1u);  // 0071BE56 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x922B20u), 0x0071BE64);  // 0071BE5E call [0x00922B20]
    c.edx = R32(c.eax);  // 0071BE64 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0071BE66 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071BE6A mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0071BE6D mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071BE71 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 0071BE74 push ebx
    c.eax = c.esp + 0x30u;  // 0071BE75 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0071BE79 push eax
    c.ecx = c.esp + 0x24u;  // 0071BE7A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071BE7E push ecx
    W32(c.esp + 0x40u, c.edx);  // 0071BE7F mov [esp+0x40], edx
    CallAt(c, R32(0x9222F0u), 0x0071BE89);  // 0071BE83 call [0x009222F0]
    c.esi = c.eax;  // 0071BE89 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0071BE8B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0071BE8E lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.esi);  // 0071BE92 mov [esp+0x1C], esi
    W32(c.esp + 0x44u, c.edi);  // 0071BE96 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071BE9F);  // 0071BE9A call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071BE9F mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x868u);  // 0071BEA5 mov eax, [edx+0x868]
    Push(c, c.eax);  // 0071BEAB push eax
    c.ecx = c.esp + 0x34u;  // 0071BEAC lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0071BEB0 push ecx
    CallAt(c, R32(0x922BA0u), 0x0071BEB7);  // 0071BEB1 call [0x00922BA0]
    Push(c, c.ecx);  // 0071BEB7 push ecx
    c.ecx = R32(c.eax);  // 0071BEB8 mov ecx, [eax]
    c.edx = c.esp;  // 0071BEBA mov edx, esp
    W32(c.edx, c.ecx);  // 0071BEBC mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0071BEBE mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071BEC1 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0071BEC4 mov [edx+0x04], ecx
    Push(c, c.esi);  // 0071BEC7 push esi
    W32(c.edx + 0x8u, c.eax);  // 0071BEC8 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0071BED1);  // 0071BECB call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071BED1 add esp, 0x10
    Push(c, 0x81BE5Cu);  // 0071BED4 push 0x81BE5C
    c.ecx = c.esp + 0x18u;  // 0071BED9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071BEE2);  // 0071BEDD call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0071BEE2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071BEE6 push ecx
    Push(c, c.esi);  // 0071BEE7 push esi
    W32(c.esp + 0x4Cu, 0x2u);  // 0071BEE8 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x922674u), 0x0071BEF6);  // 0071BEF0 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071BEF6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071BEF9 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071BEFD mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071BF06);  // 0071BF01 call 0x0011D640
    Push(c, 0x7FC068u);  // 0071BF06 push 0x7FC068
    c.ecx = c.esp + 0x18u;  // 0071BF0B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071BF14);  // 0071BF0F call 0x0011EB50
    Push(c, c.ecx);  // 0071BF14 push ecx
    c.edx = c.esp + 0x18u;  // 0071BF15 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0071BF19 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071BF1B mov [esp+0x24], esp
    Push(c, c.edx);  // 0071BF1F push edx
    W32(c.esp + 0x4Cu, 0x3u);  // 0071BF20 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011D5E0, 0x0071BF2D);  // 0071BF28 call 0x0011D5E0
    Push(c, c.esi);  // 0071BF2D push esi
    CallAt(c, R32(0x922C44u), 0x0071BF34);  // 0071BF2E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071BF34 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071BF37 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071BF3B mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071BF44);  // 0071BF3F call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0071BF44 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0071BF48 push eax
    c.ecx = c.esp + 0x20u;  // 0071BF49 lea ecx, [esp+0x20]
    CallAt(c, 0x0011A170, 0x0071BF52);  // 0071BF4D call 0x0011A170
    Push(c, c.eax);  // 0071BF52 push eax
    c.ecx = c.esp + 0x24u;  // 0071BF53 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071BF57 push ecx
    W32(c.esp + 0x4Cu, 0x4u);  // 0071BF58 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D8B0, 0x0071BF65);  // 0071BF60 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071BF65 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071BF6B add esp, 0x08
    Push(c, c.eax);  // 0071BF6E push eax
    c.ecx = c.ecx + 0x238u;  // 0071BF6F add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071BF7A);  // 0071BF75 call 0x00461120
    Push(c, c.eax);  // 0071BF7A push eax
    Push(c, c.esi);  // 0071BF7B push esi
    CallAt(c, R32(0x9225F0u), 0x0071BF82);  // 0071BF7C call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071BF82 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071BF85 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071BF89 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071BF92);  // 0071BF8D call 0x0011D640
    Push(c, 0x7F5C28u);  // 0071BF92 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 0071BF97 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071BFA0);  // 0071BF9B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071BFA0 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 0071BFA3 mov edx, [0x00921FDC]
    Push(c, c.ebx);  // 0071BFA9 push ebx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071BFAA movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071BFB0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071BFB6 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071BFBC movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071BFC2 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071BFC8 movss [esp+0x3C], xmm0
    c.eax = R32(c.edx + 0x868u);  // 0071BFCE mov eax, [edx+0x868]
    c.ecx = c.esp + 0x28u;  // 0071BFD4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071BFD8 push ecx
    c.edx = c.esp + 0x38u;  // 0071BFD9 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0071BFDD push edx
    c.ecx = c.esp + 0x20u;  // 0071BFDE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071BFE2 push ecx
    Push(c, c.eax);  // 0071BFE3 push eax
    Push(c, c.esi);  // 0071BFE4 push esi
    W32(c.esp + 0x5Cu, 0x5u);  // 0071BFE5 mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9224F4u), 0x0071BFF3);  // 0071BFED call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0071BFF3 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0071BFF6 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071BFFA mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C003);  // 0071BFFE call 0x0011D640
    c.ebp = R32(0x921FDCu);  // 0071C003 mov ebp, [0x00921FDC]
    Push(c, 0x10u);  // 0071C009 push 0x10
    c.ebp = c.ebp + 0x868u;  // 0071C00B add ebp, 0x868
    CallAt(c, R32(0x922928u), 0x0071C017);  // 0071C011 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071C017 add esp, 0x04
    if (c.eax != c.ebx) {  // 0071C01C jz 0x0071C036
        W32(c.eax, 0x7F4A28u);  // 0071C01E mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x708500u);  // 0071C024 mov dword ptr [eax+0x04], 0x708500
        W32(c.eax + 0x8u, c.esi);  // 0071C02B mov [eax+0x08], esi
        c.edx = R32(c.ebp);  // 0071C02E mov edx, [ebp]
        W32(c.eax + 0xCu, c.edx);  // 0071C031 mov [eax+0x0C], edx
        goto loc_0071C038;  // 0071C034 jmp 0x0071C038
    }
    c.eax = 0u;  // 0071C036 xor eax, eax
loc_0071C038:
    Push(c, c.ebx);  // 0071C038 push ebx
    Push(c, c.eax);  // 0071C039 push eax
    Push(c, c.esi);  // 0071C03A push esi
    Push(c, c.ebx);  // 0071C03B push ebx
    Push(c, c.ebx);  // 0071C03C push ebx
    Push(c, c.ebx);  // 0071C03D push ebx
    CallAt(c, R32(0x92216Cu), 0x0071C044);  // 0071C03E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071C044 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0071C047 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0071C04C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071C055);  // 0071C050 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0071C055 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x1Cu;  // 0071C05B lea eax, [esp+0x1C]
    c.ebx = 0x6u;  // 0071C05F mov ebx, 0x06
    Push(c, c.eax);  // 0071C064 push eax
    c.ecx = c.ecx + 0x868u;  // 0071C065 add ecx, 0x868
    W32(c.esp + 0x48u, c.ebx);  // 0071C06B mov [esp+0x48], ebx
    CallAt(c, 0x00119E50, 0x0071C074);  // 0071C06F call 0x00119E50
    Push(c, 0x0u);  // 0071C074 push 0x00
    Push(c, 0x0u);  // 0071C076 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0071C078 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071C07C push ecx
    Push(c, c.eax);  // 0071C07D push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 0071C07E mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221D0u), 0x0071C089);  // 0071C083 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0071C089 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0071C08C lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 0071C090 mov [esp+0x18], eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071C094 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0071C09D);  // 0071C098 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071C09D lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C0A1 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C0AA);  // 0071C0A5 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071C0AA mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x868u);  // 0071C0B0 mov eax, [edx+0x868]
    Push(c, c.eax);  // 0071C0B6 push eax
    CallAt(c, 0x0011DB20, 0x0071C0BC);  // 0071C0B7 call 0x0011DB20
    c.ebp = c.eax;  // 0071C0BC mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0071C0BE add esp, 0x04
    if (c.ebp == 0) {  // 0071C0C3 jnz 0x0071C0CA
        c.ebp = 0x922E94u;  // 0071C0C5 mov ebp, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0071C0CA push 0xFD2768EA
    c.ecx = c.ebp;  // 0071C0CF mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0071C0D6);  // 0071C0D1 call 0x0011DB70
    if (c.eax == 0) {  // 0071C0D8 jnz 0x0071C0E7
        Push(c, c.edi);  // 0071C0DA push edi
        Push(c, 0xFD2768EAu);  // 0071C0DB push 0xFD2768EA
        c.ecx = c.ebp;  // 0071C0E0 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0071C0E7);  // 0071C0E2 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x18u);  // 0071C0E7 mov ecx, [esp+0x18]
    c.edx = c.esp + 0x20u;  // 0071C0EB lea edx, [esp+0x20]
    Push(c, 0x7F4CCCu);  // 0071C0EF push 0x7F4CCC
    Push(c, c.edx);  // 0071C0F4 push edx
    W32(c.eax, c.ecx);  // 0071C0F5 mov [eax], ecx
    CallAt(c, 0x0011A6B0, 0x0071C0FC);  // 0071C0F7 call 0x0011A6B0
    Push(c, 0x81C34Cu);  // 0071C0FC push 0x81C34C
    c.ebp = 0x8u;  // 0071C101 mov ebp, 0x08
    c.ebx = 0x1u;  // 0071C106 mov ebx, 0x01
    Push(c, c.eax);  // 0071C10B push eax
    W32(c.esp + 0x54u, c.ebp);  // 0071C10C mov [esp+0x54], ebp
    W32(c.esp + 0x24u, c.ebx);  // 0071C110 mov [esp+0x24], ebx
    CallAt(c, 0x0011D7C0, 0x0071C119);  // 0071C114 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0071C119 add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 0071C11E jnz 0x0071C157
        c.eax = c.esp + 0x1Cu;  // 0071C120 lea eax, [esp+0x1C]
        Push(c, 0x8353B8u);  // 0071C124 push 0x8353B8
        Push(c, c.eax);  // 0071C129 push eax
        CallAt(c, 0x0011A6B0, 0x0071C12F);  // 0071C12A call 0x0011A6B0
        Push(c, 0x81A080u);  // 0071C12F push 0x81A080
        c.ebx = 0x3u;  // 0071C134 mov ebx, 0x03
        Push(c, c.eax);  // 0071C139 push eax
        W32(c.esp + 0x54u, 0x9u);  // 0071C13A mov dword ptr [esp+0x54], 0x09
        W32(c.esp + 0x24u, c.ebx);  // 0071C142 mov [esp+0x24], ebx
        CallAt(c, 0x0011D7C0, 0x0071C14B);  // 0071C146 call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 0071C14B add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 0071C150 mov byte ptr [esp+0x13], 0x01
        if (ua == 0) goto loc_0071C15C;  // 0071C155 jz 0x0071C15C
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0071C157 mov byte ptr [esp+0x13], 0x00
loc_0071C15C:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x44u, c.ebp);  // 0071C15F mov [esp+0x44], ebp
    if ((ua & ub) != 0) {  // 0071C163 jz 0x0071C175
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0071C165 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 0071C168 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 0071C16C mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0071C175);  // 0071C170 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x44u, c.edi);  // 0071C178 mov [esp+0x44], edi
    if ((ua & ub) != 0) {  // 0071C17C jz 0x0071C187
        c.ecx = c.esp + 0x20u;  // 0071C17E lea ecx, [esp+0x20]
        CallAt(c, 0x0011D640, 0x0071C187);  // 0071C182 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0071C187 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 0071C18D jz 0x0071C196
        Push(c, 0x41200000u);  // 0071C18F push 0x41200000
        goto loc_0071C19B;  // 0071C194 jmp 0x0071C19B
    }
    Push(c, 0x3F800000u);  // 0071C196 push 0x3F800000
loc_0071C19B:
    CallAt(c, 0x0011E4F0, 0x0071C1A0);  // 0071C19B call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 0071C1A0 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x868u);  // 0071C1A6 mov eax, [ecx+0x868]
    c.esp = c.esp + 0x4u;  // 0071C1AC add esp, 0x04
    c.edx = c.esp + 0x18u;  // 0071C1AF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0071C1B3 push edx
    Push(c, c.eax);  // 0071C1B4 push eax
    CallAt(c, R32(0x92287Cu), 0x0071C1BB);  // 0071C1B5 call [0x0092287C]
    c.eax = R32(0x921FDCu);  // 0071C1BB mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x868u);  // 0071C1C0 mov eax, [eax+0x868]
    Push(c, c.eax);  // 0071C1C6 push eax
    CallAt(c, R32(0x922880u), 0x0071C1CD);  // 0071C1C7 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 0071C1CD add esp, 0x0C
    Push(c, 0x81C734u);  // 0071C1D0 push 0x81C734
    c.ecx = c.esp + 0x18u;  // 0071C1D5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071C1DE);  // 0071C1D9 call 0x0011EB50
    c.ebp = R32(0x921FDCu);  // 0071C1DE mov ebp, [0x00921FDC]
    Push(c, c.ecx);  // 0071C1E4 push ecx
    c.edx = c.esp + 0x18u;  // 0071C1E5 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0071C1E9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071C1EB mov [esp+0x24], esp
    Push(c, c.edx);  // 0071C1EF push edx
    W32(c.esp + 0x4Cu, 0xAu);  // 0071C1F0 mov dword ptr [esp+0x4C], 0x0A
    c.ebp = c.ebp + 0x868u;  // 0071C1F8 add ebp, 0x868
    CallAt(c, 0x0011D5E0, 0x0071C203);  // 0071C1FE call 0x0011D5E0
    c.eax = R32(c.ebp);  // 0071C203 mov eax, [ebp]
    Push(c, c.eax);  // 0071C206 push eax
    CallAt(c, R32(0x922C44u), 0x0071C20D);  // 0071C207 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071C20D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071C210 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C214 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C21D);  // 0071C218 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0071C21D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071C221 push ecx
    c.ecx = R32(0x921FDCu);  // 0071C222 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x868u;  // 0071C228 add ecx, 0x868
    CallAt(c, 0x0011A170, 0x0071C233);  // 0071C22E call 0x0011A170
    Push(c, c.eax);  // 0071C233 push eax
    c.edx = c.esp + 0x20u;  // 0071C234 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071C238 push edx
    W32(c.esp + 0x4Cu, 0xBu);  // 0071C239 mov dword ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011D8B0, 0x0071C246);  // 0071C241 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071C246 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071C24C add esp, 0x08
    Push(c, c.eax);  // 0071C24F push eax
    c.ecx = c.ecx + 0x238u;  // 0071C250 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071C25B);  // 0071C256 call 0x00461120
    c.ecx = R32(0x921FDCu);  // 0071C25B mov ecx, [0x00921FDC]
    c.ecx = R32(c.ecx + 0x868u);  // 0071C261 mov ecx, [ecx+0x868]
    Push(c, c.eax);  // 0071C267 push eax
    Push(c, c.ecx);  // 0071C268 push ecx
    CallAt(c, R32(0x9225F0u), 0x0071C26F);  // 0071C269 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071C26F add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0071C272 lea ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.edi);  // 0071C276 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C27F);  // 0071C27A call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071C27F mov edx, [0x00921FDC]
    c.edi = R32(c.edx + 0x868u);  // 0071C285 mov edi, [edx+0x868]
    Push(c, 0xCu);  // 0071C28B push 0x0C
    CallAt(c, R32(0x922928u), 0x0071C293);  // 0071C28D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071C293 add esp, 0x04
    if (c.eax != 0) {  // 0071C298 jz 0x0071C2AC
        W32(c.eax, 0x7F5BA0u);  // 0071C29A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71A450u);  // 0071C2A0 mov dword ptr [eax+0x04], 0x71A450
        W32(c.eax + 0x8u, c.edi);  // 0071C2A7 mov [eax+0x08], edi
        goto loc_0071C2AE;  // 0071C2AA jmp 0x0071C2AE
    }
    c.eax = 0u;  // 0071C2AC xor eax, eax
loc_0071C2AE:
    Push(c, 0x0u);  // 0071C2AE push 0x00
    Push(c, c.eax);  // 0071C2B0 push eax
    Push(c, c.edi);  // 0071C2B1 push edi
    Push(c, 0x0u);  // 0071C2B2 push 0x00
    Push(c, 0x0u);  // 0071C2B4 push 0x00
    Push(c, 0x0u);  // 0071C2B6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071C2BE);  // 0071C2B8 call [0x0092216C]
    Push(c, 0x42C80000u);  // 0071C2BE push 0x42C80000
    CallAt(c, 0x0011E4F0, 0x0071C2C8);  // 0071C2C3 call 0x0011E4F0
    Push(c, c.esi);  // 0071C2C8 push esi
    CallAt(c, R32(0x922540u), 0x0071C2CF);  // 0071C2C9 call [0x00922540]
    c.eax = R32(0x921FDCu);  // 0071C2CF mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x868u);  // 0071C2D4 mov ecx, [eax+0x868]
    Push(c, c.ecx);  // 0071C2DA push ecx
    CallAt(c, R32(0x922540u), 0x0071C2E1);  // 0071C2DB call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 0071C2E1 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x24u;  // 0071C2E5 add esp, 0x24
    c.edi = Pop(c);  // 0071C2E8 pop edi
    c.esi = Pop(c);  // 0071C2E9 pop esi
    c.ebp = Pop(c);  // 0071C2EA pop ebp
    W32(c.fs_base, c.ecx);  // 0071C2EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071C2F2 pop ebx
    c.esp = c.esp + 0x38u;  // 0071C2F3 add esp, 0x38
    return Ret(c);  // 0071C2F6 ret
}

// BroLvl_mons1_IntroPlayerLinkMove_WaitNotifyLoop_7223A0 (007223A0): the texts tag_player, movedone; calls DynArray_Reserve12_PROLOGUE, DynArray_Resize4_PROLOGUE, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Free; the script interface's 0x9224FC, 0x92261C, 0x922794, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_mons1_IntroPlayerLinkMove_WaitNotifyLoop_7223A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007223A0 push 0xFFFFFFFF
    Push(c, 0x363D65u);  // 007223A2 push 0x363D65
    c.eax = R32(c.fs_base);  // 007223A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007223AD push eax
    W32(c.fs_base, c.esp);  // 007223AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 007223B5 sub esp, 0x54
    c.eax = R32(0x921FDCu);  // 007223B8 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA84u);  // 007223BD mov ecx, [eax+0xA84]
    Push(c, c.ebx);  // 007223C3 push ebx
    Push(c, c.ebp);  // 007223C4 push ebp
    c.eax = 0u;  // 007223C5 xor eax, eax
    Push(c, c.esi);  // 007223C7 push esi
    Push(c, c.edi);  // 007223C8 push edi
    W32(c.esp + 0x24u, c.ecx);  // 007223C9 mov [esp+0x24], ecx
    W32(c.esp + 0x34u, c.eax);  // 007223CD mov [esp+0x34], eax
    W32(c.esp + 0x38u, c.eax);  // 007223D1 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.eax);  // 007223D5 mov [esp+0x3C], eax
    W32(c.esp + 0x6Cu, c.eax);  // 007223D9 mov [esp+0x6C], eax
    W32(c.esp + 0x4Cu, c.eax);  // 007223DD mov [esp+0x4C], eax
    W32(c.esp + 0x50u, c.eax);  // 007223E1 mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.eax);  // 007223E5 mov [esp+0x54], eax
    W32(c.esp + 0x40u, c.eax);  // 007223E9 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.eax);  // 007223ED mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.eax);  // 007223F1 mov [esp+0x48], eax
    W32(c.esp + 0x28u, c.eax);  // 007223F5 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.eax);  // 007223F9 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 007223FD mov [esp+0x30], eax
    Push(c, c.ecx);  // 00722401 push ecx
    c.ecx = R32(0x921FFCu);  // 00722402 mov ecx, [0x00921FFC]
    c.ebx = 0x3u;  // 00722408 mov ebx, 0x03
    Push(c, c.ecx);  // 0072240D push ecx
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0072240E mov byte ptr [esp+0x74], bl
    CallAt(c, R32(0x9224FCu), 0x00722418);  // 00722412 call [0x009224FC]
    LoadSS(c, 0, R32(0x8125C0u));  // 00722418 movss xmm0, dword ptr [0x008125C0]
    c.esp = c.esp + 0x8u;  // 00722420 add esp, 0x08
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00722423 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x81CB40u));  // 00722429 movss xmm0, dword ptr [0x0081CB40]
    Push(c, 0x4u);  // 00722431 push 0x04
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00722433 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x8043E8u));  // 00722439 movss xmm0, dword ptr [0x008043E8]
    Push(c, 0x1u);  // 00722441 push 0x01
    c.ecx = c.esp + 0x3Cu;  // 00722443 lea ecx, [esp+0x3C]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00722447 movss [esp+0x68], xmm0
    CallAt(c, 0x0045CDE0, 0x00722452);  // 0072244D call 0x0045CDE0
    c.esi = R32(c.esp + 0x34u);  // 00722452 mov esi, [esp+0x34]
    c.eax = R32(c.esp + 0x58u);  // 00722456 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 0072245A mov ecx, [esp+0x5C]
    c.edx = c.esi;  // 0072245E mov edx, esi
    W32(c.edx, c.eax);  // 00722460 mov [edx], eax
    c.eax = R32(c.esp + 0x60u);  // 00722462 mov eax, [esp+0x60]
    W32(c.edx + 0x4u, c.ecx);  // 00722466 mov [edx+0x04], ecx
    Push(c, 0x4u);  // 00722469 push 0x04
    Push(c, 0x1u);  // 0072246B push 0x01
    c.ecx = c.esp + 0x54u;  // 0072246D lea ecx, [esp+0x54]
    W32(c.edx + 0x8u, c.eax);  // 00722471 mov [edx+0x08], eax
    CallAt(c, 0x0045CAD0, 0x00722479);  // 00722474 call 0x0045CAD0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00722479 movss xmm0, dword ptr [0x0083EBA8]
    c.edi = R32(c.esp + 0x4Cu);  // 00722481 mov edi, [esp+0x4C]
    Push(c, 0x4u);  // 00722485 push 0x04
    Push(c, 0x1u);  // 00722487 push 0x01
    c.ecx = c.esp + 0x48u;  // 00722489 lea ecx, [esp+0x48]
    W32(c.edi, c.xmm[0].u[0]);  // 0072248D movss [edi], xmm0
    CallAt(c, 0x0045CAD0, 0x00722496);  // 00722491 call 0x0045CAD0
    LoadSS(c, 0, R32(0x83EC24u));  // 00722496 movss xmm0, dword ptr [0x0083EC24]
    c.ebp = R32(c.esp + 0x40u);  // 0072249E mov ebp, [esp+0x40]
    Push(c, 0x4u);  // 007224A2 push 0x04
    Push(c, 0x1u);  // 007224A4 push 0x01
    c.ecx = c.esp + 0x30u;  // 007224A6 lea ecx, [esp+0x30]
    W32(c.ebp, c.xmm[0].u[0]);  // 007224AA movss [ebp], xmm0
    CallAt(c, 0x0045CAD0, 0x007224B4);  // 007224AF call 0x0045CAD0
    LoadSS(c, 0, R32(0x83ED28u));  // 007224B4 movss xmm0, dword ptr [0x0083ED28]
    c.ecx = R32(c.esp + 0x28u);  // 007224BC mov ecx, [esp+0x28]
    ua = R32(c.esp + 0x3Cu); ub = 0x1u;
    W32(c.ecx, c.xmm[0].u[0]);  // 007224C5 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x81CB3Cu));  // 007224C9 movss xmm0, dword ptr [0x0081CB3C]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007224D1 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x81CB38u));  // 007224D7 movss xmm0, dword ptr [0x0081CB38]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007224DF movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83ECCCu));  // 007224E5 movss xmm0, dword ptr [0x0083ECCC]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007224ED movss [esp+0x60], xmm0
    if (ua <= ub) {  // 007224F3 jnbe 0x00722506
        Push(c, 0x5u);  // 007224F5 push 0x05
        Push(c, 0x2u);  // 007224F7 push 0x02
        c.ecx = c.esp + 0x3Cu;  // 007224F9 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00722502);  // 007224FD call 0x0045CDE0
        c.esi = R32(c.esp + 0x34u);  // 00722502 mov esi, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x58u);  // 00722506 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 0072250A mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 0072250E mov ecx, [esp+0x60]
    c.esi = c.esi + 0xCu;  // 00722512 add esi, 0x0C
    W32(c.esi, c.edx);  // 00722515 mov [esi], edx
    W32(c.esi + 0x4u, c.eax);  // 00722517 mov [esi+0x04], eax
    ua = R32(c.esp + 0x54u); ub = 0x1u;
    W32(c.esi + 0x8u, c.ecx);  // 0072251F mov [esi+0x08], ecx
    if (ua <= ub) {  // 00722522 jnbe 0x00722535
        Push(c, 0x5u);  // 00722524 push 0x05
        Push(c, 0x2u);  // 00722526 push 0x02
        c.ecx = c.esp + 0x54u;  // 00722528 lea ecx, [esp+0x54]
        CallAt(c, 0x0045CAD0, 0x00722531);  // 0072252C call 0x0045CAD0
        c.edi = R32(c.esp + 0x4Cu);  // 00722531 mov edi, [esp+0x4C]
    }
    c.eax = R32(c.esp + 0x48u);  // 00722535 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x83EB20u));  // 00722539 movss xmm0, dword ptr [0x0083EB20]
    c.edi = c.edi + 0x4u;  // 00722541 add edi, 0x04
    ua = c.eax; ub = 0x1u;
    W32(c.edi, c.xmm[0].u[0]);  // 00722547 movss [edi], xmm0
    if (ua <= ub) {  // 0072254B jnbe 0x0072255E
        Push(c, 0x5u);  // 0072254D push 0x05
        Push(c, 0x2u);  // 0072254F push 0x02
        c.ecx = c.esp + 0x48u;  // 00722551 lea ecx, [esp+0x48]
        CallAt(c, 0x0045CAD0, 0x0072255A);  // 00722555 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x40u);  // 0072255A mov ebp, [esp+0x40]
    }
    c.eax = R32(c.esp + 0x30u);  // 0072255E mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x83EC24u));  // 00722562 movss xmm0, dword ptr [0x0083EC24]
    c.ebp = c.ebp + 0x4u;  // 0072256A add ebp, 0x04
    ua = c.eax; ub = 0x1u;
    W32(c.ebp, c.xmm[0].u[0]);  // 00722570 movss [ebp], xmm0
    if (ua <= ub) {  // 00722575 jnbe 0x00722584
        Push(c, 0x5u);  // 00722577 push 0x05
        Push(c, 0x2u);  // 00722579 push 0x02
        c.ecx = c.esp + 0x30u;  // 0072257B lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x00722584);  // 0072257F call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x28u);  // 00722584 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x83ED28u));  // 00722588 movss xmm0, dword ptr [0x0083ED28]
    c.eax = c.eax + 0x4u;  // 00722590 add eax, 0x04
    Push(c, 0x838A54u);  // 00722593 push 0x838A54
    c.ecx = c.esp + 0x14u;  // 00722598 lea ecx, [esp+0x14]
    W32(c.eax, c.xmm[0].u[0]);  // 0072259C movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x007225A5);  // 007225A0 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 007225A5 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 007225AB mov eax, [edx+0x9CC]
    LoadSS(c, 0, R32(0x922EB8u));  // 007225B1 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 007225B9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007225BD push ecx
    c.edx = c.esp + 0x5Cu;  // 007225BE lea edx, [esp+0x5C]
    Push(c, c.edx);  // 007225C2 push edx
    Push(c, c.eax);  // 007225C3 push eax
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 007225C4 mov byte ptr [esp+0x78], 0x04
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 007225C9 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 007225CF movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 007225D5 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x92261Cu), 0x007225E1);  // 007225DB call [0x0092261C]
    c.eax = R32(c.esp + 0x48u);  // 007225E1 mov eax, [esp+0x48]
    c.esi = R32(c.esp + 0x64u);  // 007225E5 mov esi, [esp+0x64]
    c.edi = R32(c.esp + 0x68u);  // 007225E9 mov edi, [esp+0x68]
    c.ebp = R32(c.esp + 0x6Cu);  // 007225ED mov ebp, [esp+0x6C]
    c.esp = c.esp + 0xCu;  // 007225F1 add esp, 0x0C
    if (c.eax <= 0x2u) {  // 007225F7 jnbe 0x00722605
        Push(c, 0x6u);  // 007225F9 push 0x06
        Push(c, c.ebx);  // 007225FB push ebx
        c.ecx = c.esp + 0x3Cu;  // 007225FC lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00722605);  // 00722600 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x34u);  // 00722605 mov eax, [esp+0x34]
    c.eax = c.eax + 0x18u;  // 00722609 add eax, 0x18
    W32(c.eax, c.esi);  // 0072260C mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 0072260E mov [eax+0x04], edi
    c.ecx = c.esp + 0x10u;  // 00722611 lea ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ebp);  // 00722615 mov [eax+0x08], ebp
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00722618 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00722621);  // 0072261C call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 00722621 mov eax, [esp+0x54]
    c.esi = 0x2u;  // 00722625 mov esi, 0x02
    if (c.eax <= c.esi) {  // 0072262C jnbe 0x0072263A
        Push(c, 0x6u);  // 0072262E push 0x06
        Push(c, c.ebx);  // 00722630 push ebx
        c.ecx = c.esp + 0x54u;  // 00722631 lea ecx, [esp+0x54]
        CallAt(c, 0x0045CAD0, 0x0072263A);  // 00722635 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x4Cu);  // 0072263A mov eax, [esp+0x4C]
    LoadSS(c, 0, R32(0x83EAF4u));  // 0072263E movss xmm0, dword ptr [0x0083EAF4]
    c.eax = c.eax + 0x8u;  // 00722646 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 00722649 movss [eax], xmm0
    if (R32(c.esp + 0x48u) <= c.esi) {  // 00722651 jnbe 0x0072265F
        Push(c, 0x6u);  // 00722653 push 0x06
        Push(c, c.ebx);  // 00722655 push ebx
        c.ecx = c.esp + 0x48u;  // 00722656 lea ecx, [esp+0x48]
        CallAt(c, 0x0045CAD0, 0x0072265F);  // 0072265A call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x40u);  // 0072265F mov eax, [esp+0x40]
    c.xmm[0] = X86Xmm{};  // 00722663 xorps xmm0, xmm0
    c.eax = c.eax + 0x8u;  // 00722666 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 00722669 movss [eax], xmm0
    if (R32(c.esp + 0x30u) > c.esi) {  // 00722671 jbe 0x0072267C
        c.ebp = R32(c.esp + 0x28u);  // 00722673 mov ebp, [esp+0x28]
        c.eax = c.ebp + 0x8u;  // 00722677 lea eax, [ebp+0x08]
        goto loc_00722693;  // 0072267A jmp 0x00722693
    }
    Push(c, 0x6u);  // 0072267C push 0x06
    Push(c, c.ebx);  // 0072267E push ebx
    c.ecx = c.esp + 0x30u;  // 0072267F lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x00722688);  // 00722683 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 00722688 mov eax, [esp+0x28]
    c.ebp = R32(c.esp + 0x28u);  // 0072268C mov ebp, [esp+0x28]
    c.eax = c.eax + 0x8u;  // 00722690 add eax, 0x08
loc_00722693:
    LoadSS(c, 0, R32(0x83EB24u));  // 00722693 movss xmm0, dword ptr [0x0083EB24]
    c.ebx = R32(c.esp + 0x3Cu);  // 0072269B mov ebx, [esp+0x3C]
    W32(c.eax, c.xmm[0].u[0]);  // 0072269F movss [eax], xmm0
    c.eax = 0u;  // 007226A3 xor eax, eax
    c.esi = 0u;  // 007226A5 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 007226A9 setnle al
    if (c.eax == 0) goto loc_00722812;  // 007226AE jz 0x00722812
loc_007226B4:
    if (c.esi < R32(c.esp + 0x30u)) {  // 007226B8 jnb 0x007226C0
        c.edi = c.ebp + c.esi * 4;  // 007226BA lea edi, [ebp+esi*4]
        goto loc_007226DA;  // 007226BE jmp 0x007226DA
    }
    c.eax = c.esi + 0x4u;  // 007226C0 lea eax, [esi+0x04]
    Push(c, c.eax);  // 007226C3 push eax
    c.ecx = c.esi + 0x1u;  // 007226C4 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007226C7 push ecx
    c.ecx = c.esp + 0x30u;  // 007226C8 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x007226D1);  // 007226CC call 0x0045CAD0
    c.edx = R32(c.esp + 0x28u);  // 007226D1 mov edx, [esp+0x28]
    c.edi = c.edx + c.esi * 4;  // 007226D5 lea edi, [edx+esi*4]
    c.ebp = c.edx;  // 007226D8 mov ebp, edx
loc_007226DA:
    if (c.esi < R32(c.esp + 0x48u)) {  // 007226DE jnb 0x007226ED
        c.eax = R32(c.esp + 0x40u);  // 007226E0 mov eax, [esp+0x40]
        c.ecx = c.eax + c.esi * 4;  // 007226E4 lea ecx, [eax+esi*4]
        W32(c.esp + 0x10u, c.ecx);  // 007226E7 mov [esp+0x10], ecx
        goto loc_00722709;  // 007226EB jmp 0x00722709
    }
    c.edx = c.esi + 0x4u;  // 007226ED lea edx, [esi+0x04]
    Push(c, c.edx);  // 007226F0 push edx
    c.eax = c.esi + 0x1u;  // 007226F1 lea eax, [esi+0x01]
    Push(c, c.eax);  // 007226F4 push eax
    c.ecx = c.esp + 0x48u;  // 007226F5 lea ecx, [esp+0x48]
    CallAt(c, 0x0045CAD0, 0x007226FE);  // 007226F9 call 0x0045CAD0
    c.ecx = R32(c.esp + 0x40u);  // 007226FE mov ecx, [esp+0x40]
    c.edx = c.ecx + c.esi * 4;  // 00722702 lea edx, [ecx+esi*4]
    W32(c.esp + 0x10u, c.edx);  // 00722705 mov [esp+0x10], edx
loc_00722709:
    if (c.esi < R32(c.esp + 0x54u)) {  // 0072270D jnb 0x0072271C
        c.eax = R32(c.esp + 0x4Cu);  // 0072270F mov eax, [esp+0x4C]
        c.ecx = c.eax + c.esi * 4;  // 00722713 lea ecx, [eax+esi*4]
        W32(c.esp + 0x14u, c.ecx);  // 00722716 mov [esp+0x14], ecx
        goto loc_00722738;  // 0072271A jmp 0x00722738
    }
    c.edx = c.esi + 0x4u;  // 0072271C lea edx, [esi+0x04]
    Push(c, c.edx);  // 0072271F push edx
    c.eax = c.esi + 0x1u;  // 00722720 lea eax, [esi+0x01]
    Push(c, c.eax);  // 00722723 push eax
    c.ecx = c.esp + 0x54u;  // 00722724 lea ecx, [esp+0x54]
    CallAt(c, 0x0045CAD0, 0x0072272D);  // 00722728 call 0x0045CAD0
    c.ecx = R32(c.esp + 0x4Cu);  // 0072272D mov ecx, [esp+0x4C]
    c.edx = c.ecx + c.esi * 4;  // 00722731 lea edx, [ecx+esi*4]
    W32(c.esp + 0x14u, c.edx);  // 00722734 mov [esp+0x14], edx
loc_00722738:
    if (c.esi < c.ebx) {  // 0072273A jnb 0x00722748
        c.ecx = R32(c.esp + 0x34u);  // 0072273C mov ecx, [esp+0x34]
        c.eax = c.esi + c.esi * 2;  // 00722740 lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 00722743 lea eax, [ecx+eax*4]
        goto loc_00722767;  // 00722746 jmp 0x00722767
    }
    c.edx = c.esi + 0x4u;  // 00722748 lea edx, [esi+0x04]
    Push(c, c.edx);  // 0072274B push edx
    c.eax = c.esi + 0x1u;  // 0072274C lea eax, [esi+0x01]
    Push(c, c.eax);  // 0072274F push eax
    c.ecx = c.esp + 0x3Cu;  // 00722750 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CDE0, 0x00722759);  // 00722754 call 0x0045CDE0
    c.edx = R32(c.esp + 0x34u);  // 00722759 mov edx, [esp+0x34]
    c.ebx = R32(c.esp + 0x3Cu);  // 0072275D mov ebx, [esp+0x3C]
    c.ecx = c.esi + c.esi * 2;  // 00722761 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 00722764 lea eax, [edx+ecx*4]
loc_00722767:
    c.ecx = R32(c.edi);  // 00722767 mov ecx, [edi]
    c.edx = R32(c.esp + 0x10u);  // 00722769 mov edx, [esp+0x10]
    c.edi = R32(c.esp + 0x24u);  // 0072276D mov edi, [esp+0x24]
    W32(c.esp + 0x18u, c.ecx);  // 00722771 mov [esp+0x18], ecx
    c.ecx = R32(c.edx);  // 00722775 mov ecx, [edx]
    c.edx = R32(c.esp + 0x14u);  // 00722777 mov edx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.ecx);  // 0072277B mov [esp+0x1C], ecx
    c.ecx = R32(c.edx);  // 0072277F mov ecx, [edx]
    c.edx = R32(c.esp + 0x18u);  // 00722781 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00722785 push edx
    W32(c.esp + 0x24u, c.ecx);  // 00722786 mov [esp+0x24], ecx
    c.ecx = R32(c.esp + 0x20u);  // 0072278A mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0072278E mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00722792 push ecx
    Push(c, c.edx);  // 00722793 push edx
    Push(c, c.eax);  // 00722794 push eax
    Push(c, c.edi);  // 00722795 push edi
    CallAt(c, R32(0x922794u), 0x0072279C);  // 00722796 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 0072279C add esp, 0x14
    Push(c, 0x83AC7Cu);  // 0072279F push 0x83AC7C
    Push(c, c.ecx);  // 007227A4 push ecx
    c.eax = c.esp;  // 007227A5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007227A7 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 007227AB mov [eax], edi
    CallAt(c, 0x0011E750, 0x007227B2);  // 007227AD call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007227B2 add esp, 0x08
    if (c.esi != 0x1u) goto loc_00722802;  // 007227B8 jnz 0x00722802
    c.eax = R32(0x921FDCu);  // 007227BA mov eax, [0x00921FDC]
    c.edi = R32(c.eax + 0x9CCu);  // 007227BF mov edi, [eax+0x9CC]
    Push(c, 0x10u);  // 007227C5 push 0x10
    CallAt(c, R32(0x922928u), 0x007227CD);  // 007227C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007227CD add esp, 0x04
    if (c.eax != 0) {  // 007227D2 jz 0x007227ED
        W32(c.eax, 0x7F4A1Cu);  // 007227D4 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x720B00u);  // 007227DA mov dword ptr [eax+0x04], 0x720B00
        W32(c.eax + 0x8u, c.edi);  // 007227E1 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x14u);  // 007227E4 mov dword ptr [eax+0x0C], 0x14
        goto loc_007227EF;  // 007227EB jmp 0x007227EF
    }
    c.eax = 0u;  // 007227ED xor eax, eax
loc_007227EF:
    Push(c, 0x0u);  // 007227EF push 0x00
    Push(c, c.eax);  // 007227F1 push eax
    Push(c, c.edi);  // 007227F2 push edi
    Push(c, 0x0u);  // 007227F3 push 0x00
    Push(c, 0x0u);  // 007227F5 push 0x00
    Push(c, 0x0u);  // 007227F7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007227FF);  // 007227F9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007227FF add esp, 0x18
loc_00722802:
    c.esi = c.esi + 1u;  // 00722802 inc esi
    c.eax = 0u;  // 00722803 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 00722807 setl al
    if (c.eax != 0) goto loc_007226B4;  // 0072280C jnz 0x007226B4
loc_00722812:
    ua = c.ebp;
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00722814 mov byte ptr [esp+0x6C], 0x02
    if (ua != 0) {  // 00722819 jz 0x00722824
        Push(c, c.ebp);  // 0072281B push ebp
        CallAt(c, 0x002F5E10, 0x00722821);  // 0072281C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00722821 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 00722824 mov eax, [esp+0x40]
    ua = c.eax;
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0072282A mov byte ptr [esp+0x6C], 0x01
    if (ua != 0) {  // 0072282F jz 0x0072283A
        Push(c, c.eax);  // 00722831 push eax
        CallAt(c, 0x002F5E10, 0x00722837);  // 00722832 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00722837 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x4Cu);  // 0072283A mov eax, [esp+0x4C]
    ua = c.eax;
    W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00722840 mov byte ptr [esp+0x6C], 0x00
    if (ua != 0) {  // 00722845 jz 0x00722850
        Push(c, c.eax);  // 00722847 push eax
        CallAt(c, 0x002F5E10, 0x0072284D);  // 00722848 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0072284D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 00722850 mov eax, [esp+0x34]
    ua = c.eax;
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00722856 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    if (ua != 0) {  // 0072285E jz 0x00722869
        Push(c, c.eax);  // 00722860 push eax
        CallAt(c, 0x002F5E10, 0x00722866);  // 00722861 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00722866 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x64u);  // 00722869 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 0072286D pop edi
    c.esi = Pop(c);  // 0072286E pop esi
    c.ebp = Pop(c);  // 0072286F pop ebp
    W32(c.fs_base, c.ecx);  // 00722870 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00722877 pop ebx
    c.esp = c.esp + 0x60u;  // 00722878 add esp, 0x60
    return Ret(c);  // 0072287B ret
}

// BroLvl_mons1_Event4JeepPanzerfaust_Wait_723270 (00723270): the texts MON_E04L02a_CAS_Krautarmo, jeep_explode, vehicle_explode, MONS1_Event4_IMP_PFaust_Jeep, MON_E04L02c_HAW_Dammitwel, MON_E03LAA_HAW_GiveemHel, MON_E04L07e_HAW_Heretheyc; calls Scr_Wait, ScriptString_FromText, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C, 0x9221C4, 0x922928, 0x92216C, 0x9221DC, 0x9221F4; an SEH frame
void BroLvl_mons1_Event4JeepPanzerfaust_Wait_723270(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00723270 push 0xFFFFFFFF
    Push(c, 0x363DFDu);  // 00723272 push 0x363DFD
    c.eax = R32(c.fs_base);  // 00723277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072327D push eax
    W32(c.fs_base, c.esp);  // 0072327E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00723285 sub esp, 0x0C
    Push(c, c.ebx);  // 00723288 push ebx
    Push(c, c.ebp);  // 00723289 push ebp
    Push(c, c.esi);  // 0072328A push esi
    Push(c, c.edi);  // 0072328B push edi
    Push(c, 0x40800000u);  // 0072328C push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00723296);  // 00723291 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00723296 add esp, 0x04
    Push(c, 0x81CBF0u);  // 00723299 push 0x81CBF0
    c.ecx = c.esp + 0x14u;  // 0072329E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007232A7);  // 007232A2 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 007232A7 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 007232AC mov eax, [eax+0x9CC]
    c.edi = 0u;  // 007232B2 xor edi, edi
    Push(c, c.eax);  // 007232B4 push eax
    W32(c.esp + 0x28u, c.edi);  // 007232B5 mov [esp+0x28], edi
    CallAt(c, 0x0011DB20, 0x007232BE);  // 007232B9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007232BE add esp, 0x04
    if (c.eax == c.edi) {  // 007232C3 jnz 0x007232CA
        c.eax = 0x922E94u;  // 007232C5 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007232CA push 0x2D315AF3
    c.ecx = c.eax;  // 007232CF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007232D6);  // 007232D1 call 0x0045CD50
    c.esi = c.eax;  // 007232D6 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.edi) {  // 007232DB jnbe 0x007232E8
        Push(c, 0x4u);  // 007232DD push 0x04
        Push(c, 0x1u);  // 007232DF push 0x01
        c.ecx = c.esi;  // 007232E1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x007232E8);  // 007232E3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 007232E8 mov esi, [esi]
    c.eax = R32(c.esi);  // 007232EA mov eax, [esi]
    Push(c, c.edi);  // 007232EC push edi
    Push(c, c.edi);  // 007232ED push edi
    c.ecx = c.esp + 0x18u;  // 007232EE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007232F2 push ecx
    Push(c, c.eax);  // 007232F3 push eax
    CallAt(c, R32(0x92220Cu), 0x007232FA);  // 007232F4 call [0x0092220C]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 007232FA or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 007232FD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00723300 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00723304 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0072330D);  // 00723308 call 0x0011D640
    Push(c, 0x40000000u);  // 0072330D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00723317);  // 00723312 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00723317 add esp, 0x04
    Push(c, 0x81CBE0u);  // 0072331A push 0x81CBE0
    c.ecx = c.esp + 0x14u;  // 0072331F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00723328);  // 00723323 call 0x0011EB50
    Push(c, c.edi);  // 00723328 push edi
    Push(c, c.edi);  // 00723329 push edi
    Push(c, c.edi);  // 0072332A push edi
    c.edx = c.esp + 0x1Cu;  // 0072332B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0072332F push 0xD786B4C
    Push(c, c.edx);  // 00723334 push edx
    W32(c.esp + 0x38u, 0x1u);  // 00723335 mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x00723343);  // 0072333D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00723343 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00723346 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0072334A mov [esp+0x18], eax
    W32(c.esp + 0x24u, c.ebx);  // 0072334E mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00723357);  // 00723352 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00723357 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA8Cu);  // 0072335C mov esi, [eax+0xA8C]
    Push(c, 0x10u);  // 00723362 push 0x10
    CallAt(c, R32(0x922928u), 0x0072336A);  // 00723364 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072336A add esp, 0x04
    if (c.eax != c.edi) {  // 0072336F jz 0x00723386
        W32(c.eax, 0x7F4A1Cu);  // 00723371 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x720B00u);  // 00723377 mov dword ptr [eax+0x04], 0x720B00
        W32(c.eax + 0x8u, c.esi);  // 0072337E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00723381 mov [eax+0x0C], edi
        goto loc_00723388;  // 00723384 jmp 0x00723388
    }
    c.eax = 0u;  // 00723386 xor eax, eax
loc_00723388:
    Push(c, c.edi);  // 00723388 push edi
    Push(c, c.eax);  // 00723389 push eax
    Push(c, c.esi);  // 0072338A push esi
    Push(c, c.edi);  // 0072338B push edi
    Push(c, c.edi);  // 0072338C push edi
    Push(c, c.edi);  // 0072338D push edi
    CallAt(c, R32(0x92216Cu), 0x00723394);  // 0072338E call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 00723394 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA8Cu);  // 0072339A mov eax, [ecx+0xA8C]
    c.ebp = R32(0x922EC0u);  // 007233A0 mov ebp, [0x00922EC0]
    Push(c, c.eax);  // 007233A6 push eax
    CallAt(c, 0x0011DB20, 0x007233AC);  // 007233A7 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 007233AC add esp, 0x1C
    if (c.eax == c.edi) {  // 007233B1 jnz 0x007233B8
        c.eax = 0x922E94u;  // 007233B3 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007233B8 push 0x2D315AF3
    c.ecx = c.eax;  // 007233BD mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007233C4);  // 007233BF call 0x0045CD50
    c.esi = c.eax;  // 007233C4 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.edi) {  // 007233C9 jnbe 0x007233D6
        Push(c, 0x4u);  // 007233CB push 0x04
        Push(c, 0x1u);  // 007233CD push 0x01
        c.ecx = c.esi;  // 007233CF mov ecx, esi
        CallAt(c, 0x00015A90, 0x007233D6);  // 007233D1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 007233D6 mov esi, [esi]
    c.edi = R32(0x921FDCu);  // 007233D8 mov edi, [0x00921FDC]
    c.esi = R32(c.esi);  // 007233DE mov esi, [esi]
    Push(c, 0x18u);  // 007233E0 push 0x18
    c.edi = c.edi + 0xA8Cu;  // 007233E2 add edi, 0xA8C
    CallAt(c, R32(0x922928u), 0x007233EE);  // 007233E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007233EE add esp, 0x04
    if (c.eax != 0) {  // 007233F3 jz 0x00723416
        W32(c.eax, 0x7FFBE4u);  // 007233F5 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 007233FB mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 00723402 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00723405 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00723407 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x40u);  // 0072340A mov dword ptr [eax+0x10], 0x40
        W32(c.eax + 0x14u, c.ebp);  // 00723411 mov [eax+0x14], ebp
        goto loc_00723418;  // 00723414 jmp 0x00723418
    }
    c.eax = 0u;  // 00723416 xor eax, eax
loc_00723418:
    Push(c, 0x0u);  // 00723418 push 0x00
    Push(c, c.eax);  // 0072341A push eax
    Push(c, c.esi);  // 0072341B push esi
    Push(c, 0x0u);  // 0072341C push 0x00
    Push(c, 0x0u);  // 0072341E push 0x00
    Push(c, 0x0u);  // 00723420 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00723428);  // 00723422 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00723428 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA8Cu);  // 0072342D mov eax, [eax+0xA8C]
    c.ebp = R32(0x922EC0u);  // 00723433 mov ebp, [0x00922EC0]
    Push(c, c.eax);  // 00723439 push eax
    CallAt(c, 0x0011DB20, 0x0072343F);  // 0072343A call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0072343F add esp, 0x1C
    if (c.eax == 0) {  // 00723444 jnz 0x0072344B
        c.eax = 0x922E94u;  // 00723446 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072344B push 0x2D315AF3
    c.ecx = c.eax;  // 00723450 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00723457);  // 00723452 call 0x0045CD50
    c.esi = c.eax;  // 00723457 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0072345D jnbe 0x0072346A
        Push(c, 0x5u);  // 0072345F push 0x05
        Push(c, 0x2u);  // 00723461 push 0x02
        c.ecx = c.esi;  // 00723463 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072346A);  // 00723465 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072346A mov eax, [esi]
    c.edi = R32(0x921FDCu);  // 0072346C mov edi, [0x00921FDC]
    c.esi = R32(c.eax + 0x4u);  // 00723472 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00723475 add eax, 0x04
    Push(c, 0x18u);  // 00723478 push 0x18
    c.edi = c.edi + 0xA8Cu;  // 0072347A add edi, 0xA8C
    CallAt(c, R32(0x922928u), 0x00723486);  // 00723480 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00723486 add esp, 0x04
    if (c.eax != 0) {  // 0072348B jz 0x007234AE
        W32(c.eax, 0x7FFBE4u);  // 0072348D mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x70F6C0u);  // 00723493 mov dword ptr [eax+0x04], 0x70F6C0
        W32(c.eax + 0x8u, c.esi);  // 0072349A mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0072349D mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0072349F mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x40u);  // 007234A2 mov dword ptr [eax+0x10], 0x40
        W32(c.eax + 0x14u, c.ebp);  // 007234A9 mov [eax+0x14], ebp
        goto loc_007234B0;  // 007234AC jmp 0x007234B0
    }
    c.eax = 0u;  // 007234AE xor eax, eax
loc_007234B0:
    Push(c, 0x0u);  // 007234B0 push 0x00
    Push(c, c.eax);  // 007234B2 push eax
    Push(c, c.esi);  // 007234B3 push esi
    Push(c, 0x0u);  // 007234B4 push 0x00
    Push(c, 0x0u);  // 007234B6 push 0x00
    Push(c, 0x0u);  // 007234B8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007234C0);  // 007234BA call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 007234C0 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA8Cu);  // 007234C6 mov eax, [edx+0xA8C]
    c.ebp = R32(0x922EC0u);  // 007234CC mov ebp, [0x00922EC0]
    Push(c, c.eax);  // 007234D2 push eax
    CallAt(c, 0x0011DB20, 0x007234D8);  // 007234D3 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 007234D8 add esp, 0x1C
    if (c.eax == 0) {  // 007234DD jnz 0x007234E4
        c.eax = 0x922E94u;  // 007234DF mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007234E4 push 0x2D315AF3
    c.ecx = c.eax;  // 007234E9 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007234F0);  // 007234EB call 0x0045CD50
    c.esi = c.eax;  // 007234F0 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 007234F6 jnbe 0x00723503
        Push(c, 0x6u);  // 007234F8 push 0x06
        Push(c, 0x3u);  // 007234FA push 0x03
        c.ecx = c.esi;  // 007234FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x00723503);  // 007234FE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00723503 mov eax, [esi]
    c.edi = R32(0x921FDCu);  // 00723505 mov edi, [0x00921FDC]
    c.esi = R32(c.eax + 0x8u);  // 0072350B mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0072350E add eax, 0x08
    Push(c, 0x18u);  // 00723511 push 0x18
    c.edi = c.edi + 0xA8Cu;  // 00723513 add edi, 0xA8C
    CallAt(c, R32(0x922928u), 0x0072351F);  // 00723519 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072351F add esp, 0x04
    if (c.eax != 0) {  // 00723524 jz 0x00723547
        W32(c.eax, 0x7FFBE4u);  // 00723526 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x715B00u);  // 0072352C mov dword ptr [eax+0x04], 0x715B00
        W32(c.eax + 0x8u, c.esi);  // 00723533 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00723536 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00723538 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x40u);  // 0072353B mov dword ptr [eax+0x10], 0x40
        W32(c.eax + 0x14u, c.ebp);  // 00723542 mov [eax+0x14], ebp
        goto loc_00723549;  // 00723545 jmp 0x00723549
    }
    c.eax = 0u;  // 00723547 xor eax, eax
loc_00723549:
    Push(c, 0x0u);  // 00723549 push 0x00
    Push(c, c.eax);  // 0072354B push eax
    Push(c, c.esi);  // 0072354C push esi
    Push(c, 0x0u);  // 0072354D push 0x00
    Push(c, 0x0u);  // 0072354F push 0x00
    Push(c, 0x0u);  // 00723551 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00723559);  // 00723553 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00723559 add esp, 0x18
    Push(c, 0x7F4E40u);  // 0072355C push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 00723561 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072356A);  // 00723565 call 0x0011EB50
    c.edi = R32(c.esp + 0x18u);  // 0072356A mov edi, [esp+0x18]
    Push(c, 0x0u);  // 0072356E push 0x00
    Push(c, 0x0u);  // 00723570 push 0x00
    Push(c, 0x0u);  // 00723572 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00723574 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00723578 push edx
    Push(c, c.edi);  // 00723579 push edi
    W32(c.esp + 0x38u, 0x2u);  // 0072357A mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221DCu), 0x00723588);  // 00723582 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00723588 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0072358B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0072358F mov esi, eax
    W32(c.esp + 0x24u, c.ebx);  // 00723591 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0072359A);  // 00723595 call 0x0011D640
    Push(c, 0x81CBC0u);  // 0072359A push 0x81CBC0
    c.ecx = c.esp + 0x14u;  // 0072359F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007235A8);  // 007235A3 call 0x0011EB50
    Push(c, 0x0u);  // 007235A8 push 0x00
    Push(c, 0x0u);  // 007235AA push 0x00
    Push(c, 0x0u);  // 007235AC push 0x00
    c.eax = c.esp + 0x1Cu;  // 007235AE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007235B2 push eax
    Push(c, c.edi);  // 007235B3 push edi
    W32(c.esp + 0x38u, 0x3u);  // 007235B4 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221DCu), 0x007235C2);  // 007235BC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007235C2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007235C5 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 007235C9 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x007235D2);  // 007235CD call 0x0011D640
    Push(c, 0x3F800000u);  // 007235D2 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007235DC);  // 007235D7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007235DC add esp, 0x04
    Push(c, 0x81CBA4u);  // 007235DF push 0x81CBA4
    c.ecx = c.esp + 0x14u;  // 007235E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007235ED);  // 007235E8 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 007235ED mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 007235F3 mov eax, [ecx+0xA78]
    Push(c, 0x0u);  // 007235F9 push 0x00
    Push(c, 0xF7458E42u);  // 007235FB push 0xF7458E42
    c.edx = c.esp + 0x18u;  // 00723600 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00723604 push edx
    Push(c, c.eax);  // 00723605 push eax
    W32(c.esp + 0x34u, 0x4u);  // 00723606 mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x92220Cu), 0x00723614);  // 0072360E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00723614 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00723617 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 0072361B mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00723624);  // 0072361F call 0x0011D640
    c.eax = 0xF7458E42u;  // 00723624 mov eax, 0xF7458E42
    Push(c, c.eax);  // 00723629 push eax
    Push(c, c.ecx);  // 0072362A push ecx
    c.ecx = R32(0x921FDCu);  // 0072362B mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 00723631 mov edx, [ecx+0xA78]
    c.eax = c.esp;  // 00723637 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00723639 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0072363D mov [eax], edx
    CallAt(c, 0x0011E570, 0x00723644);  // 0072363F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00723644 add esp, 0x08
    Push(c, 0x81CB88u);  // 00723647 push 0x81CB88
    c.ecx = c.esp + 0x14u;  // 0072364C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00723655);  // 00723650 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 00723655 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 0072365A mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 00723660 push 0x00
    W32(c.esp + 0x28u, 0x5u);  // 00723662 mov dword ptr [esp+0x28], 0x05
    Push(c, 0xF7458E42u);  // 0072366A push 0xF7458E42
    c.ecx = c.esp + 0x18u;  // 0072366F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00723673 push ecx
    Push(c, c.eax);  // 00723674 push eax
    CallAt(c, R32(0x92220Cu), 0x0072367B);  // 00723675 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072367B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0072367E lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00723682 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0072368B);  // 00723686 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072368B mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 00723691 mov eax, 0xF7458E42
    Push(c, c.eax);  // 00723696 push eax
    Push(c, c.ecx);  // 00723697 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 00723698 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0072369E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007236A0 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 007236A4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007236AB);  // 007236A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007236AB add esp, 0x08
    Push(c, 0x81B81Cu);  // 007236AE push 0x81B81C
    c.ecx = c.esp + 0x18u;  // 007236B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007236BC);  // 007236B7 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 007236BC mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 007236C2 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 007236C8 push 0x00
    Push(c, 0x0u);  // 007236CA push 0x00
    c.ecx = c.esp + 0x1Cu;  // 007236CC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007236D0 push ecx
    Push(c, c.eax);  // 007236D1 push eax
    W32(c.esp + 0x34u, 0x6u);  // 007236D2 mov dword ptr [esp+0x34], 0x06
    CallAt(c, R32(0x92220Cu), 0x007236E0);  // 007236DA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 007236E0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 007236E3 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 007236E7 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x007236F0);  // 007236EB call 0x0011D640
    Push(c, c.esi);  // 007236F0 push esi
    CallAt(c, R32(0x9221F4u), 0x007236F7);  // 007236F1 call [0x009221F4]
    c.ecx = R32(c.esp + 0x20u);  // 007236F7 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 007236FB add esp, 0x04
    c.edi = Pop(c);  // 007236FE pop edi
    c.esi = Pop(c);  // 007236FF pop esi
    c.ebp = Pop(c);  // 00723700 pop ebp
    W32(c.fs_base, c.ecx);  // 00723701 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00723708 pop ebx
    c.esp = c.esp + 0x18u;  // 00723709 add esp, 0x18
    return Ret(c);  // 0072370C ret
}

// BroLvl_mons1_Event3AiTrig3_WaitNotifyLoop_726A00 (00726A00): the texts event3_ai_trig3, trigger, event3_ai_3, event3_ai_trig3_delete; calls ScriptString_FromText, ScrWait_NotifyName, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x922B20, 0x92249C, 0x922520, 0x922D0C, 0x922DF4, 0x922D24, 0x922210, 0x922540; a loop; an SEH frame
void BroLvl_mons1_Event3AiTrig3_WaitNotifyLoop_726A00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00726A00 push 0xFFFFFFFF
    Push(c, 0x3640C3u);  // 00726A02 push 0x3640C3
    c.eax = R32(c.fs_base);  // 00726A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00726A0D push eax
    W32(c.fs_base, c.esp);  // 00726A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00726A15 sub esp, 0x38
    Push(c, c.ebx);  // 00726A18 push ebx
    Push(c, c.ebp);  // 00726A19 push ebp
    c.ebp = 0u;  // 00726A1A xor ebp, ebp
    Push(c, c.esi);  // 00726A1C push esi
    Push(c, c.edi);  // 00726A1D push edi
    W32(c.esp + 0x18u, c.ebp);  // 00726A1E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00726A22 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00726A26 mov [esp+0x20], ebp
    W32(c.esp + 0x50u, c.ebp);  // 00726A2A mov [esp+0x50], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00726A2E mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00726A32 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00726A36 mov [esp+0x2C], ebp
    Push(c, 0x81CF74u);  // 00726A3A push 0x81CF74
    c.ecx = c.esp + 0x14u;  // 00726A3F lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00726A43 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x00726A4D);  // 00726A48 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00726A4D push 0x83AA58
    Push(c, c.ecx);  // 00726A52 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00726A53 mov [esp+0x1C], esp
    c.esi = c.esp;  // 00726A57 mov esi, esp
    Push(c, c.ebp);  // 00726A59 push ebp
    Push(c, c.ebp);  // 00726A5A push ebp
    Push(c, c.ebp);  // 00726A5B push ebp
    c.eax = c.esp + 0x24u;  // 00726A5C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00726A60 push 0xD786B4C
    Push(c, c.eax);  // 00726A65 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00726A66 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00726A71);  // 00726A6B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00726A71 add esp, 0x14
    W32(c.esi, c.eax);  // 00726A74 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00726A7B);  // 00726A76 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00726A7B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00726A7E lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00726A82 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00726A8C);  // 00726A87 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00726A8C mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00726A93 jz 0x00726A9A
        c.eax = c.eax + 0x4u;  // 00726A95 add eax, 0x04
        goto loc_00726A9C;  // 00726A98 jmp 0x00726A9C
    }
    c.eax = 0u;  // 00726A9A xor eax, eax
loc_00726A9C:
    c.esi = R32(c.eax);  // 00726A9C mov esi, [eax]
    Push(c, 0xCu);  // 00726A9E push 0x0C
    CallAt(c, R32(0x922928u), 0x00726AA6);  // 00726AA0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00726AA6 add esp, 0x04
    if (c.eax != c.ebp) {  // 00726AAB jz 0x00726ABF
        W32(c.eax, 0x7F5BA0u);  // 00726AAD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71FEA0u);  // 00726AB3 mov dword ptr [eax+0x04], 0x71FEA0
        W32(c.eax + 0x8u, c.esi);  // 00726ABA mov [eax+0x08], esi
        goto loc_00726AC1;  // 00726ABD jmp 0x00726AC1
    }
    c.eax = 0u;  // 00726ABF xor eax, eax
loc_00726AC1:
    Push(c, c.ebp);  // 00726AC1 push ebp
    Push(c, c.eax);  // 00726AC2 push eax
    Push(c, c.esi);  // 00726AC3 push esi
    Push(c, c.ebp);  // 00726AC4 push ebp
    Push(c, c.ebp);  // 00726AC5 push ebp
    Push(c, c.ebp);  // 00726AC6 push ebp
    CallAt(c, R32(0x92216Cu), 0x00726ACD);  // 00726AC7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00726ACD add esp, 0x18
    Push(c, 0x81CF68u);  // 00726AD0 push 0x81CF68
    c.ecx = c.esp + 0x14u;  // 00726AD5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00726ADE);  // 00726AD9 call 0x0011EB50
    Push(c, c.ebp);  // 00726ADE push ebp
    c.ecx = c.esp + 0x28u;  // 00726ADF lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00726AE3 push ecx
    c.eax = 0xD786B4Cu;  // 00726AE4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00726AE9 push eax
    c.edx = c.esp + 0x1Cu;  // 00726AEA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00726AEE push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 00726AEF mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011F5D0, 0x00726AF9);  // 00726AF4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00726AF9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00726AFC lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00726B00 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00726B0A);  // 00726B05 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00726B0A mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00726B0E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00726B12 setnle al
    if (c.eax == c.ebp) goto loc_00726C99;  // 00726B17 jz 0x00726C99
    c.esi = 0x1u;  // 00726B1D mov esi, 0x01
loc_00726B22:
    c.ebx = c.esi - 0x1u;  // 00726B22 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00726B27 jnb 0x00726B31
        c.eax = R32(c.esp + 0x24u);  // 00726B29 mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 00726B2D add eax, ebp
        goto loc_00726B46;  // 00726B2F jmp 0x00726B46
    }
    c.ecx = c.esi + 0x3u;  // 00726B31 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00726B34 push ecx
    Push(c, c.esi);  // 00726B35 push esi
    c.ecx = c.esp + 0x2Cu;  // 00726B36 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00726B3F);  // 00726B3A call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00726B3F mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 00726B43 lea eax, [edx+ebp*1]
loc_00726B46:
    c.eax = R32(c.eax);  // 00726B46 mov eax, [eax]
    Push(c, c.eax);  // 00726B48 push eax
    c.ecx = c.esp + 0x40u;  // 00726B49 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00726B4D push ecx
    CallAt(c, R32(0x922B20u), 0x00726B54);  // 00726B4E call [0x00922B20]
    c.edx = R32(c.eax);  // 00726B54 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00726B56 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00726B59 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 00726B5D mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x34u);  // 00726B60 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00726B64 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x34u, c.ecx);  // 00726B69 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 00726B6D mov [esp+0x38], edx
    if (ua < ub) {  // 00726B71 jnb 0x00726B7C
        c.eax = R32(c.esp + 0x24u);  // 00726B73 mov eax, [esp+0x24]
        c.edi = c.eax + c.ebp * 1;  // 00726B77 lea edi, [eax+ebp*1]
        goto loc_00726B91;  // 00726B7A jmp 0x00726B91
    }
    c.ecx = c.esi + 0x3u;  // 00726B7C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00726B7F push ecx
    Push(c, c.esi);  // 00726B80 push esi
    c.ecx = c.esp + 0x2Cu;  // 00726B81 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00726B8A);  // 00726B85 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00726B8A mov edx, [esp+0x24]
    c.edi = c.edx + c.ebp * 1;  // 00726B8E lea edi, [edx+ebp*1]
loc_00726B91:
    c.eax = R32(c.esp + 0x38u);  // 00726B91 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x34u);  // 00726B95 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x30u);  // 00726B99 mov edx, [esp+0x30]
    Push(c, c.eax);  // 00726B9D push eax
    Push(c, c.ecx);  // 00726B9E push ecx
    Push(c, c.edx);  // 00726B9F push edx
    CallAt(c, R32(0x92249Cu), 0x00726BA6);  // 00726BA0 call [0x0092249C]
    c.ecx = R32(c.edi);  // 00726BA6 mov ecx, [edi]
    Push(c, c.eax);  // 00726BA8 push eax
    Push(c, c.ecx);  // 00726BA9 push ecx
    CallAt(c, R32(0x922520u), 0x00726BB0);  // 00726BAA call [0x00922520]
    W32(c.esp + 0x24u, c.eax);  // 00726BB0 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x34u);  // 00726BB4 mov eax, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 00726BB8 add esp, 0x14
    if (c.ebx < c.eax) {  // 00726BBD jnb 0x00726BC8
        c.eax = R32(c.esp + 0x18u);  // 00726BBF mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 00726BC3 lea edi, [eax+ebp*1]
        goto loc_00726BDD;  // 00726BC6 jmp 0x00726BDD
    }
    c.ecx = c.esi + 0x3u;  // 00726BC8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00726BCB push ecx
    Push(c, c.esi);  // 00726BCC push esi
    c.ecx = c.esp + 0x20u;  // 00726BCD lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00726BD6);  // 00726BD1 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00726BD6 mov edx, [esp+0x18]
    c.edi = c.edx + c.ebp * 1;  // 00726BDA lea edi, [edx+ebp*1]
loc_00726BDD:
    c.ecx = R32(c.esp + 0x10u);  // 00726BDD mov ecx, [esp+0x10]
    c.eax = c.edi;  // 00726BE1 mov eax, edi
    Push(c, 0x3F000000u);  // 00726BE3 push 0x3F000000
    W32(c.eax, c.ecx);  // 00726BE8 mov [eax], ecx
    CallAt(c, 0x0011E4F0, 0x00726BEF);  // 00726BEA call 0x0011E4F0
    c.eax = R32(c.esp + 0x24u);  // 00726BEF mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00726BF3 add esp, 0x04
    if (c.ebx >= c.eax) {  // 00726BF8 jb 0x00726C0F
        c.edx = c.esi + 0x3u;  // 00726BFA lea edx, [esi+0x03]
        Push(c, c.edx);  // 00726BFD push edx
        Push(c, c.esi);  // 00726BFE push esi
        c.ecx = c.esp + 0x20u;  // 00726BFF lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00726C08);  // 00726C03 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 00726C08 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 00726C0C lea edi, [eax+ebp*1]
    }
    c.eax = c.edi;  // 00726C0F mov eax, edi
    c.ecx = R32(c.eax);  // 00726C11 mov ecx, [eax]
    Push(c, 0x47C35000u);  // 00726C13 push 0x47C35000
    Push(c, c.ecx);  // 00726C18 push ecx
    CallAt(c, R32(0x922D0Cu), 0x00726C1F);  // 00726C19 call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 00726C1F mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00726C23 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00726C28 jb 0x00726C3F
        c.edx = c.esi + 0x3u;  // 00726C2A lea edx, [esi+0x03]
        Push(c, c.edx);  // 00726C2D push edx
        Push(c, c.esi);  // 00726C2E push esi
        c.ecx = c.esp + 0x20u;  // 00726C2F lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00726C38);  // 00726C33 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 00726C38 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 00726C3C lea edi, [eax+ebp*1]
    }
    c.eax = c.edi;  // 00726C3F mov eax, edi
    c.ecx = R32(c.eax);  // 00726C41 mov ecx, [eax]
    Push(c, 0x40800000u);  // 00726C43 push 0x40800000
    Push(c, c.ecx);  // 00726C48 push ecx
    CallAt(c, R32(0x922DF4u), 0x00726C4F);  // 00726C49 call [0x00922DF4]
    c.eax = R32(c.esp + 0x28u);  // 00726C4F mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00726C53 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00726C58 jb 0x00726C6F
        c.edx = c.esi + 0x3u;  // 00726C5A lea edx, [esi+0x03]
        Push(c, c.edx);  // 00726C5D push edx
        Push(c, c.esi);  // 00726C5E push esi
        c.ecx = c.esp + 0x20u;  // 00726C5F lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00726C68);  // 00726C63 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 00726C68 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 00726C6C lea edi, [eax+ebp*1]
    }
    c.ecx = R32(c.edi);  // 00726C6F mov ecx, [edi]
    Push(c, 0x0u);  // 00726C71 push 0x00
    Push(c, c.ecx);  // 00726C73 push ecx
    CallAt(c, R32(0x922D24u), 0x00726C7A);  // 00726C74 call [0x00922D24]
    c.ecx = R32(c.esp + 0x34u);  // 00726C7A mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00726C7E add esp, 0x08
    c.esi = c.esi + 1u;  // 00726C81 inc esi
    c.eax = 0u;  // 00726C82 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00726C84 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00726C87 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00726C8C setl al
    if (c.eax != 0) goto loc_00726B22;  // 00726C91 jnz 0x00726B22
    c.ebp = 0u;  // 00726C97 xor ebp, ebp
loc_00726C99:
    Push(c, 0x81CF50u);  // 00726C99 push 0x81CF50
    c.ecx = c.esp + 0x14u;  // 00726C9E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00726CA7);  // 00726CA2 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00726CA7 push 0x83AA58
    Push(c, c.ecx);  // 00726CAC push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00726CAD mov [esp+0x1C], esp
    c.esi = c.esp;  // 00726CB1 mov esi, esp
    Push(c, c.ebp);  // 00726CB3 push ebp
    Push(c, c.ebp);  // 00726CB4 push ebp
    Push(c, c.ebp);  // 00726CB5 push ebp
    c.eax = c.esp + 0x24u;  // 00726CB6 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00726CBA push 0xD786B4C
    Push(c, c.eax);  // 00726CBF push eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 00726CC0 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x00726CCB);  // 00726CC5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00726CCB add esp, 0x14
    W32(c.esi, c.eax);  // 00726CCE mov [esi], eax
    CallAt(c, 0x0011E750, 0x00726CD5);  // 00726CD0 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00726CD5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00726CD8 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00726CDC mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00726CE6);  // 00726CE1 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00726CE6 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00726CED jz 0x00726CF4
        c.eax = c.eax + 0x4u;  // 00726CEF add eax, 0x04
        goto loc_00726CF6;  // 00726CF2 jmp 0x00726CF6
    }
    c.eax = 0u;  // 00726CF4 xor eax, eax
loc_00726CF6:
    c.esi = R32(c.eax);  // 00726CF6 mov esi, [eax]
    Push(c, 0xCu);  // 00726CF8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00726D00);  // 00726CFA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00726D00 add esp, 0x04
    if (c.eax != c.ebp) {  // 00726D05 jz 0x00726D19
        W32(c.eax, 0x7F5BA0u);  // 00726D07 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x726040u);  // 00726D0D mov dword ptr [eax+0x04], 0x726040
        W32(c.eax + 0x8u, c.esi);  // 00726D14 mov [eax+0x08], esi
        goto loc_00726D1B;  // 00726D17 jmp 0x00726D1B
    }
    c.eax = 0u;  // 00726D19 xor eax, eax
loc_00726D1B:
    Push(c, c.ebp);  // 00726D1B push ebp
    Push(c, c.eax);  // 00726D1C push eax
    Push(c, c.esi);  // 00726D1D push esi
    Push(c, c.ebp);  // 00726D1E push ebp
    Push(c, c.ebp);  // 00726D1F push ebp
    Push(c, c.ebp);  // 00726D20 push ebp
    CallAt(c, R32(0x92216Cu), 0x00726D27);  // 00726D21 call [0x0092216C]
    c.edx = R32(c.esp + 0x38u);  // 00726D27 mov edx, [esp+0x38]
    c.eax = 0u;  // 00726D2B xor eax, eax
    c.esp = c.esp + 0x18u;  // 00726D2D add esp, 0x18
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00726D32 setnle al
    if (c.eax == c.ebp) goto loc_00726DBC;  // 00726D37 jz 0x00726DBC
    c.esi = 0x1u;  // 00726D3D mov esi, 0x01
loc_00726D42:
    c.eax = R32(c.esp + 0x20u);  // 00726D42 mov eax, [esp+0x20]
    c.ebx = c.esi - 0x1u;  // 00726D46 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00726D4B jnb 0x00726D56
        c.ecx = R32(c.esp + 0x18u);  // 00726D4D mov ecx, [esp+0x18]
        c.edi = c.ecx + c.ebp * 1;  // 00726D51 lea edi, [ecx+ebp*1]
        goto loc_00726D6B;  // 00726D54 jmp 0x00726D6B
    }
    c.edx = c.esi + 0x3u;  // 00726D56 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00726D59 push edx
    Push(c, c.esi);  // 00726D5A push esi
    c.ecx = c.esp + 0x20u;  // 00726D5B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00726D64);  // 00726D5F call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00726D64 mov eax, [esp+0x18]
    c.edi = c.eax + c.ebp * 1;  // 00726D68 lea edi, [eax+ebp*1]
loc_00726D6B:
    c.eax = R32(c.edi);  // 00726D6B mov eax, [edi]
    Push(c, c.eax);  // 00726D6D push eax
    CallAt(c, R32(0x922210u), 0x00726D74);  // 00726D6E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00726D74 add esp, 0x04
    if (c.eax != 0) {  // 00726D79 jz 0x00726DA2
        if (c.ebx >= R32(c.esp + 0x20u)) {  // 00726D7F jb 0x00726D96
            c.ecx = c.esi + 0x3u;  // 00726D81 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00726D84 push ecx
            Push(c, c.esi);  // 00726D85 push esi
            c.ecx = c.esp + 0x20u;  // 00726D86 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x00726D8F);  // 00726D8A call 0x00015A90
            c.edx = R32(c.esp + 0x18u);  // 00726D8F mov edx, [esp+0x18]
            c.edi = c.edx + c.ebp * 1;  // 00726D93 lea edi, [edx+ebp*1]
        }
        c.edi = R32(c.edi);  // 00726D96 mov edi, [edi]
        Push(c, c.edi);  // 00726D98 push edi
        CallAt(c, R32(0x922540u), 0x00726D9F);  // 00726D99 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00726D9F add esp, 0x04
    }
    c.edx = R32(c.esp + 0x20u);  // 00726DA2 mov edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00726DA6 inc esi
    c.ecx = 0u;  // 00726DA7 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00726DA9 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00726DAC add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00726DB1 setl cl
    c.eax = c.ecx;  // 00726DB4 mov eax, ecx
    if (c.eax != 0) goto loc_00726D42;  // 00726DB8 jnz 0x00726D42
    c.ebp = 0u;  // 00726DBA xor ebp, ebp
loc_00726DBC:
    c.eax = R32(c.esp + 0x24u);  // 00726DBC mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00726DC2 mov byte ptr [esp+0x50], 0x00
    if (ua != ub) {  // 00726DC7 jz 0x00726DD2
        Push(c, c.eax);  // 00726DC9 push eax
        CallAt(c, 0x002F5E10, 0x00726DCF);  // 00726DCA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00726DCF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00726DD2 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00726DD8 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 00726DE0 jz 0x00726DEB
        Push(c, c.eax);  // 00726DE2 push eax
        CallAt(c, 0x002F5E10, 0x00726DE8);  // 00726DE3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00726DE8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 00726DEB mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00726DEF pop edi
    c.esi = Pop(c);  // 00726DF0 pop esi
    c.ebp = Pop(c);  // 00726DF1 pop ebp
    W32(c.fs_base, c.ecx);  // 00726DF2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00726DF9 pop ebx
    c.esp = c.esp + 0x44u;  // 00726DFA add esp, 0x44
    return Ret(c);  // 00726DFD ret
}

// BroLvl_mons1_Event6Briefing_WaitFrames_72AD00 (0072AD00): a piece of BroLvl_mons1_Event6Briefing (+0xCE0); the texts play_music_BG_Mons_3_ChaseMX, Bip01 Head, smith death complete, Mons1_event3_Jeep_GearGrind, jeeps go; calls Scr_WaitFrames, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_HashName, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x922928, 0x922168, 0x92218C, 0x92216C, 0x9221EC, 0x9221A4, 0x92261C, 0x9221DC; an SEH frame
void BroLvl_mons1_Event6Briefing_WaitFrames_72AD00(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0072AD00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0072AD06 push 0xFFFFFFFF
    Push(c, 0x364417u);  // 0072AD08 push 0x364417
    Push(c, c.eax);  // 0072AD0D push eax
    c.eax = R32(0x921FDCu);  // 0072AD0E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 0072AD13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0072AD1A sub esp, 0x14
    Push(c, c.ebx);  // 0072AD1D push ebx
    Push(c, c.esi);  // 0072AD1E push esi
    c.esi = R32(c.eax + 0x7F8u);  // 0072AD1F mov esi, [eax+0x7F8]
    Push(c, c.edi);  // 0072AD25 push edi
    Push(c, 0xCu);  // 0072AD26 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072AD2E);  // 0072AD28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072AD2E add esp, 0x04
    if (c.eax != 0) {  // 0072AD33 jz 0x0072AD47
        W32(c.eax, 0x7F5BA0u);  // 0072AD35 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3860u);  // 0072AD3B mov dword ptr [eax+0x04], 0x6D3860
        W32(c.eax + 0x8u, c.esi);  // 0072AD42 mov [eax+0x08], esi
        goto loc_0072AD49;  // 0072AD45 jmp 0x0072AD49
    }
    c.eax = 0u;  // 0072AD47 xor eax, eax
loc_0072AD49:
    Push(c, 0x0u);  // 0072AD49 push 0x00
    Push(c, c.eax);  // 0072AD4B push eax
    Push(c, c.esi);  // 0072AD4C push esi
    Push(c, 0x0u);  // 0072AD4D push 0x00
    Push(c, 0x0u);  // 0072AD4F push 0x00
    Push(c, 0x0u);  // 0072AD51 push 0x00
    CallAt(c, R32(0x922168u), 0x0072AD59);  // 0072AD53 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0072AD59 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0072AD62);  // 0072AD5C call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0072AD64 jz 0x0072AD70
        Push(c, 0x0u);  // 0072AD66 push 0x00
        CallAt(c, 0x0011E540, 0x0072AD6D);  // 0072AD68 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0072AD6D add esp, 0x04
    }
    Push(c, 0x3F000000u);  // 0072AD70 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0072AD7A);  // 0072AD75 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 0072AD7A mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 0072AD80 mov eax, [ecx+0xA3C]
    c.ebx = R32(0x922EC0u);  // 0072AD86 mov ebx, [0x00922EC0]
    Push(c, c.eax);  // 0072AD8C push eax
    CallAt(c, 0x0011DB20, 0x0072AD92);  // 0072AD8D call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 0072AD92 add esp, 0x08
    if (c.eax == 0) {  // 0072AD97 jnz 0x0072AD9E
        c.eax = 0x922E94u;  // 0072AD99 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072AD9E push 0x2D315AF3
    c.ecx = c.eax;  // 0072ADA3 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0072ADAA);  // 0072ADA5 call 0x0045CD50
    c.esi = c.eax;  // 0072ADAA mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0072ADB0 jnbe 0x0072ADBD
        Push(c, 0x5u);  // 0072ADB2 push 0x05
        Push(c, 0x2u);  // 0072ADB4 push 0x02
        c.ecx = c.esi;  // 0072ADB6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072ADBD);  // 0072ADB8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072ADBD mov eax, [esi]
    c.edi = R32(0x921FDCu);  // 0072ADBF mov edi, [0x00921FDC]
    c.esi = R32(c.eax + 0x4u);  // 0072ADC5 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0072ADC8 add eax, 0x04
    Push(c, 0x18u);  // 0072ADCB push 0x18
    c.edi = c.edi + 0xA3Cu;  // 0072ADCD add edi, 0xA3C
    CallAt(c, R32(0x922928u), 0x0072ADD9);  // 0072ADD3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072ADD9 add esp, 0x04
    if (c.eax != 0) {  // 0072ADDE jz 0x0072AE01
        W32(c.eax, 0x7FFBE4u);  // 0072ADE0 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x70F6C0u);  // 0072ADE6 mov dword ptr [eax+0x04], 0x70F6C0
        W32(c.eax + 0x8u, c.esi);  // 0072ADED mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 0072ADF0 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 0072ADF2 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1Fu);  // 0072ADF5 mov dword ptr [eax+0x10], 0x1F
        W32(c.eax + 0x14u, c.ebx);  // 0072ADFC mov [eax+0x14], ebx
        goto loc_0072AE03;  // 0072ADFF jmp 0x0072AE03
    }
    c.eax = 0u;  // 0072AE01 xor eax, eax
loc_0072AE03:
    Push(c, 0x0u);  // 0072AE03 push 0x00
    Push(c, c.eax);  // 0072AE05 push eax
    Push(c, c.esi);  // 0072AE06 push esi
    Push(c, 0x0u);  // 0072AE07 push 0x00
    Push(c, 0x0u);  // 0072AE09 push 0x00
    Push(c, 0x0u);  // 0072AE0B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072AE13);  // 0072AE0D call [0x0092216C]
    Push(c, 0x402CCCCDu);  // 0072AE13 push 0x402CCCCD
    CallAt(c, 0x0011E4F0, 0x0072AE1D);  // 0072AE18 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072AE1D mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA7Cu);  // 0072AE22 mov eax, [eax+0xA7C]
    Push(c, c.eax);  // 0072AE28 push eax
    CallAt(c, R32(0x9221ECu), 0x0072AE2F);  // 0072AE29 call [0x009221EC]
    Push(c, 0x3E99999Au);  // 0072AE2F push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0072AE39);  // 0072AE34 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 0072AE39 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x7F8u);  // 0072AE3F mov eax, [ecx+0x7F8]
    Push(c, 0xD439C2A1u);  // 0072AE45 push 0xD439C2A1
    Push(c, c.eax);  // 0072AE4A push eax
    CallAt(c, R32(0x9221A4u), 0x0072AE51);  // 0072AE4B call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072AE51 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x2Cu;  // 0072AE56 add esp, 0x2C
    if (c.eax != 0) {  // 0072AE5B jz 0x0072AE62
        c.esi = c.eax + 0x4u;  // 0072AE5D lea esi, [eax+0x04]
        goto loc_0072AE64;  // 0072AE60 jmp 0x0072AE64
    }
    c.esi = 0u;  // 0072AE62 xor esi, esi
loc_0072AE64:
    c.edx = c.esp + 0xCu;  // 0072AE64 lea edx, [esp+0x0C]
    Push(c, 0x81B3A0u);  // 0072AE68 push 0x81B3A0
    Push(c, c.edx);  // 0072AE6D push edx
    CallAt(c, 0x0011D890, 0x0072AE73);  // 0072AE6E call 0x0011D890
    c.eax = R32(c.eax);  // 0072AE73 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072AE75 mov ecx, [esi]
    Push(c, c.eax);  // 0072AE77 push eax
    Push(c, c.ecx);  // 0072AE78 push ecx
    CallAt(c, R32(0x9221A4u), 0x0072AE7F);  // 0072AE79 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072AE7F mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA24u);  // 0072AE84 mov eax, [eax+0xA24]
    Push(c, c.eax);  // 0072AE8A push eax
    CallAt(c, R32(0x9221ECu), 0x0072AE91);  // 0072AE8B call [0x009221EC]
    c.esp = c.esp + 0x14u;  // 0072AE91 add esp, 0x14
    Push(c, 0x83C714u);  // 0072AE94 push 0x83C714
    c.ecx = c.esp + 0x10u;  // 0072AE99 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0072AEA2);  // 0072AE9D call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0072AEA2 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 0072AEA8 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 0072AEAE push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0072AEAF mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x0072AEBC);  // 0072AEB7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0072AEBC add esp, 0x04
    if (c.eax == 0) {  // 0072AEC1 jnz 0x0072AEC8
        c.eax = 0x922E94u;  // 0072AEC3 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072AEC8 push 0x2D315AF3
    c.ecx = c.eax;  // 0072AECD mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0072AED4);  // 0072AECF call 0x0045CD50
    c.esi = c.eax;  // 0072AED4 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0072AEDA jnbe 0x0072AEE7
        Push(c, 0x5u);  // 0072AEDC push 0x05
        Push(c, 0x2u);  // 0072AEDE push 0x02
        c.ecx = c.esi;  // 0072AEE0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072AEE7);  // 0072AEE2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072AEE7 mov eax, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 0072AEE9 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xCu;  // 0072AEF1 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0072AEF5 push edx
    c.eax = c.eax + 0x4u;  // 0072AEF6 add eax, 0x04
    c.eax = R32(c.eax);  // 0072AEF9 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 0072AEFB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0072AEFF push ecx
    Push(c, c.eax);  // 0072AF00 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0072AF01 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0072AF07 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0072AF0D movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0072AF19);  // 0072AF13 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 0072AF19 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0072AF1C lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0072AF20 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072AF2D);  // 0072AF28 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072AF2D mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 0072AF33 mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 0072AF39 push eax
    CallAt(c, 0x0011DB20, 0x0072AF3F);  // 0072AF3A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0072AF3F add esp, 0x04
    if (c.eax == 0) {  // 0072AF44 jnz 0x0072AF4B
        c.eax = 0x922E94u;  // 0072AF46 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072AF4B push 0x2D315AF3
    c.ecx = c.eax;  // 0072AF50 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0072AF57);  // 0072AF52 call 0x0045CD50
    c.esi = c.eax;  // 0072AF57 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0072AF5D jnbe 0x0072AF6A
        Push(c, 0x5u);  // 0072AF5F push 0x05
        Push(c, 0x2u);  // 0072AF61 push 0x02
        c.ecx = c.esi;  // 0072AF63 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072AF6A);  // 0072AF65 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072AF6A mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 0072AF6C mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0072AF6F add eax, 0x04
    Push(c, 0x18u);  // 0072AF72 push 0x18
    CallAt(c, R32(0x922928u), 0x0072AF7A);  // 0072AF74 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072AF7A add esp, 0x04
    if (c.eax != 0) {  // 0072AF7F jz 0x0072AFAA
        c.edx = R32(c.esp + 0x14u);  // 0072AF81 mov edx, [esp+0x14]
        c.ecx = c.eax + 0xCu;  // 0072AF85 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0072AF88 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x6D6750u);  // 0072AF8E mov dword ptr [eax+0x04], 0x6D6750
        W32(c.eax + 0x8u, c.esi);  // 0072AF95 mov [eax+0x08], esi
        W32(c.ecx, c.edx);  // 0072AF98 mov [ecx], edx
        c.edx = R32(c.esp + 0x18u);  // 0072AF9A mov edx, [esp+0x18]
        W32(c.ecx + 0x4u, c.edx);  // 0072AF9E mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0072AFA1 mov edx, [esp+0x1C]
        W32(c.ecx + 0x8u, c.edx);  // 0072AFA5 mov [ecx+0x08], edx
        goto loc_0072AFAC;  // 0072AFA8 jmp 0x0072AFAC
    }
    c.eax = 0u;  // 0072AFAA xor eax, eax
loc_0072AFAC:
    Push(c, 0x0u);  // 0072AFAC push 0x00
    Push(c, c.eax);  // 0072AFAE push eax
    Push(c, c.esi);  // 0072AFAF push esi
    Push(c, 0x0u);  // 0072AFB0 push 0x00
    Push(c, 0x0u);  // 0072AFB2 push 0x00
    Push(c, 0x0u);  // 0072AFB4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072AFBC);  // 0072AFB6 call [0x0092216C]
    Push(c, 0x3E19999Au);  // 0072AFBC push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0072AFC6);  // 0072AFC1 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072AFC6 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 0072AFCB mov eax, [eax+0xA3C]
    c.ebx = R32(0x922EC0u);  // 0072AFD1 mov ebx, [0x00922EC0]
    Push(c, c.eax);  // 0072AFD7 push eax
    CallAt(c, 0x0011DB20, 0x0072AFDD);  // 0072AFD8 call 0x0011DB20
    c.esp = c.esp + 0x20u;  // 0072AFDD add esp, 0x20
    if (c.eax == 0) {  // 0072AFE2 jnz 0x0072AFE9
        c.eax = 0x922E94u;  // 0072AFE4 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072AFE9 push 0x2D315AF3
    c.ecx = c.eax;  // 0072AFEE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0072AFF5);  // 0072AFF0 call 0x0045CD50
    c.esi = c.eax;  // 0072AFF5 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0072AFF7 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0072AFFC jnbe 0x0072B009
        Push(c, 0x4u);  // 0072AFFE push 0x04
        Push(c, 0x1u);  // 0072B000 push 0x01
        c.ecx = c.esi;  // 0072B002 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072B009);  // 0072B004 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0072B009 mov esi, [esi]
    c.edi = R32(0x921FDCu);  // 0072B00B mov edi, [0x00921FDC]
    c.esi = R32(c.esi);  // 0072B011 mov esi, [esi]
    Push(c, 0x18u);  // 0072B013 push 0x18
    c.edi = c.edi + 0xA3Cu;  // 0072B015 add edi, 0xA3C
    CallAt(c, R32(0x922928u), 0x0072B021);  // 0072B01B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B021 add esp, 0x04
    if (c.eax != 0) {  // 0072B026 jz 0x0072B049
        W32(c.eax, 0x7FFBE4u);  // 0072B028 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 0072B02E mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 0072B035 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0072B038 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0072B03A mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x1Fu);  // 0072B03D mov dword ptr [eax+0x10], 0x1F
        W32(c.eax + 0x14u, c.ebx);  // 0072B044 mov [eax+0x14], ebx
        goto loc_0072B04B;  // 0072B047 jmp 0x0072B04B
    }
    c.eax = 0u;  // 0072B049 xor eax, eax
loc_0072B04B:
    Push(c, 0x0u);  // 0072B04B push 0x00
    Push(c, c.eax);  // 0072B04D push eax
    Push(c, c.esi);  // 0072B04E push esi
    Push(c, 0x0u);  // 0072B04F push 0x00
    Push(c, 0x0u);  // 0072B051 push 0x00
    Push(c, 0x0u);  // 0072B053 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B05B);  // 0072B055 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 0072B05B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 0072B061 mov eax, [edx+0xA3C]
    c.ebx = R32(0x922EC0u);  // 0072B067 mov ebx, [0x00922EC0]
    Push(c, c.eax);  // 0072B06D push eax
    CallAt(c, 0x0011DB20, 0x0072B073);  // 0072B06E call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0072B073 add esp, 0x1C
    if (c.eax == 0) {  // 0072B078 jnz 0x0072B07F
        c.eax = 0x922E94u;  // 0072B07A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072B07F push 0x2D315AF3
    c.ecx = c.eax;  // 0072B084 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0072B08B);  // 0072B086 call 0x0045CD50
    c.esi = c.eax;  // 0072B08B mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0072B091 jnbe 0x0072B09E
        Push(c, 0x6u);  // 0072B093 push 0x06
        Push(c, 0x3u);  // 0072B095 push 0x03
        c.ecx = c.esi;  // 0072B097 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072B09E);  // 0072B099 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072B09E mov eax, [esi]
    c.edi = R32(0x921FDCu);  // 0072B0A0 mov edi, [0x00921FDC]
    c.esi = R32(c.eax + 0x8u);  // 0072B0A6 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0072B0A9 add eax, 0x08
    Push(c, 0x18u);  // 0072B0AC push 0x18
    c.edi = c.edi + 0xA3Cu;  // 0072B0AE add edi, 0xA3C
    CallAt(c, R32(0x922928u), 0x0072B0BA);  // 0072B0B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B0BA add esp, 0x04
    if (c.eax != 0) {  // 0072B0BF jz 0x0072B0E2
        W32(c.eax, 0x7FFBE4u);  // 0072B0C1 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x715B00u);  // 0072B0C7 mov dword ptr [eax+0x04], 0x715B00
        W32(c.eax + 0x8u, c.esi);  // 0072B0CE mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0072B0D1 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0072B0D3 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x1Fu);  // 0072B0D6 mov dword ptr [eax+0x10], 0x1F
        W32(c.eax + 0x14u, c.ebx);  // 0072B0DD mov [eax+0x14], ebx
        goto loc_0072B0E4;  // 0072B0E0 jmp 0x0072B0E4
    }
    c.eax = 0u;  // 0072B0E2 xor eax, eax
loc_0072B0E4:
    Push(c, 0x0u);  // 0072B0E4 push 0x00
    Push(c, c.eax);  // 0072B0E6 push eax
    Push(c, c.esi);  // 0072B0E7 push esi
    Push(c, 0x0u);  // 0072B0E8 push 0x00
    Push(c, 0x0u);  // 0072B0EA push 0x00
    Push(c, 0x0u);  // 0072B0EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B0F4);  // 0072B0EE call [0x0092216C]
    Push(c, 0x3F000000u);  // 0072B0F4 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0072B0FE);  // 0072B0F9 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072B0FE mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x94Cu)));  // 0072B103 mov cl, byte ptr [eax+0x94C]
    c.esp = c.esp + 0x1Cu;  // 0072B109 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 0072B10E jnz 0x0072B129
        c.edx = R32(c.eax + 0x4u);  // 0072B110 mov edx, [eax+0x04]
        Push(c, 0x81C5D0u);  // 0072B113 push 0x81C5D0
        Push(c, c.ecx);  // 0072B118 push ecx
        c.ecx = c.esp;  // 0072B119 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0072B11B mov [esp+0x14], esp
        W32(c.ecx, c.edx);  // 0072B11F mov [ecx], edx
        CallAt(c, 0x0011E750, 0x0072B126);  // 0072B121 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0072B126 add esp, 0x08
    }
    Push(c, 0x3E800000u);  // 0072B129 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0072B133);  // 0072B12E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072B133 add esp, 0x04
    Push(c, 0x81B724u);  // 0072B136 push 0x81B724
    c.ecx = c.esp + 0x10u;  // 0072B13B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0072B144);  // 0072B13F call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0072B144 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 0072B149 mov eax, [eax+0xA3C]
    Push(c, 0x0u);  // 0072B14F push 0x00
    Push(c, 0x0u);  // 0072B151 push 0x00
    Push(c, 0x0u);  // 0072B153 push 0x00
    c.ecx = c.esp + 0x18u;  // 0072B155 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0072B159 push ecx
    Push(c, c.eax);  // 0072B15A push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0072B15B mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0072B169);  // 0072B163 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0072B169 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0072B16C lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0072B170 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072B17D);  // 0072B178 call 0x0011D640
    Push(c, 0x3FC00000u);  // 0072B17D push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0072B187);  // 0072B182 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072B187 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072B18C add esp, 0x04
    if (c.eax != 0) {  // 0072B191 jz 0x0072B198
        c.eax = c.eax + 0x4u;  // 0072B193 add eax, 0x04
        goto loc_0072B19A;  // 0072B196 jmp 0x0072B19A
    }
    c.eax = 0u;  // 0072B198 xor eax, eax
loc_0072B19A:
    c.esi = R32(c.eax);  // 0072B19A mov esi, [eax]
    Push(c, 0xCu);  // 0072B19C push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B1A4);  // 0072B19E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B1A4 add esp, 0x04
    if (c.eax != 0) {  // 0072B1A9 jz 0x0072B1BD
        W32(c.eax, 0x7F5BA0u);  // 0072B1AB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7292E0u);  // 0072B1B1 mov dword ptr [eax+0x04], 0x7292E0
        W32(c.eax + 0x8u, c.esi);  // 0072B1B8 mov [eax+0x08], esi
        goto loc_0072B1BF;  // 0072B1BB jmp 0x0072B1BF
    }
    c.eax = 0u;  // 0072B1BD xor eax, eax
loc_0072B1BF:
    Push(c, 0x0u);  // 0072B1BF push 0x00
    Push(c, c.eax);  // 0072B1C1 push eax
    Push(c, c.esi);  // 0072B1C2 push esi
    Push(c, 0x0u);  // 0072B1C3 push 0x00
    Push(c, 0x0u);  // 0072B1C5 push 0x00
    Push(c, 0x0u);  // 0072B1C7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B1CF);  // 0072B1C9 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072B1CF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B1D4 add esp, 0x18
    if (c.eax != 0) {  // 0072B1D9 jz 0x0072B1E0
        c.esi = c.eax + 0x4u;  // 0072B1DB lea esi, [eax+0x04]
        goto loc_0072B1E2;  // 0072B1DE jmp 0x0072B1E2
    }
    c.esi = 0u;  // 0072B1E0 xor esi, esi
loc_0072B1E2:
    c.edx = c.esp + 0x10u;  // 0072B1E2 lea edx, [esp+0x10]
    Push(c, 0x81D318u);  // 0072B1E6 push 0x81D318
    Push(c, c.edx);  // 0072B1EB push edx
    CallAt(c, 0x0011D890, 0x0072B1F1);  // 0072B1EC call 0x0011D890
    c.eax = R32(c.eax);  // 0072B1F1 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072B1F3 mov ecx, [esi]
    Push(c, c.eax);  // 0072B1F5 push eax
    Push(c, c.ecx);  // 0072B1F6 push ecx
    CallAt(c, R32(0x9221A4u), 0x0072B1FD);  // 0072B1F7 call [0x009221A4]
    c.ecx = R32(c.esp + 0x30u);  // 0072B1FD mov ecx, [esp+0x30]
    c.esp = c.esp + 0x10u;  // 0072B201 add esp, 0x10
    c.edi = Pop(c);  // 0072B204 pop edi
    c.esi = Pop(c);  // 0072B205 pop esi
    W32(c.fs_base, c.ecx);  // 0072B206 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072B20D pop ebx
    c.esp = c.esp + 0x20u;  // 0072B20E add esp, 0x20
    return Ret(c);  // 0072B211 ret
}

// BroLvl_mons1_MillWave1Trucks_WaitTillLoop_72CC20 (0072CC20): the texts v_opeltruck_cover_mons, opel, targetname, event6_mill_truckPath1, event6_wave_truck1, event5_mill_wave1_truckSpawner, event5_mill_wave1, quick_mill; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_StartThread_ent_str_str_u_u_MONS1_73AE10, BroScr_SpawnerGroupParams_Init, Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS, Scr_Wait, Mission_Call13BE00_Level, ScriptString_Copy, BroLvl_mons1_Call, BroLvl_kasspass_ReleaseStringB970; the script interface's 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x922928, 0x92216C, 0x92287C, 0x922880, 0x922570, 0x922B94, 0x9221A4, 0x9222DC; a loop; an SEH frame
void BroLvl_mons1_MillWave1Trucks_WaitTillLoop_72CC20(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0072CC20 push 0xFFFFFFFF
    Push(c, 0x364620u);  // 0072CC22 push 0x364620
    c.eax = R32(c.fs_base);  // 0072CC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072CC2D push eax
    W32(c.fs_base, c.esp);  // 0072CC2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x12Cu;  // 0072CC35 sub esp, 0x12C
    Push(c, c.ebx);  // 0072CC3B push ebx
    Push(c, c.esi);  // 0072CC3C push esi
    Push(c, c.edi);  // 0072CC3D push edi
    Push(c, 0x81A5ACu);  // 0072CC3E push 0x81A5AC
    c.ecx = c.esp + 0x24u;  // 0072CC43 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0072CC4C);  // 0072CC47 call 0x0011EB50
    Push(c, 0x80E9E0u);  // 0072CC4C push 0x80E9E0
    c.ecx = c.esp + 0x28u;  // 0072CC51 lea ecx, [esp+0x28]
    W32(c.esp + 0x144u, 0x0u);  // 0072CC55 mov dword ptr [esp+0x144], 0x00
    CallAt(c, 0x0011EB50, 0x0072CC65);  // 0072CC60 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0072CC65 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0072CC6A lea ecx, [esp+0x14]
    W8(c.esp + 0x144u, uint8_t(0x1u));  // 0072CC6E mov byte ptr [esp+0x144], 0x01
    CallAt(c, 0x0011EB50, 0x0072CC7B);  // 0072CC76 call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 0072CC7B mov bl, 0x02
    Push(c, 0x81D4E8u);  // 0072CC7D push 0x81D4E8
    c.ecx = c.esp + 0x1Cu;  // 0072CC82 lea ecx, [esp+0x1C]
    W8(c.esp + 0x144u, uint8_t((c.ebx & 0xFF)));  // 0072CC86 mov byte ptr [esp+0x144], bl
    CallAt(c, 0x0011EB50, 0x0072CC92);  // 0072CC8D call 0x0011EB50
    Push(c, 0x0u);  // 0072CC92 push 0x00
    Push(c, 0x0u);  // 0072CC94 push 0x00
    c.eax = c.esp + 0x18u;  // 0072CC96 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0072CC9A push eax
    c.ecx = c.esp + 0x24u;  // 0072CC9B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0072CC9F push ecx
    W8(c.esp + 0x150u, uint8_t(0x3u));  // 0072CCA0 mov byte ptr [esp+0x150], 0x03
    CallAt(c, R32(0x9221D0u), 0x0072CCAE);  // 0072CCA8 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0072CCAE add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0072CCB1 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 0072CCB5 mov [esp+0x1C], eax
    W8(c.esp + 0x140u, uint8_t((c.ebx & 0xFF)));  // 0072CCB9 mov byte ptr [esp+0x140], bl
    CallAt(c, 0x0011D640, 0x0072CCC5);  // 0072CCC0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0072CCC5 lea ecx, [esp+0x10]
    W8(c.esp + 0x140u, uint8_t(0x1u));  // 0072CCC9 mov byte ptr [esp+0x140], 0x01
    CallAt(c, 0x0011D640, 0x0072CCD6);  // 0072CCD1 call 0x0011D640
    Push(c, 0x81D4D4u);  // 0072CCD6 push 0x81D4D4
    c.ecx = c.esp + 0x14u;  // 0072CCDB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072CCE4);  // 0072CCDF call 0x0011EB50
    c.edx = R32(c.esp + 0x1Cu);  // 0072CCE4 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0072CCE8 push edx
    c.eax = c.esp + 0x44u;  // 0072CCE9 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0072CCED push eax
    W8(c.esp + 0x148u, uint8_t(0x4u));  // 0072CCEE mov byte ptr [esp+0x148], 0x04
    CallAt(c, R32(0x922AF8u), 0x0072CCFC);  // 0072CCF6 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0072CCFC mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0072CCFE mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072CD02 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 0072CD05 mov ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.edx);  // 0072CD09 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0072CD0D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0072CD10 push ecx
    c.edx = c.esp + 0x58u;  // 0072CD11 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0072CD15 push edx
    W32(c.esp + 0x40u, c.eax);  // 0072CD16 mov [esp+0x40], eax
    CallAt(c, R32(0x922AF0u), 0x0072CD20);  // 0072CD1A call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0072CD20 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0072CD22 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072CD26 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0072CD29 mov ecx, [0x00921FDC]
    W32(c.esp + 0x48u, c.edx);  // 0072CD2F mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0072CD33 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 0072CD36 mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0xA54u);  // 0072CD3A mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 0072CD40 push eax
    c.edx = c.esp + 0x3Cu;  // 0072CD41 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0072CD45 push edx
    c.eax = c.esp + 0x4Cu;  // 0072CD46 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0072CD4A push eax
    c.ecx = c.esp + 0x40u;  // 0072CD4B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0072CD4F push ecx
    c.edx = c.esp + 0x30u;  // 0072CD50 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0072CD54 push edx
    c.eax = c.esp + 0x44u;  // 0072CD55 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0072CD59 push eax
    CallAt(c, R32(0x9222FCu), 0x0072CD60);  // 0072CD5A call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 0072CD60 add esp, 0x28
    c.esi = c.eax;  // 0072CD63 mov esi, eax
    c.ecx = c.esp + 0x10u;  // 0072CD65 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.esi);  // 0072CD69 mov [esp+0x18], esi
    W8(c.esp + 0x140u, uint8_t(0x1u));  // 0072CD6D mov byte ptr [esp+0x140], 0x01
    CallAt(c, 0x0011D640, 0x0072CD7A);  // 0072CD75 call 0x0011D640
    Push(c, 0xCu);  // 0072CD7A push 0x0C
    CallAt(c, R32(0x922928u), 0x0072CD82);  // 0072CD7C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072CD82 add esp, 0x04
    if (c.eax != 0) {  // 0072CD87 jz 0x0072CD9B
        W32(c.eax, 0x7F5BA0u);  // 0072CD89 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71E9E0u);  // 0072CD8F mov dword ptr [eax+0x04], 0x71E9E0
        W32(c.eax + 0x8u, c.esi);  // 0072CD96 mov [eax+0x08], esi
        goto loc_0072CD9D;  // 0072CD99 jmp 0x0072CD9D
    }
    c.eax = 0u;  // 0072CD9B xor eax, eax
loc_0072CD9D:
    Push(c, 0x0u);  // 0072CD9D push 0x00
    Push(c, c.eax);  // 0072CD9F push eax
    Push(c, c.esi);  // 0072CDA0 push esi
    Push(c, 0x0u);  // 0072CDA1 push 0x00
    Push(c, 0x0u);  // 0072CDA3 push 0x00
    Push(c, 0x0u);  // 0072CDA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072CDAD);  // 0072CDA7 call [0x0092216C]
    c.ecx = c.esp + 0x34u;  // 0072CDAD lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0072CDB1 push ecx
    Push(c, c.esi);  // 0072CDB2 push esi
    CallAt(c, R32(0x92287Cu), 0x0072CDB9);  // 0072CDB3 call [0x0092287C]
    Push(c, c.esi);  // 0072CDB9 push esi
    CallAt(c, R32(0x922880u), 0x0072CDC0);  // 0072CDBA call [0x00922880]
    c.eax = R32(0x921FDCu);  // 0072CDC0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0072CDC5 add esp, 0x24
    if (c.eax != 0) {  // 0072CDCA jz 0x0072CDD1
        c.eax = c.eax + 0x4u;  // 0072CDCC add eax, 0x04
        goto loc_0072CDD3;  // 0072CDCF jmp 0x0072CDD3
    }
    c.eax = 0u;  // 0072CDD1 xor eax, eax
loc_0072CDD3:
    c.edi = R32(c.eax);  // 0072CDD3 mov edi, [eax]
    Push(c, 0xCu);  // 0072CDD5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072CDDD);  // 0072CDD7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072CDDD add esp, 0x04
    if (c.eax != 0) {  // 0072CDE2 jz 0x0072CDF6
        W32(c.eax, 0x7F5BA0u);  // 0072CDE4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DD890u);  // 0072CDEA mov dword ptr [eax+0x04], 0x6DD890
        W32(c.eax + 0x8u, c.edi);  // 0072CDF1 mov [eax+0x08], edi
        goto loc_0072CDF8;  // 0072CDF4 jmp 0x0072CDF8
    }
    c.eax = 0u;  // 0072CDF6 xor eax, eax
loc_0072CDF8:
    Push(c, 0x0u);  // 0072CDF8 push 0x00
    Push(c, c.eax);  // 0072CDFA push eax
    Push(c, c.edi);  // 0072CDFB push edi
    Push(c, 0x0u);  // 0072CDFC push 0x00
    Push(c, 0x0u);  // 0072CDFE push 0x00
    Push(c, 0x0u);  // 0072CE00 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072CE08);  // 0072CE02 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072CE08 add esp, 0x18
    c.eax = 0x485DE552u;  // 0072CE0B mov eax, 0x485DE552
    Push(c, c.eax);  // 0072CE10 push eax
    Push(c, c.ecx);  // 0072CE11 push ecx
    c.eax = c.esp;  // 0072CE12 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072CE14 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0072CE18 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072CE1F);  // 0072CE1A call 0x0011E570
    Push(c, c.esi);  // 0072CE1F push esi
    CallAt(c, R32(0x922570u), 0x0072CE26);  // 0072CE20 call [0x00922570]
    c.edx = R32(0x921FDCu);  // 0072CE26 mov edx, [0x00921FDC]
    W8(c.edx + 0x9C4u, uint8_t(0x0u));  // 0072CE2C mov byte ptr [edx+0x9C4], 0x00
    c.eax = R32(0x921FDCu);  // 0072CE33 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 0072CE38 add esp, 0x0C
    ua = c.eax;
    c.ecx = c.eax + 0x9C4u;  // 0072CE3D lea ecx, [eax+0x9C4]
    W32(c.esp + 0x10u, c.ecx);  // 0072CE43 mov [esp+0x10], ecx
    if (ua != 0) {  // 0072CE47 jz 0x0072CE4E
        c.edi = c.eax + 0x4u;  // 0072CE49 lea edi, [eax+0x04]
        goto loc_0072CE50;  // 0072CE4C jmp 0x0072CE50
    }
    c.edi = 0u;  // 0072CE4E xor edi, edi
loc_0072CE50:
    Push(c, 0x81D4B4u);  // 0072CE50 push 0x81D4B4
    c.ecx = c.esp + 0x18u;  // 0072CE55 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072CE5E);  // 0072CE59 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0072CE5E mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA54u;  // 0072CE64 add edx, 0xA54
    Push(c, c.edx);  // 0072CE6A push edx
    c.ecx = c.esp + 0x14u;  // 0072CE6B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0072CE6F push ecx
    Push(c, c.eax);  // 0072CE70 push eax
    c.edx = c.esp + 0x24u;  // 0072CE71 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0072CE75 push edx
    Push(c, c.ecx);  // 0072CE76 push ecx
    c.ecx = R32(c.edi);  // 0072CE77 mov ecx, [edi]
    c.eax = c.esp;  // 0072CE79 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072CE7B mov [esp+0x20], esp
    Push(c, 0x6F0030u);  // 0072CE7F push 0x6F0030
    Push(c, 0x0u);  // 0072CE84 push 0x00
    Push(c, 0x0u);  // 0072CE86 push 0x00
    Push(c, 0x0u);  // 0072CE88 push 0x00
    Push(c, 0x0u);  // 0072CE8A push 0x00
    W8(c.esp + 0x168u, uint8_t(0x5u));  // 0072CE8C mov byte ptr [esp+0x168], 0x05
    W32(c.eax, c.ecx);  // 0072CE94 mov [eax], ecx
    CallAt(c, 0x0073AE10, 0x0072CE9B);  // 0072CE96 call 0x0073AE10
    c.esp = c.esp + 0x28u;  // 0072CE9B add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 0072CE9E lea ecx, [esp+0x14]
    W8(c.esp + 0x140u, uint8_t(0x1u));  // 0072CEA2 mov byte ptr [esp+0x140], 0x01
    CallAt(c, 0x0011D640, 0x0072CEAF);  // 0072CEAA call 0x0011D640
    Push(c, 0x708u);  // 0072CEAF push 0x708
    Push(c, c.esi);  // 0072CEB4 push esi
    CallAt(c, R32(0x922B94u), 0x0072CEBB);  // 0072CEB5 call [0x00922B94]
    Push(c, 0xCu);  // 0072CEBB push 0x0C
    CallAt(c, R32(0x922928u), 0x0072CEC3);  // 0072CEBD call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0072CEC3 add esp, 0x0C
    if (c.eax != 0) {  // 0072CEC8 jz 0x0072CEDC
        W32(c.eax, 0x7F5BA0u);  // 0072CECA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E92D0u);  // 0072CED0 mov dword ptr [eax+0x04], 0x6E92D0
        W32(c.eax + 0x8u, c.esi);  // 0072CED7 mov [eax+0x08], esi
        goto loc_0072CEDE;  // 0072CEDA jmp 0x0072CEDE
    }
    c.eax = 0u;  // 0072CEDC xor eax, eax
loc_0072CEDE:
    Push(c, 0x0u);  // 0072CEDE push 0x00
    Push(c, c.eax);  // 0072CEE0 push eax
    Push(c, c.esi);  // 0072CEE1 push esi
    Push(c, 0x0u);  // 0072CEE2 push 0x00
    Push(c, 0x0u);  // 0072CEE4 push 0x00
    Push(c, 0x0u);  // 0072CEE6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072CEEE);  // 0072CEE8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072CEEE add esp, 0x18
    c.ecx = c.esp + 0x58u;  // 0072CEF1 lea ecx, [esp+0x58]
    CallAt(c, 0x0011BAC0, 0x0072CEFA);  // 0072CEF5 call 0x0011BAC0
    c.esi = R32(0x921FDCu);  // 0072CEFA mov esi, [0x00921FDC]
    ua = c.esi;
    LoadSS(c, 0, R32(0x81D4B0u));  // 0072CF02 movss xmm0, dword ptr [0x0081D4B0]
    SetLow8(c.ebx, 0x6u);  // 0072CF0A mov bl, 0x06
    W8(c.esp + 0x140u, uint8_t((c.ebx & 0xFF)));  // 0072CF0C mov byte ptr [esp+0x140], bl
    W32(c.esp + 0x108u, 0x40u);  // 0072CF13 mov dword ptr [esp+0x108], 0x40
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0072CF1E movss [esp+0x88], xmm0
    if (ua != 0) {  // 0072CF27 jz 0x0072CF2E
        c.esi = c.esi + 0x4u;  // 0072CF29 add esi, 0x04
        goto loc_0072CF30;  // 0072CF2C jmp 0x0072CF30
    }
    c.esi = 0u;  // 0072CF2E xor esi, esi
loc_0072CF30:
    Push(c, 0x81D49Cu);  // 0072CF30 push 0x81D49C
    c.ecx = c.esp + 0x18u;  // 0072CF35 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072CF3E);  // 0072CF39 call 0x0011EB50
    c.edx = c.esp + 0x58u;  // 0072CF3E lea edx, [esp+0x58]
    Push(c, c.edx);  // 0072CF42 push edx
    Push(c, c.eax);  // 0072CF43 push eax
    Push(c, c.ecx);  // 0072CF44 push ecx
    c.ecx = R32(c.esi);  // 0072CF45 mov ecx, [esi]
    c.eax = c.esp;  // 0072CF47 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072CF49 mov [esp+0x18], esp
    Push(c, 0x1596A0u);  // 0072CF4D push 0x1596A0
    Push(c, 0x0u);  // 0072CF52 push 0x00
    Push(c, 0x0u);  // 0072CF54 push 0x00
    Push(c, 0x0u);  // 0072CF56 push 0x00
    Push(c, 0x0u);  // 0072CF58 push 0x00
    W8(c.esp + 0x160u, uint8_t(0x7u));  // 0072CF5A mov byte ptr [esp+0x160], 0x07
    W32(c.eax, c.ecx);  // 0072CF62 mov [eax], ecx
    CallAt(c, 0x0052CAD0, 0x0072CF69);  // 0072CF64 call 0x0052CAD0
    c.esp = c.esp + 0x20u;  // 0072CF69 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0072CF6C lea ecx, [esp+0x14]
    W8(c.esp + 0x140u, uint8_t((c.ebx & 0xFF)));  // 0072CF70 mov byte ptr [esp+0x140], bl
    CallAt(c, 0x0011D640, 0x0072CF7C);  // 0072CF77 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072CF7C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072CF83 jz 0x0072CF8A
        c.eax = c.eax + 0x4u;  // 0072CF85 add eax, 0x04
        goto loc_0072CF8C;  // 0072CF88 jmp 0x0072CF8C
    }
    c.eax = 0u;  // 0072CF8A xor eax, eax
loc_0072CF8C:
    c.eax = R32(c.eax);  // 0072CF8C mov eax, [eax]
    Push(c, 0x508FEF47u);  // 0072CF8E push 0x508FEF47
    Push(c, c.eax);  // 0072CF93 push eax
    CallAt(c, R32(0x9221A4u), 0x0072CF9A);  // 0072CF94 call [0x009221A4]
    Push(c, 0x81D03Cu);  // 0072CF9A push 0x81D03C
    CallAt(c, R32(0x9222DCu), 0x0072CFA5);  // 0072CF9F call [0x009222DC]
    c.edi = R32(0x921FDCu);  // 0072CFA5 mov edi, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 0072CFAB add esp, 0x0C
    c.edi = c.edi + 0x9B4u;  // 0072CFAE add edi, 0x9B4
    if (int32_t(c.eax) <= 0) goto loc_0072CFE0;  // 0072CFB6 jle 0x0072CFE0
    c.esi = 0x5u;  // 0072CFB8 mov esi, 0x05
    c.ecx = c.ecx;  // 0072CFBD lea ecx, [ecx]
loc_0072CFC0:
    if (uint32_t(R8(c.edi)) != 0x0u) goto loc_0072D003;  // 0072CFC3 jnz 0x0072D003
    Push(c, 0x3F800000u);  // 0072CFC5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072CFCF);  // 0072CFCA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072CFCF add esp, 0x04
    c.esi = c.esi - 1u;  // 0072CFD2 dec esi
    c.eax = 0u;  // 0072CFD3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072CFD7 setnle al
    if (c.eax != 0) goto loc_0072CFC0;  // 0072CFDC jnz 0x0072CFC0
    goto loc_0072D003;  // 0072CFDE jmp 0x0072D003
loc_0072CFE0:
    c.esi = 0x14u;  // 0072CFE0 mov esi, 0x14
loc_0072CFE5:
    if (uint32_t(R8(c.edi)) != 0x0u) goto loc_0072D003;  // 0072CFE8 jnz 0x0072D003
    Push(c, 0x3F800000u);  // 0072CFEA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072CFF4);  // 0072CFEF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072CFF4 add esp, 0x04
    c.esi = c.esi - 1u;  // 0072CFF7 dec esi
    c.eax = 0u;  // 0072CFF8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072CFFC setnle al
    if (c.eax != 0) goto loc_0072CFE5;  // 0072D001 jnz 0x0072CFE5
loc_0072D003:
    c.eax = R32(0x921FDCu);  // 0072D003 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072D00A jz 0x0072D011
        c.eax = c.eax + 0x4u;  // 0072D00C add eax, 0x04
        goto loc_0072D013;  // 0072D00F jmp 0x0072D013
    }
    c.eax = 0u;  // 0072D011 xor eax, eax
loc_0072D013:
    c.esi = R32(c.eax);  // 0072D013 mov esi, [eax]
    Push(c, 0xCu);  // 0072D015 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072D01D);  // 0072D017 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072D01D add esp, 0x04
    if (c.eax != 0) {  // 0072D022 jz 0x0072D036
        W32(c.eax, 0x7F5BA0u);  // 0072D024 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F4550u);  // 0072D02A mov dword ptr [eax+0x04], 0x6F4550
        W32(c.eax + 0x8u, c.esi);  // 0072D031 mov [eax+0x08], esi
        goto loc_0072D038;  // 0072D034 jmp 0x0072D038
    }
    c.eax = 0u;  // 0072D036 xor eax, eax
loc_0072D038:
    Push(c, 0x0u);  // 0072D038 push 0x00
    Push(c, c.eax);  // 0072D03A push eax
    Push(c, c.esi);  // 0072D03B push esi
    Push(c, 0x0u);  // 0072D03C push 0x00
    Push(c, 0x0u);  // 0072D03E push 0x00
    Push(c, 0x0u);  // 0072D040 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072D048);  // 0072D042 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072D048 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072D04D add esp, 0x18
    if (c.eax != 0) {  // 0072D052 jz 0x0072D059
        c.eax = c.eax + 0x4u;  // 0072D054 add eax, 0x04
        goto loc_0072D05B;  // 0072D057 jmp 0x0072D05B
    }
    c.eax = 0u;  // 0072D059 xor eax, eax
loc_0072D05B:
    c.esi = R32(c.eax);  // 0072D05B mov esi, [eax]
    Push(c, 0xCu);  // 0072D05D push 0x0C
    CallAt(c, R32(0x922928u), 0x0072D065);  // 0072D05F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072D065 add esp, 0x04
    if (c.eax != 0) {  // 0072D06A jz 0x0072D07E
        W32(c.eax, 0x7F5BA0u);  // 0072D06C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F43C0u);  // 0072D072 mov dword ptr [eax+0x04], 0x6F43C0
        W32(c.eax + 0x8u, c.esi);  // 0072D079 mov [eax+0x08], esi
        goto loc_0072D080;  // 0072D07C jmp 0x0072D080
    }
    c.eax = 0u;  // 0072D07E xor eax, eax
loc_0072D080:
    Push(c, 0x0u);  // 0072D080 push 0x00
    Push(c, c.eax);  // 0072D082 push eax
    Push(c, c.esi);  // 0072D083 push esi
    Push(c, 0x0u);  // 0072D084 push 0x00
    Push(c, 0x0u);  // 0072D086 push 0x00
    Push(c, 0x0u);  // 0072D088 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072D090);  // 0072D08A call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 0072D090 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0072D096 add esp, 0x14
    c.ecx = c.esp;  // 0072D099 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0072D09B mov [esp+0x10], esp
    Push(c, 0x81D49Cu);  // 0072D09F push 0x81D49C
    W8(c.edx + 0x9C4u, uint8_t(0x1u));  // 0072D0A4 mov byte ptr [edx+0x9C4], 0x01
    CallAt(c, 0x0011EB50, 0x0072D0B0);  // 0072D0AB call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0072D0B5);  // 0072D0B0 call 0x0013BFC0
    c.esi = R32(0x921FDCu);  // 0072D0B5 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072D0BB add esp, 0x04
    if (c.esi != 0) {  // 0072D0C0 jz 0x0072D0C7
        c.esi = c.esi + 0x4u;  // 0072D0C2 add esi, 0x04
        goto loc_0072D0C9;  // 0072D0C5 jmp 0x0072D0C9
    }
    c.esi = 0u;  // 0072D0C7 xor esi, esi
loc_0072D0C9:
    Push(c, c.ecx);  // 0072D0C9 push ecx
    c.eax = c.esp;  // 0072D0CA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0072D0CC mov [esp+0x10], esp
    Push(c, c.ecx);  // 0072D0D0 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0072D0D1 mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 0072D0D4 mov [esp+0x14], esp
    c.eax = c.esp;  // 0072D0D8 mov eax, esp
    Push(c, c.ecx);  // 0072D0DA push ecx
    c.ecx = c.esp;  // 0072D0DB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0072D0DD mov [esp+0x18], esp
    Push(c, 0x81D49Cu);  // 0072D0E1 push 0x81D49C
    W32(c.eax, 0x3u);  // 0072D0E6 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0072D0F1);  // 0072D0EC call 0x0011EB50
    Push(c, c.ecx);  // 0072D0F1 push ecx
    c.ecx = c.esp;  // 0072D0F2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0072D0F4 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0072D0F8 push 0x922E90
    W8(c.esp + 0x154u, uint8_t(0x8u));  // 0072D0FD mov byte ptr [esp+0x154], 0x08
    CallAt(c, 0x0011D5E0, 0x0072D10A);  // 0072D105 call 0x0011D5E0
    Push(c, c.ecx);  // 0072D10A push ecx
    c.ecx = R32(c.esi);  // 0072D10B mov ecx, [esi]
    c.eax = c.esp;  // 0072D10D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072D10F mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0072D113 mov [eax], ecx
    W8(c.esp + 0x154u, uint8_t((c.ebx & 0xFF)));  // 0072D115 mov byte ptr [esp+0x154], bl
    CallAt(c, 0x006FA860, 0x0072D121);  // 0072D11C call 0x006FA860
    c.eax = R32(0x921FDCu);  // 0072D121 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0072D126 add esp, 0x14
    if (c.eax != 0) {  // 0072D12B jz 0x0072D132
        c.esi = c.eax + 0x4u;  // 0072D12D lea esi, [eax+0x04]
        goto loc_0072D134;  // 0072D130 jmp 0x0072D134
    }
    c.esi = 0u;  // 0072D132 xor esi, esi
loc_0072D134:
    Push(c, c.ecx);  // 0072D134 push ecx
    c.eax = c.esp;  // 0072D135 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0072D137 mov [esp+0x10], esp
    Push(c, c.ecx);  // 0072D13B push ecx
    W8(c.eax, uint8_t(0x1u));  // 0072D13C mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 0072D13F mov [esp+0x14], esp
    c.eax = c.esp;  // 0072D143 mov eax, esp
    Push(c, c.ecx);  // 0072D145 push ecx
    c.ecx = c.esp;  // 0072D146 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0072D148 mov [esp+0x18], esp
    Push(c, 0x81D4B4u);  // 0072D14C push 0x81D4B4
    W32(c.eax, 0x1u);  // 0072D151 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0072D15C);  // 0072D157 call 0x0011EB50
    Push(c, c.ecx);  // 0072D15C push ecx
    c.ecx = c.esp;  // 0072D15D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0072D15F mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0072D163 push 0x922E90
    W8(c.esp + 0x154u, uint8_t(0x9u));  // 0072D168 mov byte ptr [esp+0x154], 0x09
    CallAt(c, 0x0011D5E0, 0x0072D175);  // 0072D170 call 0x0011D5E0
    c.edx = R32(c.esi);  // 0072D175 mov edx, [esi]
    Push(c, c.ecx);  // 0072D177 push ecx
    c.eax = c.esp;  // 0072D178 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072D17A mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0072D17E mov [eax], edx
    W8(c.esp + 0x154u, uint8_t((c.ebx & 0xFF)));  // 0072D180 mov byte ptr [esp+0x154], bl
    CallAt(c, 0x006FA860, 0x0072D18C);  // 0072D187 call 0x006FA860
    c.eax = R32(0x921FDCu);  // 0072D18C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0072D191 add esp, 0x14
    if (c.eax != 0) {  // 0072D196 jz 0x0072D19D
        c.eax = c.eax + 0x4u;  // 0072D198 add eax, 0x04
        goto loc_0072D19F;  // 0072D19B jmp 0x0072D19F
    }
    c.eax = 0u;  // 0072D19D xor eax, eax
loc_0072D19F:
    c.eax = R32(c.eax);  // 0072D19F mov eax, [eax]
    Push(c, 0xB03A5006u);  // 0072D1A1 push 0xB03A5006
    Push(c, c.eax);  // 0072D1A6 push eax
    CallAt(c, R32(0x9221A4u), 0x0072D1AD);  // 0072D1A7 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072D1AD mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072D1B2 add esp, 0x08
    if (c.eax != 0) {  // 0072D1B7 jz 0x0072D1BE
        c.eax = c.eax + 0x4u;  // 0072D1B9 add eax, 0x04
        goto loc_0072D1C0;  // 0072D1BC jmp 0x0072D1C0
    }
    c.eax = 0u;  // 0072D1BE xor eax, eax
loc_0072D1C0:
    c.eax = R32(c.eax);  // 0072D1C0 mov eax, [eax]
    Push(c, 0x9991D500u);  // 0072D1C2 push 0x9991D500
    Push(c, c.eax);  // 0072D1C7 push eax
    CallAt(c, R32(0x9221A4u), 0x0072D1CE);  // 0072D1C8 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072D1CE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072D1D3 add esp, 0x08
    if (c.eax != 0) {  // 0072D1D8 jz 0x0072D1DF
        c.eax = c.eax + 0x4u;  // 0072D1DA add eax, 0x04
        goto loc_0072D1E1;  // 0072D1DD jmp 0x0072D1E1
    }
    c.eax = 0u;  // 0072D1DF xor eax, eax
loc_0072D1E1:
    c.esi = R32(c.eax);  // 0072D1E1 mov esi, [eax]
    Push(c, 0xCu);  // 0072D1E3 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072D1EB);  // 0072D1E5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072D1EB add esp, 0x04
    if (c.eax != 0) {  // 0072D1F0 jz 0x0072D204
        W32(c.eax, 0x7F5BA0u);  // 0072D1F2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72C290u);  // 0072D1F8 mov dword ptr [eax+0x04], 0x72C290
        W32(c.eax + 0x8u, c.esi);  // 0072D1FF mov [eax+0x08], esi
        goto loc_0072D206;  // 0072D202 jmp 0x0072D206
    }
    c.eax = 0u;  // 0072D204 xor eax, eax
loc_0072D206:
    Push(c, 0x0u);  // 0072D206 push 0x00
    Push(c, c.eax);  // 0072D208 push eax
    Push(c, c.esi);  // 0072D209 push esi
    Push(c, 0x0u);  // 0072D20A push 0x00
    Push(c, 0x0u);  // 0072D20C push 0x00
    Push(c, 0x0u);  // 0072D20E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072D216);  // 0072D210 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072D216 add esp, 0x18
    c.ecx = c.esp + 0x58u;  // 0072D219 lea ecx, [esp+0x58]
    W8(c.esp + 0x140u, uint8_t(0x1u));  // 0072D21D mov byte ptr [esp+0x140], 0x01
    CallAt(c, 0x0052B970, 0x0072D22A);  // 0072D225 call 0x0052B970
    c.ecx = c.esp + 0x24u;  // 0072D22A lea ecx, [esp+0x24]
    W8(c.esp + 0x140u, uint8_t(0x0u));  // 0072D22E mov byte ptr [esp+0x140], 0x00
    CallAt(c, 0x0011D640, 0x0072D23B);  // 0072D236 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0072D23B lea ecx, [esp+0x20]
    W32(c.esp + 0x140u, 0xFFFFFFFFu);  // 0072D23F mov dword ptr [esp+0x140], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072D24F);  // 0072D24A call 0x0011D640
    c.ecx = R32(c.esp + 0x138u);  // 0072D24F mov ecx, [esp+0x138]
    c.edi = Pop(c);  // 0072D256 pop edi
    c.esi = Pop(c);  // 0072D257 pop esi
    W32(c.fs_base, c.ecx);  // 0072D258 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072D25F pop ebx
    c.esp = c.esp + 0x138u;  // 0072D260 add esp, 0x138
    return Ret(c);  // 0072D266 ret
}

// BroLvl_mons1_SkipToEvent5MortarRun_WaitOnObject_72F630 (0072F630): the texts v_opeltruck_cover_mons, opel, event5_mortarRun_skipto, targetname, ss_368, ss_374, event5_battle2_truck1, event5_battle2_truck2, vehicle_explode, v_opeltruck_cover_mons_d1; calls ScriptString_FromText, ScriptString_Release, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, Scr_WaitOnObject, BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons, PtrArray_RemoveValue; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922B20, 0x922BA0, 0x9227FC, 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x9221DC, 0x922548; an SEH frame
void BroLvl_mons1_SkipToEvent5MortarRun_WaitOnObject_72F630(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0072F630 push 0xFFFFFFFF
    Push(c, 0x36481Cu);  // 0072F632 push 0x36481C
    c.eax = R32(c.fs_base);  // 0072F637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072F63D push eax
    W32(c.fs_base, c.esp);  // 0072F63E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0072F645 sub esp, 0x40
    Push(c, c.ebx);  // 0072F648 push ebx
    Push(c, c.esi);  // 0072F649 push esi
    Push(c, c.edi);  // 0072F64A push edi
    Push(c, 0x81A5ACu);  // 0072F64B push 0x81A5AC
    c.ecx = c.esp + 0x14u;  // 0072F650 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072F659);  // 0072F654 call 0x0011EB50
    Push(c, 0x80E9E0u);  // 0072F659 push 0x80E9E0
    c.ecx = c.esp + 0x10u;  // 0072F65E lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0x0u);  // 0072F662 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011EB50, 0x0072F66F);  // 0072F66A call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0072F66F mov eax, [0x00921FDC]
    ua = c.eax;
    SetLow8(c.ebx, 0x1u);  // 0072F676 mov bl, 0x01
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072F678 mov byte ptr [esp+0x54], bl
    if (ua != 0) {  // 0072F67C jz 0x0072F683
        c.eax = c.eax + 0x4u;  // 0072F67E add eax, 0x04
        goto loc_0072F685;  // 0072F681 jmp 0x0072F685
    }
    c.eax = 0u;  // 0072F683 xor eax, eax
loc_0072F685:
    c.esi = R32(c.eax);  // 0072F685 mov esi, [eax]
    Push(c, 0x10u);  // 0072F687 push 0x10
    CallAt(c, R32(0x922928u), 0x0072F68F);  // 0072F689 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F68F add esp, 0x04
    if (c.eax != 0) {  // 0072F694 jz 0x0072F6AF
        W32(c.eax, 0x7F4A1Cu);  // 0072F696 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6FA2B0u);  // 0072F69C mov dword ptr [eax+0x04], 0x6FA2B0
        W32(c.eax + 0x8u, c.esi);  // 0072F6A3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 0072F6A6 mov dword ptr [eax+0x0C], 0x02
        goto loc_0072F6B1;  // 0072F6AD jmp 0x0072F6B1
    }
    c.eax = 0u;  // 0072F6AF xor eax, eax
loc_0072F6B1:
    Push(c, 0x0u);  // 0072F6B1 push 0x00
    Push(c, c.eax);  // 0072F6B3 push eax
    Push(c, c.esi);  // 0072F6B4 push esi
    Push(c, 0x0u);  // 0072F6B5 push 0x00
    Push(c, 0x0u);  // 0072F6B7 push 0x00
    Push(c, 0x0u);  // 0072F6B9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072F6C1);  // 0072F6BB call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F6C1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F6C6 add esp, 0x18
    if (c.eax != 0) {  // 0072F6CB jz 0x0072F6D2
        c.eax = c.eax + 0x4u;  // 0072F6CD add eax, 0x04
        goto loc_0072F6D4;  // 0072F6D0 jmp 0x0072F6D4
    }
    c.eax = 0u;  // 0072F6D2 xor eax, eax
loc_0072F6D4:
    c.esi = R32(c.eax);  // 0072F6D4 mov esi, [eax]
    Push(c, 0xCu);  // 0072F6D6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F6DE);  // 0072F6D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F6DE add esp, 0x04
    if (c.eax != 0) {  // 0072F6E3 jz 0x0072F6F7
        W32(c.eax, 0x7F5BA0u);  // 0072F6E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E1790u);  // 0072F6EB mov dword ptr [eax+0x04], 0x6E1790
        W32(c.eax + 0x8u, c.esi);  // 0072F6F2 mov [eax+0x08], esi
        goto loc_0072F6F9;  // 0072F6F5 jmp 0x0072F6F9
    }
    c.eax = 0u;  // 0072F6F7 xor eax, eax
loc_0072F6F9:
    Push(c, 0x0u);  // 0072F6F9 push 0x00
    Push(c, c.eax);  // 0072F6FB push eax
    Push(c, c.esi);  // 0072F6FC push esi
    Push(c, 0x0u);  // 0072F6FD push 0x00
    Push(c, 0x0u);  // 0072F6FF push 0x00
    Push(c, 0x0u);  // 0072F701 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072F709);  // 0072F703 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072F709 add esp, 0x18
    Push(c, 0x81D648u);  // 0072F70C push 0x81D648
    c.ecx = c.esp + 0x18u;  // 0072F711 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072F71A);  // 0072F715 call 0x0011EB50
    Push(c, 0x0u);  // 0072F71A push 0x00
    Push(c, 0x0u);  // 0072F71C push 0x00
    Push(c, 0x0u);  // 0072F71E push 0x00
    c.eax = c.esp + 0x20u;  // 0072F720 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0072F724 push 0xD786B4C
    Push(c, c.eax);  // 0072F729 push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 0072F72A mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x0072F735);  // 0072F72F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072F735 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0072F738 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0072F73C mov esi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072F73E mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072F747);  // 0072F742 call 0x0011D640
    LoadSS(c, 0, R32(0x83F01Cu));  // 0072F747 movss xmm0, dword ptr [0x0083F01C]
    Push(c, c.ecx);  // 0072F74F push ecx
    c.eax = c.esp;  // 0072F750 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072F752 mov [esp+0x1C], esp
    c.ecx = c.esp + 0x2Cu;  // 0072F756 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0072F75A movss [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 0072F760 xorps xmm0, xmm0
    Push(c, c.esi);  // 0072F763 push esi
    Push(c, c.ecx);  // 0072F764 push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0072F765 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0072F76B movss [esp+0x30], xmm0
    W8(c.eax, uint8_t(0x0u));  // 0072F771 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922B20u), 0x0072F77A);  // 0072F774 call [0x00922B20]
    Push(c, c.ecx);  // 0072F77A push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0072F77B mov ecx, [esp+0x2C]
    c.edx = c.esp;  // 0072F77F mov edx, esp
    W32(c.edx, c.ecx);  // 0072F781 mov [edx], ecx
    c.ecx = R32(c.esp + 0x30u);  // 0072F783 mov ecx, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 0072F787 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0072F78A mov ecx, [esp+0x34]
    W32(c.edx + 0x8u, c.ecx);  // 0072F78E mov [edx+0x08], ecx
    c.ecx = R32(c.eax);  // 0072F791 mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 0072F793 sub esp, 0x0C
    c.edx = c.esp;  // 0072F796 mov edx, esp
    W32(c.edx, c.ecx);  // 0072F798 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0072F79A mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0072F79D mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0072F7A0 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0072F7A3 mov [edx+0x08], eax
    CallAt(c, 0x006EF020, 0x0072F7AB);  // 0072F7A6 call 0x006EF020
    c.ecx = c.esp + 0x44u;  // 0072F7AB lea ecx, [esp+0x44]
    Push(c, c.esi);  // 0072F7AF push esi
    Push(c, c.ecx);  // 0072F7B0 push ecx
    CallAt(c, R32(0x922BA0u), 0x0072F7B7);  // 0072F7B1 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0072F7B7 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0072F7B9 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0072F7BD mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0072F7C0 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 0072F7C4 mov edx, [eax+0x08]
    c.ecx = R32(0x921FFCu);  // 0072F7C7 mov ecx, [0x00921FFC]
    c.eax = c.esp + 0x40u;  // 0072F7CD lea eax, [esp+0x40]
    Push(c, c.eax);  // 0072F7D1 push eax
    Push(c, c.ecx);  // 0072F7D2 push ecx
    W32(c.esp + 0x50u, c.edx);  // 0072F7D3 mov [esp+0x50], edx
    CallAt(c, R32(0x9227FCu), 0x0072F7DD);  // 0072F7D7 call [0x009227FC]
    c.eax = R32(0x921FDCu);  // 0072F7DD mov eax, [0x00921FDC]
    c.esp = c.esp + 0x2Cu;  // 0072F7E2 add esp, 0x2C
    if (c.eax != 0) {  // 0072F7E7 jz 0x0072F7EE
        c.eax = c.eax + 0x4u;  // 0072F7E9 add eax, 0x04
        goto loc_0072F7F0;  // 0072F7EC jmp 0x0072F7F0
    }
    c.eax = 0u;  // 0072F7EE xor eax, eax
loc_0072F7F0:
    c.esi = R32(c.eax);  // 0072F7F0 mov esi, [eax]
    Push(c, 0xCu);  // 0072F7F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F7FA);  // 0072F7F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F7FA add esp, 0x04
    if (c.eax != 0) {  // 0072F7FF jz 0x0072F813
        W32(c.eax, 0x7F5BA0u);  // 0072F801 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEE10u);  // 0072F807 mov dword ptr [eax+0x04], 0x6EEE10
        W32(c.eax + 0x8u, c.esi);  // 0072F80E mov [eax+0x08], esi
        goto loc_0072F815;  // 0072F811 jmp 0x0072F815
    }
    c.eax = 0u;  // 0072F813 xor eax, eax
loc_0072F815:
    Push(c, 0x0u);  // 0072F815 push 0x00
    Push(c, c.eax);  // 0072F817 push eax
    Push(c, c.esi);  // 0072F818 push esi
    Push(c, 0x0u);  // 0072F819 push 0x00
    Push(c, 0x0u);  // 0072F81B push 0x00
    Push(c, 0x0u);  // 0072F81D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072F825);  // 0072F81F call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F825 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F82A add esp, 0x18
    if (c.eax != 0) {  // 0072F82F jz 0x0072F836
        c.eax = c.eax + 0x4u;  // 0072F831 add eax, 0x04
        goto loc_0072F838;  // 0072F834 jmp 0x0072F838
    }
    c.eax = 0u;  // 0072F836 xor eax, eax
loc_0072F838:
    c.esi = R32(c.eax);  // 0072F838 mov esi, [eax]
    Push(c, 0xCu);  // 0072F83A push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F842);  // 0072F83C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F842 add esp, 0x04
    if (c.eax != 0) {  // 0072F847 jz 0x0072F85B
        W32(c.eax, 0x7F5BA0u);  // 0072F849 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FBA90u);  // 0072F84F mov dword ptr [eax+0x04], 0x6FBA90
        W32(c.eax + 0x8u, c.esi);  // 0072F856 mov [eax+0x08], esi
        goto loc_0072F85D;  // 0072F859 jmp 0x0072F85D
    }
    c.eax = 0u;  // 0072F85B xor eax, eax
loc_0072F85D:
    Push(c, 0x0u);  // 0072F85D push 0x00
    Push(c, c.eax);  // 0072F85F push eax
    Push(c, c.esi);  // 0072F860 push esi
    Push(c, 0x0u);  // 0072F861 push 0x00
    Push(c, 0x0u);  // 0072F863 push 0x00
    Push(c, 0x0u);  // 0072F865 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072F86D);  // 0072F867 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 0072F86D mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA54u);  // 0072F873 mov eax, [edx+0xA54]
    Push(c, c.eax);  // 0072F879 push eax
    CallAt(c, 0x0011E780, 0x0072F87F);  // 0072F87A call 0x0011E780
    c.ecx = R32(0x921FDCu);  // 0072F87F mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA4Cu);  // 0072F885 mov edx, [ecx+0xA4C]
    Push(c, c.edx);  // 0072F88B push edx
    CallAt(c, 0x0011E780, 0x0072F891);  // 0072F88C call 0x0011E780
    c.esp = c.esp + 0x20u;  // 0072F891 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0072F894 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0072F899 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072F8A2);  // 0072F89D call 0x0011EB50
    Push(c, 0x81D640u);  // 0072F8A2 push 0x81D640
    c.ecx = c.esp + 0x18u;  // 0072F8A7 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0072F8AB mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x0072F8B5);  // 0072F8B0 call 0x0011EB50
    Push(c, 0x0u);  // 0072F8B5 push 0x00
    Push(c, 0x0u);  // 0072F8B7 push 0x00
    c.eax = c.esp + 0x20u;  // 0072F8B9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0072F8BD push eax
    c.ecx = c.esp + 0x20u;  // 0072F8BE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0072F8C2 push ecx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0072F8C3 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221D0u), 0x0072F8CE);  // 0072F8C8 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0072F8CE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072F8D1 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0072F8D5 mov esi, eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0072F8D7 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x0072F8E1);  // 0072F8DC call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0072F8E1 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072F8E5 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072F8EE);  // 0072F8E9 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0072F8EE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0072F8F3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072F8FC);  // 0072F8F7 call 0x0011EB50
    Push(c, 0x81D638u);  // 0072F8FC push 0x81D638
    c.ecx = c.esp + 0x1Cu;  // 0072F901 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 0072F905 mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011EB50, 0x0072F90F);  // 0072F90A call 0x0011EB50
    Push(c, 0x0u);  // 0072F90F push 0x00
    Push(c, 0x0u);  // 0072F911 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0072F913 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072F917 push edx
    c.eax = c.esp + 0x24u;  // 0072F918 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0072F91C push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0072F91D mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221D0u), 0x0072F928);  // 0072F922 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0072F928 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0072F92B lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0072F92F mov edi, eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0072F931 mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D640, 0x0072F93B);  // 0072F936 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0072F93B lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072F93F mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072F948);  // 0072F943 call 0x0011D640
    Push(c, 0x81A570u);  // 0072F948 push 0x81A570
    c.ecx = c.esp + 0x1Cu;  // 0072F94D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072F956);  // 0072F951 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 0072F956 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 0072F95A push esi
    Push(c, c.ecx);  // 0072F95B push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0072F95C mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x922AF8u), 0x0072F967);  // 0072F961 call [0x00922AF8]
    c.edx = R32(c.eax);  // 0072F967 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0072F969 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0072F96D mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0072F970 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0072F974 mov edx, [eax+0x08]
    W32(c.esp + 0x2Cu, c.edx);  // 0072F977 mov [esp+0x2C], edx
    c.eax = c.esp + 0x48u;  // 0072F97B lea eax, [esp+0x48]
    Push(c, c.esi);  // 0072F97F push esi
    Push(c, c.eax);  // 0072F980 push eax
    CallAt(c, R32(0x922AF0u), 0x0072F987);  // 0072F981 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0072F987 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0072F989 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072F98D mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0072F990 mov ecx, [0x00921FDC]
    W32(c.esp + 0x3Cu, c.edx);  // 0072F996 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0072F99A mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 0072F99D mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0xA54u);  // 0072F9A1 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 0072F9A7 push eax
    c.edx = c.esp + 0x30u;  // 0072F9A8 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0072F9AC push edx
    c.eax = c.esp + 0x40u;  // 0072F9AD lea eax, [esp+0x40]
    Push(c, c.eax);  // 0072F9B1 push eax
    c.ecx = c.esp + 0x28u;  // 0072F9B2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0072F9B6 push ecx
    c.edx = c.esp + 0x38u;  // 0072F9B7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0072F9BB push edx
    c.eax = c.esp + 0x34u;  // 0072F9BC lea eax, [esp+0x34]
    Push(c, c.eax);  // 0072F9C0 push eax
    CallAt(c, R32(0x9222FCu), 0x0072F9C7);  // 0072F9C1 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 0072F9C7 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 0072F9CA lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0072F9CE mov esi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072F9D0 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072F9D9);  // 0072F9D4 call 0x0011D640
    Push(c, 0x81A5C4u);  // 0072F9D9 push 0x81A5C4
    c.ecx = c.esp + 0x1Cu;  // 0072F9DE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072F9E7);  // 0072F9E2 call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 0072F9E7 lea ecx, [esp+0x40]
    Push(c, c.edi);  // 0072F9EB push edi
    Push(c, c.ecx);  // 0072F9EC push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 0072F9ED mov byte ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x922AF8u), 0x0072F9F8);  // 0072F9F2 call [0x00922AF8]
    c.edx = R32(c.eax);  // 0072F9F8 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0072F9FA mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0072F9FE mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0072FA01 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0072FA05 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 0072FA08 lea eax, [esp+0x3C]
    Push(c, c.edi);  // 0072FA0C push edi
    Push(c, c.eax);  // 0072FA0D push eax
    W32(c.esp + 0x40u, c.edx);  // 0072FA0E mov [esp+0x40], edx
    CallAt(c, R32(0x922AF0u), 0x0072FA18);  // 0072FA12 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0072FA18 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0072FA1A mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072FA1E mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0072FA21 mov ecx, [0x00921FDC]
    W32(c.esp + 0x30u, c.edx);  // 0072FA27 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0072FA2B mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 0072FA2E mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xA54u);  // 0072FA32 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 0072FA38 push eax
    c.edx = c.esp + 0x3Cu;  // 0072FA39 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0072FA3D push edx
    c.eax = c.esp + 0x34u;  // 0072FA3E lea eax, [esp+0x34]
    Push(c, c.eax);  // 0072FA42 push eax
    c.ecx = c.esp + 0x28u;  // 0072FA43 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0072FA47 push ecx
    c.edx = c.esp + 0x38u;  // 0072FA48 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0072FA4C push edx
    c.eax = c.esp + 0x34u;  // 0072FA4D lea eax, [esp+0x34]
    Push(c, c.eax);  // 0072FA51 push eax
    CallAt(c, R32(0x9222FCu), 0x0072FA58);  // 0072FA52 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 0072FA58 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 0072FA5B lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0072FA5F mov edi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072FA61 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072FA6A);  // 0072FA65 call 0x0011D640
    Push(c, 0x7F4E40u);  // 0072FA6A push 0x7F4E40
    c.ecx = c.esp + 0x1Cu;  // 0072FA6F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072FA78);  // 0072FA73 call 0x0011EB50
    Push(c, 0x0u);  // 0072FA78 push 0x00
    Push(c, 0x0u);  // 0072FA7A push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 0072FA7C mov byte ptr [esp+0x5C], 0x09
    Push(c, 0x0u);  // 0072FA81 push 0x00
    c.ecx = c.esp + 0x24u;  // 0072FA83 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0072FA87 push ecx
    Push(c, c.esi);  // 0072FA88 push esi
    CallAt(c, R32(0x9221DCu), 0x0072FA8F);  // 0072FA89 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0072FA8F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072FA92 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072FA96 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072FA9F);  // 0072FA9A call 0x0011D640
    Push(c, 0x80E9C4u);  // 0072FA9F push 0x80E9C4
    c.ecx = c.esp + 0x1Cu;  // 0072FAA4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072FAAD);  // 0072FAA8 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0072FAAD mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA54u);  // 0072FAB3 mov eax, [edx+0xA54]
    Push(c, c.eax);  // 0072FAB9 push eax
    c.eax = c.esp + 0x1Cu;  // 0072FABA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0072FABE push eax
    Push(c, c.esi);  // 0072FABF push esi
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 0072FAC0 mov byte ptr [esp+0x60], 0x0A
    CallAt(c, R32(0x922548u), 0x0072FACB);  // 0072FAC5 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0072FACB add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0072FACE lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072FAD2 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072FADB);  // 0072FAD6 call 0x0011D640
    Push(c, 0x7F4E40u);  // 0072FADB push 0x7F4E40
    c.ecx = c.esp + 0x1Cu;  // 0072FAE0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072FAE9);  // 0072FAE4 call 0x0011EB50
    Push(c, 0x0u);  // 0072FAE9 push 0x00
    Push(c, 0x0u);  // 0072FAEB push 0x00
    Push(c, 0x0u);  // 0072FAED push 0x00
    c.ecx = c.esp + 0x24u;  // 0072FAEF lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0072FAF3 push ecx
    Push(c, c.edi);  // 0072FAF4 push edi
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 0072FAF5 mov byte ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221DCu), 0x0072FB00);  // 0072FAFA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0072FB00 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072FB03 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072FB07 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072FB10);  // 0072FB0B call 0x0011D640
    Push(c, 0x80E9C4u);  // 0072FB10 push 0x80E9C4
    c.ecx = c.esp + 0x1Cu;  // 0072FB15 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072FB1E);  // 0072FB19 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0072FB1E mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA54u);  // 0072FB24 mov eax, [edx+0xA54]
    Push(c, c.eax);  // 0072FB2A push eax
    c.eax = c.esp + 0x1Cu;  // 0072FB2B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0072FB2F push eax
    Push(c, c.edi);  // 0072FB30 push edi
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 0072FB31 mov byte ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x922548u), 0x0072FB3C);  // 0072FB36 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0072FB3C add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0072FB3F lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0072FB43 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0072FB4C);  // 0072FB47 call 0x0011D640
    c.esi = R32(0x921FFCu);  // 0072FB4C mov esi, [0x00921FFC]
    Push(c, 0xCu);  // 0072FB52 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072FB5A);  // 0072FB54 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072FB5A add esp, 0x04
    if (c.eax != 0) {  // 0072FB5F jz 0x0072FB73
        W32(c.eax, 0x7F5BA0u);  // 0072FB61 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DBA90u);  // 0072FB67 mov dword ptr [eax+0x04], 0x6DBA90
        W32(c.eax + 0x8u, c.esi);  // 0072FB6E mov [eax+0x08], esi
        goto loc_0072FB75;  // 0072FB71 jmp 0x0072FB75
    }
    c.eax = 0u;  // 0072FB73 xor eax, eax
loc_0072FB75:
    Push(c, 0x0u);  // 0072FB75 push 0x00
    Push(c, c.eax);  // 0072FB77 push eax
    Push(c, c.esi);  // 0072FB78 push esi
    Push(c, 0x0u);  // 0072FB79 push 0x00
    Push(c, 0x0u);  // 0072FB7B push 0x00
    Push(c, 0x0u);  // 0072FB7D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072FB85);  // 0072FB7F call [0x0092216C]
    c.eax = 0x2u;  // 0072FB85 mov eax, 0x02
    Push(c, c.eax);  // 0072FB8A push eax
    CallAt(c, 0x006DA9D0, 0x0072FB90);  // 0072FB8B call 0x006DA9D0
    CallAt(c, 0x006D6840, 0x0072FB95);  // 0072FB90 call 0x006D6840
    c.ecx = R32(0x921FDCu);  // 0072FB95 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 0072FB9B mov edx, [ecx+0xA78]
    c.esp = c.esp + 0x18u;  // 0072FBA1 add esp, 0x18
    c.eax = c.esp;  // 0072FBA4 mov eax, esp
    W32(c.eax, c.edx);  // 0072FBA6 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 0072FBA8 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 0072FBAD add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 0072FBB2 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0072FBB6 push eax
    CallAt(c, 0x0019BA60, 0x0072FBBC);  // 0072FBB7 call 0x0019BA60
    c.eax = R32(0x921FDCu);  // 0072FBBC mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072FBC1 add esp, 0x08
    if (c.eax != 0) {  // 0072FBC6 jz 0x0072FBCD
        c.eax = c.eax + 0x4u;  // 0072FBC8 add eax, 0x04
        goto loc_0072FBCF;  // 0072FBCB jmp 0x0072FBCF
    }
    c.eax = 0u;  // 0072FBCD xor eax, eax
loc_0072FBCF:
    c.esi = R32(c.eax);  // 0072FBCF mov esi, [eax]
    Push(c, 0xCu);  // 0072FBD1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072FBD9);  // 0072FBD3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072FBD9 add esp, 0x04
    if (c.eax != 0) {  // 0072FBDE jz 0x0072FBF2
        W32(c.eax, 0x7F5BA0u);  // 0072FBE0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72EED0u);  // 0072FBE6 mov dword ptr [eax+0x04], 0x72EED0
        W32(c.eax + 0x8u, c.esi);  // 0072FBED mov [eax+0x08], esi
        goto loc_0072FBF4;  // 0072FBF0 jmp 0x0072FBF4
    }
    c.eax = 0u;  // 0072FBF2 xor eax, eax
loc_0072FBF4:
    Push(c, 0x0u);  // 0072FBF4 push 0x00
    Push(c, c.eax);  // 0072FBF6 push eax
    Push(c, c.esi);  // 0072FBF7 push esi
    Push(c, 0x0u);  // 0072FBF8 push 0x00
    Push(c, 0x0u);  // 0072FBFA push 0x00
    Push(c, 0x0u);  // 0072FBFC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072FC04);  // 0072FBFE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072FC04 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0072FC07 lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 0072FC0B mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x0072FC15);  // 0072FC10 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0072FC15 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0072FC19 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072FC26);  // 0072FC21 call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 0072FC26 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0072FC2A pop edi
    c.esi = Pop(c);  // 0072FC2B pop esi
    W32(c.fs_base, c.ecx);  // 0072FC2C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072FC33 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0072FC34 add esp, 0x4C
    return Ret(c);  // 0072FC37 ret
}

// BroLvl_mons1_SpawnVehicleByType_WaitLoop_735920 (00735920): the texts targetname, p47, v_p47, sdk, sdkfz222, v_sdkfz222_mons, jeep, willyjeep, v_willysjeep, stuka, Stuka, wheelsup, takeoff; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScriptString_Equals, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, Scr_HashName, ScriptKeyTable_Find, KeyTable_Set, Anim_HasFloat_807116C4, Anim_GetFloat_807116C4, Scr_StartThread_ent_str_f_PROLOGUE; the script interface's 0x9221D0, 0x9222FC, 0x9221A4, 0x922B94, 0x92287C, 0x922880, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_mons1_SpawnVehicleByType_WaitLoop_735920(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00735920 push 0xFFFFFFFF
    Push(c, 0x364E45u);  // 00735922 push 0x364E45
    c.eax = R32(c.fs_base);  // 00735927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073592D push eax
    W32(c.fs_base, c.esp);  // 0073592E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB4u;  // 00735935 sub esp, 0xB4
    Push(c, c.ebx);  // 0073593B push ebx
    Push(c, c.ebp);  // 0073593C push ebp
    Push(c, c.esi);  // 0073593D push esi
    Push(c, c.edi);  // 0073593E push edi
    c.ecx = R32(c.esp + 0xE0u);  // 0073593F mov ecx, [esp+0xE0]
    LoadSS(c, 0, R32(0x922EACu));  // 00735946 movss xmm0, dword ptr [0x00922EAC]
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073594E mov al, byte ptr [0x00922ED0]
    c.esi = 0u;  // 00735953 xor esi, esi
    W32(c.esp + 0x18u, c.ecx);  // 00735955 mov [esp+0x18], ecx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00735959 movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00735962 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebx = 0x3u;  // 00735966 mov ebx, 0x03
    W32(c.esp + 0xCCu, c.ebx);  // 0073596B mov [esp+0xCC], ebx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00735972 movss [esp+0x20], xmm0
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00735978 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W8(c.esp + 0x50u, uint8_t((c.eax & 0xFF)));  // 00735980 mov byte ptr [esp+0x50], al
    if (EvenParity(ua & ub)) {  // 00735984 jnp 0x0073598F
        Push(c, c.ecx);  // 00735986 push ecx
        CallAt(c, 0x0011E4F0, 0x0073598C);  // 00735987 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0073598C add esp, 0x04
    }
    c.eax = R32(0x922EC0u);  // 0073598F mov eax, [0x00922EC0]
    if (R32(c.esp + 0xECu) == c.eax) {  // 0073599B jnz 0x007359A8
        W32(c.esp + 0xECu, 0x1u);  // 0073599D mov dword ptr [esp+0xEC], 0x01
    }
    if (R32(c.esp + 0xF0u) == c.eax) {  // 007359AF jnz 0x007359BC
        W32(c.esp + 0xF0u, 0x2u);  // 007359B1 mov dword ptr [esp+0xF0], 0x02
    }
    Push(c, 0x82DDA8u);  // 007359BC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 007359C1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007359CA);  // 007359C5 call 0x0011EB50
    Push(c, c.esi);  // 007359CA push esi
    Push(c, c.esi);  // 007359CB push esi
    c.ecx = c.esp + 0x1Cu;  // 007359CC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007359D0 push ecx
    c.edx = c.esp + 0xE8u;  // 007359D1 lea edx, [esp+0xE8]
    Push(c, c.edx);  // 007359D8 push edx
    W8(c.esp + 0xDCu, uint8_t(0x4u));  // 007359D9 mov byte ptr [esp+0xDC], 0x04
    CallAt(c, R32(0x9221D0u), 0x007359E7);  // 007359E1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 007359E7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 007359EA lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 007359EE mov [esp+0x10], eax
    W8(c.esp + 0xCCu, uint8_t((c.ebx & 0xFF)));  // 007359F2 mov byte ptr [esp+0xCC], bl
    CallAt(c, 0x0011D640, 0x007359FE);  // 007359F9 call 0x0011D640
    c.edx = R32(c.esp + 0xECu);  // 007359FE mov edx, [esp+0xEC]
    c.eax = 0u;  // 00735A05 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.esi)) ? 1u : 0u);  // 00735A09 setnle al
    W32(c.esp + 0x18u, c.esi);  // 00735A0C mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_00736011;  // 00735A12 jz 0x00736011
    c.ebp = R32(c.esp + 0xF8u);  // 00735A18 mov ebp, [esp+0xF8]
loc_00735A20:
    c.eax = R32(c.esp + 0xD8u);  // 00735A20 mov eax, [esp+0xD8]
    if (c.eax == 0) goto loc_00736011;  // 00735A29 jz 0x00736011
    c.eax = c.esp + 0xD8u;  // 00735A2F lea eax, [esp+0xD8]
    Push(c, 0x7F82B4u);  // 00735A36 push 0x7F82B4
    Push(c, c.eax);  // 00735A3B push eax
    CallAt(c, 0x0011D7C0, 0x00735A41);  // 00735A3C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00735A41 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00735A46 jz 0x00735B45
        Push(c, 0x7F82B4u);  // 00735A4C push 0x7F82B4
        c.ecx = c.esp + 0x50u;  // 00735A51 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x00735A5A);  // 00735A55 call 0x0011EB50
        Push(c, 0x7F82B4u);  // 00735A5A push 0x7F82B4
        c.ecx = c.esp + 0x48u;  // 00735A5F lea ecx, [esp+0x48]
        W8(c.esp + 0xD0u, uint8_t(0x5u));  // 00735A63 mov byte ptr [esp+0xD0], 0x05
        CallAt(c, 0x0011EB50, 0x00735A70);  // 00735A6B call 0x0011EB50
        Push(c, 0x7F82ACu);  // 00735A70 push 0x7F82AC
        c.ecx = c.esp + 0x18u;  // 00735A75 lea ecx, [esp+0x18]
        W8(c.esp + 0xD0u, uint8_t(0x6u));  // 00735A79 mov byte ptr [esp+0xD0], 0x06
        CallAt(c, 0x0011EB50, 0x00735A86);  // 00735A81 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00735A86 xorps xmm0, xmm0
        Push(c, c.ebp);  // 00735A89 push ebp
        c.ecx = c.esp + 0x88u;  // 00735A8A lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 00735A91 push ecx
        c.edx = c.esp + 0x5Cu;  // 00735A92 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00735A96 push edx
        c.eax = c.esp + 0x58u;  // 00735A97 lea eax, [esp+0x58]
        Push(c, c.eax);  // 00735A9B push eax
        c.ecx = c.esp + 0x54u;  // 00735A9C lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00735AA0 push ecx
        c.edx = c.esp + 0x28u;  // 00735AA1 lea edx, [esp+0x28]
        Push(c, c.edx);  // 00735AA5 push edx
        W8(c.esp + 0xE4u, uint8_t(0x7u));  // 00735AA6 mov byte ptr [esp+0xE4], 0x07
        W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00735AAE movss [esp+0x9C], xmm0
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00735AB7 movss [esp+0xA0], xmm0
        W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00735AC0 movss [esp+0xA4], xmm0
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00735AC9 movss [esp+0x6C], xmm0
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00735ACF movss [esp+0x70], xmm0
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00735AD5 movss [esp+0x74], xmm0
        CallAt(c, R32(0x9222FCu), 0x00735AE1);  // 00735ADB call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 00735AE1 add esp, 0x18
        c.ecx = c.esp + 0x14u;  // 00735AE4 lea ecx, [esp+0x14]
        c.esi = c.eax;  // 00735AE8 mov esi, eax
        W8(c.esp + 0xCCu, uint8_t(0x6u));  // 00735AEA mov byte ptr [esp+0xCC], 0x06
        CallAt(c, 0x0011D640, 0x00735AF7);  // 00735AF2 call 0x0011D640
        c.ecx = c.esp + 0x44u;  // 00735AF7 lea ecx, [esp+0x44]
        W8(c.esp + 0xCCu, uint8_t(0x5u));  // 00735AFB mov byte ptr [esp+0xCC], 0x05
        CallAt(c, 0x0011D640, 0x00735B08);  // 00735B03 call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 00735B08 lea ecx, [esp+0x4C]
        W8(c.esp + 0xCCu, uint8_t((c.ebx & 0xFF)));  // 00735B0C mov byte ptr [esp+0xCC], bl
        CallAt(c, 0x0011D640, 0x00735B18);  // 00735B13 call 0x0011D640
        c.eax = c.esp + 0xF4u;  // 00735B18 lea eax, [esp+0xF4]
        Push(c, c.eax);  // 00735B1F push eax
        Push(c, c.esi);  // 00735B20 push esi
        CallAt(c, 0x0011DB20, 0x00735B26);  // 00735B21 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00735B26 add esp, 0x04
        if (c.eax == 0) {  // 00735B2B jnz 0x00735B32
            c.eax = 0x922E94u;  // 00735B2D mov eax, 0x922E94
        }
        Push(c, 0x8DC89B75u);  // 00735B32 push 0x8DC89B75
        c.ecx = c.eax;  // 00735B37 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00735B3E);  // 00735B39 call 0x00458DA0
        c.ecx = c.eax;  // 00735B3E mov ecx, eax
        CallAt(c, 0x0011D600, 0x00735B45);  // 00735B40 call 0x0011D600
    }
    c.ecx = c.esp + 0xD8u;  // 00735B45 lea ecx, [esp+0xD8]
    Push(c, 0x800968u);  // 00735B4C push 0x800968
    Push(c, c.ecx);  // 00735B51 push ecx
    CallAt(c, 0x0011D7C0, 0x00735B57);  // 00735B52 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00735B57 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00735B5C jz 0x00735C5B
        Push(c, 0x81A264u);  // 00735B62 push 0x81A264
        c.ecx = c.esp + 0x34u;  // 00735B67 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x00735B70);  // 00735B6B call 0x0011EB50
        Push(c, 0x800968u);  // 00735B70 push 0x800968
        c.ecx = c.esp + 0x4Cu;  // 00735B75 lea ecx, [esp+0x4C]
        W8(c.esp + 0xD0u, uint8_t(0x8u));  // 00735B79 mov byte ptr [esp+0xD0], 0x08
        CallAt(c, 0x0011EB50, 0x00735B86);  // 00735B81 call 0x0011EB50
        Push(c, 0x81C98Cu);  // 00735B86 push 0x81C98C
        c.ecx = c.esp + 0x2Cu;  // 00735B8B lea ecx, [esp+0x2C]
        W8(c.esp + 0xD0u, uint8_t(0x9u));  // 00735B8F mov byte ptr [esp+0xD0], 0x09
        CallAt(c, 0x0011EB50, 0x00735B9C);  // 00735B97 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00735B9C xorps xmm0, xmm0
        Push(c, c.ebp);  // 00735B9F push ebp
        c.edx = c.esp + 0x64u;  // 00735BA0 lea edx, [esp+0x64]
        Push(c, c.edx);  // 00735BA4 push edx
        c.eax = c.esp + 0x74u;  // 00735BA5 lea eax, [esp+0x74]
        Push(c, c.eax);  // 00735BA9 push eax
        c.ecx = c.esp + 0x3Cu;  // 00735BAA lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00735BAE push ecx
        c.edx = c.esp + 0x58u;  // 00735BAF lea edx, [esp+0x58]
        Push(c, c.edx);  // 00735BB3 push edx
        c.eax = c.esp + 0x3Cu;  // 00735BB4 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 00735BB8 push eax
        W8(c.esp + 0xE4u, uint8_t(0xAu));  // 00735BB9 mov byte ptr [esp+0xE4], 0x0A
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00735BC1 movss [esp+0x78], xmm0
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00735BC7 movss [esp+0x7C], xmm0
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00735BCD movss [esp+0x80], xmm0
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00735BD6 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00735BDF movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00735BE8 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x9222FCu), 0x00735BF7);  // 00735BF1 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 00735BF7 add esp, 0x18
        c.ecx = c.esp + 0x28u;  // 00735BFA lea ecx, [esp+0x28]
        c.esi = c.eax;  // 00735BFE mov esi, eax
        W8(c.esp + 0xCCu, uint8_t(0x9u));  // 00735C00 mov byte ptr [esp+0xCC], 0x09
        CallAt(c, 0x0011D640, 0x00735C0D);  // 00735C08 call 0x0011D640
        c.ecx = c.esp + 0x48u;  // 00735C0D lea ecx, [esp+0x48]
        W8(c.esp + 0xCCu, uint8_t(0x8u));  // 00735C11 mov byte ptr [esp+0xCC], 0x08
        CallAt(c, 0x0011D640, 0x00735C1E);  // 00735C19 call 0x0011D640
        c.ecx = c.esp + 0x30u;  // 00735C1E lea ecx, [esp+0x30]
        W8(c.esp + 0xCCu, uint8_t((c.ebx & 0xFF)));  // 00735C22 mov byte ptr [esp+0xCC], bl
        CallAt(c, 0x0011D640, 0x00735C2E);  // 00735C29 call 0x0011D640
        c.ecx = c.esp + 0xF4u;  // 00735C2E lea ecx, [esp+0xF4]
        Push(c, c.ecx);  // 00735C35 push ecx
        Push(c, c.esi);  // 00735C36 push esi
        CallAt(c, 0x0011DB20, 0x00735C3C);  // 00735C37 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00735C3C add esp, 0x04
        if (c.eax == 0) {  // 00735C41 jnz 0x00735C48
            c.eax = 0x922E94u;  // 00735C43 mov eax, 0x922E94
        }
        Push(c, 0x8DC89B75u);  // 00735C48 push 0x8DC89B75
        c.ecx = c.eax;  // 00735C4D mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00735C54);  // 00735C4F call 0x00458DA0
        c.ecx = c.eax;  // 00735C54 mov ecx, eax
        CallAt(c, 0x0011D600, 0x00735C5B);  // 00735C56 call 0x0011D600
    }
    c.edx = c.esp + 0xD8u;  // 00735C5B lea edx, [esp+0xD8]
    Push(c, 0x7F82A4u);  // 00735C62 push 0x7F82A4
    Push(c, c.edx);  // 00735C67 push edx
    CallAt(c, 0x0011D7C0, 0x00735C6D);  // 00735C68 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00735C6D add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00735C72 jz 0x00735D7A
        Push(c, 0x7F4948u);  // 00735C78 push 0x7F4948
        c.ecx = c.esp + 0x28u;  // 00735C7D lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x00735C86);  // 00735C81 call 0x0011EB50
        Push(c, 0x7F82A4u);  // 00735C86 push 0x7F82A4
        c.ecx = c.esp + 0x3Cu;  // 00735C8B lea ecx, [esp+0x3C]
        W8(c.esp + 0xD0u, uint8_t(0xBu));  // 00735C8F mov byte ptr [esp+0xD0], 0x0B
        CallAt(c, 0x0011EB50, 0x00735C9C);  // 00735C97 call 0x0011EB50
        Push(c, 0x7F8294u);  // 00735C9C push 0x7F8294
        c.ecx = c.esp + 0x44u;  // 00735CA1 lea ecx, [esp+0x44]
        W8(c.esp + 0xD0u, uint8_t(0xCu));  // 00735CA5 mov byte ptr [esp+0xD0], 0x0C
        CallAt(c, 0x0011EB50, 0x00735CB2);  // 00735CAD call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00735CB2 xorps xmm0, xmm0
        Push(c, c.ebp);  // 00735CB5 push ebp
        c.eax = c.esp + 0x7Cu;  // 00735CB6 lea eax, [esp+0x7C]
        Push(c, c.eax);  // 00735CBA push eax
        c.ecx = c.esp + 0x98u;  // 00735CBB lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 00735CC2 push ecx
        c.edx = c.esp + 0x30u;  // 00735CC3 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00735CC7 push edx
        c.eax = c.esp + 0x48u;  // 00735CC8 lea eax, [esp+0x48]
        Push(c, c.eax);  // 00735CCC push eax
        c.ecx = c.esp + 0x54u;  // 00735CCD lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00735CD1 push ecx
        W8(c.esp + 0xE4u, uint8_t(0xDu));  // 00735CD2 mov byte ptr [esp+0xE4], 0x0D
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00735CDA movss [esp+0x90], xmm0
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00735CE3 movss [esp+0x94], xmm0
        W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00735CEC movss [esp+0x98], xmm0
        W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 00735CF5 movss [esp+0xA8], xmm0
        W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 00735CFE movss [esp+0xAC], xmm0
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00735D07 movss [esp+0xB0], xmm0
        CallAt(c, R32(0x9222FCu), 0x00735D16);  // 00735D10 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 00735D16 add esp, 0x18
        c.ecx = c.esp + 0x40u;  // 00735D19 lea ecx, [esp+0x40]
        c.esi = c.eax;  // 00735D1D mov esi, eax
        W8(c.esp + 0xCCu, uint8_t(0xCu));  // 00735D1F mov byte ptr [esp+0xCC], 0x0C
        CallAt(c, 0x0011D640, 0x00735D2C);  // 00735D27 call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 00735D2C lea ecx, [esp+0x38]
        W8(c.esp + 0xCCu, uint8_t(0xBu));  // 00735D30 mov byte ptr [esp+0xCC], 0x0B
        CallAt(c, 0x0011D640, 0x00735D3D);  // 00735D38 call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 00735D3D lea ecx, [esp+0x24]
        W8(c.esp + 0xCCu, uint8_t((c.ebx & 0xFF)));  // 00735D41 mov byte ptr [esp+0xCC], bl
        CallAt(c, 0x0011D640, 0x00735D4D);  // 00735D48 call 0x0011D640
        c.edx = c.esp + 0xF4u;  // 00735D4D lea edx, [esp+0xF4]
        Push(c, c.edx);  // 00735D54 push edx
        Push(c, c.esi);  // 00735D55 push esi
        CallAt(c, 0x0011DB20, 0x00735D5B);  // 00735D56 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00735D5B add esp, 0x04
        if (c.eax == 0) {  // 00735D60 jnz 0x00735D67
            c.eax = 0x922E94u;  // 00735D62 mov eax, 0x922E94
        }
        Push(c, 0x8DC89B75u);  // 00735D67 push 0x8DC89B75
        c.ecx = c.eax;  // 00735D6C mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00735D73);  // 00735D6E call 0x00458DA0
        c.ecx = c.eax;  // 00735D73 mov ecx, eax
        CallAt(c, 0x0011D600, 0x00735D7A);  // 00735D75 call 0x0011D600
    }
    c.eax = c.esp + 0xD8u;  // 00735D7A lea eax, [esp+0xD8]
    Push(c, 0x7F4970u);  // 00735D81 push 0x7F4970
    Push(c, c.eax);  // 00735D86 push eax
    CallAt(c, 0x0011D7C0, 0x00735D8C);  // 00735D87 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00735D8C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00735D91 jz 0x00735E9C
        Push(c, 0x7F60D0u);  // 00735D97 push 0x7F60D0
        c.ecx = c.esp + 0x40u;  // 00735D9C lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x00735DA5);  // 00735DA0 call 0x0011EB50
        Push(c, 0x7F60D0u);  // 00735DA5 push 0x7F60D0
        c.ecx = c.esp + 0x38u;  // 00735DAA lea ecx, [esp+0x38]
        W8(c.esp + 0xD0u, uint8_t(0xEu));  // 00735DAE mov byte ptr [esp+0xD0], 0x0E
        CallAt(c, 0x0011EB50, 0x00735DBB);  // 00735DB6 call 0x0011EB50
        Push(c, 0x7F4970u);  // 00735DBB push 0x7F4970
        c.ecx = c.esp + 0x30u;  // 00735DC0 lea ecx, [esp+0x30]
        W8(c.esp + 0xD0u, uint8_t(0xFu));  // 00735DC4 mov byte ptr [esp+0xD0], 0x0F
        CallAt(c, 0x0011EB50, 0x00735DD1);  // 00735DCC call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00735DD1 xorps xmm0, xmm0
        Push(c, c.ebp);  // 00735DD4 push ebp
        c.ecx = c.esp + 0xACu;  // 00735DD5 lea ecx, [esp+0xAC]
        Push(c, c.ecx);  // 00735DDC push ecx
        c.edx = c.esp + 0xA4u;  // 00735DDD lea edx, [esp+0xA4]
        Push(c, c.edx);  // 00735DE4 push edx
        c.eax = c.esp + 0x48u;  // 00735DE5 lea eax, [esp+0x48]
        Push(c, c.eax);  // 00735DE9 push eax
        c.ecx = c.esp + 0x44u;  // 00735DEA lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00735DEE push ecx
        c.edx = c.esp + 0x40u;  // 00735DEF lea edx, [esp+0x40]
        Push(c, c.edx);  // 00735DF3 push edx
        W8(c.esp + 0xE4u, uint8_t(0x10u));  // 00735DF4 mov byte ptr [esp+0xE4], 0x10
        W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 00735DFC movss [esp+0xC0], xmm0
        W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 00735E05 movss [esp+0xC4], xmm0
        W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 00735E0E movss [esp+0xC8], xmm0
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00735E17 movss [esp+0xB4], xmm0
        W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00735E20 movss [esp+0xB8], xmm0
        W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00735E29 movss [esp+0xBC], xmm0
        CallAt(c, R32(0x9222FCu), 0x00735E38);  // 00735E32 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 00735E38 add esp, 0x18
        c.ecx = c.esp + 0x2Cu;  // 00735E3B lea ecx, [esp+0x2C]
        c.esi = c.eax;  // 00735E3F mov esi, eax
        W8(c.esp + 0xCCu, uint8_t(0xFu));  // 00735E41 mov byte ptr [esp+0xCC], 0x0F
        CallAt(c, 0x0011D640, 0x00735E4E);  // 00735E49 call 0x0011D640
        c.ecx = c.esp + 0x34u;  // 00735E4E lea ecx, [esp+0x34]
        W8(c.esp + 0xCCu, uint8_t(0xEu));  // 00735E52 mov byte ptr [esp+0xCC], 0x0E
        CallAt(c, 0x0011D640, 0x00735E5F);  // 00735E5A call 0x0011D640
        c.ecx = c.esp + 0x3Cu;  // 00735E5F lea ecx, [esp+0x3C]
        W8(c.esp + 0xCCu, uint8_t((c.ebx & 0xFF)));  // 00735E63 mov byte ptr [esp+0xCC], bl
        CallAt(c, 0x0011D640, 0x00735E6F);  // 00735E6A call 0x0011D640
        c.eax = c.esp + 0xF4u;  // 00735E6F lea eax, [esp+0xF4]
        Push(c, c.eax);  // 00735E76 push eax
        Push(c, c.esi);  // 00735E77 push esi
        CallAt(c, 0x0011DB20, 0x00735E7D);  // 00735E78 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00735E7D add esp, 0x04
        if (c.eax == 0) {  // 00735E82 jnz 0x00735E89
            c.eax = 0x922E94u;  // 00735E84 mov eax, 0x922E94
        }
        Push(c, 0x8DC89B75u);  // 00735E89 push 0x8DC89B75
        c.ecx = c.eax;  // 00735E8E mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00735E95);  // 00735E90 call 0x00458DA0
        c.ecx = c.eax;  // 00735E95 mov ecx, eax
        CallAt(c, 0x0011D600, 0x00735E9C);  // 00735E97 call 0x0011D600
    }
    c.ecx = c.esp + 0xC0u;  // 00735E9C lea ecx, [esp+0xC0]
    Push(c, 0x81DB50u);  // 00735EA3 push 0x81DB50
    Push(c, c.ecx);  // 00735EA8 push ecx
    CallAt(c, 0x0011D890, 0x00735EAE);  // 00735EA9 call 0x0011D890
    c.eax = R32(c.eax);  // 00735EAE mov eax, [eax]
    Push(c, c.eax);  // 00735EB0 push eax
    Push(c, c.esi);  // 00735EB1 push esi
    CallAt(c, R32(0x9221A4u), 0x00735EB8);  // 00735EB2 call [0x009221A4]
    c.edx = c.esp + 0xC4u;  // 00735EB8 lea edx, [esp+0xC4]
    Push(c, 0x81DB48u);  // 00735EBF push 0x81DB48
    Push(c, c.edx);  // 00735EC4 push edx
    CallAt(c, 0x0011D890, 0x00735ECA);  // 00735EC5 call 0x0011D890
    c.eax = R32(c.eax);  // 00735ECA mov eax, [eax]
    Push(c, c.eax);  // 00735ECC push eax
    Push(c, c.esi);  // 00735ECD push esi
    CallAt(c, R32(0x9221A4u), 0x00735ED4);  // 00735ECE call [0x009221A4]
    c.eax = R32(c.esp + 0x104u);  // 00735ED4 mov eax, [esp+0x104]
    Push(c, c.eax);  // 00735EDB push eax
    Push(c, c.esi);  // 00735EDC push esi
    CallAt(c, R32(0x922B94u), 0x00735EE3);  // 00735EDD call [0x00922B94]
    Push(c, c.esi);  // 00735EE3 push esi
    CallAt(c, 0x0011DB20, 0x00735EE9);  // 00735EE4 call 0x0011DB20
    c.edi = c.eax;  // 00735EE9 mov edi, eax
    c.esp = c.esp + 0x2Cu;  // 00735EEB add esp, 0x2C
    if (c.edi == 0) {  // 00735EF0 jnz 0x00735EF7
        c.edi = 0x922E94u;  // 00735EF2 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00735EF7 push 0xFD2768EA
    c.ecx = c.edi;  // 00735EFC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00735F03);  // 00735EFE call 0x0011DB70
    if (c.eax == 0) {  // 00735F05 jnz 0x00735F15
        Push(c, 0xFFFFFFFFu);  // 00735F07 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00735F09 push 0xFD2768EA
        c.ecx = c.edi;  // 00735F0E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00735F15);  // 00735F10 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 00735F15 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x10u;  // 00735F19 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00735F1D push edx
    Push(c, c.esi);  // 00735F1E push esi
    W32(c.eax, c.ecx);  // 00735F1F mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x00735F27);  // 00735F21 call [0x0092287C]
    Push(c, c.esi);  // 00735F27 push esi
    CallAt(c, R32(0x922880u), 0x00735F2E);  // 00735F28 call [0x00922880]
    c.eax = R32(c.esp + 0xF4u);  // 00735F2E mov eax, [esp+0xF4]
    c.esp = c.esp + 0xCu;  // 00735F35 add esp, 0x0C
    if (c.eax != 0) {  // 00735F3A jz 0x00735F9D
        c.eax = R32(c.esp + 0x10u);  // 00735F3C mov eax, [esp+0x10]
        Push(c, c.eax);  // 00735F40 push eax
        c.ecx = c.esp + 0x23u;  // 00735F41 lea ecx, [esp+0x23]
        Push(c, c.ecx);  // 00735F45 push ecx
        CallAt(c, 0x00198BF0, 0x00735F4B);  // 00735F46 call 0x00198BF0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00735F4B mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 00735F4D add esp, 0x08
        if ((c.ecx & 0xFF) != 0) {  // 00735F52 jz 0x00735F6F
            c.edx = R32(c.esp + 0x10u);  // 00735F54 mov edx, [esp+0x10]
            Push(c, c.edx);  // 00735F58 push edx
            c.eax = c.esp + 0xC0u;  // 00735F59 lea eax, [esp+0xC0]
            Push(c, c.eax);  // 00735F60 push eax
            CallAt(c, 0x0018B540, 0x00735F66);  // 00735F61 call 0x0018B540
            c.ecx = R32(c.eax);  // 00735F66 mov ecx, [eax]
            c.esp = c.esp + 0x8u;  // 00735F68 add esp, 0x08
            W32(c.esp + 0x20u, c.ecx);  // 00735F6B mov [esp+0x20], ecx
        }
        c.edx = c.esp + 0x20u;  // 00735F6F lea edx, [esp+0x20]
        Push(c, c.edx);  // 00735F73 push edx
        c.eax = c.esp + 0xECu;  // 00735F74 lea eax, [esp+0xEC]
        Push(c, c.eax);  // 00735F7B push eax
        Push(c, c.ecx);  // 00735F7C push ecx
        c.eax = c.esp;  // 00735F7D mov eax, esp
        W32(c.esp + 0xC4u, c.esp);  // 00735F7F mov [esp+0xC4], esp
        Push(c, 0x6DEE60u);  // 00735F86 push 0x6DEE60
        Push(c, 0x0u);  // 00735F8B push 0x00
        Push(c, 0x0u);  // 00735F8D push 0x00
        Push(c, 0x0u);  // 00735F8F push 0x00
        Push(c, 0x0u);  // 00735F91 push 0x00
        W32(c.eax, c.esi);  // 00735F93 mov [eax], esi
        CallAt(c, 0x0045AC20, 0x00735F9A);  // 00735F95 call 0x0045AC20
        c.esp = c.esp + 0x20u;  // 00735F9A add esp, 0x20
    }
    Push(c, 0x10u);  // 00735F9D push 0x10
    CallAt(c, R32(0x922928u), 0x00735FA5);  // 00735F9F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00735FA5 add esp, 0x04
    if (c.eax != 0) {  // 00735FAA jz 0x00735FC5
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x50u)));  // 00735FAC mov cl, byte ptr [esp+0x50]
        W32(c.eax, 0x7F4ADCu);  // 00735FB0 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x732A80u);  // 00735FB6 mov dword ptr [eax+0x04], 0x732A80
        W32(c.eax + 0x8u, c.esi);  // 00735FBD mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00735FC0 mov byte ptr [eax+0x0C], cl
        goto loc_00735FC7;  // 00735FC3 jmp 0x00735FC7
    }
    c.eax = 0u;  // 00735FC5 xor eax, eax
loc_00735FC7:
    Push(c, 0x0u);  // 00735FC7 push 0x00
    Push(c, c.eax);  // 00735FC9 push eax
    Push(c, c.esi);  // 00735FCA push esi
    Push(c, 0x0u);  // 00735FCB push 0x00
    Push(c, 0x0u);  // 00735FCD push 0x00
    Push(c, 0x0u);  // 00735FCF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00735FD7);  // 00735FD1 call [0x0092216C]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x108u)));  // 00735FD7 cvtsi2ss xmm0, [esp+0x108]
    c.esp = c.esp + 0x14u;  // 00735FE0 add esp, 0x14
    W32(c.esp, c.xmm[0].u[0]);  // 00735FE3 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00735FED);  // 00735FE8 call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 00735FED mov eax, [esp+0x1C]
    c.edi = R32(c.esp + 0xF0u);  // 00735FF1 mov edi, [esp+0xF0]
    c.esp = c.esp + 0x4u;  // 00735FF8 add esp, 0x04
    c.eax = c.eax + 1u;  // 00735FFB inc eax
    c.edx = 0u;  // 00735FFC xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 00736000 setl dl
    W32(c.esp + 0x18u, c.eax);  // 00736003 mov [esp+0x18], eax
    c.eax = c.edx;  // 00736007 mov eax, edx
    if (c.eax != 0) goto loc_00735A20;  // 0073600B jnz 0x00735A20
loc_00736011:
    c.ecx = c.esp + 0xD8u;  // 00736011 lea ecx, [esp+0xD8]
    W8(c.esp + 0xCCu, uint8_t(0x2u));  // 00736018 mov byte ptr [esp+0xCC], 0x02
    CallAt(c, 0x0011D640, 0x00736025);  // 00736020 call 0x0011D640
    c.ecx = c.esp + 0xDCu;  // 00736025 lea ecx, [esp+0xDC]
    W8(c.esp + 0xCCu, uint8_t(0x1u));  // 0073602C mov byte ptr [esp+0xCC], 0x01
    CallAt(c, 0x0011D640, 0x00736039);  // 00736034 call 0x0011D640
    c.ecx = c.esp + 0xE8u;  // 00736039 lea ecx, [esp+0xE8]
    W8(c.esp + 0xCCu, uint8_t(0x0u));  // 00736040 mov byte ptr [esp+0xCC], 0x00
    CallAt(c, 0x0011D640, 0x0073604D);  // 00736048 call 0x0011D640
    c.ecx = c.esp + 0xF4u;  // 0073604D lea ecx, [esp+0xF4]
    W32(c.esp + 0xCCu, 0xFFFFFFFFu);  // 00736054 mov dword ptr [esp+0xCC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00736064);  // 0073605F call 0x0011D640
    c.ecx = R32(c.esp + 0xC4u);  // 00736064 mov ecx, [esp+0xC4]
    c.edi = Pop(c);  // 0073606B pop edi
    c.esi = Pop(c);  // 0073606C pop esi
    c.ebp = Pop(c);  // 0073606D pop ebp
    W32(c.fs_base, c.ecx);  // 0073606E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00736075 pop ebx
    c.esp = c.esp + 0xC0u;  // 00736076 add esp, 0xC0
    return Ret(c);  // 0073607C ret
}

// BroLvl_mons1_HandleSkipto_Wait_7385B0 (007385B0): the texts skipto, rail, mill, mill1, mill_mortars, mill2, mill3, mill_bombing, mill4, pilot, 88s, 88s_barn, 88s_end, quick_mill; calls Scr_Wait, ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, Scr_AddThreadImport; the script interface's 0x922928, 0x92216C, 0x9222E4; an SEH frame
void BroLvl_mons1_HandleSkipto_Wait_7385B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007385B0 push 0xFFFFFFFF
    Push(c, 0x365137u);  // 007385B2 push 0x365137
    c.eax = R32(c.fs_base);  // 007385B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007385BD push eax
    W32(c.fs_base, c.esp);  // 007385BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007385C5 sub esp, 0x08
    Push(c, c.ebx);  // 007385C8 push ebx
    Push(c, c.esi);  // 007385C9 push esi
    Push(c, c.edi);  // 007385CA push edi
    Push(c, 0x3F000000u);  // 007385CB push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x007385D5);  // 007385D0 call 0x0011E4F0
    c.eax = c.esp + 0x10u;  // 007385D5 lea eax, [esp+0x10]
    Push(c, 0x7F4CCCu);  // 007385D9 push 0x7F4CCC
    Push(c, c.eax);  // 007385DE push eax
    CallAt(c, 0x0011A6B0, 0x007385E4);  // 007385DF call 0x0011A6B0
    Push(c, 0x81C34Cu);  // 007385E4 push 0x81C34C
    Push(c, c.eax);  // 007385E9 push eax
    W32(c.esp + 0x30u, 0x0u);  // 007385EA mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D7C0, 0x007385F7);  // 007385F2 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 007385F7 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 007385FA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007385FD lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00738601 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 00738603 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0073860C);  // 00738607 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00738654;  // 0073860E jz 0x00738654
    c.ecx = R32(0x921FDCu);  // 00738610 mov ecx, [0x00921FDC]
    W8(c.ecx + 0xA9Cu, uint8_t(0x1u));  // 00738616 mov byte ptr [ecx+0xA9C], 0x01
    c.eax = R32(0x921FDCu);  // 0073861D mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00738624 jz 0x0073862B
        c.eax = c.eax + 0x4u;  // 00738626 add eax, 0x04
        goto loc_0073862D;  // 00738629 jmp 0x0073862D
    }
    c.eax = 0u;  // 0073862B xor eax, eax
loc_0073862D:
    c.esi = R32(c.eax);  // 0073862D mov esi, [eax]
    Push(c, 0xCu);  // 0073862F push 0x0C
    CallAt(c, R32(0x922928u), 0x00738637);  // 00738631 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00738637 add esp, 0x04
    if (c.eax == 0) goto loc_007386CB;  // 0073863C jz 0x007386CB
    W32(c.eax, 0x7F5BA0u);  // 00738642 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x738170u);  // 00738648 mov dword ptr [eax+0x04], 0x738170
    W32(c.eax + 0x8u, c.esi);  // 0073864F mov [eax+0x08], esi
    goto loc_007386CD;  // 00738652 jmp 0x007386CD
loc_00738654:
    c.edx = c.esp + 0xCu;  // 00738654 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00738658 push 0x7F4CCC
    Push(c, c.edx);  // 0073865D push edx
    CallAt(c, 0x0011A6B0, 0x00738663);  // 0073865E call 0x0011A6B0
    Push(c, 0x81DDBCu);  // 00738663 push 0x81DDBC
    Push(c, c.eax);  // 00738668 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 00738669 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D7C0, 0x00738676);  // 00738671 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00738676 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00738679 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0073867D mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 0073867F mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00738688);  // 00738683 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007386E2;  // 0073868A jz 0x007386E2
    c.eax = R32(0x921FDCu);  // 0073868C mov eax, [0x00921FDC]
    W8(c.eax + 0xA9Cu, uint8_t(0x1u));  // 00738691 mov byte ptr [eax+0xA9C], 0x01
    c.eax = R32(0x921FDCu);  // 00738698 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0073869F jz 0x007386A6
        c.eax = c.eax + 0x4u;  // 007386A1 add eax, 0x04
        goto loc_007386A8;  // 007386A4 jmp 0x007386A8
    }
    c.eax = 0u;  // 007386A6 xor eax, eax
loc_007386A8:
    c.esi = R32(c.eax);  // 007386A8 mov esi, [eax]
    Push(c, 0xCu);  // 007386AA push 0x0C
    CallAt(c, R32(0x922928u), 0x007386B2);  // 007386AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007386B2 add esp, 0x04
    if (c.eax == 0) goto loc_007386CB;  // 007386B7 jz 0x007386CB
    W32(c.eax, 0x7F5BA0u);  // 007386B9 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x7353A0u);  // 007386BF mov dword ptr [eax+0x04], 0x7353A0
    W32(c.eax + 0x8u, c.esi);  // 007386C6 mov [eax+0x08], esi
    goto loc_007386CD;  // 007386C9 jmp 0x007386CD
loc_007386CB:
    c.eax = 0u;  // 007386CB xor eax, eax
loc_007386CD:
    Push(c, 0x0u);  // 007386CD push 0x00
    Push(c, c.eax);  // 007386CF push eax
    Push(c, c.esi);  // 007386D0 push esi
    Push(c, 0x0u);  // 007386D1 push 0x00
    Push(c, 0x0u);  // 007386D3 push 0x00
    Push(c, 0x0u);  // 007386D5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007386DD);  // 007386D7 call [0x0092216C]
    goto loc_00738B6B;  // 007386DD jmp 0x00738B6B
loc_007386E2:
    c.ecx = c.esp + 0xCu;  // 007386E2 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 007386E6 push 0x7F4CCC
    Push(c, c.ecx);  // 007386EB push ecx
    CallAt(c, 0x0011A6B0, 0x007386F1);  // 007386EC call 0x0011A6B0
    Push(c, 0x81DDB4u);  // 007386F1 push 0x81DDB4
    Push(c, c.eax);  // 007386F6 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 007386F7 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D7C0, 0x00738704);  // 007386FF call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00738704 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00738707 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0073870B mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 0073870D mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00738716);  // 00738711 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00738718 jz 0x00738757
        c.edx = R32(0x921FDCu);  // 0073871A mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 00738720 mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 00738727 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 0073872E jz 0x00738744
            Push(c, c.ecx);  // 00738730 push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738731 mov [esp+0x10], esp
            c.ecx = c.esp;  // 00738735 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738737 add eax, 0x04
            Push(c, 0x730BD0u);  // 0073873A push 0x730BD0
            goto loc_00738B5A;  // 0073873F jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 00738744 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00738745 mov [esp+0x10], esp
        c.ecx = c.esp;  // 00738749 mov ecx, esp
        c.eax = 0u;  // 0073874B xor eax, eax
        Push(c, 0x730BD0u);  // 0073874D push 0x730BD0
        goto loc_00738B5A;  // 00738752 jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 00738757 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0073875B push 0x7F4CCC
    Push(c, c.ecx);  // 00738760 push ecx
    CallAt(c, 0x0011A6B0, 0x00738766);  // 00738761 call 0x0011A6B0
    Push(c, 0x81DDA4u);  // 00738766 push 0x81DDA4
    Push(c, c.eax);  // 0073876B push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 0073876C mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D7C0, 0x00738779);  // 00738774 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00738779 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0073877C lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00738780 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 00738782 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0073878B);  // 00738786 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0073878D jz 0x007387CC
        c.edx = R32(0x921FDCu);  // 0073878F mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 00738795 mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 0073879C mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 007387A3 jz 0x007387B9
            Push(c, c.ecx);  // 007387A5 push ecx
            W32(c.esp + 0x10u, c.esp);  // 007387A6 mov [esp+0x10], esp
            c.ecx = c.esp;  // 007387AA mov ecx, esp
            c.eax = c.eax + 0x4u;  // 007387AC add eax, 0x04
            Push(c, 0x72F630u);  // 007387AF push 0x72F630
            goto loc_00738B5A;  // 007387B4 jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 007387B9 push ecx
        W32(c.esp + 0x10u, c.esp);  // 007387BA mov [esp+0x10], esp
        c.ecx = c.esp;  // 007387BE mov ecx, esp
        c.eax = 0u;  // 007387C0 xor eax, eax
        Push(c, 0x72F630u);  // 007387C2 push 0x72F630
        goto loc_00738B5A;  // 007387C7 jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 007387CC lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 007387D0 push 0x7F4CCC
    Push(c, c.ecx);  // 007387D5 push ecx
    CallAt(c, 0x0011A6B0, 0x007387DB);  // 007387D6 call 0x0011A6B0
    Push(c, 0x81DD9Cu);  // 007387DB push 0x81DD9C
    Push(c, c.eax);  // 007387E0 push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 007387E1 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D7C0, 0x007387EE);  // 007387E9 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007387EE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 007387F1 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007387F5 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 007387F7 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00738800);  // 007387FB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00738802 jz 0x00738841
        c.edx = R32(0x921FDCu);  // 00738804 mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 0073880A mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 00738811 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738818 jz 0x0073882E
            Push(c, c.ecx);  // 0073881A push ecx
            W32(c.esp + 0x10u, c.esp);  // 0073881B mov [esp+0x10], esp
            c.ecx = c.esp;  // 0073881F mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738821 add eax, 0x04
            Push(c, 0x72EB10u);  // 00738824 push 0x72EB10
            goto loc_00738B5A;  // 00738829 jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 0073882E push ecx
        W32(c.esp + 0x10u, c.esp);  // 0073882F mov [esp+0x10], esp
        c.ecx = c.esp;  // 00738833 mov ecx, esp
        c.eax = 0u;  // 00738835 xor eax, eax
        Push(c, 0x72EB10u);  // 00738837 push 0x72EB10
        goto loc_00738B5A;  // 0073883C jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 00738841 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00738845 push 0x7F4CCC
    Push(c, c.ecx);  // 0073884A push ecx
    CallAt(c, 0x0011A6B0, 0x00738850);  // 0073884B call 0x0011A6B0
    Push(c, 0x81DD94u);  // 00738850 push 0x81DD94
    Push(c, c.eax);  // 00738855 push eax
    W32(c.esp + 0x2Cu, 0x5u);  // 00738856 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D7C0, 0x00738863);  // 0073885E call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00738863 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00738866 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0073886A mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 0073886C mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00738875);  // 00738870 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00738877 jz 0x007388B6
        c.edx = R32(0x921FDCu);  // 00738879 mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 0073887F mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 00738886 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 0073888D jz 0x007388A3
            Push(c, c.ecx);  // 0073888F push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738890 mov [esp+0x10], esp
            c.ecx = c.esp;  // 00738894 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738896 add eax, 0x04
            Push(c, 0x72D990u);  // 00738899 push 0x72D990
            goto loc_00738B5A;  // 0073889E jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 007388A3 push ecx
        W32(c.esp + 0x10u, c.esp);  // 007388A4 mov [esp+0x10], esp
        c.ecx = c.esp;  // 007388A8 mov ecx, esp
        c.eax = 0u;  // 007388AA xor eax, eax
        Push(c, 0x72D990u);  // 007388AC push 0x72D990
        goto loc_00738B5A;  // 007388B1 jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 007388B6 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 007388BA push 0x7F4CCC
    Push(c, c.ecx);  // 007388BF push ecx
    CallAt(c, 0x0011A6B0, 0x007388C5);  // 007388C0 call 0x0011A6B0
    Push(c, 0x81DD84u);  // 007388C5 push 0x81DD84
    Push(c, c.eax);  // 007388CA push eax
    W32(c.esp + 0x2Cu, 0x6u);  // 007388CB mov dword ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D7C0, 0x007388D8);  // 007388D3 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007388D8 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 007388DB lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007388DF mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 007388E1 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x007388EA);  // 007388E5 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 007388EC jz 0x0073892B
        c.edx = R32(0x921FDCu);  // 007388EE mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 007388F4 mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 007388FB mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738902 jz 0x00738918
            Push(c, c.ecx);  // 00738904 push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738905 mov [esp+0x10], esp
            c.ecx = c.esp;  // 00738909 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0073890B add eax, 0x04
            Push(c, 0x72BA90u);  // 0073890E push 0x72BA90
            goto loc_00738B5A;  // 00738913 jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 00738918 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00738919 mov [esp+0x10], esp
        c.ecx = c.esp;  // 0073891D mov ecx, esp
        c.eax = 0u;  // 0073891F xor eax, eax
        Push(c, 0x72BA90u);  // 00738921 push 0x72BA90
        goto loc_00738B5A;  // 00738926 jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 0073892B lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0073892F push 0x7F4CCC
    Push(c, c.ecx);  // 00738934 push ecx
    CallAt(c, 0x0011A6B0, 0x0073893A);  // 00738935 call 0x0011A6B0
    Push(c, 0x81DD7Cu);  // 0073893A push 0x81DD7C
    Push(c, c.eax);  // 0073893F push eax
    W32(c.esp + 0x2Cu, 0x7u);  // 00738940 mov dword ptr [esp+0x2C], 0x07
    CallAt(c, 0x0011D7C0, 0x0073894D);  // 00738948 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0073894D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00738950 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00738954 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 00738956 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0073895F);  // 0073895A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00738961 jz 0x007389A0
        c.edx = R32(0x921FDCu);  // 00738963 mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 00738969 mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 00738970 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738977 jz 0x0073898D
            Push(c, c.ecx);  // 00738979 push ecx
            W32(c.esp + 0x10u, c.esp);  // 0073897A mov [esp+0x10], esp
            c.ecx = c.esp;  // 0073897E mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738980 add eax, 0x04
            Push(c, 0x72B220u);  // 00738983 push 0x72B220
            goto loc_00738B5A;  // 00738988 jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 0073898D push ecx
        W32(c.esp + 0x10u, c.esp);  // 0073898E mov [esp+0x10], esp
        c.ecx = c.esp;  // 00738992 mov ecx, esp
        c.eax = 0u;  // 00738994 xor eax, eax
        Push(c, 0x72B220u);  // 00738996 push 0x72B220
        goto loc_00738B5A;  // 0073899B jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 007389A0 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 007389A4 push 0x7F4CCC
    Push(c, c.ecx);  // 007389A9 push ecx
    CallAt(c, 0x0011A6B0, 0x007389AF);  // 007389AA call 0x0011A6B0
    Push(c, 0x8078B8u);  // 007389AF push 0x8078B8
    Push(c, c.eax);  // 007389B4 push eax
    W32(c.esp + 0x2Cu, 0x8u);  // 007389B5 mov dword ptr [esp+0x2C], 0x08
    CallAt(c, 0x0011D7C0, 0x007389C2);  // 007389BD call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007389C2 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 007389C5 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007389C9 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 007389CB mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x007389D4);  // 007389CF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 007389D6 jz 0x00738A15
        c.edx = R32(0x921FDCu);  // 007389D8 mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 007389DE mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 007389E5 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 007389EC jz 0x00738A02
            Push(c, c.ecx);  // 007389EE push ecx
            W32(c.esp + 0x10u, c.esp);  // 007389EF mov [esp+0x10], esp
            c.ecx = c.esp;  // 007389F3 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 007389F5 add eax, 0x04
            Push(c, 0x729B90u);  // 007389F8 push 0x729B90
            goto loc_00738B5A;  // 007389FD jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 00738A02 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00738A03 mov [esp+0x10], esp
        c.ecx = c.esp;  // 00738A07 mov ecx, esp
        c.eax = 0u;  // 00738A09 xor eax, eax
        Push(c, 0x729B90u);  // 00738A0B push 0x729B90
        goto loc_00738B5A;  // 00738A10 jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 00738A15 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00738A19 push 0x7F4CCC
    Push(c, c.ecx);  // 00738A1E push ecx
    CallAt(c, 0x0011A6B0, 0x00738A24);  // 00738A1F call 0x0011A6B0
    Push(c, 0x81DD78u);  // 00738A24 push 0x81DD78
    Push(c, c.eax);  // 00738A29 push eax
    W32(c.esp + 0x2Cu, 0x9u);  // 00738A2A mov dword ptr [esp+0x2C], 0x09
    CallAt(c, 0x0011D7C0, 0x00738A37);  // 00738A32 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00738A37 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00738A3A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00738A3E mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 00738A40 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00738A49);  // 00738A44 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00738A4B jz 0x00738A8A
        c.edx = R32(0x921FDCu);  // 00738A4D mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 00738A53 mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 00738A5A mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738A61 jz 0x00738A77
            Push(c, c.ecx);  // 00738A63 push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738A64 mov [esp+0x10], esp
            c.ecx = c.esp;  // 00738A68 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738A6A add eax, 0x04
            Push(c, 0x727650u);  // 00738A6D push 0x727650
            goto loc_00738B5A;  // 00738A72 jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 00738A77 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00738A78 mov [esp+0x10], esp
        c.ecx = c.esp;  // 00738A7C mov ecx, esp
        c.eax = 0u;  // 00738A7E xor eax, eax
        Push(c, 0x727650u);  // 00738A80 push 0x727650
        goto loc_00738B5A;  // 00738A85 jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 00738A8A lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00738A8E push 0x7F4CCC
    Push(c, c.ecx);  // 00738A93 push ecx
    CallAt(c, 0x0011A6B0, 0x00738A99);  // 00738A94 call 0x0011A6B0
    Push(c, 0x81DD6Cu);  // 00738A99 push 0x81DD6C
    Push(c, c.eax);  // 00738A9E push eax
    W32(c.esp + 0x2Cu, 0xAu);  // 00738A9F mov dword ptr [esp+0x2C], 0x0A
    CallAt(c, 0x0011D7C0, 0x00738AAC);  // 00738AA7 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00738AAC add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00738AAF lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00738AB3 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 00738AB5 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00738ABE);  // 00738AB9 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00738AC0 jz 0x00738AF9
        c.edx = R32(0x921FDCu);  // 00738AC2 mov edx, [0x00921FDC]
        W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 00738AC8 mov byte ptr [edx+0xA9C], 0x01
        c.eax = R32(0x921FDCu);  // 00738ACF mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738AD6 jz 0x00738AE9
            Push(c, c.ecx);  // 00738AD8 push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738AD9 mov [esp+0x10], esp
            c.ecx = c.esp;  // 00738ADD mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738ADF add eax, 0x04
            Push(c, 0x724A30u);  // 00738AE2 push 0x724A30
            goto loc_00738B5A;  // 00738AE7 jmp 0x00738B5A
        }
        Push(c, c.ecx);  // 00738AE9 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00738AEA mov [esp+0x10], esp
        c.ecx = c.esp;  // 00738AEE mov ecx, esp
        c.eax = 0u;  // 00738AF0 xor eax, eax
        Push(c, 0x724A30u);  // 00738AF2 push 0x724A30
        goto loc_00738B5A;  // 00738AF7 jmp 0x00738B5A
    }
    c.ecx = c.esp + 0xCu;  // 00738AF9 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00738AFD push 0x7F4CCC
    Push(c, c.ecx);  // 00738B02 push ecx
    CallAt(c, 0x0011A6B0, 0x00738B08);  // 00738B03 call 0x0011A6B0
    Push(c, 0x81DD64u);  // 00738B08 push 0x81DD64
    Push(c, c.eax);  // 00738B0D push eax
    W32(c.esp + 0x2Cu, 0xBu);  // 00738B0E mov dword ptr [esp+0x2C], 0x0B
    CallAt(c, 0x0011D7C0, 0x00738B1B);  // 00738B16 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00738B1B add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00738B1E lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00738B22 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 00738B24 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00738B2D);  // 00738B28 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00738B6E;  // 00738B2F jz 0x00738B6E
    c.edx = R32(0x921FDCu);  // 00738B31 mov edx, [0x00921FDC]
    W8(c.edx + 0xA9Cu, uint8_t(0x1u));  // 00738B37 mov byte ptr [edx+0xA9C], 0x01
    c.eax = R32(0x921FDCu);  // 00738B3E mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00738B45 jz 0x00738B4C
        c.eax = c.eax + 0x4u;  // 00738B47 add eax, 0x04
        goto loc_00738B4E;  // 00738B4A jmp 0x00738B4E
    }
    c.eax = 0u;  // 00738B4C xor eax, eax
loc_00738B4E:
    Push(c, c.ecx);  // 00738B4E push ecx
    W32(c.esp + 0x10u, c.esp);  // 00738B4F mov [esp+0x10], esp
    c.ecx = c.esp;  // 00738B53 mov ecx, esp
    Push(c, 0x705CD0u);  // 00738B55 push 0x705CD0
loc_00738B5A:
    c.eax = R32(c.eax);  // 00738B5A mov eax, [eax]
    Push(c, 0x0u);  // 00738B5C push 0x00
    Push(c, 0x0u);  // 00738B5E push 0x00
    Push(c, 0x0u);  // 00738B60 push 0x00
    Push(c, 0x0u);  // 00738B62 push 0x00
    W32(c.ecx, c.eax);  // 00738B64 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00738B6B);  // 00738B66 call 0x0011A910
loc_00738B6B:
    c.esp = c.esp + 0x18u;  // 00738B6B add esp, 0x18
loc_00738B6E:
    c.eax = R32(0x921FDCu);  // 00738B6E mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA9Cu)));  // 00738B73 mov cl, byte ptr [eax+0xA9C]
    if ((c.ecx & 0xFF) != 0) {  // 00738B7B jz 0x00738B84
        W8(c.eax + 0x260u, uint8_t(0x1u));  // 00738B7D mov byte ptr [eax+0x260], 0x01
    }
    c.ecx = c.esp + 0x10u;  // 00738B84 lea ecx, [esp+0x10]
    Push(c, 0x81D03Cu);  // 00738B88 push 0x81D03C
    Push(c, c.ecx);  // 00738B8D push ecx
    CallAt(c, 0x0011A6B0, 0x00738B93);  // 00738B8E call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00738B93 push 0x82DFEB
    Push(c, c.eax);  // 00738B98 push eax
    W32(c.esp + 0x2Cu, 0xCu);  // 00738B99 mov dword ptr [esp+0x2C], 0x0C
    CallAt(c, 0x0011D7C0, 0x00738BA6);  // 00738BA1 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00738BA6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00738BA9 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00738BAD mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 00738BAF mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00738BB8);  // 00738BB3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00738BBA jz 0x00738BCF
        Push(c, 0x82E098u);  // 00738BBC push 0x82E098
        Push(c, 0x81D03Cu);  // 00738BC1 push 0x81D03C
        CallAt(c, R32(0x9222E4u), 0x00738BCC);  // 00738BC6 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00738BCC add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x14u);  // 00738BCF mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00738BD3 pop edi
    c.esi = Pop(c);  // 00738BD4 pop esi
    W32(c.fs_base, c.ecx);  // 00738BD5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00738BDC pop ebx
    c.esp = c.esp + 0x14u;  // 00738BDD add esp, 0x14
    return Ret(c);  // 00738BE0 ret
}

// BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_708A60_MONS1 (00708A60): a piece of BroLvl_kasserine_pass_SetupEvent9Drones (+0x740); calls ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill, HashMap_Index_PROLOGUE_13; the script interface's 0x922BA0, 0x922B20, 0x9224C0; a loop; an SEH frame (the same code as BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_51BEF0, 0x0051BEF0, of KASSPASS)
void BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_708A60_MONS1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00708A60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00708A66 push 0xFFFFFFFF
    Push(c, 0x3629FEu);  // 00708A68 push 0x3629FE
    Push(c, c.eax);  // 00708A6D push eax
    c.eax = R32(c.esp + 0x14u);  // 00708A6E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00708A72 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 00708A79 sub esp, 0x84
    ua = c.eax; ub = 0x1u;
    Push(c, c.ebx);  // 00708A82 push ebx
    Push(c, c.ebp);  // 00708A83 push ebp
    Push(c, c.esi);  // 00708A84 push esi
    Push(c, c.edi);  // 00708A85 push edi
    if (ua != ub) goto loc_00708BA3;  // 00708A86 jnz 0x00708BA3
    c.esi = R32(c.esp + 0xA4u);  // 00708A8C mov esi, [esp+0xA4]
    W32(c.esp + 0x18u, 0x41980071u);  // 00708A93 mov dword ptr [esp+0x18], 0x41980071
    c.ebp = 0x54E3B2B6u;  // 00708A9B mov ebp, 0x54E3B2B6
loc_00708AA0:
    c.eax = c.esp + 0x14u;  // 00708AA0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00708AA4 push eax
    c.ecx = c.esp + 0xA8u;  // 00708AA5 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x00708AB1);  // 00708AAC call 0x0011A170
    Push(c, c.eax);  // 00708AB1 push eax
    c.ecx = c.esp + 0x44u;  // 00708AB2 lea ecx, [esp+0x44]
    c.ebx = 0u;  // 00708AB6 xor ebx, ebx
    Push(c, c.ecx);  // 00708AB8 push ecx
    W32(c.esp + 0xA4u, c.ebx);  // 00708AB9 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D8B0, 0x00708AC5);  // 00708AC0 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708AC5 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00708ACB add esp, 0x08
    Push(c, c.eax);  // 00708ACE push eax
    c.ecx = c.ecx + 0x19Cu;  // 00708ACF add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00708ADA);  // 00708AD5 call 0x004641E0
    c.edi = c.eax;  // 00708ADA mov edi, eax
    c.edx = c.esp + 0x18u;  // 00708ADC lea edx, [esp+0x18]
    Push(c, c.edx);  // 00708AE0 push edx
    c.eax = c.esp + 0x14u;  // 00708AE1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00708AE5 push eax
    c.ecx = c.edi;  // 00708AE6 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00708AED);  // 00708AE8 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00708AED mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00708AF0 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00708AF6 jnz 0x00708B1B
        c.ecx = c.esp + 0x1Cu;  // 00708AF8 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00708AFC push ecx
        c.edx = c.esp + 0x48u;  // 00708AFD lea edx, [esp+0x48]
        Push(c, c.edx);  // 00708B01 push edx
        c.ecx = c.edi;  // 00708B02 mov ecx, edi
        W32(c.esp + 0x24u, 0x41980071u);  // 00708B04 mov dword ptr [esp+0x24], 0x41980071
        W32(c.esp + 0x28u, c.ebx);  // 00708B0C mov [esp+0x28], ebx
        CallAt(c, 0x004608A0, 0x00708B15);  // 00708B10 call 0x004608A0
        c.eax = R32(c.eax);  // 00708B15 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 00708B17 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 00708B1B mov edi, [eax+0x0C]
    c.eax = c.esp + 0x70u;  // 00708B1E lea eax, [esp+0x70]
    Push(c, c.esi);  // 00708B22 push esi
    Push(c, c.eax);  // 00708B23 push eax
    CallAt(c, R32(0x922BA0u), 0x00708B2A);  // 00708B24 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00708B2A mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00708B2C mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00708B30 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00708B33 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00708B37 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 00708B3A lea ecx, [esp+0x6C]
    Push(c, c.esi);  // 00708B3E push esi
    Push(c, c.ecx);  // 00708B3F push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 00708B40 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x00708B4A);  // 00708B44 call [0x00922B20]
    c.edx = R32(c.eax);  // 00708B4A mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00708B4C mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00708B50 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00708B53 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00708B57 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00708B5A push edi
    c.eax = c.esp + 0x38u;  // 00708B5B lea eax, [esp+0x38]
    Push(c, c.eax);  // 00708B5F push eax
    c.ecx = c.esp + 0x4Cu;  // 00708B60 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00708B64 push ecx
    Push(c, 0x54E3B2B6u);  // 00708B65 push 0x54E3B2B6
    Push(c, c.esi);  // 00708B6A push esi
    W32(c.esp + 0x60u, c.edx);  // 00708B6B mov [esp+0x60], edx
    CallAt(c, R32(0x9224C0u), 0x00708B75);  // 00708B6F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00708B75 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00708B78 lea ecx, [esp+0x14]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 00708B7C mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00708B8C);  // 00708B87 call 0x0011D640
    Push(c, c.ebp);  // 00708B8C push ebp
    Push(c, c.ecx);  // 00708B8D push ecx
    c.eax = c.esp;  // 00708B8E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00708B90 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00708B94 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00708B9B);  // 00708B96 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00708B9B add esp, 0x08
    goto loc_00708AA0;  // 00708B9E jmp 0x00708AA0
loc_00708BA3:
    if (c.eax != 0x2u) goto loc_00708CC6;  // 00708BA6 jnz 0x00708CC6
    c.esi = R32(c.esp + 0xA4u);  // 00708BAC mov esi, [esp+0xA4]
    c.ebx = 0x6E82942Fu;  // 00708BB3 mov ebx, 0x6E82942F
    W32(c.esp + 0x14u, c.ebx);  // 00708BB8 mov [esp+0x14], ebx
    c.ebp = 0x54E3B2B6u;  // 00708BBC mov ebp, 0x54E3B2B6
loc_00708BC1:
    c.edx = c.esp + 0x18u;  // 00708BC1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00708BC5 push edx
    c.ecx = c.esp + 0xA8u;  // 00708BC6 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x00708BD2);  // 00708BCD call 0x0011A170
    Push(c, c.eax);  // 00708BD2 push eax
    c.eax = c.esp + 0x34u;  // 00708BD3 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00708BD7 push eax
    W32(c.esp + 0xA4u, 0x1u);  // 00708BD8 mov dword ptr [esp+0xA4], 0x01
    CallAt(c, 0x0011D8B0, 0x00708BE8);  // 00708BE3 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708BE8 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00708BEE add esp, 0x08
    Push(c, c.eax);  // 00708BF1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00708BF2 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00708BFD);  // 00708BF8 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 00708BFD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00708C01 push ecx
    c.edi = c.eax;  // 00708C02 mov edi, eax
    c.edx = c.esp + 0x14u;  // 00708C04 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00708C08 push edx
    c.ecx = c.edi;  // 00708C09 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00708C10);  // 00708C0B call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00708C10 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00708C13 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00708C19 jnz 0x00708C3E
        c.eax = c.esp + 0x1Cu;  // 00708C1B lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00708C1F push eax
        c.ecx = c.esp + 0x48u;  // 00708C20 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00708C24 push ecx
        c.ecx = c.edi;  // 00708C25 mov ecx, edi
        W32(c.esp + 0x24u, c.ebx);  // 00708C27 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, 0x0u);  // 00708C2B mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x00708C38);  // 00708C33 call 0x004608A0
        c.eax = R32(c.eax);  // 00708C38 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 00708C3A mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 00708C3E mov edi, [eax+0x0C]
    c.edx = c.esp + 0x64u;  // 00708C41 lea edx, [esp+0x64]
    Push(c, c.esi);  // 00708C45 push esi
    Push(c, c.edx);  // 00708C46 push edx
    CallAt(c, R32(0x922BA0u), 0x00708C4D);  // 00708C47 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00708C4D mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00708C4F mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00708C53 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00708C56 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00708C5A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 00708C5D lea ecx, [esp+0x78]
    Push(c, c.esi);  // 00708C61 push esi
    Push(c, c.ecx);  // 00708C62 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 00708C63 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x00708C6D);  // 00708C67 call [0x00922B20]
    c.edx = R32(c.eax);  // 00708C6D mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00708C6F mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00708C73 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00708C76 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00708C7A mov edx, [eax+0x08]
    Push(c, c.edi);  // 00708C7D push edi
    c.eax = c.esp + 0x48u;  // 00708C7E lea eax, [esp+0x48]
    Push(c, c.eax);  // 00708C82 push eax
    c.ecx = c.esp + 0x3Cu;  // 00708C83 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00708C87 push ecx
    Push(c, 0x54E3B2B6u);  // 00708C88 push 0x54E3B2B6
    Push(c, c.esi);  // 00708C8D push esi
    W32(c.esp + 0x50u, c.edx);  // 00708C8E mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x00708C98);  // 00708C92 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00708C98 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00708C9B lea ecx, [esp+0x18]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 00708C9F mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00708CAF);  // 00708CAA call 0x0011D640
    Push(c, c.ebp);  // 00708CAF push ebp
    Push(c, c.ecx);  // 00708CB0 push ecx
    c.eax = c.esp;  // 00708CB1 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00708CB3 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00708CB7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00708CBE);  // 00708CB9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00708CBE add esp, 0x08
    goto loc_00708BC1;  // 00708CC1 jmp 0x00708BC1
loc_00708CC6:
    c.ebp = 0x3u;  // 00708CC6 mov ebp, 0x03
    if (c.eax != c.ebp) goto loc_00708DF5;  // 00708CCD jnz 0x00708DF5
    c.esi = R32(c.esp + 0xA4u);  // 00708CD3 mov esi, [esp+0xA4]
    c.ebx = 0x41980071u;  // 00708CDA mov ebx, 0x41980071
    W32(c.esp + 0x14u, c.ebx);  // 00708CDF mov [esp+0x14], ebx
    c.ebp = 0x54E3B2B6u;  // 00708CE3 mov ebp, 0x54E3B2B6
    goto loc_00708CF0;  // 00708CE8 jmp 0x00708CF0
loc_00708CF0:
    c.edx = c.esp + 0x18u;  // 00708CF0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00708CF4 push edx
    c.ecx = c.esp + 0xA8u;  // 00708CF5 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x00708D01);  // 00708CFC call 0x0011A170
    Push(c, c.eax);  // 00708D01 push eax
    c.eax = c.esp + 0x34u;  // 00708D02 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00708D06 push eax
    W32(c.esp + 0xA4u, 0x2u);  // 00708D07 mov dword ptr [esp+0xA4], 0x02
    CallAt(c, 0x0011D8B0, 0x00708D17);  // 00708D12 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708D17 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00708D1D add esp, 0x08
    Push(c, c.eax);  // 00708D20 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00708D21 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00708D2C);  // 00708D27 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 00708D2C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00708D30 push ecx
    c.edi = c.eax;  // 00708D31 mov edi, eax
    c.edx = c.esp + 0x14u;  // 00708D33 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00708D37 push edx
    c.ecx = c.edi;  // 00708D38 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00708D3F);  // 00708D3A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00708D3F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00708D42 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00708D48 jnz 0x00708D6D
        c.eax = c.esp + 0x1Cu;  // 00708D4A lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00708D4E push eax
        c.ecx = c.esp + 0x48u;  // 00708D4F lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00708D53 push ecx
        c.ecx = c.edi;  // 00708D54 mov ecx, edi
        W32(c.esp + 0x24u, c.ebx);  // 00708D56 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, 0x0u);  // 00708D5A mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x00708D67);  // 00708D62 call 0x004608A0
        c.eax = R32(c.eax);  // 00708D67 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 00708D69 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 00708D6D mov edi, [eax+0x0C]
    c.edx = c.esp + 0x64u;  // 00708D70 lea edx, [esp+0x64]
    Push(c, c.esi);  // 00708D74 push esi
    Push(c, c.edx);  // 00708D75 push edx
    CallAt(c, R32(0x922BA0u), 0x00708D7C);  // 00708D76 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00708D7C mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00708D7E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00708D82 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00708D85 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00708D89 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 00708D8C lea ecx, [esp+0x78]
    Push(c, c.esi);  // 00708D90 push esi
    Push(c, c.ecx);  // 00708D91 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 00708D92 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x00708D9C);  // 00708D96 call [0x00922B20]
    c.edx = R32(c.eax);  // 00708D9C mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00708D9E mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00708DA2 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00708DA5 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00708DA9 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00708DAC push edi
    c.eax = c.esp + 0x48u;  // 00708DAD lea eax, [esp+0x48]
    Push(c, c.eax);  // 00708DB1 push eax
    c.ecx = c.esp + 0x3Cu;  // 00708DB2 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00708DB6 push ecx
    Push(c, 0x54E3B2B6u);  // 00708DB7 push 0x54E3B2B6
    Push(c, c.esi);  // 00708DBC push esi
    W32(c.esp + 0x50u, c.edx);  // 00708DBD mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x00708DC7);  // 00708DC1 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00708DC7 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00708DCA lea ecx, [esp+0x18]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 00708DCE mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00708DDE);  // 00708DD9 call 0x0011D640
    Push(c, c.ebp);  // 00708DDE push ebp
    Push(c, c.ecx);  // 00708DDF push ecx
    c.eax = c.esp;  // 00708DE0 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00708DE2 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00708DE6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00708DED);  // 00708DE8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00708DED add esp, 0x08
    goto loc_00708CF0;  // 00708DF0 jmp 0x00708CF0
loc_00708DF5:
    if (c.eax != 0x4u) goto loc_00708EE3;  // 00708DF8 jnz 0x00708EE3
    c.esi = R32(c.esp + 0xA4u);  // 00708DFE mov esi, [esp+0xA4]
    W32(c.esp + 0x14u, 0x6E82942Fu);  // 00708E05 mov dword ptr [esp+0x14], 0x6E82942F
    c.ebx = 0x54E3B2B6u;  // 00708E0D mov ebx, 0x54E3B2B6
loc_00708E12:
    c.edx = c.esp + 0x10u;  // 00708E12 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00708E16 push edx
    c.ecx = c.esp + 0xA8u;  // 00708E17 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x00708E23);  // 00708E1E call 0x0011A170
    c.ecx = c.esp + 0x14u;  // 00708E23 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00708E27 push ecx
    Push(c, c.eax);  // 00708E28 push eax
    c.edx = c.esp + 0x24u;  // 00708E29 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00708E2D push edx
    W32(c.esp + 0xA8u, c.ebp);  // 00708E2E mov [esp+0xA8], ebp
    CallAt(c, 0x0011D8B0, 0x00708E3A);  // 00708E35 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708E3A mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00708E40 add esp, 0x08
    Push(c, c.eax);  // 00708E43 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00708E44 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00708E4F);  // 00708E4A call 0x004641E0
    c.ecx = c.eax;  // 00708E4F mov ecx, eax
    CallAt(c, 0x00461030, 0x00708E56);  // 00708E51 call 0x00461030
    c.edi = R32(c.eax);  // 00708E56 mov edi, [eax]
    c.eax = c.esp + 0x7Cu;  // 00708E58 lea eax, [esp+0x7C]
    Push(c, c.esi);  // 00708E5C push esi
    Push(c, c.eax);  // 00708E5D push eax
    CallAt(c, R32(0x922BA0u), 0x00708E64);  // 00708E5E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00708E64 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00708E66 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00708E6A mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 00708E6D mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 00708E71 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x90u;  // 00708E74 lea ecx, [esp+0x90]
    Push(c, c.esi);  // 00708E7B push esi
    Push(c, c.ecx);  // 00708E7C push ecx
    W32(c.esp + 0x64u, c.eax);  // 00708E7D mov [esp+0x64], eax
    CallAt(c, R32(0x922B20u), 0x00708E87);  // 00708E81 call [0x00922B20]
    c.edx = R32(c.eax);  // 00708E87 mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 00708E89 mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 00708E8D mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 00708E90 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00708E94 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00708E97 push edi
    c.eax = c.esp + 0x60u;  // 00708E98 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00708E9C push eax
    c.ecx = c.esp + 0x70u;  // 00708E9D lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00708EA1 push ecx
    Push(c, 0x54E3B2B6u);  // 00708EA2 push 0x54E3B2B6
    Push(c, c.esi);  // 00708EA7 push esi
    W32(c.esp + 0x84u, c.edx);  // 00708EA8 mov [esp+0x84], edx
    CallAt(c, R32(0x9224C0u), 0x00708EB5);  // 00708EAF call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00708EB5 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00708EB8 lea ecx, [esp+0x10]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 00708EBC mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00708ECC);  // 00708EC7 call 0x0011D640
    Push(c, c.ebx);  // 00708ECC push ebx
    Push(c, c.ecx);  // 00708ECD push ecx
    c.eax = c.esp;  // 00708ECE mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00708ED0 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00708ED4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00708EDB);  // 00708ED6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00708EDB add esp, 0x08
    goto loc_00708E12;  // 00708EDE jmp 0x00708E12
loc_00708EE3:
    c.ecx = R32(c.esp + 0x94u);  // 00708EE3 mov ecx, [esp+0x94]
    c.edi = Pop(c);  // 00708EEA pop edi
    c.esi = Pop(c);  // 00708EEB pop esi
    c.ebp = Pop(c);  // 00708EEC pop ebp
    W32(c.fs_base, c.ecx);  // 00708EED mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00708EF4 pop ebx
    c.esp = c.esp + 0x90u;  // 00708EF5 add esp, 0x90
    return Ret(c);  // 00708EFB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006E31C0) { decomp::BroLvl_mons1_Event5Battle2P47Flybys_Wait_6E31C0(ctx); }
DECOMP_FUNC(006F3730) { decomp::BroLvl_mons1_FlakDeath_WaitFramesLoop_6F3730(ctx); }
DECOMP_FUNC(006F5BD0) { decomp::BroLvl_mons1_WaitLoop_6F5BD0(ctx); }
DECOMP_FUNC(006F9720) { decomp::BroLvl_mons1_KickOpenFence_WaitNotify_6F9720(ctx); }
DECOMP_FUNC(006F9B40) { decomp::BroLvl_mons1_KickOpenDoor_WaitNotify_6F9B40(ctx); }
DECOMP_FUNC(006FD4F0) { decomp::BroLvl_mons1_Event5MillBackDoor_WaitTillLoop_6FD4F0(ctx); }
DECOMP_FUNC(0071B390) { decomp::BroLvl_mons1_Event1MillingDrones_WaitNotify_71B390(ctx); }
DECOMP_FUNC(0071BDD0) { decomp::BroLvl_mons1_Truck2Driver_Wait_71BDD0(ctx); }
DECOMP_FUNC(007223A0) { decomp::BroLvl_mons1_IntroPlayerLinkMove_WaitNotifyLoop_7223A0(ctx); }
DECOMP_FUNC(00723270) { decomp::BroLvl_mons1_Event4JeepPanzerfaust_Wait_723270(ctx); }
DECOMP_FUNC(00726A00) { decomp::BroLvl_mons1_Event3AiTrig3_WaitNotifyLoop_726A00(ctx); }
DECOMP_FUNC(0072AD00) { decomp::BroLvl_mons1_Event6Briefing_WaitFrames_72AD00(ctx); }
DECOMP_FUNC(0072CC20) { decomp::BroLvl_mons1_MillWave1Trucks_WaitTillLoop_72CC20(ctx); }
DECOMP_FUNC(0072F630) { decomp::BroLvl_mons1_SkipToEvent5MortarRun_WaitOnObject_72F630(ctx); }
DECOMP_FUNC(00735920) { decomp::BroLvl_mons1_SpawnVehicleByType_WaitLoop_735920(ctx); }
DECOMP_FUNC(007385B0) { decomp::BroLvl_mons1_HandleSkipto_Wait_7385B0(ctx); }
DECOMP_FUNC(00708A60) { decomp::BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_708A60_MONS1(ctx); }
