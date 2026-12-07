// Small C runtime functions of the game's own copy of the CRT: strncpy, rand, the sort and float formatting helpers,
// the control word helpers and the 64-bit multiply.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// CRT_LockThunk: the CRT lock 8 taken (0x1f2750)
void CRT_LockThunk(X86Context& c) {
    CallAt(c, 0x001F2750, 0x001EED35);  // 001EED30 call 0x001F2750
    return Ret(c);  // 001EED35 ret
}

// CRT_strncpy: strncpy: up to the count bytes copied from the second argument to the first and the rest zero filled, word at a time where aligned; the destination returned
void CRT_strncpy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0xCu);  // 001EED80 mov ecx, [esp+0x0C]
    Push(c, c.edi);  // 001EED84 push edi
    if (c.ecx == 0) goto loc_001EEE1F;  // 001EED87 jz 0x001EEE1F
    Push(c, c.esi);  // 001EED8D push esi
    Push(c, c.ebx);  // 001EED8E push ebx
    c.ebx = c.ecx;  // 001EED8F mov ebx, ecx
    c.esi = R32(c.esp + 0x14u);  // 001EED91 mov esi, [esp+0x14]
    ua = c.esi; ub = 0x3u;
    c.edi = R32(c.esp + 0x10u);  // 001EED9B mov edi, [esp+0x10]
    if ((ua & ub) != 0) goto loc_001EEDAC;  // 001EED9F jnz 0x001EEDAC
    c.ecx = c.ecx >> 2u;  // 001EEDA1 shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEE2F;  // 001EEDA4 jnz 0x001EEE2F
    goto loc_001EEDD3;  // 001EEDAA jmp 0x001EEDD3
loc_001EEDAC:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EEDAC mov al, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EEDAE add esi, 0x01
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 001EEDB1 mov byte ptr [edi], al
    c.edi = c.edi + 0x1u;  // 001EEDB3 add edi, 0x01
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEDB6 sub ecx, 0x01
    if (ua == ub) goto loc_001EEDE6;  // 001EEDB9 jz 0x001EEDE6
    if ((c.eax & 0xFF) == 0) goto loc_001EEDEE;  // 001EEDBD jz 0x001EEDEE
    if ((c.esi & 0x3u) != 0) goto loc_001EEDAC;  // 001EEDC5 jnz 0x001EEDAC
    c.ebx = c.ecx;  // 001EEDC7 mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 001EEDC9 shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEE2F;  // 001EEDCC jnz 0x001EEE2F
loc_001EEDCE:
    c.ebx = c.ebx & 0x3u;  // 001EEDCE and ebx, 0x03
    if (c.ebx == 0) goto loc_001EEDE6;  // 001EEDD1 jz 0x001EEDE6
loc_001EEDD3:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EEDD3 mov al, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EEDD5 add esi, 0x01
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 001EEDD8 mov byte ptr [edi], al
    c.edi = c.edi + 0x1u;  // 001EEDDA add edi, 0x01
    if ((c.eax & 0xFF) == 0) goto loc_001EEE18;  // 001EEDDF jz 0x001EEE18
    ua = c.ebx; ub = 0x1u;
    c.ebx = c.ebx - 0x1u;  // 001EEDE1 sub ebx, 0x01
    if (ua != ub) goto loc_001EEDD3;  // 001EEDE4 jnz 0x001EEDD3
loc_001EEDE6:
    c.eax = R32(c.esp + 0x10u);  // 001EEDE6 mov eax, [esp+0x10]
    c.ebx = Pop(c);  // 001EEDEA pop ebx
    c.esi = Pop(c);  // 001EEDEB pop esi
    c.edi = Pop(c);  // 001EEDEC pop edi
    return Ret(c);  // 001EEDED ret
loc_001EEDEE:
    if ((c.edi & 0x3u) == 0) goto loc_001EEE0C;  // 001EEDF4 jz 0x001EEE0C
loc_001EEDF6:
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 001EEDF6 mov byte ptr [edi], al
    c.edi = c.edi + 0x1u;  // 001EEDF8 add edi, 0x01
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEDFB sub ecx, 0x01
    if (ua == ub) goto loc_001EEE9C;  // 001EEDFE jz 0x001EEE9C
    if ((c.edi & 0x3u) != 0) goto loc_001EEDF6;  // 001EEE0A jnz 0x001EEDF6
