// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Func_0001B873 (0001B873): not in the symbol list
void Func_0001B873(X86Context& c) {
    Push(c, 0x0u);  // 0001B873 push 0x00
    Push(c, 0x0u);  // 0001B875 push 0x00
    CallAt(c, 0x001F2302, 0x0001B87C);  // 0001B877 call 0x001F2302
    x86_trap(c, 0x1B87C, "int3");  // 0001B87C int3
}

// Func_0001B8E5 (0001B8E5): not in the symbol list
void Func_0001B8E5(X86Context& c) {
    Push(c, 0x0u);  // 0001B8E5 push 0x00
    Push(c, 0x0u);  // 0001B8E7 push 0x00
    CallAt(c, 0x001F2302, 0x0001B8EE);  // 0001B8E9 call 0x001F2302
    x86_trap(c, 0x1B8EE, "int3");  // 0001B8EE int3
}

// Func_0002BB10 (0002BB10): not in the symbol list
void Func_0002BB10(X86Context& c) {
    c.eax = 0u;  // 0002BB10 xor eax, eax
    return Ret(c, 0x4);  // 0002BB12 ret 0x04
}

// Func_0002BB80 (0002BB80): not in the symbol list
void Func_0002BB80(X86Context& c) {
    c.eax = R32(0x95F6FCu);  // 0002BB80 mov eax, [0x0095F6FC]
    c.ecx = R32(c.esp + 0x4u);  // 0002BB85 mov ecx, [esp+0x04]
    c.esp = c.esp - 0x2Cu;  // 0002BB89 sub esp, 0x2C
    Push(c, c.ebx);  // 0002BB8C push ebx
    Push(c, c.ebp);  // 0002BB8D push ebp
    c.ebp = R32(c.ecx + 0x4u);  // 0002BB8E mov ebp, [ecx+0x04]
    Push(c, c.esi);  // 0002BB91 push esi
    Push(c, c.edi);  // 0002BB92 push edi
    c.edi = R32(c.eax + 0x28u);  // 0002BB93 mov edi, [eax+0x28]
    c.esi = c.esp + 0x20u;  // 0002BB96 lea esi, [esp+0x20]
    c.ebx = 0u;  // 0002BB9A xor ebx, ebx
    CallAt(c, 0x003EE8C0, 0x0002BBA1);  // 0002BB9C call 0x003EE8C0
    c.ecx = c.edi;  // 0002BBA1 mov ecx, edi
    CallAt(c, 0x003EB910, 0x0002BBA8);  // 0002BBA3 call 0x003EB910
    c.edx = c.esp + 0x14u;  // 0002BBA8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0002BBAC push edx
    c.eax = c.esp + 0x1Cu;  // 0002BBAD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0002BBB1 push eax
    c.ecx = c.esp + 0x24u;  // 0002BBB2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0002BBB6 push ecx
    c.edx = c.esp + 0x1Cu;  // 0002BBB7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0002BBBB push edx
    c.eax = c.esp + 0x50u;  // 0002BBBC lea eax, [esp+0x50]
    Push(c, c.eax);  // 0002BBC0 push eax
    Push(c, c.ebx);  // 0002BBC1 push ebx
    Push(c, c.ebx);  // 0002BBC2 push ebx
    Push(c, c.edi);  // 0002BBC3 push edi
    CallAt(c, 0x003EE960, 0x0002BBC9);  // 0002BBC4 call 0x003EE960
    c.ecx = R32(c.esp + 0x44u);  // 0002BBC9 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x20u);  // 0002BBCD mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x40u);  // 0002BBD1 mov eax, [esp+0x40]
    Push(c, 0xFFFFFFFFu);  // 0002BBD5 push 0xFFFFFFFF
    Push(c, c.ecx);  // 0002BBD7 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 0002BBD8 mov ecx, [esp+0x40]
    Push(c, c.edx);  // 0002BBDC push edx
    c.edx = R32(c.esp + 0x40u);  // 0002BBDD mov edx, [esp+0x40]
    Push(c, c.ecx);  // 0002BBE1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0002BBE2 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0002BBE6 push edx
    c.edx = R32(c.esp + 0x60u);  // 0002BBE7 mov edx, [esp+0x60]
    c.eax = c.eax | 0xF0000000u;  // 0002BBEB or eax, 0xF0000000
    Push(c, c.ecx);  // 0002BBF0 push ecx
    Push(c, c.eax);  // 0002BBF1 push eax
    c.eax = R32(c.esp + 0x64u);  // 0002BBF2 mov eax, [esp+0x64]
    c.ecx = c.ebp;  // 0002BBF6 mov ecx, ebp
    CallAt(c, 0x0002C125, 0x0002BBFD);  // 0002BBF8 call 0x0002C125
    c.edi = Pop(c);  // 0002BBFD pop edi
    c.esi = Pop(c);  // 0002BBFE pop esi
    c.ebp = Pop(c);  // 0002BBFF pop ebp
    c.ebx = Pop(c);  // 0002BC00 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0002BC01 add esp, 0x2C
    return Ret(c, 0x14);  // 0002BC04 ret 0x14
}

// Func_0002BC10 (0002BC10): not in the symbol list
void Func_0002BC10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002BC10 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0002BC14 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 0002BC17 mov edx, [ecx+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 0002BC1A mov ecx, [esp+0x10]
    Push(c, c.esi);  // 0002BC1E push esi
    W32(c.ecx, c.edx);  // 0002BC1F mov [ecx], edx
    c.edx = R32(c.esp + 0x10u);  // 0002BC21 mov edx, [esp+0x10]
    c.eax = R32(c.eax + 0x4u);  // 0002BC25 mov eax, [eax+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 0002BC28 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 0002BC2C push edx
    Push(c, 0xFFFFFFFFu);  // 0002BC2D push 0xFFFFFFFF
    Push(c, c.ecx);  // 0002BC2F push ecx
    c.esi = c.eax;  // 0002BC30 mov esi, eax
    CallAt(c, 0x0002C0BB, 0x0002BC37);  // 0002BC32 call 0x0002C0BB
    c.esi = Pop(c);  // 0002BC37 pop esi
    return Ret(c, 0x10);  // 0002BC38 ret 0x10
}

// Func_0002BC40 (0002BC40): not in the symbol list
void Func_0002BC40(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002BC40 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0002BC44 mov ecx, [eax+0x04]
    c.edx = R32(c.esp + 0x8u);  // 0002BC47 mov edx, [esp+0x08]
    W32(c.ecx + 0x28u, c.edx);  // 0002BC4B mov [ecx+0x28], edx
    c.eax = 0u;  // 0002BC4E xor eax, eax
    return Ret(c, 0x8);  // 0002BC50 ret 0x08
}

