// server/sv_spawn: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// SV_SpawnServer (002F3140)
void SV_SpawnServer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002F3140 push ebp
    c.ebp = c.esp;  // 002F3141 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002F3143 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x464u;  // 002F3146 sub esp, 0x464
    Push(c, c.ebx);  // 002F314C push ebx
    Push(c, c.esi);  // 002F314D push esi
    Push(c, c.edi);  // 002F314E push edi
    c.edi = R32(c.ebp + 0x8u);  // 002F314F mov edi, [ebp+0x08]
    Push(c, c.edi);  // 002F3152 push edi
    Push(c, 0x835224u);  // 002F3153 push 0x835224
    CallAt(c, 0x002A93D0, 0x002F315D);  // 002F3158 call 0x002A93D0
    Push(c, c.eax);  // 002F315D push eax
    CallAt(c, 0x002C9FE0, 0x002F3163);  // 002F315E call 0x002C9FE0
    c.eax = R32(0x940284u);  // 002F3163 mov eax, [0x00940284]
    c.ecx = R32(c.eax + 0x20u);  // 002F3168 mov ecx, [eax+0x20]
    c.esp = c.esp + 0xCu;  // 002F316B add esp, 0x0C
    if (c.ecx == 0x2u) {  // 002F3171 jnz 0x002F3187
        Push(c, 0x1u);  // 002F3173 push 0x01
        Push(c, 0x82E098u);  // 002F3175 push 0x82E098
        Push(c, 0x832C80u);  // 002F317A push 0x832C80
        CallAt(c, 0x0029C030, 0x002F3184);  // 002F317F call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002F3184 add esp, 0x0C
    }
    Push(c, 0x21u);  // 002F3187 push 0x21
    Push(c, 0x82E098u);  // 002F3189 push 0x82E098
    Push(c, 0x834458u);  // 002F318E push 0x834458
    CallAt(c, 0x0029C2D0, 0x002F3198);  // 002F3193 call 0x0029C2D0
    c.ecx = R32(c.eax + 0x20u);  // 002F3198 mov ecx, [eax+0x20]
    c.eax = R32(0x98F2C8u);  // 002F319B mov eax, [0x0098F2C8]
    c.esi = 0u;  // 002F31A0 xor esi, esi
    c.esp = c.esp + 0xCu;  // 002F31A2 add esp, 0x0C
    ua = c.eax; ub = c.esi;
    W32(0x8DB11Cu, c.ecx);  // 002F31A7 mov [0x008DB11C], ecx
    W8(0x93EF68u, uint8_t(0x0u));  // 002F31AD mov byte ptr [0x0093EF68], 0x00
    W32(0x929C00u, c.esi);  // 002F31B4 mov [0x00929C00], esi
    if (ua == ub) {  // 002F31BA jnz 0x002F31D5
        Push(c, 0x64u);  // 002F31BC push 0x64
        Push(c, 0x82E058u);  // 002F31BE push 0x82E058
        Push(c, 0x832FECu);  // 002F31C3 push 0x832FEC
        CallAt(c, 0x0029C2D0, 0x002F31CD);  // 002F31C8 call 0x0029C2D0
        c.esp = c.esp + 0xCu;  // 002F31CD add esp, 0x0C
        W32(0x98F2C8u, c.eax);  // 002F31D0 mov [0x0098F2C8], eax
    }
    CallAt(c, 0x002F2890, 0x002F31DA);  // 002F31D5 call 0x002F2890
    CallAt(c, 0x002B4910, 0x002F31DF);  // 002F31DA call 0x002B4910
    CallAt(c, 0x002F0750, 0x002F31E4);  // 002F31DF call 0x002F0750
    c.eax = R32(0x9284E8u);  // 002F31E4 mov eax, [0x009284E8]
    if (c.eax != c.esi) {  // 002F31EB jz 0x002F31F3
        Push(c, c.esi);  // 002F31ED push esi
        CallAt(c, c.eax, 0x002F31F0);  // 002F31EE call eax
        c.esp = c.esp + 0x4u;  // 002F31F0 add esp, 0x04
    }
    c.edx = R32(0x95F50Cu);  // 002F31F3 mov edx, [0x0095F50C]
    ua = c.edx; ub = c.esi;
    W32(0x92BE80u, c.esi);  // 002F31FB mov [0x0092BE80], esi
    if (ua != ub) {  // 002F3201 jz 0x002F322C
        Push(c, c.esi);  // 002F3203 push esi
        Push(c, 0x1u);  // 002F3204 push 0x01
        CallAt(c, 0x002A84E0, 0x002F320B);  // 002F3206 call 0x002A84E0
        c.edx = R32(0x95F50Cu);  // 002F320B mov edx, [0x0095F50C]
        Push(c, 0x8Cu);  // 002F3211 push 0x8C
        Push(c, c.esi);  // 002F3216 push esi
        Push(c, c.edx);  // 002F3217 push edx
        CallAt(c, 0x002971A0, 0x002F321D);  // 002F3218 call 0x002971A0
        c.esp = c.esp + 0x14u;  // 002F321D add esp, 0x14
        W32(0x95F514u, c.esi);  // 002F3220 mov [0x0095F514], esi
        W32(0x95F50Cu, c.esi);  // 002F3226 mov [0x0095F50C], esi
    }
    CallAt(c, 0x002B82D0, 0x002F3231);  // 002F322C call 0x002B82D0
    c.ebx = 0x1u;  // 002F3231 mov ebx, 0x01
    Push(c, c.ebx);  // 002F3236 push ebx
    CallAt(c, 0x0029A5C0, 0x002F323C);  // 002F3237 call 0x0029A5C0
    CallAt(c, 0x002B1CA0, 0x002F3241);  // 002F323C call 0x002B1CA0
    Push(c, c.eax);  // 002F3241 push eax
    CallAt(c, 0x001EFCB3, 0x002F3247);  // 002F3242 call 0x001EFCB3
    Push(c, c.esi);  // 002F3247 push esi
    CallAt(c, 0x002A3370, 0x002F324D);  // 002F3248 call 0x002A3370
    c.eax = R32(0x95F580u);  // 002F324D mov eax, [0x0095F580]
    c.ecx = R32(0x95F578u);  // 002F3252 mov ecx, [0x0095F578]
    c.esp = c.esp + 0xCu;  // 002F3258 add esp, 0x0C
    if (c.eax != c.ecx) {  // 002F325D jz 0x002F326E
        CallAt(c, 0x00297990, 0x002F3264);  // 002F325F call 0x00297990
        c.eax = R32(0x95F578u);  // 002F3264 mov eax, [0x0095F578]
        W32(0x95F580u, c.eax);  // 002F3269 mov [0x0095F580], eax
    }
    c.eax = R32(0x95F584u);  // 002F326E mov eax, [0x0095F584]
    if (c.eax != R32(0x95F57Cu)) {  // 002F3279 jz 0x002F328C
        CallAt(c, 0x00297950, 0x002F3280);  // 002F327B call 0x00297950
        c.ecx = R32(0x95F57Cu);  // 002F3280 mov ecx, [0x0095F57C]
        W32(0x95F584u, c.ecx);  // 002F3286 mov [0x0095F584], ecx
    }
    Push(c, c.ebx);  // 002F328C push ebx
    Push(c, 0x82E058u);  // 002F328D push 0x82E058
    Push(c, 0x82CA00u);  // 002F3292 push 0x82CA00
    W32(0x92F548u, c.esi);  // 002F3297 mov [0x0092F548], esi
    W32(0x964CD4u, c.ebx);  // 002F329D mov [0x00964CD4], ebx
    CallAt(c, 0x0029C030, 0x002F32A8);  // 002F32A3 call 0x0029C030
    Push(c, c.ebx);  // 002F32A8 push ebx
    Push(c, 0x82C874u);  // 002F32A9 push 0x82C874
    Push(c, 0x8344C8u);  // 002F32AE push 0x8344C8
    W32(0x927E94u, c.esi);  // 002F32B3 mov [0x00927E94], esi
    CallAt(c, 0x0029C030, 0x002F32BE);  // 002F32B9 call 0x0029C030
    Push(c, c.ebx);  // 002F32BE push ebx
    Push(c, c.edi);  // 002F32BF push edi
    Push(c, 0x835230u);  // 002F32C0 push 0x835230
    CallAt(c, 0x0029C030, 0x002F32CA);  // 002F32C5 call 0x0029C030
    c.eax = R32(0x947710u);  // 002F32CA mov eax, [0x00947710]
    Push(c, c.eax);  // 002F32CF push eax
    Push(c, 0x82DED4u);  // 002F32D0 push 0x82DED4
    W32(0x964CD8u, c.eax);  // 002F32D5 mov [0x00964CD8], eax
    W32(0x964CDCu, c.eax);  // 002F32DA mov [0x00964CDC], eax
    CallAt(c, 0x002A93D0, 0x002F32E4);  // 002F32DF call 0x002A93D0
    Push(c, c.ebx);  // 002F32E4 push ebx
    Push(c, c.eax);  // 002F32E5 push eax
    Push(c, 0x8340DCu);  // 002F32E6 push 0x8340DC
    CallAt(c, 0x0029C030, 0x002F32F0);  // 002F32EB call 0x0029C030
    CallAt(c, 0x002F0A50, 0x002F32F5);  // 002F32F0 call 0x002F0A50
    Push(c, c.ebx);  // 002F32F5 push ebx
    Push(c, 0x82E098u);  // 002F32F6 push 0x82E098
    Push(c, 0x835238u);  // 002F32FB push 0x835238
    CallAt(c, 0x0029C030, 0x002F3305);  // 002F3300 call 0x0029C030
    c.esp = c.esp + 0x44u;  // 002F3305 add esp, 0x44
    CallAt(c, 0x002F1E60, 0x002F330D);  // 002F3308 call 0x002F1E60
    Push(c, c.ebx);  // 002F330D push ebx
    Push(c, 0x82E058u);  // 002F330E push 0x82E058
    Push(c, 0x82CA00u);  // 002F3313 push 0x82CA00
    CallAt(c, 0x0029C030, 0x002F331D);  // 002F3318 call 0x0029C030
    Push(c, 0x832CB8u);  // 002F331D push 0x832CB8
    CallAt(c, 0x00299710, 0x002F3327);  // 002F3322 call 0x00299710
    c.esp = c.esp + 0x10u;  // 002F3327 add esp, 0x10
    if (c.eax != c.esi) {  // 002F332C jz 0x002F3340
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002F332E movss xmm0, dword ptr [eax+0x1C]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002F333A lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002F334C;  // 002F333E jp 0x002F334C
    }
    CallAt(c, 0x0029C570, 0x002F3345);  // 002F3340 call 0x0029C570
    CallAt(c, 0x002C4ED0, 0x002F334A);  // 002F3345 call 0x002C4ED0
    goto loc_002F3352;  // 002F334A jmp 0x002F3352
