// qcommon/files: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// File_FindReadyRequest (000CA250): (stack the reader wanted, 0 for any) goes through the read requests of the list at 0x920798 for one that is not yet
// started (+0x2C): the highest priority (+0x20), and of those the lowest position (+0x30); its handle, or -1
void File_FindReadyRequest(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000CA250 sub esp, 0x0C
    Push(c, c.ebx);  // 000CA253 push ebx
    Push(c, c.esi);  // 000CA254 push esi
    c.esi = c.esi | 0xFFFFFFFFu;  // 000CA255 or esi, 0xFFFFFFFF
    Push(c, 0x920798u);  // 000CA258 push 0x920798
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 000CA25D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    W32(c.esp + 0x14u, 0x0u);  // 000CA265 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x10u, c.esi);  // 000CA26D mov [esp+0x10], esi
    CallAt(c, 0x000CB5E0, 0x000CA276);  // 000CA271 call 0x000CB5E0
    c.ebx = c.eax;  // 000CA276 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 000CA278 add esp, 0x04
    if (c.ebx == 0xFFFFFFFFu) goto loc_000CA376;  // 000CA27E jz 0x000CA376
    Push(c, c.ebp);  // 000CA284 push ebp
    Push(c, c.edi);  // 000CA285 push edi
loc_000CA286:
    Push(c, c.ebx);  // 000CA286 push ebx
    Push(c, 0x920798u);  // 000CA287 push 0x920798
    c.ebp = c.ebx;  // 000CA28C mov ebp, ebx
    CallAt(c, 0x000CB440, 0x000CA293);  // 000CA28E call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA293 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000CA299 jz 0x000CA2AA
        c.ecx = R32(0x920810u);  // 000CA29B mov ecx, [0x00920810]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000CA2A1 imul eax, eax, 0x44
        c.eax = c.eax + c.ecx;  // 000CA2A4 add eax, ecx
        c.esi = c.eax;  // 000CA2A6 mov esi, eax
        goto loc_000CA2AC;  // 000CA2A8 jmp 0x000CA2AC
    }
    c.esi = 0u;  // 000CA2AA xor esi, esi
loc_000CA2AC:
    Push(c, c.ebx);  // 000CA2AC push ebx
    Push(c, 0x920798u);  // 000CA2AD push 0x920798
    CallAt(c, 0x000CB600, 0x000CA2B7);  // 000CA2B2 call 0x000CB600
    c.ebx = c.eax;  // 000CA2B7 mov ebx, eax
    c.eax = R32(c.esi + 0x2Cu);  // 000CA2B9 mov eax, [esi+0x2C]
    c.esp = c.esp + 0x8u;  // 000CA2BC add esp, 0x08
    if (c.eax != 0) goto loc_000CA361;  // 000CA2C1 jnz 0x000CA361
    c.eax = R32(c.esp + 0x20u);  // 000CA2C7 mov eax, [esp+0x20]
    if (c.eax == 0) goto loc_000CA336;  // 000CA2CD jz 0x000CA336
    c.edi = R32(c.esi + 0xCu);  // 000CA2CF mov edi, [esi+0x0C]
    Push(c, c.edi);  // 000CA2D2 push edi
    Push(c, 0x9207E8u);  // 000CA2D3 push 0x9207E8
    CallAt(c, 0x000CB440, 0x000CA2DD);  // 000CA2D8 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA2DD add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000CA304;  // 000CA2E3 jz 0x000CA304
    c.ecx = R32(0x920820u);  // 000CA2E5 mov ecx, [0x00920820]
    c.eax = c.eax + c.eax * 8;  // 000CA2EB lea eax, [eax+eax*8]
    c.eax = c.ecx + c.eax * 4;  // 000CA2EE lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_000CA304;  // 000CA2F3 jz 0x000CA304
    if (R32(c.eax + 0x20u) == 0x1u) {  // 000CA2F9 jnz 0x000CA300
        c.eax = R32(c.eax + 0x8u);  // 000CA2FB mov eax, [eax+0x08]
        goto loc_000CA307;  // 000CA2FE jmp 0x000CA307
    }
    c.eax = c.edi;  // 000CA300 mov eax, edi
    goto loc_000CA307;  // 000CA302 jmp 0x000CA307
