// ui/movie: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000CBC70 (000CBC70): not in the symbol list
void Func_000CBC70(X86Context& c) {
    c.edx = R32(c.ecx + 0x4u);  // 000CBC70 mov edx, [ecx+0x04]
    c.eax = c.edx;  // 000CBC73 mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CBC75 sar eax, 0x01
    W32(c.ecx + 0x21FCu, c.eax);  // 000CBC77 mov [ecx+0x21FC], eax
    c.eax = c.edx;  // 000CBC7D mov eax, edx
    c.eax = c.eax << 4u;  // 000CBC7F shl eax, 0x04
    W32(c.ecx + 0x2200u, c.eax);  // 000CBC82 mov [ecx+0x2200], eax
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 000CBC88 sar eax, 0x02
    W32(c.ecx + 0x21F8u, c.edx);  // 000CBC8B mov [ecx+0x21F8], edx
    W32(c.ecx + 0x2204u, c.eax);  // 000CBC91 mov [ecx+0x2204], eax
    c.eax = R32(c.ecx + 0x8u);  // 000CBC97 mov eax, [ecx+0x08]
    c.edx = c.edx + c.edx * 1 - 0x20u;  // 000CBC9A lea edx, [edx+edx*1-0x20]
    W32(c.ecx + 0x2208u, c.edx);  // 000CBC9E mov [ecx+0x2208], edx
    c.edx = c.eax - 0x10u;  // 000CBCA4 lea edx, [eax-0x10]
    Push(c, c.esi);  // 000CBCA7 push esi
    c.esi = c.edx + c.edx * 1;  // 000CBCA8 lea esi, [edx+edx*1]
    c.eax = c.eax + c.eax * 1 - 0x10u;  // 000CBCAB lea eax, [eax+eax*1-0x10]
    W32(c.ecx + 0x2214u, c.esi);  // 000CBCAF mov [ecx+0x2214], esi
    W32(c.ecx + 0x222Cu, 0x0u);  // 000CBCB5 mov dword ptr [ecx+0x222C], 0x00
    W32(c.ecx + 0x2210u, c.eax);  // 000CBCBF mov [ecx+0x2210], eax
    W32(c.ecx + 0x220Cu, c.edx);  // 000CBCC5 mov [ecx+0x220C], edx
    c.esi = Pop(c);  // 000CBCCB pop esi
    return Jump(c, 0x000CF370);  // 000CBCCC jmp 0x000CF370
}

// Func_000CBE20 (000CBE20): not in the symbol list
void Func_000CBE20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x140u);  // 000CBE20 mov edx, [ecx+0x140]
    c.eax = uint32_t(R8(c.edx + 0x5u));  // 000CBE26 movzx eax, byte ptr [edx+0x05]
    Push(c, c.esi);  // 000CBE2A push esi
    if (c.eax != R32(c.ecx + 0x48u)) goto loc_000CBE7C;  // 000CBE2E jnz 0x000CBE7C
    c.eax = R32(c.edx);  // 000CBE30 mov eax, [edx]
    W8(c.ecx + 0x148u, uint8_t(0x1u));  // 000CBE32 mov byte ptr [ecx+0x148], 0x01
    Push(c, c.edi);  // 000CBE39 push edi
    c.edi = R32(0x920854u);  // 000CBE3A mov edi, [0x00920854]
    c.esi = c.edx + 0x8u;  // 000CBE40 lea esi, [edx+0x08]
    c.edx = R32(0x920848u);  // 000CBE43 mov edx, [0x00920848]
    c.edi = c.edi + c.edx;  // 000CBE49 add edi, edx
    c.ecx = c.eax;  // 000CBE4B mov ecx, eax
    c.edx = c.ecx;  // 000CBE4D mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 000CBE4F shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 000CBE52 rep movsd
    c.ecx = c.edx;  // 000CBE54 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 000CBE56 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 000CBE59 rep movsb
    c.ecx = R32(0x920854u);  // 000CBE5B mov ecx, [0x00920854]
    c.ecx = c.ecx + c.eax;  // 000CBE61 add ecx, eax
    ua = c.ecx; ub = 0x12000u;
    W32(0x920854u, c.ecx);  // 000CBE69 mov [0x00920854], ecx
    c.edi = Pop(c);  // 000CBE6F pop edi
    if (int32_t(ua) < int32_t(ub)) goto loc_000CBE7C;  // 000CBE70 jl 0x000CBE7C
    W32(0x920854u, 0x0u);  // 000CBE72 mov dword ptr [0x00920854], 0x00