loc_002F334C:
    W32(0x95F590u, c.ebx);  // 002F334C mov [0x0095F590], ebx
loc_002F3352:
    CallAt(c, 0x002C0CE0, 0x002F3357);  // 002F3352 call 0x002C0CE0
    c.esp = c.esp - 0x14u;  // 002F3357 sub esp, 0x14
    c.esi = 0u;  // 002F335A xor esi, esi
    c.eax = 0x2u;  // 002F335C mov eax, 0x02
    c.edx = c.esp;  // 002F3361 mov edx, esp
    W32(c.edx, c.eax);  // 002F3363 mov [edx], eax
    W32(c.edx + 0x4u, c.esi);  // 002F3365 mov [edx+0x04], esi
    c.edi = c.esi;  // 002F3368 mov edi, esi
    W32(c.edx + 0x8u, c.edi);  // 002F336A mov [edx+0x08], edi
    c.ebx = c.esi;  // 002F336D mov ebx, esi
    W32(c.edx + 0xCu, c.ebx);  // 002F336F mov [edx+0x0C], ebx
    W32(c.esp + 0x24u, c.esi);  // 002F3372 mov [esp+0x24], esi
    W32(c.edx + 0x10u, c.esi);  // 002F3376 mov [edx+0x10], esi
    CallAt(c, 0x002E03A0, 0x002F337E);  // 002F3379 call 0x002E03A0
    c.eax = 0x2u;  // 002F337E mov eax, 0x02
    c.ecx = c.esp;  // 002F3383 mov ecx, esp
    W32(c.ecx, c.eax);  // 002F3385 mov [ecx], eax
    W32(c.ecx + 0x4u, c.esi);  // 002F3387 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.edi);  // 002F338A mov [ecx+0x08], edi
    W32(c.ecx + 0xCu, c.ebx);  // 002F338D mov [ecx+0x0C], ebx
    W32(c.ecx + 0x10u, c.esi);  // 002F3390 mov [ecx+0x10], esi
    CallAt(c, 0x002C1B80, 0x002F3398);  // 002F3393 call 0x002C1B80
    c.esp = c.esp + 0x14u;  // 002F3398 add esp, 0x14
    c.esi = 0x964CE0u;  // 002F339B mov esi, 0x964CE0
loc_002F33A0:
    Push(c, 0x82DFEBu);  // 002F33A0 push 0x82DFEB
    c.ecx = c.esi;  // 002F33A5 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x002F33AC);  // 002F33A7 call 0x0011DD20
    c.esi = c.esi + 0x4u;  // 002F33AC add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x965CE0u)) goto loc_002F33A0;  // 002F33B5 jl 0x002F33A0
    CallAt(c, 0x002F1E60, 0x002F33BC);  // 002F33B7 call 0x002F1E60
    c.eax = R32(0x95F6B8u);  // 002F33BC mov eax, [0x0095F6B8]
    c.ebx = 0u;  // 002F33C1 xor ebx, ebx
    if (c.eax == c.ebx) goto loc_002F3492;  // 002F33C5 jz 0x002F3492
    c.esi = R32(0x95F5B4u);  // 002F33CB mov esi, [0x0095F5B4]
    CallAt(c, 0x0029B860, 0x002F33D6);  // 002F33D1 call 0x0029B860
    c.esi = R32(0x95F638u);  // 002F33D6 mov esi, [0x0095F638]
    Push(c, 0x1u);  // 002F33DC push 0x01
    c.edi = c.esi;  // 002F33DE mov edi, esi
    CallAt(c, 0x0028CA90, 0x002F33E5);  // 002F33E0 call 0x0028CA90
    c.esi = c.esi + 0x14u;  // 002F33E5 add esi, 0x14
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 002F33E8 mov byte ptr [esi], bl
    // 002F33EA lea ebx, [ebx] (filler)
loc_002F33F0:
    c.eax = c.edi;  // 002F33F0 mov eax, edi
    CallAt(c, 0x00292C20, 0x002F33F7);  // 002F33F2 call 0x00292C20
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002F33F0;  // 002F33FA jz 0x002F33F0
    c.ecx = R32(0x95F6E4u);  // 002F33FC mov ecx, [0x0095F6E4]
    ua = c.ecx; ub = c.ebx;
    W32(0x95F6B8u, c.ebx);  // 002F3404 mov [0x0095F6B8], ebx
    W32(0x95F4BCu, c.ebx);  // 002F340A mov [0x0095F4BC], ebx
    if (ua == ub) goto loc_002F3447;  // 002F3410 jz 0x002F3447
    c.eax = R32(c.ecx - 0x4u);  // 002F3412 mov eax, [ecx-0x04]
    c.ebx = c.ecx - 0x4u;  // 002F3415 lea ebx, [ecx-0x04]
    c.esi = c.eax;  // 002F3418 mov esi, eax
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));  // 002F341A imul esi, esi, 0x1C
    c.esi = c.esi + c.ecx;  // 002F341D add esi, ecx
    c.eax = c.eax - 1u;  // 002F341F dec eax
    if (int32_t(c.eax) < 0) goto loc_002F3432;  // 002F3420 js 0x002F3432
    c.edi = c.eax + 0x1u;  // 002F3422 lea edi, [eax+0x01]
loc_002F3425:
    c.esi = c.esi - 0x1Cu;  // 002F3425 sub esi, 0x1C
    c.ecx = c.esi;  // 002F3428 mov ecx, esi
    CallAt(c, 0x00029560, 0x002F342F);  // 002F342A call 0x00029560
    c.edi = c.edi - 1u;  // 002F342F dec edi
    if (c.edi != 0) goto loc_002F3425;  // 002F3430 jnz 0x002F3425
loc_002F3432:
    Push(c, c.ebx);  // 002F3432 push ebx
    CallAt(c, 0x000428D0, 0x002F3438);  // 002F3433 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002F3438 add esp, 0x04
    W32(0x95F6E4u, 0x0u);  // 002F343B mov dword ptr [0x0095F6E4], 0x00
    c.ebx = 0u;  // 002F3445 xor ebx, ebx
loc_002F3447:
    c.eax = R32(0x95F4F4u);  // 002F3447 mov eax, [0x0095F4F4]
    c.edx = R32(0x95F4FCu);  // 002F344C mov edx, [0x0095F4FC]
    W32(c.eax + 0x194u, c.ebx);  // 002F3452 mov [eax+0x194], ebx
    c.edi = c.eax + 0x8u;  // 002F3458 lea edi, [eax+0x08]
    c.eax = 0u;  // 002F345B xor eax, eax
    W8(0x986015u, uint8_t(0x0u));  // 002F345D mov byte ptr [0x00986015], 0x00
    W8(0x986014u, uint8_t(0x1u));  // 002F3464 mov byte ptr [0x00986014], 0x01
    W8(0x986016u, uint8_t(0x0u));  // 002F346B mov byte ptr [0x00986016], 0x00
    c.ecx = 0x63u;  // 002F3472 mov ecx, 0x63
    x86_rep_stos(c, kernel::g_base, 4);  // 002F3477 rep stosd
    c.edi = R32(0x95F524u);  // 002F3479 mov edi, [0x0095F524]
    c.edi = c.edi + 0x4u;  // 002F347F add edi, 0x04
    c.ecx = 0x63u;  // 002F3482 mov ecx, 0x63
    W32(c.edx + 0xCu, c.ebx);  // 002F3487 mov [edx+0x0C], ebx
    x86_rep_stos(c, kernel::g_base, 4);  // 002F348A rep stosd
    W32(0x95F68Cu, c.ebx);  // 002F348C mov [0x0095F68C], ebx