// Func_0002BC60 (0002BC60): not in the symbol list
void Func_0002BC60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002BC60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0002BC64 push esi
    c.esi = R32(c.eax + 0x4u);  // 0002BC65 mov esi, [eax+0x04]
    c.eax = R32(c.esp + 0xCu);  // 0002BC68 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0002BC6C push edi
    c.edi = R32(c.esi + 0x4u);  // 0002BC6D mov edi, [esi+0x04]
    if (c.eax == c.edi) goto loc_0002BCCD;  // 0002BC72 jz 0x0002BCCD
    Push(c, c.esi);  // 0002BC74 push esi
    W32(c.esi + 0x4u, c.eax);  // 0002BC75 mov [esi+0x04], eax
    CallAt(c, R32(c.esi + 0x5Cu), 0x0002BC7B);  // 0002BC78 call [esi+0x5C]
    if (int32_t(c.eax) < 0) {  // 0002BC7D jnl 0x0002BC87
        W32(c.esi + 0x4u, c.edi);  // 0002BC7F mov [esi+0x04], edi
        c.edi = Pop(c);  // 0002BC82 pop edi
        c.esi = Pop(c);  // 0002BC83 pop esi
        return Ret(c, 0x8);  // 0002BC84 ret 0x08
    }
    c.eax = R32(c.esi + 0x68u);  // 0002BC87 mov eax, [esi+0x68]
    if (c.eax != 0) {  // 0002BC8C jz 0x0002BCA5
        c.ecx = c.esp + 0x10u;  // 0002BC8E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0002BC92 push ecx
        c.edx = c.esp + 0x10u;  // 0002BC93 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0002BC97 push edx
        Push(c, 0x67u);  // 0002BC98 push 0x67
        c.ecx = c.esi;  // 0002BC9A mov ecx, esi
        CallAt(c, 0x0002C27B, 0x0002BCA1);  // 0002BC9C call 0x0002C27B
        if (c.eax != 0) goto loc_0002BCBD;  // 0002BCA3 jnz 0x0002BCBD
    }
    c.eax = c.esp + 0x10u;  // 0002BCA5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0002BCA9 push eax
    c.ecx = c.esp + 0x10u;  // 0002BCAA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0002BCAE push ecx
    c.edx = 0x67u;  // 0002BCAF mov edx, 0x67
    c.ecx = c.esi;  // 0002BCB4 mov ecx, esi
    CallAt(c, R32(c.esi + 0x60u), 0x0002BCB9);  // 0002BCB6 call [esi+0x60]
    if (int32_t(c.eax) < 0) goto loc_0002BCCF;  // 0002BCBB jl 0x0002BCCF
loc_0002BCBD:
    c.eax = R32(c.esp + 0xCu);  // 0002BCBD mov eax, [esp+0x0C]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x4u)))));  // 0002BCC1 movsx edx, byte ptr [eax+0x04]
    c.eax = uint32_t(R8(c.eax));  // 0002BCC5 movzx eax, byte ptr [eax]
    c.eax = c.eax - c.edx;  // 0002BCC8 sub eax, edx
    W32(c.esi + 0x8u, c.eax);  // 0002BCCA mov [esi+0x08], eax
loc_0002BCCD:
    c.eax = 0u;  // 0002BCCD xor eax, eax
loc_0002BCCF:
    c.edi = Pop(c);  // 0002BCCF pop edi
    c.esi = Pop(c);  // 0002BCD0 pop esi
    return Ret(c, 0x8);  // 0002BCD1 ret 0x08
}

// Func_000424D0 (000424D0): not in the symbol list
void Func_000424D0(X86Context& c) {
    Push(c, c.ebp);  // 000424D0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 000424D1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 000424D5 push esi
    c.esi = R32(c.esp + 0x10u);  // 000424D6 mov esi, [esp+0x10]
    if (c.esi == c.ebp) {  // 000424DC jnz 0x000424E4
        c.esi = Pop(c);  // 000424DE pop esi
        c.eax = c.eax | 0xFFFFFFFFu;  // 000424DF or eax, 0xFFFFFFFF
        c.ebp = Pop(c);  // 000424E2 pop ebp
        return Ret(c);  // 000424E3 ret
    }
    Push(c, c.ebx);  // 000424E4 push ebx
    c.ebx = 0u;  // 000424E5 xor ebx, ebx
    c.eax = 0x8FFABCu;  // 000424E7 mov eax, 0x8FFABC
    // 000424EC lea esp, [esp] (filler)
loc_000424F0:
    if (R32(c.eax) != 0x0u) {  // 000424F3 jz 0x00042509
        c.eax = c.eax + 0x494u;  // 000424F5 add eax, 0x494
        c.ebx = c.ebx + 1u;  // 000424FA inc ebx
        if (int32_t(c.eax) < int32_t(0x901F5Cu)) goto loc_000424F0;  // 00042500 jl 0x000424F0
        c.ebx = Pop(c);  // 00042502 pop ebx
        c.esi = Pop(c);  // 00042503 pop esi
        c.eax = c.eax | 0xFFFFFFFFu;  // 00042504 or eax, 0xFFFFFFFF
        c.ebp = Pop(c);  // 00042507 pop ebp
        return Ret(c);  // 00042508 ret
    }
    c.edx = c.ebx;  // 00042509 mov edx, ebx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x494u));  // 0004250B imul edx, edx, 0x494
    c.edx = c.edx + 0x8FF638u;  // 00042511 add edx, 0x8FF638
    Push(c, c.edi);  // 00042517 push edi
    c.eax = 0u;  // 00042518 xor eax, eax
    c.ecx = 0x125u;  // 0004251A mov ecx, 0x125
    c.edi = c.edx;  // 0004251F mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 00042521 rep stosd
    W32(c.edx + 0x488u, c.eax);  // 00042523 mov [edx+0x488], eax
    W32(c.edx + 0x48Cu, c.eax);  // 00042529 mov [edx+0x48C], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0004252F mov eax, [esp+0x1C]
    c.edi = Pop(c);  // 00042533 pop edi
    W32(c.edx + 0x480u, c.esi);  // 00042534 mov [edx+0x480], esi
    W32(c.edx + 0x478u, c.esi);  // 0004253A mov [edx+0x478], esi
    c.esi = c.esi - c.ebp;  // 00042540 sub esi, ebp
    W32(c.edx + 0x490u, c.eax);  // 00042542 mov [edx+0x490], eax
    c.eax = c.ebx;  // 00042548 mov eax, ebx
    c.ebx = Pop(c);  // 0004254A pop ebx
    W32(c.edx + 0x484u, c.esi);  // 0004254B mov [edx+0x484], esi
    c.esi = Pop(c);  // 00042551 pop esi
    W32(c.edx + 0x47Cu, c.ebp);  // 00042552 mov [edx+0x47C], ebp
    W32(c.edx + 0x474u, c.ebp);  // 00042558 mov [edx+0x474], ebp
    c.ebp = Pop(c);  // 0004255E pop ebp
    return Ret(c);  // 0004255F ret
}

// Func_000425A0 (000425A0): not in the symbol list
void Func_000425A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000425A0 mov eax, [esp+0x04]
    if (int32_t(c.eax) > int32_t(0x8u)) {  // 000425A7 jle 0x000425AF
        c.eax = 0xFFFFFFFBu;  // 000425A9 mov eax, 0xFFFFFFFB
        return Ret(c);  // 000425AE ret
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x494u));  // 000425AF imul eax, eax, 0x494
    c.eax = c.eax + 0x8FF638u;  // 000425B5 add eax, 0x8FF638
    c.ecx = 0u;  // 000425BA xor ecx, ecx
    W32(c.eax + 0x474u, c.ecx);  // 000425BC mov [eax+0x474], ecx
    W32(c.eax + 0x478u, c.ecx);  // 000425C2 mov [eax+0x478], ecx
    W32(c.eax + 0x47Cu, c.ecx);  // 000425C8 mov [eax+0x47C], ecx
    W32(c.eax + 0x480u, c.ecx);  // 000425CE mov [eax+0x480], ecx
    W32(c.eax + 0x484u, c.ecx);  // 000425D4 mov [eax+0x484], ecx
    c.eax = R32(c.eax + 0x488u);  // 000425DA mov eax, [eax+0x488]
    c.eax = 0u - c.eax;  // 000425E0 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000425E2 sbb eax, eax
    c.eax = c.eax & 0xFFFFFFFBu;  // 000425E4 and eax, 0xFFFFFFFB
    c.eax = c.eax + 1u;  // 000425E7 inc eax
    return Ret(c);  // 000425E8 ret
}

// Func_000425F0 (000425F0): not in the symbol list
void Func_000425F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000425F0 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x494u));  // 000425F4 imul eax, eax, 0x494
    c.ecx = R32(c.eax + 0x8FFABCu);  // 000425FA mov ecx, [eax+0x8FFABC]
    if (c.ecx != 0) {  // 00042602 jz 0x0004260B
        c.eax = c.eax + 0x8FF638u;  // 00042604 lea eax, [eax+0x8FF638]
        return Ret(c);  // 0004260A ret
    }
    c.eax = 0u;  // 0004260B xor eax, eax
    return Ret(c);  // 0004260D ret
}

