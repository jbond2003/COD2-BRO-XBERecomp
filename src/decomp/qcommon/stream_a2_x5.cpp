// qcommon/stream: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Stream_ReadInt (000557C0)
// Stream_ReadInt and Stream_ReadUInt: four bytes read from the stream (its read at vtable +4) into the game's own
// stack slot (slot: the caller's ecx pushed there first, so a short read leaves that), byte-swapped when 0x902269 is
// set. ecx the value and edx as the read and the swap leave them
void Stream_ReadInt(X86Context& c) {
    Push(c, c.ecx);  // 000557C0 push ecx
    c.eax = R32(c.ecx);  // 000557C1 mov eax, [ecx]
    Push(c, 0x4u);  // 000557C3 push 0x04
    c.edx = c.esp + 0x4u;  // 000557C5 lea edx, [esp+0x04]
    Push(c, c.edx);  // 000557C9 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x000557CD);  // 000557CA call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 000557CD mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 000557D4 jz 0x000557F4
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 000557D6 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 000557D9 mov cl, byte ptr [esp+0x03]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x2u)));  // 000557DD mov dl, byte ptr [esp+0x02]
        W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 000557E1 mov byte ptr [esp+0x03], al
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1u)));  // 000557E5 mov al, byte ptr [esp+0x01]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 000557E9 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.edx & 0xFF)));  // 000557EC mov byte ptr [esp+0x01], dl
        W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 000557F0 mov byte ptr [esp+0x02], al
    }
    c.eax = R32(c.esp);  // 000557F4 mov eax, [esp]
    c.ecx = Pop(c);  // 000557F7 pop ecx
    return Ret(c);  // 000557F8 ret
}

// Stream_ReadInt_00055800 (00055800)
// Stream_ReadInt and Stream_ReadUInt: four bytes read from the stream (its read at vtable +4) into the game's own
// stack slot (slot: the caller's ecx pushed there first, so a short read leaves that), byte-swapped when 0x902269 is
// set. ecx the value and edx as the read and the swap leave them
void Stream_ReadInt_00055800(X86Context& c) {
    Push(c, c.ecx);  // 00055800 push ecx
    c.eax = R32(c.ecx);  // 00055801 mov eax, [ecx]
    Push(c, 0x4u);  // 00055803 push 0x04
    c.edx = c.esp + 0x4u;  // 00055805 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00055809 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005580D);  // 0005580A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 0005580D mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 00055814 jz 0x00055834
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 00055816 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 00055819 mov cl, byte ptr [esp+0x03]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x2u)));  // 0005581D mov dl, byte ptr [esp+0x02]
        W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 00055821 mov byte ptr [esp+0x03], al
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1u)));  // 00055825 mov al, byte ptr [esp+0x01]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00055829 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.edx & 0xFF)));  // 0005582C mov byte ptr [esp+0x01], dl
        W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 00055830 mov byte ptr [esp+0x02], al
    }
    c.eax = R32(c.esp);  // 00055834 mov eax, [esp]
    c.ecx = Pop(c);  // 00055837 pop ecx
    return Ret(c);  // 00055838 ret
}

// Stream_ReadFloat (00055840)
// Stream_ReadFloat: as Stream_ReadInt, the four bytes then loaded onto the x87 stack (fld). ecx the bits and edx as
// the read and the swap leave them; returns eax as the game leaves it (the read's, its low byte the swap flag or,
// swapped, the value's second byte)
void Stream_ReadFloat(X86Context& c) {
    Push(c, c.ecx);  // 00055840 push ecx
    c.eax = R32(c.ecx);  // 00055841 mov eax, [ecx]
    Push(c, 0x4u);  // 00055843 push 0x04
    c.edx = c.esp + 0x4u;  // 00055845 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00055849 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0005584D);  // 0005584A call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 0005584D mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 00055854 jz 0x00055874
        SetLow8(c.eax, uint32_t(R8(c.esp)));  // 00055856 mov al, byte ptr [esp]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3u)));  // 00055859 mov cl, byte ptr [esp+0x03]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x2u)));  // 0005585D mov dl, byte ptr [esp+0x02]
        W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 00055861 mov byte ptr [esp+0x03], al
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1u)));  // 00055865 mov al, byte ptr [esp+0x01]
        W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00055869 mov byte ptr [esp], cl
        W8(c.esp + 0x1u, uint8_t((c.edx & 0xFF)));  // 0005586C mov byte ptr [esp+0x01], dl
        W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 00055870 mov byte ptr [esp+0x02], al
    }
    x87_push(c, double(F(c.esp)));  // 00055874 fld [esp]
    c.ecx = Pop(c);  // 00055877 pop ecx
    return Ret(c);  // 00055878 ret
}