loc_002F3492:
    c.eax = R32(0x95F638u);  // 002F3492 mov eax, [0x0095F638]
    c.esi = R32(c.eax + 0x18u);  // 002F3497 mov esi, [eax+0x18]
    if (c.esi == c.ebx) {  // 002F349C jnz 0x002F34A2
        c.ebx = 0u;  // 002F349E xor ebx, ebx
        goto loc_002F34CB;  // 002F34A0 jmp 0x002F34CB
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002F34A2 mov ecx, [ebp+0x08]
    c.edx = c.esp + 0xCu;  // 002F34A5 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002F34A9 push edx
    c.ebx = c.esi + 0x8u;  // 002F34AA lea ebx, [esi+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 002F34AD mov [esp+0x10], ecx
    CallAt(c, 0x000249A0, 0x002F34B6);  // 002F34B1 call 0x000249A0
    if (c.eax != 0) {  // 002F34B8 jz 0x002F34C9
        c.eax = R32(c.eax);  // 002F34BA mov eax, [eax]
        if (c.eax >= R32(c.esi + 0x10u)) {  // 002F34BF jb 0x002F34C3
            c.eax = 0u;  // 002F34C1 xor eax, eax
        }
        c.ecx = R32(c.esi + 0x14u);  // 002F34C3 mov ecx, [esi+0x14]
        c.eax = R32(c.ecx + c.eax * 4);  // 002F34C6 mov eax, [ecx+eax*4]
    }
    c.ebx = c.eax;  // 002F34C9 mov ebx, eax
loc_002F34CB:
    c.edx = R32(0x95F638u);  // 002F34CB mov edx, [0x0095F638]
    c.esi = R32(0x95F4C4u);  // 002F34D1 mov esi, [0x0095F4C4]
    W32(c.edx + 0x35Cu, 0x2F2B00u);  // 002F34D7 mov dword ptr [edx+0x35C], 0x2F2B00
    c.eax = R32(0x92BDF0u);  // 002F34E1 mov eax, [0x0092BDF0]
    c.ecx = R32(0x82E110u);  // 002F34E6 mov ecx, [0x0082E110]
    c.edx = R32(0x82E114u);  // 002F34EC mov edx, [0x0082E114]
    W32(c.esp + 0x3Cu, c.eax);  // 002F34F2 mov [esp+0x3C], eax
    c.eax = R32(0x82E118u);  // 002F34F6 mov eax, [0x0082E118]
    W32(c.esp + 0x48u, c.eax);  // 002F34FB mov [esp+0x48], eax
    c.eax = R32(0x82E294u);  // 002F34FF mov eax, [0x0082E294]
    W32(c.esp + 0x40u, c.ecx);  // 002F3504 mov [esp+0x40], ecx
    c.ecx = R32(0x82E11Cu);  // 002F3508 mov ecx, [0x0082E11C]
    W32(c.esp + 0x44u, c.edx);  // 002F350E mov [esp+0x44], edx
    c.edx = R32(0x82E290u);  // 002F3512 mov edx, [0x0082E290]
    W32(c.esp + 0x14u, c.eax);  // 002F3518 mov [esp+0x14], eax
    c.eax = R32(c.ebp + 0x8u);  // 002F351C mov eax, [ebp+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 002F351F mov [esp+0x4C], ecx
    c.ecx = R32(0x82E298u);  // 002F3523 mov ecx, [0x0082E298]
    W32(c.esp + 0x10u, c.edx);  // 002F3529 mov [esp+0x10], edx
    c.edx = R32(0x82E29Cu);  // 002F352D mov edx, [0x0082E29C]
    Push(c, c.eax);  // 002F3533 push eax
    Push(c, 0x832C78u);  // 002F3534 push 0x832C78
    W32(0x92BDF0u, 0x2u);  // 002F3539 mov dword ptr [0x0092BDF0], 0x02
    W32(c.esp + 0x20u, c.ecx);  // 002F3543 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 002F3547 mov [esp+0x24], edx
    c.edi = 0u;  // 002F354B xor edi, edi
    CallAt(c, 0x002A93D0, 0x002F3552);  // 002F354D call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F3552 add esp, 0x08
    if (c.eax == 0) goto loc_002F359E;  // 002F3557 jz 0x002F359E
    Push(c, c.eax);  // 002F3559 push eax
    CallAt(c, 0x000C5810, 0x002F355F);  // 002F355A call 0x000C5810
    c.esp = c.esp + 0x4u;  // 002F355F add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 002F3565 jnz 0x002F356B
        c.eax = 0u;  // 002F3567 xor eax, eax
        goto loc_002F359E;  // 002F3569 jmp 0x002F359E
    }
    Push(c, 0xBF800000u);  // 002F356B push 0xBF800000
    Push(c, 0xBF800000u);  // 002F3570 push 0xBF800000
    Push(c, 0xBF800000u);  // 002F3575 push 0xBF800000
    Push(c, 0xBF800000u);  // 002F357A push 0xBF800000
    c.ecx = c.esp + 0x50u;  // 002F357F lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 002F3583 push ecx
    c.edx = c.esp + 0x24u;  // 002F3584 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002F3588 push edx
    Push(c, 0x0u);  // 002F3589 push 0x00
    Push(c, 0x1u);  // 002F358B push 0x01
    Push(c, c.edi);  // 002F358D push edi
    c.ecx = c.esp + 0x30u;  // 002F358E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 002F3592 push ecx
    c.ecx = c.esi;  // 002F3593 mov ecx, esi
    CallAt(c, 0x002C30A0, 0x002F359A);  // 002F3595 call 0x002C30A0
    c.eax = R32(c.esp + 0xCu);  // 002F359A mov eax, [esp+0x0C]