loc_000CA304:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CA304 or eax, 0xFFFFFFFF
loc_000CA307:
    Push(c, c.eax);  // 000CA307 push eax
    Push(c, 0x9207E8u);  // 000CA308 push 0x9207E8
    CallAt(c, 0x000CB440, 0x000CA312);  // 000CA30D call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA312 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000CA32E;  // 000CA318 jz 0x000CA32E
    c.edx = c.eax + c.eax * 8;  // 000CA31A lea edx, [eax+eax*8]
    c.eax = R32(0x920820u);  // 000CA31D mov eax, [0x00920820]
    c.eax = c.eax + c.edx * 4;  // 000CA322 lea eax, [eax+edx*4]
    if (c.eax == 0) goto loc_000CA32E;  // 000CA327 jz 0x000CA32E
    c.eax = R32(c.eax + 0x8u);  // 000CA329 mov eax, [eax+0x08]
    goto loc_000CA330;  // 000CA32C jmp 0x000CA330
loc_000CA32E:
    c.eax = 0u;  // 000CA32E xor eax, eax
loc_000CA330:
    if (c.eax != R32(c.esp + 0x20u)) goto loc_000CA361;  // 000CA334 jnz 0x000CA361
loc_000CA336:
    c.eax = R32(c.esi + 0x20u);  // 000CA336 mov eax, [esi+0x20]
    c.ecx = R32(c.esp + 0x18u);  // 000CA339 mov ecx, [esp+0x18]
    if (c.eax > c.ecx) {  // 000CA33F jbe 0x000CA34E
        c.ecx = R32(c.esi + 0x30u);  // 000CA341 mov ecx, [esi+0x30]
        W32(c.esp + 0x18u, c.eax);  // 000CA344 mov [esp+0x18], eax
        W32(c.esp + 0x10u, c.ecx);  // 000CA348 mov [esp+0x10], ecx
        goto loc_000CA35D;  // 000CA34C jmp 0x000CA35D
    }
    if (c.eax != c.ecx) goto loc_000CA361;  // 000CA34E jnz 0x000CA361
    c.eax = R32(c.esi + 0x30u);  // 000CA350 mov eax, [esi+0x30]
    if (c.eax >= R32(c.esp + 0x10u)) goto loc_000CA361;  // 000CA357 jnb 0x000CA361
    W32(c.esp + 0x10u, c.eax);  // 000CA359 mov [esp+0x10], eax
loc_000CA35D:
    W32(c.esp + 0x14u, c.ebp);  // 000CA35D mov [esp+0x14], ebp
loc_000CA361:
    if (c.ebx != 0xFFFFFFFFu) goto loc_000CA286;  // 000CA364 jnz 0x000CA286
    c.eax = R32(c.esp + 0x14u);  // 000CA36A mov eax, [esp+0x14]
    c.edi = Pop(c);  // 000CA36E pop edi
    c.ebp = Pop(c);  // 000CA36F pop ebp
    c.esi = Pop(c);  // 000CA370 pop esi
    c.ebx = Pop(c);  // 000CA371 pop ebx
    c.esp = c.esp + 0xCu;  // 000CA372 add esp, 0x0C
    return Ret(c);  // 000CA375 ret
loc_000CA376:
    c.eax = c.esi;  // 000CA376 mov eax, esi
    c.esi = Pop(c);  // 000CA378 pop esi
    c.ebx = Pop(c);  // 000CA379 pop ebx
    c.esp = c.esp + 0xCu;  // 000CA37A add esp, 0x0C
    return Ret(c);  // 000CA37D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000CA250) { decomp::exact::File_FindReadyRequest(ctx); }