loc_001EEE0C:
    c.ebx = c.ecx;  // 001EEE0C mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 001EEE0E shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEE87;  // 001EEE11 jnz 0x001EEE87
loc_001EEE13:
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 001EEE13 mov byte ptr [edi], al
    c.edi = c.edi + 0x1u;  // 001EEE15 add edi, 0x01
loc_001EEE18:
    ua = c.ebx; ub = 0x1u;
    c.ebx = c.ebx - 0x1u;  // 001EEE18 sub ebx, 0x01
    if (ua != ub) goto loc_001EEE13;  // 001EEE1B jnz 0x001EEE13
    c.ebx = Pop(c);  // 001EEE1D pop ebx
    c.esi = Pop(c);  // 001EEE1E pop esi
loc_001EEE1F:
    c.eax = R32(c.esp + 0x8u);  // 001EEE1F mov eax, [esp+0x08]
    c.edi = Pop(c);  // 001EEE23 pop edi
    return Ret(c);  // 001EEE24 ret
loc_001EEE25:
    W32(c.edi, c.edx);  // 001EEE25 mov [edi], edx
    c.edi = c.edi + 0x4u;  // 001EEE27 add edi, 0x04
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEE2A sub ecx, 0x01
    if (ua == ub) goto loc_001EEDCE;  // 001EEE2D jz 0x001EEDCE
loc_001EEE2F:
    c.edx = 0x7EFEFEFFu;  // 001EEE2F mov edx, 0x7EFEFEFF
    c.eax = R32(c.esi);  // 001EEE34 mov eax, [esi]
    c.edx = c.edx + c.eax;  // 001EEE36 add edx, eax
    c.eax = c.eax ^ 0xFFFFFFFFu;  // 001EEE38 xor eax, 0xFFFFFFFF
    c.eax = c.eax ^ c.edx;  // 001EEE3B xor eax, edx
    c.edx = R32(c.esi);  // 001EEE3D mov edx, [esi]
    c.esi = c.esi + 0x4u;  // 001EEE3F add esi, 0x04
    if ((c.eax & 0x81010100u) == 0) goto loc_001EEE25;  // 001EEE47 jz 0x001EEE25
    if ((c.edx & 0xFF) != 0) {  // 001EEE4B jz 0x001EEE79
        if (((c.edx >> 8) & 0xFF) != 0) {  // 001EEE4F jz 0x001EEE6F
            if ((c.edx & 0xFF0000u) != 0) {  // 001EEE57 jz 0x001EEE65
                if ((c.edx & 0xFF000000u) != 0) goto loc_001EEE25;  // 001EEE5F jnz 0x001EEE25
                W32(c.edi, c.edx);  // 001EEE61 mov [edi], edx
                goto loc_001EEE7D;  // 001EEE63 jmp 0x001EEE7D
            }
            c.edx = c.edx & 0xFFFFu;  // 001EEE65 and edx, 0xFFFF
            W32(c.edi, c.edx);  // 001EEE6B mov [edi], edx
            goto loc_001EEE7D;  // 001EEE6D jmp 0x001EEE7D
        }
        c.edx = c.edx & 0xFFu;  // 001EEE6F and edx, 0xFF
        W32(c.edi, c.edx);  // 001EEE75 mov [edi], edx
        goto loc_001EEE7D;  // 001EEE77 jmp 0x001EEE7D
    }
    c.edx = 0u;  // 001EEE79 xor edx, edx
    W32(c.edi, c.edx);  // 001EEE7B mov [edi], edx
loc_001EEE7D:
    c.edi = c.edi + 0x4u;  // 001EEE7D add edi, 0x04
    c.eax = 0u;  // 001EEE80 xor eax, eax
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEE82 sub ecx, 0x01
    if (ua == ub) goto loc_001EEE93;  // 001EEE85 jz 0x001EEE93
loc_001EEE87:
    c.eax = 0u;  // 001EEE87 xor eax, eax
loc_001EEE89:
    W32(c.edi, c.eax);  // 001EEE89 mov [edi], eax
    c.edi = c.edi + 0x4u;  // 001EEE8B add edi, 0x04
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEE8E sub ecx, 0x01
    if (ua != ub) goto loc_001EEE89;  // 001EEE91 jnz 0x001EEE89