loc_002F359E:
    c.edx = R32(c.esp + 0x3Cu);  // 002F359E mov edx, [esp+0x3C]
    W32(0x9600F4u, c.eax);  // 002F35A2 mov [0x009600F4], eax
    W32(0x92BDF0u, c.edx);  // 002F35A7 mov [0x0092BDF0], edx
    if ((uint32_t(R8(c.ebx + 0x24u)) & 0x1u) != 0) {  // 002F35B1 jz 0x002F35D4
        Push(c, 0x832C70u);  // 002F35B3 push 0x832C70
        c.ecx = c.esp + 0x14u;  // 002F35B8 lea ecx, [esp+0x14]
        CallAt(c, 0x00011060, 0x002F35C1);  // 002F35BC call 0x00011060
        c.ecx = R32(0x95F4C0u);  // 002F35C1 mov ecx, [0x0095F4C0]
        Push(c, 0x1u);  // 002F35C7 push 0x01
        c.eax = c.esp + 0x14u;  // 002F35C9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 002F35CD push eax
        Push(c, c.ecx);  // 002F35CE push ecx
        CallAt(c, 0x002CE8F0, 0x002F35D4);  // 002F35CF call 0x002CE8F0
    }
    if ((uint32_t(R8(c.ebx + 0x24u)) & 0x2u) != 0) {  // 002F35D8 jz 0x002F35FA
        Push(c, 0x832C68u);  // 002F35DA push 0x832C68
        c.ecx = c.esp + 0x14u;  // 002F35DF lea ecx, [esp+0x14]
        CallAt(c, 0x00011060, 0x002F35E8);  // 002F35E3 call 0x00011060
        c.eax = R32(0x95F4C0u);  // 002F35E8 mov eax, [0x0095F4C0]
        Push(c, 0x1u);  // 002F35ED push 0x01
        c.edx = c.esp + 0x14u;  // 002F35EF lea edx, [esp+0x14]
        Push(c, c.edx);  // 002F35F3 push edx
        Push(c, c.eax);  // 002F35F4 push eax
        CallAt(c, 0x002CE8F0, 0x002F35FA);  // 002F35F5 call 0x002CE8F0
    }
    if ((uint32_t(R8(c.ebx + 0x24u)) & 0x4u) != 0) {  // 002F35FE jz 0x002F3621
        Push(c, 0x832C60u);  // 002F3600 push 0x832C60
        c.ecx = c.esp + 0x14u;  // 002F3605 lea ecx, [esp+0x14]
        CallAt(c, 0x00011060, 0x002F360E);  // 002F3609 call 0x00011060
        c.edx = R32(0x95F4C0u);  // 002F360E mov edx, [0x0095F4C0]
        Push(c, 0x1u);  // 002F3614 push 0x01
        c.ecx = c.esp + 0x14u;  // 002F3616 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 002F361A push ecx
        Push(c, c.edx);  // 002F361B push edx
        CallAt(c, 0x002CE8F0, 0x002F3621);  // 002F361C call 0x002CE8F0
    }
    if ((uint32_t(R8(c.ebx + 0x24u)) & 0x8u) != 0) {  // 002F3625 jz 0x002F3648
        Push(c, 0x832C58u);  // 002F3627 push 0x832C58
        c.ecx = c.esp + 0x14u;  // 002F362C lea ecx, [esp+0x14]
        CallAt(c, 0x00011060, 0x002F3635);  // 002F3630 call 0x00011060
        c.ecx = R32(0x95F4C0u);  // 002F3635 mov ecx, [0x0095F4C0]
        Push(c, 0x1u);  // 002F363B push 0x01
        c.eax = c.esp + 0x14u;  // 002F363D lea eax, [esp+0x14]
        Push(c, c.eax);  // 002F3641 push eax
        Push(c, c.ecx);  // 002F3642 push ecx
        CallAt(c, 0x002CE8F0, 0x002F3648);  // 002F3643 call 0x002CE8F0
    }
    if ((uint32_t(R8(c.ebx + 0x24u)) & 0x10u) != 0) {  // 002F364C jz 0x002F366E
        Push(c, 0x832C50u);  // 002F364E push 0x832C50
        c.ecx = c.esp + 0x14u;  // 002F3653 lea ecx, [esp+0x14]
        CallAt(c, 0x00011060, 0x002F365C);  // 002F3657 call 0x00011060
        c.eax = R32(0x95F4C0u);  // 002F365C mov eax, [0x0095F4C0]
        Push(c, 0x1u);  // 002F3661 push 0x01
        c.edx = c.esp + 0x14u;  // 002F3663 lea edx, [esp+0x14]
        Push(c, c.edx);  // 002F3667 push edx
        Push(c, c.eax);  // 002F3668 push eax
        CallAt(c, 0x002CE8F0, 0x002F366E);  // 002F3669 call 0x002CE8F0
    }
    if ((uint32_t(R8(c.ebx + 0x24u)) & 0x20u) != 0) {  // 002F3672 jz 0x002F3695
        Push(c, 0x832C48u);  // 002F3674 push 0x832C48
        c.ecx = c.esp + 0x14u;  // 002F3679 lea ecx, [esp+0x14]
        CallAt(c, 0x00011060, 0x002F3682);  // 002F367D call 0x00011060
        c.edx = R32(0x95F4C0u);  // 002F3682 mov edx, [0x0095F4C0]
        Push(c, 0x1u);  // 002F3688 push 0x01
        c.ecx = c.esp + 0x14u;  // 002F368A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 002F368E push ecx
        Push(c, c.edx);  // 002F368F push edx
        CallAt(c, 0x002CE8F0, 0x002F3695);  // 002F3690 call 0x002CE8F0
    }
    if ((uint32_t(R8(c.ebx + 0x24u)) & 0x40u) != 0) {  // 002F3699 jz 0x002F36BC
        Push(c, 0x832C40u);  // 002F369B push 0x832C40
        c.ecx = c.esp + 0x14u;  // 002F36A0 lea ecx, [esp+0x14]
        CallAt(c, 0x00011060, 0x002F36A9);  // 002F36A4 call 0x00011060
        c.ecx = R32(0x95F4C0u);  // 002F36A9 mov ecx, [0x0095F4C0]
        Push(c, 0x1u);  // 002F36AF push 0x01
        c.eax = c.esp + 0x14u;  // 002F36B1 lea eax, [esp+0x14]
        Push(c, c.eax);  // 002F36B5 push eax
        Push(c, c.ecx);  // 002F36B6 push ecx
        CallAt(c, 0x002CE8F0, 0x002F36BC);  // 002F36B7 call 0x002CE8F0
    }
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x24u)));  // 002F36BC mov al, byte ptr [ebx+0x24]
    if (int8_t((c.eax & 0xFF)) < 0) {  // 002F36C1 jns 0x002F36E3
        Push(c, 0x832C38u);  // 002F36C3 push 0x832C38
        c.ecx = c.esp + 0x14u;  // 002F36C8 lea ecx, [esp+0x14]
        CallAt(c, 0x00011060, 0x002F36D1);  // 002F36CC call 0x00011060
        c.eax = R32(0x95F4C0u);  // 002F36D1 mov eax, [0x0095F4C0]
        Push(c, 0x1u);  // 002F36D6 push 0x01
        c.edx = c.esp + 0x14u;  // 002F36D8 lea edx, [esp+0x14]
        Push(c, c.edx);  // 002F36DC push edx
        Push(c, c.eax);  // 002F36DD push eax
        CallAt(c, 0x002CE8F0, 0x002F36E3);  // 002F36DE call 0x002CE8F0
    }
    c.ecx = R32(0x95F638u);  // 002F36E3 mov ecx, [0x0095F638]
    Push(c, c.ebx);  // 002F36E9 push ebx
    CallAt(c, 0x00292D70, 0x002F36EF);  // 002F36EA call 0x00292D70
    c.ecx = R32(c.ebp + 0x8u);  // 002F36EF mov ecx, [ebp+0x08]
    Push(c, 0x0u);  // 002F36F2 push 0x00
    Push(c, c.ecx);  // 002F36F4 push ecx
    Push(c, 0x832C18u);  // 002F36F5 push 0x832C18
    CallAt(c, 0x002A93D0, 0x002F36FF);  // 002F36FA call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F36FF add esp, 0x08
    CallAt(c, 0x002C1AE0, 0x002F3707);  // 002F3702 call 0x002C1AE0
    c.eax = R32(0x95F638u);  // 002F3707 mov eax, [0x0095F638]
    c.esi = c.eax + 0x14u;  // 002F370C lea esi, [eax+0x14]
    c.esp = c.esp + 0x4u;  // 002F370F add esp, 0x04
    c.edi = c.eax;  // 002F3712 mov edi, eax
    W8(c.esi, uint8_t(0x0u));  // 002F3714 mov byte ptr [esi], 0x00
    W8(c.eax + 0x360u, uint8_t(0x0u));  // 002F3717 mov byte ptr [eax+0x360], 0x00
    // 002F371E mov edi, edi (filler)
loc_002F3720:
    c.eax = c.edi;  // 002F3720 mov eax, edi
    CallAt(c, 0x00292C20, 0x002F3727);  // 002F3722 call 0x00292C20
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002F3720;  // 002F372A jz 0x002F3720
    c.edi = R32(0x95F4C0u);  // 002F372C mov edi, [0x0095F4C0]
    CallAt(c, 0x002CE9C0, 0x002F3737);  // 002F3732 call 0x002CE9C0
    c.edi = R32(c.ebx + 0x28u);  // 002F3737 mov edi, [ebx+0x28]
    c.esi = R32(0x95F638u);  // 002F373A mov esi, [0x0095F638]
    CallAt(c, 0x0028F6C0, 0x002F3745);  // 002F3740 call 0x0028F6C0
    CallAt(c, 0x002F1E60, 0x002F374A);  // 002F3745 call 0x002F1E60
    c.edx = R32(c.ebp + 0xCu);  // 002F374A mov edx, [ebp+0x0C]
    Push(c, c.edx);  // 002F374D push edx
    CallAt(c, 0x002F2D30, 0x002F3753);  // 002F374E call 0x002F2D30
    c.eax = R32(0x95F638u);  // 002F3753 mov eax, [0x0095F638]
    c.esp = c.esp + 0x4u;  // 002F3758 add esp, 0x04
    c.edi = 0x8DCE30u;  // 002F375B mov edi, 0x8DCE30
    W32(c.eax + 0x35Cu, 0x0u);  // 002F3760 mov dword ptr [eax+0x35C], 0x00
    CallAt(c, 0x00332E20, 0x002F376F);  // 002F376A call 0x00332E20
    c.eax = R32(0x8DCE50u);  // 002F376F mov eax, [0x008DCE50]
    if (c.eax != 0) goto loc_002F37CE;  // 002F3776 jnz 0x002F37CE
    Push(c, 0x1u);  // 002F3778 push 0x01
    Push(c, 0x83300Cu);  // 002F377A push 0x83300C
    Push(c, 0x832FF8u);  // 002F377F push 0x832FF8
    CallAt(c, 0x0029C030, 0x002F3789);  // 002F3784 call 0x0029C030
    Push(c, 0x0u);  // 002F3789 push 0x00
    Push(c, 0x8325B8u);  // 002F378B push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002F3795);  // 002F3790 call 0x002A93D0
    Push(c, 0x1u);  // 002F3795 push 0x01
    Push(c, c.eax);  // 002F3797 push eax
    Push(c, 0x832FECu);  // 002F3798 push 0x832FEC
    CallAt(c, 0x0029C030, 0x002F37A2);  // 002F379D call 0x0029C030
    c.ecx = R32(0x93F800u);  // 002F37A2 mov ecx, [0x0093F800]
    c.eax = R32(c.ecx + 0x20u);  // 002F37A8 mov eax, [ecx+0x20]
    c.esp = c.esp + 0x20u;  // 002F37AB add esp, 0x20
    if (c.eax == 0) goto loc_002F37CE;  // 002F37B0 jz 0x002F37CE
    Push(c, 0x2u);  // 002F37B2 push 0x02
    Push(c, 0x8325B8u);  // 002F37B4 push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002F37BE);  // 002F37B9 call 0x002A93D0
    Push(c, 0x1u);  // 002F37BE push 0x01
    Push(c, c.eax);  // 002F37C0 push eax
    Push(c, 0x82C89Cu);  // 002F37C1 push 0x82C89C
    CallAt(c, 0x0029C030, 0x002F37CB);  // 002F37C6 call 0x0029C030
    c.esp = c.esp + 0x14u;  // 002F37CB add esp, 0x14
