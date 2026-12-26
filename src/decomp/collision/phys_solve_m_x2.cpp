// collision/phys_solve: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// PhysIsland_Solve (000C2220)
void PhysIsland_Solve(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 000C2220 sub esp, 0x30
    c.eax = R32(0x90A888u);  // 000C2223 mov eax, [0x0090A888]
    Push(c, c.ebx);  // 000C2228 push ebx
    Push(c, c.ebp);  // 000C2229 push ebp
    Push(c, c.esi);  // 000C222A push esi
    c.esi = R32(c.esp + 0x40u);  // 000C222B mov esi, [esp+0x40]
    LoadSS(c, 0, R32(c.esi + 0x34u));  // 000C222F movss xmm0, dword ptr [esi+0x34]
    Push(c, c.edi);  // 000C2234 push edi
    c.edi = 0u;  // 000C2235 xor edi, edi
    ua = c.eax;
    c.ebp = c.ecx;  // 000C2239 mov ebp, ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000C223B movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.edi);  // 000C2241 mov [esp+0x10], edi
    if (ua == 0) goto loc_000C225E;  // 000C2245 jz 0x000C225E
    Push(c, 0x2u);  // 000C2247 push 0x02
    CallAt(c, c.eax, 0x000C224B);  // 000C2249 call eax
    c.eax = R32(0x90A888u);  // 000C224B mov eax, [0x0090A888]
    c.esp = c.esp + 0x4u;  // 000C2250 add esp, 0x04
    if (c.eax == 0) goto loc_000C225E;  // 000C2255 jz 0x000C225E
    Push(c, 0x3u);  // 000C2257 push 0x03
    CallAt(c, c.eax, 0x000C225B);  // 000C2259 call eax
    c.esp = c.esp + 0x4u;  // 000C225B add esp, 0x04
loc_000C225E:
    W32(c.ebp, R32(c.ebp) | 0x1u);  // 000C225E or dword ptr [ebp], 0x01
    c.edx = R32(c.esi);  // 000C2262 mov edx, [esi]
    if (c.edx == 0) goto loc_000C22B2;  // 000C2266 jz 0x000C22B2
loc_000C2268:
    c.ecx = R32(c.edx);  // 000C2268 mov ecx, [edx]
    if (c.ecx != 0) {  // 000C226C jz 0x000C2277
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) != 0) goto loc_000C2287;  // 000C2275 jnz 0x000C2287
    }
    c.ecx = R32(c.edx + 0x4u);  // 000C2277 mov ecx, [edx+0x04]
    if (c.ecx == 0) goto loc_000C22A7;  // 000C227C jz 0x000C22A7
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) == 0) goto loc_000C22A7;  // 000C2285 jz 0x000C22A7
loc_000C2287:
    if (c.ecx == 0) goto loc_000C22A7;  // 000C2289 jz 0x000C22A7
    ua = c.edi;
    c.eax = c.edi;  // 000C228D mov eax, edi
    if (ua == 0) goto loc_000C229F;  // 000C228F jz 0x000C229F
loc_000C2291:
    if (c.eax == c.ecx) goto loc_000C22A7;  // 000C2293 jz 0x000C22A7
    c.eax = R32(c.eax + 0x1B4u);  // 000C2295 mov eax, [eax+0x1B4]
    if (c.eax != 0) goto loc_000C2291;  // 000C229D jnz 0x000C2291
loc_000C229F:
    W32(c.ecx + 0x1B4u, c.edi);  // 000C229F mov [ecx+0x1B4], edi
    c.edi = c.ecx;  // 000C22A5 mov edi, ecx
loc_000C22A7:
    c.edx = R32(c.edx + 0x8u);  // 000C22A7 mov edx, [edx+0x08]
    if (c.edx != 0) goto loc_000C2268;  // 000C22AC jnz 0x000C2268
    W32(c.esp + 0x10u, c.edi);  // 000C22AE mov [esp+0x10], edi
loc_000C22B2:
    c.edx = R32(c.esi + 0x4u);  // 000C22B2 mov edx, [esi+0x04]
    if (c.edx == 0) goto loc_000C2311;  // 000C22B7 jz 0x000C2311
    // 000C22B9 lea esp, [esp] (filler)
loc_000C22C0:
    c.ecx = R32(c.edx);  // 000C22C0 mov ecx, [edx]
    if (c.ecx != 0) {  // 000C22C4 jz 0x000C22CF
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) != 0) goto loc_000C22DF;  // 000C22CD jnz 0x000C22DF
    }
    c.ecx = R32(c.edx + 0x4u);  // 000C22CF mov ecx, [edx+0x04]
    if (c.ecx == 0) goto loc_000C2306;  // 000C22D4 jz 0x000C2306
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) == 0) goto loc_000C2306;  // 000C22DD jz 0x000C2306
loc_000C22DF:
    if (c.ecx == 0) goto loc_000C2306;  // 000C22E1 jz 0x000C2306
    ua = c.edi;
    c.eax = c.edi;  // 000C22E5 mov eax, edi
    if (ua == 0) goto loc_000C22FE;  // 000C22E7 jz 0x000C22FE
    // 000C22E9 lea esp, [esp] (filler)
loc_000C22F0:
    if (c.eax == c.ecx) goto loc_000C2306;  // 000C22F2 jz 0x000C2306
    c.eax = R32(c.eax + 0x1B4u);  // 000C22F4 mov eax, [eax+0x1B4]
    if (c.eax != 0) goto loc_000C22F0;  // 000C22FC jnz 0x000C22F0
loc_000C22FE:
    W32(c.ecx + 0x1B4u, c.edi);  // 000C22FE mov [ecx+0x1B4], edi
    c.edi = c.ecx;  // 000C2304 mov edi, ecx
loc_000C2306:
    c.edx = R32(c.edx + 0x8u);  // 000C2306 mov edx, [edx+0x08]
    if (c.edx != 0) goto loc_000C22C0;  // 000C230B jnz 0x000C22C0
    W32(c.esp + 0x10u, c.edi);  // 000C230D mov [esp+0x10], edi
loc_000C2311:
    c.eax = R32(c.esp + 0x44u);  // 000C2311 mov eax, [esp+0x44]
    c.esi = R32(c.eax + 0x8u);  // 000C2315 mov esi, [eax+0x08]
    ua = c.esi;
    c.ebx = R32(c.esp + 0x14u);  // 000C231A mov ebx, [esp+0x14]
    if (ua == 0) goto loc_000C2379;  // 000C231E jz 0x000C2379
loc_000C2320:
    c.ecx = R32(c.esi);  // 000C2320 mov ecx, [esi]
    if (c.ecx != 0) {  // 000C2324 jz 0x000C232F
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) != 0) goto loc_000C233F;  // 000C232D jnz 0x000C233F
    }
    c.ecx = R32(c.esi + 0x4u);  // 000C232F mov ecx, [esi+0x04]
    if (c.ecx == 0) goto loc_000C2366;  // 000C2334 jz 0x000C2366
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) == 0) goto loc_000C2366;  // 000C233D jz 0x000C2366
loc_000C233F:
    if (c.ecx == 0) goto loc_000C2366;  // 000C2341 jz 0x000C2366
    ua = c.edi;
    c.eax = c.edi;  // 000C2345 mov eax, edi
    if (ua == 0) goto loc_000C235E;  // 000C2347 jz 0x000C235E
    // 000C2349 lea esp, [esp] (filler)
loc_000C2350:
    if (c.eax == c.ecx) goto loc_000C2366;  // 000C2352 jz 0x000C2366
    c.eax = R32(c.eax + 0x1B4u);  // 000C2354 mov eax, [eax+0x1B4]
    if (c.eax != 0) goto loc_000C2350;  // 000C235C jnz 0x000C2350
loc_000C235E:
    W32(c.ecx + 0x1B4u, c.edi);  // 000C235E mov [ecx+0x1B4], edi
    c.edi = c.ecx;  // 000C2364 mov edi, ecx
loc_000C2366:
    Push(c, c.ebx);  // 000C2366 push ebx
    c.ecx = c.esi;  // 000C2367 mov ecx, esi
    CallAt(c, 0x000B9620, 0x000C236E);  // 000C2369 call 0x000B9620
    c.esi = R32(c.esi + 0x8u);  // 000C236E mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2320;  // 000C2373 jnz 0x000C2320
    W32(c.esp + 0x10u, c.edi);  // 000C2375 mov [esp+0x10], edi
loc_000C2379:
    c.esi = R32(c.esp + 0x44u);  // 000C2379 mov esi, [esp+0x44]
    c.edx = R32(c.esi + 0xCu);  // 000C237D mov edx, [esi+0x0C]
    if (c.edx == 0) goto loc_000C23D1;  // 000C2382 jz 0x000C23D1
loc_000C2384:
    c.ecx = R32(c.edx);  // 000C2384 mov ecx, [edx]
    if (c.ecx != 0) {  // 000C2388 jz 0x000C2393
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) != 0) goto loc_000C23A3;  // 000C2391 jnz 0x000C23A3
    }
    c.ecx = R32(c.edx + 0x4u);  // 000C2393 mov ecx, [edx+0x04]
    if (c.ecx == 0) goto loc_000C23C6;  // 000C2398 jz 0x000C23C6
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) == 0) goto loc_000C23C6;  // 000C23A1 jz 0x000C23C6
loc_000C23A3:
    if (c.ecx == 0) goto loc_000C23C6;  // 000C23A5 jz 0x000C23C6
    ua = c.edi;
    c.eax = c.edi;  // 000C23A9 mov eax, edi
    if (ua == 0) goto loc_000C23BE;  // 000C23AB jz 0x000C23BE
    // 000C23AD lea ecx, [ecx] (filler)
loc_000C23B0:
    if (c.eax == c.ecx) goto loc_000C23C6;  // 000C23B2 jz 0x000C23C6
    c.eax = R32(c.eax + 0x1B4u);  // 000C23B4 mov eax, [eax+0x1B4]
    if (c.eax != 0) goto loc_000C23B0;  // 000C23BC jnz 0x000C23B0
loc_000C23BE:
    W32(c.ecx + 0x1B4u, c.edi);  // 000C23BE mov [ecx+0x1B4], edi
    c.edi = c.ecx;  // 000C23C4 mov edi, ecx
loc_000C23C6:
    c.edx = R32(c.edx + 0x8u);  // 000C23C6 mov edx, [edx+0x08]
    if (c.edx != 0) goto loc_000C2384;  // 000C23CB jnz 0x000C2384
    W32(c.esp + 0x10u, c.edi);  // 000C23CD mov [esp+0x10], edi
loc_000C23D1:
    c.edx = R32(c.esi + 0x10u);  // 000C23D1 mov edx, [esi+0x10]
    if (c.edx == 0) goto loc_000C2422;  // 000C23D6 jz 0x000C2422