loc_001EEE93:
    c.ebx = c.ebx & 0x3u;  // 001EEE93 and ebx, 0x03
    if (c.ebx != 0) goto loc_001EEE13;  // 001EEE96 jnz 0x001EEE13
loc_001EEE9C:
    c.eax = R32(c.esp + 0x10u);  // 001EEE9C mov eax, [esp+0x10]
    c.ebx = Pop(c);  // 001EEEA0 pop ebx
    c.esi = Pop(c);  // 001EEEA1 pop esi
    c.edi = Pop(c);  // 001EEEA2 pop edi
    return Ret(c);  // 001EEEA3 ret
}

// CRT_isspace: whether a character is white space: through 0x1f3306 under a multi-byte locale, else bit 8 of its entry in the table at 0x8d1650
void CRT_isspace(X86Context& c) {
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001EEFA7 jle 0x001EEFB7
        Push(c, 0x8u);  // 001EEFA9 push 0x08
        Push(c, R32(c.esp + 0x8u));  // 001EEFAB push [esp+0x08]
        CallAt(c, 0x001F3306, 0x001EEFB4);  // 001EEFAF call 0x001F3306
        c.ecx = Pop(c);  // 001EEFB4 pop ecx
        c.ecx = Pop(c);  // 001EEFB5 pop ecx
        return Ret(c);  // 001EEFB6 ret
    }
    c.eax = R32(c.esp + 0x4u);  // 001EEFB7 mov eax, [esp+0x04]
    c.ecx = R32(0x8D1650u);  // 001EEFBB mov ecx, [0x008D1650]
    c.eax = uint32_t(R8(c.ecx + c.eax * 2));  // 001EEFC1 movzx eax, byte ptr [ecx+eax*2]
    c.eax = c.eax & 0x8u;  // 001EEFC5 and eax, 0x08
    return Ret(c);  // 001EEFC8 ret
}