loc_000CBE7C:
    c.esi = Pop(c);  // 000CBE7C pop esi
    return Ret(c);  // 000CBE7D ret
}

// Func_000CBF30 (000CBF30): not in the symbol list
void Func_000CBF30(X86Context& c) {
    Push(c, c.ecx);  // 000CBF30 push ecx
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x148u)));  // 000CBF31 mov al, byte ptr [ecx+0x148]
    if ((c.eax & 0xFF) == 0) goto loc_000CBF5D;  // 000CBF39 jz 0x000CBF5D
    c.ecx = R32(0x920850u);  // 000CBF3B mov ecx, [0x00920850]
    c.eax = c.esp;  // 000CBF41 lea eax, [esp]
    Push(c, c.eax);  // 000CBF44 push eax
    Push(c, c.ecx);  // 000CBF45 push ecx
    CallAt(c, 0x003C77EF, 0x000CBF4B);  // 000CBF46 call 0x003C77EF
    if ((uint32_t(R8(c.esp)) & 0x1u) == 0) goto loc_000CBF5D;  // 000CBF4F jz 0x000CBF5D
    c.edx = R32(0x920850u);  // 000CBF51 mov edx, [0x00920850]
    Push(c, c.edx);  // 000CBF57 push edx
    CallAt(c, 0x003C7777, 0x000CBF5D);  // 000CBF58 call 0x003C7777
loc_000CBF5D:
    c.ecx = Pop(c);  // 000CBF5D pop ecx
    return Ret(c);  // 000CBF5E ret
}

// Func_000CE1B0 (000CE1B0): not in the symbol list
void Func_000CE1B0(X86Context& c) {
    c.eax = R32(0x920848u);  // 000CE1B0 mov eax, [0x00920848]
    Push(c, c.eax);  // 000CE1B5 push eax
    CallAt(c, 0x000939B0, 0x000CE1BB);  // 000CE1B6 call 0x000939B0
    c.ecx = Pop(c);  // 000CE1BB pop ecx
    return Ret(c);  // 000CE1BC ret
}

// Func_000CEFF0 (000CEFF0): not in the symbol list
void Func_000CEFF0(X86Context& c) {
    c.eax = 0x20000u;  // 000CEFF0 mov eax, 0x20000
    return Ret(c);  // 000CEFF5 ret
}

// Func_000CF000 (000CF000): not in the symbol list
void Func_000CF000(X86Context& c) {
    c.eax = R32(c.ecx + 0x54u);  // 000CF000 mov eax, [ecx+0x54]
    return Ret(c);  // 000CF003 ret
}