loc_000C23D8:
    c.ecx = R32(c.edx);  // 000C23D8 mov ecx, [edx]
    if (c.ecx != 0) {  // 000C23DC jz 0x000C23E7
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) != 0) goto loc_000C23F7;  // 000C23E5 jnz 0x000C23F7
    }
    c.ecx = R32(c.edx + 0x4u);  // 000C23E7 mov ecx, [edx+0x04]
    if (c.ecx == 0) goto loc_000C2417;  // 000C23EC jz 0x000C2417
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) == 0) goto loc_000C2417;  // 000C23F5 jz 0x000C2417
loc_000C23F7:
    if (c.ecx == 0) goto loc_000C2417;  // 000C23F9 jz 0x000C2417
    ua = c.edi;
    c.eax = c.edi;  // 000C23FD mov eax, edi
    if (ua == 0) goto loc_000C240F;  // 000C23FF jz 0x000C240F
loc_000C2401:
    if (c.eax == c.ecx) goto loc_000C2417;  // 000C2403 jz 0x000C2417
    c.eax = R32(c.eax + 0x1B4u);  // 000C2405 mov eax, [eax+0x1B4]
    if (c.eax != 0) goto loc_000C2401;  // 000C240D jnz 0x000C2401
loc_000C240F:
    W32(c.ecx + 0x1B4u, c.edi);  // 000C240F mov [ecx+0x1B4], edi
    c.edi = c.ecx;  // 000C2415 mov edi, ecx
loc_000C2417:
    c.edx = R32(c.edx + 0x8u);  // 000C2417 mov edx, [edx+0x08]
    if (c.edx != 0) goto loc_000C23D8;  // 000C241C jnz 0x000C23D8
    W32(c.esp + 0x10u, c.edi);  // 000C241E mov [esp+0x10], edi
loc_000C2422:
    c.ecx = R32(c.esp + 0x44u);  // 000C2422 mov ecx, [esp+0x44]
    c.esi = R32(c.ecx + 0x14u);  // 000C2426 mov esi, [ecx+0x14]
    if (c.esi == 0) goto loc_000C2489;  // 000C242B jz 0x000C2489
    // 000C242D lea ecx, [ecx] (filler)
loc_000C2430:
    c.ecx = R32(c.esi);  // 000C2430 mov ecx, [esi]
    if (c.ecx != 0) {  // 000C2434 jz 0x000C243F
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) != 0) goto loc_000C244F;  // 000C243D jnz 0x000C244F
    }
    c.ecx = R32(c.esi + 0x4u);  // 000C243F mov ecx, [esi+0x04]
    if (c.ecx == 0) goto loc_000C2476;  // 000C2444 jz 0x000C2476
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) == 0) goto loc_000C2476;  // 000C244D jz 0x000C2476
loc_000C244F:
    if (c.ecx == 0) goto loc_000C2476;  // 000C2451 jz 0x000C2476
    ua = c.edi;
    c.eax = c.edi;  // 000C2455 mov eax, edi
    if (ua == 0) goto loc_000C246E;  // 000C2457 jz 0x000C246E
    // 000C2459 lea esp, [esp] (filler)
loc_000C2460:
    if (c.eax == c.ecx) goto loc_000C2476;  // 000C2462 jz 0x000C2476
    c.eax = R32(c.eax + 0x1B4u);  // 000C2464 mov eax, [eax+0x1B4]
    if (c.eax != 0) goto loc_000C2460;  // 000C246C jnz 0x000C2460
loc_000C246E:
    W32(c.ecx + 0x1B4u, c.edi);  // 000C246E mov [ecx+0x1B4], edi
    c.edi = c.ecx;  // 000C2474 mov edi, ecx
loc_000C2476:
    Push(c, c.ebx);  // 000C2476 push ebx
    c.ecx = c.esi;  // 000C2477 mov ecx, esi
    CallAt(c, 0x000B7F10, 0x000C247E);  // 000C2479 call 0x000B7F10
    c.esi = R32(c.esi + 0x8u);  // 000C247E mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2430;  // 000C2483 jnz 0x000C2430
    W32(c.esp + 0x10u, c.edi);  // 000C2485 mov [esp+0x10], edi
loc_000C2489:
    c.edx = R32(c.esp + 0x44u);  // 000C2489 mov edx, [esp+0x44]
    c.esi = R32(c.edx + 0x18u);  // 000C248D mov esi, [edx+0x18]
    if (c.esi == 0) goto loc_000C24E9;  // 000C2492 jz 0x000C24E9
loc_000C2494:
    c.ecx = R32(c.esi);  // 000C2494 mov ecx, [esi]
    if (c.ecx != 0) {  // 000C2498 jz 0x000C24A3
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) != 0) goto loc_000C24B3;  // 000C24A1 jnz 0x000C24B3
    }
    c.ecx = R32(c.esi + 0x4u);  // 000C24A3 mov ecx, [esi+0x04]
    if (c.ecx == 0) goto loc_000C24D6;  // 000C24A8 jz 0x000C24D6
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) == 0) goto loc_000C24D6;  // 000C24B1 jz 0x000C24D6
loc_000C24B3:
    if (c.ecx == 0) goto loc_000C24D6;  // 000C24B5 jz 0x000C24D6
    ua = c.edi;
    c.eax = c.edi;  // 000C24B9 mov eax, edi
    if (ua == 0) goto loc_000C24CE;  // 000C24BB jz 0x000C24CE
    // 000C24BD lea ecx, [ecx] (filler)
loc_000C24C0:
    if (c.eax == c.ecx) goto loc_000C24D6;  // 000C24C2 jz 0x000C24D6
    c.eax = R32(c.eax + 0x1B4u);  // 000C24C4 mov eax, [eax+0x1B4]
    if (c.eax != 0) goto loc_000C24C0;  // 000C24CC jnz 0x000C24C0
loc_000C24CE:
    W32(c.ecx + 0x1B4u, c.edi);  // 000C24CE mov [ecx+0x1B4], edi
    c.edi = c.ecx;  // 000C24D4 mov edi, ecx
loc_000C24D6:
    Push(c, c.ebx);  // 000C24D6 push ebx
    c.ecx = c.esi;  // 000C24D7 mov ecx, esi
    CallAt(c, 0x000B6780, 0x000C24DE);  // 000C24D9 call 0x000B6780
    c.esi = R32(c.esi + 0x8u);  // 000C24DE mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2494;  // 000C24E3 jnz 0x000C2494
    W32(c.esp + 0x10u, c.edi);  // 000C24E5 mov [esp+0x10], edi
loc_000C24E9:
    c.ebx = R32(c.esp + 0x44u);  // 000C24E9 mov ebx, [esp+0x44]
    c.edx = R32(c.ebx + 0x1Cu);  // 000C24ED mov edx, [ebx+0x1C]
    if (c.edx == 0) goto loc_000C2541;  // 000C24F2 jz 0x000C2541
loc_000C24F4:
    c.ecx = R32(c.edx);  // 000C24F4 mov ecx, [edx]
    if (c.ecx != 0) {  // 000C24F8 jz 0x000C2503
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) != 0) goto loc_000C2513;  // 000C2501 jnz 0x000C2513
    }
    c.ecx = R32(c.edx + 0x4u);  // 000C2503 mov ecx, [edx+0x04]
    if (c.ecx == 0) goto loc_000C2536;  // 000C2508 jz 0x000C2536
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x20u) == 0) goto loc_000C2536;  // 000C2511 jz 0x000C2536
loc_000C2513:
    if (c.ecx == 0) goto loc_000C2536;  // 000C2515 jz 0x000C2536
    ua = c.edi;
    c.eax = c.edi;  // 000C2519 mov eax, edi
    if (ua == 0) goto loc_000C252E;  // 000C251B jz 0x000C252E
    // 000C251D lea ecx, [ecx] (filler)
loc_000C2520:
    if (c.eax == c.ecx) goto loc_000C2536;  // 000C2522 jz 0x000C2536
    c.eax = R32(c.eax + 0x1B4u);  // 000C2524 mov eax, [eax+0x1B4]
    if (c.eax != 0) goto loc_000C2520;  // 000C252C jnz 0x000C2520
loc_000C252E:
    W32(c.ecx + 0x1B4u, c.edi);  // 000C252E mov [ecx+0x1B4], edi
    c.edi = c.ecx;  // 000C2534 mov edi, ecx
loc_000C2536:
    c.edx = R32(c.edx + 0x8u);  // 000C2536 mov edx, [edx+0x08]
    if (c.edx != 0) goto loc_000C24F4;  // 000C253B jnz 0x000C24F4
    W32(c.esp + 0x10u, c.edi);  // 000C253D mov [esp+0x10], edi
loc_000C2541:
    c.edx = R32(c.ebp);  // 000C2541 mov edx, [ebp]
    c.edx = c.edx & 0xFFFFFFFEu;  // 000C2544 and edx, 0xFFFFFFFE
    ua = c.edi;
    W32(c.ebp, c.edx);  // 000C2549 mov [ebp], edx
    c.eax = c.edi;  // 000C254C mov eax, edi
    if (ua == 0) goto loc_000C2569;  // 000C254E jz 0x000C2569
loc_000C2550:
    c.edi = c.eax + 0x170u;  // 000C2550 lea edi, [eax+0x170]
    c.esi = c.eax;  // 000C2556 mov esi, eax
    c.eax = R32(c.eax + 0x1B4u);  // 000C2558 mov eax, [eax+0x1B4]
    ua = c.eax;
    c.ecx = 0x10u;  // 000C2560 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000C2565 rep movsd
    if (ua != 0) goto loc_000C2550;  // 000C2567 jnz 0x000C2550
loc_000C2569:
    c.eax = R32(0x90A88Cu);  // 000C2569 mov eax, [0x0090A88C]
    if (c.eax != 0) {  // 000C2570 jz 0x000C2579
        Push(c, 0x3u);  // 000C2572 push 0x03
        CallAt(c, c.eax, 0x000C2576);  // 000C2574 call eax
        c.esp = c.esp + 0x4u;  // 000C2576 add esp, 0x04
    }
    c.eax = R32(c.ebp + 0x14u);  // 000C2579 mov eax, [ebp+0x14]
    c.ecx = R32(c.ebx + 0x30u);  // 000C257C mov ecx, [ebx+0x30]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000C257F cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0xC2580, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0xC2580, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0xC2580, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C2580 idiv ecx
    c.edi = 0x1u;  // 000C2582 mov edi, 0x01
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, c.eax);  // 000C2589 mov [esp+0x2C], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 000C258D jnle 0x000C2593
        W32(c.esp + 0x2Cu, c.edi);  // 000C258F mov [esp+0x2C], edi
    }
    c.eax = R32(c.ebp + 0x18u);  // 000C2593 mov eax, [ebp+0x18]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000C2596 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0xC2597, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0xC2597, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0xC2597, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C2597 idiv ecx
    c.esi = 0x2u;  // 000C2599 mov esi, 0x02
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x30u, c.eax);  // 000C25A0 mov [esp+0x30], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 000C25A4 jnle 0x000C25AA
        W32(c.esp + 0x30u, c.esi);  // 000C25A6 mov [esp+0x30], esi
    }
    c.eax = R32(c.ebp + 0x20u);  // 000C25AA mov eax, [ebp+0x20]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000C25AD cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0xC25AE, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0xC25AE, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0xC25AE, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C25AE idiv ecx
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x34u, c.eax);  // 000C25B2 mov [esp+0x34], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 000C25B6 jnle 0x000C25BC
        W32(c.esp + 0x34u, c.edi);  // 000C25B8 mov [esp+0x34], edi
    }
    c.eax = R32(c.ebp + 0x24u);  // 000C25BC mov eax, [ebp+0x24]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000C25BF cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0xC25C0, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0xC25C0, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0xC25C0, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C25C0 idiv ecx
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 000C25C4 mov [esp+0x38], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 000C25C8 jnle 0x000C25CE
        W32(c.esp + 0x38u, c.esi);  // 000C25CA mov [esp+0x38], esi
    }
    ua = c.ecx;
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C25D0 movss xmm0, dword ptr [esp+0x14]
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000C25D6 cvtsi2ss xmm1, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000C25DA divss xmm0, xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000C25DE movss [esp+0x3C], xmm0
    W32(c.esp + 0x1Cu, 0x0u);  // 000C25E4 mov dword ptr [esp+0x1C], 0x00
    if (int32_t(ua) <= 0) goto loc_000C28D3;  // 000C25EC jle 0x000C28D3
    c.eax = R32(c.esp + 0x48u);  // 000C25F2 mov eax, [esp+0x48]
    c.ebx = R32(c.esp + 0x3Cu);  // 000C25F6 mov ebx, [esp+0x3C]
    c.ecx = c.edi;  // 000C25FA mov ecx, edi
    c.ecx = c.ecx - c.eax;  // 000C25FC sub ecx, eax
    W32(c.esp + 0x18u, c.eax);  // 000C25FE mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.ecx);  // 000C2602 mov [esp+0x20], ecx