// CRT_qsort_swapmax: a selection step of the CRT sort: the largest element (by the compare function) of each range moved to its end, byte by byte swaps
void CRT_qsort_swapmax(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 001EF810 mov ecx, [esp+0x04]
    Push(c, c.ebp);  // 001EF814 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 001EF815 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 001EF819 push edi
    c.edi = c.eax;  // 001EF81A mov edi, eax
    if (c.edi <= c.ecx) goto loc_001EF87A;  // 001EF81E jbe 0x001EF87A
    Push(c, c.ebx);  // 001EF820 push ebx
    Push(c, c.esi);  // 001EF821 push esi
loc_001EF822:
    c.esi = c.ecx + c.ebp * 1;  // 001EF822 lea esi, [ecx+ebp*1]
    ua = c.esi; ub = c.edi;
    c.ebx = c.ecx;  // 001EF827 mov ebx, ecx
    if (ua > ub) goto loc_001EF849;  // 001EF829 jnbe 0x001EF849
    goto loc_001EF830;  // 001EF82B jmp 0x001EF830
loc_001EF830:
    Push(c, c.ebx);  // 001EF830 push ebx
    Push(c, c.esi);  // 001EF831 push esi
    CallAt(c, R32(c.esp + 0x24u), 0x001EF836);  // 001EF832 call [esp+0x24]
    c.esp = c.esp + 0x8u;  // 001EF836 add esp, 0x08
    if (int32_t(c.eax) > 0) {  // 001EF83B jle 0x001EF83F
        c.ebx = c.esi;  // 001EF83D mov ebx, esi
    }
    c.esi = c.esi + c.ebp;  // 001EF83F add esi, ebp
    if (c.esi <= c.edi) goto loc_001EF830;  // 001EF843 jbe 0x001EF830
    c.ecx = R32(c.esp + 0x14u);  // 001EF845 mov ecx, [esp+0x14]
loc_001EF849:
    ua = c.ebx; ub = c.edi;
    c.eax = c.edi;  // 001EF84B mov eax, edi
    if (ua == ub) goto loc_001EF872;  // 001EF84D jz 0x001EF872
    if (c.ebp == 0) goto loc_001EF872;  // 001EF851 jz 0x001EF872
    c.ecx = c.ebx;  // 001EF853 mov ecx, ebx
    c.ecx = c.ecx - c.edi;  // 001EF855 sub ecx, edi
    c.esi = c.ebp;  // 001EF857 mov esi, ebp
    c.esp = c.esp;  // 001EF859 lea esp, [esp]
loc_001EF860:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 001EF860 mov bl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 001EF862 mov dl, byte ptr [ecx+eax*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 001EF865 mov byte ptr [ecx+eax*1], bl
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EF868 mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001EF86A inc eax
    c.esi = c.esi - 1u;  // 001EF86B dec esi
    if (c.esi != 0) goto loc_001EF860;  // 001EF86C jnz 0x001EF860
    c.ecx = R32(c.esp + 0x14u);  // 001EF86E mov ecx, [esp+0x14]
loc_001EF872:
    c.edi = c.edi - c.ebp;  // 001EF872 sub edi, ebp
    if (c.edi > c.ecx) goto loc_001EF822;  // 001EF876 jnbe 0x001EF822
    c.esi = Pop(c);  // 001EF878 pop esi
    c.ebx = Pop(c);  // 001EF879 pop ebx
loc_001EF87A:
    c.edi = Pop(c);  // 001EF87A pop edi
    c.ebp = Pop(c);  // 001EF87B pop ebp
    return Ret(c);  // 001EF87C ret
}

// CRT_rand: rand: the thread's seed (0x1f3327, +0x14) times 0x343fd plus 0x269ec3, its bits 16..30 returned
void CRT_rand(X86Context& c) {
    CallAt(c, 0x001F3327, 0x001EFCC5);  // 001EFCC0 call 0x001F3327
    c.ecx = R32(c.eax + 0x14u);  // 001EFCC5 mov ecx, [eax+0x14]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x343FDu));  // 001EFCC8 imul ecx, ecx, 0x343FD
    c.ecx = c.ecx + 0x269EC3u;  // 001EFCCE add ecx, 0x269EC3
    W32(c.eax + 0x14u, c.ecx);  // 001EFCD4 mov [eax+0x14], ecx
    c.eax = c.ecx;  // 001EFCD7 mov eax, ecx
    c.eax = c.eax >> 16u;  // 001EFCD9 shr eax, 0x10
    c.eax = c.eax & 0x7FFFu;  // 001EFCDC and eax, 0x7FFF
    return Ret(c);  // 001EFCE1 ret
}

// CRT_FpuControlToAbstract: the x87 control word in ebx turned into the CRT's control word bits (exception masks, rounding, precision, infinity)
void CRT_FpuControlToAbstract(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0u;  // 001F0980 xor eax, eax
    if (((c.ebx & 0xFF) & 0x10u) != 0) {  // 001F0985 jz 0x001F0988
        c.eax = c.eax + 1u;  // 001F0987 inc eax
    }
    if (((c.ebx & 0xFF) & 0x8u) != 0) {  // 001F098B jz 0x001F0990
        c.eax = c.eax | 0x4u;  // 001F098D or eax, 0x04
    }
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 001F0993 jz 0x001F0998
        c.eax = c.eax | 0x8u;  // 001F0995 or eax, 0x08
    }
    if (((c.ebx & 0xFF) & 0x2u) != 0) {  // 001F099B jz 0x001F09A0
        c.eax = c.eax | 0x10u;  // 001F099D or eax, 0x10
    }
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 001F09A3 jz 0x001F09A8
        c.eax = c.eax | 0x20u;  // 001F09A5 or eax, 0x20
    }
    if ((c.ebx & 0x80000u) != 0) {  // 001F09AE jz 0x001F09B3
        c.eax = c.eax | 0x2u;  // 001F09B0 or eax, 0x02
    }
    c.ecx = c.ebx;  // 001F09B3 mov ecx, ebx
    c.edx = 0x300u;  // 001F09B5 mov edx, 0x300
    c.ecx = c.ecx & c.edx;  // 001F09BA and ecx, edx
    ua = c.ecx;
    Push(c, c.esi);  // 001F09BC push esi
    c.esi = 0x200u;  // 001F09BD mov esi, 0x200
    if (ua == 0) goto loc_001F09E7;  // 001F09C2 jz 0x001F09E7
    if (c.ecx != 0x100u) {  // 001F09CA jz 0x001F09E2
        if (c.ecx != c.esi) {  // 001F09CE jz 0x001F09DB
            if (c.ecx != c.edx) goto loc_001F09E7;  // 001F09D2 jnz 0x001F09E7
            c.eax = c.eax | 0xC00u;  // 001F09D4 or eax, 0xC00
            goto loc_001F09E7;  // 001F09D9 jmp 0x001F09E7
        }
        c.eax = c.eax | 0x800u;  // 001F09DB or eax, 0x800
        goto loc_001F09E7;  // 001F09E0 jmp 0x001F09E7
    }
    c.eax = c.eax | 0x400u;  // 001F09E2 or eax, 0x400