loc_002F37CE:
    c.eax = R32(0x8DCE50u);  // 002F37CE mov eax, [0x008DCE50]
    c.edi = 0x1u;  // 002F37D3 mov edi, 0x01
    if (c.eax != c.edi) goto loc_002F382E;  // 002F37DA jnz 0x002F382E
    Push(c, c.edi);  // 002F37DC push edi
    Push(c, 0x832FE4u);  // 002F37DD push 0x832FE4
    Push(c, 0x832FF8u);  // 002F37E2 push 0x832FF8
    CallAt(c, 0x0029C030, 0x002F37EC);  // 002F37E7 call 0x0029C030
    Push(c, c.edi);  // 002F37EC push edi
    Push(c, 0x8325B8u);  // 002F37ED push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002F37F7);  // 002F37F2 call 0x002A93D0
    Push(c, c.edi);  // 002F37F7 push edi
    Push(c, c.eax);  // 002F37F8 push eax
    Push(c, 0x832FECu);  // 002F37F9 push 0x832FEC
    CallAt(c, 0x0029C030, 0x002F3803);  // 002F37FE call 0x0029C030
    c.edx = R32(0x93F800u);  // 002F3803 mov edx, [0x0093F800]
    c.eax = R32(c.edx + 0x20u);  // 002F3809 mov eax, [edx+0x20]
    c.esp = c.esp + 0x20u;  // 002F380C add esp, 0x20
    if (c.eax == 0) goto loc_002F382E;  // 002F3811 jz 0x002F382E
    Push(c, 0x2u);  // 002F3813 push 0x02
    Push(c, 0x8325B8u);  // 002F3815 push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002F381F);  // 002F381A call 0x002A93D0
    Push(c, c.edi);  // 002F381F push edi
    Push(c, c.eax);  // 002F3820 push eax
    Push(c, 0x82C89Cu);  // 002F3821 push 0x82C89C
    CallAt(c, 0x0029C030, 0x002F382B);  // 002F3826 call 0x0029C030
    c.esp = c.esp + 0x14u;  // 002F382B add esp, 0x14
loc_002F382E:
    if (R32(0x8DCE50u) == 0x2u) {  // 002F3835 jnz 0x002F388D
        Push(c, c.edi);  // 002F3837 push edi
        Push(c, 0x832FE0u);  // 002F3838 push 0x832FE0
        Push(c, 0x832FF8u);  // 002F383D push 0x832FF8
        CallAt(c, 0x0029C030, 0x002F3847);  // 002F3842 call 0x0029C030
        Push(c, 0x2u);  // 002F3847 push 0x02
        Push(c, 0x8325B8u);  // 002F3849 push 0x8325B8
        CallAt(c, 0x002A93D0, 0x002F3853);  // 002F384E call 0x002A93D0
        Push(c, c.edi);  // 002F3853 push edi
        Push(c, c.eax);  // 002F3854 push eax
        Push(c, 0x832FECu);  // 002F3855 push 0x832FEC
        CallAt(c, 0x0029C030, 0x002F385F);  // 002F385A call 0x0029C030
        c.eax = R32(0x93F800u);  // 002F385F mov eax, [0x0093F800]
        c.ecx = R32(c.eax + 0x20u);  // 002F3864 mov ecx, [eax+0x20]
        c.ebx = 0u;  // 002F3867 xor ebx, ebx
        c.esp = c.esp + 0x20u;  // 002F3869 add esp, 0x20
        if (c.ecx == c.ebx) goto loc_002F388F;  // 002F386E jz 0x002F388F
        Push(c, 0x2u);  // 002F3870 push 0x02
        Push(c, 0x8325B8u);  // 002F3872 push 0x8325B8
        CallAt(c, 0x002A93D0, 0x002F387C);  // 002F3877 call 0x002A93D0
        Push(c, c.edi);  // 002F387C push edi
        Push(c, c.eax);  // 002F387D push eax
        Push(c, 0x82C89Cu);  // 002F387E push 0x82C89C
        CallAt(c, 0x0029C030, 0x002F3888);  // 002F3883 call 0x0029C030
        c.esp = c.esp + 0x14u;  // 002F3888 add esp, 0x14
        goto loc_002F388F;  // 002F388B jmp 0x002F388F
    }
    c.ebx = 0u;  // 002F388D xor ebx, ebx
loc_002F388F:
    c.eax = R32(0x8DCE48u);  // 002F388F mov eax, [0x008DCE48]
    if (int32_t(c.eax) <= int32_t(c.ebx)) {  // 002F3896 jnle 0x002F38AB
        c.ecx = R32(0x95F8FCu);  // 002F3898 mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 002F389E mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x14u);  // 002F38A1 mov esi, [edx+0x14]
        CallAt(c, 0x0033AC10, 0x002F38A9);  // 002F38A4 call 0x0033AC10
        goto loc_002F38F0;  // 002F38A9 jmp 0x002F38F0
    }
    ua = c.eax; ub = 0x5u;
    Push(c, 0x3F59999Au);  // 002F38AE push 0x3F59999A
    if (int32_t(ua) <= int32_t(ub)) {  // 002F38B3 jnle 0x002F38C7
        c.eax = R32(0x95F8FCu);  // 002F38B5 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 002F38BA mov ecx, [eax+0x04]
        c.eax = R32(c.ecx + 0xCu);  // 002F38BD mov eax, [ecx+0x0C]
        CallAt(c, 0x003134E0, 0x002F38C5);  // 002F38C0 call 0x003134E0
        goto loc_002F38F0;  // 002F38C5 jmp 0x002F38F0
    }
    if (int32_t(c.eax) <= int32_t(0x8u)) {  // 002F38CA jnle 0x002F38DF
        c.edx = R32(0x95F8FCu);  // 002F38CC mov edx, [0x0095F8FC]
        c.eax = R32(c.edx + 0x4u);  // 002F38D2 mov eax, [edx+0x04]
        c.eax = R32(c.eax + 0x10u);  // 002F38D5 mov eax, [eax+0x10]
        CallAt(c, 0x00313240, 0x002F38DD);  // 002F38D8 call 0x00313240
        goto loc_002F38F0;  // 002F38DD jmp 0x002F38F0
    }
    c.ecx = R32(0x95F8FCu);  // 002F38DF mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 002F38E5 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x8u);  // 002F38E8 mov eax, [edx+0x08]
    CallAt(c, 0x00313790, 0x002F38F0);  // 002F38EB call 0x00313790
loc_002F38F0:
    CallAt(c, 0x002F1E60, 0x002F38F5);  // 002F38F0 call 0x002F1E60
    W32(0x92F094u, c.ebx);  // 002F38F5 mov [0x0092F094], ebx
    c.esi = 0x5u;  // 002F38FB mov esi, 0x05
loc_002F3900:
    Push(c, 0x32u);  // 002F3900 push 0x32
    CallAt(c, 0x002C4E50, 0x002F3907);  // 002F3902 call 0x002C4E50
    c.eax = R32(0x93FC28u);  // 002F3907 mov eax, [0x0093FC28]
    c.esp = c.esp + 0x4u;  // 002F390C add esp, 0x04
    c.eax = c.eax + 1u;  // 002F390F inc eax
    ua = c.eax;
    W32(0x93FC28u, c.eax);  // 002F3910 mov [0x0093FC28], eax
    if (ua == 0) {  // 002F3915 jnz 0x002F391D
        W32(0x93FC28u, c.edi);  // 002F3917 mov [0x0093FC28], edi
    }
    Push(c, 0x32u);  // 002F391D push 0x32
    W32(0x95F510u, c.edi);  // 002F391F mov [0x0095F510], edi
    CallAt(c, 0x00274660, 0x002F392A);  // 002F3925 call 0x00274660
    c.esp = c.esp + 0x4u;  // 002F392A add esp, 0x04
    c.esi = c.esi - 1u;  // 002F392D dec esi
    ua = c.esi;
    W32(0x95F510u, c.ebx);  // 002F392E mov [0x0095F510], ebx
    if (ua != 0) goto loc_002F3900;  // 002F3934 jnz 0x002F3900
    c.eax = R32(0x8DCE48u);  // 002F3936 mov eax, [0x008DCE48]
    if (int32_t(c.eax) <= int32_t(c.ebx)) {  // 002F393D jnle 0x002F3951
        c.eax = R32(0x95F8FCu);  // 002F393F mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 002F3944 mov ecx, [eax+0x04]
        c.esi = R32(c.ecx + 0x14u);  // 002F3947 mov esi, [ecx+0x14]
        CallAt(c, 0x0033AC10, 0x002F394F);  // 002F394A call 0x0033AC10
        goto loc_002F3996;  // 002F394F jmp 0x002F3996
    }
    ua = c.eax; ub = 0x5u;
    Push(c, 0x3F733333u);  // 002F3954 push 0x3F733333
    if (int32_t(ua) <= int32_t(ub)) {  // 002F3959 jnle 0x002F396E
        c.edx = R32(0x95F8FCu);  // 002F395B mov edx, [0x0095F8FC]
        c.eax = R32(c.edx + 0x4u);  // 002F3961 mov eax, [edx+0x04]
        c.eax = R32(c.eax + 0xCu);  // 002F3964 mov eax, [eax+0x0C]
        CallAt(c, 0x003134E0, 0x002F396C);  // 002F3967 call 0x003134E0
        goto loc_002F3996;  // 002F396C jmp 0x002F3996
    }
    if (int32_t(c.eax) <= int32_t(0x8u)) {  // 002F3971 jnle 0x002F3986
        c.ecx = R32(0x95F8FCu);  // 002F3973 mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 002F3979 mov edx, [ecx+0x04]
        c.eax = R32(c.edx + 0x10u);  // 002F397C mov eax, [edx+0x10]
        CallAt(c, 0x00313240, 0x002F3984);  // 002F397F call 0x00313240
        goto loc_002F3996;  // 002F3984 jmp 0x002F3996
    }
    c.eax = R32(0x95F8FCu);  // 002F3986 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 002F398B mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 002F398E mov eax, [ecx+0x08]
    CallAt(c, 0x00313790, 0x002F3996);  // 002F3991 call 0x00313790