loc_000C2606:
    c.eax = R32(0x90A888u);  // 000C2606 mov eax, [0x0090A888]
    c.esi = 0u;  // 000C260B xor esi, esi
    if (c.eax != c.esi) {  // 000C260F jz 0x000C2618
        Push(c, 0x3u);  // 000C2611 push 0x03
        CallAt(c, c.eax, 0x000C2615);  // 000C2613 call eax
        c.esp = c.esp + 0x4u;  // 000C2615 add esp, 0x04
    }
    c.eax = R32(c.ebp + 0x2B4u);  // 000C2618 mov eax, [ebp+0x2B4]
    c.ecx = R32(c.esp + 0x44u);  // 000C261E mov ecx, [esp+0x44]
    W32(c.ebp + 0x2BCu, c.eax);  // 000C2622 mov [ebp+0x2BC], eax
    W32(c.ebp + 0x2C0u, c.esi);  // 000C2628 mov [ebp+0x2C0], esi
    W32(c.ebp + 0x2C4u, c.esi);  // 000C262E mov [ebp+0x2C4], esi
    W32(c.ebp + 0x2C8u, c.esi);  // 000C2634 mov [ebp+0x2C8], esi
    W32(c.ebp + 0x2CCu, c.esi);  // 000C263A mov [ebp+0x2CC], esi
    W32(c.ebp + 0x2D0u, c.esi);  // 000C2640 mov [ebp+0x2D0], esi
    W32(c.ebp + 0x2D4u, c.esi);  // 000C2646 mov [ebp+0x2D4], esi
    W32(c.ebp + 0x2D8u, c.esi);  // 000C264C mov [ebp+0x2D8], esi
    W32(c.ebp + 0x2DCu, c.esi);  // 000C2652 mov [ebp+0x2DC], esi
    W32(c.ebp + 0x2E0u, c.esi);  // 000C2658 mov [ebp+0x2E0], esi
    W32(c.ebp + 0x2E4u, c.esi);  // 000C265E mov [ebp+0x2E4], esi
    W32(c.ebp + 0x2E8u, c.esi);  // 000C2664 mov [ebp+0x2E8], esi
    W32(c.ebp + 0x2ECu, c.esi);  // 000C266A mov [ebp+0x2EC], esi
    W32(c.ebp + 0x2F0u, c.esi);  // 000C2670 mov [ebp+0x2F0], esi
    W32(c.ebp + 0x2F4u, c.esi);  // 000C2676 mov [ebp+0x2F4], esi
    W32(c.ebp + 0x2F8u, c.esi);  // 000C267C mov [ebp+0x2F8], esi
    W32(c.esp + 0x48u, c.ecx);  // 000C2682 mov [esp+0x48], ecx
    goto loc_000C2690;  // 000C2686 jmp 0x000C2690
loc_000C2688:
    c.esi = 0u;  // 000C2688 xor esi, esi
    // 000C268A lea ebx, [ebx] (filler)
loc_000C2690:
    c.edi = R32(c.ebp + 0x2BCu);  // 000C2690 mov edi, [ebp+0x2BC]
    c.ecx = R32(c.ebp + 0x2B8u);  // 000C2696 mov ecx, [ebp+0x2B8]
    c.edi = c.edi + 0xFu;  // 000C269C add edi, 0x0F
    c.edi = c.edi & 0xFFFFFFF0u;  // 000C269F and edi, 0xFFFFFFF0
    c.eax = c.edi + 0x40u;  // 000C26A2 lea eax, [edi+0x40]
    if (c.eax <= c.ecx) {  // 000C26A7 jnbe 0x000C26B3
        ua = c.edi; ub = c.esi;
        W32(c.ebp + 0x2BCu, c.eax);  // 000C26AB mov [ebp+0x2BC], eax
        if (ua != ub) goto loc_000C26B5;  // 000C26B1 jnz 0x000C26B5
    }
    c.edi = 0u;  // 000C26B3 xor edi, edi
loc_000C26B5:
    c.edx = R32(c.ebp + 0x2C8u);  // 000C26B5 mov edx, [ebp+0x2C8]
    c.eax = R32(c.ebp + 0x2C4u);  // 000C26BB mov eax, [ebp+0x2C4]
    c.edx = c.edx + 1u;  // 000C26C1 inc edx
    ua = c.eax; ub = c.esi;
    W32(c.ebp + 0x2C8u, c.edx);  // 000C26C4 mov [ebp+0x2C8], edx
    if (ua != ub) {  // 000C26CA jz 0x000C26D0
        W32(c.eax, c.edi);  // 000C26CC mov [eax], edi
        goto loc_000C26D6;  // 000C26CE jmp 0x000C26D6
    }
    W32(c.ebp + 0x2C0u, c.edi);  // 000C26D0 mov [ebp+0x2C0], edi
loc_000C26D6:
    c.edx = R32(c.esp + 0x48u);  // 000C26D6 mov edx, [esp+0x48]
    W32(c.ebp + 0x2C4u, c.edi);  // 000C26DA mov [ebp+0x2C4], edi
    W32(c.edi, 0x0u);  // 000C26E0 mov dword ptr [edi], 0x00
    c.esi = R32(c.edx + 0x20u);  // 000C26E6 mov esi, [edx+0x20]
    c.eax = c.esi + 0x80u;  // 000C26E9 lea eax, [esi+0x80]
    Push(c, c.eax);  // 000C26EF push eax
    c.ecx = c.esi + 0xB0u;  // 000C26F0 lea ecx, [esi+0xB0]
    Push(c, c.esi);  // 000C26F6 push esi
    Push(c, c.ecx);  // 000C26F7 push ecx
    CallAt(c, 0x000C1610, 0x000C26FD);  // 000C26F8 call 0x000C1610
    c.eax = R32(c.esp + 0x54u);  // 000C26FD mov eax, [esp+0x54]
    W32(c.esi + 0x150u, c.edi);  // 000C2701 mov [esi+0x150], edi
    W32(c.edi + 0x34u, c.esi);  // 000C2707 mov [edi+0x34], esi
    c.edx = R32(c.esi + 0x130u);  // 000C270A mov edx, [esi+0x130]
    W32(c.edi + 0x30u, c.edx);  // 000C2710 mov [edi+0x30], edx
    c.eax = R32(c.eax + 0x24u);  // 000C2713 mov eax, [eax+0x24]
    c.esp = c.esp + 0xCu;  // 000C2716 add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x48u, c.eax);  // 000C271B mov [esp+0x48], eax
    if (ua != 0) goto loc_000C2688;  // 000C271F jnz 0x000C2688
    c.edi = R32(c.esp + 0x44u);  // 000C2725 mov edi, [esp+0x44]
    c.esi = R32(c.edi);  // 000C2729 mov esi, [edi]
    if (c.esi == 0) goto loc_000C2740;  // 000C272D jz 0x000C2740
loc_000C2730:
    Push(c, c.ebx);  // 000C2730 push ebx
    Push(c, c.ebp);  // 000C2731 push ebp
    c.ecx = c.esi;  // 000C2732 mov ecx, esi
    CallAt(c, 0x000C2F80, 0x000C2739);  // 000C2734 call 0x000C2F80
    c.esi = R32(c.esi + 0x8u);  // 000C2739 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2730;  // 000C273E jnz 0x000C2730
loc_000C2740:
    c.esi = R32(c.edi + 0x4u);  // 000C2740 mov esi, [edi+0x04]
    if (c.esi == 0) goto loc_000C2757;  // 000C2745 jz 0x000C2757
loc_000C2747:
    Push(c, c.ebx);  // 000C2747 push ebx
    Push(c, c.ebp);  // 000C2748 push ebp
    c.ecx = c.esi;  // 000C2749 mov ecx, esi
    CallAt(c, 0x000B95C0, 0x000C2750);  // 000C274B call 0x000B95C0
    c.esi = R32(c.esi + 0x8u);  // 000C2750 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2747;  // 000C2755 jnz 0x000C2747
loc_000C2757:
    c.esi = R32(c.edi + 0x8u);  // 000C2757 mov esi, [edi+0x08]
    if (c.esi == 0) goto loc_000C2770;  // 000C275C jz 0x000C2770
    // 000C275E mov edi, edi (filler)
loc_000C2760:
    Push(c, c.ebx);  // 000C2760 push ebx
    Push(c, c.ebp);  // 000C2761 push ebp
    c.ecx = c.esi;  // 000C2762 mov ecx, esi
    CallAt(c, 0x000B9750, 0x000C2769);  // 000C2764 call 0x000B9750
    c.esi = R32(c.esi + 0x8u);  // 000C2769 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2760;  // 000C276E jnz 0x000C2760
loc_000C2770:
    c.esi = R32(c.edi + 0xCu);  // 000C2770 mov esi, [edi+0x0C]
    if (c.esi == 0) goto loc_000C2787;  // 000C2775 jz 0x000C2787
loc_000C2777:
    Push(c, c.ebx);  // 000C2777 push ebx
    Push(c, c.ebp);  // 000C2778 push ebp
    c.ecx = c.esi;  // 000C2779 mov ecx, esi
    CallAt(c, 0x000B9A40, 0x000C2780);  // 000C277B call 0x000B9A40
    c.esi = R32(c.esi + 0x8u);  // 000C2780 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2777;  // 000C2785 jnz 0x000C2777
loc_000C2787:
    c.esi = R32(c.edi + 0x10u);  // 000C2787 mov esi, [edi+0x10]
    if (c.esi == 0) goto loc_000C27A7;  // 000C278C jz 0x000C27A7
    // 000C278E mov edi, edi (filler)
