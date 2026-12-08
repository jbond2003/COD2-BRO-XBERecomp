// C runtime and Xbox runtime library functions of the game's own copy (a1, third batch; the CRT here is not 16-byte
// aligned): character classes, string helpers, the float conversion internals, the vector iterators and launch data.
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

// Xapi_AnsiToWide4: four bytes of the first argument widened to 16-bit characters into the second, then a 16-bit terminator (ret 8)
void Xapi_AnsiToWide4(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001E6F57 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 001E6F5B mov ecx, [esp+0x04]
    Push(c, 0x4u);  // 001E6F5F push 0x04
    c.edx = Pop(c);  // 001E6F61 pop edx
    Push(c, c.esi);  // 001E6F62 push esi
loc_001E6F63:
    SetLow16(c.esi, uint32_t(R8(c.ecx)));  // 001E6F63 movzx si, byte ptr [ecx]
    W16(c.eax, uint16_t((c.esi & 0xFFFF)));  // 001E6F67 mov word ptr [eax], si
    c.eax = c.eax + 1u;  // 001E6F6A inc eax
    c.eax = c.eax + 1u;  // 001E6F6B inc eax
    c.ecx = c.ecx + 1u;  // 001E6F6C inc ecx
    c.edx = c.edx - 1u;  // 001E6F6D dec edx
    if (c.edx != 0) goto loc_001E6F63;  // 001E6F6E jnz 0x001E6F63
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) & 0x0u));  // 001E6F70 and word ptr [eax], 0x00
    c.esi = Pop(c);  // 001E6F74 pop esi
    return Ret(c, 0x8);  // 001E6F75 ret 0x08
}

// Xapi_PackBytesAsWide: the 16-byte block in the second argument cleared and the four bytes of the first widened into its words +2, +6, +4 and +8, in that order (ret 8)
void Xapi_PackBytesAsWide(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 001E6F78 mov ecx, [esp+0x08]
    Push(c, c.edi);  // 001E6F7C push edi
    c.eax = 0u;  // 001E6F7D xor eax, eax
    c.edi = c.ecx;  // 001E6F7F mov edi, ecx
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = (uint32_t)c.eax; c.edi += d; }  // 001E6F81 stosd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = (uint32_t)c.eax; c.edi += d; }  // 001E6F82 stosd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = (uint32_t)c.eax; c.edi += d; }  // 001E6F83 stosd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = (uint32_t)c.eax; c.edi += d; }  // 001E6F84 stosd
    c.eax = R32(c.esp + 0x8u);  // 001E6F85 mov eax, [esp+0x08]
    SetLow16(c.edx, uint32_t(R8(c.eax)));  // 001E6F89 movzx dx, byte ptr [eax]
    W16(c.ecx + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 001E6F8D mov word ptr [ecx+0x02], dx
    SetLow16(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 001E6F91 movzx dx, byte ptr [eax+0x01]
    W16(c.ecx + 0x6u, uint16_t((c.edx & 0xFFFF)));  // 001E6F96 mov word ptr [ecx+0x06], dx
    SetLow16(c.edx, uint32_t(R8(c.eax + 0x2u)));  // 001E6F9A movzx dx, byte ptr [eax+0x02]
    W16(c.ecx + 0x4u, uint16_t((c.edx & 0xFFFF)));  // 001E6F9F mov word ptr [ecx+0x04], dx
    SetLow16(c.eax, uint32_t(R8(c.eax + 0x3u)));  // 001E6FA3 movzx ax, byte ptr [eax+0x03]
    W16(c.ecx + 0x8u, uint16_t((c.eax & 0xFFFF)));  // 001E6FA8 mov word ptr [ecx+0x08], ax
    c.edi = Pop(c);  // 001E6FAC pop edi
    return Ret(c, 0x8);  // 001E6FAD ret 0x08
}

// Xapi_ReadKernelVar3088: the word the kernel variable pointer at 0x7b3088 points to
void Xapi_ReadKernelVar3088(X86Context& c) {
    c.eax = R32(0x7B3088u);  // 001E705A mov eax, [0x007B3088]
    c.eax = R32(c.eax);  // 001E705F mov eax, [eax]
    return Ret(c);  // 001E7061 ret
}

// Xapi_SwapLastError: the word at 0x98f664 set to the argument, its old value returned (ret 4)
void Xapi_SwapLastError(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 001E7767 mov ecx, [esp+0x04]
    c.eax = R32(0x98F664u);  // 001E776B mov eax, [0x0098F664]
    W32(0x98F664u, c.ecx);  // 001E7770 mov [0x0098F664], ecx
    return Ret(c, 0x4);  // 001E7776 ret 0x04
}

// Xapi_FindDataFromDirInfo: a directory entry (first argument) copied into a find-data record (second): attributes (+0x38), the three times (+8..+0x1c), the size (+0x2c, +0x28) and the name (+0x40, length +0x3c) with its terminator, and the short name (+0x130) emptied (ret 8)
void Xapi_FindDataFromDirInfo(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001E7941 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x38u);  // 001E7945 mov ecx, [eax+0x38]
    c.edx = R32(c.esp + 0x8u);  // 001E7948 mov edx, [esp+0x08]
    W32(c.edx, c.ecx);  // 001E794C mov [edx], ecx
    c.ecx = R32(c.eax + 0x8u);  // 001E794E mov ecx, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 001E7951 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0xCu);  // 001E7954 mov ecx, [eax+0x0C]
    W32(c.edx + 0x8u, c.ecx);  // 001E7957 mov [edx+0x08], ecx
    c.ecx = R32(c.eax + 0x10u);  // 001E795A mov ecx, [eax+0x10]
    W32(c.edx + 0xCu, c.ecx);  // 001E795D mov [edx+0x0C], ecx
    c.ecx = R32(c.eax + 0x14u);  // 001E7960 mov ecx, [eax+0x14]
    W32(c.edx + 0x10u, c.ecx);  // 001E7963 mov [edx+0x10], ecx
    c.ecx = R32(c.eax + 0x18u);  // 001E7966 mov ecx, [eax+0x18]
    W32(c.edx + 0x14u, c.ecx);  // 001E7969 mov [edx+0x14], ecx
    c.ecx = R32(c.eax + 0x1Cu);  // 001E796C mov ecx, [eax+0x1C]
    W32(c.edx + 0x18u, c.ecx);  // 001E796F mov [edx+0x18], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 001E7972 mov ecx, [eax+0x2C]
    W32(c.edx + 0x1Cu, c.ecx);  // 001E7975 mov [edx+0x1C], ecx
    c.ecx = R32(c.eax + 0x28u);  // 001E7978 mov ecx, [eax+0x28]
    W32(c.edx + 0x20u, c.ecx);  // 001E797B mov [edx+0x20], ecx
    c.ecx = R32(c.eax + 0x3Cu);  // 001E797E mov ecx, [eax+0x3C]
    Push(c, c.ebx);  // 001E7981 push ebx
    Push(c, c.esi);  // 001E7982 push esi
    c.ebx = c.ecx;  // 001E7983 mov ebx, ecx
    Push(c, c.edi);  // 001E7985 push edi
    c.ecx = c.ecx >> 2u;  // 001E7986 shr ecx, 0x02
    c.esi = c.eax + 0x40u;  // 001E7989 lea esi, [eax+0x40]
    c.edi = c.edx + 0x2Cu;  // 001E798C lea edi, [edx+0x2C]
    x86_rep_movs(c, kernel::g_base, 4);  // 001E798F rep movsd
    c.ecx = c.ebx;  // 001E7991 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 001E7993 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 001E7996 rep movsb
    c.eax = R32(c.eax + 0x3Cu);  // 001E7998 mov eax, [eax+0x3C]
    c.edi = Pop(c);  // 001E799B pop edi
    c.esi = Pop(c);  // 001E799C pop esi
    W8(c.eax + c.edx * 1 + 0x2Cu, uint8_t(0x0u));  // 001E799D mov byte ptr [eax+edx*1+0x2C], 0x00
    W8(c.edx + 0x130u, uint8_t(0x0u));  // 001E79A2 mov byte ptr [edx+0x130], 0x00
    c.ebx = Pop(c);  // 001E79A9 pop ebx
    return Ret(c, 0x8);  // 001E79AA ret 0x08
}

// HexDigitChar: the hex digit character of a value 0..15: '0'+v up to 9, 'A'+v-10 above (ret 4)
void HexDigitChar(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001E8B6E mov eax, [esp+0x04]
    if (int32_t(c.eax) <= int32_t(0x9u)) {  // 001E8B75 jnle 0x001E8B7C
        c.eax = c.eax + 0x30u;  // 001E8B77 add eax, 0x30
        goto loc_001E8B7F;  // 001E8B7A jmp 0x001E8B7F
    }
    c.eax = c.eax + 0x37u;  // 001E8B7C add eax, 0x37
loc_001E8B7F:
    return Ret(c, 0x4);  // 001E8B7F ret 0x04
}

// Xapi_Get98F660: the word at 0x98f660
void Xapi_Get98F660(X86Context& c) {
    c.eax = R32(0x98F660u);  // 001EA25B mov eax, [0x0098F660]
    return Ret(c);  // 001EA260 ret
}

// Xapi_GetLaunchInfo: the launch data (the kernel's page at [0x7b311c]): its type (+0) into the second argument (-1 without one), and when its +0x214 bit 1 is set the title data (+0x218, its address into the first argument, eax 1); its 0xc00 bytes from +0x400 copied to the third argument when there is a type (ret 0xc)
void Xapi_GetLaunchInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001EA4EA push ebp
    c.ebp = c.esp;  // 001EA4EB mov ebp, esp
    c.edx = R32(c.ebp + 0xCu);  // 001EA4ED mov edx, [ebp+0x0C]
    W32(c.edx, R32(c.edx) | 0xFFFFFFFFu);  // 001EA4F0 or dword ptr [edx], 0xFFFFFFFF
    Push(c, c.esi);  // 001EA4F3 push esi
    c.esi = R32(c.ebp + 0x8u);  // 001EA4F4 mov esi, [ebp+0x08]
    c.eax = 0u;  // 001EA4F7 xor eax, eax
    W32(c.esi, c.eax);  // 001EA4F9 mov [esi], eax
    c.ecx = R32(0x7B311Cu);  // 001EA4FB mov ecx, [0x007B311C]
    ua = c.ecx; ub = c.eax;
    Push(c, c.edi);  // 001EA503 push edi
    if (ua == ub) goto loc_001EA530;  // 001EA504 jz 0x001EA530
    c.ecx = R32(c.ecx);  // 001EA506 mov ecx, [ecx]
    if (c.ecx == c.eax) goto loc_001EA530;  // 001EA50A jz 0x001EA530
    c.edi = c.ecx;  // 001EA50C mov edi, ecx
    c.ecx = c.edi + 0x214u;  // 001EA50E lea ecx, [edi+0x214]
    if ((uint32_t(R8(c.ecx)) & 0x1u) != 0) {  // 001EA517 jz 0x001EA52A
        c.ecx = c.ecx + 0x4u;  // 001EA519 add ecx, 0x04
        c.eax = R32(c.ecx);  // 001EA51C mov eax, [ecx]
        W32(c.edx, c.eax);  // 001EA51E mov [edx], eax
        c.ecx = c.ecx + 0x4u;  // 001EA520 add ecx, 0x04
        c.eax = 0u;  // 001EA523 xor eax, eax
        W32(c.esi, c.ecx);  // 001EA525 mov [esi], ecx
        c.eax = c.eax + 1u;  // 001EA527 inc eax
        goto loc_001EA533;  // 001EA528 jmp 0x001EA533
    }
    c.ecx = R32(c.edi);  // 001EA52A mov ecx, [edi]
    W32(c.edx, c.ecx);  // 001EA52C mov [edx], ecx
    goto loc_001EA533;  // 001EA52E jmp 0x001EA533
loc_001EA530:
    c.edi = R32(c.ebp + 0xCu);  // 001EA530 mov edi, [ebp+0x0C]
loc_001EA533:
    if (R32(c.edx) != 0xFFFFFFFFu) {  // 001EA536 jz 0x001EA548
        c.esi = c.edi + 0x400u;  // 001EA538 lea esi, [edi+0x400]
        c.edi = R32(c.ebp + 0x10u);  // 001EA53E mov edi, [ebp+0x10]
        c.ecx = 0x300u;  // 001EA541 mov ecx, 0x300
        x86_rep_movs(c, kernel::g_base, 4);  // 001EA546 rep movsd
    }
    c.edi = Pop(c);  // 001EA548 pop edi
    c.esi = Pop(c);  // 001EA549 pop esi
    c.ebp = Pop(c);  // 001EA54A pop ebp
    return Ret(c, 0xC);  // 001EA54B ret 0x0C
}

// Xapi_CompareNames: two names compared through 0x1ee4f6 (case blind, -1 length); when that says neither equal nor ordered (0), by 0x1f1443 when the third argument asks for it, else 1 or the negated sign of the third argument; otherwise its result less 2 (ret 8)
void Xapi_CompareNames(X86Context& c) {
    Push(c, c.esi);  // 001EAB91 push esi
    c.esi = R32(c.esp + 0xCu);  // 001EAB92 mov esi, [esp+0x0C]
    Push(c, 0xFFFFFFFFu);  // 001EAB96 push 0xFFFFFFFF
    Push(c, c.esi);  // 001EAB98 push esi
    Push(c, 0xFFFFFFFFu);  // 001EAB99 push 0xFFFFFFFF
    Push(c, R32(c.esp + 0x14u));  // 001EAB9B push [esp+0x14]
    Push(c, 0x1u);  // 001EAB9F push 0x01
    CallAt(c, 0x001EE4F6, 0x001EABA6);  // 001EABA1 call 0x001EE4F6
    if (c.eax == 0) {  // 001EABA8 jnz 0x001EABCF
        if (R32(c.esp + 0x8u) != c.eax) {  // 001EABAE jz 0x001EABC7
            if (c.esi != 0) {  // 001EABB2 jz 0x001EABC2
                Push(c, c.esi);  // 001EABB4 push esi
                Push(c, R32(c.esp + 0xCu));  // 001EABB5 push [esp+0x0C]
                CallAt(c, 0x001F1443, 0x001EABBE);  // 001EABB9 call 0x001F1443
                c.ecx = Pop(c);  // 001EABBE pop ecx
                c.ecx = Pop(c);  // 001EABBF pop ecx
                goto loc_001EABD2;  // 001EABC0 jmp 0x001EABD2
            }
            c.eax = 0u;  // 001EABC2 xor eax, eax
            c.eax = c.eax + 1u;  // 001EABC4 inc eax
            goto loc_001EABD2;  // 001EABC5 jmp 0x001EABD2
        }
        c.eax = c.esi;  // 001EABC7 mov eax, esi
        c.eax = 0u - c.eax;  // 001EABC9 neg eax
        c.eax = (c.eax != 0u) ? 0xFFFFFFFFu : 0u;  // 001EABCB sbb eax, eax (the carry of 001EABC9 neg eax)
        goto loc_001EABD2;  // 001EABCD jmp 0x001EABD2
    }
    c.eax = c.eax + 0xFFFFFFFEu;  // 001EABCF add eax, 0xFFFFFFFE
loc_001EABD2:
    c.esi = Pop(c);  // 001EABD2 pop esi
    return Ret(c, 0x8);  // 001EABD3 ret 0x08
}

// Xapi_lstrcpyn: lstrcpynA under the CRT's guarded frame (0x1f1924, 0x1f195f): at most count-1 bytes copied and the copy terminated; the destination returned (ret 0xc)
void Xapi_lstrcpyn(X86Context& c) {
    Push(c, 0x10u);  // 001EABD6 push 0x10
    Push(c, 0x827298u);  // 001EABD8 push 0x827298
    CallAt(c, 0x001F1924, 0x001EABE2);  // 001EABDD call 0x001F1924
    c.ebx = 0u;  // 001EABE2 xor ebx, ebx
    W32(c.ebp - 0x4u, c.ebx);  // 001EABE4 mov [ebp-0x04], ebx
    c.ecx = R32(c.ebp + 0xCu);  // 001EABE7 mov ecx, [ebp+0x0C]
    W32(c.ebp - 0x20u, c.ecx);  // 001EABEA mov [ebp-0x20], ecx
    c.eax = R32(c.ebp + 0x8u);  // 001EABED mov eax, [ebp+0x08]
    W32(c.ebp - 0x1Cu, c.eax);  // 001EABF0 mov [ebp-0x1C], eax
    if (R32(c.ebp + 0x10u) == c.ebx) goto loc_001EAC1D;  // 001EABF6 jz 0x001EAC1D
loc_001EABF8:
    if (R32(c.ebp + 0x10u) != c.ebx) {  // 001EABFB jz 0x001EAC17
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 001EABFD mov dl, byte ptr [ecx]
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) {  // 001EAC01 jz 0x001EAC12
            W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EAC03 mov byte ptr [eax], dl
            c.eax = c.eax + 1u;  // 001EAC05 inc eax
            W32(c.ebp - 0x1Cu, c.eax);  // 001EAC06 mov [ebp-0x1C], eax
            c.ecx = c.ecx + 1u;  // 001EAC09 inc ecx
            W32(c.ebp - 0x20u, c.ecx);  // 001EAC0A mov [ebp-0x20], ecx
            W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001EAC0D dec [ebp+0x10]
            goto loc_001EABF8;  // 001EAC10 jmp 0x001EABF8
        }
        if (R32(c.ebp + 0x10u) != c.ebx) goto loc_001EAC1B;  // 001EAC15 jnz 0x001EAC1B
    }
    c.eax = c.eax - 1u;  // 001EAC17 dec eax
    W32(c.ebp - 0x1Cu, c.eax);  // 001EAC18 mov [ebp-0x1C], eax
loc_001EAC1B:
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 001EAC1B mov byte ptr [eax], bl
loc_001EAC1D:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001EAC1D or dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = R32(c.ebp + 0x8u);  // 001EAC21 mov eax, [ebp+0x08]
    goto loc_001EAC33;  // 001EAC24 jmp 0x001EAC33
loc_001EAC33:
    CallAt(c, 0x001F195F, 0x001EAC38);  // 001EAC33 call 0x001F195F
    return Ret(c, 0xC);  // 001EAC38 ret 0x0C
}

