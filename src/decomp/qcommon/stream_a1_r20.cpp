// qcommon / stream, agent 1 round 20: the stream reader's typed reads (with the big-endian swap) and the float scale, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their callees and data.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// StreamReader_ReadU8 (00055640): (ecx the reader) one byte read through its vtable +4 (buffer, 1); returned in al
void StreamReader_ReadU8(X86Context& c) {
    Push(c, c.ecx);  // 00055640 push ecx
    c.eax = R32(c.ecx);  // 00055641 mov eax, [ecx]
    Push(c, 0x1u);  // 00055643 push 0x01
    c.edx = c.esp + 0x7u;  // 00055645 lea edx, [esp+0x07]
    Push(c, c.edx);  // 00055649 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005564D);  // 0005564A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3u)));  // 0005564D mov al, byte ptr [esp+0x03]
    c.ecx = Pop(c);  // 00055651 pop ecx
    return Ret(c);  // 00055652 ret
}

// StreamReader_ReadS8 (00055660): (ecx the reader) one signed byte read through its vtable +4; returned in al
void StreamReader_ReadS8(X86Context& c) {
    Push(c, c.ecx);  // 00055660 push ecx
    c.eax = R32(c.ecx);  // 00055661 mov eax, [ecx]
    Push(c, 0x1u);  // 00055663 push 0x01
    c.edx = c.esp + 0x7u;  // 00055665 lea edx, [esp+0x07]
    Push(c, c.edx);  // 00055669 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005566D);  // 0005566A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3u)));  // 0005566D mov al, byte ptr [esp+0x03]
    c.ecx = Pop(c);  // 00055671 pop ecx
    return Ret(c);  // 00055672 ret
}

// StreamReader_ReadU8To (00055680): (ecx the reader; out, ret 4) one byte read through its vtable +4 and stored at out
void StreamReader_ReadU8To(X86Context& c) {
    Push(c, c.ecx);  // 00055680 push ecx
    c.eax = R32(c.ecx);  // 00055681 mov eax, [ecx]
    Push(c, 0x1u);  // 00055683 push 0x01
    c.edx = c.esp + 0x7u;  // 00055685 lea edx, [esp+0x07]
    Push(c, c.edx);  // 00055689 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005568D);  // 0005568A call [eax+0x04]
    c.eax = R32(c.esp + 0x8u);  // 0005568D mov eax, [esp+0x08]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 00055691 mov cl, byte ptr [esp+0x03]
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00055695 mov byte ptr [eax], cl
    c.ecx = Pop(c);  // 00055697 pop ecx
    return Ret(c, 0x4);  // 00055698 ret 0x04
}

// StreamReader_ReadS8To (000556A0): (ecx the reader; out, ret 4) one signed byte read through its vtable +4 and stored at out
void StreamReader_ReadS8To(X86Context& c) {
    Push(c, c.ecx);  // 000556A0 push ecx
    c.eax = R32(c.ecx);  // 000556A1 mov eax, [ecx]
    Push(c, 0x1u);  // 000556A3 push 0x01
    c.edx = c.esp + 0x7u;  // 000556A5 lea edx, [esp+0x07]
    Push(c, c.edx);  // 000556A9 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x000556AD);  // 000556AA call [eax+0x04]
    c.eax = R32(c.esp + 0x8u);  // 000556AD mov eax, [esp+0x08]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 000556B1 mov cl, byte ptr [esp+0x03]
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 000556B5 mov byte ptr [eax], cl
    c.ecx = Pop(c);  // 000556B7 pop ecx
    return Ret(c, 0x4);  // 000556B8 ret 0x04
}

// StreamReader_ReadU16 (000556C0): (ecx the reader) two bytes read through its vtable +4, swapped when the stream is big-endian (0x902269); returned in ax
void StreamReader_ReadU16(X86Context& c) {
    Push(c, c.ecx);  // 000556C0 push ecx
    c.eax = R32(c.ecx);  // 000556C1 mov eax, [ecx]
    Push(c, 0x2u);  // 000556C3 push 0x02
    c.edx = c.esp + 0x4u;  // 000556C5 lea edx, [esp+0x04]
    Push(c, c.edx);  // 000556C9 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x000556CD);  // 000556CA call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 000556CD mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 000556D4 jz 0x000556E4
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 000556D6 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1u)));  // 000556D9 mov cl, byte ptr [esp+0x01]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 000556DD mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.eax & 0xFF)));  // 000556E0 mov byte ptr [esp+0x01], al
    }
    SetLow16(c.eax, uint32_t(R16(c.esp)));  // 000556E4 mov ax, word ptr [esp]
    c.ecx = Pop(c);  // 000556E8 pop ecx
    return Ret(c);  // 000556E9 ret
}