loc_001F09E7:
    c.ecx = c.ebx;  // 001F09E7 mov ecx, ebx
    c.ecx = c.ecx & 0x30000u;  // 001F09E9 and ecx, 0x30000
    if (c.ecx != 0) {  // 001F09EF jz 0x001F09FD
        if (c.ecx != 0x10000u) goto loc_001F09FF;  // 001F09F7 jnz 0x001F09FF
        c.eax = c.eax | c.esi;  // 001F09F9 or eax, esi
        goto loc_001F09FF;  // 001F09FB jmp 0x001F09FF
    }
    c.eax = c.eax | c.edx;  // 001F09FD or eax, edx
loc_001F09FF:
    ua = c.ebx; ub = 0x40000u;
    c.esi = Pop(c);  // 001F0A05 pop esi
    if ((ua & ub) != 0) {  // 001F0A06 jz 0x001F0A0D
        c.eax = c.eax | 0x1000u;  // 001F0A08 or eax, 0x1000
    }
    return Ret(c);  // 001F0A0D ret
}

// CRT_controlfp: _controlfp: the denormal bit (0x80000) masked out of the mask and passed on to 0x1f0a0e
void CRT_controlfp(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F0A40 mov eax, [esp+0x08]
    c.eax = c.eax & 0xFFF7FFFFu;  // 001F0A44 and eax, 0xFFF7FFFF
    Push(c, c.eax);  // 001F0A49 push eax
    Push(c, R32(c.esp + 0x8u));  // 001F0A4A push [esp+0x08]
    CallAt(c, 0x001F0A0E, 0x001F0A53);  // 001F0A4E call 0x001F0A0E
    c.ecx = Pop(c);  // 001F0A53 pop ecx
    c.ecx = Pop(c);  // 001F0A54 pop ecx
    return Ret(c);  // 001F0A55 ret
}