// CRT_atol: atol: white space skipped (0x1f327d), an optional sign, then decimal digits accumulated
void CRT_atol(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001EEB29 push esi
    c.esi = R32(c.esp + 0x8u);  // 001EEB2A mov esi, [esp+0x08]
    goto loc_001EEB31;  // 001EEB2E jmp 0x001EEB31
loc_001EEB30:
    c.esi = c.esi + 1u;  // 001EEB30 inc esi
loc_001EEB31:
    c.eax = uint32_t(R8(c.esi));  // 001EEB31 movzx eax, byte ptr [esi]
    Push(c, c.eax);  // 001EEB34 push eax
    CallAt(c, 0x001F327D, 0x001EEB3A);  // 001EEB35 call 0x001F327D
    ua = c.eax;
    c.ecx = Pop(c);  // 001EEB3C pop ecx
    if (ua != 0) goto loc_001EEB30;  // 001EEB3D jnz 0x001EEB30
    c.ecx = uint32_t(R8(c.esi));  // 001EEB3F movzx ecx, byte ptr [esi]
    c.esi = c.esi + 1u;  // 001EEB42 inc esi
    ua = c.ecx; ub = 0x2Du;
    c.edx = c.ecx;  // 001EEB46 mov edx, ecx
    if (ua != ub) {  // 001EEB48 jz 0x001EEB4F
        if (c.ecx != 0x2Bu) goto loc_001EEB53;  // 001EEB4D jnz 0x001EEB53
    }
    c.ecx = uint32_t(R8(c.esi));  // 001EEB4F movzx ecx, byte ptr [esi]
    c.esi = c.esi + 1u;  // 001EEB52 inc esi
loc_001EEB53:
    c.eax = 0u;  // 001EEB53 xor eax, eax
loc_001EEB55:
    if (int32_t(c.ecx) < int32_t(0x30u)) goto loc_001EEB64;  // 001EEB58 jl 0x001EEB64
    if (int32_t(c.ecx) > int32_t(0x39u)) goto loc_001EEB64;  // 001EEB5D jnle 0x001EEB64
    c.ecx = c.ecx - 0x30u;  // 001EEB5F sub ecx, 0x30
    goto loc_001EEB67;  // 001EEB62 jmp 0x001EEB67
loc_001EEB64:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 001EEB64 or ecx, 0xFFFFFFFF
loc_001EEB67:
    if (c.ecx != 0xFFFFFFFFu) {  // 001EEB6A jz 0x001EEB78
        c.eax = c.eax + c.eax * 4;  // 001EEB6C lea eax, [eax+eax*4]
        c.eax = c.ecx + c.eax * 2;  // 001EEB6F lea eax, [ecx+eax*2]
        c.ecx = uint32_t(R8(c.esi));  // 001EEB72 movzx ecx, byte ptr [esi]
        c.esi = c.esi + 1u;  // 001EEB75 inc esi
        goto loc_001EEB55;  // 001EEB76 jmp 0x001EEB55
    }
    ua = c.edx; ub = 0x2Du;
    c.esi = Pop(c);  // 001EEB7B pop esi
    if (ua == ub) {  // 001EEB7C jnz 0x001EEB80
        c.eax = 0u - c.eax;  // 001EEB7E neg eax
    }
    return Ret(c);  // 001EEB80 ret
}

// CRT_tolower_C: tolower in the C locale: +0x20 for an upper case letter (through 0x1f3306 under a multi-byte locale, else bit 1 of the table at 0x8d1650)
void CRT_tolower_C(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = R32(0x8D1658u); ub = 0x1u;
    Push(c, c.esi);  // 001EED4F push esi
    c.esi = R32(c.esp + 0x8u);  // 001EED50 mov esi, [esp+0x08]
    if (int32_t(ua) > int32_t(ub)) {  // 001EED54 jle 0x001EED62
        Push(c, 0x1u);  // 001EED56 push 0x01
        Push(c, c.esi);  // 001EED58 push esi
        CallAt(c, 0x001F3306, 0x001EED5E);  // 001EED59 call 0x001F3306
        c.ecx = Pop(c);  // 001EED5E pop ecx
        c.ecx = Pop(c);  // 001EED5F pop ecx
        goto loc_001EED6E;  // 001EED60 jmp 0x001EED6E
    }
    c.eax = R32(0x8D1650u);  // 001EED62 mov eax, [0x008D1650]
    c.eax = uint32_t(R8(c.eax + c.esi * 2));  // 001EED67 movzx eax, byte ptr [eax+esi*2]
    c.eax = c.eax & 0x1u;  // 001EED6B and eax, 0x01
loc_001EED6E:
    ua = c.eax;
    c.eax = c.esi + 0x20u;  // 001EED70 lea eax, [esi+0x20]
    if (ua == 0) {  // 001EED73 jnz 0x001EED77
        c.eax = c.esi;  // 001EED75 mov eax, esi
    }
    c.esi = Pop(c);  // 001EED77 pop esi
    return Ret(c);  // 001EED78 ret
}

// CRT_isalpha: isalpha: the alpha bits 0x103 of the character's entry (through 0x1f3306 under a multi-byte locale, else the table at 0x8d1650)
void CRT_isalpha(X86Context& c) {
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001EEF50 jle 0x001EEF63
        Push(c, 0x103u);  // 001EEF52 push 0x103
        Push(c, R32(c.esp + 0x8u));  // 001EEF57 push [esp+0x08]
        CallAt(c, 0x001F3306, 0x001EEF60);  // 001EEF5B call 0x001F3306
        c.ecx = Pop(c);  // 001EEF60 pop ecx
        c.ecx = Pop(c);  // 001EEF61 pop ecx
        return Ret(c);  // 001EEF62 ret
    }
    c.eax = R32(c.esp + 0x4u);  // 001EEF63 mov eax, [esp+0x04]
    c.ecx = R32(0x8D1650u);  // 001EEF67 mov ecx, [0x008D1650]
    c.eax = uint32_t(R16(c.ecx + c.eax * 2));  // 001EEF6D movzx eax, word ptr [ecx+eax*2]
    c.eax = c.eax & 0x103u;  // 001EEF71 and eax, 0x103
    return Ret(c);  // 001EEF76 ret
}

// CRT_isdigit: isdigit: the digit bit 4 of the character's entry (through 0x1f3306 under a multi-byte locale, else the table at 0x8d1650)
void CRT_isdigit(X86Context& c) {
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001EEF7E jle 0x001EEF8E
        Push(c, 0x4u);  // 001EEF80 push 0x04
        Push(c, R32(c.esp + 0x8u));  // 001EEF82 push [esp+0x08]
        CallAt(c, 0x001F3306, 0x001EEF8B);  // 001EEF86 call 0x001F3306
        c.ecx = Pop(c);  // 001EEF8B pop ecx
        c.ecx = Pop(c);  // 001EEF8C pop ecx
        return Ret(c);  // 001EEF8D ret
    }
    c.eax = R32(c.esp + 0x4u);  // 001EEF8E mov eax, [esp+0x04]
    c.ecx = R32(0x8D1650u);  // 001EEF92 mov ecx, [0x008D1650]
    c.eax = uint32_t(R8(c.ecx + c.eax * 2));  // 001EEF98 movzx eax, byte ptr [ecx+eax*2]
    c.eax = c.eax & 0x4u;  // 001EEF9C and eax, 0x04
    return Ret(c);  // 001EEF9F ret
}

// CRT_isalnum: isalnum: the bits 0x107 of the character's entry (through 0x1f3306 under a multi-byte locale, else the table at 0x8d1650)
void CRT_isalnum(X86Context& c) {
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001EEFD0 jle 0x001EEFE3
        Push(c, 0x107u);  // 001EEFD2 push 0x107
        Push(c, R32(c.esp + 0x8u));  // 001EEFD7 push [esp+0x08]
        CallAt(c, 0x001F3306, 0x001EEFE0);  // 001EEFDB call 0x001F3306
        c.ecx = Pop(c);  // 001EEFE0 pop ecx
        c.ecx = Pop(c);  // 001EEFE1 pop ecx
        return Ret(c);  // 001EEFE2 ret
    }
    c.eax = R32(c.esp + 0x4u);  // 001EEFE3 mov eax, [esp+0x04]
    c.ecx = R32(0x8D1650u);  // 001EEFE7 mov ecx, [0x008D1650]
    c.eax = uint32_t(R16(c.ecx + c.eax * 2));  // 001EEFED movzx eax, word ptr [ecx+eax*2]
    c.eax = c.eax & 0x107u;  // 001EEFF1 and eax, 0x107
    return Ret(c);  // 001EEFF6 ret
}

// CRT_atof: atof: white space skipped (bit 8 of the character's entry), the string's length taken and the rest converted by 0x1f3553, its double (+0x10) returned on the x87 stack
void CRT_atof(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001EF056 push ebp
    c.ebp = c.esp;  // 001EF057 mov ebp, esp
    c.esp = c.esp - 0x18u;  // 001EF059 sub esp, 0x18
    Push(c, c.esi);  // 001EF05C push esi
    c.esi = R32(c.ebp + 0x8u);  // 001EF05D mov esi, [ebp+0x08]
loc_001EF060:
    ua = R32(0x8D1658u); ub = 0x1u;
    c.eax = uint32_t(R8(c.esi));  // 001EF067 movzx eax, byte ptr [esi]
    if (int32_t(ua) > int32_t(ub)) {  // 001EF06A jle 0x001EF078
        Push(c, 0x8u);  // 001EF06C push 0x08
        Push(c, c.eax);  // 001EF06E push eax
        CallAt(c, 0x001F3306, 0x001EF074);  // 001EF06F call 0x001F3306
        c.ecx = Pop(c);  // 001EF074 pop ecx
        c.ecx = Pop(c);  // 001EF075 pop ecx
        goto loc_001EF085;  // 001EF076 jmp 0x001EF085
    }
    c.ecx = R32(0x8D1650u);  // 001EF078 mov ecx, [0x008D1650]
    c.eax = uint32_t(R8(c.ecx + c.eax * 2));  // 001EF07E movzx eax, byte ptr [ecx+eax*2]
    c.eax = c.eax & 0x8u;  // 001EF082 and eax, 0x08
loc_001EF085:
    if (c.eax != 0) {  // 001EF087 jz 0x001EF08C
        c.esi = c.esi + 1u;  // 001EF089 inc esi
        goto loc_001EF060;  // 001EF08A jmp 0x001EF060
    }
    c.eax = c.esi;  // 001EF08C mov eax, esi
    c.edx = c.eax + 0x1u;  // 001EF08E lea edx, [eax+0x01]
loc_001EF091:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001EF091 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 001EF093 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_001EF091;  // 001EF096 jnz 0x001EF091
    Push(c, 0x0u);  // 001EF098 push 0x00
    c.eax = c.eax - c.edx;  // 001EF09A sub eax, edx
    Push(c, 0x0u);  // 001EF09C push 0x00
    Push(c, c.eax);  // 001EF09E push eax
    c.eax = c.ebp - 0x18u;  // 001EF09F lea eax, [ebp-0x18]
    Push(c, c.esi);  // 001EF0A2 push esi
    Push(c, c.eax);  // 001EF0A3 push eax
    CallAt(c, 0x001F3553, 0x001EF0A9);  // 001EF0A4 call 0x001F3553
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, kernel::G<double>(ea)); }  // 001EF0A9 fld [eax+0x10]
    c.esp = c.esp + 0x14u;  // 001EF0AC add esp, 0x14
    c.esi = Pop(c);  // 001EF0AF pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001EF0B0 leave
    return Ret(c);  // 001EF0B1 ret
}

// CRT_ControlToAbstract: the x87 control word in ebx turned into the CRT's abstract control bits (exception masks 0x10..1 and 0x80000, rounding 0x100..0x300, precision 0x10000/0x20000, infinity 0x40000)
void CRT_ControlToAbstract(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0u;  // 001F08EE xor eax, eax
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 001F08F3 jz 0x001F08F8
        Push(c, 0x10u);  // 001F08F5 push 0x10
        c.eax = Pop(c);  // 001F08F7 pop eax
    }
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 001F08FB jz 0x001F0900
        c.eax = c.eax | 0x8u;  // 001F08FD or eax, 0x08
    }
    if (((c.ebx & 0xFF) & 0x8u) != 0) {  // 001F0903 jz 0x001F0908
        c.eax = c.eax | 0x4u;  // 001F0905 or eax, 0x04
    }
    if (((c.ebx & 0xFF) & 0x10u) != 0) {  // 001F090B jz 0x001F0910
        c.eax = c.eax | 0x2u;  // 001F090D or eax, 0x02
    }
    if (((c.ebx & 0xFF) & 0x20u) != 0) {  // 001F0913 jz 0x001F0918
        c.eax = c.eax | 0x1u;  // 001F0915 or eax, 0x01
    }
    if (((c.ebx & 0xFF) & 0x2u) != 0) {  // 001F091B jz 0x001F0922
        c.eax = c.eax | 0x80000u;  // 001F091D or eax, 0x80000
    }
    Push(c, c.ebp);  // 001F0922 push ebp
    c.edx = (c.ebx & 0xFFFF);  // 001F0923 movzx edx, bx
    Push(c, c.esi);  // 001F0926 push esi
    c.ecx = c.edx;  // 001F0927 mov ecx, edx
    c.esi = 0xC00u;  // 001F0929 mov esi, 0xC00
    c.ecx = c.ecx & c.esi;  // 001F092E and ecx, esi
    ua = c.ecx;
    Push(c, c.edi);  // 001F0930 push edi
    c.edi = 0x300u;  // 001F0931 mov edi, 0x300
    c.ebp = 0x200u;  // 001F0936 mov ebp, 0x200
    if (ua == 0) goto loc_001F095E;  // 001F093B jz 0x001F095E
    if (c.ecx != 0x400u) {  // 001F0943 jz 0x001F0959
        if (c.ecx != 0x800u) {  // 001F094B jz 0x001F0955
            if (c.ecx != c.esi) goto loc_001F095E;  // 001F094F jnz 0x001F095E
            c.eax = c.eax | c.edi;  // 001F0951 or eax, edi
            goto loc_001F095E;  // 001F0953 jmp 0x001F095E
        }
        c.eax = c.eax | c.ebp;  // 001F0955 or eax, ebp
        goto loc_001F095E;  // 001F0957 jmp 0x001F095E
    }
    c.eax = c.eax | 0x100u;  // 001F0959 or eax, 0x100
loc_001F095E:
    c.edx = c.edx & c.edi;  // 001F095E and edx, edi
    if (c.edx != 0) {  // 001F0960 jz 0x001F096D
        if (c.edx != c.ebp) goto loc_001F0972;  // 001F0964 jnz 0x001F0972
        c.eax = c.eax | 0x10000u;  // 001F0966 or eax, 0x10000
        goto loc_001F0972;  // 001F096B jmp 0x001F0972
    }
    c.eax = c.eax | 0x20000u;  // 001F096D or eax, 0x20000
loc_001F0972:
    ua = ((c.ebx >> 8) & 0xFF); ub = 0x10u;
    c.edi = Pop(c);  // 001F0975 pop edi
    c.esi = Pop(c);  // 001F0976 pop esi
    c.ebp = Pop(c);  // 001F0977 pop ebp
    if ((ua & ub) != 0) {  // 001F0978 jz 0x001F097F
        c.eax = c.eax | 0x40000u;  // 001F097A or eax, 0x40000
    }
    return Ret(c);  // 001F097F ret
}

// CRT_InitFpHandlers: the CRT's floating point handler table (0x8d1988..0x8d199c) filled with its six handlers
void CRT_InitFpHandlers(X86Context& c) {
    c.eax = 0x1F6949u;  // 001F0BA8 mov eax, 0x1F6949
    W32(0x8D1988u, c.eax);  // 001F0BAD mov [0x008D1988], eax
    W32(0x8D198Cu, 0x1F65F6u);  // 001F0BB2 mov dword ptr [0x008D198C], 0x1F65F6
    W32(0x8D1990u, 0x1F665Bu);  // 001F0BBC mov dword ptr [0x008D1990], 0x1F665B
    W32(0x8D1994u, 0x1F659Eu);  // 001F0BC6 mov dword ptr [0x008D1994], 0x1F659E
    W32(0x8D1998u, 0x1F6641u);  // 001F0BD0 mov dword ptr [0x008D1998], 0x1F6641
    W32(0x8D199Cu, c.eax);  // 001F0BDA mov [0x008D199C], eax
    return Ret(c);  // 001F0BDF ret
}

// CRT_bsearch: bsearch: the key (first argument) looked for in the sorted array (base, count, size) with the compare function, halving the range; the element found or 0
void CRT_bsearch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F123F push ebp
    c.ebp = c.esp;  // 001F1240 mov ebp, esp
    c.eax = R32(c.ebp + 0x10u);  // 001F1242 mov eax, [ebp+0x10]
    c.ecx = R32(c.ebp + 0xCu);  // 001F1245 mov ecx, [ebp+0x0C]
    Push(c, c.ebx);  // 001F1248 push ebx
    Push(c, c.esi);  // 001F1249 push esi
    Push(c, c.edi);  // 001F124A push edi
    c.edi = c.eax - 0x1u;  // 001F124B lea edi, [eax-0x01]
    c.edi = uint32_t(int32_t(c.edi) * int32_t(R32(c.ebp + 0x14u)));  // 001F124E imul edi, [ebp+0x14]
    c.edi = c.edi + c.ecx;  // 001F1252 add edi, ecx
    ua = c.ecx; ub = c.edi;
    W32(c.ebp + 0xCu, c.ecx);  // 001F1256 mov [ebp+0x0C], ecx
    if (ua > ub) goto loc_001F12A6;  // 001F1259 jnbe 0x001F12A6
loc_001F125B:
    c.ebx = c.eax;  // 001F125B mov ebx, eax
    c.ebx = c.ebx >> 1u;  // 001F125D shr ebx, 0x01
    if (c.ebx == 0) goto loc_001F12B1;  // 001F125F jz 0x001F12B1
    W32(c.ebp + 0x10u, c.eax);  // 001F1261 mov [ebp+0x10], eax
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) & 0x1u);  // 001F1264 and dword ptr [ebp+0x10], 0x01
    ua = R32(c.ebp + 0x10u);
    c.eax = c.ebx;  // 001F1268 mov eax, ebx
    if (ua == 0) {  // 001F126A jnz 0x001F126F
        c.eax = c.ebx - 0x1u;  // 001F126C lea eax, [ebx-0x01]
    }
    c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x14u)));  // 001F126F imul eax, [ebp+0x14]
    c.eax = c.eax + R32(c.ebp + 0xCu);  // 001F1273 add eax, [ebp+0x0C]
    c.esi = c.eax;  // 001F1276 mov esi, eax
    Push(c, c.esi);  // 001F1278 push esi
    Push(c, R32(c.ebp + 0x8u));  // 001F1279 push [ebp+0x08]
    CallAt(c, R32(c.ebp + 0x18u), 0x001F127F);  // 001F127C call [ebp+0x18]
    ua = c.eax;
    c.ecx = Pop(c);  // 001F1281 pop ecx
    c.ecx = Pop(c);  // 001F1282 pop ecx
    if (ua == 0) goto loc_001F12AD;  // 001F1283 jz 0x001F12AD
    if (int32_t(ua) < 0) {  // 001F1285 jnl 0x001F1297
        c.esi = c.esi - R32(c.ebp + 0x14u);  // 001F1287 sub esi, [ebp+0x14]
        ua = R32(c.ebp + 0x10u); ub = 0x0u;
        c.edi = c.esi;  // 001F128E mov edi, esi
        if (ua != ub) goto loc_001F129F;  // 001F1290 jnz 0x001F129F
        c.eax = c.ebx - 0x1u;  // 001F1292 lea eax, [ebx-0x01]
        goto loc_001F12A1;  // 001F1295 jmp 0x001F12A1
    }
    c.eax = R32(c.ebp + 0x14u);  // 001F1297 mov eax, [ebp+0x14]
    c.esi = c.esi + c.eax;  // 001F129A add esi, eax
    W32(c.ebp + 0xCu, c.esi);  // 001F129C mov [ebp+0x0C], esi