loc_002F3996:
    CallAt(c, 0x002F1E60, 0x002F399B);  // 002F3996 call 0x002F1E60
    Push(c, c.edi);  // 002F399B push edi
    Push(c, 0x82DFEBu);  // 002F399C push 0x82DFEB
    Push(c, 0x8340C8u);  // 002F39A1 push 0x8340C8
    CallAt(c, 0x0029C030, 0x002F39AB);  // 002F39A6 call 0x0029C030
    Push(c, c.edi);  // 002F39AB push edi
    Push(c, 0x82DFEBu);  // 002F39AC push 0x82DFEB
    Push(c, 0x8340BCu);  // 002F39B1 push 0x8340BC
    CallAt(c, 0x0029C030, 0x002F39BB);  // 002F39B6 call 0x0029C030
    c.esi = R32(0x93FCECu);  // 002F39BB mov esi, [0x0093FCEC]
    c.esp = c.esp + 0x18u;  // 002F39C1 add esp, 0x18
    ua = c.esi; ub = c.ebx;
    W8(0x93FD78u, uint8_t(0x0u));  // 002F39C6 mov byte ptr [0x0093FD78], 0x00
    if (ua == ub) goto loc_002F39F0;  // 002F39CD jz 0x002F39F0
loc_002F39D0:
    if ((uint32_t(R8(c.esi + 0x10u)) & 0x8u) != 0) {  // 002F39D4 jz 0x002F39E9
        c.edx = R32(c.esi + 0x4u);  // 002F39D6 mov edx, [esi+0x04]
        c.eax = R32(c.esi);  // 002F39D9 mov eax, [esi]
        Push(c, c.edx);  // 002F39DB push edx
        Push(c, 0x93FD78u);  // 002F39DC push 0x93FD78
        CallAt(c, 0x002AFDB0, 0x002F39E6);  // 002F39E1 call 0x002AFDB0
        c.esp = c.esp + 0x8u;  // 002F39E6 add esp, 0x08
    }
    c.esi = R32(c.esi + 0x24u);  // 002F39E9 mov esi, [esi+0x24]
    if (c.esi != c.ebx) goto loc_002F39D0;  // 002F39EE jnz 0x002F39D0
loc_002F39F0:
    Push(c, 0x3FFu);  // 002F39F0 push 0x3FF
    c.eax = c.esp + 0x74u;  // 002F39F5 lea eax, [esp+0x74]
    Push(c, 0x93FD78u);  // 002F39F9 push 0x93FD78
    Push(c, c.eax);  // 002F39FE push eax
    CallAt(c, 0x001EED80, 0x002F3A04);  // 002F39FF call 0x001EED80
    c.eax = R32(0x9403ECu);  // 002F3A04 mov eax, [0x009403EC]
    c.ecx = c.esp + 0x7Cu;  // 002F3A09 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 002F3A0D push ecx
    c.eax = c.eax & 0xFFFFFFF7u;  // 002F3A0E and eax, 0xFFFFFFF7
    Push(c, c.edi);  // 002F3A11 push edi
    W8(c.esp + 0x483u, uint8_t(0x0u));  // 002F3A12 mov byte ptr [esp+0x483], 0x00
    W32(0x9403ECu, c.eax);  // 002F3A1A mov [0x009403EC], eax
    CallAt(c, 0x002BFD80, 0x002F3A24);  // 002F3A1F call 0x002BFD80
    c.esi = R32(0x93FCECu);  // 002F3A24 mov esi, [0x0093FCEC]
    c.esp = c.esp + 0x14u;  // 002F3A2A add esp, 0x14
    ua = c.esi; ub = c.ebx;
    W8(0x93F818u, uint8_t(0x0u));  // 002F3A2F mov byte ptr [0x0093F818], 0x00
    if (ua == ub) goto loc_002F3A57;  // 002F3A36 jz 0x002F3A57
loc_002F3A38:
    if ((uint32_t(R8(c.esi + 0x10u)) & 0x4u) != 0) {  // 002F3A3C jz 0x002F3A50
        c.eax = R32(c.esi + 0x4u);  // 002F3A3E mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 002F3A41 mov ecx, [esi]
        Push(c, 0x93F818u);  // 002F3A43 push 0x93F818
        CallAt(c, 0x002AFF40, 0x002F3A4D);  // 002F3A48 call 0x002AFF40
        c.esp = c.esp + 0x4u;  // 002F3A4D add esp, 0x04
    }
    c.esi = R32(c.esi + 0x24u);  // 002F3A50 mov esi, [esi+0x24]
    if (c.esi != c.ebx) goto loc_002F3A38;  // 002F3A55 jnz 0x002F3A38
loc_002F3A57:
    Push(c, 0x93F818u);  // 002F3A57 push 0x93F818
    Push(c, c.ebx);  // 002F3A5C push ebx
    CallAt(c, 0x002BFD80, 0x002F3A62);  // 002F3A5D call 0x002BFD80
    c.ecx = R32(0x9403ECu);  // 002F3A62 mov ecx, [0x009403EC]
    Push(c, c.edi);  // 002F3A68 push edi
    c.ecx = c.ecx & 0xFFFFFFFBu;  // 002F3A69 and ecx, 0xFFFFFFFB
    Push(c, 0x82E058u);  // 002F3A6C push 0x82E058
    Push(c, 0x82BC68u);  // 002F3A71 push 0x82BC68
    W32(0x9403ECu, c.ecx);  // 002F3A76 mov [0x009403EC], ecx
    CallAt(c, 0x0029C030, 0x002F3A81);  // 002F3A7C call 0x0029C030
    c.eax = R32(0x8DCE48u);  // 002F3A81 mov eax, [0x008DCE48]
    c.esp = c.esp + 0x14u;  // 002F3A86 add esp, 0x14
    if (int32_t(c.eax) <= int32_t(c.ebx)) {  // 002F3A8B jnle 0x002F3AA0
        c.edx = R32(0x95F8FCu);  // 002F3A8D mov edx, [0x0095F8FC]
        c.eax = R32(c.edx + 0x4u);  // 002F3A93 mov eax, [edx+0x04]
        c.esi = R32(c.eax + 0x14u);  // 002F3A96 mov esi, [eax+0x14]
        CallAt(c, 0x0033AC10, 0x002F3A9E);  // 002F3A99 call 0x0033AC10
        goto loc_002F3AE5;  // 002F3A9E jmp 0x002F3AE5
    }
    ua = c.eax; ub = 0x5u;
    Push(c, 0x3F800000u);  // 002F3AA3 push 0x3F800000
    if (int32_t(ua) <= int32_t(ub)) {  // 002F3AA8 jnle 0x002F3ABD
        c.ecx = R32(0x95F8FCu);  // 002F3AAA mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 002F3AB0 mov edx, [ecx+0x04]
        c.eax = R32(c.edx + 0xCu);  // 002F3AB3 mov eax, [edx+0x0C]
        CallAt(c, 0x003134E0, 0x002F3ABB);  // 002F3AB6 call 0x003134E0
        goto loc_002F3AE5;  // 002F3ABB jmp 0x002F3AE5
    }
    if (int32_t(c.eax) <= int32_t(0x8u)) {  // 002F3AC0 jnle 0x002F3AD4
        c.eax = R32(0x95F8FCu);  // 002F3AC2 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 002F3AC7 mov ecx, [eax+0x04]
        c.eax = R32(c.ecx + 0x10u);  // 002F3ACA mov eax, [ecx+0x10]
        CallAt(c, 0x00313240, 0x002F3AD2);  // 002F3ACD call 0x00313240
        goto loc_002F3AE5;  // 002F3AD2 jmp 0x002F3AE5
    }
    c.edx = R32(0x95F8FCu);  // 002F3AD4 mov edx, [0x0095F8FC]
    c.eax = R32(c.edx + 0x4u);  // 002F3ADA mov eax, [edx+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002F3ADD mov eax, [eax+0x08]
    CallAt(c, 0x00313790, 0x002F3AE5);  // 002F3AE0 call 0x00313790
