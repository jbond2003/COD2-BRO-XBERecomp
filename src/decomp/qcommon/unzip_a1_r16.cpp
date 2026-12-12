// qcommon / unzip, agent 1 round 16: minizip's read of the current entry, drafted by tools/decomp/draft.py and reviewed line by
// line against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Names follow minizip's (unzip.c, zlib licence) as Ghidra gives them.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// unzReadCurrentFile (00057620): (file, buf, len) minizip's read of the entry being read: the output buffer set up, then until it is full the read buffer refilled from the file (at most 0x4000 bytes, fseek and fread), stored data copied straight (with the CRC, 0x585C0) and deflated data inflated (0x58020); returns the bytes read, 0 at the end, UNZ_ERRNO (-1) on a read failure, UNZ_PARAMERROR (-102) for no file or entry, UNZ_END_OF_LIST_OF_FILE (-100) for no buffer
void unzReadCurrentFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00057620 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 00057623 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x4u, 0x0u);  // 00057629 mov dword ptr [esp+0x04], 0x00
    W32(c.esp, 0x0u);  // 00057631 mov dword ptr [esp], 0x00
    if (ua == 0) {  // 00057638 jnz 0x00057643
        c.eax = 0xFFFFFF9Au;  // 0005763A mov eax, 0xFFFFFF9A
        c.esp = c.esp + 0x8u;  // 0005763F add esp, 0x08
        return Ret(c);  // 00057642 ret
    }
    Push(c, c.esi);  // 00057643 push esi
    c.esi = R32(c.eax + 0x7Cu);  // 00057644 mov esi, [eax+0x7C]
    if (c.esi == 0) {  // 00057649 jnz 0x00057655
        c.eax = 0xFFFFFF9Au;  // 0005764B mov eax, 0xFFFFFF9A
        c.esi = Pop(c);  // 00057650 pop esi
        c.esp = c.esp + 0x8u;  // 00057651 add esp, 0x08
        return Ret(c);  // 00057654 ret
    }
    if (R32(c.esi) == 0x0u) {  // 00057658 jnz 0x00057664
        c.eax = 0xFFFFFF9Cu;  // 0005765A mov eax, 0xFFFFFF9C
        c.esi = Pop(c);  // 0005765F pop esi
        c.esp = c.esp + 0x8u;  // 00057660 add esp, 0x08
        return Ret(c);  // 00057663 ret
    }
    c.ecx = R32(c.esp + 0x18u);  // 00057664 mov ecx, [esp+0x18]
    if (c.ecx == 0) {  // 0005766A jnz 0x00057673
        c.eax = 0u;  // 0005766C xor eax, eax
        c.esi = Pop(c);  // 0005766E pop esi
        c.esp = c.esp + 0x8u;  // 0005766F add esp, 0x08
        return Ret(c);  // 00057672 ret
    }
    c.eax = R32(c.esp + 0x14u);  // 00057673 mov eax, [esp+0x14]
    W32(c.esi + 0x10u, c.eax);  // 00057677 mov [esi+0x10], eax
    c.eax = R32(c.esi + 0x5Cu);  // 0005767A mov eax, [esi+0x5C]
    ua = c.ecx; ub = c.eax;
    W32(c.esi + 0x14u, c.ecx);  // 0005767F mov [esi+0x14], ecx
    if (ua > ub) {  // 00057682 jbe 0x00057687
        W32(c.esi + 0x14u, c.eax);  // 00057684 mov [esi+0x14], eax
    }
    c.eax = R32(c.esi + 0x14u);  // 00057687 mov eax, [esi+0x14]
    ua = c.eax;
    Push(c, c.ebx);  // 0005768C push ebx
    Push(c, c.ebp);  // 0005768D push ebp
    Push(c, c.edi);  // 0005768E push edi
    if (int32_t(ua) == 0) goto loc_000577FF;  // 0005768F jbe 0x000577FF
