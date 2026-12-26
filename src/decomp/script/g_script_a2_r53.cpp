// script / g_script, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// BroScr_MgUserGoToNode (001BE170): (a machine gun, its node) script thread: finds a free AI for the gun near its node, sends him there (BroScr_GoToBalconyNode), and picks another when 'get new user' is notified
void BroScr_MgUserGoToNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001BE170 push 0xFFFFFFFF
    Push(c, 0x37125Bu);  // 001BE172 push 0x37125B
    c.eax = R32(c.fs_base);  // 001BE177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001BE17D push eax
    W32(c.fs_base, c.esp);  // 001BE17E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 001BE185 sub esp, 0x4C
    Push(c, c.ebx);  // 001BE188 push ebx
    Push(c, c.ebp);  // 001BE189 push ebp
    Push(c, c.esi);  // 001BE18A push esi
    Push(c, c.edi);  // 001BE18B push edi
    Push(c, c.ecx);  // 001BE18C push ecx
    c.ebp = 0u;  // 001BE18D xor ebp, ebp
    W32(c.esp + 0x18u, c.ebp);  // 001BE18F mov [esp+0x18], ebp
    c.esi = R32(c.esp + 0x70u);  // 001BE193 mov esi, [esp+0x70]
    c.eax = c.esp;  // 001BE197 mov eax, esp
    W32(c.eax, c.esi);  // 001BE199 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001BE19B lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001BE19F mov [esp+0x28], esp
    Push(c, c.eax);  // 001BE1A3 push eax
    CallAt(c, 0x00196360, 0x001BE1A9);  // 001BE1A4 call 0x00196360
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001BE1A9 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001BE1AB add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 001BE1B0 jnz 0x001BE1EA
        Push(c, c.esi);  // 001BE1B2 push esi
        CallAt(c, 0x0011DB20, 0x001BE1B8);  // 001BE1B3 call 0x0011DB20
        c.esi = c.eax;  // 001BE1B8 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001BE1BA add esp, 0x04
        if (c.esi == c.ebp) {  // 001BE1BF jnz 0x001BE1C6
            c.esi = 0x922E94u;  // 001BE1C1 mov esi, 0x922E94
        }
        Push(c, 0x7B1E85BAu);  // 001BE1C6 push 0x7B1E85BA
        c.ecx = c.esi;  // 001BE1CB mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001BE1D2);  // 001BE1CD call 0x0011DB70
        if (c.eax == c.ebp) {  // 001BE1D4 jnz 0x001BE1E8
            c.eax = R32(0x922EC0u);  // 001BE1D6 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001BE1DB push eax
            Push(c, 0x7B1E85BAu);  // 001BE1DC push 0x7B1E85BA
            c.ecx = c.esi;  // 001BE1E1 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001BE1E8);  // 001BE1E3 call 0x0011EA10
        }
        W32(c.eax, c.ebp);  // 001BE1E8 mov [eax], ebp
    }
    c.ecx = c.esp + 0x1Cu;  // 001BE1EA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001BE1EE push ecx
    c.ecx = c.esp + 0x70u;  // 001BE1EF lea ecx, [esp+0x70]
    CallAt(c, 0x00119EF0, 0x001BE1F8);  // 001BE1F3 call 0x00119EF0
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x1Cu;  // 001BE1FA lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 001BE1FE setz bl
    CallAt(c, 0x0011D640, 0x001BE206);  // 001BE201 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_001BE64D;  // 001BE208 jnz 0x001BE64D
    Push(c, 0x833AD0u);  // 001BE20E push 0x833AD0
    c.ecx = c.esp + 0x20u;  // 001BE213 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001BE21C);  // 001BE217 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 001BE21C lea edx, [esp+0x20]
    Push(c, c.edx);  // 001BE220 push edx
    c.ecx = c.esp + 0x70u;  // 001BE221 lea ecx, [esp+0x70]
    W32(c.esp + 0x68u, c.ebp);  // 001BE225 mov [esp+0x68], ebp
    CallAt(c, 0x00119EF0, 0x001BE22E);  // 001BE229 call 0x00119EF0
    Push(c, c.ebp);  // 001BE22E push ebp
    Push(c, c.ebp);  // 001BE22F push ebp
    c.ecx = c.esp + 0x24u;  // 001BE230 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001BE234 push ecx
    Push(c, c.eax);  // 001BE235 push eax
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 001BE236 mov byte ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221CCu), 0x001BE241);  // 001BE23B call [0x009221CC]
    c.edi = c.eax;  // 001BE241 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001BE243 add esp, 0x10
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.edi);  // 001BE249 mov [esp+0x18], edi
    if (ua == ub) {  // 001BE24D jnz 0x001BE255
        W32(c.esp + 0x18u, c.ebp);  // 001BE24F mov [esp+0x18], ebp
        c.edi = c.ebp;  // 001BE253 mov edi, ebp
    }
    c.ecx = c.esp + 0x20u;  // 001BE255 lea ecx, [esp+0x20]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 001BE259 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x001BE263);  // 001BE25E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 001BE263 lea ecx, [esp+0x1C]
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 001BE267 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001BE274);  // 001BE26F call 0x0011D640
    if (c.edi == c.ebp) goto loc_001BE64D;  // 001BE276 jz 0x001BE64D
    if (c.edi == 0xFFFFFFFFu) goto loc_001BE64D;  // 001BE27F jz 0x001BE64D
    c.edx = c.esp + 0x13u;  // 001BE285 lea edx, [esp+0x13]
    Push(c, c.edi);  // 001BE289 push edi
    Push(c, c.edx);  // 001BE28A push edx
    CallAt(c, 0x00198BA0, 0x001BE290);  // 001BE28B call 0x00198BA0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001BE290 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001BE292 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001BE64D;  // 001BE297 jz 0x001BE64D
    Push(c, 0xEC070BE6u);  // 001BE29D push 0xEC070BE6
    Push(c, c.edi);  // 001BE2A2 push edi
    CallAt(c, R32(0x922960u), 0x001BE2A9);  // 001BE2A3 call [0x00922960]
    c.ecx = R32(c.esp + 0x74u);  // 001BE2A9 mov ecx, [esp+0x74]
    c.esp = c.esp + 0x4u;  // 001BE2AD add esp, 0x04
    c.esi = c.eax;  // 001BE2B0 mov esi, eax
    c.eax = c.esp;  // 001BE2B2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001BE2B4 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 001BE2B8 mov [eax], ecx
    CallAt(c, 0x00198530, 0x001BE2BF);  // 001BE2BA call 0x00198530
    W32(c.eax, c.esi);  // 001BE2BF mov [eax], esi
    c.esp = c.esp + 0x4u;  // 001BE2C1 add esp, 0x04
    W32(c.esp + 0x1Cu, 0x1u);  // 001BE2C4 mov dword ptr [esp+0x1C], 0x01
    W32(c.esp + 0x38u, c.ebp);  // 001BE2CC mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 001BE2D0 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 001BE2D4 mov [esp+0x40], ebp
    W32(c.esp + 0x64u, 0x2u);  // 001BE2D8 mov dword ptr [esp+0x64], 0x02
    W32(c.esp + 0x44u, c.ebp);  // 001BE2E0 mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 001BE2E4 mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 001BE2E8 mov [esp+0x4C], ebp
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 001BE2EC mov byte ptr [esp+0x64], 0x03
loc_001BE2F1:
    if (R32(c.esp + 0x1Cu) == c.ebp) goto loc_001BE395;  // 001BE2F5 jz 0x001BE395
    c.edx = c.esp + 0x20u;  // 001BE2FB lea edx, [esp+0x20]
    Push(c, c.edx);  // 001BE2FF push edx
    c.ecx = c.esp + 0x1Cu;  // 001BE300 lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.ebp);  // 001BE304 mov [esp+0x20], ebp
    CallAt(c, 0x0011CD30, 0x001BE30D);  // 001BE308 call 0x0011CD30
    c.edx = R32(c.esp + 0x14u);  // 001BE30D mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 001BE311 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 001BE313 or edx, 0x01
    ua = c.ecx; ub = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 001BE318 mov byte ptr [esp+0x64], 0x04
    W32(c.esp + 0x14u, c.edx);  // 001BE31D mov [esp+0x14], edx
    if (ua != ub) goto loc_001BE342;  // 001BE321 jnz 0x001BE342
    Push(c, c.ecx);  // 001BE323 push ecx
    c.ecx = R32(c.esp + 0x70u);  // 001BE324 mov ecx, [esp+0x70]
    c.eax = c.esp;  // 001BE328 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001BE32A mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 001BE32E mov [eax], ecx
    CallAt(c, 0x00196320, 0x001BE335);  // 001BE330 call 0x00196320
    c.ecx = R32(c.eax);  // 001BE335 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001BE337 add esp, 0x04
    if (c.ecx != c.ebp) goto loc_001BE342;  // 001BE33C jnz 0x001BE342
    SetLow8(c.ebx, 0u);  // 001BE33E xor bl, bl
    goto loc_001BE344;  // 001BE340 jmp 0x001BE344
loc_001BE342:
    SetLow8(c.ebx, 0x1u);  // 001BE342 mov bl, 0x01
loc_001BE344:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x64u, 0x3u);  // 001BE349 mov dword ptr [esp+0x64], 0x03
    if ((ua & ub) != 0) {  // 001BE351 jz 0x001BE367
        c.eax = R32(c.esp + 0x14u);  // 001BE353 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001BE357 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x20u;  // 001BE35A lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 001BE35E mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001BE367);  // 001BE362 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001BE395;  // 001BE369 jz 0x001BE395
    c.edx = c.esp + 0x2Cu;  // 001BE36B lea edx, [esp+0x2C]
    Push(c, 0x7FFF6Cu);  // 001BE36F push 0x7FFF6C
    Push(c, c.edx);  // 001BE374 push edx
    CallAt(c, 0x0011D890, 0x001BE37A);  // 001BE375 call 0x0011D890
    c.eax = R32(c.eax);  // 001BE37A mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001BE37C add esp, 0x08
    Push(c, c.eax);  // 001BE37F push eax
    Push(c, c.ecx);  // 001BE380 push ecx
    c.ecx = R32(c.esp + 0x74u);  // 001BE381 mov ecx, [esp+0x74]
    c.eax = c.esp;  // 001BE385 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001BE387 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 001BE38B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x001BE392);  // 001BE38D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001BE392 add esp, 0x08
loc_001BE395:
    c.edx = c.esp + 0x38u;  // 001BE395 lea edx, [esp+0x38]
    Push(c, c.edx);  // 001BE399 push edx
    CallAt(c, R32(0x9223D4u), 0x001BE3A0);  // 001BE39A call [0x009223D4]
    c.ecx = R32(c.esp + 0x44u);  // 001BE3A0 mov ecx, [esp+0x44]
    c.eax = 0u;  // 001BE3A4 xor eax, eax
    c.esp = c.esp + 0x4u;  // 001BE3A6 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 001BE3AB setnle al
    if (c.eax == c.ebp) goto loc_001BE56B;  // 001BE3B0 jz 0x001BE56B
    c.edi = 0x1u;  // 001BE3B6 mov edi, 0x01
    goto loc_001BE3C0;  // 001BE3BB jmp 0x001BE3C0
loc_001BE3C0:
    c.ebx = c.edi - 0x1u;  // 001BE3C0 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 001BE3C5 jnb 0x001BE3CF
        c.eax = R32(c.esp + 0x38u);  // 001BE3C7 mov eax, [esp+0x38]
        c.eax = c.eax + c.ebp;  // 001BE3CB add eax, ebp
        goto loc_001BE3E4;  // 001BE3CD jmp 0x001BE3E4
    }
    c.ecx = c.edi + 0x3u;  // 001BE3CF lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001BE3D2 push ecx
    Push(c, c.edi);  // 001BE3D3 push edi
    c.ecx = c.esp + 0x40u;  // 001BE3D4 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x001BE3DD);  // 001BE3D8 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 001BE3DD mov edx, [esp+0x38]
    c.eax = c.edx + c.ebp * 1;  // 001BE3E1 lea eax, [edx+ebp*1]
loc_001BE3E4:
    c.eax = R32(c.eax);  // 001BE3E4 mov eax, [eax]
    Push(c, c.eax);  // 001BE3E6 push eax
    CallAt(c, 0x0011DB20, 0x001BE3EC);  // 001BE3E7 call 0x0011DB20
    c.esi = c.eax;  // 001BE3EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BE3EE add esp, 0x04
    if (c.esi == 0) {  // 001BE3F3 jnz 0x001BE3FA
        c.esi = 0x922E94u;  // 001BE3F5 mov esi, 0x922E94
    }
    Push(c, 0xA287DC52u);  // 001BE3FA push 0xA287DC52
    c.ecx = c.esi;  // 001BE3FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BE406);  // 001BE401 call 0x0011DB70
    if (c.eax == 0) {  // 001BE408 jnz 0x001BE424
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001BE40A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.eax & 0xFF)));  // 001BE40F mov byte ptr [esp+0x24], al
        c.ecx = R32(c.esp + 0x24u);  // 001BE413 mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 001BE417 push ecx
        Push(c, 0xA287DC52u);  // 001BE418 push 0xA287DC52
        c.ecx = c.esi;  // 001BE41D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BE424);  // 001BE41F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_001BE518;  // 001BE427 jnz 0x001BE518
    if (c.ebx < R32(c.esp + 0x40u)) {  // 001BE431 jnb 0x001BE43C
        c.edx = R32(c.esp + 0x38u);  // 001BE433 mov edx, [esp+0x38]
        c.eax = c.edx + c.ebp * 1;  // 001BE437 lea eax, [edx+ebp*1]
        goto loc_001BE451;  // 001BE43A jmp 0x001BE451
    }
    c.eax = c.edi + 0x3u;  // 001BE43C lea eax, [edi+0x03]
    Push(c, c.eax);  // 001BE43F push eax
    Push(c, c.edi);  // 001BE440 push edi
    c.ecx = c.esp + 0x40u;  // 001BE441 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x001BE44A);  // 001BE445 call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 001BE44A mov ecx, [esp+0x38]
    c.eax = c.ecx + c.ebp * 1;  // 001BE44E lea eax, [ecx+ebp*1]
loc_001BE451:
    c.edx = R32(c.eax);  // 001BE451 mov edx, [eax]
    Push(c, c.ecx);  // 001BE453 push ecx
    c.ecx = c.esp;  // 001BE454 mov ecx, esp
    c.eax = c.esp + 0x17u;  // 001BE456 lea eax, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 001BE45A mov [esp+0x2C], esp
    Push(c, c.eax);  // 001BE45E push eax
    W32(c.ecx, c.edx);  // 001BE45F mov [ecx], edx
    CallAt(c, 0x00198570, 0x001BE466);  // 001BE461 call 0x00198570
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001BE466 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001BE468 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001BE518;  // 001BE46D jz 0x001BE518
    c.ecx = R32(c.esp + 0x6Cu);  // 001BE473 mov ecx, [esp+0x6C]
    Push(c, c.ecx);  // 001BE477 push ecx
    CallAt(c, 0x0011DB20, 0x001BE47D);  // 001BE478 call 0x0011DB20
    c.esi = c.eax;  // 001BE47D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BE47F add esp, 0x04
    if (c.esi == 0) {  // 001BE484 jnz 0x001BE48B
        c.esi = 0x922E94u;  // 001BE486 mov esi, 0x922E94
    }
    Push(c, 0xEC070BE6u);  // 001BE48B push 0xEC070BE6
    c.ecx = c.esi;  // 001BE490 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BE497);  // 001BE492 call 0x0011DB70
    c.ebx = c.eax;  // 001BE497 mov ebx, eax
    if (c.ebx == 0) {  // 001BE49B jnz 0x001BE4B1
        c.eax = R32(0x922EC0u);  // 001BE49D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BE4A2 push eax
        Push(c, 0xEC070BE6u);  // 001BE4A3 push 0xEC070BE6
        c.ecx = c.esi;  // 001BE4A8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BE4AF);  // 001BE4AA call 0x0011EA10
        c.ebx = c.eax;  // 001BE4AF mov ebx, eax
    }
    c.ecx = R32(c.esp + 0x40u);  // 001BE4B1 mov ecx, [esp+0x40]
    c.eax = c.edi - 0x1u;  // 001BE4B5 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 001BE4BA jnb 0x001BE4C5
        c.edx = R32(c.esp + 0x38u);  // 001BE4BC mov edx, [esp+0x38]
        c.eax = c.edx + c.ebp * 1;  // 001BE4C0 lea eax, [edx+ebp*1]
        goto loc_001BE4DA;  // 001BE4C3 jmp 0x001BE4DA
    }
    c.eax = c.edi + 0x3u;  // 001BE4C5 lea eax, [edi+0x03]
    Push(c, c.eax);  // 001BE4C8 push eax
    Push(c, c.edi);  // 001BE4C9 push edi
    c.ecx = c.esp + 0x40u;  // 001BE4CA lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x001BE4D3);  // 001BE4CE call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 001BE4D3 mov ecx, [esp+0x38]
    c.eax = c.ecx + c.ebp * 1;  // 001BE4D7 lea eax, [ecx+ebp*1]
loc_001BE4DA:
    c.eax = R32(c.eax);  // 001BE4DA mov eax, [eax]
    Push(c, c.eax);  // 001BE4DC push eax
    CallAt(c, 0x0011DB20, 0x001BE4E2);  // 001BE4DD call 0x0011DB20
    c.esi = c.eax;  // 001BE4E2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BE4E4 add esp, 0x04
    if (c.esi == 0) {  // 001BE4E9 jnz 0x001BE4F0
        c.esi = 0x922E94u;  // 001BE4EB mov esi, 0x922E94
    }
    Push(c, 0xEC070BE6u);  // 001BE4F0 push 0xEC070BE6
    c.ecx = c.esi;  // 001BE4F5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BE4FC);  // 001BE4F7 call 0x0011DB70
    if (c.eax == 0) {  // 001BE4FE jnz 0x001BE512
        c.eax = R32(0x922EC0u);  // 001BE500 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BE505 push eax
        Push(c, 0xEC070BE6u);  // 001BE506 push 0xEC070BE6
        c.ecx = c.esi;  // 001BE50B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BE512);  // 001BE50D call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001BE512 mov ecx, [ebx]
    if (R32(c.eax) == c.ecx) goto loc_001BE54B;  // 001BE516 jz 0x001BE54B
loc_001BE518:
    c.ecx = R32(c.esp + 0x40u);  // 001BE518 mov ecx, [esp+0x40]
    c.eax = c.edi - 0x1u;  // 001BE51C lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 001BE521 jnb 0x001BE52C
        c.edx = R32(c.esp + 0x38u);  // 001BE523 mov edx, [esp+0x38]
        c.eax = c.edx + c.ebp * 1;  // 001BE527 lea eax, [edx+ebp*1]
        goto loc_001BE541;  // 001BE52A jmp 0x001BE541
    }
    c.eax = c.edi + 0x3u;  // 001BE52C lea eax, [edi+0x03]
    Push(c, c.eax);  // 001BE52F push eax
    Push(c, c.edi);  // 001BE530 push edi
    c.ecx = c.esp + 0x40u;  // 001BE531 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x001BE53A);  // 001BE535 call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 001BE53A mov ecx, [esp+0x38]
    c.eax = c.ecx + c.ebp * 1;  // 001BE53E lea eax, [ecx+ebp*1]
loc_001BE541:
    Push(c, c.eax);  // 001BE541 push eax
    c.ecx = c.esp + 0x48u;  // 001BE542 lea ecx, [esp+0x48]
    CallAt(c, 0x00015B50, 0x001BE54B);  // 001BE546 call 0x00015B50
loc_001BE54B:
    c.ecx = R32(c.esp + 0x40u);  // 001BE54B mov ecx, [esp+0x40]
    c.edi = c.edi + 1u;  // 001BE54F inc edi
    c.eax = 0u;  // 001BE550 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 001BE552 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 001BE555 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001BE55A setl al
    if (c.eax != 0) goto loc_001BE3C0;  // 001BE55F jnz 0x001BE3C0
    c.edi = R32(c.esp + 0x18u);  // 001BE565 mov edi, [esp+0x18]
    c.ebp = 0u;  // 001BE569 xor ebp, ebp
loc_001BE56B:
    c.eax = c.esp + 0x44u;  // 001BE56B lea eax, [esp+0x44]
    Push(c, c.eax);  // 001BE56F push eax
    Push(c, c.ecx);  // 001BE570 push ecx
    c.ecx = c.esp;  // 001BE571 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001BE573 mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 001BE577 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001BE581);  // 001BE57C call 0x0011D5E0
    c.ecx = c.esp + 0x58u;  // 001BE581 lea ecx, [esp+0x58]
    Push(c, c.edi);  // 001BE585 push edi
    Push(c, c.ecx);  // 001BE586 push ecx
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 001BE587 mov byte ptr [esp+0x74], 0x05
    CallAt(c, R32(0x922AB8u), 0x001BE592);  // 001BE58C call [0x00922AB8]
    Push(c, c.ecx);  // 001BE592 push ecx
    c.ecx = R32(c.eax);  // 001BE593 mov ecx, [eax]
    c.edx = c.esp;  // 001BE595 mov edx, esp
    W32(c.edx, c.ecx);  // 001BE597 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 001BE599 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001BE59C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 001BE59F mov [edx+0x04], ecx
    c.ecx = c.esp + 0x44u;  // 001BE5A2 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 001BE5A6 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 001BE5A7 mov byte ptr [esp+0x7C], 0x03
    W32(c.edx + 0x8u, c.eax);  // 001BE5AC mov [edx+0x08], eax
    CallAt(c, 0x001A94C0, 0x001BE5B4);  // 001BE5AF call 0x001A94C0
    c.esi = R32(c.eax);  // 001BE5B4 mov esi, [eax]
    Push(c, c.esi);  // 001BE5B6 push esi
    CallAt(c, R32(0x922214u), 0x001BE5BD);  // 001BE5B7 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 001BE5BD add esp, 0x1C
    if (c.eax == 0) goto loc_001BE62E;  // 001BE5C2 jz 0x001BE62E
    c.edx = c.esp + 0x34u;  // 001BE5C4 lea edx, [esp+0x34]
    Push(c, 0x8263F8u);  // 001BE5C8 push 0x8263F8
    Push(c, c.edx);  // 001BE5CD push edx
    CallAt(c, 0x0011D890, 0x001BE5D3);  // 001BE5CE call 0x0011D890
    c.eax = R32(c.eax);  // 001BE5D3 mov eax, [eax]
    Push(c, c.eax);  // 001BE5D5 push eax
    Push(c, c.esi);  // 001BE5D6 push esi
    CallAt(c, R32(0x9221A4u), 0x001BE5DD);  // 001BE5D7 call [0x009221A4]
    Push(c, 0x10u);  // 001BE5DD push 0x10
    CallAt(c, R32(0x922928u), 0x001BE5E5);  // 001BE5DF call [0x00922928]
    c.esp = c.esp + 0x14u;  // 001BE5E5 add esp, 0x14
    if (c.eax != c.ebp) {  // 001BE5EA jz 0x001BE601
        W32(c.eax, 0x7F4AACu);  // 001BE5EC mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x1B5280u);  // 001BE5F2 mov dword ptr [eax+0x04], 0x1B5280
        W32(c.eax + 0x8u, c.esi);  // 001BE5F9 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 001BE5FC mov [eax+0x0C], edi
        goto loc_001BE603;  // 001BE5FF jmp 0x001BE603
    }
    c.eax = 0u;  // 001BE601 xor eax, eax
loc_001BE603:
    Push(c, c.ebp);  // 001BE603 push ebp
    Push(c, c.eax);  // 001BE604 push eax
    Push(c, c.esi);  // 001BE605 push esi
    Push(c, c.ebp);  // 001BE606 push ebp
    Push(c, c.ebp);  // 001BE607 push ebp
    Push(c, c.ebp);  // 001BE608 push ebp
    CallAt(c, R32(0x92216Cu), 0x001BE60F);  // 001BE609 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001BE60F add esp, 0x18
    c.eax = 0x6730AE8u;  // 001BE612 mov eax, 0x6730AE8
    Push(c, c.eax);  // 001BE617 push eax
    Push(c, c.ecx);  // 001BE618 push ecx
    c.eax = c.esp;  // 001BE619 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001BE61B mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001BE61F mov [eax], esi
    CallAt(c, 0x0011E570, 0x001BE626);  // 001BE621 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001BE626 add esp, 0x08
    goto loc_001BE2F1;  // 001BE629 jmp 0x001BE2F1
loc_001BE62E:
    Push(c, 0x7FFF6Cu);  // 001BE62E push 0x7FFF6C
    Push(c, c.ecx);  // 001BE633 push ecx
    c.ecx = R32(c.esp + 0x74u);  // 001BE634 mov ecx, [esp+0x74]
    c.eax = c.esp;  // 001BE638 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001BE63A mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 001BE63E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x001BE645);  // 001BE640 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 001BE645 add esp, 0x08
    goto loc_001BE2F1;  // 001BE648 jmp 0x001BE2F1
loc_001BE64D:
    c.ecx = R32(c.esp + 0x5Cu);  // 001BE64D mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 001BE651 pop edi
    c.esi = Pop(c);  // 001BE652 pop esi
    c.ebp = Pop(c);  // 001BE653 pop ebp
    W32(c.fs_base, c.ecx);  // 001BE654 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001BE65B pop ebx
    c.esp = c.esp + 0x58u;  // 001BE65C add esp, 0x58
    return Ret(c);  // 001BE65F ret
}

// GScr_LocationalTraceSurface (003056C0): (start, end, hit characters, an entity to leave out) script call: a locational trace; the result's fraction, position, entity, normal and surface name ('default' when none) put in its fields
void GScr_LocationalTraceSurface(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 003056C0 push ebp
    c.ebp = c.esp;  // 003056C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003056C3 and esp, 0xFFFFFFF0
    c.eax = 0x1894u;  // 003056C6 mov eax, 0x1894
    CallAt(c, 0x001F0FB0, 0x003056D0);  // 003056CB call 0x001F0FB0
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x14u)));  // 003056D0 mov al, byte ptr [ebp+0x14]
    Push(c, c.ebx);  // 003056D3 push ebx
    c.ebx = 0u;  // 003056D4 xor ebx, ebx
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 003056D8 push esi
    Push(c, c.edi);  // 003056D9 push edi
    W32(c.esp + 0x2Cu, 0x280E031u);  // 003056DA mov dword ptr [esp+0x2C], 0x280E031
    W32(c.esp + 0x70u, c.ebx);  // 003056E2 mov [esp+0x70], ebx
    if (ua == 0) {  // 003056E6 jnz 0x003056F0
        W32(c.esp + 0x2Cu, 0x802031u);  // 003056E8 mov dword ptr [esp+0x2C], 0x802031
    }
    c.esi = R32(c.ebp + 0xCu);  // 003056F0 mov esi, [ebp+0x0C]
    LoadSS(c, 0, R32(c.esi));  // 003056F3 movss xmm0, dword ptr [esi]
    c.edi = R32(c.ebp + 0x10u);  // 003056F7 mov edi, [ebp+0x10]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 003056FA movss xmm1, dword ptr [esi+0x08]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 003056FF movss xmm2, dword ptr [esi+0x04]
    LoadSS(c, 3, R32(c.edi + 0x4u));  // 00305704 movss xmm3, dword ptr [edi+0x04]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00305709 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 0030570F movss xmm1, dword ptr [edi+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00305714 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0030571A movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi));  // 00305720 movss xmm0, dword ptr [edi]
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00305724 movss [esp+0x14], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0030572A movaps xmm2, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0030572F movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00305735 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0030573B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 00305741 movss [esp+0x14], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00305747 movaps xmm3, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0030574C movaps [esp+0x10], xmm3
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00305751 movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00305757 movss xmm0, dword ptr [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0030575D movaps [esp+0x30], xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 00305762 subss xmm1, [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 00305768 subss xmm0, [esp+0x34]
    c.xmm[4] = c.xmm[1];  // 0030576E movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00305771 mulss xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 00305775 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00305778 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB94u));  // 0030577C movss xmm0, dword ptr [0x0083EB94]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00305784 addss xmm4, xmm1
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 0030578B jbe 0x00305791
        SetLow8(c.edx, 0x1u);  // 0030578D mov dl, 0x01
        goto loc_00305793;  // 0030578F jmp 0x00305793
    }
    SetLow8(c.edx, 0u);  // 00305791 xor dl, dl
loc_00305793:
    c.ecx = R32(c.ebp + 0x18u);  // 00305793 mov ecx, [ebp+0x18]
    c.eax = c.ecx;  // 00305796 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305798 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003057B7;  // 003057A2 jnl 0x003057B7
    c.ecx = c.ecx >> 12u;  // 003057A4 shr ecx, 0x0C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_003057B7;  // 003057AE jnz 0x003057B7
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 003057B0 mov ebx, [eax*8+0x97A968]
loc_003057B7:
    if ((c.edx & 0xFF) == 0) goto loc_003059E8;  // 003057B9 jz 0x003059E8
    if (c.ebx == 0) goto loc_00305980;  // 003057C1 jz 0x00305980
    c.eax = R32(c.ebx + 0x450u);  // 003057C7 mov eax, [ebx+0x450]
    if (c.eax == 0) goto loc_00305980;  // 003057CF jz 0x00305980
    c.eax = R32(c.ebx + 0x454u);  // 003057D5 mov eax, [ebx+0x454]
    if (c.eax == 0) goto loc_00305980;  // 003057DD jz 0x00305980
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 003057E3 movaps xmm1, [0x0082E3C0]
    c.xmm[0] = c.xmm[2];  // 003057EA movaps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 003057ED maxps xmm2, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 003057F0 minps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.ebx + 0x440u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 003057F3 movaps xmm3, [ebx+0x440]
    c.eax = c.ebx + 0x440u;  // 003057FA lea eax, [ebx+0x440]
    c.ecx = c.ebx + 0x430u;  // 00305800 lea ecx, [ebx+0x430]
    c.xmm[4] = c.xmm[2];  // 00305806 movaps xmm4, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 00305809 subps xmm4, xmm3
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0030580C movaps xmm3, [ecx]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 0030580F subps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 00305812 maxps xmm3, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 00305815 cmpps xmm3, xmm1, 0x01
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 00305819 movmskps edx, xmm3
    c.edx = c.edx & 0x7u;  // 0030581C and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305822 movaps [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00305827 movaps [esp+0x30], xmm2
    if (ua != ub) {  // 0030582C jz 0x0030588C
        if ((uint32_t(R8(0x98F170u)) & 0x1u) == 0) {  // 00305835 jnz 0x00305859
            c.edx = R32(0x98F170u);  // 00305837 mov edx, [0x0098F170]
            LoadSS(c, 1, R32(0x83EC30u));  // 0030583D movss xmm1, dword ptr [0x0083EC30]
            c.edx = c.edx | 0x1u;  // 00305845 or edx, 0x01
            { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00305848 shufps xmm1, xmm1, 0x00
            W32(0x98F170u, c.edx);  // 0030584C mov [0x0098F170], edx
            { uint32_t ea = (uint32_t)(0x98F160u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00305852 movaps [0x0098F160], xmm1
        }
        c.edx = R32(c.ebx + 0x454u);  // 00305859 mov edx, [ebx+0x454]
        { uint32_t ea = (uint32_t)(0x98F160u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0030585F subps xmm0, [0x0098F160]
        Push(c, c.edx);  // 00305866 push edx
        c.edx = R32(c.ebx + 0x450u);  // 00305867 mov edx, [ebx+0x450]
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0030586D movups [ecx], xmm0
        { uint32_t ea = (uint32_t)(0x98F160u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305870 movaps xmm0, [0x0098F160]
        Push(c, c.edx);  // 00305877 push edx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00305878 addps xmm2, xmm0
        Push(c, c.ecx);  // 0030587B push ecx
        c.edi = c.eax;  // 0030587C mov edi, eax
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0030587E movups [eax], xmm2
        CallAt(c, 0x002CB0F0, 0x00305886);  // 00305881 call 0x002CB0F0
        c.edi = R32(c.ebp + 0x10u);  // 00305886 mov edi, [ebp+0x10]
        c.esp = c.esp + 0xCu;  // 00305889 add esp, 0x0C
    }
    c.eax = c.esp + 0x890u;  // 0030588C lea eax, [esp+0x890]
    W32(c.esp + 0x1890u, c.eax);  // 00305893 mov [esp+0x1890], eax
    c.eax = 0u;  // 0030589A xor eax, eax
    W32(c.esp + 0x1894u, c.eax);  // 0030589C mov [esp+0x1894], eax
    W32(c.esp + 0x884u, c.eax);  // 003058A3 mov [esp+0x884], eax
    c.eax = R32(c.ebx + 0x450u);  // 003058AA mov eax, [ebx+0x450]
    c.edx = c.esp + 0x890u;  // 003058B0 lea edx, [esp+0x890]
    Push(c, c.edx);  // 003058B7 push edx
    Push(c, c.eax);  // 003058B8 push eax
    c.ecx = c.esp + 0x88u;  // 003058B9 lea ecx, [esp+0x88]
    W32(c.esp + 0x888u, c.ecx);  // 003058C0 mov [esp+0x888], ecx
    c.ecx = R32(c.esp + 0x34u);  // 003058C7 mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 003058CB push ecx
    c.ecx = R32(c.ebx + 0x454u);  // 003058CC mov ecx, [ebx+0x454]
    c.edx = c.esp + 0x3Cu;  // 003058D2 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 003058D6 push edx
    c.eax = c.esp + 0x20u;  // 003058D7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 003058DB push eax
    c.eax = c.esp + 0x94u;  // 003058DC lea eax, [esp+0x94]
    CallAt(c, 0x002C6630, 0x003058E8);  // 003058E3 call 0x002C6630
    c.ecx = R32(c.esp + 0x40u);  // 003058E8 mov ecx, [esp+0x40]
    c.ebx = R32(c.ebx + 0x224u);  // 003058EC mov ebx, [ebx+0x224]
    LoadSS(c, 0, R32(c.edi));  // 003058F2 movss xmm0, dword ptr [edi]
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 003058F6 movss xmm1, dword ptr [edi+0x08]
    LoadSS(c, 2, R32(c.edi + 0x4u));  // 003058FB movss xmm2, dword ptr [edi+0x04]
    Push(c, c.ecx);  // 00305900 push ecx
    Push(c, c.ebx);  // 00305901 push ebx
    c.edx = c.esp + 0x4Cu;  // 00305902 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00305906 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00305907 movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0030590D movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 00305913 movss xmm1, dword ptr [esi+0x08]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00305918 movss [esp+0x34], xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 0030591E movss xmm2, dword ptr [esi+0x04]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00305923 movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305929 movaps xmm0, [esp+0x30]
    c.eax = c.esp + 0x30u;  // 0030592E lea eax, [esp+0x30]
    Push(c, c.eax);  // 00305932 push eax
    c.ecx = c.esp + 0x64u;  // 00305933 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00305937 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305938 movaps [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esi));  // 0030593D movss xmm0, dword ptr [esi]
    c.edx = c.esp + 0xA8u;  // 00305941 lea edx, [esp+0xA8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00305948 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0030594E movss [esp+0x40], xmm1
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00305954 movss [esp+0x3C], xmm2
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0030595A movss [esp+0x38], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305960 movaps xmm0, [esp+0x38]
    Push(c, c.edx);  // 00305965 push edx
    c.eax = c.esp + 0x8BCu;  // 00305966 lea eax, [esp+0x8BC]
    Push(c, c.eax);  // 0030596D push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0030596E movaps [esp+0x40], xmm0
    CallAt(c, 0x002E9440, 0x00305978);  // 00305973 call 0x002E9440
    c.esp = c.esp + 0x30u;  // 00305978 add esp, 0x30
    goto loc_00305BCC;  // 0030597B jmp 0x00305BCC
loc_00305980:
    LoadSS(c, 0, R32(c.esi));  // 00305980 movss xmm0, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 00305984 movss xmm1, dword ptr [esi+0x08]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 00305989 movss xmm2, dword ptr [esi+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0030598E movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00305994 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0030599A movss [esp+0x14], xmm2
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003059A0 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003059A6 movaps xmm0, [esp+0x10]
    c.edx = c.esp + 0x30u;  // 003059AB lea edx, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 003059AF movaps [esp+0x30], xmm0
    CallAt(c, 0x0023CC80, 0x003059B9);  // 003059B4 call 0x0023CC80
    if (int32_t(c.eax) < 0) goto loc_00305AF1;  // 003059BB jl 0x00305AF1
    c.ecx = R32(0x95F6B8u);  // 003059C1 mov ecx, [0x0095F6B8]
    if (c.eax >= R32(c.ecx + 0x18u)) {  // 003059CA jb 0x003059CE
        c.eax = 0u;  // 003059CC xor eax, eax
    }
    c.edx = c.eax + c.eax * 4;  // 003059CE lea edx, [eax+eax*4]
    c.eax = R32(c.ecx + 0x1Cu);  // 003059D1 mov eax, [ecx+0x1C]
    c.edx = c.edx << 4u;  // 003059D4 shl edx, 0x04
    c.ecx = R32(c.edx + c.eax * 1 + 0x3Cu);  // 003059D7 mov ecx, [edx+eax*1+0x3C]
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);  // 003059DD setnz al
    if ((c.eax & 0xFF) == 0) goto loc_00305AF1;  // 003059E2 jz 0x00305AF1
loc_003059E8:
    ua = c.ebx;
    LoadSS(c, 0, R32(c.edi));  // 003059EA movss xmm0, dword ptr [edi]
    LoadSS(c, 2, R32(c.edi + 0x4u));  // 003059EE movss xmm2, dword ptr [edi+0x04]
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 003059F3 movss xmm1, dword ptr [edi+0x08]
    Push(c, 0x0u);  // 003059F8 push 0x00
    Push(c, 0x8DA6F0u);  // 003059FA push 0x8DA6F0
    if (ua != 0) {  // 003059FF jz 0x00305A7B
        c.ecx = R32(c.esp + 0x34u);  // 00305A01 mov ecx, [esp+0x34]
        c.ebx = R32(c.ebx + 0x224u);  // 00305A05 mov ebx, [ebx+0x224]
        Push(c, c.ecx);  // 00305A0B push ecx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00305A0C movss [esp+0x28], xmm0
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00305A12 movss [esp+0x24], xmm1
        LoadSS(c, 1, R32(c.esi + 0x8u));  // 00305A18 movss xmm1, dword ptr [esi+0x08]
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00305A1D movss [esp+0x20], xmm2
        LoadSS(c, 2, R32(c.esi + 0x4u));  // 00305A23 movss xmm2, dword ptr [esi+0x04]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00305A28 movss [esp+0x1C], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305A2E movaps xmm0, [esp+0x1C]
        Push(c, c.ebx);  // 00305A33 push ebx
        c.edx = c.esp + 0x40u;  // 00305A34 lea edx, [esp+0x40]
        Push(c, c.edx);  // 00305A38 push edx
        { uint32_t ea = (uint32_t)(c.esp + 0x44u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305A39 movaps [esp+0x44], xmm0
        LoadSS(c, 0, R32(c.esi));  // 00305A3E movss xmm0, dword ptr [esi]
        c.eax = c.esp + 0x24u;  // 00305A42 lea eax, [esp+0x24]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00305A46 movss [esp+0x30], xmm0
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00305A4C movss [esp+0x2C], xmm1
        W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00305A52 movss [esp+0x28], xmm2
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00305A58 movss [esp+0x24], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305A5E movaps xmm0, [esp+0x24]
        Push(c, c.eax);  // 00305A63 push eax
        c.ecx = c.esp + 0x58u;  // 00305A64 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 00305A68 push ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305A69 movaps [esp+0x2C], xmm0
        CallAt(c, 0x002600C0, 0x00305A73);  // 00305A6E call 0x002600C0
        c.esp = c.esp + 0x1Cu;  // 00305A73 add esp, 0x1C
        goto loc_00305BCC;  // 00305A76 jmp 0x00305BCC
    }
    c.edx = R32(c.esp + 0x34u);  // 00305A7B mov edx, [esp+0x34]
    Push(c, c.edx);  // 00305A7F push edx
    c.eax = 0u;  // 00305A80 xor eax, eax
    Push(c, c.eax);  // 00305A82 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00305A83 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00305A89 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 00305A8F movss xmm1, dword ptr [esi+0x08]
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00305A94 movss [esp+0x24], xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 00305A9A movss xmm2, dword ptr [esi+0x04]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00305A9F movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305AA5 movaps xmm0, [esp+0x20]
    c.eax = c.esp + 0x40u;  // 00305AAA lea eax, [esp+0x40]
    Push(c, c.eax);  // 00305AAE push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305AAF movaps [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esi));  // 00305AB4 movss xmm0, dword ptr [esi]
    c.ecx = c.esp + 0x24u;  // 00305AB8 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00305ABC movss [esp+0x30], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00305AC2 movss [esp+0x2C], xmm1
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00305AC8 movss [esp+0x28], xmm2
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00305ACE movss [esp+0x24], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305AD4 movaps xmm0, [esp+0x24]
    Push(c, c.ecx);  // 00305AD9 push ecx
    c.edx = c.esp + 0x58u;  // 00305ADA lea edx, [esp+0x58]
    Push(c, c.edx);  // 00305ADE push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305ADF movaps [esp+0x2C], xmm0
    CallAt(c, 0x002600C0, 0x00305AE9);  // 00305AE4 call 0x002600C0
    c.esp = c.esp + 0x1Cu;  // 00305AE9 add esp, 0x1C
    goto loc_00305BCC;  // 00305AEC jmp 0x00305BCC
loc_00305AF1:
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 00305AF1 movss xmm1, dword ptr [esi+0x08]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 00305AF6 movss xmm2, dword ptr [esi+0x04]
    LoadSS(c, 0, R32(c.esi));  // 00305AFB movss xmm0, dword ptr [esi]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00305AFF movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00305B05 movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00305B0B movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00305B11 movss [esp+0x14], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305B17 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305B1C movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00305B21 movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00305B27 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esi));  // 00305B2D movss xmm0, dword ptr [esi]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00305B31 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00305B37 movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00305B3D movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00305B43 movss [esp+0x14], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305B49 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305B4E movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00305B53 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00305B59 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esi));  // 00305B5F movss xmm0, dword ptr [esi]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00305B63 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00305B69 movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00305B6F movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 00305B75 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00305B7D movss [esp+0x14], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305B83 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305B88 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00305B8D movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00305B93 movss [esp+0x48], xmm0
    c.xmm[0] = X86Xmm{};  // 00305B99 xorps xmm0, xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00305B9C movss [esp+0x60], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00305BA2 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00305BA8 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00305BAE movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00305BB4 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00305BBA movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305BBF movaps [esp+0x50], xmm0
    W32(c.esp + 0x64u, 0x0u);  // 00305BC4 mov dword ptr [esp+0x64], 0x00
loc_00305BCC:
    c.ebx = R32(c.ebp + 0x8u);  // 00305BCC mov ebx, [ebp+0x08]
    c.ecx = R32(c.esp + 0x40u);  // 00305BCF mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00305BD3 mov edx, [esp+0x44]
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 00305BD7 movss xmm0, dword ptr [esp+0x60]
    c.eax = c.ebx + 0x4u;  // 00305BDD lea eax, [ebx+0x04]
    W32(c.eax, c.ecx);  // 00305BE0 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00305BE2 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00305BE6 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00305BE9 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x70u);  // 00305BEC mov ecx, [esp+0x70]
    c.edx = 0u;  // 00305BF0 xor edx, edx
    ua = c.ecx; ub = c.edx;
    W32(c.ebx, c.xmm[0].u[0]);  // 00305BF4 movss [ebx], xmm0
    if (ua == ub) goto loc_00305C36;  // 00305BF8 jz 0x00305C36
    c.eax = R32(0x95F534u);  // 00305BFA mov eax, [0x0095F534]
    c.eax = R32(c.eax + 0x8u);  // 00305BFF mov eax, [eax+0x08]
    if (c.ecx == R32(c.eax + 0x224u)) goto loc_00305C36;  // 00305C08 jz 0x00305C36
    c.eax = c.ecx;  // 00305C0A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305C0C and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305C2B;  // 00305C16 jnl 0x00305C2B
    c.ecx = c.ecx >> 12u;  // 00305C18 shr ecx, 0x0C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_00305C2B;  // 00305C22 jnz 0x00305C2B
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00305C24 mov edx, [eax*8+0x97A968]
loc_00305C2B:
    c.ecx = R32(c.edx + 0x224u);  // 00305C2B mov ecx, [edx+0x224]
    W32(c.ebx + 0x10u, c.ecx);  // 00305C31 mov [ebx+0x10], ecx
    goto loc_00305C39;  // 00305C34 jmp 0x00305C39
loc_00305C36:
    W32(c.ebx + 0x10u, c.edx);  // 00305C36 mov [ebx+0x10], edx
loc_00305C39:
    LoadSS(c, 1, R32(0x83EB20u));  // 00305C39 movss xmm1, dword ptr [0x0083EB20]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00305C9C;  // 00305C44 jbe 0x00305C9C
    c.eax = R32(c.esp + 0x50u);  // 00305C46 mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x54u);  // 00305C4A mov ecx, [esp+0x54]
    c.edx = c.ebx + 0x14u;  // 00305C4E lea edx, [ebx+0x14]
    W32(c.edx, c.eax);  // 00305C51 mov [edx], eax
    c.eax = R32(c.esp + 0x58u);  // 00305C53 mov eax, [esp+0x58]
    W32(c.edx + 0x4u, c.ecx);  // 00305C57 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 00305C5A mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x64u);  // 00305C5D mov eax, [esp+0x64]
    c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 00305C61 sar eax, 0x14
    c.eax = c.eax & 0x1Fu;  // 00305C64 and eax, 0x1F
    if (int32_t(c.eax) <= 0) goto loc_00305C87;  // 00305C67 jle 0x00305C87
    if (int32_t(c.eax) >= int32_t(0x17u)) goto loc_00305C87;  // 00305C6C jnl 0x00305C87
    c.eax = c.eax << 4u;  // 00305C6E shl eax, 0x04
    c.eax = R32(c.eax + 0x8D4D08u);  // 00305C71 mov eax, [eax+0x8D4D08]
    Push(c, c.eax);  // 00305C77 push eax
    c.ecx = c.ebx + 0x20u;  // 00305C78 lea ecx, [ebx+0x20]
    CallAt(c, 0x0011DD20, 0x00305C80);  // 00305C7B call 0x0011DD20
    c.edi = Pop(c);  // 00305C80 pop edi
    c.esi = Pop(c);  // 00305C81 pop esi
    c.ebx = Pop(c);  // 00305C82 pop ebx
    c.esp = c.ebp;  // 00305C83 mov esp, ebp
    c.ebp = Pop(c);  // 00305C85 pop ebp
    return Ret(c);  // 00305C86 ret
loc_00305C87:
    c.eax = 0x831F70u;  // 00305C87 mov eax, 0x831F70
    Push(c, c.eax);  // 00305C8C push eax
    c.ecx = c.ebx + 0x20u;  // 00305C8D lea ecx, [ebx+0x20]
    CallAt(c, 0x0011DD20, 0x00305C95);  // 00305C90 call 0x0011DD20
    c.edi = Pop(c);  // 00305C95 pop edi
    c.esi = Pop(c);  // 00305C96 pop esi
    c.ebx = Pop(c);  // 00305C97 pop ebx
    c.esp = c.ebp;  // 00305C98 mov esp, ebp
    c.ebp = Pop(c);  // 00305C9A pop ebp
    return Ret(c);  // 00305C9B ret
loc_00305C9C:
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 00305C9C movss xmm2, dword ptr [edi+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x8u);  // 00305CA1 subss xmm2, [esi+0x08]
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 00305CA6 movss xmm1, dword ptr [edi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 00305CAB subss xmm1, [esi+0x04]
    LoadSS(c, 0, R32(c.edi));  // 00305CB0 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 00305CB4 subss xmm0, [esi]
    c.xmm[3] = c.xmm[2];  // 00305CB8 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00305CBB mulss xmm3, xmm2
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00305CBF movss [esp+0x18], xmm2
    c.xmm[2] = c.xmm[1];  // 00305CC5 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00305CC8 mulss xmm2, xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00305CCC movss [esp+0x14], xmm1
    c.xmm[1] = c.xmm[0];  // 00305CD2 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 00305CD5 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00305CD9 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00305CDD addss xmm3, xmm1
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 00305CE1 movss [esp+0x2C], xmm3
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00305CE7 fld [esp+0x2C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00305CEB movss [esp+0x10], xmm0
    CallAt(c, 0x0033ACF4, 0x00305CF6);  // 00305CF1 call 0x0033ACF4
    FstpF(c, c.esp + 0x2Cu);  // 00305CF6 fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00305CFA fld [esp+0x2C]
    FstpF(c, c.esp + 0x2Cu);  // 00305CFE fstp [esp+0x2C]
    x87_push(c, double(F(0x83EAFCu)));  // 00305D02 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00305D08 fld [esp+0x2C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00305D0C fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00305D0E fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00305D10 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00305D14 jnp 0x00305D4E
        LoadSS(c, 0, R32(0x83EB20u));  // 00305D16 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x2Cu);  // 00305D1E divss xmm0, [esp+0x2C]
        c.xmm[1] = c.xmm[0];  // 00305D24 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 00305D27 mulss xmm1, [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00305D2D movss [esp+0x10], xmm1
        c.xmm[1] = c.xmm[0];  // 00305D33 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 00305D36 mulss xmm1, [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 00305D3C mulss xmm0, [esp+0x18]
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00305D42 movss [esp+0x14], xmm1
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00305D48 movss [esp+0x18], xmm0
    }
    c.edx = R32(c.esp + 0x10u);  // 00305D4E mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 00305D52 mov eax, [esp+0x14]
    c.ecx = c.ebx + 0x14u;  // 00305D56 lea ecx, [ebx+0x14]
    W32(c.ecx, c.edx);  // 00305D59 mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 00305D5B mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 00305D5F mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00305D62 mov [ecx+0x08], edx
    Push(c, 0x831F70u);  // 00305D65 push 0x831F70
    c.ecx = c.ebx + 0x20u;  // 00305D6A lea ecx, [ebx+0x20]
    CallAt(c, 0x0011DD20, 0x00305D72);  // 00305D6D call 0x0011DD20
    c.edi = Pop(c);  // 00305D72 pop edi
    c.esi = Pop(c);  // 00305D73 pop esi
    c.ebx = Pop(c);  // 00305D74 pop ebx
    c.esp = c.ebp;  // 00305D75 mov esp, ebp
    c.ebp = Pop(c);  // 00305D77 pop ebp
    return Ret(c);  // 00305D78 ret
}

// BroScr_SetupFriendlyFireMissionFail (001A7010): (an actor or spawner) script thread: on death by the player of a friend the mission fail thread started; else the damage and death callbacks for friend or foe set by team and by its 'missionfail_' key
void BroScr_SetupFriendlyFireMissionFail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001A7010 push 0xFFFFFFFF
    Push(c, 0x3705DEu);  // 001A7012 push 0x3705DE
    c.eax = R32(c.fs_base);  // 001A7017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A701D push eax
    W32(c.fs_base, c.esp);  // 001A701E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001A7025 sub esp, 0x0C
    Push(c, c.ebx);  // 001A7028 push ebx
    Push(c, c.ebp);  // 001A7029 push ebp
    Push(c, c.esi);  // 001A702A push esi
    c.ebp = 0u;  // 001A702B xor ebp, ebp
    Push(c, c.edi);  // 001A702D push edi
    W32(c.esp + 0x10u, c.ebp);  // 001A702E mov [esp+0x10], ebp
    c.eax = R32(0x922EF8u);  // 001A7032 mov eax, [0x00922EF8]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x24u, c.ebp);  // 001A7039 mov [esp+0x24], ebp
    if (ua != ub) {  // 001A703D jz 0x001A7044
        c.eax = c.eax + 0x4u;  // 001A703F add eax, 0x04
        goto loc_001A7046;  // 001A7042 jmp 0x001A7046
    }
    c.eax = 0u;  // 001A7044 xor eax, eax
loc_001A7046:
    c.eax = R32(c.eax);  // 001A7046 mov eax, [eax]
    Push(c, 0xA264707Fu);  // 001A7048 push 0xA264707F
    Push(c, c.eax);  // 001A704D push eax
    CallAt(c, R32(0x922188u), 0x001A7054);  // 001A704E call [0x00922188]
    c.eax = R32(c.esp + 0x3Cu);  // 001A7054 mov eax, [esp+0x3C]
    c.ecx = R32(0x922EC0u);  // 001A7058 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 001A705E add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.ebp);  // 001A7063 mov [esp+0x14], ebp
    if (ua == ub) goto loc_001A728E;  // 001A7067 jz 0x001A728E
    if (c.eax != 0x1u) goto loc_001A728E;  // 001A7070 jnz 0x001A728E
    c.edi = R32(c.esp + 0x30u);  // 001A7076 mov edi, [esp+0x30]
    Push(c, c.edi);  // 001A707A push edi
    CallAt(c, R32(0x922214u), 0x001A7081);  // 001A707B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A7081 add esp, 0x04
    if (c.eax == 0) goto loc_001A75A6;  // 001A7086 jz 0x001A75A6
    if (R32(c.esp + 0x38u) == c.ebp) {  // 001A7090 jnz 0x001A70A0
        Push(c, 0x832084u);  // 001A7092 push 0x832084
        c.ecx = c.esp + 0x3Cu;  // 001A7097 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011DD20, 0x001A70A0);  // 001A709B call 0x0011DD20
    }
    c.ecx = c.esp + 0x14u;  // 001A70A0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001A70A4 push ecx
    c.eax = 0x6730AE8u;  // 001A70A5 mov eax, 0x6730AE8
    Push(c, c.eax);  // 001A70AA push eax
    Push(c, c.ecx);  // 001A70AB push ecx
    c.eax = c.esp;  // 001A70AC mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A70AE mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 001A70B2 mov [eax], edi
    CallAt(c, 0x004B1590, 0x001A70B9);  // 001A70B4 call 0x004B1590
    c.esi = R32(c.esp + 0x20u);  // 001A70B9 mov esi, [esp+0x20]
    Push(c, c.esi);  // 001A70BD push esi
    CallAt(c, R32(0x922214u), 0x001A70C4);  // 001A70BE call [0x00922214]
    c.esp = c.esp + 0x10u;  // 001A70C4 add esp, 0x10
    if (c.eax == 0) goto loc_001A75A6;  // 001A70C9 jz 0x001A75A6
    c.edx = c.esp + 0x38u;  // 001A70CF lea edx, [esp+0x38]
    Push(c, 0x832084u);  // 001A70D3 push 0x832084
    Push(c, c.edx);  // 001A70D8 push edx
    CallAt(c, 0x0011D7C0, 0x001A70DE);  // 001A70D9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001A70DE add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A71E4;  // 001A70E3 jz 0x001A71E4
    if (c.esi == R32(0x9236DCu)) goto loc_001A713E;  // 001A70EF jz 0x001A713E
    c.eax = R32(0x922EF8u);  // 001A70F1 mov eax, [0x00922EF8]
    c.eax = c.eax + 0x1C4u;  // 001A70F6 add eax, 0x1C4
    Push(c, 0x826074u);  // 001A70FB push 0x826074
    Push(c, c.eax);  // 001A7100 push eax
    CallAt(c, 0x0011D7C0, 0x001A7106);  // 001A7101 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001A7106 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001A710B jz 0x001A713A
        c.ecx = c.esp + 0x34u;  // 001A710D lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 001A7111 push ecx
        c.ecx = c.esp + 0x18u;  // 001A7112 lea ecx, [esp+0x18]
        CallAt(c, 0x00119D00, 0x001A711B);  // 001A7116 call 0x00119D00
        Push(c, 0x839E8Cu);  // 001A711B push 0x839E8C
        Push(c, c.eax);  // 001A7120 push eax
        W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 001A7121 mov byte ptr [esp+0x2C], 0x01
        W32(c.esp + 0x18u, 0x1u);  // 001A7126 mov dword ptr [esp+0x18], 0x01
        CallAt(c, 0x0011D7C0, 0x001A7133);  // 001A712E call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001A7133 add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001A713E;  // 001A7138 jnz 0x001A713E
    }
    SetLow8(c.ebx, 0u);  // 001A713A xor bl, bl
    goto loc_001A7140;  // 001A713C jmp 0x001A7140
loc_001A713E:
    SetLow8(c.ebx, 0x1u);  // 001A713E mov bl, 0x01
loc_001A7140:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x24u, c.ebp);  // 001A7145 mov [esp+0x24], ebp
    if ((ua & ub) != 0) {  // 001A7149 jz 0x001A7154
        c.ecx = c.esp + 0x34u;  // 001A714B lea ecx, [esp+0x34]
        CallAt(c, 0x0011D640, 0x001A7154);  // 001A714F call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001A75A6;  // 001A7156 jz 0x001A75A6
    Push(c, c.ecx);  // 001A715C push ecx
    W32(c.esp + 0x38u, c.esp);  // 001A715D mov [esp+0x38], esp
    c.eax = c.esp;  // 001A7161 mov eax, esp
    c.edx = c.esp + 0x38u;  // 001A7163 lea edx, [esp+0x38]
    Push(c, c.edx);  // 001A7167 push edx
    W32(c.eax, c.edi);  // 001A7168 mov [eax], edi
    CallAt(c, 0x00191420, 0x001A716F);  // 001A716A call 0x00191420
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A716F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A7171 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001A71B3;  // 001A7176 jz 0x001A71B3
    Push(c, c.ecx);  // 001A7178 push ecx
    c.eax = c.esp;  // 001A7179 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001A717B mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 001A717F mov [eax], edi
    CallAt(c, 0x001913E0, 0x001A7186);  // 001A7181 call 0x001913E0
    c.ecx = R32(c.eax);  // 001A7186 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001A7188 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_001A71B3;  // 001A718E jnz 0x001A71B3
loc_001A7190:
    Push(c, c.ecx);  // 001A7190 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 001A7191 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 001A7195 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001A7197 mov [esp+0x38], esp
    Push(c, 0x181F70u);  // 001A719B push 0x181F70
    Push(c, c.ebp);  // 001A71A0 push ebp
    Push(c, c.ebp);  // 001A71A1 push ebp
    Push(c, c.ebp);  // 001A71A2 push ebp
    Push(c, c.ebp);  // 001A71A3 push ebp
    W32(c.eax, c.ecx);  // 001A71A4 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x001A71AB);  // 001A71A6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001A71AB add esp, 0x18
    goto loc_001A75A6;  // 001A71AE jmp 0x001A75A6
loc_001A71B3:
    c.ecx = R32(0x922EF8u);  // 001A71B3 mov ecx, [0x00922EF8]
    c.eax = R32(c.ecx + 0xDCu);  // 001A71B9 mov eax, [ecx+0xDC]
    c.edx = 0u;  // 001A71BF xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 001A71C4 setl dl
    c.eax = c.edx;  // 001A71C7 mov eax, edx
    if (c.eax != c.ebp) goto loc_001A7190;  // 001A71CB jnz 0x001A7190
    W32(c.ecx + 0xF4u, c.ebp);  // 001A71CD mov [ecx+0xF4], ebp
    c.edx = R32(0x922EF8u);  // 001A71D3 mov edx, [0x00922EF8]
    W32(c.edx + 0xDCu, c.ebp);  // 001A71D9 mov [edx+0xDC], ebp
    goto loc_001A75A6;  // 001A71DF jmp 0x001A75A6
loc_001A71E4:
    c.eax = c.esp + 0x38u;  // 001A71E4 lea eax, [esp+0x38]
    Push(c, 0x83208Cu);  // 001A71E8 push 0x83208C
    Push(c, c.eax);  // 001A71ED push eax
    CallAt(c, 0x0011D7C0, 0x001A71F3);  // 001A71EE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001A71F3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A75A6;  // 001A71F8 jz 0x001A75A6
    if (c.esi == R32(0x9236DCu)) {  // 001A7204 jnz 0x001A7211
        c.eax = R32(0x922EF8u);  // 001A7206 mov eax, [0x00922EF8]
        W32(c.eax + 0xDCu, R32(c.eax + 0xDCu) + 1u);  // 001A720B inc [eax+0xDC]
    }
    c.ecx = R32(0x922EF8u);  // 001A7211 mov ecx, [0x00922EF8]
    c.ecx = c.ecx + 0x1C4u;  // 001A7217 add ecx, 0x1C4
    Push(c, 0x826074u);  // 001A721D push 0x826074
    Push(c, c.ecx);  // 001A7222 push ecx
    CallAt(c, 0x0011D7C0, 0x001A7228);  // 001A7223 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001A7228 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A7260;  // 001A722D jz 0x001A7260
    c.edx = c.esp + 0x34u;  // 001A722F lea edx, [esp+0x34]
    Push(c, c.edx);  // 001A7233 push edx
    c.ecx = c.esp + 0x18u;  // 001A7234 lea ecx, [esp+0x18]
    CallAt(c, 0x00119D00, 0x001A723D);  // 001A7238 call 0x00119D00
    Push(c, 0x839E8Cu);  // 001A723D push 0x839E8C
    Push(c, c.eax);  // 001A7242 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 001A7243 mov byte ptr [esp+0x2C], 0x02
    W32(c.esp + 0x18u, 0x2u);  // 001A7248 mov dword ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D7C0, 0x001A7255);  // 001A7250 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001A7255 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A7260;  // 001A725A jz 0x001A7260
    SetLow8(c.ebx, 0x1u);  // 001A725C mov bl, 0x01
    goto loc_001A7262;  // 001A725E jmp 0x001A7262
loc_001A7260:
    SetLow8(c.ebx, 0u);  // 001A7260 xor bl, bl
loc_001A7262:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x2u;
    W32(c.esp + 0x24u, c.ebp);  // 001A7267 mov [esp+0x24], ebp
    if ((ua & ub) != 0) {  // 001A726B jz 0x001A7276
        c.ecx = c.esp + 0x34u;  // 001A726D lea ecx, [esp+0x34]
        CallAt(c, 0x0011D640, 0x001A7276);  // 001A7271 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001A75A6;  // 001A7278 jz 0x001A75A6
    c.eax = R32(0x922EF8u);  // 001A727E mov eax, [0x00922EF8]
    W32(c.eax + 0xDCu, R32(c.eax + 0xDCu) + 1u);  // 001A7283 inc [eax+0xDC]
    goto loc_001A75A6;  // 001A7289 jmp 0x001A75A6
loc_001A728E:
    c.esi = R32(c.esp + 0x30u);  // 001A728E mov esi, [esp+0x30]
    Push(c, c.esi);  // 001A7292 push esi
    CallAt(c, R32(0x922220u), 0x001A7299);  // 001A7293 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 001A7299 add esp, 0x04
    if (c.eax == 0) goto loc_001A75A6;  // 001A729E jz 0x001A75A6
    Push(c, c.esi);  // 001A72A4 push esi
    CallAt(c, R32(0x922210u), 0x001A72AB);  // 001A72A5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001A72AB add esp, 0x04
    if (c.eax == 0) goto loc_001A75A6;  // 001A72B0 jz 0x001A75A6
    c.eax = c.esp + 0x18u;  // 001A72B6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001A72BA push eax
    c.ecx = c.esp + 0x34u;  // 001A72BB lea ecx, [esp+0x34]
    CallAt(c, 0x0011A0D0, 0x001A72C4);  // 001A72BF call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebp;
    c.ebx = 0x4u;  // 001A72C6 mov ebx, 0x04
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 001A72CB mov byte ptr [esp+0x24], 0x03
    W32(c.esp + 0x10u, c.ebx);  // 001A72D0 mov [esp+0x10], ebx
    if (ua != ub) {  // 001A72D4 jz 0x001A7308
        c.ecx = c.esp + 0x14u;  // 001A72D6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 001A72DA push ecx
        c.ecx = c.esp + 0x34u;  // 001A72DB lea ecx, [esp+0x34]
        CallAt(c, 0x0011A0D0, 0x001A72E4);  // 001A72DF call 0x0011A0D0
        W32(c.esp + 0x24u, c.ebx);  // 001A72E4 mov [esp+0x24], ebx
        Push(c, 0x826060u);  // 001A72E8 push 0x826060
        c.ebx = 0xCu;  // 001A72ED mov ebx, 0x0C
        Push(c, c.eax);  // 001A72F2 push eax
        W32(c.esp + 0x18u, c.ebx);  // 001A72F3 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x001A72FC);  // 001A72F7 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001A72FC add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 001A7301 mov byte ptr [esp+0x34], 0x01
        if (ua != 0) goto loc_001A730D;  // 001A7306 jnz 0x001A730D
    }
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001A7308 mov byte ptr [esp+0x34], 0x00
loc_001A730D:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x24u, 0x3u);  // 001A7310 mov dword ptr [esp+0x24], 0x03
    if ((ua & ub) != 0) {  // 001A7318 jz 0x001A732A
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 001A731A and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x14u;  // 001A731D lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 001A7321 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x001A732A);  // 001A7325 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x24u, c.ebp);  // 001A732D mov [esp+0x24], ebp
    if ((ua & ub) != 0) {  // 001A7331 jz 0x001A733F
        c.ecx = c.esp + 0x18u;  // 001A7333 lea ecx, [esp+0x18]
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 001A7337 and ebx, 0xFFFFFFFB
        CallAt(c, 0x0011D640, 0x001A733F);  // 001A733A call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 001A733F mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) != 0) {  // 001A7345 jz 0x001A7374
        c.edx = c.esp + 0x34u;  // 001A7347 lea edx, [esp+0x34]
        Push(c, 0x825D90u);  // 001A734B push 0x825D90
        Push(c, c.edx);  // 001A7350 push edx
        CallAt(c, 0x0011D890, 0x001A7356);  // 001A7351 call 0x0011D890
        c.eax = R32(c.eax);  // 001A7356 mov eax, [eax]
        Push(c, c.eax);  // 001A7358 push eax
        Push(c, 0xCE270885u);  // 001A7359 push 0xCE270885
        Push(c, c.esi);  // 001A735E push esi
        CallAt(c, R32(0x9221BCu), 0x001A7365);  // 001A735F call [0x009221BC]
        Push(c, 0x7F5164u);  // 001A7365 push 0x7F5164
        c.eax = c.esp + 0x4Cu;  // 001A736A lea eax, [esp+0x4C]
        Push(c, c.eax);  // 001A736E push eax
        goto loc_001A758F;  // 001A736F jmp 0x001A758F
    }
    c.ecx = c.esp + 0x14u;  // 001A7374 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001A7378 push ecx
    c.ecx = c.esp + 0x34u;  // 001A7379 lea ecx, [esp+0x34]
    CallAt(c, 0x0011A0D0, 0x001A7382);  // 001A737D call 0x0011A0D0
    c.ecx = R32(c.eax);  // 001A7382 mov ecx, [eax]
    c.ebx = c.ebx | 0x10u;  // 001A7384 or ebx, 0x10
    ua = c.ecx; ub = c.ebp;
    W8(c.esp + 0x24u, uint8_t(0x5u));  // 001A7389 mov byte ptr [esp+0x24], 0x05
    W32(c.esp + 0x10u, c.ebx);  // 001A738E mov [esp+0x10], ebx
    if (ua != ub) {  // 001A7392 jz 0x001A73C8
        c.edx = c.esp + 0x18u;  // 001A7394 lea edx, [esp+0x18]
        Push(c, c.edx);  // 001A7398 push edx
        c.ecx = c.esp + 0x34u;  // 001A7399 lea ecx, [esp+0x34]
        CallAt(c, 0x0011A0D0, 0x001A73A2);  // 001A739D call 0x0011A0D0
        Push(c, 0x82604Cu);  // 001A73A2 push 0x82604C
        c.ebx = c.ebx | 0x20u;  // 001A73A7 or ebx, 0x20
        Push(c, c.eax);  // 001A73AA push eax
        W32(c.esp + 0x2Cu, 0x6u);  // 001A73AB mov dword ptr [esp+0x2C], 0x06
        W32(c.esp + 0x18u, c.ebx);  // 001A73B3 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x001A73BC);  // 001A73B7 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001A73BC add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 001A73C1 mov byte ptr [esp+0x34], 0x01
        if (ua != 0) goto loc_001A73CD;  // 001A73C6 jnz 0x001A73CD
    }
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001A73C8 mov byte ptr [esp+0x34], 0x00
loc_001A73CD:
    ua = (c.ebx & 0xFF); ub = 0x20u;
    W32(c.esp + 0x24u, 0x5u);  // 001A73D0 mov dword ptr [esp+0x24], 0x05
    if ((ua & ub) != 0) {  // 001A73D8 jz 0x001A73EA
        c.ebx = c.ebx & 0xFFFFFFDFu;  // 001A73DA and ebx, 0xFFFFFFDF
        c.ecx = c.esp + 0x18u;  // 001A73DD lea ecx, [esp+0x18]
        W32(c.esp + 0x10u, c.ebx);  // 001A73E1 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x001A73EA);  // 001A73E5 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.esp + 0x24u, c.ebp);  // 001A73ED mov [esp+0x24], ebp
    if ((ua & ub) != 0) {  // 001A73F1 jz 0x001A73FF
        c.ecx = c.esp + 0x14u;  // 001A73F3 lea ecx, [esp+0x14]
        c.ebx = c.ebx & 0xFFFFFFEFu;  // 001A73F7 and ebx, 0xFFFFFFEF
        CallAt(c, 0x0011D640, 0x001A73FF);  // 001A73FA call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 001A73FF mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) != 0) {  // 001A7405 jz 0x001A7441
        c.eax = c.esp + 0x34u;  // 001A7407 lea eax, [esp+0x34]
        Push(c, 0x825D90u);  // 001A740B push 0x825D90
        Push(c, c.eax);  // 001A7410 push eax
        CallAt(c, 0x0011D890, 0x001A7416);  // 001A7411 call 0x0011D890
        c.eax = R32(c.eax);  // 001A7416 mov eax, [eax]
        Push(c, c.eax);  // 001A7418 push eax
        Push(c, 0xCE270885u);  // 001A7419 push 0xCE270885
        Push(c, c.esi);  // 001A741E push esi
        CallAt(c, R32(0x9221BCu), 0x001A7425);  // 001A741F call [0x009221BC]
        c.ecx = c.esp + 0x48u;  // 001A7425 lea ecx, [esp+0x48]
        Push(c, 0x82601Cu);  // 001A7429 push 0x82601C
        Push(c, c.ecx);  // 001A742E push ecx
        CallAt(c, 0x0011D890, 0x001A7434);  // 001A742F call 0x0011D890
        c.eax = R32(c.eax);  // 001A7434 mov eax, [eax]
        Push(c, c.eax);  // 001A7436 push eax
        Push(c, 0xCE270885u);  // 001A7437 push 0xCE270885
        goto loc_001A759C;  // 001A743C jmp 0x001A759C
    }
    c.edx = c.esp + 0x14u;  // 001A7441 lea edx, [esp+0x14]
    Push(c, c.edx);  // 001A7445 push edx
    c.ecx = c.esp + 0x34u;  // 001A7446 lea ecx, [esp+0x34]
    CallAt(c, 0x0011A0D0, 0x001A744F);  // 001A744A call 0x0011A0D0
    c.ecx = R32(c.eax);  // 001A744F mov ecx, [eax]
    c.ebx = c.ebx | 0x40u;  // 001A7451 or ebx, 0x40
    ua = c.ecx; ub = c.ebp;
    W8(c.esp + 0x24u, uint8_t(0x7u));  // 001A7456 mov byte ptr [esp+0x24], 0x07
    W32(c.esp + 0x10u, c.ebx);  // 001A745B mov [esp+0x10], ebx
    if (ua != ub) {  // 001A745F jz 0x001A7498
        c.eax = c.esp + 0x18u;  // 001A7461 lea eax, [esp+0x18]
        Push(c, c.eax);  // 001A7465 push eax
        c.ecx = c.esp + 0x34u;  // 001A7466 lea ecx, [esp+0x34]
        CallAt(c, 0x0011A0D0, 0x001A746F);  // 001A746A call 0x0011A0D0
        Push(c, 0x826008u);  // 001A746F push 0x826008
        c.ebx = c.ebx | 0x80u;  // 001A7474 or ebx, 0x80
        Push(c, c.eax);  // 001A747A push eax
        W32(c.esp + 0x2Cu, 0x8u);  // 001A747B mov dword ptr [esp+0x2C], 0x08
        W32(c.esp + 0x18u, c.ebx);  // 001A7483 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x001A748C);  // 001A7487 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001A748C add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 001A7491 mov byte ptr [esp+0x34], 0x01
        if (ua != 0) goto loc_001A749D;  // 001A7496 jnz 0x001A749D
    }
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001A7498 mov byte ptr [esp+0x34], 0x00
loc_001A749D:
    ua = (c.ebx & 0xFF);
    W32(c.esp + 0x24u, 0x7u);  // 001A749F mov dword ptr [esp+0x24], 0x07
    if (int8_t(ua) < 0) {  // 001A74A7 jns 0x001A74BC
        c.ebx = c.ebx & 0xFFFFFF7Fu;  // 001A74A9 and ebx, 0xFFFFFF7F
        c.ecx = c.esp + 0x18u;  // 001A74AF lea ecx, [esp+0x18]
        W32(c.esp + 0x10u, c.ebx);  // 001A74B3 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x001A74BC);  // 001A74B7 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x40u;
    W32(c.esp + 0x24u, c.ebp);  // 001A74BF mov [esp+0x24], ebp
    if ((ua & ub) != 0) {  // 001A74C3 jz 0x001A74CE
        c.ecx = c.esp + 0x14u;  // 001A74C5 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x001A74CE);  // 001A74C9 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 001A74CE mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) != 0) goto loc_001A75A6;  // 001A74D4 jnz 0x001A75A6
    c.ecx = c.esp + 0x34u;  // 001A74DA lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 001A74DE push ecx
    c.ecx = c.esp + 0x34u;  // 001A74DF lea ecx, [esp+0x34]
    CallAt(c, 0x0011B2D0, 0x001A74E8);  // 001A74E3 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001A74E8 push 0x83208C
    Push(c, c.eax);  // 001A74ED push eax
    W8(c.esp + 0x2Cu, uint8_t(0x9u));  // 001A74EE mov byte ptr [esp+0x2C], 0x09
    CallAt(c, 0x0011D7C0, 0x001A74F8);  // 001A74F3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001A74F8 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 001A74FB lea ecx, [esp+0x34]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001A74FF mov bl, al
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 001A7501 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x001A750B);  // 001A7506 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001A750D jz 0x001A7532
        c.edx = c.esp + 0x34u;  // 001A750F lea edx, [esp+0x34]
        Push(c, 0x7F51B0u);  // 001A7513 push 0x7F51B0
        Push(c, c.edx);  // 001A7518 push edx
        CallAt(c, 0x0011D890, 0x001A751E);  // 001A7519 call 0x0011D890
        c.eax = R32(c.eax);  // 001A751E mov eax, [eax]
        Push(c, c.eax);  // 001A7520 push eax
        Push(c, 0x6730AE8u);  // 001A7521 push 0x6730AE8
        Push(c, c.esi);  // 001A7526 push esi
        CallAt(c, R32(0x9221BCu), 0x001A752D);  // 001A7527 call [0x009221BC]
        c.esp = c.esp + 0x14u;  // 001A752D add esp, 0x14
        goto loc_001A75A6;  // 001A7530 jmp 0x001A75A6
    }
    c.eax = c.esp + 0x34u;  // 001A7532 lea eax, [esp+0x34]
    Push(c, c.eax);  // 001A7536 push eax
    c.ecx = c.esp + 0x34u;  // 001A7537 lea ecx, [esp+0x34]
    CallAt(c, 0x0011B2D0, 0x001A7540);  // 001A753B call 0x0011B2D0
    Push(c, 0x832084u);  // 001A7540 push 0x832084
    Push(c, c.eax);  // 001A7545 push eax
    W8(c.esp + 0x2Cu, uint8_t(0xAu));  // 001A7546 mov byte ptr [esp+0x2C], 0x0A
    CallAt(c, 0x0011D7C0, 0x001A7550);  // 001A754B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001A7550 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 001A7553 lea ecx, [esp+0x34]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001A7557 mov bl, al
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 001A7559 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x001A7563);  // 001A755E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001A75A6;  // 001A7565 jz 0x001A75A6
    c.ecx = c.esp + 0x34u;  // 001A7567 lea ecx, [esp+0x34]
    Push(c, 0x825D90u);  // 001A756B push 0x825D90
    Push(c, c.ecx);  // 001A7570 push ecx
    CallAt(c, 0x0011D890, 0x001A7576);  // 001A7571 call 0x0011D890
    c.eax = R32(c.eax);  // 001A7576 mov eax, [eax]
    Push(c, c.eax);  // 001A7578 push eax
    Push(c, 0xCE270885u);  // 001A7579 push 0xCE270885
    Push(c, c.esi);  // 001A757E push esi
    CallAt(c, R32(0x9221BCu), 0x001A7585);  // 001A757F call [0x009221BC]
    Push(c, 0x7F5194u);  // 001A7585 push 0x7F5194
    c.edx = c.esp + 0x4Cu;  // 001A758A lea edx, [esp+0x4C]
    Push(c, c.edx);  // 001A758E push edx
loc_001A758F:
    CallAt(c, 0x0011D890, 0x001A7594);  // 001A758F call 0x0011D890
    c.eax = R32(c.eax);  // 001A7594 mov eax, [eax]
    Push(c, c.eax);  // 001A7596 push eax
    Push(c, 0x6730AE8u);  // 001A7597 push 0x6730AE8
loc_001A759C:
    Push(c, c.esi);  // 001A759C push esi
    CallAt(c, R32(0x9221BCu), 0x001A75A3);  // 001A759D call [0x009221BC]
    c.esp = c.esp + 0x28u;  // 001A75A3 add esp, 0x28
loc_001A75A6:
    c.ecx = c.esp + 0x38u;  // 001A75A6 lea ecx, [esp+0x38]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001A75AA mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001A75B7);  // 001A75B2 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 001A75B7 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 001A75BB pop edi
    c.esi = Pop(c);  // 001A75BC pop esi
    c.ebp = Pop(c);  // 001A75BD pop ebp
    W32(c.fs_base, c.ecx);  // 001A75BE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001A75C5 pop ebx
    c.esp = c.esp + 0x18u;  // 001A75C6 add esp, 0x18
    return Ret(c);  // 001A75C9 ret
}

// BroScr_SetPoseMovement (001A00C0): (an actor, a pose, a movement) its last pose, movement and times put in its fields, a 'wounded' pose turned to what the engine has, then the changer for this pose and movement called from the 3 by 3 table, and the times set again
void BroScr_SetPoseMovement(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 001A00C0 push ebx
    Push(c, c.ebp);  // 001A00C1 push ebp
    Push(c, c.esi);  // 001A00C2 push esi
    Push(c, c.edi);  // 001A00C3 push edi
    CallAt(c, R32(0x9223C4u), 0x001A00CA);  // 001A00C4 call [0x009223C4]
    c.ebx = R32(c.esp + 0x14u);  // 001A00CA mov ebx, [esp+0x14]
    Push(c, c.ebx);  // 001A00CE push ebx
    c.edi = c.eax;  // 001A00CF mov edi, eax
    CallAt(c, 0x0011DB20, 0x001A00D6);  // 001A00D1 call 0x0011DB20
    c.esi = c.eax;  // 001A00D6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A00D8 add esp, 0x04
    if (c.esi == 0) {  // 001A00DD jnz 0x001A00E4
        c.esi = 0x922E94u;  // 001A00DF mov esi, 0x922E94
    }
    Push(c, 0x521B4BF0u);  // 001A00E4 push 0x521B4BF0
    c.ecx = c.esi;  // 001A00E9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A00F0);  // 001A00EB call 0x0011DB70
    if (c.eax == 0) {  // 001A00F2 jnz 0x001A0106
        c.eax = R32(0x922EC0u);  // 001A00F4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A00F9 push eax
        Push(c, 0x521B4BF0u);  // 001A00FA push 0x521B4BF0
        c.ecx = c.esi;  // 001A00FF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0106);  // 001A0101 call 0x0011EA10
    }
    Push(c, c.ebx);  // 001A0106 push ebx
    W32(c.eax, c.edi);  // 001A0107 mov [eax], edi
    CallAt(c, R32(0x922DC0u), 0x001A010F);  // 001A0109 call [0x00922DC0]
    Push(c, c.ebx);  // 001A010F push ebx
    c.edi = c.eax;  // 001A0110 mov edi, eax
    CallAt(c, 0x0011DB20, 0x001A0117);  // 001A0112 call 0x0011DB20
    c.esi = c.eax;  // 001A0117 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001A0119 add esp, 0x08
    if (c.esi == 0) {  // 001A011E jnz 0x001A0125
        c.esi = 0x922E94u;  // 001A0120 mov esi, 0x922E94
    }
    Push(c, 0x6F631B0Eu);  // 001A0125 push 0x6F631B0E
    c.ecx = c.esi;  // 001A012A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A0131);  // 001A012C call 0x0011DB70
    if (c.eax == 0) {  // 001A0133 jnz 0x001A0147
        c.eax = R32(0x922EB4u);  // 001A0135 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A013A push eax
        Push(c, 0x6F631B0Eu);  // 001A013B push 0x6F631B0E
        c.ecx = c.esi;  // 001A0140 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0147);  // 001A0142 call 0x0011EA10
    }
    Push(c, c.ebx);  // 001A0147 push ebx
    W32(c.eax, c.edi);  // 001A0148 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x001A014F);  // 001A014A call 0x0011DB20
    c.esi = c.eax;  // 001A014F mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A0151 add esp, 0x04
    if (c.esi == 0) {  // 001A0156 jnz 0x001A015D
        c.esi = 0x922E94u;  // 001A0158 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001A015D push 0xCCEE5C1
    c.ecx = c.esi;  // 001A0162 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A0169);  // 001A0164 call 0x0011DB70
    c.edi = c.eax;  // 001A0169 mov edi, eax
    if (c.edi == 0) {  // 001A016D jnz 0x001A0183
        c.eax = R32(0x922EB4u);  // 001A016F mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A0174 push eax
        Push(c, 0xCCEE5C1u);  // 001A0175 push 0xCCEE5C1
        c.ecx = c.esi;  // 001A017A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0181);  // 001A017C call 0x0011EA10
        c.edi = c.eax;  // 001A0181 mov edi, eax
    }
    Push(c, c.ebx);  // 001A0183 push ebx
    CallAt(c, 0x0011DB20, 0x001A0189);  // 001A0184 call 0x0011DB20
    c.esi = c.eax;  // 001A0189 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A018B add esp, 0x04
    if (c.esi == 0) {  // 001A0190 jnz 0x001A0197
        c.esi = 0x922E94u;  // 001A0192 mov esi, 0x922E94
    }
    Push(c, 0xBAD1EF6Du);  // 001A0197 push 0xBAD1EF6D
    c.ecx = c.esi;  // 001A019C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A01A3);  // 001A019E call 0x0011DB70
    if (c.eax == 0) {  // 001A01A5 jnz 0x001A01B9
        c.eax = R32(0x922EB4u);  // 001A01A7 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A01AC push eax
        Push(c, 0xBAD1EF6Du);  // 001A01AD push 0xBAD1EF6D
        c.ecx = c.esi;  // 001A01B2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A01B9);  // 001A01B4 call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 001A01B9 mov ecx, [edi]
    Push(c, c.ecx);  // 001A01BB push ecx
    W32(c.eax, c.ecx);  // 001A01BC mov [eax], ecx
    W32(c.esp + 0x18u, c.esp);  // 001A01BE mov [esp+0x18], esp
    c.eax = c.esp;  // 001A01C2 mov eax, esp
    c.edx = c.esp + 0x18u;  // 001A01C4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 001A01C8 push edx
    W32(c.eax, c.ebx);  // 001A01C9 mov [eax], ebx
    CallAt(c, 0x001909A0, 0x001A01D0);  // 001A01CB call 0x001909A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A01D0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A01D2 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ebx);  // 001A01D7 push ebx
    if (ua != 0) {  // 001A01D8 jz 0x001A024F
        CallAt(c, 0x0011DB20, 0x001A01DF);  // 001A01DA call 0x0011DB20
        c.esi = c.eax;  // 001A01DF mov esi, eax
        c.esp = c.esp + 0x4u;  // 001A01E1 add esp, 0x04
        if (c.esi == 0) {  // 001A01E6 jnz 0x001A01ED
            c.esi = 0x922E94u;  // 001A01E8 mov esi, 0x922E94
        }
        Push(c, 0xB7F3F874u);  // 001A01ED push 0xB7F3F874
        c.ecx = c.esi;  // 001A01F2 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001A01F9);  // 001A01F4 call 0x0011DB70
        c.edi = c.eax;  // 001A01F9 mov edi, eax
        if (c.edi == 0) {  // 001A01FD jnz 0x001A0213
            c.eax = R32(0x922EB4u);  // 001A01FF mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001A0204 push eax
            Push(c, 0xB7F3F874u);  // 001A0205 push 0xB7F3F874
            c.ecx = c.esi;  // 001A020A mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001A0211);  // 001A020C call 0x0011EA10
            c.edi = c.eax;  // 001A0211 mov edi, eax
        }
        Push(c, c.ebx);  // 001A0213 push ebx
        CallAt(c, 0x0011DB20, 0x001A0219);  // 001A0214 call 0x0011DB20
        c.esi = c.eax;  // 001A0219 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001A021B add esp, 0x04
        if (c.esi == 0) {  // 001A0220 jnz 0x001A0227
            c.esi = 0x922E94u;  // 001A0222 mov esi, 0x922E94
        }
        Push(c, 0x4DE32B74u);  // 001A0227 push 0x4DE32B74
        c.ecx = c.esi;  // 001A022C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001A0233);  // 001A022E call 0x0011DB70
        if (c.eax == 0) {  // 001A0235 jnz 0x001A0249
            c.eax = R32(0x922EB4u);  // 001A0237 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001A023C push eax
            Push(c, 0x4DE32B74u);  // 001A023D push 0x4DE32B74
            c.ecx = c.esi;  // 001A0242 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001A0249);  // 001A0244 call 0x0011EA10
        }
        c.ecx = R32(c.edi);  // 001A0249 mov ecx, [edi]
        W32(c.eax, c.ecx);  // 001A024B mov [eax], ecx
        goto loc_001A028A;  // 001A024D jmp 0x001A028A
    }
    CallAt(c, 0x0011DB20, 0x001A0254);  // 001A024F call 0x0011DB20
    c.esi = c.eax;  // 001A0254 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A0256 add esp, 0x04
    if (c.esi == 0) {  // 001A025B jnz 0x001A0262
        c.esi = 0x922E94u;  // 001A025D mov esi, 0x922E94
    }
    Push(c, 0x4DE32B74u);  // 001A0262 push 0x4DE32B74
    c.ecx = c.esi;  // 001A0267 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A026E);  // 001A0269 call 0x0011DB70
    if (c.eax == 0) {  // 001A0270 jnz 0x001A0284
        c.eax = R32(0x922EB4u);  // 001A0272 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A0277 push eax
        Push(c, 0x4DE32B74u);  // 001A0278 push 0x4DE32B74
        c.ecx = c.esi;  // 001A027D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0284);  // 001A027F call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 001A0284 mov dword ptr [eax], 0x00
loc_001A028A:
    Push(c, c.ebx);  // 001A028A push ebx
    CallAt(c, 0x0011DB20, 0x001A0290);  // 001A028B call 0x0011DB20
    c.esi = c.eax;  // 001A0290 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A0292 add esp, 0x04
    if (c.esi == 0) {  // 001A0297 jnz 0x001A029E
        c.esi = 0x922E94u;  // 001A0299 mov esi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001A029E push 0x175567A8
    c.ecx = c.esi;  // 001A02A3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A02AA);  // 001A02A5 call 0x0011DB70
    c.edi = c.eax;  // 001A02AA mov edi, eax
    if (c.edi == 0) {  // 001A02AE jnz 0x001A02C4
        c.eax = R32(0x922EB4u);  // 001A02B0 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A02B5 push eax
        Push(c, 0x175567A8u);  // 001A02B6 push 0x175567A8
        c.ecx = c.esi;  // 001A02BB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A02C2);  // 001A02BD call 0x0011EA10
        c.edi = c.eax;  // 001A02C2 mov edi, eax
    }
    Push(c, c.ebx);  // 001A02C4 push ebx
    CallAt(c, 0x0011DB20, 0x001A02CA);  // 001A02C5 call 0x0011DB20
    c.esi = c.eax;  // 001A02CA mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A02CC add esp, 0x04
    if (c.esi == 0) {  // 001A02D1 jnz 0x001A02D8
        c.esi = 0x922E94u;  // 001A02D3 mov esi, 0x922E94
    }
    Push(c, 0x72E59FFDu);  // 001A02D8 push 0x72E59FFD
    c.ecx = c.esi;  // 001A02DD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A02E4);  // 001A02DF call 0x0011DB70
    if (c.eax == 0) {  // 001A02E6 jnz 0x001A02FA
        c.eax = R32(0x922EB4u);  // 001A02E8 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A02ED push eax
        Push(c, 0x72E59FFDu);  // 001A02EE push 0x72E59FFD
        c.ecx = c.esi;  // 001A02F3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A02FA);  // 001A02F5 call 0x0011EA10
    }
    c.edx = R32(c.edi);  // 001A02FA mov edx, [edi]
    Push(c, c.ebx);  // 001A02FC push ebx
    W32(c.eax, c.edx);  // 001A02FD mov [eax], edx
    CallAt(c, 0x0011DB20, 0x001A0304);  // 001A02FF call 0x0011DB20
    c.esi = c.eax;  // 001A0304 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A0306 add esp, 0x04
    if (c.esi == 0) {  // 001A030B jnz 0x001A0312
        c.esi = 0x922E94u;  // 001A030D mov esi, 0x922E94
    }
    Push(c, 0xDCE273FBu);  // 001A0312 push 0xDCE273FB
    c.ecx = c.esi;  // 001A0317 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A031E);  // 001A0319 call 0x0011DB70
    if (c.eax == 0) {  // 001A0320 jnz 0x001A0334
        c.eax = R32(0x922EB4u);  // 001A0322 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A0327 push eax
        Push(c, 0xDCE273FBu);  // 001A0328 push 0xDCE273FB
        c.ecx = c.esi;  // 001A032D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0334);  // 001A032F call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x18u);  // 001A0334 mov edi, [esp+0x18]
    c.ebp = R32(c.esp + 0x1Cu);  // 001A0338 mov ebp, [esp+0x1C]
    W32(c.eax, c.edi);  // 001A033C mov [eax], edi
    if (c.ebp != R32(0x922EB4u)) {  // 001A0344 jz 0x001A034A
        if (c.ebp != 0) goto loc_001A0382;  // 001A0348 jnz 0x001A0382
    }
    Push(c, c.ebx);  // 001A034A push ebx
    CallAt(c, 0x0011DB20, 0x001A0350);  // 001A034B call 0x0011DB20
    c.esi = c.eax;  // 001A0350 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A0352 add esp, 0x04
    if (c.esi == 0) {  // 001A0357 jnz 0x001A035E
        c.esi = 0x922E94u;  // 001A0359 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001A035E push 0xCCEE5C1
    c.ecx = c.esi;  // 001A0363 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A036A);  // 001A0365 call 0x0011DB70
    if (c.eax == 0) {  // 001A036C jnz 0x001A0380
        c.eax = R32(0x922EB4u);  // 001A036E mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A0373 push eax
        Push(c, 0xCCEE5C1u);  // 001A0374 push 0xCCEE5C1
        c.ecx = c.esi;  // 001A0379 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0380);  // 001A037B call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 001A0380 mov ebp, [eax]
loc_001A0382:
    Push(c, 0x825ED4u);  // 001A0382 push 0x825ED4
    c.ecx = c.esp + 0x18u;  // 001A0387 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001A0390);  // 001A038B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 001A0390 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x001A0399);  // 001A0394 call 0x0011D640
    ua = c.ebp; ub = R32(0x922EB4u);
    Push(c, c.ebx);  // 001A039F push ebx
    if (ua != ub) {  // 001A03A0 jz 0x001A03DB
        CallAt(c, 0x0011DB20, 0x001A03A7);  // 001A03A2 call 0x0011DB20
        c.esi = c.eax;  // 001A03A7 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001A03A9 add esp, 0x04
        if (c.esi == 0) {  // 001A03AE jnz 0x001A03B5
            c.esi = 0x922E94u;  // 001A03B0 mov esi, 0x922E94
        }
        Push(c, 0x358AD77Bu);  // 001A03B5 push 0x358AD77B
        c.ecx = c.esi;  // 001A03BA mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001A03C1);  // 001A03BC call 0x0011DB70
        if (c.eax == 0) {  // 001A03C3 jnz 0x001A03D7
            c.eax = R32(0x922EB4u);  // 001A03C5 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001A03CA push eax
            Push(c, 0x358AD77Bu);  // 001A03CB push 0x358AD77B
            c.ecx = c.esi;  // 001A03D0 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001A03D7);  // 001A03D2 call 0x0011EA10
        }
        W32(c.eax, c.ebp);  // 001A03D7 mov [eax], ebp
        goto loc_001A0416;  // 001A03D9 jmp 0x001A0416
    }
    CallAt(c, 0x0011DB20, 0x001A03E0);  // 001A03DB call 0x0011DB20
    c.esi = c.eax;  // 001A03E0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A03E2 add esp, 0x04
    if (c.esi == 0) {  // 001A03E7 jnz 0x001A03EE
        c.esi = 0x922E94u;  // 001A03E9 mov esi, 0x922E94
    }
    Push(c, 0x358AD77Bu);  // 001A03EE push 0x358AD77B
    c.ecx = c.esi;  // 001A03F3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A03FA);  // 001A03F5 call 0x0011DB70
    if (c.eax == 0) {  // 001A03FC jnz 0x001A0410
        c.eax = R32(0x922EB4u);  // 001A03FE mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A0403 push eax
        Push(c, 0x358AD77Bu);  // 001A0404 push 0x358AD77B
        c.ecx = c.esi;  // 001A0409 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0410);  // 001A040B call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 001A0410 mov dword ptr [eax], 0x00
loc_001A0416:
    Push(c, c.ebx);  // 001A0416 push ebx
    CallAt(c, R32(0x922DC0u), 0x001A041D);  // 001A0417 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001A041D add esp, 0x04
    if (c.eax == 0x19669CD9u) {  // 001A0425 jnz 0x001A043E
        Push(c, 0x825EBCu);  // 001A0427 push 0x825EBC
        c.ecx = c.esp + 0x18u;  // 001A042C lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x001A0435);  // 001A0430 call 0x0011EB50
        c.ecx = c.esp + 0x14u;  // 001A0435 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x001A043E);  // 001A0439 call 0x0011D640
    }
    if (c.edi != 0) goto loc_001A0476;  // 001A0440 jnz 0x001A0476
    Push(c, c.ebx);  // 001A0442 push ebx
    CallAt(c, R32(0x922DC0u), 0x001A0449);  // 001A0443 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001A0449 add esp, 0x04
    if (c.eax != 0x738B1A5u) goto loc_001A046A;  // 001A0451 jnz 0x001A046A
    if (c.ebp != 0x825EB4u) {  // 001A0459 jz 0x001A0463
        if (c.ebp != 0x825EB0u) goto loc_001A046A;  // 001A0461 jnz 0x001A046A
    }
    c.edi = 0xC1165808u;  // 001A0463 mov edi, 0xC1165808
    goto loc_001A0476;  // 001A0468 jmp 0x001A0476
loc_001A046A:
    Push(c, c.ebx);  // 001A046A push ebx
    CallAt(c, R32(0x922DC0u), 0x001A0471);  // 001A046B call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001A0471 add esp, 0x04
    c.edi = c.eax;  // 001A0474 mov edi, eax
loc_001A0476:
    ua = c.edi; ub = 0x70B89A4u;
    c.eax = R32(0x922EC0u);  // 001A047C mov eax, [0x00922EC0]
    if (ua == ub) {  // 001A0481 jnz 0x001A0487
        c.eax = 0u;  // 001A0483 xor eax, eax
        goto loc_001A04A3;  // 001A0485 jmp 0x001A04A3
    }
    if (c.edi == 0xC1165808u) {  // 001A048D jnz 0x001A0496
        c.eax = 0x3u;  // 001A048F mov eax, 0x03
        goto loc_001A04A3;  // 001A0494 jmp 0x001A04A3
    }
    if (c.edi != 0x738B1A5u) goto loc_001A04A3;  // 001A049C jnz 0x001A04A3
    c.eax = 0x6u;  // 001A049E mov eax, 0x06
loc_001A04A3:
    if (c.ebp == 0x385D90u) goto loc_001A04C1;  // 001A04A9 jz 0x001A04C1
    if (c.ebp == 0x3A09EBu) {  // 001A04B1 jnz 0x001A04B6
        c.eax = c.eax + 1u;  // 001A04B3 inc eax
        goto loc_001A04C1;  // 001A04B4 jmp 0x001A04C1
    }
    if (c.ebp != 0x1C6CEu) goto loc_001A04C1;  // 001A04BC jnz 0x001A04C1
    c.eax = c.eax + 0x2u;  // 001A04BE add eax, 0x02
loc_001A04C1:
    ua = c.eax; ub = 0x9u;
    c.ecx = R32(0x922EFCu);  // 001A04C4 mov ecx, [0x00922EFC]
    if (ua < ub) {  // 001A04CA jnb 0x001A04D5
        c.ecx = c.ecx + c.eax * 4 + 0x168u;  // 001A04CC lea ecx, [ecx+eax*4+0x168]
        goto loc_001A04DB;  // 001A04D3 jmp 0x001A04DB
    }
    c.ecx = c.ecx + 0x188u;  // 001A04D5 add ecx, 0x188
loc_001A04DB:
    Push(c, c.ecx);  // 001A04DB push ecx
    c.eax = c.esp;  // 001A04DC mov eax, esp
    W32(c.eax, c.ebx);  // 001A04DE mov [eax], ebx
    CallAt(c, R32(c.ecx), 0x001A04E2);  // 001A04E0 call [ecx]
    CallAt(c, R32(0x9223C4u), 0x001A04E8);  // 001A04E2 call [0x009223C4]
    Push(c, c.ebx);  // 001A04E8 push ebx
    c.edi = c.eax;  // 001A04E9 mov edi, eax
    CallAt(c, 0x0011DB20, 0x001A04F0);  // 001A04EB call 0x0011DB20
    c.esi = c.eax;  // 001A04F0 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001A04F2 add esp, 0x08
    if (c.esi == 0) {  // 001A04F7 jnz 0x001A04FE
        c.esi = 0x922E94u;  // 001A04F9 mov esi, 0x922E94
    }
    Push(c, 0x521B4BF0u);  // 001A04FE push 0x521B4BF0
    c.ecx = c.esi;  // 001A0503 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A050A);  // 001A0505 call 0x0011DB70
    if (c.eax == 0) {  // 001A050C jnz 0x001A0520
        c.eax = R32(0x922EC0u);  // 001A050E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A0513 push eax
        Push(c, 0x521B4BF0u);  // 001A0514 push 0x521B4BF0
        c.ecx = c.esi;  // 001A0519 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0520);  // 001A051B call 0x0011EA10
    }
    Push(c, c.ebx);  // 001A0520 push ebx
    W32(c.eax, c.edi);  // 001A0521 mov [eax], edi
    CallAt(c, R32(0x922DC0u), 0x001A0529);  // 001A0523 call [0x00922DC0]
    Push(c, c.ebx);  // 001A0529 push ebx
    c.edi = c.eax;  // 001A052A mov edi, eax
    CallAt(c, 0x0011DB20, 0x001A0531);  // 001A052C call 0x0011DB20
    c.esi = c.eax;  // 001A0531 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001A0533 add esp, 0x08
    if (c.esi == 0) {  // 001A0538 jnz 0x001A053F
        c.esi = 0x922E94u;  // 001A053A mov esi, 0x922E94
    }
    Push(c, 0xCBFFAC0Du);  // 001A053F push 0xCBFFAC0D
    c.ecx = c.esi;  // 001A0544 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A054B);  // 001A0546 call 0x0011DB70
    if (c.eax == 0) {  // 001A054D jnz 0x001A0561
        c.eax = R32(0x922EB4u);  // 001A054F mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A0554 push eax
        Push(c, 0xCBFFAC0Du);  // 001A0555 push 0xCBFFAC0D
        c.ecx = c.esi;  // 001A055A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0561);  // 001A055C call 0x0011EA10
    }
    Push(c, c.ebx);  // 001A0561 push ebx
    W32(c.eax, c.edi);  // 001A0562 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x001A0569);  // 001A0564 call 0x0011DB20
    c.esi = c.eax;  // 001A0569 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A056B add esp, 0x04
    if (c.esi == 0) {  // 001A0570 jnz 0x001A0577
        c.esi = 0x922E94u;  // 001A0572 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001A0577 push 0xCCEE5C1
    c.ecx = c.esi;  // 001A057C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A0583);  // 001A057E call 0x0011DB70
    c.edi = c.eax;  // 001A0583 mov edi, eax
    if (c.edi == 0) {  // 001A0587 jnz 0x001A059D
        c.eax = R32(0x922EB4u);  // 001A0589 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A058E push eax
        Push(c, 0xCCEE5C1u);  // 001A058F push 0xCCEE5C1
        c.ecx = c.esi;  // 001A0594 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A059B);  // 001A0596 call 0x0011EA10
        c.edi = c.eax;  // 001A059B mov edi, eax
    }
    Push(c, c.ebx);  // 001A059D push ebx
    CallAt(c, 0x0011DB20, 0x001A05A3);  // 001A059E call 0x0011DB20
    c.esi = c.eax;  // 001A05A3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A05A5 add esp, 0x04
    if (c.esi == 0) {  // 001A05AA jnz 0x001A05B1
        c.esi = 0x922E94u;  // 001A05AC mov esi, 0x922E94
    }
    Push(c, 0xCAEBA6A6u);  // 001A05B1 push 0xCAEBA6A6
    c.ecx = c.esi;  // 001A05B6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A05BD);  // 001A05B8 call 0x0011DB70
    if (c.eax == 0) {  // 001A05BF jnz 0x001A05DC
        c.eax = R32(0x922EB4u);  // 001A05C1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A05C6 push eax
        Push(c, 0xCAEBA6A6u);  // 001A05C7 push 0xCAEBA6A6
        c.ecx = c.esi;  // 001A05CC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A05D3);  // 001A05CE call 0x0011EA10
        c.ecx = R32(c.edi);  // 001A05D3 mov ecx, [edi]
        W32(c.eax, c.ecx);  // 001A05D5 mov [eax], ecx
        c.edi = Pop(c);  // 001A05D7 pop edi
        c.esi = Pop(c);  // 001A05D8 pop esi
        c.ebp = Pop(c);  // 001A05D9 pop ebp
        c.ebx = Pop(c);  // 001A05DA pop ebx
        return Ret(c);  // 001A05DB ret
    }
    c.edx = R32(c.edi);  // 001A05DC mov edx, [edi]
    c.edi = Pop(c);  // 001A05DE pop edi
    c.esi = Pop(c);  // 001A05DF pop esi
    c.ebp = Pop(c);  // 001A05E0 pop ebp
    W32(c.eax, c.edx);  // 001A05E1 mov [eax], edx
    c.ebx = Pop(c);  // 001A05E3 pop ebx
    return Ret(c);  // 001A05E4 ret
}

// BroScr_FallbackNodeThink (0019A9A0): (an actor, its fallback node name) script thread: goes to the node with its radius, waits for 'fallback', then to the next node in line; at the end counts itself in script_fallback and notifies 'fallback_arrived'
void BroScr_FallbackNodeThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0019A9A0 push 0xFFFFFFFF
    Push(c, 0x36FDB1u);  // 0019A9A2 push 0x36FDB1
    c.eax = R32(c.fs_base);  // 0019A9A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0019A9AD push eax
    W32(c.fs_base, c.esp);  // 0019A9AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0019A9B5 sub esp, 0x20
    Push(c, c.ebx);  // 0019A9B8 push ebx
    Push(c, c.ebp);  // 0019A9B9 push ebp
    Push(c, c.esi);  // 0019A9BA push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0019A9BB mov esi, [esp+0x3C]
    Push(c, c.edi);  // 0019A9BF push edi
    Push(c, 0x6730AE8u);  // 0019A9C0 push 0x6730AE8
    Push(c, c.esi);  // 0019A9C5 push esi
    CallAt(c, R32(0x922188u), 0x0019A9CC);  // 0019A9C6 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0019A9CC add esp, 0x08
    c.ebp = 0u;  // 0019A9CF xor ebp, ebp
    Push(c, 0x82DDA8u);  // 0019A9D1 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0019A9D6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.ebp);  // 0019A9DA mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x0019A9E3);  // 0019A9DE call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0019A9E3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0019A9E7 push eax
    c.ecx = c.esp + 0x44u;  // 0019A9E8 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebp);  // 0019A9EC mov [esp+0x3C], ebp
    CallAt(c, 0x00119E50, 0x0019A9F5);  // 0019A9F0 call 0x00119E50
    Push(c, c.ebp);  // 0019A9F5 push ebp
    Push(c, c.ebp);  // 0019A9F6 push ebp
    c.ecx = c.esp + 0x20u;  // 0019A9F7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0019A9FB push ecx
    Push(c, c.eax);  // 0019A9FC push eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0019A9FD mov byte ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9221CCu), 0x0019AA08);  // 0019AA02 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0019AA08 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebp;  // 0019AA0E cmovz eax, ebp
    c.ecx = c.esp + 0x1Cu;  // 0019AA11 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0019AA15 mov [esp+0x10], eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0019AA19 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0019AA23);  // 0019AA1E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0019AA23 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0019AA27 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0019AA34);  // 0019AA2F call 0x0011D640
    Push(c, c.esi);  // 0019AA34 push esi
    CallAt(c, 0x0011DB20, 0x0019AA3A);  // 0019AA35 call 0x0011DB20
    c.edi = c.eax;  // 0019AA3A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019AA3C add esp, 0x04
    if (c.edi == c.ebp) {  // 0019AA41 jnz 0x0019AA48
        c.edi = 0x922E94u;  // 0019AA43 mov edi, 0x922E94
    }
    Push(c, 0xA33A251Du);  // 0019AA48 push 0xA33A251D
    c.ecx = c.edi;  // 0019AA4D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019AA54);  // 0019AA4F call 0x0011DB70
    if (c.eax == c.ebp) {  // 0019AA56 jnz 0x0019AA65
        Push(c, c.ebp);  // 0019AA58 push ebp
        Push(c, 0xA33A251Du);  // 0019AA59 push 0xA33A251D
        c.ecx = c.edi;  // 0019AA5E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019AA65);  // 0019AA60 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 0019AA65 mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 0019AA69 mov [eax], edx
    c.eax = c.esp + 0x10u;  // 0019AA6B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0019AA6F push eax
    Push(c, c.esi);  // 0019AA70 push esi
    CallAt(c, R32(0x922688u), 0x0019AA77);  // 0019AA71 call [0x00922688]
    c.esp = c.esp + 0x4u;  // 0019AA77 add esp, 0x04
    W32(c.esp + 0x44u, c.esp);  // 0019AA7A mov [esp+0x44], esp
    c.eax = c.esp;  // 0019AA7E mov eax, esp
    c.ecx = c.esp + 0x44u;  // 0019AA80 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0019AA84 push ecx
    W32(c.eax, c.esi);  // 0019AA85 mov [eax], esi
    CallAt(c, 0x00194A70, 0x0019AA8C);  // 0019AA87 call 0x00194A70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0019AA8C mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0019AA8E add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0019AA93 jz 0x0019AAE5
        Push(c, 0x10u);  // 0019AA95 push 0x10
        CallAt(c, R32(0x922928u), 0x0019AA9D);  // 0019AA97 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 0019AA9D add esp, 0x04
        if (c.eax != c.ebp) {  // 0019AAA2 jz 0x0019AACF
            Push(c, c.ebp);  // 0019AAA4 push ebp
            Push(c, c.eax);  // 0019AAA5 push eax
            Push(c, c.esi);  // 0019AAA6 push esi
            W32(c.eax, 0x7F4AACu);  // 0019AAA7 mov dword ptr [eax], 0x7F4AAC
            W32(c.eax + 0x4u, 0x18BFF0u);  // 0019AAAD mov dword ptr [eax+0x04], 0x18BFF0
            Push(c, c.ebp);  // 0019AAB4 push ebp
            W32(c.eax + 0x8u, c.esi);  // 0019AAB5 mov [eax+0x08], esi
            c.edx = R32(c.esp + 0x20u);  // 0019AAB8 mov edx, [esp+0x20]
            Push(c, c.ebp);  // 0019AABC push ebp
            Push(c, c.ebp);  // 0019AABD push ebp
            W32(c.eax + 0xCu, c.edx);  // 0019AABE mov [eax+0x0C], edx
            CallAt(c, R32(0x92216Cu), 0x0019AAC7);  // 0019AAC1 call [0x0092216C]
            c.esp = c.esp + 0x18u;  // 0019AAC7 add esp, 0x18
            goto loc_0019AB77;  // 0019AACA jmp 0x0019AB77
        }
        Push(c, c.ebp);  // 0019AACF push ebp
        c.eax = 0u;  // 0019AAD0 xor eax, eax
        Push(c, c.eax);  // 0019AAD2 push eax
        Push(c, c.esi);  // 0019AAD3 push esi
        Push(c, c.ebp);  // 0019AAD4 push ebp
        Push(c, c.ebp);  // 0019AAD5 push ebp
        Push(c, c.ebp);  // 0019AAD6 push ebp
        CallAt(c, R32(0x92216Cu), 0x0019AADD);  // 0019AAD7 call [0x0092216C]
        c.esp = c.esp + 0x18u;  // 0019AADD add esp, 0x18
        goto loc_0019AB77;  // 0019AAE0 jmp 0x0019AB77
    }
    c.ecx = R32(c.esp + 0x10u);  // 0019AAE5 mov ecx, [esp+0x10]
    if (c.ecx == c.ebp) goto loc_0019AB0B;  // 0019AAEB jz 0x0019AB0B
    if (c.ecx == 0xFFFFFFFFu) goto loc_0019AB0B;  // 0019AAF0 jz 0x0019AB0B
    Push(c, c.ecx);  // 0019AAF2 push ecx
    CallAt(c, R32(0x922224u), 0x0019AAF9);  // 0019AAF3 call [0x00922224]
    c.ecx = R32(c.esp + 0x14u);  // 0019AAF9 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0019AAFD add esp, 0x04
    if (c.eax == 0) goto loc_0019AB0B;  // 0019AB02 jz 0x0019AB0B
    c.eax = 0x1u;  // 0019AB04 mov eax, 0x01
    goto loc_0019AB0D;  // 0019AB09 jmp 0x0019AB0D
loc_0019AB0B:
    c.eax = 0u;  // 0019AB0B xor eax, eax
loc_0019AB0D:
    SetLow8(c.eax, (c.eax != c.ebp) ? 1u : 0u);  // 0019AB0F setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0019AB68;  // 0019AB14 jz 0x0019AB68
    Push(c, c.ecx);  // 0019AB16 push ecx
    CallAt(c, R32(0x922AC8u), 0x0019AB1D);  // 0019AB17 call [0x00922AC8]
    x87_push(c, double(F(0x83EAFCu)));  // 0019AB1D fld [0x0083EAFC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0019AB23 fxch st1
    c.esp = c.esp + 0x4u;  // 0019AB25 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0019AB28 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0019AB2A fstp st0
    if (da > db) {  // 0019AB2C jbe 0x0019AB35
        c.eax = 0x1u;  // 0019AB2E mov eax, 0x01
        goto loc_0019AB37;  // 0019AB33 jmp 0x0019AB37
    }
    c.eax = 0u;  // 0019AB35 xor eax, eax
loc_0019AB37:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0019AB37 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0019AB42 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0019AB68;  // 0019AB46 jnp 0x0019AB68
    c.eax = R32(c.esp + 0x10u);  // 0019AB48 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0019AB4C push eax
    CallAt(c, R32(0x922AC8u), 0x0019AB53);  // 0019AB4D call [0x00922AC8]
    FstpF(c, c.esp + 0x44u);  // 0019AB53 fstp [esp+0x44]
    c.ecx = R32(c.esp + 0x44u);  // 0019AB57 mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 0019AB5B push ecx
    Push(c, c.esi);  // 0019AB5C push esi
    CallAt(c, R32(0x922DF4u), 0x0019AB63);  // 0019AB5D call [0x00922DF4]
    c.esp = c.esp + 0xCu;  // 0019AB63 add esp, 0x0C
    goto loc_0019AB77;  // 0019AB66 jmp 0x0019AB77
loc_0019AB68:
    Push(c, 0x44000000u);  // 0019AB68 push 0x44000000
    Push(c, c.esi);  // 0019AB6D push esi
    CallAt(c, R32(0x922DF4u), 0x0019AB74);  // 0019AB6E call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0019AB74 add esp, 0x08
loc_0019AB77:
    Push(c, 0x823550u);  // 0019AB77 push 0x823550
    Push(c, c.ecx);  // 0019AB7C push ecx
    c.eax = c.esp;  // 0019AB7D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0019AB7F mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0019AB83 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0019AB8A);  // 0019AB85 call 0x0011E750
    Push(c, 0x41A00000u);  // 0019AB8A push 0x41A00000
    Push(c, c.esi);  // 0019AB8F push esi
    CallAt(c, R32(0x922CBCu), 0x0019AB96);  // 0019AB90 call [0x00922CBC]
    c.eax = R32(0x922EF8u);  // 0019AB96 mov eax, [0x00922EF8]
    c.esp = c.esp + 0x10u;  // 0019AB9B add esp, 0x10
    if (c.eax != c.ebp) {  // 0019ABA0 jz 0x0019ABA7
        c.eax = c.eax + 0x4u;  // 0019ABA2 add eax, 0x04
        goto loc_0019ABA9;  // 0019ABA5 jmp 0x0019ABA9
    }
    c.eax = 0u;  // 0019ABA7 xor eax, eax
loc_0019ABA9:
    c.edi = R32(c.eax);  // 0019ABA9 mov edi, [eax]
    Push(c, 0x14u);  // 0019ABAB push 0x14
    CallAt(c, R32(0x922928u), 0x0019ABB3);  // 0019ABAD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0019ABB3 add esp, 0x04
    if (c.eax != c.ebp) {  // 0019ABB8 jz 0x0019ABD2
        W32(c.eax, 0x7F4AF4u);  // 0019ABBA mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x181BC0u);  // 0019ABC0 mov dword ptr [eax+0x04], 0x181BC0
        W32(c.eax + 0x8u, c.edi);  // 0019ABC7 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0019ABCA mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0019ABCD mov [eax+0x10], ebp
        goto loc_0019ABD4;  // 0019ABD0 jmp 0x0019ABD4
    }
    c.eax = 0u;  // 0019ABD2 xor eax, eax
loc_0019ABD4:
    Push(c, c.ebp);  // 0019ABD4 push ebp
    Push(c, c.eax);  // 0019ABD5 push eax
    Push(c, c.edi);  // 0019ABD6 push edi
    Push(c, c.ebp);  // 0019ABD7 push ebp
    Push(c, c.ebp);  // 0019ABD8 push ebp
    Push(c, c.ebp);  // 0019ABD9 push ebp
    CallAt(c, R32(0x92216Cu), 0x0019ABE0);  // 0019ABDA call [0x0092216C]
    c.edx = c.esp + 0x34u;  // 0019ABE0 lea edx, [esp+0x34]
    Push(c, 0x823550u);  // 0019ABE4 push 0x823550
    Push(c, c.edx);  // 0019ABE9 push edx
    CallAt(c, 0x0011A6B0, 0x0019ABEF);  // 0019ABEA call 0x0011A6B0
    Push(c, 0x82E058u);  // 0019ABEF push 0x82E058
    Push(c, c.eax);  // 0019ABF4 push eax
    W32(c.esp + 0x60u, 0x2u);  // 0019ABF5 mov dword ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D7C0, 0x0019AC02);  // 0019ABFD call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0019AC02 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0019AC05 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0019AC08 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0019AC0C mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 0019AC0E mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0019AC17);  // 0019AC12 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0019AC4D;  // 0019AC19 jz 0x0019AC4D
    Push(c, 0xCu);  // 0019AC1B push 0x0C
    CallAt(c, R32(0x922928u), 0x0019AC23);  // 0019AC1D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0019AC23 add esp, 0x04
    if (c.eax != c.ebp) {  // 0019AC28 jz 0x0019AC3C
        W32(c.eax, 0x7F5BA0u);  // 0019AC2A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x19A930u);  // 0019AC30 mov dword ptr [eax+0x04], 0x19A930
        W32(c.eax + 0x8u, c.esi);  // 0019AC37 mov [eax+0x08], esi
        goto loc_0019AC3E;  // 0019AC3A jmp 0x0019AC3E
    }
    c.eax = 0u;  // 0019AC3C xor eax, eax
loc_0019AC3E:
    Push(c, c.ebp);  // 0019AC3E push ebp
    Push(c, c.eax);  // 0019AC3F push eax
    Push(c, c.esi);  // 0019AC40 push esi
    Push(c, c.ebp);  // 0019AC41 push ebp
    Push(c, c.ebp);  // 0019AC42 push ebp
    Push(c, c.ebp);  // 0019AC43 push ebp
    CallAt(c, R32(0x92216Cu), 0x0019AC4A);  // 0019AC44 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0019AC4A add esp, 0x18
loc_0019AC4D:
    c.eax = c.esp + 0x18u;  // 0019AC4D lea eax, [esp+0x18]
    Push(c, c.eax);  // 0019AC51 push eax
    c.ecx = c.esp + 0x14u;  // 0019AC52 lea ecx, [esp+0x14]
    CallAt(c, 0x00119A80, 0x0019AC5B);  // 0019AC56 call 0x00119A80
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x18u;  // 0019AC5D lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0019AC61 setnz bl
    CallAt(c, 0x0011D640, 0x0019AC69);  // 0019AC64 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0019AE44;  // 0019AC6B jz 0x0019AE44
    Push(c, 0x82DDA8u);  // 0019AC71 push 0x82DDA8
    c.ecx = c.esp + 0x44u;  // 0019AC76 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0019AC7F);  // 0019AC7A call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0019AC7F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0019AC83 push ecx
    c.ecx = c.esp + 0x14u;  // 0019AC84 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0x3u);  // 0019AC88 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x00119A80, 0x0019AC95);  // 0019AC90 call 0x00119A80
    Push(c, c.ebp);  // 0019AC95 push ebp
    Push(c, c.ebp);  // 0019AC96 push ebp
    c.edx = c.esp + 0x48u;  // 0019AC97 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0019AC9B push edx
    Push(c, c.eax);  // 0019AC9C push eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0019AC9D mov byte ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221CCu), 0x0019ACA8);  // 0019ACA2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0019ACA8 add esp, 0x10
    if (c.eax == c.edi) c.eax = c.ebp;  // 0019ACAD cmovz eax, ebp
    c.ecx = c.esp + 0x20u;  // 0019ACB0 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 0019ACB4 mov [esp+0x10], eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0019ACB8 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0019ACC2);  // 0019ACBD call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 0019ACC2 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.edi);  // 0019ACC6 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0019ACCF);  // 0019ACCA call 0x0011D640
    Push(c, c.esi);  // 0019ACCF push esi
    CallAt(c, 0x0011DB20, 0x0019ACD5);  // 0019ACD0 call 0x0011DB20
    c.edi = c.eax;  // 0019ACD5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019ACD7 add esp, 0x04
    if (c.edi == c.ebp) {  // 0019ACDC jnz 0x0019ACE3
        c.edi = 0x922E94u;  // 0019ACDE mov edi, 0x922E94
    }
    Push(c, 0xA33A251Du);  // 0019ACE3 push 0xA33A251D
    c.ecx = c.edi;  // 0019ACE8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019ACEF);  // 0019ACEA call 0x0011DB70
    if (c.eax == c.ebp) {  // 0019ACF1 jnz 0x0019AD00
        Push(c, c.ebp);  // 0019ACF3 push ebp
        Push(c, 0xA33A251Du);  // 0019ACF4 push 0xA33A251D
        c.ecx = c.edi;  // 0019ACF9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019AD00);  // 0019ACFB call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 0019AD00 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 0019AD04 push esi
    W32(c.eax, c.ecx);  // 0019AD05 mov [eax], ecx
    CallAt(c, R32(0x922D08u), 0x0019AD0D);  // 0019AD07 call [0x00922D08]
    FstpF(c, c.esp + 0x28u);  // 0019AD0D fstp [esp+0x28]
    Push(c, c.esi);  // 0019AD11 push esi
    CallAt(c, 0x0011DB20, 0x0019AD17);  // 0019AD12 call 0x0011DB20
    c.edi = c.eax;  // 0019AD17 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0019AD19 add esp, 0x08
    if (c.edi == c.ebp) {  // 0019AD1E jnz 0x0019AD25
        c.edi = 0x922E94u;  // 0019AD20 mov edi, 0x922E94
    }
    Push(c, 0x62271501u);  // 0019AD25 push 0x62271501
    c.ecx = c.edi;  // 0019AD2A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019AD31);  // 0019AD2C call 0x0011DB70
    c.ecx = c.eax;  // 0019AD31 mov ecx, eax
    if (c.ecx == c.ebp) {  // 0019AD35 jnz 0x0019AD4B
        c.eax = R32(0x922EC0u);  // 0019AD37 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019AD3C push eax
        Push(c, 0x62271501u);  // 0019AD3D push 0x62271501
        c.ecx = c.edi;  // 0019AD42 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019AD49);  // 0019AD44 call 0x0011EA10
        c.ecx = c.eax;  // 0019AD49 mov ecx, eax
    }
    c.edx = R32(c.esp + 0x24u);  // 0019AD4B mov edx, [esp+0x24]
    W32(c.esp + 0x14u, c.edx);  // 0019AD4F mov [esp+0x14], edx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0019AD53 movss xmm0, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0019AD60 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0019AD64 jnp 0x0019AD6E
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0019AD66 cvttss2si eax, xmm0
        W32(c.ecx, c.eax);  // 0019AD6A mov [ecx], eax
        goto loc_0019AD76;  // 0019AD6C jmp 0x0019AD76
    }
    c.edx = R32(0x922EC0u);  // 0019AD6E mov edx, [0x00922EC0]
    W32(c.ecx, c.edx);  // 0019AD74 mov [ecx], edx
loc_0019AD76:
    Push(c, 0x43FA0000u);  // 0019AD76 push 0x43FA0000
    Push(c, c.esi);  // 0019AD7B push esi
    CallAt(c, R32(0x922D0Cu), 0x0019AD82);  // 0019AD7C call [0x00922D0C]
    c.eax = c.esp + 0x18u;  // 0019AD82 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0019AD86 push eax
    Push(c, c.esi);  // 0019AD87 push esi
    CallAt(c, R32(0x922688u), 0x0019AD8E);  // 0019AD88 call [0x00922688]
    Push(c, 0xCu);  // 0019AD8E push 0x0C
    CallAt(c, R32(0x922928u), 0x0019AD96);  // 0019AD90 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0019AD96 add esp, 0x14
    if (c.eax != c.ebp) {  // 0019AD9B jz 0x0019ADAF
        W32(c.eax, 0x7F5BA0u);  // 0019AD9D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x19A500u);  // 0019ADA3 mov dword ptr [eax+0x04], 0x19A500
        W32(c.eax + 0x8u, c.esi);  // 0019ADAA mov [eax+0x08], esi
        goto loc_0019ADB1;  // 0019ADAD jmp 0x0019ADB1
    }
    c.eax = 0u;  // 0019ADAF xor eax, eax
loc_0019ADB1:
    Push(c, c.ebp);  // 0019ADB1 push ebp
    Push(c, c.eax);  // 0019ADB2 push eax
    Push(c, c.esi);  // 0019ADB3 push esi
    Push(c, c.ebp);  // 0019ADB4 push ebp
    Push(c, c.ebp);  // 0019ADB5 push ebp
    Push(c, c.ebp);  // 0019ADB6 push ebp
    CallAt(c, R32(0x92216Cu), 0x0019ADBD);  // 0019ADB7 call [0x0092216C]
    c.eax = R32(c.esp + 0x28u);  // 0019ADBD mov eax, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0019ADC1 add esp, 0x18
    if (c.eax == c.ebp) goto loc_0019AB77;  // 0019ADC6 jz 0x0019AB77
    if (c.eax == 0xFFFFFFFFu) goto loc_0019AB77;  // 0019ADCF jz 0x0019AB77
    Push(c, c.eax);  // 0019ADD5 push eax
    CallAt(c, R32(0x922224u), 0x0019ADDC);  // 0019ADD6 call [0x00922224]
    c.esp = c.esp + 0x4u;  // 0019ADDC add esp, 0x04
    if (c.eax == 0) goto loc_0019AB77;  // 0019ADE1 jz 0x0019AB77
    c.ecx = R32(c.esp + 0x10u);  // 0019ADE7 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 0019ADEB push ecx
    CallAt(c, R32(0x922AC8u), 0x0019ADF2);  // 0019ADEC call [0x00922AC8]
    x87_push(c, double(F(0x83EAFCu)));  // 0019ADF2 fld [0x0083EAFC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0019ADF8 fxch st1
    c.esp = c.esp + 0x4u;  // 0019ADFA add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0019ADFD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0019ADFF fstp st0
    if (da > db) {  // 0019AE01 jbe 0x0019AE0A
        c.eax = 0x1u;  // 0019AE03 mov eax, 0x01
        goto loc_0019AE0C;  // 0019AE08 jmp 0x0019AE0C
    }
    c.eax = 0u;  // 0019AE0A xor eax, eax
loc_0019AE0C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0019AE0C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0019AE17 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0019AB77;  // 0019AE1B jnp 0x0019AB77
    c.edx = R32(c.esp + 0x10u);  // 0019AE21 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0019AE25 push edx
    CallAt(c, R32(0x922AC8u), 0x0019AE2C);  // 0019AE26 call [0x00922AC8]
    FstpF(c, c.esp + 0x2Cu);  // 0019AE2C fstp [esp+0x2C]
    c.eax = R32(c.esp + 0x2Cu);  // 0019AE30 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0019AE34 push eax
    Push(c, c.esi);  // 0019AE35 push esi
    CallAt(c, R32(0x922DF4u), 0x0019AE3C);  // 0019AE36 call [0x00922DF4]
    c.esp = c.esp + 0xCu;  // 0019AE3C add esp, 0x0C
    goto loc_0019AB77;  // 0019AE3F jmp 0x0019AB77
loc_0019AE44:
    Push(c, 0x825D68u);  // 0019AE44 push 0x825D68
    c.ecx = c.esp + 0x18u;  // 0019AE49 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0019AE52);  // 0019AE4D call 0x0011EB50
    Push(c, c.esi);  // 0019AE52 push esi
    W32(c.esp + 0x3Cu, 0x5u);  // 0019AE53 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011DB20, 0x0019AE60);  // 0019AE5B call 0x0011DB20
    c.esi = c.eax;  // 0019AE60 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019AE62 add esp, 0x04
    if (c.esi == c.ebp) {  // 0019AE67 jnz 0x0019AE6E
        c.esi = 0x922E94u;  // 0019AE69 mov esi, 0x922E94
    }
    Push(c, 0x8BBE4822u);  // 0019AE6E push 0x8BBE4822
    c.ecx = c.esi;  // 0019AE73 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0019AE7A);  // 0019AE75 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0019AE7C jnz 0x0019AE90
        c.eax = R32(0x922EC0u);  // 0019AE7E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019AE83 push eax
        Push(c, 0x8BBE4822u);  // 0019AE84 push 0x8BBE4822
        c.ecx = c.esi;  // 0019AE89 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019AE90);  // 0019AE8B call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0019AE90 mov eax, [eax]
    Push(c, c.eax);  // 0019AE92 push eax
    c.ecx = c.esp + 0x18u;  // 0019AE93 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EC30, 0x0019AE9C);  // 0019AE97 call 0x0011EC30
    c.eax = R32(0x922EF8u);  // 0019AE9C mov eax, [0x00922EF8]
    if (c.eax != c.ebp) {  // 0019AEA3 jz 0x0019AEAA
        c.esi = c.eax + 0x4u;  // 0019AEA5 lea esi, [eax+0x04]
        goto loc_0019AEAC;  // 0019AEA8 jmp 0x0019AEAC
    }
    c.esi = 0u;  // 0019AEAA xor esi, esi
loc_0019AEAC:
    c.ecx = c.esp + 0x14u;  // 0019AEAC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0019AEB0 push ecx
    c.edx = c.esp + 0x30u;  // 0019AEB1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0019AEB5 push edx
    CallAt(c, 0x0011D8B0, 0x0019AEBB);  // 0019AEB6 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0019AEBB mov eax, [eax]
    c.ecx = R32(c.esi);  // 0019AEBD mov ecx, [esi]
    Push(c, c.eax);  // 0019AEBF push eax
    Push(c, c.ecx);  // 0019AEC0 push ecx
    CallAt(c, R32(0x9221A4u), 0x0019AEC7);  // 0019AEC1 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0019AEC7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0019AECA lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.edi);  // 0019AECE mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0019AED7);  // 0019AED2 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0019AED7 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0019AEDB pop edi
    c.esi = Pop(c);  // 0019AEDC pop esi
    c.ebp = Pop(c);  // 0019AEDD pop ebp
    W32(c.fs_base, c.ecx);  // 0019AEDE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0019AEE5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0019AEE6 add esp, 0x2C
    return Ret(c);  // 0019AEE9 ret
}

// BroScr_FriendlyChainThink (001B3450): script thread of a friend that follows: picks its place in the array of chain spots, a random one when it starts anew, goes there with the node's radius, waits for the goal and takes the node nearest
void BroScr_FriendlyChainThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x24u;  // 001B3450 sub esp, 0x24
    Push(c, c.ebx);  // 001B3453 push ebx
    Push(c, c.ebp);  // 001B3454 push ebp
    Push(c, c.esi);  // 001B3455 push esi
    c.esi = R32(c.esp + 0x34u);  // 001B3456 mov esi, [esp+0x34]
    Push(c, c.edi);  // 001B345A push edi
    Push(c, c.esi);  // 001B345B push esi
    CallAt(c, R32(0x922B90u), 0x001B3462);  // 001B345C call [0x00922B90]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B3462 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAF4u));  // 001B3466 mulss xmm0, [0x0083EAF4]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001B346E cvttss2si eax, xmm0
    Push(c, c.eax);  // 001B3472 push eax
    Push(c, c.esi);  // 001B3473 push esi
    CallAt(c, R32(0x922B94u), 0x001B347A);  // 001B3474 call [0x00922B94]
    Push(c, 0xB633D42Eu);  // 001B347A push 0xB633D42E
    Push(c, c.esi);  // 001B347F push esi
    CallAt(c, R32(0x922188u), 0x001B3486);  // 001B3480 call [0x00922188]
    Push(c, 0x6730AE8u);  // 001B3486 push 0x6730AE8
    Push(c, c.esi);  // 001B348B push esi
    CallAt(c, R32(0x922188u), 0x001B3492);  // 001B348C call [0x00922188]
    c.ebx = R32(c.esp + 0x58u);  // 001B3492 mov ebx, [esp+0x58]
    Push(c, c.ebx);  // 001B3496 push ebx
    CallAt(c, 0x0011DB20, 0x001B349C);  // 001B3497 call 0x0011DB20
    c.ebp = 0u;  // 001B349C xor ebp, ebp
    c.esp = c.esp + 0x20u;  // 001B349E add esp, 0x20
    if (c.eax == c.ebp) {  // 001B34A3 jnz 0x001B34AA
        c.eax = 0x922E94u;  // 001B34A5 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B34AA push 0x605894E
    c.ecx = c.eax;  // 001B34AF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B34B6);  // 001B34B1 call 0x0045CD50
    c.esi = c.eax;  // 001B34B6 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001B34BB jnbe 0x001B34C8
        Push(c, 0x4u);  // 001B34BD push 0x04
        Push(c, 0x1u);  // 001B34BF push 0x01
        c.ecx = c.esi;  // 001B34C1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B34C8);  // 001B34C3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B34C8 mov esi, [esi]
    Push(c, c.ecx);  // 001B34CA push ecx
    c.ecx = R32(c.esi);  // 001B34CB mov ecx, [esi]
    c.eax = c.esp;  // 001B34CD mov eax, esp
    c.edx = c.esp + 0x17u;  // 001B34CF lea edx, [esp+0x17]
    Push(c, c.edx);  // 001B34D3 push edx
    W32(c.eax, c.ecx);  // 001B34D4 mov [eax], ecx
    CallAt(c, 0x00190490, 0x001B34DB);  // 001B34D6 call 0x00190490
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B34DB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B34DD add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001B35F8;  // 001B34E2 jz 0x001B35F8
    Push(c, c.ebx);  // 001B34E8 push ebx
    CallAt(c, 0x0011DB20, 0x001B34EE);  // 001B34E9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B34EE add esp, 0x04
    if (c.eax == c.ebp) {  // 001B34F3 jnz 0x001B34FA
        c.eax = 0x922E94u;  // 001B34F5 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B34FA push 0x605894E
    c.ecx = c.eax;  // 001B34FF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3506);  // 001B3501 call 0x0045CD50
    c.esi = c.eax;  // 001B3506 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001B350B jnbe 0x001B3518
        Push(c, 0x4u);  // 001B350D push 0x04
        Push(c, 0x1u);  // 001B350F push 0x01
        c.ecx = c.esi;  // 001B3511 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3518);  // 001B3513 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B3518 mov esi, [esi]
    c.esi = R32(c.esi);  // 001B351A mov esi, [esi]
    Push(c, c.esi);  // 001B351C push esi
    CallAt(c, 0x0011DB20, 0x001B3522);  // 001B351D call 0x0011DB20
    c.esi = c.eax;  // 001B3522 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B3524 add esp, 0x04
    if (c.esi == c.ebp) {  // 001B3529 jnz 0x001B3530
        c.esi = 0x922E94u;  // 001B352B mov esi, 0x922E94
    }
    Push(c, 0x2266F963u);  // 001B3530 push 0x2266F963
    c.ecx = c.esi;  // 001B3535 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B353C);  // 001B3537 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001B353E jnz 0x001B3552
        c.eax = R32(0x922EC0u);  // 001B3540 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B3545 push eax
        Push(c, 0x2266F963u);  // 001B3546 push 0x2266F963
        c.ecx = c.esi;  // 001B354B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B3552);  // 001B354D call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001B3552 cvtsi2ss xmm0, [eax]
    if (c.xmm[0].f[0] > F(0x7E5BF0u)) {  // 001B355D jbe 0x001B3566
        c.eax = 0x1u;  // 001B355F mov eax, 0x01
        goto loc_001B3568;  // 001B3564 jmp 0x001B3568
    }
    c.eax = 0u;  // 001B3566 xor eax, eax
loc_001B3568:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B3568 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001B3573 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B35F8;  // 001B3577 jnp 0x001B35F8
    Push(c, c.ebx);  // 001B3579 push ebx
    CallAt(c, 0x0011DB20, 0x001B357F);  // 001B357A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B357F add esp, 0x04
    if (c.eax == c.ebp) {  // 001B3584 jnz 0x001B358B
        c.eax = 0x922E94u;  // 001B3586 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B358B push 0x605894E
    c.ecx = c.eax;  // 001B3590 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3597);  // 001B3592 call 0x0045CD50
    c.esi = c.eax;  // 001B3597 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001B359C jnbe 0x001B35A9
        Push(c, 0x4u);  // 001B359E push 0x04
        Push(c, 0x1u);  // 001B35A0 push 0x01
        c.ecx = c.esi;  // 001B35A2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B35A9);  // 001B35A4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B35A9 mov esi, [esi]
    Push(c, c.ecx);  // 001B35AB push ecx
    c.ecx = R32(c.esi);  // 001B35AC mov ecx, [esi]
    c.eax = c.esp;  // 001B35AE mov eax, esp
    W32(c.eax, c.ecx);  // 001B35B0 mov [eax], ecx
    CallAt(c, 0x00190450, 0x001B35B7);  // 001B35B2 call 0x00190450
    Push(c, c.ebx);  // 001B35B7 push ebx
    CallAt(c, 0x0011DB20, 0x001B35BD);  // 001B35B8 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 001B35BD add esp, 0x08
    if (c.eax == c.ebp) {  // 001B35C2 jnz 0x001B35C9
        c.eax = 0x922E94u;  // 001B35C4 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B35C9 push 0x605894E
    c.ecx = c.eax;  // 001B35CE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B35D5);  // 001B35D0 call 0x0045CD50
    c.esi = c.eax;  // 001B35D5 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001B35DA jnbe 0x001B35E7
        Push(c, 0x4u);  // 001B35DC push 0x04
        Push(c, 0x1u);  // 001B35DE push 0x01
        c.ecx = c.esi;  // 001B35E0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B35E7);  // 001B35E2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B35E7 mov esi, [esi]
    c.edx = R32(c.esi);  // 001B35E9 mov edx, [esi]
    Push(c, c.ecx);  // 001B35EB push ecx
    c.eax = c.esp;  // 001B35EC mov eax, esp
    W32(c.eax, c.edx);  // 001B35EE mov [eax], edx
    CallAt(c, 0x00190450, 0x001B35F5);  // 001B35F0 call 0x00190450
    c.esp = c.esp + 0x4u;  // 001B35F5 add esp, 0x04
loc_001B35F8:
    W32(c.esp + 0x14u, c.ebp);  // 001B35F8 mov [esp+0x14], ebp
    c.edi = 0x1u;  // 001B35FC mov edi, 0x01
loc_001B3601:
    Push(c, c.ebx);  // 001B3601 push ebx
    CallAt(c, 0x0011DB20, 0x001B3607);  // 001B3602 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3607 add esp, 0x04
    if (c.eax == 0) {  // 001B360C jnz 0x001B3613
        c.eax = 0x922E94u;  // 001B360E mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3613 push 0x8969D6D6
    c.ecx = c.eax;  // 001B3618 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B361F);  // 001B361A call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 001B361F mov eax, [eax+0x08]
    c.edx = 0u;  // 001B3622 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 001B3624 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001B3629 setl dl
    c.eax = c.edx;  // 001B362C mov eax, edx
    if (c.eax == 0) goto loc_001B3755;  // 001B3630 jz 0x001B3755
    Push(c, c.ebx);  // 001B3636 push ebx
    CallAt(c, 0x0011DB20, 0x001B363C);  // 001B3637 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B363C add esp, 0x04
    if (c.eax == 0) {  // 001B3641 jnz 0x001B3648
        c.eax = 0x922E94u;  // 001B3643 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3648 push 0x8969D6D6
    c.ecx = c.eax;  // 001B364D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3654);  // 001B364F call 0x0045CD50
    c.esi = c.eax;  // 001B3654 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 001B3656 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 001B3659 lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 001B365E jb 0x001B366C
        c.eax = c.edi + 0x3u;  // 001B3660 lea eax, [edi+0x03]
        Push(c, c.eax);  // 001B3663 push eax
        Push(c, c.edi);  // 001B3664 push edi
        c.ecx = c.esi;  // 001B3665 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B366C);  // 001B3667 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B366C mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 001B366E mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 001B3671 add eax, ebp
    Push(c, c.ecx);  // 001B3673 push ecx
    CallAt(c, R32(0x922214u), 0x001B367A);  // 001B3674 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B367A add esp, 0x04
    if (c.eax == 0) goto loc_001B3748;  // 001B367F jz 0x001B3748
    c.edx = R32(c.esp + 0x3Cu);  // 001B3685 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 001B3689 push edx
    CallAt(c, 0x0011DB20, 0x001B368F);  // 001B368A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B368F add esp, 0x04
    if (c.eax == 0) {  // 001B3694 jnz 0x001B369B
        c.eax = 0x922E94u;  // 001B3696 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B369B push 0x8969D6D6
    c.ecx = c.eax;  // 001B36A0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B36A7);  // 001B36A2 call 0x0045CD50
    c.esi = c.eax;  // 001B36A7 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 001B36AC jb 0x001B36BA
        c.eax = c.edi + 0x3u;  // 001B36AE lea eax, [edi+0x03]
        Push(c, c.eax);  // 001B36B1 push eax
        Push(c, c.edi);  // 001B36B2 push edi
        c.ecx = c.esi;  // 001B36B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B36BA);  // 001B36B5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B36BA mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 001B36BC add eax, ebp
    c.eax = R32(c.eax);  // 001B36BE mov eax, [eax]
    Push(c, c.eax);  // 001B36C0 push eax
    CallAt(c, R32(0x922210u), 0x001B36C7);  // 001B36C1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001B36C7 add esp, 0x04
    if (c.eax == 0) goto loc_001B3748;  // 001B36CC jz 0x001B3748
    c.ecx = R32(c.esp + 0x3Cu);  // 001B36CE mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001B36D2 push ecx
    CallAt(c, 0x0011DB20, 0x001B36D8);  // 001B36D3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B36D8 add esp, 0x04
    if (c.eax == 0) {  // 001B36DD jnz 0x001B36E4
        c.eax = 0x922E94u;  // 001B36DF mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B36E4 push 0x8969D6D6
    c.ecx = c.eax;  // 001B36E9 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B36F0);  // 001B36EB call 0x0045CD50
    c.esi = c.eax;  // 001B36F0 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 001B36F5 jb 0x001B3703
        c.edx = c.edi + 0x3u;  // 001B36F7 lea edx, [edi+0x03]
        Push(c, c.edx);  // 001B36FA push edx
        Push(c, c.edi);  // 001B36FB push edi
        c.ecx = c.esi;  // 001B36FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3703);  // 001B36FE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3703 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 001B3705 add eax, ebp
    c.eax = R32(c.eax);  // 001B3707 mov eax, [eax]
    Push(c, c.eax);  // 001B3709 push eax
    CallAt(c, 0x0011DB20, 0x001B370F);  // 001B370A call 0x0011DB20
    c.esi = c.eax;  // 001B370F mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B3711 add esp, 0x04
    if (c.esi == 0) {  // 001B3716 jnz 0x001B371D
        c.esi = 0x922E94u;  // 001B3718 mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001B371D push 0x94CE2DCB
    c.ecx = c.esi;  // 001B3722 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B3729);  // 001B3724 call 0x0011DB70
    if (c.eax == 0) {  // 001B372B jnz 0x001B373F
        c.eax = R32(0x922EC0u);  // 001B372D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B3732 push eax
        Push(c, 0x94CE2DCBu);  // 001B3733 push 0x94CE2DCB
        c.ecx = c.esi;  // 001B3738 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B373F);  // 001B373A call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_001B3748;  // 001B3742 jnz 0x001B3748
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 001B3744 inc [esp+0x14]
loc_001B3748:
    c.ebx = R32(c.esp + 0x3Cu);  // 001B3748 mov ebx, [esp+0x3C]
    c.edi = c.edi + 1u;  // 001B374C inc edi
    c.ebp = c.ebp + 0x4u;  // 001B374D add ebp, 0x04
    goto loc_001B3601;  // 001B3750 jmp 0x001B3601
loc_001B3755:
    c.ecx = R32(c.esp + 0x14u);  // 001B3755 mov ecx, [esp+0x14]
    c.edx = R32(0x8CD778u);  // 001B3759 mov edx, [0x008CD778]
    c.eax = 0u;  // 001B375F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 001B3763 setl al
    if (c.eax != 0) goto loc_001B386B;  // 001B3768 jnz 0x001B386B
    Push(c, c.ebx);  // 001B376E push ebx
    CallAt(c, 0x0011DB20, 0x001B3774);  // 001B376F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3774 add esp, 0x04
    if (c.eax == 0) {  // 001B3779 jnz 0x001B3780
        c.eax = 0x922E94u;  // 001B377B mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B3780 push 0x605894E
    c.ecx = c.eax;  // 001B3785 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B378C);  // 001B3787 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 001B378C mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_001B386B;  // 001B3791 jz 0x001B386B
    Push(c, c.ebx);  // 001B3797 push ebx
    CallAt(c, 0x0011DB20, 0x001B379D);  // 001B3798 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B379D add esp, 0x04
    if (c.eax == 0) {  // 001B37A2 jnz 0x001B37A9
        c.eax = 0x922E94u;  // 001B37A4 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B37A9 push 0x605894E
    c.ecx = c.eax;  // 001B37AE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B37B5);  // 001B37B0 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 001B37B5 mov eax, [eax+0x08]
    c.eax = c.eax - 1u;  // 001B37B8 dec eax
    Push(c, c.eax);  // 001B37B9 push eax
    CallAt(c, R32(0x92222Cu), 0x001B37C0);  // 001B37BA call [0x0092222C]
    c.ebp = R32(c.esp + 0x3Cu);  // 001B37C0 mov ebp, [esp+0x3C]
    c.esi = c.eax;  // 001B37C4 mov esi, eax
    Push(c, c.ebp);  // 001B37C6 push ebp
    c.esi = c.esi + 1u;  // 001B37C7 inc esi
    CallAt(c, 0x0011DB20, 0x001B37CD);  // 001B37C8 call 0x0011DB20
    c.edi = c.eax;  // 001B37CD mov edi, eax
    c.esp = c.esp + 0x8u;  // 001B37CF add esp, 0x08
    if (c.edi == 0) {  // 001B37D4 jnz 0x001B37DB
        c.edi = 0x922E94u;  // 001B37D6 mov edi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001B37DB push 0x94CE2DCB
    c.ecx = c.edi;  // 001B37E0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B37E7);  // 001B37E2 call 0x0011DB70
    if (c.eax == 0) {  // 001B37E9 jnz 0x001B37FD
        c.eax = R32(0x922EC0u);  // 001B37EB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B37F0 push eax
        Push(c, 0x94CE2DCBu);  // 001B37F1 push 0x94CE2DCB
        c.ecx = c.edi;  // 001B37F6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B37FD);  // 001B37F8 call 0x0011EA10
    }
    Push(c, c.ebx);  // 001B37FD push ebx
    W32(c.eax, c.esi);  // 001B37FE mov [eax], esi
    CallAt(c, 0x0011DB20, 0x001B3805);  // 001B3800 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3805 add esp, 0x04
    if (c.eax == 0) {  // 001B380A jnz 0x001B3811
        c.eax = 0x922E94u;  // 001B380C mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B3811 push 0x605894E
    c.ecx = c.eax;  // 001B3816 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B381D);  // 001B3818 call 0x0045CD50
    c.edi = c.eax;  // 001B381D mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 001B3822 jb 0x001B3833
        c.eax = c.esi + 0x4u;  // 001B3824 lea eax, [esi+0x04]
        Push(c, c.eax);  // 001B3827 push eax
        c.ecx = c.esi + 0x1u;  // 001B3828 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001B382B push ecx
        c.ecx = c.edi;  // 001B382C mov ecx, edi
        CallAt(c, 0x00015A90, 0x001B3833);  // 001B382E call 0x00015A90
    }
    c.edx = R32(c.edi);  // 001B3833 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 001B3835 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 001B3838 mov eax, [eax]
    Push(c, c.eax);  // 001B383A push eax
    c.ecx = c.esp + 0x2Cu;  // 001B383B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001B383F push ecx
    CallAt(c, R32(0x922B20u), 0x001B3846);  // 001B3840 call [0x00922B20]
    c.edx = R32(c.eax);  // 001B3846 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 001B3848 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 001B384C mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 001B384F mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 001B3853 mov edx, [eax+0x08]
    c.eax = c.esp + 0x24u;  // 001B3856 lea eax, [esp+0x24]
    Push(c, c.eax);  // 001B385A push eax
    Push(c, c.ebp);  // 001B385B push ebp
    W32(c.esp + 0x34u, c.edx);  // 001B385C mov [esp+0x34], edx
    CallAt(c, R32(0x922684u), 0x001B3866);  // 001B3860 call [0x00922684]
    goto loc_001B3911;  // 001B3866 jmp 0x001B3911
loc_001B386B:
    c.edi = R32(c.esp + 0x38u);  // 001B386B mov edi, [esp+0x38]
    Push(c, c.edi);  // 001B386F push edi
    CallAt(c, 0x0011DB20, 0x001B3875);  // 001B3870 call 0x0011DB20
    c.esi = c.eax;  // 001B3875 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B3877 add esp, 0x04
    if (c.esi == 0) {  // 001B387C jnz 0x001B3883
        c.esi = 0x922E94u;  // 001B387E mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001B3883 push 0x94CE2DCB
    c.ecx = c.esi;  // 001B3888 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B388F);  // 001B388A call 0x0011DB70
    if (c.eax == 0) {  // 001B3891 jnz 0x001B38A5
        c.eax = R32(0x922EC0u);  // 001B3893 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B3898 push eax
        Push(c, 0x94CE2DCBu);  // 001B3899 push 0x94CE2DCB
        c.ecx = c.esi;  // 001B389E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B38A5);  // 001B38A0 call 0x0011EA10
    }
    Push(c, c.ebx);  // 001B38A5 push ebx
    W32(c.eax, 0x0u);  // 001B38A6 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x001B38B1);  // 001B38AC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B38B1 add esp, 0x04
    if (c.eax == 0) {  // 001B38B6 jnz 0x001B38BD
        c.eax = 0x922E94u;  // 001B38B8 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B38BD push 0x605894E
    c.ecx = c.eax;  // 001B38C2 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B38C9);  // 001B38C4 call 0x0045CD50
    c.esi = c.eax;  // 001B38C9 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 001B38CB mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 001B38D0 jnbe 0x001B38DD
        Push(c, 0x4u);  // 001B38D2 push 0x04
        Push(c, 0x1u);  // 001B38D4 push 0x01
        c.ecx = c.esi;  // 001B38D6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B38DD);  // 001B38D8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B38DD mov esi, [esi]
    c.ecx = R32(c.esi);  // 001B38DF mov ecx, [esi]
    Push(c, c.ecx);  // 001B38E1 push ecx
    c.edx = c.esp + 0x2Cu;  // 001B38E2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001B38E6 push edx
    CallAt(c, R32(0x922B20u), 0x001B38ED);  // 001B38E7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001B38ED mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 001B38EF mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 001B38F3 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x24u;  // 001B38F6 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 001B38FA mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 001B38FE mov eax, [eax+0x08]
    Push(c, c.ecx);  // 001B3901 push ecx
    Push(c, c.edi);  // 001B3902 push edi
    W32(c.esp + 0x34u, c.eax);  // 001B3903 mov [esp+0x34], eax
    CallAt(c, R32(0x922684u), 0x001B390D);  // 001B3907 call [0x00922684]
    c.ebp = R32(c.esp + 0x48u);  // 001B390D mov ebp, [esp+0x48]
loc_001B3911:
    c.esp = c.esp + 0x10u;  // 001B3911 add esp, 0x10
    c.eax = 0x32304Cu;  // 001B3914 mov eax, 0x32304C
    Push(c, c.eax);  // 001B3919 push eax
    Push(c, c.ecx);  // 001B391A push ecx
    c.eax = c.esp;  // 001B391B mov eax, esp
    W32(c.eax, c.ebp);  // 001B391D mov [eax], ebp
    CallAt(c, 0x0011E570, 0x001B3924);  // 001B391F call 0x0011E570
    c.edx = R32(0x8CD76Cu);  // 001B3924 mov edx, [0x008CD76C]
    Push(c, 0x1u);  // 001B392A push 0x01
    Push(c, c.edx);  // 001B392C push edx
    Push(c, c.ebp);  // 001B392D push ebp
    CallAt(c, R32(0x9226ECu), 0x001B3934);  // 001B392E call [0x009226EC]
    c.esp = c.esp + 0x14u;  // 001B3934 add esp, 0x14
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 001B393A mov [esp+0x18], eax
    if (ua == ub) {  // 001B393E jnz 0x001B3948
        W32(c.esp + 0x18u, 0x0u);  // 001B3940 mov dword ptr [esp+0x18], 0x00
    }
    c.eax = c.esp + 0x18u;  // 001B3948 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001B394C push eax
    Push(c, c.ebp);  // 001B394D push ebp
    CallAt(c, R32(0x922688u), 0x001B3954);  // 001B394E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 001B3954 add esp, 0x08
    c.edi = Pop(c);  // 001B3957 pop edi
    c.esi = Pop(c);  // 001B3958 pop esi
    c.ebp = Pop(c);  // 001B3959 pop ebp
    c.ebx = Pop(c);  // 001B395A pop ebx
    c.esp = c.esp + 0x24u;  // 001B395B add esp, 0x24
    return Ret(c);  // 001B395E ret
}

// BroScr_ShootAtTarget_2 (001AB530): (an actor, a number of shots, a target, a notify) script thread: shoots while facing the target within its cone, one shot per 'Fire' note with the accuracy of the case, until shots, clip or target run out; then notifies
void BroScr_ShootAtTarget_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001AB530 push 0xFFFFFFFF
    Push(c, 0x37083Eu);  // 001AB532 push 0x37083E
    c.eax = R32(c.fs_base);  // 001AB537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001AB53D push eax
    W32(c.fs_base, c.esp);  // 001AB53E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 001AB545 sub esp, 0x50
    Push(c, c.ebx);  // 001AB548 push ebx
    Push(c, c.ebp);  // 001AB549 push ebp
    Push(c, c.esi);  // 001AB54A push esi
    Push(c, c.edi);  // 001AB54B push edi
    c.ebx = 0u;  // 001AB54C xor ebx, ebx
    Push(c, 0x8260F0u);  // 001AB54E push 0x8260F0
    c.ecx = c.esp + 0x1Cu;  // 001AB553 lea ecx, [esp+0x1C]
    W32(c.esp + 0x6Cu, c.ebx);  // 001AB557 mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x001AB560);  // 001AB55B call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 001AB560 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x001AB569);  // 001AB564 call 0x0011D640
    c.eax = R32(c.esp + 0x74u);  // 001AB569 mov eax, [esp+0x74]
    c.esi = R32(c.esp + 0x70u);  // 001AB56D mov esi, [esp+0x70]
    Push(c, c.eax);  // 001AB571 push eax
    Push(c, c.esi);  // 001AB572 push esi
    CallAt(c, R32(0x922188u), 0x001AB579);  // 001AB573 call [0x00922188]
    Push(c, 0x7B4E7F7u);  // 001AB579 push 0x7B4E7F7
    Push(c, c.esi);  // 001AB57E push esi
    CallAt(c, R32(0x922188u), 0x001AB585);  // 001AB57F call [0x00922188]
    Push(c, 0x6730AE8u);  // 001AB585 push 0x6730AE8
    Push(c, c.esi);  // 001AB58A push esi
    CallAt(c, R32(0x922188u), 0x001AB591);  // 001AB58B call [0x00922188]
    c.ebp = R32(c.esp + 0x9Cu);  // 001AB591 mov ebp, [esp+0x9C]
    Push(c, c.ebp);  // 001AB598 push ebp
    CallAt(c, R32(0x922214u), 0x001AB59F);  // 001AB599 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 001AB59F add esp, 0x1C
    if (c.eax != 0) {  // 001AB5A4 jz 0x001AB5B5
        Push(c, 0x6730AE8u);  // 001AB5A6 push 0x6730AE8
        Push(c, c.ebp);  // 001AB5AB push ebp
        CallAt(c, R32(0x922188u), 0x001AB5B2);  // 001AB5AC call [0x00922188]
        c.esp = c.esp + 0x8u;  // 001AB5B2 add esp, 0x08
    }
    Push(c, c.ebx);  // 001AB5B5 push ebx
    CallAt(c, 0x0011E540, 0x001AB5BB);  // 001AB5B6 call 0x0011E540
    c.eax = c.esp;  // 001AB5BB mov eax, esp
    c.ecx = c.esp + 0x18u;  // 001AB5BD lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.esp);  // 001AB5C1 mov [esp+0x74], esp
    Push(c, c.ecx);  // 001AB5C5 push ecx
    W32(c.eax, c.esi);  // 001AB5C6 mov [eax], esi
    CallAt(c, 0x001A1CE0, 0x001AB5CD);  // 001AB5C8 call 0x001A1CE0
    c.esp = c.esp + 0x4u;  // 001AB5CD add esp, 0x04
    W32(c.esp + 0x74u, c.esp);  // 001AB5D0 mov [esp+0x74], esp
    c.eax = c.esp;  // 001AB5D4 mov eax, esp
    c.edx = c.esp + 0x74u;  // 001AB5D6 lea edx, [esp+0x74]
    Push(c, c.edx);  // 001AB5DA push edx
    W32(c.eax, c.esi);  // 001AB5DB mov [eax], esi
    CallAt(c, 0x00191680, 0x001AB5E2);  // 001AB5DD call 0x00191680
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001AB5E2 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AB5E4 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001AB62E;  // 001AB5E9 jz 0x001AB62E
    Push(c, c.esi);  // 001AB5EB push esi
    CallAt(c, 0x0011DB20, 0x001AB5F1);  // 001AB5EC call 0x0011DB20
    c.edi = c.eax;  // 001AB5F1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AB5F3 add esp, 0x04
    if (c.edi == c.ebx) {  // 001AB5F8 jnz 0x001AB5FF
        c.edi = 0x922E94u;  // 001AB5FA mov edi, 0x922E94
    }
    Push(c, 0x33A4EA6Cu);  // 001AB5FF push 0x33A4EA6C
    c.ecx = c.edi;  // 001AB604 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AB60B);  // 001AB606 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001AB60D jnz 0x001AB621
        c.eax = R32(0x922EC0u);  // 001AB60F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001AB614 push eax
        Push(c, 0x33A4EA6Cu);  // 001AB615 push 0x33A4EA6C
        c.ecx = c.edi;  // 001AB61A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AB621);  // 001AB61C call 0x0011EA10
    }
    if (R32(c.eax) == c.ebx) goto loc_001AB62E;  // 001AB623 jz 0x001AB62E
    c.xmm[0] = X86Xmm{};  // 001AB625 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001AB628 movss [esp+0x14], xmm0
loc_001AB62E:
    c.edx = R32(c.esp + 0x78u);  // 001AB62E mov edx, [esp+0x78]
    c.eax = 0u;  // 001AB632 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 001AB636 setnle al
    W32(c.esp + 0x18u, c.ebx);  // 001AB639 mov [esp+0x18], ebx
    if (c.eax == c.ebx) goto loc_001ABAC1;  // 001AB63F jz 0x001ABAC1
    c.ebx = R32(c.esp + 0x14u);  // 001AB645 mov ebx, [esp+0x14]
    c.esp = c.esp;  // 001AB649 lea esp, [esp]
loc_001AB650:
    Push(c, c.ecx);  // 001AB650 push ecx
    c.eax = c.esp;  // 001AB651 mov eax, esp
    W32(c.eax, c.esi);  // 001AB653 mov [eax], esi
    c.eax = c.esp + 0x74u;  // 001AB655 lea eax, [esp+0x74]
    W32(c.esp + 0x28u, c.esp);  // 001AB659 mov [esp+0x28], esp
    Push(c, c.eax);  // 001AB65D push eax
    CallAt(c, 0x001976A0, 0x001AB663);  // 001AB65E call 0x001976A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AB663 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AB665 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001AB6F0;  // 001AB66A jz 0x001AB6F0
    Push(c, c.esi);  // 001AB670 push esi
    CallAt(c, 0x0011DB20, 0x001AB676);  // 001AB671 call 0x0011DB20
    c.edi = c.eax;  // 001AB676 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AB678 add esp, 0x04
    if (c.edi == 0) {  // 001AB67D jnz 0x001AB684
        c.edi = 0x922E94u;  // 001AB67F mov edi, 0x922E94
    }
    Push(c, 0xA3B8E90Eu);  // 001AB684 push 0xA3B8E90E
    c.ecx = c.edi;  // 001AB689 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AB690);  // 001AB68B call 0x0011DB70
    if (c.eax == 0) {  // 001AB692 jnz 0x001AB6B3
        LoadSS(c, 0, R32(0x922EACu));  // 001AB694 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001AB69C movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 001AB6A2 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001AB6A6 push ecx
        Push(c, 0xA3B8E90Eu);  // 001AB6A7 push 0xA3B8E90E
        c.ecx = c.edi;  // 001AB6AC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AB6B3);  // 001AB6AE call 0x0011EA10
    }
    c.edx = R32(0x922EFCu);  // 001AB6B3 mov edx, [0x00922EFC]
    c.ecx = R32(c.edx + 0x9Cu);  // 001AB6B9 mov ecx, [edx+0x9C]
    c.edx = R32(c.eax);  // 001AB6BF mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 001AB6C1 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001AB6C5 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.ecx);  // 001AB6CB mov [esp+0x24], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 001AB6D4 jbe 0x001AB6DD
        c.eax = 0x1u;  // 001AB6D6 mov eax, 0x01
        goto loc_001AB6DF;  // 001AB6DB jmp 0x001AB6DF
    }
    c.eax = 0u;  // 001AB6DD xor eax, eax
loc_001AB6DF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001AB6DF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001AB6EA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001AB70A;  // 001AB6EE jp 0x001AB70A
loc_001AB6F0:
    c.eax = c.esp + 0x7Cu;  // 001AB6F0 lea eax, [esp+0x7C]
    Push(c, 0x7F63F0u);  // 001AB6F4 push 0x7F63F0
    Push(c, c.eax);  // 001AB6F9 push eax
    CallAt(c, 0x0011D7C0, 0x001AB6FF);  // 001AB6FA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001AB6FF add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001ABAC1;  // 001AB704 jz 0x001ABAC1
loc_001AB70A:
    Push(c, c.esi);  // 001AB70A push esi
    CallAt(c, 0x0011DB20, 0x001AB710);  // 001AB70B call 0x0011DB20
    c.edi = c.eax;  // 001AB710 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AB712 add esp, 0x04
    if (c.edi == 0) {  // 001AB717 jnz 0x001AB71E
        c.edi = 0x922E94u;  // 001AB719 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001AB71E push 0xFEDDBEA
    c.ecx = c.edi;  // 001AB723 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AB72A);  // 001AB725 call 0x0011DB70
    if (c.eax == 0) {  // 001AB72C jnz 0x001AB740
        c.eax = R32(0x922EC0u);  // 001AB72E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001AB733 push eax
        Push(c, 0xFEDDBEAu);  // 001AB734 push 0xFEDDBEA
        c.ecx = c.edi;  // 001AB739 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AB740);  // 001AB73B call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001AB740 mov eax, [eax]
    c.ecx = 0u;  // 001AB742 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001AB746 setnle cl
    c.eax = c.ecx;  // 001AB749 mov eax, ecx
    if (c.eax == 0) goto loc_001ABAC1;  // 001AB74D jz 0x001ABAC1
    LoadSS(c, 0, R32(0x83EB5Cu));  // 001AB753 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x24u, c.ebx);  // 001AB75B mov [esp+0x24], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 001AB764 jbe 0x001AB76D
        c.eax = 0x1u;  // 001AB766 mov eax, 0x01
        goto loc_001AB76F;  // 001AB76B jmp 0x001AB76F
    }
    c.eax = 0u;  // 001AB76D xor eax, eax
loc_001AB76F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001AB76F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001AB77A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001ABAC1;  // 001AB77E jnp 0x001ABAC1
    Push(c, c.ecx);  // 001AB784 push ecx
    c.eax = c.esp;  // 001AB785 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001AB787 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001AB78B push ecx
    W32(c.eax, 0x0u);  // 001AB78C mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001AB792 mov eax, esp
    W32(c.eax, 0x0u);  // 001AB794 mov dword ptr [eax], 0x00
    W32(c.esp + 0x2Cu, c.esp);  // 001AB79A mov [esp+0x2C], esp
    c.eax = 0x32AA25u;  // 001AB79E mov eax, 0x32AA25
    Push(c, c.eax);  // 001AB7A3 push eax
    c.ecx = 0x1973C1FEu;  // 001AB7A4 mov ecx, 0x1973C1FE
    Push(c, c.ecx);  // 001AB7A9 push ecx
    Push(c, c.ecx);  // 001AB7AA push ecx
    c.eax = c.esp;  // 001AB7AB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001AB7AD mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001AB7B1 mov [eax], esi
    CallAt(c, 0x0011E650, 0x001AB7B8);  // 001AB7B3 call 0x0011E650
    c.xmm[0] = X86Xmm{};  // 001AB7B8 xorps xmm0, xmm0
    c.ebx = R32(0x922EC0u);  // 001AB7BB mov ebx, [0x00922EC0]
    Push(c, c.ebp);  // 001AB7C1 push ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001AB7C2 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001AB7C8 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001AB7CE movss [esp+0x50], xmm0
    CallAt(c, R32(0x922214u), 0x001AB7DA);  // 001AB7D4 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 001AB7DA add esp, 0x18
    if (c.eax == 0) goto loc_001AB871;  // 001AB7DF jz 0x001AB871
    Push(c, c.ebp);  // 001AB7E5 push ebp
    CallAt(c, R32(0x922220u), 0x001AB7EC);  // 001AB7E6 call [0x00922220]
    LoadSS(c, 0, R32(0x922EB8u));  // 001AB7EC movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 001AB7F4 add esp, 0x04
    if (c.eax != 0) {  // 001AB7F9 jz 0x001AB833
        c.edx = c.esp + 0x3Cu;  // 001AB7FB lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001AB7FF push edx
        Push(c, c.ebp);  // 001AB800 push ebp
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001AB801 movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001AB807 movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001AB80D movss [esp+0x4C], xmm0
        CallAt(c, R32(0x922528u), 0x001AB819);  // 001AB813 call [0x00922528]
        c.eax = R32(c.esp + 0x44u);  // 001AB819 mov eax, [esp+0x44]
        c.ecx = R32(c.esp + 0x48u);  // 001AB81D mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x4Cu);  // 001AB821 mov edx, [esp+0x4C]
        W32(c.esp + 0x38u, c.eax);  // 001AB825 mov [esp+0x38], eax
        W32(c.esp + 0x3Cu, c.ecx);  // 001AB829 mov [esp+0x3C], ecx
        W32(c.esp + 0x40u, c.edx);  // 001AB82D mov [esp+0x40], edx
        goto loc_001AB869;  // 001AB831 jmp 0x001AB869
    }
    c.eax = c.esp + 0x48u;  // 001AB833 lea eax, [esp+0x48]
    Push(c, c.eax);  // 001AB837 push eax
    Push(c, c.ebp);  // 001AB838 push ebp
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001AB839 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001AB83F movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001AB845 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922524u), 0x001AB851);  // 001AB84B call [0x00922524]
    c.ecx = R32(c.esp + 0x50u);  // 001AB851 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 001AB855 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 001AB859 mov eax, [esp+0x58]
    W32(c.esp + 0x38u, c.ecx);  // 001AB85D mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 001AB861 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 001AB865 mov [esp+0x40], eax
loc_001AB869:
    c.esp = c.esp + 0x8u;  // 001AB869 add esp, 0x08
    c.ebx = 0x1u;  // 001AB86C mov ebx, 0x01
loc_001AB871:
    Push(c, c.ecx);  // 001AB871 push ecx
    c.eax = c.esp;  // 001AB872 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001AB874 lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001AB878 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001AB87C push ecx
    W32(c.eax, c.esi);  // 001AB87D mov [eax], esi
    CallAt(c, 0x00191680, 0x001AB884);  // 001AB87F call 0x00191680
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AB884 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AB886 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001AB94B;  // 001AB88B jz 0x001AB94B
    Push(c, c.esi);  // 001AB891 push esi
    CallAt(c, 0x0011DB20, 0x001AB897);  // 001AB892 call 0x0011DB20
    c.edi = c.eax;  // 001AB897 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AB899 add esp, 0x04
    if (c.edi == 0) {  // 001AB89E jnz 0x001AB8A5
        c.edi = 0x922E94u;  // 001AB8A0 mov edi, 0x922E94
    }
    Push(c, 0x33A4EA6Cu);  // 001AB8A5 push 0x33A4EA6C
    c.ecx = c.edi;  // 001AB8AA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AB8B1);  // 001AB8AC call 0x0011DB70
    if (c.eax == 0) {  // 001AB8B3 jnz 0x001AB8C7
        c.eax = R32(0x922EC0u);  // 001AB8B5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001AB8BA push eax
        Push(c, 0x33A4EA6Cu);  // 001AB8BB push 0x33A4EA6C
        c.ecx = c.edi;  // 001AB8C0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AB8C7);  // 001AB8C2 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001AB94B;  // 001AB8CA jz 0x001AB94B
    c.eax = R32(0x922EC0u);  // 001AB8CC mov eax, [0x00922EC0]
    Push(c, c.ecx);  // 001AB8D1 push ecx
    ua = c.ebx; ub = c.eax;
    c.eax = c.esp;  // 001AB8D4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001AB8D6 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001AB8DA mov [eax], esi
    if (ua != ub) {  // 001AB8DC jz 0x001AB92F
        CallAt(c, 0x00197350, 0x001AB8E3);  // 001AB8DE call 0x00197350
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 001AB8E3 movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 001AB8E8 movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 2, R32(c.esp + 0x34u));  // 001AB8ED movss xmm2, dword ptr [esp+0x34]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax));  // 001AB8F3 addss xmm2, [eax]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 001AB8F7 addss xmm0, [esp+0x3C]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 001AB8FD addss xmm1, [esp+0x38]
        W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 001AB903 movss [esp+0x58], xmm2
        c.edx = R32(c.esp + 0x58u);  // 001AB909 mov edx, [esp+0x58]
        W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 001AB90D movss [esp+0x5C], xmm1
        c.eax = R32(c.esp + 0x5Cu);  // 001AB913 mov eax, [esp+0x5C]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001AB917 movss [esp+0x60], xmm0
        c.ecx = R32(c.esp + 0x60u);  // 001AB91D mov ecx, [esp+0x60]
        W32(c.esp + 0x34u, c.edx);  // 001AB921 mov [esp+0x34], edx
        W32(c.esp + 0x38u, c.eax);  // 001AB925 mov [esp+0x38], eax
        W32(c.esp + 0x3Cu, c.ecx);  // 001AB929 mov [esp+0x3C], ecx
        goto loc_001AB948;  // 001AB92D jmp 0x001AB948
    }
    CallAt(c, 0x00197350, 0x001AB934);  // 001AB92F call 0x00197350
    c.edx = R32(c.eax);  // 001AB934 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 001AB936 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 001AB93A mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 001AB93D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 001AB941 mov edx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.edx);  // 001AB944 mov [esp+0x3C], edx
loc_001AB948:
    c.esp = c.esp + 0x4u;  // 001AB948 add esp, 0x04
loc_001AB94B:
    if (c.ebx != R32(0x922EC0u)) {  // 001AB951 jz 0x001AB969
        c.eax = c.esp + 0x30u;  // 001AB953 lea eax, [esp+0x30]
        Push(c, c.eax);  // 001AB957 push eax
        Push(c, 0x3F800000u);  // 001AB958 push 0x3F800000
        Push(c, c.esi);  // 001AB95D push esi
        CallAt(c, R32(0x922698u), 0x001AB964);  // 001AB95E call [0x00922698]
        c.esp = c.esp + 0xCu;  // 001AB964 add esp, 0x0C
        goto loc_001AB978;  // 001AB967 jmp 0x001AB978
    }
    Push(c, 0x3F800000u);  // 001AB969 push 0x3F800000
    Push(c, c.esi);  // 001AB96E push esi
    CallAt(c, R32(0x92269Cu), 0x001AB975);  // 001AB96F call [0x0092269C]
    c.esp = c.esp + 0x8u;  // 001AB975 add esp, 0x08
loc_001AB978:
    Push(c, c.esi);  // 001AB978 push esi
    CallAt(c, 0x0011DB20, 0x001AB97E);  // 001AB979 call 0x0011DB20
    c.edi = c.eax;  // 001AB97E mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AB980 add esp, 0x04
    if (c.edi == 0) {  // 001AB985 jnz 0x001AB98C
        c.edi = 0x922E94u;  // 001AB987 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001AB98C push 0xFEDDBEA
    c.ecx = c.edi;  // 001AB991 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AB998);  // 001AB993 call 0x0011DB70
    if (c.eax == 0) {  // 001AB99A jnz 0x001AB9AE
        c.eax = R32(0x922EC0u);  // 001AB99C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001AB9A1 push eax
        Push(c, 0xFEDDBEAu);  // 001AB9A2 push 0xFEDDBEA
        c.ecx = c.edi;  // 001AB9A7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AB9AE);  // 001AB9A9 call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 001AB9AE mov ebx, [eax]
    Push(c, c.esi);  // 001AB9B0 push esi
    CallAt(c, 0x0011DB20, 0x001AB9B6);  // 001AB9B1 call 0x0011DB20
    c.edi = c.eax;  // 001AB9B6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AB9B8 add esp, 0x04
    if (c.edi == 0) {  // 001AB9BD jnz 0x001AB9C4
        c.edi = 0x922E94u;  // 001AB9BF mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001AB9C4 push 0xFEDDBEA
    c.ecx = c.edi;  // 001AB9C9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AB9D0);  // 001AB9CB call 0x0011DB70
    if (c.eax == 0) {  // 001AB9D2 jnz 0x001AB9E6
        c.eax = R32(0x922EC0u);  // 001AB9D4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001AB9D9 push eax
        Push(c, 0xFEDDBEAu);  // 001AB9DA push 0xFEDDBEA
        c.ecx = c.edi;  // 001AB9DF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AB9E6);  // 001AB9E1 call 0x0011EA10
    }
    c.ebx = c.ebx - 1u;  // 001AB9E6 dec ebx
    Push(c, c.esi);  // 001AB9E7 push esi
    W32(c.eax, c.ebx);  // 001AB9E8 mov [eax], ebx
    CallAt(c, R32(0x922690u), 0x001AB9F0);  // 001AB9EA call [0x00922690]
    FstpF(c, c.esp + 0x18u);  // 001AB9F0 fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 001AB9F4 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001AB9F8 add esp, 0x04
    W32(c.esp + 0x24u, c.ecx);  // 001AB9FB mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001AB9FF movss xmm0, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001ABA0C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001ABA10 jp 0x001ABA20
        LoadSS(c, 0, R32(0x83EBECu));  // 001ABA12 movss xmm0, dword ptr [0x0083EBEC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001ABA1A movss [esp+0x14], xmm0
    }
    Push(c, c.esi);  // 001ABA20 push esi
    CallAt(c, 0x0011DB20, 0x001ABA26);  // 001ABA21 call 0x0011DB20
    c.edi = c.eax;  // 001ABA26 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001ABA28 add esp, 0x04
    if (c.edi == 0) {  // 001ABA2D jnz 0x001ABA34
        c.edi = 0x922E94u;  // 001ABA2F mov edi, 0x922E94
    }
    Push(c, 0xA3B8E90Eu);  // 001ABA34 push 0xA3B8E90E
    c.ecx = c.edi;  // 001ABA39 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001ABA40);  // 001ABA3B call 0x0011DB70
    if (c.eax == 0) {  // 001ABA42 jnz 0x001ABA63
        LoadSS(c, 0, R32(0x922EACu));  // 001ABA44 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001ABA4C movss [esp+0x28], xmm0
        c.edx = R32(c.esp + 0x28u);  // 001ABA52 mov edx, [esp+0x28]
        Push(c, c.edx);  // 001ABA56 push edx
        Push(c, 0xA3B8E90Eu);  // 001ABA57 push 0xA3B8E90E
        c.ecx = c.edi;  // 001ABA5C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001ABA63);  // 001ABA5E call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 001ABA63 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 001ABA67 push ecx
    W32(c.eax, c.ecx);  // 001ABA68 mov [eax], ecx
    c.eax = c.esp;  // 001ABA6A mov eax, esp
    c.edx = c.esp + 0x30u;  // 001ABA6C lea edx, [esp+0x30]
    W32(c.esp + 0x28u, c.esp);  // 001ABA70 mov [esp+0x28], esp
    Push(c, c.edx);  // 001ABA74 push edx
    W32(c.eax, c.esi);  // 001ABA75 mov [eax], esi
    CallAt(c, 0x001A1CE0, 0x001ABA7C);  // 001ABA77 call 0x001A1CE0
    c.ebx = R32(c.eax);  // 001ABA7C mov ebx, [eax]
    c.esp = c.esp + 0x8u;  // 001ABA7E add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x001ABA87);  // 001ABA81 call [0x009223C4]
    c.edi = R32(c.esp + 0x80u);  // 001ABA87 mov edi, [esp+0x80]
    if (c.edi != R32(0x922EC0u)) {  // 001ABA94 jz 0x001ABAA3
        c.ecx = 0u;  // 001ABA96 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001ABA9A setl cl
        c.eax = c.ecx;  // 001ABA9D mov eax, ecx
        if (c.eax != 0) goto loc_001ABAC1;  // 001ABAA1 jnz 0x001ABAC1
    }
    c.eax = R32(c.esp + 0x18u);  // 001ABAA3 mov eax, [esp+0x18]
    c.edi = R32(c.esp + 0x78u);  // 001ABAA7 mov edi, [esp+0x78]
    c.eax = c.eax + 1u;  // 001ABAAB inc eax
    c.edx = 0u;  // 001ABAAC xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001ABAB0 setl dl
    W32(c.esp + 0x18u, c.eax);  // 001ABAB3 mov [esp+0x18], eax
    c.eax = c.edx;  // 001ABAB7 mov eax, edx
    if (c.eax != 0) goto loc_001AB650;  // 001ABABB jnz 0x001AB650
loc_001ABAC1:
    c.eax = R32(c.esp + 0x74u);  // 001ABAC1 mov eax, [esp+0x74]
    Push(c, c.eax);  // 001ABAC5 push eax
    Push(c, c.esi);  // 001ABAC6 push esi
    CallAt(c, R32(0x9221A4u), 0x001ABACD);  // 001ABAC7 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001ABACD add esp, 0x08
    c.ecx = c.esp + 0x7Cu;  // 001ABAD0 lea ecx, [esp+0x7C]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 001ABAD4 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001ABAE1);  // 001ABADC call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 001ABAE1 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 001ABAE5 pop edi
    c.esi = Pop(c);  // 001ABAE6 pop esi
    c.ebp = Pop(c);  // 001ABAE7 pop ebp
    W32(c.fs_base, c.ecx);  // 001ABAE8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001ABAEF pop ebx
    c.esp = c.esp + 0x5Cu;  // 001ABAF0 add esp, 0x5C
    return Ret(c);  // 001ABAF3 ret
}

// BroScr_AnimScript_Walk (001C4510): the walk anim script: a wounded one goes to BroScr_WoundedWalk; else per stance the walk pose set and an anim picked (combat or idle set, by chance, or by the time since a wound), its note tracks waited for, again and again
void BroScr_AnimScript_Walk(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001C4510 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001C4516 push 0xFFFFFFFF
    Push(c, 0x3714A1u);  // 001C4518 push 0x3714A1
    Push(c, c.eax);  // 001C451D push eax
    W32(c.fs_base, c.esp);  // 001C451E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001C4525 sub esp, 0x1C
    Push(c, c.ebx);  // 001C4528 push ebx
    Push(c, c.ebp);  // 001C4529 push ebp
    Push(c, c.esi);  // 001C452A push esi
    c.esi = R32(c.esp + 0x38u);  // 001C452B mov esi, [esp+0x38]
    Push(c, c.edi);  // 001C452F push edi
    Push(c, 0x7B4E7F7u);  // 001C4530 push 0x7B4E7F7
    Push(c, c.esi);  // 001C4535 push esi
    CallAt(c, R32(0x922188u), 0x001C453C);  // 001C4536 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001C453C add esp, 0x08
    c.eax = 0x3A09EBu;  // 001C453F mov eax, 0x3A09EB
    Push(c, c.eax);  // 001C4544 push eax
    Push(c, c.ecx);  // 001C4545 push ecx
    c.eax = c.esp;  // 001C4546 mov eax, esp
    W32(c.eax, c.esi);  // 001C4548 mov [eax], esi
    CallAt(c, 0x001A1F50, 0x001C454F);  // 001C454A call 0x001A1F50
    c.esp = c.esp + 0x4u;  // 001C454F add esp, 0x04
    c.eax = c.esp;  // 001C4552 mov eax, esp
    W32(c.eax, c.esi);  // 001C4554 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001C455B);  // 001C4556 call 0x001A2260
    Push(c, c.esi);  // 001C455B push esi
    CallAt(c, R32(0x922DC0u), 0x001C4562);  // 001C455C call [0x00922DC0]
    c.esp = c.esp + 0x8u;  // 001C4562 add esp, 0x08
    if (c.eax == 0x19669CD9u) {  // 001C456A jnz 0x001C458E
        Push(c, c.ecx);  // 001C456C push ecx
        c.ecx = c.esp;  // 001C456D mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 001C456F mov [esp+0x28], esp
        Push(c, 0x82654Cu);  // 001C4573 push 0x82654C
        CallAt(c, 0x0011EB50, 0x001C457D);  // 001C4578 call 0x0011EB50
        Push(c, c.ecx);  // 001C457D push ecx
        c.eax = c.esp;  // 001C457E mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001C4580 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001C4584 mov [eax], esi
        CallAt(c, 0x001BB930, 0x001C458B);  // 001C4586 call 0x001BB930
        c.esp = c.esp + 0x8u;  // 001C458B add esp, 0x08
    }
    c.eax = R32(0x922EFCu);  // 001C458E mov eax, [0x00922EFC]
    c.eax = c.eax + 0x98u;  // 001C4593 add eax, 0x98
    Push(c, c.eax);  // 001C4598 push eax
    c.ecx = c.esp + 0x18u;  // 001C4599 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5E0, 0x001C45A2);  // 001C459D call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 001C45A2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x001C45AB);  // 001C45A6 call 0x0011D640
    Push(c, 0x0u);  // 001C45AB push 0x00
    c.ecx = c.esp + 0x2Cu;  // 001C45AD lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D5D0, 0x001C45B6);  // 001C45B1 call 0x0011D5D0
    W32(c.esp + 0x34u, 0x0u);  // 001C45B6 mov dword ptr [esp+0x34], 0x00
    c.edi = c.edi;  // 001C45BE mov edi, edi
loc_001C45C0:
    Push(c, c.ecx);  // 001C45C0 push ecx
    c.eax = c.esp;  // 001C45C1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C45C3 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001C45C7 push ecx
    W32(c.eax, 0x0u);  // 001C45C8 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001C45CE mov eax, esp
    c.ecx = c.esp + 0x1Cu;  // 001C45D0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esp);  // 001C45D4 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001C45D8 push ecx
    W32(c.eax, c.esi);  // 001C45D9 mov [eax], esi
    CallAt(c, 0x001A1DD0, 0x001C45E0);  // 001C45DB call 0x001A1DD0
    c.esp = c.esp + 0x8u;  // 001C45E0 add esp, 0x08
    c.eax = c.esp;  // 001C45E3 mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 001C45E5 lea edx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esp);  // 001C45E9 mov [esp+0x28], esp
    Push(c, c.edx);  // 001C45ED push edx
    W32(c.eax, c.esi);  // 001C45EE mov [eax], esi
    CallAt(c, 0x001A1510, 0x001C45F5);  // 001C45F0 call 0x001A1510
    c.eax = R32(c.esp + 0x1Cu);  // 001C45F5 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 001C45F9 add esp, 0x08
    if (c.eax != 0x70B89A4u) {  // 001C4601 jz 0x001C46AD
        if (c.eax != 0x738B1A5u) {  // 001C460C jz 0x001C4661
            if (c.eax != 0xC1165808u) goto loc_001C45C0;  // 001C4613 jnz 0x001C45C0
            c.eax = 0x3A09EBu;  // 001C4615 mov eax, 0x3A09EB
            Push(c, c.eax);  // 001C461A push eax
            c.ecx = 0xC1165808u;  // 001C461B mov ecx, 0xC1165808
            Push(c, c.ecx);  // 001C4620 push ecx
            Push(c, c.ecx);  // 001C4621 push ecx
            c.eax = c.esp;  // 001C4622 mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 001C4624 mov [esp+0x30], esp
            W32(c.eax, c.esi);  // 001C4628 mov [eax], esi
            CallAt(c, 0x001A00C0, 0x001C462F);  // 001C462A call 0x001A00C0
            c.eax = R32(0x8CD7DCu);  // 001C462F mov eax, [0x008CD7DC]
            c.ecx = R32(0x8CE760u);  // 001C4634 mov ecx, [0x008CE760]
            Push(c, 0x0u);  // 001C463A push 0x00
            Push(c, 0x3F800000u);  // 001C463C push 0x3F800000
            Push(c, 0x3F99999Au);  // 001C4641 push 0x3F99999A
            Push(c, 0x3F800000u);  // 001C4646 push 0x3F800000
            Push(c, c.eax);  // 001C464B push eax
            Push(c, c.ecx);  // 001C464C push ecx
            Push(c, 0x9E83B205u);  // 001C464D push 0x9E83B205
            Push(c, c.esi);  // 001C4652 push esi
            CallAt(c, R32(0x9225E4u), 0x001C4659);  // 001C4653 call [0x009225E4]
            c.esp = c.esp + 0x2Cu;  // 001C4659 add esp, 0x2C
            goto loc_001C4A20;  // 001C465C jmp 0x001C4A20
        }
        c.eax = 0x3A09EBu;  // 001C4661 mov eax, 0x3A09EB
        Push(c, c.eax);  // 001C4666 push eax
        c.ecx = 0x738B1A5u;  // 001C4667 mov ecx, 0x738B1A5
        Push(c, c.ecx);  // 001C466C push ecx
        Push(c, c.ecx);  // 001C466D push ecx
        c.eax = c.esp;  // 001C466E mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001C4670 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001C4674 mov [eax], esi
        CallAt(c, 0x001A00C0, 0x001C467B);  // 001C4676 call 0x001A00C0
        c.edx = R32(0x8CD7DCu);  // 001C467B mov edx, [0x008CD7DC]
        c.eax = R32(0x8CF0FCu);  // 001C4681 mov eax, [0x008CF0FC]
        Push(c, 0x0u);  // 001C4686 push 0x00
        Push(c, 0x3F800000u);  // 001C4688 push 0x3F800000
        Push(c, 0x3F99999Au);  // 001C468D push 0x3F99999A
        Push(c, 0x3F800000u);  // 001C4692 push 0x3F800000
        Push(c, c.edx);  // 001C4697 push edx
        Push(c, c.eax);  // 001C4698 push eax
        Push(c, 0x9E83B205u);  // 001C4699 push 0x9E83B205
        Push(c, c.esi);  // 001C469E push esi
        CallAt(c, R32(0x9225E4u), 0x001C46A5);  // 001C469F call [0x009225E4]
        c.esp = c.esp + 0x2Cu;  // 001C46A5 add esp, 0x2C
        goto loc_001C4A20;  // 001C46A8 jmp 0x001C4A20
    }
    Push(c, c.esi);  // 001C46AD push esi
    CallAt(c, R32(0x922214u), 0x001C46B4);  // 001C46AE call [0x00922214]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x1Cu)));  // 001C46B4 mov bl, byte ptr [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001C46B8 add esp, 0x04
    if (c.eax == 0) goto loc_001C477F;  // 001C46BD jz 0x001C477F
    Push(c, c.esi);  // 001C46C3 push esi
    CallAt(c, 0x0011DB20, 0x001C46C9);  // 001C46C4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C46C9 add esp, 0x04
    if (c.eax == 0) goto loc_001C477F;  // 001C46CE jz 0x001C477F
    Push(c, 0xB1812439u);  // 001C46D4 push 0xB1812439
    c.ecx = c.eax;  // 001C46D9 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001C46E0);  // 001C46DB call 0x0011DB70
    if (c.eax != 0) {  // 001C46E2 jz 0x001C46E8
        c.eax = R32(c.eax);  // 001C46E4 mov eax, [eax]
        goto loc_001C46EA;  // 001C46E6 jmp 0x001C46EA
    }
    c.eax = 0u;  // 001C46E8 xor eax, eax
loc_001C46EA:
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 001C46EC setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001C477F;  // 001C46F1 jz 0x001C477F
    if ((c.ebx & 0xFF) == 0) goto loc_001C477F;  // 001C46F9 jz 0x001C477F
    Push(c, 0x64u);  // 001C46FF push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C4707);  // 001C4701 call [0x0092222C]
    c.ecx = 0u;  // 001C4707 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001C4709 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x14u)) ? 1u : 0u);  // 001C470F setl cl
    c.eax = c.ecx;  // 001C4712 mov eax, ecx
    if (c.eax == 0) goto loc_001C4747;  // 001C4716 jz 0x001C4747
    Push(c, c.ecx);  // 001C4718 push ecx
    c.eax = c.esp;  // 001C4719 mov eax, esp
    c.edx = c.esp + 0x40u;  // 001C471B lea edx, [esp+0x40]
    W32(c.esp + 0x28u, c.esp);  // 001C471F mov [esp+0x28], esp
    Push(c, c.edx);  // 001C4723 push edx
    W32(c.eax, c.esi);  // 001C4724 mov [eax], esi
    CallAt(c, 0x001A4230, 0x001C472B);  // 001C4726 call 0x001A4230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001C472B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001C472D add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001C4747;  // 001C4732 jz 0x001C4747
    Push(c, c.ecx);  // 001C4734 push ecx
    c.eax = c.esp;  // 001C4735 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C4737 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001C473B mov [eax], esi
    CallAt(c, 0x001A41F0, 0x001C4742);  // 001C473D call 0x001A41F0
    goto loc_001C4810;  // 001C4742 jmp 0x001C4810
loc_001C4747:
    Push(c, c.esi);  // 001C4747 push esi
    CallAt(c, 0x0011DB20, 0x001C474D);  // 001C4748 call 0x0011DB20
    c.edi = c.eax;  // 001C474D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C474F add esp, 0x04
    if (c.edi == 0) {  // 001C4754 jnz 0x001C475B
        c.edi = 0x922E94u;  // 001C4756 mov edi, 0x922E94
    }
    Push(c, 0xB1812439u);  // 001C475B push 0xB1812439
    c.ecx = c.edi;  // 001C4760 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C4767);  // 001C4762 call 0x0011DB70
    if (c.eax == 0) {  // 001C4769 jnz 0x001C4778
        Push(c, c.eax);  // 001C476B push eax
        Push(c, 0xB1812439u);  // 001C476C push 0xB1812439
        c.ecx = c.edi;  // 001C4771 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C4778);  // 001C4773 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001C4778 mov eax, [eax]
    goto loc_001C49F8;  // 001C477A jmp 0x001C49F8
loc_001C477F:
    Push(c, c.esi);  // 001C477F push esi
    CallAt(c, R32(0x922214u), 0x001C4786);  // 001C4780 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001C4786 add esp, 0x04
    if (c.eax == 0) goto loc_001C4877;  // 001C478B jz 0x001C4877
    Push(c, c.esi);  // 001C4791 push esi
    CallAt(c, 0x0011DB20, 0x001C4797);  // 001C4792 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C4797 add esp, 0x04
    if (c.eax == 0) goto loc_001C4877;  // 001C479C jz 0x001C4877
    Push(c, 0x9DC74345u);  // 001C47A2 push 0x9DC74345
    c.ecx = c.eax;  // 001C47A7 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001C47AE);  // 001C47A9 call 0x0011DB70
    if (c.eax != 0) {  // 001C47B0 jz 0x001C47B6
        c.eax = R32(c.eax);  // 001C47B2 mov eax, [eax]
        goto loc_001C47B8;  // 001C47B4 jmp 0x001C47B8
    }
    c.eax = 0u;  // 001C47B6 xor eax, eax
loc_001C47B8:
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 001C47BA setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001C4877;  // 001C47BF jz 0x001C4877
    if ((c.ebx & 0xFF) != 0) goto loc_001C4877;  // 001C47C7 jnz 0x001C4877
    Push(c, 0x64u);  // 001C47CD push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C47D5);  // 001C47CF call [0x0092222C]
    c.ecx = 0u;  // 001C47D5 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001C47D7 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x14u)) ? 1u : 0u);  // 001C47DD setl cl
    c.eax = c.ecx;  // 001C47E0 mov eax, ecx
    if (c.eax == 0) goto loc_001C483F;  // 001C47E4 jz 0x001C483F
    Push(c, c.ecx);  // 001C47E6 push ecx
    c.eax = c.esp;  // 001C47E7 mov eax, esp
    c.edx = c.esp + 0x17u;  // 001C47E9 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001C47ED mov [esp+0x28], esp
    Push(c, c.edx);  // 001C47F1 push edx
    W32(c.eax, c.esi);  // 001C47F2 mov [eax], esi
    CallAt(c, 0x001A3DD0, 0x001C47F9);  // 001C47F4 call 0x001A3DD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001C47F9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001C47FB add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001C483F;  // 001C4800 jz 0x001C483F
    Push(c, c.ecx);  // 001C4802 push ecx
    c.eax = c.esp;  // 001C4803 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C4805 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001C4809 mov [eax], esi
    CallAt(c, 0x001A3D90, 0x001C4810);  // 001C480B call 0x001A3D90
loc_001C4810:
    c.ecx = R32(0x8CD7DCu);  // 001C4810 mov ecx, [0x008CD7DC]
    c.eax = R32(c.eax);  // 001C4816 mov eax, [eax]
    Push(c, 0x0u);  // 001C4818 push 0x00
    Push(c, 0x3F800000u);  // 001C481A push 0x3F800000
    Push(c, 0x3F99999Au);  // 001C481F push 0x3F99999A
    Push(c, 0x3F800000u);  // 001C4824 push 0x3F800000
    Push(c, c.ecx);  // 001C4829 push ecx
    Push(c, c.eax);  // 001C482A push eax
    Push(c, 0x9E83B205u);  // 001C482B push 0x9E83B205
    Push(c, c.esi);  // 001C4830 push esi
    CallAt(c, R32(0x9225E4u), 0x001C4837);  // 001C4831 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001C4837 add esp, 0x24
    goto loc_001C4A20;  // 001C483A jmp 0x001C4A20
loc_001C483F:
    Push(c, c.esi);  // 001C483F push esi
    CallAt(c, 0x0011DB20, 0x001C4845);  // 001C4840 call 0x0011DB20
    c.edi = c.eax;  // 001C4845 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C4847 add esp, 0x04
    if (c.edi == 0) {  // 001C484C jnz 0x001C4853
        c.edi = 0x922E94u;  // 001C484E mov edi, 0x922E94
    }
    Push(c, 0x9DC74345u);  // 001C4853 push 0x9DC74345
    c.ecx = c.edi;  // 001C4858 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C485F);  // 001C485A call 0x0011DB70
    if (c.eax == 0) {  // 001C4861 jnz 0x001C4870
        Push(c, c.eax);  // 001C4863 push eax
        Push(c, 0x9DC74345u);  // 001C4864 push 0x9DC74345
        c.ecx = c.edi;  // 001C4869 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C4870);  // 001C486B call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001C4870 mov eax, [eax]
    goto loc_001C49F8;  // 001C4872 jmp 0x001C49F8
loc_001C4877:
    Push(c, c.esi);  // 001C4877 push esi
    CallAt(c, 0x0011DB20, 0x001C487D);  // 001C4878 call 0x0011DB20
    c.ebp = c.eax;  // 001C487D mov ebp, eax
    c.esp = c.esp + 0x4u;  // 001C487F add esp, 0x04
    if (c.ebp == 0) {  // 001C4884 jnz 0x001C488B
        c.ebp = 0x922E94u;  // 001C4886 mov ebp, 0x922E94
    }
    Push(c, 0x32292CF8u);  // 001C488B push 0x32292CF8
    c.ecx = c.ebp;  // 001C4890 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001C4897);  // 001C4892 call 0x0011DB70
    c.edi = c.eax;  // 001C4897 mov edi, eax
    if (c.edi == 0) {  // 001C489B jnz 0x001C48B1
        c.eax = R32(0x922EC0u);  // 001C489D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001C48A2 push eax
        Push(c, 0x32292CF8u);  // 001C48A3 push 0x32292CF8
        c.ecx = c.ebp;  // 001C48A8 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001C48AF);  // 001C48AA call 0x0011EA10
        c.edi = c.eax;  // 001C48AF mov edi, eax
    }
    CallAt(c, R32(0x9223C4u), 0x001C48B7);  // 001C48B1 call [0x009223C4]
    c.edi = R32(c.edi);  // 001C48B7 mov edi, [edi]
    c.ecx = 0u;  // 001C48B9 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001C48BD setl cl
    c.eax = c.ecx;  // 001C48C0 mov eax, ecx
    if (c.eax != 0) goto loc_001C4A5D;  // 001C48C4 jnz 0x001C4A5D
    Push(c, c.esi);  // 001C48CA push esi
    CallAt(c, 0x0011DB20, 0x001C48D0);  // 001C48CB call 0x0011DB20
    c.edi = c.eax;  // 001C48D0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C48D2 add esp, 0x04
    if (c.edi == 0) {  // 001C48D7 jnz 0x001C48DE
        c.edi = 0x922E94u;  // 001C48D9 mov edi, 0x922E94
    }
    Push(c, 0x8EF2AD7Cu);  // 001C48DE push 0x8EF2AD7C
    c.ecx = c.edi;  // 001C48E3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C48EA);  // 001C48E5 call 0x0011DB70
    if (c.eax == 0) {  // 001C48EC jnz 0x001C4900
        c.eax = R32(0x922EC0u);  // 001C48EE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001C48F3 push eax
        Push(c, 0x8EF2AD7Cu);  // 001C48F4 push 0x8EF2AD7C
        c.ecx = c.edi;  // 001C48F9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C4900);  // 001C48FB call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001C4900 cvtsi2ss xmm0, [eax]
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001C490B jbe 0x001C4914
        c.eax = 0x1u;  // 001C490D mov eax, 0x01
        goto loc_001C4916;  // 001C4912 jmp 0x001C4916
    }
    c.eax = 0u;  // 001C4914 xor eax, eax
loc_001C4916:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001C4916 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001C4921 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001C4A5D;  // 001C4925 jp 0x001C4A5D
    Push(c, c.esi);  // 001C492B push esi
    CallAt(c, R32(0x922708u), 0x001C4932);  // 001C492C call [0x00922708]
    c.edx = R32(0x922EFCu);  // 001C4932 mov edx, [0x00922EFC]
    c.eax = R32(c.edx + 0xC0u);  // 001C4938 mov eax, [edx+0xC0]
    FstpF(c, c.esp + 0x20u);  // 001C493E fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 001C4942 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 001C4946 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001C494A movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x4u;  // 001C4950 add esp, 0x04
    W32(c.esp + 0x24u, c.ecx);  // 001C4953 mov [esp+0x24], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 001C495C jbe 0x001C4965
        c.eax = 0x1u;  // 001C495E mov eax, 0x01
        goto loc_001C4967;  // 001C4963 jmp 0x001C4967
    }
    c.eax = 0u;  // 001C4965 xor eax, eax
loc_001C4967:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001C4967 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001C4972 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001C49AD;  // 001C4976 jnp 0x001C49AD
    if ((c.ebx & 0xFF) != 0) goto loc_001C49AD;  // 001C497A jnz 0x001C49AD
    Push(c, c.ecx);  // 001C497C push ecx
    c.eax = c.esp;  // 001C497D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C497F mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001C4983 mov [eax], esi
    CallAt(c, 0x00190DD0, 0x001C498A);  // 001C4985 call 0x00190DD0
    c.ecx = R32(c.eax);  // 001C498A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C498C add esp, 0x04
    if (c.ecx != 0x385D90u) goto loc_001C49AD;  // 001C4995 jnz 0x001C49AD
    Push(c, c.ecx);  // 001C4997 push ecx
    c.eax = c.esp;  // 001C4998 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C499A mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001C499E mov [eax], esi
    CallAt(c, 0x001B2ED0, 0x001C49A5);  // 001C49A0 call 0x001B2ED0
    c.esp = c.esp + 0x4u;  // 001C49A5 add esp, 0x04
    goto loc_001C45C0;  // 001C49A8 jmp 0x001C45C0
loc_001C49AD:
    c.eax = 0x3A09EBu;  // 001C49AD mov eax, 0x3A09EB
    Push(c, c.eax);  // 001C49B2 push eax
    c.ecx = 0x70B89A4u;  // 001C49B3 mov ecx, 0x70B89A4
    Push(c, c.ecx);  // 001C49B8 push ecx
    Push(c, c.ecx);  // 001C49B9 push ecx
    c.eax = c.esp;  // 001C49BA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001C49BC mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001C49C0 mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001C49C7);  // 001C49C2 call 0x001A00C0
    Push(c, 0x64u);  // 001C49C7 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C49CF);  // 001C49C9 call [0x0092222C]
    c.ecx = 0u;  // 001C49CF xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 001C49D1 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x28u)) ? 1u : 0u);  // 001C49D7 setl cl
    if (c.ecx != 0) {  // 001C49DC jz 0x001C49E5
        c.eax = R32(0x8CF5E8u);  // 001C49DE mov eax, [0x008CF5E8]
        goto loc_001C49F8;  // 001C49E3 jmp 0x001C49F8
    }
    c.ecx = 0u;  // 001C49E5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x46u)) ? 1u : 0u);  // 001C49EA setl cl
    c.eax = c.ecx;  // 001C49ED mov eax, ecx
    if (c.eax == 0) goto loc_001C4A3C;  // 001C49F1 jz 0x001C4A3C
    c.eax = R32(0x8CF5F4u);  // 001C49F3 mov eax, [0x008CF5F4]
loc_001C49F8:
    c.edx = R32(0x8CD7DCu);  // 001C49F8 mov edx, [0x008CD7DC]
    Push(c, 0x0u);  // 001C49FE push 0x00
    Push(c, 0x3F800000u);  // 001C4A00 push 0x3F800000
    Push(c, 0x3F99999Au);  // 001C4A05 push 0x3F99999A
    Push(c, 0x3F800000u);  // 001C4A0A push 0x3F800000
    Push(c, c.edx);  // 001C4A0F push edx
    Push(c, c.eax);  // 001C4A10 push eax
loc_001C4A11:
    Push(c, 0x9E83B205u);  // 001C4A11 push 0x9E83B205
    Push(c, c.esi);  // 001C4A16 push esi
    CallAt(c, R32(0x9225E4u), 0x001C4A1D);  // 001C4A17 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001C4A1D add esp, 0x20
loc_001C4A20:
    c.eax = 0x9E83B205u;  // 001C4A20 mov eax, 0x9E83B205
    Push(c, c.eax);  // 001C4A25 push eax
    Push(c, c.ecx);  // 001C4A26 push ecx
    c.eax = c.esp;  // 001C4A27 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001C4A29 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001C4A2D mov [eax], esi
    CallAt(c, 0x0011E570, 0x001C4A34);  // 001C4A2F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001C4A34 add esp, 0x08
    goto loc_001C45C0;  // 001C4A37 jmp 0x001C45C0
loc_001C4A3C:
    c.ecx = R32(0x8CD7DCu);  // 001C4A3C mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CF600u);  // 001C4A42 mov edx, [0x008CF600]
    Push(c, 0x0u);  // 001C4A48 push 0x00
    Push(c, 0x3F800000u);  // 001C4A4A push 0x3F800000
    Push(c, 0x3F99999Au);  // 001C4A4F push 0x3F99999A
    Push(c, 0x3F800000u);  // 001C4A54 push 0x3F800000
    Push(c, c.ecx);  // 001C4A59 push ecx
    Push(c, c.edx);  // 001C4A5A push edx
    goto loc_001C4A11;  // 001C4A5B jmp 0x001C4A11
loc_001C4A5D:
    c.eax = R32(0x8CD7DCu);  // 001C4A5D mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CF780u);  // 001C4A62 mov ecx, [0x008CF780]
    Push(c, 0x0u);  // 001C4A68 push 0x00
    Push(c, 0x3F800000u);  // 001C4A6A push 0x3F800000
    Push(c, 0x3F99999Au);  // 001C4A6F push 0x3F99999A
    Push(c, 0x3F800000u);  // 001C4A74 push 0x3F800000
    Push(c, c.eax);  // 001C4A79 push eax
    Push(c, c.ecx);  // 001C4A7A push ecx
    goto loc_001C4A11;  // 001C4A7B jmp 0x001C4A11
}

// BroScr_GetClosestNodeFromArray (001A8FC0): (a place, an array of nodes, nodes to leave out, a largest distance) the node of the array nearest to the place that is not in the second array
void BroScr_GetClosestNodeFromArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 001A8FC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001A8FC6 push 0xFFFFFFFF
    Push(c, 0x370702u);  // 001A8FC8 push 0x370702
    Push(c, c.eax);  // 001A8FCD push eax
    W32(c.fs_base, c.esp);  // 001A8FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 001A8FD5 sub esp, 0x38
    Push(c, c.ebp);  // 001A8FD8 push ebp
    Push(c, c.esi);  // 001A8FD9 push esi
    c.esi = R32(c.esp + 0x60u);  // 001A8FDA mov esi, [esp+0x60]
    c.eax = R32(c.esi + 0x4u);  // 001A8FDE mov eax, [esi+0x04]
    c.ebp = 0u;  // 001A8FE1 xor ebp, ebp
    if (c.eax == c.ebp) {  // 001A8FE5 jnz 0x001A9004
        c.eax = R32(c.esp + 0x50u);  // 001A8FE7 mov eax, [esp+0x50]
        c.ecx = R32(0x922EA0u);  // 001A8FEB mov ecx, [0x00922EA0]
        c.esi = Pop(c);  // 001A8FF1 pop esi
        W32(c.eax, c.ecx);  // 001A8FF2 mov [eax], ecx
        c.ebp = Pop(c);  // 001A8FF4 pop ebp
        c.ecx = R32(c.esp + 0x38u);  // 001A8FF5 mov ecx, [esp+0x38]
        W32(c.fs_base, c.ecx);  // 001A8FF9 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x44u;  // 001A9000 add esp, 0x44
        return Ret(c);  // 001A9003 ret
    }
    Push(c, c.ebx);  // 001A9004 push ebx
    c.ecx = 0u;  // 001A9005 xor ecx, ecx
    Push(c, c.edi);  // 001A9007 push edi
    W32(c.esp + 0x24u, c.ecx);  // 001A9008 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.ebp);  // 001A900C mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 001A9010 mov [esp+0x2C], ebp
    c.eax = R32(c.esp + 0x6Cu);  // 001A9014 mov eax, [esp+0x6C]
    c.eax = R32(c.eax + 0x4u);  // 001A9018 mov eax, [eax+0x04]
    c.edx = R32(0x922EC0u);  // 001A901B mov edx, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 001A9021 movss xmm0, dword ptr [0x00922EAC]
    c.edi = 0u;  // 001A9029 xor edi, edi
    ua = c.eax; ub = c.ebp;
    c.eax = R32(c.esi + 0x8u);  // 001A902D mov eax, [esi+0x08]
    W32(c.esp + 0x50u, c.ebp);  // 001A9030 mov [esp+0x50], ebp
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 001A9034 movss [esp+0x68], xmm0
    W32(c.esp + 0x10u, c.edx);  // 001A903A mov [esp+0x10], edx
    if (ua == ub) goto loc_001A9226;  // 001A903E jz 0x001A9226
    c.edx = 0u;  // 001A9044 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001A9048 setnle dl
    c.eax = c.edx;  // 001A904B mov eax, edx
    if (c.eax == c.ebp) goto loc_001A9081;  // 001A904F jz 0x001A9081
loc_001A9051:
    if (c.edi >= R32(c.esp + 0x2Cu)) {  // 001A9055 jb 0x001A906C
        c.eax = c.edi + 0x1u;  // 001A9057 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 001A905A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001A905D push ecx
        Push(c, c.eax);  // 001A905E push eax
        c.ecx = c.esp + 0x2Cu;  // 001A905F lea ecx, [esp+0x2C]
        CallAt(c, 0x0017BAA0, 0x001A9068);  // 001A9063 call 0x0017BAA0
        c.ecx = R32(c.esp + 0x24u);  // 001A9068 mov ecx, [esp+0x24]
    }
    W8(c.ecx + c.edi * 1, uint8_t(0x0u));  // 001A906C mov byte ptr [ecx+edi*1], 0x00
    c.eax = R32(c.esi + 0x8u);  // 001A9070 mov eax, [esi+0x08]
    c.edx = 0u;  // 001A9073 xor edx, edx
    c.edi = c.edi + 1u;  // 001A9075 inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A9078 setl dl
    c.eax = c.edx;  // 001A907B mov eax, edx
    if (c.eax != c.ebp) goto loc_001A9051;  // 001A907F jnz 0x001A9051
loc_001A9081:
    c.eax = R32(c.esi + 0x8u);  // 001A9081 mov eax, [esi+0x08]
    c.ecx = 0u;  // 001A9084 xor ecx, ecx
    c.edi = 0u;  // 001A9086 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001A908A setnle cl
    c.eax = c.ecx;  // 001A908D mov eax, ecx
    if (c.eax == c.ebp) goto loc_001A9144;  // 001A9091 jz 0x001A9144
loc_001A9097:
    c.edx = R32(c.esp + 0x6Cu);  // 001A9097 mov edx, [esp+0x6C]
    c.eax = R32(c.edx + 0x8u);  // 001A909B mov eax, [edx+0x08]
    c.ecx = 0u;  // 001A909E xor ecx, ecx
    c.ebp = 0u;  // 001A90A0 xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A90A4 setnle cl
    if (c.ecx == 0) goto loc_001A912F;  // 001A90A9 jz 0x001A912F
loc_001A90B0:
    if (c.ebp < c.eax) {  // 001A90B2 jnb 0x001A90BF
        c.eax = R32(c.esp + 0x6Cu);  // 001A90B4 mov eax, [esp+0x6C]
        c.ecx = R32(c.eax);  // 001A90B8 mov ecx, [eax]
        c.ebx = c.ecx + c.ebp * 4;  // 001A90BA lea ebx, [ecx+ebp*4]
        goto loc_001A90D7;  // 001A90BD jmp 0x001A90D7
    }
    c.ebx = R32(c.esp + 0x6Cu);  // 001A90BF mov ebx, [esp+0x6C]
    c.eax = c.ebp + 0x1u;  // 001A90C3 lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 001A90C6 lea edx, [eax+0x03]
    Push(c, c.edx);  // 001A90C9 push edx
    Push(c, c.eax);  // 001A90CA push eax
    c.ecx = c.ebx;  // 001A90CB mov ecx, ebx
    CallAt(c, 0x0045D480, 0x001A90D2);  // 001A90CD call 0x0045D480
    c.eax = R32(c.ebx);  // 001A90D2 mov eax, [ebx]
    c.ebx = c.eax + c.ebp * 4;  // 001A90D4 lea ebx, [eax+ebp*4]
loc_001A90D7:
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001A90DA jb 0x001A90EB
        c.ecx = c.edi + 0x4u;  // 001A90DC lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 001A90DF push ecx
        c.edx = c.edi + 0x1u;  // 001A90E0 lea edx, [edi+0x01]
        Push(c, c.edx);  // 001A90E3 push edx
        c.ecx = c.esi;  // 001A90E4 mov ecx, esi
        CallAt(c, 0x0045D480, 0x001A90EB);  // 001A90E6 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 001A90EB mov eax, [esi]
    c.ecx = c.edi * 4;  // 001A90ED lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 001A90F4 add eax, ecx
    c.eax = R32(c.eax);  // 001A90F6 mov eax, [eax]
    if (c.eax == R32(c.ebx)) {  // 001A90FA jnz 0x001A911C
        if (c.edi >= R32(c.esp + 0x2Cu)) {  // 001A9100 jb 0x001A9113
            c.ecx = c.edi + 0x4u;  // 001A9102 lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 001A9105 push ecx
            c.edx = c.edi + 0x1u;  // 001A9106 lea edx, [edi+0x01]
            Push(c, c.edx);  // 001A9109 push edx
            c.ecx = c.esp + 0x2Cu;  // 001A910A lea ecx, [esp+0x2C]
            CallAt(c, 0x0017BAA0, 0x001A9113);  // 001A910E call 0x0017BAA0
        }
        c.eax = R32(c.esp + 0x24u);  // 001A9113 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 001A9117 add eax, edi
        W8(c.eax, uint8_t(0x1u));  // 001A9119 mov byte ptr [eax], 0x01
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 001A911C mov ecx, [esp+0x6C]
    c.eax = R32(c.ecx + 0x8u);  // 001A9120 mov eax, [ecx+0x08]
    c.ebp = c.ebp + 1u;  // 001A9123 inc ebp
    c.ecx = 0u;  // 001A9124 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 001A9128 setl cl
    if (c.ecx != 0) goto loc_001A90B0;  // 001A912D jnz 0x001A90B0
loc_001A912F:
    c.eax = R32(c.esi + 0x8u);  // 001A912F mov eax, [esi+0x08]
    c.edx = 0u;  // 001A9132 xor edx, edx
    c.edi = c.edi + 1u;  // 001A9134 inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A9137 setl dl
    c.eax = c.edx;  // 001A913A mov eax, edx
    if (c.eax != 0) goto loc_001A9097;  // 001A913E jnz 0x001A9097
loc_001A9144:
    c.eax = R32(c.esi + 0x8u);  // 001A9144 mov eax, [esi+0x08]
    c.ecx = 0u;  // 001A9147 xor ecx, ecx
    SetLow8(c.ebx, 0u);  // 001A9149 xor bl, bl
    c.edi = 0u;  // 001A914B xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A914F setnle cl
    c.eax = c.ecx;  // 001A9152 mov eax, ecx
    if (c.eax == 0) goto loc_001A9201;  // 001A9156 jz 0x001A9201
    c.esp = c.esp;  // 001A915C lea esp, [esp]
loc_001A9160:
    if (c.edi >= R32(c.esp + 0x2Cu)) {  // 001A9164 jb 0x001A9177
        c.eax = c.edi + 0x4u;  // 001A9166 lea eax, [edi+0x04]
        Push(c, c.eax);  // 001A9169 push eax
        c.ecx = c.edi + 0x1u;  // 001A916A lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 001A916D push ecx
        c.ecx = c.esp + 0x2Cu;  // 001A916E lea ecx, [esp+0x2C]
        CallAt(c, 0x0017BAA0, 0x001A9177);  // 001A9172 call 0x0017BAA0
    }
    c.edx = R32(c.esp + 0x24u);  // 001A9177 mov edx, [esp+0x24]
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.edi * 1)));  // 001A917B mov cl, byte ptr [edx+edi*1]
    ua = (c.ecx & 0xFF);
    c.eax = c.edx + c.edi * 1;  // 001A9180 lea eax, [edx+edi*1]
    if (ua == 0) {  // 001A9183 jnz 0x001A91E4
        ua = c.edi; ub = R32(c.esi + 0x8u);
        SetLow8(c.ebx, 0x1u);  // 001A9188 mov bl, 0x01
        if (ua >= ub) {  // 001A918A jb 0x001A919B
            c.ecx = c.edi + 0x4u;  // 001A918C lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 001A918F push ecx
            c.edx = c.edi + 0x1u;  // 001A9190 lea edx, [edi+0x01]
            Push(c, c.edx);  // 001A9193 push edx
            c.ecx = c.esi;  // 001A9194 mov ecx, esi
            CallAt(c, 0x0045D480, 0x001A919B);  // 001A9196 call 0x0045D480
        }
        c.eax = R32(c.esi);  // 001A919B mov eax, [esi]
        c.ecx = R32(c.eax + c.edi * 4);  // 001A919D mov ecx, [eax+edi*4]
        c.eax = c.eax + c.edi * 4;  // 001A91A0 lea eax, [eax+edi*4]
        Push(c, c.ecx);  // 001A91A3 push ecx
        c.edx = c.esp + 0x40u;  // 001A91A4 lea edx, [esp+0x40]
        Push(c, c.edx);  // 001A91A8 push edx
        CallAt(c, R32(0x922AB8u), 0x001A91AF);  // 001A91A9 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 001A91AF mov ecx, [eax]
        W32(c.esp + 0x38u, c.ecx);  // 001A91B1 mov [esp+0x38], ecx
        c.edx = R32(c.eax + 0x4u);  // 001A91B5 mov edx, [eax+0x04]
        W32(c.esp + 0x3Cu, c.edx);  // 001A91B8 mov [esp+0x3C], edx
        c.eax = R32(c.eax + 0x8u);  // 001A91BC mov eax, [eax+0x08]
        c.ecx = c.esp + 0x38u;  // 001A91BF lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 001A91C3 push ecx
        c.edx = c.esp + 0x68u;  // 001A91C4 lea edx, [esp+0x68]
        Push(c, c.edx);  // 001A91C8 push edx
        W32(c.esp + 0x48u, c.eax);  // 001A91C9 mov [esp+0x48], eax
        CallAt(c, R32(0x922268u), 0x001A91D3);  // 001A91CD call [0x00922268]
        c.eax = R32(c.esi + 0x8u);  // 001A91D3 mov eax, [esi+0x08]
        FstpF(c, c.esp + 0x78u);  // 001A91D6 fstp [esp+0x78]
        W32(c.esp + 0x20u, c.edi);  // 001A91DA mov [esp+0x20], edi
        c.esp = c.esp + 0x10u;  // 001A91DE add esp, 0x10
        c.edi = c.eax + 0x1u;  // 001A91E1 lea edi, [eax+0x01]
    }
    c.eax = R32(c.esi + 0x8u);  // 001A91E4 mov eax, [esi+0x08]
    c.ecx = 0u;  // 001A91E7 xor ecx, ecx
    c.edi = c.edi + 1u;  // 001A91E9 inc edi
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A91EC setl cl
    c.eax = c.ecx;  // 001A91EF mov eax, ecx
    if (c.eax != 0) goto loc_001A9160;  // 001A91F3 jnz 0x001A9160
    if ((c.ebx & 0xFF) != 0) goto loc_001A92BE;  // 001A91FB jnz 0x001A92BE
loc_001A9201:
    c.eax = R32(c.esp + 0x24u);  // 001A9201 mov eax, [esp+0x24]
    ua = c.eax;
    c.esi = R32(c.esp + 0x58u);  // 001A9207 mov esi, [esp+0x58]
    c.edx = R32(0x922EA0u);  // 001A920B mov edx, [0x00922EA0]
    W32(c.esi, c.edx);  // 001A9211 mov [esi], edx
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 001A9213 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua == 0) goto loc_001A949F;  // 001A921B jz 0x001A949F
    goto loc_001A9496;  // 001A9221 jmp 0x001A9496
loc_001A9226:
    c.ecx = 0u;  // 001A9226 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001A922A setnle cl
    if (c.ecx == c.ebp) goto loc_001A92BE;  // 001A922F jz 0x001A92BE
loc_001A9235:
    if (c.edi >= c.eax) {  // 001A9237 jb 0x001A9248
        c.ecx = c.edi + 0x4u;  // 001A9239 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 001A923C push ecx
        c.edx = c.edi + 0x1u;  // 001A923D lea edx, [edi+0x01]
        Push(c, c.edx);  // 001A9240 push edx
        c.ecx = c.esi;  // 001A9241 mov ecx, esi
        CallAt(c, 0x0045D480, 0x001A9248);  // 001A9243 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 001A9248 mov eax, [esi]
    c.ecx = R32(c.eax + c.edi * 4);  // 001A924A mov ecx, [eax+edi*4]
    if (c.ecx == c.ebp) goto loc_001A92AB;  // 001A924F jz 0x001A92AB
    if (c.ecx == 0xFFFFFFFFu) goto loc_001A92AB;  // 001A9254 jz 0x001A92AB
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001A9259 jnbe 0x001A9268
        Push(c, 0x4u);  // 001A925B push 0x04
        Push(c, 0x1u);  // 001A925D push 0x01
        c.ecx = c.esi;  // 001A925F mov ecx, esi
        CallAt(c, 0x0045D480, 0x001A9266);  // 001A9261 call 0x0045D480
        c.eax = R32(c.esi);  // 001A9266 mov eax, [esi]
    }
    c.eax = R32(c.eax);  // 001A9268 mov eax, [eax]
    Push(c, c.eax);  // 001A926A push eax
    c.ecx = c.esp + 0x40u;  // 001A926B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001A926F push ecx
    CallAt(c, R32(0x922AB8u), 0x001A9276);  // 001A9270 call [0x00922AB8]
    c.edx = R32(c.eax);  // 001A9276 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 001A9278 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 001A927C mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 001A927F mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 001A9283 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 001A9286 lea eax, [esp+0x38]
    Push(c, c.eax);  // 001A928A push eax
    c.ecx = c.esp + 0x68u;  // 001A928B lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 001A928F push ecx
    W32(c.esp + 0x48u, c.edx);  // 001A9290 mov [esp+0x48], edx
    CallAt(c, R32(0x922268u), 0x001A929A);  // 001A9294 call [0x00922268]
    c.eax = R32(c.esi + 0x8u);  // 001A929A mov eax, [esi+0x08]
    FstpF(c, c.esp + 0x78u);  // 001A929D fstp [esp+0x78]
    W32(c.esp + 0x20u, c.edi);  // 001A92A1 mov [esp+0x20], edi
    c.esp = c.esp + 0x10u;  // 001A92A5 add esp, 0x10
    c.edi = c.eax + 0x1u;  // 001A92A8 lea edi, [eax+0x01]
loc_001A92AB:
    c.eax = R32(c.esi + 0x8u);  // 001A92AB mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 001A92AE inc edi
    c.ecx = 0u;  // 001A92AF xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A92B3 setl cl
    if (c.ecx != c.ebp) goto loc_001A9235;  // 001A92B8 jnz 0x001A9235
loc_001A92BE:
    c.eax = R32(c.esi + 0x8u);  // 001A92BE mov eax, [esi+0x08]
    c.ecx = 0u;  // 001A92C1 xor ecx, ecx
    c.ebp = 0u;  // 001A92C3 xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A92C7 setnle cl
    if (c.ecx == 0) goto loc_001A944A;  // 001A92CC jz 0x001A944A
loc_001A92D2:
    if (c.ebp >= c.eax) {  // 001A92D4 jb 0x001A92E5
        c.edx = c.ebp + 0x4u;  // 001A92D6 lea edx, [ebp+0x04]
        Push(c, c.edx);  // 001A92D9 push edx
        c.eax = c.ebp + 0x1u;  // 001A92DA lea eax, [ebp+0x01]
        Push(c, c.eax);  // 001A92DD push eax
        c.ecx = c.esi;  // 001A92DE mov ecx, esi
        CallAt(c, 0x0045D480, 0x001A92E5);  // 001A92E0 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 001A92E5 mov eax, [esi]
    c.ecx = c.ebp * 4;  // 001A92E7 lea ecx, [ebp*4]
    c.eax = c.eax + c.ecx;  // 001A92EE add eax, ecx
    c.eax = R32(c.eax);  // 001A92F0 mov eax, [eax]
    if (c.eax == 0) goto loc_001A9437;  // 001A92F4 jz 0x001A9437
    if (c.eax == 0xFFFFFFFFu) goto loc_001A9437;  // 001A92FD jz 0x001A9437
    c.ecx = R32(c.esp + 0x6Cu);  // 001A9303 mov ecx, [esp+0x6C]
    c.eax = R32(c.ecx + 0x4u);  // 001A9307 mov eax, [ecx+0x04]
    ua = c.eax;
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 001A930C mov byte ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_001A93A0;  // 001A9311 jz 0x001A93A0
    c.edx = c.ecx;  // 001A9317 mov edx, ecx
    c.eax = R32(c.edx + 0x8u);  // 001A9319 mov eax, [edx+0x08]
    c.ecx = 0u;  // 001A931C xor ecx, ecx
    c.edi = 0u;  // 001A931E xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A9322 setnle cl
    if (c.ecx == 0) goto loc_001A93A0;  // 001A9327 jz 0x001A93A0
    c.esp = c.esp;  // 001A9329 lea esp, [esp]
loc_001A9330:
    if (c.edi < c.eax) {  // 001A9332 jnb 0x001A933F
        c.eax = R32(c.esp + 0x6Cu);  // 001A9334 mov eax, [esp+0x6C]
        c.ecx = R32(c.eax);  // 001A9338 mov ecx, [eax]
        c.ebx = c.ecx + c.edi * 4;  // 001A933A lea ebx, [ecx+edi*4]
        goto loc_001A9357;  // 001A933D jmp 0x001A9357
    }
    c.ebx = R32(c.esp + 0x6Cu);  // 001A933F mov ebx, [esp+0x6C]
    c.eax = c.edi + 0x1u;  // 001A9343 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 001A9346 lea edx, [eax+0x03]
    Push(c, c.edx);  // 001A9349 push edx
    Push(c, c.eax);  // 001A934A push eax
    c.ecx = c.ebx;  // 001A934B mov ecx, ebx
    CallAt(c, 0x0045D480, 0x001A9352);  // 001A934D call 0x0045D480
    c.eax = R32(c.ebx);  // 001A9352 mov eax, [ebx]
    c.ebx = c.eax + c.edi * 4;  // 001A9354 lea ebx, [eax+edi*4]
loc_001A9357:
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001A935A jb 0x001A936B
        c.ecx = c.ebp + 0x4u;  // 001A935C lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 001A935F push ecx
        c.edx = c.ebp + 0x1u;  // 001A9360 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 001A9363 push edx
        c.ecx = c.esi;  // 001A9364 mov ecx, esi
        CallAt(c, 0x0045D480, 0x001A936B);  // 001A9366 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 001A936B mov eax, [esi]
    c.ecx = c.ebp * 4;  // 001A936D lea ecx, [ebp*4]
    c.eax = c.eax + c.ecx;  // 001A9374 add eax, ecx
    c.eax = R32(c.eax);  // 001A9376 mov eax, [eax]
    if (c.eax == R32(c.ebx)) {  // 001A937A jnz 0x001A9381
        W8(c.esp + 0x14u, uint8_t(0x1u));  // 001A937C mov byte ptr [esp+0x14], 0x01
    }
    c.eax = R32(c.esp + 0x6Cu);  // 001A9381 mov eax, [esp+0x6C]
    c.eax = R32(c.eax + 0x8u);  // 001A9385 mov eax, [eax+0x08]
    c.edi = c.edi + 1u;  // 001A9388 inc edi
    c.ecx = 0u;  // 001A9389 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A938D setl cl
    if (c.ecx != 0) goto loc_001A9330;  // 001A9392 jnz 0x001A9330
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 001A9394 mov al, byte ptr [esp+0x14]
    if ((c.eax & 0xFF) != 0) goto loc_001A9437;  // 001A939A jnz 0x001A9437
loc_001A93A0:
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001A93A3 jb 0x001A93B4
        c.ecx = c.ebp + 0x4u;  // 001A93A5 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 001A93A8 push ecx
        c.edx = c.ebp + 0x1u;  // 001A93A9 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 001A93AC push edx
        c.ecx = c.esi;  // 001A93AD mov ecx, esi
        CallAt(c, 0x0045D480, 0x001A93B4);  // 001A93AF call 0x0045D480
    }
    c.eax = R32(c.esi);  // 001A93B4 mov eax, [esi]
    c.ecx = c.ebp * 4;  // 001A93B6 lea ecx, [ebp*4]
    c.eax = c.eax + c.ecx;  // 001A93BD add eax, ecx
    c.eax = R32(c.eax);  // 001A93BF mov eax, [eax]
    Push(c, c.eax);  // 001A93C1 push eax
    c.ecx = c.esp + 0x40u;  // 001A93C2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001A93C6 push ecx
    CallAt(c, R32(0x922AB8u), 0x001A93CD);  // 001A93C7 call [0x00922AB8]
    c.edx = R32(c.eax);  // 001A93CD mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 001A93CF mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 001A93D3 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 001A93D6 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 001A93DA mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 001A93DD lea eax, [esp+0x38]
    Push(c, c.eax);  // 001A93E1 push eax
    c.ecx = c.esp + 0x68u;  // 001A93E2 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 001A93E6 push ecx
    W32(c.esp + 0x48u, c.edx);  // 001A93E7 mov [esp+0x48], edx
    CallAt(c, R32(0x922268u), 0x001A93F1);  // 001A93EB call [0x00922268]
    c.edx = R32(c.esp + 0x78u);  // 001A93F1 mov edx, [esp+0x78]
    FstpF(c, c.esp + 0x28u);  // 001A93F5 fstp [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 001A93F9 mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 001A93FD mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001A9401 movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 001A9407 add esp, 0x10
    W32(c.esp + 0x20u, c.ecx);  // 001A940A mov [esp+0x20], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 001A9413 jbe 0x001A941C
        c.eax = 0x1u;  // 001A9415 mov eax, 0x01
        goto loc_001A941E;  // 001A941A jmp 0x001A941E
    }
    c.eax = 0u;  // 001A941C xor eax, eax
loc_001A941E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001A941E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001A9429 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001A9437;  // 001A942D jnp 0x001A9437
    W32(c.esp + 0x68u, c.ecx);  // 001A942F mov [esp+0x68], ecx
    W32(c.esp + 0x10u, c.ebp);  // 001A9433 mov [esp+0x10], ebp
loc_001A9437:
    c.eax = R32(c.esi + 0x8u);  // 001A9437 mov eax, [esi+0x08]
    c.ebp = c.ebp + 1u;  // 001A943A inc ebp
    c.ecx = 0u;  // 001A943B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 001A943F setl cl
    if (c.ecx != 0) goto loc_001A92D2;  // 001A9444 jnz 0x001A92D2
loc_001A944A:
    c.edi = R32(c.esp + 0x10u);  // 001A944A mov edi, [esp+0x10]
    if (c.edi != R32(0x922EC0u)) {  // 001A9454 jz 0x001A947A
        if (c.edi >= R32(c.esi + 0x8u)) {  // 001A9459 jb 0x001A946A
            c.ecx = c.edi + 0x4u;  // 001A945B lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 001A945E push ecx
            c.edx = c.edi + 0x1u;  // 001A945F lea edx, [edi+0x01]
            Push(c, c.edx);  // 001A9462 push edx
            c.ecx = c.esi;  // 001A9463 mov ecx, esi
            CallAt(c, 0x0045D480, 0x001A946A);  // 001A9465 call 0x0045D480
        }
        c.eax = R32(c.esi);  // 001A946A mov eax, [esi]
        c.ecx = R32(c.eax + c.edi * 4);  // 001A946C mov ecx, [eax+edi*4]
        c.esi = R32(c.esp + 0x58u);  // 001A946F mov esi, [esp+0x58]
        c.eax = c.eax + c.edi * 4;  // 001A9473 lea eax, [eax+edi*4]
        W32(c.esi, c.ecx);  // 001A9476 mov [esi], ecx
        goto loc_001A9486;  // 001A9478 jmp 0x001A9486
    }
    c.esi = R32(c.esp + 0x58u);  // 001A947A mov esi, [esp+0x58]
    c.edx = R32(0x922EA0u);  // 001A947E mov edx, [0x00922EA0]
    W32(c.esi, c.edx);  // 001A9484 mov [esi], edx
loc_001A9486:
    c.eax = R32(c.esp + 0x24u);  // 001A9486 mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 001A948C mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua == 0) goto loc_001A949F;  // 001A9494 jz 0x001A949F
loc_001A9496:
    Push(c, c.eax);  // 001A9496 push eax
    CallAt(c, 0x002F5E10, 0x001A949C);  // 001A9497 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001A949C add esp, 0x04
loc_001A949F:
    c.ecx = R32(c.esp + 0x48u);  // 001A949F mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 001A94A3 pop edi
    c.ebx = Pop(c);  // 001A94A4 pop ebx
    c.eax = c.esi;  // 001A94A5 mov eax, esi
    c.esi = Pop(c);  // 001A94A7 pop esi
    c.ebp = Pop(c);  // 001A94A8 pop ebp
    W32(c.fs_base, c.ecx);  // 001A94A9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x44u;  // 001A94B0 add esp, 0x44
    return Ret(c);  // 001A94B3 ret
}

// BroScr_Mg42CoverSpotThink (001E2010): (a turret user's spawner) script thread: finds the turret by its target name, spawns the gunner again each time he is dead after his delay (fixed or random), and gives him the manual turret threads
void BroScr_Mg42CoverSpotThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E2010 push 0xFFFFFFFF
    Push(c, 0x372074u);  // 001E2012 push 0x372074
    c.eax = R32(c.fs_base);  // 001E2017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E201D push eax
    W32(c.fs_base, c.esp);  // 001E201E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 001E2025 sub esp, 0x5C
    Push(c, c.ebx);  // 001E2028 push ebx
    Push(c, c.ebp);  // 001E2029 push ebp
    Push(c, c.esi);  // 001E202A push esi
    Push(c, c.edi);  // 001E202B push edi
    Push(c, c.ecx);  // 001E202C push ecx
    c.ebx = 0u;  // 001E202D xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 001E202F mov [esp+0x20], ebx
    c.esi = R32(c.esp + 0x80u);  // 001E2033 mov esi, [esp+0x80]
    c.eax = c.esp;  // 001E203A mov eax, esp
    W32(c.eax, c.esi);  // 001E203C mov [eax], esi
    c.eax = c.esp + 0x16u;  // 001E203E lea eax, [esp+0x16]
    W32(c.esp + 0x38u, c.esp);  // 001E2042 mov [esp+0x38], esp
    Push(c, c.eax);  // 001E2046 push eax
    CallAt(c, 0x00193CB0, 0x001E204C);  // 001E2047 call 0x00193CB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E204C mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E204E add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 001E2053 jnz 0x001E2091
        Push(c, c.esi);  // 001E2055 push esi
        CallAt(c, 0x0011DB20, 0x001E205B);  // 001E2056 call 0x0011DB20
        c.esi = c.eax;  // 001E205B mov esi, eax
        c.esp = c.esp + 0x4u;  // 001E205D add esp, 0x04
        if (c.esi == c.ebx) {  // 001E2062 jnz 0x001E2069
            c.esi = 0x922E94u;  // 001E2064 mov esi, 0x922E94
        }
        Push(c, 0x97C730FDu);  // 001E2069 push 0x97C730FD
        c.ecx = c.esi;  // 001E206E mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E2075);  // 001E2070 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E2077 jnz 0x001E208B
            c.eax = R32(0x922EB4u);  // 001E2079 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001E207E push eax
            Push(c, 0x97C730FDu);  // 001E207F push 0x97C730FD
            c.ecx = c.esi;  // 001E2084 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E208B);  // 001E2086 call 0x0011EA10
        }
        W32(c.eax, 0x6C271E5Au);  // 001E208B mov dword ptr [eax], 0x6C271E5A
    }
    Push(c, 0x82DDA8u);  // 001E2091 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 001E2096 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001E209F);  // 001E209A call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 001E209F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001E20A3 push ecx
    c.ecx = c.esp + 0x80u;  // 001E20A4 lea ecx, [esp+0x80]
    W32(c.esp + 0x78u, c.ebx);  // 001E20AB mov [esp+0x78], ebx
    CallAt(c, 0x00119E50, 0x001E20B4);  // 001E20AF call 0x00119E50
    Push(c, c.ebx);  // 001E20B4 push ebx
    Push(c, c.ebx);  // 001E20B5 push ebx
    c.edx = c.esp + 0x1Cu;  // 001E20B6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E20BA push edx
    Push(c, c.eax);  // 001E20BB push eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 001E20BC mov byte ptr [esp+0x84], 0x01
    CallAt(c, R32(0x9221CCu), 0x001E20CA);  // 001E20C4 call [0x009221CC]
    c.esi = c.eax;  // 001E20CA mov esi, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 001E20CC or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 001E20CF add esp, 0x10
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x18u, c.esi);  // 001E20D4 mov [esp+0x18], esi
    if (ua == ub) {  // 001E20D8 jnz 0x001E20E0
        c.esi = 0u;  // 001E20DA xor esi, esi
        W32(c.esp + 0x18u, c.esi);  // 001E20DC mov [esp+0x18], esi
    }
    c.ecx = c.esp + 0x1Cu;  // 001E20E0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 001E20E4 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x001E20EE);  // 001E20E9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001E20EE lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.edi);  // 001E20F2 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x001E20FB);  // 001E20F6 call 0x0011D640
    if (c.esi == c.ebx) goto loc_001E25BA;  // 001E20FD jz 0x001E25BA
    if (c.esi == c.edi) goto loc_001E25BA;  // 001E2105 jz 0x001E25BA
    c.eax = c.esp + 0x1Cu;  // 001E210B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001E210F push eax
    c.ecx = c.esp + 0x1Cu;  // 001E2110 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119A80, 0x001E2119);  // 001E2114 call 0x00119A80
    Push(c, c.ebx);  // 001E2119 push ebx
    Push(c, c.ebx);  // 001E211A push ebx
    Push(c, c.ebx);  // 001E211B push ebx
    Push(c, 0xD786B4Cu);  // 001E211C push 0xD786B4C
    Push(c, c.eax);  // 001E2121 push eax
    W32(c.esp + 0x88u, 0x2u);  // 001E2122 mov dword ptr [esp+0x88], 0x02
    CallAt(c, R32(0x9221C4u), 0x001E2133);  // 001E212D call [0x009221C4]
    c.ebx = c.eax;  // 001E2133 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 001E2135 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 001E2138 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.ebx);  // 001E213C mov [esp+0x14], ebx
    W32(c.esp + 0x74u, c.edi);  // 001E2140 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x001E2149);  // 001E2144 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 001E2149 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 001E214D push esi
    Push(c, c.ecx);  // 001E214E push ecx
    CallAt(c, R32(0x922AB8u), 0x001E2155);  // 001E214F call [0x00922AB8]
    c.esi = R32(c.eax);  // 001E2155 mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 001E2157 mov edi, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 001E215A mov ebp, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 001E215D add esp, 0x04
    c.eax = c.esp;  // 001E2160 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001E2162 mov [esp+0x38], esp
    W32(c.eax, c.ebx);  // 001E2166 mov [eax], ebx
    CallAt(c, 0x00192140, 0x001E216D);  // 001E2168 call 0x00192140
    c.esp = c.esp + 0x4u;  // 001E216D add esp, 0x04
    W32(c.eax, c.esi);  // 001E2170 mov [eax], esi
    c.edx = c.esp + 0x1Cu;  // 001E2172 lea edx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edi);  // 001E2176 mov [eax+0x04], edi
    Push(c, c.edx);  // 001E2179 push edx
    c.ecx = c.esp + 0x18u;  // 001E217A lea ecx, [esp+0x18]
    W32(c.eax + 0x8u, c.ebp);  // 001E217E mov [eax+0x08], ebp
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 001E2181 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x00119E50, 0x001E218B);  // 001E2186 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 001E218E lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001E2192 setnz bl
    CallAt(c, 0x0011D640, 0x001E219A);  // 001E2195 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001E219C jz 0x001E22C8
        c.eax = R32(0x922EF8u);  // 001E21A2 mov eax, [0x00922EF8]
        c.eax = c.eax + 0xFCu;  // 001E21A7 add eax, 0xFC
        Push(c, c.eax);  // 001E21AC push eax
        c.ecx = c.esp + 0x48u;  // 001E21AD lea ecx, [esp+0x48]
        CallAt(c, 0x001E6990, 0x001E21B6);  // 001E21B1 call 0x001E6990
        c.ecx = c.esp + 0x44u;  // 001E21B6 lea ecx, [esp+0x44]
        CallAt(c, 0x0045EC50, 0x001E21BF);  // 001E21BA call 0x0045EC50
        c.eax = c.esp + 0x20u;  // 001E21BF lea eax, [esp+0x20]
        Push(c, c.eax);  // 001E21C3 push eax
        c.ecx = c.esp + 0x18u;  // 001E21C4 lea ecx, [esp+0x18]
        CallAt(c, 0x00119E50, 0x001E21CD);  // 001E21C8 call 0x00119E50
        Push(c, c.eax);  // 001E21CD push eax
        c.ecx = c.esp + 0x38u;  // 001E21CE lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 001E21D2 push ecx
        W32(c.esp + 0x7Cu, 0x3u);  // 001E21D3 mov dword ptr [esp+0x7C], 0x03
        W32(c.esp + 0x24u, 0x1u);  // 001E21DB mov dword ptr [esp+0x24], 0x01
        CallAt(c, 0x0011D8B0, 0x001E21E8);  // 001E21E3 call 0x0011D8B0
        c.ecx = R32(0x922EF8u);  // 001E21E8 mov ecx, [0x00922EF8]
        c.esp = c.esp + 0x8u;  // 001E21EE add esp, 0x08
        Push(c, c.eax);  // 001E21F1 push eax
        c.ecx = c.ecx + 0xFCu;  // 001E21F2 add ecx, 0xFC
        CallAt(c, 0x004611E0, 0x001E21FD);  // 001E21F8 call 0x004611E0
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001E21FD mov cl, byte ptr [0x00922ED0]
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E2203 mov al, byte ptr [eax]
        SetLow8(c.ebx, ((c.eax & 0xFF) == (c.ecx & 0xFF)) ? 1u : 0u);  // 001E2207 setz bl
        c.edi = c.edi | 0xFFFFFFFFu;  // 001E220A or edi, 0xFFFFFFFF
        c.ecx = c.esp + 0x20u;  // 001E220D lea ecx, [esp+0x20]
        W32(c.esp + 0x74u, c.edi);  // 001E2211 mov [esp+0x74], edi
        CallAt(c, 0x0011D640, 0x001E221A);  // 001E2215 call 0x0011D640
        if ((c.ebx & 0xFF) != 0) {  // 001E221C jz 0x001E22C3
            c.edx = c.esp + 0x20u;  // 001E2222 lea edx, [esp+0x20]
            Push(c, c.edx);  // 001E2226 push edx
            c.ecx = c.esp + 0x18u;  // 001E2227 lea ecx, [esp+0x18]
            CallAt(c, 0x00119E50, 0x001E2230);  // 001E222B call 0x00119E50
            Push(c, c.eax);  // 001E2230 push eax
            c.eax = c.esp + 0x38u;  // 001E2231 lea eax, [esp+0x38]
            Push(c, c.eax);  // 001E2235 push eax
            W32(c.esp + 0x7Cu, 0x4u);  // 001E2236 mov dword ptr [esp+0x7C], 0x04
            CallAt(c, 0x0011D8B0, 0x001E2243);  // 001E223E call 0x0011D8B0
            c.ecx = R32(0x922EF8u);  // 001E2243 mov ecx, [0x00922EF8]
            c.esp = c.esp + 0x8u;  // 001E2249 add esp, 0x08
            Push(c, c.eax);  // 001E224C push eax
            c.ecx = c.ecx + 0xFCu;  // 001E224D add ecx, 0xFC
            CallAt(c, 0x004611E0, 0x001E2258);  // 001E2253 call 0x004611E0
            c.ecx = c.esp + 0x20u;  // 001E2258 lea ecx, [esp+0x20]
            W8(c.eax, uint8_t(0x0u));  // 001E225C mov byte ptr [eax], 0x00
            W32(c.esp + 0x74u, c.edi);  // 001E225F mov [esp+0x74], edi
            CallAt(c, 0x0011D640, 0x001E2268);  // 001E2263 call 0x0011D640
            c.ecx = c.esp + 0x20u;  // 001E2268 lea ecx, [esp+0x20]
            Push(c, c.ecx);  // 001E226C push ecx
            c.ecx = c.esp + 0x18u;  // 001E226D lea ecx, [esp+0x18]
            CallAt(c, 0x00119E50, 0x001E2276);  // 001E2271 call 0x00119E50
            Push(c, 0x0u);  // 001E2276 push 0x00
            Push(c, 0x0u);  // 001E2278 push 0x00
            Push(c, 0x0u);  // 001E227A push 0x00
            Push(c, 0xD786B4Cu);  // 001E227C push 0xD786B4C
            Push(c, c.eax);  // 001E2281 push eax
            W32(c.esp + 0x88u, 0x5u);  // 001E2282 mov dword ptr [esp+0x88], 0x05
            CallAt(c, R32(0x9221C4u), 0x001E2293);  // 001E228D call [0x009221C4]
            c.esp = c.esp + 0x14u;  // 001E2293 add esp, 0x14
            c.ecx = c.esp + 0x20u;  // 001E2296 lea ecx, [esp+0x20]
            c.esi = c.eax;  // 001E229A mov esi, eax
            W32(c.esp + 0x74u, c.edi);  // 001E229C mov [esp+0x74], edi
            CallAt(c, 0x0011D640, 0x001E22A5);  // 001E22A0 call 0x0011D640
            Push(c, c.ecx);  // 001E22A5 push ecx
            c.eax = c.esp;  // 001E22A6 mov eax, esp
            W32(c.esp + 0x38u, c.esp);  // 001E22A8 mov [esp+0x38], esp
            Push(c, 0x1DE980u);  // 001E22AC push 0x1DE980
            Push(c, 0x0u);  // 001E22B1 push 0x00
            Push(c, 0x0u);  // 001E22B3 push 0x00
            Push(c, 0x0u);  // 001E22B5 push 0x00
            Push(c, 0x0u);  // 001E22B7 push 0x00
            W32(c.eax, c.esi);  // 001E22B9 mov [eax], esi
            CallAt(c, 0x0011A910, 0x001E22C0);  // 001E22BB call 0x0011A910
            c.esp = c.esp + 0x18u;  // 001E22C0 add esp, 0x18
        }
        W8(c.esp + 0x18u, uint8_t(0x1u));  // 001E22C3 mov byte ptr [esp+0x18], 0x01
    }
    c.ebx = R32(c.esp + 0x7Cu);  // 001E22C8 mov ebx, [esp+0x7C]
    Push(c, c.ebx);  // 001E22CC push ebx
    CallAt(c, R32(0x922B88u), 0x001E22D3);  // 001E22CD call [0x00922B88]
    c.esp = c.esp + 0x4u;  // 001E22D3 add esp, 0x04
    if (c.eax == 0) goto loc_001E25BA;  // 001E22D8 jz 0x001E25BA
    c.edi = c.edi;  // 001E22DE mov edi, edi
loc_001E22E0:
    c.esi = 0u;  // 001E22E0 xor esi, esi
    Push(c, c.esi);  // 001E22E2 push esi
    CallAt(c, R32(0x922214u), 0x001E22E9);  // 001E22E3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E22E9 add esp, 0x04
    if (c.eax != 0) goto loc_001E2313;  // 001E22EE jnz 0x001E2313
loc_001E22F0:
    Push(c, 0x0u);  // 001E22F0 push 0x00
    Push(c, c.ebx);  // 001E22F2 push ebx
    CallAt(c, R32(0x922518u), 0x001E22F9);  // 001E22F3 call [0x00922518]
    Push(c, 0x3F800000u);  // 001E22F9 push 0x3F800000
    c.esi = c.eax;  // 001E22FE mov esi, eax
    CallAt(c, 0x0011E4F0, 0x001E2305);  // 001E2300 call 0x0011E4F0
    Push(c, c.esi);  // 001E2305 push esi
    CallAt(c, R32(0x922214u), 0x001E230C);  // 001E2306 call [0x00922214]
    c.esp = c.esp + 0x10u;  // 001E230C add esp, 0x10
    if (c.eax == 0) goto loc_001E22F0;  // 001E2311 jz 0x001E22F0
loc_001E2313:
    Push(c, c.ebx);  // 001E2313 push ebx
    CallAt(c, 0x0011DB20, 0x001E2319);  // 001E2314 call 0x0011DB20
    c.ebp = c.eax;  // 001E2319 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 001E231B add esp, 0x04
    if (c.ebp == 0) {  // 001E2320 jnz 0x001E2327
        c.ebp = 0x922E94u;  // 001E2322 mov ebp, 0x922E94
    }
    Push(c, 0x97C730FDu);  // 001E2327 push 0x97C730FD
    c.ecx = c.ebp;  // 001E232C mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001E2333);  // 001E232E call 0x0011DB70
    c.edi = c.eax;  // 001E2333 mov edi, eax
    if (c.edi == 0) {  // 001E2337 jnz 0x001E234D
        c.eax = R32(0x922EB4u);  // 001E2339 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001E233E push eax
        Push(c, 0x97C730FDu);  // 001E233F push 0x97C730FD
        c.ecx = c.ebp;  // 001E2344 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001E234B);  // 001E2346 call 0x0011EA10
        c.edi = c.eax;  // 001E234B mov edi, eax
    }
    Push(c, 0x18u);  // 001E234D push 0x18
    CallAt(c, R32(0x922928u), 0x001E2355);  // 001E234F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E2355 add esp, 0x04
    if (c.eax != 0) {  // 001E235A jz 0x001E2381
        c.edx = R32(c.esp + 0x14u);  // 001E235C mov edx, [esp+0x14]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x18u)));  // 001E2360 mov cl, byte ptr [esp+0x18]
        W32(c.eax, 0x825BB4u);  // 001E2364 mov dword ptr [eax], 0x825BB4
        W32(c.eax + 0x4u, 0x1E1CF0u);  // 001E236A mov dword ptr [eax+0x04], 0x1E1CF0
        W32(c.eax + 0x8u, c.esi);  // 001E2371 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 001E2374 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t((c.ecx & 0xFF)));  // 001E2377 mov byte ptr [eax+0x10], cl
        c.edx = R32(c.edi);  // 001E237A mov edx, [edi]
        W32(c.eax + 0x14u, c.edx);  // 001E237C mov [eax+0x14], edx
        goto loc_001E2383;  // 001E237F jmp 0x001E2383
    }
    c.eax = 0u;  // 001E2381 xor eax, eax
loc_001E2383:
    Push(c, 0x0u);  // 001E2383 push 0x00
    Push(c, c.eax);  // 001E2385 push eax
    Push(c, c.esi);  // 001E2386 push esi
    Push(c, 0x0u);  // 001E2387 push 0x00
    Push(c, 0x0u);  // 001E2389 push 0x00
    Push(c, 0x0u);  // 001E238B push 0x00
    CallAt(c, R32(0x92216Cu), 0x001E2393);  // 001E238D call [0x0092216C]
    Push(c, 0x10u);  // 001E2393 push 0x10
    CallAt(c, R32(0x922928u), 0x001E239B);  // 001E2395 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 001E239B add esp, 0x1C
    if (c.eax != 0) {  // 001E23A0 jz 0x001E23BB
        c.ecx = R32(c.esp + 0x14u);  // 001E23A2 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A28u);  // 001E23A6 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x1A4F40u);  // 001E23AC mov dword ptr [eax+0x04], 0x1A4F40
        W32(c.eax + 0x8u, c.esi);  // 001E23B3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 001E23B6 mov [eax+0x0C], ecx
        goto loc_001E23BD;  // 001E23B9 jmp 0x001E23BD
    }
    c.eax = 0u;  // 001E23BB xor eax, eax
loc_001E23BD:
    Push(c, 0x0u);  // 001E23BD push 0x00
    Push(c, c.eax);  // 001E23BF push eax
    Push(c, c.esi);  // 001E23C0 push esi
    Push(c, 0x0u);  // 001E23C1 push 0x00
    Push(c, 0x0u);  // 001E23C3 push 0x00
    Push(c, 0x0u);  // 001E23C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001E23CD);  // 001E23C7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001E23CD add esp, 0x18
    Push(c, 0x831F60u);  // 001E23D0 push 0x831F60
    Push(c, c.ecx);  // 001E23D5 push ecx
    c.eax = c.esp;  // 001E23D6 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001E23D8 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001E23DC mov [eax], esi
    CallAt(c, 0x0011E750, 0x001E23E3);  // 001E23DE call 0x0011E750
    c.esp = c.esp + 0x4u;  // 001E23E3 add esp, 0x04
    c.eax = c.esp;  // 001E23E6 mov eax, esp
    c.edx = c.esp + 0x80u;  // 001E23E8 lea edx, [esp+0x80]
    W32(c.esp + 0x38u, c.esp);  // 001E23EF mov [esp+0x38], esp
    Push(c, c.edx);  // 001E23F3 push edx
    W32(c.eax, c.ebx);  // 001E23F4 mov [eax], ebx
    CallAt(c, 0x00190EC0, 0x001E23FB);  // 001E23F6 call 0x00190EC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E23FB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E23FD add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E2402 jz 0x001E244F
        Push(c, c.ebx);  // 001E2404 push ebx
        CallAt(c, 0x0011DB20, 0x001E240A);  // 001E2405 call 0x0011DB20
        c.esi = c.eax;  // 001E240A mov esi, eax
        c.esp = c.esp + 0x4u;  // 001E240C add esp, 0x04
        if (c.esi == 0) {  // 001E2411 jnz 0x001E2418
            c.esi = 0x922E94u;  // 001E2413 mov esi, 0x922E94
        }
        Push(c, 0x807116C4u);  // 001E2418 push 0x807116C4
        c.ecx = c.esi;  // 001E241D mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E2424);  // 001E241F call 0x0011DB70
        if (c.eax == 0) {  // 001E2426 jnz 0x001E2447
            LoadSS(c, 0, R32(0x922EACu));  // 001E2428 movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001E2430 movss [esp+0x20], xmm0
            c.eax = R32(c.esp + 0x20u);  // 001E2436 mov eax, [esp+0x20]
            Push(c, c.eax);  // 001E243A push eax
            Push(c, 0x807116C4u);  // 001E243B push 0x807116C4
            c.ecx = c.esi;  // 001E2440 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E2447);  // 001E2442 call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 001E2447 mov ecx, [eax]
        Push(c, c.ecx);  // 001E2449 push ecx
        goto loc_001E25A0;  // 001E244A jmp 0x001E25A0
    }
    Push(c, c.ecx);  // 001E244F push ecx
    c.eax = c.esp;  // 001E2450 mov eax, esp
    c.edx = c.esp + 0x16u;  // 001E2452 lea edx, [esp+0x16]
    W32(c.esp + 0x38u, c.esp);  // 001E2456 mov [esp+0x38], esp
    Push(c, c.edx);  // 001E245A push edx
    W32(c.eax, c.ebx);  // 001E245B mov [eax], ebx
    CallAt(c, 0x00190540, 0x001E2462);  // 001E245D call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E2462 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E2464 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001E259B;  // 001E2469 jz 0x001E259B
    Push(c, c.ecx);  // 001E246F push ecx
    c.eax = c.esp;  // 001E2470 mov eax, esp
    W32(c.eax, c.ebx);  // 001E2472 mov [eax], ebx
    c.eax = c.esp + 0x17u;  // 001E2474 lea eax, [esp+0x17]
    W32(c.esp + 0x38u, c.esp);  // 001E2478 mov [esp+0x38], esp
    Push(c, c.eax);  // 001E247C push eax
    CallAt(c, 0x0018FB60, 0x001E2482);  // 001E247D call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E2482 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E2484 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001E259B;  // 001E2489 jz 0x001E259B
    Push(c, c.ebx);  // 001E248F push ebx
    CallAt(c, 0x0011DB20, 0x001E2495);  // 001E2490 call 0x0011DB20
    c.esi = c.eax;  // 001E2495 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E2497 add esp, 0x04
    if (c.esi == 0) {  // 001E249C jnz 0x001E24A3
        c.esi = 0x922E94u;  // 001E249E mov esi, 0x922E94
    }
    Push(c, 0x6C663F49u);  // 001E24A3 push 0x6C663F49
    c.ecx = c.esi;  // 001E24A8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E24AF);  // 001E24AA call 0x0011DB70
    if (c.eax == 0) {  // 001E24B1 jnz 0x001E24D2
        LoadSS(c, 0, R32(0x922EACu));  // 001E24B3 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001E24BB movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 001E24C1 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001E24C5 push ecx
        Push(c, 0x6C663F49u);  // 001E24C6 push 0x6C663F49
        c.ecx = c.esi;  // 001E24CB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E24D2);  // 001E24CD call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 001E24D2 movss xmm0, dword ptr [eax]
    Push(c, c.ebx);  // 001E24D6 push ebx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001E24D7 movss [esp+0x30], xmm0
    CallAt(c, 0x0011DB20, 0x001E24E2);  // 001E24DD call 0x0011DB20
    c.esi = c.eax;  // 001E24E2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E24E4 add esp, 0x04
    if (c.esi == 0) {  // 001E24E9 jnz 0x001E24F0
        c.esi = 0x922E94u;  // 001E24EB mov esi, 0x922E94
    }
    Push(c, 0x6C663E5Fu);  // 001E24F0 push 0x6C663E5F
    c.ecx = c.esi;  // 001E24F5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E24FC);  // 001E24F7 call 0x0011DB70
    if (c.eax == 0) {  // 001E24FE jnz 0x001E251F
        LoadSS(c, 0, R32(0x922EACu));  // 001E2500 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001E2508 movss [esp+0x24], xmm0
        c.edx = R32(c.esp + 0x24u);  // 001E250E mov edx, [esp+0x24]
        Push(c, c.edx);  // 001E2512 push edx
        Push(c, 0x6C663E5Fu);  // 001E2513 push 0x6C663E5F
        c.ecx = c.esi;  // 001E2518 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E251F);  // 001E251A call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 001E251F movss xmm0, dword ptr [eax]
    Push(c, c.ebx);  // 001E2523 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001E2524 movss [esp+0x34], xmm0
    CallAt(c, 0x0011DB20, 0x001E252F);  // 001E252A call 0x0011DB20
    c.esi = c.eax;  // 001E252F mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E2531 add esp, 0x04
    if (c.esi == 0) {  // 001E2536 jnz 0x001E253D
        c.esi = 0x922E94u;  // 001E2538 mov esi, 0x922E94
    }
    Push(c, 0x6C663E5Fu);  // 001E253D push 0x6C663E5F
    c.ecx = c.esi;  // 001E2542 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E2549);  // 001E2544 call 0x0011DB70
    c.edi = c.eax;  // 001E2549 mov edi, eax
    if (c.edi == 0) {  // 001E254D jnz 0x001E2570
        LoadSS(c, 0, R32(0x922EACu));  // 001E254F movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001E2557 movss [esp+0x28], xmm0
        c.eax = R32(c.esp + 0x28u);  // 001E255D mov eax, [esp+0x28]
        Push(c, c.eax);  // 001E2561 push eax
        Push(c, 0x6C663E5Fu);  // 001E2562 push 0x6C663E5F
        c.ecx = c.esi;  // 001E2567 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E256E);  // 001E2569 call 0x0011EA10
        c.edi = c.eax;  // 001E256E mov edi, eax
    }
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001E2570 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 001E2576 subss xmm0, [esp+0x30]
    Push(c, c.ecx);  // 001E257C push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 001E257D movss [esp], xmm0
    CallAt(c, R32(0x922230u), 0x001E2588);  // 001E2582 call [0x00922230]
    c.ecx = R32(c.edi);  // 001E2588 mov ecx, [edi]
    W32(c.esp + 0x38u, c.ecx);  // 001E258A mov [esp+0x38], ecx
    x87_push(c, double(F(c.esp + 0x38u)));  // 001E258E fld [esp+0x38]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001E2592 fadd st0, st1
    FstpF(c, c.esp);  // 001E2594 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001E2597 fstp st0
    goto loc_001E25A0;  // 001E2599 jmp 0x001E25A0
loc_001E259B:
    Push(c, 0x3F800000u);  // 001E259B push 0x3F800000
loc_001E25A0:
    CallAt(c, 0x0011E4F0, 0x001E25A5);  // 001E25A0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001E25A5 add esp, 0x04
    Push(c, c.ebx);  // 001E25A8 push ebx
    CallAt(c, R32(0x922B88u), 0x001E25AF);  // 001E25A9 call [0x00922B88]
    c.esp = c.esp + 0x4u;  // 001E25AF add esp, 0x04
    if (c.eax != 0) goto loc_001E22E0;  // 001E25B4 jnz 0x001E22E0
loc_001E25BA:
    c.ecx = R32(c.esp + 0x6Cu);  // 001E25BA mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 001E25BE pop edi
    c.esi = Pop(c);  // 001E25BF pop esi
    c.ebp = Pop(c);  // 001E25C0 pop ebp
    W32(c.fs_base, c.ecx);  // 001E25C1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E25C8 pop ebx
    c.esp = c.esp + 0x68u;  // 001E25C9 add esp, 0x68
    return Ret(c);  // 001E25CC ret
}

// BroScr_TryReload (001C99F0): (an actor, a threshold) reloads when the clip is low: launcher, pistol and rifle each with the reload anim for stance and movement, note tracks waited for, then the clip full
void BroScr_TryReload(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 001C99F0 sub esp, 0x0C
    Push(c, c.esi);  // 001C99F3 push esi
    c.esi = R32(c.esp + 0x14u);  // 001C99F4 mov esi, [esp+0x14]
    Push(c, c.edi);  // 001C99F8 push edi
    Push(c, c.ecx);  // 001C99F9 push ecx
    c.eax = c.esp;  // 001C99FA mov eax, esp
    W32(c.eax, c.esi);  // 001C99FC mov [eax], esi
    c.eax = c.esp + 0x10u;  // 001C99FE lea eax, [esp+0x10]
    W32(c.esp + 0x10u, c.esp);  // 001C9A02 mov [esp+0x10], esp
    Push(c, c.eax);  // 001C9A06 push eax
    CallAt(c, 0x001A0F70, 0x001C9A0C);  // 001C9A07 call 0x001A0F70
    Push(c, c.esi);  // 001C9A0C push esi
    CallAt(c, R32(0x922D30u), 0x001C9A13);  // 001C9A0D call [0x00922D30]
    c.esp = c.esp + 0xCu;  // 001C9A13 add esp, 0x0C
    if (c.eax != 0x36B1A5u) {  // 001C9A1B jz 0x001C9A2F
        Push(c, c.ecx);  // 001C9A1D push ecx
        c.eax = c.esp;  // 001C9A1E mov eax, esp
        c.ecx = c.esp + 0x14u;  // 001C9A20 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 001C9A24 push ecx
        W32(c.eax, c.esi);  // 001C9A25 mov [eax], esi
        CallAt(c, 0x001A11C0, 0x001C9A2C);  // 001C9A27 call 0x001A11C0
        c.esp = c.esp + 0x8u;  // 001C9A2C add esp, 0x08
    }
    c.edi = R32(c.esp + 0xCu);  // 001C9A2F mov edi, [esp+0x0C]
    if (c.edi == 0xA39D17DDu) {  // 001C9A39 jnz 0x001C9A52
        Push(c, c.ecx);  // 001C9A3B push ecx
        c.eax = c.esp;  // 001C9A3C mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 001C9A3E mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 001C9A42 mov [eax], esi
        CallAt(c, 0x001C98D0, 0x001C9A49);  // 001C9A44 call 0x001C98D0
        c.esp = c.esp + 0x4u;  // 001C9A49 add esp, 0x04
        c.edi = Pop(c);  // 001C9A4C pop edi
        c.esi = Pop(c);  // 001C9A4D pop esi
        c.esp = c.esp + 0xCu;  // 001C9A4E add esp, 0x0C
        return Ret(c);  // 001C9A51 ret
    }
    c.edx = R32(c.esp + 0x1Cu);  // 001C9A52 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 001C9A56 push edx
    Push(c, c.ecx);  // 001C9A57 push ecx
    c.eax = c.esp;  // 001C9A58 mov eax, esp
    W32(c.eax, c.esi);  // 001C9A5A mov [eax], esi
    c.eax = c.esp + 0x13u;  // 001C9A5C lea eax, [esp+0x13]
    W32(c.esp + 0x18u, c.esp);  // 001C9A60 mov [esp+0x18], esp
    Push(c, c.eax);  // 001C9A64 push eax
    CallAt(c, 0x001ABB70, 0x001C9A6A);  // 001C9A65 call 0x001ABB70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001C9A6A mov al, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001C9A6C add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_001C9FAD;  // 001C9A71 jz 0x001C9FAD
    Push(c, c.ecx);  // 001C9A77 push ecx
    c.eax = c.esp;  // 001C9A78 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9A7A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9A7E mov [eax], esi
    CallAt(c, 0x00192300, 0x001C9A85);  // 001C9A80 call 0x00192300
    c.ecx = R32(c.eax);  // 001C9A85 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C9A87 add esp, 0x04
    if (c.ecx == 0xC0C70454u) {  // 001C9A90 jnz 0x001C9A9C
        Push(c, c.esi);  // 001C9A92 push esi
        CallAt(c, R32(0x9226A4u), 0x001C9A99);  // 001C9A93 call [0x009226A4]
        c.esp = c.esp + 0x4u;  // 001C9A99 add esp, 0x04
    }
    Push(c, c.ecx);  // 001C9A9C push ecx
    c.eax = c.esp;  // 001C9A9D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9A9F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9AA3 mov [eax], esi
    CallAt(c, 0x00196060, 0x001C9AAA);  // 001C9AA5 call 0x00196060
    c.eax = c.esp;  // 001C9AAA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9AAC mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9AB0 mov [eax], esi
    CallAt(c, 0x001A2CD0, 0x001C9AB7);  // 001C9AB2 call 0x001A2CD0
    c.eax = c.esp;  // 001C9AB7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9AB9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9ABD mov [eax], esi
    CallAt(c, 0x001957E0, 0x001C9AC4);  // 001C9ABF call 0x001957E0
    W32(c.eax, 0x0u);  // 001C9AC4 mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x24u);  // 001C9ACA mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 001C9ACE add esp, 0x04
    if (c.eax != 0) {  // 001C9AD3 jz 0x001C9B02
        c.ecx = R32(0x8CD7DCu);  // 001C9AD5 mov ecx, [0x008CD7DC]
        Push(c, 0x0u);  // 001C9ADB push 0x00
        Push(c, 0x3F800000u);  // 001C9ADD push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C9AE2 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001C9AE7 push 0x3F800000
        Push(c, c.ecx);  // 001C9AEC push ecx
        Push(c, c.eax);  // 001C9AED push eax
        Push(c, 0x47F1336u);  // 001C9AEE push 0x47F1336
        Push(c, c.esi);  // 001C9AF3 push esi
        CallAt(c, R32(0x9225E4u), 0x001C9AFA);  // 001C9AF4 call [0x009225E4]
        c.esp = c.esp + 0x1Cu;  // 001C9AFA add esp, 0x1C
        goto loc_001C9CA6;  // 001C9AFD jmp 0x001C9CA6
    }
    if (c.edi == 0x45963119u) {  // 001C9B08 jnz 0x001C9B89
        c.eax = R32(0x8CD7DCu);  // 001C9B0A mov eax, [0x008CD7DC]
        c.ecx = R32(0x8CD818u);  // 001C9B0F mov ecx, [0x008CD818]
        Push(c, 0x0u);  // 001C9B15 push 0x00
        Push(c, 0x3F800000u);  // 001C9B17 push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C9B1C push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001C9B21 push 0x3F800000
        Push(c, c.eax);  // 001C9B26 push eax
        Push(c, c.ecx);  // 001C9B27 push ecx
        Push(c, 0x47F1336u);  // 001C9B28 push 0x47F1336
        Push(c, c.esi);  // 001C9B2D push esi
        CallAt(c, R32(0x9225E4u), 0x001C9B34);  // 001C9B2E call [0x009225E4]
        c.esp = c.esp + 0x1Cu;  // 001C9B34 add esp, 0x1C
        c.ecx = c.esp;  // 001C9B37 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 001C9B39 mov [esp+0x1C], esp
        Push(c, 0x922E90u);  // 001C9B3D push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001C9B47);  // 001C9B42 call 0x0011D5E0
        Push(c, 0x0u);  // 001C9B47 push 0x00
        c.eax = 0x47F1336u;  // 001C9B49 mov eax, 0x47F1336
        Push(c, c.eax);  // 001C9B4E push eax
        Push(c, c.ecx);  // 001C9B4F push ecx
        c.eax = c.esp;  // 001C9B50 mov eax, esp
        c.edx = c.esp + 0x28u;  // 001C9B52 lea edx, [esp+0x28]
        W32(c.esp + 0x20u, c.esp);  // 001C9B56 mov [esp+0x20], esp
        Push(c, c.edx);  // 001C9B5A push edx
        W32(c.eax, c.esi);  // 001C9B5B mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001C9B62);  // 001C9B5D call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001C9B62 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 001C9B65 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x001C9B6E);  // 001C9B69 call 0x0011D640
        c.eax = R32(0x8CF6A8u);  // 001C9B6E mov eax, [0x008CF6A8]
        Push(c, 0x3DCCCCCDu);  // 001C9B73 push 0x3DCCCCCD
        Push(c, c.eax);  // 001C9B78 push eax
        Push(c, c.esi);  // 001C9B79 push esi
        CallAt(c, R32(0x9225D4u), 0x001C9B80);  // 001C9B7A call [0x009225D4]
        c.esp = c.esp + 0xCu;  // 001C9B80 add esp, 0x0C
        c.edi = Pop(c);  // 001C9B83 pop edi
        c.esi = Pop(c);  // 001C9B84 pop esi
        c.esp = c.esp + 0xCu;  // 001C9B85 add esp, 0x0C
        return Ret(c);  // 001C9B88 ret
    }
    Push(c, c.ecx);  // 001C9B89 push ecx
    W32(c.esp + 0x14u, c.esp);  // 001C9B8A mov [esp+0x14], esp
    c.eax = c.esp;  // 001C9B8E mov eax, esp
    c.ecx = c.esp + 0x14u;  // 001C9B90 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001C9B94 push ecx
    W32(c.eax, c.esi);  // 001C9B95 mov [eax], esi
    CallAt(c, 0x001A0F70, 0x001C9B9C);  // 001C9B97 call 0x001A0F70
    c.ecx = R32(c.eax);  // 001C9B9C mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001C9B9E add esp, 0x08
    if (c.ecx != 0xE6A85D8Cu) goto loc_001C9D4C;  // 001C9BA7 jnz 0x001C9D4C
    Push(c, c.ecx);  // 001C9BAD push ecx
    c.eax = c.esp;  // 001C9BAE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9BB0 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9BB4 mov [eax], esi
    CallAt(c, 0x00190DD0, 0x001C9BBB);  // 001C9BB6 call 0x00190DD0
    c.ecx = R32(c.eax);  // 001C9BBB mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C9BBD add esp, 0x04
    if (c.ecx != 0x385D90u) goto loc_001C9CE3;  // 001C9BC6 jnz 0x001C9CE3
    Push(c, c.ecx);  // 001C9BCC push ecx
    c.eax = c.esp;  // 001C9BCD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9BCF mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9BD3 mov [eax], esi
    CallAt(c, 0x00190270, 0x001C9BDA);  // 001C9BD5 call 0x00190270
    c.ecx = R32(c.eax);  // 001C9BDA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C9BDC add esp, 0x04
    if (c.ecx != 0x36B1A5u) goto loc_001C9FAD;  // 001C9BE5 jnz 0x001C9FAD
    Push(c, c.esi);  // 001C9BEB push esi
    CallAt(c, R32(0x922DC0u), 0x001C9BF2);  // 001C9BEC call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C9BF2 add esp, 0x04
    if (c.eax == 0xC1165808u) {  // 001C9BFA jnz 0x001C9C5A
        c.edx = R32(0x8CD7DCu);  // 001C9BFC mov edx, [0x008CD7DC]
        c.eax = R32(0x8CECF4u);  // 001C9C02 mov eax, [0x008CECF4]
        Push(c, 0x3F800000u);  // 001C9C07 push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C9C0C push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001C9C11 push 0x3F800000
        Push(c, c.edx);  // 001C9C16 push edx
        Push(c, c.eax);  // 001C9C17 push eax
        c.ecx = c.esp + 0x20u;  // 001C9C18 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 001C9C1C push ecx
        c.edx = c.esp + 0x30u;  // 001C9C1D lea edx, [esp+0x30]
        Push(c, c.edx);  // 001C9C21 push edx
        W32(c.esp + 0x28u, 0x47F1336u);  // 001C9C22 mov dword ptr [esp+0x28], 0x47F1336
        CallAt(c, 0x00181560, 0x001C9C2F);  // 001C9C2A call 0x00181560
        c.esp = c.esp + 0x18u;  // 001C9C2F add esp, 0x18
        c.ecx = c.esp;  // 001C9C32 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 001C9C34 mov [esp+0x1C], esp
        Push(c, 0x922E90u);  // 001C9C38 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001C9C42);  // 001C9C3D call 0x0011D5E0
        Push(c, 0x0u);  // 001C9C42 push 0x00
        c.eax = 0x47F1336u;  // 001C9C44 mov eax, 0x47F1336
        Push(c, c.eax);  // 001C9C49 push eax
        Push(c, c.ecx);  // 001C9C4A push ecx
        c.eax = c.esp;  // 001C9C4B mov eax, esp
        W32(c.eax, c.esi);  // 001C9C4D mov [eax], esi
        c.eax = c.esp + 0x28u;  // 001C9C4F lea eax, [esp+0x28]
        W32(c.esp + 0x20u, c.esp);  // 001C9C53 mov [esp+0x20], esp
        Push(c, c.eax);  // 001C9C57 push eax
        goto loc_001C9CCC;  // 001C9C58 jmp 0x001C9CCC
    }
    Push(c, c.esi);  // 001C9C5A push esi
    CallAt(c, R32(0x922DC0u), 0x001C9C61);  // 001C9C5B call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C9C61 add esp, 0x04
    if (c.eax != 0x70B89A4u) goto loc_001C9FAD;  // 001C9C69 jnz 0x001C9FAD
    c.ecx = R32(0x8CD7DCu);  // 001C9C6F mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CF060u);  // 001C9C75 mov edx, [0x008CF060]
    Push(c, 0x3F800000u);  // 001C9C7B push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9C80 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9C85 push 0x3F800000
    Push(c, c.ecx);  // 001C9C8A push ecx
    Push(c, c.edx);  // 001C9C8B push edx
    c.eax = c.esp + 0x20u;  // 001C9C8C lea eax, [esp+0x20]
    Push(c, c.eax);  // 001C9C90 push eax
    c.ecx = c.esp + 0x30u;  // 001C9C91 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001C9C95 push ecx
    W32(c.esp + 0x28u, 0x47F1336u);  // 001C9C96 mov dword ptr [esp+0x28], 0x47F1336
    CallAt(c, 0x00181560, 0x001C9CA3);  // 001C9C9E call 0x00181560
    c.esp = c.esp + 0x18u;  // 001C9CA3 add esp, 0x18
loc_001C9CA6:
    c.ecx = c.esp;  // 001C9CA6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001C9CA8 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 001C9CAC push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001C9CB6);  // 001C9CB1 call 0x0011D5E0
    Push(c, 0x0u);  // 001C9CB6 push 0x00
    c.eax = 0x47F1336u;  // 001C9CB8 mov eax, 0x47F1336
    Push(c, c.eax);  // 001C9CBD push eax
    Push(c, c.ecx);  // 001C9CBE push ecx
    c.eax = c.esp;  // 001C9CBF mov eax, esp
    c.edx = c.esp + 0x28u;  // 001C9CC1 lea edx, [esp+0x28]
    W32(c.esp + 0x20u, c.esp);  // 001C9CC5 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001C9CC9 mov [eax], esi
    Push(c, c.edx);  // 001C9CCB push edx
loc_001C9CCC:
    CallAt(c, 0x001ADA20, 0x001C9CD1);  // 001C9CCC call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001C9CD1 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 001C9CD4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x001C9CDD);  // 001C9CD8 call 0x0011D640
    c.edi = Pop(c);  // 001C9CDD pop edi
    c.esi = Pop(c);  // 001C9CDE pop esi
    c.esp = c.esp + 0xCu;  // 001C9CDF add esp, 0x0C
    return Ret(c);  // 001C9CE2 ret
loc_001C9CE3:
    Push(c, c.esi);  // 001C9CE3 push esi
    CallAt(c, R32(0x922DC0u), 0x001C9CEA);  // 001C9CE4 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C9CEA add esp, 0x04
    if (c.eax != 0x70B89A4u) goto loc_001C9FAD;  // 001C9CF2 jnz 0x001C9FAD
    c.eax = R32(0x8CF6A8u);  // 001C9CF8 mov eax, [0x008CF6A8]
    Push(c, 0x3F800000u);  // 001C9CFD push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9D02 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9D07 push 0x3F800000
    Push(c, c.eax);  // 001C9D0C push eax
    c.ecx = c.esp + 0x28u;  // 001C9D0D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001C9D11 push ecx
    CallAt(c, 0x0011F870, 0x001C9D17);  // 001C9D12 call 0x0011F870
    c.edx = R32(0x8CF06Cu);  // 001C9D17 mov edx, [0x008CF06C]
    Push(c, 0x3F800000u);  // 001C9D1D push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9D22 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9D27 push 0x3F800000
    Push(c, c.edx);  // 001C9D2C push edx
    c.eax = c.esp + 0x30u;  // 001C9D2D lea eax, [esp+0x30]
    Push(c, c.eax);  // 001C9D31 push eax
    c.ecx = c.esp + 0x40u;  // 001C9D32 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001C9D36 push ecx
    W32(c.esp + 0x38u, 0x47F1336u);  // 001C9D37 mov dword ptr [esp+0x38], 0x47F1336
    CallAt(c, 0x00181530, 0x001C9D44);  // 001C9D3F call 0x00181530
    c.esp = c.esp + 0x28u;  // 001C9D44 add esp, 0x28
    goto loc_001C9CA6;  // 001C9D47 jmp 0x001C9CA6
loc_001C9D4C:
    Push(c, c.esi);  // 001C9D4C push esi
    CallAt(c, R32(0x922DC0u), 0x001C9D53);  // 001C9D4D call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C9D53 add esp, 0x04
    if (c.eax == 0x70B89A4u) {  // 001C9D5B jnz 0x001C9D91
        Push(c, c.ecx);  // 001C9D5D push ecx
        c.eax = c.esp;  // 001C9D5E mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001C9D60 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 001C9D64 mov [eax], esi
        CallAt(c, 0x00190DD0, 0x001C9D6B);  // 001C9D66 call 0x00190DD0
        c.ecx = R32(c.eax);  // 001C9D6B mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001C9D6D add esp, 0x04
        ua = c.ecx; ub = 0x1C6CEu;
        Push(c, 0x3F800000u);  // 001C9D76 push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C9D7B push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001C9D80 push 0x3F800000
        if (ua == ub) goto loc_001C9DD0;  // 001C9D85 jz 0x001C9DD0
        c.eax = R32(0x8CF2E8u);  // 001C9D87 mov eax, [0x008CF2E8]
        goto loc_001C9E7E;  // 001C9D8C jmp 0x001C9E7E
    }
    Push(c, c.esi);  // 001C9D91 push esi
    CallAt(c, R32(0x922DC0u), 0x001C9D98);  // 001C9D92 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C9D98 add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_001C9EDD;  // 001C9DA0 jnz 0x001C9EDD
    Push(c, c.ecx);  // 001C9DA6 push ecx
    c.eax = c.esp;  // 001C9DA7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9DA9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9DAD mov [eax], esi
    CallAt(c, 0x00190DD0, 0x001C9DB4);  // 001C9DAF call 0x00190DD0
    c.ecx = R32(c.eax);  // 001C9DB4 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C9DB6 add esp, 0x04
    if (c.ecx != 0x1C6CEu) goto loc_001C9E15;  // 001C9DBF jnz 0x001C9E15
    Push(c, 0x3F800000u);  // 001C9DC1 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9DC6 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9DCB push 0x3F800000
loc_001C9DD0:
    c.eax = R32(0x8CF6A8u);  // 001C9DD0 mov eax, [0x008CF6A8]
    Push(c, c.eax);  // 001C9DD5 push eax
    c.ecx = c.esp + 0x28u;  // 001C9DD6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001C9DDA push ecx
    CallAt(c, 0x0011F870, 0x001C9DE0);  // 001C9DDB call 0x0011F870
    c.edx = R32(0x8CF2F4u);  // 001C9DE0 mov edx, [0x008CF2F4]
    Push(c, 0x3F800000u);  // 001C9DE6 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9DEB push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9DF0 push 0x3F800000
    Push(c, c.edx);  // 001C9DF5 push edx
    c.eax = c.esp + 0x30u;  // 001C9DF6 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001C9DFA push eax
    c.ecx = c.esp + 0x40u;  // 001C9DFB lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001C9DFF push ecx
    W32(c.esp + 0x38u, 0x47F1336u);  // 001C9E00 mov dword ptr [esp+0x38], 0x47F1336
    CallAt(c, 0x00181530, 0x001C9E0D);  // 001C9E08 call 0x00181530
    c.esp = c.esp + 0x2Cu;  // 001C9E0D add esp, 0x2C
    goto loc_001C9F4C;  // 001C9E10 jmp 0x001C9F4C
loc_001C9E15:
    Push(c, c.ecx);  // 001C9E15 push ecx
    c.eax = c.esp;  // 001C9E16 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9E18 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9E1C mov [eax], esi
    CallAt(c, 0x00190270, 0x001C9E23);  // 001C9E1E call 0x00190270
    c.ecx = R32(c.eax);  // 001C9E23 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C9E25 add esp, 0x04
    if (c.ecx != 0x3124FE8Fu) goto loc_001C9EA5;  // 001C9E2E jnz 0x001C9EA5
    Push(c, c.ecx);  // 001C9E30 push ecx
    c.eax = c.esp;  // 001C9E31 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C9E33 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001C9E37 mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C9E3E);  // 001C9E39 call 0x00191D10
    c.ecx = R32(c.eax);  // 001C9E3E mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C9E40 add esp, 0x04
    if (c.ecx != 0x62u) {  // 001C9E46 jz 0x001C9E6A
        Push(c, c.ecx);  // 001C9E48 push ecx
        c.ecx = c.esp;  // 001C9E49 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 001C9E4B mov [esp+0x14], esp
        Push(c, 0x922E90u);  // 001C9E4F push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001C9E59);  // 001C9E54 call 0x0011D5E0
        Push(c, c.ecx);  // 001C9E59 push ecx
        c.eax = c.esp;  // 001C9E5A mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 001C9E5C mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 001C9E60 mov [eax], esi
        CallAt(c, 0x001C0F30, 0x001C9E67);  // 001C9E62 call 0x001C0F30
        c.esp = c.esp + 0x8u;  // 001C9E67 add esp, 0x08
    }
    c.eax = R32(0x8CF2C4u);  // 001C9E6A mov eax, [0x008CF2C4]
    Push(c, 0x3F800000u);  // 001C9E6F push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9E74 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9E79 push 0x3F800000
loc_001C9E7E:
    c.edx = R32(0x8CD7DCu);  // 001C9E7E mov edx, [0x008CD7DC]
    Push(c, c.edx);  // 001C9E84 push edx
    Push(c, c.eax);  // 001C9E85 push eax
    c.ecx = c.esp + 0x20u;  // 001C9E86 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001C9E8A push ecx
    c.edx = c.esp + 0x30u;  // 001C9E8B lea edx, [esp+0x30]
    Push(c, c.edx);  // 001C9E8F push edx
    W32(c.esp + 0x28u, 0x47F1336u);  // 001C9E90 mov dword ptr [esp+0x28], 0x47F1336
    CallAt(c, 0x00181560, 0x001C9E9D);  // 001C9E98 call 0x00181560
    c.esp = c.esp + 0x1Cu;  // 001C9E9D add esp, 0x1C
    goto loc_001C9F4C;  // 001C9EA0 jmp 0x001C9F4C
loc_001C9EA5:
    c.eax = R32(0x8CD7DCu);  // 001C9EA5 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CF2D0u);  // 001C9EAA mov ecx, [0x008CF2D0]
    Push(c, 0x3F800000u);  // 001C9EB0 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9EB5 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9EBA push 0x3F800000
    Push(c, c.eax);  // 001C9EBF push eax
    Push(c, c.ecx);  // 001C9EC0 push ecx
    c.edx = c.esp + 0x20u;  // 001C9EC1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001C9EC5 push edx
    c.eax = c.esp + 0x30u;  // 001C9EC6 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001C9ECA push eax
    W32(c.esp + 0x28u, 0x47F1336u);  // 001C9ECB mov dword ptr [esp+0x28], 0x47F1336
    CallAt(c, 0x00181560, 0x001C9ED8);  // 001C9ED3 call 0x00181560
    c.esp = c.esp + 0x1Cu;  // 001C9ED8 add esp, 0x1C
    goto loc_001C9F4C;  // 001C9EDB jmp 0x001C9F4C
loc_001C9EDD:
    Push(c, c.esi);  // 001C9EDD push esi
    CallAt(c, R32(0x922DC0u), 0x001C9EE4);  // 001C9EDE call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C9EE4 add esp, 0x04
    if (c.eax != 0x738B1A5u) goto loc_001C9FA0;  // 001C9EEC jnz 0x001C9FA0
    c.ecx = R32(0x8CD7DCu);  // 001C9EF2 mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CF2DCu);  // 001C9EF8 mov edx, [0x008CF2DC]
    Push(c, 0x3F800000u);  // 001C9EFE push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9F03 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9F08 push 0x3F800000
    Push(c, c.ecx);  // 001C9F0D push ecx
    Push(c, c.edx);  // 001C9F0E push edx
    c.eax = c.esp + 0x20u;  // 001C9F0F lea eax, [esp+0x20]
    Push(c, c.eax);  // 001C9F13 push eax
    c.ecx = c.esp + 0x30u;  // 001C9F14 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001C9F18 push ecx
    W32(c.esp + 0x28u, 0x47F1336u);  // 001C9F19 mov dword ptr [esp+0x28], 0x47F1336
    CallAt(c, 0x00181560, 0x001C9F26);  // 001C9F21 call 0x00181560
    c.edx = R32(0x8CF1C8u);  // 001C9F26 mov edx, [0x008CF1C8]
    c.eax = R32(0x8CF1D4u);  // 001C9F2C mov eax, [0x008CF1D4]
    Push(c, 0x3F800000u);  // 001C9F31 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C9F36 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C9F3B push 0x3F800000
    Push(c, c.edx);  // 001C9F40 push edx
    Push(c, c.eax);  // 001C9F41 push eax
    Push(c, c.esi);  // 001C9F42 push esi
    CallAt(c, R32(0x9226BCu), 0x001C9F49);  // 001C9F43 call [0x009226BC]
    c.esp = c.esp + 0x34u;  // 001C9F49 add esp, 0x34
loc_001C9F4C:
    Push(c, c.ecx);  // 001C9F4C push ecx
    c.ecx = c.esp;  // 001C9F4D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001C9F4F mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 001C9F53 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001C9F5D);  // 001C9F58 call 0x0011D5E0
    Push(c, 0x0u);  // 001C9F5D push 0x00
    c.eax = 0x47F1336u;  // 001C9F5F mov eax, 0x47F1336
    Push(c, c.eax);  // 001C9F64 push eax
    Push(c, c.ecx);  // 001C9F65 push ecx
    c.eax = c.esp;  // 001C9F66 mov eax, esp
    c.ecx = c.esp + 0x28u;  // 001C9F68 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.esp);  // 001C9F6C mov [esp+0x20], esp
    Push(c, c.ecx);  // 001C9F70 push ecx
    W32(c.eax, c.esi);  // 001C9F71 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001C9F78);  // 001C9F73 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001C9F78 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 001C9F7B lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x001C9F84);  // 001C9F7F call 0x0011D640
    c.edx = R32(0x8CF6A8u);  // 001C9F84 mov edx, [0x008CF6A8]
    Push(c, 0x3DCCCCCDu);  // 001C9F8A push 0x3DCCCCCD
    Push(c, c.edx);  // 001C9F8F push edx
    Push(c, c.esi);  // 001C9F90 push esi
    CallAt(c, R32(0x9225D4u), 0x001C9F97);  // 001C9F91 call [0x009225D4]
    c.esp = c.esp + 0xCu;  // 001C9F97 add esp, 0x0C
    c.edi = Pop(c);  // 001C9F9A pop edi
    c.esi = Pop(c);  // 001C9F9B pop esi
    c.esp = c.esp + 0xCu;  // 001C9F9C add esp, 0x0C
    return Ret(c);  // 001C9F9F ret
loc_001C9FA0:
    Push(c, 0x40000000u);  // 001C9FA0 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x001C9FAA);  // 001C9FA5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001C9FAA add esp, 0x04
loc_001C9FAD:
    c.edi = Pop(c);  // 001C9FAD pop edi
    c.esi = Pop(c);  // 001C9FAE pop esi
    c.esp = c.esp + 0xCu;  // 001C9FAF add esp, 0x0C
    return Ret(c);  // 001C9FB2 ret
}

// BroScr_FallbackerSetup (001BEC70): (a group of actors, its number) script thread: waits for the first spawn, starts BroScr_FallbackerJoinFallback for each actor of this fallback group, waits until half of them died and notifies 'fallbacker_trigger'
void BroScr_FallbackerSetup(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001BEC70 push 0xFFFFFFFF
    Push(c, 0x3712DDu);  // 001BEC72 push 0x3712DD
    c.eax = R32(c.fs_base);  // 001BEC77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001BEC7D push eax
    W32(c.fs_base, c.esp);  // 001BEC7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001BEC85 sub esp, 0x1C
    Push(c, c.ebx);  // 001BEC88 push ebx
    Push(c, c.ebp);  // 001BEC89 push ebp
    Push(c, c.esi);  // 001BEC8A push esi
    Push(c, c.edi);  // 001BEC8B push edi
    Push(c, 0x826458u);  // 001BEC8C push 0x826458
    c.ecx = c.esp + 0x14u;  // 001BEC91 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001BEC9A);  // 001BEC95 call 0x0011EB50
    c.ebp = R32(c.esp + 0x40u);  // 001BEC9A mov ebp, [esp+0x40]
    c.edi = 0u;  // 001BEC9E xor edi, edi
    Push(c, c.ebp);  // 001BECA0 push ebp
    c.ecx = c.esp + 0x14u;  // 001BECA1 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.edi);  // 001BECA5 mov [esp+0x38], edi
    CallAt(c, 0x0011EC30, 0x001BECAE);  // 001BECA9 call 0x0011EC30
    c.eax = R32(0x922EF8u);  // 001BECAE mov eax, [0x00922EF8]
    if (c.eax != c.edi) {  // 001BECB5 jz 0x001BECBC
        c.eax = c.eax + 0x4u;  // 001BECB7 add eax, 0x04
        goto loc_001BECBE;  // 001BECBA jmp 0x001BECBE
    }
    c.eax = 0u;  // 001BECBC xor eax, eax
loc_001BECBE:
    c.esi = R32(c.eax);  // 001BECBE mov esi, [eax]
    c.eax = c.esp + 0x10u;  // 001BECC0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 001BECC4 push eax
    c.ecx = c.esp + 0x1Cu;  // 001BECC5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001BECC9 push ecx
    CallAt(c, 0x0011D8B0, 0x001BECCF);  // 001BECCA call 0x0011D8B0
    c.eax = R32(c.eax);  // 001BECCF mov eax, [eax]
    Push(c, c.eax);  // 001BECD1 push eax
    Push(c, c.esi);  // 001BECD2 push esi
    CallAt(c, R32(0x922188u), 0x001BECD9);  // 001BECD3 call [0x00922188]
    c.edx = c.esp + 0x24u;  // 001BECD9 lea edx, [esp+0x24]
    Push(c, 0x823550u);  // 001BECDD push 0x823550
    Push(c, c.edx);  // 001BECE2 push edx
    CallAt(c, 0x0011A6B0, 0x001BECE8);  // 001BECE3 call 0x0011A6B0
    Push(c, 0x82E058u);  // 001BECE8 push 0x82E058
    Push(c, c.eax);  // 001BECED push eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 001BECEE mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D7C0, 0x001BECF8);  // 001BECF3 call 0x0011D7C0
    c.esp = c.esp + 0x20u;  // 001BECF8 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 001BECFB lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001BECFF mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x001BED09);  // 001BED04 call 0x0011D640
    SetLow8(c.ebx, 0x2u);  // 001BED09 mov bl, 0x02
    goto loc_001BED10;  // 001BED0B jmp 0x001BED10
loc_001BED10:
    c.esi = R32(0x922EF8u);  // 001BED10 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x14u);  // 001BED16 mov eax, [esi+0x14]
    c.esi = c.esi + 0xCu;  // 001BED19 add esi, 0x0C
    if (c.ebp >= c.eax) {  // 001BED1E jb 0x001BED2F
        c.ecx = c.ebp + 0x4u;  // 001BED20 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 001BED23 push ecx
        c.edx = c.ebp + 0x1u;  // 001BED24 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 001BED27 push edx
        c.ecx = c.esi;  // 001BED28 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001BED2F);  // 001BED2A call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001BED2F mov eax, [esi]
    c.eax = c.eax + c.ebp * 4;  // 001BED31 lea eax, [eax+ebp*4]
    c.eax = R32(c.eax);  // 001BED34 mov eax, [eax]
    c.ecx = 0u;  // 001BED36 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001BED3A setl cl
    c.esi = 0u;  // 001BED3D xor esi, esi
    c.edx = c.esp + 0x14u;  // 001BED3F lea edx, [esp+0x14]
    Push(c, 0x823550u);  // 001BED43 push 0x823550
    Push(c, c.edx);  // 001BED48 push edx
    c.eax = c.ecx;  // 001BED49 mov eax, ecx
    if (c.eax != c.esi) {  // 001BED4D jz 0x001BEDC6
        CallAt(c, 0x0011A6B0, 0x001BED54);  // 001BED4F call 0x0011A6B0
        Push(c, 0x82E058u);  // 001BED54 push 0x82E058
        Push(c, c.eax);  // 001BED59 push eax
        W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 001BED5A mov byte ptr [esp+0x44], bl
        CallAt(c, 0x0011D7C0, 0x001BED63);  // 001BED5E call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 001BED63 add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 001BED66 lea ecx, [esp+0x14]
        W8(c.esp + 0x34u, uint8_t(0x0u));  // 001BED6A mov byte ptr [esp+0x34], 0x00
        CallAt(c, 0x0011D640, 0x001BED74);  // 001BED6F call 0x0011D640
        Push(c, 0x826444u);  // 001BED74 push 0x826444
        c.ecx = c.esp + 0x14u;  // 001BED79 lea ecx, [esp+0x14]
        CallAt(c, 0x0011DD20, 0x001BED82);  // 001BED7D call 0x0011DD20
        Push(c, c.ebp);  // 001BED82 push ebp
        c.ecx = c.esp + 0x14u;  // 001BED83 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EC30, 0x001BED8C);  // 001BED87 call 0x0011EC30
        c.eax = R32(0x922EF8u);  // 001BED8C mov eax, [0x00922EF8]
        if (c.eax != c.esi) {  // 001BED93 jz 0x001BED98
            c.esi = c.eax + 0x4u;  // 001BED95 lea esi, [eax+0x04]
        }
        c.eax = c.esp + 0x10u;  // 001BED98 lea eax, [esp+0x10]
        Push(c, c.eax);  // 001BED9C push eax
        c.ecx = c.esp + 0x1Cu;  // 001BED9D lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001BEDA1 push ecx
        CallAt(c, 0x0011D8B0, 0x001BEDA7);  // 001BEDA2 call 0x0011D8B0
        c.edx = R32(c.eax);  // 001BEDA7 mov edx, [eax]
        c.esp = c.esp + 0x8u;  // 001BEDA9 add esp, 0x08
        Push(c, c.edx);  // 001BEDAC push edx
        Push(c, c.ecx);  // 001BEDAD push ecx
        c.ecx = R32(c.esi);  // 001BEDAE mov ecx, [esi]
        c.eax = c.esp;  // 001BEDB0 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 001BEDB2 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 001BEDB6 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x001BEDBD);  // 001BEDB8 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 001BEDBD add esp, 0x08
        c.edi = c.edi + 1u;  // 001BEDC0 inc edi
        goto loc_001BED10;  // 001BEDC1 jmp 0x001BED10
    }
    CallAt(c, 0x0011A6B0, 0x001BEDCB);  // 001BEDC6 call 0x0011A6B0
    Push(c, 0x82E058u);  // 001BEDCB push 0x82E058
    Push(c, c.eax);  // 001BEDD0 push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 001BEDD1 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D7C0, 0x001BEDDB);  // 001BEDD6 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001BEDDB add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 001BEDDE lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001BEDE2 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x001BEDEC);  // 001BEDE7 call 0x0011D640
    W32(c.esp + 0x20u, c.esi);  // 001BEDEC mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 001BEDF0 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 001BEDF4 mov [esp+0x28], esi
    c.eax = c.esp + 0x20u;  // 001BEDF8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001BEDFC push eax
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 001BEDFD mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9223D4u), 0x001BEE08);  // 001BEE02 call [0x009223D4]
    c.ecx = R32(c.esp + 0x2Cu);  // 001BEE08 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 001BEE0C xor eax, eax
    c.esp = c.esp + 0x4u;  // 001BEE0E add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 001BEE13 setnle al
    if (c.eax == c.esi) goto loc_001BF04C;  // 001BEE18 jz 0x001BF04C
    c.ebp = 0u;  // 001BEE1E xor ebp, ebp
    c.edi = 0x1u;  // 001BEE20 mov edi, 0x01
loc_001BEE25:
    c.ebx = c.edi - 0x1u;  // 001BEE25 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 001BEE2A jnb 0x001BEE35
        c.ecx = R32(c.esp + 0x20u);  // 001BEE2C mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 001BEE30 lea eax, [ecx+ebp*1]
        goto loc_001BEE49;  // 001BEE33 jmp 0x001BEE49
    }
    c.edx = c.edi + 0x3u;  // 001BEE35 lea edx, [edi+0x03]
    Push(c, c.edx);  // 001BEE38 push edx
    Push(c, c.edi);  // 001BEE39 push edi
    c.ecx = c.esp + 0x28u;  // 001BEE3A lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001BEE43);  // 001BEE3E call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 001BEE43 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 001BEE47 add eax, ebp
loc_001BEE49:
    c.esi = R32(c.eax);  // 001BEE49 mov esi, [eax]
    Push(c, c.esi);  // 001BEE4B push esi
    CallAt(c, R32(0x922214u), 0x001BEE52);  // 001BEE4C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BEE52 add esp, 0x04
    if (c.eax == 0) goto loc_001BEEFA;  // 001BEE57 jz 0x001BEEFA
    Push(c, c.esi);  // 001BEE5D push esi
    CallAt(c, 0x0011DB20, 0x001BEE63);  // 001BEE5E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BEE63 add esp, 0x04
    if (c.eax == 0) goto loc_001BEEFA;  // 001BEE68 jz 0x001BEEFA
    Push(c, 0x8BBE4822u);  // 001BEE6E push 0x8BBE4822
    c.ecx = c.eax;  // 001BEE73 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001BEE7A);  // 001BEE75 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001BEE7C mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001BEE82 jz 0x001BEE88
        c.eax = R32(c.eax);  // 001BEE84 mov eax, [eax]
        goto loc_001BEE8A;  // 001BEE86 jmp 0x001BEE8A
    }
    c.eax = c.ecx;  // 001BEE88 mov eax, ecx
loc_001BEE8A:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001BEE8C setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001BEEFA;  // 001BEE91 jz 0x001BEEFA
    if (c.ebx < R32(c.esp + 0x28u)) {  // 001BEE97 jnb 0x001BEEA2
        c.ecx = R32(c.esp + 0x20u);  // 001BEE99 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 001BEE9D lea eax, [ecx+ebp*1]
        goto loc_001BEEB6;  // 001BEEA0 jmp 0x001BEEB6
    }
    c.edx = c.edi + 0x3u;  // 001BEEA2 lea edx, [edi+0x03]
    Push(c, c.edx);  // 001BEEA5 push edx
    Push(c, c.edi);  // 001BEEA6 push edi
    c.ecx = c.esp + 0x28u;  // 001BEEA7 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001BEEB0);  // 001BEEAB call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 001BEEB0 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 001BEEB4 add eax, ebp
loc_001BEEB6:
    c.eax = R32(c.eax);  // 001BEEB6 mov eax, [eax]
    Push(c, c.eax);  // 001BEEB8 push eax
    CallAt(c, 0x0011DB20, 0x001BEEBE);  // 001BEEB9 call 0x0011DB20
    c.esi = c.eax;  // 001BEEBE mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BEEC0 add esp, 0x04
    if (c.esi == 0) {  // 001BEEC5 jnz 0x001BEECC
        c.esi = 0x922E94u;  // 001BEEC7 mov esi, 0x922E94
    }
    Push(c, 0x8BBE4822u);  // 001BEECC push 0x8BBE4822
    c.ecx = c.esi;  // 001BEED1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BEED8);  // 001BEED3 call 0x0011DB70
    if (c.eax == 0) {  // 001BEEDA jnz 0x001BEEEE
        c.eax = R32(0x922EC0u);  // 001BEEDC mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BEEE1 push eax
        Push(c, 0x8BBE4822u);  // 001BEEE2 push 0x8BBE4822
        c.ecx = c.esi;  // 001BEEE7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BEEEE);  // 001BEEE9 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x40u);  // 001BEEEE mov ecx, [esp+0x40]
    if (R32(c.eax) == c.ecx) goto loc_001BEFDA;  // 001BEEF4 jz 0x001BEFDA
loc_001BEEFA:
    if (c.ebx < R32(c.esp + 0x28u)) {  // 001BEEFE jnb 0x001BEF09
        c.edx = R32(c.esp + 0x20u);  // 001BEF00 mov edx, [esp+0x20]
        c.eax = c.edx + c.ebp * 1;  // 001BEF04 lea eax, [edx+ebp*1]
        goto loc_001BEF1E;  // 001BEF07 jmp 0x001BEF1E
    }
    c.eax = c.edi + 0x3u;  // 001BEF09 lea eax, [edi+0x03]
    Push(c, c.eax);  // 001BEF0C push eax
    Push(c, c.edi);  // 001BEF0D push edi
    c.ecx = c.esp + 0x28u;  // 001BEF0E lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001BEF17);  // 001BEF12 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 001BEF17 mov ecx, [esp+0x20]
    c.eax = c.ecx + c.ebp * 1;  // 001BEF1B lea eax, [ecx+ebp*1]
loc_001BEF1E:
    c.esi = R32(c.eax);  // 001BEF1E mov esi, [eax]
    Push(c, c.esi);  // 001BEF20 push esi
    CallAt(c, R32(0x922214u), 0x001BEF27);  // 001BEF21 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BEF27 add esp, 0x04
    if (c.eax == 0) goto loc_001BF02C;  // 001BEF2C jz 0x001BF02C
    Push(c, c.esi);  // 001BEF32 push esi
    CallAt(c, 0x0011DB20, 0x001BEF38);  // 001BEF33 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BEF38 add esp, 0x04
    if (c.eax == 0) goto loc_001BF02C;  // 001BEF3D jz 0x001BF02C
    Push(c, 0x1AA720D8u);  // 001BEF43 push 0x1AA720D8
    c.ecx = c.eax;  // 001BEF48 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001BEF4F);  // 001BEF4A call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001BEF51 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001BEF57 jz 0x001BEF5D
        c.eax = R32(c.eax);  // 001BEF59 mov eax, [eax]
        goto loc_001BEF5F;  // 001BEF5B jmp 0x001BEF5F
    }
    c.eax = c.ecx;  // 001BEF5D mov eax, ecx
loc_001BEF5F:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001BEF61 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001BF02C;  // 001BEF66 jz 0x001BF02C
    if (R32(c.esp + 0x44u) == c.ecx) goto loc_001BF02C;  // 001BEF70 jz 0x001BF02C
    if (c.ebx < R32(c.esp + 0x28u)) {  // 001BEF7A jnb 0x001BEF85
        c.edx = R32(c.esp + 0x20u);  // 001BEF7C mov edx, [esp+0x20]
        c.eax = c.edx + c.ebp * 1;  // 001BEF80 lea eax, [edx+ebp*1]
        goto loc_001BEF9A;  // 001BEF83 jmp 0x001BEF9A
    }
    c.eax = c.edi + 0x3u;  // 001BEF85 lea eax, [edi+0x03]
    Push(c, c.eax);  // 001BEF88 push eax
    Push(c, c.edi);  // 001BEF89 push edi
    c.ecx = c.esp + 0x28u;  // 001BEF8A lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001BEF93);  // 001BEF8E call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 001BEF93 mov ecx, [esp+0x20]
    c.eax = c.ecx + c.ebp * 1;  // 001BEF97 lea eax, [ecx+ebp*1]
loc_001BEF9A:
    c.eax = R32(c.eax);  // 001BEF9A mov eax, [eax]
    Push(c, c.eax);  // 001BEF9C push eax
    CallAt(c, 0x0011DB20, 0x001BEFA2);  // 001BEF9D call 0x0011DB20
    c.esi = c.eax;  // 001BEFA2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BEFA4 add esp, 0x04
    if (c.esi == 0) {  // 001BEFA9 jnz 0x001BEFB0
        c.esi = 0x922E94u;  // 001BEFAB mov esi, 0x922E94
    }
    Push(c, 0x1AA720D8u);  // 001BEFB0 push 0x1AA720D8
    c.ecx = c.esi;  // 001BEFB5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BEFBC);  // 001BEFB7 call 0x0011DB70
    if (c.eax == 0) {  // 001BEFBE jnz 0x001BEFD2
        c.eax = R32(0x922EC0u);  // 001BEFC0 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BEFC5 push eax
        Push(c, 0x1AA720D8u);  // 001BEFC6 push 0x1AA720D8
        c.ecx = c.esi;  // 001BEFCB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BEFD2);  // 001BEFCD call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x44u);  // 001BEFD2 mov edx, [esp+0x44]
    if (R32(c.eax) != c.edx) goto loc_001BF02C;  // 001BEFD8 jnz 0x001BF02C
loc_001BEFDA:
    if (c.ebx < R32(c.esp + 0x28u)) {  // 001BEFDE jnb 0x001BEFE8
        c.eax = R32(c.esp + 0x20u);  // 001BEFE0 mov eax, [esp+0x20]
        c.eax = c.eax + c.ebp;  // 001BEFE4 add eax, ebp
        goto loc_001BEFFD;  // 001BEFE6 jmp 0x001BEFFD
    }
    c.ecx = c.edi + 0x3u;  // 001BEFE8 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001BEFEB push ecx
    Push(c, c.edi);  // 001BEFEC push edi
    c.ecx = c.esp + 0x28u;  // 001BEFED lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001BEFF6);  // 001BEFF1 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 001BEFF6 mov edx, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 001BEFFA lea eax, [edx+ebp*1]
loc_001BEFFD:
    c.edx = R32(c.eax);  // 001BEFFD mov edx, [eax]
    Push(c, 0x922E90u);  // 001BEFFF push 0x922E90
    Push(c, 0x922EA0u);  // 001BF004 push 0x922EA0
    c.ecx = c.esp + 0x48u;  // 001BF009 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 001BF00D push ecx
    Push(c, c.ecx);  // 001BF00E push ecx
    c.ecx = c.esp;  // 001BF00F mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001BF011 mov [esp+0x2C], esp
    Push(c, 0x1BEA50u);  // 001BF015 push 0x1BEA50
    Push(c, 0x0u);  // 001BF01A push 0x00
    Push(c, 0x0u);  // 001BF01C push 0x00
    Push(c, 0x0u);  // 001BF01E push 0x00
    Push(c, 0x0u);  // 001BF020 push 0x00
    W32(c.ecx, c.edx);  // 001BF022 mov [ecx], edx
    CallAt(c, 0x001E4B70, 0x001BF029);  // 001BF024 call 0x001E4B70
    c.esp = c.esp + 0x24u;  // 001BF029 add esp, 0x24
loc_001BF02C:
    c.ecx = R32(c.esp + 0x28u);  // 001BF02C mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 001BF030 inc edi
    c.edx = 0u;  // 001BF031 xor edx, edx
    c.eax = c.edi - 0x1u;  // 001BF033 lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 001BF036 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 001BF03B setl dl
    c.eax = c.edx;  // 001BF03E mov eax, edx
    if (c.eax != 0) goto loc_001BEE25;  // 001BF042 jnz 0x001BEE25
    c.ebp = R32(c.esp + 0x40u);  // 001BF048 mov ebp, [esp+0x40]
loc_001BF04C:
    Push(c, 0x0u);  // 001BF04C push 0x00
    Push(c, 0x0u);  // 001BF04E push 0x00
    c.ecx = c.esp + 0x28u;  // 001BF050 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001BF059);  // 001BF054 call 0x00015A90
    c.esi = R32(0x922EF8u);  // 001BF059 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x74u);  // 001BF05F mov eax, [esi+0x74]
    c.esi = c.esi + 0x6Cu;  // 001BF062 add esi, 0x6C
    if (c.ebp >= c.eax) {  // 001BF067 jb 0x001BF078
        c.eax = c.ebp + 0x4u;  // 001BF069 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 001BF06C push eax
        c.ecx = c.ebp + 0x1u;  // 001BF06D lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 001BF070 push ecx
        c.ecx = c.esi;  // 001BF071 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001BF078);  // 001BF073 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001BF078 mov eax, [esi]
    c.edi = c.ebp * 4;  // 001BF07A lea edi, [ebp*4]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + c.edi * 1)));  // 001BF081 cvtsi2ss xmm0, [eax+edi*1]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 001BF086 mulss xmm0, [0x0083EB24]
    c.eax = c.eax + c.edi;  // 001BF08E add eax, edi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001BF090 movss [esp+0x40], xmm0
    SetLow8(c.ebx, 0x5u);  // 001BF096 mov bl, 0x05
    goto loc_001BF0A0;  // 001BF098 jmp 0x001BF0A0
loc_001BF0A0:
    c.esi = R32(0x922EF8u);  // 001BF0A0 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x74u);  // 001BF0A6 mov eax, [esi+0x74]
    c.esi = c.esi + 0x6Cu;  // 001BF0A9 add esi, 0x6C
    if (c.ebp >= c.eax) {  // 001BF0AE jb 0x001BF0BF
        c.edx = c.ebp + 0x4u;  // 001BF0B0 lea edx, [ebp+0x04]
        Push(c, c.edx);  // 001BF0B3 push edx
        c.eax = c.ebp + 0x1u;  // 001BF0B4 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 001BF0B7 push eax
        c.ecx = c.esi;  // 001BF0B8 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001BF0BF);  // 001BF0BA call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001BF0BF mov eax, [esi]
    c.ecx = R32(c.esp + 0x40u);  // 001BF0C1 mov ecx, [esp+0x40]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + c.edi * 1)));  // 001BF0C5 cvtsi2ss xmm0, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001BF0CA add eax, edi
    W32(c.esp + 0x14u, c.ecx);  // 001BF0CC mov [esp+0x14], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 001BF0D5 jbe 0x001BF0DE
        c.eax = 0x1u;  // 001BF0D7 mov eax, 0x01
        goto loc_001BF0E0;  // 001BF0DC jmp 0x001BF0E0
    }
    c.eax = 0u;  // 001BF0DE xor eax, eax
loc_001BF0E0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001BF0E0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001BF0EB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001BF179;  // 001BF0EF jnp 0x001BF179
    c.edx = c.esp + 0x18u;  // 001BF0F5 lea edx, [esp+0x18]
    Push(c, 0x823550u);  // 001BF0F9 push 0x823550
    Push(c, c.edx);  // 001BF0FE push edx
    CallAt(c, 0x0011A6B0, 0x001BF104);  // 001BF0FF call 0x0011A6B0
    Push(c, 0x82E058u);  // 001BF104 push 0x82E058
    Push(c, c.eax);  // 001BF109 push eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 001BF10A mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D7C0, 0x001BF113);  // 001BF10E call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001BF113 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 001BF116 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 001BF11A mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D640, 0x001BF124);  // 001BF11F call 0x0011D640
    Push(c, 0x825FF8u);  // 001BF124 push 0x825FF8
    c.ecx = c.esp + 0x14u;  // 001BF129 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x001BF132);  // 001BF12D call 0x0011DD20
    Push(c, c.ebp);  // 001BF132 push ebp
    c.ecx = c.esp + 0x14u;  // 001BF133 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EC30, 0x001BF13C);  // 001BF137 call 0x0011EC30
    c.eax = R32(0x922EF8u);  // 001BF13C mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001BF143 jz 0x001BF14A
        c.esi = c.eax + 0x4u;  // 001BF145 lea esi, [eax+0x04]
        goto loc_001BF14C;  // 001BF148 jmp 0x001BF14C
    }
    c.esi = 0u;  // 001BF14A xor esi, esi
loc_001BF14C:
    c.eax = c.esp + 0x10u;  // 001BF14C lea eax, [esp+0x10]
    Push(c, c.eax);  // 001BF150 push eax
    c.ecx = c.esp + 0x20u;  // 001BF151 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001BF155 push ecx
    CallAt(c, 0x0011D8B0, 0x001BF15B);  // 001BF156 call 0x0011D8B0
    c.edx = R32(c.eax);  // 001BF15B mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 001BF15D add esp, 0x08
    Push(c, c.edx);  // 001BF160 push edx
    Push(c, c.ecx);  // 001BF161 push ecx
    c.ecx = R32(c.esi);  // 001BF162 mov ecx, [esi]
    c.eax = c.esp;  // 001BF164 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001BF166 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 001BF16A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x001BF171);  // 001BF16C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001BF171 add esp, 0x08
    goto loc_001BF0A0;  // 001BF174 jmp 0x001BF0A0
loc_001BF179:
    Push(c, 0x826458u);  // 001BF179 push 0x826458
    c.ecx = c.esp + 0x14u;  // 001BF17E lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x001BF187);  // 001BF182 call 0x0011DD20
    Push(c, c.ebp);  // 001BF187 push ebp
    c.ecx = c.esp + 0x14u;  // 001BF188 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EC30, 0x001BF191);  // 001BF18C call 0x0011EC30
    c.eax = R32(0x922EF8u);  // 001BF191 mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001BF198 jz 0x001BF19F
        c.esi = c.eax + 0x4u;  // 001BF19A lea esi, [eax+0x04]
        goto loc_001BF1A1;  // 001BF19D jmp 0x001BF1A1
    }
    c.esi = 0u;  // 001BF19F xor esi, esi
loc_001BF1A1:
    c.edx = c.esp + 0x10u;  // 001BF1A1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 001BF1A5 push edx
    c.eax = c.esp + 0x44u;  // 001BF1A6 lea eax, [esp+0x44]
    Push(c, c.eax);  // 001BF1AA push eax
    CallAt(c, 0x0011D8B0, 0x001BF1B0);  // 001BF1AB call 0x0011D8B0
    c.eax = R32(c.eax);  // 001BF1B0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 001BF1B2 mov ecx, [esi]
    Push(c, c.eax);  // 001BF1B4 push eax
    Push(c, c.ecx);  // 001BF1B5 push ecx
    CallAt(c, R32(0x9221A4u), 0x001BF1BC);  // 001BF1B6 call [0x009221A4]
    c.eax = R32(c.esp + 0x30u);  // 001BF1BC mov eax, [esp+0x30]
    c.esp = c.esp + 0x10u;  // 001BF1C0 add esp, 0x10
    ua = c.eax;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001BF1C5 mov byte ptr [esp+0x34], 0x00
    if (ua != 0) {  // 001BF1CA jz 0x001BF1D5
        Push(c, c.eax);  // 001BF1CC push eax
        CallAt(c, 0x002F5E10, 0x001BF1D2);  // 001BF1CD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001BF1D2 add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 001BF1D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001BF1D9 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001BF1E6);  // 001BF1E1 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 001BF1E6 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 001BF1EA pop edi
    c.esi = Pop(c);  // 001BF1EB pop esi
    c.ebp = Pop(c);  // 001BF1EC pop ebp
    W32(c.fs_base, c.ecx);  // 001BF1ED mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001BF1F4 pop ebx
    c.esp = c.esp + 0x28u;  // 001BF1F5 add esp, 0x28
    return Ret(c);  // 001BF1F8 ret
}

// BroScr_BipodGunner (001E2E10): (an actor, a node, a turret kind) script thread: at the goal the gunner's three anims put in its table, the bipod gun put down and made a turret of the right model, taken away when its owner changes, and the actor set to use it
void BroScr_BipodGunner(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001E2E10 push 0xFFFFFFFF
    Push(c, 0x372128u);  // 001E2E12 push 0x372128
    c.eax = R32(c.fs_base);  // 001E2E17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E2E1D push eax
    W32(c.fs_base, c.esp);  // 001E2E1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 001E2E25 sub esp, 0x4C
    Push(c, c.ebx);  // 001E2E28 push ebx
    Push(c, c.ebp);  // 001E2E29 push ebp
    Push(c, c.esi);  // 001E2E2A push esi
    c.esi = R32(c.esp + 0x68u);  // 001E2E2B mov esi, [esp+0x68]
    Push(c, c.edi);  // 001E2E2F push edi
    Push(c, 0x7B4E7F7u);  // 001E2E30 push 0x7B4E7F7
    Push(c, c.esi);  // 001E2E35 push esi
    CallAt(c, R32(0x922188u), 0x001E2E3C);  // 001E2E36 call [0x00922188]
    Push(c, 0x6730AE8u);  // 001E2E3C push 0x6730AE8
    Push(c, c.esi);  // 001E2E41 push esi
    CallAt(c, R32(0x922188u), 0x001E2E48);  // 001E2E42 call [0x00922188]
    c.eax = R32(c.esp + 0x80u);  // 001E2E48 mov eax, [esp+0x80]
    Push(c, c.eax);  // 001E2E4F push eax
    Push(c, c.esi);  // 001E2E50 push esi
    CallAt(c, R32(0x922188u), 0x001E2E57);  // 001E2E51 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 001E2E57 add esp, 0x14
    W32(c.esp + 0x74u, c.esp);  // 001E2E5A mov [esp+0x74], esp
    c.eax = c.esp;  // 001E2E5E mov eax, esp
    c.ecx = c.esp + 0x74u;  // 001E2E60 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001E2E64 push ecx
    W32(c.eax, c.esi);  // 001E2E65 mov [eax], esi
    CallAt(c, 0x00191CB0, 0x001E2E6C);  // 001E2E67 call 0x00191CB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E2E6C mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E2E6E add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001E2EBF;  // 001E2E73 jz 0x001E2EBF
loc_001E2E75:
    Push(c, c.esi);  // 001E2E75 push esi
    CallAt(c, 0x0011DB20, 0x001E2E7B);  // 001E2E76 call 0x0011DB20
    c.edi = c.eax;  // 001E2E7B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E2E7D add esp, 0x04
    if (c.edi == 0) {  // 001E2E82 jnz 0x001E2E89
        c.edi = 0x922E94u;  // 001E2E84 mov edi, 0x922E94
    }
    Push(c, 0xF56955A1u);  // 001E2E89 push 0xF56955A1
    c.ecx = c.edi;  // 001E2E8E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E2E95);  // 001E2E90 call 0x0011DB70
    if (c.eax == 0) {  // 001E2E97 jnz 0x001E2EAB
        c.eax = R32(0x922EC0u);  // 001E2E99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E2E9E push eax
        Push(c, 0xF56955A1u);  // 001E2E9F push 0xF56955A1
        c.ecx = c.edi;  // 001E2EA4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E2EAB);  // 001E2EA6 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001E2EBF;  // 001E2EAE jz 0x001E2EBF
    Push(c, 0x3DCCCCCDu);  // 001E2EB0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001E2EBA);  // 001E2EB5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001E2EBA add esp, 0x04
    goto loc_001E2E75;  // 001E2EBD jmp 0x001E2E75
loc_001E2EBF:
    c.eax = 0x32304Cu;  // 001E2EBF mov eax, 0x32304C
    Push(c, c.eax);  // 001E2EC4 push eax
    Push(c, c.ecx);  // 001E2EC5 push ecx
    c.eax = c.esp;  // 001E2EC6 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 001E2EC8 mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 001E2ECC mov [eax], esi
    CallAt(c, 0x0011E570, 0x001E2ED3);  // 001E2ECE call 0x0011E570
    Push(c, c.esi);  // 001E2ED3 push esi
    CallAt(c, 0x0011DB20, 0x001E2ED9);  // 001E2ED4 call 0x0011DB20
    c.edi = c.eax;  // 001E2ED9 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001E2EDB add esp, 0x0C
    if (c.edi == 0) {  // 001E2EE0 jnz 0x001E2EE7
        c.edi = 0x922E94u;  // 001E2EE2 mov edi, 0x922E94
    }
    Push(c, 0x2AFA5406u);  // 001E2EE7 push 0x2AFA5406
    c.ecx = c.edi;  // 001E2EEC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E2EF3);  // 001E2EEE call 0x0011DB70
    if (c.eax == 0) {  // 001E2EF5 jnz 0x001E2F09
        c.eax = R32(0x922EB4u);  // 001E2EF7 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001E2EFC push eax
        Push(c, 0x2AFA5406u);  // 001E2EFD push 0x2AFA5406
        c.ecx = c.edi;  // 001E2F02 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E2F09);  // 001E2F04 call 0x0011EA10
    }
    W32(c.eax, 0x1894Du);  // 001E2F09 mov dword ptr [eax], 0x1894D
    c.ecx = R32(0x922EF8u);  // 001E2F0F mov ecx, [0x00922EF8]
    c.edx = c.esp + 0x70u;  // 001E2F15 lea edx, [esp+0x70]
    c.ebx = 0x351DE5u;  // 001E2F19 mov ebx, 0x351DE5
    c.ebp = 0xC966B4D2u;  // 001E2F1E mov ebp, 0xC966B4D2
    Push(c, c.edx);  // 001E2F23 push edx
    c.ecx = c.ecx + 0x19Cu;  // 001E2F24 add ecx, 0x19C
    W32(c.esp + 0x24u, c.ebx);  // 001E2F2A mov [esp+0x24], ebx
    W32(c.esp + 0x74u, c.ebp);  // 001E2F2E mov [esp+0x74], ebp
    CallAt(c, 0x004641E0, 0x001E2F37);  // 001E2F32 call 0x004641E0
    c.edi = c.eax;  // 001E2F37 mov edi, eax
    c.eax = c.esp + 0x20u;  // 001E2F39 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E2F3D push eax
    c.ecx = c.esp + 0x74u;  // 001E2F3E lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001E2F42 push ecx
    c.ecx = c.edi;  // 001E2F43 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x001E2F4A);  // 001E2F45 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 001E2F4A mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x70u);  // 001E2F4D mov eax, [esp+0x70]
    if (c.eax == c.ecx) {  // 001E2F53 jnz 0x001E2F74
        c.edx = c.esp + 0x20u;  // 001E2F55 lea edx, [esp+0x20]
        Push(c, c.edx);  // 001E2F59 push edx
        c.eax = c.esp + 0x30u;  // 001E2F5A lea eax, [esp+0x30]
        Push(c, c.eax);  // 001E2F5E push eax
        c.ecx = c.edi;  // 001E2F5F mov ecx, edi
        W32(c.esp + 0x28u, c.ebx);  // 001E2F61 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, 0x0u);  // 001E2F65 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x001E2F72);  // 001E2F6D call 0x004608A0
        c.eax = R32(c.eax);  // 001E2F72 mov eax, [eax]
    }
    c.ecx = R32(0x8CD80Cu);  // 001E2F74 mov ecx, [0x008CD80C]
    W32(c.eax + 0xCu, c.ecx);  // 001E2F7A mov [eax+0x0C], ecx
    c.ecx = R32(0x922EF8u);  // 001E2F7D mov ecx, [0x00922EF8]
    c.edx = c.esp + 0x70u;  // 001E2F83 lea edx, [esp+0x70]
    c.ebx = 0xCE69BD99u;  // 001E2F87 mov ebx, 0xCE69BD99
    Push(c, c.edx);  // 001E2F8C push edx
    c.ecx = c.ecx + 0x19Cu;  // 001E2F8D add ecx, 0x19C
    W32(c.esp + 0x24u, c.ebx);  // 001E2F93 mov [esp+0x24], ebx
    W32(c.esp + 0x74u, c.ebp);  // 001E2F97 mov [esp+0x74], ebp
    CallAt(c, 0x004641E0, 0x001E2FA0);  // 001E2F9B call 0x004641E0
    c.edi = c.eax;  // 001E2FA0 mov edi, eax
    c.eax = c.esp + 0x20u;  // 001E2FA2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E2FA6 push eax
    c.ecx = c.esp + 0x74u;  // 001E2FA7 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001E2FAB push ecx
    c.ecx = c.edi;  // 001E2FAC mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x001E2FB3);  // 001E2FAE call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 001E2FB3 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x70u);  // 001E2FB6 mov eax, [esp+0x70]
    if (c.eax == c.ecx) {  // 001E2FBC jnz 0x001E2FDD
        c.edx = c.esp + 0x20u;  // 001E2FBE lea edx, [esp+0x20]
        Push(c, c.edx);  // 001E2FC2 push edx
        c.eax = c.esp + 0x30u;  // 001E2FC3 lea eax, [esp+0x30]
        Push(c, c.eax);  // 001E2FC7 push eax
        c.ecx = c.edi;  // 001E2FC8 mov ecx, edi
        W32(c.esp + 0x28u, c.ebx);  // 001E2FCA mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, 0x0u);  // 001E2FCE mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x001E2FDB);  // 001E2FD6 call 0x004608A0
        c.eax = R32(c.eax);  // 001E2FDB mov eax, [eax]
    }
    c.ecx = R32(0x8CD7F4u);  // 001E2FDD mov ecx, [0x008CD7F4]
    W32(c.eax + 0xCu, c.ecx);  // 001E2FE3 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EF8u);  // 001E2FE6 mov ecx, [0x00922EF8]
    c.edx = c.esp + 0x70u;  // 001E2FEC lea edx, [esp+0x70]
    c.ebx = 0x7938B286u;  // 001E2FF0 mov ebx, 0x7938B286
    Push(c, c.edx);  // 001E2FF5 push edx
    c.ecx = c.ecx + 0x19Cu;  // 001E2FF6 add ecx, 0x19C
    W32(c.esp + 0x24u, c.ebx);  // 001E2FFC mov [esp+0x24], ebx
    W32(c.esp + 0x74u, c.ebp);  // 001E3000 mov [esp+0x74], ebp
    CallAt(c, 0x004641E0, 0x001E3009);  // 001E3004 call 0x004641E0
    c.edi = c.eax;  // 001E3009 mov edi, eax
    c.eax = c.esp + 0x20u;  // 001E300B lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E300F push eax
    c.ecx = c.esp + 0x74u;  // 001E3010 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001E3014 push ecx
    c.ecx = c.edi;  // 001E3015 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x001E301C);  // 001E3017 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 001E301C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x70u);  // 001E301F mov eax, [esp+0x70]
    if (c.eax == c.ecx) {  // 001E3025 jnz 0x001E3046
        c.edx = c.esp + 0x20u;  // 001E3027 lea edx, [esp+0x20]
        Push(c, c.edx);  // 001E302B push edx
        c.eax = c.esp + 0x30u;  // 001E302C lea eax, [esp+0x30]
        Push(c, c.eax);  // 001E3030 push eax
        c.ecx = c.edi;  // 001E3031 mov ecx, edi
        W32(c.esp + 0x28u, c.ebx);  // 001E3033 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, 0x0u);  // 001E3037 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x001E3044);  // 001E303F call 0x004608A0
        c.eax = R32(c.eax);  // 001E3044 mov eax, [eax]
    }
    c.ecx = R32(0x8CD800u);  // 001E3046 mov ecx, [0x008CD800]
    W32(c.eax + 0xCu, c.ecx);  // 001E304C mov [eax+0x0C], ecx
    Push(c, 0x7FC050u);  // 001E304F push 0x7FC050
    c.ecx = c.esp + 0x74u;  // 001E3054 lea ecx, [esp+0x74]
    CallAt(c, 0x0011EB50, 0x001E305D);  // 001E3058 call 0x0011EB50
    Push(c, c.ecx);  // 001E305D push ecx
    c.edx = c.esp + 0x74u;  // 001E305E lea edx, [esp+0x74]
    c.ecx = c.esp;  // 001E3062 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001E3064 mov [esp+0x24], esp
    Push(c, c.edx);  // 001E3068 push edx
    W32(c.esp + 0x6Cu, 0x0u);  // 001E3069 mov dword ptr [esp+0x6C], 0x00
    CallAt(c, 0x0011D5E0, 0x001E3076);  // 001E3071 call 0x0011D5E0
    Push(c, c.esi);  // 001E3076 push esi
    CallAt(c, R32(0x922C44u), 0x001E307D);  // 001E3077 call [0x00922C44]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001E307D or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001E3080 add esp, 0x08
    c.ecx = c.esp + 0x70u;  // 001E3083 lea ecx, [esp+0x70]
    W32(c.esp + 0x64u, c.ebp);  // 001E3087 mov [esp+0x64], ebp
    CallAt(c, 0x0011D640, 0x001E3090);  // 001E308B call 0x0011D640
    c.eax = R32(0x8CD7DCu);  // 001E3090 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CD7F4u);  // 001E3095 mov ecx, [0x008CD7F4]
    Push(c, 0x1u);  // 001E309B push 0x01
    Push(c, 0x3F800000u);  // 001E309D push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001E30A2 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001E30A7 push 0x3F800000
    Push(c, c.eax);  // 001E30AC push eax
    Push(c, c.ecx);  // 001E30AD push ecx
    Push(c, 0x365DE636u);  // 001E30AE push 0x365DE636
    Push(c, c.esi);  // 001E30B3 push esi
    CallAt(c, R32(0x9225E4u), 0x001E30BA);  // 001E30B4 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001E30BA add esp, 0x1C
    c.ecx = c.esp;  // 001E30BD mov ecx, esp
    W32(c.esp + 0x74u, c.esp);  // 001E30BF mov [esp+0x74], esp
    Push(c, 0x922E90u);  // 001E30C3 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001E30CD);  // 001E30C8 call 0x0011D5E0
    Push(c, 0x0u);  // 001E30CD push 0x00
    c.eax = 0x365DE636u;  // 001E30CF mov eax, 0x365DE636
    Push(c, c.eax);  // 001E30D4 push eax
    Push(c, c.ecx);  // 001E30D5 push ecx
    c.eax = c.esp;  // 001E30D6 mov eax, esp
    c.edx = c.esp + 0x80u;  // 001E30D8 lea edx, [esp+0x80]
    W32(c.esp + 0x30u, c.esp);  // 001E30DF mov [esp+0x30], esp
    Push(c, c.edx);  // 001E30E3 push edx
    W32(c.eax, c.esi);  // 001E30E4 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001E30EB);  // 001E30E6 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001E30EB add esp, 0x14
    c.ecx = c.esp + 0x70u;  // 001E30EE lea ecx, [esp+0x70]
    CallAt(c, 0x0011D640, 0x001E30F7);  // 001E30F2 call 0x0011D640
    c.eax = R32(0x8CD7DCu);  // 001E30F7 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CD800u);  // 001E30FC mov ecx, [0x008CD800]
    Push(c, 0x1u);  // 001E3102 push 0x01
    Push(c, 0x3F800000u);  // 001E3104 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001E3109 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001E310E push 0x3F800000
    Push(c, c.eax);  // 001E3113 push eax
    Push(c, c.ecx);  // 001E3114 push ecx
    Push(c, 0x9334428u);  // 001E3115 push 0x9334428
    Push(c, c.esi);  // 001E311A push esi
    CallAt(c, R32(0x9225E4u), 0x001E3121);  // 001E311B call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001E3121 add esp, 0x1C
    c.ecx = c.esp;  // 001E3124 mov ecx, esp
    W32(c.esp + 0x74u, c.esp);  // 001E3126 mov [esp+0x74], esp
    Push(c, 0x922E90u);  // 001E312A push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001E3134);  // 001E312F call 0x0011D5E0
    Push(c, 0x0u);  // 001E3134 push 0x00
    c.eax = 0x9334428u;  // 001E3136 mov eax, 0x9334428
    Push(c, c.eax);  // 001E313B push eax
    Push(c, c.ecx);  // 001E313C push ecx
    c.eax = c.esp;  // 001E313D mov eax, esp
    c.edx = c.esp + 0x80u;  // 001E313F lea edx, [esp+0x80]
    W32(c.esp + 0x30u, c.esp);  // 001E3146 mov [esp+0x30], esp
    Push(c, c.edx);  // 001E314A push edx
    W32(c.eax, c.esi);  // 001E314B mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001E3152);  // 001E314D call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001E3152 add esp, 0x14
    c.ecx = c.esp + 0x70u;  // 001E3155 lea ecx, [esp+0x70]
    CallAt(c, 0x0011D640, 0x001E315E);  // 001E3159 call 0x0011D640
    Push(c, c.esi);  // 001E315E push esi
    c.eax = c.esp + 0x30u;  // 001E315F lea eax, [esp+0x30]
    Push(c, c.eax);  // 001E3163 push eax
    CallAt(c, R32(0x922BA0u), 0x001E316A);  // 001E3164 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001E316A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 001E316C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.ecx);  // 001E3174 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 001E3178 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 001E317B mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 001E317F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 001E3182 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001E3186 push ecx
    c.edx = c.esp + 0x2Cu;  // 001E3187 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001E318B push edx
    W32(c.esp + 0x50u, c.eax);  // 001E318C mov [esp+0x50], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001E3190 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001E3196 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001E319C movss [esp+0x38], xmm0
    CallAt(c, R32(0x922290u), 0x001E31A8);  // 001E31A2 call [0x00922290]
    c.eax = R32(c.esp + 0x30u);  // 001E31A8 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x7FA488u));  // 001E31AC movss xmm0, dword ptr [0x007FA488]
    c.ecx = R32(c.esp + 0x34u);  // 001E31B4 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 001E31B8 mov edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 001E31BC mov [esp+0x3C], eax
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 001E31C0 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001E31C6 mulss xmm1, xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 001E31CA movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.ecx);  // 001E31D0 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 001E31D4 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001E31DA mulss xmm1, xmm0
    W32(c.esp + 0x44u, c.edx);  // 001E31DE mov [esp+0x44], edx
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 001E31E2 movss [esp+0x40], xmm1
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 001E31E8 movss xmm1, dword ptr [esp+0x44]
    c.esp = c.esp + 0x10u;  // 001E31EE add esp, 0x10
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001E31F1 mulss xmm1, xmm0
    Push(c, 0x0u);  // 001E31F5 push 0x00
    c.ecx = c.esp + 0x18u;  // 001E31F7 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 001E31FB movss [esp+0x38], xmm1
    CallAt(c, 0x0011D5D0, 0x001E3206);  // 001E3201 call 0x0011D5D0
    Push(c, 0x0u);  // 001E3206 push 0x00
    c.ecx = c.esp + 0x14u;  // 001E3208 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, 0x1u);  // 001E320C mov dword ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D5D0, 0x001E3219);  // 001E3214 call 0x0011D5D0
    Push(c, c.esi);  // 001E3219 push esi
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 001E321A mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x922D30u), 0x001E3225);  // 001E321F call [0x00922D30]
    c.esp = c.esp + 0x4u;  // 001E3225 add esp, 0x04
    if (c.eax == 0x33C678u) goto loc_001E3244;  // 001E322D jz 0x001E3244
    if (c.eax == 0x371A54u) goto loc_001E3244;  // 001E3234 jz 0x001E3244
    if (c.eax != 0x8D298057u) goto loc_001E3260;  // 001E323B jnz 0x001E3260
    Push(c, 0x826F20u);  // 001E323D push 0x826F20
    goto loc_001E3249;  // 001E3242 jmp 0x001E3249
loc_001E3244:
    Push(c, 0x826F0Cu);  // 001E3244 push 0x826F0C
loc_001E3249:
    c.ecx = c.esp + 0x18u;  // 001E3249 lea ecx, [esp+0x18]
    CallAt(c, 0x0011DD20, 0x001E3252);  // 001E324D call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 001E3252 lea ecx, [esp+0x10]
    Push(c, 0x826F00u);  // 001E3256 push 0x826F00
    CallAt(c, 0x0011DD20, 0x001E3260);  // 001E325B call 0x0011DD20
loc_001E3260:
    Push(c, c.esi);  // 001E3260 push esi
    CallAt(c, 0x0011DB20, 0x001E3266);  // 001E3261 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001E3266 add esp, 0x04
    if (c.eax == 0) {  // 001E326B jnz 0x001E3272
        c.eax = 0x922E94u;  // 001E326D mov eax, 0x922E94
    }
    Push(c, 0x142A3D9Eu);  // 001E3272 push 0x142A3D9E
    c.ecx = c.eax;  // 001E3277 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001E327E);  // 001E3279 call 0x00458DA0
    Push(c, c.eax);  // 001E327E push eax
    CallAt(c, R32(0x922494u), 0x001E3285);  // 001E327F call [0x00922494]
    c.edi = c.eax;  // 001E3285 mov edi, eax
    c.eax = c.esp + 0x54u;  // 001E3287 lea eax, [esp+0x54]
    Push(c, c.esi);  // 001E328B push esi
    Push(c, c.eax);  // 001E328C push eax
    CallAt(c, R32(0x922B20u), 0x001E3293);  // 001E328D call [0x00922B20]
    c.ecx = R32(c.eax);  // 001E3293 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001E3295 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E3298 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 001E329B mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 001E329F movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x38u);  // 001E32A5 addss xmm2, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 001E32AB add esp, 0x0C
    W32(c.esp + 0x24u, c.edx);  // 001E32AE mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 001E32B2 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x30u);  // 001E32B8 addss xmm1, [esp+0x30]
    W32(c.esp + 0x28u, c.eax);  // 001E32BE mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001E32C2 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x34u);  // 001E32C8 addss xmm0, [esp+0x34]
    Push(c, 0x839E8Cu);  // 001E32CE push 0x839E8C
    c.ecx = c.esp + 0x20u;  // 001E32D3 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 001E32D7 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 001E32DD movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001E32E3 movss [esp+0x50], xmm0
    CallAt(c, 0x0011EB50, 0x001E32EE);  // 001E32E9 call 0x0011EB50
    Push(c, c.edi);  // 001E32EE push edi
    c.ecx = c.esp + 0x3Cu;  // 001E32EF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001E32F3 push ecx
    c.edx = c.esp + 0x1Cu;  // 001E32F4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E32F8 push edx
    c.eax = c.esp + 0x50u;  // 001E32F9 lea eax, [esp+0x50]
    Push(c, c.eax);  // 001E32FD push eax
    c.ecx = c.esp + 0x2Cu;  // 001E32FE lea ecx, [esp+0x2C]
    SetLow8(c.ebx, 0x3u);  // 001E3302 mov bl, 0x03
    Push(c, c.ecx);  // 001E3304 push ecx
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 001E3305 mov byte ptr [esp+0x78], bl
    CallAt(c, R32(0x922304u), 0x001E330F);  // 001E3309 call [0x00922304]
    c.edx = c.esp + 0x64u;  // 001E330F lea edx, [esp+0x64]
    Push(c, c.esi);  // 001E3313 push esi
    Push(c, c.edx);  // 001E3314 push edx
    c.edi = c.eax;  // 001E3315 mov edi, eax
    CallAt(c, R32(0x922BA0u), 0x001E331D);  // 001E3317 call [0x00922BA0]
    c.edx = R32(c.eax);  // 001E331D mov edx, [eax]
    c.esp = c.esp + 0x10u;  // 001E331F add esp, 0x10
    c.ecx = c.esp;  // 001E3322 mov ecx, esp
    W32(c.ecx, c.edx);  // 001E3324 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 001E3326 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E3329 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 001E332C mov [ecx+0x04], edx
    Push(c, c.edi);  // 001E332F push edi
    W32(c.ecx + 0x8u, c.eax);  // 001E3330 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x001E3339);  // 001E3333 call [0x00922BA4]
    Push(c, 0xAD76F051u);  // 001E3339 push 0xAD76F051
    Push(c, c.edi);  // 001E333E push edi
    CallAt(c, R32(0x922584u), 0x001E3345);  // 001E333F call [0x00922584]
    Push(c, 0x0u);  // 001E3345 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 001E3347 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001E334B push ecx
    Push(c, c.edi);  // 001E334C push edi
    CallAt(c, R32(0x922548u), 0x001E3353);  // 001E334D call [0x00922548]
    Push(c, c.esi);  // 001E3353 push esi
    CallAt(c, R32(0x922C58u), 0x001E335A);  // 001E3354 call [0x00922C58]
    x87_push(c, double(F(0x922EACu)));  // 001E335A fld [0x00922EAC]
    c.esp = c.esp + 0x28u;  // 001E3360 add esp, 0x28
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001E3363 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001E3365 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001E3367 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 001E3369 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001E336D jnp 0x001E3389
        Push(c, c.esi);  // 001E336F push esi
        CallAt(c, R32(0x922C58u), 0x001E3376);  // 001E3370 call [0x00922C58]
        FstpF(c, c.esp + 0x74u);  // 001E3376 fstp [esp+0x74]
        c.edx = R32(c.esp + 0x74u);  // 001E337A mov edx, [esp+0x74]
        Push(c, c.edx);  // 001E337E push edx
        Push(c, c.edi);  // 001E337F push edi
        CallAt(c, R32(0x9225A4u), 0x001E3386);  // 001E3380 call [0x009225A4]
        c.esp = c.esp + 0xCu;  // 001E3386 add esp, 0x0C
    }
    Push(c, c.esi);  // 001E3389 push esi
    CallAt(c, R32(0x922D30u), 0x001E3390);  // 001E338A call [0x00922D30]
    Push(c, c.eax);  // 001E3390 push eax
    c.eax = c.esp + 0x20u;  // 001E3391 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E3395 push eax
    CallAt(c, 0x0011F960, 0x001E339B);  // 001E3396 call 0x0011F960
    c.esp = c.esp + 0xCu;  // 001E339B add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 001E339E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001E33A2 push ecx
    c.edx = c.esp + 0x70u;  // 001E33A3 lea edx, [esp+0x70]
    Push(c, c.edx);  // 001E33A7 push edx
    Push(c, c.ecx);  // 001E33A8 push ecx
    c.eax = c.esp;  // 001E33A9 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 001E33AB mov [esp+0x7C], esp
    Push(c, 0x1B8B50u);  // 001E33AF push 0x1B8B50
    Push(c, 0x0u);  // 001E33B4 push 0x00
    Push(c, 0x0u);  // 001E33B6 push 0x00
    Push(c, 0x0u);  // 001E33B8 push 0x00
    Push(c, 0x0u);  // 001E33BA push 0x00
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 001E33BC mov byte ptr [esp+0x84], 0x04
    W32(c.eax, c.edi);  // 001E33C4 mov [eax], edi
    CallAt(c, 0x0017AFA0, 0x001E33CB);  // 001E33C6 call 0x0017AFA0
    Push(c, c.esi);  // 001E33CB push esi
    CallAt(c, R32(0x922D38u), 0x001E33D2);  // 001E33CC call [0x00922D38]
    Push(c, c.eax);  // 001E33D2 push eax
    Push(c, c.esi);  // 001E33D3 push esi
    CallAt(c, R32(0x922D34u), 0x001E33DA);  // 001E33D4 call [0x00922D34]
    Push(c, c.edi);  // 001E33DA push edi
    Push(c, c.esi);  // 001E33DB push esi
    CallAt(c, R32(0x92272Cu), 0x001E33E2);  // 001E33DC call [0x0092272C]
    c.esp = c.esp + 0x34u;  // 001E33E2 add esp, 0x34
    c.ecx = c.esp + 0x18u;  // 001E33E5 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 001E33E9 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011D640, 0x001E33F2);  // 001E33ED call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 001E33F2 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 001E33F6 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x001E3400);  // 001E33FB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 001E3400 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 001E3404 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x001E340E);  // 001E3409 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001E340E lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.ebp);  // 001E3412 mov [esp+0x64], ebp
    CallAt(c, 0x0011D640, 0x001E341B);  // 001E3416 call 0x0011D640
    c.ecx = R32(c.esp + 0x5Cu);  // 001E341B mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 001E341F pop edi
    c.esi = Pop(c);  // 001E3420 pop esi
    c.ebp = Pop(c);  // 001E3421 pop ebp
    W32(c.fs_base, c.ecx);  // 001E3422 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E3429 pop ebx
    c.esp = c.esp + 0x58u;  // 001E342A add esp, 0x58
    return Ret(c);  // 001E342D ret
}

// BroScr_GetClosestFromArray (001A8A90): (a place, an array of entities, entities to leave out, a largest distance) the live entity of the array nearest to the place that is not in the second array
void BroScr_GetClosestFromArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 001A8A90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001A8A96 push 0xFFFFFFFF
    Push(c, 0x3706F0u);  // 001A8A98 push 0x3706F0
    Push(c, c.eax);  // 001A8A9D push eax
    W32(c.fs_base, c.esp);  // 001A8A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 001A8AA5 sub esp, 0x38
    Push(c, c.ebp);  // 001A8AA8 push ebp
    Push(c, c.esi);  // 001A8AA9 push esi
    c.esi = R32(c.esp + 0x60u);  // 001A8AAA mov esi, [esp+0x60]
    c.eax = R32(c.esi + 0x4u);  // 001A8AAE mov eax, [esi+0x04]
    c.ebp = 0u;  // 001A8AB1 xor ebp, ebp
    if (c.eax == c.ebp) {  // 001A8AB5 jnz 0x001A8AD4
        c.eax = R32(c.esp + 0x50u);  // 001A8AB7 mov eax, [esp+0x50]
        c.ecx = R32(0x922E84u);  // 001A8ABB mov ecx, [0x00922E84]
        c.esi = Pop(c);  // 001A8AC1 pop esi
        W32(c.eax, c.ecx);  // 001A8AC2 mov [eax], ecx
        c.ebp = Pop(c);  // 001A8AC4 pop ebp
        c.ecx = R32(c.esp + 0x38u);  // 001A8AC5 mov ecx, [esp+0x38]
        W32(c.fs_base, c.ecx);  // 001A8AC9 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x44u;  // 001A8AD0 add esp, 0x44
        return Ret(c);  // 001A8AD3 ret
    }
    Push(c, c.ebx);  // 001A8AD4 push ebx
    c.ecx = 0u;  // 001A8AD5 xor ecx, ecx
    Push(c, c.edi);  // 001A8AD7 push edi
    W32(c.esp + 0x24u, c.ecx);  // 001A8AD8 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.ebp);  // 001A8ADC mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 001A8AE0 mov [esp+0x2C], ebp
    c.eax = R32(c.esp + 0x6Cu);  // 001A8AE4 mov eax, [esp+0x6C]
    c.eax = R32(c.eax + 0x4u);  // 001A8AE8 mov eax, [eax+0x04]
    c.edx = R32(0x922EC0u);  // 001A8AEB mov edx, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 001A8AF1 movss xmm0, dword ptr [0x00922EAC]
    c.edi = 0u;  // 001A8AF9 xor edi, edi
    ua = c.eax; ub = c.ebp;
    c.eax = R32(c.esi + 0x8u);  // 001A8AFD mov eax, [esi+0x08]
    W32(c.esp + 0x50u, c.ebp);  // 001A8B00 mov [esp+0x50], ebp
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 001A8B04 movss [esp+0x68], xmm0
    W32(c.esp + 0x10u, c.edx);  // 001A8B0A mov [esp+0x10], edx
    if (ua == ub) goto loc_001A8D28;  // 001A8B0E jz 0x001A8D28
    c.edx = 0u;  // 001A8B14 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001A8B18 setnle dl
    c.eax = c.edx;  // 001A8B1B mov eax, edx
    if (c.eax == c.ebp) goto loc_001A8B51;  // 001A8B1F jz 0x001A8B51
loc_001A8B21:
    if (c.edi >= R32(c.esp + 0x2Cu)) {  // 001A8B25 jb 0x001A8B3C
        c.eax = c.edi + 0x1u;  // 001A8B27 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 001A8B2A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001A8B2D push ecx
        Push(c, c.eax);  // 001A8B2E push eax
        c.ecx = c.esp + 0x2Cu;  // 001A8B2F lea ecx, [esp+0x2C]
        CallAt(c, 0x0017BAA0, 0x001A8B38);  // 001A8B33 call 0x0017BAA0
        c.ecx = R32(c.esp + 0x24u);  // 001A8B38 mov ecx, [esp+0x24]
    }
    W8(c.ecx + c.edi * 1, uint8_t(0x0u));  // 001A8B3C mov byte ptr [ecx+edi*1], 0x00
    c.eax = R32(c.esi + 0x8u);  // 001A8B40 mov eax, [esi+0x08]
    c.edx = 0u;  // 001A8B43 xor edx, edx
    c.edi = c.edi + 1u;  // 001A8B45 inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A8B48 setl dl
    c.eax = c.edx;  // 001A8B4B mov eax, edx
    if (c.eax != c.ebp) goto loc_001A8B21;  // 001A8B4F jnz 0x001A8B21
loc_001A8B51:
    c.eax = R32(c.esi + 0x8u);  // 001A8B51 mov eax, [esi+0x08]
    c.ecx = 0u;  // 001A8B54 xor ecx, ecx
    c.edi = 0u;  // 001A8B56 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001A8B5A setnle cl
    c.eax = c.ecx;  // 001A8B5D mov eax, ecx
    if (c.eax == c.ebp) goto loc_001A8C14;  // 001A8B61 jz 0x001A8C14
loc_001A8B67:
    c.edx = R32(c.esp + 0x6Cu);  // 001A8B67 mov edx, [esp+0x6C]
    c.eax = R32(c.edx + 0x8u);  // 001A8B6B mov eax, [edx+0x08]
    c.ecx = 0u;  // 001A8B6E xor ecx, ecx
    c.ebp = 0u;  // 001A8B70 xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A8B74 setnle cl
    if (c.ecx == 0) goto loc_001A8BFF;  // 001A8B79 jz 0x001A8BFF
loc_001A8B80:
    if (c.ebp < c.eax) {  // 001A8B82 jnb 0x001A8B8F
        c.eax = R32(c.esp + 0x6Cu);  // 001A8B84 mov eax, [esp+0x6C]
        c.ecx = R32(c.eax);  // 001A8B88 mov ecx, [eax]
        c.ebx = c.ecx + c.ebp * 4;  // 001A8B8A lea ebx, [ecx+ebp*4]
        goto loc_001A8BA7;  // 001A8B8D jmp 0x001A8BA7
    }
    c.ebx = R32(c.esp + 0x6Cu);  // 001A8B8F mov ebx, [esp+0x6C]
    c.eax = c.ebp + 0x1u;  // 001A8B93 lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 001A8B96 lea edx, [eax+0x03]
    Push(c, c.edx);  // 001A8B99 push edx
    Push(c, c.eax);  // 001A8B9A push eax
    c.ecx = c.ebx;  // 001A8B9B mov ecx, ebx
    CallAt(c, 0x00015A90, 0x001A8BA2);  // 001A8B9D call 0x00015A90
    c.eax = R32(c.ebx);  // 001A8BA2 mov eax, [ebx]
    c.ebx = c.eax + c.ebp * 4;  // 001A8BA4 lea ebx, [eax+ebp*4]
loc_001A8BA7:
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001A8BAA jb 0x001A8BBB
        c.ecx = c.edi + 0x4u;  // 001A8BAC lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 001A8BAF push ecx
        c.edx = c.edi + 0x1u;  // 001A8BB0 lea edx, [edi+0x01]
        Push(c, c.edx);  // 001A8BB3 push edx
        c.ecx = c.esi;  // 001A8BB4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A8BBB);  // 001A8BB6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A8BBB mov eax, [esi]
    c.ecx = c.edi * 4;  // 001A8BBD lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 001A8BC4 add eax, ecx
    c.eax = R32(c.eax);  // 001A8BC6 mov eax, [eax]
    if (c.eax == R32(c.ebx)) {  // 001A8BCA jnz 0x001A8BEC
        if (c.edi >= R32(c.esp + 0x2Cu)) {  // 001A8BD0 jb 0x001A8BE3
            c.ecx = c.edi + 0x4u;  // 001A8BD2 lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 001A8BD5 push ecx
            c.edx = c.edi + 0x1u;  // 001A8BD6 lea edx, [edi+0x01]
            Push(c, c.edx);  // 001A8BD9 push edx
            c.ecx = c.esp + 0x2Cu;  // 001A8BDA lea ecx, [esp+0x2C]
            CallAt(c, 0x0017BAA0, 0x001A8BE3);  // 001A8BDE call 0x0017BAA0
        }
        c.eax = R32(c.esp + 0x24u);  // 001A8BE3 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 001A8BE7 add eax, edi
        W8(c.eax, uint8_t(0x1u));  // 001A8BE9 mov byte ptr [eax], 0x01
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 001A8BEC mov ecx, [esp+0x6C]
    c.eax = R32(c.ecx + 0x8u);  // 001A8BF0 mov eax, [ecx+0x08]
    c.ebp = c.ebp + 1u;  // 001A8BF3 inc ebp
    c.ecx = 0u;  // 001A8BF4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 001A8BF8 setl cl
    if (c.ecx != 0) goto loc_001A8B80;  // 001A8BFD jnz 0x001A8B80
loc_001A8BFF:
    c.eax = R32(c.esi + 0x8u);  // 001A8BFF mov eax, [esi+0x08]
    c.edx = 0u;  // 001A8C02 xor edx, edx
    c.edi = c.edi + 1u;  // 001A8C04 inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A8C07 setl dl
    c.eax = c.edx;  // 001A8C0A mov eax, edx
    if (c.eax != 0) goto loc_001A8B67;  // 001A8C0E jnz 0x001A8B67
loc_001A8C14:
    c.eax = R32(c.esi + 0x8u);  // 001A8C14 mov eax, [esi+0x08]
    c.ecx = 0u;  // 001A8C17 xor ecx, ecx
    SetLow8(c.ebx, 0u);  // 001A8C19 xor bl, bl
    c.edi = 0u;  // 001A8C1B xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A8C1F setnle cl
    c.eax = c.ecx;  // 001A8C22 mov eax, ecx
    if (c.eax == 0) goto loc_001A8D03;  // 001A8C26 jz 0x001A8D03
    c.esp = c.esp;  // 001A8C2C lea esp, [esp]
loc_001A8C30:
    if (c.edi >= R32(c.esp + 0x2Cu)) {  // 001A8C34 jb 0x001A8C47
        c.eax = c.edi + 0x4u;  // 001A8C36 lea eax, [edi+0x04]
        Push(c, c.eax);  // 001A8C39 push eax
        c.ecx = c.edi + 0x1u;  // 001A8C3A lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 001A8C3D push ecx
        c.ecx = c.esp + 0x2Cu;  // 001A8C3E lea ecx, [esp+0x2C]
        CallAt(c, 0x0017BAA0, 0x001A8C47);  // 001A8C42 call 0x0017BAA0
    }
    c.edx = R32(c.esp + 0x24u);  // 001A8C47 mov edx, [esp+0x24]
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.edi * 1)));  // 001A8C4B mov cl, byte ptr [edx+edi*1]
    ua = (c.ecx & 0xFF);
    c.eax = c.edx + c.edi * 1;  // 001A8C50 lea eax, [edx+edi*1]
    if (ua != 0) goto loc_001A8CE6;  // 001A8C53 jnz 0x001A8CE6
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001A8C5C jb 0x001A8C6D
        c.eax = c.edi + 0x4u;  // 001A8C5E lea eax, [edi+0x04]
        Push(c, c.eax);  // 001A8C61 push eax
        c.ecx = c.edi + 0x1u;  // 001A8C62 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 001A8C65 push ecx
        c.ecx = c.esi;  // 001A8C66 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A8C6D);  // 001A8C68 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A8C6D mov eax, [esi]
    c.ebp = c.edi * 4;  // 001A8C6F lea ebp, [edi*4]
    c.eax = c.eax + c.ebp;  // 001A8C76 add eax, ebp
    c.eax = R32(c.eax);  // 001A8C78 mov eax, [eax]
    Push(c, c.eax);  // 001A8C7A push eax
    CallAt(c, R32(0x922210u), 0x001A8C81);  // 001A8C7B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001A8C81 add esp, 0x04
    if (c.eax == 0) goto loc_001A8CE6;  // 001A8C86 jz 0x001A8CE6
    ua = c.edi; ub = R32(c.esi + 0x8u);
    SetLow8(c.ebx, 0x1u);  // 001A8C8B mov bl, 0x01
    if (ua >= ub) {  // 001A8C8D jb 0x001A8C9E
        c.edx = c.edi + 0x4u;  // 001A8C8F lea edx, [edi+0x04]
        Push(c, c.edx);  // 001A8C92 push edx
        c.eax = c.edi + 0x1u;  // 001A8C93 lea eax, [edi+0x01]
        Push(c, c.eax);  // 001A8C96 push eax
        c.ecx = c.esi;  // 001A8C97 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A8C9E);  // 001A8C99 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A8C9E mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 001A8CA0 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 001A8CA3 add eax, ebp
    Push(c, c.ecx);  // 001A8CA5 push ecx
    c.edx = c.esp + 0x40u;  // 001A8CA6 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001A8CAA push edx
    CallAt(c, R32(0x922B20u), 0x001A8CB1);  // 001A8CAB call [0x00922B20]
    c.ecx = R32(c.eax);  // 001A8CB1 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 001A8CB3 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 001A8CB7 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 001A8CBA mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 001A8CBE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 001A8CC1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 001A8CC5 push ecx
    c.edx = c.esp + 0x68u;  // 001A8CC6 lea edx, [esp+0x68]
    Push(c, c.edx);  // 001A8CCA push edx
    W32(c.esp + 0x48u, c.eax);  // 001A8CCB mov [esp+0x48], eax
    CallAt(c, R32(0x922268u), 0x001A8CD5);  // 001A8CCF call [0x00922268]
    c.eax = R32(c.esi + 0x8u);  // 001A8CD5 mov eax, [esi+0x08]
    FstpF(c, c.esp + 0x78u);  // 001A8CD8 fstp [esp+0x78]
    W32(c.esp + 0x20u, c.edi);  // 001A8CDC mov [esp+0x20], edi
    c.esp = c.esp + 0x10u;  // 001A8CE0 add esp, 0x10
    c.edi = c.eax + 0x1u;  // 001A8CE3 lea edi, [eax+0x01]
loc_001A8CE6:
    c.eax = R32(c.esi + 0x8u);  // 001A8CE6 mov eax, [esi+0x08]
    c.ecx = 0u;  // 001A8CE9 xor ecx, ecx
    c.edi = c.edi + 1u;  // 001A8CEB inc edi
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A8CEE setl cl
    c.eax = c.ecx;  // 001A8CF1 mov eax, ecx
    if (c.eax != 0) goto loc_001A8C30;  // 001A8CF5 jnz 0x001A8C30
    if ((c.ebx & 0xFF) != 0) goto loc_001A8DCA;  // 001A8CFD jnz 0x001A8DCA
loc_001A8D03:
    c.eax = R32(c.esp + 0x24u);  // 001A8D03 mov eax, [esp+0x24]
    ua = c.eax;
    c.esi = R32(c.esp + 0x58u);  // 001A8D09 mov esi, [esp+0x58]
    c.edx = R32(0x922E84u);  // 001A8D0D mov edx, [0x00922E84]
    W32(c.esi, c.edx);  // 001A8D13 mov [esi], edx
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 001A8D15 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua == 0) goto loc_001A8FA5;  // 001A8D1D jz 0x001A8FA5
    goto loc_001A8F9C;  // 001A8D23 jmp 0x001A8F9C
loc_001A8D28:
    c.ecx = 0u;  // 001A8D28 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001A8D2C setnle cl
    if (c.ecx == c.ebp) goto loc_001A8DCA;  // 001A8D31 jz 0x001A8DCA
loc_001A8D37:
    if (c.edi >= c.eax) {  // 001A8D39 jb 0x001A8D4A
        c.edx = c.edi + 0x4u;  // 001A8D3B lea edx, [edi+0x04]
        Push(c, c.edx);  // 001A8D3E push edx
        c.eax = c.edi + 0x1u;  // 001A8D3F lea eax, [edi+0x01]
        Push(c, c.eax);  // 001A8D42 push eax
        c.ecx = c.esi;  // 001A8D43 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A8D4A);  // 001A8D45 call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 001A8D4A mov ecx, [esi]
    c.edx = R32(c.ecx + c.edi * 4);  // 001A8D4C mov edx, [ecx+edi*4]
    c.eax = c.ecx + c.edi * 4;  // 001A8D4F lea eax, [ecx+edi*4]
    Push(c, c.edx);  // 001A8D52 push edx
    CallAt(c, R32(0x922214u), 0x001A8D59);  // 001A8D53 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A8D59 add esp, 0x04
    if (c.eax != 0) {  // 001A8D5E jz 0x001A8DB7
        c.eax = R32(c.esi + 0x8u);  // 001A8D60 mov eax, [esi+0x08]
        if (int32_t(c.eax) == 0) {  // 001A8D65 jnbe 0x001A8D72
            Push(c, 0x4u);  // 001A8D67 push 0x04
            Push(c, 0x1u);  // 001A8D69 push 0x01
            c.ecx = c.esi;  // 001A8D6B mov ecx, esi
            CallAt(c, 0x00015A90, 0x001A8D72);  // 001A8D6D call 0x00015A90
        }
        c.eax = R32(c.esi);  // 001A8D72 mov eax, [esi]
        c.eax = R32(c.eax);  // 001A8D74 mov eax, [eax]
        Push(c, c.eax);  // 001A8D76 push eax
        c.ecx = c.esp + 0x40u;  // 001A8D77 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 001A8D7B push ecx
        CallAt(c, R32(0x922B20u), 0x001A8D82);  // 001A8D7C call [0x00922B20]
        c.edx = R32(c.eax);  // 001A8D82 mov edx, [eax]
        W32(c.esp + 0x38u, c.edx);  // 001A8D84 mov [esp+0x38], edx
        c.ecx = R32(c.eax + 0x4u);  // 001A8D88 mov ecx, [eax+0x04]
        W32(c.esp + 0x3Cu, c.ecx);  // 001A8D8B mov [esp+0x3C], ecx
        c.edx = R32(c.eax + 0x8u);  // 001A8D8F mov edx, [eax+0x08]
        c.eax = c.esp + 0x38u;  // 001A8D92 lea eax, [esp+0x38]
        Push(c, c.eax);  // 001A8D96 push eax
        c.ecx = c.esp + 0x68u;  // 001A8D97 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 001A8D9B push ecx
        W32(c.esp + 0x48u, c.edx);  // 001A8D9C mov [esp+0x48], edx
        CallAt(c, R32(0x922268u), 0x001A8DA6);  // 001A8DA0 call [0x00922268]
        c.eax = R32(c.esi + 0x8u);  // 001A8DA6 mov eax, [esi+0x08]
        FstpF(c, c.esp + 0x78u);  // 001A8DA9 fstp [esp+0x78]
        W32(c.esp + 0x20u, c.edi);  // 001A8DAD mov [esp+0x20], edi
        c.esp = c.esp + 0x10u;  // 001A8DB1 add esp, 0x10
        c.edi = c.eax + 0x1u;  // 001A8DB4 lea edi, [eax+0x01]
    }
    c.eax = R32(c.esi + 0x8u);  // 001A8DB7 mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 001A8DBA inc edi
    c.ecx = 0u;  // 001A8DBB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A8DBF setl cl
    if (c.ecx != 0) goto loc_001A8D37;  // 001A8DC4 jnz 0x001A8D37
loc_001A8DCA:
    c.eax = R32(c.esi + 0x8u);  // 001A8DCA mov eax, [esi+0x08]
    c.ecx = 0u;  // 001A8DCD xor ecx, ecx
    c.ebp = 0u;  // 001A8DCF xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A8DD3 setnle cl
    if (c.ecx == 0) goto loc_001A8F51;  // 001A8DD8 jz 0x001A8F51
    c.edi = c.edi;  // 001A8DDE mov edi, edi
loc_001A8DE0:
    if (c.ebp >= c.eax) {  // 001A8DE2 jb 0x001A8DF3
        c.edx = c.ebp + 0x4u;  // 001A8DE4 lea edx, [ebp+0x04]
        Push(c, c.edx);  // 001A8DE7 push edx
        c.eax = c.ebp + 0x1u;  // 001A8DE8 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 001A8DEB push eax
        c.ecx = c.esi;  // 001A8DEC mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A8DF3);  // 001A8DEE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A8DF3 mov eax, [esi]
    c.ecx = c.ebp * 4;  // 001A8DF5 lea ecx, [ebp*4]
    c.eax = c.eax + c.ecx;  // 001A8DFC add eax, ecx
    c.ecx = R32(c.eax);  // 001A8DFE mov ecx, [eax]
    Push(c, c.ecx);  // 001A8E00 push ecx
    CallAt(c, R32(0x922214u), 0x001A8E07);  // 001A8E01 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A8E07 add esp, 0x04
    if (c.eax == 0) goto loc_001A8F3E;  // 001A8E0C jz 0x001A8F3E
    c.eax = R32(c.esp + 0x6Cu);  // 001A8E12 mov eax, [esp+0x6C]
    c.ecx = R32(c.eax + 0x4u);  // 001A8E16 mov ecx, [eax+0x04]
    ua = c.ecx;
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 001A8E1B mov byte ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_001A8EA6;  // 001A8E20 jz 0x001A8EA6
    c.eax = R32(c.eax + 0x8u);  // 001A8E26 mov eax, [eax+0x08]
    c.ecx = 0u;  // 001A8E29 xor ecx, ecx
    c.edi = 0u;  // 001A8E2B xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A8E2F setnle cl
    if (c.ecx == 0) goto loc_001A8EA6;  // 001A8E34 jz 0x001A8EA6
loc_001A8E36:
    if (c.edi < c.eax) {  // 001A8E38 jnb 0x001A8E45
        c.edx = R32(c.esp + 0x6Cu);  // 001A8E3A mov edx, [esp+0x6C]
        c.eax = R32(c.edx);  // 001A8E3E mov eax, [edx]
        c.ebx = c.eax + c.edi * 4;  // 001A8E40 lea ebx, [eax+edi*4]
        goto loc_001A8E5D;  // 001A8E43 jmp 0x001A8E5D
    }
    c.ebx = R32(c.esp + 0x6Cu);  // 001A8E45 mov ebx, [esp+0x6C]
    c.eax = c.edi + 0x1u;  // 001A8E49 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 001A8E4C lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001A8E4F push ecx
    Push(c, c.eax);  // 001A8E50 push eax
    c.ecx = c.ebx;  // 001A8E51 mov ecx, ebx
    CallAt(c, 0x00015A90, 0x001A8E58);  // 001A8E53 call 0x00015A90
    c.edx = R32(c.ebx);  // 001A8E58 mov edx, [ebx]
    c.ebx = c.edx + c.edi * 4;  // 001A8E5A lea ebx, [edx+edi*4]
loc_001A8E5D:
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001A8E60 jb 0x001A8E71
        c.eax = c.ebp + 0x4u;  // 001A8E62 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 001A8E65 push eax
        c.ecx = c.ebp + 0x1u;  // 001A8E66 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 001A8E69 push ecx
        c.ecx = c.esi;  // 001A8E6A mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A8E71);  // 001A8E6C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A8E71 mov eax, [esi]
    c.ecx = c.ebp * 4;  // 001A8E73 lea ecx, [ebp*4]
    c.eax = c.eax + c.ecx;  // 001A8E7A add eax, ecx
    c.eax = R32(c.eax);  // 001A8E7C mov eax, [eax]
    if (c.eax == R32(c.ebx)) {  // 001A8E80 jnz 0x001A8E87
        W8(c.esp + 0x14u, uint8_t(0x1u));  // 001A8E82 mov byte ptr [esp+0x14], 0x01
    }
    c.edx = R32(c.esp + 0x6Cu);  // 001A8E87 mov edx, [esp+0x6C]
    c.eax = R32(c.edx + 0x8u);  // 001A8E8B mov eax, [edx+0x08]
    c.edi = c.edi + 1u;  // 001A8E8E inc edi
    c.ecx = 0u;  // 001A8E8F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A8E93 setl cl
    if (c.ecx != 0) goto loc_001A8E36;  // 001A8E98 jnz 0x001A8E36
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 001A8E9A mov al, byte ptr [esp+0x14]
    if ((c.eax & 0xFF) != 0) goto loc_001A8F3E;  // 001A8EA0 jnz 0x001A8F3E
loc_001A8EA6:
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001A8EA9 jb 0x001A8EBA
        c.eax = c.ebp + 0x4u;  // 001A8EAB lea eax, [ebp+0x04]
        Push(c, c.eax);  // 001A8EAE push eax
        c.ecx = c.ebp + 0x1u;  // 001A8EAF lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 001A8EB2 push ecx
        c.ecx = c.esi;  // 001A8EB3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A8EBA);  // 001A8EB5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A8EBA mov eax, [esi]
    c.ecx = c.ebp * 4;  // 001A8EBC lea ecx, [ebp*4]
    c.edx = R32(c.eax + c.ecx * 1);  // 001A8EC3 mov edx, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 001A8EC6 add eax, ecx
    Push(c, c.edx);  // 001A8EC8 push edx
    c.eax = c.esp + 0x40u;  // 001A8EC9 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001A8ECD push eax
    CallAt(c, R32(0x922B20u), 0x001A8ED4);  // 001A8ECE call [0x00922B20]
    c.ecx = R32(c.eax);  // 001A8ED4 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 001A8ED6 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 001A8EDA mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 001A8EDD mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 001A8EE1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 001A8EE4 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 001A8EE8 push ecx
    c.edx = c.esp + 0x68u;  // 001A8EE9 lea edx, [esp+0x68]
    Push(c, c.edx);  // 001A8EED push edx
    W32(c.esp + 0x48u, c.eax);  // 001A8EEE mov [esp+0x48], eax
    CallAt(c, R32(0x922268u), 0x001A8EF8);  // 001A8EF2 call [0x00922268]
    c.eax = R32(c.esp + 0x78u);  // 001A8EF8 mov eax, [esp+0x78]
    FstpF(c, c.esp + 0x28u);  // 001A8EFC fstp [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 001A8F00 mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 001A8F04 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001A8F08 movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 001A8F0E add esp, 0x10
    W32(c.esp + 0x20u, c.ecx);  // 001A8F11 mov [esp+0x20], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 001A8F1A jbe 0x001A8F23
        c.eax = 0x1u;  // 001A8F1C mov eax, 0x01
        goto loc_001A8F25;  // 001A8F21 jmp 0x001A8F25
    }
    c.eax = 0u;  // 001A8F23 xor eax, eax
loc_001A8F25:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001A8F25 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001A8F30 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001A8F3E;  // 001A8F34 jnp 0x001A8F3E
    W32(c.esp + 0x68u, c.ecx);  // 001A8F36 mov [esp+0x68], ecx
    W32(c.esp + 0x10u, c.ebp);  // 001A8F3A mov [esp+0x10], ebp
loc_001A8F3E:
    c.eax = R32(c.esi + 0x8u);  // 001A8F3E mov eax, [esi+0x08]
    c.ebp = c.ebp + 1u;  // 001A8F41 inc ebp
    c.ecx = 0u;  // 001A8F42 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 001A8F46 setl cl
    if (c.ecx != 0) goto loc_001A8DE0;  // 001A8F4B jnz 0x001A8DE0
loc_001A8F51:
    c.edi = R32(c.esp + 0x10u);  // 001A8F51 mov edi, [esp+0x10]
    if (c.edi != R32(0x922EC0u)) {  // 001A8F5B jz 0x001A8F81
        if (c.edi >= R32(c.esi + 0x8u)) {  // 001A8F60 jb 0x001A8F71
            c.edx = c.edi + 0x4u;  // 001A8F62 lea edx, [edi+0x04]
            Push(c, c.edx);  // 001A8F65 push edx
            c.eax = c.edi + 0x1u;  // 001A8F66 lea eax, [edi+0x01]
            Push(c, c.eax);  // 001A8F69 push eax
            c.ecx = c.esi;  // 001A8F6A mov ecx, esi
            CallAt(c, 0x00015A90, 0x001A8F71);  // 001A8F6C call 0x00015A90
        }
        c.ecx = R32(c.esi);  // 001A8F71 mov ecx, [esi]
        c.edx = R32(c.ecx + c.edi * 4);  // 001A8F73 mov edx, [ecx+edi*4]
        c.esi = R32(c.esp + 0x58u);  // 001A8F76 mov esi, [esp+0x58]
        c.eax = c.ecx + c.edi * 4;  // 001A8F7A lea eax, [ecx+edi*4]
        W32(c.esi, c.edx);  // 001A8F7D mov [esi], edx
        goto loc_001A8F8C;  // 001A8F7F jmp 0x001A8F8C
    }
    c.esi = R32(c.esp + 0x58u);  // 001A8F81 mov esi, [esp+0x58]
    c.eax = R32(0x922E84u);  // 001A8F85 mov eax, [0x00922E84]
    W32(c.esi, c.eax);  // 001A8F8A mov [esi], eax
loc_001A8F8C:
    c.eax = R32(c.esp + 0x24u);  // 001A8F8C mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 001A8F92 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua == 0) goto loc_001A8FA5;  // 001A8F9A jz 0x001A8FA5
loc_001A8F9C:
    Push(c, c.eax);  // 001A8F9C push eax
    CallAt(c, 0x002F5E10, 0x001A8FA2);  // 001A8F9D call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001A8FA2 add esp, 0x04
loc_001A8FA5:
    c.ecx = R32(c.esp + 0x48u);  // 001A8FA5 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 001A8FA9 pop edi
    c.ebx = Pop(c);  // 001A8FAA pop ebx
    c.eax = c.esi;  // 001A8FAB mov eax, esi
    c.esi = Pop(c);  // 001A8FAD pop esi
    c.ebp = Pop(c);  // 001A8FAE pop ebp
    W32(c.fs_base, c.ecx);  // 001A8FAF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x44u;  // 001A8FB6 add esp, 0x44
    return Ret(c);  // 001A8FB9 ret
}

// BroScr_TriggeredSpawnerThink (00199BC0): (a spawner, its trigger) script thread: waits for 'enable' and for the player at the trigger, spawns the actor (forced when script_stalingradspawn), waits for its death and the delay, and again while the spawner has any left
void BroScr_TriggeredSpawnerThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x922EF8u);  // 00199BC0 mov eax, [0x00922EF8]
    c.eax = R32(c.eax + 0x188u);  // 00199BC5 mov eax, [eax+0x188]
    c.ecx = R32(0x922EC0u);  // 00199BCB mov ecx, [0x00922EC0]
    c.esp = c.esp - 0x44u;  // 00199BD1 sub esp, 0x44
    ua = c.eax; ub = c.ecx;
    Push(c, c.ebx);  // 00199BD6 push ebx
    Push(c, c.ebp);  // 00199BD7 push ebp
    Push(c, c.esi);  // 00199BD8 push esi
    Push(c, c.edi);  // 00199BD9 push edi
    c.edi = R32(c.esp + 0x58u);  // 00199BDA mov edi, [esp+0x58]
    if (ua == ub) goto loc_00199C0A;  // 00199BDE jz 0x00199C0A
    if (c.eax == 0) goto loc_00199C0A;  // 00199BE2 jz 0x00199C0A
    c.ecx = c.esp + 0x3Cu;  // 00199BE4 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 00199BE8 push edi
    Push(c, c.ecx);  // 00199BE9 push ecx
    CallAt(c, R32(0x922B20u), 0x00199BF0);  // 00199BEA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00199BF0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00199BF2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00199BF5 mov eax, [eax+0x08]
    Push(c, c.eax);  // 00199BF8 push eax
    Push(c, c.edx);  // 00199BF9 push edx
    Push(c, c.ecx);  // 00199BFA push ecx
    CallAt(c, R32(0x92249Cu), 0x00199C01);  // 00199BFB call [0x0092249C]
    c.esp = c.esp + 0x14u;  // 00199C01 add esp, 0x14
    W32(c.esp + 0x14u, c.eax);  // 00199C04 mov [esp+0x14], eax
    goto loc_00199C12;  // 00199C08 jmp 0x00199C12
loc_00199C0A:
    W32(c.esp + 0x14u, 0x0u);  // 00199C0A mov dword ptr [esp+0x14], 0x00
loc_00199C12:
    Push(c, c.ecx);  // 00199C12 push ecx
    W32(c.esp + 0x5Cu, c.esp);  // 00199C13 mov [esp+0x5C], esp
    c.eax = c.esp;  // 00199C17 mov eax, esp
    c.edx = c.esp + 0x5Cu;  // 00199C19 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00199C1D push edx
    W32(c.eax, c.edi);  // 00199C1E mov [eax], edi
    CallAt(c, 0x0018E900, 0x00199C25);  // 00199C20 call 0x0018E900
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00199C25 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00199C27 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0019A144;  // 00199C2C jnz 0x0019A144
    Push(c, c.edi);  // 00199C32 push edi
    CallAt(c, 0x0011DB20, 0x00199C38);  // 00199C33 call 0x0011DB20
    c.esi = c.eax;  // 00199C38 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00199C3A add esp, 0x04
    if (c.esi == 0) {  // 00199C3F jnz 0x00199C46
        c.esi = 0x922E94u;  // 00199C41 mov esi, 0x922E94
    }
    Push(c, 0xFBAC8485u);  // 00199C46 push 0xFBAC8485
    c.ecx = c.esi;  // 00199C4B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00199C52);  // 00199C4D call 0x0011DB70
    if (c.eax == 0) {  // 00199C54 jnz 0x00199C68
        c.eax = R32(0x922EC0u);  // 00199C56 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00199C5B push eax
        Push(c, 0xFBAC8485u);  // 00199C5C push 0xFBAC8485
        c.ecx = c.esi;  // 00199C61 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00199C68);  // 00199C63 call 0x0011EA10
    }
    Push(c, c.edi);  // 00199C68 push edi
    W32(c.eax, 0x1u);  // 00199C69 mov dword ptr [eax], 0x01
    CallAt(c, R32(0x922B30u), 0x00199C75);  // 00199C6F call [0x00922B30]
    c.ecx = R32(0x922EC0u);  // 00199C75 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00199C7B add esp, 0x04
    if (c.eax != c.ecx) {  // 00199C80 jz 0x00199C8C
        Push(c, c.edi);  // 00199C82 push edi
        CallAt(c, R32(0x922B30u), 0x00199C89);  // 00199C83 call [0x00922B30]
        c.esp = c.esp + 0x4u;  // 00199C89 add esp, 0x04
    }
    c.xmm[0] = X86Xmm{};  // 00199C8C xorps xmm0, xmm0
    Push(c, c.ecx);  // 00199C8F push ecx
    c.eax = c.esp;  // 00199C90 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00199C92 mov [esp+0x5C], esp
    W32(c.eax, c.edi);  // 00199C96 mov [eax], edi
    c.eax = c.esp + 0x5Cu;  // 00199C98 lea eax, [esp+0x5C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00199C9C movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00199CA2 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 00199CAA push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00199CAB movss [esp+0x20], xmm0
    CallAt(c, 0x00195BD0, 0x00199CB6);  // 00199CB1 call 0x00195BD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00199CB6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00199CB8 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00199CBD jz 0x00199CD6
        Push(c, c.ecx);  // 00199CBF push ecx
        c.eax = c.esp;  // 00199CC0 mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 00199CC2 mov [esp+0x5C], esp
        W32(c.eax, c.edi);  // 00199CC6 mov [eax], edi
        CallAt(c, 0x00195B80, 0x00199CCD);  // 00199CC8 call 0x00195B80
        c.ecx = R32(c.eax);  // 00199CCD mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 00199CCF add esp, 0x04
        W32(c.esp + 0x18u, c.ecx);  // 00199CD2 mov [esp+0x18], ecx
    }
    c.ebp = R32(c.esp + 0x5Cu);  // 00199CD6 mov ebp, [esp+0x5C]
    Push(c, c.ebp);  // 00199CDA push ebp
    CallAt(c, R32(0x922214u), 0x00199CE1);  // 00199CDB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00199CE1 add esp, 0x04
    if (c.eax == 0) goto loc_00199D0B;  // 00199CE6 jz 0x00199D0B
    Push(c, c.ecx);  // 00199CE8 push ecx
    W32(c.esp + 0x5Cu, c.esp);  // 00199CE9 mov [esp+0x5C], esp
    c.eax = c.esp;  // 00199CED mov eax, esp
    c.edx = c.esp + 0x5Cu;  // 00199CEF lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00199CF3 push edx
    W32(c.eax, c.ebp);  // 00199CF4 mov [eax], ebp
    CallAt(c, 0x00194D80, 0x00199CFB);  // 00199CF6 call 0x00194D80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00199CFB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00199CFD add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00199D0B;  // 00199D02 jz 0x00199D0B
    c.ebx = 0x1u;  // 00199D04 mov ebx, 0x01
    goto loc_00199D0D;  // 00199D09 jmp 0x00199D0D
loc_00199D0B:
    c.ebx = 0u;  // 00199D0B xor ebx, ebx
loc_00199D0D:
    Push(c, c.edi);  // 00199D0D push edi
    CallAt(c, R32(0x922B88u), 0x00199D14);  // 00199D0E call [0x00922B88]
    c.ecx = 0u;  // 00199D14 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00199D16 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00199D1B setnle cl
    c.eax = c.ecx;  // 00199D1E mov eax, ecx
    if (c.eax == 0) goto loc_0019A144;  // 00199D22 jz 0x0019A144
loc_00199D28:
    Push(c, c.edi);  // 00199D28 push edi
    CallAt(c, 0x0011DB20, 0x00199D2E);  // 00199D29 call 0x0011DB20
    c.esi = c.eax;  // 00199D2E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00199D30 add esp, 0x04
    if (c.esi == 0) {  // 00199D35 jnz 0x00199D3C
        c.esi = 0x922E94u;  // 00199D37 mov esi, 0x922E94
    }
    Push(c, 0x70B8A34u);  // 00199D3C push 0x70B8A34
    c.ecx = c.esi;  // 00199D41 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00199D48);  // 00199D43 call 0x0011DB70
    if (c.eax == 0) {  // 00199D4A jnz 0x00199D5E
        c.eax = R32(0x922EC0u);  // 00199D4C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00199D51 push eax
        Push(c, 0x70B8A34u);  // 00199D52 push 0x70B8A34
        c.ecx = c.esi;  // 00199D57 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00199D5E);  // 00199D59 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 00199D61 jnz 0x00199DB3
        c.eax = 0xCCD105E5u;  // 00199D63 mov eax, 0xCCD105E5
        Push(c, c.eax);  // 00199D68 push eax
        Push(c, c.ecx);  // 00199D69 push ecx
        c.eax = c.esp;  // 00199D6A mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 00199D6C mov [esp+0x40], esp
        W32(c.eax, c.edi);  // 00199D70 mov [eax], edi
        CallAt(c, 0x0011E570, 0x00199D77);  // 00199D72 call 0x0011E570
        Push(c, c.edi);  // 00199D77 push edi
        CallAt(c, 0x0011DB20, 0x00199D7D);  // 00199D78 call 0x0011DB20
        c.esi = c.eax;  // 00199D7D mov esi, eax
        c.esp = c.esp + 0xCu;  // 00199D7F add esp, 0x0C
        if (c.esi == 0) {  // 00199D84 jnz 0x00199D8B
            c.esi = 0x922E94u;  // 00199D86 mov esi, 0x922E94
        }
        Push(c, 0x70B8A34u);  // 00199D8B push 0x70B8A34
        c.ecx = c.esi;  // 00199D90 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00199D97);  // 00199D92 call 0x0011DB70
        if (c.eax == 0) {  // 00199D99 jnz 0x00199DAD
            c.eax = R32(0x922EC0u);  // 00199D9B mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00199DA0 push eax
            Push(c, 0x70B8A34u);  // 00199DA1 push 0x70B8A34
            c.ecx = c.esi;  // 00199DA6 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00199DAD);  // 00199DA8 call 0x0011EA10
        }
        W32(c.eax, 0x1u);  // 00199DAD mov dword ptr [eax], 0x01
    }
    if (c.ebx == 0) goto loc_00199DDB;  // 00199DB5 jz 0x00199DDB
loc_00199DB7:
    c.edx = R32(0x9236DCu);  // 00199DB7 mov edx, [0x009236DC]
    Push(c, c.ebp);  // 00199DBD push ebp
    Push(c, c.edx);  // 00199DBE push edx
    CallAt(c, R32(0x922530u), 0x00199DC5);  // 00199DBF call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00199DC5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00199DDB;  // 00199DCA jnz 0x00199DDB
    Push(c, 0x3F000000u);  // 00199DCC push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00199DD6);  // 00199DD1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00199DD6 add esp, 0x04
    goto loc_00199DB7;  // 00199DD9 jmp 0x00199DB7
loc_00199DDB:
    Push(c, c.edi);  // 00199DDB push edi
    CallAt(c, 0x0011DB20, 0x00199DE1);  // 00199DDC call 0x0011DB20
    c.esi = c.eax;  // 00199DE1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00199DE3 add esp, 0x04
    if (c.esi == 0) {  // 00199DE8 jnz 0x00199DEF
        c.esi = 0x922E94u;  // 00199DEA mov esi, 0x922E94
    }
    Push(c, 0x70B8A34u);  // 00199DEF push 0x70B8A34
    c.ecx = c.esi;  // 00199DF4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00199DFB);  // 00199DF6 call 0x0011DB70
    if (c.eax == 0) {  // 00199DFD jnz 0x00199E11
        c.eax = R32(0x922EC0u);  // 00199DFF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00199E04 push eax
        Push(c, 0x70B8A34u);  // 00199E05 push 0x70B8A34
        c.ecx = c.esi;  // 00199E0A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00199E11);  // 00199E0C call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_00199D28;  // 00199E14 jz 0x00199D28
    Push(c, c.ecx);  // 00199E1A push ecx
    c.eax = c.esp;  // 00199E1B mov eax, esp
    W32(c.eax, c.edi);  // 00199E1D mov [eax], edi
    c.eax = c.esp + 0x5Cu;  // 00199E1F lea eax, [esp+0x5C]
    W32(c.esp + 0x3Cu, c.esp);  // 00199E23 mov [esp+0x3C], esp
    Push(c, c.eax);  // 00199E27 push eax
    CallAt(c, 0x00193280, 0x00199E2D);  // 00199E28 call 0x00193280
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00199E2D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00199E2F add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00199E34 jz 0x00199E8A
        Push(c, c.edi);  // 00199E36 push edi
        CallAt(c, 0x0011DB20, 0x00199E3C);  // 00199E37 call 0x0011DB20
        c.esi = c.eax;  // 00199E3C mov esi, eax
        c.esp = c.esp + 0x4u;  // 00199E3E add esp, 0x04
        if (c.esi == 0) {  // 00199E43 jnz 0x00199E4A
            c.esi = 0x922E94u;  // 00199E45 mov esi, 0x922E94
        }
        Push(c, 0x6E62EEDDu);  // 00199E4A push 0x6E62EEDD
        c.ecx = c.esi;  // 00199E4F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00199E56);  // 00199E51 call 0x0011DB70
        if (c.eax == 0) {  // 00199E58 jnz 0x00199E79
            LoadSS(c, 0, R32(0x922EACu));  // 00199E5A movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00199E62 movss [esp+0x20], xmm0
            c.ecx = R32(c.esp + 0x20u);  // 00199E68 mov ecx, [esp+0x20]
            Push(c, c.ecx);  // 00199E6C push ecx
            Push(c, 0x6E62EEDDu);  // 00199E6D push 0x6E62EEDD
            c.ecx = c.esi;  // 00199E72 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00199E79);  // 00199E74 call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 00199E79 mov edx, [eax]
        c.eax = c.edx;  // 00199E7B mov eax, edx
        Push(c, c.eax);  // 00199E7D push eax
        W32(c.esp + 0x28u, c.edx);  // 00199E7E mov [esp+0x28], edx
        CallAt(c, 0x0011E4F0, 0x00199E87);  // 00199E82 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00199E87 add esp, 0x04
    }
    Push(c, c.edi);  // 00199E8A push edi
    CallAt(c, R32(0x922214u), 0x00199E91);  // 00199E8B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00199E91 add esp, 0x04
    if (c.eax == 0) goto loc_00199F13;  // 00199E96 jz 0x00199F13
    Push(c, c.edi);  // 00199E98 push edi
    CallAt(c, 0x0011DB20, 0x00199E9E);  // 00199E99 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00199E9E add esp, 0x04
    if (c.eax == 0) goto loc_00199F13;  // 00199EA3 jz 0x00199F13
    Push(c, 0x2D62A20u);  // 00199EA5 push 0x2D62A20
    c.ecx = c.eax;  // 00199EAA mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00199EB1);  // 00199EAC call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00199EB3 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00199EB9 jz 0x00199EBF
        c.eax = R32(c.eax);  // 00199EBB mov eax, [eax]
        goto loc_00199EC1;  // 00199EBD jmp 0x00199EC1
    }
    c.eax = c.ecx;  // 00199EBF mov eax, ecx
loc_00199EC1:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00199EC3 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_00199F13;  // 00199EC8 jz 0x00199F13
    Push(c, c.edi);  // 00199ECA push edi
    CallAt(c, 0x0011DB20, 0x00199ED0);  // 00199ECB call 0x0011DB20
    c.esi = c.eax;  // 00199ED0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00199ED2 add esp, 0x04
    if (c.esi == 0) {  // 00199ED7 jnz 0x00199EDE
        c.esi = 0x922E94u;  // 00199ED9 mov esi, 0x922E94
    }
    Push(c, 0x2D62A20u);  // 00199EDE push 0x2D62A20
    c.ecx = c.esi;  // 00199EE3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00199EEA);  // 00199EE5 call 0x0011DB70
    if (c.eax == 0) {  // 00199EEC jnz 0x00199F00
        c.eax = R32(0x922EC0u);  // 00199EEE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00199EF3 push eax
        Push(c, 0x2D62A20u);  // 00199EF4 push 0x2D62A20
        c.ecx = c.esi;  // 00199EF9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00199F00);  // 00199EFB call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_00199F13;  // 00199F03 jz 0x00199F13
    c.ecx = R32(c.esp + 0x14u);  // 00199F05 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 00199F09 push ecx
    Push(c, c.edi);  // 00199F0A push edi
    CallAt(c, R32(0x922520u), 0x00199F11);  // 00199F0B call [0x00922520]
    goto loc_00199F1F;  // 00199F11 jmp 0x00199F1F
loc_00199F13:
    c.edx = R32(c.esp + 0x14u);  // 00199F13 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00199F17 push edx
    Push(c, c.edi);  // 00199F18 push edi
    CallAt(c, R32(0x922518u), 0x00199F1F);  // 00199F19 call [0x00922518]
loc_00199F1F:
    c.esi = c.eax;  // 00199F1F mov esi, eax
    c.esp = c.esp + 0x8u;  // 00199F21 add esp, 0x08
    Push(c, c.esi);  // 00199F24 push esi
    CallAt(c, R32(0x922214u), 0x00199F2B);  // 00199F25 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00199F2B add esp, 0x04
    if (c.eax == 0) goto loc_0019A125;  // 00199F30 jz 0x0019A125
    Push(c, 0x831F60u);  // 00199F36 push 0x831F60
    Push(c, c.ecx);  // 00199F3B push ecx
    c.eax = c.esp;  // 00199F3C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00199F3E mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00199F42 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00199F49);  // 00199F44 call 0x0011E750
    Push(c, c.esi);  // 00199F49 push esi
    CallAt(c, R32(0x922214u), 0x00199F50);  // 00199F4A call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00199F50 add esp, 0x0C
    if (c.eax != 0) {  // 00199F55 jz 0x00199F84
        c.eax = c.esp + 0x48u;  // 00199F57 lea eax, [esp+0x48]
        Push(c, c.esi);  // 00199F5B push esi
        Push(c, c.eax);  // 00199F5C push eax
        CallAt(c, R32(0x922B20u), 0x00199F63);  // 00199F5D call [0x00922B20]
        c.edx = R32(c.eax);  // 00199F63 mov edx, [eax]
        Push(c, c.ecx);  // 00199F65 push ecx
        c.ecx = c.esp;  // 00199F66 mov ecx, esp
        W32(c.ecx, c.edx);  // 00199F68 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 00199F6A mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00199F6D mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 00199F70 mov [ecx+0x04], edx
        Push(c, c.ecx);  // 00199F73 push ecx
        W32(c.ecx + 0x8u, c.eax);  // 00199F74 mov [ecx+0x08], eax
        c.ecx = c.esp;  // 00199F77 mov ecx, esp
        W32(c.esp + 0x48u, c.esp);  // 00199F79 mov [esp+0x48], esp
        Push(c, 0x825D34u);  // 00199F7D push 0x825D34
        goto loc_00199FBE;  // 00199F82 jmp 0x00199FBE
    }
    c.xmm[0] = X86Xmm{};  // 00199F84 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 00199F87 sub esp, 0x0C
    c.ecx = c.esp;  // 00199F8A mov ecx, esp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00199F8C movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 00199F92 mov edx, [esp+0x48]
    W32(c.ecx, c.edx);  // 00199F96 mov [ecx], edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00199F98 movss [esp+0x4C], xmm0
    c.eax = R32(c.esp + 0x4Cu);  // 00199F9E mov eax, [esp+0x4C]
    W32(c.ecx + 0x4u, c.eax);  // 00199FA2 mov [ecx+0x04], eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00199FA5 movss [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x50u);  // 00199FAB mov edx, [esp+0x50]
    Push(c, c.ecx);  // 00199FAF push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00199FB0 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 00199FB3 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00199FB5 mov [esp+0x48], esp
    Push(c, 0x825D2Cu);  // 00199FB9 push 0x825D2C
loc_00199FBE:
    CallAt(c, 0x0011EB50, 0x00199FC3);  // 00199FBE call 0x0011EB50
    Push(c, c.ecx);  // 00199FC3 push ecx
    c.eax = c.esp;  // 00199FC4 mov eax, esp
    W32(c.eax, c.edi);  // 00199FC6 mov [eax], edi
    W32(c.esp + 0x4Cu, c.esp);  // 00199FC8 mov [esp+0x4C], esp
    CallAt(c, 0x0018BF00, 0x00199FD1);  // 00199FCC call 0x0018BF00
    c.esp = c.esp + 0x14u;  // 00199FD1 add esp, 0x14
    Push(c, c.ecx);  // 00199FD4 push ecx
    c.eax = c.esp;  // 00199FD5 mov eax, esp
    W32(c.eax, c.edi);  // 00199FD7 mov [eax], edi
    c.eax = c.esp + 0x15u;  // 00199FD9 lea eax, [esp+0x15]
    W32(c.esp + 0x3Cu, c.esp);  // 00199FDD mov [esp+0x3C], esp
    Push(c, c.eax);  // 00199FE1 push eax
    CallAt(c, 0x00190EC0, 0x00199FE7);  // 00199FE2 call 0x00190EC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00199FE7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00199FE9 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00199FEE jz 0x0019A03B
        Push(c, c.edi);  // 00199FF0 push edi
        CallAt(c, 0x0011DB20, 0x00199FF6);  // 00199FF1 call 0x0011DB20
        c.esi = c.eax;  // 00199FF6 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00199FF8 add esp, 0x04
        if (c.esi == 0) {  // 00199FFD jnz 0x0019A004
            c.esi = 0x922E94u;  // 00199FFF mov esi, 0x922E94
        }
        Push(c, 0x807116C4u);  // 0019A004 push 0x807116C4
        c.ecx = c.esi;  // 0019A009 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019A010);  // 0019A00B call 0x0011DB70
        if (c.eax == 0) {  // 0019A012 jnz 0x0019A033
            LoadSS(c, 0, R32(0x922EACu));  // 0019A014 movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0019A01C movss [esp+0x28], xmm0
            c.ecx = R32(c.esp + 0x28u);  // 0019A022 mov ecx, [esp+0x28]
            Push(c, c.ecx);  // 0019A026 push ecx
            Push(c, 0x807116C4u);  // 0019A027 push 0x807116C4
            c.ecx = c.esi;  // 0019A02C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019A033);  // 0019A02E call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 0019A033 mov edx, [eax]
        Push(c, c.edx);  // 0019A035 push edx
        goto loc_0019A0F3;  // 0019A036 jmp 0x0019A0F3
    }
    Push(c, c.ecx);  // 0019A03B push ecx
    c.eax = c.esp;  // 0019A03C mov eax, esp
    W32(c.eax, c.edi);  // 0019A03E mov [eax], edi
    c.eax = c.esp + 0x16u;  // 0019A040 lea eax, [esp+0x16]
    W32(c.esp + 0x3Cu, c.esp);  // 0019A044 mov [esp+0x3C], esp
    Push(c, c.eax);  // 0019A048 push eax
    CallAt(c, 0x00190540, 0x0019A04E);  // 0019A049 call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0019A04E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0019A050 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0019A0DF;  // 0019A055 jz 0x0019A0DF
    Push(c, c.ecx);  // 0019A05B push ecx
    c.eax = c.esp;  // 0019A05C mov eax, esp
    c.ecx = c.esp + 0x17u;  // 0019A05E lea ecx, [esp+0x17]
    W32(c.esp + 0x3Cu, c.esp);  // 0019A062 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0019A066 push ecx
    W32(c.eax, c.edi);  // 0019A067 mov [eax], edi
    CallAt(c, 0x0018FB60, 0x0019A06E);  // 0019A069 call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0019A06E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0019A070 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0019A0DF;  // 0019A075 jz 0x0019A0DF
    Push(c, c.ecx);  // 0019A077 push ecx
    c.eax = c.esp;  // 0019A078 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0019A07A mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0019A07E mov [eax], edi
    CallAt(c, 0x0018FB10, 0x0019A085);  // 0019A080 call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 0019A085 movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 0019A089 mov eax, esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0019A08B movss [esp+0x30], xmm0
    W32(c.esp + 0x3Cu, c.esp);  // 0019A091 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0019A095 mov [eax], edi
    CallAt(c, 0x001904F0, 0x0019A09C);  // 0019A097 call 0x001904F0
    LoadSS(c, 0, R32(c.eax));  // 0019A09C movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 0019A0A0 mov eax, esp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0019A0A2 movss [esp+0x34], xmm0
    W32(c.esp + 0x3Cu, c.esp);  // 0019A0A8 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0019A0AC mov [eax], edi
    CallAt(c, 0x001904F0, 0x0019A0B3);  // 0019A0AE call 0x001904F0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0019A0B3 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 0019A0B9 subss xmm0, [esp+0x34]
    c.esi = c.eax;  // 0019A0BF mov esi, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0019A0C1 movss [esp], xmm0
    CallAt(c, R32(0x922230u), 0x0019A0CC);  // 0019A0C6 call [0x00922230]
    c.edx = R32(c.esi);  // 0019A0CC mov edx, [esi]
    W32(c.esp + 0x38u, c.edx);  // 0019A0CE mov [esp+0x38], edx
    x87_push(c, double(F(c.esp + 0x38u)));  // 0019A0D2 fld [esp+0x38]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0019A0D6 fadd st0, st1
    FstpF(c, c.esp);  // 0019A0D8 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0019A0DB fstp st0
    goto loc_0019A0F3;  // 0019A0DD jmp 0x0019A0F3
loc_0019A0DF:
    Push(c, 0x40800000u);  // 0019A0DF push 0x40800000
    CallAt(c, R32(0x922230u), 0x0019A0EA);  // 0019A0E4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0019A0EA fadd [0x0083ECE8]
    FstpF(c, c.esp);  // 0019A0F0 fstp [esp]
loc_0019A0F3:
    CallAt(c, 0x0011E4F0, 0x0019A0F8);  // 0019A0F3 call 0x0011E4F0
    c.esi = R32(c.esp + 0x20u);  // 0019A0F8 mov esi, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0019A0FC add esp, 0x04
    Push(c, c.esi);  // 0019A0FF push esi
    CallAt(c, 0x0011E4F0, 0x0019A105);  // 0019A100 call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 0019A105 mov eax, [esp+0x1C]
    W32(c.esp + 0x38u, c.eax);  // 0019A109 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0019A10D movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.esi);  // 0019A113 mov [esp+0x3C], esi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0019A117 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0019A11D movss [esp+0x20], xmm0
    goto loc_0019A12F;  // 0019A123 jmp 0x0019A12F
loc_0019A125:
    Push(c, 0x40000000u);  // 0019A125 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0019A12F);  // 0019A12A call 0x0011E4F0
loc_0019A12F:
    c.esp = c.esp + 0x4u;  // 0019A12F add esp, 0x04
    Push(c, c.edi);  // 0019A132 push edi
    CallAt(c, R32(0x922B88u), 0x0019A139);  // 0019A133 call [0x00922B88]
    c.esp = c.esp + 0x4u;  // 0019A139 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00199D28;  // 0019A13E jnle 0x00199D28
loc_0019A144:
    c.edi = Pop(c);  // 0019A144 pop edi
    c.esi = Pop(c);  // 0019A145 pop esi
    c.ebp = Pop(c);  // 0019A146 pop ebp
    c.ebx = Pop(c);  // 0019A147 pop ebx
    c.esp = c.esp + 0x44u;  // 0019A148 add esp, 0x44
    return Ret(c);  // 0019A14B ret
}

// BroScr_FriendlyWaveSpawn (001A6B10): the friendly wave loop: every 2 seconds, with fewer allies than wanted, one is spawned at a random spawner of the current wave, named <target>_spawned, and given his follow or MG42 orders
void BroScr_FriendlyWaveSpawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001A6B10 push 0xFFFFFFFF
    Push(c, 0x3704F2u);  // 001A6B12 push 0x3704F2
    c.eax = R32(c.fs_base);  // 001A6B17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A6B1D push eax
    W32(c.fs_base, c.esp);  // 001A6B1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 001A6B25 sub esp, 0x50
    Push(c, c.ebx);  // 001A6B28 push ebx
    Push(c, c.ebp);  // 001A6B29 push ebp
    c.ebp = 0u;  // 001A6B2A xor ebp, ebp
    Push(c, c.esi);  // 001A6B2C push esi
    Push(c, c.edi);  // 001A6B2D push edi
    W32(c.esp + 0x10u, c.ebp);  // 001A6B2E mov [esp+0x10], ebp
    W32(c.esp + 0x48u, c.ebp);  // 001A6B32 mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 001A6B36 mov [esp+0x4C], ebp
    W32(c.esp + 0x50u, c.ebp);  // 001A6B3A mov [esp+0x50], ebp
    W32(c.esp + 0x68u, c.ebp);  // 001A6B3E mov [esp+0x68], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 001A6B42 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 001A6B46 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 001A6B4A mov [esp+0x44], ebp
    c.eax = R32(0x922EF8u);  // 001A6B4E mov eax, [0x00922EF8]
    c.eax = R32(c.eax + 0x188u);  // 001A6B53 mov eax, [eax+0x188]
    ua = c.eax; ub = R32(0x922EC0u);
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 001A6B5F mov byte ptr [esp+0x68], 0x01
    if (ua == ub) goto loc_001A6B94;  // 001A6B64 jz 0x001A6B94
    if (c.eax == c.ebp) goto loc_001A6B94;  // 001A6B68 jz 0x001A6B94
    c.ecx = R32(c.esp + 0x70u);  // 001A6B6A mov ecx, [esp+0x70]
    Push(c, c.ecx);  // 001A6B6E push ecx
    c.edx = c.esp + 0x58u;  // 001A6B6F lea edx, [esp+0x58]
    Push(c, c.edx);  // 001A6B73 push edx
    CallAt(c, R32(0x922B20u), 0x001A6B7A);  // 001A6B74 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001A6B7A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001A6B7C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001A6B7F mov eax, [eax+0x08]
    Push(c, c.eax);  // 001A6B82 push eax
    Push(c, c.edx);  // 001A6B83 push edx
    Push(c, c.ecx);  // 001A6B84 push ecx
    CallAt(c, R32(0x92249Cu), 0x001A6B8B);  // 001A6B85 call [0x0092249C]
    c.esp = c.esp + 0x14u;  // 001A6B8B add esp, 0x14
    W32(c.esp + 0x18u, c.eax);  // 001A6B8E mov [esp+0x18], eax
    goto loc_001A6B98;  // 001A6B92 jmp 0x001A6B98
loc_001A6B94:
    W32(c.esp + 0x18u, c.ebp);  // 001A6B94 mov [esp+0x18], ebp
loc_001A6B98:
    c.eax = R32(0x922EF8u);  // 001A6B98 mov eax, [0x00922EF8]
    c.ecx = R32(0x922EC0u);  // 001A6B9D mov ecx, [0x00922EC0]
    if (R32(c.eax + 0x158u) != c.ecx) goto loc_001A6BC0;  // 001A6BA9 jnz 0x001A6BC0
    W32(c.eax + 0x158u, 0x7u);  // 001A6BAB mov dword ptr [eax+0x158], 0x07
    goto loc_001A6BC0;  // 001A6BB5 jmp 0x001A6BC0
loc_001A6BC0:
    c.edx = R32(0x922EF8u);  // 001A6BC0 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x1D0u);  // 001A6BC6 mov eax, [edx+0x1D0]
    Push(c, c.eax);  // 001A6BCC push eax
    CallAt(c, R32(0x922214u), 0x001A6BD3);  // 001A6BCD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A6BD3 add esp, 0x04
    if (c.eax == 0) goto loc_001A6C05;  // 001A6BD8 jz 0x001A6C05
    c.ecx = c.esp + 0x20u;  // 001A6BDA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001A6BDE push ecx
    c.ecx = R32(0x922EF8u);  // 001A6BDF mov ecx, [0x00922EF8]
    c.ecx = c.ecx + 0x1D0u;  // 001A6BE5 add ecx, 0x1D0
    CallAt(c, 0x00119E50, 0x001A6BF0);  // 001A6BEB call 0x00119E50
    c.edx = R32(c.esp + 0x10u);  // 001A6BF0 mov edx, [esp+0x10]
    c.ecx = R32(c.eax);  // 001A6BF4 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 001A6BF6 or edx, 0x01
    ua = c.ecx; ub = c.ebp;
    W32(c.esp + 0x10u, c.edx);  // 001A6BFB mov [esp+0x10], edx
    if (ua == ub) goto loc_001A6C05;  // 001A6BFF jz 0x001A6C05
    SetLow8(c.ebx, 0x1u);  // 001A6C01 mov bl, 0x01
    goto loc_001A6C07;  // 001A6C03 jmp 0x001A6C07
loc_001A6C05:
    SetLow8(c.ebx, 0u);  // 001A6C05 xor bl, bl
loc_001A6C07:
    if ((uint32_t(R8(c.esp + 0x10u)) & 0x1u) != 0) {  // 001A6C0C jz 0x001A6C22
        c.eax = R32(c.esp + 0x10u);  // 001A6C0E mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001A6C12 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x20u;  // 001A6C15 lea ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.eax);  // 001A6C19 mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x001A6C22);  // 001A6C1D call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001A6FBF;  // 001A6C24 jz 0x001A6FBF
    c.edx = R32(0x922EF8u);  // 001A6C2A mov edx, [0x00922EF8]
    Push(c, 0x832084u);  // 001A6C30 push 0x832084
    c.ecx = c.esp + 0x18u;  // 001A6C35 lea ecx, [esp+0x18]
    W32(c.edx + 0xF8u, c.ebp);  // 001A6C39 mov [edx+0xF8], ebp
    CallAt(c, 0x0011EB50, 0x001A6C44);  // 001A6C3F call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 001A6C44 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001A6C48 push eax
    c.ecx = c.esp + 0x4Cu;  // 001A6C49 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 001A6C4D push ecx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 001A6C4E mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9223D0u), 0x001A6C59);  // 001A6C53 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 001A6C59 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 001A6C5C lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 001A6C60 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x001A6C6A);  // 001A6C65 call 0x0011D640
    c.eax = R32(c.esp + 0x50u);  // 001A6C6A mov eax, [esp+0x50]
    c.ecx = 0u;  // 001A6C6E xor ecx, ecx
    c.edi = 0u;  // 001A6C70 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001A6C74 setnle cl
    if (c.ecx == c.ebp) goto loc_001A6CFC;  // 001A6C79 jz 0x001A6CFC
loc_001A6C80:
    if (c.edi >= c.eax) {  // 001A6C82 jb 0x001A6C95
        c.eax = c.edi + 0x1u;  // 001A6C84 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 001A6C87 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001A6C8A push ecx
        Push(c, c.eax);  // 001A6C8B push eax
        c.ecx = c.esp + 0x50u;  // 001A6C8C lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x001A6C95);  // 001A6C90 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x48u);  // 001A6C95 mov edx, [esp+0x48]
    c.eax = c.edx + c.edi * 4;  // 001A6C99 lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 001A6C9C mov eax, [eax]
    Push(c, c.eax);  // 001A6C9E push eax
    CallAt(c, 0x0011DB20, 0x001A6CA4);  // 001A6C9F call 0x0011DB20
    c.esi = c.eax;  // 001A6CA4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A6CA6 add esp, 0x04
    if (c.esi == c.ebp) {  // 001A6CAB jnz 0x001A6CB2
        c.esi = 0x922E94u;  // 001A6CAD mov esi, 0x922E94
    }
    Push(c, 0xED6F4CCCu);  // 001A6CB2 push 0xED6F4CCC
    c.ecx = c.esi;  // 001A6CB7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A6CBE);  // 001A6CB9 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001A6CC0 jnz 0x001A6CDC
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001A6CC2 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.eax & 0xFF)));  // 001A6CC7 mov byte ptr [esp+0x24], al
        c.ecx = R32(c.esp + 0x24u);  // 001A6CCB mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 001A6CCF push ecx
        Push(c, 0xED6F4CCCu);  // 001A6CD0 push 0xED6F4CCC
        c.ecx = c.esi;  // 001A6CD5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A6CDC);  // 001A6CD7 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 001A6CDF jz 0x001A6CEC
        c.eax = R32(0x922EF8u);  // 001A6CE1 mov eax, [0x00922EF8]
        W32(c.eax + 0xF8u, R32(c.eax + 0xF8u) + 1u);  // 001A6CE6 inc [eax+0xF8]
    }
    c.eax = R32(c.esp + 0x50u);  // 001A6CEC mov eax, [esp+0x50]
    c.edi = c.edi + 1u;  // 001A6CF0 inc edi
    c.ecx = 0u;  // 001A6CF1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001A6CF5 setl cl
    if (c.ecx != c.ebp) goto loc_001A6C80;  // 001A6CFA jnz 0x001A6C80
loc_001A6CFC:
    c.edx = R32(0x922EF8u);  // 001A6CFC mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x1D0u);  // 001A6D02 mov eax, [edx+0x1D0]
    Push(c, c.eax);  // 001A6D08 push eax
    CallAt(c, R32(0x922214u), 0x001A6D0F);  // 001A6D09 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A6D0F add esp, 0x04
    if (c.eax == 0) goto loc_001A6FBF;  // 001A6D14 jz 0x001A6FBF
    goto loc_001A6D20;  // 001A6D1A jmp 0x001A6D20
loc_001A6D1C:
    c.ebp = 0u;  // 001A6D1C xor ebp, ebp
    c.edi = c.edi;  // 001A6D1E mov edi, edi
loc_001A6D20:
    c.eax = R32(0x922EF8u);  // 001A6D20 mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x158u);  // 001A6D25 mov ecx, [eax+0x158]
    c.esi = R32(c.eax + 0xF8u);  // 001A6D2B mov esi, [eax+0xF8]
    c.edx = 0u;  // 001A6D31 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 001A6D35 setl dl
    c.ecx = c.edx;  // 001A6D38 mov ecx, edx
    if (c.ecx == c.ebp) goto loc_001A6FBF;  // 001A6D3C jz 0x001A6FBF
    c.ecx = c.esp + 0x28u;  // 001A6D42 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001A6D46 push ecx
    c.ecx = c.eax + 0x1D0u;  // 001A6D47 lea ecx, [eax+0x1D0]
    CallAt(c, 0x00119E50, 0x001A6D52);  // 001A6D4D call 0x00119E50
    Push(c, c.ebp);  // 001A6D52 push ebp
    c.edx = c.esp + 0x40u;  // 001A6D53 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001A6D57 push edx
    c.ecx = 0xD786B4Cu;  // 001A6D58 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 001A6D5D push ecx
    Push(c, c.eax);  // 001A6D5E push eax
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 001A6D5F mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011F5D0, 0x001A6D69);  // 001A6D64 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001A6D69 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 001A6D6C lea ecx, [esp+0x28]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 001A6D70 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x001A6D7A);  // 001A6D75 call 0x0011D640
    c.eax = R32(c.esp + 0x44u);  // 001A6D7A mov eax, [esp+0x44]
    Push(c, c.eax);  // 001A6D7E push eax
    CallAt(c, R32(0x92222Cu), 0x001A6D85);  // 001A6D7F call [0x0092222C]
    c.esi = c.eax;  // 001A6D85 mov esi, eax
    c.eax = R32(c.esp + 0x48u);  // 001A6D87 mov eax, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 001A6D8B add esp, 0x04
    if (c.esi >= c.eax) {  // 001A6D90 jb 0x001A6DA3
        c.edx = c.esi + 0x4u;  // 001A6D92 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A6D95 push edx
        c.eax = c.esi + 0x1u;  // 001A6D96 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A6D99 push eax
        c.ecx = c.esp + 0x44u;  // 001A6D9A lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x001A6DA3);  // 001A6D9E call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 001A6DA3 mov ecx, [esp+0x3C]
    c.ebp = c.esi * 4;  // 001A6DA7 lea ebp, [esi*4]
    c.edx = R32(c.ecx + c.ebp * 1);  // 001A6DAE mov edx, [ecx+ebp*1]
    c.eax = c.ecx + c.ebp * 1;  // 001A6DB1 lea eax, [ecx+ebp*1]
    Push(c, 0x1u);  // 001A6DB4 push 0x01
    Push(c, c.edx);  // 001A6DB6 push edx
    CallAt(c, R32(0x922B8Cu), 0x001A6DBD);  // 001A6DB7 call [0x00922B8C]
    c.eax = R32(c.esp + 0x4Cu);  // 001A6DBD mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 001A6DC1 add esp, 0x08
    if (c.esi >= c.eax) {  // 001A6DC6 jb 0x001A6DD9
        c.ecx = c.esi + 0x4u;  // 001A6DC8 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001A6DCB push ecx
        c.edx = c.esi + 0x1u;  // 001A6DCC lea edx, [esi+0x01]
        Push(c, c.edx);  // 001A6DCF push edx
        c.ecx = c.esp + 0x44u;  // 001A6DD0 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x001A6DD9);  // 001A6DD4 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x3Cu);  // 001A6DD9 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x18u);  // 001A6DDD mov ecx, [esp+0x18]
    c.eax = c.eax + c.ebp;  // 001A6DE1 add eax, ebp
    c.eax = R32(c.eax);  // 001A6DE3 mov eax, [eax]
    Push(c, c.ecx);  // 001A6DE5 push ecx
    Push(c, c.eax);  // 001A6DE6 push eax
    CallAt(c, R32(0x922518u), 0x001A6DED);  // 001A6DE7 call [0x00922518]
    c.edi = c.eax;  // 001A6DED mov edi, eax
    c.eax = R32(c.esp + 0x4Cu);  // 001A6DEF mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 001A6DF3 add esp, 0x08
    if (c.esi < c.eax) {  // 001A6DF8 jnb 0x001A6E03
        c.edx = R32(c.esp + 0x3Cu);  // 001A6DFA mov edx, [esp+0x3C]
        c.eax = c.edx + c.ebp * 1;  // 001A6DFE lea eax, [edx+ebp*1]
        goto loc_001A6E19;  // 001A6E01 jmp 0x001A6E19
    }
    c.eax = c.esi + 0x4u;  // 001A6E03 lea eax, [esi+0x04]
    Push(c, c.eax);  // 001A6E06 push eax
    c.esi = c.esi + 1u;  // 001A6E07 inc esi
    Push(c, c.esi);  // 001A6E08 push esi
    c.ecx = c.esp + 0x44u;  // 001A6E09 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x001A6E12);  // 001A6E0D call 0x00015A90
    c.ecx = R32(c.esp + 0x3Cu);  // 001A6E12 mov ecx, [esp+0x3C]
    c.eax = c.ecx + c.ebp * 1;  // 001A6E16 lea eax, [ecx+ebp*1]
loc_001A6E19:
    c.edx = R32(c.eax);  // 001A6E19 mov edx, [eax]
    Push(c, 0x0u);  // 001A6E1B push 0x00
    Push(c, c.edx);  // 001A6E1D push edx
    CallAt(c, R32(0x922B8Cu), 0x001A6E24);  // 001A6E1E call [0x00922B8C]
    Push(c, c.edi);  // 001A6E24 push edi
    CallAt(c, R32(0x922214u), 0x001A6E2B);  // 001A6E25 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001A6E2B add esp, 0x0C
    if (c.eax == 0) goto loc_001A6FBD;  // 001A6E30 jz 0x001A6FBD
    c.eax = R32(0x922EF8u);  // 001A6E36 mov eax, [0x00922EF8]
    W32(c.eax + 0xF8u, R32(c.eax + 0xF8u) + 1u);  // 001A6E3B inc [eax+0xF8]
    c.ecx = R32(0x922EF8u);  // 001A6E41 mov ecx, [0x00922EF8]
    c.eax = c.esp + 0x30u;  // 001A6E47 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001A6E4B push eax
    c.ecx = c.ecx + 0x1D0u;  // 001A6E4C add ecx, 0x1D0
    CallAt(c, 0x00119E50, 0x001A6E57);  // 001A6E52 call 0x00119E50
    Push(c, 0x814268u);  // 001A6E57 push 0x814268
    Push(c, c.eax);  // 001A6E5C push eax
    c.ecx = c.esp + 0x34u;  // 001A6E5D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 001A6E61 push ecx
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 001A6E62 mov byte ptr [esp+0x74], 0x04
    CallAt(c, 0x0011EEC0, 0x001A6E6C);  // 001A6E67 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 001A6E6C add esp, 0x08
    c.ecx = c.esp;  // 001A6E6F mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001A6E71 mov [esp+0x3C], esp
    Push(c, c.eax);  // 001A6E75 push eax
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 001A6E76 mov byte ptr [esp+0x70], 0x05
    CallAt(c, 0x0011D5E0, 0x001A6E80);  // 001A6E7B call 0x0011D5E0
    Push(c, c.edi);  // 001A6E80 push edi
    CallAt(c, R32(0x922B54u), 0x001A6E87);  // 001A6E81 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 001A6E87 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 001A6E8A lea ecx, [esp+0x2C]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 001A6E8E mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x001A6E98);  // 001A6E93 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 001A6E98 lea ecx, [esp+0x30]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 001A6E9C mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x001A6EA6);  // 001A6EA1 call 0x0011D640
    Push(c, c.edi);  // 001A6EA6 push edi
    CallAt(c, 0x0011DB20, 0x001A6EAC);  // 001A6EA7 call 0x0011DB20
    c.esi = c.eax;  // 001A6EAC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A6EAE add esp, 0x04
    if (c.esi == 0) {  // 001A6EB3 jnz 0x001A6EBA
        c.esi = 0x922E94u;  // 001A6EB5 mov esi, 0x922E94
    }
    Push(c, 0xED6F4CCCu);  // 001A6EBA push 0xED6F4CCC
    c.ecx = c.esi;  // 001A6EBF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A6EC6);  // 001A6EC1 call 0x0011DB70
    if (c.eax == 0) {  // 001A6EC8 jnz 0x001A6EE5
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001A6ECA mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x34u, uint8_t((c.edx & 0xFF)));  // 001A6ED0 mov byte ptr [esp+0x34], dl
        c.eax = R32(c.esp + 0x34u);  // 001A6ED4 mov eax, [esp+0x34]
        Push(c, c.eax);  // 001A6ED8 push eax
        Push(c, 0xED6F4CCCu);  // 001A6ED9 push 0xED6F4CCC
        c.ecx = c.esi;  // 001A6EDE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A6EE5);  // 001A6EE0 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 001A6EE5 mov byte ptr [eax], 0x01
    c.eax = R32(0x922EF8u);  // 001A6EE8 mov eax, [0x00922EF8]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x5Cu)));  // 001A6EED mov cl, byte ptr [eax+0x5C]
    if ((c.ecx & 0xFF) == 0) {  // 001A6EF2 jnz 0x001A6F42
        Push(c, 0x81351Cu);  // 001A6EF4 push 0x81351C
        c.ecx = c.esp + 0x20u;  // 001A6EF9 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x001A6F02);  // 001A6EFD call 0x0011EB50
        Push(c, c.ecx);  // 001A6F02 push ecx
        c.edx = c.esp + 0x20u;  // 001A6F03 lea edx, [esp+0x20]
        c.ecx = c.esp;  // 001A6F07 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001A6F09 mov [esp+0x3C], esp
        Push(c, c.edx);  // 001A6F0D push edx
        W8(c.esp + 0x70u, uint8_t(0x6u));  // 001A6F0E mov byte ptr [esp+0x70], 0x06
        CallAt(c, 0x0011D5E0, 0x001A6F18);  // 001A6F13 call 0x0011D5E0
        Push(c, c.edi);  // 001A6F18 push edi
        CallAt(c, R32(0x922C1Cu), 0x001A6F1F);  // 001A6F19 call [0x00922C1C]
        c.esp = c.esp + 0x8u;  // 001A6F1F add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 001A6F22 lea ecx, [esp+0x1C]
        W8(c.esp + 0x68u, uint8_t(0x1u));  // 001A6F26 mov byte ptr [esp+0x68], 0x01
        CallAt(c, 0x0011D640, 0x001A6F30);  // 001A6F2B call 0x0011D640
        c.eax = R32(0x9236DCu);  // 001A6F30 mov eax, [0x009236DC]
        Push(c, c.eax);  // 001A6F35 push eax
        Push(c, c.edi);  // 001A6F36 push edi
        CallAt(c, R32(0x92268Cu), 0x001A6F3D);  // 001A6F37 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 001A6F3D add esp, 0x08
        goto loc_001A6F80;  // 001A6F40 jmp 0x001A6F80
    }
    c.esi = R32(c.eax + 0x4u);  // 001A6F42 mov esi, [eax+0x04]
    c.ebp = R32(c.eax + 0x18Cu);  // 001A6F45 mov ebp, [eax+0x18C]
    Push(c, 0x10u);  // 001A6F4B push 0x10
    CallAt(c, R32(0x922928u), 0x001A6F53);  // 001A6F4D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001A6F53 add esp, 0x04
    if (c.eax != 0) {  // 001A6F58 jz 0x001A6F6B
        W32(c.eax, 0x7F4A28u);  // 001A6F5A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebp);  // 001A6F60 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 001A6F63 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 001A6F66 mov [eax+0x0C], edi
        goto loc_001A6F6D;  // 001A6F69 jmp 0x001A6F6D
    }
    c.eax = 0u;  // 001A6F6B xor eax, eax
loc_001A6F6D:
    Push(c, 0x0u);  // 001A6F6D push 0x00
    Push(c, c.eax);  // 001A6F6F push eax
    Push(c, c.esi);  // 001A6F70 push esi
    Push(c, 0x0u);  // 001A6F71 push 0x00
    Push(c, 0x0u);  // 001A6F73 push 0x00
    Push(c, 0x0u);  // 001A6F75 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001A6F7D);  // 001A6F77 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001A6F7D add esp, 0x18
loc_001A6F80:
    c.ecx = R32(0x922EBCu);  // 001A6F80 mov ecx, [0x00922EBC]
    Push(c, c.ecx);  // 001A6F86 push ecx
    Push(c, c.ecx);  // 001A6F87 push ecx
    c.eax = c.esp;  // 001A6F88 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A6F8A mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 001A6F8E mov [eax], edi
    CallAt(c, 0x00199A20, 0x001A6F95);  // 001A6F90 call 0x00199A20
    Push(c, 0x40000000u);  // 001A6F95 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x001A6F9F);  // 001A6F9A call 0x0011E4F0
    c.edx = R32(0x922EF8u);  // 001A6F9F mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x1D0u);  // 001A6FA5 mov eax, [edx+0x1D0]
    Push(c, c.eax);  // 001A6FAB push eax
    CallAt(c, R32(0x922214u), 0x001A6FB2);  // 001A6FAC call [0x00922214]
    c.esp = c.esp + 0x10u;  // 001A6FB2 add esp, 0x10
    if (c.eax != 0) goto loc_001A6D1C;  // 001A6FB7 jnz 0x001A6D1C
loc_001A6FBD:
    c.ebp = 0u;  // 001A6FBD xor ebp, ebp
loc_001A6FBF:
    Push(c, 0x40000000u);  // 001A6FBF push 0x40000000
    CallAt(c, 0x0011E4F0, 0x001A6FC9);  // 001A6FC4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001A6FC9 add esp, 0x04
    goto loc_001A6BC0;  // 001A6FCC jmp 0x001A6BC0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001BE170) { decomp::BroScr_MgUserGoToNode(ctx); }
DECOMP_FUNC(003056C0) { decomp::GScr_LocationalTraceSurface(ctx); }
DECOMP_FUNC(001A7010) { decomp::BroScr_SetupFriendlyFireMissionFail(ctx); }
DECOMP_FUNC(001A00C0) { decomp::BroScr_SetPoseMovement(ctx); }
DECOMP_FUNC(0019A9A0) { decomp::BroScr_FallbackNodeThink(ctx); }
DECOMP_FUNC(001B3450) { decomp::BroScr_FriendlyChainThink(ctx); }
DECOMP_FUNC(001AB530) { decomp::BroScr_ShootAtTarget_2(ctx); }
DECOMP_FUNC(001C4510) { decomp::BroScr_AnimScript_Walk(ctx); }
DECOMP_FUNC(001A8FC0) { decomp::BroScr_GetClosestNodeFromArray(ctx); }
DECOMP_FUNC(001E2010) { decomp::BroScr_Mg42CoverSpotThink(ctx); }
DECOMP_FUNC(001C99F0) { decomp::BroScr_TryReload(ctx); }
DECOMP_FUNC(001BEC70) { decomp::BroScr_FallbackerSetup(ctx); }
DECOMP_FUNC(001E2E10) { decomp::BroScr_BipodGunner(ctx); }
DECOMP_FUNC(001A8A90) { decomp::BroScr_GetClosestFromArray(ctx); }
DECOMP_FUNC(00199BC0) { decomp::BroScr_TriggeredSpawnerThink(ctx); }
DECOMP_FUNC(001A6B10) { decomp::BroScr_FriendlyWaveSpawn(ctx); }