// StreamReader_ReadS16 (000556F0): (ecx the reader) two bytes read through its vtable +4, swapped when the stream is big-endian (0x902269); returned in ax
void StreamReader_ReadS16(X86Context& c) {
    Push(c, c.ecx);  // 000556F0 push ecx
    c.eax = R32(c.ecx);  // 000556F1 mov eax, [ecx]
    Push(c, 0x2u);  // 000556F3 push 0x02
    c.edx = c.esp + 0x4u;  // 000556F5 lea edx, [esp+0x04]
    Push(c, c.edx);  // 000556F9 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x000556FD);  // 000556FA call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 000556FD mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 00055704 jz 0x00055714
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 00055706 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1u)));  // 00055709 mov cl, byte ptr [esp+0x01]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 0005570D mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.eax & 0xFF)));  // 00055710 mov byte ptr [esp+0x01], al
    }
    SetLow16(c.eax, uint32_t(R16(c.esp)));  // 00055714 mov ax, word ptr [esp]
    c.ecx = Pop(c);  // 00055718 pop ecx
    return Ret(c);  // 00055719 ret
}

// StreamReader_ReadU16To (00055720): (ecx the reader; out, ret 4) two bytes read, swapped when big-endian (0x902269), stored at out
void StreamReader_ReadU16To(X86Context& c) {
    Push(c, c.ecx);  // 00055720 push ecx
    c.eax = R32(c.ecx);  // 00055721 mov eax, [ecx]
    Push(c, 0x2u);  // 00055723 push 0x02
    c.edx = c.esp + 0x4u;  // 00055725 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00055729 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005572D);  // 0005572A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 0005572D mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 00055734 jz 0x00055753
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 00055736 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1u)));  // 00055739 mov cl, byte ptr [esp+0x01]
        c.edx = R32(c.esp + 0x8u);  // 0005573D mov edx, [esp+0x08]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00055741 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.eax & 0xFF)));  // 00055744 mov byte ptr [esp+0x01], al
        SetLow16(c.eax, uint32_t(R16(c.esp)));  // 00055748 mov ax, word ptr [esp]
        W16(c.edx, uint16_t((c.eax & 0xFFFF)));  // 0005574C mov word ptr [edx], ax
        c.ecx = Pop(c);  // 0005574F pop ecx
        return Ret(c, 0x4);  // 00055750 ret 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 00055753 mov ecx, [esp+0x08]
    SetLow16(c.edx, uint32_t(R16(c.esp)));  // 00055757 mov dx, word ptr [esp]
    W16(c.ecx, uint16_t((c.edx & 0xFFFF)));  // 0005575B mov word ptr [ecx], dx
    c.ecx = Pop(c);  // 0005575E pop ecx
    return Ret(c, 0x4);  // 0005575F ret 0x04
}

// StreamReader_ReadS16To (00055770): (ecx the reader; out, ret 4) two signed bytes read, swapped when big-endian (0x902269), stored at out
void StreamReader_ReadS16To(X86Context& c) {
    Push(c, c.ecx);  // 00055770 push ecx
    c.eax = R32(c.ecx);  // 00055771 mov eax, [ecx]
    Push(c, 0x2u);  // 00055773 push 0x02
    c.edx = c.esp + 0x4u;  // 00055775 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00055779 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005577D);  // 0005577A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 0005577D mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 00055784 jz 0x000557A3
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 00055786 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1u)));  // 00055789 mov cl, byte ptr [esp+0x01]
        c.edx = R32(c.esp + 0x8u);  // 0005578D mov edx, [esp+0x08]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00055791 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.eax & 0xFF)));  // 00055794 mov byte ptr [esp+0x01], al
        SetLow16(c.eax, uint32_t(R16(c.esp)));  // 00055798 mov ax, word ptr [esp]
        W16(c.edx, uint16_t((c.eax & 0xFFFF)));  // 0005579C mov word ptr [edx], ax
        c.ecx = Pop(c);  // 0005579F pop ecx
        return Ret(c, 0x4);  // 000557A0 ret 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 000557A3 mov ecx, [esp+0x08]
    SetLow16(c.edx, uint32_t(R16(c.esp)));  // 000557A7 mov dx, word ptr [esp]
    W16(c.ecx, uint16_t((c.edx & 0xFFFF)));  // 000557AB mov word ptr [ecx], dx
    c.ecx = Pop(c);  // 000557AE pop ecx
    return Ret(c, 0x4);  // 000557AF ret 0x04
}