// Func_00042610 (00042610): not in the symbol list
void Func_00042610(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00042610 mov ecx, [esp+0x04]
    c.eax = R32(0x901AE8u);  // 00042614 mov eax, [0x00901AE8]
    c.edx = R32(c.ecx - 0x4u);  // 00042619 mov edx, [ecx-0x04]
    Push(c, c.esi);  // 0004261C push esi
    c.esi = R32(c.eax + 0x488u);  // 0004261D mov esi, [eax+0x488]
    c.edx = c.edx & 0xFFFFFFFCu;  // 00042623 and edx, 0xFFFFFFFC
    c.esi = c.esi - c.edx;  // 00042626 sub esi, edx
    W32(c.eax + 0x488u, c.esi);  // 00042628 mov [eax+0x488], esi
    c.eax = R32(c.esp + 0xCu);  // 0004262E mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00042632 push eax
    Push(c, c.ecx);  // 00042633 push ecx
    CallAt(c, 0x00043970, 0x00042639);  // 00042634 call 0x00043970
    c.esp = c.esp + 0x8u;  // 00042639 add esp, 0x08
    if (c.eax == 0) goto loc_00042674;  // 0004263E jz 0x00042674
    c.ecx = R32(0x901AE8u);  // 00042640 mov ecx, [0x00901AE8]
    c.edx = R32(c.eax - 0x4u);  // 00042646 mov edx, [eax-0x04]
    c.esi = R32(c.ecx + 0x488u);  // 00042649 mov esi, [ecx+0x488]
    c.edx = c.edx & 0xFFFFFFFCu;  // 0004264F and edx, 0xFFFFFFFC
    c.esi = c.esi + c.edx;  // 00042652 add esi, edx
    W32(c.ecx + 0x488u, c.esi);  // 00042654 mov [ecx+0x488], esi
    c.ecx = R32(0x901AE8u);  // 0004265A mov ecx, [0x00901AE8]
    c.edx = R32(c.ecx + 0x488u);  // 00042660 mov edx, [ecx+0x488]
    if (R32(c.ecx + 0x48Cu) >= c.edx) goto loc_00042674;  // 0004266C jnb 0x00042674
    W32(c.ecx + 0x48Cu, c.edx);  // 0004266E mov [ecx+0x48C], edx
loc_00042674:
    c.esi = Pop(c);  // 00042674 pop esi
    return Ret(c);  // 00042675 ret
}

// Func_00042AE0 (00042AE0): not in the symbol list
void Func_00042AE0(X86Context& c) {
    return Jump(c, 0x00042CB0);  // 00042AE0 jmp 0x00042CB0
}

// Func_00042BE0 (00042BE0): not in the symbol list
void Func_00042BE0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00042BE0 mov ecx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 00042BE4 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00042BE8 push esi
    c.esi = R32(0x901AE8u);  // 00042BE9 mov esi, [0x00901AE8]
    Push(c, c.ecx);  // 00042BEF push ecx
    W32(0x901AE8u, c.eax);  // 00042BF0 mov [0x00901AE8], eax
    CallAt(c, 0x00042CB0, 0x00042BFA);  // 00042BF5 call 0x00042CB0
    c.esp = c.esp + 0x4u;  // 00042BFA add esp, 0x04
    W32(0x901AE8u, c.esi);  // 00042BFD mov [0x00901AE8], esi
    c.esi = Pop(c);  // 00042C03 pop esi
    return Ret(c);  // 00042C04 ret
}

// Func_00042DD0 (00042DD0): not in the symbol list
void Func_00042DD0(X86Context& c) {
    c.eax = R32(c.ecx + 0x474u);  // 00042DD0 mov eax, [ecx+0x474]
    Push(c, c.eax);  // 00042DD6 push eax
    CallAt(c, 0x000428D0, 0x00042DDC);  // 00042DD7 call 0x000428D0
    c.ecx = Pop(c);  // 00042DDC pop ecx
    return Ret(c);  // 00042DDD ret
}

// Func_00043000 (00043000): not in the symbol list
void Func_00043000(X86Context& c) {
    CallAt(c, 0x00042860, 0x00043005);  // 00043000 call 0x00042860
    Push(c, c.eax);  // 00043005 push eax
    CallAt(c, 0x00042F00, 0x0004300B);  // 00043006 call 0x00042F00
    c.esp = c.esp + 0x4u;  // 0004300B add esp, 0x04
    c.eax = 0u;  // 0004300E xor eax, eax
    return Ret(c);  // 00043010 ret
}

// Func_00043340 (00043340): not in the symbol list
void Func_00043340(X86Context& c) {
    return Jump(c, 0x00043260);  // 00043340 jmp 0x00043260
}

// Func_00043CB0 (00043CB0): not in the symbol list
void Func_00043CB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00043CB0 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x8u)));  // 00043CB4 imul eax, [esp+0x08]
    Push(c, c.esi);  // 00043CB9 push esi
    Push(c, c.eax);  // 00043CBA push eax
    CallAt(c, 0x00043500, 0x00043CC0);  // 00043CBB call 0x00043500
    c.edx = c.eax;  // 00043CC0 mov edx, eax
    c.esi = 0u;  // 00043CC2 xor esi, esi
    c.esp = c.esp + 0x4u;  // 00043CC4 add esp, 0x04
    if (c.edx == c.esi) goto loc_00043CF6;  // 00043CC9 jz 0x00043CF6
    c.eax = R32(c.edx - 0x4u);  // 00043CCB mov eax, [edx-0x04]
    if (((c.eax & 0xFF) & 0x2u) != 0) goto loc_00043CF6;  // 00043CD0 jnz 0x00043CF6
    c.eax = c.eax & 0xFFFFFFFCu;  // 00043CD2 and eax, 0xFFFFFFFC
    c.eax = c.eax - 0x4u;  // 00043CD5 sub eax, 0x04
    c.ecx = c.eax;  // 00043CD8 mov ecx, eax
    c.eax = c.eax >> 2u;  // 00043CDA shr eax, 0x02
    if (c.eax <= 0x9u) goto loc_00043CFA;  // 00043CE0 jbe 0x00043CFA
    c.esi = c.ecx;  // 00043CE2 mov esi, ecx
    Push(c, c.edi);  // 00043CE4 push edi
    c.ecx = c.ecx >> 2u;  // 00043CE5 shr ecx, 0x02
    c.eax = 0u;  // 00043CE8 xor eax, eax
    c.edi = c.edx;  // 00043CEA mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 00043CEC rep stosd
    c.ecx = c.esi;  // 00043CEE mov ecx, esi
    c.ecx = c.ecx & 0x3u;  // 00043CF0 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00043CF3 rep stosb
    c.edi = Pop(c);  // 00043CF5 pop edi
loc_00043CF6:
    c.eax = c.edx;  // 00043CF6 mov eax, edx
loc_00043CF8:
    c.esi = Pop(c);  // 00043CF8 pop esi
    return Ret(c);  // 00043CF9 ret