// CRT_allmul: 64-bit multiply (_allmul) of the two arguments (ret 0x10)
void CRT_allmul(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 001F1170 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 001F1174 mov ecx, [esp+0x10]
    c.ecx = c.ecx | c.eax;  // 001F1178 or ecx, eax
    ua = c.ecx;
    c.ecx = R32(c.esp + 0xCu);  // 001F117A mov ecx, [esp+0x0C]
    if (ua == 0) {  // 001F117E jnz 0x001F1189
        c.eax = R32(c.esp + 0x4u);  // 001F1180 mov eax, [esp+0x04]
        { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F1184 mul ecx
        return Ret(c, 0x10);  // 001F1186 ret 0x10
    }
    Push(c, c.ebx);  // 001F1189 push ebx
    { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F118A mul ecx
    c.ebx = c.eax;  // 001F118C mov ebx, eax
    c.eax = R32(c.esp + 0x8u);  // 001F118E mov eax, [esp+0x08]
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x14u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F1192 mul [esp+0x14]
    c.ebx = c.ebx + c.eax;  // 001F1196 add ebx, eax
    c.eax = R32(c.esp + 0x8u);  // 001F1198 mov eax, [esp+0x08]
    { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F119C mul ecx
    c.edx = c.edx + c.ebx;  // 001F119E add edx, ebx
    c.ebx = Pop(c);  // 001F11A0 pop ebx
    return Ret(c, 0x10);  // 001F11A1 ret 0x10
}

// CRT_Lock8: the CRT lock 8 taken (0x1f3e9c)
void CRT_Lock8(X86Context& c) {
    Push(c, 0x8u);  // 001F2750 push 0x08
    CallAt(c, 0x001F3E9C, 0x001F2757);  // 001F2752 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F2757 pop ecx
    return Ret(c);  // 001F2758 ret
}

// CRT_DoubleExpBits: the exponent bits (0x7ff00000) of a double's high word, or the whole high word when they are zero
void CRT_DoubleExpBits(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F6C60 mov eax, [esp+0x08]
    c.eax = c.eax & 0x7FF00000u;  // 001F6C64 and eax, 0x7FF00000
    if (c.eax != 0x7FF00000u) {  // 001F6C6E jz 0x001F6C71
        return Ret(c);  // 001F6C70 ret
    }
    c.eax = R32(c.esp + 0x8u);  // 001F6C71 mov eax, [esp+0x08]
    return Ret(c);  // 001F6C75 ret
}

// CRT_CvtWithLocale: its two arguments passed on to 0x1f8618 with the locale data 0x8d1d28
void CRT_CvtWithLocale(X86Context& c) {
    Push(c, 0x8D1D28u);  // 001F8770 push 0x8D1D28
    Push(c, R32(c.esp + 0xCu));  // 001F8775 push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001F8779 push [esp+0x0C]
    CallAt(c, 0x001F8618, 0x001F8782);  // 001F877D call 0x001F8618
    c.esp = c.esp + 0xCu;  // 001F8782 add esp, 0x0C
    return Ret(c);  // 001F8785 ret
}

// CRT_cftoe_digits: the CRT float formatting's mantissa digits: '0' then the count of digits from the conversion record (zeros past its end), rounded up at the cut, the string shifted down (0x1ef0c0) when no carry went into the first digit
void CRT_cftoe_digits(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 001F94C0 push ebp
    c.ebp = c.esp;  // 001F94C1 mov ebp, esp
    c.edx = R32(c.ebp + 0x10u);  // 001F94C3 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx + 0xCu);  // 001F94C6 mov ecx, [edx+0x0C]
    Push(c, c.ebx);  // 001F94C9 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 001F94CA mov ebx, [ebp+0x0C]
    ua = c.ebx;
    Push(c, c.esi);  // 001F94CF push esi
    c.esi = R32(c.ebp + 0x8u);  // 001F94D0 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 001F94D3 push edi
    c.edi = c.esi + 0x1u;  // 001F94D4 lea edi, [esi+0x01]
    W8(c.esi, uint8_t(0x30u));  // 001F94D7 mov byte ptr [esi], 0x30
    c.eax = c.edi;  // 001F94DA mov eax, edi
    if (int32_t(ua) <= 0) goto loc_001F94FD;  // 001F94DC jle 0x001F94FD
    W32(c.ebp + 0x8u, c.ebx);  // 001F94DE mov [ebp+0x08], ebx
    c.ebx = 0u;  // 001F94E1 xor ebx, ebx
loc_001F94E3:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 001F94E3 mov dl, byte ptr [ecx]
    if ((c.edx & 0xFF) != 0) {  // 001F94E7 jz 0x001F94EF
        c.edx = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 001F94E9 movsx edx, dl
        c.ecx = c.ecx + 1u;  // 001F94EC inc ecx
        goto loc_001F94F2;  // 001F94ED jmp 0x001F94F2
    }
    Push(c, 0x30u);  // 001F94EF push 0x30
    c.edx = Pop(c);  // 001F94F1 pop edx
loc_001F94F2:
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001F94F2 mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001F94F4 inc eax
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) - 1u);  // 001F94F5 dec [ebp+0x08]
    if (R32(c.ebp + 0x8u) != 0) goto loc_001F94E3;  // 001F94F8 jnz 0x001F94E3
    c.edx = R32(c.ebp + 0x10u);  // 001F94FA mov edx, [ebp+0x10]
loc_001F94FD:
    ua = c.ebx;
    W8(c.eax, uint8_t(0x0u));  // 001F94FF mov byte ptr [eax], 0x00
    if (int32_t(ua) < 0) goto loc_001F9516;  // 001F9502 jl 0x001F9516
    if (int8_t(uint32_t(R8(c.ecx))) < int8_t(0x35u)) goto loc_001F9516;  // 001F9507 jl 0x001F9516
    goto loc_001F950E;  // 001F9509 jmp 0x001F950E
loc_001F950B:
    W8(c.eax, uint8_t(0x30u));  // 001F950B mov byte ptr [eax], 0x30
loc_001F950E:
    c.eax = c.eax - 1u;  // 001F950E dec eax
    if (uint32_t(R8(c.eax)) == 0x39u) goto loc_001F950B;  // 001F9512 jz 0x001F950B
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) + 1u));  // 001F9514 inc byte ptr [eax]
loc_001F9516:
    if (uint32_t(R8(c.esi)) == 0x31u) {  // 001F9519 jnz 0x001F9520
        W32(c.edx + 0x4u, R32(c.edx + 0x4u) + 1u);  // 001F951B inc [edx+0x04]
        goto loc_001F953A;  // 001F951E jmp 0x001F953A
    }
    c.eax = c.edi;  // 001F9520 mov eax, edi
    c.edx = c.eax + 0x1u;  // 001F9522 lea edx, [eax+0x01]