loc_001F129F:
    c.eax = c.ebx;  // 001F129F mov eax, ebx
loc_001F12A1:
    if (R32(c.ebp + 0xCu) <= c.edi) goto loc_001F125B;  // 001F12A4 jbe 0x001F125B
loc_001F12A6:
    c.eax = 0u;  // 001F12A6 xor eax, eax
loc_001F12A8:
    c.edi = Pop(c);  // 001F12A8 pop edi
    c.esi = Pop(c);  // 001F12A9 pop esi
    c.ebx = Pop(c);  // 001F12AA pop ebx
    c.ebp = Pop(c);  // 001F12AB pop ebp
    return Ret(c);  // 001F12AC ret
loc_001F12AD:
    c.eax = c.esi;  // 001F12AD mov eax, esi
    goto loc_001F12A8;  // 001F12AF jmp 0x001F12A8
loc_001F12B1:
    if (c.eax == 0) goto loc_001F12A6;  // 001F12B3 jz 0x001F12A6
    Push(c, R32(c.ebp + 0xCu));  // 001F12B5 push [ebp+0x0C]
    Push(c, R32(c.ebp + 0x8u));  // 001F12B8 push [ebp+0x08]
    CallAt(c, R32(c.ebp + 0x18u), 0x001F12BE);  // 001F12BB call [ebp+0x18]
    c.eax = 0u - c.eax;  // 001F12BE neg eax
    c.eax = (c.eax != 0u) ? 0xFFFFFFFFu : 0u;  // 001F12C0 sbb eax, eax (the carry of 001F12BE neg eax)
    c.ecx = Pop(c);  // 001F12C2 pop ecx
    c.eax = ~c.eax;  // 001F12C3 not eax
    c.eax = c.eax & R32(c.ebp + 0xCu);  // 001F12C5 and eax, [ebp+0x0C]
    c.ecx = Pop(c);  // 001F12C8 pop ecx
    goto loc_001F12A8;  // 001F12C9 jmp 0x001F12A8
}

// CRT_wcslen: wcslen: the count of 16-bit characters before the terminator
void CRT_wcslen(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F1343 mov eax, [esp+0x04]
loc_001F1347:
    SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 001F1347 mov cx, word ptr [eax]
    c.eax = c.eax + 1u;  // 001F134A inc eax
    c.eax = c.eax + 1u;  // 001F134B inc eax
    if ((c.ecx & 0xFFFF) != 0) goto loc_001F1347;  // 001F134F jnz 0x001F1347
    c.eax = c.eax - R32(c.esp + 0x4u);  // 001F1351 sub eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 001F1355 sar eax, 0x01
    c.eax = c.eax - 1u;  // 001F1357 dec eax
    return Ret(c);  // 001F1358 ret
}

// CRT_SetUnwindRecord: the global unwind record at 0x8d1634: +8 ecx, +4 eax, +0xc ebp (ret 4)
void CRT_SetUnwindRecord(X86Context& c) {
    Push(c, c.ebx);  // 001F22E1 push ebx
    Push(c, c.ecx);  // 001F22E2 push ecx
    c.ebx = 0x8D1634u;  // 001F22E3 mov ebx, 0x8D1634
    goto loc_001F22F4;  // 001F22E8 jmp 0x001F22F4
loc_001F22F4:
    W32(c.ebx + 0x8u, c.ecx);  // 001F22F4 mov [ebx+0x08], ecx
    W32(c.ebx + 0x4u, c.eax);  // 001F22F7 mov [ebx+0x04], eax
    W32(c.ebx + 0xCu, c.ebp);  // 001F22FA mov [ebx+0x0C], ebp
    c.ecx = Pop(c);  // 001F22FD pop ecx
    c.ebx = Pop(c);  // 001F22FE pop ebx
    return Ret(c, 0x4);  // 001F22FF ret 0x04
}

// CRT_VectorDestructor: the "eh vector destructor iterator": each of the count elements (size, from the end) destroyed with the destructor given (ecx the element), under the guarded frame 0x827a40 with its unwind handler (0x1f23e1) (ret 0x10)
void CRT_VectorDestructor(X86Context& c) {
    Push(c, 0xCu);  // 001F2399 push 0x0C
    Push(c, 0x827A40u);  // 001F239B push 0x827A40
    CallAt(c, 0x001F1924, 0x001F23A5);  // 001F23A0 call 0x001F1924
    W32(c.ebp - 0x1Cu, R32(c.ebp - 0x1Cu) & 0x0u);  // 001F23A5 and dword ptr [ebp-0x1C], 0x00
    c.esi = R32(c.ebp + 0xCu);  // 001F23A9 mov esi, [ebp+0x0C]
    c.eax = c.esi;  // 001F23AC mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 001F23AE imul eax, [ebp+0x10]
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + c.eax);  // 001F23B2 add [ebp+0x08], eax
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F23B5 and dword ptr [ebp-0x04], 0x00
loc_001F23B9:
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001F23B9 dec [ebp+0x10]
    if (int32_t(R32(c.ebp + 0x10u)) >= 0) {  // 001F23BC js 0x001F23C9
        W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) - c.esi);  // 001F23BE sub [ebp+0x08], esi
        c.ecx = R32(c.ebp + 0x8u);  // 001F23C1 mov ecx, [ebp+0x08]
        CallAt(c, R32(c.ebp + 0x14u), 0x001F23C7);  // 001F23C4 call [ebp+0x14]
        goto loc_001F23B9;  // 001F23C7 jmp 0x001F23B9
    }
    W32(c.ebp - 0x1Cu, 0x1u);  // 001F23C9 mov dword ptr [ebp-0x1C], 0x01
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001F23D0 or dword ptr [ebp-0x04], 0xFFFFFFFF
    CallAt(c, 0x001F23E1, 0x001F23D9);  // 001F23D4 call 0x001F23E1
    CallAt(c, 0x001F195F, 0x001F23DE);  // 001F23D9 call 0x001F195F
    return Ret(c, 0x10);  // 001F23DE ret 0x10
}

// CRT_VectorDestructorUnwind: the destructor iterator's unwind: when it did not finish (frame -0x1c is 0), the rest destroyed through 0x1f233b
void CRT_VectorDestructorUnwind(X86Context& c) {
    if (R32(c.ebp - 0x1Cu) == 0x0u) {  // 001F23E5 jnz 0x001F23F8
        Push(c, R32(c.ebp + 0x14u));  // 001F23E7 push [ebp+0x14]
        Push(c, R32(c.ebp + 0x10u));  // 001F23EA push [ebp+0x10]
        Push(c, R32(c.ebp + 0xCu));  // 001F23ED push [ebp+0x0C]
        Push(c, R32(c.ebp + 0x8u));  // 001F23F0 push [ebp+0x08]
        CallAt(c, 0x001F233B, 0x001F23F8);  // 001F23F3 call 0x001F233B
    }
    return Ret(c);  // 001F23F8 ret
}

// CRT_wcsstr: wcsstr: the first place the second 16-bit string occurs in the first, the first itself for an empty second, or 0
void CRT_wcsstr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 001F248F mov ecx, [esp+0x08]
    ua = uint32_t(R16(c.ecx)); ub = 0x0u;
    c.eax = R32(c.esp + 0x4u);  // 001F2497 mov eax, [esp+0x04]
    Push(c, c.edi);  // 001F249B push edi
    c.edi = c.eax;  // 001F249C mov edi, eax
    if (ua == ub) goto loc_001F24E7;  // 001F249E jz 0x001F24E7
    c.edx = 0u;  // 001F24A0 xor edx, edx
    SetLow16(c.edx, uint32_t(R16(c.eax)));  // 001F24A2 mov dx, word ptr [eax]
    ua = (c.edx & 0xFFFF);
    Push(c, c.ebx);  // 001F24A8 push ebx
    if (ua == 0) goto loc_001F24E4;  // 001F24A9 jz 0x001F24E4
    c.eax = c.eax - c.ecx;  // 001F24AB sub eax, ecx
loc_001F24AD:
    ua = (c.edx & 0xFFFF);
    c.ecx = R32(c.esp + 0x10u);  // 001F24B0 mov ecx, [esp+0x10]
    if (ua == 0) goto loc_001F24D2;  // 001F24B4 jz 0x001F24D2
loc_001F24B6:
    SetLow16(c.edx, uint32_t(R16(c.ecx)));  // 001F24B6 mov dx, word ptr [ecx]
    if ((c.edx & 0xFFFF) == 0) goto loc_001F24E9;  // 001F24BC jz 0x001F24E9
    c.ebx = uint32_t(R16(c.eax + c.ecx * 1));  // 001F24BE movzx ebx, word ptr [eax+ecx*1]
    c.edx = (c.edx & 0xFFFF);  // 001F24C2 movzx edx, dx
    ua = c.ebx; ub = c.edx;
    c.ebx = c.ebx - c.edx;  // 001F24C5 sub ebx, edx
    if (ua != ub) goto loc_001F24D2;  // 001F24C7 jnz 0x001F24D2
    c.ecx = c.ecx + 1u;  // 001F24C9 inc ecx
    c.ecx = c.ecx + 1u;  // 001F24CA inc ecx
    if (uint32_t(R16(c.eax + c.ecx * 1)) != 0x0u) goto loc_001F24B6;  // 001F24D0 jnz 0x001F24B6
loc_001F24D2:
    if (uint32_t(R16(c.ecx)) == 0x0u) goto loc_001F24E9;  // 001F24D6 jz 0x001F24E9
    c.edi = c.edi + 1u;  // 001F24D8 inc edi
    c.edi = c.edi + 1u;  // 001F24D9 inc edi
    SetLow16(c.edx, uint32_t(R16(c.edi)));  // 001F24DA mov dx, word ptr [edi]
    c.eax = c.eax + 1u;  // 001F24DD inc eax
    c.eax = c.eax + 1u;  // 001F24DE inc eax
    if ((c.edx & 0xFFFF) != 0) goto loc_001F24AD;  // 001F24E2 jnz 0x001F24AD
loc_001F24E4:
    c.eax = 0u;  // 001F24E4 xor eax, eax
loc_001F24E6:
    c.ebx = Pop(c);  // 001F24E6 pop ebx
loc_001F24E7:
    c.edi = Pop(c);  // 001F24E7 pop edi
    return Ret(c);  // 001F24E8 ret
loc_001F24E9:
    c.eax = c.edi;  // 001F24E9 mov eax, edi
    goto loc_001F24E6;  // 001F24EB jmp 0x001F24E6
}

// CRT_VectorConstructor: the "eh vector constructor iterator": the count elements constructed in turn with the constructor given (ecx the element), under the guarded frame 0x827a60 with its unwind handler (0x1f28e7) (ret 0x14)
void CRT_VectorConstructor(X86Context& c) {
    Push(c, 0x10u);  // 001F289D push 0x10
    Push(c, 0x827A60u);  // 001F289F push 0x827A60
    CallAt(c, 0x001F1924, 0x001F28A9);  // 001F28A4 call 0x001F1924
    c.eax = 0u;  // 001F28A9 xor eax, eax
    W32(c.ebp - 0x20u, c.eax);  // 001F28AB mov [ebp-0x20], eax
    W32(c.ebp - 0x4u, c.eax);  // 001F28AE mov [ebp-0x04], eax
    W32(c.ebp - 0x1Cu, c.eax);  // 001F28B1 mov [ebp-0x1C], eax
loc_001F28B4:
    c.eax = R32(c.ebp - 0x1Cu);  // 001F28B4 mov eax, [ebp-0x1C]
    if (int32_t(c.eax) < int32_t(R32(c.ebp + 0x10u))) {  // 001F28BA jnl 0x001F28CF
        c.esi = R32(c.ebp + 0x8u);  // 001F28BC mov esi, [ebp+0x08]
        c.ecx = c.esi;  // 001F28BF mov ecx, esi
        CallAt(c, R32(c.ebp + 0x14u), 0x001F28C4);  // 001F28C1 call [ebp+0x14]
        c.esi = c.esi + R32(c.ebp + 0xCu);  // 001F28C4 add esi, [ebp+0x0C]
        W32(c.ebp + 0x8u, c.esi);  // 001F28C7 mov [ebp+0x08], esi
        W32(c.ebp - 0x1Cu, R32(c.ebp - 0x1Cu) + 1u);  // 001F28CA inc [ebp-0x1C]
        goto loc_001F28B4;  // 001F28CD jmp 0x001F28B4
    }
    W32(c.ebp - 0x20u, 0x1u);  // 001F28CF mov dword ptr [ebp-0x20], 0x01
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001F28D6 or dword ptr [ebp-0x04], 0xFFFFFFFF
    CallAt(c, 0x001F28E7, 0x001F28DF);  // 001F28DA call 0x001F28E7
    CallAt(c, 0x001F195F, 0x001F28E4);  // 001F28DF call 0x001F195F
    return Ret(c, 0x14);  // 001F28E4 ret 0x14
}

// CRT_VectorConstructorUnwind: the constructor iterator's unwind: when it did not finish (frame -0x20 is 0), the elements made so far destroyed through 0x1f233b
void CRT_VectorConstructorUnwind(X86Context& c) {
    if (R32(c.ebp - 0x20u) == 0x0u) {  // 001F28EB jnz 0x001F28FE
        Push(c, R32(c.ebp + 0x18u));  // 001F28ED push [ebp+0x18]
        Push(c, R32(c.ebp - 0x1Cu));  // 001F28F0 push [ebp-0x1C]
        Push(c, R32(c.ebp + 0xCu));  // 001F28F3 push [ebp+0x0C]
        Push(c, R32(c.ebp + 0x8u));  // 001F28F6 push [ebp+0x08]
        CallAt(c, 0x001F233B, 0x001F28FE);  // 001F28F9 call 0x001F233B
    }
    return Ret(c);  // 001F28FE ret
}

// CRT_isspace: isspace for a character up to 0xff: bit 8 of its entry (through 0x1f3306 under a multi-byte locale, else the table at 0x8d1650); 0 above 0xff
void CRT_isspace(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F327D mov eax, [esp+0x04]
    if (c.eax > 0xFFu) {  // 001F3286 jbe 0x001F328B
        c.eax = 0u;  // 001F3288 xor eax, eax
        return Ret(c);  // 001F328A ret
    }
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001F3292 jle 0x001F329F
        Push(c, 0x8u);  // 001F3294 push 0x08
        Push(c, c.eax);  // 001F3296 push eax
        CallAt(c, 0x001F3306, 0x001F329C);  // 001F3297 call 0x001F3306
        c.ecx = Pop(c);  // 001F329C pop ecx
        c.ecx = Pop(c);  // 001F329D pop ecx
        return Ret(c);  // 001F329E ret
    }
    c.ecx = R32(0x8D1650u);  // 001F329F mov ecx, [0x008D1650]
    c.eax = uint32_t(R8(c.ecx + c.eax * 2));  // 001F32A5 movzx eax, byte ptr [ecx+eax*2]
    c.eax = c.eax & 0x8u;  // 001F32A9 and eax, 0x08
    return Ret(c);  // 001F32AC ret
}

// CRT_StrToDoubleRecord: the CRT's string to double record: the string converted to 12 bytes (0x1f87f6) and to a double (0x1f8770), the result record's flags set for overflow, underflow and the end of the digits
void CRT_StrToDoubleRecord(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F3553 push ebp
    c.ebp = c.esp;  // 001F3554 mov ebp, esp
    c.esp = c.esp - 0x18u;  // 001F3556 sub esp, 0x18
    Push(c, c.ebx);  // 001F3559 push ebx
    Push(c, c.esi);  // 001F355A push esi
    Push(c, c.edi);  // 001F355B push edi
    c.esi = 0u;  // 001F355C xor esi, esi
    Push(c, c.esi);  // 001F355E push esi
    Push(c, c.esi);  // 001F355F push esi
    Push(c, c.esi);  // 001F3560 push esi
    Push(c, c.esi);  // 001F3561 push esi
    Push(c, R32(c.ebp + 0xCu));  // 001F3562 push [ebp+0x0C]
    c.eax = c.ebp - 0x4u;  // 001F3565 lea eax, [ebp-0x04]
    Push(c, c.eax);  // 001F3568 push eax
    c.eax = c.ebp - 0x18u;  // 001F3569 lea eax, [ebp-0x18]
    Push(c, c.eax);  // 001F356C push eax
    c.edi = 0u;  // 001F356D xor edi, edi
    CallAt(c, 0x001F87F6, 0x001F3574);  // 001F356F call 0x001F87F6
    c.ebx = c.eax;  // 001F3574 mov ebx, eax
    c.esp = c.esp + 0x1Cu;  // 001F3576 add esp, 0x1C
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 001F357C jz 0x001F358B
        c.edi = 0x200u;  // 001F357E mov edi, 0x200
        W32(c.ebp - 0xCu, c.esi);  // 001F3583 mov [ebp-0x0C], esi
        W32(c.ebp - 0x8u, c.esi);  // 001F3586 mov [ebp-0x08], esi
        goto loc_001F35B9;  // 001F3589 jmp 0x001F35B9
    }
    c.eax = c.ebp - 0xCu;  // 001F358B lea eax, [ebp-0x0C]
    Push(c, c.eax);  // 001F358E push eax
    c.eax = c.ebp - 0x18u;  // 001F358F lea eax, [ebp-0x18]
    Push(c, c.eax);  // 001F3592 push eax
    CallAt(c, 0x001F8770, 0x001F3598);  // 001F3593 call 0x001F8770
    ua = (c.ebx & 0xFF); ub = 0x2u;
    c.ecx = Pop(c);  // 001F359B pop ecx
    c.ecx = Pop(c);  // 001F359C pop ecx
    if ((ua & ub) == 0) {  // 001F359D jnz 0x001F35A4
        if (c.eax != 0x1u) goto loc_001F35A9;  // 001F35A2 jnz 0x001F35A9
    }
    c.edi = 0x80u;  // 001F35A4 mov edi, 0x80
