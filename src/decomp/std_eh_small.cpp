// Small container functions with C++ exception frames: list and vector construction, map tree heads, brush set
// copies. Each keeps the game's SEH frame (fs:[0]) and its state slot as the game leaves them.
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

// NameMap_NewNode: a name map node (0x2c bytes from Z_Malloc) made from the three arguments (0x158e0), under its SEH frame; the node returned (ret 0xc)
void NameMap_NewNode(X86Context& c) {
    Push(c, c.ebp);  // 000155D0 push ebp
    c.ebp = c.esp;  // 000155D1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 000155D3 push 0xFFFFFFFF
    Push(c, 0x372570u);  // 000155D5 push 0x372570
    c.eax = R32(c.fs_base);  // 000155DA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 000155E0 push eax
    W32(c.fs_base, c.esp);  // 000155E1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 000155E8 sub esp, 0x0C
    Push(c, c.ebx);  // 000155EB push ebx
    Push(c, c.esi);  // 000155EC push esi
    Push(c, c.edi);  // 000155ED push edi
    W32(c.ebp - 0x10u, c.esp);  // 000155EE mov [ebp-0x10], esp
    Push(c, 0x2Cu);  // 000155F1 push 0x2C
    CallAt(c, 0x00042C10, 0x000155F8);  // 000155F3 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 000155F8 add esp, 0x04
    c.esi = c.eax;  // 000155FB mov esi, eax
    W32(c.ebp - 0x14u, c.esi);  // 000155FD mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00015600 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00015607 mov [ebp-0x18], esi
    if (c.esi != 0) {  // 0001560C jz 0x0001561C
        c.eax = R32(c.ebp + 0x10u);  // 0001560E mov eax, [ebp+0x10]
        c.edx = R32(c.ebp + 0xCu);  // 00015611 mov edx, [ebp+0x0C]
        c.ecx = R32(c.ebp + 0x8u);  // 00015614 mov ecx, [ebp+0x08]
        CallAt(c, 0x000158E0, 0x0001561C);  // 00015617 call 0x000158E0
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0001561C mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = c.esi;  // 00015623 mov eax, esi
    c.ecx = R32(c.ebp - 0xCu);  // 00015625 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00015628 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0001562F pop edi
    c.esi = Pop(c);  // 00015630 pop esi
    c.ebx = Pop(c);  // 00015631 pop ebx
    c.esp = c.ebp;  // 00015632 mov esp, ebp
    c.ebp = Pop(c);  // 00015634 pop ebp
    return Ret(c, 0xC);  // 00015635 ret 0x0C
}

// PtrVector_CopyConstruct: a pointer vector (first argument) made as a copy of the count of words given: storage of count*4 bytes (0x42c10, after the length check 0x156f0) filled by 0x28ed0, under its SEH frame (ret 8)
void PtrVector_CopyConstruct(X86Context& c) {
    Push(c, c.ebp);  // 00015650 push ebp
    c.ebp = c.esp;  // 00015651 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00015653 push 0xFFFFFFFF
    Push(c, 0x372A70u);  // 00015655 push 0x372A70
    c.eax = R32(c.fs_base);  // 0001565A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00015660 push eax
    W32(c.fs_base, c.esp);  // 00015661 mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00015668 push ecx
    Push(c, c.ebx);  // 00015669 push ebx
    Push(c, c.esi);  // 0001566A push esi
    Push(c, c.edi);  // 0001566B push edi
    W32(c.ebp - 0x10u, c.esp);  // 0001566C mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0001566F mov esi, ecx
    c.ebx = R32(c.ebp + 0x8u);  // 00015671 mov ebx, [ebp+0x08]
    c.eax = 0u;  // 00015674 xor eax, eax
    W32(c.ebx + 0x4u, c.eax);  // 00015676 mov [ebx+0x04], eax
    W32(c.ebx + 0x8u, c.eax);  // 00015679 mov [ebx+0x08], eax
    W32(c.ebx + 0xCu, c.eax);  // 0001567C mov [ebx+0x0C], eax
    if (c.esi != c.eax) {  // 00015681 jz 0x000156C1
        if (c.esi > 0x3FFFFFFFu) {  // 00015689 jbe 0x00015690
            CallAt(c, 0x000156F0, 0x00015690);  // 0001568B call 0x000156F0
        }
        c.edi = c.esi * 4;  // 00015690 lea edi, [esi*4]
        Push(c, c.edi);  // 00015697 push edi
        CallAt(c, 0x00042C10, 0x0001569D);  // 00015698 call 0x00042C10
        c.esp = c.esp + 0x4u;  // 0001569D add esp, 0x04
        W32(c.ebx + 0x4u, c.eax);  // 000156A0 mov [ebx+0x04], eax
        W32(c.ebx + 0x8u, c.eax);  // 000156A3 mov [ebx+0x08], eax
        c.edi = c.edi + c.eax;  // 000156A6 add edi, eax
        W32(c.ebx + 0xCu, c.edi);  // 000156A8 mov [ebx+0x0C], edi
        W32(c.ebp - 0x4u, 0x0u);  // 000156AB mov dword ptr [ebp-0x04], 0x00
        Push(c, c.ebx);  // 000156B2 push ebx
        c.edx = R32(c.ebp + 0xCu);  // 000156B3 mov edx, [ebp+0x0C]
        c.edi = R32(c.ebx + 0x4u);  // 000156B6 mov edi, [ebx+0x04]
        CallAt(c, 0x00028ED0, 0x000156BE);  // 000156B9 call 0x00028ED0
        W32(c.ebx + 0x8u, c.eax);  // 000156BE mov [ebx+0x08], eax
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 000156C1 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 000156C8 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 000156CB mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 000156D2 pop edi
    c.esi = Pop(c);  // 000156D3 pop esi
    c.ebx = Pop(c);  // 000156D4 pop ebx
    c.esp = c.ebp;  // 000156D5 mov esp, ebp
    c.ebp = Pop(c);  // 000156D7 pop ebp
    return Ret(c, 0x8);  // 000156D8 ret 0x08
}

// BrushSet_Assign: a brush set (first argument) made a copy of ecx's: its vector resized (0x28a50), two words, its list cleared and refilled from the source's (0x15810, 0x23260), its flag byte, then its vector copied, under its SEH frame
void BrushSet_Assign(X86Context& c) {
    Push(c, c.ebp);  // 0001FDF0 push ebp
    c.ebp = c.esp;  // 0001FDF1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0001FDF3 push 0xFFFFFFFF
    Push(c, 0x372A60u);  // 0001FDF5 push 0x372A60
    c.eax = R32(c.fs_base);  // 0001FDFA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0001FE00 push eax
    W32(c.fs_base, c.esp);  // 0001FE01 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0001FE08 sub esp, 0x28
    Push(c, c.ebx);  // 0001FE0B push ebx
    Push(c, c.esi);  // 0001FE0C push esi
    Push(c, c.edi);  // 0001FE0D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0001FE0E mov [ebp-0x10], esp
    c.ebx = c.ecx;  // 0001FE11 mov ebx, ecx
    c.edi = R32(c.ebp + 0x8u);  // 0001FE13 mov edi, [ebp+0x08]
    c.esi = R32(c.edi + 0x8u);  // 0001FE16 mov esi, [edi+0x08]
    c.eax = R32(c.ebx + 0x14u);  // 0001FE19 mov eax, [ebx+0x14]
    if (c.eax == 0) {  // 0001FE1E jnz 0x0001FE24
        c.ecx = 0u;  // 0001FE20 xor ecx, ecx
        goto loc_0001FE2C;  // 0001FE22 jmp 0x0001FE2C
    }
    c.ecx = R32(c.ebx + 0x18u);  // 0001FE24 mov ecx, [ebx+0x18]
    c.ecx = c.ecx - c.eax;  // 0001FE27 sub ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0001FE29 sar ecx, 0x02
loc_0001FE2C:
    c.edx = c.edi + 0x10u;  // 0001FE2C lea edx, [edi+0x10]
    Push(c, c.esi);  // 0001FE2F push esi
    CallAt(c, 0x00028A50, 0x0001FE35);  // 0001FE30 call 0x00028A50
    c.eax = R32(c.ebx + 0x20u);  // 0001FE35 mov eax, [ebx+0x20]
    W32(c.edi + 0x20u, c.eax);  // 0001FE38 mov [edi+0x20], eax
    c.ecx = R32(c.ebx + 0x24u);  // 0001FE3B mov ecx, [ebx+0x24]
    W32(c.edi + 0x24u, c.ecx);  // 0001FE3E mov [edi+0x24], ecx
    c.esi = c.edi + 0x4u;  // 0001FE41 lea esi, [edi+0x04]
    CallAt(c, 0x00015810, 0x0001FE49);  // 0001FE44 call 0x00015810
    W32(c.ebp - 0x4u, 0x0u);  // 0001FE49 mov dword ptr [ebp-0x04], 0x00
    c.eax = R32(c.ebx + 0x8u);  // 0001FE50 mov eax, [ebx+0x08]
    c.ecx = c.eax;  // 0001FE53 mov ecx, eax
    W32(c.ebp - 0x1Cu, c.ecx);  // 0001FE55 mov [ebp-0x1C], ecx
    W32(c.ebp - 0x20u, c.ecx);  // 0001FE58 mov [ebp-0x20], ecx
    W32(c.ebp - 0x24u, c.eax);  // 0001FE5B mov [ebp-0x24], eax
    c.eax = R32(c.eax);  // 0001FE5E mov eax, [eax]
    W32(c.ebp - 0x28u, c.eax);  // 0001FE60 mov [ebp-0x28], eax
    W32(c.ebp - 0x2Cu, c.eax);  // 0001FE63 mov [ebp-0x2C], eax
    c.edx = R32(c.edi + 0x8u);  // 0001FE66 mov edx, [edi+0x08]
    W32(c.ebp - 0x30u, c.edx);  // 0001FE69 mov [ebp-0x30], edx
    W32(c.ebp - 0x34u, c.edx);  // 0001FE6C mov [ebp-0x34], edx
    Push(c, c.ecx);  // 0001FE6F push ecx
    Push(c, c.eax);  // 0001FE70 push eax
    Push(c, c.edx);  // 0001FE71 push edx
    Push(c, c.esi);  // 0001FE72 push esi
    CallAt(c, 0x00023260, 0x0001FE78);  // 0001FE73 call 0x00023260
    SetLow8(c.edx, uint32_t(R8(c.ebx)));  // 0001FE78 mov dl, byte ptr [ebx]
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 0001FE7A mov byte ptr [edi], dl
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0001FE7C mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = R32(c.edi + 0x8u);  // 0001FE83 mov eax, [edi+0x08]
    c.edx = R32(c.ebx + 0x8u);  // 0001FE86 mov edx, [ebx+0x08]
    c.esi = R32(c.edx);  // 0001FE89 mov esi, [edx]
    c.edx = 0u;  // 0001FE8B xor edx, edx
loc_0001FE8D:
    c.ecx = R32(c.eax);  // 0001FE8D mov ecx, [eax]
    W32(c.ebp - 0x14u, c.ecx);  // 0001FE8F mov [ebp-0x14], ecx
loc_0001FE92:
    c.ecx = R32(c.edi + 0x14u);  // 0001FE92 mov ecx, [edi+0x14]
    if (c.ecx == 0) goto loc_0001FEF6;  // 0001FE97 jz 0x0001FEF6
    c.eax = R32(c.edi + 0x18u);  // 0001FE99 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0001FE9C sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0001FE9E sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0001FEF6;  // 0001FEA3 jnb 0x0001FEF6
    c.ecx = c.edx * 4;  // 0001FEA5 lea ecx, [edx*4]
    c.eax = R32(c.ebx + 0x14u);  // 0001FEAC mov eax, [ebx+0x14]
    c.eax = c.eax + c.ecx;  // 0001FEAF add eax, ecx
    if (c.esi == R32(c.eax)) {  // 0001FEB3 jnz 0x0001FEC2
        c.eax = R32(c.edi + 0x14u);  // 0001FEB5 mov eax, [edi+0x14]
        c.eax = c.eax + c.ecx;  // 0001FEB8 add eax, ecx
        c.ecx = R32(c.ebp - 0x14u);  // 0001FEBA mov ecx, [ebp-0x14]
        W32(c.eax, c.ecx);  // 0001FEBD mov [eax], ecx
        c.edx = c.edx + 1u;  // 0001FEBF inc edx
        goto loc_0001FE92;  // 0001FEC0 jmp 0x0001FE92
    }
    c.eax = R32(c.ebp - 0x14u);  // 0001FEC2 mov eax, [ebp-0x14]
    c.esi = R32(c.esi);  // 0001FEC5 mov esi, [esi]
    goto loc_0001FE8D;  // 0001FEC7 jmp 0x0001FE8D
loc_0001FEF6:
    c.ecx = R32(c.ebp - 0xCu);  // 0001FEF6 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0001FEF9 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0001FF00 pop edi
    c.esi = Pop(c);  // 0001FF01 pop esi
    c.ebx = Pop(c);  // 0001FF02 pop ebx
    c.esp = c.ebp;  // 0001FF03 mov esp, ebp
    c.ebp = Pop(c);  // 0001FF05 pop ebp
    return Ret(c, 0x4);  // 0001FF06 ret 0x04
}

// StringMapTree_NewHead: the head node of a string map's tree (0x68 bytes): its three links cleared, colour black (+0x64 = 1) and the nil flag (+0x65) clear, under its SEH frame
void StringMapTree_NewHead(X86Context& c) {
    Push(c, c.ebp);  // 00021A00 push ebp
    c.ebp = c.esp;  // 00021A01 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00021A03 push 0xFFFFFFFF
    Push(c, 0x372540u);  // 00021A05 push 0x372540
    c.eax = R32(c.fs_base);  // 00021A0A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00021A10 push eax
    W32(c.fs_base, c.esp);  // 00021A11 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00021A18 sub esp, 0x24
    Push(c, c.ebx);  // 00021A1B push ebx
    Push(c, c.esi);  // 00021A1C push esi
    Push(c, c.edi);  // 00021A1D push edi
    W32(c.ebp - 0x10u, c.esp);  // 00021A1E mov [ebp-0x10], esp
    Push(c, 0x68u);  // 00021A21 push 0x68
    CallAt(c, 0x00042C10, 0x00021A28);  // 00021A23 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00021A28 add esp, 0x04
    W32(c.ebp - 0x18u, c.eax);  // 00021A2B mov [ebp-0x18], eax
    c.edx = 0u;  // 00021A2E xor edx, edx
    W32(c.ebp - 0x4u, c.edx);  // 00021A30 mov [ebp-0x04], edx
    W32(c.ebp - 0x1Cu, c.edx);  // 00021A33 mov [ebp-0x1C], edx
    W32(c.ebp - 0x20u, c.eax);  // 00021A36 mov [ebp-0x20], eax
    if (c.eax != c.edx) {  // 00021A3B jz 0x00021A3F
        W32(c.eax, c.edx);  // 00021A3D mov [eax], edx
    }
    c.ebx = 0x1u;  // 00021A3F mov ebx, 0x01
    W32(c.ebp - 0x14u, c.ebx);  // 00021A44 mov [ebp-0x14], ebx
    W32(c.ebp - 0x24u, c.edx);  // 00021A47 mov [ebp-0x24], edx
    c.ecx = c.eax + 0x4u;  // 00021A4A lea ecx, [eax+0x04]
    W32(c.ebp - 0x28u, c.ecx);  // 00021A4D mov [ebp-0x28], ecx
    if (c.ecx != c.edx) {  // 00021A52 jz 0x00021A56
        W32(c.ecx, c.edx);  // 00021A54 mov [ecx], edx
    }
    W32(c.ebp - 0x14u, 0x2u);  // 00021A56 mov dword ptr [ebp-0x14], 0x02
    W32(c.ebp - 0x2Cu, c.edx);  // 00021A5D mov [ebp-0x2C], edx
    c.ecx = c.eax + 0x8u;  // 00021A60 lea ecx, [eax+0x08]
    W32(c.ebp - 0x30u, c.ecx);  // 00021A63 mov [ebp-0x30], ecx
    if (c.ecx != c.edx) {  // 00021A68 jz 0x00021A6C
        W32(c.ecx, c.edx);  // 00021A6A mov [ecx], edx
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00021A6C mov dword ptr [ebp-0x04], 0xFFFFFFFF
    W8(c.eax + 0x64u, uint8_t((c.ebx & 0xFF)));  // 00021A73 mov byte ptr [eax+0x64], bl
    W8(c.eax + 0x65u, uint8_t((c.edx & 0xFF)));  // 00021A76 mov byte ptr [eax+0x65], dl
    c.ecx = R32(c.ebp - 0xCu);  // 00021A79 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00021A7C mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00021A83 pop edi
    c.esi = Pop(c);  // 00021A84 pop esi
    c.ebx = Pop(c);  // 00021A85 pop ebx
    c.esp = c.ebp;  // 00021A86 mov esp, ebp
    c.ebp = Pop(c);  // 00021A88 pop ebp
    return Ret(c);  // 00021A89 ret
}

// StringSetTree_NewHead: the same for a string set's tree (0x30 bytes, flags at +0x2c)
void StringSetTree_NewHead(X86Context& c) {
    Push(c, c.ebp);  // 00021EE0 push ebp
    c.ebp = c.esp;  // 00021EE1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00021EE3 push 0xFFFFFFFF
    Push(c, 0x372530u);  // 00021EE5 push 0x372530
    c.eax = R32(c.fs_base);  // 00021EEA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00021EF0 push eax
    W32(c.fs_base, c.esp);  // 00021EF1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00021EF8 sub esp, 0x24
    Push(c, c.ebx);  // 00021EFB push ebx
    Push(c, c.esi);  // 00021EFC push esi
    Push(c, c.edi);  // 00021EFD push edi
    W32(c.ebp - 0x10u, c.esp);  // 00021EFE mov [ebp-0x10], esp
    Push(c, 0x30u);  // 00021F01 push 0x30
    CallAt(c, 0x00042C10, 0x00021F08);  // 00021F03 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00021F08 add esp, 0x04
    W32(c.ebp - 0x18u, c.eax);  // 00021F0B mov [ebp-0x18], eax
    c.edx = 0u;  // 00021F0E xor edx, edx
    W32(c.ebp - 0x4u, c.edx);  // 00021F10 mov [ebp-0x04], edx
    W32(c.ebp - 0x1Cu, c.edx);  // 00021F13 mov [ebp-0x1C], edx
    W32(c.ebp - 0x20u, c.eax);  // 00021F16 mov [ebp-0x20], eax
    if (c.eax != c.edx) {  // 00021F1B jz 0x00021F1F
        W32(c.eax, c.edx);  // 00021F1D mov [eax], edx
    }
    c.ebx = 0x1u;  // 00021F1F mov ebx, 0x01
    W32(c.ebp - 0x14u, c.ebx);  // 00021F24 mov [ebp-0x14], ebx
    W32(c.ebp - 0x24u, c.edx);  // 00021F27 mov [ebp-0x24], edx
    c.ecx = c.eax + 0x4u;  // 00021F2A lea ecx, [eax+0x04]
    W32(c.ebp - 0x28u, c.ecx);  // 00021F2D mov [ebp-0x28], ecx
    if (c.ecx != c.edx) {  // 00021F32 jz 0x00021F36
        W32(c.ecx, c.edx);  // 00021F34 mov [ecx], edx
    }
    W32(c.ebp - 0x14u, 0x2u);  // 00021F36 mov dword ptr [ebp-0x14], 0x02
    W32(c.ebp - 0x2Cu, c.edx);  // 00021F3D mov [ebp-0x2C], edx
    c.ecx = c.eax + 0x8u;  // 00021F40 lea ecx, [eax+0x08]
    W32(c.ebp - 0x30u, c.ecx);  // 00021F43 mov [ebp-0x30], ecx
    if (c.ecx != c.edx) {  // 00021F48 jz 0x00021F4C
        W32(c.ecx, c.edx);  // 00021F4A mov [ecx], edx
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00021F4C mov dword ptr [ebp-0x04], 0xFFFFFFFF
    W8(c.eax + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00021F53 mov byte ptr [eax+0x2C], bl
    W8(c.eax + 0x2Du, uint8_t((c.edx & 0xFF)));  // 00021F56 mov byte ptr [eax+0x2D], dl
    c.ecx = R32(c.ebp - 0xCu);  // 00021F59 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00021F5C mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00021F63 pop edi
    c.esi = Pop(c);  // 00021F64 pop esi
    c.ebx = Pop(c);  // 00021F65 pop ebx
    c.esp = c.ebp;  // 00021F66 mov esp, ebp
    c.ebp = Pop(c);  // 00021F68 pop ebp
    return Ret(c);  // 00021F69 ret
}

// List_InsertRange8: the nodes of a list range (third argument up to the fourth) inserted in turn before the position given (0x15760), under its SEH frame (ret 0x14)
void List_InsertRange8(X86Context& c) {
    Push(c, c.ebp);  // 000233F0 push ebp
    c.ebp = c.esp;  // 000233F1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 000233F3 push 0xFFFFFFFF
    Push(c, 0x372A50u);  // 000233F5 push 0x372A50
    c.eax = R32(c.fs_base);  // 000233FA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00023400 push eax
    W32(c.fs_base, c.esp);  // 00023401 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00023408 sub esp, 0x0C
    Push(c, c.ebx);  // 0002340B push ebx
    Push(c, c.esi);  // 0002340C push esi
    Push(c, c.edi);  // 0002340D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0002340E mov [ebp-0x10], esp
    c.ebx = R32(c.ebp + 0x8u);  // 00023411 mov ebx, [ebp+0x08]
    c.esi = R32(c.ebp + 0x10u);  // 00023414 mov esi, [ebp+0x10]
    W32(c.ebp - 0x14u, c.esi);  // 00023417 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0002341A mov dword ptr [ebp-0x04], 0x00
    c.edi = R32(c.ebp + 0xCu);  // 00023421 mov edi, [ebp+0x0C]
loc_00023424:
    if (c.esi != R32(c.ebp + 0x14u)) {  // 00023427 jz 0x0002343A
        c.ecx = c.esi + 0x8u;  // 00023429 lea ecx, [esi+0x08]
        Push(c, c.edi);  // 0002342C push edi
        Push(c, c.ebx);  // 0002342D push ebx
        CallAt(c, 0x00015760, 0x00023433);  // 0002342E call 0x00015760
        c.esi = R32(c.esi);  // 00023433 mov esi, [esi]
        W32(c.ebp + 0x10u, c.esi);  // 00023435 mov [ebp+0x10], esi
        goto loc_00023424;  // 00023438 jmp 0x00023424
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0002343A mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 00023441 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00023444 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0002344B pop edi
    c.esi = Pop(c);  // 0002344C pop esi
    c.ebx = Pop(c);  // 0002344D pop ebx
    c.esp = c.ebp;  // 0002344E mov esp, ebp
    c.ebp = Pop(c);  // 00023450 pop ebp
    return Ret(c, 0x14);  // 00023451 ret 0x14
}

// PtrVector_CopyConstruct2: the same as PtrVector_CopyConstruct, a second copy (ret 8)
void PtrVector_CopyConstruct2(X86Context& c) {
    Push(c, c.ebp);  // 00028BD0 push ebp
    c.ebp = c.esp;  // 00028BD1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00028BD3 push 0xFFFFFFFF
    Push(c, 0x3728D0u);  // 00028BD5 push 0x3728D0
    c.eax = R32(c.fs_base);  // 00028BDA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00028BE0 push eax
    W32(c.fs_base, c.esp);  // 00028BE1 mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00028BE8 push ecx
    Push(c, c.ebx);  // 00028BE9 push ebx
    Push(c, c.esi);  // 00028BEA push esi
    Push(c, c.edi);  // 00028BEB push edi
    W32(c.ebp - 0x10u, c.esp);  // 00028BEC mov [ebp-0x10], esp
    c.esi = c.ecx;  // 00028BEF mov esi, ecx
    c.ebx = R32(c.ebp + 0x8u);  // 00028BF1 mov ebx, [ebp+0x08]
    c.eax = 0u;  // 00028BF4 xor eax, eax
    W32(c.ebx + 0x4u, c.eax);  // 00028BF6 mov [ebx+0x04], eax
    W32(c.ebx + 0x8u, c.eax);  // 00028BF9 mov [ebx+0x08], eax
    W32(c.ebx + 0xCu, c.eax);  // 00028BFC mov [ebx+0x0C], eax
    if (c.esi != c.eax) {  // 00028C01 jz 0x00028C41
        if (c.esi > 0x3FFFFFFFu) {  // 00028C09 jbe 0x00028C10
            CallAt(c, 0x000156F0, 0x00028C10);  // 00028C0B call 0x000156F0
        }
        c.edi = c.esi * 4;  // 00028C10 lea edi, [esi*4]
        Push(c, c.edi);  // 00028C17 push edi
        CallAt(c, 0x00042C10, 0x00028C1D);  // 00028C18 call 0x00042C10
        c.esp = c.esp + 0x4u;  // 00028C1D add esp, 0x04
        W32(c.ebx + 0x4u, c.eax);  // 00028C20 mov [ebx+0x04], eax
        W32(c.ebx + 0x8u, c.eax);  // 00028C23 mov [ebx+0x08], eax
        c.edi = c.edi + c.eax;  // 00028C26 add edi, eax
        W32(c.ebx + 0xCu, c.edi);  // 00028C28 mov [ebx+0x0C], edi
        W32(c.ebp - 0x4u, 0x0u);  // 00028C2B mov dword ptr [ebp-0x04], 0x00
        Push(c, c.ebx);  // 00028C32 push ebx
        c.edx = R32(c.ebp + 0xCu);  // 00028C33 mov edx, [ebp+0x0C]
        c.edi = R32(c.ebx + 0x4u);  // 00028C36 mov edi, [ebx+0x04]
        CallAt(c, 0x00028ED0, 0x00028C3E);  // 00028C39 call 0x00028ED0
        W32(c.ebx + 0x8u, c.eax);  // 00028C3E mov [ebx+0x08], eax
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00028C41 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 00028C48 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028C4B mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028C52 pop edi
    c.esi = Pop(c);  // 00028C53 pop esi
    c.ebx = Pop(c);  // 00028C54 pop ebx
    c.esp = c.ebp;  // 00028C55 mov esp, ebp
    c.ebp = Pop(c);  // 00028C57 pop ebp
    return Ret(c, 0x8);  // 00028C58 ret 0x08
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(000155D0) { NameMap_NewNode(ctx); }
DECOMP_FUNC(00015650) { PtrVector_CopyConstruct(ctx); }
DECOMP_FUNC(0001FDF0) { BrushSet_Assign(ctx); }
DECOMP_FUNC(00021A00) { StringMapTree_NewHead(ctx); }
DECOMP_FUNC(00021EE0) { StringSetTree_NewHead(ctx); }
DECOMP_FUNC(000233F0) { List_InsertRange8(ctx); }
DECOMP_FUNC(00028BD0) { PtrVector_CopyConstruct2(ctx); }
