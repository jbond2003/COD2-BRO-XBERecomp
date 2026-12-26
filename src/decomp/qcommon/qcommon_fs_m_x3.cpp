// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_0028C600 (0028C600): not in the symbol list
void Func_0028C600(X86Context& c) {
    Push(c, c.esi);  // 0028C600 push esi
    Push(c, c.edi);  // 0028C601 push edi
    c.edi = R32(c.eax + 0x368u);  // 0028C602 mov edi, [eax+0x368]
    if (c.edi != 0) {  // 0028C60A jz 0x0028C610
        c.esi = R32(c.edi);  // 0028C60C mov esi, [edi]
        goto loc_0028C612;  // 0028C60E jmp 0x0028C612
    }
    c.esi = 0u;  // 0028C610 xor esi, esi
loc_0028C612:
    c.eax = c.eax + 0x36Cu;  // 0028C612 add eax, 0x36C
    if (c.edi == c.eax) goto loc_0028C640;  // 0028C619 jz 0x0028C640
    if (c.esi == 0) goto loc_0028C640;  // 0028C61D jz 0x0028C640
loc_0028C620:
    c.eax = R32(c.edi + 0x78u);  // 0028C620 mov eax, [edi+0x78]
    if (c.eax != 0) {  // 0028C625 jz 0x0028C638
        c.eax = R32(c.eax + 0x4u);  // 0028C627 mov eax, [eax+0x04]
        Push(c, c.ebx);  // 0028C62A push ebx
        Push(c, c.eax);  // 0028C62B push eax
        CallAt(c, 0x001F1443, 0x0028C631);  // 0028C62C call 0x001F1443
        c.esp = c.esp + 0x8u;  // 0028C631 add esp, 0x08
        if (c.eax == 0) goto loc_0028C646;  // 0028C636 jz 0x0028C646
    }
    c.edi = c.esi;  // 0028C638 mov edi, esi
    c.esi = R32(c.esi);  // 0028C63A mov esi, [esi]
    if (c.esi != 0) goto loc_0028C620;  // 0028C63E jnz 0x0028C620
loc_0028C640:
    c.edi = Pop(c);  // 0028C640 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 0028C641 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0028C644 pop esi
    return Ret(c);  // 0028C645 ret
loc_0028C646:
    c.eax = R32(c.edi + 0x74u);  // 0028C646 mov eax, [edi+0x74]
    c.edi = Pop(c);  // 0028C649 pop edi
    c.esi = Pop(c);  // 0028C64A pop esi
    return Ret(c);  // 0028C64B ret
}

// Func_002940A7 (002940A7): not in the symbol list
void Func_002940A7(X86Context& c) {
    Push(c, 0x837D8Cu);  // 002940A7 push 0x837D8C
    Push(c, 0x1u);  // 002940AC push 0x01
    CallAt(c, 0x002938F0, 0x002940B3);  // 002940AE call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002940B3 add esp, 0x08
    x86_trap(c, 0x2940B6, "int3");  // 002940B6 int3
}