loc_000C2790:
    c.eax = R32(c.esi + 0x4u);  // 000C2790 mov eax, [esi+0x04]
    c.ecx = R32(c.esi + 0xCu);  // 000C2793 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 000C2796 mov edx, [ecx]
    Push(c, c.ebx);  // 000C2798 push ebx
    Push(c, c.ebp);  // 000C2799 push ebp
    Push(c, c.eax);  // 000C279A push eax
    c.eax = R32(c.esi);  // 000C279B mov eax, [esi]
    Push(c, c.eax);  // 000C279D push eax
    CallAt(c, R32(c.edx), 0x000C27A0);  // 000C279E call [edx]
    c.esi = R32(c.esi + 0x8u);  // 000C27A0 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2790;  // 000C27A5 jnz 0x000C2790
loc_000C27A7:
    c.esi = R32(c.edi + 0x14u);  // 000C27A7 mov esi, [edi+0x14]
    if (c.esi == 0) goto loc_000C27C0;  // 000C27AC jz 0x000C27C0
    // 000C27AE mov edi, edi (filler)
loc_000C27B0:
    Push(c, c.ebx);  // 000C27B0 push ebx
    Push(c, c.ebp);  // 000C27B1 push ebp
    c.ecx = c.esi;  // 000C27B2 mov ecx, esi
    CallAt(c, 0x000B8200, 0x000C27B9);  // 000C27B4 call 0x000B8200
    c.esi = R32(c.esi + 0x8u);  // 000C27B9 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C27B0;  // 000C27BE jnz 0x000C27B0
loc_000C27C0:
    c.esi = R32(c.edi + 0x18u);  // 000C27C0 mov esi, [edi+0x18]
    if (c.esi == 0) goto loc_000C27D7;  // 000C27C5 jz 0x000C27D7
loc_000C27C7:
    Push(c, c.ebx);  // 000C27C7 push ebx
    Push(c, c.ebp);  // 000C27C8 push ebp
    c.ecx = c.esi;  // 000C27C9 mov ecx, esi
    CallAt(c, 0x000B68A0, 0x000C27D0);  // 000C27CB call 0x000B68A0
    c.esi = R32(c.esi + 0x8u);  // 000C27D0 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C27C7;  // 000C27D5 jnz 0x000C27C7
loc_000C27D7:
    c.esi = R32(c.edi + 0x1Cu);  // 000C27D7 mov esi, [edi+0x1C]
    if (c.esi == 0) goto loc_000C27F0;  // 000C27DC jz 0x000C27F0
    // 000C27DE mov edi, edi (filler)
loc_000C27E0:
    Push(c, c.ebx);  // 000C27E0 push ebx
    Push(c, c.ebp);  // 000C27E1 push ebp
    c.ecx = c.esi;  // 000C27E2 mov ecx, esi
    CallAt(c, 0x000BA2C0, 0x000C27E9);  // 000C27E4 call 0x000BA2C0
    c.esi = R32(c.esi + 0x8u);  // 000C27E9 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C27E0;  // 000C27EE jnz 0x000C27E0
loc_000C27F0:
    c.eax = R32(0x90A88Cu);  // 000C27F0 mov eax, [0x0090A88C]
    if (c.eax != 0) {  // 000C27F7 jz 0x000C2800
        Push(c, 0x3u);  // 000C27F9 push 0x03
        CallAt(c, c.eax, 0x000C27FD);  // 000C27FB call eax
        c.esp = c.esp + 0x4u;  // 000C27FD add esp, 0x04
    }
    c.eax = R32(0x90A888u);  // 000C2800 mov eax, [0x0090A888]
    if (c.eax != 0) {  // 000C2807 jz 0x000C2810
        Push(c, 0x4u);  // 000C2809 push 0x04
        CallAt(c, c.eax, 0x000C280D);  // 000C280B call eax
        c.esp = c.esp + 0x4u;  // 000C280D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 000C2810 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x20u);  // 000C2814 mov ecx, [esp+0x20]
    c.edx = R32(c.edi + 0x30u);  // 000C2818 mov edx, [edi+0x30]
    c.ecx = c.ecx + c.eax;  // 000C281B add ecx, eax
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x24u, c.eax);  // 000C281F mov [esp+0x24], eax
    if (ua == ub) {  // 000C2823 jnz 0x000C282F
        c.edx = R32(c.esp + 0x4Cu);  // 000C2825 mov edx, [esp+0x4C]
        W32(c.esp + 0x28u, c.edx);  // 000C2829 mov [esp+0x28], edx
        goto loc_000C2834;  // 000C282D jmp 0x000C2834
    }
    c.eax = c.eax + 1u;  // 000C282F inc eax
    W32(c.esp + 0x28u, c.eax);  // 000C2830 mov [esp+0x28], eax
loc_000C2834:
    c.eax = c.esp + 0x24u;  // 000C2834 lea eax, [esp+0x24]
    Push(c, c.eax);  // 000C2838 push eax
    c.ecx = c.ebp;  // 000C2839 mov ecx, ebp
    CallAt(c, 0x000C1D60, 0x000C2840);  // 000C283B call 0x000C1D60
    c.eax = R32(0x90A88Cu);  // 000C2840 mov eax, [0x0090A88C]
    if (c.eax != 0) {  // 000C2847 jz 0x000C2850
        Push(c, 0x4u);  // 000C2849 push 0x04
        CallAt(c, c.eax, 0x000C284D);  // 000C284B call eax
        c.esp = c.esp + 0x4u;  // 000C284D add esp, 0x04
    }
    c.esi = R32(c.esp + 0x10u);  // 000C2850 mov esi, [esp+0x10]
    if (c.esi == 0) goto loc_000C286C;  // 000C2856 jz 0x000C286C
loc_000C2858:
    Push(c, c.ebx);  // 000C2858 push ebx
    Push(c, c.esi);  // 000C2859 push esi
    CallAt(c, 0x000C1980, 0x000C285F);  // 000C285A call 0x000C1980
    c.esi = R32(c.esi + 0x1B4u);  // 000C285F mov esi, [esi+0x1B4]
    c.esp = c.esp + 0x8u;  // 000C2865 add esp, 0x08
    if (c.esi != 0) goto loc_000C2858;  // 000C286A jnz 0x000C2858
loc_000C286C:
    c.esi = R32(c.ebp + 0x254u);  // 000C286C mov esi, [ebp+0x254]
    c.ecx = R32(c.ebp + 0x260u);  // 000C2872 mov ecx, [ebp+0x260]
    c.edx = c.esi;  // 000C2878 mov edx, esi
    c.edi = c.edx + c.ecx * 4;  // 000C287A lea edi, [edx+ecx*4]
    if (c.edi == c.esi) goto loc_000C2890;  // 000C287F jz 0x000C2890
loc_000C2881:
    c.ecx = R32(c.esi);  // 000C2881 mov ecx, [esi]
    Push(c, c.ebx);  // 000C2883 push ebx
    CallAt(c, 0x000B9410, 0x000C2889);  // 000C2884 call 0x000B9410
    c.esi = c.esi + 0x4u;  // 000C2889 add esi, 0x04
    if (c.esi != c.edi) goto loc_000C2881;  // 000C288E jnz 0x000C2881
loc_000C2890:
    c.esi = R32(c.ebp + 0x2A4u);  // 000C2890 mov esi, [ebp+0x2A4]
    c.eax = R32(c.ebp + 0x2B0u);  // 000C2896 mov eax, [ebp+0x2B0]
    c.ecx = c.esi;  // 000C289C mov ecx, esi
    c.edi = c.ecx + c.eax * 4;  // 000C289E lea edi, [ecx+eax*4]
    if (c.edi == c.esi) goto loc_000C28B4;  // 000C28A3 jz 0x000C28B4
loc_000C28A5:
    c.ecx = R32(c.esi);  // 000C28A5 mov ecx, [esi]
    Push(c, c.ebx);  // 000C28A7 push ebx
    CallAt(c, 0x000BA860, 0x000C28AD);  // 000C28A8 call 0x000BA860
    c.esi = c.esi + 0x4u;  // 000C28AD add esi, 0x04
    if (c.esi != c.edi) goto loc_000C28A5;  // 000C28B2 jnz 0x000C28A5
loc_000C28B4:
    c.eax = R32(c.esp + 0x1Cu);  // 000C28B4 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 000C28B8 mov edx, [esp+0x18]
    c.eax = c.eax + 1u;  // 000C28BC inc eax
    c.edx = c.edx + 1u;  // 000C28BD inc edx
    W32(c.esp + 0x18u, c.edx);  // 000C28BE mov [esp+0x18], edx
    c.edx = R32(c.esp + 0x44u);  // 000C28C2 mov edx, [esp+0x44]
    ua = c.eax; ub = R32(c.edx + 0x30u);
    W32(c.esp + 0x1Cu, c.eax);  // 000C28C9 mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_000C2606;  // 000C28CD jl 0x000C2606