loc_001F35A9:
    if (((c.ebx & 0xFF) & 0x1u) == 0) {  // 001F35AC jnz 0x001F35B3
        if (c.eax != 0x2u) goto loc_001F35B9;  // 001F35B1 jnz 0x001F35B9
    }
    c.edi = c.edi | 0x100u;  // 001F35B3 or edi, 0x100
loc_001F35B9:
    c.eax = R32(c.ebp + 0x8u);  // 001F35B9 mov eax, [ebp+0x08]
    c.ecx = R32(c.ebp - 0x4u);  // 001F35BC mov ecx, [ebp-0x04]
    c.ecx = c.ecx - R32(c.ebp + 0xCu);  // 001F35BF sub ecx, [ebp+0x0C]
    W32(c.eax, c.edi);  // 001F35C2 mov [eax], edi
    W32(c.eax + 0x4u, c.ecx);  // 001F35C4 mov [eax+0x04], ecx
    c.ecx = R32(c.ebp - 0xCu);  // 001F35C7 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001F35CA pop edi
    W32(c.eax + 0x10u, c.ecx);  // 001F35CB mov [eax+0x10], ecx
    c.ecx = R32(c.ebp - 0x8u);  // 001F35CE mov ecx, [ebp-0x08]
    c.esi = Pop(c);  // 001F35D1 pop esi
    W32(c.eax + 0x14u, c.ecx);  // 001F35D2 mov [eax+0x14], ecx
    c.ebx = Pop(c);  // 001F35D5 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F35D6 leave
    return Ret(c);  // 001F35D7 ret
}

// CRT_DefaultFpControl: _controlfp(0x10000, 0x30000) through 0x1f0a40
void CRT_DefaultFpControl(X86Context& c) {
    Push(c, 0x30000u);  // 001F5D41 push 0x30000
    Push(c, 0x10000u);  // 001F5D46 push 0x10000
    CallAt(c, 0x001F0A40, 0x001F5D50);  // 001F5D4B call 0x001F0A40
    c.ecx = Pop(c);  // 001F5D50 pop ecx
    c.ecx = Pop(c);  // 001F5D51 pop ecx
    return Ret(c);  // 001F5D52 ret
}

// CRT_ShiftStringRight: the string at ecx moved right by esi bytes (0x1ef0c0, its terminator too) when esi is not 0
void CRT_ShiftStringRight(X86Context& c) {
    if (c.esi == 0) goto loc_001F66BB;  // 001F669B jz 0x001F66BB
    c.eax = c.ecx;  // 001F669D mov eax, ecx
    Push(c, c.edi);  // 001F669F push edi
    c.edi = c.eax + 0x1u;  // 001F66A0 lea edi, [eax+0x01]
loc_001F66A3:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 001F66A3 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 001F66A5 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_001F66A3;  // 001F66A8 jnz 0x001F66A3
    c.eax = c.eax - c.edi;  // 001F66AA sub eax, edi
    c.eax = c.eax + 1u;  // 001F66AC inc eax
    Push(c, c.eax);  // 001F66AD push eax
    Push(c, c.ecx);  // 001F66AE push ecx
    c.ecx = c.ecx + c.esi;  // 001F66AF add ecx, esi
    Push(c, c.ecx);  // 001F66B1 push ecx
    CallAt(c, 0x001EF0C0, 0x001F66B7);  // 001F66B2 call 0x001EF0C0
    c.esp = c.esp + 0xCu;  // 001F66B7 add esp, 0x0C
    c.edi = Pop(c);  // 001F66BA pop edi
loc_001F66BB:
    return Ret(c);  // 001F66BB ret
}

// CRT_cftoe_Format: the digits of a decimal record (eax) written out with an exponent: sign, first digit, the decimal point when there are more, and 'e' with the exponent's sign and three digits
void CRT_cftoe_Format(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F67C3 push ebp
    c.ebp = c.esp;  // 001F67C4 mov ebp, esp
    Push(c, c.ebx);  // 001F67C6 push ebx
    Push(c, c.esi);  // 001F67C7 push esi
    Push(c, c.edi);  // 001F67C8 push edi
    c.edi = c.eax;  // 001F67C9 mov edi, eax
    c.eax = R32(c.edi + 0x4u);  // 001F67CB mov eax, [edi+0x04]
    c.eax = c.eax - 1u;  // 001F67CE dec eax
    if (uint32_t(R8(c.ebp + 0x10u)) == 0x0u) goto loc_001F67F0;  // 001F67D3 jz 0x001F67F0
    if (c.eax != R32(c.ebp + 0xCu)) goto loc_001F67F0;  // 001F67D8 jnz 0x001F67F0
    c.ecx = 0u;  // 001F67DA xor ecx, ecx
    SetLow8(c.ecx, (R32(c.edi) == 0x2Du) ? 1u : 0u);  // 001F67DF setz cl
    c.ecx = c.ecx + c.eax;  // 001F67E2 add ecx, eax
    c.ecx = c.ecx + R32(c.ebp + 0x8u);  // 001F67E4 add ecx, [ebp+0x08]
    c.eax = c.ecx;  // 001F67E7 mov eax, ecx
    W8(c.eax, uint8_t(0x30u));  // 001F67E9 mov byte ptr [eax], 0x30
    W8(c.eax + 0x1u, uint8_t(0x0u));  // 001F67EC mov byte ptr [eax+0x01], 0x00
loc_001F67F0:
    ua = R32(c.edi); ub = 0x2Du;
    c.ebx = R32(c.ebp + 0x8u);  // 001F67F3 mov ebx, [ebp+0x08]
    if (ua == ub) {  // 001F67F6 jnz 0x001F67FC
        W8(c.ebx, uint8_t(0x2Du));  // 001F67F8 mov byte ptr [ebx], 0x2D
        c.ebx = c.ebx + 1u;  // 001F67FB inc ebx
    }
    c.eax = R32(c.edi + 0x4u);  // 001F67FC mov eax, [edi+0x04]
    c.esi = 0u;  // 001F67FF xor esi, esi
    c.esi = c.esi + 1u;  // 001F6801 inc esi
    if (int32_t(c.eax) <= 0) {  // 001F6804 jnle 0x001F6813
        c.ecx = c.ebx;  // 001F6806 mov ecx, ebx
        CallAt(c, 0x001F6699, 0x001F680D);  // 001F6808 call 0x001F6699
        W8(c.ebx, uint8_t(0x30u));  // 001F680D mov byte ptr [ebx], 0x30
        c.ebx = c.ebx + 1u;  // 001F6810 inc ebx
        goto loc_001F6815;  // 001F6811 jmp 0x001F6815
    }
    c.ebx = c.ebx + c.eax;  // 001F6813 add ebx, eax
loc_001F6815:
    if (int32_t(R32(c.ebp + 0xCu)) <= int32_t(0x0u)) goto loc_001F6862;  // 001F6819 jle 0x001F6862
    c.ecx = c.ebx;  // 001F681B mov ecx, ebx
    CallAt(c, 0x001F6699, 0x001F6822);  // 001F681D call 0x001F6699
    SetLow8(c.eax, uint32_t(R8(0x8D165Cu)));  // 001F6822 mov al, byte ptr [0x008D165C]
    W8(c.ebx, uint8_t((c.eax & 0xFF)));  // 001F6827 mov byte ptr [ebx], al
    c.edi = R32(c.edi + 0x4u);  // 001F6829 mov edi, [edi+0x04]
    c.ebx = c.ebx + 1u;  // 001F682C inc ebx
    if (int32_t(c.edi) >= 0) goto loc_001F6862;  // 001F682F jnl 0x001F6862
    c.edi = 0u - c.edi;  // 001F6831 neg edi
    if (uint32_t(R8(c.ebp + 0x10u)) == 0x0u) {  // 001F6837 jnz 0x001F683E
        if (int32_t(R32(c.ebp + 0xCu)) < int32_t(c.edi)) goto loc_001F6841;  // 001F683C jl 0x001F6841
    }
    W32(c.ebp + 0xCu, c.edi);  // 001F683E mov [ebp+0x0C], edi
loc_001F6841:
    c.esi = R32(c.ebp + 0xCu);  // 001F6841 mov esi, [ebp+0x0C]
    c.ecx = c.ebx;  // 001F6844 mov ecx, ebx
    CallAt(c, 0x001F6699, 0x001F684B);  // 001F6846 call 0x001F6699
    c.ecx = c.esi;  // 001F684B mov ecx, esi
    c.edx = c.ecx;  // 001F684D mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 001F684F shr ecx, 0x02
    c.eax = 0x30303030u;  // 001F6852 mov eax, 0x30303030
    c.edi = c.ebx;  // 001F6857 mov edi, ebx
    x86_rep_stos(c, kernel::g_base, 4);  // 001F6859 rep stosd
    c.ecx = c.edx;  // 001F685B mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 001F685D and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 001F6860 rep stosb
loc_001F6862:
    c.eax = R32(c.ebp + 0x8u);  // 001F6862 mov eax, [ebp+0x08]
    c.edi = Pop(c);  // 001F6865 pop edi
    c.esi = Pop(c);  // 001F6866 pop esi
    c.ebx = Pop(c);  // 001F6867 pop ebx
    c.ebp = Pop(c);  // 001F6868 pop ebp
    return Ret(c);  // 001F6869 ret
}

// CRT_cftoe_Prepare: the double in the argument converted to its decimal record (0x1f95f9) and its digits (0x1f94c0), then formatted with exponent by 0x1f67c3
void CRT_cftoe_Prepare(X86Context& c) {
    Push(c, c.ebp);  // 001F686A push ebp
    c.ebp = c.esp;  // 001F686B mov ebp, esp
    c.esp = c.esp - 0x28u;  // 001F686D sub esp, 0x28
    Push(c, c.esi);  // 001F6870 push esi
    c.eax = c.ebp - 0x28u;  // 001F6871 lea eax, [ebp-0x28]
    Push(c, c.eax);  // 001F6874 push eax
    c.eax = c.ebp - 0x10u;  // 001F6875 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F6878 push eax
    c.eax = R32(c.ebp + 0x8u);  // 001F6879 mov eax, [ebp+0x08]
    Push(c, R32(c.eax + 0x4u));  // 001F687C push [eax+0x04]
    Push(c, R32(c.eax));  // 001F687F push [eax]
    CallAt(c, 0x001F95F9, 0x001F6886);  // 001F6881 call 0x001F95F9
    c.esi = R32(c.ebp + 0x10u);  // 001F6886 mov esi, [ebp+0x10]
    c.eax = c.ebp - 0x10u;  // 001F6889 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F688C push eax
    c.eax = R32(c.ebp - 0xCu);  // 001F688D mov eax, [ebp-0x0C]
    c.eax = c.eax + c.esi;  // 001F6890 add eax, esi
    Push(c, c.eax);  // 001F6892 push eax
    c.eax = 0u;  // 001F6893 xor eax, eax
    SetLow8(c.eax, (R32(c.ebp - 0x10u) == 0x2Du) ? 1u : 0u);  // 001F6899 setz al
    c.eax = c.eax + R32(c.ebp + 0xCu);  // 001F689C add eax, [ebp+0x0C]
    Push(c, c.eax);  // 001F689F push eax
    CallAt(c, 0x001F94C0, 0x001F68A5);  // 001F68A0 call 0x001F94C0
    Push(c, 0x0u);  // 001F68A5 push 0x00
    Push(c, c.esi);  // 001F68A7 push esi
    Push(c, R32(c.ebp + 0xCu));  // 001F68A8 push [ebp+0x0C]
    c.eax = c.ebp - 0x10u;  // 001F68AB lea eax, [ebp-0x10]
    CallAt(c, 0x001F67C3, 0x001F68B3);  // 001F68AE call 0x001F67C3
    c.eax = R32(c.ebp + 0xCu);  // 001F68B3 mov eax, [ebp+0x0C]
    c.esp = c.esp + 0x28u;  // 001F68B6 add esp, 0x28
    c.esi = Pop(c);  // 001F68B9 pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F68BA leave
    return Ret(c);  // 001F68BB ret
}

// CRT_CallTypeDestructor: under the guarded frame 0x828260: the object's destructor from its type record (+0x1c, +4) called through 0x1f1e67 with the object (+0x18) when there is one
void CRT_CallTypeDestructor(X86Context& c) {
    Push(c, 0x8u);  // 001F76B2 push 0x08
    Push(c, 0x828260u);  // 001F76B4 push 0x828260
    CallAt(c, 0x001F1924, 0x001F76BE);  // 001F76B9 call 0x001F1924
    c.eax = R32(c.ebp + 0x8u);  // 001F76BE mov eax, [ebp+0x08]
    if (c.eax == 0) goto loc_001F76E0;  // 001F76C3 jz 0x001F76E0
    c.ecx = R32(c.eax + 0x1Cu);  // 001F76C5 mov ecx, [eax+0x1C]
    c.ecx = R32(c.ecx + 0x4u);  // 001F76C8 mov ecx, [ecx+0x04]
    if (c.ecx == 0) goto loc_001F76E0;  // 001F76CD jz 0x001F76E0
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F76CF and dword ptr [ebp-0x04], 0x00
    Push(c, c.ecx);  // 001F76D3 push ecx
    Push(c, R32(c.eax + 0x18u));  // 001F76D4 push [eax+0x18]
    CallAt(c, 0x001F1E67, 0x001F76DC);  // 001F76D7 call 0x001F1E67
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001F76DC or dword ptr [ebp-0x04], 0xFFFFFFFF
loc_001F76E0:
    CallAt(c, 0x001F195F, 0x001F76E5);  // 001F76E0 call 0x001F195F
    return Ret(c);  // 001F76E5 ret
}

// CRT_ClearCodePage: the CRT's code page tables cleared (0x101 bytes at 0x98f680, 0x18 at 0x98f7a0, and 0x98f784, 0x98f678, 0x98f670)
void CRT_ClearCodePage(X86Context& c) {
    Push(c, c.edi);  // 001F817D push edi
    Push(c, 0x40u);  // 001F817E push 0x40
    c.ecx = Pop(c);  // 001F8180 pop ecx
    c.eax = 0u;  // 001F8181 xor eax, eax
    c.edi = 0x98F680u;  // 001F8183 mov edi, 0x98F680
    x86_rep_stos(c, kernel::g_base, 4);  // 001F8188 rep stosd
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = (uint8_t)c.eax; c.edi += d; }  // 001F818A stosb
    c.eax = 0u;  // 001F818B xor eax, eax
    Push(c, 0x6u);  // 001F818D push 0x06
    c.ecx = Pop(c);  // 001F818F pop ecx
    c.edi = 0x98F7A0u;  // 001F8190 mov edi, 0x98F7A0
    x86_rep_stos(c, kernel::g_base, 4);  // 001F8195 rep stosd
    W32(0x98F784u, c.eax);  // 001F8197 mov [0x0098F784], eax
    W32(0x98F678u, c.eax);  // 001F819C mov [0x0098F678], eax
    W32(0x98F670u, c.eax);  // 001F81A1 mov [0x0098F670], eax
    c.edi = Pop(c);  // 001F81A6 pop edi
    return Ret(c);  // 001F81A7 ret
}

// CRT_SetCodePage: the CRT's multi-byte code page set: the entry for the code page given in the table at 0x8d1b60 (0x3c bytes each) copied into the ranges at 0x98f680, or the tables cleared (0x1f817d) for code page 0 or an unknown one
void CRT_SetCodePage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F81A8 push ebp
    c.ebp = c.esp;  // 001F81A9 mov ebp, esp
    Push(c, c.ecx);  // 001F81AB push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 001F81AC mov ecx, [ebp+0x08]
    if (c.ecx == 0) goto loc_001F81D7;  // 001F81B1 jz 0x001F81D7
    c.edx = 0u;  // 001F81B3 xor edx, edx
    c.eax = 0u;  // 001F81B5 xor eax, eax
loc_001F81B7:
    if (R32(c.eax + 0x8D1B60u) == c.ecx) goto loc_001F81E0;  // 001F81BD jz 0x001F81E0
    c.eax = c.eax + 0x3Cu;  // 001F81BF add eax, 0x3C
    c.edx = c.edx + 1u;  // 001F81C2 inc edx
    if (c.eax < 0x12Cu) goto loc_001F81B7;  // 001F81C8 jb 0x001F81B7
    if (R32(0x926D38u) == 0x0u) goto loc_001F82B2;  // 001F81D1 jz 0x001F82B2
loc_001F81D7:
    CallAt(c, 0x001F817D, 0x001F81DC);  // 001F81D7 call 0x001F817D
    c.eax = 0u;  // 001F81DC xor eax, eax
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F81DE leave
    return Ret(c);  // 001F81DF ret
loc_001F81E0:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F81E0 and dword ptr [ebp-0x04], 0x00
    Push(c, c.ebx);  // 001F81E4 push ebx
    Push(c, c.esi);  // 001F81E5 push esi
    Push(c, c.edi);  // 001F81E6 push edi
    Push(c, 0x40u);  // 001F81E7 push 0x40
    c.eax = 0u;  // 001F81E9 xor eax, eax
    c.ecx = Pop(c);  // 001F81EB pop ecx
    c.edi = 0x98F680u;  // 001F81EC mov edi, 0x98F680
    x86_rep_stos(c, kernel::g_base, 4);  // 001F81F1 rep stosd
    c.ecx = c.edx;  // 001F81F3 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3Cu));  // 001F81F5 imul ecx, ecx, 0x3C
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = (uint8_t)c.eax; c.edi += d; }  // 001F81F8 stosb
    c.edi = c.ecx + 0x8D1B7Cu;  // 001F81F9 lea edi, [ecx+0x8D1B7C]
loc_001F81FF:
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 001F81FF mov al, byte ptr [edi]
    c.ebx = c.edi;  // 001F8201 mov ebx, edi
    goto loc_001F822E;  // 001F8203 jmp 0x001F822E
