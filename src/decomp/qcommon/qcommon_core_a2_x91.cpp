// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// File_OpenPart (000C9C30): (stack the open file, the offset, the length, two sizes, two words kept) a new handle in 0x9207E8 for a part of an
// open file, cut at its end; the file counts one more user (+0x10); -1 when the sizes do not fit or none is free
void File_OpenPart(X86Context& c) {
    Push(c, c.ebp);  // 000C9C30 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 000C9C31 mov ebp, [esp+0x10]
    if (int32_t(c.ebp) == 0) {  // 000C9C37 jnbe 0x000C9C3E
        c.eax = c.eax | 0xFFFFFFFFu;  // 000C9C39 or eax, 0xFFFFFFFF
        c.ebp = Pop(c);  // 000C9C3C pop ebp
        return Ret(c);  // 000C9C3D ret
    }
    Push(c, c.ebx);  // 000C9C3E push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 000C9C3F mov ebx, [esp+0x1C]
    if (c.ebx == 0) {  // 000C9C45 jnz 0x000C9C55
        c.eax = R32(c.esp + 0x18u);  // 000C9C47 mov eax, [esp+0x18]
        if (c.eax == 0) goto loc_000C9C69;  // 000C9C4D jz 0x000C9C69
        c.ebx = Pop(c);  // 000C9C4F pop ebx
        c.eax = c.eax | 0xFFFFFFFFu;  // 000C9C50 or eax, 0xFFFFFFFF
        c.ebp = Pop(c);  // 000C9C53 pop ebp
        return Ret(c);  // 000C9C54 ret
    }
    if (c.ebx != 0) goto loc_000C9C5D;  // 000C9C55 jnbe 0x000C9C5D
loc_000C9C57:
    c.ebx = Pop(c);  // 000C9C57 pop ebx
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9C58 or eax, 0xFFFFFFFF
    c.ebp = Pop(c);  // 000C9C5B pop ebp
    return Ret(c);  // 000C9C5C ret
loc_000C9C5D:
    c.eax = R32(c.esp + 0x18u);  // 000C9C5D mov eax, [esp+0x18]
    if (int32_t(c.eax) == 0) goto loc_000C9C57;  // 000C9C63 jbe 0x000C9C57
    if (c.ebx < c.eax) goto loc_000C9C57;  // 000C9C67 jb 0x000C9C57
loc_000C9C69:
    Push(c, c.esi);  // 000C9C69 push esi
    Push(c, c.edi);  // 000C9C6A push edi
    c.edi = R32(c.esp + 0x14u);  // 000C9C6B mov edi, [esp+0x14]
    c.eax = c.edi;  // 000C9C6F mov eax, edi
    CallAt(c, 0x000C92B0, 0x000C9C76);  // 000C9C71 call 0x000C92B0
    c.esi = c.eax;  // 000C9C76 mov esi, eax
    if (c.esi == 0) goto loc_000C9CA4;  // 000C9C7A jz 0x000C9CA4
    if (R32(c.esi + 0x20u) != 0x1u) goto loc_000C9CAC;  // 000C9C80 jnz 0x000C9CAC
    if (c.ebx != 0) goto loc_000C9CA4;  // 000C9C84 jnz 0x000C9CA4
    c.eax = R32(c.esp + 0x20u);  // 000C9C86 mov eax, [esp+0x20]
    if (c.eax != 0) goto loc_000C9CA4;  // 000C9C8C jnz 0x000C9CA4
    c.ecx = R32(c.esi + 0x4u);  // 000C9C8E mov ecx, [esi+0x04]
    c.ebx = R32(c.esp + 0x18u);  // 000C9C91 mov ebx, [esp+0x18]
    c.eax = c.edi;  // 000C9C95 mov eax, edi
    c.ebx = c.ebx + c.ecx;  // 000C9C97 add ebx, ecx
    CallAt(c, 0x000C92B0, 0x000C9C9E);  // 000C9C99 call 0x000C92B0
    c.esi = c.eax;  // 000C9C9E mov esi, eax
    if (c.esi != 0) goto loc_000C9CB0;  // 000C9CA2 jnz 0x000C9CB0
loc_000C9CA4:
    c.edi = Pop(c);  // 000C9CA4 pop edi
    c.esi = Pop(c);  // 000C9CA5 pop esi
    c.ebx = Pop(c);  // 000C9CA6 pop ebx
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9CA7 or eax, 0xFFFFFFFF
    c.ebp = Pop(c);  // 000C9CAA pop ebp
    return Ret(c);  // 000C9CAB ret
loc_000C9CAC:
    c.ebx = R32(c.esp + 0x18u);  // 000C9CAC mov ebx, [esp+0x18]
loc_000C9CB0:
    c.eax = R32(c.esi);  // 000C9CB0 mov eax, [esi]
    c.ecx = c.ebx + c.ebp * 1;  // 000C9CB2 lea ecx, [ebx+ebp*1]
    if (c.ecx > c.eax) {  // 000C9CB7 jbe 0x000C9CBD
        c.eax = c.eax - c.ebx;  // 000C9CB9 sub eax, ebx
        c.ebp = c.eax;  // 000C9CBB mov ebp, eax
    }
    if (int32_t(c.ebp) == 0) goto loc_000C9CA4;  // 000C9CBF jbe 0x000C9CA4
    Push(c, 0x9207E8u);  // 000C9CC1 push 0x9207E8
    CallAt(c, 0x000CB510, 0x000C9CCB);  // 000C9CC6 call 0x000CB510
    c.edi = c.eax;  // 000C9CCB mov edi, eax
    c.esp = c.esp + 0x4u;  // 000C9CCD add esp, 0x04
    if (c.edi == 0xFFFFFFFFu) goto loc_000C9CA4;  // 000C9CD3 jz 0x000C9CA4
    CallAt(c, 0x000C92B0, 0x000C9CDA);  // 000C9CD5 call 0x000C92B0
    c.edx = R32(c.esp + 0x14u);  // 000C9CDA mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 000C9CDE mov ecx, [esp+0x20]
    W32(c.eax + 0x8u, c.edx);  // 000C9CE2 mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x24u);  // 000C9CE5 mov edx, [esp+0x24]
    W32(c.eax, c.ebp);  // 000C9CE9 mov [eax], ebp
    W32(c.eax + 0x4u, c.ebx);  // 000C9CEB mov [eax+0x04], ebx
    W32(c.eax + 0x20u, 0x1u);  // 000C9CEE mov dword ptr [eax+0x20], 0x01
    W32(c.eax + 0xCu, c.ecx);  // 000C9CF5 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edx);  // 000C9CF8 mov [eax+0x10], edx
    W32(c.esi + 0x10u, R32(c.esi + 0x10u) + 1u);  // 000C9CFB inc [esi+0x10]
    c.eax = c.edi;  // 000C9CFE mov eax, edi
    c.edi = Pop(c);  // 000C9D00 pop edi
    c.esi = Pop(c);  // 000C9D01 pop esi
    c.ebx = Pop(c);  // 000C9D02 pop ebx
    c.ebp = Pop(c);  // 000C9D03 pop ebp
    return Ret(c);  // 000C9D04 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C9C30) { decomp::exact::File_OpenPart(ctx); }