// Func_0029D2D0 (0029D2D0): not in the symbol list
void Func_0029D2D0(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x80u;  // 0029D2D0 sub esp, 0x80
    Push(c, c.ebp);  // 0029D2D6 push ebp
    Push(c, c.esi);  // 0029D2D7 push esi
    c.ecx = 0u;  // 0029D2D8 xor ecx, ecx
    c.eax = 0x9478C0u;  // 0029D2DA mov eax, 0x9478C0
    Push(c, c.edi);  // 0029D2DF push edi
loc_0029D2E0:
    if (R32(c.eax) == 0x0u) goto loc_0029D34C;  // 0029D2E3 jz 0x0029D34C
    c.eax = c.eax + 0x120u;  // 0029D2E5 add eax, 0x120
    c.ecx = c.ecx + 1u;  // 0029D2EA inc ecx
    if (int32_t(c.eax) < int32_t(0x947B00u)) goto loc_0029D2E0;  // 0029D2F0 jl 0x0029D2E0
    Push(c, 0x8380D4u);  // 0029D2F2 push 0x8380D4
    Push(c, 0x1u);  // 0029D2F7 push 0x01
    CallAt(c, 0x002938F0, 0x0029D2FE);  // 0029D2F9 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 0029D2FE add esp, 0x08
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0029D301 or ebp, 0xFFFFFFFF
loc_0029D304:
    c.ecx = R32(0x947798u);  // 0029D304 mov ecx, [0x00947798]
    c.edi = c.ebp + c.ebp * 8;  // 0029D30A lea edi, [ebp+ebp*8]
    Push(c, 0x0u);  // 0029D30E push 0x00
    c.eax = c.esp + 0x10u;  // 0029D310 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0029D314 push eax
    c.edi = c.edi << 5u;  // 0029D315 shl edi, 0x05
    W32(c.edi + 0x9477B8u, 0x0u);  // 0029D318 mov dword ptr [edi+0x9477B8], 0x00
    c.ecx = R32(c.ecx + 0x4u);  // 0029D322 mov ecx, [ecx+0x04]
    Push(c, c.ebx);  // 0029D325 push ebx
    c.eax = 0x93FC30u;  // 0029D326 mov eax, 0x93FC30
    CallAt(c, 0x00297EF0, 0x0029D330);  // 0029D32B call 0x00297EF0
    c.esp = c.esp + 0xCu;  // 0029D330 add esp, 0x0C
    c.esi = c.esp + 0xCu;  // 0029D333 lea esi, [esp+0x0C]
    CallAt(c, 0x00295EB0, 0x0029D33C);  // 0029D337 call 0x00295EB0
    if (c.eax == 0) goto loc_0029D351;  // 0029D33E jz 0x0029D351
    c.edi = Pop(c);  // 0029D340 pop edi
    c.esi = Pop(c);  // 0029D341 pop esi
    c.eax = 0u;  // 0029D342 xor eax, eax
    c.ebp = Pop(c);  // 0029D344 pop ebp
    c.esp = c.esp + 0x80u;  // 0029D345 add esp, 0x80
    return Ret(c);  // 0029D34B ret
loc_0029D34C:
    c.ebp = c.ecx + 0x1u;  // 0029D34C lea ebp, [ecx+0x01]
    goto loc_0029D304;  // 0029D34F jmp 0x0029D304
loc_0029D351:
    c.edx = c.esp + 0xCu;  // 0029D351 lea edx, [esp+0x0C]
    Push(c, 0x838028u);  // 0029D355 push 0x838028
    Push(c, c.edx);  // 0029D35A push edx
    CallAt(c, 0x001EE901, 0x0029D360);  // 0029D35B call 0x001EE901
    c.esp = c.esp + 0x8u;  // 0029D360 add esp, 0x08
    Push(c, 0x838014u);  // 0029D363 push 0x838014
    CallAt(c, 0x001E7608, 0x0029D36D);  // 0029D368 call 0x001E7608
    c.eax = c.esp + 0xCu;  // 0029D36D lea eax, [esp+0x0C]
    Push(c, 0x838010u);  // 0029D371 push 0x838010
    Push(c, c.eax);  // 0029D376 push eax
    CallAt(c, 0x001EFFB3, 0x0029D37C);  // 0029D377 call 0x001EFFB3
    Push(c, 0xFFu);  // 0029D37C push 0xFF
    c.esi = c.edi + 0x9477C0u;  // 0029D381 lea esi, [edi+0x9477C0]
    Push(c, c.ebx);  // 0029D387 push ebx
    Push(c, c.esi);  // 0029D388 push esi
    W32(c.edi + 0x9477A0u, c.eax);  // 0029D389 mov [edi+0x9477A0], eax
    CallAt(c, 0x001EED80, 0x0029D394);  // 0029D38F call 0x001EED80
    W8(c.esi + 0xFFu, uint8_t(0x0u));  // 0029D394 mov byte ptr [esi+0xFF], 0x00
    c.eax = R32(c.edi + 0x9477A0u);  // 0029D39B mov eax, [edi+0x9477A0]
    c.esp = c.esp + 0x14u;  // 0029D3A1 add esp, 0x14
    ua = c.eax;
    W32(c.edi + 0x9477A8u, 0x0u);  // 0029D3A6 mov dword ptr [edi+0x9477A8], 0x00
    if (ua == 0) {  // 0029D3B0 jnz 0x0029D3B4
        c.ebp = 0u;  // 0029D3B2 xor ebp, ebp
    }
    c.edi = Pop(c);  // 0029D3B4 pop edi
    c.esi = Pop(c);  // 0029D3B5 pop esi
    c.eax = c.ebp;  // 0029D3B6 mov eax, ebp
    c.ebp = Pop(c);  // 0029D3B8 pop ebp
    c.esp = c.esp + 0x80u;  // 0029D3B9 add esp, 0x80
    return Ret(c);  // 0029D3BF ret
}