loc_000C28D3:
    c.eax = R32(0x90A888u);  // 000C28D3 mov eax, [0x0090A888]
    if (c.eax != 0) {  // 000C28DA jz 0x000C28E3
        Push(c, 0x5u);  // 000C28DC push 0x05
        CallAt(c, c.eax, 0x000C28E0);  // 000C28DE call eax
        c.esp = c.esp + 0x4u;  // 000C28E0 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x10u);  // 000C28E3 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_000C2909;  // 000C28E9 jz 0x000C2909
    goto loc_000C28F0;  // 000C28EB jmp 0x000C28F0
loc_000C28F0:
    c.esi = c.eax + 0x170u;  // 000C28F0 lea esi, [eax+0x170]
    c.edi = c.eax;  // 000C28F6 mov edi, eax
    c.eax = R32(c.eax + 0x1B4u);  // 000C28F8 mov eax, [eax+0x1B4]
    ua = c.eax;
    c.ecx = 0x10u;  // 000C2900 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000C2905 rep movsd
    if (ua != 0) goto loc_000C28F0;  // 000C2907 jnz 0x000C28F0
loc_000C2909:
    c.ebx = R32(c.esp + 0x44u);  // 000C2909 mov ebx, [esp+0x44]
    c.eax = R32(c.ebx);  // 000C290D mov eax, [ebx]
    if (c.eax == 0) goto loc_000C291A;  // 000C2911 jz 0x000C291A
loc_000C2913:
    c.eax = R32(c.eax + 0x8u);  // 000C2913 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000C2913;  // 000C2918 jnz 0x000C2913
loc_000C291A:
    c.esi = R32(c.ebx + 0x4u);  // 000C291A mov esi, [ebx+0x04]
    ua = c.esi;
    c.edi = R32(c.esp + 0x14u);  // 000C291F mov edi, [esp+0x14]
    if (ua == 0) goto loc_000C2934;  // 000C2923 jz 0x000C2934
loc_000C2925:
    Push(c, c.edi);  // 000C2925 push edi
    c.ecx = c.esi;  // 000C2926 mov ecx, esi
    CallAt(c, 0x000B9300, 0x000C292D);  // 000C2928 call 0x000B9300
    c.esi = R32(c.esi + 0x8u);  // 000C292D mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2925;  // 000C2932 jnz 0x000C2925
loc_000C2934:
    c.eax = R32(c.ebx + 0x8u);  // 000C2934 mov eax, [ebx+0x08]
    if (c.eax == 0) goto loc_000C2947;  // 000C2939 jz 0x000C2947
    goto loc_000C2940;  // 000C293B jmp 0x000C2940
loc_000C2940:
    c.eax = R32(c.eax + 0x8u);  // 000C2940 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000C2940;  // 000C2945 jnz 0x000C2940
loc_000C2947:
    c.eax = R32(c.ebx + 0xCu);  // 000C2947 mov eax, [ebx+0x0C]
    if (c.eax == 0) goto loc_000C2957;  // 000C294C jz 0x000C2957
    // 000C294E mov edi, edi (filler)
loc_000C2950:
    c.eax = R32(c.eax + 0x8u);  // 000C2950 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000C2950;  // 000C2955 jnz 0x000C2950
loc_000C2957:
    c.esi = R32(c.ebx + 0x10u);  // 000C2957 mov esi, [ebx+0x10]
    if (c.esi == 0) goto loc_000C2977;  // 000C295C jz 0x000C2977
    // 000C295E mov edi, edi (filler)
loc_000C2960:
    c.edx = R32(c.esi + 0x4u);  // 000C2960 mov edx, [esi+0x04]
    c.ecx = R32(c.esi + 0xCu);  // 000C2963 mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 000C2966 mov eax, [ecx]
    Push(c, c.edi);  // 000C2968 push edi
    Push(c, c.edx);  // 000C2969 push edx
    c.edx = R32(c.esi);  // 000C296A mov edx, [esi]
    Push(c, c.edx);  // 000C296C push edx
    CallAt(c, R32(c.eax + 0x4u), 0x000C2970);  // 000C296D call [eax+0x04]
    c.esi = R32(c.esi + 0x8u);  // 000C2970 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2960;  // 000C2975 jnz 0x000C2960
loc_000C2977:
    c.eax = R32(c.ebx + 0x14u);  // 000C2977 mov eax, [ebx+0x14]
    if (c.eax == 0) goto loc_000C2987;  // 000C297C jz 0x000C2987
    // 000C297E mov edi, edi (filler)
loc_000C2980:
    c.eax = R32(c.eax + 0x8u);  // 000C2980 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000C2980;  // 000C2985 jnz 0x000C2980
loc_000C2987:
    c.esi = R32(c.ebx + 0x18u);  // 000C2987 mov esi, [ebx+0x18]
    if (c.esi == 0) goto loc_000C299F;  // 000C298C jz 0x000C299F
    // 000C298E mov edi, edi (filler)
loc_000C2990:
    Push(c, c.edi);  // 000C2990 push edi
    c.ecx = c.esi;  // 000C2991 mov ecx, esi
    CallAt(c, 0x000B7020, 0x000C2998);  // 000C2993 call 0x000B7020
    c.esi = R32(c.esi + 0x8u);  // 000C2998 mov esi, [esi+0x08]
    if (c.esi != 0) goto loc_000C2990;  // 000C299D jnz 0x000C2990
loc_000C299F:
    c.eax = R32(c.ebx + 0x1Cu);  // 000C299F mov eax, [ebx+0x1C]
    ua = c.eax;
    c.edi = Pop(c);  // 000C29A4 pop edi
    c.esi = Pop(c);  // 000C29A5 pop esi
    c.ebp = Pop(c);  // 000C29A6 pop ebp
    c.ebx = Pop(c);  // 000C29A7 pop ebx
    if (ua == 0) goto loc_000C29B7;  // 000C29A8 jz 0x000C29B7
    // 000C29AA lea ebx, [ebx] (filler)
loc_000C29B0:
    c.eax = R32(c.eax + 0x8u);  // 000C29B0 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000C29B0;  // 000C29B5 jnz 0x000C29B0
loc_000C29B7:
    c.eax = R32(0x90A88Cu);  // 000C29B7 mov eax, [0x0090A88C]
    if (c.eax == 0) goto loc_000C29D7;  // 000C29BE jz 0x000C29D7
    Push(c, 0x5u);  // 000C29C0 push 0x05
    CallAt(c, c.eax, 0x000C29C4);  // 000C29C2 call eax
    c.eax = R32(0x90A88Cu);  // 000C29C4 mov eax, [0x0090A88C]
    c.esp = c.esp + 0x4u;  // 000C29C9 add esp, 0x04
    if (c.eax == 0) goto loc_000C29D7;  // 000C29CE jz 0x000C29D7
    Push(c, 0x2u);  // 000C29D0 push 0x02
    CallAt(c, c.eax, 0x000C29D4);  // 000C29D2 call eax
    c.esp = c.esp + 0x4u;  // 000C29D4 add esp, 0x04
loc_000C29D7:
    c.esp = c.esp + 0x30u;  // 000C29D7 add esp, 0x30
    return Ret(c, 0xC);  // 000C29DA ret 0x0C
}

// PhysBodyPair_AddContactPoint (000C2DE0)
void PhysBodyPair_AddContactPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000C2DE0 push ebp
    c.ebp = c.esp;  // 000C2DE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C2DE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 000C2DE6 sub esp, 0x38
    c.eax = R32(0x90A87Cu);  // 000C2DE9 mov eax, [0x0090A87C]
    c.edx = R32(c.eax + 0x34u);  // 000C2DEE mov edx, [eax+0x34]
    c.eax = R32(c.edx + 0x4u);  // 000C2DF1 mov eax, [edx+0x04]
    Push(c, c.esi);  // 000C2DF4 push esi
    c.esi = R32(c.edx + 0x8u);  // 000C2DF5 mov esi, [edx+0x08]
    ua = c.esi; ub = c.eax;
    Push(c, c.edi);  // 000C2DFA push edi
    if (int32_t(ua) >= int32_t(ub)) {  // 000C2DFB jl 0x000C2E01
        c.eax = 0u;  // 000C2DFD xor eax, eax
        goto loc_000C2E2B;  // 000C2DFF jmp 0x000C2E2B
    }
    c.edi = R32(c.edx);  // 000C2E01 mov edi, [edx]
    c.eax = c.esi;  // 000C2E03 mov eax, esi
    c.eax = c.eax << 7u;  // 000C2E05 shl eax, 0x07
    c.eax = c.eax + c.edi;  // 000C2E08 add eax, edi
    ua = c.eax;
    c.esi = c.esi + 0x1u;  // 000C2E0A lea esi, [esi+0x01]
    W32(c.edx + 0x8u, c.esi);  // 000C2E0D mov [edx+0x08], esi
    if (ua == 0) goto loc_000C2E2B;  // 000C2E10 jz 0x000C2E2B
    c.edx = c.eax + 0x60u;  // 000C2E12 lea edx, [eax+0x60]
    W32(c.edx, 0xFFFFFFFFu);  // 000C2E15 mov dword ptr [edx], 0xFFFFFFFF
    c.edx = c.edx + 0x8u;  // 000C2E1B add edx, 0x08
    W32(c.edx, 0xFFFFFFFFu);  // 000C2E1E mov dword ptr [edx], 0xFFFFFFFF
    W32(c.edx + 0x8u, 0xFFFFFFFFu);  // 000C2E24 mov dword ptr [edx+0x08], 0xFFFFFFFF
loc_000C2E2B:
    c.edx = R32(c.ecx + 0x28u);  // 000C2E2B mov edx, [ecx+0x28]
    W32(c.edx + 0x8u, R32(c.edx + 0x8u) + 1u);  // 000C2E2E inc [edx+0x08]
    c.esi = R32(c.edx + 0x4u);  // 000C2E31 mov esi, [edx+0x04]
    if (c.esi != 0) {  // 000C2E36 jz 0x000C2E3C
        W32(c.esi, c.eax);  // 000C2E38 mov [esi], eax
        goto loc_000C2E3E;  // 000C2E3A jmp 0x000C2E3E
    }
    W32(c.edx, c.eax);  // 000C2E3C mov [edx], eax
