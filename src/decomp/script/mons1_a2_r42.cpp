// script / MONS1 mission section, agent 2 round 42: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_PlaySoundWithNotify_WaitTill_MON_E11L01_HAW_SoundsLike (006D50E0): calls the script interface's GScr_PlaySoundWithNotify ("MON_E11L01_HAW_SoundsLike"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event11_near88_1"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E11L02_HAW_GetASatche"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event11_near88_2"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E11L03_HAW_YouKnowWha"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E11L04_KEL_ThroughHer"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event11_near88_3"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E11L05_HAW_TakeOutTha"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event11_near88_4"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E11L10_BLO_BlowThatLa"), Scr_HashName ("objective 11_4 complete"), Scr_WaitTill (2 times), the script interface's GScr_PlaySoundWithNotify, Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("MON_E11L09_KEL_OhChristWh"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_mons1_PlaySoundWithNotify_WaitTill_MON_E11L01_HAW_SoundsLike(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D50E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006D50E6 push 0xFFFFFFFF
    Push(c, 0x35FA8Bu);  // 006D50E8 push 0x35FA8B
    Push(c, c.eax);  // 006D50ED push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 006D50EE mov al, byte ptr [esp+0x14]
    W32(c.fs_base, c.esp);  // 006D50F2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D50F9 sub esp, 0x08
    Push(c, c.esi);  // 006D50FC push esi
    c.esi = c.esi | 0xFFFFFFFFu;  // 006D50FD or esi, 0xFFFFFFFF
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 006D5102 push edi
    if (ua != 0) goto loc_006D5411;  // 006D5103 jnz 0x006D5411
    Push(c, 0x819E94u);  // 006D5109 push 0x819E94
    c.ecx = c.esp + 0x28u;  // 006D510E lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D5117);  // 006D5112 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D5117 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006D511C mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006D5122 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D5124 push 0xCBB3B1A5
    c.ecx = c.esp + 0x2Cu;  // 006D5129 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006D512D push ecx
    Push(c, c.eax);  // 006D512E push eax
    W32(c.esp + 0x28u, 0x0u);  // 006D512F mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x006D513D);  // 006D5137 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D513D add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006D5140 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.esi);  // 006D5144 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D514D);  // 006D5148 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D514D mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D5153 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D5158 push eax
    Push(c, c.ecx);  // 006D5159 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006D515A mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006D5160 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D5162 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006D5166 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D516D);  // 006D5168 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D516D add esp, 0x08
    Push(c, 0x819E80u);  // 006D5170 push 0x819E80
    c.ecx = c.esp + 0x28u;  // 006D5175 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D517E);  // 006D5179 call 0x0011EB50
    Push(c, 0x0u);  // 006D517E push 0x00
    Push(c, 0x0u);  // 006D5180 push 0x00
    Push(c, 0x0u);  // 006D5182 push 0x00
    c.edx = c.esp + 0x30u;  // 006D5184 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 006D5188 push 0xD786B4C
    Push(c, c.edx);  // 006D518D push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 006D518E mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006D519C);  // 006D5196 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D519C add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006D519F lea ecx, [esp+0x24]
    c.edi = c.eax;  // 006D51A3 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 006D51A5 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D51AE);  // 006D51A9 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006D51AE mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006D51B3 push eax
    Push(c, c.ecx);  // 006D51B4 push ecx
    c.eax = c.esp;  // 006D51B5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D51B7 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 006D51BB mov [eax], edi
    CallAt(c, 0x0011E570, 0x006D51C2);  // 006D51BD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D51C2 add esp, 0x08
    Push(c, 0x819E64u);  // 006D51C5 push 0x819E64
    c.ecx = c.esp + 0x28u;  // 006D51CA lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D51D3);  // 006D51CE call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D51D3 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006D51D8 mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006D51DE push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D51E0 push 0xCBB3B1A5
    c.ecx = c.esp + 0x2Cu;  // 006D51E5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006D51E9 push ecx
    Push(c, c.eax);  // 006D51EA push eax
    W32(c.esp + 0x28u, 0x2u);  // 006D51EB mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x92220Cu), 0x006D51F9);  // 006D51F3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D51F9 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006D51FC lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.esi);  // 006D5200 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D5209);  // 006D5204 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D5209 mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D520F mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D5214 push eax
    Push(c, c.ecx);  // 006D5215 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006D5216 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006D521C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D521E mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006D5222 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D5229);  // 006D5224 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D5229 add esp, 0x08
    Push(c, 0x819E50u);  // 006D522C push 0x819E50
    c.ecx = c.esp + 0x28u;  // 006D5231 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D523A);  // 006D5235 call 0x0011EB50
    Push(c, 0x0u);  // 006D523A push 0x00
    Push(c, 0x0u);  // 006D523C push 0x00
    Push(c, 0x0u);  // 006D523E push 0x00
    c.edx = c.esp + 0x30u;  // 006D5240 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 006D5244 push 0xD786B4C
    Push(c, c.edx);  // 006D5249 push edx
    W32(c.esp + 0x2Cu, 0x3u);  // 006D524A mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006D5258);  // 006D5252 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5258 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006D525B lea ecx, [esp+0x24]
    c.edi = c.eax;  // 006D525F mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 006D5261 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D526A);  // 006D5265 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006D526A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006D526F push eax
    Push(c, c.ecx);  // 006D5270 push ecx
    c.eax = c.esp;  // 006D5271 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D5273 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 006D5277 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006D527E);  // 006D5279 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D527E add esp, 0x08
    Push(c, 0x819E34u);  // 006D5281 push 0x819E34
    c.ecx = c.esp + 0x28u;  // 006D5286 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D528F);  // 006D528A call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D528F mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006D5294 mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006D529A push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D529C push 0xCBB3B1A5
    c.ecx = c.esp + 0x2Cu;  // 006D52A1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006D52A5 push ecx
    Push(c, c.eax);  // 006D52A6 push eax
    W32(c.esp + 0x28u, 0x4u);  // 006D52A7 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x92220Cu), 0x006D52B5);  // 006D52AF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D52B5 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006D52B8 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.esi);  // 006D52BC mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D52C5);  // 006D52C0 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006D52C5 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006D52CC jz 0x006D52D3
        c.ecx = c.eax + 0x4u;  // 006D52CE lea ecx, [eax+0x04]
        goto loc_006D52D5;  // 006D52D1 jmp 0x006D52D5
    }
    c.ecx = 0u;  // 006D52D3 xor ecx, ecx
loc_006D52D5:
    c.edx = R32(c.ecx);  // 006D52D5 mov edx, [ecx]
    c.eax = 0x82EC7941u;  // 006D52D7 mov eax, 0x82EC7941
    Push(c, c.eax);  // 006D52DC push eax
    Push(c, c.ecx);  // 006D52DD push ecx
    c.eax = c.esp;  // 006D52DE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D52E0 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 006D52E4 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006D52EB);  // 006D52E6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D52EB add esp, 0x08
    Push(c, 0x819E18u);  // 006D52EE push 0x819E18
    c.ecx = c.esp + 0x28u;  // 006D52F3 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D52FC);  // 006D52F7 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D52FC mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x858u);  // 006D5301 mov eax, [eax+0x858]
    Push(c, 0x0u);  // 006D5307 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D5309 push 0xCBB3B1A5
    c.ecx = c.esp + 0x2Cu;  // 006D530E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006D5312 push ecx
    Push(c, c.eax);  // 006D5313 push eax
    W32(c.esp + 0x28u, 0x5u);  // 006D5314 mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x92220Cu), 0x006D5322);  // 006D531C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D5322 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006D5325 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.esi);  // 006D5329 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D5332);  // 006D532D call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D5332 mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D5338 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D533D push eax
    Push(c, c.ecx);  // 006D533E push ecx
    c.ecx = R32(c.edx + 0x858u);  // 006D533F mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006D5345 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D5347 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006D534B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D5352);  // 006D534D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D5352 add esp, 0x08
    Push(c, 0x819E04u);  // 006D5355 push 0x819E04
    c.ecx = c.esp + 0x28u;  // 006D535A lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D5363);  // 006D535E call 0x0011EB50
    Push(c, 0x0u);  // 006D5363 push 0x00
    Push(c, 0x0u);  // 006D5365 push 0x00
    Push(c, 0x0u);  // 006D5367 push 0x00
    c.edx = c.esp + 0x30u;  // 006D5369 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 006D536D push 0xD786B4C
    Push(c, c.edx);  // 006D5372 push edx
    W32(c.esp + 0x2Cu, 0x6u);  // 006D5373 mov dword ptr [esp+0x2C], 0x06
    CallAt(c, R32(0x9221C4u), 0x006D5381);  // 006D537B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5381 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006D5384 lea ecx, [esp+0x24]
    c.edi = c.eax;  // 006D5388 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 006D538A mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D5393);  // 006D538E call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006D5393 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006D5398 push eax
    Push(c, c.ecx);  // 006D5399 push ecx
    c.eax = c.esp;  // 006D539A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D539C mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 006D53A0 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006D53A7);  // 006D53A2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D53A7 add esp, 0x08
    Push(c, 0x819DE8u);  // 006D53AA push 0x819DE8
    c.ecx = c.esp + 0x28u;  // 006D53AF lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D53B8);  // 006D53B3 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D53B8 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006D53BD mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006D53C3 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D53C5 push 0xCBB3B1A5
    c.ecx = c.esp + 0x2Cu;  // 006D53CA lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006D53CE push ecx
    Push(c, c.eax);  // 006D53CF push eax
    W32(c.esp + 0x28u, 0x7u);  // 006D53D0 mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x92220Cu), 0x006D53DE);  // 006D53D8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D53DE add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006D53E1 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.esi);  // 006D53E5 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D53EE);  // 006D53E9 call 0x0011D640
    c.eax = 0xCBB3B1A5u;  // 006D53EE mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D53F3 push eax
    Push(c, c.ecx);  // 006D53F4 push ecx
    c.edx = R32(0x921FDCu);  // 006D53F5 mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0xA78u);  // 006D53FB mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006D5401 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D5403 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006D5407 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D540E);  // 006D5409 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D540E add esp, 0x08
loc_006D5411:
    Push(c, 0x819DD4u);  // 006D5411 push 0x819DD4
    c.ecx = c.esp + 0x28u;  // 006D5416 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D541F);  // 006D541A call 0x0011EB50
    Push(c, 0x0u);  // 006D541F push 0x00
    Push(c, 0x0u);  // 006D5421 push 0x00
    Push(c, 0x0u);  // 006D5423 push 0x00
    c.edx = c.esp + 0x30u;  // 006D5425 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 006D5429 push 0xD786B4C
    Push(c, c.edx);  // 006D542E push edx
    W32(c.esp + 0x2Cu, 0x8u);  // 006D542F mov dword ptr [esp+0x2C], 0x08
    CallAt(c, R32(0x9221C4u), 0x006D543D);  // 006D5437 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D543D add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006D5440 lea ecx, [esp+0x24]
    c.edi = c.eax;  // 006D5444 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 006D5446 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D544F);  // 006D544A call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006D544F mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006D5454 push eax
    Push(c, c.ecx);  // 006D5455 push ecx
    c.eax = c.esp;  // 006D5456 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D5458 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 006D545C mov [eax], edi
    CallAt(c, 0x0011E570, 0x006D5463);  // 006D545E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D5463 add esp, 0x08
    Push(c, 0x819DB8u);  // 006D5466 push 0x819DB8
    c.ecx = c.esp + 0x28u;  // 006D546B lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D5474);  // 006D546F call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D5474 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9FCu);  // 006D5479 mov eax, [eax+0x9FC]
    Push(c, 0x0u);  // 006D547F push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D5481 push 0xCBB3B1A5
    c.ecx = c.esp + 0x2Cu;  // 006D5486 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006D548A push ecx
    Push(c, c.eax);  // 006D548B push eax
    W32(c.esp + 0x28u, 0x9u);  // 006D548C mov dword ptr [esp+0x28], 0x09
    CallAt(c, R32(0x92220Cu), 0x006D549A);  // 006D5494 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D549A add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006D549D lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.esi);  // 006D54A1 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D54AA);  // 006D54A5 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006D54AA mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006D54B1 jz 0x006D54B8
        c.edi = c.eax + 0x4u;  // 006D54B3 lea edi, [eax+0x04]
        goto loc_006D54BA;  // 006D54B6 jmp 0x006D54BA
    }
    c.edi = 0u;  // 006D54B8 xor edi, edi
loc_006D54BA:
    c.edx = c.esp + 0x24u;  // 006D54BA lea edx, [esp+0x24]
    Push(c, 0x819DA0u);  // 006D54BE push 0x819DA0
    Push(c, c.edx);  // 006D54C3 push edx
    CallAt(c, 0x0011D890, 0x006D54C9);  // 006D54C4 call 0x0011D890
    c.eax = R32(c.eax);  // 006D54C9 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 006D54CB add esp, 0x08
    Push(c, c.eax);  // 006D54CE push eax
    Push(c, c.ecx);  // 006D54CF push ecx
    c.ecx = R32(c.edi);  // 006D54D0 mov ecx, [edi]
    c.eax = c.esp;  // 006D54D2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006D54D4 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006D54D8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D54DF);  // 006D54DA call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006D54DF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006D54E4 add esp, 0x08
    if (c.eax != 0) {  // 006D54E9 jz 0x006D54F0
        c.ecx = c.eax + 0x4u;  // 006D54EB lea ecx, [eax+0x04]
        goto loc_006D54F2;  // 006D54EE jmp 0x006D54F2
    }
    c.ecx = 0u;  // 006D54F0 xor ecx, ecx
loc_006D54F2:
    c.edx = R32(c.ecx);  // 006D54F2 mov edx, [ecx]
    c.eax = 0x3CB2CB7Fu;  // 006D54F4 mov eax, 0x3CB2CB7F
    Push(c, c.eax);  // 006D54F9 push eax
    Push(c, c.ecx);  // 006D54FA push ecx
    c.eax = c.esp;  // 006D54FB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D54FD mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 006D5501 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006D5508);  // 006D5503 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D5508 add esp, 0x08
    Push(c, 0x819D84u);  // 006D550B push 0x819D84
    c.ecx = c.esp + 0x28u;  // 006D5510 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006D5519);  // 006D5514 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D5519 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9FCu);  // 006D551E mov eax, [eax+0x9FC]
    Push(c, 0x0u);  // 006D5524 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D5526 push 0xCBB3B1A5
    c.ecx = c.esp + 0x2Cu;  // 006D552B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006D552F push ecx
    Push(c, c.eax);  // 006D5530 push eax
    W32(c.esp + 0x28u, 0xAu);  // 006D5531 mov dword ptr [esp+0x28], 0x0A
    CallAt(c, R32(0x92220Cu), 0x006D553F);  // 006D5539 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D553F add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006D5542 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.esi);  // 006D5546 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D554F);  // 006D554A call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D554F mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D5555 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D555A push eax
    Push(c, c.ecx);  // 006D555B push ecx
    c.ecx = R32(c.edx + 0x9FCu);  // 006D555C mov ecx, [edx+0x9FC]
    c.eax = c.esp;  // 006D5562 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D5564 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006D5568 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D556F);  // 006D556A call 0x0011E570
    Push(c, 0x3F000000u);  // 006D556F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006D5579);  // 006D5574 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006D5579 add esp, 0x0C
    Push(c, 0x819D68u);  // 006D557C push 0x819D68
    c.ecx = c.esp + 0xCu;  // 006D5581 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D558A);  // 006D5585 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D558A mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 006D5590 mov eax, [edx+0x858]
    Push(c, 0x0u);  // 006D5596 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D5598 push 0xCBB3B1A5
    c.ecx = c.esp + 0x10u;  // 006D559D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006D55A1 push ecx
    Push(c, c.eax);  // 006D55A2 push eax
    W32(c.esp + 0x28u, 0xBu);  // 006D55A3 mov dword ptr [esp+0x28], 0x0B
    CallAt(c, R32(0x92220Cu), 0x006D55B1);  // 006D55AB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D55B1 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006D55B4 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 006D55B8 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006D55C1);  // 006D55BC call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D55C1 mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D55C7 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D55CC push eax
    Push(c, c.ecx);  // 006D55CD push ecx
    c.ecx = R32(c.edx + 0x858u);  // 006D55CE mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006D55D4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D55D6 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006D55DA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D55E1);  // 006D55DC call 0x0011E570
    c.ecx = R32(c.esp + 0x18u);  // 006D55E1 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 006D55E5 add esp, 0x08
    c.edi = Pop(c);  // 006D55E8 pop edi
    W32(c.fs_base, c.ecx);  // 006D55E9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D55F0 pop esi
    c.esp = c.esp + 0x14u;  // 006D55F1 add esp, 0x14
    return Ret(c);  // 006D55F4 ret
}

// BroLvl_mons1_AlternatePath (006EC050): calls the script interface's Vehicle_AttachPath, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, Scr_Free ("point_of_return"), DynArray_ReserveIntNeg1_PROLOGUE ("targetname"), ScrCall_ScrVehNode_GetTarget, the script interface's GScr_GetVehicleNode, the script interface's Vehicle_AttachPath, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_HashName ("alternate_path_done"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xFD2768EA); sets to 1 the bytes +0x40, +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_AlternatePath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EC050 push 0xFFFFFFFF
    Push(c, 0x360F71u);  // 006EC052 push 0x360F71
    c.eax = R32(c.fs_base);  // 006EC057 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EC05D push eax
    W32(c.fs_base, c.esp);  // 006EC05E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006EC065 sub esp, 0x24
    Push(c, c.ebx);  // 006EC068 push ebx
    Push(c, c.ebp);  // 006EC069 push ebp
    c.ebx = 0u;  // 006EC06A xor ebx, ebx
    Push(c, c.esi);  // 006EC06C push esi
    Push(c, c.edi);  // 006EC06D push edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EC06E mov dword ptr [esp+0x1C], 0xFFFFFFFF
    W32(c.esp + 0x28u, c.ebx);  // 006EC076 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006EC07A mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006EC07E mov [esp+0x30], ebx
    c.edi = R32(c.esp + 0x44u);  // 006EC082 mov edi, [esp+0x44]
    c.eax = c.esp + 0x4Cu;  // 006EC086 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006EC08A push eax
    c.ecx = c.esp + 0x4Cu;  // 006EC08B lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006EC08F push ecx
    Push(c, c.edi);  // 006EC090 push edi
    W32(c.esp + 0x48u, c.ebx);  // 006EC091 mov [esp+0x48], ebx
    CallAt(c, R32(0x922884u), 0x006EC09B);  // 006EC095 call [0x00922884]
    Push(c, c.edi);  // 006EC09B push edi
    CallAt(c, 0x0011DB20, 0x006EC0A1);  // 006EC09C call 0x0011DB20
    c.esi = c.eax;  // 006EC0A1 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006EC0A3 add esp, 0x10
    if (c.esi == c.ebx) {  // 006EC0A8 jnz 0x006EC0AF
        c.esi = 0x922E94u;  // 006EC0AA mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 006EC0AF push 0xFD2768EA
    c.ecx = c.esi;  // 006EC0B4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EC0BB);  // 006EC0B6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006EC0BD jnz 0x006EC0CD
        Push(c, 0xFFFFFFFFu);  // 006EC0BF push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 006EC0C1 push 0xFD2768EA
        c.ecx = c.esi;  // 006EC0C6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EC0CD);  // 006EC0C8 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x4Cu);  // 006EC0CD mov edx, [esp+0x4C]
    Push(c, c.edi);  // 006EC0D1 push edi
    W32(c.eax, c.edx);  // 006EC0D2 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x006EC0D9);  // 006EC0D4 call 0x0011DB20
    c.esi = c.eax;  // 006EC0D9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006EC0DB add esp, 0x04
    if (c.esi == c.ebx) {  // 006EC0E0 jnz 0x006EC0E7
        c.esi = 0x922E94u;  // 006EC0E2 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 006EC0E7 push 0xFD2768EA
    c.ecx = c.esi;  // 006EC0EC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EC0F3);  // 006EC0EE call 0x0011DB70
    if (c.eax == c.ebx) {  // 006EC0F5 jnz 0x006EC105
        Push(c, 0xFFFFFFFFu);  // 006EC0F7 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 006EC0F9 push 0xFD2768EA
        c.ecx = c.esi;  // 006EC0FE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EC105);  // 006EC100 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 006EC105 mov esi, [eax]
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.esi);  // 006EC10A mov [esp+0x14], esi
    if (ua == ub) goto loc_006EC1D4;  // 006EC10E jz 0x006EC1D4
    c.ebp = 0u;  // 006EC114 xor ebp, ebp
    c.edi = 0x1u;  // 006EC116 mov edi, 0x01
    goto loc_006EC121;  // 006EC11B jmp 0x006EC121
loc_006EC11D:
    c.ebx = R32(c.esp + 0x30u);  // 006EC11D mov ebx, [esp+0x30]
loc_006EC121:
    c.eax = c.edi - 0x1u;  // 006EC121 lea eax, [edi-0x01]
    if (c.eax < c.ebx) {  // 006EC126 jnb 0x006EC131
        c.ecx = R32(c.esp + 0x28u);  // 006EC128 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006EC12C lea eax, [ecx+ebp*1]
        goto loc_006EC145;  // 006EC12F jmp 0x006EC145
    }
    c.edx = c.edi + 0x3u;  // 006EC131 lea edx, [edi+0x03]
    Push(c, c.edx);  // 006EC134 push edx
    Push(c, c.edi);  // 006EC135 push edi
    c.ecx = c.esp + 0x30u;  // 006EC136 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C4A0, 0x006EC13F);  // 006EC13A call 0x0045C4A0
    c.eax = R32(c.esp + 0x28u);  // 006EC13F mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006EC143 add eax, ebp
loc_006EC145:
    c.ecx = c.esp + 0x20u;  // 006EC145 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006EC149 push ecx
    c.ecx = c.esp + 0x18u;  // 006EC14A lea ecx, [esp+0x18]
    W32(c.eax, c.esi);  // 006EC14E mov [eax], esi
    c.edi = c.edi + 1u;  // 006EC150 inc edi
    c.ebp = c.ebp + 0x4u;  // 006EC151 add ebp, 0x04
    CallAt(c, 0x00119BE0, 0x006EC159);  // 006EC154 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 006EC15C lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006EC160 setnz bl
    CallAt(c, 0x0011D640, 0x006EC168);  // 006EC163 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006EC16A jz 0x006EC1D0
        Push(c, 0x82DDA8u);  // 006EC16C push 0x82DDA8
        c.ecx = c.esp + 0x1Cu;  // 006EC171 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006EC17A);  // 006EC175 call 0x0011EB50
        c.edx = c.esp + 0x24u;  // 006EC17A lea edx, [esp+0x24]
        Push(c, c.edx);  // 006EC17E push edx
        c.ecx = c.esp + 0x18u;  // 006EC17F lea ecx, [esp+0x18]
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 006EC183 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x00119BE0, 0x006EC18D);  // 006EC188 call 0x00119BE0
        Push(c, 0x0u);  // 006EC18D push 0x00
        Push(c, 0x0u);  // 006EC18F push 0x00
        c.ecx = c.esp + 0x20u;  // 006EC191 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006EC195 push ecx
        Push(c, c.eax);  // 006EC196 push eax
        W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006EC197 mov byte ptr [esp+0x4C], 0x02
        CallAt(c, R32(0x9221D0u), 0x006EC1A2);  // 006EC19C call [0x009221D0]
        c.esi = c.eax;  // 006EC1A2 mov esi, eax
        c.esp = c.esp + 0x10u;  // 006EC1A4 add esp, 0x10
        c.ecx = c.esp + 0x24u;  // 006EC1A7 lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.esi);  // 006EC1AB mov [esp+0x14], esi
        W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006EC1AF mov byte ptr [esp+0x3C], 0x01
        CallAt(c, 0x0011D640, 0x006EC1B9);  // 006EC1B4 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 006EC1B9 lea ecx, [esp+0x18]
        W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 006EC1BD mov byte ptr [esp+0x3C], 0x00
        CallAt(c, 0x0011D640, 0x006EC1C7);  // 006EC1C2 call 0x0011D640
        if (c.esi != 0xFFFFFFFFu) goto loc_006EC11D;  // 006EC1CA jnz 0x006EC11D
    }
    c.ebx = R32(c.esp + 0x30u);  // 006EC1D0 mov ebx, [esp+0x30]
loc_006EC1D4:
    c.eax = 0u;  // 006EC1D4 xor eax, eax
    c.edi = 0u;  // 006EC1D6 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 006EC1DA setnle al
    if (c.eax == 0) goto loc_006EC2E6;  // 006EC1DF jz 0x006EC2E6
    c.ebp = 0x1u;  // 006EC1E5 mov ebp, 0x01
    c.ebx = c.ebx;  // 006EC1EA lea ebx, [ebx]
loc_006EC1F0:
    if (c.edi < c.ebx) {  // 006EC1F2 jnb 0x006EC1FD
        c.edx = R32(c.esp + 0x28u);  // 006EC1F4 mov edx, [esp+0x28]
        c.esi = c.edx + c.edi * 4;  // 006EC1F8 lea esi, [edx+edi*4]
        goto loc_006EC216;  // 006EC1FB jmp 0x006EC216
    }
    c.eax = c.ebp + 0x3u;  // 006EC1FD lea eax, [ebp+0x03]
    Push(c, c.eax);  // 006EC200 push eax
    Push(c, c.ebp);  // 006EC201 push ebp
    c.ecx = c.esp + 0x30u;  // 006EC202 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C4A0, 0x006EC20B);  // 006EC206 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x28u);  // 006EC20B mov ecx, [esp+0x28]
    c.ebx = R32(c.esp + 0x30u);  // 006EC20F mov ebx, [esp+0x30]
    c.esi = c.ecx + c.edi * 4;  // 006EC213 lea esi, [ecx+edi*4]
loc_006EC216:
    c.edx = c.esp + 0x24u;  // 006EC216 lea edx, [esp+0x24]
    c.ecx = c.esi;  // 006EC21A mov ecx, esi
    Push(c, c.edx);  // 006EC21C push edx
    CallAt(c, 0x00119C90, 0x006EC222);  // 006EC21D call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 006EC225 lea ecx, [esp+0x24]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 006EC229 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x006EC233);  // 006EC22E call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 006EC233 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 006EC239 jz 0x006EC2D5
        if (c.edi >= c.ebx) {  // 006EC241 jb 0x006EC25C
            c.eax = c.ebp + 0x3u;  // 006EC243 lea eax, [ebp+0x03]
            Push(c, c.eax);  // 006EC246 push eax
            Push(c, c.ebp);  // 006EC247 push ebp
            c.ecx = c.esp + 0x30u;  // 006EC248 lea ecx, [esp+0x30]
            CallAt(c, 0x0045C4A0, 0x006EC251);  // 006EC24C call 0x0045C4A0
            c.ecx = R32(c.esp + 0x28u);  // 006EC251 mov ecx, [esp+0x28]
            c.ebx = R32(c.esp + 0x30u);  // 006EC255 mov ebx, [esp+0x30]
            c.esi = c.ecx + c.edi * 4;  // 006EC259 lea esi, [ecx+edi*4]
        }
        c.edx = R32(c.esp + 0x44u);  // 006EC25C mov edx, [esp+0x44]
        Push(c, c.esi);  // 006EC260 push esi
        Push(c, c.edx);  // 006EC261 push edx
        CallAt(c, R32(0x922888u), 0x006EC268);  // 006EC262 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 006EC268 add esp, 0x08
        Push(c, 0x83ABE8u);  // 006EC26B push 0x83ABE8
        Push(c, c.ecx);  // 006EC270 push ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 006EC271 mov ecx, [esp+0x4C]
        c.eax = c.esp;  // 006EC275 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006EC277 mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 006EC27B mov [eax], ecx
        CallAt(c, 0x0011E750, 0x006EC282);  // 006EC27D call 0x0011E750
        c.esp = c.esp + 0x8u;  // 006EC282 add esp, 0x08
        if (c.edi >= c.ebx) {  // 006EC287 jb 0x006EC29E
            c.edx = c.ebp + 0x3u;  // 006EC289 lea edx, [ebp+0x03]
            Push(c, c.edx);  // 006EC28C push edx
            Push(c, c.ebp);  // 006EC28D push ebp
            c.ecx = c.esp + 0x30u;  // 006EC28E lea ecx, [esp+0x30]
            CallAt(c, 0x0045C4A0, 0x006EC297);  // 006EC292 call 0x0045C4A0
            c.eax = R32(c.esp + 0x28u);  // 006EC297 mov eax, [esp+0x28]
            c.esi = c.eax + c.edi * 4;  // 006EC29B lea esi, [eax+edi*4]
        }
        c.ecx = c.esp + 0x20u;  // 006EC29E lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006EC2A2 push ecx
        c.ecx = c.esi;  // 006EC2A3 mov ecx, esi
        CallAt(c, 0x00119C90, 0x006EC2AA);  // 006EC2A5 call 0x00119C90
        Push(c, 0x81B084u);  // 006EC2AA push 0x81B084
        Push(c, c.eax);  // 006EC2AF push eax
        W8(c.esp + 0x44u, uint8_t(0x3u));  // 006EC2B0 mov byte ptr [esp+0x44], 0x03
        CallAt(c, 0x0011D7C0, 0x006EC2BA);  // 006EC2B5 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 006EC2BA add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 006EC2BD lea ecx, [esp+0x20]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 006EC2C1 mov bl, al
        W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 006EC2C3 mov byte ptr [esp+0x3C], 0x00
        CallAt(c, 0x0011D640, 0x006EC2CD);  // 006EC2C8 call 0x0011D640
        if ((c.ebx & 0xFF) != 0) goto loc_006EC312;  // 006EC2CF jnz 0x006EC312
        c.ebx = R32(c.esp + 0x30u);  // 006EC2D1 mov ebx, [esp+0x30]
    }
    c.edi = c.edi + 1u;  // 006EC2D5 inc edi
    c.eax = 0u;  // 006EC2D6 xor eax, eax
    c.ebp = c.ebp + 1u;  // 006EC2D8 inc ebp
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 006EC2DB setl al
    if (c.eax != 0) goto loc_006EC1F0;  // 006EC2E0 jnz 0x006EC1F0
loc_006EC2E6:
    c.eax = R32(c.esp + 0x28u);  // 006EC2E6 mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006EC2EC mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua == 0) goto loc_006EC2FF;  // 006EC2F4 jz 0x006EC2FF
    Push(c, c.eax);  // 006EC2F6 push eax
loc_006EC2F7:
    CallAt(c, 0x002F5E10, 0x006EC2FC);  // 006EC2F7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006EC2FC add esp, 0x04
loc_006EC2FF:
    c.ecx = R32(c.esp + 0x34u);  // 006EC2FF mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006EC303 pop edi
    c.esi = Pop(c);  // 006EC304 pop esi
    c.ebp = Pop(c);  // 006EC305 pop ebp
    W32(c.fs_base, c.ecx);  // 006EC306 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EC30D pop ebx
    c.esp = c.esp + 0x30u;  // 006EC30E add esp, 0x30
    return Ret(c);  // 006EC311 ret
loc_006EC312:
    Push(c, 0x82DDA8u);  // 006EC312 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006EC317 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EC320);  // 006EC31B call 0x0011EB50
    ua = c.edi; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006EC324 mov byte ptr [esp+0x3C], 0x04
    if (ua < ub) {  // 006EC329 jnb 0x006EC335
        c.ebp = R32(c.esp + 0x28u);  // 006EC32B mov ebp, [esp+0x28]
        c.edi = c.ebp + c.edi * 4;  // 006EC32F lea edi, [ebp+edi*4]
        goto loc_006EC34F;  // 006EC333 jmp 0x006EC34F
    }
    c.edx = c.edi + 0x4u;  // 006EC335 lea edx, [edi+0x04]
    Push(c, c.edx);  // 006EC338 push edx
    c.eax = c.edi + 0x1u;  // 006EC339 lea eax, [edi+0x01]
    Push(c, c.eax);  // 006EC33C push eax
    c.ecx = c.esp + 0x30u;  // 006EC33D lea ecx, [esp+0x30]
    CallAt(c, 0x0045C4A0, 0x006EC346);  // 006EC341 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x28u);  // 006EC346 mov ecx, [esp+0x28]
    c.edi = c.ecx + c.edi * 4;  // 006EC34A lea edi, [ecx+edi*4]
    c.ebp = c.ecx;  // 006EC34D mov ebp, ecx
loc_006EC34F:
    c.edx = c.esp + 0x24u;  // 006EC34F lea edx, [esp+0x24]
    Push(c, c.edx);  // 006EC353 push edx
    c.ecx = c.edi;  // 006EC354 mov ecx, edi
    CallAt(c, 0x00119BE0, 0x006EC35B);  // 006EC356 call 0x00119BE0
    Push(c, 0x0u);  // 006EC35B push 0x00
    Push(c, 0x0u);  // 006EC35D push 0x00
    c.ecx = c.esp + 0x20u;  // 006EC35F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006EC363 push ecx
    Push(c, c.eax);  // 006EC364 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 006EC365 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221D0u), 0x006EC370);  // 006EC36A call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006EC370 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006EC373 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.eax);  // 006EC377 mov [esp+0x1C], eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006EC37B mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D640, 0x006EC385);  // 006EC380 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006EC385 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 006EC389 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x006EC393);  // 006EC38E call 0x0011D640
    c.ebx = R32(c.esp + 0x44u);  // 006EC393 mov ebx, [esp+0x44]
    c.edx = c.esp + 0x50u;  // 006EC397 lea edx, [esp+0x50]
    Push(c, c.edx);  // 006EC39B push edx
    c.eax = c.esp + 0x20u;  // 006EC39C lea eax, [esp+0x20]
    Push(c, c.eax);  // 006EC3A0 push eax
    Push(c, c.ebx);  // 006EC3A1 push ebx
    CallAt(c, R32(0x922884u), 0x006EC3A8);  // 006EC3A2 call [0x00922884]
    Push(c, c.ebx);  // 006EC3A8 push ebx
    CallAt(c, 0x0011DB20, 0x006EC3AE);  // 006EC3A9 call 0x0011DB20
    c.esi = c.eax;  // 006EC3AE mov esi, eax
    c.esp = c.esp + 0x10u;  // 006EC3B0 add esp, 0x10
    if (c.esi == 0) {  // 006EC3B5 jnz 0x006EC3BC
        c.esi = 0x922E94u;  // 006EC3B7 mov esi, 0x922E94
    }
    Push(c, 0xD2773E1u);  // 006EC3BC push 0xD2773E1
    c.ecx = c.esi;  // 006EC3C1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EC3C8);  // 006EC3C3 call 0x0011DB70
    c.edi = c.eax;  // 006EC3C8 mov edi, eax
    if (c.edi == 0) {  // 006EC3CC jnz 0x006EC3DE
        Push(c, 0xFFFFFFFFu);  // 006EC3CE push 0xFFFFFFFF
        Push(c, 0xD2773E1u);  // 006EC3D0 push 0xD2773E1
        c.ecx = c.esi;  // 006EC3D5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EC3DC);  // 006EC3D7 call 0x0011EA10
        c.edi = c.eax;  // 006EC3DC mov edi, eax
    }
    Push(c, c.ebx);  // 006EC3DE push ebx
    CallAt(c, 0x0011DB20, 0x006EC3E4);  // 006EC3DF call 0x0011DB20
    c.esi = c.eax;  // 006EC3E4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006EC3E6 add esp, 0x04
    if (c.esi == 0) {  // 006EC3EB jnz 0x006EC3F2
        c.esi = 0x922E94u;  // 006EC3ED mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 006EC3F2 push 0xFD2768EA
    c.ecx = c.esi;  // 006EC3F7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EC3FE);  // 006EC3F9 call 0x0011DB70
    if (c.eax == 0) {  // 006EC400 jnz 0x006EC410
        Push(c, 0xFFFFFFFFu);  // 006EC402 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 006EC404 push 0xFD2768EA
        c.ecx = c.esi;  // 006EC409 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EC410);  // 006EC40B call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 006EC410 mov ecx, [edi]
    c.edx = c.esp + 0x44u;  // 006EC412 lea edx, [esp+0x44]
    Push(c, 0x81B070u);  // 006EC416 push 0x81B070
    Push(c, c.edx);  // 006EC41B push edx
    W32(c.eax, c.ecx);  // 006EC41C mov [eax], ecx
    CallAt(c, 0x0011D890, 0x006EC423);  // 006EC41E call 0x0011D890
    c.eax = R32(c.eax);  // 006EC423 mov eax, [eax]
    Push(c, c.eax);  // 006EC425 push eax
    Push(c, c.ebx);  // 006EC426 push ebx
    CallAt(c, R32(0x9221A4u), 0x006EC42D);  // 006EC427 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006EC42D add esp, 0x10
    ua = c.ebp;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006EC432 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua == 0) goto loc_006EC2FF;  // 006EC43A jz 0x006EC2FF
    Push(c, c.ebp);  // 006EC440 push ebp
    goto loc_006EC2F7;  // 006EC441 jmp 0x006EC2F7
}

// BroLvl_mons1_TruckPassengers5To9 (006F0030): calls the script interface's ScrEnt_GetAngles ("tag_passenger5", "tag_passenger9"), Scr_GetEntArray, DynArray_Resize (2 times), the script interface's GScr_GetTagOrigin (2 times), the script interface's Scr_VectorNormalize (2 times), the script interface's ScrEnt_SetOrigin (2 times), the script interface's ScrIface_Alloc, AeThreadFunctor6_vt0081a3cc_MONS1_Ctor, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, AeThreadFunctor6_vt0081a3cc_MONS1_Ctor, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x90, +0x8C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_TruckPassengers5To9(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F0030 push 0xFFFFFFFF
    Push(c, 0x3613E5u);  // 006F0032 push 0x3613E5
    c.eax = R32(c.fs_base);  // 006F0037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F003D push eax
    W32(c.fs_base, c.esp);  // 006F003E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 006F0045 sub esp, 0x74
    Push(c, c.ebx);  // 006F0048 push ebx
    Push(c, c.ebp);  // 006F0049 push ebp
    Push(c, c.esi);  // 006F004A push esi
    Push(c, c.edi);  // 006F004B push edi
    c.esi = 0u;  // 006F004C xor esi, esi
    W32(c.esp + 0x8Cu, c.esi);  // 006F004E mov [esp+0x8C], esi
    W32(c.esp + 0x3Cu, c.esi);  // 006F0055 mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 006F0059 mov [esp+0x40], esi
    W32(c.esp + 0x44u, c.esi);  // 006F005D mov [esp+0x44], esi
    c.ecx = R32(0x8CBA08u);  // 006F0061 mov ecx, [0x008CBA08]
    c.eax = R32(0x8CBD50u);  // 006F0067 mov eax, [0x008CBD50]
    W32(c.esp + 0x20u, c.ecx);  // 006F006C mov [esp+0x20], ecx
    Push(c, 0x7F5BE8u);  // 006F0070 push 0x7F5BE8
    c.ecx = c.esp + 0x18u;  // 006F0075 lea ecx, [esp+0x18]
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 006F0079 mov byte ptr [esp+0x90], 0x01
    W32(c.esp + 0x1Cu, c.eax);  // 006F0081 mov [esp+0x1C], eax
    CallAt(c, 0x0011EB50, 0x006F008A);  // 006F0085 call 0x0011EB50
    Push(c, 0x7F5BB8u);  // 006F008A push 0x7F5BB8
    c.ecx = c.esp + 0x14u;  // 006F008F lea ecx, [esp+0x14]
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 006F0093 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011EB50, 0x006F00A0);  // 006F009B call 0x0011EB50
    c.ebp = R32(c.esp + 0x98u);  // 006F00A0 mov ebp, [esp+0x98]
    c.edx = c.esp + 0x78u;  // 006F00A7 lea edx, [esp+0x78]
    Push(c, c.ebp);  // 006F00AB push ebp
    Push(c, c.edx);  // 006F00AC push edx
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 006F00AD mov byte ptr [esp+0x94], 0x03
    CallAt(c, R32(0x922BA0u), 0x006F00BB);  // 006F00B5 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006F00BB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006F00BD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006F00C0 mov eax, [eax+0x08]
    LoadSS(c, 2, R32(0x83EB60u));  // 006F00C3 movss xmm2, dword ptr [0x0083EB60]
    W32(c.esp + 0x74u, c.ecx);  // 006F00CB mov [esp+0x74], ecx
    LoadSS(c, 3, R32(c.esp + 0x74u));  // 006F00CF movss xmm3, dword ptr [esp+0x74]
    W32(c.esp + 0x78u, c.edx);  // 006F00D5 mov [esp+0x78], edx
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 006F00D9 movss xmm0, dword ptr [esp+0x78]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 006F00DF addss xmm0, xmm2
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006F00E3 movss [esp+0x54], xmm0
    c.edx = R32(c.esp + 0x54u);  // 006F00E9 mov edx, [esp+0x54]
    W32(c.esp + 0x7Cu, c.eax);  // 006F00ED mov [esp+0x7C], eax
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 006F00F1 movss xmm1, dword ptr [esp+0x7C]
    W32(c.esp + 0x50u, c.xmm[3].u[0]);  // 006F00F7 movss [esp+0x50], xmm3
    c.ecx = R32(c.esp + 0x50u);  // 006F00FD mov ecx, [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 006F0101 subss xmm0, xmm2
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 006F0105 movss [esp+0x58], xmm1
    c.eax = R32(c.esp + 0x58u);  // 006F010B mov eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.ecx);  // 006F010F mov [esp+0x5C], ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006F0113 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 006F0119 movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0x64u, c.eax);  // 006F011F mov [esp+0x64], eax
    Push(c, c.esi);  // 006F0123 push esi
    W32(c.esp + 0x64u, c.edx);  // 006F0124 mov [esp+0x64], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006F0128 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 006F012E movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB64u);  // 006F0134 subss xmm0, [0x0083EB64]
    c.ecx = c.esp + 0x48u;  // 006F013C lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006F0140 push ecx
    c.eax = 0x2D36ED4Eu;  // 006F0141 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006F0146 push eax
    c.edx = c.esp + 0xB0u;  // 006F0147 lea edx, [esp+0xB0]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006F014E movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 006F0154 movss xmm0, dword ptr [esp+0x70]
    Push(c, c.edx);  // 006F015A push edx
    W32(c.esp + 0x60u, c.xmm[3].u[0]);  // 006F015B movss [esp+0x60], xmm3
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 006F0161 movss [esp+0x68], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006F0167 movss [esp+0x74], xmm0
    CallAt(c, 0x0011F5D0, 0x006F0172);  // 006F016D call 0x0011F5D0
    c.eax = R32(c.esp + 0x5Cu);  // 006F0172 mov eax, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 006F0176 add esp, 0x18
    if (c.eax <= c.esi) {  // 006F017B jnbe 0x006F018A
        Push(c, 0x4u);  // 006F017D push 0x04
        Push(c, 0x1u);  // 006F017F push 0x01
        c.ecx = c.esp + 0x44u;  // 006F0181 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x006F018A);  // 006F0185 call 0x00015A90
    }
    ua = R32(c.esp + 0x44u); ub = 0x1u;
    c.eax = R32(c.esp + 0x3Cu);  // 006F018F mov eax, [esp+0x3C]
    c.edi = R32(c.eax);  // 006F0193 mov edi, [eax]
    if (ua <= ub) {  // 006F0195 jnbe 0x006F01A8
        Push(c, 0x5u);  // 006F0197 push 0x05
        Push(c, 0x2u);  // 006F0199 push 0x02
        c.ecx = c.esp + 0x44u;  // 006F019B lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x006F01A4);  // 006F019F call 0x00015A90
        c.eax = R32(c.esp + 0x3Cu);  // 006F01A4 mov eax, [esp+0x3C]
    }
    c.esi = R32(c.eax + 0x4u);  // 006F01A8 mov esi, [eax+0x04]
    LoadSS(c, 0, R32(0x922EB8u));  // 006F01AB movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.eax + 0x4u;  // 006F01B3 add eax, 0x04
    c.eax = c.esp + 0x14u;  // 006F01B6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006F01BA push eax
    c.ecx = c.esp + 0x64u;  // 006F01BB lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 006F01BF push ecx
    Push(c, c.ebp);  // 006F01C0 push ebp
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006F01C1 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006F01C7 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006F01CD movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x006F01D9);  // 006F01D3 call [0x0092261C]
    c.edx = R32(c.esp + 0x6Cu);  // 006F01D9 mov edx, [esp+0x6C]
    c.eax = R32(c.esp + 0x70u);  // 006F01DD mov eax, [esp+0x70]
    c.ecx = R32(c.esp + 0x74u);  // 006F01E1 mov ecx, [esp+0x74]
    LoadSS(c, 0, R32(0x922EB8u));  // 006F01E5 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.edx);  // 006F01ED mov [esp+0x30], edx
    c.edx = c.esp + 0x1Cu;  // 006F01F1 lea edx, [esp+0x1C]
    W32(c.esp + 0x34u, c.eax);  // 006F01F5 mov [esp+0x34], eax
    Push(c, c.edx);  // 006F01F9 push edx
    c.eax = c.esp + 0x70u;  // 006F01FA lea eax, [esp+0x70]
    Push(c, c.eax);  // 006F01FE push eax
    Push(c, c.ebp);  // 006F01FF push ebp
    W32(c.esp + 0x44u, c.ecx);  // 006F0200 mov [esp+0x44], ecx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 006F0204 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 006F020A movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006F0210 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x006F021F);  // 006F0219 call [0x0092261C]
    c.ecx = R32(c.esp + 0x78u);  // 006F021F mov ecx, [esp+0x78]
    c.edx = R32(c.esp + 0x7Cu);  // 006F0223 mov edx, [esp+0x7C]
    c.eax = R32(c.esp + 0x80u);  // 006F0227 mov eax, [esp+0x80]
    W32(c.esp + 0x48u, c.ecx);  // 006F022E mov [esp+0x48], ecx
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 006F0232 movss xmm2, dword ptr [esp+0x48]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 006F0238 subss xmm2, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.edx);  // 006F023E mov [esp+0x4C], edx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 006F0242 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x40u);  // 006F0248 subss xmm1, [esp+0x40]
    W32(c.esp + 0x50u, c.eax);  // 006F024E mov [esp+0x50], eax
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 006F0252 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 006F0258 subss xmm0, [esp+0x44]
    c.ecx = c.esp + 0x90u;  // 006F025E lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006F0265 push ecx
    c.edx = c.esp + 0x7Cu;  // 006F0266 lea edx, [esp+0x7C]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 006F026A movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006F0273 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006F027B push edx
    W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 006F027C movss [esp+0x98], xmm2
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 006F0285 movss [esp+0x9C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006F028E movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 006F0297 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 006F02A0 movss [esp+0x88], xmm0
    CallAt(c, R32(0x922280u), 0x006F02AF);  // 006F02A9 call [0x00922280]
    c.eax = R32(c.esp + 0x80u);  // 006F02AF mov eax, [esp+0x80]
    c.ecx = R32(c.esp + 0x84u);  // 006F02B6 mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 006F02BD mov edx, [esp+0x88]
    LoadSS(c, 3, R32(0x83ECCCu));  // 006F02C4 movss xmm3, dword ptr [0x0083ECCC]
    W32(c.esp + 0x8Cu, c.eax);  // 006F02CC mov [esp+0x8C], eax
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 006F02D3 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 006F02DC mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 006F02E0 addss xmm0, [esp+0x44]
    W32(c.esp + 0x90u, c.ecx);  // 006F02E6 mov [esp+0x90], ecx
    LoadSS(c, 2, R32(c.esp + 0x90u));  // 006F02ED movss xmm2, dword ptr [esp+0x90]
    W32(c.esp + 0x94u, c.edx);  // 006F02F6 mov [esp+0x94], edx
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 006F02FD movss xmm1, dword ptr [esp+0x94]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 006F0306 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 006F030A mulss xmm2, xmm3
    LoadSS(c, 3, R32(c.esp + 0x4Cu));  // 006F030E movss xmm3, dword ptr [esp+0x4C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 006F0314 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 006F0318 movss xmm1, dword ptr [esp+0x48]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 006F031E movss [esp+0x8C], xmm0
    c.ebp = R32(c.esp + 0x8Cu);  // 006F0327 mov ebp, [esp+0x8C]
    W32(c.esp + 0x94u, c.xmm[3].u[0]);  // 006F032E movss [esp+0x94], xmm3
    c.eax = R32(c.esp + 0x94u);  // 006F0337 mov eax, [esp+0x94]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 006F033E addss xmm1, xmm2
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 006F0342 movss [esp+0x90], xmm1
    c.ebx = R32(c.esp + 0x90u);  // 006F034B mov ebx, [esp+0x90]
    W32(c.esp + 0x4Cu, c.eax);  // 006F0352 mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006F0356 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x58u);  // 006F035C subss xmm0, [esp+0x58]
    W32(c.esp + 0x44u, c.ebp);  // 006F0362 mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebx);  // 006F0366 mov [esp+0x48], ebx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 006F036A movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 006F0370 movss xmm2, dword ptr [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x54u);  // 006F0376 subss xmm1, [esp+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x50u);  // 006F037C subss xmm2, [esp+0x50]
    c.ecx = c.esp + 0x98u;  // 006F0382 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 006F0389 push ecx
    c.edx = c.esp + 0x84u;  // 006F038A lea edx, [esp+0x84]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 006F0391 movss [esp+0xA4], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006F039A movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006F03A2 push edx
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 006F03A3 movss [esp+0xA0], xmm2
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 006F03AC movss [esp+0xA4], xmm1
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 006F03B5 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 006F03BE movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 006F03C7 movss [esp+0x90], xmm0
    CallAt(c, R32(0x922280u), 0x006F03D6);  // 006F03D0 call [0x00922280]
    c.eax = R32(c.esp + 0x88u);  // 006F03D6 mov eax, [esp+0x88]
    c.ecx = R32(c.esp + 0x8Cu);  // 006F03DD mov ecx, [esp+0x8C]
    c.edx = R32(c.esp + 0x90u);  // 006F03E4 mov edx, [esp+0x90]
    LoadSS(c, 3, R32(0x83ECCCu));  // 006F03EB movss xmm3, dword ptr [0x0083ECCC]
    W32(c.esp + 0xA0u, c.eax);  // 006F03F3 mov [esp+0xA0], eax
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 006F03FA movss xmm0, dword ptr [esp+0xA0]
    W32(c.esp + 0xA4u, c.ecx);  // 006F0403 mov [esp+0xA4], ecx
    LoadSS(c, 2, R32(c.esp + 0xA4u));  // 006F040A movss xmm2, dword ptr [esp+0xA4]
    W32(c.esp + 0xA8u, c.edx);  // 006F0413 mov [esp+0xA8], edx
    LoadSS(c, 1, R32(c.esp + 0xA8u));  // 006F041A movss xmm1, dword ptr [esp+0xA8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 006F0423 mulss xmm1, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 006F0427 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 006F042B addss xmm0, [esp+0x58]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 006F0431 mulss xmm2, xmm3
    LoadSS(c, 3, R32(c.esp + 0x60u));  // 006F0435 movss xmm3, dword ptr [esp+0x60]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 006F043B addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 006F043F movss xmm1, dword ptr [esp+0x5C]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 006F0445 movss [esp+0x88], xmm0
    c.eax = R32(c.esp + 0x88u);  // 006F044E mov eax, [esp+0x88]
    W32(c.esp + 0x58u, c.eax);  // 006F0455 mov [esp+0x58], eax
    c.esp = c.esp + 0x1Cu;  // 006F0459 add esp, 0x1C
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 006F045C addss xmm1, xmm2
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 006F0460 movss [esp+0x70], xmm1
    c.ecx = R32(c.esp + 0x70u);  // 006F0466 mov ecx, [esp+0x70]
    c.eax = c.esp;  // 006F046A mov eax, esp
    W32(c.eax, c.ebp);  // 006F046C mov [eax], ebp
    W32(c.esp + 0x74u, c.xmm[3].u[0]);  // 006F046E movss [esp+0x74], xmm3
    c.edx = R32(c.esp + 0x74u);  // 006F0474 mov edx, [esp+0x74]
    W32(c.esp + 0x40u, c.ecx);  // 006F0478 mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0x80u);  // 006F047C mov ecx, [esp+0x80]
    W32(c.eax + 0x4u, c.ebx);  // 006F0483 mov [eax+0x04], ebx
    Push(c, c.edi);  // 006F0486 push edi
    W32(c.esp + 0x48u, c.edx);  // 006F0487 mov [esp+0x48], edx
    W32(c.eax + 0x8u, c.ecx);  // 006F048B mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x006F0494);  // 006F048E call [0x00922B24]
    c.eax = R32(c.esp + 0x70u);  // 006F0494 mov eax, [esp+0x70]
    c.ecx = R32(c.esp + 0x74u);  // 006F0498 mov ecx, [esp+0x74]
    c.esp = c.esp + 0x4u;  // 006F049C add esp, 0x04
    c.edx = c.esp;  // 006F049F mov edx, esp
    W32(c.edx, c.eax);  // 006F04A1 mov [edx], eax
    c.eax = R32(c.esp + 0x74u);  // 006F04A3 mov eax, [esp+0x74]
    W32(c.edx + 0x4u, c.ecx);  // 006F04A7 mov [edx+0x04], ecx
    Push(c, c.esi);  // 006F04AA push esi
    W32(c.edx + 0x8u, c.eax);  // 006F04AB mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x006F04B4);  // 006F04AE call [0x00922B24]
    Push(c, 0x30u);  // 006F04B4 push 0x30
    W32(c.esp + 0x30u, c.edi);  // 006F04B6 mov [esp+0x30], edi
    CallAt(c, R32(0x922928u), 0x006F04C0);  // 006F04BA call [0x00922928]
    c.esp = c.esp + 0x14u;  // 006F04C0 add esp, 0x14
    if (c.eax != 0) {  // 006F04C5 jz 0x006F04F9
        c.ecx = c.esp + 0xA4u;  // 006F04C7 lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 006F04CE push ecx
        c.edx = c.esp + 0xA4u;  // 006F04CF lea edx, [esp+0xA4]
        Push(c, c.edx);  // 006F04D6 push edx
        c.ecx = c.esp + 0x20u;  // 006F04D7 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006F04DB push ecx
        c.edx = c.esp + 0x54u;  // 006F04DC lea edx, [esp+0x54]
        Push(c, c.edx);  // 006F04E0 push edx
        c.ecx = c.esp + 0x34u;  // 006F04E1 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 006F04E5 push ecx
        c.edx = c.esp + 0x30u;  // 006F04E6 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006F04EA push edx
        Push(c, 0x6E9500u);  // 006F04EB push 0x6E9500
        c.ecx = c.eax;  // 006F04F0 mov ecx, eax
        CallAt(c, 0x0073A260, 0x006F04F7);  // 006F04F2 call 0x0073A260
        goto loc_006F04FB;  // 006F04F7 jmp 0x006F04FB
    }
    c.eax = 0u;  // 006F04F9 xor eax, eax
loc_006F04FB:
    Push(c, 0x0u);  // 006F04FB push 0x00
    Push(c, c.eax);  // 006F04FD push eax
    Push(c, c.edi);  // 006F04FE push edi
    Push(c, 0x0u);  // 006F04FF push 0x00
    Push(c, 0x0u);  // 006F0501 push 0x00
    Push(c, 0x0u);  // 006F0503 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F050B);  // 006F0505 call [0x0092216C]
    Push(c, 0x40400000u);  // 006F050B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006F0515);  // 006F0510 call 0x0011E4F0
    Push(c, 0x30u);  // 006F0515 push 0x30
    W32(c.esp + 0x3Cu, c.esi);  // 006F0517 mov [esp+0x3C], esi
    CallAt(c, R32(0x922928u), 0x006F0521);  // 006F051B call [0x00922928]
    c.esp = c.esp + 0x20u;  // 006F0521 add esp, 0x20
    if (c.eax != 0) {  // 006F0526 jz 0x006F055A
        c.ecx = c.esp + 0xA4u;  // 006F0528 lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 006F052F push ecx
        c.edx = c.esp + 0xA4u;  // 006F0530 lea edx, [esp+0xA4]
        Push(c, c.edx);  // 006F0537 push edx
        c.ecx = c.esp + 0x28u;  // 006F0538 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 006F053C push ecx
        c.edx = c.esp + 0x60u;  // 006F053D lea edx, [esp+0x60]
        Push(c, c.edx);  // 006F0541 push edx
        c.ecx = c.esp + 0x40u;  // 006F0542 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 006F0546 push ecx
        c.edx = c.esp + 0x30u;  // 006F0547 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006F054B push edx
        Push(c, 0x6E9500u);  // 006F054C push 0x6E9500
        c.ecx = c.eax;  // 006F0551 mov ecx, eax
        CallAt(c, 0x0073A260, 0x006F0558);  // 006F0553 call 0x0073A260
        goto loc_006F055C;  // 006F0558 jmp 0x006F055C
    }
    c.eax = 0u;  // 006F055A xor eax, eax
loc_006F055C:
    Push(c, 0x0u);  // 006F055C push 0x00
    Push(c, c.eax);  // 006F055E push eax
    Push(c, c.esi);  // 006F055F push esi
    Push(c, 0x0u);  // 006F0560 push 0x00
    Push(c, 0x0u);  // 006F0562 push 0x00
    Push(c, 0x0u);  // 006F0564 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F056C);  // 006F0566 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F056C add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006F056F lea ecx, [esp+0x10]
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 006F0573 mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D640, 0x006F0580);  // 006F057B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006F0580 lea ecx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t(0x1u));  // 006F0584 mov byte ptr [esp+0x8C], 0x01
    CallAt(c, 0x0011D640, 0x006F0591);  // 006F058C call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 006F0591 mov eax, [esp+0x3C]
    ua = c.eax;
    W8(c.esp + 0x8Cu, uint8_t(0x0u));  // 006F0597 mov byte ptr [esp+0x8C], 0x00
    if (ua != 0) {  // 006F059F jz 0x006F05AA
        Push(c, c.eax);  // 006F05A1 push eax
        CallAt(c, 0x002F5E10, 0x006F05A7);  // 006F05A2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F05A7 add esp, 0x04
    }
    c.ecx = c.esp + 0x9Cu;  // 006F05AA lea ecx, [esp+0x9C]
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 006F05B1 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F05C1);  // 006F05BC call 0x0011D640
    c.ecx = R32(c.esp + 0x84u);  // 006F05C1 mov ecx, [esp+0x84]
    c.edi = Pop(c);  // 006F05C8 pop edi
    c.esi = Pop(c);  // 006F05C9 pop esi
    c.ebp = Pop(c);  // 006F05CA pop ebp
    W32(c.fs_base, c.ecx);  // 006F05CB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F05D2 pop ebx
    c.esp = c.esp + 0x80u;  // 006F05D3 add esp, 0x80
    return Ret(c);  // 006F05D9 ret
}

// BroLvl_mons1_IsAlive_Wait (006F1900): calls the script interface's GScr_IsAlive, Scr_Wait, the script interface's GScr_IsAlive, the script interface's GScr_GetAIAll, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, Scr_StartThread_ent_b_u_ORAN, DynArray_Resize, ScrCall_ScrEnt_GetGroupname, DynArray_Resize, ScrCall_ScrEnt_GetGroupname, DynArray_Resize, the script interface's GScr_IsAlive, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_b_u_ORAN, Scr_Free; sets to 1 the bytes +0x13, +0x1F, +0x50, +0x981 of an object it holds (the level object for a notify); threads of BroLvl_mons1_RandomBoneHits; in an SEH frame, its script strings released
void BroLvl_mons1_IsAlive_Wait(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F1900 push 0xFFFFFFFF
    Push(c, 0x36151Eu);  // 006F1902 push 0x36151E
    c.eax = R32(c.fs_base);  // 006F1907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F190D push eax
    W32(c.fs_base, c.esp);  // 006F190E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006F1915 sub esp, 0x38
    Push(c, c.ebx);  // 006F1918 push ebx
    Push(c, c.ebp);  // 006F1919 push ebp
    Push(c, c.esi);  // 006F191A push esi
    c.ebp = 0u;  // 006F191B xor ebp, ebp
    Push(c, c.edi);  // 006F191D push edi
    W32(c.esp + 0x14u, c.ebp);  // 006F191E mov [esp+0x14], ebp
    c.esi = R32(c.esp + 0x5Cu);  // 006F1922 mov esi, [esp+0x5C]
    Push(c, c.esi);  // 006F1926 push esi
    W32(c.esp + 0x54u, 0x1u);  // 006F1927 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x922210u), 0x006F1935);  // 006F192F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F1935 add esp, 0x04
    if (c.eax == 0) goto loc_006F1967;  // 006F193A jz 0x006F1967
    c.esp = c.esp;  // 006F193C lea esp, [esp]
loc_006F1940:
    c.eax = R32(0x921FDCu);  // 006F1940 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x87Cu)));  // 006F1945 mov cl, byte ptr [eax+0x87C]
    if ((c.ecx & 0xFF) != 0) goto loc_006F196C;  // 006F194D jnz 0x006F196C
    Push(c, 0x3E800000u);  // 006F194F push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006F1959);  // 006F1954 call 0x0011E4F0
    Push(c, c.esi);  // 006F1959 push esi
    CallAt(c, R32(0x922210u), 0x006F1960);  // 006F195A call [0x00922210]
    c.esp = c.esp + 0x8u;  // 006F1960 add esp, 0x08
    if (c.eax != 0) goto loc_006F1940;  // 006F1965 jnz 0x006F1940
loc_006F1967:
    c.eax = R32(0x921FDCu);  // 006F1967 mov eax, [0x00921FDC]
loc_006F196C:
    W32(c.eax + 0x994u, R32(c.eax + 0x994u) - 1u);  // 006F196C dec [eax+0x994]
    c.eax = R32(c.esp + 0x60u);  // 006F1972 mov eax, [esp+0x60]
    if (c.eax == R32(0x922EC0u)) {  // 006F197C jnz 0x006F1982
        W32(c.esp + 0x60u, c.ebp);  // 006F197E mov [esp+0x60], ebp
    }
    c.eax = R32(0x921FDCu);  // 006F1982 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x994u);  // 006F1987 mov ecx, [eax+0x994]
    if (int32_t(c.ecx) > int32_t(R32(c.esp + 0x60u))) goto loc_006F1CDC;  // 006F1991 jnle 0x006F1CDC
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x64u)));  // 006F1997 mov cl, byte ptr [esp+0x64]
    if ((c.ecx & 0xFF) == 0) goto loc_006F1CC0;  // 006F199D jz 0x006F1CC0
    W32(c.esp + 0x30u, c.ebp);  // 006F19A3 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 006F19A7 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 006F19AB mov [esp+0x38], ebp
    c.edx = c.esp + 0x30u;  // 006F19AF lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F19B3 push edx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006F19B4 mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9223D4u), 0x006F19BF);  // 006F19B9 call [0x009223D4]
    c.esp = c.esp + 0x4u;  // 006F19BF add esp, 0x04
    W32(c.esp + 0x3Cu, c.ebp);  // 006F19C2 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 006F19C6 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 006F19CA mov [esp+0x44], ebp
    c.ecx = R32(c.esp + 0x38u);  // 006F19CE mov ecx, [esp+0x38]
    c.eax = 0u;  // 006F19D2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006F19D6 setnle al
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006F19D9 mov byte ptr [esp+0x50], 0x03
    if (c.eax == c.ebp) goto loc_006F1CA5;  // 006F19E0 jz 0x006F1CA5
    c.edi = 0u;  // 006F19E6 xor edi, edi
    c.esi = 0x1u;  // 006F19E8 mov esi, 0x01
    c.ecx = c.ecx;  // 006F19ED lea ecx, [ecx]
loc_006F19F0:
    if (R32(c.esp + 0x68u) == c.ebp) goto loc_006F1A4A;  // 006F19F4 jz 0x006F1A4A
    c.eax = c.esi - 0x1u;  // 006F19F6 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006F19FB jnb 0x006F1A05
        c.ecx = R32(c.esp + 0x30u);  // 006F19FD mov ecx, [esp+0x30]
        c.ecx = c.ecx + c.edi;  // 006F1A01 add ecx, edi
        goto loc_006F1A1A;  // 006F1A03 jmp 0x006F1A1A
    }
    c.edx = c.esi + 0x3u;  // 006F1A05 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F1A08 push edx
    Push(c, c.esi);  // 006F1A09 push esi
    c.ecx = c.esp + 0x38u;  // 006F1A0A lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006F1A13);  // 006F1A0E call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 006F1A13 mov eax, [esp+0x30]
    c.ecx = c.edi + c.eax * 1;  // 006F1A17 lea ecx, [edi+eax*1]
loc_006F1A1A:
    c.edx = c.esp + 0x18u;  // 006F1A1A lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F1A1E push edx
    CallAt(c, 0x00119EF0, 0x006F1A24);  // 006F1A1F call 0x00119EF0
    c.ebx = R32(c.esp + 0x14u);  // 006F1A24 mov ebx, [esp+0x14]
    c.ecx = c.esp + 0x68u;  // 006F1A28 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 006F1A2C push ecx
    c.ebx = c.ebx | 0x1u;  // 006F1A2D or ebx, 0x01
    Push(c, c.eax);  // 006F1A30 push eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 006F1A31 mov byte ptr [esp+0x58], 0x04
    W32(c.esp + 0x1Cu, c.ebx);  // 006F1A36 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D820, 0x006F1A3F);  // 006F1A3A call 0x0011D820
    c.esp = c.esp + 0x8u;  // 006F1A3F add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006F1A4A;  // 006F1A44 jz 0x006F1A4A
    SetLow8(c.ebx, 0x1u);  // 006F1A46 mov bl, 0x01
    goto loc_006F1A4C;  // 006F1A48 jmp 0x006F1A4C
loc_006F1A4A:
    SetLow8(c.ebx, 0u);  // 006F1A4A xor bl, bl
loc_006F1A4C:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x50u, 0x3u);  // 006F1A51 mov dword ptr [esp+0x50], 0x03
    if ((ua & ub) != 0) {  // 006F1A59 jz 0x006F1A6F
        c.eax = R32(c.esp + 0x14u);  // 006F1A5B mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 006F1A5F and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x18u;  // 006F1A62 lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.eax);  // 006F1A66 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x006F1A6F);  // 006F1A6A call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_006F1B16;  // 006F1A71 jz 0x006F1B16
    c.eax = R32(c.esp + 0x38u);  // 006F1A77 mov eax, [esp+0x38]
    c.ebx = c.esi - 0x1u;  // 006F1A7B lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 006F1A80 jnb 0x006F1A8B
        c.edx = R32(c.esp + 0x30u);  // 006F1A82 mov edx, [esp+0x30]
        c.eax = c.edi + c.edx * 1;  // 006F1A86 lea eax, [edi+edx*1]
        goto loc_006F1AA0;  // 006F1A89 jmp 0x006F1AA0
    }
    c.eax = c.esi + 0x3u;  // 006F1A8B lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F1A8E push eax
    Push(c, c.esi);  // 006F1A8F push esi
    c.ecx = c.esp + 0x38u;  // 006F1A90 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006F1A99);  // 006F1A94 call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 006F1A99 mov ecx, [esp+0x30]
    c.eax = c.edi + c.ecx * 1;  // 006F1A9D lea eax, [edi+ecx*1]
loc_006F1AA0:
    c.eax = R32(c.eax);  // 006F1AA0 mov eax, [eax]
    Push(c, c.eax);  // 006F1AA2 push eax
    CallAt(c, R32(0x922210u), 0x006F1AA9);  // 006F1AA3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F1AA9 add esp, 0x04
    if (c.eax == 0) goto loc_006F1C89;  // 006F1AAE jz 0x006F1C89
    ua = c.ebx; ub = R32(c.esp + 0x38u);
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006F1AB8 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006F1AC0 movss [esp+0x1C], xmm0
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 006F1AC6 mov byte ptr [esp+0x13], 0x01
    if (ua < ub) {  // 006F1ACB jnb 0x006F1AD6
        c.edx = R32(c.esp + 0x30u);  // 006F1ACD mov edx, [esp+0x30]
        c.eax = c.edi + c.edx * 1;  // 006F1AD1 lea eax, [edi+edx*1]
        goto loc_006F1AEB;  // 006F1AD4 jmp 0x006F1AEB
    }
    c.eax = c.esi + 0x3u;  // 006F1AD6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F1AD9 push eax
    Push(c, c.esi);  // 006F1ADA push esi
    c.ecx = c.esp + 0x38u;  // 006F1ADB lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006F1AE4);  // 006F1ADF call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 006F1AE4 mov ecx, [esp+0x30]
    c.eax = c.edi + c.ecx * 1;  // 006F1AE8 lea eax, [edi+ecx*1]
loc_006F1AEB:
    c.edx = c.esp + 0x1Cu;  // 006F1AEB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006F1AEF push edx
    c.edx = R32(c.eax);  // 006F1AF0 mov edx, [eax]
    c.ecx = c.esp + 0x17u;  // 006F1AF2 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 006F1AF6 push ecx
    Push(c, c.ecx);  // 006F1AF7 push ecx
    c.ecx = c.esp;  // 006F1AF8 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 006F1AFA mov [esp+0x38], esp
    Push(c, 0x6ED1D0u);  // 006F1AFE push 0x6ED1D0
    Push(c, c.ebp);  // 006F1B03 push ebp
    Push(c, c.ebp);  // 006F1B04 push ebp
    Push(c, c.ebp);  // 006F1B05 push ebp
    Push(c, c.ebp);  // 006F1B06 push ebp
    W32(c.ecx, c.edx);  // 006F1B07 mov [ecx], edx
    CallAt(c, 0x004B0B70, 0x006F1B0E);  // 006F1B09 call 0x004B0B70
    c.esp = c.esp + 0x20u;  // 006F1B0E add esp, 0x20
    goto loc_006F1C89;  // 006F1B11 jmp 0x006F1C89
loc_006F1B16:
    if (R32(c.esp + 0x6Cu) != c.ebp) goto loc_006F1B65;  // 006F1B1A jnz 0x006F1B65
    c.eax = R32(c.esp + 0x38u);  // 006F1B1C mov eax, [esp+0x38]
    c.ebp = c.esi - 0x1u;  // 006F1B20 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006F1B25 jnb 0x006F1B30
        c.eax = R32(c.esp + 0x30u);  // 006F1B27 mov eax, [esp+0x30]
        c.ecx = c.edi + c.eax * 1;  // 006F1B2B lea ecx, [edi+eax*1]
        goto loc_006F1B45;  // 006F1B2E jmp 0x006F1B45
    }
    c.ecx = c.esi + 0x3u;  // 006F1B30 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006F1B33 push ecx
    Push(c, c.esi);  // 006F1B34 push esi
    c.ecx = c.esp + 0x38u;  // 006F1B35 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006F1B3E);  // 006F1B39 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 006F1B3E mov edx, [esp+0x30]
    c.ecx = c.edi + c.edx * 1;  // 006F1B42 lea ecx, [edi+edx*1]
loc_006F1B45:
    c.eax = c.esp + 0x24u;  // 006F1B45 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006F1B49 push eax
    CallAt(c, 0x0011A030, 0x006F1B4F);  // 006F1B4A call 0x0011A030
    c.edx = R32(c.esp + 0x14u);  // 006F1B4F mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 006F1B53 mov ecx, [eax]
    c.edx = c.edx | 0x2u;  // 006F1B55 or edx, 0x02
    ua = c.ecx;
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 006F1B5A mov byte ptr [esp+0x50], 0x05
    W32(c.esp + 0x14u, c.edx);  // 006F1B5F mov [esp+0x14], edx
    if (ua == 0) goto loc_006F1BC0;  // 006F1B63 jz 0x006F1BC0
loc_006F1B65:
    c.eax = R32(c.esp + 0x38u);  // 006F1B65 mov eax, [esp+0x38]
    c.ebp = c.esi - 0x1u;  // 006F1B69 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006F1B6E jnb 0x006F1B78
        c.ecx = R32(c.esp + 0x30u);  // 006F1B70 mov ecx, [esp+0x30]
        c.ecx = c.ecx + c.edi;  // 006F1B74 add ecx, edi
        goto loc_006F1B8D;  // 006F1B76 jmp 0x006F1B8D
    }
    c.edx = c.esi + 0x3u;  // 006F1B78 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F1B7B push edx
    Push(c, c.esi);  // 006F1B7C push esi
    c.ecx = c.esp + 0x38u;  // 006F1B7D lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006F1B86);  // 006F1B81 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 006F1B86 mov eax, [esp+0x30]
    c.ecx = c.edi + c.eax * 1;  // 006F1B8A lea ecx, [edi+eax*1]
loc_006F1B8D:
    c.edx = c.esp + 0x20u;  // 006F1B8D lea edx, [esp+0x20]
    Push(c, c.edx);  // 006F1B91 push edx
    CallAt(c, 0x0011A030, 0x006F1B97);  // 006F1B92 call 0x0011A030
    c.ebx = R32(c.esp + 0x14u);  // 006F1B97 mov ebx, [esp+0x14]
    c.ecx = c.esp + 0x6Cu;  // 006F1B9B lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006F1B9F push ecx
    c.ebx = c.ebx | 0x4u;  // 006F1BA0 or ebx, 0x04
    Push(c, c.eax);  // 006F1BA3 push eax
    W32(c.esp + 0x58u, 0x6u);  // 006F1BA4 mov dword ptr [esp+0x58], 0x06
    W32(c.esp + 0x1Cu, c.ebx);  // 006F1BAC mov [esp+0x1C], ebx
    CallAt(c, 0x0011D820, 0x006F1BB5);  // 006F1BB0 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 006F1BB5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006F1BC0;  // 006F1BBA jz 0x006F1BC0
    SetLow8(c.ebx, 0x1u);  // 006F1BBC mov bl, 0x01
    goto loc_006F1BC2;  // 006F1BBE jmp 0x006F1BC2
loc_006F1BC0:
    SetLow8(c.ebx, 0u);  // 006F1BC0 xor bl, bl
loc_006F1BC2:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x4u;
    W32(c.esp + 0x50u, 0x5u);  // 006F1BC7 mov dword ptr [esp+0x50], 0x05
    if ((ua & ub) != 0) {  // 006F1BCF jz 0x006F1BE5
        c.eax = R32(c.esp + 0x14u);  // 006F1BD1 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFBu;  // 006F1BD5 and eax, 0xFFFFFFFB
        c.ecx = c.esp + 0x20u;  // 006F1BD8 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 006F1BDC mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x006F1BE5);  // 006F1BE0 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x50u, 0x3u);  // 006F1BEA mov dword ptr [esp+0x50], 0x03
    if ((ua & ub) != 0) {  // 006F1BF2 jz 0x006F1C08
        c.eax = R32(c.esp + 0x14u);  // 006F1BF4 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 006F1BF8 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x24u;  // 006F1BFB lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.eax);  // 006F1BFF mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x006F1C08);  // 006F1C03 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_006F1C87;  // 006F1C0A jz 0x006F1C87
    if (c.ebp < R32(c.esp + 0x38u)) {  // 006F1C10 jnb 0x006F1C1B
        c.edx = R32(c.esp + 0x30u);  // 006F1C12 mov edx, [esp+0x30]
        c.eax = c.edi + c.edx * 1;  // 006F1C16 lea eax, [edi+edx*1]
        goto loc_006F1C30;  // 006F1C19 jmp 0x006F1C30
    }
    c.eax = c.esi + 0x3u;  // 006F1C1B lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F1C1E push eax
    Push(c, c.esi);  // 006F1C1F push esi
    c.ecx = c.esp + 0x38u;  // 006F1C20 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006F1C29);  // 006F1C24 call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 006F1C29 mov ecx, [esp+0x30]
    c.eax = c.edi + c.ecx * 1;  // 006F1C2D lea eax, [edi+ecx*1]
loc_006F1C30:
    c.eax = R32(c.eax);  // 006F1C30 mov eax, [eax]
    Push(c, c.eax);  // 006F1C32 push eax
    CallAt(c, R32(0x922210u), 0x006F1C39);  // 006F1C33 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F1C39 add esp, 0x04
    if (c.eax == 0) goto loc_006F1C87;  // 006F1C3E jz 0x006F1C87
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006F1C40 movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x28u;  // 006F1C48 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F1C4C push edx
    c.eax = c.esp + 0x17u;  // 006F1C4D lea eax, [esp+0x17]
    Push(c, c.eax);  // 006F1C51 push eax
    Push(c, c.ebp);  // 006F1C52 push ebp
    c.ecx = c.esp + 0x3Cu;  // 006F1C53 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F1C57 movss [esp+0x34], xmm0
    W8(c.esp + 0x1Fu, uint8_t(0x1u));  // 006F1C5D mov byte ptr [esp+0x1F], 0x01
    CallAt(c, 0x0045CB70, 0x006F1C67);  // 006F1C62 call 0x0045CB70
    c.edx = R32(c.eax);  // 006F1C67 mov edx, [eax]
    Push(c, c.ecx);  // 006F1C69 push ecx
    c.ecx = c.esp;  // 006F1C6A mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 006F1C6C mov [esp+0x38], esp
    Push(c, 0x6ED1D0u);  // 006F1C70 push 0x6ED1D0
    Push(c, 0x0u);  // 006F1C75 push 0x00
    Push(c, 0x0u);  // 006F1C77 push 0x00
    Push(c, 0x0u);  // 006F1C79 push 0x00
    Push(c, 0x0u);  // 006F1C7B push 0x00
    W32(c.ecx, c.edx);  // 006F1C7D mov [ecx], edx
    CallAt(c, 0x004B0B70, 0x006F1C84);  // 006F1C7F call 0x004B0B70
    c.esp = c.esp + 0x20u;  // 006F1C84 add esp, 0x20
loc_006F1C87:
    c.ebp = 0u;  // 006F1C87 xor ebp, ebp
loc_006F1C89:
    c.ecx = R32(c.esp + 0x38u);  // 006F1C89 mov ecx, [esp+0x38]
    c.esi = c.esi + 1u;  // 006F1C8D inc esi
    c.edx = 0u;  // 006F1C8E xor edx, edx
    c.eax = c.esi - 0x1u;  // 006F1C90 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006F1C93 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006F1C98 setl dl
    c.eax = c.edx;  // 006F1C9B mov eax, edx
    if (c.eax != c.ebp) goto loc_006F19F0;  // 006F1C9F jnz 0x006F19F0
loc_006F1CA5:
    c.eax = R32(c.esp + 0x30u);  // 006F1CA5 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006F1CAB mov byte ptr [esp+0x50], 0x01
    if (ua != ub) {  // 006F1CB0 jz 0x006F1CBB
        Push(c, c.eax);  // 006F1CB2 push eax
        CallAt(c, 0x002F5E10, 0x006F1CB8);  // 006F1CB3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F1CB8 add esp, 0x04
    }
    c.eax = R32(0x921FDCu);  // 006F1CBB mov eax, [0x00921FDC]
loc_006F1CC0:
    c.esi = R32(c.esp + 0x60u);  // 006F1CC0 mov esi, [esp+0x60]
    c.ecx = 0u;  // 006F1CC4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.ebp)) ? 1u : 0u);  // 006F1CC8 setnle cl
    if (c.ecx != c.ebp) {  // 006F1CCD jz 0x006F1CD5
        c.ecx = R32(c.eax + 0x994u);  // 006F1CCF mov ecx, [eax+0x994]
    }
    W8(c.eax + 0x981u, uint8_t(0x1u));  // 006F1CD5 mov byte ptr [eax+0x981], 0x01
loc_006F1CDC:
    c.ecx = c.esp + 0x68u;  // 006F1CDC lea ecx, [esp+0x68]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 006F1CE0 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x006F1CEA);  // 006F1CE5 call 0x0011D640
    c.ecx = c.esp + 0x6Cu;  // 006F1CEA lea ecx, [esp+0x6C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006F1CEE mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F1CFB);  // 006F1CF6 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 006F1CFB mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 006F1CFF pop edi
    c.esi = Pop(c);  // 006F1D00 pop esi
    c.ebp = Pop(c);  // 006F1D01 pop ebp
    W32(c.fs_base, c.ecx);  // 006F1D02 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F1D09 pop ebx
    c.esp = c.esp + 0x44u;  // 006F1D0A add esp, 0x44
    return Ret(c);  // 006F1D0D ret
}

// BroLvl_mons1_StukaBridgeBomb (006F6F40): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_SetModel ("stuka_bomb"), ScrWait_NotifyName ("bomb drop2"), the script interface's GScr_PlaySoundWithNotify ("MON_E02LAA_HAW_Wegotcompa"), the script interface's GScr_Unlink, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, ScrWait_NotifyName ("movedone"), the script interface's GScr_Delete, the script interface's GScr_PlaySound ("exp_bridge_bomb"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_GetEntArray ("bridge_blowout"), the script interface's GScr_Delete, Scr_Wait, the script interface's GScr_GetEntArray ("bomb_drop2"), the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, ScrIface_Jump9E8 ("BAN_KEL_Wherearethey"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlaySoundWithNotify, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E02LAB_HAW_Patrolsfro"), Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_mons1_StukaBridgeBomb(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F6F40 push 0xFFFFFFFF
    Push(c, 0x361B99u);  // 006F6F42 push 0x361B99
    c.eax = R32(c.fs_base);  // 006F6F47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F6F4D push eax
    W32(c.fs_base, c.esp);  // 006F6F4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006F6F55 sub esp, 0x20
    Push(c, c.ebx);  // 006F6F58 push ebx
    Push(c, c.esi);  // 006F6F59 push esi
    Push(c, c.edi);  // 006F6F5A push edi
    Push(c, 0x83AB98u);  // 006F6F5B push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 006F6F60 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F6F69);  // 006F6F64 call 0x0011EB50
    c.ebx = R32(c.esp + 0x3Cu);  // 006F6F69 mov ebx, [esp+0x3C]
    c.eax = c.esp + 0x20u;  // 006F6F6D lea eax, [esp+0x20]
    Push(c, c.ebx);  // 006F6F71 push ebx
    Push(c, c.eax);  // 006F6F72 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 006F6F73 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922B20u), 0x006F6F81);  // 006F6F7B call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F6F81 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 006F6F83 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F6F87 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 006F6F8A mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 006F6F8E mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006F6F91 push 0x00
    c.ecx = c.esp + 0x20u;  // 006F6F93 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F6F97 push ecx
    c.edx = c.esp + 0x1Cu;  // 006F6F98 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006F6F9C push edx
    W32(c.esp + 0x30u, c.eax);  // 006F6F9D mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x006F6FA7);  // 006F6FA1 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006F6FA7 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006F6FAA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006F6FAD lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006F6FB1 mov esi, eax
    W32(c.esp + 0x34u, c.edi);  // 006F6FB3 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F6FBC);  // 006F6FB7 call 0x0011D640
    Push(c, c.ebx);  // 006F6FBC push ebx
    Push(c, c.esi);  // 006F6FBD push esi
    CallAt(c, R32(0x9224FCu), 0x006F6FC4);  // 006F6FBE call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 006F6FC4 add esp, 0x08
    Push(c, 0x7F766Cu);  // 006F6FC7 push 0x7F766C
    c.ecx = c.esp + 0x10u;  // 006F6FCC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F6FD5);  // 006F6FD0 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F6FD5 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9F0u);  // 006F6FDA mov eax, [eax+0x9F0]
    Push(c, c.eax);  // 006F6FE0 push eax
    c.ecx = c.esp + 0x10u;  // 006F6FE1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006F6FE5 push ecx
    Push(c, c.esi);  // 006F6FE6 push esi
    W32(c.esp + 0x40u, 0x1u);  // 006F6FE7 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922548u), 0x006F6FF5);  // 006F6FEF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006F6FF5 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006F6FF8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F6FFC mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F7005);  // 006F7000 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006F7005 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006F700C jz 0x006F7013
        c.ecx = c.eax + 0x4u;  // 006F700E lea ecx, [eax+0x04]
        goto loc_006F7015;  // 006F7011 jmp 0x006F7015
    }
    c.ecx = 0u;  // 006F7013 xor ecx, ecx
loc_006F7015:
    c.edx = R32(c.ecx);  // 006F7015 mov edx, [ecx]
    Push(c, 0x81B6ACu);  // 006F7017 push 0x81B6AC
    Push(c, c.ecx);  // 006F701C push ecx
    c.eax = c.esp;  // 006F701D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F701F mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006F7023 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006F702A);  // 006F7025 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006F702A add esp, 0x08
    Push(c, 0x81B690u);  // 006F702D push 0x81B690
    c.ecx = c.esp + 0x10u;  // 006F7032 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F703B);  // 006F7036 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F703B mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006F7040 mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006F7046 push 0x00
    Push(c, 0x0u);  // 006F7048 push 0x00
    c.ecx = c.esp + 0x14u;  // 006F704A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F704E push ecx
    Push(c, c.eax);  // 006F704F push eax
    W32(c.esp + 0x44u, 0x2u);  // 006F7050 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x92220Cu), 0x006F705E);  // 006F7058 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F705E add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006F7061 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F7065 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F706E);  // 006F7069 call 0x0011D640
    Push(c, c.esi);  // 006F706E push esi
    CallAt(c, R32(0x92250Cu), 0x006F7075);  // 006F706F call [0x0092250C]
    c.ebx = R32(c.esp + 0x44u);  // 006F7075 mov ebx, [esp+0x44]
    c.edx = c.esp + 0x24u;  // 006F7079 lea edx, [esp+0x24]
    Push(c, c.ebx);  // 006F707D push ebx
    Push(c, c.edx);  // 006F707E push edx
    CallAt(c, R32(0x922B20u), 0x006F7085);  // 006F707F call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F7085 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 006F7087 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F708B mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x50u);  // 006F708E mov ecx, [esp+0x50]
    Push(c, 0x0u);  // 006F7092 push 0x00
    Push(c, 0x0u);  // 006F7094 push 0x00
    W32(c.esp + 0x2Cu, c.edx);  // 006F7096 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006F709A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006F709D push ecx
    c.edx = c.esp + 0x2Cu;  // 006F709E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006F70A2 push edx
    Push(c, c.esi);  // 006F70A3 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 006F70A4 mov [esp+0x3C], eax
    CallAt(c, R32(0x922794u), 0x006F70AE);  // 006F70A8 call [0x00922794]
    c.esp = c.esp + 0x20u;  // 006F70AE add esp, 0x20
    Push(c, 0x83AC7Cu);  // 006F70B1 push 0x83AC7C
    Push(c, c.ecx);  // 006F70B6 push ecx
    c.eax = c.esp;  // 006F70B7 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006F70B9 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 006F70BD mov [eax], esi
    CallAt(c, 0x0011E750, 0x006F70C4);  // 006F70BF call 0x0011E750
    Push(c, c.esi);  // 006F70C4 push esi
    CallAt(c, R32(0x922540u), 0x006F70CB);  // 006F70C5 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 006F70CB add esp, 0x0C
    Push(c, 0x81B680u);  // 006F70CE push 0x81B680
    c.ecx = c.esp + 0x48u;  // 006F70D3 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006F70DC);  // 006F70D7 call 0x0011EB50
    Push(c, 0x0u);  // 006F70DC push 0x00
    Push(c, 0x0u);  // 006F70DE push 0x00
    Push(c, 0x0u);  // 006F70E0 push 0x00
    c.eax = c.esp + 0x50u;  // 006F70E2 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006F70E6 push eax
    Push(c, c.ebx);  // 006F70E7 push ebx
    W32(c.esp + 0x48u, 0x3u);  // 006F70E8 mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x9221DCu), 0x006F70F6);  // 006F70F0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006F70F6 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006F70F9 lea ecx, [esp+0x44]
    W32(c.esp + 0x34u, c.edi);  // 006F70FD mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F7106);  // 006F7101 call 0x0011D640
    c.ecx = R32(0x921FFCu);  // 006F7106 mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 006F710C push ecx
    c.edx = c.esp + 0x24u;  // 006F710D lea edx, [esp+0x24]
    Push(c, c.edx);  // 006F7111 push edx
    CallAt(c, R32(0x922B20u), 0x006F7118);  // 006F7112 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F7118 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 006F711A mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F711E mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 006F7121 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 006F7125 mov eax, [eax+0x08]
    Push(c, 0x44834000u);  // 006F7128 push 0x44834000
    c.ecx = c.esp + 0x20u;  // 006F712D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F7131 push ecx
    Push(c, 0x3F99999Au);  // 006F7132 push 0x3F99999A
    Push(c, 0x3E99999Au);  // 006F7137 push 0x3E99999A
    W32(c.esp + 0x34u, c.eax);  // 006F713C mov [esp+0x34], eax
    CallAt(c, R32(0x922444u), 0x006F7146);  // 006F7140 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 006F7146 add esp, 0x18
    Push(c, 0x81B670u);  // 006F7149 push 0x81B670
    c.ecx = c.esp + 0x48u;  // 006F714E lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006F7157);  // 006F7152 call 0x0011EB50
    Push(c, 0x0u);  // 006F7157 push 0x00
    Push(c, 0x0u);  // 006F7159 push 0x00
    Push(c, 0x0u);  // 006F715B push 0x00
    c.edx = c.esp + 0x50u;  // 006F715D lea edx, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 006F7161 push 0xD786B4C
    Push(c, c.edx);  // 006F7166 push edx
    W32(c.esp + 0x48u, 0x4u);  // 006F7167 mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221C4u), 0x006F7175);  // 006F716F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F7175 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006F7178 lea ecx, [esp+0x44]
    c.esi = c.eax;  // 006F717C mov esi, eax
    W32(c.esp + 0x34u, c.edi);  // 006F717E mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F7187);  // 006F7182 call 0x0011D640
    Push(c, c.esi);  // 006F7187 push esi
    CallAt(c, R32(0x922540u), 0x006F718E);  // 006F7188 call [0x00922540]
    Push(c, 0x3ECCCCCDu);  // 006F718E push 0x3ECCCCCD
    CallAt(c, 0x0011E4F0, 0x006F7198);  // 006F7193 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006F7198 add esp, 0x08
    Push(c, 0x81B664u);  // 006F719B push 0x81B664
    c.ecx = c.esp + 0x48u;  // 006F71A0 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006F71A9);  // 006F71A4 call 0x0011EB50
    Push(c, 0x0u);  // 006F71A9 push 0x00
    Push(c, 0x0u);  // 006F71AB push 0x00
    Push(c, 0x0u);  // 006F71AD push 0x00
    c.eax = c.esp + 0x50u;  // 006F71AF lea eax, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 006F71B3 push 0xD786B4C
    Push(c, c.eax);  // 006F71B8 push eax
    W32(c.esp + 0x48u, 0x5u);  // 006F71B9 mov dword ptr [esp+0x48], 0x05
    CallAt(c, R32(0x9221C4u), 0x006F71C7);  // 006F71C1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F71C7 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006F71CA lea ecx, [esp+0x44]
    c.esi = c.eax;  // 006F71CE mov esi, eax
    W32(c.esp + 0x34u, c.edi);  // 006F71D0 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F71D9);  // 006F71D4 call 0x0011D640
    Push(c, 0x7F7ABCu);  // 006F71D9 push 0x7F7ABC
    c.ecx = c.esp + 0x48u;  // 006F71DE lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006F71E7);  // 006F71E2 call 0x0011EB50
    Push(c, 0x0u);  // 006F71E7 push 0x00
    Push(c, 0x0u);  // 006F71E9 push 0x00
    Push(c, 0x0u);  // 006F71EB push 0x00
    c.ecx = c.esp + 0x50u;  // 006F71ED lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006F71F1 push ecx
    Push(c, c.esi);  // 006F71F2 push esi
    W32(c.esp + 0x48u, 0x6u);  // 006F71F3 mov dword ptr [esp+0x48], 0x06
    CallAt(c, R32(0x9221DCu), 0x006F7201);  // 006F71FB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006F7201 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006F7204 lea ecx, [esp+0x44]
    W32(c.esp + 0x34u, c.edi);  // 006F7208 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F7211);  // 006F720C call 0x0011D640
    c.edx = R32(0x921FFCu);  // 006F7211 mov edx, [0x00921FFC]
    Push(c, c.edx);  // 006F7217 push edx
    c.eax = c.esp + 0x24u;  // 006F7218 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006F721C push eax
    CallAt(c, R32(0x922B20u), 0x006F7223);  // 006F721D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F7223 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 006F7225 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F7229 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 006F722C push 0x44834000
    c.ecx = c.esp + 0x20u;  // 006F7231 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F7235 push ecx
    W32(c.esp + 0x28u, c.edx);  // 006F7236 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 006F723A mov eax, [eax+0x08]
    Push(c, 0x3F99999Au);  // 006F723D push 0x3F99999A
    Push(c, 0x3E99999Au);  // 006F7242 push 0x3E99999A
    W32(c.esp + 0x34u, c.eax);  // 006F7247 mov [esp+0x34], eax
    CallAt(c, R32(0x922444u), 0x006F7251);  // 006F724B call [0x00922444]
    Push(c, 0x40000000u);  // 006F7251 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006F725B);  // 006F7256 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006F725B add esp, 0x1C
    Push(c, 0x81B64Cu);  // 006F725E push 0x81B64C
    c.ecx = c.esp + 0x48u;  // 006F7263 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006F726C);  // 006F7267 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006F726C mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 006F7272 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 006F7278 push eax
    W32(c.esp + 0x38u, 0x7u);  // 006F7279 mov dword ptr [esp+0x38], 0x07
    CallAt(c, 0x0011DB20, 0x006F7286);  // 006F7281 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7286 add esp, 0x04
    if (c.eax == 0) {  // 006F728B jnz 0x006F7292
        c.eax = 0x922E94u;  // 006F728D mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7292 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7297 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F729E);  // 006F7299 call 0x0045CD50
    c.esi = c.eax;  // 006F729E mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F72A0 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006F72A5 jnbe 0x006F72B2
        Push(c, 0x4u);  // 006F72A7 push 0x04
        Push(c, 0x1u);  // 006F72A9 push 0x01
        c.ecx = c.esi;  // 006F72AB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F72B2);  // 006F72AD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006F72B2 mov esi, [esi]
    c.eax = R32(c.esi);  // 006F72B4 mov eax, [esi]
    Push(c, 0x0u);  // 006F72B6 push 0x00
    Push(c, 0xDFB0A493u);  // 006F72B8 push 0xDFB0A493
    c.ecx = c.esp + 0x4Cu;  // 006F72BD lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006F72C1 push ecx
    Push(c, c.eax);  // 006F72C2 push eax
    CallAt(c, R32(0x92220Cu), 0x006F72C9);  // 006F72C3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F72C9 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 006F72CC lea ecx, [esp+0x44]
    W32(c.esp + 0x34u, c.edi);  // 006F72D0 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F72D9);  // 006F72D4 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006F72D9 mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 006F72DF mov eax, 0xDFB0A493
    Push(c, c.eax);  // 006F72E4 push eax
    c.eax = R32(c.edx + 0x9CCu);  // 006F72E5 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 006F72EB push eax
    CallAt(c, 0x0011DB20, 0x006F72F1);  // 006F72EC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F72F1 add esp, 0x04
    if (c.eax == 0) {  // 006F72F6 jnz 0x006F72FD
        c.eax = 0x922E94u;  // 006F72F8 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F72FD push 0x2D315AF3
    c.ecx = c.eax;  // 006F7302 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7309);  // 006F7304 call 0x0045CD50
    c.esi = c.eax;  // 006F7309 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F730B mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006F7310 jnbe 0x006F731D
        Push(c, 0x4u);  // 006F7312 push 0x04
        Push(c, 0x1u);  // 006F7314 push 0x01
        c.ecx = c.esi;  // 006F7316 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F731D);  // 006F7318 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006F731D mov esi, [esi]
    Push(c, c.ecx);  // 006F731F push ecx
    c.ecx = R32(c.esi);  // 006F7320 mov ecx, [esi]
    c.eax = c.esp;  // 006F7322 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006F7324 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 006F7328 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F732F);  // 006F732A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F732F add esp, 0x08
    Push(c, 0x81B630u);  // 006F7332 push 0x81B630
    c.ecx = c.esp + 0x14u;  // 006F7337 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F7340);  // 006F733B call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006F7340 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006F7346 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006F734C push 0x00
    Push(c, 0xDFB0A493u);  // 006F734E push 0xDFB0A493
    c.ecx = c.esp + 0x18u;  // 006F7353 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006F7357 push ecx
    Push(c, c.eax);  // 006F7358 push eax
    W32(c.esp + 0x44u, 0x8u);  // 006F7359 mov dword ptr [esp+0x44], 0x08
    CallAt(c, R32(0x92220Cu), 0x006F7367);  // 006F7361 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F7367 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006F736A lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 006F736E mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F7377);  // 006F7372 call 0x0011D640
    Push(c, 0x41700000u);  // 006F7377 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x006F7381);  // 006F737C call 0x0011E4F0
    Push(c, c.ebx);  // 006F7381 push ebx
    CallAt(c, R32(0x922540u), 0x006F7388);  // 006F7382 call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 006F7388 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006F738C add esp, 0x08
    c.edi = Pop(c);  // 006F738F pop edi
    c.esi = Pop(c);  // 006F7390 pop esi
    W32(c.fs_base, c.ecx);  // 006F7391 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F7398 pop ebx
    c.esp = c.esp + 0x2Cu;  // 006F7399 add esp, 0x2C
    return Ret(c);  // 006F739C ret
}

// BroLvl_mons1_Event4Mortars (006FAB50): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), the script interface's GScr_GetEntArray ("event4_mortarwall"), Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_GetEntArray ("event4_mortars1"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_WaitTill, Scr_StartThread_ent_ptrvec_ORAN, Scr_Free (notify hashes 0xFFFFFFFF, 0x8FF01D8D, 0x38AA43DC); threads of BroScr_PathMoverFromTargetChain, BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_mons1_Event4Mortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FAB50 push 0xFFFFFFFF
    Push(c, 0x361E7Du);  // 006FAB52 push 0x361E7D
    c.eax = R32(c.fs_base);  // 006FAB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FAB5D push eax
    W32(c.fs_base, c.esp);  // 006FAB5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006FAB65 sub esp, 0x34
    Push(c, c.ebx);  // 006FAB68 push ebx
    Push(c, c.ebp);  // 006FAB69 push ebp
    Push(c, c.esi);  // 006FAB6A push esi
    c.esi = R32(0x921FDCu);  // 006FAB6B mov esi, [0x00921FDC]
    Push(c, c.edi);  // 006FAB71 push edi
    c.eax = c.esp + 0x10u;  // 006FAB72 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FAB76 push eax
    c.ecx = c.esp + 0x18u;  // 006FAB77 lea ecx, [esp+0x18]
    c.esi = c.esi + 0x2E8u;  // 006FAB7B add esi, 0x2E8
    Push(c, c.ecx);  // 006FAB81 push ecx
    c.ebx = 0xA0739854u;  // 006FAB82 mov ebx, 0xA0739854
    c.ecx = c.esi;  // 006FAB87 mov ecx, esi
    W32(c.esp + 0x18u, c.ebx);  // 006FAB89 mov [esp+0x18], ebx
    CallAt(c, 0x0045E6D0, 0x006FAB92);  // 006FAB8D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FAB92 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 006FAB95 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 006FAB9B jnz 0x006FABBE
        c.edx = R32(0x922EC0u);  // 006FAB9D mov edx, [0x00922EC0]
        c.eax = c.esp + 0x30u;  // 006FABA3 lea eax, [esp+0x30]
        Push(c, c.eax);  // 006FABA7 push eax
        c.ecx = c.esp + 0x2Cu;  // 006FABA8 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006FABAC push ecx
        c.ecx = c.esi;  // 006FABAD mov ecx, esi
        W32(c.esp + 0x38u, c.ebx);  // 006FABAF mov [esp+0x38], ebx
        W32(c.esp + 0x3Cu, c.edx);  // 006FABB3 mov [esp+0x3C], edx
        CallAt(c, 0x004608A0, 0x006FABBC);  // 006FABB7 call 0x004608A0
        c.eax = R32(c.eax);  // 006FABBC mov eax, [eax]
    }
    c.ebp = 0u;  // 006FABBE xor ebp, ebp
    W32(c.eax + 0xCu, c.ebp);  // 006FABC0 mov [eax+0x0C], ebp
    c.esi = R32(0x921FDCu);  // 006FABC3 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 006FABC9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FABCD push edx
    c.eax = c.esp + 0x14u;  // 006FABCE lea eax, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 006FABD2 add esi, 0x208
    Push(c, c.eax);  // 006FABD8 push eax
    c.ecx = c.esi;  // 006FABD9 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 006FABDB mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x006FABE4);  // 006FABDF call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FABE4 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006FABE7 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006FABED jnz 0x006FAC10
        c.ecx = R32(0x922EC0u);  // 006FABEF mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x30u;  // 006FABF5 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006FABF9 push edx
        c.eax = c.esp + 0x2Cu;  // 006FABFA lea eax, [esp+0x2C]
        W32(c.esp + 0x38u, c.ecx);  // 006FABFE mov [esp+0x38], ecx
        Push(c, c.eax);  // 006FAC02 push eax
        c.ecx = c.esi;  // 006FAC03 mov ecx, esi
        W32(c.esp + 0x38u, c.ebx);  // 006FAC05 mov [esp+0x38], ebx
        CallAt(c, 0x004608A0, 0x006FAC0E);  // 006FAC09 call 0x004608A0
        c.eax = R32(c.eax);  // 006FAC0E mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 006FAC10 mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921FDCu);  // 006FAC17 mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x14u;  // 006FAC1D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006FAC21 push ecx
    c.edx = c.esp + 0x14u;  // 006FAC22 lea edx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 006FAC26 add esi, 0x71C
    Push(c, c.edx);  // 006FAC2C push edx
    c.ecx = c.esi;  // 006FAC2D mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 006FAC2F mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x006FAC38);  // 006FAC33 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FAC38 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006FAC3B mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006FAC41 jnz 0x006FAC63
        c.eax = R32(0x922EC0u);  // 006FAC43 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x30u;  // 006FAC48 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006FAC4C push ecx
        c.edx = c.esp + 0x2Cu;  // 006FAC4D lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006FAC51 push edx
        c.ecx = c.esi;  // 006FAC52 mov ecx, esi
        W32(c.esp + 0x38u, c.ebx);  // 006FAC54 mov [esp+0x38], ebx
        W32(c.esp + 0x3Cu, c.eax);  // 006FAC58 mov [esp+0x3C], eax
        CallAt(c, 0x004608A0, 0x006FAC61);  // 006FAC5C call 0x004608A0
        c.eax = R32(c.eax);  // 006FAC61 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 006FAC63 mov [eax+0x0C], ebp
    c.ecx = R32(0x921FDCu);  // 006FAC66 mov ecx, [0x00921FDC]
    Push(c, 0x7F7C7Cu);  // 006FAC6C push 0x7F7C7C
    c.eax = c.esp + 0x18u;  // 006FAC71 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006FAC75 push eax
    c.ecx = c.ecx + 0x488u;  // 006FAC76 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.ebx);  // 006FAC7C mov [esp+0x1C], ebx
    CallAt(c, 0x00461120, 0x006FAC85);  // 006FAC80 call 0x00461120
    c.ecx = c.eax;  // 006FAC85 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FAC8C);  // 006FAC87 call 0x0011DD20
    c.esi = R32(0x921FDCu);  // 006FAC8C mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x14u;  // 006FAC92 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006FAC96 push ecx
    c.edx = c.esp + 0x14u;  // 006FAC97 lea edx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 006FAC9B add esi, 0x2E8
    c.edi = 0xD4F7F8B4u;  // 006FACA1 mov edi, 0xD4F7F8B4
    Push(c, c.edx);  // 006FACA6 push edx
    c.ecx = c.esi;  // 006FACA7 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 006FACA9 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x006FACB2);  // 006FACAD call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FACB2 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006FACB5 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006FACBB jnz 0x006FACDD
        c.eax = R32(0x922EC0u);  // 006FACBD mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x30u;  // 006FACC2 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006FACC6 push ecx
        c.edx = c.esp + 0x2Cu;  // 006FACC7 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006FACCB push edx
        c.ecx = c.esi;  // 006FACCC mov ecx, esi
        W32(c.esp + 0x38u, c.edi);  // 006FACCE mov [esp+0x38], edi
        W32(c.esp + 0x3Cu, c.eax);  // 006FACD2 mov [esp+0x3C], eax
        CallAt(c, 0x004608A0, 0x006FACDB);  // 006FACD6 call 0x004608A0
        c.eax = R32(c.eax);  // 006FACDB mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 006FACDD mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921FDCu);  // 006FACE4 mov esi, [0x00921FDC]
    c.eax = c.esp + 0x14u;  // 006FACEA lea eax, [esp+0x14]
    Push(c, c.eax);  // 006FACEE push eax
    c.ecx = c.esp + 0x14u;  // 006FACEF lea ecx, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 006FACF3 add esi, 0x208
    Push(c, c.ecx);  // 006FACF9 push ecx
    c.ecx = c.esi;  // 006FACFA mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 006FACFC mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x006FAD05);  // 006FAD00 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FAD05 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006FAD08 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006FAD0E jnz 0x006FAD31
        c.edx = R32(0x922EC0u);  // 006FAD10 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x30u;  // 006FAD16 lea eax, [esp+0x30]
        Push(c, c.eax);  // 006FAD1A push eax
        c.ecx = c.esp + 0x2Cu;  // 006FAD1B lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006FAD1F push ecx
        c.ecx = c.esi;  // 006FAD20 mov ecx, esi
        W32(c.esp + 0x38u, c.edi);  // 006FAD22 mov [esp+0x38], edi
        W32(c.esp + 0x3Cu, c.edx);  // 006FAD26 mov [esp+0x3C], edx
        CallAt(c, 0x004608A0, 0x006FAD2F);  // 006FAD2A call 0x004608A0
        c.eax = R32(c.eax);  // 006FAD2F mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 006FAD31 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921FDCu);  // 006FAD38 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 006FAD3E lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FAD42 push edx
    c.eax = c.esp + 0x14u;  // 006FAD43 lea eax, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 006FAD47 add esi, 0x71C
    Push(c, c.eax);  // 006FAD4D push eax
    c.ecx = c.esi;  // 006FAD4E mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 006FAD50 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x006FAD59);  // 006FAD54 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FAD59 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006FAD5C mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006FAD62 jnz 0x006FAD85
        c.ecx = R32(0x922EC0u);  // 006FAD64 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x30u;  // 006FAD6A lea edx, [esp+0x30]
        Push(c, c.edx);  // 006FAD6E push edx
        c.eax = c.esp + 0x2Cu;  // 006FAD6F lea eax, [esp+0x2C]
        W32(c.esp + 0x38u, c.ecx);  // 006FAD73 mov [esp+0x38], ecx
        Push(c, c.eax);  // 006FAD77 push eax
        c.ecx = c.esi;  // 006FAD78 mov ecx, esi
        W32(c.esp + 0x38u, c.edi);  // 006FAD7A mov [esp+0x38], edi
        CallAt(c, 0x004608A0, 0x006FAD83);  // 006FAD7E call 0x004608A0
        c.eax = R32(c.eax);  // 006FAD83 mov eax, [eax]
    }
    Push(c, 0x7F7C7Cu);  // 006FAD85 push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 006FAD8A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006FAD8E push ecx
    W32(c.eax + 0xCu, c.ebp);  // 006FAD8F mov [eax+0x0C], ebp
    c.ecx = R32(0x921FDCu);  // 006FAD92 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x488u;  // 006FAD98 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.edi);  // 006FAD9E mov [esp+0x1C], edi
    CallAt(c, 0x00461120, 0x006FADA7);  // 006FADA2 call 0x00461120
    c.ecx = c.eax;  // 006FADA7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FADAE);  // 006FADA9 call 0x0011DD20
    Push(c, 0x81BBCCu);  // 006FADAE push 0x81BBCC
    c.ecx = c.esp + 0x14u;  // 006FADB3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FADBC);  // 006FADB7 call 0x0011EB50
    Push(c, c.ebp);  // 006FADBC push ebp
    Push(c, c.ebp);  // 006FADBD push ebp
    Push(c, c.ebp);  // 006FADBE push ebp
    c.edx = c.esp + 0x1Cu;  // 006FADBF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006FADC3 push 0xD786B4C
    Push(c, c.edx);  // 006FADC8 push edx
    W32(c.esp + 0x60u, c.ebp);  // 006FADC9 mov [esp+0x60], ebp
    CallAt(c, R32(0x9221C4u), 0x006FADD3);  // 006FADCD call [0x009221C4]
    c.esi = c.eax;  // 006FADD3 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006FADD5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006FADD8 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 006FADDC mov [esp+0x28], esi
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006FADE0 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FADED);  // 006FADE8 call 0x0011D640
    Push(c, c.esi);  // 006FADED push esi
    CallAt(c, R32(0x922214u), 0x006FADF4);  // 006FADEE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006FADF4 add esp, 0x04
    if (c.eax == 0) goto loc_006FAEBB;  // 006FADF9 jz 0x006FAEBB
    c.eax = R32(0x921FDCu);  // 006FADFF mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 006FAE06 jz 0x006FAE0D
        c.ecx = c.eax + 0x4u;  // 006FAE08 lea ecx, [eax+0x04]
        goto loc_006FAE0F;  // 006FAE0B jmp 0x006FAE0F
    }
    c.ecx = 0u;  // 006FAE0D xor ecx, ecx
loc_006FAE0F:
    LoadSS(c, 0, R32(0x83F1FCu));  // 006FAE0F movss xmm0, dword ptr [0x0083F1FC]
    c.eax = c.esp + 0x14u;  // 006FAE17 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006FAE1B push eax
    c.edx = c.esp + 0x14u;  // 006FAE1C lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FAE20 push edx
    c.eax = c.esp + 0x20u;  // 006FAE21 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006FAE25 push eax
    c.edx = c.esp + 0x28u;  // 006FAE26 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FAE2A push edx
    c.eax = c.esp + 0x30u;  // 006FAE2B lea eax, [esp+0x30]
    Push(c, c.eax);  // 006FAE2F push eax
    c.edx = c.esp + 0x38u;  // 006FAE30 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006FAE34 push edx
    c.eax = c.esp + 0x40u;  // 006FAE35 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006FAE39 push eax
    Push(c, c.ecx);  // 006FAE3A push ecx
    c.ecx = R32(c.ecx);  // 006FAE3B mov ecx, [ecx]
    c.eax = c.esp;  // 006FAE3D mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006FAE3F mov [esp+0x50], esp
    Push(c, 0x174D40u);  // 006FAE43 push 0x174D40
    Push(c, c.ebp);  // 006FAE48 push ebp
    Push(c, c.ebp);  // 006FAE49 push ebp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FAE4A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 006FAE50 movss xmm0, dword ptr [0x0083EC24]
    Push(c, c.ebp);  // 006FAE58 push ebp
    Push(c, c.ebp);  // 006FAE59 push ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006FAE5A movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, 0xFAu);  // 006FAE60 mov dword ptr [esp+0x4C], 0xFA
    W32(c.esp + 0x50u, 0x28Au);  // 006FAE68 mov dword ptr [esp+0x50], 0x28A
    W32(c.esp + 0x54u, 0x78u);  // 006FAE70 mov dword ptr [esp+0x54], 0x78
    W32(c.esp + 0x58u, c.ebx);  // 006FAE78 mov [esp+0x58], ebx
    W32(c.eax, c.ecx);  // 006FAE7C mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x006FAE83);  // 006FAE7E call 0x0045AB20
    c.eax = R32(0x921FDCu);  // 006FAE83 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x34u;  // 006FAE88 add esp, 0x34
    if (c.eax != c.ebp) {  // 006FAE8D jz 0x006FAE94
        c.ecx = c.eax + 0x4u;  // 006FAE8F lea ecx, [eax+0x04]
        goto loc_006FAE96;  // 006FAE92 jmp 0x006FAE96
    }
    c.ecx = 0u;  // 006FAE94 xor ecx, ecx
loc_006FAE96:
    c.edx = R32(c.ecx);  // 006FAE96 mov edx, [ecx]
    c.eax = 0xD5ED8D8Cu;  // 006FAE98 mov eax, 0xD5ED8D8C
    Push(c, c.eax);  // 006FAE9D push eax
    Push(c, c.ecx);  // 006FAE9E push ecx
    c.eax = c.esp;  // 006FAE9F mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006FAEA1 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006FAEA5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FAEAC);  // 006FAEA7 call 0x0011E570
    Push(c, 0x8FF01D8Du);  // 006FAEAC push 0x8FF01D8D
    Push(c, c.esi);  // 006FAEB1 push esi
    CallAt(c, R32(0x9221A4u), 0x006FAEB8);  // 006FAEB2 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006FAEB8 add esp, 0x10
loc_006FAEBB:
    W32(c.esp + 0x38u, c.ebp);  // 006FAEBB mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 006FAEBF mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 006FAEC3 mov [esp+0x40], ebp
    c.ebx = 0x1u;  // 006FAEC7 mov ebx, 0x01
    Push(c, 0x81BBBCu);  // 006FAECC push 0x81BBBC
    c.ecx = c.esp + 0x14u;  // 006FAED1 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebx);  // 006FAED5 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x006FAEDE);  // 006FAED9 call 0x0011EB50
    Push(c, c.ebp);  // 006FAEDE push ebp
    c.ecx = c.esp + 0x3Cu;  // 006FAEDF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006FAEE3 push ecx
    c.eax = 0xD786B4Cu;  // 006FAEE4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FAEE9 push eax
    c.edx = c.esp + 0x1Cu;  // 006FAEEA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006FAEEE push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 006FAEEF mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011F5D0, 0x006FAEF9);  // 006FAEF4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FAEF9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006FAEFC lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006FAF00 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006FAF09);  // 006FAF04 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006FAF09 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 006FAF10 jz 0x006FAF17
        c.ecx = c.eax + 0x4u;  // 006FAF12 lea ecx, [eax+0x04]
        goto loc_006FAF19;  // 006FAF15 jmp 0x006FAF19
    }
    c.ecx = 0u;  // 006FAF17 xor ecx, ecx
loc_006FAF19:
    c.eax = c.esp + 0x28u;  // 006FAF19 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006FAF1D push eax
    c.edx = c.esp + 0x28u;  // 006FAF1E lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FAF22 push edx
    c.eax = c.esp + 0x40u;  // 006FAF23 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006FAF27 push eax
    Push(c, c.ecx);  // 006FAF28 push ecx
    c.ecx = R32(c.ecx);  // 006FAF29 mov ecx, [ecx]
    c.eax = c.esp;  // 006FAF2B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006FAF2D mov [esp+0x40], esp
    Push(c, 0x170A90u);  // 006FAF31 push 0x170A90
    Push(c, c.ebp);  // 006FAF36 push ebp
    Push(c, c.ebp);  // 006FAF37 push ebp
    Push(c, c.ebp);  // 006FAF38 push ebp
    Push(c, c.ebp);  // 006FAF39 push ebp
    W32(c.esp + 0x4Cu, c.edi);  // 006FAF3A mov [esp+0x4C], edi
    W32(c.esp + 0x48u, 0x38AA43DCu);  // 006FAF3E mov dword ptr [esp+0x48], 0x38AA43DC
    W32(c.eax, c.ecx);  // 006FAF46 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FAF4D);  // 006FAF48 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FAF4D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FAF52 add esp, 0x24
    if (c.eax != c.ebp) {  // 006FAF57 jz 0x006FAF5E
        c.ecx = c.eax + 0x4u;  // 006FAF59 lea ecx, [eax+0x04]
        goto loc_006FAF60;  // 006FAF5C jmp 0x006FAF60
    }
    c.ecx = 0u;  // 006FAF5E xor ecx, ecx
loc_006FAF60:
    c.edx = R32(c.ecx);  // 006FAF60 mov edx, [ecx]
    c.eax = 0x38AA43DCu;  // 006FAF62 mov eax, 0x38AA43DC
    Push(c, c.eax);  // 006FAF67 push eax
    Push(c, c.ecx);  // 006FAF68 push ecx
    c.eax = c.esp;  // 006FAF69 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006FAF6B mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006FAF6F mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FAF76);  // 006FAF71 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006FAF76 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FAF7B add esp, 0x08
    if (c.eax != c.ebp) {  // 006FAF80 jz 0x006FAF87
        c.ecx = c.eax + 0x4u;  // 006FAF82 lea ecx, [eax+0x04]
        goto loc_006FAF89;  // 006FAF85 jmp 0x006FAF89
    }
    c.ecx = 0u;  // 006FAF87 xor ecx, ecx
loc_006FAF89:
    c.eax = c.esp + 0x38u;  // 006FAF89 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006FAF8D push eax
    Push(c, c.ecx);  // 006FAF8E push ecx
    c.ecx = R32(c.ecx);  // 006FAF8F mov ecx, [ecx]
    c.eax = c.esp;  // 006FAF91 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006FAF93 mov [esp+0x38], esp
    Push(c, 0x6EECE0u);  // 006FAF97 push 0x6EECE0
    Push(c, c.ebp);  // 006FAF9C push ebp
    Push(c, c.ebp);  // 006FAF9D push ebp
    Push(c, c.ebp);  // 006FAF9E push ebp
    Push(c, c.ebp);  // 006FAF9F push ebp
    W32(c.eax, c.ecx);  // 006FAFA0 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FAFA7);  // 006FAFA2 call 0x004B1850
    c.eax = R32(c.esp + 0x54u);  // 006FAFA7 mov eax, [esp+0x54]
    c.esp = c.esp + 0x1Cu;  // 006FAFAB add esp, 0x1C
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006FAFB0 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 006FAFB8 jz 0x006FAFC3
        Push(c, c.eax);  // 006FAFBA push eax
        CallAt(c, 0x002F5E10, 0x006FAFC0);  // 006FAFBB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FAFC0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 006FAFC3 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006FAFC7 pop edi
    c.esi = Pop(c);  // 006FAFC8 pop esi
    c.ebp = Pop(c);  // 006FAFC9 pop ebp
    W32(c.fs_base, c.ecx);  // 006FAFCA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FAFD1 pop ebx
    c.esp = c.esp + 0x40u;  // 006FAFD2 add esp, 0x40
    return Ret(c);  // 006FAFD5 ret
}

// BroLvl_mons1_Wait_G_CreateCodNote_end_mons (00705589): calls Scr_Wait, the script interface's G_CreateCodNote ("end_mons"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event11_endIGC_start"), Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetAnimname ("tag_player"), the script interface's GScr_LinkToTagWithOffset, the script interface's GScr_MoveTo, Scr_WaitTill, Ent_Call123900, the script interface's Ent_SetFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's G_FreeCodNote, the script interface's G_StartCodNote, the script interface's GScr_StopSound (2 times), Scr_HashName ("objective 13 complete"), the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetFloat_6c, the script interface's GScr_HudSetShader ("black"), the script interface's ScrHudElem_SetAlpha, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha, the script interface's Level_EndMission ("eilendorf") (notify hashes 0x3DCCCCCD, 0x825EA551, 0x3F000000, 0x656A7EDA, 0x40000000); sets to 1 the bytes +0x10, +0x971 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_mons1_Wait_G_CreateCodNote_end_mons(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp;  // 00705589 lea esp, [esp]
loc_00705590:
    Push(c, 0x3DCCCCCDu);  // 00705590 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0070559A);  // 00705595 call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 0070559A mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x870u)));  // 007055A0 mov al, byte ptr [edx+0x870]
    c.esp = c.esp + 0x4u;  // 007055A6 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00705590;  // 007055AB jz 0x00705590
    Push(c, 0x81C130u);  // 007055AD push 0x81C130
    c.ecx = c.esp + 0x90u;  // 007055B2 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x007055BE);  // 007055B9 call 0x0011EB50
    c.eax = R32(c.esp + 0x8Cu);  // 007055BE mov eax, [esp+0x8C]
    ua = c.eax;
    W32(c.esp + 0x80u, 0x2Du);  // 007055C7 mov dword ptr [esp+0x80], 0x2D
    if (ua != 0) {  // 007055D2 jz 0x007055D9
        c.eax = c.eax + 0x6u;  // 007055D4 add eax, 0x06
        goto loc_007055DB;  // 007055D7 jmp 0x007055DB
    }
    c.eax = 0u;  // 007055D9 xor eax, eax
loc_007055DB:
    Push(c, 0x1u);  // 007055DB push 0x01
    Push(c, 0x0u);  // 007055DD push 0x00
    Push(c, 0x0u);  // 007055DF push 0x00
    Push(c, 0x825EA551u);  // 007055E1 push 0x825EA551
    Push(c, c.eax);  // 007055E6 push eax
    CallAt(c, R32(0x922A30u), 0x007055ED);  // 007055E7 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 007055ED add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 007055F0 lea ecx, [esp+0x8C]
    c.ebx = c.eax;  // 007055F7 mov ebx, eax
    W32(c.esp + 0x80u, c.esi);  // 007055F9 mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x00705605);  // 00705600 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00705605 mov ecx, [0x00921FDC]
    if (c.ecx != 0) {  // 0070560D jz 0x00705614
        c.ecx = c.ecx + 0x4u;  // 0070560F add ecx, 0x04
        goto loc_00705616;  // 00705612 jmp 0x00705616
    }
    c.ecx = 0u;  // 00705614 xor ecx, ecx
loc_00705616:
    c.eax = 0x825EA551u;  // 00705616 mov eax, 0x825EA551
    Push(c, c.eax);  // 0070561B push eax
    Push(c, c.ecx);  // 0070561C push ecx
    c.ecx = R32(c.ecx);  // 0070561D mov ecx, [ecx]
    c.eax = c.esp;  // 0070561F mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 00705621 mov [esp+0x94], esp
    W32(c.eax, c.ecx);  // 00705628 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0070562F);  // 0070562A call 0x0011E570
    LoadSS(c, 0, R32(0x81C12Cu));  // 0070562F movss xmm0, dword ptr [0x0081C12C]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00705637 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x81C128u));  // 0070563D movss xmm0, dword ptr [0x0081C128]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00705645 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x81C124u));  // 0070564B movss xmm0, dword ptr [0x0081C124]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00705653 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x83EF10u));  // 00705659 movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00705661 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 00705667 movss xmm0, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x8u;  // 0070566F add esp, 0x08
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00705672 movss [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 00705678 xorps xmm0, xmm0
    Push(c, 0x81C10Cu);  // 0070567B push 0x81C10C
    c.ecx = c.esp + 0x90u;  // 00705680 lea ecx, [esp+0x90]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00705687 movss [esp+0x48], xmm0
    CallAt(c, 0x0011EB50, 0x00705692);  // 0070568D call 0x0011EB50
    Push(c, 0x0u);  // 00705692 push 0x00
    Push(c, 0x0u);  // 00705694 push 0x00
    Push(c, 0x0u);  // 00705696 push 0x00
    c.edx = c.esp + 0x98u;  // 00705698 lea edx, [esp+0x98]
    Push(c, 0xD786B4Cu);  // 0070569F push 0xD786B4C
    Push(c, c.edx);  // 007056A4 push edx
    W32(c.esp + 0x94u, 0x2Eu);  // 007056A5 mov dword ptr [esp+0x94], 0x2E
    CallAt(c, R32(0x9221C4u), 0x007056B6);  // 007056B0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007056B6 add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 007056B9 lea ecx, [esp+0x8C]
    c.edi = c.eax;  // 007056C0 mov edi, eax
    W32(c.esp + 0x80u, c.esi);  // 007056C2 mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x007056CE);  // 007056C9 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 007056CE mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007056D3 push eax
    Push(c, c.ecx);  // 007056D4 push ecx
    c.eax = c.esp;  // 007056D5 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 007056D7 mov [esp+0x94], esp
    W32(c.eax, c.edi);  // 007056DE mov [eax], edi
    CallAt(c, 0x0011E570, 0x007056E5);  // 007056E0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007056E5 add esp, 0x08
    Push(c, 0x83AB88u);  // 007056E8 push 0x83AB88
    c.ecx = c.esp + 0x90u;  // 007056ED lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x007056F9);  // 007056F4 call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 007056F9 mov eax, [0x00921FFC]
    Push(c, c.eax);  // 007056FE push eax
    c.ecx = c.esp + 0x70u;  // 007056FF lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00705703 push ecx
    W32(c.esp + 0x88u, 0x2Fu);  // 00705704 mov dword ptr [esp+0x88], 0x2F
    CallAt(c, R32(0x922B20u), 0x00705715);  // 0070570F call [0x00922B20]
    c.edx = R32(c.eax);  // 00705715 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00705717 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0070571B mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0070571E mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00705722 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00705725 push 0x00
    c.eax = c.esp + 0x54u;  // 00705727 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0070572B push eax
    c.ecx = c.esp + 0x9Cu;  // 0070572C lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 00705733 push ecx
    W32(c.esp + 0x64u, c.edx);  // 00705734 mov [esp+0x64], edx
    CallAt(c, R32(0x9222F0u), 0x0070573E);  // 00705738 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0070573E add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 00705741 lea ecx, [esp+0x8C]
    c.edi = c.eax;  // 00705748 mov edi, eax
    W32(c.esp + 0x80u, c.esi);  // 0070574A mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x00705756);  // 00705751 call 0x0011D640
    Push(c, 0x838A54u);  // 00705756 push 0x838A54
    c.ecx = c.esp + 0x90u;  // 0070575B lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x00705767);  // 00705762 call 0x0011EB50
    Push(c, c.ecx);  // 00705767 push ecx
    W32(c.esp + 0x84u, 0x30u);  // 00705768 mov dword ptr [esp+0x84], 0x30
    c.ecx = c.esp;  // 00705773 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00705775 mov [esp+0x34], esp
    c.edx = c.esp + 0x90u;  // 00705779 lea edx, [esp+0x90]
    Push(c, c.edx);  // 00705780 push edx
    CallAt(c, 0x0011D5E0, 0x00705786);  // 00705781 call 0x0011D5E0
    Push(c, c.edi);  // 00705786 push edi
    CallAt(c, R32(0x922C44u), 0x0070578D);  // 00705787 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0070578D add esp, 0x08
    c.ecx = c.esp + 0x8Cu;  // 00705790 lea ecx, [esp+0x8C]
    W32(c.esp + 0x80u, c.esi);  // 00705797 mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x007057A3);  // 0070579E call 0x0011D640
    Push(c, 0x82DFEBu);  // 007057A3 push 0x82DFEB
    c.ecx = c.esp + 0x90u;  // 007057A8 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x007057B4);  // 007057AF call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 007057B4 xorps xmm0, xmm0
    Push(c, 0x0u);  // 007057B7 push 0x00
    c.eax = c.esp + 0x4Cu;  // 007057B9 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 007057BD push eax
    c.eax = R32(0x921FFCu);  // 007057BE mov eax, [0x00921FFC]
    c.ecx = c.esp + 0x5Cu;  // 007057C3 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 007057C7 push ecx
    c.edx = c.esp + 0x98u;  // 007057C8 lea edx, [esp+0x98]
    Push(c, c.edx);  // 007057CF push edx
    Push(c, c.edi);  // 007057D0 push edi
    Push(c, c.eax);  // 007057D1 push eax
    W32(c.esp + 0x98u, 0x31u);  // 007057D2 mov dword ptr [esp+0x98], 0x31
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007057DD movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 007057E3 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 007057E9 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 007057EF movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 007057F5 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 007057FB movss [esp+0x74], xmm0
    CallAt(c, R32(0x9224F4u), 0x00705807);  // 00705801 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00705807 add esp, 0x18
    c.ecx = c.esp + 0x8Cu;  // 0070580A lea ecx, [esp+0x8C]
    W32(c.esp + 0x80u, c.esi);  // 00705811 mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x0070581D);  // 00705818 call 0x0011D640
    Push(c, 0x0u);  // 0070581D push 0x00
    Push(c, 0x0u);  // 0070581F push 0x00
    Push(c, 0x3F000000u);  // 00705821 push 0x3F000000
    c.ecx = c.esp + 0x6Cu;  // 00705826 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0070582A push ecx
    Push(c, c.edi);  // 0070582B push edi
    CallAt(c, R32(0x922794u), 0x00705832);  // 0070582C call [0x00922794]
    c.esp = c.esp + 0x14u;  // 00705832 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 00705835 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0070583A push eax
    Push(c, c.ecx);  // 0070583B push ecx
    c.eax = c.esp;  // 0070583C mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0070583E mov [esp+0x94], esp
    W32(c.eax, c.edi);  // 00705845 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0070584C);  // 00705847 call 0x0011E570
    LoadSS(c, 0, R32(0x83EB24u));  // 0070584C movss xmm0, dword ptr [0x0083EB24]
    c.ecx = R32(c.esp + 0x48u);  // 00705854 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 00705858 add esp, 0x04
    c.eax = c.esp;  // 0070585B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0070585D movss [eax], xmm0
    c.eax = R32(c.esp + 0x40u);  // 00705861 mov eax, [esp+0x40]
    W32(c.esp + 0x90u, c.esp);  // 00705865 mov [esp+0x90], esp
    c.esp = c.esp - 0xCu;  // 0070586C sub esp, 0x0C
    c.edx = c.esp;  // 0070586F mov edx, esp
    W32(c.edx, c.eax);  // 00705871 mov [edx], eax
    c.eax = R32(c.esp + 0x54u);  // 00705873 mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.ecx);  // 00705877 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0070587A push ecx
    c.ecx = R32(0x921FFCu);  // 0070587B mov ecx, [0x00921FFC]
    W32(c.edx + 0x8u, c.eax);  // 00705881 mov [edx+0x08], eax
    c.eax = c.esp;  // 00705884 mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 00705886 mov [esp+0xA0], esp
    W32(c.eax, c.ecx);  // 0070588D mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x00705894);  // 0070588F call 0x00128EF0
    c.edx = R32(0x921FFCu);  // 00705894 mov edx, [0x00921FFC]
    Push(c, 0x0u);  // 0070589A push 0x00
    Push(c, c.edx);  // 0070589C push edx
    CallAt(c, R32(0x92281Cu), 0x007058A3);  // 0070589D call [0x0092281C]
    c.eax = R32(0x921FFCu);  // 007058A3 mov eax, [0x00921FFC]
    Push(c, 0x0u);  // 007058A8 push 0x00
    Push(c, c.eax);  // 007058AA push eax
    CallAt(c, R32(0x922828u), 0x007058B1);  // 007058AB call [0x00922828]
    c.eax = R32(0x921FDCu);  // 007058B1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 007058B6 add esp, 0x24
    if (c.eax != 0) {  // 007058BB jz 0x007058C2
        c.eax = c.eax + 0x4u;  // 007058BD add eax, 0x04
        goto loc_007058C4;  // 007058C0 jmp 0x007058C4
    }
    c.eax = 0u;  // 007058C2 xor eax, eax
loc_007058C4:
    LoadSS(c, 0, R32(0x83EB20u));  // 007058C4 movss xmm0, dword ptr [0x0083EB20]
    c.edi = R32(c.eax);  // 007058CC mov edi, [eax]
    Push(c, 0x14u);  // 007058CE push 0x14
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 007058D0 movss [esp+0x90], xmm0
    CallAt(c, R32(0x922928u), 0x007058DF);  // 007058D9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007058DF add esp, 0x04
    if (c.eax != 0) {  // 007058E4 jz 0x00705906
        c.ecx = R32(c.esp + 0x8Cu);  // 007058E6 mov ecx, [esp+0x8C]
        W32(c.eax, 0x7F4BE4u);  // 007058ED mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 007058F3 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.edi);  // 007058FA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 007058FD mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00705900 mov byte ptr [eax+0x10], 0x01
        goto loc_00705908;  // 00705904 jmp 0x00705908
    }
    c.eax = 0u;  // 00705906 xor eax, eax
loc_00705908:
    Push(c, 0x0u);  // 00705908 push 0x00
    Push(c, c.eax);  // 0070590A push eax
    Push(c, c.edi);  // 0070590B push edi
    Push(c, 0x0u);  // 0070590C push 0x00
    Push(c, 0x0u);  // 0070590E push 0x00
    Push(c, 0x0u);  // 00705910 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00705918);  // 00705912 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 00705918 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0070591E add esp, 0x18
    c.eax = 0x199A4u;  // 00705921 mov eax, 0x199A4
    Push(c, c.eax);  // 00705926 push eax
    Push(c, c.ecx);  // 00705927 push ecx
    c.ecx = R32(c.edx + 0x938u);  // 00705928 mov ecx, [edx+0x938]
    c.eax = c.esp;  // 0070592E mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 00705930 mov [esp+0x94], esp
    W32(c.eax, c.ecx);  // 00705937 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0070593E);  // 00705939 call 0x0011E570
    c.edx = R32(0x921FDCu);  // 0070593E mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9C8u);  // 00705944 mov eax, [edx+0x9C8]
    Push(c, c.eax);  // 0070594A push eax
    CallAt(c, R32(0x922A38u), 0x00705951);  // 0070594B call [0x00922A38]
    Push(c, 0x0u);  // 00705951 push 0x00
    Push(c, 0x656A7EDAu);  // 00705953 push 0x656A7EDA
    Push(c, c.ebx);  // 00705958 push ebx
    CallAt(c, R32(0x922A34u), 0x0070595F);  // 00705959 call [0x00922A34]
    Push(c, c.ebp);  // 0070595F push ebp
    CallAt(c, R32(0x9221ECu), 0x00705966);  // 00705960 call [0x009221EC]
    c.eax = R32(c.esp + 0x54u);  // 00705966 mov eax, [esp+0x54]
    Push(c, c.eax);  // 0070596A push eax
    CallAt(c, R32(0x9221ECu), 0x00705971);  // 0070596B call [0x009221EC]
    c.edi = R32(0x921FDCu);  // 00705971 mov edi, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 00705977 add esp, 0x20
    if (c.edi != 0) {  // 0070597C jz 0x00705983
        c.edi = c.edi + 0x4u;  // 0070597E add edi, 0x04
        goto loc_00705985;  // 00705981 jmp 0x00705985
    }
    c.edi = 0u;  // 00705983 xor edi, edi
loc_00705985:
    c.ecx = c.esp + 0x8Cu;  // 00705985 lea ecx, [esp+0x8C]
    Push(c, 0x80EA6Cu);  // 0070598C push 0x80EA6C
    Push(c, c.ecx);  // 00705991 push ecx
    CallAt(c, 0x0011D890, 0x00705997);  // 00705992 call 0x0011D890
    c.eax = R32(c.eax);  // 00705997 mov eax, [eax]
    c.ecx = R32(c.edi);  // 00705999 mov ecx, [edi]
    Push(c, c.eax);  // 0070599B push eax
    Push(c, c.ecx);  // 0070599C push ecx
    CallAt(c, R32(0x9221A4u), 0x007059A3);  // 0070599D call [0x009221A4]
    c.edx = R32(0x921FDCu);  // 007059A3 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 007059A9 add esp, 0x10
    c.eax = 0x447332CDu;  // 007059AC mov eax, 0x447332CD
    Push(c, c.eax);  // 007059B1 push eax
    Push(c, c.ecx);  // 007059B2 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 007059B3 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 007059B7 mov eax, esp
    W8(c.edx + 0x971u, uint8_t(0x1u));  // 007059B9 mov byte ptr [edx+0x971], 0x01
    W32(c.esp + 0x94u, c.esp);  // 007059C0 mov [esp+0x94], esp
    W32(c.eax, c.ecx);  // 007059C7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007059CE);  // 007059C9 call 0x0011E570
    c.edx = c.esp + 0x94u;  // 007059CE lea edx, [esp+0x94]
    Push(c, c.edx);  // 007059D5 push edx
    CallAt(c, R32(0x92248Cu), 0x007059DC);  // 007059D6 call [0x0092248C]
    c.eax = R32(c.eax);  // 007059DC mov eax, [eax]
    c.ecx = R32(0x921FDCu);  // 007059DE mov ecx, [0x00921FDC]
    W32(c.ecx + 0x2E0u, c.eax);  // 007059E4 mov [ecx+0x2E0], eax
    c.edx = R32(0x921FDCu);  // 007059EA mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x2E0u);  // 007059F0 mov eax, [edx+0x2E0]
    Push(c, 0x0u);  // 007059F6 push 0x00
    Push(c, c.eax);  // 007059F8 push eax
    CallAt(c, R32(0x922A48u), 0x007059FF);  // 007059F9 call [0x00922A48]
    c.ecx = R32(0x921FDCu);  // 007059FF mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x2E0u);  // 00705A05 mov edx, [ecx+0x2E0]
    Push(c, 0x0u);  // 00705A0B push 0x00
    Push(c, c.edx);  // 00705A0D push edx
    CallAt(c, R32(0x922A50u), 0x00705A14);  // 00705A0E call [0x00922A50]
    c.eax = R32(0x921FDCu);  // 00705A14 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x2E0u);  // 00705A19 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 00705A1F push 0x00
    Push(c, c.ecx);  // 00705A21 push ecx
    CallAt(c, R32(0x922A68u), 0x00705A28);  // 00705A22 call [0x00922A68]
    c.esp = c.esp + 0x24u;  // 00705A28 add esp, 0x24
    Push(c, 0x7F51F8u);  // 00705A2B push 0x7F51F8
    c.ecx = c.esp + 0x90u;  // 00705A30 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x00705A3C);  // 00705A37 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 00705A3C mov eax, [0x00921FDC]
    Push(c, 0x1E0u);  // 00705A41 push 0x1E0
    Push(c, 0x280u);  // 00705A46 push 0x280
    c.edx = c.esp + 0x94u;  // 00705A4B lea edx, [esp+0x94]
    c.eax = c.eax + 0x2E0u;  // 00705A52 add eax, 0x2E0
    Push(c, c.edx);  // 00705A57 push edx
    Push(c, c.eax);  // 00705A58 push eax
    W32(c.esp + 0x90u, 0x32u);  // 00705A59 mov dword ptr [esp+0x90], 0x32
    CallAt(c, R32(0x9228ECu), 0x00705A6A);  // 00705A64 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00705A6A add esp, 0x10
    c.ecx = c.esp + 0x8Cu;  // 00705A6D lea ecx, [esp+0x8C]
    W32(c.esp + 0x80u, c.esi);  // 00705A74 mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x00705A80);  // 00705A7B call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00705A80 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x2E0u);  // 00705A85 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 00705A8B push 0x00
    Push(c, c.ecx);  // 00705A8D push ecx
    CallAt(c, R32(0x922A78u), 0x00705A94);  // 00705A8E call [0x00922A78]
    c.eax = R32(0x921FDCu);  // 00705A94 mov eax, [0x00921FDC]
    c.eax = c.eax + 0x2E0u;  // 00705A99 add eax, 0x2E0
    Push(c, 0x40000000u);  // 00705A9E push 0x40000000
    Push(c, c.eax);  // 00705AA3 push eax
    CallAt(c, R32(0x92290Cu), 0x00705AAA);  // 00705AA4 call [0x0092290C]
    c.edx = R32(0x921FDCu);  // 00705AAA mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x2E0u);  // 00705AB0 mov eax, [edx+0x2E0]
    Push(c, 0xFFu);  // 00705AB6 push 0xFF
    Push(c, c.eax);  // 00705ABB push eax
    CallAt(c, R32(0x922A78u), 0x00705AC2);  // 00705ABC call [0x00922A78]
    c.esp = c.esp + 0x18u;  // 00705AC2 add esp, 0x18
    Push(c, 0x82BCACu);  // 00705AC5 push 0x82BCAC
    c.ecx = c.esp + 0x38u;  // 00705ACA lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00705AD3);  // 00705ACE call 0x0011EB50
    W32(c.esp + 0x80u, 0x33u);  // 00705AD3 mov dword ptr [esp+0x80], 0x33
    c.ecx = c.esp + 0x34u;  // 00705ADE lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00705AE2 push ecx
    CallAt(c, R32(0x922434u), 0x00705AE9);  // 00705AE3 call [0x00922434]
    c.esp = c.esp + 0x4u;  // 00705AE9 add esp, 0x04
    c.ecx = c.esp + 0x34u;  // 00705AEC lea ecx, [esp+0x34]
    W32(c.esp + 0x80u, c.esi);  // 00705AF0 mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x00705AFC);  // 00705AF7 call 0x0011D640
    c.ecx = R32(c.esp + 0x78u);  // 00705AFC mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 00705B00 pop edi
    c.esi = Pop(c);  // 00705B01 pop esi
    c.ebp = Pop(c);  // 00705B02 pop ebp
    W32(c.fs_base, c.ecx);  // 00705B03 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00705B0A pop ebx
    c.esp = c.esp + 0x74u;  // 00705B0B add esp, 0x74
    return Ret(c);  // 00705B0E ret
}

// BroLvl_mons1_DroneMoveForward (00706E50): calls ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_Wait, Scr_HashName ("targetname"), the script interface's GScr_GetEntArray, BroLvl_mons1_OriginVecArray, Vec3Vector_Assign_PROLOGUE, BroLvl_mons1_DynArray_Reserve12_PROLOGUE_Distance, the script interface's ScrEnt_GetOrigin, DynArray_Reserve12_PROLOGUE, the script interface's Scr_Distance, Scr_StartThread_ent_str_f_KASSPASS ("move_forward"), DynArray_Reserve12_PROLOGUE, the script interface's GScr_MoveTo, BroLvl_mons1_AnglesTowards, Scr_Wait, Scr_WaitTill, Scr_HashName ("drone_movement_done"), the script interface's Scr_QueueNotify, Scr_StartThread_ent_str_f_KASSPASS ("idle"), Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x2D315AF3); sets to 1 the byte +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_DroneMoveForward(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 00706E50 push 0xFFFFFFFF
    Push(c, 0x362828u);  // 00706E52 push 0x362828
    c.eax = R32(c.fs_base);  // 00706E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00706E5D push eax
    W32(c.fs_base, c.esp);  // 00706E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00706E65 sub esp, 0x58
    Push(c, c.ebx);  // 00706E68 push ebx
    Push(c, c.ebp);  // 00706E69 push ebp
    Push(c, c.esi);  // 00706E6A push esi
    Push(c, c.edi);  // 00706E6B push edi
    c.eax = R32(0x921FDCu);  // 00706E6C mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA8Cu);  // 00706E71 mov eax, [eax+0xA8C]
    c.esi = 0u;  // 00706E77 xor esi, esi
    Push(c, c.eax);  // 00706E79 push eax
    W32(c.esp + 0x74u, c.esi);  // 00706E7A mov [esp+0x74], esi
    CallAt(c, 0x0011DB20, 0x00706E83);  // 00706E7E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00706E83 add esp, 0x04
    if (c.eax == c.esi) {  // 00706E88 jnz 0x00706E8F
        c.eax = 0x922E94u;  // 00706E8A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00706E8F push 0x2D315AF3
    c.ecx = c.eax;  // 00706E94 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00706E9B);  // 00706E96 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 00706E9B mov ecx, [eax+0x08]
    c.edi = 0x2u;  // 00706E9E mov edi, 0x02
    if (c.ecx <= c.edi) {  // 00706EA5 jnbe 0x00706EB2
        Push(c, 0x6u);  // 00706EA7 push 0x06
        Push(c, 0x3u);  // 00706EA9 push 0x03
        c.ecx = c.eax;  // 00706EAB mov ecx, eax
        CallAt(c, 0x00015A90, 0x00706EB2);  // 00706EAD call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x80u);  // 00706EB2 mov ecx, [esp+0x80]
    W32(c.esp + 0x80u, c.ecx);  // 00706EB9 mov [esp+0x80], ecx
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 00706EC0 movss xmm0, dword ptr [esp+0x80]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00706ED0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00706ED4 jnp 0x00706EDF
        Push(c, c.ecx);  // 00706ED6 push ecx
        CallAt(c, 0x0011E4F0, 0x00706EDC);  // 00706ED7 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00706EDC add esp, 0x04
    }
    c.ecx = c.esp + 0x80u;  // 00706EDF lea ecx, [esp+0x80]
    Push(c, 0x82DDA8u);  // 00706EE6 push 0x82DDA8
    Push(c, c.ecx);  // 00706EEB push ecx
    CallAt(c, 0x0011D890, 0x00706EF1);  // 00706EEC call 0x0011D890
    c.eax = R32(c.eax);  // 00706EF1 mov eax, [eax]
    Push(c, c.esi);  // 00706EF3 push esi
    Push(c, c.esi);  // 00706EF4 push esi
    Push(c, c.esi);  // 00706EF5 push esi
    Push(c, c.eax);  // 00706EF6 push eax
    c.edx = c.esp + 0x94u;  // 00706EF7 lea edx, [esp+0x94]
    Push(c, c.edx);  // 00706EFE push edx
    CallAt(c, R32(0x9221C4u), 0x00706F05);  // 00706EFF call [0x009221C4]
    c.esp = c.esp + 0x18u;  // 00706F05 add esp, 0x18
    c.ecx = c.esp;  // 00706F08 mov ecx, esp
    W32(c.ecx, c.eax);  // 00706F0A mov [ecx], eax
    c.eax = c.esp + 0x48u;  // 00706F0C lea eax, [esp+0x48]
    W32(c.esp + 0x84u, c.esp);  // 00706F10 mov [esp+0x84], esp
    Push(c, c.eax);  // 00706F17 push eax
    CallAt(c, 0x006E6710, 0x00706F1D);  // 00706F18 call 0x006E6710
    c.esp = c.esp + 0x8u;  // 00706F1D add esp, 0x08
    if (int32_t(R32(c.esp + 0x4Cu)) < int32_t(c.edi)) goto loc_00707289;  // 00706F24 jl 0x00707289
    c.eax = 0xAu;  // 00706F2A mov eax, 0x0A
    W32(c.esp + 0x20u, c.esi);  // 00706F2F mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 00706F33 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 00706F37 mov [esp+0x28], esi
    c.ecx = c.esp + 0x20u;  // 00706F3B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00706F3F push ecx
    Push(c, c.eax);  // 00706F40 push eax
    c.esp = c.esp - 0xCu;  // 00706F41 sub esp, 0x0C
    c.ecx = c.esp;  // 00706F44 mov ecx, esp
    c.edx = c.esp + 0x58u;  // 00706F46 lea edx, [esp+0x58]
    W32(c.esp + 0x94u, c.esp);  // 00706F4A mov [esp+0x94], esp
    Push(c, c.edx);  // 00706F51 push edx
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 00706F52 mov byte ptr [esp+0x88], 0x02
    W32(c.ecx, c.esi);  // 00706F5A mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 00706F5C mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 00706F5F mov [ecx+0x08], esi
    CallAt(c, 0x0045C410, 0x00706F67);  // 00706F62 call 0x0045C410
    c.edi = R32(c.esp + 0x8Cu);  // 00706F67 mov edi, [esp+0x8C]
    Push(c, c.ecx);  // 00706F6E push ecx
    c.eax = c.esp;  // 00706F6F mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 00706F71 mov [esp+0x98], esp
    W32(c.eax, c.edi);  // 00706F78 mov [eax], edi
    CallAt(c, 0x006E68A0, 0x00706F7F);  // 00706F7A call 0x006E68A0
    c.ebp = R32(c.esp + 0x40u);  // 00706F7F mov ebp, [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 00706F83 movss xmm0, dword ptr [0x00922EB8]
    c.eax = 0u;  // 00706F8B xor eax, eax
    c.esp = c.esp + 0x18u;  // 00706F8D add esp, 0x18
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.esi)) ? 1u : 0u);  // 00706F92 setnle al
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00706F95 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00706F9B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00706FA1 movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00706FA7 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00706FAD movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00706FB3 movss [esp+0x34], xmm0
    if (c.eax == c.esi) goto loc_007071EE;  // 00706FBB jz 0x007071EE
    c.ebx = 0u;  // 00706FC1 xor ebx, ebx
    W32(c.esp + 0x14u, c.ebx);  // 00706FC3 mov [esp+0x14], ebx
    goto loc_00706FD0;  // 00706FC7 jmp 0x00706FD0
loc_00706FC9:
    c.ebx = R32(c.esp + 0x14u);  // 00706FC9 mov ebx, [esp+0x14]
    c.ecx = c.ecx;  // 00706FCD lea ecx, [ecx]
loc_00706FD0:
    c.eax = c.esp + 0x5Cu;  // 00706FD0 lea eax, [esp+0x5C]
    Push(c, c.edi);  // 00706FD4 push edi
    Push(c, c.eax);  // 00706FD5 push eax
    CallAt(c, R32(0x922B20u), 0x00706FDC);  // 00706FD6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00706FDC mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00706FDE mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00706FE2 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00706FE5 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00706FE9 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00706FEC add esp, 0x08
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x40u, c.eax);  // 00706FF1 mov [esp+0x40], eax
    if (ua < ub) {  // 00706FF5 jnb 0x00706FFF
        c.ecx = R32(c.esp + 0x20u);  // 00706FF7 mov ecx, [esp+0x20]
        c.ebx = c.ebx + c.ecx;  // 00706FFB add ebx, ecx
        goto loc_0070701A;  // 00706FFD jmp 0x0070701A
    }
    c.eax = c.esi + 0x1u;  // 00706FFF lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00707002 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00707005 push edx
    Push(c, c.eax);  // 00707006 push eax
    c.ecx = c.esp + 0x28u;  // 00707007 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x00707010);  // 0070700B call 0x0045CDE0
    c.eax = R32(c.esp + 0x20u);  // 00707010 mov eax, [esp+0x20]
    c.ebp = R32(c.esp + 0x28u);  // 00707014 mov ebp, [esp+0x28]
    c.ebx = c.ebx + c.eax;  // 00707018 add ebx, eax
loc_0070701A:
    c.eax = c.ebx;  // 0070701A mov eax, ebx
    c.ecx = R32(c.eax);  // 0070701C mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0070701E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00707022 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00707025 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00707029 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 0070702C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00707030 push ecx
    c.edx = c.esp + 0x3Cu;  // 00707031 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00707035 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00707036 mov [esp+0x3C], eax
    CallAt(c, R32(0x922268u), 0x00707040);  // 0070703A call [0x00922268]
    { uint32_t ea = (uint32_t)(0x81C378u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00707040 fmul [0x0081C378]
    LoadSS(c, 0, R32(0x83EBF8u));  // 00707046 movss xmm0, dword ptr [0x0083EBF8]
    c.esp = c.esp + 0x8u;  // 0070704E add esp, 0x08
    FstpF(c, c.esp + 0x10u);  // 00707051 fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 00707055 mov eax, [esp+0x10]
    W32(c.esp + 0x80u, c.eax);  // 00707059 mov [esp+0x80], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x80u)) {  // 00707068 jbe 0x00707071
        c.eax = 0x1u;  // 0070706A mov eax, 0x01
        goto loc_00707073;  // 0070706F jmp 0x00707073
    }
    c.eax = 0u;  // 00707071 xor eax, eax
loc_00707073:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00707073 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0070707E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007071D1;  // 00707082 jp 0x007071D1
    Push(c, 0x81C368u);  // 00707088 push 0x81C368
    c.ecx = c.esp + 0x1Cu;  // 0070708D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00707096);  // 00707091 call 0x0011EB50
    c.ecx = c.esp + 0x80u;  // 00707096 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0070709D push ecx
    Push(c, c.eax);  // 0070709E push eax
    Push(c, c.ecx);  // 0070709F push ecx
    c.eax = c.esp;  // 007070A0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007070A2 mov [esp+0x28], esp
    Push(c, 0x706070u);  // 007070A6 push 0x706070
    Push(c, 0x0u);  // 007070AB push 0x00
    Push(c, 0x0u);  // 007070AD push 0x00
    Push(c, 0x0u);  // 007070AF push 0x00
    Push(c, 0x0u);  // 007070B1 push 0x00
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 007070B3 mov byte ptr [esp+0x90], 0x03
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 007070BB mov byte ptr [esp+0xA0], 0x00
    W32(c.eax, c.edi);  // 007070C3 mov [eax], edi
    CallAt(c, 0x0052CDC0, 0x007070CA);  // 007070C5 call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 007070CA add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 007070CD lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 007070D1 mov byte ptr [esp+0x70], 0x02
    CallAt(c, 0x0011D640, 0x007070DB);  // 007070D6 call 0x0011D640
    if (c.esi < c.ebp) {  // 007070DD jnb 0x007070E3
        c.eax = c.ebx;  // 007070DF mov eax, ebx
        goto loc_00707102;  // 007070E1 jmp 0x00707102
    }
    c.eax = c.esi + 0x1u;  // 007070E3 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 007070E6 lea edx, [eax+0x03]
    Push(c, c.edx);  // 007070E9 push edx
    Push(c, c.eax);  // 007070EA push eax
    c.ecx = c.esp + 0x28u;  // 007070EB lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x007070F4);  // 007070EF call 0x0045CDE0
    c.eax = R32(c.esp + 0x14u);  // 007070F4 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 007070F8 mov ecx, [esp+0x20]
    c.ebp = R32(c.esp + 0x28u);  // 007070FC mov ebp, [esp+0x28]
    c.eax = c.eax + c.ecx;  // 00707100 add eax, ecx
loc_00707102:
    c.edx = R32(c.eax);  // 00707102 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00707104 mov ecx, [eax+0x04]
    c.ebx = R32(c.esp + 0x10u);  // 00707107 mov ebx, [esp+0x10]
    Push(c, 0x0u);  // 0070710B push 0x00
    Push(c, 0x0u);  // 0070710D push 0x00
    W32(c.esp + 0x58u, c.edx);  // 0070710F mov [esp+0x58], edx
    c.edx = R32(c.eax + 0x8u);  // 00707113 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 00707116 push ebx
    c.eax = c.esp + 0x5Cu;  // 00707117 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0070711B push eax
    Push(c, c.edi);  // 0070711C push edi
    W32(c.esp + 0x68u, c.ecx);  // 0070711D mov [esp+0x68], ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00707121 mov [esp+0x6C], edx
    CallAt(c, R32(0x922794u), 0x0070712B);  // 00707125 call [0x00922794]
    c.edx = R32(c.esp + 0x40u);  // 0070712B mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0070712F mov eax, [esp+0x44]
    c.esp = c.esp + 0x14u;  // 00707133 add esp, 0x14
    Push(c, c.ebx);  // 00707136 push ebx
    c.esp = c.esp - 0xCu;  // 00707137 sub esp, 0x0C
    c.ecx = c.esp;  // 0070713A mov ecx, esp
    W32(c.ecx, c.edx);  // 0070713C mov [ecx], edx
    c.edx = R32(c.esp + 0x44u);  // 0070713E mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 00707142 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00707145 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x48u);  // 00707148 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0070714C mov edx, [esp+0x4C]
    c.esp = c.esp - 0xCu;  // 00707150 sub esp, 0x0C
    c.eax = c.esp;  // 00707153 mov eax, esp
    W32(c.eax, c.ecx);  // 00707155 mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 00707157 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 0070715B mov [eax+0x04], edx
    Push(c, c.ecx);  // 0070715E push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0070715F mov [eax+0x08], ecx
    c.eax = c.esp;  // 00707162 mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 00707164 mov [esp+0xA0], esp
    W32(c.eax, c.edi);  // 0070716B mov [eax], edi
    CallAt(c, 0x006DAD00, 0x00707172);  // 0070716D call 0x006DAD00
    c.edx = c.ebp - 0x1u;  // 00707172 lea edx, [ebp-0x01]
    c.esp = c.esp + 0x20u;  // 00707175 add esp, 0x20
    if (c.esi == c.edx) goto loc_007071EC;  // 0070717A jz 0x007071EC
    LoadSS(c, 1, R32(0x83ECA0u));  // 0070717C movss xmm1, dword ptr [0x0083ECA0]
    W32(c.esp + 0x80u, c.ebx);  // 00707184 mov [esp+0x80], ebx
    if (c.xmm[1].f[0] > F(c.esp + 0x80u)) {  // 00707193 jbe 0x0070719C
        c.eax = 0x1u;  // 00707195 mov eax, 0x01
        goto loc_0070719E;  // 0070719A jmp 0x0070719E
    }
    c.eax = 0u;  // 0070719C xor eax, eax
loc_0070719E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0070719E cvtsi2ss xmm0, eax
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 007071A9 movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 007071AF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.ecx);  // 007071B3 push ecx
    if (EvenParity(ua & ub)) {  // 007071B4 jnp 0x007071C0
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EDC8u);  // 007071B6 subss xmm0, [0x0083EDC8]
        goto loc_007071C4;  // 007071BE jmp 0x007071C4
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 007071C0 subss xmm0, xmm1
loc_007071C4:
    W32(c.esp, c.xmm[0].u[0]);  // 007071C4 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x007071CE);  // 007071C9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007071CE add esp, 0x04
loc_007071D1:
    c.ebx = R32(c.esp + 0x14u);  // 007071D1 mov ebx, [esp+0x14]
    c.esi = c.esi + 1u;  // 007071D5 inc esi
    c.ebx = c.ebx + 0xCu;  // 007071D6 add ebx, 0x0C
    c.eax = 0u;  // 007071D9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 007071DD setl al
    W32(c.esp + 0x14u, c.ebx);  // 007071E0 mov [esp+0x14], ebx
    if (c.eax != 0) goto loc_00706FC9;  // 007071E6 jnz 0x00706FC9
loc_007071EC:
    c.esi = 0u;  // 007071EC xor esi, esi
loc_007071EE:
    c.eax = 0x2A63B2D6u;  // 007071EE mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 007071F3 push eax
    Push(c, c.ecx);  // 007071F4 push ecx
    c.eax = c.esp;  // 007071F5 mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 007071F7 mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 007071FE mov [eax], edi
    CallAt(c, 0x0011E570, 0x00707205);  // 00707200 call 0x0011E570
    c.eax = c.esp + 0x88u;  // 00707205 lea eax, [esp+0x88]
    Push(c, 0x81C354u);  // 0070720C push 0x81C354
    Push(c, c.eax);  // 00707211 push eax
    CallAt(c, 0x0011D890, 0x00707217);  // 00707212 call 0x0011D890
    c.eax = R32(c.eax);  // 00707217 mov eax, [eax]
    Push(c, c.eax);  // 00707219 push eax
    Push(c, c.edi);  // 0070721A push edi
    CallAt(c, R32(0x9221A4u), 0x00707221);  // 0070721B call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 00707221 add esp, 0x18
    Push(c, 0x804310u);  // 00707224 push 0x804310
    c.ecx = c.esp + 0x1Cu;  // 00707229 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00707232);  // 0070722D call 0x0011EB50
    c.ecx = c.esp + 0x80u;  // 00707232 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 00707239 push ecx
    Push(c, c.eax);  // 0070723A push eax
    Push(c, c.ecx);  // 0070723B push ecx
    c.eax = c.esp;  // 0070723C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0070723E mov [esp+0x28], esp
    Push(c, 0x706070u);  // 00707242 push 0x706070
    Push(c, c.esi);  // 00707247 push esi
    Push(c, c.esi);  // 00707248 push esi
    Push(c, c.esi);  // 00707249 push esi
    Push(c, c.esi);  // 0070724A push esi
    W8(c.esp + 0x90u, uint8_t(0x4u));  // 0070724B mov byte ptr [esp+0x90], 0x04
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 00707253 mov byte ptr [esp+0xA0], 0x00
    W32(c.eax, c.edi);  // 0070725B mov [eax], edi
    CallAt(c, 0x0052CDC0, 0x00707262);  // 0070725D call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00707262 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00707265 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 00707269 mov byte ptr [esp+0x70], 0x02
    CallAt(c, 0x0011D640, 0x00707273);  // 0070726E call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00707273 mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00707279 mov byte ptr [esp+0x70], 0x01
    if (ua == ub) goto loc_00707289;  // 0070727E jz 0x00707289
    Push(c, c.eax);  // 00707280 push eax
    CallAt(c, 0x002F5E10, 0x00707286);  // 00707281 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00707286 add esp, 0x04
loc_00707289:
    c.eax = R32(c.esp + 0x44u);  // 00707289 mov eax, [esp+0x44]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 0070728F mov byte ptr [esp+0x70], 0x00
    if (ua != ub) {  // 00707294 jz 0x0070729F
        Push(c, c.eax);  // 00707296 push eax
        CallAt(c, 0x002F5E10, 0x0070729C);  // 00707297 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0070729C add esp, 0x04
    }
    c.ecx = c.esp + 0x7Cu;  // 0070729F lea ecx, [esp+0x7C]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 007072A3 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007072B0);  // 007072AB call 0x0011D640
    c.ecx = R32(c.esp + 0x68u);  // 007072B0 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 007072B4 pop edi
    c.esi = Pop(c);  // 007072B5 pop esi
    c.ebp = Pop(c);  // 007072B6 pop ebp
    W32(c.fs_base, c.ecx);  // 007072B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007072BE pop ebx
    c.esp = c.esp + 0x64u;  // 007072BF add esp, 0x64
    return Ret(c);  // 007072C2 ret
}

// BroLvl_mons1_Event11BarnBriefing (0071A610): calls BroLvl_mons1_SetGoalNodeByTargetname ("event11_chain_barnBriefing"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's GScr_GetNode ("targetname", "event11_delaneyNode_barnBriefing"), the script interface's GScr_SetGoalPosFromNode, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_WaitLoop_6ED030, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_CopyEntArrayLoop, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("MON_E11LAD_HAW_Letsgetth"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_GetEntArray ("event11_hillMG_1"), the script interface's GScr_GetEntArray ("event11_hillMG_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("event11_axis_hillGroup1"), Scr_StartThread_ent_str_PROLOGUE ("event11_axis_hillGroup2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill; sets to 1 the byte +0x68 of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManagerCall, BroLvl_mons1_Event11BarnDoors; in an SEH frame, its script strings released
void BroLvl_mons1_Event11BarnBriefing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0071A610 push 0xFFFFFFFF
    Push(c, 0x36351Cu);  // 0071A612 push 0x36351C
    c.eax = R32(c.fs_base);  // 0071A617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071A61D push eax
    W32(c.fs_base, c.esp);  // 0071A61E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0071A625 sub esp, 0x40
    Push(c, c.ebx);  // 0071A628 push ebx
    Push(c, c.ebp);  // 0071A629 push ebp
    Push(c, c.esi);  // 0071A62A push esi
    Push(c, c.edi);  // 0071A62B push edi
    Push(c, c.ecx);  // 0071A62C push ecx
    c.ecx = c.esp;  // 0071A62D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071A62F mov [esp+0x24], esp
    Push(c, 0x81C680u);  // 0071A633 push 0x81C680
    CallAt(c, 0x0011EB50, 0x0071A63D);  // 0071A638 call 0x0011EB50
    CallAt(c, 0x006D6580, 0x0071A642);  // 0071A63D call 0x006D6580
    c.ecx = R32(0x921FFCu);  // 0071A642 mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 0071A648 mov eax, esp
    W32(c.eax, c.ecx);  // 0071A64A mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 0071A64C mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 0071A652 add edx, 0xA64
    W32(c.esp + 0x24u, c.esp);  // 0071A658 mov [esp+0x24], esp
    Push(c, c.edx);  // 0071A65C push edx
    CallAt(c, 0x006ECEF0, 0x0071A662);  // 0071A65D call 0x006ECEF0
    c.esp = c.esp + 0x8u;  // 0071A662 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0071A665 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0071A66A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0071A673);  // 0071A66E call 0x0011EB50
    c.ebx = 0u;  // 0071A673 xor ebx, ebx
    Push(c, 0x81C65Cu);  // 0071A675 push 0x81C65C
    c.ecx = c.esp + 0x1Cu;  // 0071A67A lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebx);  // 0071A67E mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x0071A687);  // 0071A682 call 0x0011EB50
    Push(c, c.ebx);  // 0071A687 push ebx
    Push(c, c.ebx);  // 0071A688 push ebx
    c.eax = c.esp + 0x28u;  // 0071A689 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0071A68D push eax
    c.ecx = c.esp + 0x24u;  // 0071A68E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071A692 push ecx
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0071A693 mov byte ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221CCu), 0x0071A69E);  // 0071A698 call [0x009221CC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0071A69E or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0071A6A1 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x14u, c.eax);  // 0071A6A6 mov [esp+0x14], eax
    if (ua == ub) {  // 0071A6AA jnz 0x0071A6B0
        W32(c.esp + 0x14u, c.ebx);  // 0071A6AC mov [esp+0x14], ebx
    }
    c.ecx = c.esp + 0x18u;  // 0071A6B0 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0071A6B4 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x0071A6BD);  // 0071A6B8 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0071A6BD lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, c.ebp);  // 0071A6C1 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0071A6CA);  // 0071A6C5 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071A6CA mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0071A6D0 mov eax, [edx+0xA78]
    c.ecx = c.esp + 0x14u;  // 0071A6D6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071A6DA push ecx
    Push(c, c.eax);  // 0071A6DB push eax
    CallAt(c, R32(0x922688u), 0x0071A6E2);  // 0071A6DC call [0x00922688]
    c.edx = R32(0x921FDCu);  // 0071A6E2 mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0xA78u);  // 0071A6E8 mov ecx, [edx+0xA78]
    c.esp = c.esp + 0x4u;  // 0071A6EE add esp, 0x04
    c.eax = c.esp;  // 0071A6F1 mov eax, esp
    W32(c.eax, c.ecx);  // 0071A6F3 mov [eax], ecx
    c.eax = R32(0x921FDCu);  // 0071A6F5 mov eax, [0x00921FDC]
    W32(c.esp + 0x24u, c.esp);  // 0071A6FA mov [esp+0x24], esp
    c.esp = c.esp - 0xCu;  // 0071A6FE sub esp, 0x0C
    c.ecx = c.esp;  // 0071A701 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0071A703 add eax, 0xA64
    W32(c.esp + 0x30u, c.esp);  // 0071A708 mov [esp+0x30], esp
    Push(c, c.eax);  // 0071A70C push eax
    W32(c.ecx, c.ebx);  // 0071A70D mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0071A70F mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0071A712 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0071A71A);  // 0071A715 call 0x0045C270
    CallAt(c, 0x006ED030, 0x0071A71F);  // 0071A71A call 0x006ED030
    c.esp = c.esp + 0x10u;  // 0071A71F add esp, 0x10
loc_0071A722:
    LoadSS(c, 0, R32(0x83ECF4u));  // 0071A722 movss xmm0, dword ptr [0x0083ECF4]
    Push(c, c.ecx);  // 0071A72A push ecx
    c.eax = c.esp;  // 0071A72B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0071A72D movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0071A731 mov eax, [0x00921FDC]
    W32(c.esp + 0x24u, c.esp);  // 0071A736 mov [esp+0x24], esp
    c.esp = c.esp - 0xCu;  // 0071A73A sub esp, 0x0C
    c.ecx = c.esp;  // 0071A73D mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0071A73F add eax, 0xA64
    W32(c.esp + 0x30u, c.esp);  // 0071A744 mov [esp+0x30], esp
    Push(c, c.eax);  // 0071A748 push eax
    W32(c.ecx, c.ebx);  // 0071A749 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0071A74B mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0071A74E mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0071A756);  // 0071A751 call 0x0045C270
    c.edx = c.esp + 0x23u;  // 0071A756 lea edx, [esp+0x23]
    Push(c, c.edx);  // 0071A75A push edx
    CallAt(c, 0x006EB0D0, 0x0071A760);  // 0071A75B call 0x006EB0D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071A760 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 0071A762 add esp, 0x14
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0071A767 jnz 0x0071A778
        Push(c, 0x3E800000u);  // 0071A769 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0071A773);  // 0071A76E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0071A773 add esp, 0x04
        goto loc_0071A722;  // 0071A776 jmp 0x0071A722
    }
    Push(c, 0x81C640u);  // 0071A778 push 0x81C640
    c.ecx = c.esp + 0x24u;  // 0071A77D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0071A786);  // 0071A781 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0071A786 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 0071A78B mov eax, [eax+0xA78]
    Push(c, c.ebx);  // 0071A791 push ebx
    Push(c, 0xDFB0A493u);  // 0071A792 push 0xDFB0A493
    c.ecx = c.esp + 0x28u;  // 0071A797 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071A79B push ecx
    Push(c, c.eax);  // 0071A79C push eax
    W32(c.esp + 0x68u, 0x2u);  // 0071A79D mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x92220Cu), 0x0071A7AB);  // 0071A7A5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0071A7AB add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 0071A7AE lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, c.ebp);  // 0071A7B2 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0071A7BB);  // 0071A7B6 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0071A7BB mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x20u;  // 0071A7C1 lea edx, [esp+0x20]
    c.edi = 0x6124AF8Au;  // 0071A7C5 mov edi, 0x6124AF8A
    Push(c, c.edx);  // 0071A7CA push edx
    c.ecx = c.ecx + 0x19Cu;  // 0071A7CB add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 0071A7D1 mov [esp+0x1C], edi
    W32(c.esp + 0x24u, 0x3B127885u);  // 0071A7D5 mov dword ptr [esp+0x24], 0x3B127885
    CallAt(c, 0x004641E0, 0x0071A7E2);  // 0071A7DD call 0x004641E0
    c.esi = c.eax;  // 0071A7E2 mov esi, eax
    c.eax = c.esp + 0x18u;  // 0071A7E4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0071A7E8 push eax
    c.ecx = c.esp + 0x24u;  // 0071A7E9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071A7ED push ecx
    c.ecx = c.esi;  // 0071A7EE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0071A7F5);  // 0071A7F0 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0071A7F5 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0071A7F8 mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 0071A7FE jnz 0x0071A81B
        c.edx = c.esp + 0x20u;  // 0071A800 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0071A804 push edx
        c.eax = c.esp + 0x1Cu;  // 0071A805 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0071A809 push eax
        c.ecx = c.esi;  // 0071A80A mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 0071A80C mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.ebx);  // 0071A810 mov [esp+0x2C], ebx
        CallAt(c, 0x004608A0, 0x0071A819);  // 0071A814 call 0x004608A0
        c.eax = R32(c.eax);  // 0071A819 mov eax, [eax]
    }
    c.ecx = R32(c.esp + 0x14u);  // 0071A81B mov ecx, [esp+0x14]
    c.esi = R32(c.eax + 0xCu);  // 0071A81F mov esi, [eax+0x0C]
    Push(c, c.ecx);  // 0071A822 push ecx
    c.edx = c.esp + 0x24u;  // 0071A823 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0071A827 push edx
    CallAt(c, R32(0x922AC0u), 0x0071A82E);  // 0071A828 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0071A82E mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0071A830 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071A834 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0071A837 mov ecx, [0x00921FDC]
    W32(c.esp + 0x38u, c.edx);  // 0071A83D mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0071A841 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.eax);  // 0071A844 mov [esp+0x3C], eax
    c.edx = R32(c.ecx + 0xA78u);  // 0071A848 mov edx, [ecx+0xA78]
    Push(c, c.edx);  // 0071A84E push edx
    c.eax = c.esp + 0x50u;  // 0071A84F lea eax, [esp+0x50]
    Push(c, c.eax);  // 0071A853 push eax
    CallAt(c, R32(0x922B20u), 0x0071A85A);  // 0071A854 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071A85A mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0071A85C mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071A860 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0071A863 mov ecx, [0x00921FDC]
    W32(c.esp + 0x4Cu, c.edx);  // 0071A869 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0071A86D mov eax, [eax+0x08]
    Push(c, c.esi);  // 0071A870 push esi
    W32(c.esp + 0x54u, c.eax);  // 0071A871 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0xA78u);  // 0071A875 mov eax, [ecx+0xA78]
    c.edx = c.esp + 0x40u;  // 0071A87B lea edx, [esp+0x40]
    Push(c, c.edx);  // 0071A87F push edx
    c.ecx = c.esp + 0x50u;  // 0071A880 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0071A884 push ecx
    Push(c, 0x54E3B2B6u);  // 0071A885 push 0x54E3B2B6
    Push(c, c.eax);  // 0071A88A push eax
    CallAt(c, R32(0x9224C0u), 0x0071A891);  // 0071A88B call [0x009224C0]
    c.edx = R32(0x921FDCu);  // 0071A891 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0071A897 add esp, 0x24
    c.eax = 0xDFB0A493u;  // 0071A89A mov eax, 0xDFB0A493
    Push(c, c.eax);  // 0071A89F push eax
    Push(c, c.ecx);  // 0071A8A0 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 0071A8A1 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0071A8A7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0071A8A9 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0071A8AD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0071A8B4);  // 0071A8AF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0071A8B4 add esp, 0x08
    Push(c, 0x81C62Cu);  // 0071A8B7 push 0x81C62C
    c.ecx = c.esp + 0x24u;  // 0071A8BC lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0071A8C5);  // 0071A8C0 call 0x0011EB50
    Push(c, c.ebx);  // 0071A8C5 push ebx
    Push(c, c.ebx);  // 0071A8C6 push ebx
    Push(c, c.ebx);  // 0071A8C7 push ebx
    c.edx = c.esp + 0x2Cu;  // 0071A8C8 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0071A8CC push 0xD786B4C
    Push(c, c.edx);  // 0071A8D1 push edx
    W32(c.esp + 0x6Cu, 0x3u);  // 0071A8D2 mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0071A8E0);  // 0071A8DA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0071A8E0 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0071A8E3 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 0071A8E7 mov esi, eax
    W32(c.esp + 0x58u, c.ebp);  // 0071A8E9 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0071A8F2);  // 0071A8ED call 0x0011D640
    Push(c, 0x81C618u);  // 0071A8F2 push 0x81C618
    c.ecx = c.esp + 0x24u;  // 0071A8F7 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0071A900);  // 0071A8FB call 0x0011EB50
    Push(c, c.ebx);  // 0071A900 push ebx
    Push(c, c.ebx);  // 0071A901 push ebx
    Push(c, c.ebx);  // 0071A902 push ebx
    c.eax = c.esp + 0x2Cu;  // 0071A903 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0071A907 push 0xD786B4C
    Push(c, c.eax);  // 0071A90C push eax
    W32(c.esp + 0x6Cu, 0x4u);  // 0071A90D mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0071A91B);  // 0071A915 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0071A91B add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0071A91E lea ecx, [esp+0x20]
    c.edi = c.eax;  // 0071A922 mov edi, eax
    W32(c.esp + 0x58u, c.ebp);  // 0071A924 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0071A92D);  // 0071A928 call 0x0011D640
    Push(c, 0xCu);  // 0071A92D push 0x0C
    CallAt(c, R32(0x922928u), 0x0071A935);  // 0071A92F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071A935 add esp, 0x04
    if (c.eax != c.ebx) {  // 0071A93A jz 0x0071A94E
        W32(c.eax, 0x7F5BA0u);  // 0071A93C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EC650u);  // 0071A942 mov dword ptr [eax+0x04], 0x6EC650
        W32(c.eax + 0x8u, c.esi);  // 0071A949 mov [eax+0x08], esi
        goto loc_0071A950;  // 0071A94C jmp 0x0071A950
    }
    c.eax = 0u;  // 0071A94E xor eax, eax
loc_0071A950:
    Push(c, c.ebx);  // 0071A950 push ebx
    Push(c, c.eax);  // 0071A951 push eax
    Push(c, c.esi);  // 0071A952 push esi
    Push(c, c.ebx);  // 0071A953 push ebx
    Push(c, c.ebx);  // 0071A954 push ebx
    Push(c, c.ebx);  // 0071A955 push ebx
    CallAt(c, R32(0x92216Cu), 0x0071A95C);  // 0071A956 call [0x0092216C]
    Push(c, 0xCu);  // 0071A95C push 0x0C
    CallAt(c, R32(0x922928u), 0x0071A964);  // 0071A95E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071A964 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0071A969 jz 0x0071A97D
        W32(c.eax, 0x7F5BA0u);  // 0071A96B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EC650u);  // 0071A971 mov dword ptr [eax+0x04], 0x6EC650
        W32(c.eax + 0x8u, c.edi);  // 0071A978 mov [eax+0x08], edi
        goto loc_0071A97F;  // 0071A97B jmp 0x0071A97F
    }
    c.eax = 0u;  // 0071A97D xor eax, eax
loc_0071A97F:
    Push(c, c.ebx);  // 0071A97F push ebx
    Push(c, c.eax);  // 0071A980 push eax
    Push(c, c.edi);  // 0071A981 push edi
    Push(c, c.ebx);  // 0071A982 push ebx
    Push(c, c.ebx);  // 0071A983 push ebx
    Push(c, c.ebx);  // 0071A984 push ebx
    CallAt(c, R32(0x92216Cu), 0x0071A98B);  // 0071A985 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0071A98B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071A990 add esp, 0x18
    if (c.eax != c.ebx) {  // 0071A995 jz 0x0071A99C
        c.esi = c.eax + 0x4u;  // 0071A997 lea esi, [eax+0x04]
        goto loc_0071A99E;  // 0071A99A jmp 0x0071A99E
    }
    c.esi = 0u;  // 0071A99C xor esi, esi
loc_0071A99E:
    Push(c, 0x819F14u);  // 0071A99E push 0x819F14
    c.ecx = c.esp + 0x24u;  // 0071A9A3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0071A9AC);  // 0071A9A7 call 0x0011EB50
    Push(c, c.eax);  // 0071A9AC push eax
    Push(c, c.ecx);  // 0071A9AD push ecx
    c.ecx = R32(c.esi);  // 0071A9AE mov ecx, [esi]
    c.eax = c.esp;  // 0071A9B0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071A9B2 mov [esp+0x20], esp
    Push(c, 0x1592D0u);  // 0071A9B6 push 0x1592D0
    Push(c, c.ebx);  // 0071A9BB push ebx
    Push(c, c.ebx);  // 0071A9BC push ebx
    Push(c, c.ebx);  // 0071A9BD push ebx
    Push(c, c.ebx);  // 0071A9BE push ebx
    W32(c.esp + 0x74u, 0x5u);  // 0071A9BF mov dword ptr [esp+0x74], 0x05
    W32(c.eax, c.ecx);  // 0071A9C7 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0071A9CE);  // 0071A9C9 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0071A9CE add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0071A9D1 lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, c.ebp);  // 0071A9D5 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0071A9DE);  // 0071A9D9 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071A9DE mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 0071A9E5 jz 0x0071A9EC
        c.esi = c.eax + 0x4u;  // 0071A9E7 lea esi, [eax+0x04]
        goto loc_0071A9EE;  // 0071A9EA jmp 0x0071A9EE
    }
    c.esi = 0u;  // 0071A9EC xor esi, esi
loc_0071A9EE:
    Push(c, 0x819EFCu);  // 0071A9EE push 0x819EFC
    c.ecx = c.esp + 0x24u;  // 0071A9F3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0071A9FC);  // 0071A9F7 call 0x0011EB50
    c.edx = R32(c.esi);  // 0071A9FC mov edx, [esi]
    Push(c, c.eax);  // 0071A9FE push eax
    Push(c, c.ecx);  // 0071A9FF push ecx
    c.eax = c.esp;  // 0071AA00 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071AA02 mov [esp+0x20], esp
    Push(c, 0x1592D0u);  // 0071AA06 push 0x1592D0
    Push(c, c.ebx);  // 0071AA0B push ebx
    Push(c, c.ebx);  // 0071AA0C push ebx
    Push(c, c.ebx);  // 0071AA0D push ebx
    Push(c, c.ebx);  // 0071AA0E push ebx
    W32(c.esp + 0x74u, 0x6u);  // 0071AA0F mov dword ptr [esp+0x74], 0x06
    W32(c.eax, c.edx);  // 0071AA17 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0071AA1E);  // 0071AA19 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0071AA1E add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0071AA21 lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, c.ebp);  // 0071AA25 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0071AA2E);  // 0071AA29 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071AA2E mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 0071AA35 jz 0x0071AA3C
        c.eax = c.eax + 0x4u;  // 0071AA37 add eax, 0x04
        goto loc_0071AA3E;  // 0071AA3A jmp 0x0071AA3E
    }
    c.eax = 0u;  // 0071AA3C xor eax, eax
loc_0071AA3E:
    c.esi = R32(c.eax);  // 0071AA3E mov esi, [eax]
    Push(c, 0xCu);  // 0071AA40 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071AA48);  // 0071AA42 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071AA48 add esp, 0x04
    if (c.eax != c.ebx) {  // 0071AA4D jz 0x0071AA61
        W32(c.eax, 0x7F5BA0u);  // 0071AA4F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F8580u);  // 0071AA55 mov dword ptr [eax+0x04], 0x6F8580
        W32(c.eax + 0x8u, c.esi);  // 0071AA5C mov [eax+0x08], esi
        goto loc_0071AA63;  // 0071AA5F jmp 0x0071AA63
    }
    c.eax = 0u;  // 0071AA61 xor eax, eax
loc_0071AA63:
    Push(c, c.ebx);  // 0071AA63 push ebx
    Push(c, c.eax);  // 0071AA64 push eax
    Push(c, c.esi);  // 0071AA65 push esi
    Push(c, c.ebx);  // 0071AA66 push ebx
    Push(c, c.ebx);  // 0071AA67 push ebx
    Push(c, c.ebx);  // 0071AA68 push ebx
    CallAt(c, R32(0x92216Cu), 0x0071AA6F);  // 0071AA69 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0071AA6F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071AA74 add esp, 0x18
    if (c.eax != c.ebx) {  // 0071AA79 jz 0x0071AA7E
        c.ebx = c.eax + 0x4u;  // 0071AA7B lea ebx, [eax+0x04]
    }
    c.eax = 0x75B6B8EFu;  // 0071AA7E mov eax, 0x75B6B8EF
    Push(c, c.eax);  // 0071AA83 push eax
    Push(c, c.ecx);  // 0071AA84 push ecx
    c.ecx = R32(c.ebx);  // 0071AA85 mov ecx, [ebx]
    c.eax = c.esp;  // 0071AA87 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0071AA89 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0071AA8D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0071AA94);  // 0071AA8F call 0x0011E570
    c.ecx = R32(c.esp + 0x58u);  // 0071AA94 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 0071AA98 add esp, 0x08
    c.edi = Pop(c);  // 0071AA9B pop edi
    c.esi = Pop(c);  // 0071AA9C pop esi
    c.ebp = Pop(c);  // 0071AA9D pop ebp
    W32(c.fs_base, c.ecx);  // 0071AA9E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071AAA5 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0071AAA6 add esp, 0x4C
    return Ret(c);  // 0071AAA9 ret
}

// BroLvl_mons1_Truck3Driver (0071C300): calls the script interface's GScr_GetEntArray ("truck3"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's Ent_GetMemContext, the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's ScrEnt_SetAnimname ("driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_GScr_GetCvar ("skipto"), ScrCall_GScr_GetCvar ("rail", "checkpoint"), Scr_Wait ("chk_rail"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrEnt_SetAnimname ("truck"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_Delete (2 times); sets to 1 the byte +0x13 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_Truck3Driver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0071C300 push 0xFFFFFFFF
    Push(c, 0x363774u);  // 0071C302 push 0x363774
    c.eax = R32(c.fs_base);  // 0071C307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071C30D push eax
    W32(c.fs_base, c.esp);  // 0071C30E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0071C315 sub esp, 0x2C
    Push(c, c.ebx);  // 0071C318 push ebx
    Push(c, c.ebp);  // 0071C319 push ebp
    Push(c, c.esi);  // 0071C31A push esi
    Push(c, c.edi);  // 0071C31B push edi
    c.ebx = 0u;  // 0071C31C xor ebx, ebx
    Push(c, 0x81C74Cu);  // 0071C31E push 0x81C74C
    c.ecx = c.esp + 0x18u;  // 0071C323 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.ebx);  // 0071C327 mov [esp+0x18], ebx
    CallAt(c, 0x0011EB50, 0x0071C330);  // 0071C32B call 0x0011EB50
    Push(c, c.ebx);  // 0071C330 push ebx
    Push(c, c.ebx);  // 0071C331 push ebx
    Push(c, c.ebx);  // 0071C332 push ebx
    c.eax = c.esp + 0x20u;  // 0071C333 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0071C337 push 0xD786B4C
    Push(c, c.eax);  // 0071C33C push eax
    W32(c.esp + 0x58u, c.ebx);  // 0071C33D mov [esp+0x58], ebx
    CallAt(c, R32(0x9221C4u), 0x0071C347);  // 0071C341 call [0x009221C4]
    c.ecx = R32(0x921FDCu);  // 0071C347 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x948u, c.eax);  // 0071C34D mov [ecx+0x948], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 0071C353 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0071C356 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0071C359 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C35D mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C366);  // 0071C361 call 0x0011D640
    Push(c, 0x83AB98u);  // 0071C366 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 0071C36B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071C374);  // 0071C36F call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0071C374 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x948u);  // 0071C379 mov esi, [eax+0x948]
    c.edx = c.esi;  // 0071C37F mov edx, esi
    Push(c, c.edx);  // 0071C381 push edx
    c.eax = c.esp + 0x34u;  // 0071C382 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0071C386 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 0071C387 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x922B20u), 0x0071C395);  // 0071C38F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071C395 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0071C397 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071C39B mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0071C39E mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0071C3A2 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0071C3A5 push esi
    W32(c.esp + 0x38u, c.eax);  // 0071C3A6 mov [esp+0x38], eax
    CallAt(c, R32(0x922498u), 0x0071C3B0);  // 0071C3AA call [0x00922498]
    Push(c, c.eax);  // 0071C3B0 push eax
    c.ecx = c.esp + 0x34u;  // 0071C3B1 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0071C3B5 push ecx
    c.edx = c.esp + 0x28u;  // 0071C3B6 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0071C3BA push edx
    CallAt(c, R32(0x9222F0u), 0x0071C3C1);  // 0071C3BB call [0x009222F0]
    c.esi = c.eax;  // 0071C3C1 mov esi, eax
    c.esp = c.esp + 0x18u;  // 0071C3C3 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0071C3C6 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.esi);  // 0071C3CA mov [esp+0x1C], esi
    W32(c.esp + 0x44u, c.edi);  // 0071C3CE mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C3D7);  // 0071C3D2 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071C3D7 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x948u);  // 0071C3DC mov ecx, [eax+0x948]
    Push(c, c.ecx);  // 0071C3E2 push ecx
    c.edx = c.esp + 0x34u;  // 0071C3E3 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0071C3E7 push edx
    CallAt(c, R32(0x922BA0u), 0x0071C3EE);  // 0071C3E8 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0071C3EE mov edx, [eax]
    Push(c, c.ecx);  // 0071C3F0 push ecx
    c.ecx = c.esp;  // 0071C3F1 mov ecx, esp
    W32(c.ecx, c.edx);  // 0071C3F3 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0071C3F5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071C3F8 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0071C3FB mov [ecx+0x04], edx
    Push(c, c.esi);  // 0071C3FE push esi
    W32(c.ecx + 0x8u, c.eax);  // 0071C3FF mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0071C408);  // 0071C402 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071C408 add esp, 0x10
    Push(c, 0x81BE5Cu);  // 0071C40B push 0x81BE5C
    c.ecx = c.esp + 0x18u;  // 0071C410 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071C419);  // 0071C414 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0071C419 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, 0x2u);  // 0071C41D mov dword ptr [esp+0x44], 0x02
    Push(c, c.ecx);  // 0071C425 push ecx
    Push(c, c.esi);  // 0071C426 push esi
    CallAt(c, R32(0x922674u), 0x0071C42D);  // 0071C427 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071C42D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071C430 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C434 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C43D);  // 0071C438 call 0x0011D640
    Push(c, 0x7FC068u);  // 0071C43D push 0x7FC068
    c.ecx = c.esp + 0x18u;  // 0071C442 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071C44B);  // 0071C446 call 0x0011EB50
    Push(c, c.ecx);  // 0071C44B push ecx
    c.edx = c.esp + 0x18u;  // 0071C44C lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0071C450 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071C452 mov [esp+0x24], esp
    Push(c, c.edx);  // 0071C456 push edx
    W32(c.esp + 0x4Cu, 0x3u);  // 0071C457 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011D5E0, 0x0071C464);  // 0071C45F call 0x0011D5E0
    Push(c, c.esi);  // 0071C464 push esi
    CallAt(c, R32(0x922C44u), 0x0071C46B);  // 0071C465 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071C46B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071C46E lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C472 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C47B);  // 0071C476 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0071C47B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0071C47F push eax
    c.ecx = c.esp + 0x20u;  // 0071C480 lea ecx, [esp+0x20]
    CallAt(c, 0x0011A170, 0x0071C489);  // 0071C484 call 0x0011A170
    Push(c, c.eax);  // 0071C489 push eax
    c.ecx = c.esp + 0x24u;  // 0071C48A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071C48E push ecx
    W32(c.esp + 0x4Cu, 0x4u);  // 0071C48F mov dword ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D8B0, 0x0071C49C);  // 0071C497 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071C49C mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071C4A2 add esp, 0x08
    Push(c, c.eax);  // 0071C4A5 push eax
    c.ecx = c.ecx + 0x238u;  // 0071C4A6 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071C4B1);  // 0071C4AC call 0x00461120
    Push(c, c.eax);  // 0071C4B1 push eax
    Push(c, c.esi);  // 0071C4B2 push esi
    CallAt(c, R32(0x9225F0u), 0x0071C4B9);  // 0071C4B3 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071C4B9 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071C4BC lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C4C0 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C4C9);  // 0071C4C4 call 0x0011D640
    Push(c, 0x7F5C28u);  // 0071C4C9 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 0071C4CE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071C4D7);  // 0071C4D2 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071C4D7 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 0071C4DA mov edx, [0x00921FDC]
    Push(c, c.ebx);  // 0071C4E0 push ebx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071C4E1 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071C4E7 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071C4ED movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071C4F3 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071C4F9 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071C4FF movss [esp+0x3C], xmm0
    c.eax = R32(c.edx + 0x948u);  // 0071C505 mov eax, [edx+0x948]
    c.ecx = c.esp + 0x28u;  // 0071C50B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071C50F push ecx
    c.edx = c.esp + 0x38u;  // 0071C510 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0071C514 push edx
    c.ecx = c.esp + 0x20u;  // 0071C515 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071C519 push ecx
    Push(c, c.eax);  // 0071C51A push eax
    Push(c, c.esi);  // 0071C51B push esi
    W32(c.esp + 0x5Cu, 0x5u);  // 0071C51C mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9224F4u), 0x0071C52A);  // 0071C524 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0071C52A add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0071C52D lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C531 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C53A);  // 0071C535 call 0x0011D640
    c.ebp = R32(0x921FDCu);  // 0071C53A mov ebp, [0x00921FDC]
    Push(c, 0x10u);  // 0071C540 push 0x10
    c.ebp = c.ebp + 0x948u;  // 0071C542 add ebp, 0x948
    CallAt(c, R32(0x922928u), 0x0071C54E);  // 0071C548 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071C54E add esp, 0x04
    if (c.eax != c.ebx) {  // 0071C553 jz 0x0071C56D
        W32(c.eax, 0x7F4A28u);  // 0071C555 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x708500u);  // 0071C55B mov dword ptr [eax+0x04], 0x708500
        W32(c.eax + 0x8u, c.esi);  // 0071C562 mov [eax+0x08], esi
        c.edx = R32(c.ebp);  // 0071C565 mov edx, [ebp]
        W32(c.eax + 0xCu, c.edx);  // 0071C568 mov [eax+0x0C], edx
        goto loc_0071C56F;  // 0071C56B jmp 0x0071C56F
    }
    c.eax = 0u;  // 0071C56D xor eax, eax
loc_0071C56F:
    Push(c, c.ebx);  // 0071C56F push ebx
    Push(c, c.eax);  // 0071C570 push eax
    Push(c, c.esi);  // 0071C571 push esi
    Push(c, c.ebx);  // 0071C572 push ebx
    Push(c, c.ebx);  // 0071C573 push ebx
    Push(c, c.ebx);  // 0071C574 push ebx
    CallAt(c, R32(0x92216Cu), 0x0071C57B);  // 0071C575 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071C57B add esp, 0x18
    Push(c, 0x82DDA8u);  // 0071C57E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0071C583 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071C58C);  // 0071C587 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0071C58C mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x1Cu;  // 0071C592 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0071C596 push eax
    c.ecx = c.ecx + 0x948u;  // 0071C597 add ecx, 0x948
    W32(c.esp + 0x48u, 0x6u);  // 0071C59D mov dword ptr [esp+0x48], 0x06
    CallAt(c, 0x00119E50, 0x0071C5AA);  // 0071C5A5 call 0x00119E50
    Push(c, c.ebx);  // 0071C5AA push ebx
    Push(c, c.ebx);  // 0071C5AB push ebx
    c.ecx = c.esp + 0x1Cu;  // 0071C5AC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071C5B0 push ecx
    Push(c, c.eax);  // 0071C5B1 push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 0071C5B2 mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221D0u), 0x0071C5BD);  // 0071C5B7 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0071C5BD add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0071C5C0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 0071C5C4 mov [esp+0x18], eax
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 0071C5C8 mov byte ptr [esp+0x44], 0x06
    CallAt(c, 0x0011D640, 0x0071C5D2);  // 0071C5CD call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071C5D2 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C5D6 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C5DF);  // 0071C5DA call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071C5DF mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x948u);  // 0071C5E5 mov eax, [edx+0x948]
    Push(c, c.eax);  // 0071C5EB push eax
    CallAt(c, 0x0011DB20, 0x0071C5F1);  // 0071C5EC call 0x0011DB20
    c.ebp = c.eax;  // 0071C5F1 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0071C5F3 add esp, 0x04
    if (c.ebp == c.ebx) {  // 0071C5F8 jnz 0x0071C5FF
        c.ebp = 0x922E94u;  // 0071C5FA mov ebp, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0071C5FF push 0xFD2768EA
    c.ecx = c.ebp;  // 0071C604 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0071C60B);  // 0071C606 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0071C60D jnz 0x0071C61C
        Push(c, c.edi);  // 0071C60F push edi
        Push(c, 0xFD2768EAu);  // 0071C610 push 0xFD2768EA
        c.ecx = c.ebp;  // 0071C615 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0071C61C);  // 0071C617 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x18u);  // 0071C61C mov ecx, [esp+0x18]
    c.edx = c.esp + 0x20u;  // 0071C620 lea edx, [esp+0x20]
    Push(c, 0x7F4CCCu);  // 0071C624 push 0x7F4CCC
    Push(c, c.edx);  // 0071C629 push edx
    W32(c.eax, c.ecx);  // 0071C62A mov [eax], ecx
    CallAt(c, 0x0011A6B0, 0x0071C631);  // 0071C62C call 0x0011A6B0
    Push(c, 0x81C34Cu);  // 0071C631 push 0x81C34C
    c.ebp = 0x8u;  // 0071C636 mov ebp, 0x08
    c.ebx = 0x1u;  // 0071C63B mov ebx, 0x01
    Push(c, c.eax);  // 0071C640 push eax
    W32(c.esp + 0x54u, c.ebp);  // 0071C641 mov [esp+0x54], ebp
    W32(c.esp + 0x24u, c.ebx);  // 0071C645 mov [esp+0x24], ebx
    CallAt(c, 0x0011D7C0, 0x0071C64E);  // 0071C649 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0071C64E add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 0071C653 jnz 0x0071C68C
        c.eax = c.esp + 0x1Cu;  // 0071C655 lea eax, [esp+0x1C]
        Push(c, 0x8353B8u);  // 0071C659 push 0x8353B8
        Push(c, c.eax);  // 0071C65E push eax
        CallAt(c, 0x0011A6B0, 0x0071C664);  // 0071C65F call 0x0011A6B0
        Push(c, 0x81A080u);  // 0071C664 push 0x81A080
        c.ebx = 0x3u;  // 0071C669 mov ebx, 0x03
        Push(c, c.eax);  // 0071C66E push eax
        W32(c.esp + 0x54u, 0x9u);  // 0071C66F mov dword ptr [esp+0x54], 0x09
        W32(c.esp + 0x24u, c.ebx);  // 0071C677 mov [esp+0x24], ebx
        CallAt(c, 0x0011D7C0, 0x0071C680);  // 0071C67B call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 0071C680 add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 0071C685 mov byte ptr [esp+0x13], 0x01
        if (ua == 0) goto loc_0071C691;  // 0071C68A jz 0x0071C691
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0071C68C mov byte ptr [esp+0x13], 0x00
loc_0071C691:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x44u, c.ebp);  // 0071C694 mov [esp+0x44], ebp
    if ((ua & ub) != 0) {  // 0071C698 jz 0x0071C6AA
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0071C69A and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 0071C69D lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 0071C6A1 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0071C6AA);  // 0071C6A5 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x44u, c.edi);  // 0071C6AD mov [esp+0x44], edi
    if ((ua & ub) != 0) {  // 0071C6B1 jz 0x0071C6BC
        c.ecx = c.esp + 0x20u;  // 0071C6B3 lea ecx, [esp+0x20]
        CallAt(c, 0x0011D640, 0x0071C6BC);  // 0071C6B7 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0071C6BC mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 0071C6C2 jz 0x0071C6CB
        Push(c, 0x42880000u);  // 0071C6C4 push 0x42880000
        goto loc_0071C6D0;  // 0071C6C9 jmp 0x0071C6D0
    }
    Push(c, 0x3F800000u);  // 0071C6CB push 0x3F800000
loc_0071C6D0:
    CallAt(c, 0x0011E4F0, 0x0071C6D5);  // 0071C6D0 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 0071C6D5 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x948u);  // 0071C6DB mov eax, [ecx+0x948]
    c.esp = c.esp + 0x4u;  // 0071C6E1 add esp, 0x04
    c.edx = c.esp + 0x18u;  // 0071C6E4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0071C6E8 push edx
    Push(c, c.eax);  // 0071C6E9 push eax
    CallAt(c, R32(0x92287Cu), 0x0071C6F0);  // 0071C6EA call [0x0092287C]
    c.eax = R32(0x921FDCu);  // 0071C6F0 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x948u);  // 0071C6F5 mov eax, [eax+0x948]
    Push(c, c.eax);  // 0071C6FB push eax
    CallAt(c, R32(0x922880u), 0x0071C702);  // 0071C6FC call [0x00922880]
    c.esp = c.esp + 0xCu;  // 0071C702 add esp, 0x0C
    Push(c, 0x81C734u);  // 0071C705 push 0x81C734
    c.ecx = c.esp + 0x18u;  // 0071C70A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071C713);  // 0071C70E call 0x0011EB50
    c.ebp = R32(0x921FDCu);  // 0071C713 mov ebp, [0x00921FDC]
    Push(c, c.ecx);  // 0071C719 push ecx
    c.edx = c.esp + 0x18u;  // 0071C71A lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0071C71E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071C720 mov [esp+0x24], esp
    Push(c, c.edx);  // 0071C724 push edx
    W32(c.esp + 0x4Cu, 0xAu);  // 0071C725 mov dword ptr [esp+0x4C], 0x0A
    c.ebp = c.ebp + 0x948u;  // 0071C72D add ebp, 0x948
    CallAt(c, 0x0011D5E0, 0x0071C738);  // 0071C733 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 0071C738 mov eax, [ebp]
    Push(c, c.eax);  // 0071C73B push eax
    CallAt(c, R32(0x922C44u), 0x0071C742);  // 0071C73C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071C742 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071C745 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 0071C749 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C752);  // 0071C74D call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0071C752 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071C756 push ecx
    c.ecx = R32(0x921FDCu);  // 0071C757 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x948u;  // 0071C75D add ecx, 0x948
    CallAt(c, 0x0011A170, 0x0071C768);  // 0071C763 call 0x0011A170
    Push(c, c.eax);  // 0071C768 push eax
    c.edx = c.esp + 0x20u;  // 0071C769 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071C76D push edx
    W32(c.esp + 0x4Cu, 0xBu);  // 0071C76E mov dword ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011D8B0, 0x0071C77B);  // 0071C776 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071C77B mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071C781 add esp, 0x08
    Push(c, c.eax);  // 0071C784 push eax
    c.ecx = c.ecx + 0x238u;  // 0071C785 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071C790);  // 0071C78B call 0x00461120
    c.ecx = R32(0x921FDCu);  // 0071C790 mov ecx, [0x00921FDC]
    c.ecx = R32(c.ecx + 0x948u);  // 0071C796 mov ecx, [ecx+0x948]
    Push(c, c.eax);  // 0071C79C push eax
    Push(c, c.ecx);  // 0071C79D push ecx
    CallAt(c, R32(0x9225F0u), 0x0071C7A4);  // 0071C79E call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071C7A4 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0071C7A7 lea ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.edi);  // 0071C7AB mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0071C7B4);  // 0071C7AF call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071C7B4 mov edx, [0x00921FDC]
    c.edi = R32(c.edx + 0x948u);  // 0071C7BA mov edi, [edx+0x948]
    Push(c, 0xCu);  // 0071C7C0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071C7C8);  // 0071C7C2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071C7C8 add esp, 0x04
    if (c.eax != 0) {  // 0071C7CD jz 0x0071C7E1
        W32(c.eax, 0x7F5BA0u);  // 0071C7CF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71A450u);  // 0071C7D5 mov dword ptr [eax+0x04], 0x71A450
        W32(c.eax + 0x8u, c.edi);  // 0071C7DC mov [eax+0x08], edi
        goto loc_0071C7E3;  // 0071C7DF jmp 0x0071C7E3
    }
    c.eax = 0u;  // 0071C7E1 xor eax, eax
loc_0071C7E3:
    Push(c, 0x0u);  // 0071C7E3 push 0x00
    Push(c, c.eax);  // 0071C7E5 push eax
    Push(c, c.edi);  // 0071C7E6 push edi
    Push(c, 0x0u);  // 0071C7E7 push 0x00
    Push(c, 0x0u);  // 0071C7E9 push 0x00
    Push(c, 0x0u);  // 0071C7EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071C7F3);  // 0071C7ED call [0x0092216C]
    Push(c, 0x42200000u);  // 0071C7F3 push 0x42200000
    CallAt(c, 0x0011E4F0, 0x0071C7FD);  // 0071C7F8 call 0x0011E4F0
    Push(c, c.esi);  // 0071C7FD push esi
    CallAt(c, R32(0x922540u), 0x0071C804);  // 0071C7FE call [0x00922540]
    c.eax = R32(0x921FDCu);  // 0071C804 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x948u);  // 0071C809 mov ecx, [eax+0x948]
    Push(c, c.ecx);  // 0071C80F push ecx
    CallAt(c, R32(0x922540u), 0x0071C816);  // 0071C810 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 0071C816 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x24u;  // 0071C81A add esp, 0x24
    c.edi = Pop(c);  // 0071C81D pop edi
    c.esi = Pop(c);  // 0071C81E pop esi
    c.ebp = Pop(c);  // 0071C81F pop ebp
    W32(c.fs_base, c.ecx);  // 0071C820 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071C827 pop ebx
    c.esp = c.esp + 0x38u;  // 0071C828 add esp, 0x38
    return Ret(c);  // 0071C82B ret
}

// BroLvl_mons1_AttachSSDriver (0071E9E0): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_waffnSSfall_Multi_4"), the script interface's ScrEnt_SetAnimname ("driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_driver"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's Scr_RandomFloatRange, Scr_Wait, ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0xCF1554D2, 0x525D5626, 0x40A00000, 0x3F800000, 0x7C3F6E78, 0x54E3B2B6, 0x3DCCCCCD); threads of BroLvl_mons1_DriverDead; in an SEH frame, its script strings released
void BroLvl_mons1_AttachSSDriver(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071E9E0 push 0xFFFFFFFF
    Push(c, 0x363999u);  // 0071E9E2 push 0x363999
    c.eax = R32(c.fs_base);  // 0071E9E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071E9ED push eax
    W32(c.fs_base, c.esp);  // 0071E9EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0071E9F5 sub esp, 0x44
    Push(c, c.ebx);  // 0071E9F8 push ebx
    Push(c, c.ebp);  // 0071E9F9 push ebp
    Push(c, c.esi);  // 0071E9FA push esi
    Push(c, c.edi);  // 0071E9FB push edi
    Push(c, 0x83AB98u);  // 0071E9FC push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071EA01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071EA0A);  // 0071EA05 call 0x0011EB50
    c.edi = R32(c.esp + 0x64u);  // 0071EA0A mov edi, [esp+0x64]
    c.eax = c.esp + 0x48u;  // 0071EA0E lea eax, [esp+0x48]
    Push(c, c.edi);  // 0071EA12 push edi
    Push(c, c.eax);  // 0071EA13 push eax
    W32(c.esp + 0x64u, 0x0u);  // 0071EA14 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x922B20u), 0x0071EA22);  // 0071EA1C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071EA22 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0071EA24 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071EA28 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0071EA2B mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0071EA2F mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0071EA32 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 0071EA34 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0071EA38 push ecx
    c.edx = c.esp + 0x20u;  // 0071EA39 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071EA3D push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0071EA3E mov [esp+0x4C], eax
    CallAt(c, R32(0x9222F0u), 0x0071EA48);  // 0071EA42 call [0x009222F0]
    c.esi = c.eax;  // 0071EA48 mov esi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0071EA4A or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0071EA4D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071EA50 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 0071EA54 mov [esp+0x14], esi
    W32(c.esp + 0x5Cu, c.ebx);  // 0071EA58 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0071EA61);  // 0071EA5C call 0x0011D640
    c.eax = c.esp + 0x48u;  // 0071EA61 lea eax, [esp+0x48]
    Push(c, c.edi);  // 0071EA65 push edi
    Push(c, c.eax);  // 0071EA66 push eax
    CallAt(c, R32(0x922BA0u), 0x0071EA6D);  // 0071EA67 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0071EA6D mov edx, [eax]
    Push(c, c.ecx);  // 0071EA6F push ecx
    c.ecx = c.esp;  // 0071EA70 mov ecx, esp
    W32(c.ecx, c.edx);  // 0071EA72 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0071EA74 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071EA77 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0071EA7A mov [ecx+0x04], edx
    Push(c, c.esi);  // 0071EA7D push esi
    W32(c.ecx + 0x8u, c.eax);  // 0071EA7E mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0071EA87);  // 0071EA81 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071EA87 add esp, 0x10
    Push(c, 0x81C8E4u);  // 0071EA8A push 0x81C8E4
    c.ecx = c.esp + 0x68u;  // 0071EA8F lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0071EA98);  // 0071EA93 call 0x0011EB50
    c.ecx = c.esp + 0x64u;  // 0071EA98 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0071EA9C push ecx
    Push(c, c.esi);  // 0071EA9D push esi
    W32(c.esp + 0x64u, 0x1u);  // 0071EA9E mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x922674u), 0x0071EAAC);  // 0071EAA6 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071EAAC add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 0071EAAF lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ebx);  // 0071EAB3 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0071EABC);  // 0071EAB7 call 0x0011D640
    Push(c, 0x7FC068u);  // 0071EABC push 0x7FC068
    c.ecx = c.esp + 0x68u;  // 0071EAC1 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0071EACA);  // 0071EAC5 call 0x0011EB50
    Push(c, c.ecx);  // 0071EACA push ecx
    c.edx = c.esp + 0x68u;  // 0071EACB lea edx, [esp+0x68]
    c.ecx = c.esp;  // 0071EACF mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0071EAD1 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0071EAD5 push edx
    W32(c.esp + 0x64u, 0x2u);  // 0071EAD6 mov dword ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D5E0, 0x0071EAE3);  // 0071EADE call 0x0011D5E0
    Push(c, c.esi);  // 0071EAE3 push esi
    CallAt(c, R32(0x922C44u), 0x0071EAEA);  // 0071EAE4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071EAEA add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 0071EAED lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ebx);  // 0071EAF1 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0071EAFA);  // 0071EAF5 call 0x0011D640
    c.eax = c.esp + 0x64u;  // 0071EAFA lea eax, [esp+0x64]
    Push(c, c.eax);  // 0071EAFE push eax
    c.ecx = c.esp + 0x18u;  // 0071EAFF lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x0071EB08);  // 0071EB03 call 0x0011A170
    Push(c, c.eax);  // 0071EB08 push eax
    c.ecx = c.esp + 0x2Cu;  // 0071EB09 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0071EB0D push ecx
    W32(c.esp + 0x64u, 0x3u);  // 0071EB0E mov dword ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D8B0, 0x0071EB1B);  // 0071EB16 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071EB1B mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071EB21 add esp, 0x08
    Push(c, c.eax);  // 0071EB24 push eax
    c.ecx = c.ecx + 0x238u;  // 0071EB25 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071EB30);  // 0071EB2B call 0x00461120
    Push(c, c.eax);  // 0071EB30 push eax
    Push(c, c.esi);  // 0071EB31 push esi
    CallAt(c, R32(0x9225F0u), 0x0071EB38);  // 0071EB32 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071EB38 add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 0071EB3B lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ebx);  // 0071EB3F mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0071EB48);  // 0071EB43 call 0x0011D640
    Push(c, 0x7F5C28u);  // 0071EB48 push 0x7F5C28
    c.ecx = c.esp + 0x68u;  // 0071EB4D lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0071EB56);  // 0071EB51 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071EB56 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0071EB59 push 0x00
    c.edx = c.esp + 0x34u;  // 0071EB5B lea edx, [esp+0x34]
    Push(c, c.edx);  // 0071EB5F push edx
    c.eax = c.esp + 0x24u;  // 0071EB60 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0071EB64 push eax
    c.ecx = c.esp + 0x70u;  // 0071EB65 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0071EB69 push ecx
    Push(c, c.edi);  // 0071EB6A push edi
    Push(c, c.esi);  // 0071EB6B push esi
    W32(c.esp + 0x74u, 0x4u);  // 0071EB6C mov dword ptr [esp+0x74], 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0071EB74 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0071EB7A movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0071EB80 movss [esp+0x50], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071EB86 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071EB8C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071EB92 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9224F4u), 0x0071EB9E);  // 0071EB98 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0071EB9E add esp, 0x18
    c.ecx = c.esp + 0x64u;  // 0071EBA1 lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ebx);  // 0071EBA5 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0071EBAE);  // 0071EBA9 call 0x0011D640
    Push(c, c.edi);  // 0071EBAE push edi
    CallAt(c, 0x0011DB20, 0x0071EBB4);  // 0071EBAF call 0x0011DB20
    c.ebp = c.eax;  // 0071EBB4 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0071EBB6 add esp, 0x04
    if (c.ebp == 0) {  // 0071EBBB jnz 0x0071EBC2
        c.ebp = 0x922E94u;  // 0071EBBD mov ebp, 0x922E94
    }
    Push(c, 0xCF1554D2u);  // 0071EBC2 push 0xCF1554D2
    c.ecx = c.ebp;  // 0071EBC7 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0071EBCE);  // 0071EBC9 call 0x0011DB70
    if (c.eax == 0) {  // 0071EBD0 jnz 0x0071EBDF
        Push(c, c.eax);  // 0071EBD2 push eax
        Push(c, 0xCF1554D2u);  // 0071EBD3 push 0xCF1554D2
        c.ecx = c.ebp;  // 0071EBD8 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0071EBDF);  // 0071EBDA call 0x0011EA10
    }
    Push(c, 0x18u);  // 0071EBDF push 0x18
    W32(c.eax, c.esi);  // 0071EBE1 mov [eax], esi
    CallAt(c, R32(0x922928u), 0x0071EBE9);  // 0071EBE3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071EBE9 add esp, 0x04
    if (c.eax != 0) {  // 0071EBEE jz 0x0071EC13
        W32(c.eax, 0x81A3B4u);  // 0071EBF0 mov dword ptr [eax], 0x81A3B4
        W32(c.eax + 0x4u, 0x70F460u);  // 0071EBF6 mov dword ptr [eax+0x04], 0x70F460
        W32(c.eax + 0x8u, c.esi);  // 0071EBFD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0071EC00 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x671D0A9Bu);  // 0071EC03 mov dword ptr [eax+0x10], 0x671D0A9B
        W32(c.eax + 0x14u, 0x525D5626u);  // 0071EC0A mov dword ptr [eax+0x14], 0x525D5626
        goto loc_0071EC15;  // 0071EC11 jmp 0x0071EC15
    }
    c.eax = 0u;  // 0071EC13 xor eax, eax
loc_0071EC15:
    Push(c, 0x0u);  // 0071EC15 push 0x00
    Push(c, c.eax);  // 0071EC17 push eax
    Push(c, c.esi);  // 0071EC18 push esi
    Push(c, 0x0u);  // 0071EC19 push 0x00
    Push(c, 0x0u);  // 0071EC1B push 0x00
    Push(c, 0x0u);  // 0071EC1D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071EC25);  // 0071EC1F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071EC25 add esp, 0x18
    c.eax = 0x485DE552u;  // 0071EC28 mov eax, 0x485DE552
    Push(c, c.eax);  // 0071EC2D push eax
    Push(c, c.ecx);  // 0071EC2E push ecx
    c.eax = c.esp;  // 0071EC2F mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0071EC31 mov [esp+0x6C], esp
    W32(c.eax, c.edi);  // 0071EC35 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071EC3C);  // 0071EC37 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0071EC3C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071EC41 add esp, 0x08
    if (c.eax != 0) {  // 0071EC46 jz 0x0071EC4D
        c.eax = c.eax + 0x4u;  // 0071EC48 add eax, 0x04
        goto loc_0071EC4F;  // 0071EC4B jmp 0x0071EC4F
    }
    c.eax = 0u;  // 0071EC4D xor eax, eax
loc_0071EC4F:
    c.eax = R32(c.eax);  // 0071EC4F mov eax, [eax]
    Push(c, 0x525D5626u);  // 0071EC51 push 0x525D5626
    Push(c, c.eax);  // 0071EC56 push eax
    CallAt(c, R32(0x9221A4u), 0x0071EC5D);  // 0071EC57 call [0x009221A4]
    Push(c, 0x40A00000u);  // 0071EC5D push 0x40A00000
    Push(c, 0x3F800000u);  // 0071EC62 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0071EC6D);  // 0071EC67 call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 0071EC6D fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0071EC71 add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x0071EC79);  // 0071EC74 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0071EC79 add esp, 0x04
    Push(c, 0x7F5C28u);  // 0071EC7C push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 0071EC81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071EC8A);  // 0071EC85 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0071EC8A push 0x7F5C28
    c.ecx = c.esp + 0x68u;  // 0071EC8F lea ecx, [esp+0x68]
    W32(c.esp + 0x60u, 0x5u);  // 0071EC93 mov dword ptr [esp+0x60], 0x05
    CallAt(c, 0x0011EB50, 0x0071ECA0);  // 0071EC9B call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 0071ECA0 lea edx, [esp+0x28]
    SetLow8(c.ebx, 0x6u);  // 0071ECA4 mov bl, 0x06
    Push(c, c.edx);  // 0071ECA6 push edx
    c.ecx = c.esp + 0x18u;  // 0071ECA7 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0071ECAB mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011A170, 0x0071ECB4);  // 0071ECAF call 0x0011A170
    Push(c, c.eax);  // 0071ECB4 push eax
    c.eax = c.esp + 0x30u;  // 0071ECB5 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0071ECB9 push eax
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 0071ECBA mov byte ptr [esp+0x64], 0x07
    W32(c.esp + 0x1Cu, 0x7C3F6E78u);  // 0071ECBF mov dword ptr [esp+0x1C], 0x7C3F6E78
    CallAt(c, 0x0011D8B0, 0x0071ECCC);  // 0071ECC7 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071ECCC mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071ECD2 add esp, 0x08
    Push(c, c.eax);  // 0071ECD5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0071ECD6 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0071ECE1);  // 0071ECDC call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0071ECE1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071ECE5 push ecx
    c.ebp = c.eax;  // 0071ECE6 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 0071ECE8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071ECEC push edx
    c.ecx = c.ebp;  // 0071ECED mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0071ECF4);  // 0071ECEF call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0071ECF4 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0071ECF7 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 0071ECFD jnz 0x0071ED22
        c.eax = c.esp + 0x1Cu;  // 0071ECFF lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0071ED03 push eax
        c.ecx = c.esp + 0x18u;  // 0071ED04 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0071ED08 push ecx
        c.ecx = c.ebp;  // 0071ED09 mov ecx, ebp
        W32(c.esp + 0x24u, 0x7C3F6E78u);  // 0071ED0B mov dword ptr [esp+0x24], 0x7C3F6E78
        W32(c.esp + 0x28u, 0x0u);  // 0071ED13 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x0071ED20);  // 0071ED1B call 0x004608A0
        c.eax = R32(c.eax);  // 0071ED20 mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 0071ED22 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071ED25 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0071ED2D lea edx, [esp+0x10]
    Push(c, c.edx);  // 0071ED31 push edx
    c.eax = c.esp + 0x20u;  // 0071ED32 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071ED36 push eax
    Push(c, c.edi);  // 0071ED37 push edi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071ED38 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071ED3E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071ED44 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x0071ED50);  // 0071ED4A call [0x00922620]
    c.ecx = R32(c.esp + 0x28u);  // 0071ED50 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 0071ED54 mov edx, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071ED58 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x30u);  // 0071ED60 mov eax, [esp+0x30]
    W32(c.esp + 0x48u, c.ecx);  // 0071ED64 mov [esp+0x48], ecx
    c.ecx = c.esp + 0x70u;  // 0071ED68 lea ecx, [esp+0x70]
    W32(c.esp + 0x4Cu, c.edx);  // 0071ED6C mov [esp+0x4C], edx
    Push(c, c.ecx);  // 0071ED70 push ecx
    c.edx = c.esp + 0x40u;  // 0071ED71 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0071ED75 push edx
    Push(c, c.edi);  // 0071ED76 push edi
    W32(c.esp + 0x5Cu, c.eax);  // 0071ED77 mov [esp+0x5C], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0071ED7B movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0071ED81 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0071ED87 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071ED93);  // 0071ED8D call [0x0092261C]
    c.eax = R32(c.esp + 0x48u);  // 0071ED93 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x4Cu);  // 0071ED97 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 0071ED9B mov edx, [esp+0x50]
    Push(c, c.ebp);  // 0071ED9F push ebp
    W32(c.esp + 0x64u, c.eax);  // 0071EDA0 mov [esp+0x64], eax
    c.eax = c.esp + 0x58u;  // 0071EDA4 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0071EDA8 push eax
    W32(c.esp + 0x6Cu, c.ecx);  // 0071EDA9 mov [esp+0x6C], ecx
    c.ecx = c.esp + 0x68u;  // 0071EDAD lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0071EDB1 push ecx
    Push(c, 0x54E3B2B6u);  // 0071EDB2 push 0x54E3B2B6
    Push(c, c.esi);  // 0071EDB7 push esi
    W32(c.esp + 0x7Cu, c.edx);  // 0071EDB8 mov [esp+0x7C], edx
    CallAt(c, R32(0x9224C0u), 0x0071EDC2);  // 0071EDBC call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0071EDC2 add esp, 0x2C
    c.ecx = c.esp + 0x28u;  // 0071EDC5 lea ecx, [esp+0x28]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0071EDC9 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0071EDD2);  // 0071EDCD call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 0071EDD2 lea ecx, [esp+0x64]
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 0071EDD6 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011D640, 0x0071EDE0);  // 0071EDDB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0071EDE0 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0071EDE4 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071EDF1);  // 0071EDEC call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0071EDF1 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0071EDF6 push eax
    Push(c, c.ecx);  // 0071EDF7 push ecx
    c.eax = c.esp;  // 0071EDF8 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0071EDFA mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 0071EDFE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0071EE05);  // 0071EE00 call 0x0011E570
    Push(c, 0x18u);  // 0071EE05 push 0x18
    CallAt(c, R32(0x922928u), 0x0071EE0D);  // 0071EE07 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0071EE0D add esp, 0x0C
    if (c.eax != 0) {  // 0071EE12 jz 0x0071EE37
        W32(c.eax, 0x81A3B4u);  // 0071EE14 mov dword ptr [eax], 0x81A3B4
        W32(c.eax + 0x4u, 0x70F460u);  // 0071EE1A mov dword ptr [eax+0x04], 0x70F460
        W32(c.eax + 0x8u, c.esi);  // 0071EE21 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0071EE24 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0xC4C2DE13u);  // 0071EE27 mov dword ptr [eax+0x10], 0xC4C2DE13
        W32(c.eax + 0x14u, 0x9991D500u);  // 0071EE2E mov dword ptr [eax+0x14], 0x9991D500
        goto loc_0071EE39;  // 0071EE35 jmp 0x0071EE39
    }
    c.eax = 0u;  // 0071EE37 xor eax, eax
loc_0071EE39:
    Push(c, 0x0u);  // 0071EE39 push 0x00
    Push(c, c.eax);  // 0071EE3B push eax
    Push(c, c.esi);  // 0071EE3C push esi
    Push(c, 0x0u);  // 0071EE3D push 0x00
    Push(c, 0x0u);  // 0071EE3F push 0x00
    Push(c, 0x0u);  // 0071EE41 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071EE49);  // 0071EE43 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0071EE49 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071EE4E add esp, 0x18
    if (c.eax != 0) {  // 0071EE53 jz 0x0071EE5A
        c.ecx = c.eax + 0x4u;  // 0071EE55 lea ecx, [eax+0x04]
        goto loc_0071EE5C;  // 0071EE58 jmp 0x0071EE5C
    }
    c.ecx = 0u;  // 0071EE5A xor ecx, ecx
loc_0071EE5C:
    c.edx = R32(c.ecx);  // 0071EE5C mov edx, [ecx]
    c.eax = 0x9991D500u;  // 0071EE5E mov eax, 0x9991D500
    Push(c, c.eax);  // 0071EE63 push eax
    Push(c, c.ecx);  // 0071EE64 push ecx
    c.eax = c.esp;  // 0071EE65 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0071EE67 mov [esp+0x6C], esp
    W32(c.eax, c.edx);  // 0071EE6B mov [eax], edx
    CallAt(c, 0x0011E570, 0x0071EE72);  // 0071EE6D call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 0071EE72 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0071EE7C);  // 0071EE77 call 0x0011E4F0
    Push(c, c.esi);  // 0071EE7C push esi
    CallAt(c, R32(0x922540u), 0x0071EE83);  // 0071EE7D call [0x00922540]
    c.ecx = R32(c.esp + 0x64u);  // 0071EE83 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x10u;  // 0071EE87 add esp, 0x10
    c.edi = Pop(c);  // 0071EE8A pop edi
    c.esi = Pop(c);  // 0071EE8B pop esi
    c.ebp = Pop(c);  // 0071EE8C pop ebp
    W32(c.fs_base, c.ecx);  // 0071EE8D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071EE94 pop ebx
    c.esp = c.esp + 0x50u;  // 0071EE95 add esp, 0x50
    return Ret(c);  // 0071EE98 ret
}

// BroLvl_mons1_Event11HawkinsGateKick (00720E60): calls the script interface's GScr_GetNode ("targetname", "event11_hawkinsGateKick"), the script interface's GScr_GetEntArray ("event11_hill_gate"), the script interface's G_CreateCodNote ("event11"), Scr_WaitTill, the script interface's Ent_PlaySoundAlias ("MON_HawkGetsPwned"), Scr_WaitTill, the script interface's ScrEnt_SetAnimname ("gate"), the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's ScrEnt_SetAnimname ("kelly"), the script interface's Ent_SetSightFlags (2 times), the script interface's GScr_SetEntFlag4000000 (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's G_StartCodNote, the script interface's GScr_StopSound, Scr_WaitTill, ScrField_hasweapon, the script interface's Ent_SetSightFlags, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_IsAlive, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F800000, 0xF91F45AA, 0xB8D29E90, 0xAA4721BC, 0xDEB2EFE3); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); threads of BroLvl_mons1_Event11HawkinsLetsGo; in an SEH frame, its script strings released
void BroLvl_mons1_Event11HawkinsGateKick(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00720E60 push 0xFFFFFFFF
    Push(c, 0x363BCBu);  // 00720E62 push 0x363BCB
    c.eax = R32(c.fs_base);  // 00720E67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00720E6D push eax
    W32(c.fs_base, c.esp);  // 00720E6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00720E75 sub esp, 0x0C
    Push(c, c.ebx);  // 00720E78 push ebx
    Push(c, c.ebp);  // 00720E79 push ebp
    Push(c, c.esi);  // 00720E7A push esi
    Push(c, c.edi);  // 00720E7B push edi
    Push(c, 0x82DDA8u);  // 00720E7C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00720E81 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00720E8A);  // 00720E85 call 0x0011EB50
    Push(c, 0x81CA48u);  // 00720E8A push 0x81CA48
    c.ecx = c.esp + 0x14u;  // 00720E8F lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0x0u);  // 00720E93 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x00720EA0);  // 00720E9B call 0x0011EB50
    Push(c, 0x0u);  // 00720EA0 push 0x00
    Push(c, 0x0u);  // 00720EA2 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00720EA4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00720EA8 push eax
    c.ecx = c.esp + 0x1Cu;  // 00720EA9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00720EAD push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00720EAE mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x00720EB9);  // 00720EB3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00720EB9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00720EBC lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 00720EC0 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x00720ECA);  // 00720EC5 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 00720ECA or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00720ECD lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 00720ED1 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00720EDA);  // 00720ED5 call 0x0011D640
    Push(c, 0x81C29Cu);  // 00720EDA push 0x81C29C
    c.ecx = c.esp + 0x18u;  // 00720EDF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00720EE8);  // 00720EE3 call 0x0011EB50
    Push(c, 0x0u);  // 00720EE8 push 0x00
    Push(c, 0x0u);  // 00720EEA push 0x00
    Push(c, 0x0u);  // 00720EEC push 0x00
    c.edx = c.esp + 0x20u;  // 00720EEE lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00720EF2 push 0xD786B4C
    Push(c, c.edx);  // 00720EF7 push edx
    W32(c.esp + 0x38u, 0x2u);  // 00720EF8 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x00720F06);  // 00720F00 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00720F06 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00720F09 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00720F0D mov ebp, eax
    W32(c.esp + 0x24u, c.esi);  // 00720F0F mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00720F18);  // 00720F13 call 0x0011D640
    Push(c, 0x8159C4u);  // 00720F18 push 0x8159C4
    c.ecx = c.esp + 0x18u;  // 00720F1D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00720F26);  // 00720F21 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 00720F26 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x3u);  // 00720F2C mov dword ptr [esp+0x24], 0x03
    if (ua != 0) {  // 00720F34 jz 0x00720F3B
        c.eax = c.eax + 0x6u;  // 00720F36 add eax, 0x06
        goto loc_00720F3D;  // 00720F39 jmp 0x00720F3D
    }
    c.eax = 0u;  // 00720F3B xor eax, eax
loc_00720F3D:
    Push(c, 0x1u);  // 00720F3D push 0x01
    Push(c, 0x0u);  // 00720F3F push 0x00
    Push(c, 0x3F800000u);  // 00720F41 push 0x3F800000
    Push(c, 0xF91F45AAu);  // 00720F46 push 0xF91F45AA
    Push(c, c.eax);  // 00720F4B push eax
    CallAt(c, R32(0x922A30u), 0x00720F52);  // 00720F4C call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00720F52 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00720F55 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00720F59 mov [esp+0x10], eax
    W32(c.esp + 0x24u, c.esi);  // 00720F5D mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00720F66);  // 00720F61 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00720F66 mov ecx, [0x00921FDC]
    if (c.ecx != 0) {  // 00720F6E jz 0x00720F75
        c.ecx = c.ecx + 0x4u;  // 00720F70 add ecx, 0x04
        goto loc_00720F77;  // 00720F73 jmp 0x00720F77
    }
    c.ecx = 0u;  // 00720F75 xor ecx, ecx
loc_00720F77:
    c.eax = 0xF91F45AAu;  // 00720F77 mov eax, 0xF91F45AA
    Push(c, c.eax);  // 00720F7C push eax
    Push(c, c.ecx);  // 00720F7D push ecx
    c.ecx = R32(c.ecx);  // 00720F7E mov ecx, [ecx]
    c.eax = c.esp;  // 00720F80 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00720F82 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00720F86 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00720F8D);  // 00720F88 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00720F8D add esp, 0x08
    Push(c, 0x81CA34u);  // 00720F90 push 0x81CA34
    c.ecx = c.esp + 0x18u;  // 00720F95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00720F9E);  // 00720F99 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00720F9E mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00720FA4 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 00720FAA push 0x00
    Push(c, 0xB8D29E90u);  // 00720FAC push 0xB8D29E90
    c.ecx = c.esp + 0x1Cu;  // 00720FB1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00720FB5 push ecx
    Push(c, c.eax);  // 00720FB6 push eax
    W32(c.esp + 0x34u, 0x4u);  // 00720FB7 mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221E8u), 0x00720FC5);  // 00720FBF call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 00720FC5 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00720FC8 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 00720FCC mov ebx, eax
    W32(c.esp + 0x24u, c.esi);  // 00720FCE mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00720FD7);  // 00720FD2 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00720FD7 mov edx, [0x00921FDC]
    c.eax = 0xB8D29E90u;  // 00720FDD mov eax, 0xB8D29E90
    Push(c, c.eax);  // 00720FE2 push eax
    Push(c, c.ecx);  // 00720FE3 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 00720FE4 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 00720FEA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00720FEC mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00720FF0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00720FF7);  // 00720FF2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00720FF7 add esp, 0x08
    Push(c, 0x81CA2Cu);  // 00720FFA push 0x81CA2C
    c.ecx = c.esp + 0x18u;  // 00720FFF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00721008);  // 00721003 call 0x0011EB50
    Push(c, c.ecx);  // 00721008 push ecx
    c.edx = c.esp + 0x18u;  // 00721009 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0072100D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072100F mov [esp+0x1C], esp
    Push(c, c.edx);  // 00721013 push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 00721014 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D5E0, 0x00721021);  // 0072101C call 0x0011D5E0
    Push(c, c.ebp);  // 00721021 push ebp
    CallAt(c, R32(0x922C44u), 0x00721028);  // 00721022 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00721028 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0072102B lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 0072102F mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00721038);  // 00721033 call 0x0011D640
    Push(c, 0x7F96D8u);  // 00721038 push 0x7F96D8
    c.ecx = c.esp + 0x18u;  // 0072103D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00721046);  // 00721041 call 0x0011EB50
    c.edi = R32(0x921FDCu);  // 00721046 mov edi, [0x00921FDC]
    Push(c, c.ecx);  // 0072104C push ecx
    c.eax = c.esp + 0x18u;  // 0072104D lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00721051 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00721053 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00721057 push eax
    W32(c.esp + 0x2Cu, 0x6u);  // 00721058 mov dword ptr [esp+0x2C], 0x06
    c.edi = c.edi + 0xA78u;  // 00721060 add edi, 0xA78
    CallAt(c, 0x0011D5E0, 0x0072106B);  // 00721066 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 0072106B mov ecx, [edi]
    Push(c, c.ecx);  // 0072106D push ecx
    CallAt(c, R32(0x922C44u), 0x00721074);  // 0072106E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00721074 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00721077 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 0072107B mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00721084);  // 0072107F call 0x0011D640
    Push(c, 0x7F6024u);  // 00721084 push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 00721089 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00721092);  // 0072108D call 0x0011EB50
    c.edi = R32(0x921FDCu);  // 00721092 mov edi, [0x00921FDC]
    W32(c.esp + 0x24u, 0x7u);  // 00721098 mov dword ptr [esp+0x24], 0x07
    c.edi = c.edi + 0x858u;  // 007210A0 add edi, 0x858
    Push(c, c.ecx);  // 007210A6 push ecx
    c.edx = c.esp + 0x18u;  // 007210A7 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 007210AB mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007210AD mov [esp+0x1C], esp
    Push(c, c.edx);  // 007210B1 push edx
    CallAt(c, 0x0011D5E0, 0x007210B7);  // 007210B2 call 0x0011D5E0
    c.eax = R32(c.edi);  // 007210B7 mov eax, [edi]
    Push(c, c.eax);  // 007210B9 push eax
    CallAt(c, R32(0x922C44u), 0x007210C0);  // 007210BA call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007210C0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007210C3 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 007210C7 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x007210D0);  // 007210CB call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 007210D0 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 007210D6 mov eax, [ecx+0xA78]
    Push(c, 0x1u);  // 007210DC push 0x01
    Push(c, 0x1u);  // 007210DE push 0x01
    Push(c, 0x1u);  // 007210E0 push 0x01
    Push(c, c.eax);  // 007210E2 push eax
    CallAt(c, R32(0x9223A0u), 0x007210E9);  // 007210E3 call [0x009223A0]
    c.edx = R32(0x921FDCu);  // 007210E9 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 007210EF mov eax, [edx+0x858]
    Push(c, 0x1u);  // 007210F5 push 0x01
    Push(c, 0x1u);  // 007210F7 push 0x01
    Push(c, 0x1u);  // 007210F9 push 0x01
    Push(c, c.eax);  // 007210FB push eax
    CallAt(c, R32(0x9223A0u), 0x00721102);  // 007210FC call [0x009223A0]
    c.eax = R32(0x921FDCu);  // 00721102 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 00721107 mov eax, [eax+0xA78]
    Push(c, c.eax);  // 0072110D push eax
    CallAt(c, R32(0x922A40u), 0x00721114);  // 0072110E call [0x00922A40]
    c.ecx = R32(0x921FDCu);  // 00721114 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x858u);  // 0072111A mov eax, [ecx+0x858]
    Push(c, c.eax);  // 00721120 push eax
    CallAt(c, R32(0x922A40u), 0x00721127);  // 00721121 call [0x00922A40]
    c.edx = R32(0x921FDCu);  // 00721127 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA78u);  // 0072112D mov esi, [edx+0xA78]
    Push(c, 0x10u);  // 00721133 push 0x10
    CallAt(c, R32(0x922928u), 0x0072113B);  // 00721135 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 0072113B add esp, 0x2C
    if (c.eax != 0) {  // 00721140 jz 0x00721157
        W32(c.eax, 0x7F4A28u);  // 00721142 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6E5360u);  // 00721148 mov dword ptr [eax+0x04], 0x6E5360
        W32(c.eax + 0x8u, c.esi);  // 0072114F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00721152 mov [eax+0x0C], ebp
        goto loc_00721159;  // 00721155 jmp 0x00721159
    }
    c.eax = 0u;  // 00721157 xor eax, eax
loc_00721159:
    Push(c, 0x0u);  // 00721159 push 0x00
    Push(c, c.eax);  // 0072115B push eax
    Push(c, c.esi);  // 0072115C push esi
    Push(c, 0x0u);  // 0072115D push 0x00
    Push(c, 0x0u);  // 0072115F push 0x00
    Push(c, 0x0u);  // 00721161 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00721169);  // 00721163 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00721169 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x858u);  // 0072116E mov esi, [eax+0x858]
    Push(c, 0xCu);  // 00721174 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072117C);  // 00721176 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0072117C add esp, 0x1C
    if (c.eax != 0) {  // 00721181 jz 0x00721195
        W32(c.eax, 0x7F5BA0u);  // 00721183 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D58A0u);  // 00721189 mov dword ptr [eax+0x04], 0x6D58A0
        W32(c.eax + 0x8u, c.esi);  // 00721190 mov [eax+0x08], esi
        goto loc_00721197;  // 00721193 jmp 0x00721197
    }
    c.eax = 0u;  // 00721195 xor eax, eax
loc_00721197:
    Push(c, 0x0u);  // 00721197 push 0x00
    Push(c, c.eax);  // 00721199 push eax
    Push(c, c.esi);  // 0072119A push esi
    Push(c, 0x0u);  // 0072119B push 0x00
    Push(c, 0x0u);  // 0072119D push 0x00
    Push(c, 0x0u);  // 0072119F push 0x00
    CallAt(c, R32(0x92216Cu), 0x007211A7);  // 007211A1 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 007211A7 mov ecx, [0x00921FDC]
    c.esi = R32(c.ecx + 0xA78u);  // 007211AD mov esi, [ecx+0xA78]
    Push(c, 0xCu);  // 007211B3 push 0x0C
    CallAt(c, R32(0x922928u), 0x007211BB);  // 007211B5 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007211BB add esp, 0x1C
    ua = c.eax;
    c.edi = 0x6D5960u;  // 007211C0 mov edi, 0x6D5960
    if (ua != 0) {  // 007211C5 jz 0x007211D5
        W32(c.eax, 0x7F5BA0u);  // 007211C7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 007211CD mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 007211D0 mov [eax+0x08], esi
        goto loc_007211D7;  // 007211D3 jmp 0x007211D7
    }
    c.eax = 0u;  // 007211D5 xor eax, eax
loc_007211D7:
    Push(c, 0x0u);  // 007211D7 push 0x00
    Push(c, c.eax);  // 007211D9 push eax
    Push(c, c.esi);  // 007211DA push esi
    Push(c, 0x0u);  // 007211DB push 0x00
    Push(c, 0x0u);  // 007211DD push 0x00
    Push(c, 0x0u);  // 007211DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x007211E7);  // 007211E1 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 007211E7 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x858u);  // 007211ED mov esi, [edx+0x858]
    Push(c, 0xCu);  // 007211F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x007211FB);  // 007211F5 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007211FB add esp, 0x1C
    if (c.eax != 0) {  // 00721200 jz 0x00721210
        W32(c.eax, 0x7F5BA0u);  // 00721202 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00721208 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0072120B mov [eax+0x08], esi
        goto loc_00721212;  // 0072120E jmp 0x00721212
    }
    c.eax = 0u;  // 00721210 xor eax, eax
loc_00721212:
    Push(c, 0x0u);  // 00721212 push 0x00
    Push(c, c.eax);  // 00721214 push eax
    Push(c, c.esi);  // 00721215 push esi
    Push(c, 0x0u);  // 00721216 push 0x00
    Push(c, 0x0u);  // 00721218 push 0x00
    Push(c, 0x0u);  // 0072121A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00721222);  // 0072121C call [0x0092216C]
    c.eax = R32(c.esp + 0x28u);  // 00721222 mov eax, [esp+0x28]
    Push(c, 0x0u);  // 00721226 push 0x00
    Push(c, 0xAA4721BCu);  // 00721228 push 0xAA4721BC
    Push(c, c.eax);  // 0072122D push eax
    CallAt(c, R32(0x922A34u), 0x00721234);  // 0072122E call [0x00922A34]
    Push(c, c.ebx);  // 00721234 push ebx
    CallAt(c, R32(0x9221ECu), 0x0072123B);  // 00721235 call [0x009221EC]
    c.ecx = R32(0x921FDCu);  // 0072123B mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x28u;  // 00721241 add esp, 0x28
    if (c.ecx != 0) {  // 00721246 jz 0x0072124D
        c.ecx = c.ecx + 0x4u;  // 00721248 add ecx, 0x04
        goto loc_0072124F;  // 0072124B jmp 0x0072124F
    }
    c.ecx = 0u;  // 0072124D xor ecx, ecx
loc_0072124F:
    c.eax = 0xAA4721BCu;  // 0072124F mov eax, 0xAA4721BC
    Push(c, c.eax);  // 00721254 push eax
    Push(c, c.ecx);  // 00721255 push ecx
    c.ecx = R32(c.ecx);  // 00721256 mov ecx, [ecx]
    c.eax = c.esp;  // 00721258 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072125A mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0072125E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00721265);  // 00721260 call 0x0011E570
    c.edx = R32(0x921FDCu);  // 00721265 mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0x858u);  // 0072126B mov ecx, [edx+0x858]
    c.esp = c.esp + 0x4u;  // 00721271 add esp, 0x04
    c.eax = c.esp;  // 00721274 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00721276 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0072127A mov [eax], ecx
    CallAt(c, 0x001951F0, 0x00721281);  // 0072127C call 0x001951F0
    Push(c, 0x0u);  // 00721281 push 0x00
    W32(c.eax, 0x1u);  // 00721283 mov dword ptr [eax], 0x01
    c.edx = R32(0x921FDCu);  // 00721289 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 0072128F mov eax, [edx+0x858]
    Push(c, 0x0u);  // 00721295 push 0x00
    Push(c, 0x0u);  // 00721297 push 0x00
    Push(c, c.eax);  // 00721299 push eax
    CallAt(c, R32(0x9223A0u), 0x007212A0);  // 0072129A call [0x009223A0]
    c.eax = R32(0x921FDCu);  // 007212A0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 007212A5 add esp, 0x14
    if (c.eax != 0) {  // 007212AA jz 0x007212B1
        c.eax = c.eax + 0x4u;  // 007212AC add eax, 0x04
        goto loc_007212B3;  // 007212AF jmp 0x007212B3
    }
    c.eax = 0u;  // 007212B1 xor eax, eax
loc_007212B3:
    c.eax = R32(c.eax);  // 007212B3 mov eax, [eax]
    Push(c, 0xDEB2EFE3u);  // 007212B5 push 0xDEB2EFE3
    Push(c, c.eax);  // 007212BA push eax
    CallAt(c, R32(0x9221A4u), 0x007212C1);  // 007212BB call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 007212C1 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 007212C6 mov esi, [eax+0xA78]
    Push(c, 0x10u);  // 007212CC push 0x10
    CallAt(c, R32(0x922928u), 0x007212D4);  // 007212CE call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007212D4 add esp, 0x0C
    if (c.eax != 0) {  // 007212D9 jz 0x007212F4
        W32(c.eax, 0x7F4B00u);  // 007212DB mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x71AAB0u);  // 007212E1 mov dword ptr [eax+0x04], 0x71AAB0
        W32(c.eax + 0x8u, c.esi);  // 007212E8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1C849BD6u);  // 007212EB mov dword ptr [eax+0x0C], 0x1C849BD6
        goto loc_007212F6;  // 007212F2 jmp 0x007212F6
    }
    c.eax = 0u;  // 007212F4 xor eax, eax
loc_007212F6:
    Push(c, 0x0u);  // 007212F6 push 0x00
    Push(c, c.eax);  // 007212F8 push eax
    Push(c, c.esi);  // 007212F9 push esi
    Push(c, 0x0u);  // 007212FA push 0x00
    Push(c, 0x0u);  // 007212FC push 0x00
    Push(c, 0x0u);  // 007212FE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00721306);  // 00721300 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00721306 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072130B add esp, 0x18
    if (c.eax != 0) {  // 00721310 jz 0x00721317
        c.ecx = c.eax + 0x4u;  // 00721312 lea ecx, [eax+0x04]
        goto loc_00721319;  // 00721315 jmp 0x00721319
    }
    c.ecx = 0u;  // 00721317 xor ecx, ecx
loc_00721319:
    c.eax = 0x1C849BD6u;  // 00721319 mov eax, 0x1C849BD6
    Push(c, c.eax);  // 0072131E push eax
    Push(c, c.ecx);  // 0072131F push ecx
    c.ecx = R32(c.ecx);  // 00721320 mov ecx, [ecx]
    c.eax = c.esp;  // 00721322 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00721324 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00721328 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072132F);  // 0072132A call 0x0011E570
    c.edx = R32(0x921FDCu);  // 0072132F mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00721335 mov eax, [edx+0xA78]
    Push(c, c.eax);  // 0072133B push eax
    CallAt(c, R32(0x922214u), 0x00721342);  // 0072133C call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00721342 add esp, 0x0C
    if (c.eax == 0) goto loc_0072137E;  // 00721347 jz 0x0072137E
    c.ecx = R32(0x921FDCu);  // 00721349 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 0072134F mov eax, [ecx+0xA78]
    Push(c, c.eax);  // 00721355 push eax
    CallAt(c, R32(0x922210u), 0x0072135C);  // 00721356 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0072135C add esp, 0x04
    if (c.eax == 0) goto loc_0072137E;  // 00721361 jz 0x0072137E
    c.edx = R32(0x921FDCu);  // 00721363 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00721369 mov eax, [edx+0xA78]
    Push(c, 0xFCD9FCBu);  // 0072136F push 0xFCD9FCB
    Push(c, c.eax);  // 00721374 push eax
    CallAt(c, R32(0x9221A4u), 0x0072137B);  // 00721375 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0072137B add esp, 0x08
loc_0072137E:
    c.ecx = R32(c.esp + 0x1Cu);  // 0072137E mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00721382 pop edi
    c.esi = Pop(c);  // 00721383 pop esi
    c.ebp = Pop(c);  // 00721384 pop ebp
    W32(c.fs_base, c.ecx);  // 00721385 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072138C pop ebx
    c.esp = c.esp + 0x18u;  // 0072138D add esp, 0x18
    return Ret(c);  // 00721390 ret
}

// BroLvl_mons1_Wait_GetTime_event9_axis_group2 (0072718A): calls Scr_Wait, the script interface's GScr_GetTime, Mission_Call13BE00_Level ("event9_axis_group2"), 0x6F5BD0 ("event9_axis_group2"), Scr_Wait, Scr_HashName ("objective 9 complete"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_mons1_SetGoalNodeByTargetname ("event9_chain6"), BroLvl_mons1_AliveSetGoalEntityLoop, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_WaitLoop_6ED030, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_CopyEntArrayLoop, Scr_WaitFrames, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_AliveLoopA, the script interface's Ent_SetSightFlags, the script interface's GScr_PlaySoundWithNotify ("MON_E11LAA_HAW_Somebodyge"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_mons1_SetGoalNodeByTargetname ("event11_transitionchain1"), BroLvl_mons1_AliveSetGoalEntityLoop, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_GetEntArray ("event10_reachedHedgerows"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x3F000000, 0x3F800000, 0x3F400000, 0xDFB0A493); sets to 1 the byte +0x8DC of an object it holds (the level object for a notify); threads of BroLvl_mons1_DelaneySpot, BroLvl_mons1_Event9KickBoards, Scr_StartThread_ent_MONS1; in an SEH frame, its script strings released
void BroLvl_mons1_Wait_GetTime_event9_axis_group2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0072718A lea ebx, [ebx]
loc_00727190:
    Push(c, 0x3F000000u);  // 00727190 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0072719A);  // 00727195 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072719A add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x007271A3);  // 0072719D call [0x009223C4]
    c.eax = c.eax - c.esi;  // 007271A3 sub eax, esi
    c.edx = 0u;  // 007271A5 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 007271A9 setl dl
    c.eax = c.edx;  // 007271AC mov eax, edx
    if (c.eax != c.ebp) goto loc_00727190;  // 007271B0 jnz 0x00727190
    Push(c, c.ecx);  // 007271B2 push ecx
    c.ecx = c.esp;  // 007271B3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007271B5 mov [esp+0x1C], esp
    Push(c, 0x81D00Cu);  // 007271B9 push 0x81D00C
    CallAt(c, 0x0011EB50, 0x007271C3);  // 007271BE call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x007271C8);  // 007271C3 call 0x0013BFC0
    c.eax = R32(0x921FDCu);  // 007271C8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 007271CD add esp, 0x04
    if (c.eax != c.ebp) {  // 007271D2 jz 0x007271D9
        c.esi = c.eax + 0x4u;  // 007271D4 lea esi, [eax+0x04]
        goto loc_007271DB;  // 007271D7 jmp 0x007271DB
    }
    c.esi = 0u;  // 007271D9 xor esi, esi
loc_007271DB:
    LoadSS(c, 0, R32(0x83EF1Cu));  // 007271DB movss xmm0, dword ptr [0x0083EF1C]
    Push(c, c.ecx);  // 007271E3 push ecx
    c.eax = c.esp;  // 007271E4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007271E6 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 007271EA push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 007271EB movss [eax], xmm0
    c.eax = c.esp;  // 007271EF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007271F1 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 007271F5 mov byte ptr [eax], 0x00
    c.eax = R32(0x922EBCu);  // 007271F8 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 007271FD push eax
    Push(c, c.ecx);  // 007271FE push ecx
    c.ecx = c.esp;  // 007271FF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00727201 mov [esp+0x28], esp
    Push(c, 0x81D00Cu);  // 00727205 push 0x81D00C
    CallAt(c, 0x0011EB50, 0x0072720F);  // 0072720A call 0x0011EB50
    Push(c, c.ecx);  // 0072720F push ecx
    c.ecx = c.esp;  // 00727210 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00727212 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00727216 push 0x922E90
    W32(c.esp + 0x3Cu, 0x4u);  // 0072721B mov dword ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D5E0, 0x00727228);  // 00727223 call 0x0011D5E0
    Push(c, c.ecx);  // 00727228 push ecx
    c.ecx = R32(c.esi);  // 00727229 mov ecx, [esi]
    c.eax = c.esp;  // 0072722B mov eax, esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072722D or edi, 0xFFFFFFFF
    W32(c.esp + 0x30u, c.esp);  // 00727230 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00727234 mov [eax], ecx
    W32(c.esp + 0x3Cu, c.edi);  // 00727236 mov [esp+0x3C], edi
    CallAt(c, 0x006F5BD0, 0x0072723F);  // 0072723A call 0x006F5BD0
    c.edx = R32(0x921FDCu);  // 0072723F mov edx, [0x00921FDC]
    Push(c, 0x3F800000u);  // 00727245 push 0x3F800000
    W8(c.edx + 0x8DCu, uint8_t(0x1u));  // 0072724A mov byte ptr [edx+0x8DC], 0x01
    CallAt(c, 0x0011E4F0, 0x00727256);  // 00727251 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00727256 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072725B add esp, 0x1C
    if (c.eax != c.ebp) {  // 00727260 jz 0x00727267
        c.esi = c.eax + 0x4u;  // 00727262 lea esi, [eax+0x04]
        goto loc_00727269;  // 00727265 jmp 0x00727269
    }
    c.esi = 0u;  // 00727267 xor esi, esi
loc_00727269:
    c.eax = c.esp + 0x18u;  // 00727269 lea eax, [esp+0x18]
    Push(c, 0x812928u);  // 0072726D push 0x812928
    Push(c, c.eax);  // 00727272 push eax
    CallAt(c, 0x0011D890, 0x00727278);  // 00727273 call 0x0011D890
    c.eax = R32(c.eax);  // 00727278 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072727A mov ecx, [esi]
    Push(c, c.eax);  // 0072727C push eax
    Push(c, c.ecx);  // 0072727D push ecx
    CallAt(c, R32(0x9221A4u), 0x00727284);  // 0072727E call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 00727284 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 00727289 add esp, 0x10
    if (c.eax != c.ebp) {  // 0072728E jz 0x00727295
        c.eax = c.eax + 0x4u;  // 00727290 add eax, 0x04
        goto loc_00727297;  // 00727293 jmp 0x00727297
    }
    c.eax = 0u;  // 00727295 xor eax, eax
loc_00727297:
    c.esi = R32(c.eax);  // 00727297 mov esi, [eax]
    Push(c, 0x14u);  // 00727299 push 0x14
    CallAt(c, R32(0x922928u), 0x007272A1);  // 0072729B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007272A1 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x6F5910u;  // 007272A6 mov ebx, 0x6F5910
    if (ua != ub) {  // 007272AB jz 0x007272C8
        W32(c.eax, 0x8023C8u);  // 007272AD mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.ebx);  // 007272B3 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 007272B6 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 007272B9 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 007272BF mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 007272C2 mov byte ptr [eax+0x10], 0x00
        goto loc_007272CA;  // 007272C6 jmp 0x007272CA
    }
    c.eax = 0u;  // 007272C8 xor eax, eax
loc_007272CA:
    Push(c, c.ebp);  // 007272CA push ebp
    Push(c, c.eax);  // 007272CB push eax
    Push(c, c.esi);  // 007272CC push esi
    Push(c, c.ebp);  // 007272CD push ebp
    Push(c, c.ebp);  // 007272CE push ebp
    Push(c, c.ebp);  // 007272CF push ebp
    CallAt(c, R32(0x92216Cu), 0x007272D6);  // 007272D0 call [0x0092216C]
    Push(c, 0x3F400000u);  // 007272D6 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x007272E0);  // 007272DB call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 007272E0 add esp, 0x18
    c.ecx = c.esp;  // 007272E3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007272E5 mov [esp+0x1C], esp
    Push(c, 0x81CFE8u);  // 007272E9 push 0x81CFE8
    CallAt(c, 0x0011EB50, 0x007272F3);  // 007272EE call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007272F8);  // 007272F3 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 007272F8 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 007272FE mov eax, esp
    W32(c.eax, c.edx);  // 00727300 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00727302 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00727307 add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 0072730C mov [esp+0x1C], esp
    Push(c, c.eax);  // 00727310 push eax
    CallAt(c, 0x006ECEF0, 0x00727316);  // 00727311 call 0x006ECEF0
    c.ecx = R32(0x921FDCu);  // 00727316 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 0072731C mov edx, [ecx+0xA78]
    c.esp = c.esp + 0x4u;  // 00727322 add esp, 0x04
    c.eax = c.esp;  // 00727325 mov eax, esp
    W32(c.eax, c.edx);  // 00727327 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00727329 mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 0072732E mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 00727332 sub esp, 0x0C
    c.ecx = c.esp;  // 00727335 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 00727337 add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 0072733C mov [esp+0x28], esp
    Push(c, c.eax);  // 00727340 push eax
    W32(c.ecx, c.ebp);  // 00727341 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00727343 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 00727346 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0072734E);  // 00727349 call 0x0045C270
    CallAt(c, 0x006ED030, 0x00727353);  // 0072734E call 0x006ED030
    c.esp = c.esp + 0x10u;  // 00727353 add esp, 0x10
    goto loc_00727360;  // 00727356 jmp 0x00727360
loc_00727360:
    LoadSS(c, 0, R32(0x83ECF4u));  // 00727360 movss xmm0, dword ptr [0x0083ECF4]
    Push(c, c.ecx);  // 00727368 push ecx
    c.eax = c.esp;  // 00727369 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0072736B movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0072736F mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 00727374 mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 00727378 sub esp, 0x0C
    c.ecx = c.esp;  // 0072737B mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072737D add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 00727382 mov [esp+0x28], esp
    Push(c, c.eax);  // 00727386 push eax
    W32(c.ecx, c.ebp);  // 00727387 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00727389 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072738C mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00727394);  // 0072738F call 0x0045C270
    c.eax = c.esp + 0x23u;  // 00727394 lea eax, [esp+0x23]
    Push(c, c.eax);  // 00727398 push eax
    CallAt(c, 0x006EB0D0, 0x0072739E);  // 00727399 call 0x006EB0D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0072739E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 007273A0 add esp, 0x14
    if ((c.ecx & 0xFF) == 0) {  // 007273A5 jnz 0x007273B2
        Push(c, c.ebp);  // 007273A7 push ebp
        CallAt(c, 0x0011E540, 0x007273AD);  // 007273A8 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 007273AD add esp, 0x04
        goto loc_00727360;  // 007273B0 jmp 0x00727360
    }
    c.esi = R32(0x921FDCu);  // 007273B2 mov esi, [0x00921FDC]
    if (c.esi != c.ebp) {  // 007273BA jz 0x007273C1
        c.esi = c.esi + 0x4u;  // 007273BC add esi, 0x04
        goto loc_007273C3;  // 007273BF jmp 0x007273C3
    }
    c.esi = 0u;  // 007273C1 xor esi, esi
loc_007273C3:
    Push(c, c.ecx);  // 007273C3 push ecx
    c.eax = c.esp;  // 007273C4 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 007273C6 mov byte ptr [eax], 0x01
    c.eax = R32(0x921FDCu);  // 007273C9 mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 007273CE mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 007273D2 sub esp, 0x0C
    c.ecx = c.esp;  // 007273D5 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 007273D7 add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 007273DC mov [esp+0x28], esp
    Push(c, c.eax);  // 007273E0 push eax
    W32(c.ecx, c.ebp);  // 007273E1 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 007273E3 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 007273E6 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x007273EE);  // 007273E9 call 0x0045C270
    Push(c, c.ecx);  // 007273EE push ecx
    c.ecx = R32(c.esi);  // 007273EF mov ecx, [esi]
    c.eax = c.esp;  // 007273F1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007273F3 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 007273F7 mov [eax], ecx
    CallAt(c, 0x006EE120, 0x007273FE);  // 007273F9 call 0x006EE120
    c.edx = R32(0x921FDCu);  // 007273FE mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00727404 mov eax, [edx+0xA78]
    Push(c, c.ebp);  // 0072740A push ebp
    Push(c, 0x1u);  // 0072740B push 0x01
    Push(c, 0x1u);  // 0072740D push 0x01
    Push(c, c.eax);  // 0072740F push eax
    CallAt(c, R32(0x9223A0u), 0x00727416);  // 00727410 call [0x009223A0]
    c.esp = c.esp + 0x24u;  // 00727416 add esp, 0x24
    Push(c, 0x81CFCCu);  // 00727419 push 0x81CFCC
    c.ecx = c.esp + 0x18u;  // 0072741E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00727427);  // 00727422 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 00727427 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 0072742C mov eax, [eax+0xA78]
    Push(c, c.ebp);  // 00727432 push ebp
    Push(c, 0xDFB0A493u);  // 00727433 push 0xDFB0A493
    c.ecx = c.esp + 0x1Cu;  // 00727438 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0072743C push ecx
    Push(c, c.eax);  // 0072743D push eax
    W32(c.esp + 0x34u, 0x5u);  // 0072743E mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x92220Cu), 0x0072744C);  // 00727446 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072744C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072744F lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 00727453 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072745C);  // 00727457 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072745C mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 00727462 mov eax, 0xDFB0A493
    Push(c, c.eax);  // 00727467 push eax
    Push(c, c.ecx);  // 00727468 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 00727469 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0072746F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00727471 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00727475 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072747C);  // 00727477 call 0x0011E570
    c.edx = R32(0x921FDCu);  // 0072747C mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x938u);  // 00727482 mov esi, [edx+0x938]
    Push(c, 0xCu);  // 00727488 push 0x0C
    CallAt(c, R32(0x922928u), 0x00727490);  // 0072748A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00727490 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00727495 jz 0x007274A9
        W32(c.eax, 0x7F5BA0u);  // 00727497 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F9320u);  // 0072749D mov dword ptr [eax+0x04], 0x6F9320
        W32(c.eax + 0x8u, c.esi);  // 007274A4 mov [eax+0x08], esi
        goto loc_007274AB;  // 007274A7 jmp 0x007274AB
    }
    c.eax = 0u;  // 007274A9 xor eax, eax
loc_007274AB:
    Push(c, c.ebp);  // 007274AB push ebp
    Push(c, c.eax);  // 007274AC push eax
    Push(c, c.esi);  // 007274AD push esi
    Push(c, c.ebp);  // 007274AE push ebp
    Push(c, c.ebp);  // 007274AF push ebp
    Push(c, c.ebp);  // 007274B0 push ebp
    CallAt(c, R32(0x92216Cu), 0x007274B7);  // 007274B1 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007274B7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007274BC add esp, 0x18
    if (c.eax != c.ebp) {  // 007274C1 jz 0x007274C8
        c.ecx = c.eax + 0x4u;  // 007274C3 lea ecx, [eax+0x04]
        goto loc_007274CA;  // 007274C6 jmp 0x007274CA
    }
    c.ecx = 0u;  // 007274C8 xor ecx, ecx
loc_007274CA:
    c.eax = 0x6AA074Du;  // 007274CA mov eax, 0x6AA074D
    Push(c, c.eax);  // 007274CF push eax
    Push(c, c.ecx);  // 007274D0 push ecx
    c.ecx = R32(c.ecx);  // 007274D1 mov ecx, [ecx]
    c.eax = c.esp;  // 007274D3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007274D5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 007274D9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007274E0);  // 007274DB call 0x0011E570
    c.esp = c.esp + 0x4u;  // 007274E0 add esp, 0x04
    c.ecx = c.esp;  // 007274E3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007274E5 mov [esp+0x1C], esp
    Push(c, 0x81CFB0u);  // 007274E9 push 0x81CFB0
    CallAt(c, 0x0011EB50, 0x007274F3);  // 007274EE call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007274F8);  // 007274F3 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 007274F8 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 007274FE mov eax, esp
    W32(c.eax, c.edx);  // 00727500 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00727502 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00727507 add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 0072750C mov [esp+0x1C], esp
    Push(c, c.eax);  // 00727510 push eax
    CallAt(c, 0x006ECEF0, 0x00727516);  // 00727511 call 0x006ECEF0
    Push(c, 0x3F000000u);  // 00727516 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00727520);  // 0072751B call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00727520 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 00727525 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0072752A jz 0x00727531
        c.eax = c.eax + 0x4u;  // 0072752C add eax, 0x04
        goto loc_00727533;  // 0072752F jmp 0x00727533
    }
    c.eax = 0u;  // 00727531 xor eax, eax
loc_00727533:
    c.esi = R32(c.eax);  // 00727533 mov esi, [eax]
    Push(c, 0x14u);  // 00727535 push 0x14
    CallAt(c, R32(0x922928u), 0x0072753D);  // 00727537 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072753D add esp, 0x04
    if (c.eax != c.ebp) {  // 00727542 jz 0x0072755F
        W32(c.eax, 0x8023C8u);  // 00727544 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.ebx);  // 0072754A mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 0072754D mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00727550 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00727556 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00727559 mov byte ptr [eax+0x10], 0x00
        goto loc_00727561;  // 0072755D jmp 0x00727561
    }
    c.eax = 0u;  // 0072755F xor eax, eax
loc_00727561:
    Push(c, c.ebp);  // 00727561 push ebp
    Push(c, c.eax);  // 00727562 push eax
    Push(c, c.esi);  // 00727563 push esi
    Push(c, c.ebp);  // 00727564 push ebp
    Push(c, c.ebp);  // 00727565 push ebp
    Push(c, c.ebp);  // 00727566 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072756D);  // 00727567 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072756D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00727572 add esp, 0x18
    if (c.eax != c.ebp) {  // 00727577 jz 0x0072757E
        c.ecx = c.eax + 0x4u;  // 00727579 lea ecx, [eax+0x04]
        goto loc_00727580;  // 0072757C jmp 0x00727580
    }
    c.ecx = 0u;  // 0072757E xor ecx, ecx
loc_00727580:
    c.edx = R32(c.ecx);  // 00727580 mov edx, [ecx]
    c.eax = c.eax + 0xA64u;  // 00727582 add eax, 0xA64
    Push(c, c.eax);  // 00727587 push eax
    Push(c, c.ecx);  // 00727588 push ecx
    c.eax = c.esp;  // 00727589 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072758B mov [esp+0x20], esp
    Push(c, 0x6ECF70u);  // 0072758F push 0x6ECF70
    Push(c, c.ebp);  // 00727594 push ebp
    Push(c, c.ebp);  // 00727595 push ebp
    Push(c, c.ebp);  // 00727596 push ebp
    Push(c, c.ebp);  // 00727597 push ebp
    W32(c.eax, c.edx);  // 00727598 mov [eax], edx
    CallAt(c, 0x004B1850, 0x0072759F);  // 0072759A call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 0072759F add esp, 0x1C
    Push(c, 0x81CF94u);  // 007275A2 push 0x81CF94
    c.ecx = c.esp + 0x18u;  // 007275A7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007275B0);  // 007275AB call 0x0011EB50
    Push(c, c.ebp);  // 007275B0 push ebp
    Push(c, c.ebp);  // 007275B1 push ebp
    Push(c, c.ebp);  // 007275B2 push ebp
    c.eax = c.esp + 0x20u;  // 007275B3 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007275B7 push 0xD786B4C
    Push(c, c.eax);  // 007275BC push eax
    W32(c.esp + 0x38u, 0x6u);  // 007275BD mov dword ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221C4u), 0x007275CB);  // 007275C5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007275CB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007275CE lea ecx, [esp+0x14]
    c.esi = c.eax;  // 007275D2 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 007275D4 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x007275DD);  // 007275D8 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 007275DD mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007275E2 push eax
    Push(c, c.ecx);  // 007275E3 push ecx
    c.eax = c.esp;  // 007275E4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007275E6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 007275EA mov [eax], esi
    CallAt(c, 0x0011E570, 0x007275F1);  // 007275EC call 0x0011E570
    c.eax = R32(0x921FDCu);  // 007275F1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007275F6 add esp, 0x08
    if (c.eax != c.ebp) {  // 007275FB jz 0x00727602
        c.eax = c.eax + 0x4u;  // 007275FD add eax, 0x04
        goto loc_00727604;  // 00727600 jmp 0x00727604
    }
    c.eax = 0u;  // 00727602 xor eax, eax
loc_00727604:
    c.esi = R32(c.eax);  // 00727604 mov esi, [eax]
    Push(c, 0xCu);  // 00727606 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072760E);  // 00727608 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072760E add esp, 0x04
    if (c.eax != c.ebp) {  // 00727613 jz 0x00727627
        W32(c.eax, 0x7F5BA0u);  // 00727615 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x726E00u);  // 0072761B mov dword ptr [eax+0x04], 0x726E00
        W32(c.eax + 0x8u, c.esi);  // 00727622 mov [eax+0x08], esi
        goto loc_00727629;  // 00727625 jmp 0x00727629
    }
    c.eax = 0u;  // 00727627 xor eax, eax
loc_00727629:
    Push(c, c.ebp);  // 00727629 push ebp
    Push(c, c.eax);  // 0072762A push eax
    Push(c, c.esi);  // 0072762B push esi
    Push(c, c.ebp);  // 0072762C push ebp
    Push(c, c.ebp);  // 0072762D push ebp
    Push(c, c.ebp);  // 0072762E push ebp
    CallAt(c, R32(0x92216Cu), 0x00727635);  // 0072762F call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00727635 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00727639 add esp, 0x18
    c.edi = Pop(c);  // 0072763C pop edi
    c.esi = Pop(c);  // 0072763D pop esi
    c.ebp = Pop(c);  // 0072763E pop ebp
    W32(c.fs_base, c.ecx);  // 0072763F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00727646 pop ebx
    c.esp = c.esp + 0x18u;  // 00727647 add esp, 0x18
    return Ret(c);  // 0072764A ret
}

// BroLvl_mons1_Event9Orchard (00727FC0): calls BroLvl_mons1_SetGoalNodeByTargetname ("event9_chain1"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_mons1_Call ("event9_axis_group1"), BroLvl_mons1_SetGoalNodeByTargetname ("event9_chain2"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_WaitLoop_6ED030, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_CopyEntArrayLoop, Scr_Wait, Scr_HashName ("objective 8 complete"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "event9_gateOpen_1"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetEntArray ("event9_orchardGate"), BroLvl_mons1_KickOpenFence, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_mons1_SetGoalNodeByTargetname ("event9_chain3"), BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's GScr_ZoneClearField34, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x3F400000); sets to 1 the bytes +0xA48, +0x20 of an object it holds (the level object for a notify); threads of BroLvl_mons1_DelaneySpot, BroLvl_mons1_Event9Field; in an SEH frame, its script strings released
void BroLvl_mons1_Event9Orchard(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    Push(c, 0xFFFFFFFFu);  // 00727FC0 push 0xFFFFFFFF
    Push(c, 0x3641A5u);  // 00727FC2 push 0x3641A5
    c.eax = R32(c.fs_base);  // 00727FC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00727FCD push eax
    W32(c.fs_base, c.esp);  // 00727FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00727FD5 sub esp, 0x10
    Push(c, c.ebx);  // 00727FD8 push ebx
    Push(c, c.esi);  // 00727FD9 push esi
    Push(c, c.ecx);  // 00727FDA push ecx
    c.ecx = c.esp;  // 00727FDB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00727FDD mov [esp+0x18], esp
    c.ebx = 0u;  // 00727FE1 xor ebx, ebx
    Push(c, 0x81D0ECu);  // 00727FE3 push 0x81D0EC
    W32(c.esp + 0x14u, c.ebx);  // 00727FE8 mov [esp+0x14], ebx
    CallAt(c, 0x0011EB50, 0x00727FF1);  // 00727FEC call 0x0011EB50
    CallAt(c, 0x006D6580, 0x00727FF6);  // 00727FF1 call 0x006D6580
    c.ecx = R32(0x921FFCu);  // 00727FF6 mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 00727FFC mov eax, esp
    W32(c.eax, c.ecx);  // 00727FFE mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00728000 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 00728006 add edx, 0xA64
    W32(c.esp + 0x18u, c.esp);  // 0072800C mov [esp+0x18], esp
    Push(c, c.edx);  // 00728010 push edx
    CallAt(c, 0x006ECEF0, 0x00728016);  // 00728011 call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 00728016 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072801B add esp, 0x08
    if (c.eax != c.ebx) {  // 00728020 jz 0x00728027
        c.eax = c.eax + 0x4u;  // 00728022 add eax, 0x04
        goto loc_00728029;  // 00728025 jmp 0x00728029
    }
    c.eax = 0u;  // 00728027 xor eax, eax
loc_00728029:
    c.esi = R32(c.eax);  // 00728029 mov esi, [eax]
    Push(c, 0x14u);  // 0072802B push 0x14
    CallAt(c, R32(0x922928u), 0x00728033);  // 0072802D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00728033 add esp, 0x04
    if (c.eax != c.ebx) {  // 00728038 jz 0x00728058
        W32(c.eax, 0x8023C8u);  // 0072803A mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 00728040 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 00728047 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0072804A mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00728050 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00728053 mov byte ptr [eax+0x10], bl
        goto loc_0072805A;  // 00728056 jmp 0x0072805A
    }
    c.eax = 0u;  // 00728058 xor eax, eax
loc_0072805A:
    Push(c, c.ebx);  // 0072805A push ebx
    Push(c, c.eax);  // 0072805B push eax
    Push(c, c.esi);  // 0072805C push esi
    Push(c, c.ebx);  // 0072805D push ebx
    Push(c, c.ebx);  // 0072805E push ebx
    Push(c, c.ebx);  // 0072805F push ebx
    CallAt(c, R32(0x92216Cu), 0x00728066);  // 00728060 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 00728066 mov edx, [0x00921FDC]
    W8(c.edx + 0xA48u, uint8_t(0x1u));  // 0072806C mov byte ptr [edx+0xA48], 0x01
    c.eax = R32(0x921FDCu);  // 00728073 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00728078 add esp, 0x18
    if (c.eax != c.ebx) {  // 0072807D jz 0x00728084
        c.esi = c.eax + 0x4u;  // 0072807F lea esi, [eax+0x04]
        goto loc_00728086;  // 00728082 jmp 0x00728086
    }
    c.esi = 0u;  // 00728084 xor esi, esi
loc_00728086:
    Push(c, c.ecx);  // 00728086 push ecx
    c.eax = c.esp;  // 00728087 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00728089 mov [esp+0x18], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0072808D mov byte ptr [eax], bl
    c.eax = R32(0x922EBCu);  // 0072808F mov eax, [0x00922EBC]
    Push(c, c.eax);  // 00728094 push eax
    Push(c, c.ecx);  // 00728095 push ecx
    c.ecx = c.esp;  // 00728096 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00728098 mov [esp+0x20], esp
    Push(c, 0x81D0D8u);  // 0072809C push 0x81D0D8
    CallAt(c, 0x0011EB50, 0x007280A6);  // 007280A1 call 0x0011EB50
    Push(c, c.ecx);  // 007280A6 push ecx
    c.ecx = c.esp;  // 007280A7 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007280A9 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 007280AD push 0x922E90
    W32(c.esp + 0x34u, c.ebx);  // 007280B2 mov [esp+0x34], ebx
    CallAt(c, 0x0011D5E0, 0x007280BB);  // 007280B6 call 0x0011D5E0
    Push(c, c.ecx);  // 007280BB push ecx
    c.ecx = R32(c.esi);  // 007280BC mov ecx, [esi]
    c.eax = c.esp;  // 007280BE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007280C0 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 007280C4 mov [eax], ecx
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007280C6 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x006FA860, 0x007280D3);  // 007280CE call 0x006FA860
    c.esp = c.esp + 0x10u;  // 007280D3 add esp, 0x10
    c.ecx = c.esp;  // 007280D6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007280D8 mov [esp+0x18], esp
    Push(c, 0x81D0C8u);  // 007280DC push 0x81D0C8
    CallAt(c, 0x0011EB50, 0x007280E6);  // 007280E1 call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007280EB);  // 007280E6 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 007280EB mov edx, [0x00921FFC]
    c.eax = c.esp;  // 007280F1 mov eax, esp
    W32(c.eax, c.edx);  // 007280F3 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 007280F5 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 007280FA add eax, 0xA64
    W32(c.esp + 0x18u, c.esp);  // 007280FF mov [esp+0x18], esp
    Push(c, c.eax);  // 00728103 push eax
    CallAt(c, 0x006ECEF0, 0x00728109);  // 00728104 call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 00728109 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072810E add esp, 0x08
    if (c.eax != c.ebx) {  // 00728113 jz 0x0072811A
        c.eax = c.eax + 0x4u;  // 00728115 add eax, 0x04
        goto loc_0072811C;  // 00728118 jmp 0x0072811C
    }
    c.eax = 0u;  // 0072811A xor eax, eax
loc_0072811C:
    c.esi = R32(c.eax);  // 0072811C mov esi, [eax]
    Push(c, 0x14u);  // 0072811E push 0x14
    CallAt(c, R32(0x922928u), 0x00728126);  // 00728120 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00728126 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072812B jz 0x0072814B
        W32(c.eax, 0x8023C8u);  // 0072812D mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 00728133 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 0072813A mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0072813D mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00728143 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00728146 mov byte ptr [eax+0x10], bl
        goto loc_0072814D;  // 00728149 jmp 0x0072814D
    }
    c.eax = 0u;  // 0072814B xor eax, eax
loc_0072814D:
    Push(c, c.ebx);  // 0072814D push ebx
    Push(c, c.eax);  // 0072814E push eax
    Push(c, c.esi);  // 0072814F push esi
    Push(c, c.ebx);  // 00728150 push ebx
    Push(c, c.ebx);  // 00728151 push ebx
    Push(c, c.ebx);  // 00728152 push ebx
    CallAt(c, R32(0x92216Cu), 0x00728159);  // 00728153 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 00728159 mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0xA78u);  // 0072815F mov ecx, [edx+0xA78]
    c.esp = c.esp + 0x14u;  // 00728165 add esp, 0x14
    c.eax = c.esp;  // 00728168 mov eax, esp
    W32(c.eax, c.ecx);  // 0072816A mov [eax], ecx
    c.eax = R32(0x921FDCu);  // 0072816C mov eax, [0x00921FDC]
    W32(c.esp + 0x18u, c.esp);  // 00728171 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 00728175 sub esp, 0x0C
    c.ecx = c.esp;  // 00728178 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072817A add eax, 0xA64
    W32(c.esp + 0x24u, c.esp);  // 0072817F mov [esp+0x24], esp
    Push(c, c.eax);  // 00728183 push eax
    W32(c.ecx, c.ebx);  // 00728184 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00728186 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00728189 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00728191);  // 0072818C call 0x0045C270
    CallAt(c, 0x006ED030, 0x00728196);  // 00728191 call 0x006ED030
    c.esp = c.esp + 0x10u;  // 00728196 add esp, 0x10
    c.esp = c.esp;  // 00728199 lea esp, [esp]
loc_007281A0:
    LoadSS(c, 0, R32(0x83ECF4u));  // 007281A0 movss xmm0, dword ptr [0x0083ECF4]
    Push(c, c.ecx);  // 007281A8 push ecx
    c.eax = c.esp;  // 007281A9 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 007281AB movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 007281AF mov eax, [0x00921FDC]
    W32(c.esp + 0x18u, c.esp);  // 007281B4 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 007281B8 sub esp, 0x0C
    c.ecx = c.esp;  // 007281BB mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 007281BD add eax, 0xA64
    W32(c.esp + 0x24u, c.esp);  // 007281C2 mov [esp+0x24], esp
    Push(c, c.eax);  // 007281C6 push eax
    W32(c.ecx, c.ebx);  // 007281C7 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 007281C9 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 007281CC mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x007281D4);  // 007281CF call 0x0045C270
    c.edx = c.esp + 0x1Bu;  // 007281D4 lea edx, [esp+0x1B]
    Push(c, c.edx);  // 007281D8 push edx
    CallAt(c, 0x006EB0D0, 0x007281DE);  // 007281D9 call 0x006EB0D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007281DE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 007281E0 add esp, 0x14
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 007281E5 jnz 0x007281F6
        Push(c, 0x3DCCCCCDu);  // 007281E7 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x007281F1);  // 007281EC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 007281F1 add esp, 0x04
        goto loc_007281A0;  // 007281F4 jmp 0x007281A0
    }
    c.eax = R32(0x921FDCu);  // 007281F6 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 007281FD jz 0x00728204
        c.esi = c.eax + 0x4u;  // 007281FF lea esi, [eax+0x04]
        goto loc_00728206;  // 00728202 jmp 0x00728206
    }
    c.esi = 0u;  // 00728204 xor esi, esi
loc_00728206:
    c.eax = c.esp + 0x14u;  // 00728206 lea eax, [esp+0x14]
    Push(c, 0x812940u);  // 0072820A push 0x812940
    Push(c, c.eax);  // 0072820F push eax
    CallAt(c, 0x0011D890, 0x00728215);  // 00728210 call 0x0011D890
    c.eax = R32(c.eax);  // 00728215 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00728217 mov ecx, [esi]
    Push(c, c.eax);  // 00728219 push eax
    Push(c, c.ecx);  // 0072821A push ecx
    CallAt(c, R32(0x9221A4u), 0x00728221);  // 0072821B call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00728221 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00728224 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00728229 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00728232);  // 0072822D call 0x0011EB50
    Push(c, 0x81D0B4u);  // 00728232 push 0x81D0B4
    c.ecx = c.esp + 0x14u;  // 00728237 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x1u);  // 0072823B mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011EB50, 0x00728248);  // 00728243 call 0x0011EB50
    Push(c, c.ebx);  // 00728248 push ebx
    Push(c, c.ebx);  // 00728249 push ebx
    c.ecx = c.esp + 0x1Cu;  // 0072824A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0072824E push ecx
    c.edx = c.esp + 0x1Cu;  // 0072824F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00728253 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00728254 mov byte ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221CCu), 0x0072825F);  // 00728259 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072825F add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 00728262 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 00728265 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 00728268 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 0072826C mov [esp+0x0C], eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00728270 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x0072827A);  // 00728275 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0072827A lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0072827E mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072828B);  // 00728286 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072828B mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 00728290 mov eax, [eax+0xA78]
    c.ecx = c.esp + 0xCu;  // 00728296 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0072829A push ecx
    Push(c, c.eax);  // 0072829B push eax
    CallAt(c, R32(0x922688u), 0x007282A2);  // 0072829C call [0x00922688]
    c.edx = R32(0x921FDCu);  // 007282A2 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007282A8 add esp, 0x08
    c.eax = 0x32304Cu;  // 007282AB mov eax, 0x32304C
    Push(c, c.eax);  // 007282B0 push eax
    Push(c, c.ecx);  // 007282B1 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 007282B2 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 007282B8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007282BA mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007282BE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007282C5);  // 007282C0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007282C5 add esp, 0x08
    Push(c, 0x81D0A0u);  // 007282C8 push 0x81D0A0
    c.ecx = c.esp + 0x18u;  // 007282CD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007282D6);  // 007282D1 call 0x0011EB50
    Push(c, c.ebx);  // 007282D6 push ebx
    Push(c, c.ebx);  // 007282D7 push ebx
    Push(c, c.ebx);  // 007282D8 push ebx
    c.edx = c.esp + 0x20u;  // 007282D9 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007282DD push 0xD786B4C
    Push(c, c.edx);  // 007282E2 push edx
    W32(c.esp + 0x34u, 0x3u);  // 007282E3 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x007282F1);  // 007282EB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007282F1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007282F4 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 007282F8 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 007282FA mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00728307);  // 00728302 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00728307 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 0072830E jz 0x00728315
        c.ecx = c.eax + 0x4u;  // 00728310 lea ecx, [eax+0x04]
        goto loc_00728317;  // 00728313 jmp 0x00728317
    }
    c.ecx = 0u;  // 00728315 xor ecx, ecx
loc_00728317:
    Push(c, c.ecx);  // 00728317 push ecx
    c.eax = c.esp;  // 00728318 mov eax, esp
    W32(c.eax, c.esi);  // 0072831A mov [eax], esi
    c.edx = R32(0x922E84u);  // 0072831C mov edx, [0x00922E84]
    W32(c.esp + 0x18u, c.esp);  // 00728322 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00728326 push ecx
    c.eax = c.esp;  // 00728327 mov eax, esp
    W32(c.eax, c.edx);  // 00728329 mov [eax], edx
    c.eax = R32(c.esp + 0x14u);  // 0072832B mov eax, [esp+0x14]
    c.edx = R32(0x921FDCu);  // 0072832F mov edx, [0x00921FDC]
    c.edx = R32(c.edx + 0xA78u);  // 00728335 mov edx, [edx+0xA78]
    W32(c.esp + 0x1Cu, c.esp);  // 0072833B mov [esp+0x1C], esp
    Push(c, c.eax);  // 0072833F push eax
    Push(c, c.ecx);  // 00728340 push ecx
    c.eax = c.esp;  // 00728341 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00728343 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00728347 push ecx
    W32(c.eax, c.edx);  // 00728348 mov [eax], edx
    c.ecx = R32(c.ecx);  // 0072834A mov ecx, [ecx]
    c.eax = c.esp;  // 0072834C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072834E mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00728352 mov [eax], ecx
    CallAt(c, 0x006F9720, 0x00728359);  // 00728354 call 0x006F9720
    c.eax = R32(0x921FDCu);  // 00728359 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0072835E add esp, 0x14
    if (c.eax != c.ebx) {  // 00728363 jz 0x0072836A
        c.eax = c.eax + 0x4u;  // 00728365 add eax, 0x04
        goto loc_0072836C;  // 00728368 jmp 0x0072836C
    }
    c.eax = 0u;  // 0072836A xor eax, eax
loc_0072836C:
    c.esi = R32(c.eax);  // 0072836C mov esi, [eax]
    Push(c, 0x14u);  // 0072836E push 0x14
    CallAt(c, R32(0x922928u), 0x00728376);  // 00728370 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00728376 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072837B jz 0x0072839B
        W32(c.eax, 0x8023C8u);  // 0072837D mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 00728383 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 0072838A mov [eax+0x08], esi
        c.edx = R32(0x922EBCu);  // 0072838D mov edx, [0x00922EBC]
        W32(c.eax + 0xCu, c.edx);  // 00728393 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00728396 mov byte ptr [eax+0x10], bl
        goto loc_0072839D;  // 00728399 jmp 0x0072839D
    }
    c.eax = 0u;  // 0072839B xor eax, eax
loc_0072839D:
    Push(c, c.ebx);  // 0072839D push ebx
    Push(c, c.eax);  // 0072839E push eax
    Push(c, c.esi);  // 0072839F push esi
    Push(c, c.ebx);  // 007283A0 push ebx
    Push(c, c.ebx);  // 007283A1 push ebx
    Push(c, c.ebx);  // 007283A2 push ebx
    CallAt(c, R32(0x92216Cu), 0x007283A9);  // 007283A3 call [0x0092216C]
    Push(c, 0x3F400000u);  // 007283A9 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x007283B3);  // 007283AE call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 007283B3 add esp, 0x18
    c.ecx = c.esp;  // 007283B6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007283B8 mov [esp+0x18], esp
    Push(c, 0x81D090u);  // 007283BC push 0x81D090
    CallAt(c, 0x0011EB50, 0x007283C6);  // 007283C1 call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007283CB);  // 007283C6 call 0x006D6580
    c.ecx = R32(0x921FFCu);  // 007283CB mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 007283D1 mov eax, esp
    W32(c.eax, c.ecx);  // 007283D3 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 007283D5 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 007283DB add edx, 0xA64
    W32(c.esp + 0x18u, c.esp);  // 007283E1 mov [esp+0x18], esp
    Push(c, c.edx);  // 007283E5 push edx
    CallAt(c, 0x006ECEF0, 0x007283EB);  // 007283E6 call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 007283EB mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA10u);  // 007283F0 mov ecx, [eax+0xA10]
    Push(c, c.ecx);  // 007283F6 push ecx
    CallAt(c, R32(0x9224A8u), 0x007283FD);  // 007283F7 call [0x009224A8]
    c.eax = R32(0x921FDCu);  // 007283FD mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 00728402 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00728407 jz 0x0072840E
        c.eax = c.eax + 0x4u;  // 00728409 add eax, 0x04
        goto loc_00728410;  // 0072840C jmp 0x00728410
    }
    c.eax = 0u;  // 0072840E xor eax, eax
loc_00728410:
    c.esi = R32(c.eax);  // 00728410 mov esi, [eax]
    Push(c, 0xCu);  // 00728412 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072841A);  // 00728414 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072841A add esp, 0x04
    if (c.eax != c.ebx) {  // 0072841F jz 0x00728433
        W32(c.eax, 0x7F5BA0u);  // 00728421 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x726FC0u);  // 00728427 mov dword ptr [eax+0x04], 0x726FC0
        W32(c.eax + 0x8u, c.esi);  // 0072842E mov [eax+0x08], esi
        goto loc_00728435;  // 00728431 jmp 0x00728435
    }
    c.eax = 0u;  // 00728433 xor eax, eax
loc_00728435:
    Push(c, c.ebx);  // 00728435 push ebx
    Push(c, c.eax);  // 00728436 push eax
    Push(c, c.esi);  // 00728437 push esi
    Push(c, c.ebx);  // 00728438 push ebx
    Push(c, c.ebx);  // 00728439 push ebx
    Push(c, c.ebx);  // 0072843A push ebx
    CallAt(c, R32(0x92216Cu), 0x00728441);  // 0072843B call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 00728441 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00728445 add esp, 0x18
    c.esi = Pop(c);  // 00728448 pop esi
    W32(c.fs_base, c.ecx);  // 00728449 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00728450 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00728451 add esp, 0x1C
    return Ret(c);  // 00728454 ret
}

// BroLvl_mons1_FindZones_ScrIface_Alloc_targetname (00729510): calls BroLvl_mons1_FindZones, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "event9_transition_chain0"), the script interface's GScr_SetGoalNode, BroLvl_mons1_AliveSetGoalEntityLoop, the script interface's GScr_GetNode ("targetname", "event9_transition_gateKickNode"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E09L01_SMI_GreatMoreH"), Scr_WaitTill, the script interface's GScr_GetEntArray ("mill_gate_left"), the script interface's GScr_GetEntArray ("mill_gate_right"), BroLvl_mons1_KickOpenFence, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L27_HAW_ComeOnWere"), BroLvl_mons1_SetGoalNodeByTargetname ("event9_transitionchain1"), the script interface's GScr_GetEntArray ("event9_transitionchain2"), Scr_WaitTill, the script interface's GScr_SaveCheckpoint ("chk_pilot"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the bytes +0x34, +0x10 of an object it holds (the level object for a notify); threads of BroLvl_mons1_DelaneySpot, BroLvl_mons1_Event9PiperCubCrash; in an SEH frame, its script strings released
void BroLvl_mons1_FindZones_ScrIface_Alloc_targetname(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00729510 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00729516 push 0xFFFFFFFF
    Push(c, 0x3642E1u);  // 00729518 push 0x3642E1
    Push(c, c.eax);  // 0072951D push eax
    W32(c.fs_base, c.esp);  // 0072951E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00729525 sub esp, 0x10
    Push(c, c.ebp);  // 00729528 push ebp
    Push(c, c.esi);  // 00729529 push esi
    Push(c, c.edi);  // 0072952A push edi
    CallAt(c, 0x006D72A0, 0x00729530);  // 0072952B call 0x006D72A0
    c.eax = R32(0x921FDCu);  // 00729530 mov eax, [0x00921FDC]
    c.ebp = 0u;  // 00729535 xor ebp, ebp
    if (c.eax != c.ebp) {  // 00729539 jz 0x00729540
        c.eax = c.eax + 0x4u;  // 0072953B add eax, 0x04
        goto loc_00729542;  // 0072953E jmp 0x00729542
    }
    c.eax = 0u;  // 00729540 xor eax, eax
loc_00729542:
    c.esi = R32(c.eax);  // 00729542 mov esi, [eax]
    Push(c, 0xCu);  // 00729544 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072954C);  // 00729546 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072954C add esp, 0x04
    if (c.eax != c.ebp) {  // 00729551 jz 0x00729565
        W32(c.eax, 0x7F5BA0u);  // 00729553 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FA900u);  // 00729559 mov dword ptr [eax+0x04], 0x6FA900
        W32(c.eax + 0x8u, c.esi);  // 00729560 mov [eax+0x08], esi
        goto loc_00729567;  // 00729563 jmp 0x00729567
    }
    c.eax = 0u;  // 00729565 xor eax, eax
loc_00729567:
    Push(c, c.ebp);  // 00729567 push ebp
    Push(c, c.eax);  // 00729568 push eax
    Push(c, c.esi);  // 00729569 push esi
    Push(c, c.ebp);  // 0072956A push ebp
    Push(c, c.ebp);  // 0072956B push ebp
    Push(c, c.ebp);  // 0072956C push ebp
    CallAt(c, R32(0x92216Cu), 0x00729573);  // 0072956D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00729573 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00729576 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0072957B lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.ebp);  // 0072957F mov [esp+0x1C], ebp
    CallAt(c, 0x0011EB50, 0x00729588);  // 00729583 call 0x0011EB50
    Push(c, 0x81D224u);  // 00729588 push 0x81D224
    c.ecx = c.esp + 0x14u;  // 0072958D lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 00729591 mov [esp+0x28], ebp
    CallAt(c, 0x0011EB50, 0x0072959A);  // 00729595 call 0x0011EB50
    Push(c, c.ebp);  // 0072959A push ebp
    Push(c, c.ebp);  // 0072959B push ebp
    c.eax = c.esp + 0x1Cu;  // 0072959C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007295A0 push eax
    c.ecx = c.esp + 0x1Cu;  // 007295A1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007295A5 push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 007295A6 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x007295B1);  // 007295AB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007295B1 add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 007295B4 or esi, 0xFFFFFFFF
    zf = c.eax == c.esi;  // 007295B7 cmp eax, esi
    if (zf) c.eax = c.ebp;  // 007295B9 cmovz eax, ebp
    c.ecx = c.esp + 0x10u;  // 007295BC lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 007295C0 mov [esp+0x18], eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 007295C4 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x007295CE);  // 007295C9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007295CE lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 007295D2 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x007295DB);  // 007295D6 call 0x0011D640
    c.eax = R32(0x921FFCu);  // 007295DB mov eax, [0x00921FFC]
    c.edx = c.esp + 0x18u;  // 007295E0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007295E4 push edx
    Push(c, c.eax);  // 007295E5 push eax
    CallAt(c, R32(0x922618u), 0x007295EC);  // 007295E6 call [0x00922618]
    c.ecx = R32(0x921FFCu);  // 007295EC mov ecx, [0x00921FFC]
    c.esp = c.esp + 0x4u;  // 007295F2 add esp, 0x04
    c.eax = c.esp;  // 007295F5 mov eax, esp
    W32(c.eax, c.ecx);  // 007295F7 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 007295F9 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 007295FF add edx, 0xA64
    W32(c.esp + 0x18u, c.esp);  // 00729605 mov [esp+0x18], esp
    Push(c, c.edx);  // 00729609 push edx
    CallAt(c, 0x006ECEF0, 0x0072960F);  // 0072960A call 0x006ECEF0
    c.esp = c.esp + 0x8u;  // 0072960F add esp, 0x08
    Push(c, 0x82DDA8u);  // 00729612 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00729617 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00729620);  // 0072961B call 0x0011EB50
    Push(c, 0x81D204u);  // 00729620 push 0x81D204
    c.ecx = c.esp + 0x18u;  // 00729625 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x2u);  // 00729629 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x00729636);  // 00729631 call 0x0011EB50
    Push(c, c.ebp);  // 00729636 push ebp
    Push(c, c.ebp);  // 00729637 push ebp
    c.eax = c.esp + 0x18u;  // 00729638 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0072963C push eax
    c.ecx = c.esp + 0x20u;  // 0072963D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00729641 push ecx
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 00729642 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221CCu), 0x0072964D);  // 00729647 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072964D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 00729652 mov [esp+0x0C], eax
    if (ua == ub) {  // 00729656 jnz 0x0072965C
        W32(c.esp + 0xCu, c.ebp);  // 00729658 mov [esp+0x0C], ebp
    }
    c.ecx = c.esp + 0x14u;  // 0072965C lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00729660 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x0072966A);  // 00729665 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0072966A lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0072966E mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00729677);  // 00729672 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00729677 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0072967D mov eax, [edx+0xA78]
    c.ecx = c.esp + 0xCu;  // 00729683 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00729687 push ecx
    Push(c, c.eax);  // 00729688 push eax
    CallAt(c, R32(0x922688u), 0x0072968F);  // 00729689 call [0x00922688]
    c.edx = R32(0x921FDCu);  // 0072968F mov edx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00729695 add esp, 0x08
    c.eax = 0x32304Cu;  // 00729698 mov eax, 0x32304C
    Push(c, c.eax);  // 0072969D push eax
    Push(c, c.ecx);  // 0072969E push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 0072969F mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 007296A5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007296A7 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007296AB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007296B2);  // 007296AD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007296B2 add esp, 0x08
    Push(c, 0x81D1E8u);  // 007296B5 push 0x81D1E8
    c.ecx = c.esp + 0x18u;  // 007296BA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007296C3);  // 007296BE call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 007296C3 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x938u);  // 007296C9 mov eax, [edx+0x938]
    Push(c, c.ebp);  // 007296CF push ebp
    Push(c, 0xCBB3B1A5u);  // 007296D0 push 0xCBB3B1A5
    c.ecx = c.esp + 0x1Cu;  // 007296D5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007296D9 push ecx
    Push(c, c.eax);  // 007296DA push eax
    W32(c.esp + 0x34u, 0x4u);  // 007296DB mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x92220Cu), 0x007296E9);  // 007296E3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 007296E9 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 007296EC lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 007296F0 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x007296F9);  // 007296F4 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 007296F9 mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 007296FF mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 00729704 push eax
    Push(c, c.ecx);  // 00729705 push ecx
    c.ecx = R32(c.edx + 0x938u);  // 00729706 mov ecx, [edx+0x938]
    c.eax = c.esp;  // 0072970C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072970E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00729712 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00729719);  // 00729714 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00729719 add esp, 0x08
    Push(c, 0x81D1D8u);  // 0072971C push 0x81D1D8
    c.ecx = c.esp + 0x18u;  // 00729721 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072972A);  // 00729725 call 0x0011EB50
    Push(c, c.ebp);  // 0072972A push ebp
    Push(c, c.ebp);  // 0072972B push ebp
    Push(c, c.ebp);  // 0072972C push ebp
    c.edx = c.esp + 0x20u;  // 0072972D lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00729731 push 0xD786B4C
    Push(c, c.edx);  // 00729736 push edx
    W32(c.esp + 0x38u, 0x5u);  // 00729737 mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221C4u), 0x00729745);  // 0072973F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00729745 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00729748 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0072974C mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 0072974E mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00729757);  // 00729752 call 0x0011D640
    Push(c, 0x81D1C8u);  // 00729757 push 0x81D1C8
    c.ecx = c.esp + 0x18u;  // 0072975C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00729765);  // 00729760 call 0x0011EB50
    Push(c, c.ebp);  // 00729765 push ebp
    Push(c, c.ebp);  // 00729766 push ebp
    Push(c, c.ebp);  // 00729767 push ebp
    c.eax = c.esp + 0x20u;  // 00729768 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0072976C push 0xD786B4C
    Push(c, c.eax);  // 00729771 push eax
    W32(c.esp + 0x38u, 0x6u);  // 00729772 mov dword ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221C4u), 0x00729780);  // 0072977A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00729780 add esp, 0x14
    c.ebp = c.eax;  // 00729783 mov ebp, eax
    c.ecx = c.esp + 0x14u;  // 00729785 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 00729789 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00729792);  // 0072978D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00729792 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00729799 jz 0x007297A0
        c.ecx = c.eax + 0x4u;  // 0072979B lea ecx, [eax+0x04]
        goto loc_007297A2;  // 0072979E jmp 0x007297A2
    }
    c.ecx = 0u;  // 007297A0 xor ecx, ecx
loc_007297A2:
    Push(c, c.ecx);  // 007297A2 push ecx
    c.eax = c.esp;  // 007297A3 mov eax, esp
    W32(c.eax, c.ebp);  // 007297A5 mov [eax], ebp
    W32(c.esp + 0x18u, c.esp);  // 007297A7 mov [esp+0x18], esp
    Push(c, c.ecx);  // 007297AB push ecx
    c.eax = c.esp;  // 007297AC mov eax, esp
    W32(c.eax, c.edi);  // 007297AE mov [eax], edi
    c.edx = R32(c.esp + 0x14u);  // 007297B0 mov edx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.esp);  // 007297B4 mov [esp+0x1C], esp
    Push(c, c.edx);  // 007297B8 push edx
    c.edx = R32(0x921FDCu);  // 007297B9 mov edx, [0x00921FDC]
    c.edx = R32(c.edx + 0xA78u);  // 007297BF mov edx, [edx+0xA78]
    Push(c, c.ecx);  // 007297C5 push ecx
    c.eax = c.esp;  // 007297C6 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007297C8 mov [esp+0x24], esp
    Push(c, c.ecx);  // 007297CC push ecx
    W32(c.eax, c.edx);  // 007297CD mov [eax], edx
    c.ecx = R32(c.ecx);  // 007297CF mov ecx, [ecx]
    c.eax = c.esp;  // 007297D1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007297D3 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 007297D7 mov [eax], ecx
    CallAt(c, 0x006F9720, 0x007297DE);  // 007297D9 call 0x006F9720
    c.eax = R32(0x921FDCu);  // 007297DE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 007297E3 add esp, 0x14
    if (c.eax != 0) {  // 007297E8 jz 0x007297EF
        c.eax = c.eax + 0x4u;  // 007297EA add eax, 0x04
        goto loc_007297F1;  // 007297ED jmp 0x007297F1
    }
    c.eax = 0u;  // 007297EF xor eax, eax
loc_007297F1:
    c.edi = R32(c.eax);  // 007297F1 mov edi, [eax]
    Push(c, 0x14u);  // 007297F3 push 0x14
    CallAt(c, R32(0x922928u), 0x007297FB);  // 007297F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007297FB add esp, 0x04
    if (c.eax != 0) {  // 00729800 jz 0x0072981F
        W32(c.eax, 0x8023C8u);  // 00729802 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 00729808 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.edi);  // 0072980F mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x5Au);  // 00729812 mov dword ptr [eax+0x0C], 0x5A
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00729819 mov byte ptr [eax+0x10], 0x01
        goto loc_00729821;  // 0072981D jmp 0x00729821
    }
    c.eax = 0u;  // 0072981F xor eax, eax
loc_00729821:
    Push(c, 0x0u);  // 00729821 push 0x00
    Push(c, c.eax);  // 00729823 push eax
    Push(c, c.edi);  // 00729824 push edi
    Push(c, 0x0u);  // 00729825 push 0x00
    Push(c, 0x0u);  // 00729827 push 0x00
    Push(c, 0x0u);  // 00729829 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729831);  // 0072982B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00729831 add esp, 0x18
    Push(c, 0x81D1ACu);  // 00729834 push 0x81D1AC
    c.ecx = c.esp + 0x18u;  // 00729839 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00729842);  // 0072983D call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00729842 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00729848 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 0072984E push 0x00
    Push(c, 0xCBB3B1A5u);  // 00729850 push 0xCBB3B1A5
    c.ecx = c.esp + 0x1Cu;  // 00729855 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00729859 push ecx
    Push(c, c.eax);  // 0072985A push eax
    W32(c.esp + 0x34u, 0x7u);  // 0072985B mov dword ptr [esp+0x34], 0x07
    CallAt(c, R32(0x92220Cu), 0x00729869);  // 00729863 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00729869 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072986C lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 00729870 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00729879);  // 00729874 call 0x0011D640
    Push(c, c.ecx);  // 00729879 push ecx
    c.ecx = c.esp;  // 0072987A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0072987C mov [esp+0x18], esp
    Push(c, 0x81D194u);  // 00729880 push 0x81D194
    CallAt(c, 0x0011EB50, 0x0072988A);  // 00729885 call 0x0011EB50
    CallAt(c, 0x006D6580, 0x0072988F);  // 0072988A call 0x006D6580
    c.esp = c.esp + 0x4u;  // 0072988F add esp, 0x04
    Push(c, 0x81D17Cu);  // 00729892 push 0x81D17C
    c.ecx = c.esp + 0x18u;  // 00729897 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007298A0);  // 0072989B call 0x0011EB50
    Push(c, 0x0u);  // 007298A0 push 0x00
    Push(c, 0x0u);  // 007298A2 push 0x00
    Push(c, 0x0u);  // 007298A4 push 0x00
    c.edx = c.esp + 0x20u;  // 007298A6 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007298AA push 0xD786B4C
    Push(c, c.edx);  // 007298AF push edx
    W32(c.esp + 0x38u, 0x8u);  // 007298B0 mov dword ptr [esp+0x38], 0x08
    CallAt(c, R32(0x9221C4u), 0x007298BE);  // 007298B8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007298BE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007298C1 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 007298C5 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 007298C7 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x007298D0);  // 007298CB call 0x0011D640
    c.eax = 0xE2A210CFu;  // 007298D0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007298D5 push eax
    Push(c, c.ecx);  // 007298D6 push ecx
    c.eax = c.esp;  // 007298D7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007298D9 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 007298DD mov [eax], edi
    CallAt(c, 0x0011E570, 0x007298E4);  // 007298DF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007298E4 add esp, 0x08
    Push(c, 0x81D170u);  // 007298E7 push 0x81D170
    c.ecx = c.esp + 0x18u;  // 007298EC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007298F5);  // 007298F0 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 007298F5 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x9u);  // 007298FB mov dword ptr [esp+0x24], 0x09
    if (ua != 0) {  // 00729903 jz 0x0072990A
        c.eax = c.eax + 0x6u;  // 00729905 add eax, 0x06
        goto loc_0072990C;  // 00729908 jmp 0x0072990C
    }
    c.eax = 0u;  // 0072990A xor eax, eax
loc_0072990C:
    Push(c, c.eax);  // 0072990C push eax
    CallAt(c, R32(0x922320u), 0x00729913);  // 0072990D call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00729913 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00729916 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 0072991A mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00729923);  // 0072991E call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00729923 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072992A jz 0x00729931
        c.eax = c.eax + 0x4u;  // 0072992C add eax, 0x04
        goto loc_00729933;  // 0072992F jmp 0x00729933
    }
    c.eax = 0u;  // 00729931 xor eax, eax
loc_00729933:
    c.esi = R32(c.eax);  // 00729933 mov esi, [eax]
    Push(c, 0xCu);  // 00729935 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072993D);  // 00729937 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072993D add esp, 0x04
    if (c.eax != 0) {  // 00729942 jz 0x00729956
        W32(c.eax, 0x7F5BA0u);  // 00729944 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71ABC0u);  // 0072994A mov dword ptr [eax+0x04], 0x71ABC0
        W32(c.eax + 0x8u, c.esi);  // 00729951 mov [eax+0x08], esi
        goto loc_00729958;  // 00729954 jmp 0x00729958
    }
    c.eax = 0u;  // 00729956 xor eax, eax
loc_00729958:
    Push(c, 0x0u);  // 00729958 push 0x00
    Push(c, c.eax);  // 0072995A push eax
    Push(c, c.esi);  // 0072995B push esi
    Push(c, 0x0u);  // 0072995C push 0x00
    Push(c, 0x0u);  // 0072995E push 0x00
    Push(c, 0x0u);  // 00729960 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729968);  // 00729962 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00729968 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072996D add esp, 0x18
    if (c.eax != 0) {  // 00729972 jz 0x00729979
        c.eax = c.eax + 0x4u;  // 00729974 add eax, 0x04
        goto loc_0072997B;  // 00729977 jmp 0x0072997B
    }
    c.eax = 0u;  // 00729979 xor eax, eax
loc_0072997B:
    c.esi = R32(c.eax);  // 0072997B mov esi, [eax]
    Push(c, 0x14u);  // 0072997D push 0x14
    CallAt(c, R32(0x922928u), 0x00729985);  // 0072997F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729985 add esp, 0x04
    if (c.eax != 0) {  // 0072998A jz 0x007299AB
        W32(c.eax, 0x8023C8u);  // 0072998C mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 00729992 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 00729999 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0072999C mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 007299A2 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 007299A5 mov byte ptr [eax+0x10], 0x00
        goto loc_007299AD;  // 007299A9 jmp 0x007299AD
    }
    c.eax = 0u;  // 007299AB xor eax, eax
loc_007299AD:
    Push(c, 0x0u);  // 007299AD push 0x00
    Push(c, c.eax);  // 007299AF push eax
    Push(c, c.esi);  // 007299B0 push esi
    Push(c, 0x0u);  // 007299B1 push 0x00
    Push(c, 0x0u);  // 007299B3 push 0x00
    Push(c, 0x0u);  // 007299B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007299BD);  // 007299B7 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007299BD mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007299C2 add esp, 0x18
    if (c.eax != 0) {  // 007299C7 jz 0x007299CE
        c.eax = c.eax + 0x4u;  // 007299C9 add eax, 0x04
        goto loc_007299D0;  // 007299CC jmp 0x007299D0
    }
    c.eax = 0u;  // 007299CE xor eax, eax
loc_007299D0:
    c.esi = R32(c.eax);  // 007299D0 mov esi, [eax]
    Push(c, 0xCu);  // 007299D2 push 0x0C
    CallAt(c, R32(0x922928u), 0x007299DA);  // 007299D4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007299DA add esp, 0x04
    if (c.eax != 0) {  // 007299DF jz 0x007299F3
        W32(c.eax, 0x7F5BA0u);  // 007299E1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x729200u);  // 007299E7 mov dword ptr [eax+0x04], 0x729200
        W32(c.eax + 0x8u, c.esi);  // 007299EE mov [eax+0x08], esi
        goto loc_007299F5;  // 007299F1 jmp 0x007299F5
    }
    c.eax = 0u;  // 007299F3 xor eax, eax
loc_007299F5:
    Push(c, 0x0u);  // 007299F5 push 0x00
    Push(c, c.eax);  // 007299F7 push eax
    Push(c, c.esi);  // 007299F8 push esi
    Push(c, 0x0u);  // 007299F9 push 0x00
    Push(c, 0x0u);  // 007299FB push 0x00
    Push(c, 0x0u);  // 007299FD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729A05);  // 007299FF call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00729A05 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00729A09 add esp, 0x18
    c.edi = Pop(c);  // 00729A0C pop edi
    c.esi = Pop(c);  // 00729A0D pop esi
    W32(c.fs_base, c.ecx);  // 00729A0E mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00729A15 pop ebp
    c.esp = c.esp + 0x1Cu;  // 00729A16 add esp, 0x1C
    return Ret(c);  // 00729A19 ret
}

// BroLvl_mons1_Event9WarpToNode (00729B90): calls the script interface's GScr_GetEntArray ("event9_warpToNode"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, PtrArray_RemoveValue, the script interface's GScr_Delete, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's Player_Call24EBF0, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject (3 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_mons1_Event5MillAssaultSetup, BroLvl_mons1_GetMillDoors, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons, the script interface's GScr_GetEntArray ("event11_obj01"), Scr_StartThread_ent_str_str_u_u_MONS1 ("88_fire"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_Event6MillHoles; in an SEH frame, its script strings released
void BroLvl_mons1_Event9WarpToNode(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00729B90 push 0xFFFFFFFF
    Push(c, 0x364303u);  // 00729B92 push 0x364303
    c.eax = R32(c.fs_base);  // 00729B97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00729B9D push eax
    W32(c.fs_base, c.esp);  // 00729B9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00729BA5 sub esp, 0x2C
    Push(c, c.ebx);  // 00729BA8 push ebx
    Push(c, c.ebp);  // 00729BA9 push ebp
    Push(c, c.esi);  // 00729BAA push esi
    Push(c, c.edi);  // 00729BAB push edi
    Push(c, 0x81D248u);  // 00729BAC push 0x81D248
    c.ecx = c.esp + 0x14u;  // 00729BB1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00729BBA);  // 00729BB5 call 0x0011EB50
    Push(c, 0x0u);  // 00729BBA push 0x00
    Push(c, 0x0u);  // 00729BBC push 0x00
    Push(c, 0x0u);  // 00729BBE push 0x00
    c.eax = c.esp + 0x1Cu;  // 00729BC0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00729BC4 push 0xD786B4C
    Push(c, c.eax);  // 00729BC9 push eax
    W32(c.esp + 0x58u, 0x0u);  // 00729BCA mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x00729BD8);  // 00729BD2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00729BD8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00729BDB lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00729BDF mov edi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00729BE1 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00729BEE);  // 00729BE9 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00729BEE lea ecx, [esp+0x30]
    Push(c, c.edi);  // 00729BF2 push edi
    Push(c, c.ecx);  // 00729BF3 push ecx
    CallAt(c, R32(0x922B20u), 0x00729BFA);  // 00729BF4 call [0x00922B20]
    c.ebp = R32(c.eax);  // 00729BFA mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00729BFC mov ebx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 00729BFF mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 00729C02 mov eax, [0x00921FDC]
    c.xmm[0] = X86Xmm{};  // 00729C07 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F1F4u));  // 00729C0A movss xmm1, dword ptr [0x0083F1F4]
    c.esp = c.esp + 0x8u;  // 00729C12 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x38u, c.edx);  // 00729C17 mov [esp+0x38], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00729C1B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00729C21 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00729C27 movss [esp+0x2C], xmm0
    if (ua != 0) {  // 00729C2D jz 0x00729C34
        c.eax = c.eax + 0x4u;  // 00729C2F add eax, 0x04
        goto loc_00729C36;  // 00729C32 jmp 0x00729C36
    }
    c.eax = 0u;  // 00729C34 xor eax, eax
loc_00729C36:
    c.esi = R32(c.eax);  // 00729C36 mov esi, [eax]
    Push(c, 0x10u);  // 00729C38 push 0x10
    CallAt(c, R32(0x922928u), 0x00729C40);  // 00729C3A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729C40 add esp, 0x04
    if (c.eax != 0) {  // 00729C45 jz 0x00729C60
        W32(c.eax, 0x7F4A1Cu);  // 00729C47 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6FA2B0u);  // 00729C4D mov dword ptr [eax+0x04], 0x6FA2B0
        W32(c.eax + 0x8u, c.esi);  // 00729C54 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 00729C57 mov dword ptr [eax+0x0C], 0x02
        goto loc_00729C62;  // 00729C5E jmp 0x00729C62
    }
    c.eax = 0u;  // 00729C60 xor eax, eax
loc_00729C62:
    Push(c, 0x0u);  // 00729C62 push 0x00
    Push(c, c.eax);  // 00729C64 push eax
    Push(c, c.esi);  // 00729C65 push esi
    Push(c, 0x0u);  // 00729C66 push 0x00
    Push(c, 0x0u);  // 00729C68 push 0x00
    Push(c, 0x0u);  // 00729C6A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729C72);  // 00729C6C call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00729C72 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00729C77 add esp, 0x18
    if (c.eax != 0) {  // 00729C7C jz 0x00729C83
        c.eax = c.eax + 0x4u;  // 00729C7E add eax, 0x04
        goto loc_00729C85;  // 00729C81 jmp 0x00729C85
    }
    c.eax = 0u;  // 00729C83 xor eax, eax
loc_00729C85:
    c.esi = R32(c.eax);  // 00729C85 mov esi, [eax]
    Push(c, 0xCu);  // 00729C87 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729C8F);  // 00729C89 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729C8F add esp, 0x04
    if (c.eax != 0) {  // 00729C94 jz 0x00729CA8
        W32(c.eax, 0x7F5BA0u);  // 00729C96 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E1790u);  // 00729C9C mov dword ptr [eax+0x04], 0x6E1790
        W32(c.eax + 0x8u, c.esi);  // 00729CA3 mov [eax+0x08], esi
        goto loc_00729CAA;  // 00729CA6 jmp 0x00729CAA
    }
    c.eax = 0u;  // 00729CA8 xor eax, eax
loc_00729CAA:
    Push(c, 0x0u);  // 00729CAA push 0x00
    Push(c, c.eax);  // 00729CAC push eax
    Push(c, c.esi);  // 00729CAD push esi
    Push(c, 0x0u);  // 00729CAE push 0x00
    Push(c, 0x0u);  // 00729CB0 push 0x00
    Push(c, 0x0u);  // 00729CB2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729CBA);  // 00729CB4 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00729CBA mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA60u);  // 00729CBF mov ecx, [eax+0xA60]
    Push(c, c.ecx);  // 00729CC5 push ecx
    CallAt(c, R32(0x922214u), 0x00729CCC);  // 00729CC6 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 00729CCC add esp, 0x1C
    if (c.eax != 0) {  // 00729CD1 jz 0x00729D0F
        c.edx = R32(0x921FDCu);  // 00729CD3 mov edx, [0x00921FDC]
        Push(c, c.ecx);  // 00729CD9 push ecx
        c.ecx = R32(c.edx + 0xA60u);  // 00729CDA mov ecx, [edx+0xA60]
        c.eax = c.esp;  // 00729CE0 mov eax, esp
        W32(c.eax, c.ecx);  // 00729CE2 mov [eax], ecx
        c.edx = R32(0x921FDCu);  // 00729CE4 mov edx, [0x00921FDC]
        c.edx = c.edx + 0xA64u;  // 00729CEA add edx, 0xA64
        W32(c.esp + 0x20u, c.esp);  // 00729CF0 mov [esp+0x20], esp
        Push(c, c.edx);  // 00729CF4 push edx
        CallAt(c, 0x0019BA60, 0x00729CFA);  // 00729CF5 call 0x0019BA60
        c.eax = R32(0x921FDCu);  // 00729CFA mov eax, [0x00921FDC]
        c.eax = R32(c.eax + 0xA60u);  // 00729CFF mov eax, [eax+0xA60]
        Push(c, c.eax);  // 00729D05 push eax
        CallAt(c, R32(0x922540u), 0x00729D0C);  // 00729D06 call [0x00922540]
        c.esp = c.esp + 0xCu;  // 00729D0C add esp, 0x0C
    }
    c.edx = R32(c.esp + 0x24u);  // 00729D0F mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00729D13 push ecx
    c.eax = c.esp;  // 00729D14 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00729D16 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 00729D1A mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2Cu);  // 00729D1D mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 00729D21 sub esp, 0x0C
    c.ecx = c.esp;  // 00729D24 mov ecx, esp
    W32(c.ecx, c.edx);  // 00729D26 mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00729D28 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 00729D2C mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00729D2F mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x48u);  // 00729D32 mov ecx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 00729D36 sub esp, 0x0C
    c.eax = c.esp;  // 00729D39 mov eax, esp
    W32(c.eax, c.ebp);  // 00729D3B mov [eax], ebp
    W32(c.eax + 0x4u, c.ebx);  // 00729D3D mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ecx);  // 00729D40 mov [eax+0x08], ecx
    CallAt(c, 0x006EF020, 0x00729D48);  // 00729D43 call 0x006EF020
    c.edx = c.esp + 0x4Cu;  // 00729D48 lea edx, [esp+0x4C]
    Push(c, c.edi);  // 00729D4C push edi
    Push(c, c.edx);  // 00729D4D push edx
    CallAt(c, R32(0x922BA0u), 0x00729D54);  // 00729D4E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00729D54 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00729D56 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00729D5A mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00729D5D mov [esp+0x4C], edx
    c.edx = R32(0x921FFCu);  // 00729D61 mov edx, [0x00921FFC]
    c.eax = R32(c.eax + 0x8u);  // 00729D67 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 00729D6A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00729D6E push ecx
    Push(c, c.edx);  // 00729D6F push edx
    W32(c.esp + 0x58u, c.eax);  // 00729D70 mov [esp+0x58], eax
    CallAt(c, R32(0x9227FCu), 0x00729D7A);  // 00729D74 call [0x009227FC]
    c.eax = R32(0x921FDCu);  // 00729D7A mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA10u);  // 00729D7F mov esi, [eax+0xA10]
    Push(c, 0x0u);  // 00729D85 push 0x00
    Push(c, c.esi);  // 00729D87 push esi
    CallAt(c, R32(0x9224A4u), 0x00729D8E);  // 00729D88 call [0x009224A4]
    Push(c, c.esi);  // 00729D8E push esi
    CallAt(c, 0x0011E780, 0x00729D94);  // 00729D8F call 0x0011E780
    c.ecx = R32(0x921FDCu);  // 00729D94 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x910u);  // 00729D9A mov edx, [ecx+0x910]
    Push(c, c.edx);  // 00729DA0 push edx
    CallAt(c, 0x0011E780, 0x00729DA6);  // 00729DA1 call 0x0011E780
    c.eax = R32(0x921FDCu);  // 00729DA6 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x984u);  // 00729DAB mov ecx, [eax+0x984]
    Push(c, c.ecx);  // 00729DB1 push ecx
    CallAt(c, 0x0011E780, 0x00729DB7);  // 00729DB2 call 0x0011E780
    c.eax = R32(0x921FDCu);  // 00729DB7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x40u;  // 00729DBC add esp, 0x40
    if (c.eax != 0) {  // 00729DC1 jz 0x00729DC8
        c.eax = c.eax + 0x4u;  // 00729DC3 add eax, 0x04
        goto loc_00729DCA;  // 00729DC6 jmp 0x00729DCA
    }
    c.eax = 0u;  // 00729DC8 xor eax, eax
loc_00729DCA:
    c.esi = R32(c.eax);  // 00729DCA mov esi, [eax]
    Push(c, 0xCu);  // 00729DCC push 0x0C
    CallAt(c, R32(0x922928u), 0x00729DD4);  // 00729DCE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729DD4 add esp, 0x04
    if (c.eax != 0) {  // 00729DD9 jz 0x00729DED
        W32(c.eax, 0x7F5BA0u);  // 00729DDB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F4370u);  // 00729DE1 mov dword ptr [eax+0x04], 0x6F4370
        W32(c.eax + 0x8u, c.esi);  // 00729DE8 mov [eax+0x08], esi
        goto loc_00729DEF;  // 00729DEB jmp 0x00729DEF
    }
    c.eax = 0u;  // 00729DED xor eax, eax
loc_00729DEF:
    Push(c, 0x0u);  // 00729DEF push 0x00
    Push(c, c.eax);  // 00729DF1 push eax
    Push(c, c.esi);  // 00729DF2 push esi
    Push(c, 0x0u);  // 00729DF3 push 0x00
    Push(c, 0x0u);  // 00729DF5 push 0x00
    Push(c, 0x0u);  // 00729DF7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729DFF);  // 00729DF9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00729DFF add esp, 0x18
    CallAt(c, 0x006E8AA0, 0x00729E07);  // 00729E02 call 0x006E8AA0
    CallAt(c, 0x006DD740, 0x00729E0C);  // 00729E07 call 0x006DD740
    c.eax = R32(0x921FDCu);  // 00729E0C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00729E13 jz 0x00729E1A
        c.eax = c.eax + 0x4u;  // 00729E15 add eax, 0x04
        goto loc_00729E1C;  // 00729E18 jmp 0x00729E1C
    }
    c.eax = 0u;  // 00729E1A xor eax, eax
loc_00729E1C:
    c.esi = R32(c.eax);  // 00729E1C mov esi, [eax]
    Push(c, 0xCu);  // 00729E1E push 0x0C
    CallAt(c, R32(0x922928u), 0x00729E26);  // 00729E20 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729E26 add esp, 0x04
    if (c.eax != 0) {  // 00729E2B jz 0x00729E3F
        W32(c.eax, 0x7F5BA0u);  // 00729E2D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E8EA0u);  // 00729E33 mov dword ptr [eax+0x04], 0x6E8EA0
        W32(c.eax + 0x8u, c.esi);  // 00729E3A mov [eax+0x08], esi
        goto loc_00729E41;  // 00729E3D jmp 0x00729E41
    }
    c.eax = 0u;  // 00729E3F xor eax, eax
loc_00729E41:
    Push(c, 0x0u);  // 00729E41 push 0x00
    Push(c, c.eax);  // 00729E43 push eax
    Push(c, c.esi);  // 00729E44 push esi
    Push(c, 0x0u);  // 00729E45 push 0x00
    Push(c, 0x0u);  // 00729E47 push 0x00
    Push(c, 0x0u);  // 00729E49 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729E51);  // 00729E4B call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00729E51 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00729E56 add esp, 0x18
    if (c.eax != 0) {  // 00729E5B jz 0x00729E62
        c.eax = c.eax + 0x4u;  // 00729E5D add eax, 0x04
        goto loc_00729E64;  // 00729E60 jmp 0x00729E64
    }
    c.eax = 0u;  // 00729E62 xor eax, eax
loc_00729E64:
    c.esi = R32(c.eax);  // 00729E64 mov esi, [eax]
    Push(c, 0xCu);  // 00729E66 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729E6E);  // 00729E68 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729E6E add esp, 0x04
    if (c.eax != 0) {  // 00729E73 jz 0x00729E87
        W32(c.eax, 0x7F5BA0u);  // 00729E75 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEE10u);  // 00729E7B mov dword ptr [eax+0x04], 0x6EEE10
        W32(c.eax + 0x8u, c.esi);  // 00729E82 mov [eax+0x08], esi
        goto loc_00729E89;  // 00729E85 jmp 0x00729E89
    }
    c.eax = 0u;  // 00729E87 xor eax, eax
loc_00729E89:
    Push(c, 0x0u);  // 00729E89 push 0x00
    Push(c, c.eax);  // 00729E8B push eax
    Push(c, c.esi);  // 00729E8C push esi
    Push(c, 0x0u);  // 00729E8D push 0x00
    Push(c, 0x0u);  // 00729E8F push 0x00
    Push(c, 0x0u);  // 00729E91 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729E99);  // 00729E93 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00729E99 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00729E9E add esp, 0x18
    if (c.eax != 0) {  // 00729EA3 jz 0x00729EAA
        c.eax = c.eax + 0x4u;  // 00729EA5 add eax, 0x04
        goto loc_00729EAC;  // 00729EA8 jmp 0x00729EAC
    }
    c.eax = 0u;  // 00729EAA xor eax, eax
loc_00729EAC:
    c.esi = R32(c.eax);  // 00729EAC mov esi, [eax]
    Push(c, 0xCu);  // 00729EAE push 0x0C
    CallAt(c, R32(0x922928u), 0x00729EB6);  // 00729EB0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729EB6 add esp, 0x04
    if (c.eax != 0) {  // 00729EBB jz 0x00729ECF
        W32(c.eax, 0x7F5BA0u);  // 00729EBD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEF00u);  // 00729EC3 mov dword ptr [eax+0x04], 0x6EEF00
        W32(c.eax + 0x8u, c.esi);  // 00729ECA mov [eax+0x08], esi
        goto loc_00729ED1;  // 00729ECD jmp 0x00729ED1
    }
    c.eax = 0u;  // 00729ECF xor eax, eax
loc_00729ED1:
    Push(c, 0x0u);  // 00729ED1 push 0x00
    Push(c, c.eax);  // 00729ED3 push eax
    Push(c, c.esi);  // 00729ED4 push esi
    Push(c, 0x0u);  // 00729ED5 push 0x00
    Push(c, 0x0u);  // 00729ED7 push 0x00
    Push(c, 0x0u);  // 00729ED9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729EE1);  // 00729EDB call [0x0092216C]
    c.eax = 0x6u;  // 00729EE1 mov eax, 0x06
    Push(c, c.eax);  // 00729EE6 push eax
    CallAt(c, 0x006DA9D0, 0x00729EEC);  // 00729EE7 call 0x006DA9D0
    c.esp = c.esp + 0x1Cu;  // 00729EEC add esp, 0x1C
    CallAt(c, 0x006D6840, 0x00729EF4);  // 00729EEF call 0x006D6840
    Push(c, 0x81AAB4u);  // 00729EF4 push 0x81AAB4
    c.ecx = c.esp + 0x14u;  // 00729EF9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00729F02);  // 00729EFD call 0x0011EB50
    Push(c, 0x0u);  // 00729F02 push 0x00
    Push(c, 0x0u);  // 00729F04 push 0x00
    Push(c, 0x0u);  // 00729F06 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00729F08 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00729F0C push 0xD786B4C
    Push(c, c.edx);  // 00729F11 push edx
    W32(c.esp + 0x58u, 0x1u);  // 00729F12 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x00729F20);  // 00729F1A call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00729F20 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00729F23 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00729F26 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00729F2A mov esi, eax
    W32(c.esp + 0x44u, c.edi);  // 00729F2C mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x00729F35);  // 00729F30 call 0x0011D640
    Push(c, 0x819240u);  // 00729F35 push 0x819240
    c.ecx = c.esp + 0x18u;  // 00729F3A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00729F43);  // 00729F3E call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECD0u));  // 00729F43 movss xmm0, dword ptr [0x0083ECD0]
    c.eax = c.esp + 0x10u;  // 00729F4B lea eax, [esp+0x10]
    Push(c, c.eax);  // 00729F4F push eax
    c.ecx = c.esp + 0x1Cu;  // 00729F50 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00729F54 push ecx
    c.edx = c.esp + 0x24u;  // 00729F55 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00729F59 push edx
    c.eax = c.esp + 0x20u;  // 00729F5A lea eax, [esp+0x20]
    Push(c, c.eax);  // 00729F5E push eax
    Push(c, c.ecx);  // 00729F5F push ecx
    c.eax = c.esp;  // 00729F60 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00729F62 mov [esp+0x34], esp
    Push(c, 0x6DF880u);  // 00729F66 push 0x6DF880
    Push(c, 0x0u);  // 00729F6B push 0x00
    Push(c, 0x0u);  // 00729F6D push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00729F6F movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00729F75 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x0u);  // 00729F7D push 0x00
    Push(c, 0x0u);  // 00729F7F push 0x00
    W32(c.esp + 0x6Cu, 0x2u);  // 00729F81 mov dword ptr [esp+0x6C], 0x02
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00729F89 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, 0x37D92A91u);  // 00729F8F mov dword ptr [esp+0x44], 0x37D92A91
    W32(c.eax, c.esi);  // 00729F97 mov [eax], esi
    CallAt(c, 0x0073AB20, 0x00729F9E);  // 00729F99 call 0x0073AB20
    c.ecx = R32(0x921FDCu);  // 00729F9E mov ecx, [0x00921FDC]
    W8(c.ecx + 0x260u, uint8_t(0x0u));  // 00729FA4 mov byte ptr [ecx+0x260], 0x00
    c.eax = R32(0x921FDCu);  // 00729FAB mov eax, [0x00921FDC]
    c.esp = c.esp + 0x28u;  // 00729FB0 add esp, 0x28
    if (c.eax != 0) {  // 00729FB5 jz 0x00729FBC
        c.eax = c.eax + 0x4u;  // 00729FB7 add eax, 0x04
        goto loc_00729FBE;  // 00729FBA jmp 0x00729FBE
    }
    c.eax = 0u;  // 00729FBC xor eax, eax
loc_00729FBE:
    c.esi = R32(c.eax);  // 00729FBE mov esi, [eax]
    Push(c, 0xCu);  // 00729FC0 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729FC8);  // 00729FC2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729FC8 add esp, 0x04
    if (c.eax != 0) {  // 00729FCD jz 0x00729FE1
        W32(c.eax, 0x7F5BA0u);  // 00729FCF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x729A20u);  // 00729FD5 mov dword ptr [eax+0x04], 0x729A20
        W32(c.eax + 0x8u, c.esi);  // 00729FDC mov [eax+0x08], esi
        goto loc_00729FE3;  // 00729FDF jmp 0x00729FE3
    }
    c.eax = 0u;  // 00729FE1 xor eax, eax
loc_00729FE3:
    Push(c, 0x0u);  // 00729FE3 push 0x00
    Push(c, c.eax);  // 00729FE5 push eax
    Push(c, c.esi);  // 00729FE6 push esi
    Push(c, 0x0u);  // 00729FE7 push 0x00
    Push(c, 0x0u);  // 00729FE9 push 0x00
    Push(c, 0x0u);  // 00729FEB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729FF3);  // 00729FED call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00729FF3 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00729FF6 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 00729FFA mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0072A003);  // 00729FFE call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0072A003 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0072A007 pop edi
    c.esi = Pop(c);  // 0072A008 pop esi
    c.ebp = Pop(c);  // 0072A009 pop ebp
    W32(c.fs_base, c.ecx);  // 0072A00A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072A011 pop ebx
    c.esp = c.esp + 0x38u;  // 0072A012 add esp, 0x38
    return Ret(c);  // 0072A015 ret
}

// BroLvl_mons1_Wait_StopManagerEnts_event6_mill_wave3 (0072B59D): calls Scr_Wait, BroScr_StopManagerEnts ("event6_mill_wave3"), the script interface's ScrVehNode_GetAngles ("p47", "event6_millFinale_p47", "v_p47"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("P47_By_1"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Thatsrightrunya"), Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_HashName ("objective 5 complete"), the script interface's Scr_QueueNotify, the script interface's GScr_SaveCheckpoint ("chk_mill4"), the script interface's GScr_PlaySoundWithNotify ("MON_E11L06_HAW_LetsGoOnMe"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x3F800000, 0xF7458E42); threads of BroScr_StukaDropBombsThread, BroScr_PlaneDropBombCall_2, BroLvl_mons1_Event6MillWave3Tank, BroLvl_mons1_MillTankDeath, BroLvl_mons1_BridgeExplosions, BroLvl_mons1_Event6Briefing; in an SEH frame, its script strings released
void BroLvl_mons1_Wait_StopManagerEnts_event6_mill_wave3(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 0072B59D lea ecx, [ecx]
loc_0072B5A0:
    Push(c, 0x3F800000u);  // 0072B5A0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072B5AA);  // 0072B5A5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072B5AA add esp, 0x04
    c.esi = c.esi - 1u;  // 0072B5AD dec esi
    c.eax = 0u;  // 0072B5AE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072B5B2 setnle al
    if (c.eax != 0) goto loc_0072B5A0;  // 0072B5B7 jnz 0x0072B5A0
    Push(c, c.ecx);  // 0072B5B9 push ecx
    c.ecx = c.esp;  // 0072B5BA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0072B5BC mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0072B5C0 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0072B5CA);  // 0072B5C5 call 0x0011D5E0
    Push(c, c.ecx);  // 0072B5CA push ecx
    c.ecx = c.esp;  // 0072B5CB mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0072B5CD mov [esp+0x24], esp
    Push(c, 0x81B24Cu);  // 0072B5D1 push 0x81B24C
    W32(c.esp + 0x6Cu, 0x4u);  // 0072B5D6 mov dword ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011EB50, 0x0072B5E3);  // 0072B5DE call 0x0011EB50
    W32(c.esp + 0x68u, c.ebp);  // 0072B5E3 mov [esp+0x68], ebp
    CallAt(c, 0x0013BE00, 0x0072B5EC);  // 0072B5E7 call 0x0013BE00
    c.esp = c.esp + 0x8u;  // 0072B5EC add esp, 0x08
    Push(c, 0x7F82B4u);  // 0072B5EF push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 0072B5F4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B5FD);  // 0072B5F8 call 0x0011EB50
    Push(c, 0x81D350u);  // 0072B5FD push 0x81D350
    c.ecx = c.esp + 0x10u;  // 0072B602 lea ecx, [esp+0x10]
    W32(c.esp + 0x64u, 0x5u);  // 0072B606 mov dword ptr [esp+0x64], 0x05
    CallAt(c, 0x0011EB50, 0x0072B613);  // 0072B60E call 0x0011EB50
    Push(c, 0x7F82ACu);  // 0072B613 push 0x7F82AC
    c.ecx = c.esp + 0x14u;  // 0072B618 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0072B61C mov byte ptr [esp+0x64], 0x06
    CallAt(c, 0x0011EB50, 0x0072B626);  // 0072B621 call 0x0011EB50
    c.ecx = R32(c.esp + 0x8u);  // 0072B626 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0072B62A push ecx
    c.edx = c.esp + 0x44u;  // 0072B62B lea edx, [esp+0x44]
    Push(c, c.edx);  // 0072B62F push edx
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 0072B630 mov byte ptr [esp+0x68], 0x07
    CallAt(c, R32(0x922AF8u), 0x0072B63B);  // 0072B635 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0072B63B mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0072B63D mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072B641 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 0072B644 mov ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edx);  // 0072B648 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0072B64C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0072B64F push ecx
    c.edx = c.esp + 0x58u;  // 0072B650 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0072B654 push edx
    W32(c.esp + 0x40u, c.eax);  // 0072B655 mov [esp+0x40], eax
    CallAt(c, R32(0x922AF0u), 0x0072B65F);  // 0072B659 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0072B65F mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0072B661 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072B665 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0072B668 mov ecx, [0x00921FDC]
    W32(c.esp + 0x48u, c.edx);  // 0072B66E mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0072B672 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 0072B675 mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0xA54u);  // 0072B679 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 0072B67F push eax
    c.edx = c.esp + 0x3Cu;  // 0072B680 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0072B684 push edx
    c.eax = c.esp + 0x4Cu;  // 0072B685 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0072B689 push eax
    c.ecx = c.esp + 0x30u;  // 0072B68A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0072B68E push ecx
    c.edx = c.esp + 0x2Cu;  // 0072B68F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0072B693 push edx
    c.eax = c.esp + 0x34u;  // 0072B694 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0072B698 push eax
    CallAt(c, R32(0x9222FCu), 0x0072B69F);  // 0072B699 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 0072B69F add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0072B6A2 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0072B6A6 mov esi, eax
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 0072B6A8 mov byte ptr [esp+0x60], 0x06
    CallAt(c, 0x0011D640, 0x0072B6B2);  // 0072B6AD call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0072B6B2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0072B6B6 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D640, 0x0072B6C0);  // 0072B6BB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0072B6C0 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072B6C4 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B6CD);  // 0072B6C8 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0072B6CD lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0072B6D1 push ecx
    Push(c, c.esi);  // 0072B6D2 push esi
    CallAt(c, R32(0x92287Cu), 0x0072B6D9);  // 0072B6D3 call [0x0092287C]
    Push(c, c.esi);  // 0072B6D9 push esi
    CallAt(c, R32(0x922880u), 0x0072B6E0);  // 0072B6DA call [0x00922880]
    c.esp = c.esp + 0x8u;  // 0072B6E0 add esp, 0x08
    c.eax = c.esp;  // 0072B6E3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0072B6E5 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0072B6E9 push ecx
    W32(c.eax, 0x0u);  // 0072B6EA mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0072B6F0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072B6F2 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0072B6F6 mov [eax], esi
    CallAt(c, 0x00155E50, 0x0072B6FD);  // 0072B6F8 call 0x00155E50
    Push(c, 0xCu);  // 0072B6FD push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B705);  // 0072B6FF call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0072B705 add esp, 0x0C
    if (c.eax != 0) {  // 0072B70A jz 0x0072B71E
        W32(c.eax, 0x7F5BA0u);  // 0072B70C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DF850u);  // 0072B712 mov dword ptr [eax+0x04], 0x6DF850
        W32(c.eax + 0x8u, c.esi);  // 0072B719 mov [eax+0x08], esi
        goto loc_0072B720;  // 0072B71C jmp 0x0072B720
    }
    c.eax = 0u;  // 0072B71E xor eax, eax
loc_0072B720:
    Push(c, 0x0u);  // 0072B720 push 0x00
    Push(c, c.eax);  // 0072B722 push eax
    Push(c, c.esi);  // 0072B723 push esi
    Push(c, 0x0u);  // 0072B724 push 0x00
    Push(c, 0x0u);  // 0072B726 push 0x00
    Push(c, 0x0u);  // 0072B728 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B730);  // 0072B72A call [0x0092216C]
    Push(c, 0x10u);  // 0072B730 push 0x10
    CallAt(c, R32(0x922928u), 0x0072B738);  // 0072B732 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0072B738 add esp, 0x1C
    if (c.eax != 0) {  // 0072B73D jz 0x0072B758
        W32(c.eax, 0x7F4A1Cu);  // 0072B73F mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1522E0u);  // 0072B745 mov dword ptr [eax+0x04], 0x1522E0
        W32(c.eax + 0x8u, c.esi);  // 0072B74C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 0072B74F mov dword ptr [eax+0x0C], 0x02
        goto loc_0072B75A;  // 0072B756 jmp 0x0072B75A
    }
    c.eax = 0u;  // 0072B758 xor eax, eax
loc_0072B75A:
    Push(c, 0x0u);  // 0072B75A push 0x00
    Push(c, c.eax);  // 0072B75C push eax
    Push(c, c.esi);  // 0072B75D push esi
    Push(c, 0x0u);  // 0072B75E push 0x00
    Push(c, 0x0u);  // 0072B760 push 0x00
    Push(c, 0x0u);  // 0072B762 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B76A);  // 0072B764 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072B76A add esp, 0x18
    Push(c, 0x8141C0u);  // 0072B76D push 0x8141C0
    c.ecx = c.esp + 0x18u;  // 0072B772 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B77B);  // 0072B776 call 0x0011EB50
    Push(c, 0x0u);  // 0072B77B push 0x00
    Push(c, 0x0u);  // 0072B77D push 0x00
    Push(c, 0x0u);  // 0072B77F push 0x00
    c.edx = c.esp + 0x20u;  // 0072B781 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0072B785 push edx
    Push(c, c.esi);  // 0072B786 push esi
    W32(c.esp + 0x74u, 0x8u);  // 0072B787 mov dword ptr [esp+0x74], 0x08
    CallAt(c, R32(0x9221DCu), 0x0072B795);  // 0072B78F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0072B795 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0072B798 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072B79C mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B7A5);  // 0072B7A0 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0072B7A5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0072B7A9 push eax
    Push(c, c.esi);  // 0072B7AA push esi
    CallAt(c, R32(0x922888u), 0x0072B7B1);  // 0072B7AB call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0072B7B1 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0072B7B4 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0072B7B9 push eax
    Push(c, c.ecx);  // 0072B7BA push ecx
    c.eax = c.esp;  // 0072B7BB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072B7BD mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0072B7C1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072B7C8);  // 0072B7C3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072B7C8 add esp, 0x08
    Push(c, 0x81D338u);  // 0072B7CB push 0x81D338
    c.ecx = c.esp + 0x18u;  // 0072B7D0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B7D9);  // 0072B7D4 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0072B7D9 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9FCu);  // 0072B7DF mov eax, [ecx+0x9FC]
    Push(c, 0x0u);  // 0072B7E5 push 0x00
    Push(c, 0x0u);  // 0072B7E7 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0072B7E9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072B7ED push edx
    Push(c, c.eax);  // 0072B7EE push eax
    W32(c.esp + 0x70u, 0x9u);  // 0072B7EF mov dword ptr [esp+0x70], 0x09
    CallAt(c, R32(0x92220Cu), 0x0072B7FD);  // 0072B7F7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072B7FD add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072B800 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072B804 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B80D);  // 0072B808 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0072B80D xorps xmm0, xmm0
    c.eax = c.esp + 0x14u;  // 0072B810 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0072B814 push eax
    c.ecx = c.esp + 0x14u;  // 0072B815 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0072B819 push ecx
    c.edx = c.esp + 0x14u;  // 0072B81A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0072B81E push edx
    c.eax = c.esp + 0x28u;  // 0072B81F lea eax, [esp+0x28]
    Push(c, c.eax);  // 0072B823 push eax
    c.ecx = c.esp + 0x30u;  // 0072B824 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0072B828 push ecx
    Push(c, 0x922EBCu);  // 0072B829 push 0x922EBC
    Push(c, c.ecx);  // 0072B82E push ecx
    c.eax = c.esp;  // 0072B82F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072B831 mov [esp+0x40], esp
    Push(c, 0x171920u);  // 0072B835 push 0x171920
    Push(c, 0x0u);  // 0072B83A push 0x00
    Push(c, 0x0u);  // 0072B83C push 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0072B83E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0072B844 movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 0072B84C push 0x00
    W32(c.esp + 0x40u, 0x32u);  // 0072B84E mov dword ptr [esp+0x40], 0x32
    W32(c.esp + 0x3Cu, 0x78u);  // 0072B856 mov dword ptr [esp+0x3C], 0x78
    W32(c.esp + 0x38u, 0x80u);  // 0072B85E mov dword ptr [esp+0x38], 0x80
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0072B866 movss [esp+0x4C], xmm0
    W32(c.eax, c.esi);  // 0072B86C mov [eax], esi
    Push(c, 0x0u);  // 0072B86E push 0x00
    CallAt(c, 0x0045B8F0, 0x0072B875);  // 0072B870 call 0x0045B8F0
    Push(c, 0x3F800000u);  // 0072B875 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072B87F);  // 0072B87A call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072B87F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x34u;  // 0072B884 add esp, 0x34
    if (c.eax != 0) {  // 0072B889 jz 0x0072B890
        c.eax = c.eax + 0x4u;  // 0072B88B add eax, 0x04
        goto loc_0072B892;  // 0072B88E jmp 0x0072B892
    }
    c.eax = 0u;  // 0072B890 xor eax, eax
loc_0072B892:
    c.esi = R32(c.eax);  // 0072B892 mov esi, [eax]
    Push(c, 0xCu);  // 0072B894 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B89C);  // 0072B896 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B89C add esp, 0x04
    if (c.eax != 0) {  // 0072B8A1 jz 0x0072B8B5
        W32(c.eax, 0x7F5BA0u);  // 0072B8A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F05E0u);  // 0072B8A9 mov dword ptr [eax+0x04], 0x6F05E0
        W32(c.eax + 0x8u, c.esi);  // 0072B8B0 mov [eax+0x08], esi
        goto loc_0072B8B7;  // 0072B8B3 jmp 0x0072B8B7
    }
    c.eax = 0u;  // 0072B8B5 xor eax, eax
loc_0072B8B7:
    Push(c, 0x0u);  // 0072B8B7 push 0x00
    Push(c, c.eax);  // 0072B8B9 push eax
    Push(c, c.esi);  // 0072B8BA push esi
    Push(c, 0x0u);  // 0072B8BB push 0x00
    Push(c, 0x0u);  // 0072B8BD push 0x00
    Push(c, 0x0u);  // 0072B8BF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B8C7);  // 0072B8C1 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072B8C7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B8CC add esp, 0x18
    if (c.eax != 0) {  // 0072B8D1 jz 0x0072B8D8
        c.eax = c.eax + 0x4u;  // 0072B8D3 add eax, 0x04
        goto loc_0072B8DA;  // 0072B8D6 jmp 0x0072B8DA
    }
    c.eax = 0u;  // 0072B8D8 xor eax, eax
loc_0072B8DA:
    c.esi = R32(c.eax);  // 0072B8DA mov esi, [eax]
    Push(c, 0xCu);  // 0072B8DC push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B8E4);  // 0072B8DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B8E4 add esp, 0x04
    if (c.eax != 0) {  // 0072B8E9 jz 0x0072B8FD
        W32(c.eax, 0x7F5BA0u);  // 0072B8EB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E3690u);  // 0072B8F1 mov dword ptr [eax+0x04], 0x6E3690
        W32(c.eax + 0x8u, c.esi);  // 0072B8F8 mov [eax+0x08], esi
        goto loc_0072B8FF;  // 0072B8FB jmp 0x0072B8FF
    }
    c.eax = 0u;  // 0072B8FD xor eax, eax
loc_0072B8FF:
    Push(c, 0x0u);  // 0072B8FF push 0x00
    Push(c, c.eax);  // 0072B901 push eax
    Push(c, c.esi);  // 0072B902 push esi
    Push(c, 0x0u);  // 0072B903 push 0x00
    Push(c, 0x0u);  // 0072B905 push 0x00
    Push(c, 0x0u);  // 0072B907 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B90F);  // 0072B909 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072B90F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B914 add esp, 0x18
    if (c.eax != 0) {  // 0072B919 jz 0x0072B920
        c.eax = c.eax + 0x4u;  // 0072B91B add eax, 0x04
        goto loc_0072B922;  // 0072B91E jmp 0x0072B922
    }
    c.eax = 0u;  // 0072B920 xor eax, eax
loc_0072B922:
    c.esi = R32(c.eax);  // 0072B922 mov esi, [eax]
    Push(c, 0xCu);  // 0072B924 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B92C);  // 0072B926 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B92C add esp, 0x04
    if (c.eax != 0) {  // 0072B931 jz 0x0072B945
        W32(c.eax, 0x7F5BA0u);  // 0072B933 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F09A0u);  // 0072B939 mov dword ptr [eax+0x04], 0x6F09A0
        W32(c.eax + 0x8u, c.esi);  // 0072B940 mov [eax+0x08], esi
        goto loc_0072B947;  // 0072B943 jmp 0x0072B947
    }
    c.eax = 0u;  // 0072B945 xor eax, eax
loc_0072B947:
    Push(c, 0x0u);  // 0072B947 push 0x00
    Push(c, c.eax);  // 0072B949 push eax
    Push(c, c.esi);  // 0072B94A push esi
    Push(c, 0x0u);  // 0072B94B push 0x00
    Push(c, 0x0u);  // 0072B94D push 0x00
    Push(c, 0x0u);  // 0072B94F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B957);  // 0072B951 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072B957 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B95C add esp, 0x18
    if (c.eax != 0) {  // 0072B961 jz 0x0072B968
        c.ecx = c.eax + 0x4u;  // 0072B963 lea ecx, [eax+0x04]
        goto loc_0072B96A;  // 0072B966 jmp 0x0072B96A
    }
    c.ecx = 0u;  // 0072B968 xor ecx, ecx
loc_0072B96A:
    c.edx = R32(c.ecx);  // 0072B96A mov edx, [ecx]
    c.eax = 0x8D03CFDDu;  // 0072B96C mov eax, 0x8D03CFDD
    Push(c, c.eax);  // 0072B971 push eax
    Push(c, c.ecx);  // 0072B972 push ecx
    c.eax = c.esp;  // 0072B973 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072B975 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0072B979 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072B980);  // 0072B97B call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072B980 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072B985 add esp, 0x08
    if (c.eax != 0) {  // 0072B98A jz 0x0072B991
        c.esi = c.eax + 0x4u;  // 0072B98C lea esi, [eax+0x04]
        goto loc_0072B993;  // 0072B98F jmp 0x0072B993
    }
    c.esi = 0u;  // 0072B991 xor esi, esi
loc_0072B993:
    c.eax = c.esp + 0x24u;  // 0072B993 lea eax, [esp+0x24]
    Push(c, 0x813774u);  // 0072B997 push 0x813774
    Push(c, c.eax);  // 0072B99C push eax
    CallAt(c, 0x0011D890, 0x0072B9A2);  // 0072B99D call 0x0011D890
    c.eax = R32(c.eax);  // 0072B9A2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072B9A4 mov ecx, [esi]
    Push(c, c.eax);  // 0072B9A6 push eax
    Push(c, c.ecx);  // 0072B9A7 push ecx
    CallAt(c, R32(0x9221A4u), 0x0072B9AE);  // 0072B9A8 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0072B9AE add esp, 0x10
    Push(c, 0x81D32Cu);  // 0072B9B1 push 0x81D32C
    c.ecx = c.esp + 0x18u;  // 0072B9B6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B9BF);  // 0072B9BA call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 0072B9BF mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x60u, 0xAu);  // 0072B9C5 mov dword ptr [esp+0x60], 0x0A
    if (ua != 0) {  // 0072B9CD jz 0x0072B9D4
        c.eax = c.eax + 0x6u;  // 0072B9CF add eax, 0x06
        goto loc_0072B9D6;  // 0072B9D2 jmp 0x0072B9D6
    }
    c.eax = 0u;  // 0072B9D4 xor eax, eax
loc_0072B9D6:
    Push(c, c.eax);  // 0072B9D6 push eax
    CallAt(c, R32(0x922320u), 0x0072B9DD);  // 0072B9D7 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0072B9DD add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0072B9E0 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072B9E4 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B9ED);  // 0072B9E8 call 0x0011D640
    Push(c, 0x81AC98u);  // 0072B9ED push 0x81AC98
    c.ecx = c.esp + 0x18u;  // 0072B9F2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B9FB);  // 0072B9F6 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0072B9FB mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 0072BA01 mov eax, [ecx+0xA78]
    Push(c, 0x0u);  // 0072BA07 push 0x00
    Push(c, 0xF7458E42u);  // 0072BA09 push 0xF7458E42
    c.edx = c.esp + 0x1Cu;  // 0072BA0E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072BA12 push edx
    Push(c, c.eax);  // 0072BA13 push eax
    W32(c.esp + 0x70u, 0xBu);  // 0072BA14 mov dword ptr [esp+0x70], 0x0B
    CallAt(c, R32(0x92220Cu), 0x0072BA22);  // 0072BA1C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072BA22 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072BA25 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072BA29 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072BA32);  // 0072BA2D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072BA32 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072BA39 jz 0x0072BA40
        c.eax = c.eax + 0x4u;  // 0072BA3B add eax, 0x04
        goto loc_0072BA42;  // 0072BA3E jmp 0x0072BA42
    }
    c.eax = 0u;  // 0072BA40 xor eax, eax
loc_0072BA42:
    c.esi = R32(c.eax);  // 0072BA42 mov esi, [eax]
    Push(c, 0xCu);  // 0072BA44 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072BA4C);  // 0072BA46 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072BA4C add esp, 0x04
    if (c.eax != 0) {  // 0072BA51 jz 0x0072BA65
        W32(c.eax, 0x7F5BA0u);  // 0072BA53 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72A020u);  // 0072BA59 mov dword ptr [eax+0x04], 0x72A020
        W32(c.eax + 0x8u, c.esi);  // 0072BA60 mov [eax+0x08], esi
        goto loc_0072BA67;  // 0072BA63 jmp 0x0072BA67
    }
    c.eax = 0u;  // 0072BA65 xor eax, eax
loc_0072BA67:
    Push(c, 0x0u);  // 0072BA67 push 0x00
    Push(c, c.eax);  // 0072BA69 push eax
    Push(c, c.esi);  // 0072BA6A push esi
    Push(c, 0x0u);  // 0072BA6B push 0x00
    Push(c, 0x0u);  // 0072BA6D push 0x00
    Push(c, 0x0u);  // 0072BA6F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072BA77);  // 0072BA71 call [0x0092216C]
    c.ecx = R32(c.esp + 0x70u);  // 0072BA77 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 0072BA7B add esp, 0x18
    c.esi = Pop(c);  // 0072BA7E pop esi
    W32(c.fs_base, c.ecx);  // 0072BA7F mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0072BA86 pop ebp
    c.esp = c.esp + 0x5Cu;  // 0072BA87 add esp, 0x5C
    return Ret(c);  // 0072BA8A ret
}

// BroLvl_mons1_Event5Battle1 (00731400): calls the script interface's GScr_GetEntArray ("event5_battle1"), Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_StartThread_ent_str_PROLOGUE ("event5_axis_group1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetCvarInt ("quick_mill"), Scr_Wait (2 times), Mission_Call13BE00_Level ("event5_axis_group1"), 0x6F5BD0 ("event5_axis_group1"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (3 times), the script interface's GScr_SaveCheckpoint ("chk_mill1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xD5ED8D8C, 0x3F800000, 0x38AA43DC, 0x40A00000, 0x40000000, 0x3F000000, 0xA45B0AC7, 0x2B5F7428, 0x1D6282D4); threads of BroScr_SpawnerGroupManagerCall, BroLvl_mons1_Event4WaterMortars1, BroLvl_mons1_Event5Battle2Tracers; in an SEH frame, its script strings released
void BroLvl_mons1_Event5Battle1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00731400 push 0xFFFFFFFF
    Push(c, 0x3649A2u);  // 00731402 push 0x3649A2
    c.eax = R32(c.fs_base);  // 00731407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073140D push eax
    W32(c.fs_base, c.esp);  // 0073140E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00731415 sub esp, 0x08
    Push(c, c.ebx);  // 00731418 push ebx
    Push(c, c.esi);  // 00731419 push esi
    Push(c, 0x81D7B4u);  // 0073141A push 0x81D7B4
    c.ecx = c.esp + 0xCu;  // 0073141F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00731428);  // 00731423 call 0x0011EB50
    Push(c, 0x0u);  // 00731428 push 0x00
    Push(c, 0x0u);  // 0073142A push 0x00
    Push(c, 0x0u);  // 0073142C push 0x00
    c.eax = c.esp + 0x14u;  // 0073142E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00731432 push 0xD786B4C
    Push(c, c.eax);  // 00731437 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00731438 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00731446);  // 00731440 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00731446 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00731449 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0073144C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00731450 mov esi, eax
    W32(c.esp + 0x18u, c.ebx);  // 00731452 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x0073145B);  // 00731456 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0073145B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00731460 push eax
    Push(c, c.ecx);  // 00731461 push ecx
    c.eax = c.esp;  // 00731462 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00731464 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00731468 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0073146F);  // 0073146A call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0073146F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00731474 add esp, 0x08
    if (c.eax != 0) {  // 00731479 jz 0x00731480
        c.eax = c.eax + 0x4u;  // 0073147B add eax, 0x04
        goto loc_00731482;  // 0073147E jmp 0x00731482
    }
    c.eax = 0u;  // 00731480 xor eax, eax
loc_00731482:
    c.eax = R32(c.eax);  // 00731482 mov eax, [eax]
    Push(c, 0xD5ED8D8Cu);  // 00731484 push 0xD5ED8D8C
    Push(c, c.eax);  // 00731489 push eax
    CallAt(c, R32(0x9221A4u), 0x00731490);  // 0073148A call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 00731490 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00731495 add esp, 0x08
    if (c.eax != 0) {  // 0073149A jz 0x007314A1
        c.esi = c.eax + 0x4u;  // 0073149C lea esi, [eax+0x04]
        goto loc_007314A3;  // 0073149F jmp 0x007314A3
    }
    c.esi = 0u;  // 007314A1 xor esi, esi
loc_007314A3:
    Push(c, 0x7F67A8u);  // 007314A3 push 0x7F67A8
    c.ecx = c.esp + 0xCu;  // 007314A8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007314B1);  // 007314AC call 0x0011EB50
    Push(c, c.eax);  // 007314B1 push eax
    Push(c, c.ecx);  // 007314B2 push ecx
    c.ecx = R32(c.esi);  // 007314B3 mov ecx, [esi]
    c.eax = c.esp;  // 007314B5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007314B7 mov [esp+0x14], esp
    Push(c, 0x1592D0u);  // 007314BB push 0x1592D0
    Push(c, 0x0u);  // 007314C0 push 0x00
    Push(c, 0x0u);  // 007314C2 push 0x00
    Push(c, 0x0u);  // 007314C4 push 0x00
    Push(c, 0x0u);  // 007314C6 push 0x00
    W32(c.esp + 0x34u, 0x1u);  // 007314C8 mov dword ptr [esp+0x34], 0x01
    W32(c.eax, c.ecx);  // 007314D0 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x007314D7);  // 007314D2 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 007314D7 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 007314DA lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.ebx);  // 007314DE mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x007314E7);  // 007314E2 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 007314E7 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA78u);  // 007314ED mov esi, [edx+0xA78]
    Push(c, 0x10u);  // 007314F3 push 0x10
    CallAt(c, R32(0x922928u), 0x007314FB);  // 007314F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007314FB add esp, 0x04
    if (c.eax != 0) {  // 00731500 jz 0x0073151B
        W32(c.eax, 0x7F4B00u);  // 00731502 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x6EE910u);  // 00731508 mov dword ptr [eax+0x04], 0x6EE910
        W32(c.eax + 0x8u, c.esi);  // 0073150F mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x7A410782u);  // 00731512 mov dword ptr [eax+0x0C], 0x7A410782
        goto loc_0073151D;  // 00731519 jmp 0x0073151D
    }
    c.eax = 0u;  // 0073151B xor eax, eax
loc_0073151D:
    Push(c, 0x0u);  // 0073151D push 0x00
    Push(c, c.eax);  // 0073151F push eax
    Push(c, c.esi);  // 00731520 push esi
    Push(c, 0x0u);  // 00731521 push 0x00
    Push(c, 0x0u);  // 00731523 push 0x00
    Push(c, 0x0u);  // 00731525 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0073152D);  // 00731527 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0073152D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00731532 add esp, 0x18
    if (c.eax != 0) {  // 00731537 jz 0x0073153E
        c.eax = c.eax + 0x4u;  // 00731539 add eax, 0x04
        goto loc_00731540;  // 0073153C jmp 0x00731540
    }
    c.eax = 0u;  // 0073153E xor eax, eax
loc_00731540:
    c.esi = R32(c.eax);  // 00731540 mov esi, [eax]
    Push(c, 0xCu);  // 00731542 push 0x0C
    CallAt(c, R32(0x922928u), 0x0073154A);  // 00731544 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073154A add esp, 0x04
    if (c.eax != 0) {  // 0073154F jz 0x00731563
        W32(c.eax, 0x7F5BA0u);  // 00731551 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FB250u);  // 00731557 mov dword ptr [eax+0x04], 0x6FB250
        W32(c.eax + 0x8u, c.esi);  // 0073155E mov [eax+0x08], esi
        goto loc_00731565;  // 00731561 jmp 0x00731565
    }
    c.eax = 0u;  // 00731563 xor eax, eax
loc_00731565:
    Push(c, 0x0u);  // 00731565 push 0x00
    Push(c, c.eax);  // 00731567 push eax
    Push(c, c.esi);  // 00731568 push esi
    Push(c, 0x0u);  // 00731569 push 0x00
    Push(c, 0x0u);  // 0073156B push 0x00
    Push(c, 0x0u);  // 0073156D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00731575);  // 0073156F call [0x0092216C]
    Push(c, 0x81D03Cu);  // 00731575 push 0x81D03C
    CallAt(c, R32(0x9222DCu), 0x00731580);  // 0073157A call [0x009222DC]
    c.esp = c.esp + 0x1Cu;  // 00731580 add esp, 0x1C
    if (int32_t(c.eax) <= 0) goto loc_007315AB;  // 00731585 jle 0x007315AB
    c.esi = 0x5u;  // 00731587 mov esi, 0x05
    c.esp = c.esp;  // 0073158C lea esp, [esp]
loc_00731590:
    Push(c, 0x3F800000u);  // 00731590 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0073159A);  // 00731595 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0073159A add esp, 0x04
    c.esi = c.esi - 1u;  // 0073159D dec esi
    c.eax = 0u;  // 0073159E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 007315A2 setnle al
    if (c.eax != 0) goto loc_00731590;  // 007315A7 jnz 0x00731590
    goto loc_007315C9;  // 007315A9 jmp 0x007315C9
loc_007315AB:
    c.esi = 0x28u;  // 007315AB mov esi, 0x28
loc_007315B0:
    Push(c, 0x3F800000u);  // 007315B0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007315BA);  // 007315B5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007315BA add esp, 0x04
    c.esi = c.esi - 1u;  // 007315BD dec esi
    c.eax = 0u;  // 007315BE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 007315C2 setnle al
    if (c.eax != 0) goto loc_007315B0;  // 007315C7 jnz 0x007315B0
loc_007315C9:
    Push(c, c.ecx);  // 007315C9 push ecx
    c.ecx = c.esp;  // 007315CA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007315CC mov [esp+0x10], esp
    Push(c, 0x7F67A8u);  // 007315D0 push 0x7F67A8
    CallAt(c, 0x0011EB50, 0x007315DA);  // 007315D5 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x007315DF);  // 007315DA call 0x0013BFC0
    c.eax = R32(0x921FDCu);  // 007315DF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 007315E4 add esp, 0x04
    if (c.eax != 0) {  // 007315E9 jz 0x007315F0
        c.esi = c.eax + 0x4u;  // 007315EB lea esi, [eax+0x04]
        goto loc_007315F2;  // 007315EE jmp 0x007315F2
    }
    c.esi = 0u;  // 007315F0 xor esi, esi
loc_007315F2:
    LoadSS(c, 0, R32(0x83EB5Cu));  // 007315F2 movss xmm0, dword ptr [0x0083EB5C]
    Push(c, c.ecx);  // 007315FA push ecx
    c.eax = c.esp;  // 007315FB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007315FD mov [esp+0x10], esp
    Push(c, c.ecx);  // 00731601 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00731602 movss [eax], xmm0
    c.eax = c.esp;  // 00731606 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00731608 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0073160C push ecx
    W8(c.eax, uint8_t(0x1u));  // 0073160D mov byte ptr [eax], 0x01
    W32(c.esp + 0x18u, c.esp);  // 00731610 mov [esp+0x18], esp
    c.eax = c.esp;  // 00731614 mov eax, esp
    Push(c, c.ecx);  // 00731616 push ecx
    c.ecx = c.esp;  // 00731617 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00731619 mov [esp+0x1C], esp
    Push(c, 0x7F67A8u);  // 0073161D push 0x7F67A8
    W32(c.eax, 0x4u);  // 00731622 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0073162D);  // 00731628 call 0x0011EB50
    Push(c, c.ecx);  // 0073162D push ecx
    c.ecx = c.esp;  // 0073162E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00731630 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 00731634 push 0x922E90
    W32(c.esp + 0x30u, 0x2u);  // 00731639 mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D5E0, 0x00731646);  // 00731641 call 0x0011D5E0
    Push(c, c.ecx);  // 00731646 push ecx
    c.ecx = R32(c.esi);  // 00731647 mov ecx, [esi]
    c.eax = c.esp;  // 00731649 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0073164B mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0073164F mov [eax], ecx
    W32(c.esp + 0x30u, c.ebx);  // 00731651 mov [esp+0x30], ebx
    CallAt(c, 0x006F5BD0, 0x0073165A);  // 00731655 call 0x006F5BD0
    c.eax = R32(0x921FDCu);  // 0073165A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0073165F add esp, 0x18
    if (c.eax != 0) {  // 00731664 jz 0x0073166B
        c.eax = c.eax + 0x4u;  // 00731666 add eax, 0x04
        goto loc_0073166D;  // 00731669 jmp 0x0073166D
    }
    c.eax = 0u;  // 0073166B xor eax, eax
loc_0073166D:
    c.eax = R32(c.eax);  // 0073166D mov eax, [eax]
    Push(c, 0x38AA43DCu);  // 0073166F push 0x38AA43DC
    Push(c, c.eax);  // 00731674 push eax
    CallAt(c, R32(0x9221A4u), 0x0073167B);  // 00731675 call [0x009221A4]
    Push(c, 0x40A00000u);  // 0073167B push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00731685);  // 00731680 call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 00731685 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x9FCu);  // 0073168B mov esi, [edx+0x9FC]
    Push(c, 0x10u);  // 00731691 push 0x10
    CallAt(c, R32(0x922928u), 0x00731699);  // 00731693 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00731699 add esp, 0x10
    if (c.eax != 0) {  // 0073169E jz 0x007316B9
        W32(c.eax, 0x7F4B00u);  // 007316A0 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x6EE910u);  // 007316A6 mov dword ptr [eax+0x04], 0x6EE910
        W32(c.eax + 0x8u, c.esi);  // 007316AD mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5A7CDAFFu);  // 007316B0 mov dword ptr [eax+0x0C], 0x5A7CDAFF
        goto loc_007316BB;  // 007316B7 jmp 0x007316BB
    }
    c.eax = 0u;  // 007316B9 xor eax, eax
loc_007316BB:
    Push(c, 0x0u);  // 007316BB push 0x00
    Push(c, c.eax);  // 007316BD push eax
    Push(c, c.esi);  // 007316BE push esi
    Push(c, 0x0u);  // 007316BF push 0x00
    Push(c, 0x0u);  // 007316C1 push 0x00
    Push(c, 0x0u);  // 007316C3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007316CB);  // 007316C5 call [0x0092216C]
    Push(c, 0x40000000u);  // 007316CB push 0x40000000
    CallAt(c, 0x0011E4F0, 0x007316D5);  // 007316D0 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 007316D5 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 007316DA add esp, 0x1C
    if (c.eax != 0) {  // 007316DF jz 0x007316E6
        c.eax = c.eax + 0x4u;  // 007316E1 add eax, 0x04
        goto loc_007316E8;  // 007316E4 jmp 0x007316E8
    }
    c.eax = 0u;  // 007316E6 xor eax, eax
loc_007316E8:
    c.esi = R32(c.eax);  // 007316E8 mov esi, [eax]
    Push(c, 0xCu);  // 007316EA push 0x0C
    CallAt(c, R32(0x922928u), 0x007316F2);  // 007316EC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007316F2 add esp, 0x04
    if (c.eax != 0) {  // 007316F7 jz 0x0073170B
        W32(c.eax, 0x7F5BA0u);  // 007316F9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x703420u);  // 007316FF mov dword ptr [eax+0x04], 0x703420
        W32(c.eax + 0x8u, c.esi);  // 00731706 mov [eax+0x08], esi
        goto loc_0073170D;  // 00731709 jmp 0x0073170D
    }
    c.eax = 0u;  // 0073170B xor eax, eax
loc_0073170D:
    Push(c, 0x0u);  // 0073170D push 0x00
    Push(c, c.eax);  // 0073170F push eax
    Push(c, c.esi);  // 00731710 push esi
    Push(c, 0x0u);  // 00731711 push 0x00
    Push(c, 0x0u);  // 00731713 push 0x00
    Push(c, 0x0u);  // 00731715 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0073171D);  // 00731717 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0073171D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00731722 add esp, 0x18
    if (c.eax != 0) {  // 00731727 jz 0x0073172E
        c.ecx = c.eax + 0x4u;  // 00731729 lea ecx, [eax+0x04]
        goto loc_00731730;  // 0073172C jmp 0x00731730
    }
    c.ecx = 0u;  // 0073172E xor ecx, ecx
loc_00731730:
    c.eax = 0x5E17785Au;  // 00731730 mov eax, 0x5E17785A
    Push(c, c.eax);  // 00731735 push eax
    Push(c, c.ecx);  // 00731736 push ecx
    c.ecx = R32(c.ecx);  // 00731737 mov ecx, [ecx]
    c.eax = c.esp;  // 00731739 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0073173B mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0073173F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00731746);  // 00731741 call 0x0011E570
    Push(c, 0x3F000000u);  // 00731746 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00731750);  // 0073174B call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 00731750 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA78u);  // 00731756 mov esi, [edx+0xA78]
    Push(c, 0x10u);  // 0073175C push 0x10
    CallAt(c, R32(0x922928u), 0x00731764);  // 0073175E call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00731764 add esp, 0x10
    if (c.eax != 0) {  // 00731769 jz 0x00731784
        W32(c.eax, 0x7F4B00u);  // 0073176B mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x6EE910u);  // 00731771 mov dword ptr [eax+0x04], 0x6EE910
        W32(c.eax + 0x8u, c.esi);  // 00731778 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x42AECC20u);  // 0073177B mov dword ptr [eax+0x0C], 0x42AECC20
        goto loc_00731786;  // 00731782 jmp 0x00731786
    }
    c.eax = 0u;  // 00731784 xor eax, eax
loc_00731786:
    Push(c, 0x0u);  // 00731786 push 0x00
    Push(c, c.eax);  // 00731788 push eax
    Push(c, c.esi);  // 00731789 push esi
    Push(c, 0x0u);  // 0073178A push 0x00
    Push(c, 0x0u);  // 0073178C push 0x00
    Push(c, 0x0u);  // 0073178E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00731796);  // 00731790 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00731796 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0073179B add esp, 0x18
    if (c.eax != 0) {  // 007317A0 jz 0x007317A7
        c.eax = c.eax + 0x4u;  // 007317A2 add eax, 0x04
        goto loc_007317A9;  // 007317A5 jmp 0x007317A9
    }
    c.eax = 0u;  // 007317A7 xor eax, eax
loc_007317A9:
    c.eax = R32(c.eax);  // 007317A9 mov eax, [eax]
    Push(c, 0xA45B0AC7u);  // 007317AB push 0xA45B0AC7
    Push(c, c.eax);  // 007317B0 push eax
    CallAt(c, R32(0x9221A4u), 0x007317B7);  // 007317B1 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 007317B7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007317BC add esp, 0x08
    if (c.eax != 0) {  // 007317C1 jz 0x007317C8
        c.eax = c.eax + 0x4u;  // 007317C3 add eax, 0x04
        goto loc_007317CA;  // 007317C6 jmp 0x007317CA
    }
    c.eax = 0u;  // 007317C8 xor eax, eax
loc_007317CA:
    c.eax = R32(c.eax);  // 007317CA mov eax, [eax]
    Push(c, 0x2B5F7428u);  // 007317CC push 0x2B5F7428
    Push(c, c.eax);  // 007317D1 push eax
    CallAt(c, R32(0x9221A4u), 0x007317D8);  // 007317D2 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 007317D8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007317DD add esp, 0x08
    if (c.eax != 0) {  // 007317E2 jz 0x007317E9
        c.eax = c.eax + 0x4u;  // 007317E4 add eax, 0x04
        goto loc_007317EB;  // 007317E7 jmp 0x007317EB
    }
    c.eax = 0u;  // 007317E9 xor eax, eax
loc_007317EB:
    c.eax = R32(c.eax);  // 007317EB mov eax, [eax]
    Push(c, 0x1D6282D4u);  // 007317ED push 0x1D6282D4
    Push(c, c.eax);  // 007317F2 push eax
    CallAt(c, R32(0x9221A4u), 0x007317F9);  // 007317F3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007317F9 add esp, 0x08
    Push(c, 0x81D7A8u);  // 007317FC push 0x81D7A8
    c.ecx = c.esp + 0xCu;  // 00731801 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073180A);  // 00731805 call 0x0011EB50
    c.eax = R32(c.esp + 0x8u);  // 0073180A mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x3u);  // 00731810 mov dword ptr [esp+0x18], 0x03
    if (ua != 0) {  // 00731818 jz 0x0073181F
        c.eax = c.eax + 0x6u;  // 0073181A add eax, 0x06
        goto loc_00731821;  // 0073181D jmp 0x00731821
    }
    c.eax = 0u;  // 0073181F xor eax, eax
loc_00731821:
    Push(c, c.eax);  // 00731821 push eax
    CallAt(c, R32(0x922320u), 0x00731828);  // 00731822 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00731828 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 0073182B lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.ebx);  // 0073182F mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00731838);  // 00731833 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00731838 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0073183F jz 0x00731846
        c.eax = c.eax + 0x4u;  // 00731841 add eax, 0x04
        goto loc_00731848;  // 00731844 jmp 0x00731848
    }
    c.eax = 0u;  // 00731846 xor eax, eax
loc_00731848:
    c.esi = R32(c.eax);  // 00731848 mov esi, [eax]
    Push(c, 0xCu);  // 0073184A push 0x0C
    CallAt(c, R32(0x922928u), 0x00731852);  // 0073184C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00731852 add esp, 0x04
    if (c.eax != 0) {  // 00731857 jz 0x0073186B
        W32(c.eax, 0x7F5BA0u);  // 00731859 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72FC40u);  // 0073185F mov dword ptr [eax+0x04], 0x72FC40
        W32(c.eax + 0x8u, c.esi);  // 00731866 mov [eax+0x08], esi
        goto loc_0073186D;  // 00731869 jmp 0x0073186D
    }
    c.eax = 0u;  // 0073186B xor eax, eax
loc_0073186D:
    Push(c, 0x0u);  // 0073186D push 0x00
    Push(c, c.eax);  // 0073186F push eax
    Push(c, c.esi);  // 00731870 push esi
    Push(c, 0x0u);  // 00731871 push 0x00
    Push(c, 0x0u);  // 00731873 push 0x00
    Push(c, 0x0u);  // 00731875 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0073187D);  // 00731877 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 0073187D mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00731881 add esp, 0x18
    c.esi = Pop(c);  // 00731884 pop esi
    W32(c.fs_base, c.ecx);  // 00731885 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0073188C pop ebx
    c.esp = c.esp + 0x14u;  // 0073188D add esp, 0x14
    return Ret(c);  // 00731890 ret
}

// BroLvl_mons1_PlayBg2 (00737DC0): calls Scr_StartThreadFunctor1, BroLvl_mons1_SetupJeepDrones, BroLvl_mons1_Intro, the script interface's GScr_Unlink, the script interface's GScr_Delete, BroLvl_mons1_SetupJeepDrones, Scr_HashName ("play bg 2"), the script interface's Scr_QueueNotify, the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's Cvar_SetFloatValue ("r_zfar"), Scr_StartThreadFunctor1 (3 times), ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThreadFunctor1, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThreadFunctor1 (7 times), Scr_StartThread_ent_b_PROLOGUE, Scr_StartThreadFunctor1 (2 times) (notify hashes 0x44160000, 0x3E6872B0, 0x3E90624E, 0x3EBEF9DB, 0x2D315AF3); sets to 1 the byte +0x28 of an object it holds (the level object for a notify); threads of BroLvl_mons1_Truck1Driver, BroLvl_mons1_Truck2Driver, BroLvl_mons1_Truck3Driver, BroLvl_mons1_Event1P47s, BroScr_VehicleSetHealth_Jeep
void BroLvl_mons1_PlayBg2(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921FDCu);  // 00737DC0 mov eax, [0x00921FDC]
    ua = c.eax;
    Push(c, c.esi);  // 00737DC7 push esi
    if (ua != 0) {  // 00737DC8 jz 0x00737DCF
        c.ecx = c.eax + 0x4u;  // 00737DCA lea ecx, [eax+0x04]
        goto loc_00737DD1;  // 00737DCD jmp 0x00737DD1
    }
    c.ecx = 0u;  // 00737DCF xor ecx, ecx
loc_00737DD1:
    Push(c, c.ecx);  // 00737DD1 push ecx
    c.ecx = R32(c.ecx);  // 00737DD2 mov ecx, [ecx]
    c.eax = c.esp;  // 00737DD4 mov eax, esp
    Push(c, 0x6DA1F0u);  // 00737DD6 push 0x6DA1F0
    Push(c, 0x0u);  // 00737DDB push 0x00
    Push(c, 0x0u);  // 00737DDD push 0x00
    Push(c, 0x0u);  // 00737DDF push 0x00
    Push(c, 0x0u);  // 00737DE1 push 0x00
    W32(c.eax, c.ecx);  // 00737DE3 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00737DEA);  // 00737DE5 call 0x0011A910
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 00737DEA mov al, byte ptr [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00737DEE add esp, 0x18
    if ((c.eax & 0xFF) == 0) {  // 00737DF3 jnz 0x00737E26
        CallAt(c, 0x007073E0, 0x00737DFA);  // 00737DF5 call 0x007073E0
        CallAt(c, 0x00736AF0, 0x00737DFF);  // 00737DFA call 0x00736AF0
        c.edx = R32(0x921FFCu);  // 00737DFF mov edx, [0x00921FFC]
        Push(c, c.edx);  // 00737E05 push edx
        CallAt(c, R32(0x92250Cu), 0x00737E0C);  // 00737E06 call [0x0092250C]
        c.eax = R32(0x921FDCu);  // 00737E0C mov eax, [0x00921FDC]
        c.eax = R32(c.eax + 0xA84u);  // 00737E11 mov eax, [eax+0xA84]
        Push(c, c.eax);  // 00737E17 push eax
        CallAt(c, R32(0x922540u), 0x00737E1E);  // 00737E18 call [0x00922540]
        c.esp = c.esp + 0x8u;  // 00737E1E add esp, 0x08
        goto loc_00737FDF;  // 00737E21 jmp 0x00737FDF
    }
    CallAt(c, 0x007073E0, 0x00737E2B);  // 00737E26 call 0x007073E0
    c.eax = R32(0x921FDCu);  // 00737E2B mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00737E32 jz 0x00737E39
        c.esi = c.eax + 0x4u;  // 00737E34 lea esi, [eax+0x04]
        goto loc_00737E3B;  // 00737E37 jmp 0x00737E3B
    }
    c.esi = 0u;  // 00737E39 xor esi, esi
loc_00737E3B:
    c.ecx = c.esp + 0xCu;  // 00737E3B lea ecx, [esp+0x0C]
    Push(c, 0x81CEA8u);  // 00737E3F push 0x81CEA8
    Push(c, c.ecx);  // 00737E44 push ecx
    CallAt(c, 0x0011D890, 0x00737E4A);  // 00737E45 call 0x0011D890
    c.eax = R32(c.eax);  // 00737E4A mov eax, [eax]
    c.ecx = R32(c.esi);  // 00737E4C mov ecx, [esi]
    Push(c, c.eax);  // 00737E4E push eax
    Push(c, c.ecx);  // 00737E4F push ecx
    CallAt(c, R32(0x9221A4u), 0x00737E56);  // 00737E50 call [0x009221A4]
    c.edx = R32(0x921FDCu);  // 00737E56 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x8ACu);  // 00737E5C mov eax, [edx+0x8AC]
    c.ecx = c.eax;  // 00737E62 mov ecx, eax
    Push(c, c.ecx);  // 00737E64 push ecx
    Push(c, 0x44160000u);  // 00737E65 push 0x44160000
    W32(c.esp + 0x24u, c.eax);  // 00737E6A mov [esp+0x24], eax
    CallAt(c, R32(0x922A08u), 0x00737E74);  // 00737E6E call [0x00922A08]
    Push(c, 0x3E6872B0u);  // 00737E74 push 0x3E6872B0
    Push(c, 0x3E90624Eu);  // 00737E79 push 0x3E90624E
    Push(c, 0x3EBEF9DBu);  // 00737E7E push 0x3EBEF9DB
    CallAt(c, R32(0x922A10u), 0x00737E89);  // 00737E83 call [0x00922A10]
    c.edx = R32(0x921FDCu);  // 00737E89 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x8ACu);  // 00737E8F mov eax, [edx+0x8AC]
    c.ecx = c.eax;  // 00737E95 mov ecx, eax
    Push(c, c.ecx);  // 00737E97 push ecx
    Push(c, 0x83C34Cu);  // 00737E98 push 0x83C34C
    W32(c.esp + 0x38u, c.eax);  // 00737E9D mov [esp+0x38], eax
    CallAt(c, R32(0x9222ECu), 0x00737EA7);  // 00737EA1 call [0x009222EC]
    c.eax = R32(0x921FDCu);  // 00737EA7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x2Cu;  // 00737EAC add esp, 0x2C
    if (c.eax != 0) {  // 00737EB1 jz 0x00737EB8
        c.ecx = c.eax + 0x4u;  // 00737EB3 lea ecx, [eax+0x04]
        goto loc_00737EBA;  // 00737EB6 jmp 0x00737EBA
    }
    c.ecx = 0u;  // 00737EB8 xor ecx, ecx
loc_00737EBA:
    c.edx = R32(c.ecx);  // 00737EBA mov edx, [ecx]
    Push(c, c.ecx);  // 00737EBC push ecx
    c.eax = c.esp;  // 00737EBD mov eax, esp
    Push(c, 0x71B960u);  // 00737EBF push 0x71B960
    Push(c, 0x0u);  // 00737EC4 push 0x00
    Push(c, 0x0u);  // 00737EC6 push 0x00
    Push(c, 0x0u);  // 00737EC8 push 0x00
    Push(c, 0x0u);  // 00737ECA push 0x00
    W32(c.eax, c.edx);  // 00737ECC mov [eax], edx
    CallAt(c, 0x0011A910, 0x00737ED3);  // 00737ECE call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00737ED3 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00737ED8 add esp, 0x18
    if (c.eax != 0) {  // 00737EDD jz 0x00737EE4
        c.ecx = c.eax + 0x4u;  // 00737EDF lea ecx, [eax+0x04]
        goto loc_00737EE6;  // 00737EE2 jmp 0x00737EE6
    }
    c.ecx = 0u;  // 00737EE4 xor ecx, ecx
loc_00737EE6:
    Push(c, c.ecx);  // 00737EE6 push ecx
    c.ecx = R32(c.ecx);  // 00737EE7 mov ecx, [ecx]
    c.eax = c.esp;  // 00737EE9 mov eax, esp
    Push(c, 0x71BDD0u);  // 00737EEB push 0x71BDD0
    Push(c, 0x0u);  // 00737EF0 push 0x00
    Push(c, 0x0u);  // 00737EF2 push 0x00
    Push(c, 0x0u);  // 00737EF4 push 0x00
    Push(c, 0x0u);  // 00737EF6 push 0x00
    W32(c.eax, c.ecx);  // 00737EF8 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00737EFF);  // 00737EFA call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00737EFF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00737F04 add esp, 0x18
    if (c.eax != 0) {  // 00737F09 jz 0x00737F10
        c.ecx = c.eax + 0x4u;  // 00737F0B lea ecx, [eax+0x04]
        goto loc_00737F12;  // 00737F0E jmp 0x00737F12
    }
    c.ecx = 0u;  // 00737F10 xor ecx, ecx
loc_00737F12:
    c.edx = R32(c.ecx);  // 00737F12 mov edx, [ecx]
    Push(c, c.ecx);  // 00737F14 push ecx
    c.eax = c.esp;  // 00737F15 mov eax, esp
    Push(c, 0x71C300u);  // 00737F17 push 0x71C300
    Push(c, 0x0u);  // 00737F1C push 0x00
    Push(c, 0x0u);  // 00737F1E push 0x00
    Push(c, 0x0u);  // 00737F20 push 0x00
    Push(c, 0x0u);  // 00737F22 push 0x00
    W32(c.eax, c.edx);  // 00737F24 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00737F2B);  // 00737F26 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00737F2B mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 00737F30 mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 00737F36 push eax
    CallAt(c, 0x0011DB20, 0x00737F3C);  // 00737F37 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 00737F3C add esp, 0x1C
    if (c.eax == 0) {  // 00737F41 jnz 0x00737F48
        c.eax = 0x922E94u;  // 00737F43 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00737F48 push 0x2D315AF3
    c.ecx = c.eax;  // 00737F4D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00737F54);  // 00737F4F call 0x0045CD50
    c.esi = c.eax;  // 00737F54 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00737F56 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00737F5B jnbe 0x00737F68
        Push(c, 0x4u);  // 00737F5D push 0x04
        Push(c, 0x1u);  // 00737F5F push 0x01
        c.ecx = c.esi;  // 00737F61 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00737F68);  // 00737F63 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00737F68 mov esi, [esi]
    Push(c, c.ecx);  // 00737F6A push ecx
    c.ecx = R32(c.esi);  // 00737F6B mov ecx, [esi]
    c.eax = c.esp;  // 00737F6D mov eax, esp
    Push(c, 0x6DA7A0u);  // 00737F6F push 0x6DA7A0
    Push(c, 0x0u);  // 00737F74 push 0x00
    Push(c, 0x0u);  // 00737F76 push 0x00
    Push(c, 0x0u);  // 00737F78 push 0x00
    Push(c, 0x0u);  // 00737F7A push 0x00
    W32(c.eax, c.ecx);  // 00737F7C mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00737F83);  // 00737F7E call 0x0011A910
    c.edx = R32(0x921FDCu);  // 00737F83 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 00737F89 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 00737F8F push eax
    CallAt(c, 0x0011DB20, 0x00737F95);  // 00737F90 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 00737F95 add esp, 0x1C
    if (c.eax == 0) {  // 00737F9A jnz 0x00737FA1
        c.eax = 0x922E94u;  // 00737F9C mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00737FA1 push 0x2D315AF3
    c.ecx = c.eax;  // 00737FA6 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00737FAD);  // 00737FA8 call 0x0045CD50
    c.esi = c.eax;  // 00737FAD mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00737FAF mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00737FB4 jnbe 0x00737FC1
        Push(c, 0x4u);  // 00737FB6 push 0x04
        Push(c, 0x1u);  // 00737FB8 push 0x01
        c.ecx = c.esi;  // 00737FBA mov ecx, esi
        CallAt(c, 0x00015A90, 0x00737FC1);  // 00737FBC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00737FC1 mov esi, [esi]
    Push(c, c.ecx);  // 00737FC3 push ecx
    c.ecx = R32(c.esi);  // 00737FC4 mov ecx, [esi]
    c.eax = c.esp;  // 00737FC6 mov eax, esp
    Push(c, 0x6DA7A0u);  // 00737FC8 push 0x6DA7A0
    Push(c, 0x0u);  // 00737FCD push 0x00
    Push(c, 0x0u);  // 00737FCF push 0x00
    Push(c, 0x0u);  // 00737FD1 push 0x00
    Push(c, 0x0u);  // 00737FD3 push 0x00
    W32(c.eax, c.ecx);  // 00737FD5 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00737FDC);  // 00737FD7 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00737FDC add esp, 0x18
loc_00737FDF:
    c.eax = R32(0x921FDCu);  // 00737FDF mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00737FE6 jz 0x00737FED
        c.ecx = c.eax + 0x4u;  // 00737FE8 lea ecx, [eax+0x04]
        goto loc_00737FEF;  // 00737FEB jmp 0x00737FEF
    }
    c.ecx = 0u;  // 00737FED xor ecx, ecx
loc_00737FEF:
    c.edx = R32(c.ecx);  // 00737FEF mov edx, [ecx]
    Push(c, c.ecx);  // 00737FF1 push ecx
    c.eax = c.esp;  // 00737FF2 mov eax, esp
    Push(c, 0x6FE240u);  // 00737FF4 push 0x6FE240
    Push(c, 0x0u);  // 00737FF9 push 0x00
    Push(c, 0x0u);  // 00737FFB push 0x00
    Push(c, 0x0u);  // 00737FFD push 0x00
    Push(c, 0x0u);  // 00737FFF push 0x00
    W32(c.eax, c.edx);  // 00738001 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00738008);  // 00738003 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00738008 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0073800D add esp, 0x18
    if (c.eax != 0) {  // 00738012 jz 0x00738019
        c.ecx = c.eax + 0x4u;  // 00738014 lea ecx, [eax+0x04]
        goto loc_0073801B;  // 00738017 jmp 0x0073801B
    }
    c.ecx = 0u;  // 00738019 xor ecx, ecx
loc_0073801B:
    Push(c, c.ecx);  // 0073801B push ecx
    c.ecx = R32(c.ecx);  // 0073801C mov ecx, [ecx]
    c.eax = c.esp;  // 0073801E mov eax, esp
    Push(c, 0x6F60D0u);  // 00738020 push 0x6F60D0
    Push(c, 0x0u);  // 00738025 push 0x00
    Push(c, 0x0u);  // 00738027 push 0x00
    Push(c, 0x0u);  // 00738029 push 0x00
    Push(c, 0x0u);  // 0073802B push 0x00
    W32(c.eax, c.ecx);  // 0073802D mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00738034);  // 0073802F call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00738034 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00738039 add esp, 0x18
    if (c.eax != 0) {  // 0073803E jz 0x00738045
        c.ecx = c.eax + 0x4u;  // 00738040 lea ecx, [eax+0x04]
        goto loc_00738047;  // 00738043 jmp 0x00738047
    }
    c.ecx = 0u;  // 00738045 xor ecx, ecx
loc_00738047:
    c.edx = R32(c.ecx);  // 00738047 mov edx, [ecx]
    Push(c, c.ecx);  // 00738049 push ecx
    c.eax = c.esp;  // 0073804A mov eax, esp
    Push(c, 0x6FE9D0u);  // 0073804C push 0x6FE9D0
    Push(c, 0x0u);  // 00738051 push 0x00
    Push(c, 0x0u);  // 00738053 push 0x00
    Push(c, 0x0u);  // 00738055 push 0x00
    Push(c, 0x0u);  // 00738057 push 0x00
    W32(c.eax, c.edx);  // 00738059 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00738060);  // 0073805B call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00738060 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00738065 add esp, 0x18
    if (c.eax != 0) {  // 0073806A jz 0x00738071
        c.ecx = c.eax + 0x4u;  // 0073806C lea ecx, [eax+0x04]
        goto loc_00738073;  // 0073806F jmp 0x00738073
    }
    c.ecx = 0u;  // 00738071 xor ecx, ecx
loc_00738073:
    Push(c, c.ecx);  // 00738073 push ecx
    c.ecx = R32(c.ecx);  // 00738074 mov ecx, [ecx]
    c.eax = c.esp;  // 00738076 mov eax, esp
    Push(c, 0x6FEFD0u);  // 00738078 push 0x6FEFD0
    Push(c, 0x0u);  // 0073807D push 0x00
    Push(c, 0x0u);  // 0073807F push 0x00
    Push(c, 0x0u);  // 00738081 push 0x00
    Push(c, 0x0u);  // 00738083 push 0x00
    W32(c.eax, c.ecx);  // 00738085 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0073808C);  // 00738087 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0073808C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00738091 add esp, 0x18
    if (c.eax != 0) {  // 00738096 jz 0x0073809D
        c.ecx = c.eax + 0x4u;  // 00738098 lea ecx, [eax+0x04]
        goto loc_0073809F;  // 0073809B jmp 0x0073809F
    }
    c.ecx = 0u;  // 0073809D xor ecx, ecx
loc_0073809F:
    c.edx = R32(c.ecx);  // 0073809F mov edx, [ecx]
    Push(c, c.ecx);  // 007380A1 push ecx
    c.eax = c.esp;  // 007380A2 mov eax, esp
    Push(c, 0x6F6500u);  // 007380A4 push 0x6F6500
    Push(c, 0x0u);  // 007380A9 push 0x00
    Push(c, 0x0u);  // 007380AB push 0x00
    Push(c, 0x0u);  // 007380AD push 0x00
    Push(c, 0x0u);  // 007380AF push 0x00
    W32(c.eax, c.edx);  // 007380B1 mov [eax], edx
    CallAt(c, 0x0011A910, 0x007380B8);  // 007380B3 call 0x0011A910
    c.ecx = R32(0x921FDCu);  // 007380B8 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9CCu);  // 007380BE mov edx, [ecx+0x9CC]
    c.esp = c.esp + 0x14u;  // 007380C4 add esp, 0x14
    c.eax = c.esp;  // 007380C7 mov eax, esp
    Push(c, 0x154020u);  // 007380C9 push 0x154020
    Push(c, 0x0u);  // 007380CE push 0x00
    Push(c, 0x0u);  // 007380D0 push 0x00
    Push(c, 0x0u);  // 007380D2 push 0x00
    Push(c, 0x0u);  // 007380D4 push 0x00
    W32(c.eax, c.edx);  // 007380D6 mov [eax], edx
    CallAt(c, 0x0011A910, 0x007380DD);  // 007380D8 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 007380DD mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007380E2 add esp, 0x18
    if (c.eax != 0) {  // 007380E7 jz 0x007380EE
        c.ecx = c.eax + 0x4u;  // 007380E9 lea ecx, [eax+0x04]
        goto loc_007380F0;  // 007380EC jmp 0x007380F0
    }
    c.ecx = 0u;  // 007380EE xor ecx, ecx
loc_007380F0:
    c.eax = c.esp + 0xCu;  // 007380F0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007380F4 push eax
    Push(c, c.ecx);  // 007380F5 push ecx
    c.ecx = R32(c.ecx);  // 007380F6 mov ecx, [ecx]
    c.eax = c.esp;  // 007380F8 mov eax, esp
    Push(c, 0x6DF620u);  // 007380FA push 0x6DF620
    Push(c, 0x0u);  // 007380FF push 0x00
    Push(c, 0x0u);  // 00738101 push 0x00
    Push(c, 0x0u);  // 00738103 push 0x00
    Push(c, 0x0u);  // 00738105 push 0x00
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00738107 mov byte ptr [esp+0x28], 0x01
    W32(c.eax, c.ecx);  // 0073810C mov [eax], ecx
    CallAt(c, 0x0045B810, 0x00738113);  // 0073810E call 0x0045B810
    c.eax = R32(0x921FDCu);  // 00738113 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 00738118 add esp, 0x1C
    if (c.eax != 0) {  // 0073811D jz 0x00738124
        c.ecx = c.eax + 0x4u;  // 0073811F lea ecx, [eax+0x04]
        goto loc_00738126;  // 00738122 jmp 0x00738126
    }
    c.ecx = 0u;  // 00738124 xor ecx, ecx
loc_00738126:
    c.edx = R32(c.ecx);  // 00738126 mov edx, [ecx]
    Push(c, c.ecx);  // 00738128 push ecx
    c.eax = c.esp;  // 00738129 mov eax, esp
    Push(c, 0x6E1790u);  // 0073812B push 0x6E1790
    Push(c, 0x0u);  // 00738130 push 0x00
    Push(c, 0x0u);  // 00738132 push 0x00
    Push(c, 0x0u);  // 00738134 push 0x00
    Push(c, 0x0u);  // 00738136 push 0x00
    W32(c.eax, c.edx);  // 00738138 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0073813F);  // 0073813A call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0073813F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00738144 add esp, 0x18
    if (c.eax != 0) {  // 00738149 jz 0x00738150
        c.eax = c.eax + 0x4u;  // 0073814B add eax, 0x04
        goto loc_00738152;  // 0073814E jmp 0x00738152
    }
    c.eax = 0u;  // 00738150 xor eax, eax
loc_00738152:
    c.eax = R32(c.eax);  // 00738152 mov eax, [eax]
    Push(c, c.ecx);  // 00738154 push ecx
    c.ecx = c.esp;  // 00738155 mov ecx, esp
    Push(c, 0x736710u);  // 00738157 push 0x736710
    Push(c, 0x0u);  // 0073815C push 0x00
    Push(c, 0x0u);  // 0073815E push 0x00
    Push(c, 0x0u);  // 00738160 push 0x00
    Push(c, 0x0u);  // 00738162 push 0x00
    W32(c.ecx, c.eax);  // 00738164 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0073816B);  // 00738166 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0073816B add esp, 0x18
    c.esi = Pop(c);  // 0073816E pop esi
    return Ret(c);  // 0073816F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D50E0) { decomp::BroLvl_mons1_PlaySoundWithNotify_WaitTill_MON_E11L01_HAW_SoundsLike(ctx); }
DECOMP_FUNC(006EC050) { decomp::BroLvl_mons1_AlternatePath(ctx); }
DECOMP_FUNC(006F0030) { decomp::BroLvl_mons1_TruckPassengers5To9(ctx); }
DECOMP_FUNC(006F1900) { decomp::BroLvl_mons1_IsAlive_Wait(ctx); }
DECOMP_FUNC(006F6F40) { decomp::BroLvl_mons1_StukaBridgeBomb(ctx); }
DECOMP_FUNC(006FAB50) { decomp::BroLvl_mons1_Event4Mortars(ctx); }
DECOMP_FUNC(00705589) { decomp::BroLvl_mons1_Wait_G_CreateCodNote_end_mons(ctx); }
DECOMP_FUNC(00706E50) { decomp::BroLvl_mons1_DroneMoveForward(ctx); }
DECOMP_FUNC(0071A610) { decomp::BroLvl_mons1_Event11BarnBriefing(ctx); }
DECOMP_FUNC(0071C300) { decomp::BroLvl_mons1_Truck3Driver(ctx); }
DECOMP_FUNC(0071E9E0) { decomp::BroLvl_mons1_AttachSSDriver(ctx); }
DECOMP_FUNC(00720E60) { decomp::BroLvl_mons1_Event11HawkinsGateKick(ctx); }
DECOMP_FUNC(0072718A) { decomp::BroLvl_mons1_Wait_GetTime_event9_axis_group2(ctx); }
DECOMP_FUNC(00727FC0) { decomp::BroLvl_mons1_Event9Orchard(ctx); }
DECOMP_FUNC(00729510) { decomp::BroLvl_mons1_FindZones_ScrIface_Alloc_targetname(ctx); }
DECOMP_FUNC(00729B90) { decomp::BroLvl_mons1_Event9WarpToNode(ctx); }
DECOMP_FUNC(0072B59D) { decomp::BroLvl_mons1_Wait_StopManagerEnts_event6_mill_wave3(ctx); }
DECOMP_FUNC(00731400) { decomp::BroLvl_mons1_Event5Battle1(ctx); }
DECOMP_FUNC(00737DC0) { decomp::BroLvl_mons1_PlayBg2(ctx); }