// Func_000CF370 (000CF370): not in the symbol list
void Func_000CF370(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000CF370 push ebp
    Push(c, c.esi);  // 000CF371 push esi
    c.esi = c.ecx;  // 000CF372 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 000CF374 mov eax, [esi+0x18]
    ua = c.eax;
    Push(c, c.edi);  // 000CF379 push edi
    W32(c.esi + 0x6Cu, 0x2u);  // 000CF37A mov dword ptr [esi+0x6C], 0x02
    c.ebp = 0x1u;  // 000CF381 mov ebp, 0x01
    if (ua == 0) {  // 000CF386 jnz 0x000CF3A3
        c.eax = R32(c.esi + 0xCu);  // 000CF388 mov eax, [esi+0x0C]
        Push(c, 0x0u);  // 000CF38B push 0x00
        Push(c, 0x40u);  // 000CF38D push 0x40
        Push(c, c.eax);  // 000CF38F push eax
        CallAt(c, 0x00093950, 0x000CF395);  // 000CF390 call 0x00093950
        W32(c.esi + 0x18u, c.eax);  // 000CF395 mov [esi+0x18], eax
        c.eax = R32(c.esi + 0x6Cu);  // 000CF398 mov eax, [esi+0x6C]
        c.esp = c.esp + 0xCu;  // 000CF39B add esp, 0x0C
        c.eax = c.eax | c.ebp;  // 000CF39E or eax, ebp
        W32(c.esi + 0x6Cu, c.eax);  // 000CF3A0 mov [esi+0x6C], eax
    }
    c.ecx = R32(c.esi + 0x6Cu);  // 000CF3A3 mov ecx, [esi+0x6C]
    c.eax = R32(c.esi + 0x20u);  // 000CF3A6 mov eax, [esi+0x20]
    c.edi = c.esi + 0x20u;  // 000CF3A9 lea edi, [esi+0x20]
    c.ecx = c.ecx << 1u;  // 000CF3AC shl ecx, 0x01
    ua = c.eax;
    W32(c.esi + 0x6Cu, c.ecx);  // 000CF3B0 mov [esi+0x6C], ecx
    if (ua != 0) goto loc_000CF3DC;  // 000CF3B3 jnz 0x000CF3DC
    Push(c, c.ebx);  // 000CF3B5 push ebx
    c.ebx = 0x4u;  // 000CF3B6 mov ebx, 0x04
    goto loc_000CF3C0;  // 000CF3BB jmp 0x000CF3C0
loc_000CF3C0:
    c.ecx = R32(c.esi + 0x14u);  // 000CF3C0 mov ecx, [esi+0x14]
    Push(c, 0x0u);  // 000CF3C3 push 0x00
    Push(c, 0x40u);  // 000CF3C5 push 0x40
    Push(c, c.ecx);  // 000CF3C7 push ecx
    CallAt(c, 0x00093950, 0x000CF3CD);  // 000CF3C8 call 0x00093950
    W32(c.edi, c.eax);  // 000CF3CD mov [edi], eax
    c.esp = c.esp + 0xCu;  // 000CF3CF add esp, 0x0C
    c.edi = c.edi + 0x4u;  // 000CF3D2 add edi, 0x04
    c.ebx = c.ebx - 1u;  // 000CF3D5 dec ebx
    if (c.ebx != 0) goto loc_000CF3C0;  // 000CF3D6 jnz 0x000CF3C0
    W32(c.esi + 0x6Cu, R32(c.esi + 0x6Cu) | c.ebp);  // 000CF3D8 or [esi+0x6C], ebp
    c.ebx = Pop(c);  // 000CF3DB pop ebx
loc_000CF3DC:
    c.ecx = R32(c.esi + 0x6Cu);  // 000CF3DC mov ecx, [esi+0x6C]
    c.eax = R32(c.esi + 0x1Cu);  // 000CF3DF mov eax, [esi+0x1C]
    c.ecx = c.ecx << 1u;  // 000CF3E2 shl ecx, 0x01
    ua = c.eax;
    W32(c.esi + 0x6Cu, c.ecx);  // 000CF3E6 mov [esi+0x6C], ecx
    if (ua != 0) goto loc_000CF40D;  // 000CF3E9 jnz 0x000CF40D
    c.eax = R32(c.esi + 0x10u);  // 000CF3EB mov eax, [esi+0x10]
    if (c.eax == 0) goto loc_000CF40D;  // 000CF3F0 jz 0x000CF40D
    Push(c, 0x0u);  // 000CF3F2 push 0x00
    Push(c, 0x80u);  // 000CF3F4 push 0x80
    Push(c, c.eax);  // 000CF3F9 push eax
    CallAt(c, 0x00093950, 0x000CF3FF);  // 000CF3FA call 0x00093950
    W32(c.esi + 0x1Cu, c.eax);  // 000CF3FF mov [esi+0x1C], eax
    c.eax = R32(c.esi + 0x6Cu);  // 000CF402 mov eax, [esi+0x6C]
    c.esp = c.esp + 0xCu;  // 000CF405 add esp, 0x0C
    c.eax = c.eax | c.ebp;  // 000CF408 or eax, ebp
    W32(c.esi + 0x6Cu, c.eax);  // 000CF40A mov [esi+0x6C], eax
loc_000CF40D:
    c.ecx = R32(c.esi + 0x6Cu);  // 000CF40D mov ecx, [esi+0x6C]
    c.eax = R32(c.esi + 0x30u);  // 000CF410 mov eax, [esi+0x30]
    c.ecx = c.ecx << 1u;  // 000CF413 shl ecx, 0x01
    ua = c.eax;
    W32(c.esi + 0x6Cu, c.ecx);  // 000CF417 mov [esi+0x6C], ecx
    if (ua != 0) goto loc_000CF447;  // 000CF41A jnz 0x000CF447
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x74u)));  // 000CF41C mov al, byte ptr [esi+0x74]
    if ((c.eax & 0xFF) != 0) goto loc_000CF447;  // 000CF421 jnz 0x000CF447
    c.edx = R32(c.esi + 0x8u);  // 000CF423 mov edx, [esi+0x08]
    c.eax = R32(c.esi + 0x4u);  // 000CF426 mov eax, [esi+0x04]
    Push(c, 0x0u);  // 000CF429 push 0x00
    Push(c, 0x0u);  // 000CF42B push 0x00
    Push(c, c.edx);  // 000CF42D push edx
    Push(c, c.eax);  // 000CF42E push eax
    Push(c, 0x204u);  // 000CF42F push 0x204
    CallAt(c, 0x0006EEA0, 0x000CF439);  // 000CF434 call 0x0006EEA0
    W32(c.esi + 0x30u, c.eax);  // 000CF439 mov [esi+0x30], eax
    c.eax = R32(c.esi + 0x6Cu);  // 000CF43C mov eax, [esi+0x6C]
    c.esp = c.esp + 0x14u;  // 000CF43F add esp, 0x14
    c.eax = c.eax | c.ebp;  // 000CF442 or eax, ebp
    W32(c.esi + 0x6Cu, c.eax);  // 000CF444 mov [esi+0x6C], eax