// StreamReader_ReadU32To (00055910): (ecx the reader; out, ret 4) four bytes read, reversed when big-endian (0x902269), stored at out
void StreamReader_ReadU32To(X86Context& c) {
    Push(c, c.ecx);  // 00055910 push ecx
    c.eax = R32(c.ecx);  // 00055911 mov eax, [ecx]
    Push(c, 0x4u);  // 00055913 push 0x04
    c.edx = c.esp + 0x4u;  // 00055915 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00055919 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005591D);  // 0005591A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 0005591D mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 00055924 jz 0x00055951
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 00055926 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 00055929 mov cl, byte ptr [esp+0x03]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x2u)));  // 0005592D mov dl, byte ptr [esp+0x02]
        W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 00055931 mov byte ptr [esp+0x03], al
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1u)));  // 00055935 mov al, byte ptr [esp+0x01]
        W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 00055939 mov byte ptr [esp+0x02], al
        c.eax = R32(c.esp + 0x8u);  // 0005593D mov eax, [esp+0x08]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00055941 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.edx & 0xFF)));  // 00055944 mov byte ptr [esp+0x01], dl
        c.ecx = R32(c.esp);  // 00055948 mov ecx, [esp]
        W32(c.eax, c.ecx);  // 0005594B mov [eax], ecx
        c.ecx = Pop(c);  // 0005594D pop ecx
        return Ret(c, 0x4);  // 0005594E ret 0x04
    }
    c.edx = R32(c.esp + 0x8u);  // 00055951 mov edx, [esp+0x08]
    c.eax = R32(c.esp);  // 00055955 mov eax, [esp]
    W32(c.edx, c.eax);  // 00055958 mov [edx], eax
    c.ecx = Pop(c);  // 0005595A pop ecx
    return Ret(c, 0x4);  // 0005595B ret 0x04
}

// StreamReader_ReadS32To (00055960): (ecx the reader; out, ret 4) a signed word read, reversed when big-endian (0x902269), stored at out
void StreamReader_ReadS32To(X86Context& c) {
    Push(c, c.ecx);  // 00055960 push ecx
    c.eax = R32(c.ecx);  // 00055961 mov eax, [ecx]
    Push(c, 0x4u);  // 00055963 push 0x04
    c.edx = c.esp + 0x4u;  // 00055965 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00055969 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005596D);  // 0005596A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 0005596D mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 00055974 jz 0x000559A1
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 00055976 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 00055979 mov cl, byte ptr [esp+0x03]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x2u)));  // 0005597D mov dl, byte ptr [esp+0x02]
        W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 00055981 mov byte ptr [esp+0x03], al
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1u)));  // 00055985 mov al, byte ptr [esp+0x01]
        W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 00055989 mov byte ptr [esp+0x02], al
        c.eax = R32(c.esp + 0x8u);  // 0005598D mov eax, [esp+0x08]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00055991 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.edx & 0xFF)));  // 00055994 mov byte ptr [esp+0x01], dl
        c.ecx = R32(c.esp);  // 00055998 mov ecx, [esp]
        W32(c.eax, c.ecx);  // 0005599B mov [eax], ecx
        c.ecx = Pop(c);  // 0005599D pop ecx
        return Ret(c, 0x4);  // 0005599E ret 0x04
    }
    c.edx = R32(c.esp + 0x8u);  // 000559A1 mov edx, [esp+0x08]
    c.eax = R32(c.esp);  // 000559A5 mov eax, [esp]
    W32(c.edx, c.eax);  // 000559A8 mov [edx], eax
    c.ecx = Pop(c);  // 000559AA pop ecx
    return Ret(c, 0x4);  // 000559AB ret 0x04
}

// StreamReader_ReadFloatTo (000559B0): (ecx the reader; out, ret 4) a float read, reversed when big-endian (0x902269), stored at out through xmm0
void StreamReader_ReadFloatTo(X86Context& c) {
    Push(c, c.ecx);  // 000559B0 push ecx
    c.eax = R32(c.ecx);  // 000559B1 mov eax, [ecx]
    Push(c, 0x4u);  // 000559B3 push 0x04
    c.edx = c.esp + 0x4u;  // 000559B5 lea edx, [esp+0x04]
    Push(c, c.edx);  // 000559B9 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x000559BD);  // 000559BA call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 000559BD mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 000559C4 jz 0x000559F5
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 000559C6 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 000559C9 mov cl, byte ptr [esp+0x03]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x2u)));  // 000559CD mov dl, byte ptr [esp+0x02]
        W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 000559D1 mov byte ptr [esp+0x03], al
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1u)));  // 000559D5 mov al, byte ptr [esp+0x01]
        W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 000559D9 mov byte ptr [esp+0x02], al
        c.eax = R32(c.esp + 0x8u);  // 000559DD mov eax, [esp+0x08]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 000559E1 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.edx & 0xFF)));  // 000559E4 mov byte ptr [esp+0x01], dl
        LoadSS(c, 0, R32(c.esp));  // 000559E8 movss xmm0, dword ptr [esp]
        W32(c.eax, c.xmm[0].u[0]);  // 000559ED movss [eax], xmm0
        c.ecx = Pop(c);  // 000559F1 pop ecx
        return Ret(c, 0x4);  // 000559F2 ret 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 000559F5 mov ecx, [esp+0x08]
    LoadSS(c, 0, R32(c.esp));  // 000559F9 movss xmm0, dword ptr [esp]
    W32(c.ecx, c.xmm[0].u[0]);  // 000559FE movss [ecx], xmm0
    c.ecx = Pop(c);  // 00055A02 pop ecx
    return Ret(c, 0x4);  // 00055A03 ret 0x04
}