loc_002F3AE5:
    CallAt(c, 0x002F1E60, 0x002F3AEA);  // 002F3AE5 call 0x002F1E60
    c.ecx = R32(0x95F4F4u);  // 002F3AEA mov ecx, [0x0095F4F4]
    c.eax = R32(c.ecx + 0x194u);  // 002F3AF0 mov eax, [ecx+0x194]
    ua = c.eax; ub = c.ebx;
    c.esi = c.ecx + 0x194u;  // 002F3AF8 lea esi, [ecx+0x194]
    W32(c.esp + 0xCu, c.ecx);  // 002F3AFE mov [esp+0x0C], ecx
    if (ua == ub) goto loc_002F3B2D;  // 002F3B02 jz 0x002F3B2D
    c.edx = R32(c.eax + 0xCu);  // 002F3B04 mov edx, [eax+0x0C]
    c.edi = 0u;  // 002F3B07 xor edi, edi
    if (int32_t(c.edx) <= int32_t(c.ebx)) goto loc_002F3B2D;  // 002F3B0B jle 0x002F3B2D
    c.ebx = c.ecx + 0x8u;  // 002F3B0D lea ebx, [ecx+0x08]
loc_002F3B10:
    if (R32(c.ebx) != 0x0u) {  // 002F3B13 jz 0x002F3B20
        c.eax = R32(c.esp + 0xCu);  // 002F3B15 mov eax, [esp+0x0C]
        c.ecx = c.edi;  // 002F3B19 mov ecx, edi
        CallAt(c, 0x002B0E80, 0x002F3B20);  // 002F3B1B call 0x002B0E80
    }
    c.ecx = R32(c.esi);  // 002F3B20 mov ecx, [esi]
    c.eax = R32(c.ecx + 0xCu);  // 002F3B22 mov eax, [ecx+0x0C]
    c.edi = c.edi + 1u;  // 002F3B25 inc edi
    c.ebx = c.ebx + 0x4u;  // 002F3B26 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002F3B10;  // 002F3B2B jl 0x002F3B10
loc_002F3B2D:
    c.eax = R32(c.esi);  // 002F3B2D mov eax, [esi]
    if (c.eax == 0) goto loc_002F3B60;  // 002F3B31 jz 0x002F3B60
    c.ecx = R32(c.eax + 0xCu);  // 002F3B33 mov ecx, [eax+0x0C]
    c.edi = 0u;  // 002F3B36 xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_002F3B60;  // 002F3B3A jle 0x002F3B60
    c.ebx = R32(c.esp + 0xCu);  // 002F3B3C mov ebx, [esp+0x0C]
    c.ebx = c.ebx + 0x8u;  // 002F3B40 add ebx, 0x08
loc_002F3B43:
    if (R32(c.ebx) != 0x0u) {  // 002F3B46 jz 0x002F3B53
        c.eax = R32(c.esp + 0xCu);  // 002F3B48 mov eax, [esp+0x0C]
        c.ecx = c.edi;  // 002F3B4C mov ecx, edi
        CallAt(c, 0x002C0950, 0x002F3B53);  // 002F3B4E call 0x002C0950
    }
    c.edx = R32(c.esi);  // 002F3B53 mov edx, [esi]
    c.eax = R32(c.edx + 0xCu);  // 002F3B55 mov eax, [edx+0x0C]
    c.edi = c.edi + 1u;  // 002F3B58 inc edi
    c.ebx = c.ebx + 0x4u;  // 002F3B59 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002F3B43;  // 002F3B5E jl 0x002F3B43
loc_002F3B60:
    c.eax = R32(0x95BF0Cu);  // 002F3B60 mov eax, [0x0095BF0C]
    if (c.eax != 0) {  // 002F3B67 jz 0x002F3B72
        c.ecx = R32(c.esp + 0xCu);  // 002F3B69 mov ecx, [esp+0x0C]
        CallAt(c, 0x002B9870, 0x002F3B72);  // 002F3B6D call 0x002B9870
    }
    c.edi = R32(0x927E8Cu);  // 002F3B72 mov edi, [0x00927E8C]
    c.ecx = c.edi;  // 002F3B78 mov ecx, edi
    c.ecx = c.ecx - c.edi;  // 002F3B7A sub ecx, edi
    c.eax = 0x22B63CBFu;  // 002F3B7C mov eax, 0x22B63CBF
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002F3B81 imul ecx
    c.ecx = R32(0x95F534u);  // 002F3B83 mov ecx, [0x0095F534]
    c.edx = uint32_t(int32_t(c.edx) >> 9u);  // 002F3B89 sar edx, 0x09
    c.eax = c.edx;  // 002F3B8C mov eax, edx
    c.eax = c.eax >> 31u;  // 002F3B8E shr eax, 0x1F
    W8(0x986015u, uint8_t(0x1u));  // 002F3B91 mov byte ptr [0x00986015], 0x01
    W8(0x986016u, uint8_t(0x1u));  // 002F3B98 mov byte ptr [0x00986016], 0x01
    c.eax = c.eax + c.edx;  // 002F3B9F add eax, edx
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);  // 002F3BA1 mov esi, [ecx+eax*4+0x04]
    c.eax = R32(c.esi + 0x224u);  // 002F3BA5 mov eax, [esi+0x224]
    W32(c.edi + 0x164u, c.eax);  // 002F3BAB mov [edi+0x164], eax
    c.eax = R32(c.esi + 0x224u);  // 002F3BB1 mov eax, [esi+0x224]
    Push(c, c.eax);  // 002F3BB7 push eax
    CallAt(c, 0x00251730, 0x002F3BBD);  // 002F3BB8 call 0x00251730
    c.edx = R32(0x95F50Cu);  // 002F3BBD mov edx, [0x0095F50C]
    W32(c.edi + 0x168u, 0xFFFFFFFFu);  // 002F3BC3 mov dword ptr [edi+0x168], 0xFFFFFFFF
    c.esi = R32(c.esi + 0x224u);  // 002F3BCD mov esi, [esi+0x224]
    Push(c, c.esi);  // 002F3BD3 push esi
    Push(c, 0x3u);  // 002F3BD4 push 0x03
    CallAt(c, 0x002A84E0, 0x002F3BDB);  // 002F3BD6 call 0x002A84E0
    Push(c, 0x32u);  // 002F3BDB push 0x32
    CallAt(c, 0x002C4E50, 0x002F3BE2);  // 002F3BDD call 0x002C4E50
    c.eax = R32(0x93FC28u);  // 002F3BE2 mov eax, [0x0093FC28]
    c.esp = c.esp + 0x10u;  // 002F3BE7 add esp, 0x10
    c.eax = c.eax + 1u;  // 002F3BEA inc eax
    ua = c.eax;
    W32(0x93FC28u, c.eax);  // 002F3BEB mov [0x0093FC28], eax
    c.ebx = 0x1u;  // 002F3BF0 mov ebx, 0x01
    if (ua == 0) {  // 002F3BF5 jnz 0x002F3BFD
        W32(0x93FC28u, c.ebx);  // 002F3BF7 mov [0x0093FC28], ebx
    }
    c.edx = R32(c.ebp + 0xCu);  // 002F3BFD mov edx, [ebp+0x0C]
    Push(c, c.edx);  // 002F3C00 push edx
    c.edx = R32(0x95F50Cu);  // 002F3C01 mov edx, [0x0095F50C]
    Push(c, 0x7u);  // 002F3C07 push 0x07
    W32(0x95F510u, c.ebx);  // 002F3C09 mov [0x0095F510], ebx
    CallAt(c, 0x002A84E0, 0x002F3C14);  // 002F3C0F call 0x002A84E0
    c.eax = R32(0x93FC28u);  // 002F3C14 mov eax, [0x0093FC28]
    c.esp = c.esp + 0x8u;  // 002F3C19 add esp, 0x08
    c.eax = c.eax + 1u;  // 002F3C1C inc eax
    ua = c.eax;
    W32(0x93FC28u, c.eax);  // 002F3C1D mov [0x0093FC28], eax
    if (ua == 0) {  // 002F3C22 jnz 0x002F3C2A
        W32(0x93FC28u, c.ebx);  // 002F3C24 mov [0x0093FC28], ebx
    }
    Push(c, 0x32u);  // 002F3C2A push 0x32
    W32(0x95F510u, c.ebx);  // 002F3C2C mov [0x0095F510], ebx
    CallAt(c, 0x00274660, 0x002F3C37);  // 002F3C32 call 0x00274660
    c.eax = R32(c.edi + 0x6B4u);  // 002F3C37 mov eax, [edi+0x6B4]
    Push(c, 0x964CE0u);  // 002F3C3D push 0x964CE0
    W32(0x95F510u, 0x0u);  // 002F3C42 mov dword ptr [0x0095F510], 0x00
    W32(c.edi + 0x2Cu, c.eax);  // 002F3C4C mov [edi+0x2C], eax
    CallAt(c, 0x002D55D0, 0x002F3C54);  // 002F3C4F call 0x002D55D0
    c.esp = c.esp + 0x8u;  // 002F3C54 add esp, 0x08
    CallAt(c, 0x002F2DB0, 0x002F3C5C);  // 002F3C57 call 0x002F2DB0
    c.eax = R32(0x8DCE48u);  // 002F3C5C mov eax, [0x008DCE48]
    if (int32_t(c.eax) <= 0) {  // 002F3C63 jnle 0x002F3C78
        c.ecx = R32(0x95F8FCu);  // 002F3C65 mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 002F3C6B mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x14u);  // 002F3C6E mov esi, [edx+0x14]
        CallAt(c, 0x0033AC10, 0x002F3C76);  // 002F3C71 call 0x0033AC10
        goto loc_002F3CBD;  // 002F3C76 jmp 0x002F3CBD
    }
    ua = c.eax; ub = 0x5u;
    Push(c, 0x3F733333u);  // 002F3C7B push 0x3F733333
    if (int32_t(ua) <= int32_t(ub)) {  // 002F3C80 jnle 0x002F3C94
        c.eax = R32(0x95F8FCu);  // 002F3C82 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 002F3C87 mov ecx, [eax+0x04]
        c.eax = R32(c.ecx + 0xCu);  // 002F3C8A mov eax, [ecx+0x0C]
        CallAt(c, 0x003134E0, 0x002F3C92);  // 002F3C8D call 0x003134E0
        goto loc_002F3CBD;  // 002F3C92 jmp 0x002F3CBD
    }
    if (int32_t(c.eax) <= int32_t(0x8u)) {  // 002F3C97 jnle 0x002F3CAC
        c.edx = R32(0x95F8FCu);  // 002F3C99 mov edx, [0x0095F8FC]
        c.eax = R32(c.edx + 0x4u);  // 002F3C9F mov eax, [edx+0x04]
        c.eax = R32(c.eax + 0x10u);  // 002F3CA2 mov eax, [eax+0x10]
        CallAt(c, 0x00313240, 0x002F3CAA);  // 002F3CA5 call 0x00313240
        goto loc_002F3CBD;  // 002F3CAA jmp 0x002F3CBD
    }
    c.ecx = R32(0x95F8FCu);  // 002F3CAC mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 002F3CB2 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x8u);  // 002F3CB5 mov eax, [edx+0x08]
    CallAt(c, 0x00313790, 0x002F3CBD);  // 002F3CB8 call 0x00313790