loc_001F9525:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001F9525 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 001F9527 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_001F9525;  // 001F952A jnz 0x001F9525
    c.eax = c.eax - c.edx;  // 001F952C sub eax, edx
    c.eax = c.eax + 1u;  // 001F952E inc eax
    Push(c, c.eax);  // 001F952F push eax
    Push(c, c.edi);  // 001F9530 push edi
    Push(c, c.esi);  // 001F9531 push esi
    CallAt(c, 0x001EF0C0, 0x001F9537);  // 001F9532 call 0x001EF0C0
    c.esp = c.esp + 0xCu;  // 001F9537 add esp, 0x0C
loc_001F953A:
    c.edi = Pop(c);  // 001F953A pop edi
    c.esi = Pop(c);  // 001F953B pop esi
    c.ebx = Pop(c);  // 001F953C pop ebx
    c.ebp = Pop(c);  // 001F953D pop ebp
    return Ret(c);  // 001F953E ret
}

// CRT_Shl96: a 96-bit number (three words) shifted left by one bit in place
void CRT_Shl96(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F9810 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001F9814 push esi
    c.esi = R32(c.eax);  // 001F9815 mov esi, [eax]
    c.ecx = c.esi;  // 001F9817 mov ecx, esi
    c.esi = c.esi + c.esi;  // 001F9819 add esi, esi
    Push(c, c.edi);  // 001F981B push edi
    c.edi = R32(c.eax + 0x4u);  // 001F981C mov edi, [eax+0x04]
    c.ecx = c.ecx >> 31u;  // 001F981F shr ecx, 0x1F
    W32(c.eax, c.esi);  // 001F9822 mov [eax], esi
    c.esi = c.edi + c.edi * 1;  // 001F9824 lea esi, [edi+edi*1]
    c.esi = c.esi | c.ecx;  // 001F9827 or esi, ecx
    c.ecx = R32(c.eax + 0x8u);  // 001F9829 mov ecx, [eax+0x08]
    c.edx = c.edi;  // 001F982C mov edx, edi
    c.edx = c.edx >> 31u;  // 001F982E shr edx, 0x1F
    c.ecx = c.ecx << 1u;  // 001F9831 shl ecx, 0x01
    c.ecx = c.ecx | c.edx;  // 001F9833 or ecx, edx
    c.edi = Pop(c);  // 001F9835 pop edi
    W32(c.eax + 0x4u, c.esi);  // 001F9836 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.ecx);  // 001F9839 mov [eax+0x08], ecx
    c.esi = Pop(c);  // 001F983C pop esi
    return Ret(c);  // 001F983D ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(001EED30) { CRT_LockThunk(ctx); }
DECOMP_FUNC(001EED80) { CRT_strncpy(ctx); }
DECOMP_FUNC(001EEFA0) { CRT_isspace(ctx); }
DECOMP_FUNC(001EF810) { CRT_qsort_swapmax(ctx); }
DECOMP_FUNC(001EFCC0) { CRT_rand(ctx); }
DECOMP_FUNC(001F0980) { CRT_FpuControlToAbstract(ctx); }
DECOMP_FUNC(001F0A40) { CRT_controlfp(ctx); }
DECOMP_FUNC(001F1170) { CRT_allmul(ctx); }
DECOMP_FUNC(001F2750) { CRT_Lock8(ctx); }
DECOMP_FUNC(001F6C60) { CRT_DoubleExpBits(ctx); }
DECOMP_FUNC(001F8770) { CRT_CvtWithLocale(ctx); }
DECOMP_FUNC(001F94C0) { CRT_cftoe_digits(ctx); }
DECOMP_FUNC(001F9810) { CRT_Shl96(ctx); }