// Func_002A8C40 (002A8C40): not in the symbol list
void Func_002A8C40(X86Context& c) {
    c.eax = R32(c.esi * 8 + 0x8D4CACu);  // 002A8C40 mov eax, [esi*8+0x8D4CAC]
    if (c.eax != 0) {  // 002A8C49 jz 0x002A8C4E
        c.eax = c.esi;  // 002A8C4B mov eax, esi
        return Ret(c);  // 002A8C4D ret
    }
    c.ecx = 0u;  // 002A8C4E xor ecx, ecx
    Push(c, c.edi);  // 002A8C50 push edi
loc_002A8C51:
    c.eax = c.ecx + c.esi * 1;  // 002A8C51 lea eax, [ecx+esi*1]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002A8C54 cdq
    c.edi = 0xEu;  // 002A8C55 mov edi, 0x0E
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.edi; if (!d) x86_trap(c, 0x2A8C5A, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A8C5A, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A8C5A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002A8C5A idiv edi
    c.eax = R32(c.edx * 8 + 0x8D4CACu);  // 002A8C5C mov eax, [edx*8+0x8D4CAC]
    if (c.eax == 0) {  // 002A8C65 jnz 0x002A8C70
        c.ecx = c.ecx + 1u;  // 002A8C67 inc ecx
        if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_002A8C51;  // 002A8C6A jl 0x002A8C51
        c.eax = 0u;  // 002A8C6C xor eax, eax
        c.edi = Pop(c);  // 002A8C6E pop edi
        return Ret(c);  // 002A8C6F ret
    }
    c.eax = c.ecx + c.esi * 1;  // 002A8C70 lea eax, [ecx+esi*1]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002A8C73 cdq
    c.ecx = 0xEu;  // 002A8C74 mov ecx, 0x0E
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2A8C79, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A8C79, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A8C79, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002A8C79 idiv ecx
    c.edi = Pop(c);  // 002A8C7B pop edi
    c.eax = c.edx;  // 002A8C7C mov eax, edx
    return Ret(c);  // 002A8C7E ret
}

// Func_0030C480 (0030C480): not in the symbol list
void Func_0030C480(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 0030C480 sub esp, 0x80
    Push(c, c.eax);  // 0030C486 push eax
    Push(c, 0x82AAECu);  // 0030C487 push 0x82AAEC
    CallAt(c, 0x000D0C80, 0x0030C491);  // 0030C48C call 0x000D0C80
    Push(c, c.eax);  // 0030C491 push eax
    c.ecx = c.esp + 0xCu;  // 0030C492 lea ecx, [esp+0x0C]
    Push(c, 0x82AADCu);  // 0030C496 push 0x82AADC
    Push(c, c.ecx);  // 0030C49B push ecx
    CallAt(c, 0x001EE901, 0x0030C4A1);  // 0030C49C call 0x001EE901
    c.edx = c.esp + 0x14u;  // 0030C4A1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0030C4A5 push edx
    CallAt(c, 0x000D1C40, 0x0030C4AB);  // 0030C4A6 call 0x000D1C40
    c.esp = c.esp + 0x98u;  // 0030C4AB add esp, 0x98
    return Ret(c);  // 0030C4B1 ret
}

// Func_00312400 (00312400): not in the symbol list
void Func_00312400(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 00312400 sub esp, 0x1C
    Push(c, c.ebp);  // 00312403 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 00312404 mov ebp, [esp+0x24]
    Push(c, c.esi);  // 00312408 push esi
    Push(c, c.edi);  // 00312409 push edi
    c.eax = c.esp + 0x18u;  // 0031240A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0031240E push eax
    CallAt(c, 0x001E7535, 0x00312414);  // 0031240F call 0x001E7535
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x18u)));  // 00312414 mov cx, word ptr [esp+0x18]
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x1Au)));  // 00312419 mov ax, word ptr [esp+0x1A]
    ua = (c.eax & 0xFFFF); ub = 0x1u;
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x20u)));  // 00312422 mov dx, word ptr [esp+0x20]
    SetLow16(c.esi, uint32_t(R16(c.esp + 0x22u)));  // 00312427 mov si, word ptr [esp+0x22]
    c.edi = R32(c.esp + 0x24u);  // 0031242C mov edi, [esp+0x24]
    W16(c.esp + 0xCu, uint16_t((c.ecx & 0xFFFF)));  // 00312430 mov word ptr [esp+0x0C], cx
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x1Eu)));  // 00312435 mov cx, word ptr [esp+0x1E]
    W16(c.esp + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 0031243A mov word ptr [esp+0x0E], ax
    W16(c.esp + 0x10u, uint16_t((c.ecx & 0xFFFF)));  // 0031243F mov word ptr [esp+0x10], cx
    W16(c.esp + 0x12u, uint16_t((c.edx & 0xFFFF)));  // 00312444 mov word ptr [esp+0x12], dx
    W16(c.esp + 0x14u, uint16_t((c.esi & 0xFFFF)));  // 00312449 mov word ptr [esp+0x14], si
    W16(c.esp + 0x16u, uint16_t((c.edi & 0xFFFF)));  // 0031244E mov word ptr [esp+0x16], di
    if (int16_t(ua) < int16_t(ub)) {  // 00312453 jnl 0x0031245E
        W16(c.esp + 0xEu, uint16_t(0x1u));  // 00312455 mov word ptr [esp+0x0E], 0x01
        goto loc_0031246B;  // 0031245C jmp 0x0031246B
    }
    if (int16_t((c.eax & 0xFFFF)) <= int16_t(0xCu)) goto loc_0031246B;  // 00312462 jle 0x0031246B
    W16(c.esp + 0xEu, uint16_t(0xCu));  // 00312464 mov word ptr [esp+0x0E], 0x0C
loc_0031246B:
    if (int16_t((c.ecx & 0xFFFF)) < int16_t(0x1u)) {  // 0031246F jnl 0x00312478
        W16(c.esp + 0xEu, uint16_t(0x1u));  // 00312471 mov word ptr [esp+0x0E], 0x01
    }
    if (int16_t((c.ecx & 0xFFFF)) > int16_t(0x1Fu)) {  // 0031247C jle 0x00312485
        W16(c.esp + 0xEu, uint16_t(0x1Fu));  // 0031247E mov word ptr [esp+0x0E], 0x1F
    }
    c.ecx = 0u;  // 00312485 xor ecx, ecx
    if (int16_t((c.edx & 0xFFFF)) < int16_t((c.ecx & 0xFFFF))) {  // 0031248A jnl 0x00312493
        W16(c.esp + 0x12u, uint16_t((c.ecx & 0xFFFF)));  // 0031248C mov word ptr [esp+0x12], cx
        goto loc_003124A0;  // 00312491 jmp 0x003124A0
    }
    if (int16_t((c.edx & 0xFFFF)) <= int16_t(0x17u)) goto loc_003124A0;  // 00312497 jle 0x003124A0
    W16(c.esp + 0x12u, uint16_t(0x17u));  // 00312499 mov word ptr [esp+0x12], 0x17
loc_003124A0:
    ua = (c.esi & 0xFFFF); ub = (c.ecx & 0xFFFF);
    c.eax = 0x3Bu;  // 003124A3 mov eax, 0x3B
    if (int16_t(ua) < int16_t(ub)) {  // 003124A8 jnl 0x003124B1
        W16(c.esp + 0x14u, uint16_t((c.ecx & 0xFFFF)));  // 003124AA mov word ptr [esp+0x14], cx
        goto loc_003124BB;  // 003124AF jmp 0x003124BB
    }
    if (int16_t((c.esi & 0xFFFF)) <= int16_t((c.eax & 0xFFFF))) goto loc_003124BB;  // 003124B4 jle 0x003124BB
    W16(c.esp + 0x14u, uint16_t((c.eax & 0xFFFF)));  // 003124B6 mov word ptr [esp+0x14], ax
loc_003124BB:
    if (int16_t((c.edi & 0xFFFF)) < int16_t((c.ecx & 0xFFFF))) {  // 003124BE jnl 0x003124C7
        W16(c.esp + 0x16u, uint16_t((c.ecx & 0xFFFF)));  // 003124C0 mov word ptr [esp+0x16], cx
        goto loc_003124D1;  // 003124C5 jmp 0x003124D1
    }
    if (int16_t((c.edi & 0xFFFF)) <= int16_t((c.eax & 0xFFFF))) goto loc_003124D1;  // 003124CA jle 0x003124D1
    W16(c.esp + 0x16u, uint16_t((c.eax & 0xFFFF)));  // 003124CC mov word ptr [esp+0x16], ax
loc_003124D1:
    c.eax = R32(c.esp + 0xCu);  // 003124D1 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x10u);  // 003124D5 mov ecx, [esp+0x10]
    c.edx = c.ebp;  // 003124D9 mov edx, ebp
    W32(c.edx, c.eax);  // 003124DB mov [edx], eax
    c.eax = R32(c.esp + 0x14u);  // 003124DD mov eax, [esp+0x14]
    c.edi = Pop(c);  // 003124E1 pop edi
    W32(c.edx + 0x4u, c.ecx);  // 003124E2 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 003124E5 mov [edx+0x08], eax
    c.esi = Pop(c);  // 003124E8 pop esi
    c.eax = c.ebp;  // 003124E9 mov eax, ebp
    c.ebp = Pop(c);  // 003124EB pop ebp
    c.esp = c.esp + 0x1Cu;  // 003124EC add esp, 0x1C
    return Ret(c);  // 003124EF ret
}