loc_00043CFA:
    ua = c.eax; ub = 0x4u;
    W32(c.edx, c.esi);  // 00043CFD mov [edx], esi
    W32(c.edx + 0x4u, c.esi);  // 00043CFF mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.esi);  // 00043D02 mov [edx+0x08], esi
    if (ua <= ub) goto loc_00043CF6;  // 00043D05 jbe 0x00043CF6
    ua = c.eax; ub = 0x6u;
    W32(c.edx + 0xCu, c.esi);  // 00043D0A mov [edx+0x0C], esi
    W32(c.edx + 0x10u, c.esi);  // 00043D0D mov [edx+0x10], esi
    if (ua <= ub) goto loc_00043CF6;  // 00043D10 jbe 0x00043CF6
    ua = c.eax; ub = 0x8u;
    W32(c.edx + 0x14u, c.esi);  // 00043D15 mov [edx+0x14], esi
    W32(c.edx + 0x18u, c.esi);  // 00043D18 mov [edx+0x18], esi
    c.eax = c.edx;  // 00043D1B mov eax, edx
    if (ua <= ub) goto loc_00043CF8;  // 00043D1D jbe 0x00043CF8
    W32(c.edx + 0x1Cu, c.esi);  // 00043D1F mov [edx+0x1C], esi
    W32(c.edx + 0x20u, c.esi);  // 00043D22 mov [edx+0x20], esi
    c.esi = Pop(c);  // 00043D25 pop esi
    return Ret(c);  // 00043D26 ret
}

// Func_00044110 (00044110): not in the symbol list
void Func_00044110(X86Context& c) {
    return Jump(c, 0x001EFFB3);  // 00044110 jmp 0x001EFFB3
}

// Func_000A7900 (000A7900): not in the symbol list
void Func_000A7900(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000A7900 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000A7906 jnz 0x000A790D
        return Jump(c, 0x003E7440);  // 000A7908 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000A790D shl eax, 0x02
    Push(c, c.eax);  // 000A7910 push eax
    CallAt(c, 0x003E7490, 0x000A7916);  // 000A7911 call 0x003E7490
    return Ret(c);  // 000A7916 ret
}

// Func_000C3BA0 (000C3BA0): not in the symbol list
void Func_000C3BA0(X86Context& c) {
    c.edx = R32(c.eax + 0x4u);  // 000C3BA0 mov edx, [eax+0x04]
    c.ecx = c.eax + 0x8u;  // 000C3BA3 lea ecx, [eax+0x08]
    c.eax = R32(c.eax);  // 000C3BA6 mov eax, [eax]
    Push(c, c.ecx);  // 000C3BA8 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 000C3BA9 mov ecx, [esp+0x08]
    Push(c, c.edx);  // 000C3BAD push edx
    Push(c, c.eax);  // 000C3BAE push eax
    Push(c, c.ecx);  // 000C3BAF push ecx
    CallAt(c, 0x000C3B40, 0x000C3BB5);  // 000C3BB0 call 0x000C3B40
    c.esp = c.esp + 0x10u;  // 000C3BB5 add esp, 0x10
    return Ret(c);  // 000C3BB8 ret
}

// Func_000C3BC0 (000C3BC0): not in the symbol list
void Func_000C3BC0(X86Context& c) {
    LoadSS(c, 0, R32(c.edx));  // 000C3BC0 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 000C3BC4 subss xmm0, [ecx]
    W32(c.eax, c.xmm[0].u[0]);  // 000C3BC8 movss [eax], xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 000C3BCC movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 000C3BD1 subss xmm0, [ecx+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000C3BD6 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 000C3BDB movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 000C3BE0 subss xmm0, [ecx+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000C3BE5 movss [eax+0x08], xmm0
    return Ret(c);  // 000C3BEA ret
}

// Func_000C3BF0 (000C3BF0): not in the symbol list
void Func_000C3BF0(X86Context& c) {
    LoadSS(c, 3, R32(c.eax));  // 000C3BF0 movss xmm3, dword ptr [eax]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 000C3BF4 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000C3BF9 movss xmm1, dword ptr [eax+0x08]
    c.xmm[0] = c.xmm[3];  // 000C3BFE movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C3C01 mulss xmm0, xmm3
    c.xmm[3] = c.xmm[2];  // 000C3C05 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000C3C08 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 000C3C0C movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C3C0F addss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000C3C13 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C3C17 addss xmm0, xmm2
    return Ret(c);  // 000C3C1B ret
}

// Func_000C3C20 (000C3C20): not in the symbol list
void Func_000C3C20(X86Context& c) {
    Push(c, c.eax);  // 000C3C20 push eax
    Push(c, 0x90A8B4u);  // 000C3C21 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C3C2B);  // 000C3C26 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C3C2B add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C3C31 jz 0x000C3C42
        c.ecx = R32(0x90A8E0u);  // 000C3C33 mov ecx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C3C39 imul eax, eax, 0xF8
        c.eax = c.eax + c.ecx;  // 000C3C3F add eax, ecx
        return Ret(c);  // 000C3C41 ret
    }
    c.eax = 0u;  // 000C3C42 xor eax, eax
    return Ret(c);  // 000C3C44 ret
}

// Func_000C3C50 (000C3C50): not in the symbol list
void Func_000C3C50(X86Context& c) {
    Push(c, c.eax);  // 000C3C50 push eax
    Push(c, 0x90A8E4u);  // 000C3C51 push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C3C5B);  // 000C3C56 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C3C5B add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C3C61 jz 0x000C3C72
        c.ecx = R32(0x90A910u);  // 000C3C63 mov ecx, [0x0090A910]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C3C69 imul eax, eax, 0xC8
        c.eax = c.eax + c.ecx;  // 000C3C6F add eax, ecx
        return Ret(c);  // 000C3C71 ret
    }
    c.eax = 0u;  // 000C3C72 xor eax, eax
    return Ret(c);  // 000C3C74 ret
}

// Func_000C3C80 (000C3C80): not in the symbol list
void Func_000C3C80(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000C3C80 push esi
    Push(c, 0x90A8E4u);  // 000C3C81 push 0x90A8E4
    CallAt(c, 0x000CB510, 0x000C3C8B);  // 000C3C86 call 0x000CB510
    c.esi = c.eax;  // 000C3C8B mov esi, eax
    Push(c, c.esi);  // 000C3C8D push esi
    Push(c, 0x90A8E4u);  // 000C3C8E push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C3C98);  // 000C3C93 call 0x000CB440
    c.esp = c.esp + 0xCu;  // 000C3C98 add esp, 0x0C
    if (c.eax != 0xFFFFFFFFu) {  // 000C3C9E jz 0x000C3CB2
        c.ecx = R32(0x90A910u);  // 000C3CA0 mov ecx, [0x0090A910]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C3CA6 imul eax, eax, 0xC8
        c.eax = c.eax + c.ecx;  // 000C3CAC add eax, ecx
        ua = c.eax;
        c.edx = c.eax;  // 000C3CAE mov edx, eax
        if (ua != 0) goto loc_000C3CB7;  // 000C3CB0 jnz 0x000C3CB7
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C3CB2 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000C3CB5 pop esi
    return Ret(c);  // 000C3CB6 ret
loc_000C3CB7:
    Push(c, c.edi);  // 000C3CB7 push edi
    c.eax = 0u;  // 000C3CB8 xor eax, eax
    c.ecx = 0x32u;  // 000C3CBA mov ecx, 0x32
    c.edi = c.edx;  // 000C3CBF mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 000C3CC1 rep stosd
    c.eax = R32(c.esp + 0xCu);  // 000C3CC3 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 000C3CC9 jz 0x000C3CEF
        c.edi = R32(c.eax);  // 000C3CCB mov edi, [eax]
        c.ecx = c.edx + 0x5Cu;  // 000C3CCD lea ecx, [edx+0x5C]
        W32(c.ecx, c.edi);  // 000C3CD0 mov [ecx], edi
        c.edi = R32(c.eax + 0x4u);  // 000C3CD2 mov edi, [eax+0x04]
        W32(c.ecx + 0x4u, c.edi);  // 000C3CD5 mov [ecx+0x04], edi
        c.eax = R32(c.eax + 0x8u);  // 000C3CD8 mov eax, [eax+0x08]
        W32(c.ecx + 0x8u, c.eax);  // 000C3CDB mov [ecx+0x08], eax
        c.eax = R32(c.edx + 0x8u);  // 000C3CDE mov eax, [edx+0x08]
        c.ecx = R32(c.edx + 0xCu);  // 000C3CE1 mov ecx, [edx+0x0C]
        c.eax = c.eax | 0x380000u;  // 000C3CE4 or eax, 0x380000
        W32(c.edx + 0x8u, c.eax);  // 000C3CE9 mov [edx+0x08], eax
        W32(c.edx + 0xCu, c.ecx);  // 000C3CEC mov [edx+0x0C], ecx
    }
    c.edi = Pop(c);  // 000C3CEF pop edi
    c.eax = c.esi;  // 000C3CF0 mov eax, esi
    c.esi = Pop(c);  // 000C3CF2 pop esi
    return Ret(c);  // 000C3CF3 ret
}