loc_000C2E3E:
    W32(c.edx + 0x4u, c.eax);  // 000C2E3E mov [edx+0x04], eax
    c.edx = R32(c.ebp + 0x8u);  // 000C2E41 mov edx, [ebp+0x08]
    W32(c.eax, 0x0u);  // 000C2E44 mov dword ptr [eax], 0x00
    W8(c.eax + 0x5Cu, uint8_t(0x0u));  // 000C2E4A mov byte ptr [eax+0x5C], 0x00
    c.ecx = R32(c.ecx);  // 000C2E4E mov ecx, [ecx]
    ua = c.ecx; ub = c.edx;
    c.ecx = R32(c.ebp + 0x10u);  // 000C2E52 mov ecx, [ebp+0x10]
    c.edx = R32(c.ebp + 0x14u);  // 000C2E55 mov edx, [ebp+0x14]
    if (ua == ub) {  // 000C2E58 jnz 0x000C2ED1
        c.xmm[0] = M128(c.edx);  // 000C2E5A movups xmm0, [edx]
        c.edx = R32(c.ebp + 0x18u);  // 000C2E5D mov edx, [ebp+0x18]
        M128(c.esp + 0x20u) = c.xmm[0];  // 000C2E60 movaps [esp+0x20], xmm0
        c.xmm[0] = M128(c.ecx);  // 000C2E65 movups xmm0, [ecx]
        M128(c.esp + 0x10u) = c.xmm[0];  // 000C2E68 movaps [esp+0x10], xmm0
        c.xmm[0] = M128(c.edx);  // 000C2E6D movups xmm0, [edx]
        c.edx = R32(c.esp + 0x10u);  // 000C2E70 mov edx, [esp+0x10]
        c.ecx = c.eax + 0x20u;  // 000C2E74 lea ecx, [eax+0x20]
        W32(c.ecx, c.edx);  // 000C2E77 mov [ecx], edx
        c.edx = R32(c.esp + 0x14u);  // 000C2E79 mov edx, [esp+0x14]
        W32(c.ecx + 0x4u, c.edx);  // 000C2E7D mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x18u);  // 000C2E80 mov edx, [esp+0x18]
        W32(c.ecx + 0x8u, c.edx);  // 000C2E84 mov [ecx+0x08], edx
        c.edx = R32(c.esp + 0x1Cu);  // 000C2E87 mov edx, [esp+0x1C]
        W32(c.ecx + 0xCu, c.edx);  // 000C2E8B mov [ecx+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 000C2E8E mov edx, [esp+0x20]
        c.ecx = c.eax + 0x30u;  // 000C2E92 lea ecx, [eax+0x30]
        W32(c.ecx, c.edx);  // 000C2E95 mov [ecx], edx
        c.edx = R32(c.esp + 0x24u);  // 000C2E97 mov edx, [esp+0x24]
        W32(c.ecx + 0x4u, c.edx);  // 000C2E9B mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x28u);  // 000C2E9E mov edx, [esp+0x28]
        W32(c.ecx + 0x8u, c.edx);  // 000C2EA2 mov [ecx+0x08], edx
        c.edx = R32(c.esp + 0x2Cu);  // 000C2EA5 mov edx, [esp+0x2C]
        W32(c.ecx + 0xCu, c.edx);  // 000C2EA9 mov [ecx+0x0C], edx
        M128(c.esp + 0x30u) = c.xmm[0];  // 000C2EAC movaps [esp+0x30], xmm0
        c.edx = R32(c.esp + 0x30u);  // 000C2EB1 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x10u;  // 000C2EB5 lea ecx, [eax+0x10]
        W32(c.ecx, c.edx);  // 000C2EB8 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 000C2EBA mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 000C2EBE mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 000C2EC1 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 000C2EC5 mov [ecx+0x08], edx
        c.edx = R32(c.esp + 0x3Cu);  // 000C2EC8 mov edx, [esp+0x3C]
        W32(c.ecx + 0xCu, c.edx);  // 000C2ECC mov [ecx+0x0C], edx
        goto loc_000C2F50;  // 000C2ECF jmp 0x000C2F50
    }
    c.xmm[0] = M128(c.ecx);  // 000C2ED1 movups xmm0, [ecx]
    c.xmm[1] = M128(0x7CE310u);  // 000C2ED4 movaps xmm1, [0x007CE310]
    c.ecx = R32(c.ebp + 0x18u);  // 000C2EDB mov ecx, [ebp+0x18]
    M128(c.esp + 0x20u) = c.xmm[0];  // 000C2EDE movaps [esp+0x20], xmm0
    c.xmm[0] = M128(c.edx);  // 000C2EE3 movups xmm0, [edx]
    M128(c.esp + 0x30u) = c.xmm[0];  // 000C2EE6 movaps [esp+0x30], xmm0
    c.xmm[0] = M128(c.ecx);  // 000C2EEB movups xmm0, [ecx]
    c.ecx = R32(c.esp + 0x30u);  // 000C2EEE mov ecx, [esp+0x30]
    c.edx = c.eax + 0x20u;  // 000C2EF2 lea edx, [eax+0x20]
    W32(c.edx, c.ecx);  // 000C2EF5 mov [edx], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000C2EF7 mov ecx, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 000C2EFB mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000C2EFE mov ecx, [esp+0x38]
    W32(c.edx + 0x8u, c.ecx);  // 000C2F02 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000C2F05 mov ecx, [esp+0x3C]
    W32(c.edx + 0xCu, c.ecx);  // 000C2F09 mov [edx+0x0C], ecx
    c.ecx = R32(c.esp + 0x20u);  // 000C2F0C mov ecx, [esp+0x20]
    c.edx = c.eax + 0x30u;  // 000C2F10 lea edx, [eax+0x30]
    W32(c.edx, c.ecx);  // 000C2F13 mov [edx], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000C2F15 mov ecx, [esp+0x24]
    W32(c.edx + 0x4u, c.ecx);  // 000C2F19 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x28u);  // 000C2F1C mov ecx, [esp+0x28]
    W32(c.edx + 0x8u, c.ecx);  // 000C2F20 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000C2F23 mov ecx, [esp+0x2C]
    W32(c.edx + 0xCu, c.ecx);  // 000C2F27 mov [edx+0x0C], ecx
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000C2F2A xorps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[1];  // 000C2F2D movaps [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x10u);  // 000C2F32 mov ecx, [esp+0x10]
    c.edx = c.eax + 0x10u;  // 000C2F36 lea edx, [eax+0x10]
    W32(c.edx, c.ecx);  // 000C2F39 mov [edx], ecx
    c.ecx = R32(c.esp + 0x14u);  // 000C2F3B mov ecx, [esp+0x14]
    W32(c.edx + 0x4u, c.ecx);  // 000C2F3F mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x18u);  // 000C2F42 mov ecx, [esp+0x18]
    W32(c.edx + 0x8u, c.ecx);  // 000C2F46 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000C2F49 mov ecx, [esp+0x1C]
    W32(c.edx + 0xCu, c.ecx);  // 000C2F4D mov [edx+0x0C], ecx
loc_000C2F50:
    LoadSS(c, 0, R32(c.ebp + 0x1Cu));  // 000C2F50 movss xmm0, dword ptr [ebp+0x1C]
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 000C2F55 movss [eax+0x50], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x20u));  // 000C2F5A movss xmm0, dword ptr [ebp+0x20]
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 000C2F5F movss [eax+0x54], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x24u));  // 000C2F64 movss xmm0, dword ptr [ebp+0x24]
    c.edi = Pop(c);  // 000C2F69 pop edi
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 000C2F6A movss [eax+0x58], xmm0
    c.esi = Pop(c);  // 000C2F6F pop esi
    c.esp = c.ebp;  // 000C2F70 mov esp, ebp
    c.ebp = Pop(c);  // 000C2F72 pop ebp
    return Ret(c, 0x20);  // 000C2F73 ret 0x20
}

// PhysContactPair_UpdateContacts (000C2F80)
void PhysContactPair_UpdateContacts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000C2F80 push ebp
    c.ebp = c.esp;  // 000C2F81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C2F83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE4u;  // 000C2F86 sub esp, 0xE4
    c.eax = R32(c.ecx + 0x28u);  // 000C2F8C mov eax, [ecx+0x28]
    Push(c, c.ebx);  // 000C2F8F push ebx
    Push(c, c.esi);  // 000C2F90 push esi
    c.esi = R32(c.eax);  // 000C2F91 mov esi, [eax]
    ua = c.esi;
    Push(c, c.edi);  // 000C2F95 push edi
    W32(c.esp + 0x18u, c.ecx);  // 000C2F96 mov [esp+0x18], ecx
    if (ua == 0) goto loc_000C34CE;  // 000C2F9A jz 0x000C34CE
    c.ebx = R32(c.ebp + 0x8u);  // 000C2FA0 mov ebx, [ebp+0x08]
loc_000C2FA3:
    c.ecx = R32(c.esp + 0x18u);  // 000C2FA3 mov ecx, [esp+0x18]
    c.edx = R32(c.ecx + 0x24u);  // 000C2FA7 mov edx, [ecx+0x24]
    c.edi = R32(c.edx);  // 000C2FAA mov edi, [edx]
    ua = c.edi;
    LoadSS(c, 0, R32(0x83EB70u));  // 000C2FAE movss xmm0, dword ptr [0x0083EB70]
    W32(c.esp + 0x14u, 0x0u);  // 000C2FB6 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000C2FBE movss [esp+0x1C], xmm0
    if (ua == 0) goto loc_000C3027;  // 000C2FC4 jz 0x000C3027
loc_000C2FC6:
    Push(c, c.esi);  // 000C2FC6 push esi
    c.ecx = c.edi;  // 000C2FC7 mov ecx, edi
    CallAt(c, 0x000C2D10, 0x000C2FCE);  // 000C2FC9 call 0x000C2D10
    FstpF(c, c.esp + 0x3Cu);  // 000C2FCE fstp [esp+0x3C]
    c.eax = R32(c.esp + 0x14u);  // 000C2FD2 mov eax, [esp+0x14]
    ua = c.eax;
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000C2FD8 movss xmm0, dword ptr [esp+0x3C]
    if (ua != 0) {  // 000C2FDE jz 0x000C2FEB
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000C2FE0 movss xmm1, dword ptr [esp+0x1C]
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_000C2FF5;  // 000C2FE9 jbe 0x000C2FF5
    }
    W32(c.esp + 0x14u, c.edi);  // 000C2FEB mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000C2FEF movss [esp+0x1C], xmm0
loc_000C2FF5:
    c.edi = R32(c.edi);  // 000C2FF5 mov edi, [edi]
    if (c.edi != 0) goto loc_000C2FC6;  // 000C2FF9 jnz 0x000C2FC6
    c.eax = R32(c.esp + 0x14u);  // 000C2FFB mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_000C3027;  // 000C3001 jz 0x000C3027
    c.ecx = R32(c.eax + 0x60u);  // 000C3003 mov ecx, [eax+0x60]
    W32(c.esi + 0x60u, c.ecx);  // 000C3006 mov [esi+0x60], ecx
    c.edx = R32(c.eax + 0x64u);  // 000C3009 mov edx, [eax+0x64]
    W32(c.esi + 0x64u, c.edx);  // 000C300C mov [esi+0x64], edx
    c.ecx = R32(c.eax + 0x68u);  // 000C300F mov ecx, [eax+0x68]
    W32(c.esi + 0x68u, c.ecx);  // 000C3012 mov [esi+0x68], ecx
    c.edx = R32(c.eax + 0x6Cu);  // 000C3015 mov edx, [eax+0x6C]
    W32(c.esi + 0x6Cu, c.edx);  // 000C3018 mov [esi+0x6C], edx
    c.ecx = R32(c.eax + 0x70u);  // 000C301B mov ecx, [eax+0x70]
    W32(c.esi + 0x70u, c.ecx);  // 000C301E mov [esi+0x70], ecx
    c.edx = R32(c.eax + 0x74u);  // 000C3021 mov edx, [eax+0x74]
    W32(c.esi + 0x74u, c.edx);  // 000C3024 mov [esi+0x74], edx
loc_000C3027:
    c.ecx = R32(c.esp + 0x18u);  // 000C3027 mov ecx, [esp+0x18]
    c.edx = R32(c.ecx);  // 000C302B mov edx, [ecx]
    c.eax = c.esi + 0x20u;  // 000C302D lea eax, [esi+0x20]
    Push(c, c.eax);  // 000C3030 push eax
    Push(c, c.edx);  // 000C3031 push edx
    c.eax = c.esp + 0xC8u;  // 000C3032 lea eax, [esp+0xC8]
    Push(c, c.eax);  // 000C3039 push eax
    CallAt(c, 0x0002AC30, 0x000C303F);  // 000C303A call 0x0002AC30
    c.edx = R32(c.esp + 0x24u);  // 000C303F mov edx, [esp+0x24]
    c.eax = R32(c.edx + 0x4u);  // 000C3043 mov eax, [edx+0x04]
    c.ecx = c.esi + 0x30u;  // 000C3046 lea ecx, [esi+0x30]
    Push(c, c.ecx);  // 000C3049 push ecx
    Push(c, c.eax);  // 000C304A push eax
    c.ecx = c.esp + 0xC4u;  // 000C304B lea ecx, [esp+0xC4]
    Push(c, c.ecx);  // 000C3052 push ecx
    CallAt(c, 0x0002AC30, 0x000C3058);  // 000C3053 call 0x0002AC30
    c.eax = R32(c.ebx + 0x2BCu);  // 000C3058 mov eax, [ebx+0x2BC]
    c.edx = R32(c.ebx + 0x2B8u);  // 000C305E mov edx, [ebx+0x2B8]
    c.eax = c.eax + 0xFu;  // 000C3064 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000C3067 and eax, 0xFFFFFFF0
    c.ecx = c.eax + 0xA0u;  // 000C306A lea ecx, [eax+0xA0]
    c.esp = c.esp + 0x18u;  // 000C3070 add esp, 0x18
    if (c.ecx > c.edx) goto loc_000C3089;  // 000C3075 jnbe 0x000C3089
    ua = c.eax;
    W32(c.ebx + 0x2BCu, c.ecx);  // 000C3079 mov [ebx+0x2BC], ecx
    if (ua == 0) goto loc_000C3089;  // 000C307F jz 0x000C3089
    c.edi = c.eax;  // 000C3081 mov edi, eax
    W32(c.esp + 0x14u, c.edi);  // 000C3083 mov [esp+0x14], edi
    goto loc_000C3095;  // 000C3087 jmp 0x000C3095