// Stream_ReadString (00055880)
// Stream_ReadString (buf, len, max): a length read as Stream_ReadInt into the game's own slot (e - 4, the caller's
// ecx first) and stored at *len, then that many bytes read one at a time (into the game's argument slot for len,
// e + 8), the first max kept in buf; buf ended with a 0 when there is room. `e` the stack pointer at entry. Returns
// buf when the 0 was written, else the length (as *len holds it after the last read)
void Stream_ReadString(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00055880 push ecx
    Push(c, c.ebx);  // 00055881 push ebx
    Push(c, c.ebp);  // 00055882 push ebp
    Push(c, c.esi);  // 00055883 push esi
    Push(c, c.edi);  // 00055884 push edi
    c.edi = c.ecx;  // 00055885 mov edi, ecx
    c.eax = R32(c.edi);  // 00055887 mov eax, [edi]
    Push(c, 0x4u);  // 00055889 push 0x04
    c.ecx = c.esp + 0x14u;  // 0005588B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0005588F push ecx
    c.ecx = c.edi;  // 00055890 mov ecx, edi
    CallAt(c, R32(c.eax + 0x4u), 0x00055895);  // 00055892 call [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(0x902269u)));  // 00055895 mov al, byte ptr [0x00902269]
    if ((c.eax & 0xFF) != 0) {  // 0005589C jz 0x000558BE
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0005589E mov al, byte ptr [esp+0x10]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x13u)));  // 000558A2 mov dl, byte ptr [esp+0x13]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x12u)));  // 000558A6 mov cl, byte ptr [esp+0x12]
        W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 000558AA mov byte ptr [esp+0x13], al
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x11u)));  // 000558AE mov al, byte ptr [esp+0x11]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 000558B2 mov byte ptr [esp+0x10], dl
        W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 000558B6 mov byte ptr [esp+0x11], cl
        W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 000558BA mov byte ptr [esp+0x12], al
    }
    c.eax = R32(c.esp + 0x10u);  // 000558BE mov eax, [esp+0x10]
    c.ebp = R32(c.esp + 0x1Cu);  // 000558C2 mov ebp, [esp+0x1C]
    c.ebx = R32(c.esp + 0x20u);  // 000558C6 mov ebx, [esp+0x20]
    c.esi = 0u;  // 000558CA xor esi, esi
    ua = c.eax;
    W32(c.ebp, c.eax);  // 000558CE mov [ebp], eax
    if (int32_t(ua) <= 0) goto loc_000558F8;  // 000558D1 jle 0x000558F8
loc_000558D3:
    c.edx = R32(c.edi);  // 000558D3 mov edx, [edi]
    Push(c, 0x1u);  // 000558D5 push 0x01
    c.eax = c.esp + 0x20u;  // 000558D7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 000558DB push eax
    c.ecx = c.edi;  // 000558DC mov ecx, edi
    CallAt(c, R32(c.edx + 0x4u), 0x000558E1);  // 000558DE call [edx+0x04]
    if (int32_t(c.esi) < int32_t(c.ebx)) {  // 000558E3 jnl 0x000558F0
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 000558E5 mov cl, byte ptr [esp+0x1C]
        c.edx = R32(c.esp + 0x18u);  // 000558E9 mov edx, [esp+0x18]
        W8(c.esi + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 000558ED mov byte ptr [esi+edx*1], cl
    }
    c.eax = R32(c.ebp);  // 000558F0 mov eax, [ebp]
    c.esi = c.esi + 1u;  // 000558F3 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_000558D3;  // 000558F6 jl 0x000558D3
loc_000558F8:
    if (int32_t(c.esi) < int32_t(c.ebx)) {  // 000558FA jnl 0x00055904
        c.eax = R32(c.esp + 0x18u);  // 000558FC mov eax, [esp+0x18]
        W8(c.esi + c.eax * 1, uint8_t(0x0u));  // 00055900 mov byte ptr [esi+eax*1], 0x00
    }
    c.edi = Pop(c);  // 00055904 pop edi
    c.esi = Pop(c);  // 00055905 pop esi
    c.ebp = Pop(c);  // 00055906 pop ebp
    c.ebx = Pop(c);  // 00055907 pop ebx
    c.ecx = Pop(c);  // 00055908 pop ecx
    return Ret(c, 0xC);  // 00055909 ret 0x0C
}