loc_001F8205:
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x1u)));  // 001F8205 mov dl, byte ptr [ebx+0x01]
    if ((c.edx & 0xFF) == 0) goto loc_001F8232;  // 001F820A jz 0x001F8232
    c.eax = (c.eax & 0xFF);  // 001F820C movzx eax, al
    c.esi = (c.edx & 0xFF);  // 001F820F movzx esi, dl
    if (c.eax > c.esi) goto loc_001F822A;  // 001F8214 jnbe 0x001F822A
    c.edx = R32(c.ebp - 0x4u);  // 001F8216 mov edx, [ebp-0x04]
    SetLow8(c.edx, uint32_t(R8(c.edx + 0x8D1B58u)));  // 001F8219 mov dl, byte ptr [edx+0x8D1B58]
loc_001F821F:
    W8(c.eax + 0x98F681u, uint8_t(uint32_t(R8(c.eax + 0x98F681u)) | (c.edx & 0xFF)));  // 001F821F or byte ptr [eax+0x98F681], dl
    c.eax = c.eax + 1u;  // 001F8225 inc eax
    if (c.eax <= c.esi) goto loc_001F821F;  // 001F8228 jbe 0x001F821F
loc_001F822A:
    c.ebx = c.ebx + 1u;  // 001F822A inc ebx
    c.ebx = c.ebx + 1u;  // 001F822B inc ebx
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 001F822C mov al, byte ptr [ebx]
loc_001F822E:
    if ((c.eax & 0xFF) != 0) goto loc_001F8205;  // 001F8230 jnz 0x001F8205
loc_001F8232:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 1u);  // 001F8232 inc [ebp-0x04]
    c.edi = c.edi + 0x8u;  // 001F8235 add edi, 0x08
    if (R32(c.ebp - 0x4u) < 0x4u) goto loc_001F81FF;  // 001F823C jb 0x001F81FF
    c.eax = R32(c.ebp + 0x8u);  // 001F823E mov eax, [ebp+0x08]
    W32(0x98F784u, c.eax);  // 001F8241 mov [0x0098F784], eax
    ua = c.eax; ub = 0x3A4u;
    c.eax = c.eax - 0x3A4u;  // 001F8246 sub eax, 0x3A4
    W32(0x98F678u, 0x1u);  // 001F824B mov dword ptr [0x0098F678], 0x01
    if (ua != ub) {  // 001F8255 jz 0x001F8291
        ua = c.eax; ub = 0x4u;
        c.eax = c.eax - 0x4u;  // 001F8257 sub eax, 0x04
        if (ua != ub) {  // 001F825A jz 0x001F8285
            ua = c.eax; ub = 0xDu;
            c.eax = c.eax - 0xDu;  // 001F825C sub eax, 0x0D
            if (ua != ub) {  // 001F825F jz 0x001F8279
                c.eax = c.eax - 1u;  // 001F8261 dec eax
                if (c.eax != 0) {  // 001F8262 jz 0x001F826D
                    W32(0x98F670u, R32(0x98F670u) & 0x0u);  // 001F8264 and dword ptr [0x0098F670], 0x00
                    goto loc_001F829B;  // 001F826B jmp 0x001F829B
                }
                W32(0x98F670u, 0x404u);  // 001F826D mov dword ptr [0x0098F670], 0x404
                goto loc_001F829B;  // 001F8277 jmp 0x001F829B
            }
            W32(0x98F670u, 0x412u);  // 001F8279 mov dword ptr [0x0098F670], 0x412
            goto loc_001F829B;  // 001F8283 jmp 0x001F829B
        }
        W32(0x98F670u, 0x804u);  // 001F8285 mov dword ptr [0x0098F670], 0x804
        goto loc_001F829B;  // 001F828F jmp 0x001F829B
    }
    W32(0x98F670u, 0x411u);  // 001F8291 mov dword ptr [0x0098F670], 0x411
loc_001F829B:
    Push(c, 0x6u);  // 001F829B push 0x06
    c.esi = c.ecx + 0x8D1B64u;  // 001F829D lea esi, [ecx+0x8D1B64]
    c.ecx = Pop(c);  // 001F82A3 pop ecx
    c.edi = 0x98F7A0u;  // 001F82A4 mov edi, 0x98F7A0
    x86_rep_movs(c, kernel::g_base, 4);  // 001F82A9 rep movsd
    c.edi = Pop(c);  // 001F82AB pop edi
    c.esi = Pop(c);  // 001F82AC pop esi
    c.eax = 0u;  // 001F82AD xor eax, eax
    c.ebx = Pop(c);  // 001F82AF pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F82B0 leave
    return Ret(c);  // 001F82B1 ret
loc_001F82B2:
    c.eax = c.eax | 0xFFFFFFFFu;  // 001F82B2 or eax, 0xFFFFFFFF
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F82B5 leave
    return Ret(c);  // 001F82B6 ret
}

// CRT_IsMantissaZeroFrom: whether the 96-bit mantissa (first argument) has no bit set from the bit given down (its word's low bits and the words after): 1 or 0
void CRT_IsMantissaZeroFrom(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F8478 mov eax, [esp+0x08]
    Push(c, 0x20u);  // 001F847C push 0x20
    c.ecx = Pop(c);  // 001F847E pop ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001F847F cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1F8480, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1F8480, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1F8480, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001F8480 idiv ecx
    Push(c, 0x1Fu);  // 001F8482 push 0x1F
    c.ecx = Pop(c);  // 001F8484 pop ecx
    c.ecx = c.ecx - c.edx;  // 001F8485 sub ecx, edx
    c.edx = c.edx | 0xFFFFFFFFu;  // 001F8487 or edx, 0xFFFFFFFF
    c.edx = c.edx << (c.ecx & 31);  // 001F848A shl edx, cl
    c.ecx = R32(c.esp + 0x4u);  // 001F848C mov ecx, [esp+0x04]
    c.edx = ~c.edx;  // 001F8490 not edx
    if ((R32(c.ecx + c.eax * 4) & c.edx) == 0) goto loc_001F84A0;  // 001F8495 jz 0x001F84A0
loc_001F8497:
    c.eax = 0u;  // 001F8497 xor eax, eax
    return Ret(c);  // 001F8499 ret
loc_001F849A:
    if (R32(c.ecx + c.eax * 4) != 0x0u) goto loc_001F8497;  // 001F849E jnz 0x001F8497
loc_001F84A0:
    c.eax = c.eax + 1u;  // 001F84A0 inc eax
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_001F849A;  // 001F84A4 jl 0x001F849A
    c.eax = 0u;  // 001F84A6 xor eax, eax
    c.eax = c.eax + 1u;  // 001F84A8 inc eax
    return Ret(c);  // 001F84A9 ret
}

// CRT_RoundMantissa: the 96-bit mantissa rounded up at the bit given when that bit is set (0x1f9791 carries), the bits below cleared
void CRT_RoundMantissa(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F84AA mov eax, [esp+0x08]
    Push(c, c.esi);  // 001F84AE push esi
    Push(c, c.edi);  // 001F84AF push edi
    Push(c, 0x20u);  // 001F84B0 push 0x20
    c.ecx = Pop(c);  // 001F84B2 pop ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001F84B3 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1F84B4, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1F84B4, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1F84B4, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001F84B4 idiv ecx
    c.edi = R32(c.esp + 0xCu);  // 001F84B6 mov edi, [esp+0x0C]
    c.esi = c.eax;  // 001F84BA mov esi, eax
    c.eax = c.edi + c.esi * 4;  // 001F84BC lea eax, [edi+esi*4]
    Push(c, c.eax);  // 001F84BF push eax
    Push(c, 0x1Fu);  // 001F84C0 push 0x1F
    c.ecx = Pop(c);  // 001F84C2 pop ecx
    c.ecx = c.ecx - c.edx;  // 001F84C3 sub ecx, edx
    c.edx = 0u;  // 001F84C5 xor edx, edx
    c.edx = c.edx + 1u;  // 001F84C7 inc edx
    c.edx = c.edx << (c.ecx & 31);  // 001F84C8 shl edx, cl
    Push(c, c.edx);  // 001F84CA push edx
    Push(c, R32(c.eax));  // 001F84CB push [eax]
    CallAt(c, 0x001F9791, 0x001F84D2);  // 001F84CD call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F84D2 add esp, 0x0C
    c.esi = c.esi - 1u;  // 001F84D5 dec esi
    if (int32_t(c.esi) < 0) goto loc_001F84F4;  // 001F84D6 js 0x001F84F4
    c.edi = c.edi + c.esi * 4;  // 001F84D8 lea edi, [edi+esi*4]
loc_001F84DB:
    if (c.eax == 0) goto loc_001F84F4;  // 001F84DD jz 0x001F84F4
    Push(c, c.edi);  // 001F84DF push edi
    Push(c, 0x1u);  // 001F84E0 push 0x01
    Push(c, R32(c.edi));  // 001F84E2 push [edi]
    CallAt(c, 0x001F9791, 0x001F84E9);  // 001F84E4 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F84E9 add esp, 0x0C
    c.esi = c.esi - 1u;  // 001F84EC dec esi
    c.edi = c.edi - 0x4u;  // 001F84ED sub edi, 0x04
    if (int32_t(c.esi) >= 0) goto loc_001F84DB;  // 001F84F2 jnl 0x001F84DB
loc_001F84F4:
    c.edi = Pop(c);  // 001F84F4 pop edi
    c.esi = Pop(c);  // 001F84F5 pop esi
    return Ret(c);  // 001F84F6 ret
}

// CRT_RoundMantissaTo: the 96-bit mantissa rounded at the precision given (0x1f8478, 0x1f84aa) and the bits below cleared; 1 when the rounding carried out of the top
void CRT_RoundMantissaTo(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 001F84F7 push ebp
    c.ebp = c.esp;  // 001F84F8 mov ebp, esp
    Push(c, c.ecx);  // 001F84FA push ecx
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F84FB and dword ptr [ebp-0x04], 0x00
    Push(c, c.ebx);  // 001F84FF push ebx
    Push(c, c.esi);  // 001F8500 push esi
    Push(c, c.edi);  // 001F8501 push edi
    c.edi = R32(c.ebp + 0xCu);  // 001F8502 mov edi, [ebp+0x0C]
    c.edi = c.edi - 1u;  // 001F8505 dec edi
    Push(c, 0x20u);  // 001F8506 push 0x20
    c.eax = c.edi + 0x1u;  // 001F8508 lea eax, [edi+0x01]
    c.ecx = Pop(c);  // 001F850B pop ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001F850C cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1F850D, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1F850D, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1F850D, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001F850D idiv ecx
    Push(c, 0x1Fu);  // 001F850F push 0x1F
    c.esi = Pop(c);  // 001F8511 pop esi
    c.esi = c.esi - c.edx;  // 001F8512 sub esi, edx
    c.edx = 0u;  // 001F8514 xor edx, edx
    c.edx = c.edx + 1u;  // 001F8516 inc edx
    c.ecx = c.esi;  // 001F8517 mov ecx, esi
    c.edx = c.edx << (c.ecx & 31);  // 001F8519 shl edx, cl
    c.ebx = c.eax;  // 001F851B mov ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 001F851D mov eax, [ebp+0x08]
    if ((R32(c.eax + c.ebx * 4) & c.edx) != 0) {  // 001F8523 jz 0x001F8546
        c.ecx = c.edi + 0x1u;  // 001F8525 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 001F8528 push ecx
        Push(c, c.eax);  // 001F8529 push eax
        CallAt(c, 0x001F8478, 0x001F852F);  // 001F852A call 0x001F8478
        ua = c.eax;
        c.ecx = Pop(c);  // 001F8531 pop ecx
        c.ecx = Pop(c);  // 001F8532 pop ecx
        if (ua == 0) {  // 001F8533 jnz 0x001F8543
            Push(c, c.edi);  // 001F8535 push edi
            Push(c, R32(c.ebp + 0x8u));  // 001F8536 push [ebp+0x08]
            CallAt(c, 0x001F84AA, 0x001F853E);  // 001F8539 call 0x001F84AA
            c.ecx = Pop(c);  // 001F853E pop ecx
            c.ecx = Pop(c);  // 001F853F pop ecx
            W32(c.ebp - 0x4u, c.eax);  // 001F8540 mov [ebp-0x04], eax
        }
        c.eax = R32(c.ebp + 0x8u);  // 001F8543 mov eax, [ebp+0x08]
    }
    c.edx = c.edx | 0xFFFFFFFFu;  // 001F8546 or edx, 0xFFFFFFFF
    c.ecx = c.esi;  // 001F8549 mov ecx, esi
    c.edx = c.edx << (c.ecx & 31);  // 001F854B shl edx, cl
    Push(c, 0x3u);  // 001F854D push 0x03
    c.ecx = Pop(c);  // 001F854F pop ecx
    W32(c.eax + c.ebx * 4, R32(c.eax + c.ebx * 4) & c.edx);  // 001F8550 and [eax+ebx*4], edx
    c.ebx = c.ebx + 1u;  // 001F8553 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) {  // 001F8556 jnl 0x001F8561
        c.edi = c.eax + c.ebx * 4;  // 001F8558 lea edi, [eax+ebx*4]
        c.ecx = c.ecx - c.ebx;  // 001F855B sub ecx, ebx
        c.eax = 0u;  // 001F855D xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 001F855F rep stosd
    }
    c.eax = R32(c.ebp - 0x4u);  // 001F8561 mov eax, [ebp-0x04]
    c.edi = Pop(c);  // 001F8564 pop edi
    c.esi = Pop(c);  // 001F8565 pop esi
    c.ebx = Pop(c);  // 001F8566 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F8567 leave
    return Ret(c);  // 001F8568 ret
}

// CRT_CopyMantissa: the three words of the second argument copied to the first
void CRT_CopyMantissa(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F8569 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 001F856D mov ecx, [esp+0x04]
    Push(c, 0x3u);  // 001F8571 push 0x03
    c.edx = Pop(c);  // 001F8573 pop edx
    c.ecx = c.ecx - c.eax;  // 001F8574 sub ecx, eax
    Push(c, c.esi);  // 001F8576 push esi
loc_001F8577:
    c.esi = R32(c.eax);  // 001F8577 mov esi, [eax]
    W32(c.ecx + c.eax * 1, c.esi);  // 001F8579 mov [ecx+eax*1], esi
    c.eax = c.eax + 0x4u;  // 001F857C add eax, 0x04
    c.edx = c.edx - 1u;  // 001F857F dec edx
    if (c.edx != 0) goto loc_001F8577;  // 001F8580 jnz 0x001F8577
    c.esi = Pop(c);  // 001F8582 pop esi
    return Ret(c);  // 001F8583 ret
}

// CRT_IsMantissaZero: whether the three words of the argument are all 0: 1 or 0
void CRT_IsMantissaZero(X86Context& c) {
    c.eax = 0u;  // 001F8584 xor eax, eax
loc_001F8586:
    c.ecx = R32(c.esp + 0x4u);  // 001F8586 mov ecx, [esp+0x04]
    if (R32(c.ecx + c.eax * 4) == 0x0u) {  // 001F858E jnz 0x001F859A
        c.eax = c.eax + 1u;  // 001F8590 inc eax
        if (int32_t(c.eax) < int32_t(0x3u)) goto loc_001F8586;  // 001F8594 jl 0x001F8586
        c.eax = 0u;  // 001F8596 xor eax, eax
        c.eax = c.eax + 1u;  // 001F8598 inc eax
        return Ret(c);  // 001F8599 ret
    }
    c.eax = 0u;  // 001F859A xor eax, eax
    return Ret(c);  // 001F859C ret
}

// CRT_ShiftMantissaRight: the 96-bit mantissa shifted right by the count given, bits carried from word to word
void CRT_ShiftMantissaRight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F859D push ebp
    c.ebp = c.esp;  // 001F859E mov ebp, esp
    c.esp = c.esp - 0xCu;  // 001F85A0 sub esp, 0x0C
    c.eax = R32(c.ebp + 0xCu);  // 001F85A3 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 001F85A6 push ebx
    Push(c, c.esi);  // 001F85A7 push esi
    Push(c, c.edi);  // 001F85A8 push edi
    Push(c, 0x20u);  // 001F85A9 push 0x20
    c.esi = Pop(c);  // 001F85AB pop esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001F85AC cdq
    c.ecx = c.esi;  // 001F85AD mov ecx, esi
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1F85AF, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1F85AF, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1F85AF, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001F85AF idiv ecx
    c.ebx = R32(c.ebp + 0x8u);  // 001F85B1 mov ebx, [ebp+0x08]
    c.edi = c.edi | 0xFFFFFFFFu;  // 001F85B4 or edi, 0xFFFFFFFF
    W32(c.ebp + 0xCu, c.esi);  // 001F85B7 mov [ebp+0x0C], esi
    c.ecx = c.edx;  // 001F85BA mov ecx, edx
    c.edi = c.edi << (c.ecx & 31);  // 001F85BC shl edi, cl
    W32(c.ebp - 0x8u, c.eax);  // 001F85BE mov [ebp-0x08], eax
    c.eax = 0u;  // 001F85C1 xor eax, eax
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) - c.edx);  // 001F85C3 sub [ebp+0x0C], edx
    c.edi = ~c.edi;  // 001F85C6 not edi
    W32(c.ebp - 0x4u, c.eax);  // 001F85C8 mov [ebp-0x04], eax
loc_001F85CB:
    c.esi = R32(c.ebx + c.eax * 4);  // 001F85CB mov esi, [ebx+eax*4]
    c.ecx = c.esi;  // 001F85CE mov ecx, esi
    c.ecx = c.ecx & c.edi;  // 001F85D0 and ecx, edi
    W32(c.ebp - 0xCu, c.ecx);  // 001F85D2 mov [ebp-0x0C], ecx
    c.ecx = c.edx;  // 001F85D5 mov ecx, edx
    c.esi = c.esi >> (c.ecx & 31);  // 001F85D7 shr esi, cl
    c.ecx = R32(c.ebp + 0xCu);  // 001F85D9 mov ecx, [ebp+0x0C]
    c.esi = c.esi | R32(c.ebp - 0x4u);  // 001F85DC or esi, [ebp-0x04]
    W32(c.ebx + c.eax * 4, c.esi);  // 001F85DF mov [ebx+eax*4], esi
    c.esi = R32(c.ebp - 0xCu);  // 001F85E2 mov esi, [ebp-0x0C]
    c.esi = c.esi << (c.ecx & 31);  // 001F85E5 shl esi, cl
    c.eax = c.eax + 1u;  // 001F85E7 inc eax
    ua = c.eax; ub = 0x3u;
    W32(c.ebp - 0x4u, c.esi);  // 001F85EB mov [ebp-0x04], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_001F85CB;  // 001F85EE jl 0x001F85CB
    Push(c, 0x2u);  // 001F85F0 push 0x02
    c.eax = Pop(c);  // 001F85F2 pop eax
    c.ecx = c.eax;  // 001F85F3 mov ecx, eax
    c.ecx = c.ecx - R32(c.ebp - 0x8u);  // 001F85F5 sub ecx, [ebp-0x08]
    c.ecx = c.ebx + c.ecx * 4;  // 001F85F8 lea ecx, [ebx+ecx*4]
