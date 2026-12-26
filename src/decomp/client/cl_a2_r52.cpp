// client / cl, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// CL_Init (002F20A0): the client's one time init: every cl_, m_, fx_ and view cvar made (Cvar_Get), the mouse pitch and yaw scales set back to 0.7 (their sign kept), the client's console commands added, the renderer started (CL_InitRef), cl_running set to 1
void CL_Init(X86Context& c) {
    W32(0x92BDF0u, 0x0u);  // 002F20A0 mov dword ptr [0x0092BDF0], 0x00
    W32(0x92BE98u, 0x0u);  // 002F20AA mov dword ptr [0x0092BE98], 0x00
    CallAt(c, 0x002E23B0, 0x002F20B9);  // 002F20B4 call 0x002E23B0
    Push(c, 0x0u);  // 002F20B9 push 0x00
    Push(c, 0x82E098u);  // 002F20BB push 0x82E098
    Push(c, 0x834410u);  // 002F20C0 push 0x834410
    CallAt(c, 0x0029C2D0, 0x002F20CA);  // 002F20C5 call 0x0029C2D0
    Push(c, 0x100u);  // 002F20CA push 0x100
    Push(c, 0x82E098u);  // 002F20CF push 0x82E098
    Push(c, 0x834404u);  // 002F20D4 push 0x834404
    W32(0x934C68u, c.eax);  // 002F20D9 mov [0x00934C68], eax
    CallAt(c, 0x0029C2D0, 0x002F20E3);  // 002F20DE call 0x0029C2D0
    Push(c, 0x100u);  // 002F20E3 push 0x100
    Push(c, 0x82E098u);  // 002F20E8 push 0x82E098
    Push(c, 0x8343F8u);  // 002F20ED push 0x8343F8
    W32(0x95F4E4u, c.eax);  // 002F20F2 mov [0x0095F4E4], eax
    CallAt(c, 0x0029C2D0, 0x002F20FC);  // 002F20F7 call 0x0029C2D0
    Push(c, 0x0u);  // 002F20FC push 0x00
    Push(c, 0x82E098u);  // 002F20FE push 0x82E098
    Push(c, 0x8343ECu);  // 002F2103 push 0x8343EC
    W32(0x927DE4u, c.eax);  // 002F2108 mov [0x00927DE4], eax
    CallAt(c, 0x0029C2D0, 0x002F2112);  // 002F210D call 0x0029C2D0
    Push(c, 0x0u);  // 002F2112 push 0x00
    Push(c, 0x82E098u);  // 002F2114 push 0x82E098
    Push(c, 0x8343DCu);  // 002F2119 push 0x8343DC
    W32(0x9284E0u, c.eax);  // 002F211E mov [0x009284E0], eax
    CallAt(c, 0x0029C2D0, 0x002F2128);  // 002F2123 call 0x0029C2D0
    Push(c, 0x1u);  // 002F2128 push 0x01
    Push(c, 0x8343D8u);  // 002F212A push 0x8343D8
    Push(c, 0x8343CCu);  // 002F212F push 0x8343CC
    W32(0x929BF4u, c.eax);  // 002F2134 mov [0x00929BF4], eax
    CallAt(c, 0x0029C2D0, 0x002F213E);  // 002F2139 call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F213E add esp, 0x48
    Push(c, 0x1u);  // 002F2141 push 0x01
    Push(c, 0x8343D8u);  // 002F2143 push 0x8343D8
    Push(c, 0x8343BCu);  // 002F2148 push 0x8343BC
    W32(0x929B1Cu, c.eax);  // 002F214D mov [0x00929B1C], eax
    CallAt(c, 0x0029C2D0, 0x002F2157);  // 002F2152 call 0x0029C2D0
    Push(c, 0x0u);  // 002F2157 push 0x00
    Push(c, 0x8343B8u);  // 002F2159 push 0x8343B8
    Push(c, 0x8343A4u);  // 002F215E push 0x8343A4
    W32(0x934A60u, c.eax);  // 002F2163 mov [0x00934A60], eax
    CallAt(c, 0x0029C2D0, 0x002F216D);  // 002F2168 call 0x0029C2D0
    Push(c, 0x100u);  // 002F216D push 0x100
    Push(c, 0x82E098u);  // 002F2172 push 0x82E098
    Push(c, 0x834394u);  // 002F2177 push 0x834394
    W32(0x93E6B4u, c.eax);  // 002F217C mov [0x0093E6B4], eax
    CallAt(c, 0x0029C2D0, 0x002F2186);  // 002F2181 call 0x0029C2D0
    Push(c, 0x100u);  // 002F2186 push 0x100
    Push(c, 0x82E058u);  // 002F218B push 0x82E058
    Push(c, 0x82C538u);  // 002F2190 push 0x82C538
    W32(0x929C04u, c.eax);  // 002F2195 mov [0x00929C04], eax
    CallAt(c, 0x0029C2D0, 0x002F219F);  // 002F219A call 0x0029C2D0
    Push(c, 0x100u);  // 002F219F push 0x100
    Push(c, 0x82E098u);  // 002F21A4 push 0x82E098
    Push(c, 0x8351C0u);  // 002F21A9 push 0x8351C0
    W32(0x934C70u, c.eax);  // 002F21AE mov [0x00934C70], eax
    CallAt(c, 0x0029C2D0, 0x002F21B8);  // 002F21B3 call 0x0029C2D0
    Push(c, 0x100u);  // 002F21B8 push 0x100
    Push(c, 0x82E098u);  // 002F21BD push 0x82E098
    Push(c, 0x8351CCu);  // 002F21C2 push 0x8351CC
    W32(0x927B20u, c.eax);  // 002F21C7 mov [0x00927B20], eax
    CallAt(c, 0x0029C2D0, 0x002F21D1);  // 002F21CC call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F21D1 add esp, 0x48
    Push(c, 0x1u);  // 002F21D4 push 0x01
    Push(c, 0x82E098u);  // 002F21D6 push 0x82E098
    Push(c, 0x834380u);  // 002F21DB push 0x834380
    W32(0x9284D8u, c.eax);  // 002F21E0 mov [0x009284D8], eax
    CallAt(c, 0x0029C2D0, 0x002F21EA);  // 002F21E5 call 0x0029C2D0
    Push(c, 0x1u);  // 002F21EA push 0x01
    Push(c, 0x82E058u);  // 002F21EC push 0x82E058
    Push(c, 0x834370u);  // 002F21F1 push 0x834370
    W32(0x927DDCu, c.eax);  // 002F21F6 mov [0x00927DDC], eax
    CallAt(c, 0x0029C2D0, 0x002F2200);  // 002F21FB call 0x0029C2D0
    Push(c, 0x1u);  // 002F2200 push 0x01
    Push(c, 0x82E058u);  // 002F2202 push 0x82E058
    Push(c, 0x834360u);  // 002F2207 push 0x834360
    W32(0x929B58u, c.eax);  // 002F220C mov [0x00929B58], eax
    CallAt(c, 0x0029C2D0, 0x002F2216);  // 002F2211 call 0x0029C2D0
    c.xmm[2].f[0] = float(int32_t(R32(0x8DCE74u)));  // 002F2216 cvtsi2ss xmm2, [0x008DCE74]
    W32(0x933E40u, c.eax);  // 002F221E mov [0x00933E40], eax
    LoadSS(c, 0, R32(0x83EC30u));  // 002F2223 movss xmm0, dword ptr [0x0083EC30]
    LoadSS(c, 1, R32(0x83EBA8u));  // 002F222B movss xmm1, dword ptr [0x0083EBA8]
    c.ecx = R32(0x929B58u);  // 002F2233 mov ecx, [0x00929B58]
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 002F2239 divss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002F223D mulss xmm2, xmm1
    W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 002F2241 movss [ecx+0x1C], xmm2
    c.xmm[2].f[0] = float(int32_t(R32(0x8DCE78u)));  // 002F2246 cvtsi2ss xmm2, [0x008DCE78]
    Push(c, 0x1u);  // 002F224E push 0x01
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 002F2250 divss xmm2, xmm0
    Push(c, 0x82E098u);  // 002F2254 push 0x82E098
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002F2259 mulss xmm2, xmm1
    Push(c, 0x834350u);  // 002F225D push 0x834350
    W32(c.eax + 0x1Cu, c.xmm[2].u[0]);  // 002F2262 movss [eax+0x1C], xmm2
    CallAt(c, 0x0029C2D0, 0x002F226C);  // 002F2267 call 0x0029C2D0
    Push(c, 0x1u);  // 002F226C push 0x01
    Push(c, 0x82E058u);  // 002F226E push 0x82E058
    Push(c, 0x834344u);  // 002F2273 push 0x834344
    W32(0x92F5E8u, c.eax);  // 002F2278 mov [0x0092F5E8], eax
    CallAt(c, 0x0029C2D0, 0x002F2282);  // 002F227D call 0x0029C2D0
    Push(c, 0x1u);  // 002F2282 push 0x01
    Push(c, 0x82E058u);  // 002F2284 push 0x82E058
    Push(c, 0x83432Cu);  // 002F2289 push 0x83432C
    W32(0x93F808u, c.eax);  // 002F228E mov [0x0093F808], eax
    CallAt(c, 0x0029C2D0, 0x002F2298);  // 002F2293 call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F2298 add esp, 0x48
    Push(c, 0x100u);  // 002F229B push 0x100
    Push(c, 0x82E098u);  // 002F22A0 push 0x82E098
    Push(c, 0x8351A8u);  // 002F22A5 push 0x8351A8
    W32(0x929CD0u, c.eax);  // 002F22AA mov [0x00929CD0], eax
    CallAt(c, 0x0029C2D0, 0x002F22B4);  // 002F22AF call 0x0029C2D0
    Push(c, 0x100u);  // 002F22B4 push 0x100
    Push(c, 0x82E098u);  // 002F22B9 push 0x82E098
    Push(c, 0x835190u);  // 002F22BE push 0x835190
    W32(0x927DE8u, c.eax);  // 002F22C3 mov [0x00927DE8], eax
    CallAt(c, 0x0029C2D0, 0x002F22CD);  // 002F22C8 call 0x0029C2D0
    Push(c, 0x1u);  // 002F22CD push 0x01
    Push(c, 0x82E058u);  // 002F22CF push 0x82E058
    Push(c, 0x82E044u);  // 002F22D4 push 0x82E044
    W32(0x93EFE8u, c.eax);  // 002F22D9 mov [0x0093EFE8], eax
    CallAt(c, 0x0029C2D0, 0x002F22E3);  // 002F22DE call 0x0029C2D0
    Push(c, 0x100u);  // 002F22E3 push 0x100
    Push(c, 0x82E098u);  // 002F22E8 push 0x82E098
    Push(c, 0x834318u);  // 002F22ED push 0x834318
    W32(0x92E824u, c.eax);  // 002F22F2 mov [0x0092E824], eax
    CallAt(c, 0x0029C2D0, 0x002F22FC);  // 002F22F7 call 0x0029C2D0
    Push(c, 0x100u);  // 002F22FC push 0x100
    Push(c, 0x82E098u);  // 002F2301 push 0x82E098
    Push(c, 0x834300u);  // 002F2306 push 0x834300
    W32(0x929C2Cu, c.eax);  // 002F230B mov [0x00929C2C], eax
    CallAt(c, 0x0029C2D0, 0x002F2315);  // 002F2310 call 0x0029C2D0
    Push(c, 0x0u);  // 002F2315 push 0x00
    Push(c, 0x82E098u);  // 002F2317 push 0x82E098
    Push(c, 0x8342ECu);  // 002F231C push 0x8342EC
    W32(0x929C28u, c.eax);  // 002F2321 mov [0x00929C28], eax
    CallAt(c, 0x0029C2D0, 0x002F232B);  // 002F2326 call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F232B add esp, 0x48
    Push(c, 0x0u);  // 002F232E push 0x00
    Push(c, 0x82E098u);  // 002F2330 push 0x82E098
    Push(c, 0x8342E0u);  // 002F2335 push 0x8342E0
    W32(0x92EFF8u, c.eax);  // 002F233A mov [0x0092EFF8], eax
    CallAt(c, 0x0029C2D0, 0x002F2344);  // 002F233F call 0x0029C2D0
    Push(c, 0x0u);  // 002F2344 push 0x00
    Push(c, 0x82E098u);  // 002F2346 push 0x82E098
    Push(c, 0x8342D0u);  // 002F234B push 0x8342D0
    W32(0x934A5Cu, c.eax);  // 002F2350 mov [0x00934A5C], eax
    CallAt(c, 0x0029C2D0, 0x002F235A);  // 002F2355 call 0x0029C2D0
    Push(c, 0x40u);  // 002F235A push 0x40
    Push(c, 0x82E098u);  // 002F235C push 0x82E098
    Push(c, 0x835158u);  // 002F2361 push 0x835158
    W32(0x927B24u, c.eax);  // 002F2366 mov [0x00927B24], eax
    CallAt(c, 0x0029C2D0, 0x002F2370);  // 002F236B call 0x0029C2D0
    Push(c, 0x40u);  // 002F2370 push 0x40
    Push(c, 0x82E098u);  // 002F2372 push 0x82E098
    Push(c, 0x835140u);  // 002F2377 push 0x835140
    W32(0x92F54Cu, c.eax);  // 002F237C mov [0x0092F54C], eax
    CallAt(c, 0x0029C2D0, 0x002F2386);  // 002F2381 call 0x0029C2D0
    Push(c, 0x1u);  // 002F2386 push 0x01
    Push(c, 0x8342CCu);  // 002F2388 push 0x8342CC
    Push(c, 0x82E07Cu);  // 002F238D push 0x82E07C
    W32(0x93EF60u, c.eax);  // 002F2392 mov [0x0093EF60], eax
    CallAt(c, 0x0029C2D0, 0x002F239C);  // 002F2397 call 0x0029C2D0
    Push(c, 0x1u);  // 002F239C push 0x01
    Push(c, 0x8342CCu);  // 002F239E push 0x8342CC
    Push(c, 0x8342C4u);  // 002F23A3 push 0x8342C4
    W32(0x929C0Cu, c.eax);  // 002F23A8 mov [0x00929C0C], eax
    CallAt(c, 0x0029C2D0, 0x002F23B2);  // 002F23AD call 0x0029C2D0
    c.xmm[0] = X86Xmm{};  // 002F23B2 xorps xmm0, xmm0
    W32(0x929BF8u, c.eax);  // 002F23B5 mov [0x00929BF8], eax
    c.eax = R32(0x929C0Cu);  // 002F23BA mov eax, [0x00929C0C]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 002F23BF movss xmm1, dword ptr [eax+0x1C]
    c.esp = c.esp + 0x48u;  // 002F23C4 add esp, 0x48
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002F23CA jbe 0x002F23D3
        c.eax = 0x1u;  // 002F23CC mov eax, 0x01
        goto loc_002F23E0;  // 002F23D1 jmp 0x002F23E0
    }
    if (c.xmm[0].f[0] > F(c.eax + 0x1Cu)) {  // 002F23D7 jbe 0x002F23DE
        c.eax = c.eax | 0xFFFFFFFFu;  // 002F23D9 or eax, 0xFFFFFFFF
        goto loc_002F23E0;  // 002F23DC jmp 0x002F23E0
    }
    c.eax = 0u;  // 002F23DE xor eax, eax