// Pack_RelocateChain (00055AB0)
// Pack_RelocateChain: a chain of words to relocate, from p (in eax) on: each packed word (bits in ebx) says what to
// add to its own address to make it a pointer, and how far on the next word is (0 ends the chain). The game's two
// words of locals are its frame's, below the return address
void Pack_RelocateChain(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00055AB0 sub esp, 0x08
    Push(c, c.esi);  // 00055AB3 push esi
    Push(c, c.edi);  // 00055AB4 push edi
    c.esi = c.eax;  // 00055AB5 mov esi, eax
    c.edi = 0u;  // 00055AB7 xor edi, edi
    // 00055AB9 lea esp, [esp] (filler)
loc_00055AC0:
    c.eax = c.esp + 0xCu;  // 00055AC0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00055AC4 push eax
    c.ecx = c.esp + 0xCu;  // 00055AC5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00055AC9 push ecx
    W32(c.esp + 0x10u, c.edi);  // 00055ACA mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 00055ACE mov [esp+0x14], edi
    c.edx = R32(c.esi);  // 00055AD2 mov edx, [esi]
    Push(c, c.ebx);  // 00055AD4 push ebx
    Push(c, c.edx);  // 00055AD5 push edx
    CallAt(c, 0x00055B40, 0x00055ADB);  // 00055AD6 call 0x00055B40
    c.eax = R32(c.esp + 0x18u);  // 00055ADB mov eax, [esp+0x18]
    c.eax = c.eax + c.esi;  // 00055ADF add eax, esi
    W32(c.esi, c.eax);  // 00055AE1 mov [esi], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00055AE3 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 00055AE7 add esp, 0x10
    c.esi = c.esi + c.eax;  // 00055AEA add esi, eax
    if (c.eax != c.edi) goto loc_00055AC0;  // 00055AEE jnz 0x00055AC0
    c.edi = Pop(c);  // 00055AF0 pop edi
    c.esi = Pop(c);  // 00055AF1 pop esi
    c.esp = c.esp + 0x8u;  // 00055AF2 add esp, 0x08
    return Ret(c);  // 00055AF5 ret
}

// Pack_RelocateTable (00055B00)
// Pack_RelocateTable: a pack's relocation table (count +0, the table +4) moved by base: its address relocated, then
// each chain after the first word (the bits of the packed words) relocated from base on
void Pack_RelocateTable(X86Context& c) {
    Push(c, c.ebx);  // 00055B00 push ebx
    Push(c, c.ebp);  // 00055B01 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00055B02 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00055B06 push esi
    c.esi = c.ecx;  // 00055B07 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 00055B09 mov ecx, [esi+0x04]
    c.ecx = c.ecx + c.ebp;  // 00055B0C add ecx, ebp
    c.eax = c.ecx;  // 00055B0E mov eax, ecx
    W32(c.esi + 0x4u, c.ecx);  // 00055B10 mov [esi+0x04], ecx
    c.ebx = R32(c.eax);  // 00055B13 mov ebx, [eax]
    c.eax = R32(c.esi);  // 00055B15 mov eax, [esi]
    Push(c, c.edi);  // 00055B17 push edi
    c.edi = 0x1u;  // 00055B18 mov edi, 0x01
    if (c.eax <= c.edi) goto loc_00055B35;  // 00055B1F jbe 0x00055B35
loc_00055B21:
    c.ecx = R32(c.esi + 0x4u);  // 00055B21 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx + c.edi * 4);  // 00055B24 mov eax, [ecx+edi*4]
    c.eax = c.eax + c.ebp;  // 00055B27 add eax, ebp
    CallAt(c, 0x00055AB0, 0x00055B2E);  // 00055B29 call 0x00055AB0
    c.eax = R32(c.esi);  // 00055B2E mov eax, [esi]
    c.edi = c.edi + 1u;  // 00055B30 inc edi
    if (c.edi < c.eax) goto loc_00055B21;  // 00055B33 jb 0x00055B21
loc_00055B35:
    c.edi = Pop(c);  // 00055B35 pop edi
    c.esi = Pop(c);  // 00055B36 pop esi
    c.ebp = Pop(c);  // 00055B37 pop ebp
    c.ebx = Pop(c);  // 00055B38 pop ebx
    return Ret(c, 0x4);  // 00055B39 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000557C0) { decomp::exact::Stream_ReadInt(ctx); }
DECOMP_FUNC(00055800) { decomp::exact::Stream_ReadInt_00055800(ctx); }
DECOMP_FUNC(00055840) { decomp::exact::Stream_ReadFloat(ctx); }
DECOMP_FUNC(00055880) { decomp::exact::Stream_ReadString(ctx); }
DECOMP_FUNC(00055AB0) { decomp::exact::Pack_RelocateChain(ctx); }
DECOMP_FUNC(00055B00) { decomp::exact::Pack_RelocateTable(ctx); }