// Func_000C5700 (000C5700): not in the symbol list
void Func_000C5700(X86Context& c) {
    if (c.esi == 0) goto loc_000C5724;  // 000C5702 jz 0x000C5724
    c.eax = R32(c.esp + 0x8u);  // 000C5704 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000C5708 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 000C570C push eax
    Push(c, c.ecx);  // 000C570D push ecx
    c.eax = c.esi;  // 000C570E mov eax, esi
    CallAt(c, 0x000C56B0, 0x000C5715);  // 000C5710 call 0x000C56B0
    c.esp = c.esp + 0x8u;  // 000C5715 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C5724;  // 000C571B jz 0x000C5724
    LoadSS(c, 0, R32(c.esi + c.eax * 4 + 0x8u));  // 000C571D movss xmm0, dword ptr [esi+eax*4+0x08]
    return Ret(c);  // 000C5723 ret
loc_000C5724:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000C5724 movss xmm0, dword ptr [esp+0x0C]
    return Ret(c);  // 000C572A ret
}

// Func_000C5730 (000C5730): not in the symbol list
void Func_000C5730(X86Context& c) {
    if ((c.ecx & 0xFF) != 0) {  // 000C5732 jz 0x000C5759
        SetLow8(c.eax, (c.ecx & 0xFF));  // 000C5734 mov al, cl
        SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 000C5736 shr al, 0x01
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x55u);  // 000C5738 and cl, 0x55
        SetLow8(c.eax, (c.eax & 0xFF) & 0x55u);  // 000C573B and al, 0x55
        SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 000C573D add al, cl
        SetLow8(c.ecx, (c.eax & 0xFF));  // 000C573F mov cl, al
        SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 000C5741 shr cl, 0x02
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x33u);  // 000C5744 and cl, 0x33
        SetLow8(c.eax, (c.eax & 0xFF) & 0x33u);  // 000C5747 and al, 0x33
        SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));  // 000C5749 add cl, al
        c.ecx = (c.ecx & 0xFF);  // 000C574B movzx ecx, cl
        c.eax = c.ecx;  // 000C574E mov eax, ecx
        c.eax = c.eax & 0xFu;  // 000C5750 and eax, 0x0F
        c.ecx = c.ecx >> 4u;  // 000C5753 shr ecx, 0x04
        c.eax = c.eax + c.ecx;  // 000C5756 add eax, ecx
        return Ret(c);  // 000C5758 ret
    }
    c.eax = 0x1u;  // 000C5759 mov eax, 0x01
    return Ret(c);  // 000C575E ret
}

// Func_000C5760 (000C5760): not in the symbol list
void Func_000C5760(X86Context& c) {
    c.edx = 0u;  // 000C5760 xor edx, edx
    Push(c, c.esi);  // 000C5762 push esi
    c.eax = c.ecx;  // 000C5763 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5765 shr eax, 0x10
    c.esi = 0xCu;  // 000C5768 mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC576D, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC576D, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C576D div esi
    c.eax = 0u;  // 000C576F xor eax, eax
    c.edx = c.edx << 5u;  // 000C5771 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5774 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C577C setnz al
    c.esi = Pop(c);  // 000C577F pop esi
    c.eax = c.eax - 1u;  // 000C5780 dec eax
    c.eax = c.eax & c.edx;  // 000C5781 and eax, edx
    return Ret(c);  // 000C5783 ret
}

// Func_000C9290 (000C9290): not in the symbol list
void Func_000C9290(X86Context& c) {
    CallAt(c, 0x000C9250, 0x000C9295);  // 000C9290 call 0x000C9250
    if (c.eax != 0xFFFFFFFFu) {  // 000C9298 jz 0x000C92A4
        c.ecx = R32(0x8BFE80u);  // 000C929A mov ecx, [0x008BFE80]
        c.eax = R32(c.ecx + c.eax * 4);  // 000C92A0 mov eax, [ecx+eax*4]
        return Ret(c);  // 000C92A3 ret
    }
    c.eax = 0u;  // 000C92A4 xor eax, eax
    return Ret(c);  // 000C92A6 ret
}

// Func_000C92B0 (000C92B0): not in the symbol list
void Func_000C92B0(X86Context& c) {
    Push(c, c.eax);  // 000C92B0 push eax
    Push(c, 0x9207E8u);  // 000C92B1 push 0x9207E8
    CallAt(c, 0x000CB440, 0x000C92BB);  // 000C92B6 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C92BB add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C92C1 jz 0x000C92D0
        c.edx = R32(0x920820u);  // 000C92C3 mov edx, [0x00920820]
        c.ecx = c.eax + c.eax * 8;  // 000C92C9 lea ecx, [eax+eax*8]
        c.eax = c.edx + c.ecx * 4;  // 000C92CC lea eax, [edx+ecx*4]
        return Ret(c);  // 000C92CF ret
    }
    c.eax = 0u;  // 000C92D0 xor eax, eax
    return Ret(c);  // 000C92D2 ret
}

// Func_000C92E0 (000C92E0): not in the symbol list
void Func_000C92E0(X86Context& c) {
    Push(c, c.esi);  // 000C92E0 push esi
    Push(c, 0x9207E8u);  // 000C92E1 push 0x9207E8
    CallAt(c, 0x000CB440, 0x000C92EB);  // 000C92E6 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C92EB add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C9310;  // 000C92F1 jz 0x000C9310
    c.ecx = R32(0x920820u);  // 000C92F3 mov ecx, [0x00920820]
    c.eax = c.eax + c.eax * 8;  // 000C92F9 lea eax, [eax+eax*8]
    c.eax = c.ecx + c.eax * 4;  // 000C92FC lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_000C9310;  // 000C9301 jz 0x000C9310
    if (R32(c.eax + 0x20u) == 0x1u) {  // 000C9307 jnz 0x000C930D
        c.eax = R32(c.eax + 0x8u);  // 000C9309 mov eax, [eax+0x08]
        return Ret(c);  // 000C930C ret
    }
    c.eax = c.esi;  // 000C930D mov eax, esi
    return Ret(c);  // 000C930F ret
loc_000C9310:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9310 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C9313 ret
}

// Func_000C9380 (000C9380): not in the symbol list
void Func_000C9380(X86Context& c) {
    CallAt(c, 0x000C9320, 0x000C9385);  // 000C9380 call 0x000C9320
    if (c.eax != 0) {  // 000C9387 jz 0x000C938D
        c.eax = R32(c.eax + 0x8u);  // 000C9389 mov eax, [eax+0x08]
        return Ret(c);  // 000C938C ret
    }
    c.eax = 0u;  // 000C938D xor eax, eax
    return Ret(c);  // 000C938F ret
}

// Func_000C93B0 (000C93B0): not in the symbol list
void Func_000C93B0(X86Context& c) {
    Push(c, c.esi);  // 000C93B0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C93B1 mov esi, [esp+0x08]
    CallAt(c, 0x000C9320, 0x000C93BA);  // 000C93B5 call 0x000C9320
    c.eax = 0u - c.eax;  // 000C93BA neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000C93BC sbb eax, eax
    c.eax = c.eax & 0x7CE6C4u;  // 000C93BE and eax, 0x7CE6C4
    c.esi = Pop(c);  // 000C93C3 pop esi
    return Ret(c);  // 000C93C4 ret
}