loc_001F85FB:
    if (int32_t(c.eax) >= int32_t(R32(c.ebp - 0x8u))) {  // 001F85FE jl 0x001F8607
        c.edx = R32(c.ecx);  // 001F8600 mov edx, [ecx]
        W32(c.ebx + c.eax * 4, c.edx);  // 001F8602 mov [ebx+eax*4], edx
        goto loc_001F860B;  // 001F8605 jmp 0x001F860B
    }
    W32(c.ebx + c.eax * 4, R32(c.ebx + c.eax * 4) & 0x0u);  // 001F8607 and dword ptr [ebx+eax*4], 0x00
loc_001F860B:
    c.eax = c.eax - 1u;  // 001F860B dec eax
    c.ecx = c.ecx - 0x4u;  // 001F860C sub ecx, 0x04
    if (int32_t(c.eax) >= 0) goto loc_001F85FB;  // 001F8611 jnl 0x001F85FB
    c.edi = Pop(c);  // 001F8613 pop edi
    c.esi = Pop(c);  // 001F8614 pop esi
    c.ebx = Pop(c);  // 001F8615 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F8616 leave
    return Ret(c);  // 001F8617 ret
}

// CRT_ld12tod: a 12-byte long double converted to a double with the double format record 0x8d1d40 (0x1f8618)
void CRT_ld12tod(X86Context& c) {
    Push(c, 0x8D1D40u);  // 001F8786 push 0x8D1D40
    Push(c, R32(c.esp + 0xCu));  // 001F878B push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001F878F push [esp+0x0C]
    CallAt(c, 0x001F8618, 0x001F8798);  // 001F8793 call 0x001F8618
    c.esp = c.esp + 0xCu;  // 001F8798 add esp, 0x0C
    return Ret(c);  // 001F879B ret
}

// CRT_atodbl: a string converted to 12 bytes (0x1f87f6) and then to the double in the first argument (0x1f8786)
void CRT_atodbl(X86Context& c) {
    Push(c, c.ebp);  // 001F87C9 push ebp
    c.ebp = c.esp;  // 001F87CA mov ebp, esp
    c.esp = c.esp - 0x10u;  // 001F87CC sub esp, 0x10
    c.eax = 0u;  // 001F87CF xor eax, eax
    Push(c, c.eax);  // 001F87D1 push eax
    Push(c, c.eax);  // 001F87D2 push eax
    Push(c, c.eax);  // 001F87D3 push eax
    Push(c, c.eax);  // 001F87D4 push eax
    Push(c, R32(c.ebp + 0xCu));  // 001F87D5 push [ebp+0x0C]
    c.eax = c.ebp - 0x4u;  // 001F87D8 lea eax, [ebp-0x04]
    Push(c, c.eax);  // 001F87DB push eax
    c.eax = c.ebp - 0x10u;  // 001F87DC lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F87DF push eax
    CallAt(c, 0x001F87F6, 0x001F87E5);  // 001F87E0 call 0x001F87F6
    Push(c, R32(c.ebp + 0x8u));  // 001F87E5 push [ebp+0x08]
    c.eax = c.ebp - 0x10u;  // 001F87E8 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F87EB push eax
    CallAt(c, 0x001F8786, 0x001F87F1);  // 001F87EC call 0x001F8786
    c.esp = c.esp + 0x24u;  // 001F87F1 add esp, 0x24
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F87F4 leave
    return Ret(c);  // 001F87F5 ret
}

// CRT_DoubleToLd12: a double (second argument) unpacked into the CRT's 12-byte form: its mantissa shifted up with the hidden bit, the exponent rebased (0x7ff for infinities and NaNs) and the sign
void CRT_DoubleToLd12(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F953F push ebp
    c.ebp = c.esp;  // 001F9540 mov ebp, esp
    Push(c, c.ecx);  // 001F9542 push ecx
    c.edx = R32(c.ebp + 0xCu);  // 001F9543 mov edx, [ebp+0x0C]
    c.eax = 0u;  // 001F9546 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x6u)));  // 001F9548 mov ax, word ptr [edx+0x06]
    Push(c, c.ebx);  // 001F954C push ebx
    Push(c, c.esi);  // 001F954D push esi
    Push(c, c.edi);  // 001F954E push edi
    c.edi = 0x7FFu;  // 001F954F mov edi, 0x7FF
    c.esi = 0x80000000u;  // 001F9554 mov esi, 0x80000000
    W32(c.ebp - 0x4u, c.esi);  // 001F9559 mov [ebp-0x04], esi
    c.ecx = c.eax;  // 001F955C mov ecx, eax
    c.ecx = c.ecx >> 4u;  // 001F955E shr ecx, 0x04
    c.eax = c.eax & 0x8000u;  // 001F9561 and eax, 0x8000
    c.ecx = c.ecx & c.edi;  // 001F9566 and ecx, edi
    W32(c.ebp + 0xCu, c.eax);  // 001F9568 mov [ebp+0x0C], eax
    c.eax = R32(c.edx + 0x4u);  // 001F956B mov eax, [edx+0x04]
    c.edx = R32(c.edx);  // 001F956E mov edx, [edx]
    c.ebx = (c.ecx & 0xFFFF);  // 001F9570 movzx ebx, cx
    c.eax = c.eax & 0xFFFFFu;  // 001F9573 and eax, 0xFFFFF
    if (c.ebx != 0) {  // 001F957A jz 0x001F958F
        if (c.ebx != c.edi) {  // 001F957E jz 0x001F9588
            c.edi = c.ecx + 0x3C00u;  // 001F9580 lea edi, [ecx+0x3C00]
            goto loc_001F95B0;  // 001F9586 jmp 0x001F95B0
        }
        c.edi = 0x7FFFu;  // 001F9588 mov edi, 0x7FFF
        goto loc_001F95B0;  // 001F958D jmp 0x001F95B0
    }
    c.ebx = 0u;  // 001F958F xor ebx, ebx
    if (c.eax != c.ebx) goto loc_001F95A7;  // 001F9593 jnz 0x001F95A7
    if (c.edx != c.ebx) goto loc_001F95A7;  // 001F9597 jnz 0x001F95A7
    c.eax = R32(c.ebp + 0x8u);  // 001F9599 mov eax, [ebp+0x08]
    W32(c.eax + 0x4u, c.ebx);  // 001F959C mov [eax+0x04], ebx
    W32(c.eax, c.ebx);  // 001F959F mov [eax], ebx
    W16(c.eax + 0x8u, uint16_t((c.ebx & 0xFFFF)));  // 001F95A1 mov word ptr [eax+0x08], bx
    goto loc_001F95F4;  // 001F95A5 jmp 0x001F95F4
loc_001F95A7:
    c.edi = c.ecx + 0x3C01u;  // 001F95A7 lea edi, [ecx+0x3C01]
    W32(c.ebp - 0x4u, c.ebx);  // 001F95AD mov [ebp-0x04], ebx
loc_001F95B0:
    c.ecx = c.edx;  // 001F95B0 mov ecx, edx
    c.ecx = c.ecx >> 21u;  // 001F95B2 shr ecx, 0x15
    c.eax = c.eax << 11u;  // 001F95B5 shl eax, 0x0B
    c.ecx = c.ecx | c.eax;  // 001F95B8 or ecx, eax
    c.ecx = c.ecx | R32(c.ebp - 0x4u);  // 001F95BA or ecx, [ebp-0x04]
    c.eax = R32(c.ebp + 0x8u);  // 001F95BD mov eax, [ebp+0x08]
    c.edx = c.edx << 11u;  // 001F95C0 shl edx, 0x0B
    ua = c.esi; ub = c.ecx;
    W32(c.eax + 0x4u, c.ecx);  // 001F95C5 mov [eax+0x04], ecx
    W32(c.eax, c.edx);  // 001F95C8 mov [eax], edx
    if ((ua & ub) != 0) goto loc_001F95EB;  // 001F95CA jnz 0x001F95EB
loc_001F95CC:
    c.ecx = R32(c.eax);  // 001F95CC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001F95CE mov edx, [eax+0x04]
    c.ebx = c.ecx;  // 001F95D1 mov ebx, ecx
    c.edx = c.edx << 1u;  // 001F95D3 shl edx, 0x01
    c.ebx = c.ebx >> 31u;  // 001F95D5 shr ebx, 0x1F
    c.edx = c.edx | c.ebx;  // 001F95D8 or edx, ebx
    c.ecx = c.ecx + c.ecx;  // 001F95DA add ecx, ecx
    c.edi = c.edi + 0xFFFFu;  // 001F95DC add edi, 0xFFFF
    ua = c.esi; ub = c.edx;
    W32(c.eax + 0x4u, c.edx);  // 001F95E4 mov [eax+0x04], edx
    W32(c.eax, c.ecx);  // 001F95E7 mov [eax], ecx
    if ((ua & ub) == 0) goto loc_001F95CC;  // 001F95E9 jz 0x001F95CC
loc_001F95EB:
    c.ecx = R32(c.ebp + 0xCu);  // 001F95EB mov ecx, [ebp+0x0C]
    c.ecx = c.ecx | c.edi;  // 001F95EE or ecx, edi
    W16(c.eax + 0x8u, uint16_t((c.ecx & 0xFFFF)));  // 001F95F0 mov word ptr [eax+0x08], cx
loc_001F95F4:
    c.edi = Pop(c);  // 001F95F4 pop edi
    c.esi = Pop(c);  // 001F95F5 pop esi
    c.ebx = Pop(c);  // 001F95F6 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F95F7 leave
    return Ret(c);  // 001F95F8 ret
}

// CRT_DoubleToDecimal: a double converted to the CRT's decimal record: unpacked (0x1f953f) and turned into digits (0x1f9e1c) with the sign and exponent stored
void CRT_DoubleToDecimal(X86Context& c) {
    Push(c, c.ebp);  // 001F95F9 push ebp
    c.ebp = c.esp;  // 001F95FA mov ebp, esp
    c.esp = c.esp - 0x28u;  // 001F95FC sub esp, 0x28
    Push(c, c.esi);  // 001F95FF push esi
    Push(c, c.edi);  // 001F9600 push edi
    c.eax = c.ebp + 0x8u;  // 001F9601 lea eax, [ebp+0x08]
    Push(c, c.eax);  // 001F9604 push eax
    c.eax = c.ebp - 0xCu;  // 001F9605 lea eax, [ebp-0x0C]
    Push(c, c.eax);  // 001F9608 push eax
    CallAt(c, 0x001F953F, 0x001F960E);  // 001F9609 call 0x001F953F
    c.ecx = Pop(c);  // 001F960E pop ecx
    c.ecx = Pop(c);  // 001F960F pop ecx
    c.eax = c.ebp - 0x28u;  // 001F9610 lea eax, [ebp-0x28]
    Push(c, c.eax);  // 001F9613 push eax
    Push(c, 0x0u);  // 001F9614 push 0x00
    Push(c, 0x11u);  // 001F9616 push 0x11
    c.esp = c.esp - 0xCu;  // 001F9618 sub esp, 0x0C
    c.esi = c.ebp - 0xCu;  // 001F961B lea esi, [ebp-0x0C]
    c.edi = c.esp;  // 001F961E mov edi, esp
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9620 movsd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9621 movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9622 movsw
    CallAt(c, 0x001F9E1C, 0x001F9629);  // 001F9624 call 0x001F9E1C
    c.ecx = R32(c.ebp + 0x10u);  // 001F9629 mov ecx, [ebp+0x10]
    c.edi = R32(c.ebp + 0x14u);  // 001F962C mov edi, [ebp+0x14]
    W32(c.ecx + 0x8u, c.eax);  // 001F962F mov [ecx+0x08], eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebp - 0x26u)))));  // 001F9632 movsx eax, byte ptr [ebp-0x26]
    W32(c.ecx, c.eax);  // 001F9636 mov [ecx], eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp - 0x28u)))));  // 001F9638 movsx eax, word ptr [ebp-0x28]
    W32(c.ecx + 0x4u, c.eax);  // 001F963C mov [ecx+0x04], eax
    c.eax = c.ebp - 0x24u;  // 001F963F lea eax, [ebp-0x24]
    c.esi = c.edi;  // 001F9642 mov esi, edi
    c.edx = c.eax;  // 001F9644 mov edx, eax
    c.esp = c.esp + 0x18u;  // 001F9646 add esp, 0x18
    c.esi = c.esi - c.edx;  // 001F9649 sub esi, edx
loc_001F964B:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 001F964B mov dl, byte ptr [eax]
    W8(c.esi + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 001F964D mov byte ptr [esi+eax*1], dl
    c.eax = c.eax + 1u;  // 001F9650 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_001F964B;  // 001F9653 jnz 0x001F964B
    W32(c.ecx + 0xCu, c.edi);  // 001F9655 mov [ecx+0x0C], edi
    c.edi = Pop(c);  // 001F9658 pop edi
    c.eax = c.ecx;  // 001F9659 mov eax, ecx
    c.esi = Pop(c);  // 001F965B pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F965C leave
    return Ret(c);  // 001F965D ret
}

// CRT_AddWithCarry: the two words added into the third argument; 1 when the add carried
void CRT_AddWithCarry(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 001F9791 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001F9795 push esi
    c.esi = R32(c.esp + 0xCu);  // 001F9796 mov esi, [esp+0x0C]
    c.ecx = c.edx + c.esi * 1;  // 001F979A lea ecx, [edx+esi*1]
    c.eax = 0u;  // 001F979D xor eax, eax
    if (c.ecx >= c.edx) {  // 001F97A1 jb 0x001F97A7
        if (c.ecx >= c.esi) goto loc_001F97AA;  // 001F97A5 jnb 0x001F97AA
    }
    c.eax = 0u;  // 001F97A7 xor eax, eax
    c.eax = c.eax + 1u;  // 001F97A9 inc eax
loc_001F97AA:
    c.edx = R32(c.esp + 0x10u);  // 001F97AA mov edx, [esp+0x10]
    W32(c.edx, c.ecx);  // 001F97AE mov [edx], ecx
    c.esi = Pop(c);  // 001F97B0 pop esi
    return Ret(c);  // 001F97B1 ret
}

// CRT_Add96: a 96-bit add of the second argument into the first, carries passed up (0x1f9791)
void CRT_Add96(X86Context& c) {
    Push(c, c.esi);  // 001F97B2 push esi
    c.esi = R32(c.esp + 0x8u);  // 001F97B3 mov esi, [esp+0x08]
    Push(c, c.edi);  // 001F97B7 push edi
    c.edi = R32(c.esp + 0x10u);  // 001F97B8 mov edi, [esp+0x10]
    Push(c, c.esi);  // 001F97BC push esi
    Push(c, R32(c.edi));  // 001F97BD push [edi]
    Push(c, R32(c.esi));  // 001F97BF push [esi]
    CallAt(c, 0x001F9791, 0x001F97C6);  // 001F97C1 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F97C6 add esp, 0x0C
    if (c.eax == 0) goto loc_001F97E4;  // 001F97CB jz 0x001F97E4
    c.eax = c.esi + 0x4u;  // 001F97CD lea eax, [esi+0x04]
    Push(c, c.eax);  // 001F97D0 push eax
    Push(c, 0x1u);  // 001F97D1 push 0x01
    Push(c, R32(c.eax));  // 001F97D3 push [eax]
    CallAt(c, 0x001F9791, 0x001F97DA);  // 001F97D5 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F97DA add esp, 0x0C
    if (c.eax == 0) goto loc_001F97E4;  // 001F97DF jz 0x001F97E4
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001F97E1 inc [esi+0x08]
loc_001F97E4:
    c.eax = c.esi + 0x4u;  // 001F97E4 lea eax, [esi+0x04]
    Push(c, c.eax);  // 001F97E7 push eax
    Push(c, R32(c.edi + 0x4u));  // 001F97E8 push [edi+0x04]
    Push(c, R32(c.eax));  // 001F97EB push [eax]
    CallAt(c, 0x001F9791, 0x001F97F2);  // 001F97ED call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F97F2 add esp, 0x0C
    if (c.eax != 0) {  // 001F97F7 jz 0x001F97FC
        W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001F97F9 inc [esi+0x08]
    }
    c.eax = c.esi + 0x8u;  // 001F97FC lea eax, [esi+0x08]
    Push(c, c.eax);  // 001F97FF push eax
    Push(c, R32(c.edi + 0x8u));  // 001F9800 push [edi+0x08]
    Push(c, R32(c.eax));  // 001F9803 push [eax]
    CallAt(c, 0x001F9791, 0x001F980A);  // 001F9805 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F980A add esp, 0x0C
    c.edi = Pop(c);  // 001F980D pop edi
    c.esi = Pop(c);  // 001F980E pop esi
    return Ret(c);  // 001F980F ret
}

// CRT_Shr96: a 96-bit number (three words) shifted right by one bit in place
void CRT_Shr96(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F983E mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x8u);  // 001F9842 mov edx, [eax+0x08]
    c.ecx = R32(c.eax + 0x4u);  // 001F9845 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 001F9848 push esi
    Push(c, c.edi);  // 001F9849 push edi
    c.edi = c.ecx;  // 001F984A mov edi, ecx
    c.esi = c.edx;  // 001F984C mov esi, edx
    c.ecx = c.ecx >> 1u;  // 001F984E shr ecx, 0x01
    c.esi = c.esi << 31u;  // 001F9850 shl esi, 0x1F
    c.ecx = c.ecx | c.esi;  // 001F9853 or ecx, esi
    W32(c.eax + 0x4u, c.ecx);  // 001F9855 mov [eax+0x04], ecx
    c.ecx = R32(c.eax);  // 001F9858 mov ecx, [eax]
    c.edi = c.edi << 31u;  // 001F985A shl edi, 0x1F
    c.ecx = c.ecx >> 1u;  // 001F985D shr ecx, 0x01
    c.ecx = c.ecx | c.edi;  // 001F985F or ecx, edi
    c.edx = c.edx >> 1u;  // 001F9861 shr edx, 0x01
    c.edi = Pop(c);  // 001F9863 pop edi
    W32(c.eax + 0x8u, c.edx);  // 001F9864 mov [eax+0x08], edx
    W32(c.eax, c.ecx);  // 001F9867 mov [eax], ecx
    c.esi = Pop(c);  // 001F9869 pop esi
    return Ret(c);  // 001F986A ret
}