loc_000CF447:
    c.ecx = R32(c.esi + 0x6Cu);  // 000CF447 mov ecx, [esi+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 000CF44A mov eax, [esi+0x34]
    c.ecx = c.ecx << 1u;  // 000CF44D shl ecx, 0x01
    ua = c.eax;
    W32(c.esi + 0x6Cu, c.ecx);  // 000CF451 mov [esi+0x6C], ecx
    if (ua != 0) goto loc_000CF481;  // 000CF454 jnz 0x000CF481
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x74u)));  // 000CF456 mov al, byte ptr [esi+0x74]
    if ((c.eax & 0xFF) != 0) goto loc_000CF481;  // 000CF45B jnz 0x000CF481
    c.ecx = R32(c.esi + 0x8u);  // 000CF45D mov ecx, [esi+0x08]
    c.edx = R32(c.esi + 0x4u);  // 000CF460 mov edx, [esi+0x04]
    Push(c, 0x0u);  // 000CF463 push 0x00
    Push(c, 0x0u);  // 000CF465 push 0x00
    Push(c, c.ecx);  // 000CF467 push ecx
    Push(c, c.edx);  // 000CF468 push edx
    Push(c, 0x204u);  // 000CF469 push 0x204
    CallAt(c, 0x0006EEA0, 0x000CF473);  // 000CF46E call 0x0006EEA0
    W32(c.esi + 0x34u, c.eax);  // 000CF473 mov [esi+0x34], eax
    c.eax = R32(c.esi + 0x6Cu);  // 000CF476 mov eax, [esi+0x6C]
    c.esp = c.esp + 0x14u;  // 000CF479 add esp, 0x14
    c.eax = c.eax | c.ebp;  // 000CF47C or eax, ebp
    W32(c.esi + 0x6Cu, c.eax);  // 000CF47E mov [esi+0x6C], eax