// Func_000C9430 (000C9430): not in the symbol list
void Func_000C9430(X86Context& c) {
    if (c.eax == 0) c.eax = R32(0x8BFD6Cu);  // 000C9432 cmovz eax, [0x008BFD6C]
    Push(c, c.eax);  // 000C9439 push eax
    Push(c, 0x9207C0u);  // 000C943A push 0x9207C0
    CallAt(c, 0x000CB440, 0x000C9444);  // 000C943F call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9444 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C944A jz 0x000C9458
        c.ecx = R32(0x92081Cu);  // 000C944C mov ecx, [0x0092081C]
        c.eax = c.eax << 4u;  // 000C9452 shl eax, 0x04
        c.eax = c.eax + c.ecx;  // 000C9455 add eax, ecx
        return Ret(c);  // 000C9457 ret
    }
    c.eax = 0u;  // 000C9458 xor eax, eax
    return Ret(c);  // 000C945A ret
}

// Func_000C9460 (000C9460): not in the symbol list
void Func_000C9460(X86Context& c) {
    Push(c, c.eax);  // 000C9460 push eax
    Push(c, 0x920798u);  // 000C9461 push 0x920798
    CallAt(c, 0x000CB440, 0x000C946B);  // 000C9466 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C946B add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C9471 jz 0x000C947F
        c.ecx = R32(0x920810u);  // 000C9473 mov ecx, [0x00920810]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000C9479 imul eax, eax, 0x44
        c.eax = c.eax + c.ecx;  // 000C947C add eax, ecx
        return Ret(c);  // 000C947E ret
    }
    c.eax = 0u;  // 000C947F xor eax, eax
    return Ret(c);  // 000C9481 ret
}

// Func_000C94E0 (000C94E0): not in the symbol list
void Func_000C94E0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 000C94E0 push ebx
    c.ebx = R32(0x92078Cu);  // 000C94E1 mov ebx, [0x0092078C]
    ua = c.ebx;
    Push(c, c.edi);  // 000C94E9 push edi
    c.edi = c.eax + c.esi * 1 - 0x1u;  // 000C94EA lea edi, [eax+esi*1-0x01]
    if (ua != 0) {  // 000C94EE jz 0x000C9503
        if (c.edi > R32(0x920794u)) {  // 000C94F6 jbe 0x000C94FD
            c.edi = Pop(c);  // 000C94F8 pop edi
            c.eax = 0u;  // 000C94F9 xor eax, eax
            c.ebx = Pop(c);  // 000C94FB pop ebx
            return Ret(c);  // 000C94FC ret
        }
        W32(0x920794u, R32(0x920794u) - c.edi);  // 000C94FD sub [0x00920794], edi
    }
    Push(c, c.ebp);  // 000C9503 push ebp
    c.ebp = R32(0x920790u);  // 000C9504 mov ebp, [0x00920790]
    c.ecx = c.ebx + c.ebp * 1;  // 000C950A lea ecx, [ebx+ebp*1]
    c.eax = c.ecx + c.esi * 1 - 0x1u;  // 000C950D lea eax, [ecx+esi*1-0x01]
    c.edx = 0u;  // 000C9511 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC9513, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC9513, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C9513 div esi
    c.ebp = c.ebp + c.edi;  // 000C9515 add ebp, edi
    W32(0x920790u, c.ebp);  // 000C9517 mov [0x00920790], ebp
    c.ebp = Pop(c);  // 000C951D pop ebp
    c.edi = Pop(c);  // 000C951E pop edi
    c.ecx = c.eax;  // 000C951F mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.esi));  // 000C9521 imul ecx, esi
    c.eax = c.ebx;  // 000C9524 mov eax, ebx
    c.eax = 0u - c.eax;  // 000C9526 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000C9528 sbb eax, eax
    c.eax = c.eax & c.ecx;  // 000C952A and eax, ecx
    c.ebx = Pop(c);  // 000C952C pop ebx
    return Ret(c);  // 000C952D ret
}