// StreamReader_ReadWordTo (00055A10): (ecx the reader; out, ret 4) another four-byte read (the enum and handle reads), reversed when big-endian (0x902269), stored at out
void StreamReader_ReadWordTo(X86Context& c) {
    Push(c, c.ecx);  // 00055A10 push ecx
    c.eax = R32(c.ecx);  // 00055A11 mov eax, [ecx]
    Push(c, 0x4u);  // 00055A13 push 0x04
    c.edx = c.esp + 0x4u;  // 00055A15 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00055A19 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x00055A1D);  // 00055A1A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 00055A1D mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 00055A24 jz 0x00055A51
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 00055A26 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 00055A29 mov cl, byte ptr [esp+0x03]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x2u)));  // 00055A2D mov dl, byte ptr [esp+0x02]
        W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 00055A31 mov byte ptr [esp+0x03], al
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1u)));  // 00055A35 mov al, byte ptr [esp+0x01]
        W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 00055A39 mov byte ptr [esp+0x02], al
        c.eax = R32(c.esp + 0x8u);  // 00055A3D mov eax, [esp+0x08]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00055A41 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.edx & 0xFF)));  // 00055A44 mov byte ptr [esp+0x01], dl
        c.ecx = R32(c.esp);  // 00055A48 mov ecx, [esp]
        W32(c.eax, c.ecx);  // 00055A4B mov [eax], ecx
        c.ecx = Pop(c);  // 00055A4D pop ecx
        return Ret(c, 0x4);  // 00055A4E ret 0x04
    }
    c.edx = R32(c.esp + 0x8u);  // 00055A51 mov edx, [esp+0x08]
    c.eax = R32(c.esp);  // 00055A55 mov eax, [esp]
    W32(c.edx, c.eax);  // 00055A58 mov [edx], eax
    c.ecx = Pop(c);  // 00055A5A pop ecx
    return Ret(c, 0x4);  // 00055A5B ret 0x04
}

// helpers for 00055BB0
// helpers the drafts below use (in the file's anonymous namespace)
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// Stream_ScaleToU16 (00055BB0): (a float) the float times 65535 (0x83EEEC) truncated (_ftol, jumped to)
void Stream_ScaleToU16(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00055BB0 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EEECu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00055BB4 fmul [0x0083EEEC]
    return Jump(c, 0x001F0BF4);  // 00055BBA jmp 0x001F0BF4
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00055640) { decomp::StreamReader_ReadU8(ctx); }
DECOMP_FUNC(00055660) { decomp::StreamReader_ReadS8(ctx); }
DECOMP_FUNC(00055680) { decomp::StreamReader_ReadU8To(ctx); }
DECOMP_FUNC(000556A0) { decomp::StreamReader_ReadS8To(ctx); }
DECOMP_FUNC(000556C0) { decomp::StreamReader_ReadU16(ctx); }
DECOMP_FUNC(000556F0) { decomp::StreamReader_ReadS16(ctx); }
DECOMP_FUNC(00055720) { decomp::StreamReader_ReadU16To(ctx); }
DECOMP_FUNC(00055770) { decomp::StreamReader_ReadS16To(ctx); }
DECOMP_FUNC(00055910) { decomp::StreamReader_ReadU32To(ctx); }
DECOMP_FUNC(00055960) { decomp::StreamReader_ReadS32To(ctx); }
DECOMP_FUNC(000559B0) { decomp::StreamReader_ReadFloatTo(ctx); }
DECOMP_FUNC(00055A10) { decomp::StreamReader_ReadWordTo(ctx); }
DECOMP_FUNC(00055BB0) { decomp::Stream_ScaleToU16(ctx); }