loc_00057695:
    c.eax = R32(c.esi + 0x8u);  // 00057695 mov eax, [esi+0x08]
    if (c.eax != 0) goto loc_00057708;  // 0005769A jnz 0x00057708
    c.eax = R32(c.esi + 0x58u);  // 0005769C mov eax, [esi+0x58]
    if (int32_t(c.eax) == 0) goto loc_00057708;  // 000576A1 jbe 0x00057708
    c.edi = 0x4000u;  // 000576A3 mov edi, 0x4000
    if (c.eax < c.edi) {  // 000576AA jnb 0x000576B6
        c.edi = c.eax;  // 000576AC mov edi, eax
        if (c.edi == 0) goto loc_000577EA;  // 000576B0 jz 0x000577EA
    }
    c.ecx = R32(c.esi + 0x68u);  // 000576B6 mov ecx, [esi+0x68]
    c.eax = R32(c.esi + 0x3Cu);  // 000576B9 mov eax, [esi+0x3C]
    c.edx = R32(c.esi + 0x60u);  // 000576BC mov edx, [esi+0x60]
    Push(c, 0x0u);  // 000576BF push 0x00
    c.ecx = c.ecx + c.eax;  // 000576C1 add ecx, eax
    Push(c, c.ecx);  // 000576C3 push ecx
    Push(c, c.edx);  // 000576C4 push edx
    CallAt(c, 0x001F06FB, 0x000576CA);  // 000576C5 call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 000576CA add esp, 0x0C
    if (c.eax != 0) goto loc_000577F4;  // 000576CF jnz 0x000577F4
    c.eax = R32(c.esi + 0x60u);  // 000576D5 mov eax, [esi+0x60]
    c.ecx = R32(c.esi);  // 000576D8 mov ecx, [esi]
    Push(c, c.eax);  // 000576DA push eax
    Push(c, 0x1u);  // 000576DB push 0x01
    Push(c, c.edi);  // 000576DD push edi
    Push(c, c.ecx);  // 000576DE push ecx
    CallAt(c, 0x001F019A, 0x000576E4);  // 000576DF call 0x001F019A
    c.esp = c.esp + 0x10u;  // 000576E4 add esp, 0x10
    if (c.eax != 0x1u) goto loc_000577F4;  // 000576EA jnz 0x000577F4
    c.ecx = R32(c.esi + 0x3Cu);  // 000576F0 mov ecx, [esi+0x3C]
    c.eax = R32(c.esi + 0x58u);  // 000576F3 mov eax, [esi+0x58]
    c.edx = R32(c.esi);  // 000576F6 mov edx, [esi]
    c.ecx = c.ecx + c.edi;  // 000576F8 add ecx, edi
    c.eax = c.eax - c.edi;  // 000576FA sub eax, edi
    W32(c.esi + 0x3Cu, c.ecx);  // 000576FC mov [esi+0x3C], ecx
    W32(c.esi + 0x58u, c.eax);  // 000576FF mov [esi+0x58], eax
    W32(c.esi + 0x4u, c.edx);  // 00057702 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.edi);  // 00057705 mov [esi+0x08], edi
loc_00057708:
    c.eax = R32(c.esi + 0x64u);  // 00057708 mov eax, [esi+0x64]
    if (c.eax != 0) goto loc_00057781;  // 0005770D jnz 0x00057781
    c.eax = R32(c.esi + 0x14u);  // 0005770F mov eax, [esi+0x14]
    c.edi = R32(c.esi + 0x8u);  // 00057712 mov edi, [esi+0x08]
    if (c.eax < c.edi) c.edi = c.eax;  // 00057715 cmp eax, edi; 00057717 cmovb edi, eax
    c.eax = 0u;  // 0005771A xor eax, eax
    if (int32_t(c.edi) == 0) goto loc_00057731;  // 0005771E jbe 0x00057731