loc_000C3089:
    W32(c.esp + 0x14u, 0x0u);  // 000C3089 mov dword ptr [esp+0x14], 0x00
    c.edi = R32(c.esp + 0x14u);  // 000C3091 mov edi, [esp+0x14]
loc_000C3095:
    c.edx = R32(c.ebx + 0x2D4u);  // 000C3095 mov edx, [ebx+0x2D4]
    c.eax = R32(c.ebx + 0x2D0u);  // 000C309B mov eax, [ebx+0x2D0]
    c.edx = c.edx + 1u;  // 000C30A1 inc edx
    ua = c.eax;
    W32(c.ebx + 0x2D4u, c.edx);  // 000C30A4 mov [ebx+0x2D4], edx
    if (ua != 0) {  // 000C30AA jz 0x000C30B0
        W32(c.eax, c.edi);  // 000C30AC mov [eax], edi
        goto loc_000C30B6;  // 000C30AE jmp 0x000C30B6
    }
    W32(c.ebx + 0x2CCu, c.edi);  // 000C30B0 mov [ebx+0x2CC], edi
loc_000C30B6:
    W32(c.ebx + 0x2D0u, c.edi);  // 000C30B6 mov [ebx+0x2D0], edi
    W32(c.edi, 0x0u);  // 000C30BC mov dword ptr [edi], 0x00
    c.edx = R32(0x7CE370u);  // 000C30C2 mov edx, [0x007CE370]
    c.ecx = R32(0x7CE378u);  // 000C30C8 mov ecx, [0x007CE378]
    c.eax = R32(0x7CE374u);  // 000C30CE mov eax, [0x007CE374]
    W32(c.esp + 0x70u, c.edx);  // 000C30D3 mov [esp+0x70], edx
    c.edx = R32(0x7CE37Cu);  // 000C30D7 mov edx, [0x007CE37C]
    W32(c.esp + 0x78u, c.ecx);  // 000C30DD mov [esp+0x78], ecx
    W32(c.esp + 0x74u, c.eax);  // 000C30E1 mov [esp+0x74], eax
    W32(c.esp + 0x7Cu, c.edx);  // 000C30E5 mov [esp+0x7C], edx
    c.ecx = c.esp + 0x70u;  // 000C30E9 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 000C30ED push ecx
    c.edx = c.esi + 0x60u;  // 000C30EE lea edx, [esi+0x60]
    Push(c, c.edx);  // 000C30F1 push edx
    c.eax = c.esi + 0x10u;  // 000C30F2 lea eax, [esi+0x10]
    Push(c, c.eax);  // 000C30F5 push eax
    c.eax = c.esp + 0xBCu;  // 000C30F6 lea eax, [esp+0xBC]
    Push(c, c.eax);  // 000C30FD push eax
    c.eax = R32(c.esp + 0x28u);  // 000C30FE mov eax, [esp+0x28]
    c.ecx = R32(c.eax + 0x4u);  // 000C3102 mov ecx, [eax+0x04]
    c.eax = R32(c.eax);  // 000C3105 mov eax, [eax]
    Push(c, c.ecx);  // 000C3107 push ecx
    c.edx = c.esp + 0xD4u;  // 000C3108 lea edx, [esp+0xD4]
    Push(c, c.edx);  // 000C310F push edx
    Push(c, c.eax);  // 000C3110 push eax
    c.ecx = c.edi;  // 000C3111 mov ecx, edi
    CallAt(c, 0x000BDDD0, 0x000C3118);  // 000C3113 call 0x000BDDD0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x5Cu)));  // 000C3118 mov al, byte ptr [esi+0x5C]
    if ((c.eax & 0xFF) != 0) {  // 000C311D jz 0x000C313B
        c.ecx = c.esi + 0x40u;  // 000C311F lea ecx, [esi+0x40]
        c.eax = R32(c.ecx);  // 000C3122 mov eax, [ecx]
        c.edx = c.edi + 0x50u;  // 000C3124 lea edx, [edi+0x50]
        W32(c.edx, c.eax);  // 000C3127 mov [edx], eax
        c.eax = R32(c.ecx + 0x4u);  // 000C3129 mov eax, [ecx+0x04]
        W32(c.edx + 0x4u, c.eax);  // 000C312C mov [edx+0x04], eax
        c.eax = R32(c.ecx + 0x8u);  // 000C312F mov eax, [ecx+0x08]
        W32(c.edx + 0x8u, c.eax);  // 000C3132 mov [edx+0x08], eax
        c.ecx = R32(c.ecx + 0xCu);  // 000C3135 mov ecx, [ecx+0x0C]
        W32(c.edx + 0xCu, c.ecx);  // 000C3138 mov [edx+0x0C], ecx
    }
    LoadSS(c, 0, R32(0x83EB74u));  // 000C313B movss xmm0, dword ptr [0x0083EB74]
    c.edx = R32(c.ebp + 0xCu);  // 000C3143 mov edx, [ebp+0x0C]
    W32(c.edi + 0x60u, c.xmm[0].u[0]);  // 000C3146 movss [edi+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 000C314B xorps xmm0, xmm0
    W32(c.edi + 0x64u, c.xmm[0].u[0]);  // 000C314E movss [edi+0x64], xmm0
    c.eax = R32(c.esi + 0x58u);  // 000C3153 mov eax, [esi+0x58]
    c.ecx = R32(c.esi + 0x54u);  // 000C3156 mov ecx, [esi+0x54]
    Push(c, c.edx);  // 000C3159 push edx
    Push(c, c.eax);  // 000C315A push eax
    Push(c, c.ecx);  // 000C315B push ecx
    c.ecx = c.edi;  // 000C315C mov ecx, edi
    CallAt(c, 0x000C2BB0, 0x000C3163);  // 000C315E call 0x000C2BB0
    LoadSS(c, 0, R32(0x83EFFCu));  // 000C3163 movss xmm0, dword ptr [0x0083EFFC]
    if (c.xmm[0].f[0] > F(c.esi + 0x50u)) goto loc_000C34DF;  // 000C316F jnbe 0x000C34DF
    c.edx = c.esp + 0x20u;  // 000C3175 lea edx, [esp+0x20]
    Push(c, c.edx);  // 000C3179 push edx
    c.ecx = c.edi;  // 000C317A mov ecx, edi
    CallAt(c, 0x000BCA50, 0x000C3181);  // 000C317C call 0x000BCA50
    c.xmm[1] = M128(c.esp + 0x20u);  // 000C3181 movaps xmm1, [esp+0x20]
    c.xmm[2] = M128(c.esi + 0x10u);  // 000C3186 movaps xmm2, [esi+0x10]
    c.xmm[0] = c.xmm[1];  // 000C318A movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[2]);  // 000C318D mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000C3190 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000C3193 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 000C3197 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000C319A shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C319E addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C31A2 addss xmm0, xmm3
    M128(c.esp + 0xD0u) = c.xmm[0];  // 000C31A6 movaps [esp+0xD0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD0u));  // 000C31AE movss xmm0, dword ptr [esp+0xD0]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000C31B7 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 000C31BB mulps xmm0, xmm2
    SubPs(c.xmm[1], c.xmm[0]);  // 000C31BE subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000C31C1 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000C31C4 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000C31C7 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000C31CA movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000C31CD shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000C31D1 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C31D5 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C31D9 addss xmm0, xmm2
    c.xmm[2] = M128(0x7CE370u);  // 000C31DD movaps xmm2, [0x007CE370]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x20u) = c.xmm[1];  // 000C31E7 movaps [esp+0x20], xmm1
    M128(c.esp + 0xA0u) = c.xmm[0];  // 000C31EC movaps [esp+0xA0], xmm0
    if (!((fa < fb || fa > fb))) {  // 000C31F4 jnz 0x000C3224
        c.eax = R32(c.esp + 0xA0u);  // 000C31F6 mov eax, [esp+0xA0]
        c.ecx = R32(c.esp + 0xA4u);  // 000C31FD mov ecx, [esp+0xA4]
        c.edx = R32(c.esp + 0xA8u);  // 000C3204 mov edx, [esp+0xA8]
        W32(c.esp + 0x50u, c.eax);  // 000C320B mov [esp+0x50], eax
        c.eax = R32(c.esp + 0xACu);  // 000C320F mov eax, [esp+0xAC]
        W32(c.esp + 0x54u, c.ecx);  // 000C3216 mov [esp+0x54], ecx
        W32(c.esp + 0x58u, c.edx);  // 000C321A mov [esp+0x58], edx
        W32(c.esp + 0x5Cu, c.eax);  // 000C321E mov [esp+0x5C], eax
        goto loc_000C3262;  // 000C3222 jmp 0x000C3262
    }
    c.xmm[3] = M128(0x7CE360u);  // 000C3224 movaps xmm3, [0x007CE360]
    M128(c.esp + 0x60u) = c.xmm[0];  // 000C322B movaps [esp+0x60], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000C3230 rsqrtss xmm2, xmm0
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 000C3234 movss [esp+0x60], xmm2
    c.xmm[2] = M128(c.esp + 0x60u);  // 000C323A movaps xmm2, [esp+0x60]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C323F mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000C3243 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000C3246 mulss xmm4, xmm2
    c.xmm[2] = M128(0x7CE350u);  // 000C324A movaps xmm2, [0x007CE350]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000C3251 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000C3255 mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000C3259 mulss xmm2, xmm3
    M128(c.esp + 0x50u) = c.xmm[2];  // 000C325D movaps [esp+0x50], xmm2