// Func_000C9EF0 (000C9EF0): not in the symbol list
void Func_000C9EF0(X86Context& c) {
    Push(c, c.ecx);  // 000C9EF0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 000C9EF1 mov eax, [esp+0x08]
    Push(c, c.eax);  // 000C9EF5 push eax
    Push(c, 0x920798u);  // 000C9EF6 push 0x920798
    CallAt(c, 0x000CB440, 0x000C9F00);  // 000C9EFB call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9F00 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C9F3B;  // 000C9F06 jz 0x000C9F3B
    c.edx = R32(0x920810u);  // 000C9F08 mov edx, [0x00920810]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000C9F0E imul eax, eax, 0x44
    c.eax = c.eax + c.edx;  // 000C9F11 add eax, edx
    if (c.eax == 0) goto loc_000C9F3B;  // 000C9F15 jz 0x000C9F3B
    c.ecx = R32(c.eax + 0x34u);  // 000C9F17 mov ecx, [eax+0x34]
    { uint32_t ea = (uint32_t)(c.eax + 0x34u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000C9F1A fild [eax+0x34]
    if (int32_t(c.ecx) < 0) {  // 000C9F1F jnl 0x000C9F27
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C9F21 fadd [0x0083EB2C]
    }
    c.edx = R32(c.eax + 0x28u);  // 000C9F27 mov edx, [eax+0x28]
    { uint32_t ea = (uint32_t)(c.eax + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000C9F2A fild [eax+0x28]
    if (int32_t(c.edx) < 0) {  // 000C9F2F jnl 0x000C9F37
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C9F31 fadd [0x0083EB2C]
    }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 000C9F37 fdivp st1, st0
    c.ecx = Pop(c);  // 000C9F39 pop ecx
    return Ret(c);  // 000C9F3A ret
loc_000C9F3B:
    LoadSS(c, 0, R32(0x83EB34u));  // 000C9F3B movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp, c.xmm[0].u[0]);  // 000C9F43 movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000C9F48 fld [esp]
    c.ecx = Pop(c);  // 000C9F4B pop ecx
    return Ret(c);  // 000C9F4C ret
}

// Func_000C9F50 (000C9F50): not in the symbol list
void Func_000C9F50(X86Context& c) {
    if (R32(0x8BFD80u) == 0x1u) {  // 000C9F57 jnz 0x000C9F64
        c.eax = R32(0x920788u);  // 000C9F59 mov eax, [0x00920788]
        Push(c, c.eax);  // 000C9F5E push eax
        CallAt(c, 0x001E857D, 0x000C9F64);  // 000C9F5F call 0x001E857D
    }
    return Ret(c);  // 000C9F64 ret
}

// Func_000CA620 (000CA620): not in the symbol list
void Func_000CA620(X86Context& c) {
    Push(c, c.esi);  // 000CA620 push esi
    Push(c, c.edi);  // 000CA621 push edi
    c.edi = 0x1u;  // 000CA622 mov edi, 0x01
loc_000CA627:
    c.eax = R32(0x920788u);  // 000CA627 mov eax, [0x00920788]
    Push(c, 0xFFFFFFFFu);  // 000CA62C push 0xFFFFFFFF
    Push(c, c.eax);  // 000CA62E push eax
    CallAt(c, 0x001E86AB, 0x000CA634);  // 000CA62F call 0x001E86AB
    if (R32(0x8BFD80u) == c.edi) {  // 000CA63A jnz 0x000CA64A
        c.ecx = R32(0x920784u);  // 000CA63C mov ecx, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000CA642 push 0xFFFFFFFF
        Push(c, c.ecx);  // 000CA644 push ecx
        CallAt(c, 0x001E86AB, 0x000CA64A);  // 000CA645 call 0x001E86AB
    }
    CallAt(c, 0x000CA500, 0x000CA64F);  // 000CA64A call 0x000CA500
    c.esi = c.eax;  // 000CA64F mov esi, eax
    if (R32(0x8BFD80u) == c.edi) {  // 000CA657 jnz 0x000CA665
        c.edx = R32(0x920784u);  // 000CA659 mov edx, [0x00920784]
        Push(c, c.edx);  // 000CA65F push edx
        CallAt(c, 0x001E85F5, 0x000CA665);  // 000CA660 call 0x001E85F5
    }
    if (c.esi == 0) goto loc_000CA627;  // 000CA667 jz 0x000CA627
    Push(c, 0x1Eu);  // 000CA669 push 0x1E
    CallAt(c, 0x001E86BD, 0x000CA670);  // 000CA66B call 0x001E86BD
    CallAt(c, 0x001E7754, 0x000CA675);  // 000CA670 call 0x001E7754
    if (R32(0x8BFD80u) != c.edi) goto loc_000CA627;  // 000CA67B jnz 0x000CA627
    c.eax = R32(0x920788u);  // 000CA67D mov eax, [0x00920788]
    Push(c, c.eax);  // 000CA682 push eax
    CallAt(c, 0x001E857D, 0x000CA688);  // 000CA683 call 0x001E857D
    goto loc_000CA627;  // 000CA688 jmp 0x000CA627
}

// Func_000D0CD0 (000D0CD0): not in the symbol list
void Func_000D0CD0(X86Context& c) {
    c.eax = R32(0x920AF0u);  // 000D0CD0 mov eax, [0x00920AF0]
    return Ret(c);  // 000D0CD5 ret
}

// Func_000D0CE0 (000D0CE0): not in the symbol list
void Func_000D0CE0(X86Context& c) {
    c.eax = R32(0x920AF8u);  // 000D0CE0 mov eax, [0x00920AF8]
    return Ret(c);  // 000D0CE5 ret
}

// Func_000D0DB0 (000D0DB0): not in the symbol list
void Func_000D0DB0(X86Context& c) {
    c.edx = R32(c.ecx + 0x244u);  // 000D0DB0 mov edx, [ecx+0x244]
    c.eax = 0u;  // 000D0DB6 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_000D0DCA;  // 000D0DBA jbe 0x000D0DCA
    c.ecx = c.ecx + 0x220u;  // 000D0DBC add ecx, 0x220
loc_000D0DC2:
    c.eax = c.eax + R32(c.ecx);  // 000D0DC2 add eax, [ecx]
    c.ecx = c.ecx + 0x4u;  // 000D0DC4 add ecx, 0x04
    c.edx = c.edx - 1u;  // 000D0DC7 dec edx
    if (c.edx != 0) goto loc_000D0DC2;  // 000D0DC8 jnz 0x000D0DC2
loc_000D0DCA:
    return Ret(c);  // 000D0DCA ret
}

// Func_000D0E50 (000D0E50): not in the symbol list
void Func_000D0E50(X86Context& c) {
    return Ret(c);  // 000D0E50 ret
}

// Func_000D0EB0 (000D0EB0): not in the symbol list
void Func_000D0EB0(X86Context& c) {
    CallAt(c, 0x000D13C0, 0x000D0EB5);  // 000D0EB0 call 0x000D13C0
    if (int32_t(R32(0x8C02D0u)) < int32_t(c.eax)) goto loc_000D0ED7;  // 000D0EBB jl 0x000D0ED7
    CallAt(c, 0x000D13D0, 0x000D0EC2);  // 000D0EBD call 0x000D13D0
    c.ecx = R32(0x8C02D0u);  // 000D0EC2 mov ecx, [0x008C02D0]
    if (int32_t(c.ecx) > int32_t(c.eax)) goto loc_000D0ED7;  // 000D0ECA jnle 0x000D0ED7
    c.eax = c.ecx;  // 000D0ECC mov eax, ecx
    c.eax = c.eax << 6u;  // 000D0ECE shl eax, 0x06
    c.eax = c.eax + 0x920860u;  // 000D0ED1 add eax, 0x920860
    return Ret(c);  // 000D0ED6 ret
loc_000D0ED7:
    c.eax = 0x82DFEBu;  // 000D0ED7 mov eax, 0x82DFEB
    return Ret(c);  // 000D0EDC ret
}

// Func_000D0EE0 (000D0EE0): not in the symbol list
void Func_000D0EE0(X86Context& c) {
    c.eax = c.esp - 0x24u;  // 000D0EE0 lea eax, [esp-0x24]
    c.esp = c.esp - 0x24u;  // 000D0EE4 sub esp, 0x24
    Push(c, c.eax);  // 000D0EE7 push eax
    CallAt(c, 0x000D1440, 0x000D0EED);  // 000D0EE8 call 0x000D1440
    c.esp = c.esp + 0x4u;  // 000D0EED add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 000D0EF2 jle 0x000D0EFB
        c.eax = R32(c.esp);  // 000D0EF4 mov eax, [esp]
        c.esp = c.esp + 0x24u;  // 000D0EF7 add esp, 0x24
        return Ret(c);  // 000D0EFA ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D0EFB or eax, 0xFFFFFFFF
    c.esp = c.esp + 0x24u;  // 000D0EFE add esp, 0x24
    return Ret(c);  // 000D0F01 ret
}

// Func_000D1200 (000D1200): not in the symbol list
void Func_000D1200(X86Context& c) {
    c.eax = 0u;  // 000D1200 xor eax, eax
    return Ret(c);  // 000D1202 ret
}

// Func_000D1210 (000D1210): not in the symbol list
void Func_000D1210(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 000D1210 mov ecx, [esp+0x08]
    if (c.ecx > 0x4u) goto loc_000D122E;  // 000D1217 jnbe 0x000D122E
    c.eax = R32(c.esp + 0xCu);  // 000D1219 mov eax, [esp+0x0C]
    if (c.eax > 0x2u) goto loc_000D122E;  // 000D1220 jnbe 0x000D122E
    c.eax = c.eax + c.ecx * 2;  // 000D1222 lea eax, [eax+ecx*2]
    c.ecx = R32(c.esp + 0x4u);  // 000D1225 mov ecx, [esp+0x04]
    W32(c.ecx, c.eax);  // 000D1229 mov [ecx], eax
    c.eax = 0u;  // 000D122B xor eax, eax
    return Ret(c);  // 000D122D ret
loc_000D122E:
    c.eax = 0xFFFFFFEEu;  // 000D122E mov eax, 0xFFFFFFEE
    return Ret(c);  // 000D1233 ret
}

// Func_000D1240 (000D1240): not in the symbol list
void Func_000D1240(X86Context& c) {
    c.eax = R32(0x920EACu);  // 000D1240 mov eax, [0x00920EAC]
    return Ret(c);  // 000D1245 ret
}

// Func_000D1250 (000D1250): not in the symbol list
void Func_000D1250(X86Context& c) {
    c.eax = 0x920DA8u;  // 000D1250 mov eax, 0x920DA8
    return Ret(c);  // 000D1255 ret
}

// Func_000D1260 (000D1260): not in the symbol list
void Func_000D1260(X86Context& c) {
    c.eax = 0u;  // 000D1260 xor eax, eax
    Push(c, c.eax);  // 000D1262 push eax
    Push(c, c.eax);  // 000D1263 push eax
    Push(c, 0x1u);  // 000D1264 push 0x01
    Push(c, c.eax);  // 000D1266 push eax
    W32(0x920DA0u, c.eax);  // 000D1267 mov [0x00920DA0], eax
    W32(0x920D90u, c.eax);  // 000D126C mov [0x00920D90], eax
    W32(0x920D94u, c.eax);  // 000D1271 mov [0x00920D94], eax
    W32(0x920D98u, c.eax);  // 000D1276 mov [0x00920D98], eax
    W32(0x920D9Cu, c.eax);  // 000D127B mov [0x00920D9C], eax
    CallAt(c, 0x001E851C, 0x000D1285);  // 000D1280 call 0x001E851C
    W32(0x920DA0u, c.eax);  // 000D1285 mov [0x00920DA0], eax
    return Ret(c);  // 000D128A ret
}

// Func_000D1290 (000D1290): not in the symbol list
void Func_000D1290(X86Context& c) {
    c.eax = R32(0x920EB0u);  // 000D1290 mov eax, [0x00920EB0]
    return Ret(c);  // 000D1295 ret
}

// Func_000D12A0 (000D12A0): not in the symbol list
void Func_000D12A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D12A0 mov al, byte ptr [0x008C02D4]
    return Ret(c);  // 000D12A5 ret
}

// Func_000D12B0 (000D12B0): not in the symbol list
void Func_000D12B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D12B0 mov al, byte ptr [0x008C02D4]
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D12B5 mov byte ptr [0x008C02D8], al
    c.eax = 0x8C02D8u;  // 000D12BA mov eax, 0x8C02D8
    return Ret(c);  // 000D12BF ret
}

// Func_000D13A0 (000D13A0): not in the symbol list
void Func_000D13A0(X86Context& c) {
    c.eax = c.ecx;  // 000D13A0 mov eax, ecx
    return Ret(c);  // 000D13A2 ret
}

// Func_000D13B0 (000D13B0): not in the symbol list
void Func_000D13B0(X86Context& c) {
    return Ret(c);  // 000D13B0 ret
}

// Func_000D13E0 (000D13E0): not in the symbol list
void Func_000D13E0(X86Context& c) {
    return Jump(c, 0x000D0C40);  // 000D13E0 jmp 0x000D0C40
}

// Func_000D13F0 (000D13F0): not in the symbol list
void Func_000D13F0(X86Context& c) {
    c.ecx = R32(0x920AF0u);  // 000D13F0 mov ecx, [0x00920AF0]
    if (c.ecx != 0) {  // 000D13F8 jz 0x000D1400
        c.eax = R32(c.ecx);  // 000D13FA mov eax, [ecx]
        Push(c, 0x4u);  // 000D13FC push 0x04
        CallAt(c, R32(c.eax), 0x000D1400);  // 000D13FE call [eax]
    }
    return Jump(c, 0x000D0C40);  // 000D1400 jmp 0x000D0C40
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001B873) { decomp::exact::Func_0001B873(ctx); }
DECOMP_FUNC(0001B8E5) { decomp::exact::Func_0001B8E5(ctx); }
DECOMP_FUNC(0002BB10) { decomp::exact::Func_0002BB10(ctx); }
DECOMP_FUNC(0002BB80) { decomp::exact::Func_0002BB80(ctx); }
DECOMP_FUNC(0002BC10) { decomp::exact::Func_0002BC10(ctx); }
DECOMP_FUNC(0002BC40) { decomp::exact::Func_0002BC40(ctx); }
DECOMP_FUNC(0002BC60) { decomp::exact::Func_0002BC60(ctx); }
DECOMP_FUNC(000424D0) { decomp::exact::Func_000424D0(ctx); }
DECOMP_FUNC(000425A0) { decomp::exact::Func_000425A0(ctx); }
DECOMP_FUNC(000425F0) { decomp::exact::Func_000425F0(ctx); }
DECOMP_FUNC(00042610) { decomp::exact::Func_00042610(ctx); }
DECOMP_FUNC(00042AE0) { decomp::exact::Func_00042AE0(ctx); }
DECOMP_FUNC(00042BE0) { decomp::exact::Func_00042BE0(ctx); }
DECOMP_FUNC(00042DD0) { decomp::exact::Func_00042DD0(ctx); }
DECOMP_FUNC(00043000) { decomp::exact::Func_00043000(ctx); }
DECOMP_FUNC(00043340) { decomp::exact::Func_00043340(ctx); }
DECOMP_FUNC(00043CB0) { decomp::exact::Func_00043CB0(ctx); }
DECOMP_FUNC(00044110) { decomp::exact::Func_00044110(ctx); }
DECOMP_FUNC(000A7900) { decomp::exact::Func_000A7900(ctx); }
DECOMP_FUNC(000C3BA0) { decomp::exact::Func_000C3BA0(ctx); }
DECOMP_FUNC(000C3BC0) { decomp::exact::Func_000C3BC0(ctx); }
DECOMP_FUNC(000C3BF0) { decomp::exact::Func_000C3BF0(ctx); }
DECOMP_FUNC(000C3C20) { decomp::exact::Func_000C3C20(ctx); }
DECOMP_FUNC(000C3C50) { decomp::exact::Func_000C3C50(ctx); }
DECOMP_FUNC(000C3C80) { decomp::exact::Func_000C3C80(ctx); }
DECOMP_FUNC(000C5700) { decomp::exact::Func_000C5700(ctx); }
DECOMP_FUNC(000C5730) { decomp::exact::Func_000C5730(ctx); }
DECOMP_FUNC(000C5760) { decomp::exact::Func_000C5760(ctx); }
DECOMP_FUNC(000C9290) { decomp::exact::Func_000C9290(ctx); }
DECOMP_FUNC(000C92B0) { decomp::exact::Func_000C92B0(ctx); }
DECOMP_FUNC(000C92E0) { decomp::exact::Func_000C92E0(ctx); }
DECOMP_FUNC(000C9380) { decomp::exact::Func_000C9380(ctx); }
DECOMP_FUNC(000C93B0) { decomp::exact::Func_000C93B0(ctx); }
DECOMP_FUNC(000C9430) { decomp::exact::Func_000C9430(ctx); }
DECOMP_FUNC(000C9460) { decomp::exact::Func_000C9460(ctx); }
DECOMP_FUNC(000C94E0) { decomp::exact::Func_000C94E0(ctx); }
DECOMP_FUNC(000C9EF0) { decomp::exact::Func_000C9EF0(ctx); }
DECOMP_FUNC(000C9F50) { decomp::exact::Func_000C9F50(ctx); }
DECOMP_FUNC(000CA620) { decomp::exact::Func_000CA620(ctx); }
DECOMP_FUNC(000D0CD0) { decomp::exact::Func_000D0CD0(ctx); }
DECOMP_FUNC(000D0CE0) { decomp::exact::Func_000D0CE0(ctx); }
DECOMP_FUNC(000D0DB0) { decomp::exact::Func_000D0DB0(ctx); }
DECOMP_FUNC(000D0E50) { decomp::exact::Func_000D0E50(ctx); }
DECOMP_FUNC(000D0EB0) { decomp::exact::Func_000D0EB0(ctx); }
DECOMP_FUNC(000D0EE0) { decomp::exact::Func_000D0EE0(ctx); }
DECOMP_FUNC(000D1200) { decomp::exact::Func_000D1200(ctx); }
DECOMP_FUNC(000D1210) { decomp::exact::Func_000D1210(ctx); }
DECOMP_FUNC(000D1240) { decomp::exact::Func_000D1240(ctx); }
DECOMP_FUNC(000D1250) { decomp::exact::Func_000D1250(ctx); }
DECOMP_FUNC(000D1260) { decomp::exact::Func_000D1260(ctx); }
DECOMP_FUNC(000D1290) { decomp::exact::Func_000D1290(ctx); }
DECOMP_FUNC(000D12A0) { decomp::exact::Func_000D12A0(ctx); }
DECOMP_FUNC(000D12B0) { decomp::exact::Func_000D12B0(ctx); }
DECOMP_FUNC(000D13A0) { decomp::exact::Func_000D13A0(ctx); }
DECOMP_FUNC(000D13B0) { decomp::exact::Func_000D13B0(ctx); }
DECOMP_FUNC(000D13E0) { decomp::exact::Func_000D13E0(ctx); }
DECOMP_FUNC(000D13F0) { decomp::exact::Func_000D13F0(ctx); }