// CRT_DigitsToLd12: a run of decimal digits (bytes 0..9) turned into a 12-byte long double: each multiplied in by 10 (0x1f9810, 0x1f97b2), then normalised with the exponent 0x404e
void CRT_DigitsToLd12(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F986B push ebp
    c.ebp = c.esp;  // 001F986C mov ebp, esp
    c.esp = c.esp - 0x10u;  // 001F986E sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 001F9871 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 001F9874 push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 001F9875 mov ebx, [ebp+0x10]
    c.edx = 0u;  // 001F9878 xor edx, edx
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);  // 001F987C push esi
    Push(c, c.edi);  // 001F987D push edi
    W32(c.ebp - 0x4u, 0x404Eu);  // 001F987E mov dword ptr [ebp-0x04], 0x404E
    W32(c.ebx, c.edx);  // 001F9885 mov [ebx], edx
    W32(c.ebx + 0x4u, c.edx);  // 001F9887 mov [ebx+0x04], edx
    W32(c.ebx + 0x8u, c.edx);  // 001F988A mov [ebx+0x08], edx
    if (ua <= ub) goto loc_001F98DE;  // 001F988D jbe 0x001F98DE
    W32(c.ebp + 0x10u, c.eax);  // 001F988F mov [ebp+0x10], eax
loc_001F9892:
    c.esi = c.ebx;  // 001F9892 mov esi, ebx
    c.edi = c.ebp - 0x10u;  // 001F9894 lea edi, [ebp-0x10]
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9897 movsd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9898 movsd
    Push(c, c.ebx);  // 001F9899 push ebx
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F989A movsd
    CallAt(c, 0x001F9810, 0x001F98A0);  // 001F989B call 0x001F9810
    Push(c, c.ebx);  // 001F98A0 push ebx
    CallAt(c, 0x001F9810, 0x001F98A6);  // 001F98A1 call 0x001F9810
    c.eax = c.ebp - 0x10u;  // 001F98A6 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F98A9 push eax
    Push(c, c.ebx);  // 001F98AA push ebx
    CallAt(c, 0x001F97B2, 0x001F98B0);  // 001F98AB call 0x001F97B2
    Push(c, c.ebx);  // 001F98B0 push ebx
    CallAt(c, 0x001F9810, 0x001F98B6);  // 001F98B1 call 0x001F9810
    c.eax = R32(c.ebp + 0x8u);  // 001F98B6 mov eax, [ebp+0x08]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax)))));  // 001F98B9 movsx eax, byte ptr [eax]
    W32(c.ebp - 0xCu, R32(c.ebp - 0xCu) & 0x0u);  // 001F98BC and dword ptr [ebp-0x0C], 0x00
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) & 0x0u);  // 001F98C0 and dword ptr [ebp-0x08], 0x00
    W32(c.ebp - 0x10u, c.eax);  // 001F98C4 mov [ebp-0x10], eax
    c.eax = c.ebp - 0x10u;  // 001F98C7 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F98CA push eax
    Push(c, c.ebx);  // 001F98CB push ebx
    CallAt(c, 0x001F97B2, 0x001F98D1);  // 001F98CC call 0x001F97B2
    c.esp = c.esp + 0x1Cu;  // 001F98D1 add esp, 0x1C
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 1u);  // 001F98D4 inc [ebp+0x08]
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001F98D7 dec [ebp+0x10]
    if (R32(c.ebp + 0x10u) != 0) goto loc_001F9892;  // 001F98DA jnz 0x001F9892
    c.edx = 0u;  // 001F98DC xor edx, edx
loc_001F98DE:
    if (R32(c.ebx + 0x8u) != c.edx) goto loc_001F9912;  // 001F98E1 jnz 0x001F9912
    c.edi = R32(c.ebx + 0x8u);  // 001F98E3 mov edi, [ebx+0x08]
loc_001F98E6:
    c.ecx = R32(c.ebx + 0x4u);  // 001F98E6 mov ecx, [ebx+0x04]
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 0xFFF0u);  // 001F98E9 add dword ptr [ebp-0x04], 0xFFF0
    c.eax = c.ecx;  // 001F98F0 mov eax, ecx
    c.eax = c.eax >> 16u;  // 001F98F2 shr eax, 0x10
    c.edi = c.eax;  // 001F98F5 mov edi, eax
    c.eax = R32(c.ebx);  // 001F98F7 mov eax, [ebx]
    c.esi = c.eax;  // 001F98F9 mov esi, eax
    c.esi = c.esi >> 16u;  // 001F98FB shr esi, 0x10
    c.ecx = c.ecx << 16u;  // 001F98FE shl ecx, 0x10
    c.esi = c.esi | c.ecx;  // 001F9901 or esi, ecx
    c.eax = c.eax << 16u;  // 001F9903 shl eax, 0x10
    ua = c.edi; ub = c.edx;
    W32(c.ebx + 0x4u, c.esi);  // 001F9908 mov [ebx+0x04], esi
    W32(c.ebx, c.eax);  // 001F990B mov [ebx], eax
    if (ua == ub) goto loc_001F98E6;  // 001F990D jz 0x001F98E6
    W32(c.ebx + 0x8u, c.edi);  // 001F990F mov [ebx+0x08], edi
loc_001F9912:
    c.esi = 0x8000u;  // 001F9912 mov esi, 0x8000
    goto loc_001F9927;  // 001F9917 jmp 0x001F9927
loc_001F9919:
    Push(c, c.ebx);  // 001F9919 push ebx
    CallAt(c, 0x001F9810, 0x001F991F);  // 001F991A call 0x001F9810
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 0xFFFFu);  // 001F991F add dword ptr [ebp-0x04], 0xFFFF
    c.ecx = Pop(c);  // 001F9926 pop ecx
loc_001F9927:
    if ((R32(c.ebx + 0x8u) & c.esi) == 0) goto loc_001F9919;  // 001F992A jz 0x001F9919
    SetLow16(c.eax, uint32_t(R16(c.ebp - 0x4u)));  // 001F992C mov ax, word ptr [ebp-0x04]
    c.edi = Pop(c);  // 001F9930 pop edi
    c.esi = Pop(c);  // 001F9931 pop esi
    W16(c.ebx + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 001F9932 mov word ptr [ebx+0x0A], ax
    c.ebx = Pop(c);  // 001F9936 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F9937 leave
    return Ret(c);  // 001F9938 ret
}

// CRT_MultiplyPow10: a 12-byte long double multiplied by ten to the power given, from the CRT's power tables (0x8d1dc8, negative from 0x8d1f28) through 0x1f9939
void CRT_MultiplyPow10(X86Context& c) {
    Push(c, c.ebp);  // 001F9B5B push ebp
    c.ebp = c.esp;  // 001F9B5C mov ebp, esp
    c.esp = c.esp - 0xCu;  // 001F9B5E sub esp, 0x0C
    Push(c, c.ebx);  // 001F9B61 push ebx
    c.ebx = 0x8D1DC8u;  // 001F9B62 mov ebx, 0x8D1DC8
    c.ecx = 0u;  // 001F9B67 xor ecx, ecx
    c.ebx = c.ebx - 0x60u;  // 001F9B69 sub ebx, 0x60
    if (R32(c.ebp + 0xCu) == c.ecx) goto loc_001F9BCE;  // 001F9B6F jz 0x001F9BCE
    if (int32_t(R32(c.ebp + 0xCu)) < int32_t(c.ecx)) {  // 001F9B71 jnl 0x001F9B7E
        W32(c.ebp + 0xCu, 0u - R32(c.ebp + 0xCu));  // 001F9B73 neg [ebp+0x0C]
        c.ebx = 0x8D1F28u;  // 001F9B76 mov ebx, 0x8D1F28
        c.ebx = c.ebx - 0x60u;  // 001F9B7B sub ebx, 0x60
    }
    if (R32(c.ebp + 0x10u) == c.ecx) {  // 001F9B81 jnz 0x001F9B89
        c.eax = R32(c.ebp + 0x8u);  // 001F9B83 mov eax, [ebp+0x08]
        W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 001F9B86 mov word ptr [eax], cx
    }
    if (R32(c.ebp + 0xCu) == c.ecx) goto loc_001F9BCE;  // 001F9B8C jz 0x001F9BCE
    Push(c, c.esi);  // 001F9B8E push esi
    Push(c, c.edi);  // 001F9B8F push edi
loc_001F9B90:
    c.eax = R32(c.ebp + 0xCu);  // 001F9B90 mov eax, [ebp+0x0C]
    W32(c.ebp + 0xCu, uint32_t(int32_t(R32(c.ebp + 0xCu)) >> 3u));  // 001F9B93 sar dword ptr [ebp+0x0C], 0x03
    c.eax = c.eax & 0x7u;  // 001F9B97 and eax, 0x07
    c.ebx = c.ebx + 0x54u;  // 001F9B9A add ebx, 0x54
    if (c.eax != c.ecx) {  // 001F9B9F jz 0x001F9BC7
        c.eax = c.eax + c.eax * 2;  // 001F9BA1 lea eax, [eax+eax*2]
        c.esi = c.ebx + c.eax * 4;  // 001F9BA4 lea esi, [ebx+eax*4]
        if (uint32_t(R16(c.esi)) >= 0x8000u) {  // 001F9BAC jb 0x001F9BBA
            c.edi = c.ebp - 0xCu;  // 001F9BAE lea edi, [ebp-0x0C]
            { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9BB1 movsd
            { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9BB2 movsd
            { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9BB3 movsd
            W32(c.ebp - 0xAu, R32(c.ebp - 0xAu) - 1u);  // 001F9BB4 dec [ebp-0x0A]
            c.esi = c.ebp - 0xCu;  // 001F9BB7 lea esi, [ebp-0x0C]
        }
        Push(c, c.esi);  // 001F9BBA push esi
        Push(c, R32(c.ebp + 0x8u));  // 001F9BBB push [ebp+0x08]
        CallAt(c, 0x001F9939, 0x001F9BC3);  // 001F9BBE call 0x001F9939
        c.ecx = Pop(c);  // 001F9BC3 pop ecx
        c.ecx = Pop(c);  // 001F9BC4 pop ecx
        c.ecx = 0u;  // 001F9BC5 xor ecx, ecx
    }
    if (R32(c.ebp + 0xCu) != c.ecx) goto loc_001F9B90;  // 001F9BCA jnz 0x001F9B90
    c.edi = Pop(c);  // 001F9BCC pop edi
    c.esi = Pop(c);  // 001F9BCD pop esi
loc_001F9BCE:
    c.ebx = Pop(c);  // 001F9BCE pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F9BCF leave
    return Ret(c);  // 001F9BD0 ret
}

// CRT_Ld12ToDecimal: a 12-byte long double converted to the CRT's decimal record: its digits from multiplying by powers of ten (0x1f9b5b) and shifting out (0x1f9810, 0x1f983e, 0x1f97b2), rounded at the digit count asked for
void CRT_Ld12ToDecimal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F9E1C push ebp
    c.ebp = c.esp;  // 001F9E1D mov ebp, esp
    c.esp = c.esp - 0x2Cu;  // 001F9E1F sub esp, 0x2C
    c.eax = R32(c.ebp + 0x10u);  // 001F9E22 mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 001F9E25 push ebx
    c.ebx = R32(c.ebp + 0x1Cu);  // 001F9E26 mov ebx, [ebp+0x1C]
    Push(c, c.esi);  // 001F9E29 push esi
    c.ecx = c.eax;  // 001F9E2A mov ecx, eax
    c.esi = 0x7FFFu;  // 001F9E2C mov esi, 0x7FFF
    c.ecx = c.ecx & 0x8000u;  // 001F9E31 and ecx, 0x8000
    c.eax = c.eax & c.esi;  // 001F9E37 and eax, esi
    ua = (c.ecx & 0xFFFF);
    Push(c, c.edi);  // 001F9E3C push edi
    W8(c.ebp - 0x20u, uint8_t(0xCCu));  // 001F9E3D mov byte ptr [ebp-0x20], 0xCC
    W8(c.ebp - 0x1Fu, uint8_t(0xCCu));  // 001F9E41 mov byte ptr [ebp-0x1F], 0xCC
    W8(c.ebp - 0x1Eu, uint8_t(0xCCu));  // 001F9E45 mov byte ptr [ebp-0x1E], 0xCC
    W8(c.ebp - 0x1Du, uint8_t(0xCCu));  // 001F9E49 mov byte ptr [ebp-0x1D], 0xCC
    W8(c.ebp - 0x1Cu, uint8_t(0xCCu));  // 001F9E4D mov byte ptr [ebp-0x1C], 0xCC
    W8(c.ebp - 0x1Bu, uint8_t(0xCCu));  // 001F9E51 mov byte ptr [ebp-0x1B], 0xCC
    W8(c.ebp - 0x1Au, uint8_t(0xCCu));  // 001F9E55 mov byte ptr [ebp-0x1A], 0xCC
    W8(c.ebp - 0x19u, uint8_t(0xCCu));  // 001F9E59 mov byte ptr [ebp-0x19], 0xCC
    W8(c.ebp - 0x18u, uint8_t(0xCCu));  // 001F9E5D mov byte ptr [ebp-0x18], 0xCC
    W8(c.ebp - 0x17u, uint8_t(0xCCu));  // 001F9E61 mov byte ptr [ebp-0x17], 0xCC
    W8(c.ebp - 0x16u, uint8_t(0xFBu));  // 001F9E65 mov byte ptr [ebp-0x16], 0xFB
    W8(c.ebp - 0x15u, uint8_t(0x3Fu));  // 001F9E69 mov byte ptr [ebp-0x15], 0x3F
    W32(c.ebp - 0x4u, 0x1u);  // 001F9E6D mov dword ptr [ebp-0x04], 0x01
    c.edx = c.eax;  // 001F9E74 mov edx, eax
    if (ua != 0) {  // 001F9E76 jz 0x001F9E7E
        W8(c.ebx + 0x2u, uint8_t(0x2Du));  // 001F9E78 mov byte ptr [ebx+0x02], 0x2D
        goto loc_001F9E82;  // 001F9E7C jmp 0x001F9E82
    }
    W8(c.ebx + 0x2u, uint8_t(0x20u));  // 001F9E7E mov byte ptr [ebx+0x02], 0x20
loc_001F9E82:
    ua = (c.edx & 0xFFFF);
    c.edi = R32(c.ebp + 0xCu);  // 001F9E85 mov edi, [ebp+0x0C]
    if (ua != 0) goto loc_001F9E97;  // 001F9E88 jnz 0x001F9E97
    if (c.edi != 0) goto loc_001F9E97;  // 001F9E8C jnz 0x001F9E97
    if (R32(c.ebp + 0x8u) == c.edi) goto loc_001F9F83;  // 001F9E91 jz 0x001F9F83
loc_001F9E97:
    if ((c.edx & 0xFFFF) != (c.esi & 0xFFFF)) goto loc_001F9F0D;  // 001F9E9A jnz 0x001F9F0D
    c.eax = 0x80000000u;  // 001F9E9C mov eax, 0x80000000
    ua = c.edi; ub = c.eax;
    W16(c.ebx, uint16_t(0x1u));  // 001F9EA3 mov word ptr [ebx], 0x01
    if (ua == ub) {  // 001F9EA8 jnz 0x001F9EB0
        if (R32(c.ebp + 0x8u) == 0x0u) goto loc_001F9EBF;  // 001F9EAE jz 0x001F9EBF
    }
    if ((c.edi & 0x40000000u) != 0) goto loc_001F9EBF;  // 001F9EB6 jnz 0x001F9EBF
    c.esi = 0x8286A4u;  // 001F9EB8 mov esi, 0x8286A4
    goto loc_001F9F00;  // 001F9EBD jmp 0x001F9F00
loc_001F9EBF:
    if ((c.ecx & 0xFFFF) == 0) goto loc_001F9ED9;  // 001F9EC2 jz 0x001F9ED9
    if (c.edi != 0xC0000000u) goto loc_001F9ED9;  // 001F9ECA jnz 0x001F9ED9
    if (R32(c.ebp + 0x8u) != 0x0u) goto loc_001F9EFB;  // 001F9ED0 jnz 0x001F9EFB
    c.esi = 0x82869Cu;  // 001F9ED2 mov esi, 0x82869C
    goto loc_001F9EE8;  // 001F9ED7 jmp 0x001F9EE8
loc_001F9ED9:
    if (c.edi != c.eax) goto loc_001F9EFB;  // 001F9EDB jnz 0x001F9EFB
    if (R32(c.ebp + 0x8u) != 0x0u) goto loc_001F9EFB;  // 001F9EE1 jnz 0x001F9EFB
    c.esi = 0x828694u;  // 001F9EE3 mov esi, 0x828694
loc_001F9EE8:
    c.edi = c.ebx + 0x4u;  // 001F9EE8 lea edi, [ebx+0x04]
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9EEB movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9EEC movsw
    W8(c.ebx + 0x3u, uint8_t(0x5u));  // 001F9EEE mov byte ptr [ebx+0x03], 0x05
loc_001F9EF2:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F9EF2 and dword ptr [ebp-0x04], 0x00
    goto loc_001FA065;  // 001F9EF6 jmp 0x001FA065
loc_001F9EFB:
    c.esi = 0x82868Cu;  // 001F9EFB mov esi, 0x82868C
loc_001F9F00:
    c.edi = c.ebx + 0x4u;  // 001F9F00 lea edi, [ebx+0x04]
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9F03 movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9F04 movsw
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = kernel::G<uint8_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9F06 movsb
    W8(c.ebx + 0x3u, uint8_t(0x6u));  // 001F9F07 mov byte ptr [ebx+0x03], 0x06
    goto loc_001F9EF2;  // 001F9F0B jmp 0x001F9EF2
loc_001F9F0D:
    c.eax = (c.edx & 0xFFFF);  // 001F9F0D movzx eax, dx
    c.esi = c.eax;  // 001F9F10 mov esi, eax
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x4D10u));  // 001F9F12 imul eax, eax, 0x4D10
    W16(c.ebp - 0x14u, uint16_t(uint32_t(R16(c.ebp - 0x14u)) & 0x0u));  // 001F9F18 and word ptr [ebp-0x14], 0x00
    c.ecx = c.edi;  // 001F9F1D mov ecx, edi
    c.ecx = c.ecx >> 24u;  // 001F9F1F shr ecx, 0x18
    c.esi = c.esi >> 8u;  // 001F9F22 shr esi, 0x08
    c.ecx = c.esi + c.ecx * 2;  // 001F9F25 lea ecx, [esi+ecx*2]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x4Du));  // 001F9F28 imul ecx, ecx, 0x4D
    c.esi = c.ecx + c.eax * 1 - 0x134312F4u;  // 001F9F2B lea esi, [ecx+eax*1-0x134312F4]
    c.eax = R32(c.ebp + 0x8u);  // 001F9F32 mov eax, [ebp+0x08]
    W32(c.ebp - 0x12u, c.eax);  // 001F9F35 mov [ebp-0x12], eax
    c.esi = uint32_t(int32_t(c.esi) >> 16u);  // 001F9F38 sar esi, 0x10
    c.eax = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 001F9F3B movsx eax, si
    c.eax = 0u - c.eax;  // 001F9F3E neg eax
    Push(c, 0x1u);  // 001F9F40 push 0x01
    Push(c, c.eax);  // 001F9F42 push eax
    c.eax = c.ebp - 0x14u;  // 001F9F43 lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9F46 push eax
    W16(c.ebp - 0xAu, uint16_t((c.edx & 0xFFFF)));  // 001F9F47 mov word ptr [ebp-0x0A], dx
    W32(c.ebp - 0xEu, c.edi);  // 001F9F4B mov [ebp-0x0E], edi
    CallAt(c, 0x001F9B5B, 0x001F9F53);  // 001F9F4E call 0x001F9B5B
    c.esp = c.esp + 0xCu;  // 001F9F53 add esp, 0x0C
    if (uint32_t(R16(c.ebp - 0xAu)) >= 0x3FFFu) {  // 001F9F5C jb 0x001F9F6E
        c.eax = c.ebp - 0x20u;  // 001F9F5E lea eax, [ebp-0x20]
        Push(c, c.eax);  // 001F9F61 push eax
        c.eax = c.ebp - 0x14u;  // 001F9F62 lea eax, [ebp-0x14]
        Push(c, c.eax);  // 001F9F65 push eax
        c.esi = c.esi + 1u;  // 001F9F66 inc esi
        CallAt(c, 0x001F9939, 0x001F9F6C);  // 001F9F67 call 0x001F9939
        c.ecx = Pop(c);  // 001F9F6C pop ecx
        c.ecx = Pop(c);  // 001F9F6D pop ecx
    }
    ua = uint32_t(R8(c.ebp + 0x18u)); ub = 0x1u;
    c.edi = R32(c.ebp + 0x14u);  // 001F9F72 mov edi, [ebp+0x14]
    W16(c.ebx, uint16_t((c.esi & 0xFFFF)));  // 001F9F75 mov word ptr [ebx], si
    if ((ua & ub) == 0) goto loc_001F9F8C;  // 001F9F78 jz 0x001F9F8C
    c.eax = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 001F9F7A movsx eax, si
    c.edi = c.edi + c.eax;  // 001F9F7D add edi, eax
    if (int32_t(c.edi) > 0) goto loc_001F9F8C;  // 001F9F81 jnle 0x001F9F8C
loc_001F9F83:
    W8(c.ebx + 0x4u, uint8_t(0x30u));  // 001F9F83 mov byte ptr [ebx+0x04], 0x30
    goto loc_001FA07E;  // 001F9F87 jmp 0x001FA07E
loc_001F9F8C:
    if (int32_t(c.edi) > int32_t(0x15u)) {  // 001F9F8F jle 0x001F9F94
        Push(c, 0x15u);  // 001F9F91 push 0x15
        c.edi = Pop(c);  // 001F9F93 pop edi
    }
    c.esi = uint32_t(R16(c.ebp - 0xAu));  // 001F9F94 movzx esi, word ptr [ebp-0x0A]
    c.esi = c.esi - 0x3FFEu;  // 001F9F98 sub esi, 0x3FFE
    W16(c.ebp - 0xAu, uint16_t(uint32_t(R16(c.ebp - 0xAu)) & 0x0u));  // 001F9F9E and word ptr [ebp-0x0A], 0x00
    W32(c.ebp + 0x10u, 0x8u);  // 001F9FA3 mov dword ptr [ebp+0x10], 0x08
loc_001F9FAA:
    c.eax = c.ebp - 0x14u;  // 001F9FAA lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9FAD push eax
    CallAt(c, 0x001F9810, 0x001F9FB3);  // 001F9FAE call 0x001F9810
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001F9FB3 dec [ebp+0x10]
    ua = R32(c.ebp + 0x10u);
    c.ecx = Pop(c);  // 001F9FB6 pop ecx
    if (ua != 0) goto loc_001F9FAA;  // 001F9FB7 jnz 0x001F9FAA
    if (int32_t(c.esi) >= 0) goto loc_001F9FD4;  // 001F9FBB jnl 0x001F9FD4
    c.esi = 0u - c.esi;  // 001F9FBD neg esi
    c.esi = c.esi & 0xFFu;  // 001F9FBF and esi, 0xFF
    if (int32_t(c.esi) <= 0) goto loc_001F9FD4;  // 001F9FC5 jle 0x001F9FD4
loc_001F9FC7:
    c.eax = c.ebp - 0x14u;  // 001F9FC7 lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9FCA push eax
    CallAt(c, 0x001F983E, 0x001F9FD0);  // 001F9FCB call 0x001F983E
    c.esi = c.esi - 1u;  // 001F9FD0 dec esi
    ua = c.esi;
    c.ecx = Pop(c);  // 001F9FD1 pop ecx
    if (ua != 0) goto loc_001F9FC7;  // 001F9FD2 jnz 0x001F9FC7
loc_001F9FD4:
    c.ecx = c.edi + 0x1u;  // 001F9FD4 lea ecx, [edi+0x01]
    ua = c.ecx;
    c.eax = c.ebx + 0x4u;  // 001F9FD9 lea eax, [ebx+0x04]
    W32(c.ebp + 0x10u, c.eax);  // 001F9FDC mov [ebp+0x10], eax
    if (int32_t(ua) <= 0) goto loc_001FA031;  // 001F9FDF jle 0x001FA031
    W32(c.ebp - 0x8u, c.ecx);  // 001F9FE1 mov [ebp-0x08], ecx
loc_001F9FE4:
    c.esi = c.ebp - 0x14u;  // 001F9FE4 lea esi, [ebp-0x14]
    c.edi = c.ebp - 0x2Cu;  // 001F9FE7 lea edi, [ebp-0x2C]
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9FEA movsd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9FEB movsd
    c.eax = c.ebp - 0x14u;  // 001F9FEC lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9FEF push eax
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9FF0 movsd
    CallAt(c, 0x001F9810, 0x001F9FF6);  // 001F9FF1 call 0x001F9810
    c.eax = c.ebp - 0x14u;  // 001F9FF6 lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9FF9 push eax
    CallAt(c, 0x001F9810, 0x001F9FFF);  // 001F9FFA call 0x001F9810
    c.eax = c.ebp - 0x2Cu;  // 001F9FFF lea eax, [ebp-0x2C]
    Push(c, c.eax);  // 001FA002 push eax
    c.eax = c.ebp - 0x14u;  // 001FA003 lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001FA006 push eax
    CallAt(c, 0x001F97B2, 0x001FA00C);  // 001FA007 call 0x001F97B2
    c.eax = c.ebp - 0x14u;  // 001FA00C lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001FA00F push eax
    CallAt(c, 0x001F9810, 0x001FA015);  // 001FA010 call 0x001F9810
    SetLow8(c.eax, uint32_t(R8(c.ebp - 0x9u)));  // 001FA015 mov al, byte ptr [ebp-0x09]
    c.ecx = R32(c.ebp + 0x10u);  // 001FA018 mov ecx, [ebp+0x10]
    SetLow8(c.eax, (c.eax & 0xFF) + 0x30u);  // 001FA01B add al, 0x30
    c.esp = c.esp + 0x14u;  // 001FA01D add esp, 0x14
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) + 1u);  // 001FA020 inc [ebp+0x10]
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) - 1u);  // 001FA023 dec [ebp-0x08]
    ua = R32(c.ebp - 0x8u);
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 001FA026 mov byte ptr [ecx], al
    W8(c.ebp - 0x9u, uint8_t(0x0u));  // 001FA028 mov byte ptr [ebp-0x09], 0x00
    if (ua != 0) goto loc_001F9FE4;  // 001FA02C jnz 0x001F9FE4
    c.eax = R32(c.ebp + 0x10u);  // 001FA02E mov eax, [ebp+0x10]