loc_000C3262:
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 000C3262 movss xmm2, dword ptr [esp+0x50]
    LoadSS(c, 0, R32(0x83ED50u));  // 000C3268 movss xmm0, dword ptr [0x0083ED50]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_000C337C;  // 000C3273 jbe 0x000C337C
    c.ecx = c.esp + 0xE0u;  // 000C3279 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 000C3280 push ecx
    c.ecx = c.edi;  // 000C3281 mov ecx, edi
    CallAt(c, 0x000BC990, 0x000C3288);  // 000C3283 call 0x000BC990
    c.edx = R32(c.eax);  // 000C3288 mov edx, [eax]
    c.xmm[2] = M128(c.esi + 0x10u);  // 000C328A movaps xmm2, [esi+0x10]
    W32(c.esp + 0x20u, c.edx);  // 000C328E mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 000C3292 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 000C3295 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 000C3299 mov edx, [eax+0x08]
    W32(c.esp + 0x28u, c.edx);  // 000C329C mov [esp+0x28], edx
    c.eax = R32(c.eax + 0xCu);  // 000C32A0 mov eax, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 000C32A3 mov [esp+0x2C], eax
    c.xmm[1] = M128(c.esp + 0x20u);  // 000C32A7 movaps xmm1, [esp+0x20]
    c.xmm[0] = c.xmm[1];  // 000C32AC movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[2]);  // 000C32AF mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000C32B2 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000C32B5 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 000C32B9 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000C32BC shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C32C0 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C32C4 addss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 000C32C8 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000C32CB shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000C32CF mulps xmm2, xmm3
    SubPs(c.xmm[1], c.xmm[2]);  // 000C32D2 subps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 000C32D5 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000C32D8 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000C32DB movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000C32DE movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000C32E1 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000C32E5 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C32E9 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C32ED addss xmm0, xmm2
    c.xmm[2] = M128(0x7CE370u);  // 000C32F1 movaps xmm2, [0x007CE370]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x20u) = c.xmm[1];  // 000C32FB movaps [esp+0x20], xmm1
    M128(c.esp + 0x90u) = c.xmm[0];  // 000C3300 movaps [esp+0x90], xmm0
    if (!((fa < fb || fa > fb))) {  // 000C3308 jnz 0x000C3338
        c.ecx = R32(c.esp + 0x90u);  // 000C330A mov ecx, [esp+0x90]
        c.edx = R32(c.esp + 0x94u);  // 000C3311 mov edx, [esp+0x94]
        c.eax = R32(c.esp + 0x98u);  // 000C3318 mov eax, [esp+0x98]
        W32(c.esp + 0x40u, c.ecx);  // 000C331F mov [esp+0x40], ecx
        c.ecx = R32(c.esp + 0x9Cu);  // 000C3323 mov ecx, [esp+0x9C]
        W32(c.esp + 0x44u, c.edx);  // 000C332A mov [esp+0x44], edx
        W32(c.esp + 0x48u, c.eax);  // 000C332E mov [esp+0x48], eax
        W32(c.esp + 0x4Cu, c.ecx);  // 000C3332 mov [esp+0x4C], ecx
        goto loc_000C3376;  // 000C3336 jmp 0x000C3376
    }
    c.xmm[3] = M128(0x7CE360u);  // 000C3338 movaps xmm3, [0x007CE360]
    M128(c.esp + 0x60u) = c.xmm[0];  // 000C333F movaps [esp+0x60], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000C3344 rsqrtss xmm2, xmm0
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 000C3348 movss [esp+0x60], xmm2
    c.xmm[2] = M128(c.esp + 0x60u);  // 000C334E movaps xmm2, [esp+0x60]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C3353 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000C3357 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000C335A mulss xmm4, xmm2
    c.xmm[2] = M128(0x7CE350u);  // 000C335E movaps xmm2, [0x007CE350]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000C3365 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000C3369 mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000C336D mulss xmm2, xmm3
    M128(c.esp + 0x40u) = c.xmm[2];  // 000C3371 movaps [esp+0x40], xmm2
loc_000C3376:
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 000C3376 movss xmm2, dword ptr [esp+0x40]
loc_000C337C:
    if (!(c.xmm[2].f[0] > F(0x83ED50u))) goto loc_000C34C4;  // 000C3383 jbe 0x000C34C4
    LoadSS(c, 0, R32(0x83EB20u));  // 000C3389 movss xmm0, dword ptr [0x0083EB20]
    c.edi = R32(c.ebx + 0x2BCu);  // 000C3391 mov edi, [ebx+0x2BC]
    c.ecx = R32(c.ebx + 0x2B8u);  // 000C3397 mov ecx, [ebx+0x2B8]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000C339D divss xmm0, xmm2
    c.edi = c.edi + 0xFu;  // 000C33A1 add edi, 0x0F
    c.edi = c.edi & 0xFFFFFFF0u;  // 000C33A4 and edi, 0xFFFFFFF0
    c.eax = c.edi + 0xA0u;  // 000C33A7 lea eax, [edi+0xA0]
    ua = c.eax; ub = c.ecx;
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000C33AF shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000C33B3 mulps xmm1, xmm0
    M128(c.esp + 0x20u) = c.xmm[1];  // 000C33B6 movaps [esp+0x20], xmm1
    if (ua <= ub) {  // 000C33BB jnbe 0x000C33C7
        ua = c.edi;
        W32(c.ebx + 0x2BCu, c.eax);  // 000C33BF mov [ebx+0x2BC], eax
        if (ua != 0) goto loc_000C33C9;  // 000C33C5 jnz 0x000C33C9
    }
    c.edi = 0u;  // 000C33C7 xor edi, edi
loc_000C33C9:
    c.edx = R32(c.ebx + 0x2D4u);  // 000C33C9 mov edx, [ebx+0x2D4]
    c.eax = R32(c.ebx + 0x2D0u);  // 000C33CF mov eax, [ebx+0x2D0]
    c.edx = c.edx + 1u;  // 000C33D5 inc edx
    ua = c.eax;
    W32(c.ebx + 0x2D4u, c.edx);  // 000C33D8 mov [ebx+0x2D4], edx
    if (ua != 0) {  // 000C33DE jz 0x000C33E4
        W32(c.eax, c.edi);  // 000C33E0 mov [eax], edi
        goto loc_000C33EA;  // 000C33E2 jmp 0x000C33EA
    }
    W32(c.ebx + 0x2CCu, c.edi);  // 000C33E4 mov [ebx+0x2CC], edi
loc_000C33EA:
    W32(c.ebx + 0x2D0u, c.edi);  // 000C33EA mov [ebx+0x2D0], edi
    W32(c.edi, 0x0u);  // 000C33F0 mov dword ptr [edi], 0x00
    c.eax = R32(0x7CE374u);  // 000C33F6 mov eax, [0x007CE374]
    c.edx = R32(0x7CE370u);  // 000C33FB mov edx, [0x007CE370]
    c.ecx = R32(0x7CE378u);  // 000C3401 mov ecx, [0x007CE378]
    W32(c.esp + 0x84u, c.eax);  // 000C3407 mov [esp+0x84], eax
    W32(c.esp + 0x80u, c.edx);  // 000C340E mov [esp+0x80], edx
    c.edx = R32(0x7CE37Cu);  // 000C3415 mov edx, [0x007CE37C]
    W32(c.esp + 0x88u, c.ecx);  // 000C341B mov [esp+0x88], ecx
    c.eax = c.esp + 0x80u;  // 000C3422 lea eax, [esp+0x80]
    Push(c, c.eax);  // 000C3429 push eax
    W32(c.esp + 0x90u, c.edx);  // 000C342A mov [esp+0x90], edx
    c.ecx = c.esi + 0x68u;  // 000C3431 lea ecx, [esi+0x68]
    Push(c, c.ecx);  // 000C3434 push ecx
    c.edx = c.esp + 0x28u;  // 000C3435 lea edx, [esp+0x28]
    Push(c, c.edx);  // 000C3439 push edx
    c.eax = c.esp + 0xBCu;  // 000C343A lea eax, [esp+0xBC]
    Push(c, c.eax);  // 000C3441 push eax
    c.eax = R32(c.esp + 0x28u);  // 000C3442 mov eax, [esp+0x28]
    c.ecx = R32(c.eax + 0x4u);  // 000C3446 mov ecx, [eax+0x04]
    c.eax = R32(c.eax);  // 000C3449 mov eax, [eax]
    Push(c, c.ecx);  // 000C344B push ecx
    c.edx = c.esp + 0xD4u;  // 000C344C lea edx, [esp+0xD4]
    Push(c, c.edx);  // 000C3453 push edx
    Push(c, c.eax);  // 000C3454 push eax
    c.ecx = c.edi;  // 000C3455 mov ecx, edi
    CallAt(c, 0x000BDDD0, 0x000C345C);  // 000C3457 call 0x000BDDD0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x5Cu)));  // 000C345C mov al, byte ptr [esi+0x5C]
    if ((c.eax & 0xFF) != 0) {  // 000C3461 jz 0x000C347F
        c.ecx = c.esi + 0x40u;  // 000C3463 lea ecx, [esi+0x40]
        c.eax = R32(c.ecx);  // 000C3466 mov eax, [ecx]
        c.edx = c.edi + 0x50u;  // 000C3468 lea edx, [edi+0x50]
        W32(c.edx, c.eax);  // 000C346B mov [edx], eax
        c.eax = R32(c.ecx + 0x4u);  // 000C346D mov eax, [ecx+0x04]
        W32(c.edx + 0x4u, c.eax);  // 000C3470 mov [edx+0x04], eax
        c.eax = R32(c.ecx + 0x8u);  // 000C3473 mov eax, [ecx+0x08]
        W32(c.edx + 0x8u, c.eax);  // 000C3476 mov [edx+0x08], eax
        c.ecx = R32(c.ecx + 0xCu);  // 000C3479 mov ecx, [ecx+0x0C]
        W32(c.edx + 0xCu, c.ecx);  // 000C347C mov [edx+0x0C], ecx
    }
    c.xmm[0] = X86Xmm{};  // 000C347F xorps xmm0, xmm0
    c.eax = R32(c.edi + 0x8Cu);  // 000C3482 mov eax, [edi+0x8C]
    c.edx = R32(c.esp + 0x14u);  // 000C3488 mov edx, [esp+0x14]
    W32(c.edi + 0x78u, c.xmm[0].u[0]);  // 000C348C movss [edi+0x78], xmm0
    W32(c.edi + 0x7Cu, c.xmm[0].u[0]);  // 000C3491 movss [edi+0x7C], xmm0
    W32(c.edi + 0x80u, c.xmm[0].u[0]);  // 000C3496 movss [edi+0x80], xmm0
    LoadSS(c, 1, R32(c.esi + 0x50u));  // 000C349E movss xmm1, dword ptr [esi+0x50]
    c.eax = c.eax | 0x1u;  // 000C34A3 or eax, 0x01
    W32(c.edi + 0x8Cu, c.eax);  // 000C34A6 mov [edi+0x8C], eax
    W32(c.edi + 0x88u, c.xmm[1].u[0]);  // 000C34AC movss [edi+0x88], xmm1
    W32(c.edi + 0x90u, c.edx);  // 000C34B4 mov [edi+0x90], edx
    W32(c.edi + 0x60u, c.xmm[0].u[0]);  // 000C34BA movss [edi+0x60], xmm0
    W32(c.edi + 0x64u, c.xmm[0].u[0]);  // 000C34BF movss [edi+0x64], xmm0
loc_000C34C4:
    c.esi = R32(c.esi);  // 000C34C4 mov esi, [esi]
    if (c.esi != 0) goto loc_000C2FA3;  // 000C34C8 jnz 0x000C2FA3
loc_000C34CE:
    c.eax = R32(c.esp + 0x18u);  // 000C34CE mov eax, [esp+0x18]
    c.eax = R32(c.eax + 0x24u);  // 000C34D2 mov eax, [eax+0x24]
    c.ecx = 0u;  // 000C34D5 xor ecx, ecx
    W32(c.eax, c.ecx);  // 000C34D7 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 000C34D9 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 000C34DC mov [eax+0x08], ecx
loc_000C34DF:
    c.edi = Pop(c);  // 000C34DF pop edi
    c.esi = Pop(c);  // 000C34E0 pop esi
    c.ebx = Pop(c);  // 000C34E1 pop ebx
    c.esp = c.ebp;  // 000C34E2 mov esp, ebp
    c.ebp = Pop(c);  // 000C34E4 pop ebp
    return Ret(c, 0x8);  // 000C34E5 ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C2220) { decomp::exact::PhysIsland_Solve(ctx); }
DECOMP_FUNC(000C2DE0) { decomp::exact::PhysBodyPair_AddContactPoint(ctx); }
DECOMP_FUNC(000C2F80) { decomp::exact::PhysContactPair_UpdateContacts(ctx); }