// Func_00330520 (00330520): not in the symbol list
void Func_00330520(X86Context& c) {
    c.eax = R32(0x3F8318u);  // 00330520 mov eax, [0x003F8318]
    c.ecx = R32(c.eax + 0x1A04u);  // 00330525 mov ecx, [eax+0x1A04]
    if (c.ecx == 0) goto loc_00330553;  // 0033052D jz 0x00330553
    c.eax = R32(c.ecx);  // 0033052F mov eax, [ecx]
    if ((c.eax & 0xFFFFu) != 0) goto loc_00330551;  // 00330536 jnz 0x00330551
    c.eax = c.eax & 0x70000u;  // 00330538 and eax, 0x70000
    if (c.eax != 0x50000u) goto loc_00330551;  // 00330542 jnz 0x00330551
    c.eax = R32(c.ecx + 0x14u);  // 00330544 mov eax, [ecx+0x14]
    if (c.eax == 0) goto loc_00330551;  // 00330549 jz 0x00330551
    Push(c, c.eax);  // 0033054B push eax
    CallAt(c, 0x003E7EB0, 0x00330551);  // 0033054C call 0x003E7EB0
loc_00330551:
    W32(c.ecx, R32(c.ecx) + 1u);  // 00330551 inc [ecx]
loc_00330553:
    W32(c.esi, c.ecx);  // 00330553 mov [esi], ecx
    c.eax = 0u;  // 00330555 xor eax, eax
    return Ret(c);  // 00330557 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0028C600) { decomp::exact::Func_0028C600(ctx); }
DECOMP_FUNC(002940A7) { decomp::exact::Func_002940A7(ctx); }
DECOMP_FUNC(0029D2D0) { decomp::exact::Func_0029D2D0(ctx); }
DECOMP_FUNC(002A8C40) { decomp::exact::Func_002A8C40(ctx); }
DECOMP_FUNC(0030C480) { decomp::exact::Func_0030C480(ctx); }
DECOMP_FUNC(00312400) { decomp::exact::Func_00312400(ctx); }
DECOMP_FUNC(00330520) { decomp::exact::Func_00330520(ctx); }