loc_001FA031:
    c.eax = c.eax - 1u;  // 001FA031 dec eax
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001FA032 mov cl, byte ptr [eax]
    c.eax = c.eax - 1u;  // 001FA034 dec eax
    ua = (c.ecx & 0xFF); ub = 0x35u;
    c.ecx = c.ebx + 0x4u;  // 001FA038 lea ecx, [ebx+0x04]
    if (int8_t(ua) < int8_t(ub)) goto loc_001FA073;  // 001FA03B jl 0x001FA073
    goto loc_001FA048;  // 001FA03D jmp 0x001FA048
loc_001FA03F:
    if (uint32_t(R8(c.eax)) != 0x39u) goto loc_001FA04C;  // 001FA042 jnz 0x001FA04C
    W8(c.eax, uint8_t(0x30u));  // 001FA044 mov byte ptr [eax], 0x30
    c.eax = c.eax - 1u;  // 001FA047 dec eax
loc_001FA048:
    if (c.eax >= c.ecx) goto loc_001FA03F;  // 001FA04A jnb 0x001FA03F
loc_001FA04C:
    if (c.eax < c.ecx) {  // 001FA04E jnb 0x001FA054
        c.eax = c.eax + 1u;  // 001FA050 inc eax
        W16(c.ebx, uint16_t(uint32_t(R16(c.ebx)) + 1u));  // 001FA051 inc word ptr [ebx]
    }
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) + 1u));  // 001FA054 inc byte ptr [eax]
loc_001FA056:
    SetLow8(c.eax, (c.eax & 0xFF) - (c.ebx & 0xFF));  // 001FA056 sub al, bl
    SetLow8(c.eax, (c.eax & 0xFF) - 0x3u);  // 001FA058 sub al, 0x03
    W8(c.ebx + 0x3u, uint8_t((c.eax & 0xFF)));  // 001FA05A mov byte ptr [ebx+0x03], al
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 001FA05D movsx eax, al
    W8(c.eax + c.ebx * 1 + 0x4u, uint8_t(0x0u));  // 001FA060 mov byte ptr [eax+ebx*1+0x04], 0x00
loc_001FA065:
    c.eax = R32(c.ebp - 0x4u);  // 001FA065 mov eax, [ebp-0x04]
loc_001FA068:
    c.edi = Pop(c);  // 001FA068 pop edi
    c.esi = Pop(c);  // 001FA069 pop esi
    c.ebx = Pop(c);  // 001FA06A pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001FA06B leave
    return Ret(c);  // 001FA06C ret
loc_001FA06D:
    if (uint32_t(R8(c.eax)) != 0x30u) goto loc_001FA077;  // 001FA070 jnz 0x001FA077
    c.eax = c.eax - 1u;  // 001FA072 dec eax
loc_001FA073:
    if (c.eax >= c.ecx) goto loc_001FA06D;  // 001FA075 jnb 0x001FA06D
loc_001FA077:
    if (c.eax >= c.ecx) goto loc_001FA056;  // 001FA079 jnb 0x001FA056
    W8(c.ecx, uint8_t(0x30u));  // 001FA07B mov byte ptr [ecx], 0x30
loc_001FA07E:
    W16(c.ebx, uint16_t(uint32_t(R16(c.ebx)) & 0x0u));  // 001FA07E and word ptr [ebx], 0x00
    c.eax = 0u;  // 001FA082 xor eax, eax
    W8(c.ebx + 0x2u, uint8_t(0x20u));  // 001FA084 mov byte ptr [ebx+0x02], 0x20
    W8(c.ebx + 0x3u, uint8_t(0x1u));  // 001FA088 mov byte ptr [ebx+0x03], 0x01
    W8(c.ebx + 0x5u, uint8_t(0x0u));  // 001FA08C mov byte ptr [ebx+0x05], 0x00
    c.eax = c.eax + 1u;  // 001FA090 inc eax
    goto loc_001FA068;  // 001FA091 jmp 0x001FA068
}

// CRT_strlwr: strlwr: 'A'..'Z' turned to lower case in place; the string returned
void CRT_strlwr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 001FA3B2 mov eax, [esp+0x04]
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = c.eax;  // 001FA3B9 mov edx, eax
    if (ua == ub) goto loc_001FA3D4;  // 001FA3BB jz 0x001FA3D4
loc_001FA3BD:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 001FA3BD mov cl, byte ptr [edx]
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_001FA3CE;  // 001FA3C2 jl 0x001FA3CE
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_001FA3CE;  // 001FA3C7 jnle 0x001FA3CE
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 001FA3C9 add cl, 0x20
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 001FA3CC mov byte ptr [edx], cl
loc_001FA3CE:
    c.edx = c.edx + 1u;  // 001FA3CE inc edx
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_001FA3BD;  // 001FA3D2 jnz 0x001FA3BD
loc_001FA3D4:
    return Ret(c);  // 001FA3D4 ret
}

// CRT_strupr: strupr: 'a'..'z' turned to upper case in place; the string returned
void CRT_strupr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 001FA3D5 mov eax, [esp+0x04]
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = c.eax;  // 001FA3DC mov edx, eax
    if (ua == ub) goto loc_001FA3F7;  // 001FA3DE jz 0x001FA3F7
loc_001FA3E0:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 001FA3E0 mov cl, byte ptr [edx]
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x61u)) goto loc_001FA3F1;  // 001FA3E5 jl 0x001FA3F1
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x7Au)) goto loc_001FA3F1;  // 001FA3EA jnle 0x001FA3F1
    SetLow8(c.ecx, (c.ecx & 0xFF) - 0x20u);  // 001FA3EC sub cl, 0x20
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 001FA3EF mov byte ptr [edx], cl
loc_001FA3F1:
    c.edx = c.edx + 1u;  // 001FA3F1 inc edx
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_001FA3E0;  // 001FA3F5 jnz 0x001FA3E0
loc_001FA3F7:
    return Ret(c);  // 001FA3F7 ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(001E6F57) { Xapi_AnsiToWide4(ctx); }
DECOMP_FUNC(001E6F78) { Xapi_PackBytesAsWide(ctx); }
DECOMP_FUNC(001E705A) { Xapi_ReadKernelVar3088(ctx); }
DECOMP_FUNC(001E7767) { Xapi_SwapLastError(ctx); }
DECOMP_FUNC(001E7941) { Xapi_FindDataFromDirInfo(ctx); }
DECOMP_FUNC(001E8B6E) { HexDigitChar(ctx); }
DECOMP_FUNC(001EA25B) { Xapi_Get98F660(ctx); }
DECOMP_FUNC(001EA4EA) { Xapi_GetLaunchInfo(ctx); }
DECOMP_FUNC(001EAB91) { Xapi_CompareNames(ctx); }
DECOMP_FUNC(001EABD6) { Xapi_lstrcpyn(ctx); }
DECOMP_FUNC(001EEB29) { CRT_atol(ctx); }
DECOMP_FUNC(001EED48) { CRT_tolower_C(ctx); }
DECOMP_FUNC(001EEF49) { CRT_isalpha(ctx); }
DECOMP_FUNC(001EEF77) { CRT_isdigit(ctx); }
DECOMP_FUNC(001EEFC9) { CRT_isalnum(ctx); }
DECOMP_FUNC(001EF056) { CRT_atof(ctx); }
DECOMP_FUNC(001F08EE) { CRT_ControlToAbstract(ctx); }
DECOMP_FUNC(001F0BA8) { CRT_InitFpHandlers(ctx); }
DECOMP_FUNC(001F123F) { CRT_bsearch(ctx); }
DECOMP_FUNC(001F1343) { CRT_wcslen(ctx); }
DECOMP_FUNC(001F22E1) { CRT_SetUnwindRecord(ctx); }
DECOMP_FUNC(001F2399) { CRT_VectorDestructor(ctx); }
DECOMP_FUNC(001F23E1) { CRT_VectorDestructorUnwind(ctx); }
DECOMP_FUNC(001F248F) { CRT_wcsstr(ctx); }
DECOMP_FUNC(001F289D) { CRT_VectorConstructor(ctx); }
DECOMP_FUNC(001F28E7) { CRT_VectorConstructorUnwind(ctx); }
DECOMP_FUNC(001F327D) { CRT_isspace(ctx); }
DECOMP_FUNC(001F3553) { CRT_StrToDoubleRecord(ctx); }
DECOMP_FUNC(001F5D41) { CRT_DefaultFpControl(ctx); }
DECOMP_FUNC(001F6699) { CRT_ShiftStringRight(ctx); }
DECOMP_FUNC(001F67C3) { CRT_cftoe_Format(ctx); }
DECOMP_FUNC(001F686A) { CRT_cftoe_Prepare(ctx); }
DECOMP_FUNC(001F76B2) { CRT_CallTypeDestructor(ctx); }
DECOMP_FUNC(001F817D) { CRT_ClearCodePage(ctx); }
DECOMP_FUNC(001F81A8) { CRT_SetCodePage(ctx); }
DECOMP_FUNC(001F8478) { CRT_IsMantissaZeroFrom(ctx); }
DECOMP_FUNC(001F84AA) { CRT_RoundMantissa(ctx); }
DECOMP_FUNC(001F84F7) { CRT_RoundMantissaTo(ctx); }
DECOMP_FUNC(001F8569) { CRT_CopyMantissa(ctx); }
DECOMP_FUNC(001F8584) { CRT_IsMantissaZero(ctx); }
DECOMP_FUNC(001F859D) { CRT_ShiftMantissaRight(ctx); }
DECOMP_FUNC(001F8786) { CRT_ld12tod(ctx); }
DECOMP_FUNC(001F87C9) { CRT_atodbl(ctx); }
DECOMP_FUNC(001F953F) { CRT_DoubleToLd12(ctx); }
DECOMP_FUNC(001F95F9) { CRT_DoubleToDecimal(ctx); }
DECOMP_FUNC(001F9791) { CRT_AddWithCarry(ctx); }
DECOMP_FUNC(001F97B2) { CRT_Add96(ctx); }
DECOMP_FUNC(001F983E) { CRT_Shr96(ctx); }
DECOMP_FUNC(001F986B) { CRT_DigitsToLd12(ctx); }
DECOMP_FUNC(001F9B5B) { CRT_MultiplyPow10(ctx); }
DECOMP_FUNC(001F9E1C) { CRT_Ld12ToDecimal(ctx); }
DECOMP_FUNC(001FA3B2) { CRT_strlwr(ctx); }
DECOMP_FUNC(001FA3D5) { CRT_strupr(ctx); }