loc_00057720:
    c.ecx = R32(c.esi + 0x4u);  // 00057720 mov ecx, [esi+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 00057723 mov cl, byte ptr [eax+ecx*1]
    c.edx = R32(c.esi + 0x10u);  // 00057726 mov edx, [esi+0x10]
    W8(c.eax + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 00057729 mov byte ptr [eax+edx*1], cl
    c.eax = c.eax + 1u;  // 0005772C inc eax
    if (c.eax < c.edi) goto loc_00057720;  // 0005772F jb 0x00057720
loc_00057731:
    c.edx = R32(c.esi + 0x10u);  // 00057731 mov edx, [esi+0x10]
    c.eax = R32(c.esi + 0x50u);  // 00057734 mov eax, [esi+0x50]
    Push(c, c.edi);  // 00057737 push edi
    Push(c, c.edx);  // 00057738 push edx
    Push(c, c.eax);  // 00057739 push eax
    CallAt(c, 0x000585C0, 0x0005773F);  // 0005773A call 0x000585C0
    c.ecx = R32(c.esi + 0x5Cu);  // 0005773F mov ecx, [esi+0x5C]
    c.ebp = R32(c.esi + 0x14u);  // 00057742 mov ebp, [esi+0x14]
    c.ebx = R32(c.esi + 0x10u);  // 00057745 mov ebx, [esi+0x10]
    c.edx = R32(c.esi + 0x4u);  // 00057748 mov edx, [esi+0x04]
    W32(c.esi + 0x50u, c.eax);  // 0005774B mov [esi+0x50], eax
    c.eax = R32(c.esi + 0x8u);  // 0005774E mov eax, [esi+0x08]
    c.ecx = c.ecx - c.edi;  // 00057751 sub ecx, edi
    c.eax = c.eax - c.edi;  // 00057753 sub eax, edi
    W32(c.esi + 0x5Cu, c.ecx);  // 00057755 mov [esi+0x5C], ecx
    c.ecx = R32(c.esi + 0x18u);  // 00057758 mov ecx, [esi+0x18]
    W32(c.esi + 0x8u, c.eax);  // 0005775B mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0005775E mov eax, [esp+0x1C]
    c.ebp = c.ebp - c.edi;  // 00057762 sub ebp, edi
    c.ebx = c.ebx + c.edi;  // 00057764 add ebx, edi
    c.edx = c.edx + c.edi;  // 00057766 add edx, edi
    c.ecx = c.ecx + c.edi;  // 00057768 add ecx, edi
    c.esp = c.esp + 0xCu;  // 0005776A add esp, 0x0C
    c.eax = c.eax + c.edi;  // 0005776D add eax, edi
    W32(c.esi + 0x14u, c.ebp);  // 0005776F mov [esi+0x14], ebp
    W32(c.esi + 0x10u, c.ebx);  // 00057772 mov [esi+0x10], ebx
    W32(c.esi + 0x4u, c.edx);  // 00057775 mov [esi+0x04], edx
    W32(c.esi + 0x18u, c.ecx);  // 00057778 mov [esi+0x18], ecx
    W32(c.esp + 0x10u, c.eax);  // 0005777B mov [esp+0x10], eax
    goto loc_000577CB;  // 0005777F jmp 0x000577CB
loc_00057781:
    c.ebx = R32(c.esi + 0x18u);  // 00057781 mov ebx, [esi+0x18]
    c.ebp = R32(c.esi + 0x10u);  // 00057784 mov ebp, [esi+0x10]
    c.ecx = c.esi + 0x4u;  // 00057787 lea ecx, [esi+0x04]
    Push(c, 0x2u);  // 0005778A push 0x02
    Push(c, c.ecx);  // 0005778C push ecx
    CallAt(c, 0x00058020, 0x00057792);  // 0005778D call 0x00058020
    c.edi = R32(c.esi + 0x18u);  // 00057792 mov edi, [esi+0x18]
    c.edx = R32(c.esi + 0x50u);  // 00057795 mov edx, [esi+0x50]
    c.edi = c.edi - c.ebx;  // 00057798 sub edi, ebx
    Push(c, c.edi);  // 0005779A push edi
    Push(c, c.ebp);  // 0005779B push ebp
    Push(c, c.edx);  // 0005779C push edx
    W32(c.esp + 0x28u, c.eax);  // 0005779D mov [esp+0x28], eax
    CallAt(c, 0x000585C0, 0x000577A6);  // 000577A1 call 0x000585C0
    c.ebx = R32(c.esi + 0x5Cu);  // 000577A6 mov ebx, [esi+0x5C]
    c.edx = R32(c.esp + 0x24u);  // 000577A9 mov edx, [esp+0x24]
    W32(c.esi + 0x50u, c.eax);  // 000577AD mov [esi+0x50], eax
    c.eax = R32(c.esp + 0x28u);  // 000577B0 mov eax, [esp+0x28]
    c.ebx = c.ebx - c.edi;  // 000577B4 sub ebx, edi
    c.edx = c.edx + c.edi;  // 000577B6 add edx, edi
    c.esp = c.esp + 0x14u;  // 000577B8 add esp, 0x14
    ua = c.eax; ub = 0x1u;
    W32(c.esi + 0x5Cu, c.ebx);  // 000577BE mov [esi+0x5C], ebx
    W32(c.esp + 0x10u, c.edx);  // 000577C1 mov [esp+0x10], edx
    if (ua == ub) goto loc_000577FF;  // 000577C5 jz 0x000577FF
    if (c.eax != 0) goto loc_000577DE;  // 000577C9 jnz 0x000577DE
loc_000577CB:
    c.eax = R32(c.esi + 0x14u);  // 000577CB mov eax, [esi+0x14]
    if (int32_t(c.eax) != 0) goto loc_00057695;  // 000577D0 jnbe 0x00057695
    c.eax = R32(c.esp + 0x14u);  // 000577D6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_000577FF;  // 000577DC jz 0x000577FF
loc_000577DE:
    c.eax = R32(c.esp + 0x14u);  // 000577DE mov eax, [esp+0x14]
    c.edi = Pop(c);  // 000577E2 pop edi
    c.ebp = Pop(c);  // 000577E3 pop ebp
    c.ebx = Pop(c);  // 000577E4 pop ebx
    c.esi = Pop(c);  // 000577E5 pop esi
    c.esp = c.esp + 0x8u;  // 000577E6 add esp, 0x08
    return Ret(c);  // 000577E9 ret
loc_000577EA:
    c.edi = Pop(c);  // 000577EA pop edi
    c.ebp = Pop(c);  // 000577EB pop ebp
    c.ebx = Pop(c);  // 000577EC pop ebx
    c.eax = 0u;  // 000577ED xor eax, eax
    c.esi = Pop(c);  // 000577EF pop esi
    c.esp = c.esp + 0x8u;  // 000577F0 add esp, 0x08
    return Ret(c);  // 000577F3 ret
loc_000577F4:
    c.edi = Pop(c);  // 000577F4 pop edi
    c.ebp = Pop(c);  // 000577F5 pop ebp
    c.ebx = Pop(c);  // 000577F6 pop ebx
    c.eax = c.eax | 0xFFFFFFFFu;  // 000577F7 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000577FA pop esi
    c.esp = c.esp + 0x8u;  // 000577FB add esp, 0x08
    return Ret(c);  // 000577FE ret
loc_000577FF:
    c.eax = R32(c.esp + 0x10u);  // 000577FF mov eax, [esp+0x10]
    c.edi = Pop(c);  // 00057803 pop edi
    c.ebp = Pop(c);  // 00057804 pop ebp
    c.ebx = Pop(c);  // 00057805 pop ebx
    c.esi = Pop(c);  // 00057806 pop esi
    c.esp = c.esp + 0x8u;  // 00057807 add esp, 0x08
    return Ret(c);  // 0005780A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00057620) { decomp::unzReadCurrentFile(ctx); }