loc_000CF481:
    c.eax = R32(c.esi);  // 000CF481 mov eax, [esi]
    c.ecx = c.esi;  // 000CF483 mov ecx, esi
    CallAt(c, R32(c.eax + 0xCu), 0x000CF488);  // 000CF485 call [eax+0x0C]
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CF488 or eax, 0xFFFFFFFF
    W32(c.esi + 0x44u, c.ebp);  // 000CF48B mov [esi+0x44], ebp
    c.ecx = c.esi;  // 000CF48E mov ecx, esi
    W32(c.esi + 0x58u, c.eax);  // 000CF490 mov [esi+0x58], eax
    W32(c.esi + 0x5Cu, c.eax);  // 000CF493 mov [esi+0x5C], eax
    W32(c.esi + 0x60u, c.eax);  // 000CF496 mov [esi+0x60], eax
    W32(c.esi + 0x64u, c.eax);  // 000CF499 mov [esi+0x64], eax
    CallAt(c, 0x000CF1E0, 0x000CF4A1);  // 000CF49C call 0x000CF1E0
    c.ecx = R32(c.esi + 0x70u);  // 000CF4A1 mov ecx, [esi+0x70]
    c.ecx = c.ecx - 1u;  // 000CF4A4 dec ecx
    ua = c.ecx;
    c.eax = R32(c.esi + 0x18u);  // 000CF4A5 mov eax, [esi+0x18]
    if (ua != 0) {  // 000CF4A8 jz 0x000CF522
        ua = c.ecx; ub = 0x2u;
        c.ecx = c.ecx - 0x2u;  // 000CF4AA sub ecx, 0x02
        if (ua != ub) {  // 000CF4AD jz 0x000CF4B8
            ua = c.ecx; ub = 0x4u;
            c.ecx = c.ecx - 0x4u;  // 000CF4AF sub ecx, 0x04
            if (ua != ub) goto loc_000CF543;  // 000CF4B2 jnz 0x000CF543
        }
        c.edi = R32(c.esi + 0x4u);  // 000CF4B8 mov edi, [esi+0x04]
        c.ecx = R32(c.esi + 0x8u);  // 000CF4BB mov ecx, [esi+0x08]
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edi));  // 000CF4BE imul ecx, edi
        W32(c.esi + 0x118u, c.eax);  // 000CF4C1 mov [esi+0x118], eax
        c.eax = c.eax + c.ecx;  // 000CF4C7 add eax, ecx
        W32(c.esi + 0x11Cu, c.eax);  // 000CF4C9 mov [esi+0x11C], eax
        c.edx = c.ecx;  // 000CF4CF mov edx, ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 000CF4D1 sar edx, 0x02
        c.eax = c.eax + c.edx;  // 000CF4D4 add eax, edx
        W32(c.esi + 0x120u, c.eax);  // 000CF4D6 mov [esi+0x120], eax
        c.eax = c.eax + c.edx;  // 000CF4DC add eax, edx
        W32(c.esi + 0x124u, c.eax);  // 000CF4DE mov [esi+0x124], eax
        c.eax = c.eax + c.ecx;  // 000CF4E4 add eax, ecx
        W32(c.esi + 0x128u, c.eax);  // 000CF4E6 mov [esi+0x128], eax
        c.eax = c.eax + c.edx;  // 000CF4EC add eax, edx
        W32(c.esi + 0x12Cu, c.eax);  // 000CF4EE mov [esi+0x12C], eax
        c.eax = c.eax + c.edx;  // 000CF4F4 add eax, edx
        c.edi = c.edi << 4u;  // 000CF4F6 shl edi, 0x04
        W32(c.esi + 0x130u, c.eax);  // 000CF4F9 mov [esi+0x130], eax
        c.ecx = c.edi;  // 000CF4FF mov ecx, edi
        c.eax = c.eax + c.ecx;  // 000CF501 add eax, ecx
        W32(c.esi + 0x134u, c.eax);  // 000CF503 mov [esi+0x134], eax
        c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 000CF509 sar ecx, 0x02
        c.eax = c.eax + c.ecx;  // 000CF50C add eax, ecx
        W32(c.esi + 0x138u, c.eax);  // 000CF50E mov [esi+0x138], eax
        c.eax = c.eax + c.ecx;  // 000CF514 add eax, ecx
        c.edi = Pop(c);  // 000CF516 pop edi
        W32(c.esi + 0x13Cu, c.eax);  // 000CF517 mov [esi+0x13C], eax
        c.esi = Pop(c);  // 000CF51D pop esi
        c.eax = 0u;  // 000CF51E xor eax, eax
        c.ebp = Pop(c);  // 000CF520 pop ebp
        return Ret(c);  // 000CF521 ret
    }
    c.ecx = R32(c.esi + 0x4u);  // 000CF522 mov ecx, [esi+0x04]
    c.ecx = c.ecx << 4u;  // 000CF525 shl ecx, 0x04
    W32(c.esi + 0x118u, c.eax);  // 000CF528 mov [esi+0x118], eax
    c.eax = c.eax + c.ecx;  // 000CF52E add eax, ecx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 000CF530 sar ecx, 0x02
    W32(c.esi + 0x11Cu, c.eax);  // 000CF533 mov [esi+0x11C], eax
    c.eax = c.eax + c.ecx;  // 000CF539 add eax, ecx
    W32(c.esi + 0x120u, c.eax);  // 000CF53B mov [esi+0x120], eax
    c.eax = c.eax + c.ecx;  // 000CF541 add eax, ecx