loc_002F3CBD:
    CallAt(c, 0x002F1E60, 0x002F3CC2);  // 002F3CBD call 0x002F1E60
    W32(0x93FC28u, R32(0x93FC28u) + 1u);  // 002F3CC2 inc [0x0093FC28]
    if (R32(0x93FC28u) == 0) {  // 002F3CC8 jnz 0x002F3CD0
        W32(0x93FC28u, c.ebx);  // 002F3CCA mov [0x0093FC28], ebx
    }
    c.eax = R32(0x964CD0u);  // 002F3CD0 mov eax, [0x00964CD0]
    c.ecx = R32(c.ebp + 0xCu);  // 002F3CD5 mov ecx, [ebp+0x0C]
    c.edx = R32(0x95F50Cu);  // 002F3CD8 mov edx, [0x0095F50C]
    Push(c, c.eax);  // 002F3CDE push eax
    Push(c, c.ecx);  // 002F3CDF push ecx
    Push(c, 0x8u);  // 002F3CE0 push 0x08
    W32(0x95F510u, c.ebx);  // 002F3CE2 mov [0x0095F510], ebx
    CallAt(c, 0x002A84E0, 0x002F3CED);  // 002F3CE8 call 0x002A84E0
    c.edx = R32(0x95F50Cu);  // 002F3CED mov edx, [0x0095F50C]
    Push(c, 0x13u);  // 002F3CF3 push 0x13
    W32(0x95F510u, 0x0u);  // 002F3CF5 mov dword ptr [0x0095F510], 0x00
    CallAt(c, 0x002A84E0, 0x002F3D04);  // 002F3CFF call 0x002A84E0
    W32(0x92F094u, c.eax);  // 002F3D04 mov [0x0092F094], eax
    c.eax = R32(0x927E8Cu);  // 002F3D09 mov eax, [0x00927E8C]
    c.esp = c.esp + 0x10u;  // 002F3D0E add esp, 0x10
    if (c.eax != 0) {  // 002F3D13 jz 0x002F3D3F
        c.edx = R32(0x95F50Cu);  // 002F3D15 mov edx, [0x0095F50C]
        Push(c, 0x15u);  // 002F3D1B push 0x15
        CallAt(c, 0x002A84E0, 0x002F3D22);  // 002F3D1D call 0x002A84E0
        c.ebx = R32(0x927E8Cu);  // 002F3D22 mov ebx, [0x00927E8C]
        c.esp = c.esp + 0x4u;  // 002F3D28 add esp, 0x04
        CallAt(c, 0x002E4750, 0x002F3D30);  // 002F3D2B call 0x002E4750
        W32(0x92F548u, 0x0u);  // 002F3D30 mov dword ptr [0x0092F548], 0x00
        c.ebx = 0x1u;  // 002F3D3A mov ebx, 0x01
    }
    CallAt(c, 0x002A40F0, 0x002F3D44);  // 002F3D3F call 0x002A40F0
    c.edx = R32(c.edi + 0x6B4u);  // 002F3D44 mov edx, [edi+0x6B4]
    Push(c, 0x964CE0u);  // 002F3D4A push 0x964CE0
    W32(c.edi + 0x2Cu, c.edx);  // 002F3D4F mov [edi+0x2C], edx
    CallAt(c, 0x002D55D0, 0x002F3D57);  // 002F3D52 call 0x002D55D0
    c.eax = R32(c.ebp + 0x8u);  // 002F3D57 mov eax, [ebp+0x08]
    c.esi = R32(0x95F4C0u);  // 002F3D5A mov esi, [0x0095F4C0]
    c.esp = c.esp + 0x4u;  // 002F3D60 add esp, 0x04
    Push(c, c.eax);  // 002F3D63 push eax
    c.ecx = c.esp + 0x54u;  // 002F3D64 lea ecx, [esp+0x54]
    CallAt(c, 0x00011060, 0x002F3D6D);  // 002F3D68 call 0x00011060
    c.ecx = c.esp + 0x50u;  // 002F3D6D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 002F3D71 push ecx
    c.eax = c.esi;  // 002F3D72 mov eax, esi
    CallAt(c, 0x002BDBD0, 0x002F3D79);  // 002F3D74 call 0x002BDBD0
    if ((c.eax & 0xFF) != 0) goto loc_002F3D96;  // 002F3D7B jnz 0x002F3D96
    // 002F3D7D lea ecx, [ecx] (filler)
loc_002F3D80:
    Push(c, c.esi);  // 002F3D80 push esi
    CallAt(c, 0x002C8F60, 0x002F3D86);  // 002F3D81 call 0x002C8F60
    c.edx = c.esp + 0x50u;  // 002F3D86 lea edx, [esp+0x50]
    Push(c, c.edx);  // 002F3D8A push edx
    c.eax = c.esi;  // 002F3D8B mov eax, esi
    CallAt(c, 0x002BDBD0, 0x002F3D92);  // 002F3D8D call 0x002BDBD0
    if ((c.eax & 0xFF) == 0) goto loc_002F3D80;  // 002F3D94 jz 0x002F3D80
loc_002F3D96:
    c.eax = R32(0x92F094u);  // 002F3D96 mov eax, [0x0092F094]
    Push(c, c.ebx);  // 002F3D9B push ebx
    Push(c, 0x82E058u);  // 002F3D9C push 0x82E058
    c.esi = 0x2u;  // 002F3DA1 mov esi, 0x02
    Push(c, 0x82CA00u);  // 002F3DA6 push 0x82CA00
    W32(0x92BDF0u, c.esi);  // 002F3DAB mov [0x0092BDF0], esi
    W32(0x9606B0u, c.eax);  // 002F3DB1 mov [0x009606B0], eax
    W32(0x9606B4u, c.eax);  // 002F3DB6 mov [0x009606B4], eax
    CallAt(c, 0x0029C030, 0x002F3DC0);  // 002F3DBB call 0x0029C030
    c.edx = R32(0x95F638u);  // 002F3DC0 mov edx, [0x0095F638]
    c.esp = c.esp + 0xCu;  // 002F3DC6 add esp, 0x0C
    W32(0x964CD4u, c.esi);  // 002F3DC9 mov [0x00964CD4], esi
    CallAt(c, 0x0028C690, 0x002F3DD4);  // 002F3DCF call 0x0028C690
    c.edi = Pop(c);  // 002F3DD4 pop edi
    c.esi = Pop(c);  // 002F3DD5 pop esi
    c.ebx = Pop(c);  // 002F3DD6 pop ebx
    c.esp = c.ebp;  // 002F3DD7 mov esp, ebp
    c.ebp = Pop(c);  // 002F3DD9 pop ebp
    return Ret(c);  // 002F3DDA ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002F3140) { decomp::exact::SV_SpawnServer(ctx); }