loc_002F23E0:
    Push(c, c.ecx);  // 002F23E0 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002F23E1 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED28u));  // 002F23E5 mulss xmm0, [0x0083ED28]
    W32(c.esp, c.xmm[0].u[0]);  // 002F23ED movss [esp], xmm0
    Push(c, 0x82E07Cu);  // 002F23F2 push 0x82E07C
    CallAt(c, 0x0029FDD0, 0x002F23FC);  // 002F23F7 call 0x0029FDD0
    Push(c, 0x3F333333u);  // 002F23FC push 0x3F333333
    Push(c, 0x8342C4u);  // 002F2401 push 0x8342C4
    CallAt(c, 0x0029FDD0, 0x002F240B);  // 002F2406 call 0x0029FDD0
    Push(c, 0x1u);  // 002F240B push 0x01
    Push(c, 0x8342BCu);  // 002F240D push 0x8342BC
    Push(c, 0x8342B0u);  // 002F2412 push 0x8342B0
    CallAt(c, 0x0029C2D0, 0x002F241C);  // 002F2417 call 0x0029C2D0
    Push(c, 0x1u);  // 002F241C push 0x01
    Push(c, 0x8342BCu);  // 002F241E push 0x8342BC
    Push(c, 0x8342A8u);  // 002F2423 push 0x8342A8
    W32(0x92F13Cu, c.eax);  // 002F2428 mov [0x0092F13C], eax
    CallAt(c, 0x0029C2D0, 0x002F2432);  // 002F242D call 0x0029C2D0
    Push(c, 0x1u);  // 002F2432 push 0x01
    Push(c, 0x82E098u);  // 002F2434 push 0x82E098
    Push(c, 0x83429Cu);  // 002F2439 push 0x83429C
    W32(0x934C6Cu, c.eax);  // 002F243E mov [0x00934C6C], eax
    CallAt(c, 0x0029C2D0, 0x002F2448);  // 002F2443 call 0x0029C2D0
    Push(c, 0x1u);  // 002F2448 push 0x01
    Push(c, 0x834298u);  // 002F244A push 0x834298
    Push(c, 0x83428Cu);  // 002F244F push 0x83428C
    W32(0x935110u, c.eax);  // 002F2454 mov [0x00935110], eax
    CallAt(c, 0x0029C2D0, 0x002F245E);  // 002F2459 call 0x0029C2D0
    c.esp = c.esp + 0x40u;  // 002F245E add esp, 0x40
    Push(c, 0x200u);  // 002F2461 push 0x200
    Push(c, 0x82E058u);  // 002F2466 push 0x82E058
    Push(c, 0x834280u);  // 002F246B push 0x834280
    CallAt(c, 0x0029C2D0, 0x002F2475);  // 002F2470 call 0x0029C2D0
    Push(c, 0x200u);  // 002F2475 push 0x200
    Push(c, 0x82E058u);  // 002F247A push 0x82E058
    Push(c, 0x834278u);  // 002F247F push 0x834278
    W32(0x927E80u, c.eax);  // 002F2484 mov [0x00927E80], eax
    CallAt(c, 0x0029C2D0, 0x002F248E);  // 002F2489 call 0x0029C2D0
    Push(c, 0x0u);  // 002F248E push 0x00
    Push(c, 0x82E058u);  // 002F2490 push 0x82E058
    Push(c, 0x834270u);  // 002F2495 push 0x834270
    W32(0x934250u, c.eax);  // 002F249A mov [0x00934250], eax
    CallAt(c, 0x0029C2D0, 0x002F24A4);  // 002F249F call 0x0029C2D0
    Push(c, 0x1u);  // 002F24A4 push 0x01
    Push(c, 0x82E058u);  // 002F24A6 push 0x82E058
    Push(c, 0x834260u);  // 002F24AB push 0x834260
    W32(0x9355D0u, c.eax);  // 002F24B0 mov [0x009355D0], eax
    CallAt(c, 0x0029C2D0, 0x002F24BA);  // 002F24B5 call 0x0029C2D0
    Push(c, 0x1u);  // 002F24BA push 0x01
    Push(c, 0x82E098u);  // 002F24BC push 0x82E098
    Push(c, 0x834254u);  // 002F24C1 push 0x834254
    W32(0x935120u, c.eax);  // 002F24C6 mov [0x00935120], eax
    CallAt(c, 0x0029C2D0, 0x002F24D0);  // 002F24CB call 0x0029C2D0
    Push(c, 0x200u);  // 002F24D0 push 0x200
    Push(c, 0x82E098u);  // 002F24D5 push 0x82E098
    Push(c, 0x834248u);  // 002F24DA push 0x834248
    W32(0x933E48u, c.eax);  // 002F24DF mov [0x00933E48], eax
    CallAt(c, 0x0029C2D0, 0x002F24E9);  // 002F24E4 call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F24E9 add esp, 0x48
    Push(c, 0x200u);  // 002F24EC push 0x200
    Push(c, 0x82E098u);  // 002F24F1 push 0x82E098
    Push(c, 0x83423Cu);  // 002F24F6 push 0x83423C
    W32(0x92E820u, c.eax);  // 002F24FB mov [0x0092E820], eax
    CallAt(c, 0x0029C2D0, 0x002F2505);  // 002F2500 call 0x0029C2D0
    Push(c, 0x200u);  // 002F2505 push 0x200
    Push(c, 0x82E098u);  // 002F250A push 0x82E098
    Push(c, 0x83422Cu);  // 002F250F push 0x83422C
    W32(0x934A64u, c.eax);  // 002F2514 mov [0x00934A64], eax
    CallAt(c, 0x0029C2D0, 0x002F251E);  // 002F2519 call 0x0029C2D0
    Push(c, 0x200u);  // 002F251E push 0x200
    Push(c, 0x82E098u);  // 002F2523 push 0x82E098
    Push(c, 0x834220u);  // 002F2528 push 0x834220
    W32(0x92E9E0u, c.eax);  // 002F252D mov [0x0092E9E0], eax
    CallAt(c, 0x0029C2D0, 0x002F2537);  // 002F2532 call 0x0029C2D0
    Push(c, 0x200u);  // 002F2537 push 0x200
    Push(c, 0x82E098u);  // 002F253C push 0x82E098
    Push(c, 0x83420Cu);  // 002F2541 push 0x83420C
    W32(0x92F098u, c.eax);  // 002F2546 mov [0x0092F098], eax
    CallAt(c, 0x0029C2D0, 0x002F2550);  // 002F254B call 0x0029C2D0
    W32(0x929B50u, c.eax);  // 002F2550 mov [0x00929B50], eax
    Push(c, 0x1u);  // 002F2555 push 0x01
    Push(c, 0x8341FCu);  // 002F2557 push 0x8341FC
    Push(c, 0x8341F4u);  // 002F255C push 0x8341F4
    CallAt(c, 0x0029C2D0, 0x002F2566);  // 002F2561 call 0x0029C2D0
    Push(c, 0x2B32B0u);  // 002F2566 push 0x2B32B0
    Push(c, 0x8341F0u);  // 002F256B push 0x8341F0
    CallAt(c, 0x002BA5C0, 0x002F2575);  // 002F2570 call 0x002BA5C0
    c.esp = c.esp + 0x44u;  // 002F2575 add esp, 0x44
    Push(c, 0x2AB7B0u);  // 002F2578 push 0x2AB7B0
    Push(c, 0x8341E4u);  // 002F257D push 0x8341E4
    CallAt(c, 0x002BA680, 0x002F2587);  // 002F2582 call 0x002BA680
    Push(c, 0x2AB7C0u);  // 002F2587 push 0x2AB7C0
    Push(c, 0x8341DCu);  // 002F258C push 0x8341DC
    CallAt(c, 0x002BA5C0, 0x002F2596);  // 002F2591 call 0x002BA5C0
    Push(c, 0x2F1E60u);  // 002F2596 push 0x2F1E60
    Push(c, 0x8341CCu);  // 002F259B push 0x8341CC
    CallAt(c, 0x002BA5C0, 0x002F25A5);  // 002F25A0 call 0x002BA5C0
    Push(c, 0x2B31F0u);  // 002F25A5 push 0x2B31F0
    Push(c, 0x8341BCu);  // 002F25AA push 0x8341BC
    CallAt(c, 0x002BA5C0, 0x002F25B4);  // 002F25AF call 0x002BA5C0
    Push(c, 0x2CCFB0u);  // 002F25B4 push 0x2CCFB0
    Push(c, 0x8341ACu);  // 002F25B9 push 0x8341AC
    CallAt(c, 0x002BA5C0, 0x002F25C3);  // 002F25BE call 0x002BA5C0
    Push(c, 0x2CCF40u);  // 002F25C3 push 0x2CCF40
    Push(c, 0x83419Cu);  // 002F25C8 push 0x83419C
    CallAt(c, 0x002BA5C0, 0x002F25D2);  // 002F25CD call 0x002BA5C0
    Push(c, 0x0u);  // 002F25D2 push 0x00
    Push(c, 0x82E098u);  // 002F25D4 push 0x82E098
    Push(c, 0x83441Cu);  // 002F25D9 push 0x83441C
    CallAt(c, 0x0029C2D0, 0x002F25E3);  // 002F25DE call 0x0029C2D0
    Push(c, 0x2B2880u);  // 002F25E3 push 0x2B2880
    Push(c, 0x834190u);  // 002F25E8 push 0x834190
    W32(0x929B0Cu, c.eax);  // 002F25ED mov [0x00929B0C], eax
    CallAt(c, 0x002BA5C0, 0x002F25F7);  // 002F25F2 call 0x002BA5C0
    c.esp = c.esp + 0x44u;  // 002F25F7 add esp, 0x44
    CallAt(c, 0x002F10D0, 0x002F25FF);  // 002F25FA call 0x002F10D0
    W32(0x933EE4u, 0x1u);  // 002F25FF mov dword ptr [0x00933EE4], 0x01
    CallAt(c, 0x002C62B0, 0x002F260E);  // 002F2609 call 0x002C62B0
    Push(c, 0x1u);  // 002F260E push 0x01
    Push(c, 0x82E058u);  // 002F2610 push 0x82E058
    Push(c, 0x834184u);  // 002F2615 push 0x834184
    CallAt(c, 0x0029C030, 0x002F261F);  // 002F261A call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002F261F add esp, 0x0C
    return Ret(c);  // 002F2622 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002F20A0) { decomp::CL_Init(ctx); }