loc_000CF543:
    c.edi = Pop(c);  // 000CF543 pop edi
    W32(c.esi + 0x13Cu, c.eax);  // 000CF544 mov [esi+0x13C], eax
    c.esi = Pop(c);  // 000CF54A pop esi
    c.eax = 0u;  // 000CF54B xor eax, eax
    c.ebp = Pop(c);  // 000CF54D pop ebp
    return Ret(c);  // 000CF54E ret
}

// Func_000CF870 (000CF870): not in the symbol list
void Func_000CF870(X86Context& c) {
    c.mm[0] = 0;  // pxor mm0, mm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF873 movq [eax], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x8u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF876 movq [eax+0x08], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF87A movq [eax+0x10], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x18u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF87E movq [eax+0x18], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF882 movq [eax+0x20], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x28u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF886 movq [eax+0x28], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF88A movq [eax+0x30], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x38u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF88E movq [eax+0x38], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x40u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF892 movq [eax+0x40], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x48u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF896 movq [eax+0x48], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x50u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF89A movq [eax+0x50], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x58u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF89E movq [eax+0x58], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x60u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF8A2 movq [eax+0x60], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x68u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF8A6 movq [eax+0x68], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x70u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF8AA movq [eax+0x70], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x78u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000CF8AE movq [eax+0x78], mm0
    return Ret(c);  // 000CF8B2 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000CBC70) { decomp::exact::Func_000CBC70(ctx); }
DECOMP_FUNC(000CBE20) { decomp::exact::Func_000CBE20(ctx); }
DECOMP_FUNC(000CBF30) { decomp::exact::Func_000CBF30(ctx); }
DECOMP_FUNC(000CE1B0) { decomp::exact::Func_000CE1B0(ctx); }
DECOMP_FUNC(000CEFF0) { decomp::exact::Func_000CEFF0(ctx); }
DECOMP_FUNC(000CF000) { decomp::exact::Func_000CF000(ctx); }
DECOMP_FUNC(000CF370) { decomp::exact::Func_000CF370(ctx); }
DECOMP_FUNC(000CF870) { decomp::exact::Func_000CF870(ctx); }
