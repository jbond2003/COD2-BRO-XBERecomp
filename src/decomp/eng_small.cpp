// Small engine functions: the renderer's (ngl) materials, textures, fonts, vertex buffers and render lists, the
// animation library's (NAL) small methods, memory pools, and other helpers of the engine below the game.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// MovieScreen_DeletingDtor: a front-end screen that may play a movie, destroyed: vtable 0x82905c, the movie stopped (0x316320) when one plays (0x95f454) and the flag 0x95f91a cleared, the child at +0x1c deleted, the base destructor (0x314790), and the memory freed (0x428d0) when bit 0 of the argument is set (ret 4)
void MovieScreen_DeletingDtor(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(0x95F454u);  // 00013750 mov eax, [0x0095F454]
    flags_a = c.eax;  // 00013755 test eax, eax
    Push(c, c.esi);  // 00013757 push esi
    c.esi = c.ecx;  // 00013758 mov esi, ecx
    W32(c.esi, 0x82905Cu);  // 0001375A mov dword ptr [esi], 0x82905C
    if (flags_a != 0) {  // 00013760 jz 0x0001376C
        Push(c, 0x1u);  // 00013762 push 0x01
        CallAt(c, 0x00316320, 0x00013769);  // 00013764 call 0x00316320
        c.esp = c.esp + 0x4u;  // 00013769 add esp, 0x04
    }
    W8(0x95F91Au, uint8_t(0x0u));  // 0001376C mov byte ptr [0x0095F91A], 0x00
    c.ecx = R32(c.esi + 0x1Cu);  // 00013773 mov ecx, [esi+0x1C]
    // test ecx, ecx
    if (c.ecx != 0) {  // 00013778 jz 0x00013780
        c.eax = R32(c.ecx);  // 0001377A mov eax, [ecx]
        Push(c, 0x1u);  // 0001377C push 0x01
        CallAt(c, R32(c.eax), 0x00013780);  // 0001377E call [eax]
    }
    c.ecx = c.esi;  // 00013780 mov ecx, esi
    CallAt(c, 0x00314790, 0x00013787);  // 00013782 call 0x00314790
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0001378C jz 0x00013797
        Push(c, c.esi);  // 0001378E push esi
        CallAt(c, 0x000428D0, 0x00013794);  // 0001378F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013794 add esp, 0x04
    }
    c.eax = c.esi;  // 00013797 mov eax, esi
    c.esi = Pop(c);  // 00013799 pop esi
    return Ret(c, 0x4);  // 0001379A ret 0x04
}

// std_list_IncSize_36: a std::list's size (+8, list in edx) grown by ecx, the length_error "list<T> too long" thrown past 0x71c71c7 elements of 36 bytes
void std_list_IncSize_36(X86Context& c) {
    c.eax = R32(c.edx + 0x8u);  // 000151F0 mov eax, [edx+0x08]
    c.esp = c.esp - 0x44u;  // 000151F3 sub esp, 0x44
    Push(c, c.esi);  // 000151F6 push esi
    c.esi = 0x71C71C7u;  // 000151F7 mov esi, 0x71C71C7
    c.esi = c.esi - c.eax;  // 000151FC sub esi, eax
    // cmp esi, ecx
    if (c.esi < c.ecx) {  // 00015200 jnb 0x0001526C
        Push(c, c.ebx);  // 00015202 push ebx
        Push(c, 0x10u);  // 00015203 push 0x10
        c.ebx = 0u;  // 00015205 xor ebx, ebx
        c.esi = 0xFu;  // 00015207 mov esi, 0x0F
        Push(c, 0x831848u);  // 0001520C push 0x831848
        c.ecx = c.esp + 0x10u;  // 00015211 lea ecx, [esp+0x10]
        W32(c.esp + 0x28u, c.esi);  // 00015215 mov [esp+0x28], esi
        W32(c.esp + 0x24u, c.ebx);  // 00015219 mov [esp+0x24], ebx
        W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0001521D mov [esp+0x14], bl
        CallAt(c, 0x00015920, 0x00015226);  // 00015221 call 0x00015920
        c.ecx = c.esp + 0x24u;  // 00015226 lea ecx, [esp+0x24]
        CallAt(c, 0x001EF700, 0x0001522F);  // 0001522A call 0x001EF700
        Push(c, 0xFFFFFFFFu);  // 0001522F push 0xFFFFFFFF
        Push(c, c.ebx);  // 00015231 push ebx
        c.eax = c.esp + 0x10u;  // 00015232 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00015236 push eax
        c.ecx = c.esp + 0x3Cu;  // 00015237 lea ecx, [esp+0x3C]
        W32(c.esp + 0x30u, 0x7F6748u);  // 0001523B mov dword ptr [esp+0x30], 0x7F6748
        W32(c.esp + 0x54u, c.esi);  // 00015243 mov [esp+0x54], esi
        W32(c.esp + 0x50u, c.ebx);  // 00015247 mov [esp+0x50], ebx
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0001524B mov [esp+0x40], bl
        CallAt(c, 0x00014CE0, 0x00015254);  // 0001524F call 0x00014CE0
        Push(c, 0x895AF4u);  // 00015254 push 0x895AF4
        c.ecx = c.esp + 0x28u;  // 00015259 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0001525D push ecx
        W32(c.esp + 0x2Cu, 0x7F7784u);  // 0001525E mov dword ptr [esp+0x2C], 0x7F7784
        CallAt(c, 0x001F2302, 0x0001526B);  // 00015266 call 0x001F2302
        c.ebx = Pop(c);  // 0001526B pop ebx
    }
    c.eax = c.eax + c.ecx;  // 0001526C add eax, ecx
    W32(c.edx + 0x8u, c.eax);  // 0001526E mov [edx+0x08], eax
    c.esi = Pop(c);  // 00015271 pop esi
    c.esp = c.esp + 0x44u;  // 00015272 add esp, 0x44
    return Ret(c);  // 00015275 ret
}

// Handle_GetNameString38: the script string at +0x38 of the object a 16-bit handle names (pool 0x95f4f4: block handle>>9, slot handle&0x1ff of 0x80 bytes), through the hook at 0x8d20e8 when one is set; the empty string for a null or bad handle (the string is returned in the first argument)
void Handle_GetNameString38(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00016090 mov ecx, [esp+0x08]
    flags_a = (c.ecx & 0xFFFF);  // 00016094 test cx, cx
    Push(c, c.esi);  // 00016097 push esi
    if (flags_a != 0) {  // 00016098 jz 0x00016130
        // cmp cx, 0xFFFF
        if (((c.ecx & 0xFFFF) & 0xFFFFu) == (0xFFFFu & 0xFFFFu)) {  // 000160A3 jz 0x00016130
            c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016134 push 0x00
            c.ecx = c.esi;  // 00016136 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
            c.eax = c.esi;  // 0001613D mov eax, esi
            c.esi = Pop(c);  // 0001613F pop esi
            return Ret(c);  // 00016140 ret
        }
        c.edx = R32(0x95F4F4u);  // 000160A9 mov edx, [0x0095F4F4]
        c.eax = 0u;  // 000160AF xor eax, eax
        SetLow16(c.eax, (c.ecx & 0xFFFF));  // 000160B1 mov ax, cx
        SetLow16(c.eax, ((c.eax & 0xFFFF) >> 0x9u));  // 000160B4 shr ax, 0x09
        c.eax = c.eax - 1u;  // 000160B8 dec eax
        c.eax = (c.eax & 0xFFFF);  // 000160B9 movzx eax, ax
        c.eax = R32(c.edx + c.eax * 4 + 0x8u);  // 000160BC mov eax, [edx+eax*4+0x08]
        // test eax, eax
        if (c.eax == 0) {  // 000160C2 jz 0x00016130
            c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016134 push 0x00
            c.ecx = c.esi;  // 00016136 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
            c.eax = c.esi;  // 0001613D mov eax, esi
            c.esi = Pop(c);  // 0001613F pop esi
            return Ret(c);  // 00016140 ret
        }
        c.edx = R32(c.eax + 0x10u);  // 000160C4 mov edx, [eax+0x10]
        c.esi = c.ecx;  // 000160C7 mov esi, ecx
        c.esi = c.esi & 0x1FFu;  // 000160C9 and esi, 0x1FF
        c.esi = c.esi << 0x7u;  // 000160CF shl esi, 0x07
        c.esi = c.esi + c.edx;  // 000160D2 add esi, edx
        if (c.esi == 0) {  // 000160D4 jz 0x00016130
            c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016134 push 0x00
            c.ecx = c.esi;  // 00016136 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
            c.eax = c.esi;  // 0001613D mov eax, esi
            c.esi = Pop(c);  // 0001613F pop esi
            return Ret(c);  // 00016140 ret
        }
        // cmp ecx, 0xFFFFFFFF
        if (c.ecx == 0xFFFFFFFFu) {  // 000160D9 jz 0x00016130
            c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016134 push 0x00
            c.ecx = c.esi;  // 00016136 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
            c.eax = c.esi;  // 0001613D mov eax, esi
            c.esi = Pop(c);  // 0001613F pop esi
            return Ret(c);  // 00016140 ret
        }
        Push(c, c.edi);  // 000160DB push edi
        c.edi = R32(0x8D20E8u);  // 000160DC mov edi, [0x008D20E8]
        // test edi, edi
        if (c.edi != 0) {  // 000160E4 jz 0x0001611C
            Push(c, 0x0u);  // 000160E6 push 0x00
            c.ecx = c.esp + 0x14u;  // 000160E8 lea ecx, [esp+0x14]
            CallAt(c, 0x0011D5D0, 0x000160F1);  // 000160EC call 0x0011D5D0
            c.eax = c.esp + 0x10u;  // 000160F1 lea eax, [esp+0x10]
            Push(c, c.eax);  // 000160F5 push eax
            Push(c, 0x38u);  // 000160F6 push 0x38
            Push(c, c.esi);  // 000160F8 push esi
            CallAt(c, c.edi, 0x000160FB);  // 000160F9 call edi
            c.esi = R32(c.esp + 0x18u);  // 000160FB mov esi, [esp+0x18]
            c.esp = c.esp + 0xCu;  // 000160FF add esp, 0x0C
            c.ecx = c.esp + 0x10u;  // 00016102 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 00016106 push ecx
            c.ecx = c.esi;  // 00016107 mov ecx, esi
            CallAt(c, 0x0011D5E0, 0x0001610E);  // 00016109 call 0x0011D5E0
            c.ecx = c.esp + 0x10u;  // 0001610E lea ecx, [esp+0x10]
            CallAt(c, 0x0011D640, 0x00016117);  // 00016112 call 0x0011D640
            c.edi = Pop(c);  // 00016117 pop edi
            c.eax = c.esi;  // 00016118 mov eax, esi
            c.esi = Pop(c);  // 0001611A pop esi
            return Ret(c);  // 0001611B ret
        }
        c.esi = c.esi + 0x38u;  // 0001611C add esi, 0x38
        Push(c, c.esi);  // 0001611F push esi
        c.esi = R32(c.esp + 0x10u);  // 00016120 mov esi, [esp+0x10]
        c.ecx = c.esi;  // 00016124 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001612B);  // 00016126 call 0x0011D5E0
        c.edi = Pop(c);  // 0001612B pop edi
        c.eax = c.esi;  // 0001612C mov eax, esi
        c.esi = Pop(c);  // 0001612E pop esi
        return Ret(c);  // 0001612F ret
    }
    c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00016134 push 0x00
    c.ecx = c.esi;  // 00016136 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
    c.eax = c.esi;  // 0001613D mov eax, esi
    c.esi = Pop(c);  // 0001613F pop esi
    return Ret(c);  // 00016140 ret
}

// Handle_GetNameString28: the same for the script string at +0x28 (hook 0x8d2170)
void Handle_GetNameString28(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(c.esp + 0x8u);  // 000168D0 mov ecx, [esp+0x08]
    flags_a = (c.ecx & 0xFFFF);  // 000168D4 test cx, cx
    Push(c, c.esi);  // 000168D7 push esi
    if (flags_a != 0) {  // 000168D8 jz 0x00016970
        // cmp cx, 0xFFFF
        if (((c.ecx & 0xFFFF) & 0xFFFFu) == (0xFFFFu & 0xFFFFu)) {  // 000168E3 jz 0x00016970
            c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016974 push 0x00
            c.ecx = c.esi;  // 00016976 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
            c.eax = c.esi;  // 0001697D mov eax, esi
            c.esi = Pop(c);  // 0001697F pop esi
            return Ret(c);  // 00016980 ret
        }
        c.edx = R32(0x95F4F4u);  // 000168E9 mov edx, [0x0095F4F4]
        c.eax = 0u;  // 000168EF xor eax, eax
        SetLow16(c.eax, (c.ecx & 0xFFFF));  // 000168F1 mov ax, cx
        SetLow16(c.eax, ((c.eax & 0xFFFF) >> 0x9u));  // 000168F4 shr ax, 0x09
        c.eax = c.eax - 1u;  // 000168F8 dec eax
        c.eax = (c.eax & 0xFFFF);  // 000168F9 movzx eax, ax
        c.eax = R32(c.edx + c.eax * 4 + 0x8u);  // 000168FC mov eax, [edx+eax*4+0x08]
        // test eax, eax
        if (c.eax == 0) {  // 00016902 jz 0x00016970
            c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016974 push 0x00
            c.ecx = c.esi;  // 00016976 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
            c.eax = c.esi;  // 0001697D mov eax, esi
            c.esi = Pop(c);  // 0001697F pop esi
            return Ret(c);  // 00016980 ret
        }
        c.edx = R32(c.eax + 0x10u);  // 00016904 mov edx, [eax+0x10]
        c.esi = c.ecx;  // 00016907 mov esi, ecx
        c.esi = c.esi & 0x1FFu;  // 00016909 and esi, 0x1FF
        c.esi = c.esi << 0x7u;  // 0001690F shl esi, 0x07
        c.esi = c.esi + c.edx;  // 00016912 add esi, edx
        if (c.esi == 0) {  // 00016914 jz 0x00016970
            c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016974 push 0x00
            c.ecx = c.esi;  // 00016976 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
            c.eax = c.esi;  // 0001697D mov eax, esi
            c.esi = Pop(c);  // 0001697F pop esi
            return Ret(c);  // 00016980 ret
        }
        // cmp ecx, 0xFFFFFFFF
        if (c.ecx == 0xFFFFFFFFu) {  // 00016919 jz 0x00016970
            c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016974 push 0x00
            c.ecx = c.esi;  // 00016976 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
            c.eax = c.esi;  // 0001697D mov eax, esi
            c.esi = Pop(c);  // 0001697F pop esi
            return Ret(c);  // 00016980 ret
        }
        Push(c, c.edi);  // 0001691B push edi
        c.edi = R32(0x8D2170u);  // 0001691C mov edi, [0x008D2170]
        // test edi, edi
        if (c.edi != 0) {  // 00016924 jz 0x0001695C
            Push(c, 0x0u);  // 00016926 push 0x00
            c.ecx = c.esp + 0x14u;  // 00016928 lea ecx, [esp+0x14]
            CallAt(c, 0x0011D5D0, 0x00016931);  // 0001692C call 0x0011D5D0
            c.eax = c.esp + 0x10u;  // 00016931 lea eax, [esp+0x10]
            Push(c, c.eax);  // 00016935 push eax
            Push(c, 0x28u);  // 00016936 push 0x28
            Push(c, c.esi);  // 00016938 push esi
            CallAt(c, c.edi, 0x0001693B);  // 00016939 call edi
            c.esi = R32(c.esp + 0x18u);  // 0001693B mov esi, [esp+0x18]
            c.esp = c.esp + 0xCu;  // 0001693F add esp, 0x0C
            c.ecx = c.esp + 0x10u;  // 00016942 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 00016946 push ecx
            c.ecx = c.esi;  // 00016947 mov ecx, esi
            CallAt(c, 0x0011D5E0, 0x0001694E);  // 00016949 call 0x0011D5E0
            c.ecx = c.esp + 0x10u;  // 0001694E lea ecx, [esp+0x10]
            CallAt(c, 0x0011D640, 0x00016957);  // 00016952 call 0x0011D640
            c.edi = Pop(c);  // 00016957 pop edi
            c.eax = c.esi;  // 00016958 mov eax, esi
            c.esi = Pop(c);  // 0001695A pop esi
            return Ret(c);  // 0001695B ret
        }
        c.esi = c.esi + 0x28u;  // 0001695C add esi, 0x28
        Push(c, c.esi);  // 0001695F push esi
        c.esi = R32(c.esp + 0x10u);  // 00016960 mov esi, [esp+0x10]
        c.ecx = c.esi;  // 00016964 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001696B);  // 00016966 call 0x0011D5E0
        c.edi = Pop(c);  // 0001696B pop edi
        c.eax = c.esi;  // 0001696C mov eax, esi
        c.esi = Pop(c);  // 0001696E pop esi
        return Ret(c);  // 0001696F ret
    }
    c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00016974 push 0x00
    c.ecx = c.esi;  // 00016976 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
    c.eax = c.esi;  // 0001697D mov eax, esi
    c.esi = Pop(c);  // 0001697F pop esi
    return Ret(c);  // 00016980 ret
}

// StringTable_GetString: the script string of entry N of the table at 0x95c228, or the empty string for -1 or an empty entry (returned in the first argument)
void StringTable_GetString(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(c.esp + 0x8u);  // 000169C0 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 000169C4 mov eax, [ecx*4+0x95C228]
    flags_a = c.eax;  // 000169CB test eax, eax
    Push(c, c.esi);  // 000169CD push esi
    if (flags_a != 0) {  // 000169CE jz 0x000169E5
        // cmp ecx, 0xFFFFFFFF
        if (c.ecx == 0xFFFFFFFFu) {  // 000169D3 jz 0x000169E5
            c.esi = R32(c.esp + 0x8u);  // 000169E5 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 000169E9 push 0x00
            c.ecx = c.esi;  // 000169EB mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x000169F2);  // 000169ED call 0x0011D5D0
            c.eax = c.esi;  // 000169F2 mov eax, esi
            c.esi = Pop(c);  // 000169F4 pop esi
            return Ret(c);  // 000169F5 ret
        }
        c.esi = R32(c.esp + 0x8u);  // 000169D5 mov esi, [esp+0x08]
        Push(c, c.eax);  // 000169D9 push eax
        c.ecx = c.esi;  // 000169DA mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x000169E1);  // 000169DC call 0x0011D5E0
        c.eax = c.esi;  // 000169E1 mov eax, esi
        c.esi = Pop(c);  // 000169E3 pop esi
        return Ret(c);  // 000169E4 ret
    }
    c.esi = R32(c.esp + 0x8u);  // 000169E5 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 000169E9 push 0x00
    c.ecx = c.esi;  // 000169EB mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x000169F2);  // 000169ED call 0x0011D5D0
    c.eax = c.esi;  // 000169F2 mov eax, esi
    c.esi = Pop(c);  // 000169F4 pop esi
    return Ret(c);  // 000169F5 ret
}

// ObjList_EraseRange: the nodes from the first argument up to the second unlinked in turn, the object of each (node-4) deleted through its vtable (delete flag 1)
void ObjList_EraseRange(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.ebx);  // 0001B580 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0001B581 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 0001B585 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001B586 mov esi, [esp+0x10]
    flags_a = c.esi; flags_b = c.ebx;  // 0001B58A cmp esi, ebx
    Push(c, c.edi);  // 0001B58C push edi
    c.edi = R32(c.esp + 0x10u);  // 0001B58D mov edi, [esp+0x10]
    if (flags_a != flags_b) {  // 0001B591 jz 0x0001B5B4
        do {
            flags_a = c.esi; flags_b = c.esi;  // 0001B593 test esi, esi
            c.eax = c.edi;  // 0001B595 mov eax, edi
            c.ecx = c.esi;  // 0001B597 mov ecx, esi
            if (int32_t((flags_a & flags_b)) != 0) {  // 0001B599 jz 0x0001B59F
                c.edi = c.esi;  // 0001B59B mov edi, esi
                c.esi = R32(c.esi);  // 0001B59D mov esi, [esi]
            }
            W32(c.esp + 0x14u, c.ecx);  // 0001B59F mov [esp+0x14], ecx
            c.ecx = c.eax - 0x4u;  // 0001B5A3 lea ecx, [eax-0x04]
            // test ecx, ecx
            if (c.ecx != 0) {  // 0001B5A8 jz 0x0001B5B0
                c.eax = R32(c.ecx);  // 0001B5AA mov eax, [ecx]
                Push(c, 0x1u);  // 0001B5AC push 0x01
                CallAt(c, R32(c.eax), 0x0001B5B0);  // 0001B5AE call [eax]
            }
            // cmp esi, ebx
        } while (c.esi != c.ebx);  // 0001B5B2 jnz 0x0001B593
    }
    c.edi = Pop(c);  // 0001B5B4 pop edi
    c.esi = Pop(c);  // 0001B5B5 pop esi
    c.ebx = Pop(c);  // 0001B5B6 pop ebx
    return Ret(c);  // 0001B5B7 ret
}

// NodeList_EraseRange: the nodes from the first argument up to the second unlinked in turn, the object at +0x10 of each deleted through its vtable and the node freed to the pool at 0x95f56c
void NodeList_EraseRange(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x10u);  // 0001B5C0 mov eax, [esp+0x10]
    Push(c, c.ebx);  // 0001B5C4 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0001B5C5 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0001B5C9 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001B5CA mov esi, [esp+0x10]
    // cmp esi, eax
    if (c.esi != c.eax) {  // 0001B5D0 jz 0x0001B60E
        Push(c, c.edi);  // 0001B5D2 push edi
        do {
            flags_a = c.esi;  // 0001B5D3 test esi, esi
            c.edi = c.ebx;  // 0001B5D5 mov edi, ebx
            c.eax = c.esi;  // 0001B5D7 mov eax, esi
            if (flags_a != 0) {  // 0001B5D9 jz 0x0001B5DF
                c.ebx = c.esi;  // 0001B5DB mov ebx, esi
                c.esi = R32(c.esi);  // 0001B5DD mov esi, [esi]
            }
            flags_a = c.edi;  // 0001B5DF test edi, edi
            W32(c.esp + 0x14u, c.eax);  // 0001B5E1 mov [esp+0x14], eax
            if (flags_a != 0) {  // 0001B5E5 jz 0x0001B607
                c.ecx = R32(c.edi + 0x10u);  // 0001B5E7 mov ecx, [edi+0x10]
                // test ecx, ecx
                if (c.ecx != 0) {  // 0001B5EC jz 0x0001B5F4
                    c.eax = R32(c.ecx);  // 0001B5EE mov eax, [ecx]
                    Push(c, 0x1u);  // 0001B5F0 push 0x01
                    CallAt(c, R32(c.eax), 0x0001B5F4);  // 0001B5F2 call [eax]
                }
                c.ecx = R32(0x95F56Cu);  // 0001B5F4 mov ecx, [0x0095F56C]
                Push(c, c.edi);  // 0001B5FA push edi
                W32(c.edi + 0x10u, 0x0u);  // 0001B5FB mov dword ptr [edi+0x10], 0x00
                CallAt(c, 0x00044910, 0x0001B607);  // 0001B602 call 0x00044910
            }
            // cmp esi, [esp+0x1C]
        } while (c.esi != R32(c.esp + 0x1Cu));  // 0001B60B jnz 0x0001B5D3
        c.edi = Pop(c);  // 0001B60D pop edi
    }
    c.esi = Pop(c);  // 0001B60E pop esi
    c.ebx = Pop(c);  // 0001B60F pop ebx
    return Ret(c);  // 0001B610 ret
}

// List_InsertThunk: ecx, edx and the two arguments passed on to 0x1b880 (ret 8)
void List_InsertThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0001B620 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0001B624 push eax
    Push(c, c.ecx);  // 0001B625 push ecx
    Push(c, c.edx);  // 0001B626 push edx
    c.edx = R32(c.esp + 0x14u);  // 0001B627 mov edx, [esp+0x14]
    CallAt(c, 0x0001B880, 0x0001B630);  // 0001B62B call 0x0001B880
    c.esp = c.esp + 0xCu;  // 0001B630 add esp, 0x0C
    return Ret(c, 0x8);  // 0001B633 ret 0x08
}

// TreeNode_DeletingDtor: the child at +0x38 destroyed (through this function) and the node freed to the pool at 0x95f568 when bit 0 of the argument is set (ret 4)
void TreeNode_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001EC10 push esi
    c.esi = c.ecx;  // 0001EC11 mov esi, ecx
    c.ecx = R32(c.esi + 0x38u);  // 0001EC13 mov ecx, [esi+0x38]
    // test ecx, ecx
    if (c.ecx != 0) {  // 0001EC18 jz 0x0001EC21
        Push(c, 0x1u);  // 0001EC1A push 0x01
        CallAt(c, 0x0001EC10, 0x0001EC21);  // 0001EC1C call 0x0001EC10
    }
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0001EC26 jz 0x0001EC34
        c.ecx = R32(0x95F568u);  // 0001EC28 mov ecx, [0x0095F568]
        Push(c, c.esi);  // 0001EC2E push esi
        CallAt(c, 0x00044910, 0x0001EC34);  // 0001EC2F call 0x00044910
    }
    c.eax = c.esi;  // 0001EC34 mov eax, esi
    c.esi = Pop(c);  // 0001EC36 pop esi
    return Ret(c, 0x4);  // 0001EC37 ret 0x04
}

// Scr_NotifyWithString: a notify of an entity (ebx) with a string argument: the parameter object (vtable 0x7f963c) queued on the notify list 0x8dd200 and the entity's notify sent (0x2b6de0) when it has a script object (ret 8)
void Scr_NotifyWithString(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(0x95F56Cu);  // 00022DF0 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 00022DF6 push esi
    Push(c, 0x0u);  // 00022DF7 push 0x00
    Push(c, 0x14u);  // 00022DF9 push 0x14
    CallAt(c, 0x00044850, 0x00022E00);  // 00022DFB call 0x00044850
    c.esi = c.eax;  // 00022E00 mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 00022E04 jz 0x00022E64
        c.ecx = R32(0x95F574u);  // 00022E06 mov ecx, [0x0095F574]
        Push(c, c.edi);  // 00022E0C push edi
        Push(c, 0x0u);  // 00022E0D push 0x00
        Push(c, 0x10u);  // 00022E0F push 0x10
        CallAt(c, 0x00044850, 0x00022E16);  // 00022E11 call 0x00044850
        c.edi = c.eax;  // 00022E16 mov edi, eax
        // test edi, edi
        if (c.edi != 0) {  // 00022E1A jz 0x00022E3F
            c.eax = R32(c.esp + 0x10u);  // 00022E1C mov eax, [esp+0x10]
            W32(c.edi + 0x4u, 0x0u);  // 00022E20 mov dword ptr [edi+0x04], 0x00
            W32(c.edi + 0x8u, 0x0u);  // 00022E27 mov dword ptr [edi+0x08], 0x00
            Push(c, c.eax);  // 00022E2E push eax
            c.ecx = c.edi + 0xCu;  // 00022E2F lea ecx, [edi+0x0C]
            W32(c.edi, 0x7F963Cu);  // 00022E32 mov dword ptr [edi], 0x7F963C
            CallAt(c, 0x0011D5E0, 0x00022E3D);  // 00022E38 call 0x0011D5E0
        } else {
            c.edi = 0u;  // 00022E3F xor edi, edi
        }
        c.eax = R32(c.ebx + 0x224u);  // 00022E41 mov eax, [ebx+0x224]
        c.ecx = R32(c.esp + 0xCu);  // 00022E47 mov ecx, [esp+0x0C]
        W32(c.esi + 0x10u, c.edi);  // 00022E4B mov [esi+0x10], edi
        W32(c.esi, 0x0u);  // 00022E4E mov dword ptr [esi], 0x00
        W32(c.esi + 0x4u, 0x0u);  // 00022E54 mov dword ptr [esi+0x04], 0x00
        W32(c.esi + 0x8u, c.ecx);  // 00022E5B mov [esi+0x08], ecx
        W32(c.esi + 0xCu, c.eax);  // 00022E5E mov [esi+0x0C], eax
        c.edi = Pop(c);  // 00022E61 pop edi
    } else {
        c.esi = 0u;  // 00022E64 xor esi, esi
    }
    W32(c.esi, 0x8DD200u);  // 00022E66 mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 00022E6C mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 00022E71 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 00022E74 mov [eax], esi
    c.ecx = R32(0x8DD1F8u);  // 00022E76 mov ecx, [0x008DD1F8]
    c.ecx = c.ecx + 1u;  // 00022E7C inc ecx
    W32(0x8DD204u, c.esi);  // 00022E7D mov [0x008DD204], esi
    W32(0x8DD1F8u, c.ecx);  // 00022E83 mov [0x008DD1F8], ecx
    c.ecx = R32(c.ebx + 0x234u);  // 00022E89 mov ecx, [ebx+0x234]
    flags_a = c.ecx;  // 00022E8F test ecx, ecx
    c.esi = Pop(c);  // 00022E91 pop esi
    if (flags_a != 0) {  // 00022E92 jz 0x00022EA1
        c.edx = R32(c.esp + 0x4u);  // 00022E94 mov edx, [esp+0x04]
        Push(c, 0x0u);  // 00022E98 push 0x00
        Push(c, c.edx);  // 00022E9A push edx
        Push(c, c.ebx);  // 00022E9B push ebx
        CallAt(c, 0x002B6DE0, 0x00022EA1);  // 00022E9C call 0x002B6DE0
    }
    return Ret(c, 0x8);  // 00022EA1 ret 0x08
}

// Forward_000233F0: its four arguments passed on to 0x233f0 in another order (ret 0x10)
void Forward_000233F0(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00023260 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 00023264 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00023268 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0002326C push eax
    c.eax = R32(c.esp + 0xCu);  // 0002326D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00023271 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00023272 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00023276 push edx
    Push(c, c.eax);  // 00023277 push eax
    Push(c, c.ecx);  // 00023278 push ecx
    CallAt(c, 0x000233F0, 0x0002327E);  // 00023279 call 0x000233F0
    return Ret(c, 0x10);  // 0002327E ret 0x10
}

// RumbleQueue_Create: the rumble queue (0x24 bytes, two empty lists) made and kept at 0x95f5c4 (0 when the allocation fails)
void RumbleQueue_Create(X86Context& c) {
    Push(c, 0x24u);  // 00024260 push 0x24
    Push(c, 0x4u);  // 00024262 push 0x04
    CallAt(c, 0x00042C60, 0x00024269);  // 00024264 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 00024269 add esp, 0x08
    // test eax, eax
    if (c.eax != 0) {  // 0002426E jz 0x000242B3
        W32(c.eax, 0x1u);  // 00024270 mov dword ptr [eax], 0x01
        c.ecx = c.eax + 0x4u;  // 00024276 lea ecx, [eax+0x04]
        Push(c, c.esi);  // 00024279 push esi
        c.esi = c.ecx + 0x4u;  // 0002427A lea esi, [ecx+0x04]
        c.edx = c.ecx + 0x8u;  // 0002427D lea edx, [ecx+0x08]
        W32(c.ecx + 0xCu, c.esi);  // 00024280 mov [ecx+0x0C], esi
        c.ecx = c.ecx + 0x10u;  // 00024283 add ecx, 0x10
        W32(c.ecx - 0x10u, 0x0u);  // 00024286 mov dword ptr [ecx-0x10], 0x00
        W32(c.esi, c.edx);  // 0002428D mov [esi], edx
        W32(c.edx, 0x0u);  // 0002428F mov dword ptr [edx], 0x00
        c.esi = c.ecx + 0x4u;  // 00024295 lea esi, [ecx+0x04]
        c.edx = c.ecx + 0x8u;  // 00024298 lea edx, [ecx+0x08]
        W32(c.esi, c.edx);  // 0002429B mov [esi], edx
        W32(c.ecx + 0xCu, c.esi);  // 0002429D mov [ecx+0x0C], esi
        W32(c.ecx, 0x0u);  // 000242A0 mov dword ptr [ecx], 0x00
        W32(c.edx, 0x0u);  // 000242A6 mov dword ptr [edx], 0x00
        W32(0x95F5C4u, c.eax);  // 000242AC mov [0x0095F5C4], eax
        c.esi = Pop(c);  // 000242B1 pop esi
        return Ret(c);  // 000242B2 ret
    }
    W32(0x95F5C4u, 0x0u);  // 000242B3 mov dword ptr [0x0095F5C4], 0x00
    return Ret(c);  // 000242BD ret
}

// PoolObject837624_DeletingDtor: an object with vtable 0x837624 destroyed: +4 cleared and the memory freed to the pool at 0x95f5cc when bit 0 of the argument is set (ret 4)
void PoolObject837624_DeletingDtor(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    flags_a = uint32_t(R8(c.esp + 0x4u)); flags_b = 0x1u;  // 000242F0 test byte ptr [esp+0x04], 0x01
    Push(c, c.esi);  // 000242F5 push esi
    c.esi = c.ecx;  // 000242F6 mov esi, ecx
    W32(c.esi, 0x837624u);  // 000242F8 mov dword ptr [esi], 0x837624
    W32(c.esi + 0x4u, 0x0u);  // 000242FE mov dword ptr [esi+0x04], 0x00
    if (int8_t((flags_a & flags_b)) != 0) {  // 00024305 jz 0x00024313
        c.ecx = R32(0x95F5CCu);  // 00024307 mov ecx, [0x0095F5CC]
        Push(c, c.esi);  // 0002430D push esi
        CallAt(c, 0x00044910, 0x00024313);  // 0002430E call 0x00044910
    }
    c.eax = c.esi;  // 00024313 mov eax, esi
    c.esi = Pop(c);  // 00024315 pop esi
    return Ret(c, 0x4);  // 00024316 ret 0x04
}

// RumbleList_EraseRange: queued rumbles from the first argument up to the second unlinked, the name string of each (+0x28) released and the node freed to the pool at 0x95f5c8
void RumbleList_EraseRange(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.ebx);  // 000248F0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000248F1 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 000248F5 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 000248F6 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 000248FA push esi
    c.esi = R32(c.esp + 0x14u);  // 000248FB mov esi, [esp+0x14]
    // cmp esi, ebp
    if (c.esi != c.ebp) {  // 00024901 jz 0x00024931
        Push(c, c.edi);  // 00024903 push edi
        do {
            flags_a = c.esi;  // 00024904 test esi, esi
            c.edi = c.ebx;  // 00024906 mov edi, ebx
            c.eax = c.esi;  // 00024908 mov eax, esi
            if (flags_a != 0) {  // 0002490A jz 0x00024910
                c.ebx = c.esi;  // 0002490C mov ebx, esi
                c.esi = R32(c.esi);  // 0002490E mov esi, [esi]
            }
            flags_a = c.edi;  // 00024910 test edi, edi
            W32(c.esp + 0x18u, c.eax);  // 00024912 mov [esp+0x18], eax
            if (flags_a != 0) {  // 00024916 jz 0x0002492C
                c.ecx = c.edi + 0x28u;  // 00024918 lea ecx, [edi+0x28]
                CallAt(c, 0x0011D640, 0x00024920);  // 0002491B call 0x0011D640
                c.ecx = R32(0x95F5C8u);  // 00024920 mov ecx, [0x0095F5C8]
                Push(c, c.edi);  // 00024926 push edi
                CallAt(c, 0x00044910, 0x0002492C);  // 00024927 call 0x00044910
            }
            // cmp esi, ebp
        } while (c.esi != c.ebp);  // 0002492E jnz 0x00024904
        c.edi = Pop(c);  // 00024930 pop edi
    }
    c.esi = Pop(c);  // 00024931 pop esi
    c.ebp = Pop(c);  // 00024932 pop ebp
    c.ebx = Pop(c);  // 00024933 pop ebx
    return Ret(c);  // 00024934 ret
}

// Scr_NotifyWithEntityParam: a notify of an entity (first argument) with an entity parameter (vtable 0x839c20, its index and number) queued on the notify list 0x8dd200 and sent (0x2b6de0) when the entity has a script object (ret 0x10)
void Scr_NotifyWithEntityParam(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.ecx = R32(0x95F56Cu);  // 00026670 mov ecx, [0x0095F56C]
    flags_a = c.esp; c.esp = c.esp - 0x10u;  // 00026676 sub esp, 0x10
    Push(c, c.ebx);  // 00026679 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0002667A mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 0002667E push ebp
    c.ebp = R32(c.esp + 0x28u);  // 0002667F mov ebp, [esp+0x28]
    Push(c, c.esi);  // 00026683 push esi
    Push(c, c.edi);  // 00026684 push edi
    c.edi = 0u;  // 00026685 xor edi, edi
    Push(c, c.edi);  // 00026687 push edi
    Push(c, 0x14u);  // 00026688 push 0x14
    CallAt(c, 0x00044850, 0x0002668F);  // 0002668A call 0x00044850
    c.esi = c.eax;  // 0002668F mov esi, eax
    // cmp esi, edi
    if (c.esi != c.edi) {  // 00026693 jz 0x000266E0
        c.ecx = R32(0x95F574u);  // 00026695 mov ecx, [0x0095F574]
        Push(c, c.edi);  // 0002669B push edi
        Push(c, 0x14u);  // 0002669C push 0x14
        CallAt(c, 0x00044850, 0x000266A3);  // 0002669E call 0x00044850
        // cmp eax, edi
        if (c.eax != c.edi) {  // 000266A5 jz 0x000266C4
            c.ecx = R32(c.esp + 0x2Cu);  // 000266A7 mov ecx, [esp+0x2C]
            W32(c.eax + 0x4u, c.edi);  // 000266AB mov [eax+0x04], edi
            W32(c.eax + 0x8u, c.edi);  // 000266AE mov [eax+0x08], edi
            W32(c.eax, 0x839C20u);  // 000266B1 mov dword ptr [eax], 0x839C20
            c.edx = R32(c.ecx);  // 000266B7 mov edx, [ecx]
            W32(c.eax + 0xCu, c.edx);  // 000266B9 mov [eax+0x0C], edx
            c.ecx = R32(c.ebp);  // 000266BC mov ecx, [ebp]
            W32(c.eax + 0x10u, c.ecx);  // 000266BF mov [eax+0x10], ecx
        } else {
            c.eax = 0u;  // 000266C4 xor eax, eax
        }
        c.ecx = R32(c.ebx + 0x224u);  // 000266C6 mov ecx, [ebx+0x224]
        c.edx = R32(c.esp + 0x28u);  // 000266CC mov edx, [esp+0x28]
        W32(c.esi, c.edi);  // 000266D0 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 000266D2 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edx);  // 000266D5 mov [esi+0x08], edx
        W32(c.esi + 0xCu, c.ecx);  // 000266D8 mov [esi+0x0C], ecx
        W32(c.esi + 0x10u, c.eax);  // 000266DB mov [esi+0x10], eax
    } else {
        c.esi = 0u;  // 000266E0 xor esi, esi
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 000266E2 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi, 0x8DD200u);  // 000266EA mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 000266F0 mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 000266F5 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 000266F8 mov [eax], esi
    W32(0x8DD1F8u, R32(0x8DD1F8u) + 1u);  // 000266FA inc [0x008DD1F8]
    c.ecx = R32(c.esp + 0x2Cu);  // 00026700 mov ecx, [esp+0x2C]
    W32(0x8DD204u, c.esi);  // 00026704 mov [0x008DD204], esi
    c.eax = R32(c.ebp);  // 0002670A mov eax, [ebp]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0002670D movss [esp+0x1C], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx)));  // 00026713 cvtsi2ss xmm0, [ecx]
    c.ecx = R32(c.ebx + 0x234u);  // 00026717 mov ecx, [ebx+0x234]
    flags_a = c.ecx; flags_b = c.edi;  // 0002671D cmp ecx, edi
    W32(c.esp + 0x14u, c.edi);  // 0002671F mov [esp+0x14], edi
    W32(c.esp + 0x10u, c.eax);  // 00026723 mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00026727 movss [esp+0x18], xmm0
    if (flags_a != flags_b) {  // 0002672D jz 0x0002673F
        c.eax = R32(c.esp + 0x28u);  // 0002672F mov eax, [esp+0x28]
        c.edx = c.esp + 0x10u;  // 00026733 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00026737 push edx
        Push(c, c.eax);  // 00026738 push eax
        Push(c, c.ebx);  // 00026739 push ebx
        CallAt(c, 0x002B6DE0, 0x0002673F);  // 0002673A call 0x002B6DE0
    }
    c.edi = Pop(c);  // 0002673F pop edi
    c.esi = Pop(c);  // 00026740 pop esi
    c.ebp = Pop(c);  // 00026741 pop ebp
    c.ebx = Pop(c);  // 00026742 pop ebx
    c.esp = c.esp + 0x10u;  // 00026743 add esp, 0x10
    return Ret(c, 0x10);  // 00026746 ret 0x10
}

// AnimSlotPair_Clear: the two 0x30-byte slots at eax cleared (words, flags and floats zero)
void AnimSlotPair_Clear(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00026AE0 xorps xmm0, xmm0
    c.ecx = 0u;  // 00026AE3 xor ecx, ecx
    W32(c.eax, c.ecx);  // 00026AE5 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 00026AE7 mov [eax+0x04], ecx
    W8(c.eax + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00026AEA mov [eax+0x08], cl
    W8(c.eax + 0x9u, uint8_t((c.ecx & 0xFF)));  // 00026AED mov [eax+0x09], cl
    W8(c.eax + 0xAu, uint8_t((c.ecx & 0xFF)));  // 00026AF0 mov [eax+0x0A], cl
    W32(c.eax + 0xCu, c.ecx);  // 00026AF3 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00026AF6 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00026AF9 mov [eax+0x14], ecx
    W8(c.eax + 0x18u, uint8_t((c.ecx & 0xFF)));  // 00026AFC mov [eax+0x18], cl
    W8(c.eax + 0x19u, uint8_t((c.ecx & 0xFF)));  // 00026AFF mov [eax+0x19], cl
    W8(c.eax + 0x1Au, uint8_t((c.ecx & 0xFF)));  // 00026B02 mov [eax+0x1A], cl
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 00026B05 movss [eax+0x1C], xmm0
    W32(c.eax + 0x20u, c.xmm[0].u[0]);  // 00026B0A movss [eax+0x20], xmm0
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 00026B0F movss [eax+0x24], xmm0
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 00026B14 movss [eax+0x28], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 00026B19 movss [eax+0x2C], xmm0
    W32(c.eax + 0x30u, c.ecx);  // 00026B1E mov [eax+0x30], ecx
    W8(c.eax + 0x34u, uint8_t((c.ecx & 0xFF)));  // 00026B21 mov [eax+0x34], cl
    W8(c.eax + 0x35u, uint8_t((c.ecx & 0xFF)));  // 00026B24 mov [eax+0x35], cl
    W8(c.eax + 0x36u, uint8_t((c.ecx & 0xFF)));  // 00026B27 mov [eax+0x36], cl
    W32(c.eax + 0x38u, c.ecx);  // 00026B2A mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 00026B2D mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 00026B30 mov [eax+0x40], ecx
    W8(c.eax + 0x44u, uint8_t((c.ecx & 0xFF)));  // 00026B33 mov [eax+0x44], cl
    W8(c.eax + 0x45u, uint8_t((c.ecx & 0xFF)));  // 00026B36 mov [eax+0x45], cl
    W8(c.eax + 0x46u, uint8_t((c.ecx & 0xFF)));  // 00026B39 mov [eax+0x46], cl
    W32(c.eax + 0x48u, c.xmm[0].u[0]);  // 00026B3C movss [eax+0x48], xmm0
    W32(c.eax + 0x4Cu, c.xmm[0].u[0]);  // 00026B41 movss [eax+0x4C], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 00026B46 movss [eax+0x50], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00026B4B movss [eax+0x54], xmm0
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 00026B50 movss [eax+0x58], xmm0
    W32(c.eax + 0x5Cu, c.ecx);  // 00026B55 mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 00026B58 mov [eax+0x60], ecx
    return Ret(c);  // 00026B5B ret
}

// Actor_InitState: an actor's state (esi) reset: 0x26750, the slot pair at +0x520 cleared, the fields +0x584..+0x634 zeroed and +0x5b0 set from 0x82e290
void Actor_InitState(X86Context& c) {
    c.eax = c.esi;  // 00026B60 mov eax, esi
    CallAt(c, 0x00026750, 0x00026B67);  // 00026B62 call 0x00026750
    c.eax = c.esi + 0x520u;  // 00026B67 lea eax, [esi+0x520]
    CallAt(c, 0x00026AE0, 0x00026B72);  // 00026B6D call 0x00026AE0
    c.xmm[0] = X86Xmm{};  // 00026B72 xorps xmm0, xmm0
    c.eax = 0u;  // 00026B75 xor eax, eax
    W32(c.esi + 0x584u, c.eax);  // 00026B77 mov [esi+0x584], eax
    W32(c.esi + 0x588u, c.eax);  // 00026B7D mov [esi+0x588], eax
    W32(c.esi + 0x58Cu, c.eax);  // 00026B83 mov [esi+0x58C], eax
    W32(c.esi + 0x590u, c.eax);  // 00026B89 mov [esi+0x590], eax
    W32(c.esi + 0x594u, c.eax);  // 00026B8F mov [esi+0x594], eax
    W32(c.esi + 0x598u, c.eax);  // 00026B95 mov [esi+0x598], eax
    W32(c.esi + 0x59Cu, c.eax);  // 00026B9B mov [esi+0x59C], eax
    W32(c.esi + 0x5A0u, c.eax);  // 00026BA1 mov [esi+0x5A0], eax
    W32(c.esi + 0x5A4u, c.eax);  // 00026BA7 mov [esi+0x5A4], eax
    W32(c.esi + 0x5A8u, c.eax);  // 00026BAD mov [esi+0x5A8], eax
    c.edx = R32(0x82E290u);  // 00026BB3 mov edx, [0x0082E290]
    c.ecx = c.esi + 0x5B0u;  // 00026BB9 lea ecx, [esi+0x5B0]
    W32(c.ecx, c.edx);  // 00026BBF mov [ecx], edx
    c.edx = R32(0x82E294u);  // 00026BC1 mov edx, [0x0082E294]
    W32(c.ecx + 0x4u, c.edx);  // 00026BC7 mov [ecx+0x04], edx
    c.edx = R32(0x82E298u);  // 00026BCA mov edx, [0x0082E298]
    W32(c.ecx + 0x8u, c.edx);  // 00026BD0 mov [ecx+0x08], edx
    c.edx = R32(0x82E29Cu);  // 00026BD3 mov edx, [0x0082E29C]
    W32(c.ecx + 0xCu, c.edx);  // 00026BD9 mov [ecx+0x0C], edx
    W32(c.esi + 0x5C0u, c.xmm[0].u[0]);  // 00026BDC movss [esi+0x5C0], xmm0
    W32(c.esi + 0x5C4u, c.xmm[0].u[0]);  // 00026BE4 movss [esi+0x5C4], xmm0
    W32(c.esi + 0x5C8u, c.xmm[0].u[0]);  // 00026BEC movss [esi+0x5C8], xmm0
    W32(c.esi + 0x5CCu, c.xmm[0].u[0]);  // 00026BF4 movss [esi+0x5CC], xmm0
    W32(c.esi + 0x5D0u, c.xmm[0].u[0]);  // 00026BFC movss [esi+0x5D0], xmm0
    W32(c.esi + 0x5D4u, c.eax);  // 00026C04 mov [esi+0x5D4], eax
    W32(c.esi + 0x5E0u, c.xmm[0].u[0]);  // 00026C0A movss [esi+0x5E0], xmm0
    W32(c.esi + 0x5DCu, c.xmm[0].u[0]);  // 00026C12 movss [esi+0x5DC], xmm0
    W32(c.esi + 0x5D8u, c.xmm[0].u[0]);  // 00026C1A movss [esi+0x5D8], xmm0
    W32(c.esi + 0x5E4u, c.eax);  // 00026C22 mov [esi+0x5E4], eax
    W32(c.esi + 0x5E8u, c.eax);  // 00026C28 mov [esi+0x5E8], eax
    W32(c.esi + 0x5ECu, c.xmm[0].u[0]);  // 00026C2E movss [esi+0x5EC], xmm0
    W32(c.esi + 0x5F0u, c.eax);  // 00026C36 mov [esi+0x5F0], eax
    W32(c.esi + 0x5F4u, c.eax);  // 00026C3C mov [esi+0x5F4], eax
    W32(c.esi + 0x5F8u, c.eax);  // 00026C42 mov [esi+0x5F8], eax
    W32(c.esi + 0x5FCu, c.xmm[0].u[0]);  // 00026C48 movss [esi+0x5FC], xmm0
    W32(c.esi + 0x600u, c.eax);  // 00026C50 mov [esi+0x600], eax
    W32(c.esi + 0x604u, c.eax);  // 00026C56 mov [esi+0x604], eax
    W32(c.esi + 0x610u, c.xmm[0].u[0]);  // 00026C5C movss [esi+0x610], xmm0
    W32(c.esi + 0x60Cu, c.xmm[0].u[0]);  // 00026C64 movss [esi+0x60C], xmm0
    W32(c.esi + 0x608u, c.xmm[0].u[0]);  // 00026C6C movss [esi+0x608], xmm0
    W32(c.esi + 0x61Cu, c.xmm[0].u[0]);  // 00026C74 movss [esi+0x61C], xmm0
    W32(c.esi + 0x618u, c.xmm[0].u[0]);  // 00026C7C movss [esi+0x618], xmm0
    W32(c.esi + 0x614u, c.xmm[0].u[0]);  // 00026C84 movss [esi+0x614], xmm0
    W32(c.esi + 0x620u, c.eax);  // 00026C8C mov [esi+0x620], eax
    W32(c.esi + 0x624u, c.eax);  // 00026C92 mov [esi+0x624], eax
    W32(c.esi + 0x628u, c.eax);  // 00026C98 mov [esi+0x628], eax
    W32(c.esi + 0x62Cu, c.eax);  // 00026C9E mov [esi+0x62C], eax
    W32(c.esi + 0x630u, c.eax);  // 00026CA4 mov [esi+0x630], eax
    W32(c.esi + 0x634u, c.eax);  // 00026CAA mov [esi+0x634], eax
    return Ret(c);  // 00026CB0 ret
}

// Actor_InitTables: an actor's tables (esi) reset: 0x40 pairs at +0xb4, the block +0xac0..+0xb3c, two script strings (+0xb50, +0xcb8) emptied and 0x100 entries at +0xcfc cleared; esi returned
void Actor_InitTables(X86Context& c) {
    Push(c, c.edi);  // 00026FC0 push edi
    c.eax = c.esi + 0xB4u;  // 00026FC1 lea eax, [esi+0xB4]
    c.ecx = 0x40u;  // 00026FC7 mov ecx, 0x40
    c.edi = 0u;  // 00026FCC xor edi, edi
    c.edi = c.edi;  // 00026FCE mov edi, edi
    do {
        W32(c.eax, c.edi);  // 00026FD0 mov [eax], edi
        W32(c.eax + 0x4u, c.edi);  // 00026FD2 mov [eax+0x04], edi
        c.eax = c.eax + 0x8u;  // 00026FD5 add eax, 0x08
        c.ecx = c.ecx - 1u;  // 00026FD8 dec ecx
    } while (c.ecx != 0);  // 00026FD9 jnz 0x00026FD0
    c.eax = 0u;  // 00026FDB xor eax, eax
    W32(c.esi + 0xAC0u, c.eax);  // 00026FDD mov [esi+0xAC0], eax
    W32(c.esi + 0xAC4u, c.eax);  // 00026FE3 mov [esi+0xAC4], eax
    W32(c.esi + 0xAC8u, c.eax);  // 00026FE9 mov [esi+0xAC8], eax
    W32(c.esi + 0xACCu, c.eax);  // 00026FEF mov [esi+0xACC], eax
    W32(c.esi + 0xAD0u, c.eax);  // 00026FF5 mov [esi+0xAD0], eax
    W32(c.esi + 0xAD4u, c.eax);  // 00026FFB mov [esi+0xAD4], eax
    W32(c.esi + 0xAD8u, c.eax);  // 00027001 mov [esi+0xAD8], eax
    W32(c.esi + 0xADCu, c.eax);  // 00027007 mov [esi+0xADC], eax
    W32(c.esi + 0xAE0u, c.eax);  // 0002700D mov [esi+0xAE0], eax
    W32(c.esi + 0xAE4u, c.eax);  // 00027013 mov [esi+0xAE4], eax
    W32(c.esi + 0xAE8u, c.eax);  // 00027019 mov [esi+0xAE8], eax
    W32(c.esi + 0xAECu, c.eax);  // 0002701F mov [esi+0xAEC], eax
    W32(c.esi + 0xAF0u, c.eax);  // 00027025 mov [esi+0xAF0], eax
    W32(c.esi + 0xAF4u, c.eax);  // 0002702B mov [esi+0xAF4], eax
    W32(c.esi + 0xAF8u, c.eax);  // 00027031 mov [esi+0xAF8], eax
    W32(c.esi + 0xAFCu, c.eax);  // 00027037 mov [esi+0xAFC], eax
    W32(c.esi + 0xB00u, c.eax);  // 0002703D mov [esi+0xB00], eax
    W32(c.esi + 0xB04u, c.eax);  // 00027043 mov [esi+0xB04], eax
    W32(c.esi + 0xB08u, c.eax);  // 00027049 mov [esi+0xB08], eax
    W32(c.esi + 0xB0Cu, c.eax);  // 0002704F mov [esi+0xB0C], eax
    W32(c.esi + 0xB10u, c.eax);  // 00027055 mov [esi+0xB10], eax
    W32(c.esi + 0xB14u, c.eax);  // 0002705B mov [esi+0xB14], eax
    W32(c.esi + 0xB18u, c.eax);  // 00027061 mov [esi+0xB18], eax
    W32(c.esi + 0xB1Cu, c.eax);  // 00027067 mov [esi+0xB1C], eax
    W32(c.esi + 0xB20u, c.eax);  // 0002706D mov [esi+0xB20], eax
    W32(c.esi + 0xB24u, c.eax);  // 00027073 mov [esi+0xB24], eax
    W32(c.esi + 0xB28u, c.eax);  // 00027079 mov [esi+0xB28], eax
    W32(c.esi + 0xB2Cu, c.eax);  // 0002707F mov [esi+0xB2C], eax
    W32(c.esi + 0xB30u, c.eax);  // 00027085 mov [esi+0xB30], eax
    W32(c.esi + 0xB34u, c.eax);  // 0002708B mov [esi+0xB34], eax
    W32(c.esi + 0xB38u, c.eax);  // 00027091 mov [esi+0xB38], eax
    Push(c, c.edi);  // 00027097 push edi
    c.ecx = c.esi + 0xB50u;  // 00027098 lea ecx, [esi+0xB50]
    W32(c.esi + 0xB3Cu, c.eax);  // 0002709E mov [esi+0xB3C], eax
    CallAt(c, 0x0011D5D0, 0x000270A9);  // 000270A4 call 0x0011D5D0
    Push(c, c.edi);  // 000270A9 push edi
    c.ecx = c.esi + 0xCB8u;  // 000270AA lea ecx, [esi+0xCB8]
    W32(c.esi + 0xCB4u, c.edi);  // 000270B0 mov [esi+0xCB4], edi
    CallAt(c, 0x0011D5D0, 0x000270BB);  // 000270B6 call 0x0011D5D0
    c.eax = c.esi + 0xCFCu;  // 000270BB lea eax, [esi+0xCFC]
    c.ecx = 0x100u;  // 000270C1 mov ecx, 0x100
    do {
        W32(c.eax, c.edi);  // 000270C6 mov [eax], edi
        W32(c.eax + 0x4u, c.edi);  // 000270C8 mov [eax+0x04], edi
        c.eax = c.eax + 0x10u;  // 000270CB add eax, 0x10
        c.ecx = c.ecx - 1u;  // 000270CE dec ecx
    } while (c.ecx != 0);  // 000270CF jnz 0x000270C6
    c.eax = c.esi;  // 000270D1 mov eax, esi
    c.edi = Pop(c);  // 000270D3 pop edi
    return Ret(c);  // 000270D4 ret
}

// NotetrackPair_Init: the three script strings of each of two 0x40-byte entries at ebx+0x38 emptied; ebx returned
void NotetrackPair_Init(X86Context& c) {
    Push(c, c.esi);  // 00027CF0 push esi
    Push(c, c.edi);  // 00027CF1 push edi
    c.esi = c.ebx + 0x38u;  // 00027CF2 lea esi, [ebx+0x38]
    c.edi = 0x2u;  // 00027CF5 mov edi, 0x02
    // lea ebx, [ebx]: no change
    do {
        Push(c, 0x0u);  // 00027D00 push 0x00
        c.ecx = c.esi;  // 00027D02 mov ecx, esi
        CallAt(c, 0x0011D5D0, 0x00027D09);  // 00027D04 call 0x0011D5D0
        Push(c, 0x0u);  // 00027D09 push 0x00
        c.ecx = c.esi + 0x4u;  // 00027D0B lea ecx, [esi+0x04]
        CallAt(c, 0x0011D5D0, 0x00027D13);  // 00027D0E call 0x0011D5D0
        Push(c, 0x0u);  // 00027D13 push 0x00
        c.ecx = c.esi + 0x10u;  // 00027D15 lea ecx, [esi+0x10]
        CallAt(c, 0x0011D5D0, 0x00027D1D);  // 00027D18 call 0x0011D5D0
        c.esi = c.esi + 0x40u;  // 00027D1D add esi, 0x40
        c.edi = c.edi - 1u;  // 00027D20 dec edi
    } while (c.edi != 0);  // 00027D21 jnz 0x00027D00
    c.edi = Pop(c);  // 00027D23 pop edi
    c.eax = c.ebx;  // 00027D24 mov eax, ebx
    c.esi = Pop(c);  // 00027D26 pop esi
    return Ret(c);  // 00027D27 ret
}

// NotetrackPair_Release: the three script strings of each of two 0x40-byte entries at eax+0x38 released
void NotetrackPair_Release(X86Context& c) {
    Push(c, c.esi);  // 00027D30 push esi
    c.esi = c.eax;  // 00027D31 mov esi, eax
    Push(c, c.edi);  // 00027D33 push edi
    c.esi = c.esi + 0xB8u;  // 00027D34 add esi, 0xB8
    c.edi = 0x2u;  // 00027D3A mov edi, 0x02
    // nop
    do {
        c.esi = c.esi - 0x40u;  // 00027D40 sub esi, 0x40
        c.ecx = c.esi + 0x10u;  // 00027D43 lea ecx, [esi+0x10]
        CallAt(c, 0x0011D640, 0x00027D4B);  // 00027D46 call 0x0011D640
        c.ecx = c.esi + 0x4u;  // 00027D4B lea ecx, [esi+0x04]
        CallAt(c, 0x0011D640, 0x00027D53);  // 00027D4E call 0x0011D640
        c.ecx = c.esi;  // 00027D53 mov ecx, esi
        CallAt(c, 0x0011D640, 0x00027D5A);  // 00027D55 call 0x0011D640
        c.edi = c.edi - 1u;  // 00027D5A dec edi
    } while (c.edi != 0);  // 00027D5B jnz 0x00027D40
    c.edi = Pop(c);  // 00027D5D pop edi
    c.esi = Pop(c);  // 00027D5E pop esi
    return Ret(c);  // 00027D5F ret
}

// AnimEntry_Copy: an entry copied from eax to ebx: header words and vectors, then its two 0x40-byte notetrack entries (0x27e60); ebx returned
void AnimEntry_Copy(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.ecx);  // 00027DC0 push ecx
    Push(c, c.ebp);  // 00027DC1 push ebp
    Push(c, c.esi);  // 00027DC2 push esi
    Push(c, c.edi);  // 00027DC3 push edi
    SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 00027DC4 mov cx, [eax]
    W16(c.ebx, uint16_t((c.ecx & 0xFFFF)));  // 00027DC7 mov [ebx], cx
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x2u)));  // 00027DCA mov dx, [eax+0x02]
    W16(c.ebx + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 00027DCE mov [ebx+0x02], dx
    c.ecx = R32(c.eax + 0x4u);  // 00027DD2 mov ecx, [eax+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00027DD5 mov [ebx+0x04], ecx
    c.edx = R32(c.eax + 0x8u);  // 00027DD8 mov edx, [eax+0x08]
    W32(c.ebx + 0x8u, c.edx);  // 00027DDB mov [ebx+0x08], edx
    c.ecx = R32(c.eax + 0xCu);  // 00027DDE mov ecx, [eax+0x0C]
    W32(c.ebx + 0xCu, c.ecx);  // 00027DE1 mov [ebx+0x0C], ecx
    c.edx = R32(c.eax + 0x10u);  // 00027DE4 mov edx, [eax+0x10]
    W32(c.ebx + 0x10u, c.edx);  // 00027DE7 mov [ebx+0x10], edx
    c.ecx = c.eax + 0x14u;  // 00027DEA lea ecx, [eax+0x14]
    c.esi = R32(c.ecx);  // 00027DED mov esi, [ecx]
    c.edx = c.ebx + 0x14u;  // 00027DEF lea edx, [ebx+0x14]
    W32(c.edx, c.esi);  // 00027DF2 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00027DF4 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00027DF7 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00027DFA mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00027DFD mov [edx+0x08], ecx
    c.edx = c.eax + 0x20u;  // 00027E00 lea edx, [eax+0x20]
    c.esi = R32(c.edx);  // 00027E03 mov esi, [edx]
    c.ecx = c.ebx + 0x20u;  // 00027E05 lea ecx, [ebx+0x20]
    W32(c.ecx, c.esi);  // 00027E08 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 00027E0A mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 00027E0D mov [ecx+0x04], esi
    c.edx = R32(c.edx + 0x8u);  // 00027E10 mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00027E13 mov [ecx+0x08], edx
    c.ecx = c.eax + 0x2Cu;  // 00027E16 lea ecx, [eax+0x2C]
    c.esi = R32(c.ecx);  // 00027E19 mov esi, [ecx]
    c.edx = c.ebx + 0x2Cu;  // 00027E1B lea edx, [ebx+0x2C]
    W32(c.edx, c.esi);  // 00027E1E mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00027E20 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00027E23 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00027E26 mov ecx, [ecx+0x08]
    c.esi = c.ebx + 0x38u;  // 00027E29 lea esi, [ebx+0x38]
    c.ebp = c.eax + 0x38u;  // 00027E2C lea ebp, [eax+0x38]
    W32(c.edx + 0x8u, c.ecx);  // 00027E2F mov [edx+0x08], ecx
    flags_a = c.ebp; c.ebp = c.ebp - c.esi;  // 00027E32 sub ebp, esi
    W32(c.esp + 0xCu, 0x2u);  // 00027E34 mov dword ptr [esp+0x0C], 0x02
    // lea esp, [esp]: no change
    do {
        c.edi = c.esi + c.ebp * 1;  // 00027E40 lea edi, [esi+ebp*1]
        CallAt(c, 0x00027E60, 0x00027E48);  // 00027E43 call 0x00027E60
        c.eax = R32(c.esp + 0xCu);  // 00027E48 mov eax, [esp+0x0C]
        c.esi = c.esi + 0x40u;  // 00027E4C add esi, 0x40
        c.eax = c.eax - 1u; flags_a = c.eax;  // 00027E4F dec eax
        W32(c.esp + 0xCu, c.eax);  // 00027E50 mov [esp+0x0C], eax
    } while (flags_a != 0);  // 00027E54 jnz 0x00027E40
    c.edi = Pop(c);  // 00027E56 pop edi
    c.esi = Pop(c);  // 00027E57 pop esi
    c.eax = c.ebx;  // 00027E58 mov eax, ebx
    c.ebp = Pop(c);  // 00027E5A pop ebp
    c.ecx = Pop(c);  // 00027E5B pop ecx
    return Ret(c);  // 00027E5C ret
}

// Notetrack_Copy: a 0x40-byte notetrack entry copied from edi to esi: three script strings (0x11d5e0), the words and vectors, and the bit fields of +0x3c merged in turn; esi returned
void Notetrack_Copy(X86Context& c) {
    Push(c, c.edi);  // 00027E60 push edi
    c.ecx = c.esi;  // 00027E61 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00027E68);  // 00027E63 call 0x0011D5E0
    c.eax = c.edi + 0x4u;  // 00027E68 lea eax, [edi+0x04]
    Push(c, c.eax);  // 00027E6B push eax
    c.ecx = c.esi + 0x4u;  // 00027E6C lea ecx, [esi+0x04]
    CallAt(c, 0x0011D5E0, 0x00027E74);  // 00027E6F call 0x0011D5E0
    c.ecx = R32(c.edi + 0x8u);  // 00027E74 mov ecx, [edi+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 00027E77 mov [esi+0x08], ecx
    c.edx = R32(c.edi + 0xCu);  // 00027E7A mov edx, [edi+0x0C]
    c.eax = c.edi + 0x10u;  // 00027E7D lea eax, [edi+0x10]
    Push(c, c.eax);  // 00027E80 push eax
    c.ecx = c.esi + 0x10u;  // 00027E81 lea ecx, [esi+0x10]
    W32(c.esi + 0xCu, c.edx);  // 00027E84 mov [esi+0x0C], edx
    CallAt(c, 0x0011D5E0, 0x00027E8C);  // 00027E87 call 0x0011D5E0
    c.ecx = c.edi + 0x14u;  // 00027E8C lea ecx, [edi+0x14]
    c.eax = R32(c.ecx);  // 00027E8F mov eax, [ecx]
    c.edx = c.esi + 0x14u;  // 00027E91 lea edx, [esi+0x14]
    W32(c.edx, c.eax);  // 00027E94 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00027E96 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00027E99 mov [edx+0x04], eax
    c.ecx = R32(c.ecx + 0x8u);  // 00027E9C mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00027E9F mov [edx+0x08], ecx
    c.edx = c.edi + 0x20u;  // 00027EA2 lea edx, [edi+0x20]
    c.ecx = R32(c.edx);  // 00027EA5 mov ecx, [edx]
    c.eax = c.esi + 0x20u;  // 00027EA7 lea eax, [esi+0x20]
    W32(c.eax, c.ecx);  // 00027EAA mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00027EAC mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 00027EAF mov [eax+0x04], ecx
    c.edx = R32(c.edx + 0x8u);  // 00027EB2 mov edx, [edx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00027EB5 mov [eax+0x08], edx
    c.eax = c.edi + 0x2Cu;  // 00027EB8 lea eax, [edi+0x2C]
    c.edx = R32(c.eax);  // 00027EBB mov edx, [eax]
    c.ecx = c.esi + 0x2Cu;  // 00027EBD lea ecx, [esi+0x2C]
    W32(c.ecx, c.edx);  // 00027EC0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00027EC2 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00027EC5 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 00027EC8 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 00027ECB mov [ecx+0x08], eax
    c.ecx = R32(c.edi + 0x38u);  // 00027ECE mov ecx, [edi+0x38]
    c.eax = R32(c.esi + 0x3Cu);  // 00027ED1 mov eax, [esi+0x3C]
    W32(c.esi + 0x38u, c.ecx);  // 00027ED4 mov [esi+0x38], ecx
    c.edx = R32(c.edi + 0x3Cu);  // 00027ED7 mov edx, [edi+0x3C]
    c.edx = c.edx << 0x12u;  // 00027EDA shl edx, 0x12
    c.edx = uint32_t(int32_t(c.edx) >> 0x12u);  // 00027EDD sar edx, 0x12
    c.edx = c.edx ^ c.eax;  // 00027EE0 xor edx, eax
    c.edx = c.edx & 0x3FFFu;  // 00027EE2 and edx, 0x3FFF
    c.eax = c.eax ^ c.edx;  // 00027EE8 xor eax, edx
    W32(c.esi + 0x3Cu, c.eax);  // 00027EEA mov [esi+0x3C], eax
    c.ecx = c.eax;  // 00027EED mov ecx, eax
    c.eax = R32(c.edi + 0x3Cu);  // 00027EEF mov eax, [edi+0x3C]
    c.eax = c.eax << 0x4u;  // 00027EF2 shl eax, 0x04
    c.eax = uint32_t(int32_t(c.eax) >> 0x4u);  // 00027EF5 sar eax, 0x04
    c.eax = c.eax ^ c.ecx;  // 00027EF8 xor eax, ecx
    c.eax = c.eax & 0xFFFC000u;  // 00027EFA and eax, 0xFFFC000
    c.eax = c.eax ^ c.ecx;  // 00027EFF xor eax, ecx
    W32(c.esi + 0x3Cu, c.eax);  // 00027F01 mov [esi+0x3C], eax
    c.ecx = R32(c.edi + 0x3Cu);  // 00027F04 mov ecx, [edi+0x3C]
    c.ecx = c.ecx << 0x2u;  // 00027F07 shl ecx, 0x02
    c.ecx = uint32_t(int32_t(c.ecx) >> 0x2u);  // 00027F0A sar ecx, 0x02
    c.ecx = c.ecx ^ c.eax;  // 00027F0D xor ecx, eax
    c.ecx = c.ecx & 0x30000000u;  // 00027F0F and ecx, 0x30000000
    c.ecx = c.ecx ^ c.eax;  // 00027F15 xor ecx, eax
    W32(c.esi + 0x3Cu, c.ecx);  // 00027F17 mov [esi+0x3C], ecx
    c.eax = R32(c.edi + 0x3Cu);  // 00027F1A mov eax, [edi+0x3C]
    c.eax = c.eax ^ c.ecx;  // 00027F1D xor eax, ecx
    c.ecx = R32(c.edi + 0x3Cu);  // 00027F1F mov ecx, [edi+0x3C]
    c.eax = c.eax & 0x3FFFFFFFu;  // 00027F22 and eax, 0x3FFFFFFF
    c.eax = c.eax ^ c.ecx;  // 00027F27 xor eax, ecx
    W32(c.esi + 0x3Cu, c.eax);  // 00027F29 mov [esi+0x3C], eax
    c.eax = c.esi;  // 00027F2C mov eax, esi
    return Ret(c);  // 00027F2E ret
}

// PtrArray_Reserve: a pointer array (esi: data, capacity, count) grown to ebx entries when larger: a new block (0x28530), the entries copied, the old block freed
void PtrArray_Reserve(X86Context& c) {
    // cmp ebx, [esi+0x04]
    if (int32_t(c.ebx) > int32_t(R32(c.esi + 0x4u))) {  // 000280A3 jle 0x000280EB
        c.eax = R32(c.esi + 0x8u);  // 000280A5 mov eax, [esi+0x08]
        Push(c, c.edi);  // 000280A8 push edi
        Push(c, c.eax);  // 000280A9 push eax
        c.eax = c.ebx;  // 000280AA mov eax, ebx
        CallAt(c, 0x00028530, 0x000280B1);  // 000280AC call 0x00028530
        c.ecx = R32(c.esi + 0x8u);  // 000280B1 mov ecx, [esi+0x08]
        c.edi = c.eax;  // 000280B4 mov edi, eax
        c.eax = 0u;  // 000280B6 xor eax, eax
        // test ecx, ecx
        if (int32_t(c.ecx) > 0) {  // 000280BA jle 0x000280D0
            // lea esp, [esp]: no change
            do {
                c.ecx = R32(c.esi);  // 000280C0 mov ecx, [esi]
                c.edx = R32(c.ecx + c.eax * 4);  // 000280C2 mov edx, [ecx+eax*4]
                W32(c.edi + c.eax * 4, c.edx);  // 000280C5 mov [edi+eax*4], edx
                c.ecx = R32(c.esi + 0x8u);  // 000280C8 mov ecx, [esi+0x08]
                c.eax = c.eax + 1u;  // 000280CB inc eax
                // cmp eax, ecx
            } while (int32_t(c.eax) < int32_t(c.ecx));  // 000280CE jl 0x000280C0
        }
        c.eax = R32(c.esi);  // 000280D0 mov eax, [esi]
        // test eax, eax
        if (c.eax != 0) {  // 000280D4 jz 0x000280E5
            Push(c, c.eax);  // 000280D6 push eax
            CallAt(c, 0x000939B0, 0x000280DC);  // 000280D7 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000280DC add esp, 0x04
            W32(c.esi, 0x0u);  // 000280DF mov dword ptr [esi], 0x00
        }
        W32(c.esi, c.edi);  // 000280E5 mov [esi], edi
        W32(c.esi + 0x4u, c.ebx);  // 000280E7 mov [esi+0x04], ebx
        c.edi = Pop(c);  // 000280EA pop edi
    }
    return Ret(c);  // 000280EB ret
}

// std_list_IncSize_4: a std::list's size (+8, list in edx) grown by ecx, the length_error "list<T> too long" thrown past 0x1fffffff elements
void std_list_IncSize_4(X86Context& c) {
    c.eax = R32(c.edx + 0x8u);  // 00028B40 mov eax, [edx+0x08]
    c.esp = c.esp - 0x44u;  // 00028B43 sub esp, 0x44
    Push(c, c.esi);  // 00028B46 push esi
    c.esi = 0x1FFFFFFFu;  // 00028B47 mov esi, 0x1FFFFFFF
    c.esi = c.esi - c.eax;  // 00028B4C sub esi, eax
    // cmp esi, ecx
    if (c.esi < c.ecx) {  // 00028B50 jnb 0x00028BBC
        Push(c, c.ebx);  // 00028B52 push ebx
        Push(c, 0x10u);  // 00028B53 push 0x10
        c.ebx = 0u;  // 00028B55 xor ebx, ebx
        c.esi = 0xFu;  // 00028B57 mov esi, 0x0F
        Push(c, 0x831848u);  // 00028B5C push 0x831848
        c.ecx = c.esp + 0x10u;  // 00028B61 lea ecx, [esp+0x10]
        W32(c.esp + 0x28u, c.esi);  // 00028B65 mov [esp+0x28], esi
        W32(c.esp + 0x24u, c.ebx);  // 00028B69 mov [esp+0x24], ebx
        W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00028B6D mov [esp+0x14], bl
        CallAt(c, 0x00015920, 0x00028B76);  // 00028B71 call 0x00015920
        c.ecx = c.esp + 0x24u;  // 00028B76 lea ecx, [esp+0x24]
        CallAt(c, 0x001EF700, 0x00028B7F);  // 00028B7A call 0x001EF700
        Push(c, 0xFFFFFFFFu);  // 00028B7F push 0xFFFFFFFF
        Push(c, c.ebx);  // 00028B81 push ebx
        c.eax = c.esp + 0x10u;  // 00028B82 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00028B86 push eax
        c.ecx = c.esp + 0x3Cu;  // 00028B87 lea ecx, [esp+0x3C]
        W32(c.esp + 0x30u, 0x7F6748u);  // 00028B8B mov dword ptr [esp+0x30], 0x7F6748
        W32(c.esp + 0x54u, c.esi);  // 00028B93 mov [esp+0x54], esi
        W32(c.esp + 0x50u, c.ebx);  // 00028B97 mov [esp+0x50], ebx
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00028B9B mov [esp+0x40], bl
        CallAt(c, 0x00014CE0, 0x00028BA4);  // 00028B9F call 0x00014CE0
        Push(c, 0x895AF4u);  // 00028BA4 push 0x895AF4
        c.ecx = c.esp + 0x28u;  // 00028BA9 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00028BAD push ecx
        W32(c.esp + 0x2Cu, 0x7F7784u);  // 00028BAE mov dword ptr [esp+0x2C], 0x7F7784
        CallAt(c, 0x001F2302, 0x00028BBB);  // 00028BB6 call 0x001F2302
        c.ebx = Pop(c);  // 00028BBB pop ebx
    }
    c.eax = c.eax + c.ecx;  // 00028BBC add eax, ecx
    W32(c.edx + 0x8u, c.eax);  // 00028BBE mov [edx+0x08], eax
    c.esi = Pop(c);  // 00028BC1 pop esi
    c.esp = c.esp + 0x44u;  // 00028BC2 add esp, 0x44
    return Ret(c);  // 00028BC5 ret
}

// VehicleSlots_Remove: a vehicle (eax) removed from the active slots of the manager (ecx): the slot found from its address, its physics freed and the last active slot moved into its place (0x2b5f0 when it is the only one)
void VehicleSlots_Remove(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.ecx);  // 0002AFB0 push ecx
    Push(c, c.ebx);  // 0002AFB1 push ebx
    Push(c, c.ebp);  // 0002AFB2 push ebp
    c.ebx = c.eax;  // 0002AFB3 mov ebx, eax
    Push(c, c.esi);  // 0002AFB5 push esi
    c.esi = c.ecx;  // 0002AFB6 mov esi, ecx
    c.edx = R32(c.esi + 0x10680u);  // 0002AFB8 mov edx, [esi+0x10680]
    c.ecx = c.ebx;  // 0002AFBE mov ecx, ebx
    flags_a = c.ecx; c.ecx = c.ecx - c.edx;  // 0002AFC0 sub ecx, edx
    c.eax = 0x2F149903u;  // 0002AFC2 mov eax, 0x2F149903
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002AFC7 imul ecx
    c.eax = R32(c.esi + 0x10684u);  // 0002AFC9 mov eax, [esi+0x10684]
    c.edx = uint32_t(int32_t(c.edx) >> 0x8u);  // 0002AFCF sar edx, 0x08
    Push(c, c.edi);  // 0002AFD2 push edi
    c.edi = c.edx;  // 0002AFD3 mov edi, edx
    c.edi = c.edi >> 0x1Fu;  // 0002AFD5 shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 0002AFD8 add edi, edx
    flags_a = c.eax; flags_b = 0x1u;  // 0002AFDA cmp eax, 0x01
    c.ebp = R32(c.esi + c.edi * 4 + 0x105C0u);  // 0002AFDD mov ebp, [esi+edi*4+0x105C0]
    if (flags_a == flags_b) {  // 0002AFE4 jnz 0x0002AFF1
        CallAt(c, 0x0002B5F0, 0x0002AFEB);  // 0002AFE6 call 0x0002B5F0
        c.edi = Pop(c);  // 0002AFEB pop edi
        c.esi = Pop(c);  // 0002AFEC pop esi
        c.ebp = Pop(c);  // 0002AFED pop ebp
        c.ebx = Pop(c);  // 0002AFEE pop ebx
        c.ecx = Pop(c);  // 0002AFEF pop ecx
        return Ret(c);  // 0002AFF0 ret
    }
    c.ecx = R32(c.ebx + 0x568u);  // 0002AFF1 mov ecx, [ebx+0x568]
    // test ecx, ecx
    if (c.ecx != 0) {  // 0002AFF9 jz 0x0002B033
        c.eax = R32(c.ebx);  // 0002AFFB mov eax, [ebx]
        W32(c.esp + 0x10u, c.eax);  // 0002AFFD mov [esp+0x10], eax
        CallAt(c, 0x000B3690, 0x0002B006);  // 0002B001 call 0x000B3690
        c.ecx = R32(c.esp + 0x10u);  // 0002B006 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0002B00A push ecx
        CallAt(c, 0x0022C0F0, 0x0002B010);  // 0002B00B call 0x0022C0F0
        c.eax = R32(c.ebx + 0x568u);  // 0002B010 mov eax, [ebx+0x568]
        c.ecx = 0x8F0470u;  // 0002B016 mov ecx, 0x8F0470
        CallAt(c, 0x0002B0A0, 0x0002B020);  // 0002B01B call 0x0002B0A0
        c.edx = R32(c.ebx);  // 0002B020 mov edx, [ebx]
        W32(c.ebx + 0x568u, 0x0u);  // 0002B022 mov dword ptr [ebx+0x568], 0x00
        W8(c.edx + 0x294u, uint8_t(0x0u));  // 0002B02C mov byte ptr [edx+0x294], 0x00
    }
    c.ebx = R32(c.esi + 0x10684u);  // 0002B033 mov ebx, [esi+0x10684]
    c.edx = R32(c.esi + 0x10680u);  // 0002B039 mov edx, [esi+0x10680]
    c.ebx = c.ebx - 1u;  // 0002B03F dec ebx
    W32(c.esi + 0x10684u, c.ebx);  // 0002B040 mov [esi+0x10684], ebx
    c.eax = c.ebx;  // 0002B046 mov eax, ebx
    c.ebx = R32(c.esi + c.eax * 4 + 0x10500u);  // 0002B048 mov ebx, [esi+eax*4+0x10500]
    c.ecx = c.ebx;  // 0002B04F mov ecx, ebx
    flags_a = c.ecx; c.ecx = c.ecx - c.edx;  // 0002B051 sub ecx, edx
    c.eax = 0x2F149903u;  // 0002B053 mov eax, 0x2F149903
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B058 imul ecx
    c.ecx = R32(c.esi + c.ebp * 4 + 0x10500u);  // 0002B05A mov ecx, [esi+ebp*4+0x10500]
    c.edx = uint32_t(int32_t(c.edx) >> 0x8u);  // 0002B061 sar edx, 0x08
    W32(c.esi + c.ebp * 4 + 0x10500u, c.ebx);  // 0002B064 mov [esi+ebp*4+0x10500], ebx
    c.eax = c.edx;  // 0002B06B mov eax, edx
    c.eax = c.eax >> 0x1Fu;  // 0002B06D shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0002B070 add eax, edx
    c.edx = R32(c.esi + 0x10684u);  // 0002B072 mov edx, [esi+0x10684]
    W32(c.esi + c.edx * 4 + 0x10500u, c.ecx);  // 0002B078 mov [esi+edx*4+0x10500], ecx
    c.ecx = R32(c.esi + 0x10684u);  // 0002B07F mov ecx, [esi+0x10684]
    W32(c.esi + c.edi * 4 + 0x105C0u, c.ecx);  // 0002B085 mov [esi+edi*4+0x105C0], ecx
    c.edi = Pop(c);  // 0002B08C pop edi
    W32(c.esi + c.eax * 4 + 0x105C0u, c.ebp);  // 0002B08D mov [esi+eax*4+0x105C0], ebp
    c.esi = Pop(c);  // 0002B094 pop esi
    c.ebp = Pop(c);  // 0002B095 pop ebp
    c.ebx = Pop(c);  // 0002B096 pop ebx
    c.ecx = Pop(c);  // 0002B097 pop ecx
    return Ret(c);  // 0002B098 ret
}

// VehicleSlots_FreeAll: the physics objects of every active vehicle slot of the manager (first argument) freed (ret 4)
void VehicleSlots_FreeAll(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002B570 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x10684u);  // 0002B574 mov ecx, [eax+0x10684]
    Push(c, c.ebx);  // 0002B57A push ebx
    c.ebx = 0u;  // 0002B57B xor ebx, ebx
    // test ecx, ecx
    if (int32_t(c.ecx) > 0) {  // 0002B57F jle 0x0002B5E2
        Push(c, c.ebp);  // 0002B581 push ebp
        Push(c, c.esi);  // 0002B582 push esi
        Push(c, c.edi);  // 0002B583 push edi
        c.ebp = c.eax + 0x10500u;  // 0002B584 lea ebp, [eax+0x10500]
        // lea ebx, [ebx]: no change
        do {
            c.esi = R32(c.ebp);  // 0002B590 mov esi, [ebp]
            c.ecx = R32(c.esi + 0x568u);  // 0002B593 mov ecx, [esi+0x568]
            // test ecx, ecx
            if (c.ecx != 0) {  // 0002B59B jz 0x0002B5D1
                c.edi = R32(c.esi);  // 0002B59D mov edi, [esi]
                CallAt(c, 0x000B3690, 0x0002B5A4);  // 0002B59F call 0x000B3690
                Push(c, c.edi);  // 0002B5A4 push edi
                CallAt(c, 0x0022C0F0, 0x0002B5AA);  // 0002B5A5 call 0x0022C0F0
                c.eax = R32(c.esi + 0x568u);  // 0002B5AA mov eax, [esi+0x568]
                c.ecx = 0x8F0470u;  // 0002B5B0 mov ecx, 0x8F0470
                CallAt(c, 0x0002B0A0, 0x0002B5BA);  // 0002B5B5 call 0x0002B0A0
                c.eax = R32(c.esi);  // 0002B5BA mov eax, [esi]
                W32(c.esi + 0x568u, 0x0u);  // 0002B5BC mov dword ptr [esi+0x568], 0x00
                W8(c.eax + 0x294u, uint8_t(0x0u));  // 0002B5C6 mov byte ptr [eax+0x294], 0x00
                c.eax = R32(c.esp + 0x14u);  // 0002B5CD mov eax, [esp+0x14]
            }
            c.ecx = R32(c.eax + 0x10684u);  // 0002B5D1 mov ecx, [eax+0x10684]
            c.ebx = c.ebx + 1u;  // 0002B5D7 inc ebx
            c.ebp = c.ebp + 0x4u;  // 0002B5D8 add ebp, 0x04
            // cmp ebx, ecx
        } while (int32_t(c.ebx) < int32_t(c.ecx));  // 0002B5DD jl 0x0002B590
        c.edi = Pop(c);  // 0002B5DF pop edi
        c.esi = Pop(c);  // 0002B5E0 pop esi
        c.ebp = Pop(c);  // 0002B5E1 pop ebp
    }
    c.ebx = Pop(c);  // 0002B5E2 pop ebx
    return Ret(c, 0x4);  // 0002B5E3 ret 0x04
}

// PhysPool6_Init: six entries of 0x1d50 bytes from the block at +0xb010 handed out in order (after 0x2b6d0), the count cleared
void PhysPool6_Init(X86Context& c) {
    Push(c, c.esi);  // 0002B740 push esi
    CallAt(c, 0x0002B6D0, 0x0002B746);  // 0002B741 call 0x0002B6D0
    c.eax = 0u;  // 0002B746 xor eax, eax
    W32(c.esi + 0xAFF8u, c.eax);  // 0002B748 mov [esi+0xAFF8], eax
    c.ecx = R32(c.esi + 0xB010u);  // 0002B74E mov ecx, [esi+0xB010]
    W32(c.esi + 0xAFE0u, c.ecx);  // 0002B754 mov [esi+0xAFE0], ecx
    W32(c.esi + 0xAFFCu, 0x1u);  // 0002B75A mov dword ptr [esi+0xAFFC], 0x01
    c.edx = R32(c.esi + 0xB010u);  // 0002B764 mov edx, [esi+0xB010]
    c.edx = c.edx + 0x1D50u;  // 0002B76A add edx, 0x1D50
    W32(c.esi + 0xAFE4u, c.edx);  // 0002B770 mov [esi+0xAFE4], edx
    W32(c.esi + 0xB000u, 0x2u);  // 0002B776 mov dword ptr [esi+0xB000], 0x02
    c.ecx = R32(c.esi + 0xB010u);  // 0002B780 mov ecx, [esi+0xB010]
    c.ecx = c.ecx + 0x3AA0u;  // 0002B786 add ecx, 0x3AA0
    W32(c.esi + 0xAFE8u, c.ecx);  // 0002B78C mov [esi+0xAFE8], ecx
    W32(c.esi + 0xB004u, 0x3u);  // 0002B792 mov dword ptr [esi+0xB004], 0x03
    c.edx = R32(c.esi + 0xB010u);  // 0002B79C mov edx, [esi+0xB010]
    c.edx = c.edx + 0x57F0u;  // 0002B7A2 add edx, 0x57F0
    W32(c.esi + 0xAFECu, c.edx);  // 0002B7A8 mov [esi+0xAFEC], edx
    W32(c.esi + 0xB008u, 0x4u);  // 0002B7AE mov dword ptr [esi+0xB008], 0x04
    c.ecx = R32(c.esi + 0xB010u);  // 0002B7B8 mov ecx, [esi+0xB010]
    c.ecx = c.ecx + 0x7540u;  // 0002B7BE add ecx, 0x7540
    W32(c.esi + 0xAFF0u, c.ecx);  // 0002B7C4 mov [esi+0xAFF0], ecx
    W32(c.esi + 0xB00Cu, 0x5u);  // 0002B7CA mov dword ptr [esi+0xB00C], 0x05
    c.edx = R32(c.esi + 0xB010u);  // 0002B7D4 mov edx, [esi+0xB010]
    c.edx = c.edx + 0x9290u;  // 0002B7DA add edx, 0x9290
    W32(c.esi + 0xAFF4u, c.edx);  // 0002B7E0 mov [esi+0xAFF4], edx
    W32(c.esi + 0xB014u, c.eax);  // 0002B7E6 mov [esi+0xB014], eax
    return Ret(c);  // 0002B7EC ret
}

// PhysPool12_Init: twelve entries of 0xd0 bytes from the block at +0x1950 handed out in order, the count cleared
void PhysPool12_Init(X86Context& c) {
    Push(c, c.ebx);  // 0002B7F0 push ebx
    Push(c, c.esi);  // 0002B7F1 push esi
    Push(c, c.edi);  // 0002B7F2 push edi
    c.ecx = 0x2u;  // 0002B7F3 mov ecx, 0x02
    c.esi = 0x270u;  // 0002B7F8 mov esi, 0x270
    c.eax = c.edx + 0x1860u;  // 0002B7FD lea eax, [edx+0x1860]
    do {
        c.edi = c.ecx - 0x2u;  // 0002B803 lea edi, [ecx-0x02]
        W32(c.eax + 0x78u, c.edi);  // 0002B806 mov [eax+0x78], edi
        c.ebx = R32(c.edx + 0x1950u);  // 0002B809 mov ebx, [edx+0x1950]
        c.edi = c.esi - 0x270u;  // 0002B80F lea edi, [esi-0x270]
        c.ebx = c.ebx + c.edi;  // 0002B815 add ebx, edi
        W32(c.eax, c.ebx);  // 0002B817 mov [eax], ebx
        c.ebx = c.ecx - 0x1u;  // 0002B819 lea ebx, [ecx-0x01]
        W32(c.eax + 0x7Cu, c.ebx);  // 0002B81C mov [eax+0x7C], ebx
        c.ebx = R32(c.edx + 0x1950u);  // 0002B81F mov ebx, [edx+0x1950]
        c.edi = c.ebx + c.edi * 1 + 0xD0u;  // 0002B825 lea edi, [ebx+edi*1+0xD0]
        W32(c.eax + 0x4u, c.edi);  // 0002B82C mov [eax+0x04], edi
        W32(c.eax + 0x80u, c.ecx);  // 0002B82F mov [eax+0x80], ecx
        c.edi = R32(c.edx + 0x1950u);  // 0002B835 mov edi, [edx+0x1950]
        c.edi = c.esi + c.edi * 1 - 0xD0u;  // 0002B83B lea edi, [esi+edi*1-0xD0]
        W32(c.eax + 0x8u, c.edi);  // 0002B842 mov [eax+0x08], edi
        c.edi = c.ecx + 0x1u;  // 0002B845 lea edi, [ecx+0x01]
        W32(c.eax + 0x84u, c.edi);  // 0002B848 mov [eax+0x84], edi
        c.edi = R32(c.edx + 0x1950u);  // 0002B84E mov edi, [edx+0x1950]
        c.edi = c.edi + c.esi;  // 0002B854 add edi, esi
        W32(c.eax + 0xCu, c.edi);  // 0002B856 mov [eax+0x0C], edi
        c.edi = c.ecx + 0x2u;  // 0002B859 lea edi, [ecx+0x02]
        W32(c.eax + 0x88u, c.edi);  // 0002B85C mov [eax+0x88], edi
        c.edi = R32(c.edx + 0x1950u);  // 0002B862 mov edi, [edx+0x1950]
        c.edi = c.esi + c.edi * 1 + 0xD0u;  // 0002B868 lea edi, [esi+edi*1+0xD0]
        W32(c.eax + 0x10u, c.edi);  // 0002B86F mov [eax+0x10], edi
        c.edi = c.ecx + 0x3u;  // 0002B872 lea edi, [ecx+0x03]
        W32(c.eax + 0x8Cu, c.edi);  // 0002B875 mov [eax+0x8C], edi
        c.edi = R32(c.edx + 0x1950u);  // 0002B87B mov edi, [edx+0x1950]
        c.edi = c.esi + c.edi * 1 + 0x1A0u;  // 0002B881 lea edi, [esi+edi*1+0x1A0]
        c.ecx = c.ecx + 0x6u;  // 0002B888 add ecx, 0x06
        W32(c.eax + 0x14u, c.edi);  // 0002B88B mov [eax+0x14], edi
        c.edi = c.ecx - 0x2u;  // 0002B88E lea edi, [ecx-0x02]
        c.eax = c.eax + 0x18u;  // 0002B891 add eax, 0x18
        c.esi = c.esi + 0x4E0u;  // 0002B894 add esi, 0x4E0
        // cmp edi, 0x1E
    } while (int32_t(c.edi) < int32_t(0x1Eu));  // 0002B89D jl 0x0002B803
    c.edi = Pop(c);  // 0002B8A3 pop edi
    c.esi = Pop(c);  // 0002B8A4 pop esi
    W32(c.edx + 0x1954u, 0x0u);  // 0002B8A5 mov dword ptr [edx+0x1954], 0x00
    c.ebx = Pop(c);  // 0002B8AF pop ebx
    return Ret(c);  // 0002B8B0 ret
}

// PhysPool5_Init: five entries of 0x220 bytes from the block at +0xac8 handed out in order, the count cleared
void PhysPool5_Init(X86Context& c) {
    c.ecx = 0u;  // 0002B8C0 xor ecx, ecx
    W32(c.eax + 0xAB4u, c.ecx);  // 0002B8C2 mov [eax+0xAB4], ecx
    c.edx = R32(c.eax + 0xAC8u);  // 0002B8C8 mov edx, [eax+0xAC8]
    W32(c.eax + 0xAA0u, c.edx);  // 0002B8CE mov [eax+0xAA0], edx
    W32(c.eax + 0xAB8u, 0x1u);  // 0002B8D4 mov dword ptr [eax+0xAB8], 0x01
    c.edx = R32(c.eax + 0xAC8u);  // 0002B8DE mov edx, [eax+0xAC8]
    c.edx = c.edx + 0x220u;  // 0002B8E4 add edx, 0x220
    W32(c.eax + 0xAA4u, c.edx);  // 0002B8EA mov [eax+0xAA4], edx
    W32(c.eax + 0xABCu, 0x2u);  // 0002B8F0 mov dword ptr [eax+0xABC], 0x02
    c.edx = R32(c.eax + 0xAC8u);  // 0002B8FA mov edx, [eax+0xAC8]
    c.edx = c.edx + 0x440u;  // 0002B900 add edx, 0x440
    W32(c.eax + 0xAA8u, c.edx);  // 0002B906 mov [eax+0xAA8], edx
    W32(c.eax + 0xAC0u, 0x3u);  // 0002B90C mov dword ptr [eax+0xAC0], 0x03
    c.edx = R32(c.eax + 0xAC8u);  // 0002B916 mov edx, [eax+0xAC8]
    c.edx = c.edx + 0x660u;  // 0002B91C add edx, 0x660
    W32(c.eax + 0xAACu, c.edx);  // 0002B922 mov [eax+0xAAC], edx
    W32(c.eax + 0xAC4u, 0x4u);  // 0002B928 mov dword ptr [eax+0xAC4], 0x04
    c.edx = R32(c.eax + 0xAC8u);  // 0002B932 mov edx, [eax+0xAC8]
    c.edx = c.edx + 0x880u;  // 0002B938 add edx, 0x880
    W32(c.eax + 0xAB0u, c.edx);  // 0002B93E mov [eax+0xAB0], edx
    W32(c.eax + 0xACCu, c.ecx);  // 0002B944 mov [eax+0xACC], ecx
    return Ret(c);  // 0002B94A ret
}

// Mem_AllocPhysicalPools: the physical memory pools made (0x232b000 bytes contiguous and 0x3ac000 write-combined) and their bounds kept at 0x901af0..0x901b10
void Mem_AllocPhysicalPools(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00043FB0 sub esp, 0x20
    c.eax = c.esp;  // 00043FB3 lea eax, [esp]
    Push(c, c.eax);  // 00043FB6 push eax
    CallAt(c, 0x001E7C35, 0x00043FBC);  // 00043FB7 call 0x001E7C35
    Push(c, 0x4u);  // 00043FBC push 0x04
    Push(c, 0x1000u);  // 00043FBE push 0x1000
    Push(c, 0xFFFFFFFFu);  // 00043FC3 push 0xFFFFFFFF
    Push(c, 0x232B000u);  // 00043FC5 push 0x232B000
    W32(0x901AFCu, 0xFFFFFFFFu);  // 00043FCA mov dword ptr [0x00901AFC], 0xFFFFFFFF
    W32(0x901B00u, 0xFFFFFFFFu);  // 00043FD4 mov dword ptr [0x00901B00], 0xFFFFFFFF
    W32(0x901B04u, 0x0u);  // 00043FDE mov dword ptr [0x00901B04], 0x00
    W32(0x901AF8u, 0x232B000u);  // 00043FE8 mov dword ptr [0x00901AF8], 0x232B000
    CallAt(c, 0x001E763A, 0x00043FF7);  // 00043FF2 call 0x001E763A
    c.ecx = R32(0x901AF8u);  // 00043FF7 mov ecx, [0x00901AF8]
    Push(c, 0x404u);  // 00043FFD push 0x404
    Push(c, 0x1000u);  // 00044002 push 0x1000
    W32(0x901AF0u, c.eax);  // 00044007 mov [0x00901AF0], eax
    Push(c, 0xFFFFFFFFu);  // 0004400C push 0xFFFFFFFF
    c.eax = c.eax + c.ecx;  // 0004400E add eax, ecx
    Push(c, 0x3AC000u);  // 00044010 push 0x3AC000
    W32(0x901AF4u, c.eax);  // 00044015 mov [0x00901AF4], eax
    W32(0x901B10u, 0x3AC000u);  // 0004401A mov dword ptr [0x00901B10], 0x3AC000
    CallAt(c, 0x001E763A, 0x00044029);  // 00044024 call 0x001E763A
    c.edx = R32(0x901B10u);  // 00044029 mov edx, [0x00901B10]
    W32(0x901B08u, c.eax);  // 0004402F mov [0x00901B08], eax
    c.eax = c.eax + c.edx;  // 00044034 add eax, edx
    W32(0x901B0Cu, c.eax);  // 00044036 mov [0x00901B0C], eax
    c.esp = c.esp + 0x20u;  // 0004403B add esp, 0x20
    return Ret(c);  // 0004403E ret
}

// Mem_GetPhysicalPoolEnd: the end of the physical pool, the pools made first when it is still 0
void Mem_GetPhysicalPoolEnd(X86Context& c) {
    c.eax = R32(0x901AF4u);  // 00044040 mov eax, [0x00901AF4]
    // test eax, eax
    if (c.eax == 0) {  // 00044047 jnz 0x00044053
        CallAt(c, 0x00043FB0, 0x0004404E);  // 00044049 call 0x00043FB0
        c.eax = R32(0x901AF4u);  // 0004404E mov eax, [0x00901AF4]
    }
    return Ret(c);  // 00044053 ret
}

// Mem_GetPhysicalPoolStart: the start of the physical pool, the pools made first when it is still 0
void Mem_GetPhysicalPoolStart(X86Context& c) {
    c.eax = R32(0x901AF0u);  // 00044060 mov eax, [0x00901AF0]
    // test eax, eax
    if (c.eax == 0) {  // 00044067 jnz 0x00044073
        CallAt(c, 0x00043FB0, 0x0004406E);  // 00044069 call 0x00043FB0
        c.eax = R32(0x901AF0u);  // 0004406E mov eax, [0x00901AF0]
    }
    return Ret(c);  // 00044073 ret
}

// Mem_GetDebugPoolStart: the debug pool word (0x901afc), the pools made first when it is still 0
void Mem_GetDebugPoolStart(X86Context& c) {
    c.eax = R32(0x901AFCu);  // 000440A0 mov eax, [0x00901AFC]
    // test eax, eax
    if (c.eax == 0) {  // 000440A7 jnz 0x000440B3
        CallAt(c, 0x00043FB0, 0x000440AE);  // 000440A9 call 0x00043FB0
        c.eax = R32(0x901AFCu);  // 000440AE mov eax, [0x00901AFC]
    }
    return Ret(c);  // 000440B3 ret
}

// Mem_GetWCPoolEnd: the end of the write-combined pool, the pools made first when it is still 0
void Mem_GetWCPoolEnd(X86Context& c) {
    c.eax = R32(0x901B0Cu);  // 000440C0 mov eax, [0x00901B0C]
    // test eax, eax
    if (c.eax == 0) {  // 000440C7 jnz 0x000440D3
        CallAt(c, 0x00043FB0, 0x000440CE);  // 000440C9 call 0x00043FB0
        c.eax = R32(0x901B0Cu);  // 000440CE mov eax, [0x00901B0C]
    }
    return Ret(c);  // 000440D3 ret
}

// Mem_GetWCPoolStart: the start of the write-combined pool, the pools made first when it is still 0
void Mem_GetWCPoolStart(X86Context& c) {
    c.eax = R32(0x901B08u);  // 000440E0 mov eax, [0x00901B08]
    // test eax, eax
    if (c.eax == 0) {  // 000440E7 jnz 0x000440F3
        CallAt(c, 0x00043FB0, 0x000440EE);  // 000440E9 call 0x00043FB0
        c.eax = R32(0x901B08u);  // 000440EE mov eax, [0x00901B08]
    }
    return Ret(c);  // 000440F3 ret
}

// PtrList_AllHave24: true when every entry of the counted pointer list (ecx) has a non-zero word at +0x24
void PtrList_AllHave24(X86Context& c) {
    uint32_t flags_a = 0;
    c.edx = R32(c.ecx);  // 000445D0 mov edx, [ecx]
    Push(c, c.esi);  // 000445D2 push esi
    c.eax = 0u;  // 000445D3 xor eax, eax
    flags_a = c.edx;  // 000445D5 test edx, edx
    Push(c, c.edi);  // 000445D7 push edi
    if (int32_t(flags_a) > 0) {  // 000445D8 jle 0x000445F1
        c.ecx = c.ecx + 0x4u;  // 000445DA add ecx, 0x04
        // lea ecx, [ecx]: no change
        do {
            c.esi = R32(c.ecx);  // 000445E0 mov esi, [ecx]
            c.edi = R32(c.esi + 0x24u);  // 000445E2 mov edi, [esi+0x24]
            // test edi, edi
            if (c.edi != 0) {  // 000445E7 jnz 0x000445F6
                c.edi = Pop(c);  // 000445F6 pop edi
                SetLow8(c.eax, (0u));  // 000445F7 xor al, al
                c.esi = Pop(c);  // 000445F9 pop esi
                return Ret(c);  // 000445FA ret
            }
            c.eax = c.eax + 1u;  // 000445E9 inc eax
            c.ecx = c.ecx + 0x4u;  // 000445EA add ecx, 0x04
            // cmp eax, edx
        } while (int32_t(c.eax) < int32_t(c.edx));  // 000445EF jl 0x000445E0
    }
    c.edi = Pop(c);  // 000445F1 pop edi
    SetLow8(c.eax, 0x1u);  // 000445F2 mov al, 0x01
    c.esi = Pop(c);  // 000445F4 pop esi
    return Ret(c);  // 000445F5 ret
    c.edi = Pop(c);  // 000445F6 pop edi
    SetLow8(c.eax, (0u));  // 000445F7 xor al, al
    c.esi = Pop(c);  // 000445F9 pop esi
    return Ret(c);  // 000445FA ret
}

// SmallHeap_InitPool: a fixed-size pool: element size, count, block, tag and owner kept, the block allocated (0x42c50) and every element put on the free list (ret 0x10)
void SmallHeap_InitPool(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x8u);  // 00044620 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 00044624 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 00044628 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00044629 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 0004462D push ebp
    Push(c, c.esi);  // 0004462E push esi
    Push(c, c.edi);  // 0004462F push edi
    c.esi = c.ecx;  // 00044630 mov esi, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00044632 mov ecx, [esp+0x1C]
    c.edi = c.ebx;  // 00044636 mov edi, ebx
    c.edi = uint32_t(int32_t(c.edi) * int32_t(c.eax));  // 00044638 imul edi, eax
    c.ebp = 0u;  // 0004463B xor ebp, ebp
    W32(c.esi + 0x4u, c.eax);  // 0004463D mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 00044640 mov [esi+0x08], eax
    W32(c.esi + 0x10u, c.edx);  // 00044643 mov [esi+0x10], edx
    W32(c.esi, c.ebx);  // 00044646 mov [esi], ebx
    W32(c.esi + 0xCu, c.ecx);  // 00044648 mov [esi+0x0C], ecx
    W32(c.esi + 0x14u, c.ebp);  // 0004464B mov [esi+0x14], ebp
    W32(c.esi + 0x18u, c.ebp);  // 0004464E mov [esi+0x18], ebp
    W32(c.esi + 0x20u, c.ebp);  // 00044651 mov [esi+0x20], ebp
    W32(c.esi + 0x24u, c.ebp);  // 00044654 mov [esi+0x24], ebp
    c.eax = R32(c.esi + 0x10u);  // 00044657 mov eax, [esi+0x10]
    Push(c, c.edi);  // 0004465A push edi
    Push(c, c.eax);  // 0004465B push eax
    CallAt(c, 0x00042C50, 0x00044661);  // 0004465C call 0x00042C50
    c.ecx = c.eax + c.edi * 1;  // 00044661 lea ecx, [eax+edi*1]
    W32(c.esi + 0x1Cu, c.ecx);  // 00044664 mov [esi+0x1C], ecx
    c.ecx = R32(c.esi + 0x4u);  // 00044667 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x8u;  // 0004466A add esp, 0x08
    c.ecx = c.ecx - 1u; flags_a = c.ecx;  // 0004466D dec ecx
    W32(c.esi + 0x18u, c.eax);  // 0004466E mov [esi+0x18], eax
    if (int32_t(flags_a) >= 0) {  // 00044671 js 0x0004469E
        c.edx = c.ecx + 0x1u;  // 00044673 lea edx, [ecx+0x01]
        do {
            // cmp eax, ebp
            if (c.eax != c.ebp) {  // 00044678 jz 0x0004468C
                SetLow16(c.ecx, uint32_t(R16(c.esi + 0xCu)));  // 0004467A mov cx, [esi+0x0C]
                W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 0004467E mov [eax], cx
                W16(c.eax + 0x2u, uint16_t((c.ebp & 0xFFFF)));  // 00044681 mov [eax+0x02], bp
                W32(c.eax + 0x4u, c.ebp);  // 00044685 mov [eax+0x04], ebp
                c.ecx = c.eax;  // 00044688 mov ecx, eax
            } else {
                c.ecx = 0u;  // 0004468C xor ecx, ecx
            }
            c.edi = R32(c.esi + 0x24u);  // 0004468E mov edi, [esi+0x24]
            c.ecx = c.ecx + 0x4u;  // 00044691 add ecx, 0x04
            c.eax = c.eax + c.ebx;  // 00044694 add eax, ebx
            c.edx = c.edx - 1u; flags_a = c.edx;  // 00044696 dec edx
            W32(c.ecx, c.edi);  // 00044697 mov [ecx], edi
            W32(c.esi + 0x24u, c.ecx);  // 00044699 mov [esi+0x24], ecx
        } while (flags_a != 0);  // 0004469C jnz 0x00044676
    }
    c.edi = Pop(c);  // 0004469E pop edi
    c.eax = c.esi;  // 0004469F mov eax, esi
    c.esi = Pop(c);  // 000446A1 pop esi
    c.ebp = Pop(c);  // 000446A2 pop ebp
    c.ebx = Pop(c);  // 000446A3 pop ebx
    return Ret(c, 0x10);  // 000446A4 ret 0x10
}

// nglMaterialFindTextureOrDefault: the texture of the name (0x63570), 0 for no name or when none is found
void nglMaterialFindTextureOrDefault(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000456C0 mov eax, [esp+0x04]
    // cmp dword ptr [eax], 0x00
    if (R32(c.eax) != 0x0u) {  // 000456C7 jz 0x000456D4
        Push(c, c.eax);  // 000456C9 push eax
        CallAt(c, 0x00063570, 0x000456CF);  // 000456CA call 0x00063570
        c.esp = c.esp + 0x4u;  // 000456CF add esp, 0x04
    } else {
        c.eax = 0u;  // 000456D4 xor eax, eax
    }
    // cmp eax, [0x009026F8]
    if (c.eax == R32(0x9026F8u)) {  // 000456DC jnz 0x000456E0
        c.eax = 0u;  // 000456DE xor eax, eax
    }
    return Ret(c);  // 000456E0 ret
}

// cdSimpleInstance_InitList: an instance list: two words kept, a block of 0xc000 bytes allocated (0x93950) (ret 8)
void cdSimpleInstance_InitList(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00046320 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00046324 push esi
    c.esi = c.ecx;  // 00046325 mov esi, ecx
    c.ecx = R32(c.esp + 0xCu);  // 00046327 mov ecx, [esp+0x0C]
    Push(c, 0x0u);  // 0004632B push 0x00
    Push(c, 0x10u);  // 0004632D push 0x10
    Push(c, 0xC000u);  // 0004632F push 0xC000
    W32(c.esi, c.eax);  // 00046334 mov [esi], eax
    W32(c.esi + 0x4u, c.ecx);  // 00046336 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, 0x0u);  // 00046339 mov dword ptr [esi+0x08], 0x00
    CallAt(c, 0x00093950, 0x00046345);  // 00046340 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00046345 add esp, 0x0C
    W32(c.esi + 0x10u, c.eax);  // 00046348 mov [esi+0x10], eax
    W32(c.esi + 0xCu, 0x0u);  // 0004634B mov dword ptr [esi+0x0C], 0x00
    c.esi = Pop(c);  // 00046352 pop esi
    return Ret(c, 0x8);  // 00046353 ret 0x08
}

// cdSimpleInstance_FreeList: the instance list's block (+0x10) freed
void cdSimpleInstance_FreeList(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 00046360 mov eax, [ecx+0x10]
    Push(c, c.eax);  // 00046363 push eax
    CallAt(c, 0x000939B0, 0x00046369);  // 00046364 call 0x000939B0
    c.ecx = Pop(c);  // 00046369 pop ecx
    return Ret(c);  // 0004636A ret
}

// nglShader_RegisterName: a shader object (ecx) given the next id (0x9028ec) and its name registered in the shader name list (0x902ac0)
void nglShader_RegisterName(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00046D80 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00046D85 sub esp, 0x20
    Push(c, c.esi);  // 00046D88 push esi
    c.esi = c.ecx;  // 00046D89 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 00046D8B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 00046D8E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00046D94 inc edx
    c.eax = c.esp + 0x4u;  // 00046D95 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00046D99 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 00046D9F mov edx, [esi]
    Push(c, c.eax);  // 00046DA1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00046DA5);  // 00046DA2 call [edx+0x04]
    c.edx = R32(c.esi);  // 00046DA5 mov edx, [esi]
    Push(c, c.esi);  // 00046DA7 push esi
    c.eax = c.esp + 0x8u;  // 00046DA8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00046DAC push eax
    c.ecx = c.esi;  // 00046DAD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00046DB2);  // 00046DAF call [edx+0x04]
    Push(c, c.eax);  // 00046DB2 push eax
    c.ecx = 0x902AC0u;  // 00046DB3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x00046DBD);  // 00046DB8 call 0x00093C70
    c.esi = Pop(c);  // 00046DBD pop esi
    c.esp = c.esp + 0x20u;  // 00046DBE add esp, 0x20
    return Ret(c);  // 00046DC1 ret
}

// ShaderPCUV_Init: the PCUV shader object made (vtable 0x7b4160), put on the shader list (0x909904) and kept at 0x901ecc
void ShaderPCUV_Init(X86Context& c) {
    Push(c, 0xCu);  // 000472A0 push 0x0C
    CallAt(c, 0x00042C10, 0x000472A7);  // 000472A2 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 000472A7 add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 000472AC jz 0x000472CE
        W32(c.eax, 0x7B3EC0u);  // 000472AE mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 000472B4 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 000472BA mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 000472BD mov [0x00909904], eax
        W32(c.eax, 0x7B4160u);  // 000472C2 mov dword ptr [eax], 0x7B4160
        W32(0x901ECCu, c.eax);  // 000472C8 mov [0x00901ECC], eax
        return Ret(c);  // 000472CD ret
    }
    W32(0x901ECCu, 0x0u);  // 000472CE mov dword ptr [0x00901ECC], 0x00
    return Ret(c);  // 000472D8 ret
}

// nglMaterial_ReleaseTexture: the material's texture (+0x1c) released and cleared (ret 4)
void nglMaterial_ReleaseTexture(X86Context& c) {
    Push(c, c.esi);  // 000485E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000485E1 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 000485E5 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 000485E8 push eax
    CallAt(c, 0x00063630, 0x000485EE);  // 000485E9 call 0x00063630
    c.esp = c.esp + 0x4u;  // 000485EE add esp, 0x04
    W32(c.esi + 0x1Cu, 0x0u);  // 000485F1 mov dword ptr [esi+0x1C], 0x00
    c.esi = Pop(c);  // 000485F8 pop esi
    return Ret(c, 0x4);  // 000485F9 ret 0x04
}

// cdGlass_Register: the glass shader's name registered, its settings and textures loaded and its constant set
void cdGlass_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00048920 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00048925 sub esp, 0x20
    Push(c, c.esi);  // 00048928 push esi
    c.esi = c.ecx;  // 00048929 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004892B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004892E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00048934 inc edx
    c.eax = c.esp + 0x4u;  // 00048935 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00048939 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004893F mov edx, [esi]
    Push(c, c.eax);  // 00048941 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00048945);  // 00048942 call [edx+0x04]
    c.edx = R32(c.esi);  // 00048945 mov edx, [esi]
    Push(c, c.esi);  // 00048947 push esi
    c.eax = c.esp + 0x8u;  // 00048948 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004894C push eax
    c.ecx = c.esi;  // 0004894D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00048952);  // 0004894F call [edx+0x04]
    Push(c, c.eax);  // 00048952 push eax
    c.ecx = 0x902AC0u;  // 00048953 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004895D);  // 00048958 call 0x00093C70
    Push(c, 0x897FB0u);  // 0004895D push 0x897FB0
    CallAt(c, 0x00049060, 0x00048967);  // 00048962 call 0x00049060
    CallAt(c, 0x000490A0, 0x0004896C);  // 00048967 call 0x000490A0
    c.ecx = R32(0x89A9C8u);  // 0004896C mov ecx, [0x0089A9C8]
    Push(c, c.ecx);  // 00048972 push ecx
    Push(c, 0x901FF8u);  // 00048973 push 0x901FF8
    CallAt(c, 0x00076210, 0x0004897D);  // 00048978 call 0x00076210
    c.esp = c.esp + 0xCu;  // 0004897D add esp, 0x0C
    c.esi = Pop(c);  // 00048980 pop esi
    c.esp = c.esp + 0x20u;  // 00048981 add esp, 0x20
    return Ret(c);  // 00048984 ret
}

// cdGlass_LoadTextures: the glass material's two textures found (+0x18 to +0x1c, +0x20 to +0x24), the flag bit 2 of +0x30 set when the second is there (ret 4)
void cdGlass_LoadTextures(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 000490F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000490F1 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 000490F5 mov eax, [esi+0x18]
    Push(c, c.eax);  // 000490F8 push eax
    CallAt(c, 0x000456A0, 0x000490FE);  // 000490F9 call 0x000456A0
    c.ecx = R32(c.esi + 0x20u);  // 000490FE mov ecx, [esi+0x20]
    Push(c, c.ecx);  // 00049101 push ecx
    W32(c.esi + 0x1Cu, c.eax);  // 00049102 mov [esi+0x1C], eax
    CallAt(c, 0x000456A0, 0x0004910A);  // 00049105 call 0x000456A0
    c.esp = c.esp + 0x8u;  // 0004910A add esp, 0x08
    flags_a = c.eax;  // 0004910D test eax, eax
    W32(c.esi + 0x24u, c.eax);  // 0004910F mov [esi+0x24], eax
    if (flags_a != 0) {  // 00049112 jz 0x00049120
        // cmp eax, [0x009026F8]
        if (c.eax == R32(0x9026F8u)) {  // 0004911A jz 0x00049120
            c.esi = Pop(c);  // 00049120 pop esi
            return Ret(c, 0x4);  // 00049121 ret 0x04
        }
        W32(c.esi + 0x30u, R32(c.esi + 0x30u) | 0x2u);  // 0004911C or dword ptr [esi+0x30], 0x02
    }
    c.esi = Pop(c);  // 00049120 pop esi
    return Ret(c, 0x4);  // 00049121 ret 0x04
}

// nglMaterial_ReleaseTwoTextures: the material's two textures (+0x1c, +0x24) released (ret 4)
void nglMaterial_ReleaseTwoTextures(X86Context& c) {
    Push(c, c.esi);  // 00049130 push esi
    c.esi = R32(c.esp + 0x8u);  // 00049131 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 00049135 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 00049138 push eax
    CallAt(c, 0x00063630, 0x0004913E);  // 00049139 call 0x00063630
    c.ecx = R32(c.esi + 0x24u);  // 0004913E mov ecx, [esi+0x24]
    Push(c, c.ecx);  // 00049141 push ecx
    CallAt(c, 0x00063630, 0x00049147);  // 00049142 call 0x00063630
    c.esp = c.esp + 0x8u;  // 00049147 add esp, 0x08
    c.esi = Pop(c);  // 0004914A pop esi
    return Ret(c, 0x4);  // 0004914B ret 0x04
}

// cdSimpleAlpha_Register: the simple alpha shader's name registered and its settings loaded
void cdSimpleAlpha_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00049B90 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00049B95 sub esp, 0x20
    Push(c, c.esi);  // 00049B98 push esi
    c.esi = c.ecx;  // 00049B99 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 00049B9B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 00049B9E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00049BA4 inc edx
    c.eax = c.esp + 0x4u;  // 00049BA5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00049BA9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 00049BAF mov edx, [esi]
    Push(c, c.eax);  // 00049BB1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00049BB5);  // 00049BB2 call [edx+0x04]
    c.edx = R32(c.esi);  // 00049BB5 mov edx, [esi]
    Push(c, c.esi);  // 00049BB7 push esi
    c.eax = c.esp + 0x8u;  // 00049BB8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00049BBC push eax
    c.ecx = c.esi;  // 00049BBD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00049BC2);  // 00049BBF call [edx+0x04]
    Push(c, c.eax);  // 00049BC2 push eax
    c.ecx = 0x902AC0u;  // 00049BC3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x00049BCD);  // 00049BC8 call 0x00093C70
    Push(c, 0x8980F0u);  // 00049BCD push 0x8980F0
    CallAt(c, 0x0004A8A0, 0x00049BD7);  // 00049BD2 call 0x0004A8A0
    c.esp = c.esp + 0x4u;  // 00049BD7 add esp, 0x04
    CallAt(c, 0x0004A8E0, 0x00049BDF);  // 00049BDA call 0x0004A8E0
    CallAt(c, 0x0004A910, 0x00049BE4);  // 00049BDF call 0x0004A910
    c.esi = Pop(c);  // 00049BE4 pop esi
    c.esp = c.esp + 0x20u;  // 00049BE5 add esp, 0x20
    return Ret(c);  // 00049BE8 ret
}

// nglMaterial_ReleaseTexture1C: the texture at +0x1c of the material (first argument) released (ret 4)
void nglMaterial_ReleaseTexture1C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004BFC0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x1Cu);  // 0004BFC4 mov ecx, [eax+0x1C]
    Push(c, c.ecx);  // 0004BFC7 push ecx
    CallAt(c, 0x00063630, 0x0004BFCD);  // 0004BFC8 call 0x00063630
    c.ecx = Pop(c);  // 0004BFCD pop ecx
    return Ret(c, 0x4);  // 0004BFCE ret 0x04
}

// cdPrelit_Register: the prelit shader's name registered and its four constants set
void cdPrelit_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004C380 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004C385 sub esp, 0x20
    Push(c, c.esi);  // 0004C388 push esi
    c.esi = c.ecx;  // 0004C389 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004C38B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004C38E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004C394 inc edx
    c.eax = c.esp + 0x4u;  // 0004C395 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004C399 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004C39F mov edx, [esi]
    Push(c, c.eax);  // 0004C3A1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004C3A5);  // 0004C3A2 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004C3A5 mov edx, [esi]
    Push(c, c.esi);  // 0004C3A7 push esi
    c.eax = c.esp + 0x8u;  // 0004C3A8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004C3AC push eax
    c.ecx = c.esi;  // 0004C3AD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004C3B2);  // 0004C3AF call [edx+0x04]
    Push(c, c.eax);  // 0004C3B2 push eax
    c.ecx = 0x902AC0u;  // 0004C3B3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004C3BD);  // 0004C3B8 call 0x00093C70
    c.ecx = R32(0x89BD94u);  // 0004C3BD mov ecx, [0x0089BD94]
    Push(c, c.ecx);  // 0004C3C3 push ecx
    Push(c, 0x8985F0u);  // 0004C3C4 push 0x8985F0
    Push(c, 0x902064u);  // 0004C3C9 push 0x902064
    CallAt(c, 0x000761F0, 0x0004C3D3);  // 0004C3CE call 0x000761F0
    c.edx = R32(0x89BE88u);  // 0004C3D3 mov edx, [0x0089BE88]
    Push(c, c.edx);  // 0004C3D9 push edx
    Push(c, 0x902060u);  // 0004C3DA push 0x902060
    CallAt(c, 0x00076210, 0x0004C3E4);  // 0004C3DF call 0x00076210
    c.eax = R32(0x89BF80u);  // 0004C3E4 mov eax, [0x0089BF80]
    Push(c, c.eax);  // 0004C3E9 push eax
    Push(c, 0x902070u);  // 0004C3EA push 0x902070
    CallAt(c, 0x00076210, 0x0004C3F4);  // 0004C3EF call 0x00076210
    c.ecx = R32(0x89C078u);  // 0004C3F4 mov ecx, [0x0089C078]
    Push(c, c.ecx);  // 0004C3FA push ecx
    Push(c, 0x90206Cu);  // 0004C3FB push 0x90206C
    CallAt(c, 0x00076210, 0x0004C405);  // 0004C400 call 0x00076210
    c.esp = c.esp + 0x24u;  // 0004C405 add esp, 0x24
    c.esi = Pop(c);  // 0004C408 pop esi
    c.esp = c.esp + 0x20u;  // 0004C409 add esp, 0x20
    return Ret(c);  // 0004C40C ret
}

// nglMaterial_LoadBaseAndOptional: the material's base texture (+0x18) and optional texture (+0x20, 0 when missing) found (ret 4)
void nglMaterial_LoadBaseAndOptional(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 0004C6E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004C6E1 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 0004C6E5 mov eax, [esi+0x18]
    Push(c, c.eax);  // 0004C6E8 push eax
    CallAt(c, 0x000456A0, 0x0004C6EE);  // 0004C6E9 call 0x000456A0
    c.ecx = R32(c.esi + 0x20u);  // 0004C6EE mov ecx, [esi+0x20]
    Push(c, c.ecx);  // 0004C6F1 push ecx
    W32(c.esi + 0x1Cu, c.eax);  // 0004C6F2 mov [esi+0x1C], eax
    CallAt(c, 0x000456C0, 0x0004C6FA);  // 0004C6F5 call 0x000456C0
    c.esp = c.esp + 0x8u;  // 0004C6FA add esp, 0x08
    flags_a = c.eax;  // 0004C6FD test eax, eax
    W32(c.esi + 0x24u, c.eax);  // 0004C6FF mov [esi+0x24], eax
    if (flags_a != 0) {  // 0004C702 jz 0x0004C70C
        // cmp eax, [0x009026F8]
        if (c.eax != R32(0x9026F8u)) {  // 0004C70A jnz 0x0004C713
            c.esi = Pop(c);  // 0004C713 pop esi
            return Ret(c, 0x4);  // 0004C714 ret 0x04
        }
    }
    W32(c.esi + 0x24u, 0x0u);  // 0004C70C mov dword ptr [esi+0x24], 0x00
    c.esi = Pop(c);  // 0004C713 pop esi
    return Ret(c, 0x4);  // 0004C714 ret 0x04
}

// nglMaterial_ReleaseBaseAndOptional: the material's base texture and its optional one (when there) released (ret 4)
void nglMaterial_ReleaseBaseAndOptional(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 0004C720 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004C721 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 0004C725 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 0004C728 push eax
    CallAt(c, 0x00063630, 0x0004C72E);  // 0004C729 call 0x00063630
    c.eax = R32(c.esi + 0x24u);  // 0004C72E mov eax, [esi+0x24]
    c.esp = c.esp + 0x4u;  // 0004C731 add esp, 0x04
    flags_a = c.eax;  // 0004C734 test eax, eax
    c.esi = Pop(c);  // 0004C736 pop esi
    if (flags_a != 0) {  // 0004C737 jz 0x0004C740
        Push(c, c.eax);  // 0004C739 push eax
        CallAt(c, 0x00063630, 0x0004C73F);  // 0004C73A call 0x00063630
        c.ecx = Pop(c);  // 0004C73F pop ecx
    }
    return Ret(c, 0x4);  // 0004C740 ret 0x04
}

// nglMaterial_LoadTexture: the material's texture (+0x18) found and kept at +0x1c (ret 4)
void nglMaterial_LoadTexture(X86Context& c) {
    Push(c, c.esi);  // 0004E710 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004E711 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 0004E715 mov eax, [esi+0x18]
    Push(c, c.eax);  // 0004E718 push eax
    CallAt(c, 0x000456A0, 0x0004E71E);  // 0004E719 call 0x000456A0
    c.esp = c.esp + 0x4u;  // 0004E71E add esp, 0x04
    W32(c.esi + 0x1Cu, c.eax);  // 0004E721 mov [esi+0x1C], eax
    c.esi = Pop(c);  // 0004E724 pop esi
    return Ret(c, 0x4);  // 0004E725 ret 0x04
}

// cdRiver_Register: the river shader's name registered, its settings loaded and its two constants set
void cdRiver_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004E8A0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004E8A5 sub esp, 0x20
    Push(c, c.esi);  // 0004E8A8 push esi
    c.esi = c.ecx;  // 0004E8A9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004E8AB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004E8AE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004E8B4 inc edx
    c.eax = c.esp + 0x4u;  // 0004E8B5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004E8B9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004E8BF mov edx, [esi]
    Push(c, c.eax);  // 0004E8C1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004E8C5);  // 0004E8C2 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004E8C5 mov edx, [esi]
    Push(c, c.esi);  // 0004E8C7 push esi
    c.eax = c.esp + 0x8u;  // 0004E8C8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004E8CC push eax
    c.ecx = c.esi;  // 0004E8CD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004E8D2);  // 0004E8CF call [edx+0x04]
    Push(c, c.eax);  // 0004E8D2 push eax
    c.ecx = 0x902AC0u;  // 0004E8D3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004E8DD);  // 0004E8D8 call 0x00093C70
    c.ecx = R32(0x89D174u);  // 0004E8DD mov ecx, [0x0089D174]
    Push(c, c.ecx);  // 0004E8E3 push ecx
    Push(c, 0x898C30u);  // 0004E8E4 push 0x898C30
    Push(c, 0x9020E8u);  // 0004E8E9 push 0x9020E8
    CallAt(c, 0x000761F0, 0x0004E8F3);  // 0004E8EE call 0x000761F0
    CallAt(c, 0x0004E7C0, 0x0004E8F8);  // 0004E8F3 call 0x0004E7C0
    c.edx = R32(0x89DA08u);  // 0004E8F8 mov edx, [0x0089DA08]
    Push(c, c.edx);  // 0004E8FE push edx
    Push(c, 0x9020C4u);  // 0004E8FF push 0x9020C4
    CallAt(c, 0x00076210, 0x0004E909);  // 0004E904 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0004E909 add esp, 0x14
    c.esi = Pop(c);  // 0004E90C pop esi
    c.esp = c.esp + 0x20u;  // 0004E90D add esp, 0x20
    return Ret(c);  // 0004E910 ret
}

// cdRiver_ConstantAddress: the address of entry (a*2+b)*2+c of the river constant table 0x9020c8 (ret 0xc)
void cdRiver_ConstantAddress(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0004E940 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0004E944 mov ecx, [esp+0x04]
    c.edx = c.eax + c.ecx * 2;  // 0004E948 lea edx, [eax+ecx*2]
    c.eax = R32(c.esp + 0xCu);  // 0004E94B mov eax, [esp+0x0C]
    c.eax = c.eax + c.edx * 2;  // 0004E94F lea eax, [eax+edx*2]
    c.eax = c.eax * 4 + 0x9020C8u;  // 0004E952 lea eax, [eax*4+0x9020C8]
    return Ret(c, 0xC);  // 0004E959 ret 0x0C
}

// cdRiver_Init: the river shader object made (vtable 0x7b6664), put on the shader list, two flags of 0x901e8d cleared and kept at 0x901f38
void cdRiver_Init(X86Context& c) {
    Push(c, 0xCu);  // 0004E980 push 0x0C
    CallAt(c, 0x00042C10, 0x0004E987);  // 0004E982 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004E987 add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0004E98C jz 0x0004E9C2
        W32(c.eax, 0x7B3EC0u);  // 0004E98E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004E994 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004E99A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004E99D mov [0x00909904], eax
        W32(c.eax, 0x7B6638u);  // 0004E9A2 mov dword ptr [eax], 0x7B6638
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0xFBu));  // 0004E9A8 and byte ptr [0x00901E8D], 0xFB
        W32(c.eax, 0x7B6664u);  // 0004E9AF mov dword ptr [eax], 0x7B6664
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0xEFu));  // 0004E9B5 and byte ptr [0x00901E8D], 0xEF
        W32(0x901F38u, c.eax);  // 0004E9BC mov [0x00901F38], eax
        return Ret(c);  // 0004E9C1 ret
    }
    W32(0x901F38u, 0x0u);  // 0004E9C2 mov dword ptr [0x00901F38], 0x00
    return Ret(c);  // 0004E9CC ret
}

// cdOcean_GetNameThunk: its two arguments passed on to 0x4ea50 (ret 8)
void cdOcean_GetNameThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0004EA30 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0004EA34 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0004EA38 push eax
    CallAt(c, 0x0004EA50, 0x0004EA3E);  // 0004EA39 call 0x0004EA50
    return Ret(c, 0x8);  // 0004EA3E ret 0x08
}

// nglMaterial_LoadThreeTexturesAndOptional: the material's three textures (+0x1c, +0x24, +0x2c) found (0 for no name) and the optional one (+0x34 to +0x38)
void nglMaterial_LoadThreeTexturesAndOptional(X86Context& c) {
    Push(c, c.ebx);  // 0004EAA0 push ebx
    Push(c, c.esi);  // 0004EAA1 push esi
    c.ebx = c.ecx;  // 0004EAA2 mov ebx, ecx
    Push(c, c.edi);  // 0004EAA4 push edi
    c.esi = c.ebx + 0x1Cu;  // 0004EAA5 lea esi, [ebx+0x1C]
    c.edi = 0x3u;  // 0004EAA8 mov edi, 0x03
    // lea ecx, [ecx]: no change
    do {
        c.eax = R32(c.esi);  // 0004EAB0 mov eax, [esi]
        // test eax, eax
        if (c.eax != 0) {  // 0004EAB4 jz 0x0004EAC1
            Push(c, c.eax);  // 0004EAB6 push eax
            CallAt(c, 0x000456A0, 0x0004EABC);  // 0004EAB7 call 0x000456A0
            c.esp = c.esp + 0x4u;  // 0004EABC add esp, 0x04
        } else {
            c.eax = 0u;  // 0004EAC1 xor eax, eax
        }
        W32(c.esi + 0x4u, c.eax);  // 0004EAC3 mov [esi+0x04], eax
        c.esi = c.esi + 0x8u;  // 0004EAC6 add esi, 0x08
        c.edi = c.edi - 1u;  // 0004EAC9 dec edi
    } while (c.edi != 0);  // 0004EACA jnz 0x0004EAB0
    c.eax = R32(c.ebx + 0x34u);  // 0004EACC mov eax, [ebx+0x34]
    // test eax, eax
    if (c.eax != 0) {  // 0004EAD1 jz 0x0004EADE
        Push(c, c.eax);  // 0004EAD3 push eax
        CallAt(c, 0x000456C0, 0x0004EAD9);  // 0004EAD4 call 0x000456C0
        c.esp = c.esp + 0x4u;  // 0004EAD9 add esp, 0x04
    } else {
        c.eax = 0u;  // 0004EADE xor eax, eax
    }
    W32(c.ebx + 0x38u, c.eax);  // 0004EAE0 mov [ebx+0x38], eax
    // cmp eax, [0x009026F8]
    if (c.eax == R32(0x9026F8u)) {  // 0004EAE9 jnz 0x0004EAF2
        W32(c.ebx + 0x38u, 0x0u);  // 0004EAEB mov dword ptr [ebx+0x38], 0x00
    }
    c.edi = Pop(c);  // 0004EAF2 pop edi
    c.esi = Pop(c);  // 0004EAF3 pop esi
    c.ebx = Pop(c);  // 0004EAF4 pop ebx
    return Ret(c);  // 0004EAF5 ret
}

// nglMaterial_ReleaseThreeTexturesAndOptional: the material's three textures and the optional one released and cleared
void nglMaterial_ReleaseThreeTexturesAndOptional(X86Context& c) {
    Push(c, c.ebx);  // 0004EB10 push ebx
    Push(c, c.esi);  // 0004EB11 push esi
    c.ebx = c.ecx;  // 0004EB12 mov ebx, ecx
    Push(c, c.edi);  // 0004EB14 push edi
    c.esi = c.ebx + 0x20u;  // 0004EB15 lea esi, [ebx+0x20]
    c.edi = 0x3u;  // 0004EB18 mov edi, 0x03
    // lea ecx, [ecx]: no change
    do {
        c.eax = R32(c.esi);  // 0004EB20 mov eax, [esi]
        // test eax, eax
        if (c.eax != 0) {  // 0004EB24 jz 0x0004EB35
            Push(c, c.eax);  // 0004EB26 push eax
            CallAt(c, 0x00063630, 0x0004EB2C);  // 0004EB27 call 0x00063630
            c.esp = c.esp + 0x4u;  // 0004EB2C add esp, 0x04
            W32(c.esi, 0x0u);  // 0004EB2F mov dword ptr [esi], 0x00
        }
        c.esi = c.esi + 0x8u;  // 0004EB35 add esi, 0x08
        c.edi = c.edi - 1u;  // 0004EB38 dec edi
    } while (c.edi != 0);  // 0004EB39 jnz 0x0004EB20
    c.eax = R32(c.ebx + 0x38u);  // 0004EB3B mov eax, [ebx+0x38]
    // test eax, eax
    if (c.eax != 0) {  // 0004EB40 jz 0x0004EB52
        Push(c, c.eax);  // 0004EB42 push eax
        CallAt(c, 0x00063630, 0x0004EB48);  // 0004EB43 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0004EB48 add esp, 0x04
        W32(c.ebx + 0x38u, 0x0u);  // 0004EB4B mov dword ptr [ebx+0x38], 0x00
    }
    c.edi = Pop(c);  // 0004EB52 pop edi
    c.esi = Pop(c);  // 0004EB53 pop esi
    c.ebx = Pop(c);  // 0004EB54 pop ebx
    return Ret(c);  // 0004EB55 ret
}

// cdOcean_Register: the ocean shader's name registered, its settings loaded and its two constants set
void cdOcean_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004F2A0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004F2A5 sub esp, 0x20
    Push(c, c.esi);  // 0004F2A8 push esi
    c.esi = c.ecx;  // 0004F2A9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004F2AB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004F2AE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004F2B4 inc edx
    c.eax = c.esp + 0x4u;  // 0004F2B5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004F2B9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004F2BF mov edx, [esi]
    Push(c, c.eax);  // 0004F2C1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004F2C5);  // 0004F2C2 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004F2C5 mov edx, [esi]
    Push(c, c.esi);  // 0004F2C7 push esi
    c.eax = c.esp + 0x8u;  // 0004F2C8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004F2CC push eax
    c.ecx = c.esi;  // 0004F2CD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004F2D2);  // 0004F2CF call [edx+0x04]
    Push(c, c.eax);  // 0004F2D2 push eax
    c.ecx = 0x902AC0u;  // 0004F2D3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004F2DD);  // 0004F2D8 call 0x00093C70
    c.ecx = R32(0x89DE04u);  // 0004F2DD mov ecx, [0x0089DE04]
    Push(c, c.ecx);  // 0004F2E3 push ecx
    Push(c, 0x898D70u);  // 0004F2E4 push 0x898D70
    Push(c, 0x902118u);  // 0004F2E9 push 0x902118
    CallAt(c, 0x000761F0, 0x0004F2F3);  // 0004F2EE call 0x000761F0
    CallAt(c, 0x000508E0, 0x0004F2F8);  // 0004F2F3 call 0x000508E0
    c.edx = R32(0x89E698u);  // 0004F2F8 mov edx, [0x0089E698]
    Push(c, c.edx);  // 0004F2FE push edx
    Push(c, 0x902114u);  // 0004F2FF push 0x902114
    CallAt(c, 0x00076210, 0x0004F309);  // 0004F304 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0004F309 add esp, 0x14
    c.esi = Pop(c);  // 0004F30C pop esi
    c.esp = c.esp + 0x20u;  // 0004F30D add esp, 0x20
    return Ret(c);  // 0004F310 ret
}

// cdWorldBlend_Register: the world blend shader's name registered, its settings and textures loaded and its constant set
void cdWorldBlend_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00051890 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00051895 sub esp, 0x20
    Push(c, c.esi);  // 00051898 push esi
    c.esi = c.ecx;  // 00051899 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0005189B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0005189E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 000518A4 inc edx
    c.eax = c.esp + 0x4u;  // 000518A5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 000518A9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 000518AF mov edx, [esi]
    Push(c, c.eax);  // 000518B1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x000518B5);  // 000518B2 call [edx+0x04]
    c.edx = R32(c.esi);  // 000518B5 mov edx, [esi]
    Push(c, c.esi);  // 000518B7 push esi
    c.eax = c.esp + 0x8u;  // 000518B8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 000518BC push eax
    c.ecx = c.esi;  // 000518BD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x000518C2);  // 000518BF call [edx+0x04]
    Push(c, c.eax);  // 000518C2 push eax
    c.ecx = 0x902AC0u;  // 000518C3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x000518CD);  // 000518C8 call 0x00093C70
    Push(c, 0x898FF0u);  // 000518CD push 0x898FF0
    CallAt(c, 0x00052600, 0x000518D7);  // 000518D2 call 0x00052600
    Push(c, 0x898FF0u);  // 000518D7 push 0x898FF0
    CallAt(c, 0x00052640, 0x000518E1);  // 000518DC call 0x00052640
    CallAt(c, 0x00052680, 0x000518E6);  // 000518E1 call 0x00052680
    CallAt(c, 0x000526B0, 0x000518EB);  // 000518E6 call 0x000526B0
    c.ecx = R32(0x89F738u);  // 000518EB mov ecx, [0x0089F738]
    Push(c, c.ecx);  // 000518F1 push ecx
    Push(c, 0x9021ECu);  // 000518F2 push 0x9021EC
    CallAt(c, 0x00076210, 0x000518FC);  // 000518F7 call 0x00076210
    c.esp = c.esp + 0x10u;  // 000518FC add esp, 0x10
    c.esi = Pop(c);  // 000518FF pop esi
    c.esp = c.esp + 0x20u;  // 00051900 add esp, 0x20
    return Ret(c);  // 00051903 ret
}

// cdWorldBlend_Relocate: the three name pointers of a material (+0x18, +0x20, +0x28) moved by the second argument where set (ret 8)
void cdWorldBlend_Relocate(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 00052700 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 00052704 mov ecx, [eax+0x18]
    flags_a = c.ecx;  // 00052707 test ecx, ecx
    c.edx = R32(c.esp + 0x8u);  // 00052709 mov edx, [esp+0x08]
    if (flags_a != 0) {  // 0005270D jz 0x00052714
        c.ecx = c.ecx + c.edx;  // 0005270F add ecx, edx
        W32(c.eax + 0x18u, c.ecx);  // 00052711 mov [eax+0x18], ecx
    }
    c.ecx = R32(c.eax + 0x20u);  // 00052714 mov ecx, [eax+0x20]
    // test ecx, ecx
    if (c.ecx != 0) {  // 00052719 jz 0x00052720
        c.ecx = c.ecx + c.edx;  // 0005271B add ecx, edx
        W32(c.eax + 0x20u, c.ecx);  // 0005271D mov [eax+0x20], ecx
    }
    c.ecx = R32(c.eax + 0x28u);  // 00052720 mov ecx, [eax+0x28]
    // test ecx, ecx
    if (c.ecx != 0) {  // 00052725 jz 0x0005272C
        c.ecx = c.ecx + c.edx;  // 00052727 add ecx, edx
        W32(c.eax + 0x28u, c.ecx);  // 00052729 mov [eax+0x28], ecx
    }
    return Ret(c, 0x8);  // 0005272C ret 0x08
}

// cdWorldBlend_LoadTextures: the world blend material's two textures and its optional third found (ret 4)
void cdWorldBlend_LoadTextures(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 00052730 push esi
    c.esi = R32(c.esp + 0x8u);  // 00052731 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 00052735 mov eax, [esi+0x18]
    Push(c, c.eax);  // 00052738 push eax
    CallAt(c, 0x000456A0, 0x0005273E);  // 00052739 call 0x000456A0
    c.ecx = R32(c.esi + 0x20u);  // 0005273E mov ecx, [esi+0x20]
    Push(c, c.ecx);  // 00052741 push ecx
    W32(c.esi + 0x1Cu, c.eax);  // 00052742 mov [esi+0x1C], eax
    CallAt(c, 0x000456A0, 0x0005274A);  // 00052745 call 0x000456A0
    c.edx = R32(c.esi + 0x28u);  // 0005274A mov edx, [esi+0x28]
    Push(c, c.edx);  // 0005274D push edx
    W32(c.esi + 0x24u, c.eax);  // 0005274E mov [esi+0x24], eax
    CallAt(c, 0x000456C0, 0x00052756);  // 00052751 call 0x000456C0
    c.esp = c.esp + 0xCu;  // 00052756 add esp, 0x0C
    flags_a = c.eax;  // 00052759 test eax, eax
    W32(c.esi + 0x2Cu, c.eax);  // 0005275B mov [esi+0x2C], eax
    if (flags_a != 0) {  // 0005275E jz 0x00052768
        // cmp eax, [0x009026F8]
        if (c.eax != R32(0x9026F8u)) {  // 00052766 jnz 0x0005276F
            c.esi = Pop(c);  // 0005276F pop esi
            return Ret(c, 0x4);  // 00052770 ret 0x04
        }
    }
    W32(c.esi + 0x2Cu, 0x0u);  // 00052768 mov dword ptr [esi+0x2C], 0x00
    c.esi = Pop(c);  // 0005276F pop esi
    return Ret(c, 0x4);  // 00052770 ret 0x04
}

// cdWorldBlend_ReleaseTextures: the world blend material's textures released (ret 4)
void cdWorldBlend_ReleaseTextures(X86Context& c) {
    Push(c, c.esi);  // 00052780 push esi
    c.esi = R32(c.esp + 0x8u);  // 00052781 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 00052785 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 00052788 push eax
    CallAt(c, 0x00063630, 0x0005278E);  // 00052789 call 0x00063630
    c.ecx = R32(c.esi + 0x24u);  // 0005278E mov ecx, [esi+0x24]
    Push(c, c.ecx);  // 00052791 push ecx
    CallAt(c, 0x00063630, 0x00052797);  // 00052792 call 0x00063630
    c.esi = R32(c.esi + 0x2Cu);  // 00052797 mov esi, [esi+0x2C]
    c.esp = c.esp + 0x8u;  // 0005279A add esp, 0x08
    // test esi, esi
    if (c.esi != 0) {  // 0005279F jz 0x000527AA
        Push(c, c.esi);  // 000527A1 push esi
        CallAt(c, 0x00063630, 0x000527A7);  // 000527A2 call 0x00063630
        c.esp = c.esp + 0x4u;  // 000527A7 add esp, 0x04
    }
    c.esi = Pop(c);  // 000527AA pop esi
    return Ret(c, 0x4);  // 000527AB ret 0x04
}

// cdWorld_Register: the world shader's name registered, its settings and textures loaded and its constant set
void cdWorld_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 000531C0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 000531C5 sub esp, 0x20
    Push(c, c.esi);  // 000531C8 push esi
    c.esi = c.ecx;  // 000531C9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 000531CB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 000531CE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 000531D4 inc edx
    c.eax = c.esp + 0x4u;  // 000531D5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 000531D9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 000531DF mov edx, [esi]
    Push(c, c.eax);  // 000531E1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x000531E5);  // 000531E2 call [edx+0x04]
    c.edx = R32(c.esi);  // 000531E5 mov edx, [esi]
    Push(c, c.esi);  // 000531E7 push esi
    c.eax = c.esp + 0x8u;  // 000531E8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 000531EC push eax
    c.ecx = c.esi;  // 000531ED mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x000531F2);  // 000531EF call [edx+0x04]
    Push(c, c.eax);  // 000531F2 push eax
    c.ecx = 0x902AC0u;  // 000531F3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x000531FD);  // 000531F8 call 0x00093C70
    Push(c, 0x899270u);  // 000531FD push 0x899270
    CallAt(c, 0x00053F20, 0x00053207);  // 00053202 call 0x00053F20
    Push(c, 0x899270u);  // 00053207 push 0x899270
    CallAt(c, 0x00053F60, 0x00053211);  // 0005320C call 0x00053F60
    CallAt(c, 0x00053FA0, 0x00053216);  // 00053211 call 0x00053FA0
    CallAt(c, 0x00053FD0, 0x0005321B);  // 00053216 call 0x00053FD0
    c.ecx = R32(0x8A0748u);  // 0005321B mov ecx, [0x008A0748]
    Push(c, c.ecx);  // 00053221 push ecx
    Push(c, 0x902218u);  // 00053222 push 0x902218
    CallAt(c, 0x00076210, 0x0005322C);  // 00053227 call 0x00076210
    c.esp = c.esp + 0x10u;  // 0005322C add esp, 0x10
    c.esi = Pop(c);  // 0005322F pop esi
    c.esp = c.esp + 0x20u;  // 00053230 add esp, 0x20
    return Ret(c);  // 00053233 ret
}

// MemStream_IsPastEnd: true when the stream's position (+8) has reached its end (+0xc), signed
void MemStream_IsPastEnd(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 00055510 mov eax, [ecx+0x0C]
    Push(c, c.esi);  // 00055513 push esi
    c.esi = R32(c.ecx + 0x8u);  // 00055514 mov esi, [ecx+0x08]
    c.edx = 0u;  // 00055517 xor edx, edx
    // cmp eax, esi
    SetLow8(c.edx, (int32_t(c.eax) >= int32_t(c.esi)) ? 1u : 0u);  // 0005551B setnl dl
    SetLow8(c.eax, (c.edx & 0xFF));  // 0005551E mov al, dl
    c.esi = Pop(c);  // 00055520 pop esi
    return Ret(c);  // 00055521 ret
}

// nglCallback_Invoke: the callback at +0x10 called with the word at +0x14
void nglCallback_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 00063080 mov eax, [ecx+0x14]
    Push(c, c.eax);  // 00063083 push eax
    CallAt(c, R32(c.ecx + 0x10u), 0x00063087);  // 00063084 call [ecx+0x10]
    c.ecx = Pop(c);  // 00063087 pop ecx
    return Ret(c);  // 00063088 ret
}

// nglScene_GetSize: the two words at +0x18 and +0x1c copied to the argument (ret 4)
void nglScene_GetSize(X86Context& c) {
    c.edx = R32(c.ecx + 0x18u);  // 00063090 mov edx, [ecx+0x18]
    c.eax = R32(c.esp + 0x4u);  // 00063093 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 00063097 mov [eax], edx
    c.ecx = R32(c.ecx + 0x1Cu);  // 00063099 mov ecx, [ecx+0x1C]
    W32(c.eax + 0x4u, c.ecx);  // 0006309C mov [eax+0x04], ecx
    return Ret(c, 0x4);  // 0006309F ret 0x04
}

// nglCreateWhiteTexture: the 1x1 white texture made, filled and named
void nglCreateWhiteTexture(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000633E0 sub esp, 0x20
    Push(c, 0x0u);  // 000633E3 push 0x00
    Push(c, 0x0u);  // 000633E5 push 0x00
    Push(c, 0x1u);  // 000633E7 push 0x01
    Push(c, 0x1u);  // 000633E9 push 0x01
    Push(c, 0x109u);  // 000633EB push 0x109
    CallAt(c, 0x0006EEA0, 0x000633F5);  // 000633F0 call 0x0006EEA0
    Push(c, 0x0u);  // 000633F5 push 0x00
    Push(c, c.eax);  // 000633F7 push eax
    W32(0x902700u, c.eax);  // 000633F8 mov [0x00902700], eax
    CallAt(c, 0x0006A820, 0x00063402);  // 000633FD call 0x0006A820
    c.eax = R32(0x902700u);  // 00063402 mov eax, [0x00902700]
    Push(c, 0xFFu);  // 00063407 push 0xFF
    Push(c, 0x0u);  // 0006340C push 0x00
    Push(c, 0x0u);  // 0006340E push 0x00
    Push(c, c.eax);  // 00063410 push eax
    CallAt(c, 0x0006A900, 0x00063416);  // 00063411 call 0x0006A900
    c.ecx = R32(0x902700u);  // 00063416 mov ecx, [0x00902700]
    Push(c, c.ecx);  // 0006341C push ecx
    CallAt(c, 0x0006A860, 0x00063422);  // 0006341D call 0x0006A860
    c.esp = c.esp + 0x30u;  // 00063422 add esp, 0x30
    Push(c, 0x7BC900u);  // 00063425 push 0x7BC900
    c.ecx = c.esp + 0x4u;  // 0006342A lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00063433);  // 0006342E call 0x00011060
    c.edx = R32(c.eax);  // 00063433 mov edx, [eax]
    c.ecx = R32(0x902700u);  // 00063435 mov ecx, [0x00902700]
    W32(c.ecx + 0x54u, c.edx);  // 0006343B mov [ecx+0x54], edx
    c.edx = R32(c.eax + 0x4u);  // 0006343E mov edx, [eax+0x04]
    c.ecx = c.ecx + 0x54u;  // 00063441 add ecx, 0x54
    W32(c.ecx + 0x4u, c.edx);  // 00063444 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 00063447 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0006344A mov [ecx+0x08], edx
    c.edx = R32(c.eax + 0xCu);  // 0006344D mov edx, [eax+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 00063450 mov [ecx+0x0C], edx
    c.edx = R32(c.eax + 0x10u);  // 00063453 mov edx, [eax+0x10]
    W32(c.ecx + 0x10u, c.edx);  // 00063456 mov [ecx+0x10], edx
    c.edx = R32(c.eax + 0x14u);  // 00063459 mov edx, [eax+0x14]
    W32(c.ecx + 0x14u, c.edx);  // 0006345C mov [ecx+0x14], edx
    c.edx = R32(c.eax + 0x18u);  // 0006345F mov edx, [eax+0x18]
    W32(c.ecx + 0x18u, c.edx);  // 00063462 mov [ecx+0x18], edx
    c.eax = R32(c.eax + 0x1Cu);  // 00063465 mov eax, [eax+0x1C]
    W32(c.ecx + 0x1Cu, c.eax);  // 00063468 mov [ecx+0x1C], eax
    c.eax = R32(0x902700u);  // 0006346B mov eax, [0x00902700]
    W32(c.eax + 0x28u, R32(c.eax + 0x28u) | 0x2u);  // 00063470 or dword ptr [eax+0x28], 0x02
    c.ecx = R32(0x9025F0u);  // 00063474 mov ecx, [0x009025F0]
    c.eax = R32(0x902700u);  // 0006347A mov eax, [0x00902700]
    c.edx = R32(c.ecx);  // 0006347F mov edx, [ecx]
    Push(c, c.eax);  // 00063481 push eax
    CallAt(c, R32(c.edx + 0xCu), 0x00063485);  // 00063482 call [edx+0x0C]
    c.esp = c.esp + 0x20u;  // 00063485 add esp, 0x20
    return Ret(c);  // 00063488 ret
}

// nglFindTextureAddRef: the texture of the name found in the texture list and its count raised, or the result of the list's miss handler
void nglFindTextureAddRef(X86Context& c) {
    c.ecx = R32(0x9025F0u);  // 00063570 mov ecx, [0x009025F0]
    c.eax = R32(c.ecx);  // 00063576 mov eax, [ecx]
    Push(c, c.esi);  // 00063578 push esi
    c.esi = R32(c.esp + 0x8u);  // 00063579 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0006357D push esi
    CallAt(c, R32(c.eax + 0x8u), 0x00063581);  // 0006357E call [eax+0x08]
    // test eax, eax
    if (c.eax != 0) {  // 00063583 jz 0x00063589
        W32(c.eax, R32(c.eax) + 1u);  // 00063585 inc [eax]
        c.esi = Pop(c);  // 00063587 pop esi
        return Ret(c);  // 00063588 ret
    }
    c.ecx = R32(0x9025F0u);  // 00063589 mov ecx, [0x009025F0]
    c.edx = R32(c.ecx);  // 0006358F mov edx, [ecx]
    Push(c, c.esi);  // 00063591 push esi
    CallAt(c, R32(c.edx + 0x1Cu), 0x00063595);  // 00063592 call [edx+0x1C]
    c.esi = Pop(c);  // 00063595 pop esi
    return Ret(c);  // 00063596 ret
}

// nglLoadTexture: the texture of the name found (count raised) or loaded (0x6b7e0) and added to the list, flag 1 set; the default texture (0x9026f8) when loading fails
void nglLoadTexture(X86Context& c) {
    c.ecx = R32(0x9025F0u);  // 000635A0 mov ecx, [0x009025F0]
    c.eax = R32(c.ecx);  // 000635A6 mov eax, [ecx]
    Push(c, c.esi);  // 000635A8 push esi
    Push(c, c.edi);  // 000635A9 push edi
    c.edi = R32(c.esp + 0xCu);  // 000635AA mov edi, [esp+0x0C]
    Push(c, c.edi);  // 000635AE push edi
    CallAt(c, R32(c.eax + 0x8u), 0x000635B2);  // 000635AF call [eax+0x08]
    c.esi = c.eax;  // 000635B2 mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 000635B6 jz 0x000635C3
        W32(c.esi, R32(c.esi) + 1u);  // 000635B8 inc [esi]
        W32(c.esi + 0x28u, R32(c.esi + 0x28u) | 0x1u);  // 000635BA or dword ptr [esi+0x28], 0x01
        c.edi = Pop(c);  // 000635BE pop edi
        c.eax = c.esi;  // 000635BF mov eax, esi
        c.esi = Pop(c);  // 000635C1 pop esi
        return Ret(c);  // 000635C2 ret
    }
    c.ecx = R32(c.esp + 0x18u);  // 000635C3 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 000635C7 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 000635CB mov eax, [esp+0x10]
    Push(c, c.ecx);  // 000635CF push ecx
    Push(c, c.edx);  // 000635D0 push edx
    Push(c, c.eax);  // 000635D1 push eax
    Push(c, c.edi);  // 000635D2 push edi
    CallAt(c, 0x0006B7E0, 0x000635D8);  // 000635D3 call 0x0006B7E0
    c.esi = c.eax;  // 000635D8 mov esi, eax
    c.esp = c.esp + 0x10u;  // 000635DA add esp, 0x10
    // test esi, esi
    if (c.esi == 0) {  // 000635DF jnz 0x000635E9
        c.eax = R32(0x9026F8u);  // 000635E1 mov eax, [0x009026F8]
        c.edi = Pop(c);  // 000635E6 pop edi
        c.esi = Pop(c);  // 000635E7 pop esi
        return Ret(c);  // 000635E8 ret
    }
    c.ecx = R32(0x9025F0u);  // 000635E9 mov ecx, [0x009025F0]
    c.edx = R32(c.ecx);  // 000635EF mov edx, [ecx]
    Push(c, c.esi);  // 000635F1 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x000635F5);  // 000635F2 call [edx+0x0C]
    W32(c.esi + 0x28u, R32(c.esi + 0x28u) | 0x1u);  // 000635F5 or dword ptr [esi+0x28], 0x01
    c.edi = Pop(c);  // 000635F9 pop edi
    c.eax = c.esi;  // 000635FA mov eax, esi
    c.esi = Pop(c);  // 000635FC pop esi
    return Ret(c);  // 000635FD ret
}

// nglLoadFont: the font of the name found (count raised) or loaded (0x657b0) and added to the list; the default font when loading fails
void nglLoadFont(X86Context& c) {
    c.ecx = R32(0x9028D0u);  // 000658F0 mov ecx, [0x009028D0]
    c.eax = R32(c.ecx);  // 000658F6 mov eax, [ecx]
    Push(c, c.esi);  // 000658F8 push esi
    Push(c, c.edi);  // 000658F9 push edi
    c.edi = R32(c.esp + 0xCu);  // 000658FA mov edi, [esp+0x0C]
    Push(c, c.edi);  // 000658FE push edi
    CallAt(c, R32(c.eax + 0x8u), 0x00065902);  // 000658FF call [eax+0x08]
    c.esi = c.eax;  // 00065902 mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 00065906 jz 0x00065910
        W32(c.esi + 0x20u, R32(c.esi + 0x20u) + 1u);  // 00065908 inc [esi+0x20]
        c.edi = Pop(c);  // 0006590B pop edi
        c.eax = c.esi;  // 0006590C mov eax, esi
        c.esi = Pop(c);  // 0006590E pop esi
        return Ret(c);  // 0006590F ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 00065910 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00065914 push ecx
    Push(c, c.edi);  // 00065915 push edi
    CallAt(c, 0x000657B0, 0x0006591B);  // 00065916 call 0x000657B0
    c.esi = c.eax;  // 0006591B mov esi, eax
    c.esp = c.esp + 0x8u;  // 0006591D add esp, 0x08
    // test esi, esi
    if (c.esi == 0) {  // 00065922 jnz 0x0006592C
        c.eax = R32(0x9028D4u);  // 00065924 mov eax, [0x009028D4]
        c.edi = Pop(c);  // 00065929 pop edi
        c.esi = Pop(c);  // 0006592A pop esi
        return Ret(c);  // 0006592B ret
    }
    c.ecx = R32(0x9028D0u);  // 0006592C mov ecx, [0x009028D0]
    c.edx = R32(c.ecx);  // 00065932 mov edx, [ecx]
    Push(c, c.esi);  // 00065934 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x00065938);  // 00065935 call [edx+0x0C]
    c.edi = Pop(c);  // 00065938 pop edi
    c.eax = c.esi;  // 00065939 mov eax, esi
    c.esi = Pop(c);  // 0006593B pop esi
    return Ret(c);  // 0006593C ret
}

// nglReleaseFont: the font released through the font list's vtable
void nglReleaseFont(X86Context& c) {
    c.ecx = R32(0x9028D0u);  // 000659F0 mov ecx, [0x009028D0]
    c.edx = R32(c.esp + 0x4u);  // 000659F6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 000659FA mov eax, [ecx]
    Push(c, 0x0u);  // 000659FC push 0x00
    Push(c, 0x0u);  // 000659FE push 0x00
    Push(c, c.edx);  // 00065A00 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x00065A04);  // 00065A01 call [eax+0x20]
    return Ret(c);  // 00065A04 ret
}

// nglInitFontManager: the font list made and kept at 0x9028d0 and the default font loaded (an error when it is missing)
void nglInitFontManager(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00066500 sub esp, 0x20
    Push(c, c.esi);  // 00066503 push esi
    Push(c, 0x0u);  // 00066504 push 0x00
    Push(c, 0x4u);  // 00066506 push 0x04
    Push(c, 0x14u);  // 00066508 push 0x14
    CallAt(c, 0x00093950, 0x0006650F);  // 0006650A call 0x00093950
    c.esi = c.eax;  // 0006650F mov esi, eax
    c.esp = c.esp + 0xCu;  // 00066511 add esp, 0x0C
    // test esi, esi
    if (c.esi != 0) {  // 00066516 jz 0x0006653C
        W32(c.esi, 0x7BD0F8u);  // 00066518 mov dword ptr [esi], 0x7BD0F8
        CallAt(c, 0x001EFCC0, 0x00066523);  // 0006651E call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 00066523 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 00066526 mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, 0x0u);  // 0006652D mov dword ptr [esi+0x0C], 0x00
        W32(0x9028D0u, c.esi);  // 00066534 mov [0x009028D0], esi
    } else {
        W32(0x9028D0u, 0x0u);  // 0006653C mov dword ptr [0x009028D0], 0x00
    }
    CallAt(c, 0x00079F60, 0x0006654B);  // 00066546 call 0x00079F60
    W32(c.eax + 0x28u, R32(c.eax + 0x28u) | 0x2u);  // 0006654B or dword ptr [eax+0x28], 0x02
    Push(c, 0x7BD144u);  // 0006654F push 0x7BD144
    c.ecx = c.esp + 0x8u;  // 00066554 lea ecx, [esp+0x08]
    CallAt(c, 0x00011060, 0x0006655D);  // 00066558 call 0x00011060
    c.ecx = R32(0x9028D0u);  // 0006655D mov ecx, [0x009028D0]
    c.eax = R32(c.ecx);  // 00066563 mov eax, [ecx]
    c.edx = c.esp + 0x4u;  // 00066565 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00066569 push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0006656D);  // 0006656A call [eax+0x08]
    c.esi = c.eax;  // 0006656D mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 00066571 jz 0x00066585
        W32(c.esi + 0x20u, R32(c.esi + 0x20u) + 1u);  // 00066573 inc [esi+0x20]
        W32(0x9028D4u, c.esi);  // 00066576 mov [0x009028D4], esi
        W8(c.esi + 0x50u, uint8_t(0x1u));  // 0006657C mov byte ptr [esi+0x50], 0x01
        c.esi = Pop(c);  // 00066580 pop esi
        c.esp = c.esp + 0x20u;  // 00066581 add esp, 0x20
        return Ret(c);  // 00066584 ret
    }
    c.eax = c.esp + 0x4u;  // 00066585 lea eax, [esp+0x04]
    Push(c, 0x8A4690u);  // 00066589 push 0x8A4690
    Push(c, c.eax);  // 0006658E push eax
    CallAt(c, 0x000657B0, 0x00066594);  // 0006658F call 0x000657B0
    c.esi = c.eax;  // 00066594 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00066596 add esp, 0x08
    // test esi, esi
    if (c.esi == 0) {  // 0006659B jnz 0x000665B0
        c.eax = R32(0x9028D4u);  // 0006659D mov eax, [0x009028D4]
        W32(0x9028D4u, c.eax);  // 000665A2 mov [0x009028D4], eax
        W8(c.eax + 0x50u, uint8_t(0x1u));  // 000665A7 mov byte ptr [eax+0x50], 0x01
        c.esi = Pop(c);  // 000665AB pop esi
        c.esp = c.esp + 0x20u;  // 000665AC add esp, 0x20
        return Ret(c);  // 000665AF ret
    }
    c.ecx = R32(0x9028D0u);  // 000665B0 mov ecx, [0x009028D0]
    c.edx = R32(c.ecx);  // 000665B6 mov edx, [ecx]
    Push(c, c.esi);  // 000665B8 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x000665BC);  // 000665B9 call [edx+0x0C]
    W32(0x9028D4u, c.esi);  // 000665BC mov [0x009028D4], esi
    W8(c.esi + 0x50u, uint8_t(0x1u));  // 000665C2 mov byte ptr [esi+0x50], 0x01
    c.esi = Pop(c);  // 000665C6 pop esi
    c.esp = c.esp + 0x20u;  // 000665C7 add esp, 0x20
    return Ret(c);  // 000665CA ret
}

// nglSkipList_InitHead: a skip list's head: 0x44 bytes allocated and its 16 links cleared
void nglSkipList_InitHead(X86Context& c) {
    Push(c, c.esi);  // 00066760 push esi
    Push(c, 0x0u);  // 00066761 push 0x00
    c.esi = c.ecx;  // 00066763 mov esi, ecx
    Push(c, 0x4u);  // 00066765 push 0x04
    Push(c, 0x44u);  // 00066767 push 0x44
    W32(c.esi + 0xCu, 0x0u);  // 00066769 mov dword ptr [esi+0x0C], 0x00
    CallAt(c, 0x00093950, 0x00066775);  // 00066770 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00066775 add esp, 0x0C
    W32(c.esi + 0x8u, c.eax);  // 00066778 mov [esi+0x08], eax
    c.eax = 0u;  // 0006677B xor eax, eax
    // lea ecx, [ecx]: no change
    do {
        c.ecx = R32(c.esi + 0x8u);  // 00066780 mov ecx, [esi+0x08]
        W32(c.ecx + c.eax * 1 + 0x4u, 0x0u);  // 00066783 mov dword ptr [ecx+eax*1+0x04], 0x00
        c.eax = c.eax + 0x4u;  // 0006678B add eax, 0x04
        // cmp eax, 0x3C
    } while (int32_t(c.eax) <= int32_t(0x3Cu));  // 00066791 jle 0x00066780
    c.esi = Pop(c);  // 00066793 pop esi
    return Ret(c);  // 00066794 ret
}

// nglCreateVertexBufferPhysical: a vertex buffer in physical memory: size and flags kept, its header allocated, the memory allocated (when asked) and registered with D3D (ret 0xc)
void nglCreateVertexBufferPhysical(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.ebx);  // 000668D0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000668D1 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 000668D5 push esi
    Push(c, c.edi);  // 000668D6 push edi
    c.edi = R32(c.esp + 0x10u);  // 000668D7 mov edi, [esp+0x10]
    Push(c, 0x0u);  // 000668DB push 0x00
    c.esi = c.ecx;  // 000668DD mov esi, ecx
    Push(c, 0x4u);  // 000668DF push 0x04
    Push(c, 0xCu);  // 000668E1 push 0x0C
    W32(c.esi, c.edi);  // 000668E3 mov [esi], edi
    W32(c.esi + 0x4u, c.ebx);  // 000668E5 mov [esi+0x04], ebx
    CallAt(c, 0x00093950, 0x000668ED);  // 000668E8 call 0x00093950
    c.esp = c.esp + 0xCu;  // 000668ED add esp, 0x0C
    flags_a = c.eax;  // 000668F0 test eax, eax
    W32(c.esi + 0x8u, c.eax);  // 000668F2 mov [esi+0x08], eax
    if (flags_a == 0) {  // 000668F5 jnz 0x000668FF
        c.edi = Pop(c);  // 000668F7 pop edi
        c.esi = Pop(c);  // 000668F8 pop esi
        SetLow8(c.eax, (0u));  // 000668F9 xor al, al
        c.ebx = Pop(c);  // 000668FB pop ebx
        return Ret(c, 0xC);  // 000668FC ret 0x0C
    }
    c.eax = R32(c.esp + 0x18u);  // 000668FF mov eax, [esp+0x18]
    // test eax, eax
    if (c.eax != 0) {  // 00066905 jz 0x0006690F
        Push(c, c.eax);  // 00066907 push eax
        Push(c, c.ebx);  // 00066908 push ebx
        Push(c, c.edi);  // 00066909 push edi
        CallAt(c, 0x001E76AA, 0x0006690F);  // 0006690A call 0x001E76AA
    }
    c.eax = R32(c.esi + 0x8u);  // 0006690F mov eax, [esi+0x08]
    Push(c, 0x0u);  // 00066912 push 0x00
    Push(c, c.eax);  // 00066914 push eax
    Push(c, 0x0u);  // 00066915 push 0x00
    Push(c, 0x0u);  // 00066917 push 0x00
    Push(c, 0x0u);  // 00066919 push 0x00
    Push(c, 0x0u);  // 0006691B push 0x00
    CallAt(c, 0x003F99E6, 0x00066922);  // 0006691D call 0x003F99E6
    c.ecx = R32(c.esi + 0x8u);  // 00066922 mov ecx, [esi+0x08]
    Push(c, c.edi);  // 00066925 push edi
    Push(c, c.ecx);  // 00066926 push ecx
    CallAt(c, 0x003E7FD0, 0x0006692C);  // 00066927 call 0x003E7FD0
    c.edx = R32(c.esi + 0x8u);  // 0006692C mov edx, [esi+0x08]
    c.edi = Pop(c);  // 0006692F pop edi
    c.esi = Pop(c);  // 00066930 pop esi
    W32(c.edx, 0x1u);  // 00066931 mov dword ptr [edx], 0x01
    SetLow8(c.eax, 0x1u);  // 00066937 mov al, 0x01
    c.ebx = Pop(c);  // 00066939 pop ebx
    return Ret(c, 0xC);  // 0006693A ret 0x0C
}

// nglVertexBuffer_Free: a vertex buffer's D3D resource released, its memory freed when asked and its header freed (ret 4)
void nglVertexBuffer_Free(X86Context& c) {
    Push(c, c.esi);  // 000669A0 push esi
    c.esi = c.ecx;  // 000669A1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 000669A3 mov eax, [esi+0x08]
    Push(c, c.eax);  // 000669A6 push eax
    CallAt(c, 0x003E8000, 0x000669AC);  // 000669A7 call 0x003E8000
    c.eax = R32(c.esp + 0x8u);  // 000669AC mov eax, [esp+0x08]
    // test eax, eax
    if (c.eax != 0) {  // 000669B2 jz 0x000669C1
        c.ecx = R32(c.esi + 0x4u);  // 000669B4 mov ecx, [esi+0x04]
        c.edx = R32(c.esi);  // 000669B7 mov edx, [esi]
        Push(c, c.eax);  // 000669B9 push eax
        Push(c, c.ecx);  // 000669BA push ecx
        Push(c, c.edx);  // 000669BB push edx
        CallAt(c, 0x001E76AA, 0x000669C1);  // 000669BC call 0x001E76AA
    }
    c.eax = R32(c.esi + 0x8u);  // 000669C1 mov eax, [esi+0x08]
    Push(c, c.eax);  // 000669C4 push eax
    CallAt(c, 0x000939B0, 0x000669CA);  // 000669C5 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 000669CA add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 000669CD mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, 0x0u);  // 000669D4 mov dword ptr [esi+0x08], 0x00
    c.esi = Pop(c);  // 000669DB pop esi
    return Ret(c, 0x4);  // 000669DC ret 0x04
}

// nglDynamicVB_BeginFrame: the dynamic vertex buffer of this frame picked from the ring and locked again when it has to be
void nglDynamicVB_BeginFrame(X86Context& c) {
    c.eax = R32(c.ecx + 0x30u);  // 00066ED0 mov eax, [ecx+0x30]
    Push(c, c.ebx);  // 00066ED3 push ebx
    c.edx = c.eax + c.eax * 2;  // 00066ED4 lea edx, [eax+eax*2]
    c.edx = c.ecx + c.edx * 4;  // 00066ED7 lea edx, [ecx+edx*4]
    c.ebx = R32(c.edx);  // 00066EDA mov ebx, [edx]
    Push(c, c.esi);  // 00066EDC push esi
    Push(c, c.edi);  // 00066EDD push edi
    c.esi = c.ecx + 0x38u;  // 00066EDE lea esi, [ecx+0x38]
    c.edi = c.esi;  // 00066EE1 mov edi, esi
    W32(c.edi, c.ebx);  // 00066EE3 mov [edi], ebx
    c.ebx = R32(c.edx + 0x4u);  // 00066EE5 mov ebx, [edx+0x04]
    W32(c.edi + 0x4u, c.ebx);  // 00066EE8 mov [edi+0x04], ebx
    c.edx = R32(c.edx + 0x8u);  // 00066EEB mov edx, [edx+0x08]
    W32(c.edi + 0x8u, c.edx);  // 00066EEE mov [edi+0x08], edx
    c.eax = R32(c.ecx + c.eax * 4 + 0x18u);  // 00066EF1 mov eax, [ecx+eax*4+0x18]
    W32(c.ecx + 0x34u, c.eax);  // 00066EF5 mov [ecx+0x34], eax
    c.ecx = c.esi;  // 00066EF8 mov ecx, esi
    CallAt(c, 0x00066A10, 0x00066EFF);  // 00066EFA call 0x00066A10
    // test eax, eax
    if (c.eax != 0) {  // 00066F01 jz 0x00066F10
        Push(c, 0x0u);  // 00066F03 push 0x00
        Push(c, 0x0u);  // 00066F05 push 0x00
        c.ecx = c.esi;  // 00066F07 mov ecx, esi
        CallAt(c, 0x00066940, 0x00066F0E);  // 00066F09 call 0x00066940
        W32(c.esi, c.eax);  // 00066F0E mov [esi], eax
    }
    c.edi = Pop(c);  // 00066F10 pop edi
    c.esi = Pop(c);  // 00066F11 pop esi
    c.ebx = Pop(c);  // 00066F12 pop ebx
    return Ret(c);  // 00066F13 ret
}

// nglReleaseMeshFile: the mesh file released through the mesh list's vtable
void nglReleaseMeshFile(X86Context& c) {
    c.ecx = R32(0x902A84u);  // 00067720 mov ecx, [0x00902A84]
    c.edx = R32(c.esp + 0x4u);  // 00067726 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0006772A mov eax, [ecx]
    Push(c, 0x0u);  // 0006772C push 0x00
    Push(c, 0x0u);  // 0006772E push 0x00
    Push(c, c.edx);  // 00067730 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x00067734);  // 00067731 call [eax+0x20]
    return Ret(c);  // 00067734 ret
}

// nglCreateMeshFromFile: a mesh file object (0x148 bytes) made from the name and loaded (0x67d30)
void nglCreateMeshFromFile(X86Context& c) {
    Push(c, c.esi);  // 00068190 push esi
    Push(c, 0x0u);  // 00068191 push 0x00
    Push(c, 0x4u);  // 00068193 push 0x04
    Push(c, 0x148u);  // 00068195 push 0x148
    CallAt(c, 0x00093950, 0x0006819F);  // 0006819A call 0x00093950
    c.esi = c.eax;  // 0006819F mov esi, eax
    c.eax = R32(c.esp + 0x14u);  // 000681A1 mov eax, [esp+0x14]
    W8(c.esi + 0x20u, uint8_t(0x0u));  // 000681A5 mov byte ptr [esi+0x20], 0x00
    c.ecx = R32(c.eax);  // 000681A9 mov ecx, [eax]
    W32(c.esi, c.ecx);  // 000681AB mov [esi], ecx
    c.edx = R32(c.eax + 0x4u);  // 000681AD mov edx, [eax+0x04]
    W32(c.esi + 0x4u, c.edx);  // 000681B0 mov [esi+0x04], edx
    c.ecx = R32(c.eax + 0x8u);  // 000681B3 mov ecx, [eax+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 000681B6 mov [esi+0x08], ecx
    c.edx = R32(c.eax + 0xCu);  // 000681B9 mov edx, [eax+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 000681BC mov [esi+0x0C], edx
    c.ecx = R32(c.eax + 0x10u);  // 000681BF mov ecx, [eax+0x10]
    W32(c.esi + 0x10u, c.ecx);  // 000681C2 mov [esi+0x10], ecx
    c.edx = R32(c.eax + 0x14u);  // 000681C5 mov edx, [eax+0x14]
    W32(c.esi + 0x14u, c.edx);  // 000681C8 mov [esi+0x14], edx
    c.ecx = R32(c.eax + 0x18u);  // 000681CB mov ecx, [eax+0x18]
    W32(c.esi + 0x18u, c.ecx);  // 000681CE mov [esi+0x18], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 000681D1 mov edx, [eax+0x1C]
    W32(c.esi + 0x1Cu, c.edx);  // 000681D4 mov [esi+0x1C], edx
    c.edx = R32(c.esp + 0x1Cu);  // 000681D7 mov edx, [esp+0x1C]
    c.ecx = 0x1u;  // 000681DB mov ecx, 0x01
    Push(c, c.edx);  // 000681E0 push edx
    W32(c.esi + 0x120u, c.ecx);  // 000681E1 mov [esi+0x120], ecx
    W8(c.esi + 0x130u, uint8_t((c.ecx & 0xFF)));  // 000681E7 mov [esi+0x130], cl
    c.ecx = R32(c.esp + 0x1Cu);  // 000681ED mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 000681F1 push esi
    Push(c, c.eax);  // 000681F2 push eax
    W32(c.esi + 0x124u, c.ecx);  // 000681F3 mov [esi+0x124], ecx
    W32(c.esi + 0x128u, 0x0u);  // 000681F9 mov dword ptr [esi+0x128], 0x00
    W32(c.esi + 0x12Cu, 0x0u);  // 00068203 mov dword ptr [esi+0x12C], 0x00
    CallAt(c, 0x00067950, 0x00068212);  // 0006820D call 0x00067950
    c.esp = c.esp + 0x18u;  // 00068212 add esp, 0x18
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) {  // 00068217 jnz 0x00068226
        Push(c, c.esi);  // 00068219 push esi
        CallAt(c, 0x000939B0, 0x0006821F);  // 0006821A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0006821F add esp, 0x04
        c.eax = 0u;  // 00068222 xor eax, eax
        c.esi = Pop(c);  // 00068224 pop esi
        return Ret(c);  // 00068225 ret
    }
    c.eax = c.esi;  // 00068226 mov eax, esi
    c.esi = Pop(c);  // 00068228 pop esi
    return Ret(c);  // 00068229 ret
}

// nglLoadMeshFile: the mesh file of the name found (count raised) or made and added to the list
void nglLoadMeshFile(X86Context& c) {
    c.ecx = R32(0x902A84u);  // 00068230 mov ecx, [0x00902A84]
    c.eax = R32(c.ecx);  // 00068236 mov eax, [ecx]
    Push(c, c.esi);  // 00068238 push esi
    Push(c, c.edi);  // 00068239 push edi
    c.edi = R32(c.esp + 0xCu);  // 0006823A mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0006823E push edi
    CallAt(c, R32(c.eax + 0x8u), 0x00068242);  // 0006823F call [eax+0x08]
    c.esi = c.eax;  // 00068242 mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 00068246 jz 0x00068253
        W32(c.esi + 0x120u, R32(c.esi + 0x120u) + 1u);  // 00068248 inc [esi+0x120]
        c.edi = Pop(c);  // 0006824E pop edi
        c.eax = c.esi;  // 0006824F mov eax, esi
        c.esi = Pop(c);  // 00068251 pop esi
        return Ret(c);  // 00068252 ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 00068253 mov ecx, [esp+0x10]
    Push(c, 0x8386B8u);  // 00068257 push 0x8386B8
    Push(c, c.ecx);  // 0006825C push ecx
    Push(c, c.edi);  // 0006825D push edi
    CallAt(c, 0x00068190, 0x00068263);  // 0006825E call 0x00068190
    c.esi = c.eax;  // 00068263 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00068265 add esp, 0x0C
    // test esi, esi
    if (c.esi == 0) {  // 0006826A jnz 0x0006826F
        c.edi = Pop(c);  // 0006826C pop edi
        c.esi = Pop(c);  // 0006826D pop esi
        return Ret(c);  // 0006826E ret
    }
    c.ecx = R32(0x902A84u);  // 0006826F mov ecx, [0x00902A84]
    c.edx = R32(c.ecx);  // 00068275 mov edx, [ecx]
    Push(c, c.esi);  // 00068277 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x0006827B);  // 00068278 call [edx+0x0C]
    c.edi = Pop(c);  // 0006827B pop edi
    c.eax = c.esi;  // 0006827C mov eax, esi
    c.esi = Pop(c);  // 0006827E pop esi
    return Ret(c);  // 0006827F ret
}

// nglInitTextureHeader: a texture's D3D header allocated and set up for its kind: cube (bit 0x2000), volume (bit 0x10000000) or 2D
void nglInitTextureHeader(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 0006A410 push esi
    c.esi = c.ecx;  // 0006A411 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0006A413 mov eax, [esi+0x04]
    flags_a = ((c.eax >> 8) & 0xFF); flags_b = 0x20u;  // 0006A416 test ah, 0x20
    Push(c, 0x0u);  // 0006A419 push 0x00
    Push(c, 0x4u);  // 0006A41B push 0x04
    if (int8_t((flags_a & flags_b)) != 0) {  // 0006A41D jz 0x0006A444
        Push(c, 0x18u);  // 0006A41F push 0x18
        CallAt(c, 0x00093950, 0x0006A426);  // 0006A421 call 0x00093950
        c.ecx = R32(c.esi + 0x14u);  // 0006A426 mov ecx, [esi+0x14]
        c.edx = R32(c.esi + 0x10u);  // 0006A429 mov edx, [esi+0x10]
        c.esp = c.esp + 0xCu;  // 0006A42C add esp, 0x0C
        Push(c, 0x0u);  // 0006A42F push 0x00
        Push(c, 0x0u);  // 0006A431 push 0x00
        Push(c, c.eax);  // 0006A433 push eax
        W32(c.esi + 0x34u, c.eax);  // 0006A434 mov [esi+0x34], eax
        c.eax = R32(c.esi + 0x8u);  // 0006A437 mov eax, [esi+0x08]
        Push(c, c.eax);  // 0006A43A push eax
        Push(c, c.ecx);  // 0006A43B push ecx
        Push(c, c.edx);  // 0006A43C push edx
        CallAt(c, 0x003F9953, 0x0006A442);  // 0006A43D call 0x003F9953
        c.esi = Pop(c);  // 0006A442 pop esi
        return Ret(c);  // 0006A443 ret
    }
    flags_a = c.eax; flags_b = 0x10000000u;  // 0006A444 test eax, 0x10000000
    Push(c, 0x14u);  // 0006A449 push 0x14
    if (int32_t((flags_a & flags_b)) != 0) {  // 0006A44B jz 0x0006A474
        CallAt(c, 0x00093950, 0x0006A452);  // 0006A44D call 0x00093950
        c.ecx = R32(c.esi + 0x18u);  // 0006A452 mov ecx, [esi+0x18]
        c.edx = R32(c.esi + 0x10u);  // 0006A455 mov edx, [esi+0x10]
        c.esp = c.esp + 0xCu;  // 0006A458 add esp, 0x0C
        Push(c, 0x0u);  // 0006A45B push 0x00
        Push(c, 0x0u);  // 0006A45D push 0x00
        Push(c, c.eax);  // 0006A45F push eax
        Push(c, 0x0u);  // 0006A460 push 0x00
        W32(c.esi + 0x30u, c.eax);  // 0006A462 mov [esi+0x30], eax
        c.eax = R32(c.esi + 0x8u);  // 0006A465 mov eax, [esi+0x08]
        Push(c, c.eax);  // 0006A468 push eax
        Push(c, 0x0u);  // 0006A469 push 0x00
        Push(c, c.ecx);  // 0006A46B push ecx
        Push(c, c.edx);  // 0006A46C push edx
        CallAt(c, 0x003F99BE, 0x0006A472);  // 0006A46D call 0x003F99BE
        c.esi = Pop(c);  // 0006A472 pop esi
        return Ret(c);  // 0006A473 ret
    }
    CallAt(c, 0x00093950, 0x0006A479);  // 0006A474 call 0x00093950
    c.ecx = R32(c.esi + 0x18u);  // 0006A479 mov ecx, [esi+0x18]
    c.edx = R32(c.esi + 0x14u);  // 0006A47C mov edx, [esi+0x14]
    c.esp = c.esp + 0xCu;  // 0006A47F add esp, 0x0C
    Push(c, 0x0u);  // 0006A482 push 0x00
    Push(c, 0x0u);  // 0006A484 push 0x00
    Push(c, c.eax);  // 0006A486 push eax
    Push(c, 0x0u);  // 0006A487 push 0x00
    W32(c.esi + 0x30u, c.eax);  // 0006A489 mov [esi+0x30], eax
    c.eax = R32(c.esi + 0x8u);  // 0006A48C mov eax, [esi+0x08]
    Push(c, c.eax);  // 0006A48F push eax
    c.eax = R32(c.esi + 0x10u);  // 0006A490 mov eax, [esi+0x10]
    Push(c, 0x0u);  // 0006A493 push 0x00
    Push(c, c.ecx);  // 0006A495 push ecx
    Push(c, c.edx);  // 0006A496 push edx
    Push(c, c.eax);  // 0006A497 push eax
    CallAt(c, 0x003F9994, 0x0006A49D);  // 0006A498 call 0x003F9994
    c.esi = Pop(c);  // 0006A49D pop esi
    return Ret(c);  // 0006A49E ret
}

// nglTexture_FreeHeaders: a texture's two D3D headers (+0x30, +0x34) freed
void nglTexture_FreeHeaders(X86Context& c) {
    Push(c, c.esi);  // 0006A520 push esi
    c.esi = c.ecx;  // 0006A521 mov esi, ecx
    c.eax = R32(c.esi + 0x30u);  // 0006A523 mov eax, [esi+0x30]
    // test eax, eax
    if (c.eax != 0) {  // 0006A528 jz 0x0006A53D
        c.ecx = R32(c.esi + 0x4u);  // 0006A52A mov ecx, [esi+0x04]
        Push(c, c.eax);  // 0006A52D push eax
        CallAt(c, 0x000939B0, 0x0006A533);  // 0006A52E call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0006A533 add esp, 0x04
        W32(c.esi + 0x30u, 0x0u);  // 0006A536 mov dword ptr [esi+0x30], 0x00
    }
    c.eax = R32(c.esi + 0x34u);  // 0006A53D mov eax, [esi+0x34]
    // test eax, eax
    if (c.eax != 0) {  // 0006A542 jz 0x0006A554
        Push(c, c.eax);  // 0006A544 push eax
        CallAt(c, 0x000939B0, 0x0006A54A);  // 0006A545 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0006A54A add esp, 0x04
        W32(c.esi + 0x34u, 0x0u);  // 0006A54D mov dword ptr [esi+0x34], 0x00
    }
    c.esi = Pop(c);  // 0006A554 pop esi
    return Ret(c);  // 0006A555 ret
}

// nglRegisterTexture: a texture's data address (argument) registered with its D3D header (ret 4)
void nglRegisterTexture(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 0006A560 push esi
    c.esi = c.ecx;  // 0006A561 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0006A563 mov eax, [esi+0x04]
    flags_a = ((c.eax >> 8) & 0xFF); flags_b = 0x20u;  // 0006A566 test ah, 0x20
    Push(c, c.edi);  // 0006A569 push edi
    c.edi = R32(c.esp + 0xCu);  // 0006A56A mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0006A56E push edi
    if (int8_t((flags_a & flags_b)) != 0) {  // 0006A56F jz 0x0006A595
        c.eax = R32(c.esi + 0x34u);  // 0006A571 mov eax, [esi+0x34]
        W32(c.eax + 0x8u, 0x0u);  // 0006A574 mov dword ptr [eax+0x08], 0x00
        c.ecx = R32(c.esi + 0x34u);  // 0006A57B mov ecx, [esi+0x34]
        Push(c, c.ecx);  // 0006A57E push ecx
        CallAt(c, 0x003E7FD0, 0x0006A584);  // 0006A57F call 0x003E7FD0
        c.edx = R32(c.esi + 0x34u);  // 0006A584 mov edx, [esi+0x34]
        W32(c.edx, 0x50001u);  // 0006A587 mov dword ptr [edx], 0x50001
        W32(c.esi + 0x24u, c.edi);  // 0006A58D mov [esi+0x24], edi
        c.edi = Pop(c);  // 0006A590 pop edi
        c.esi = Pop(c);  // 0006A591 pop esi
        return Ret(c, 0x4);  // 0006A592 ret 0x04
    }
    c.eax = R32(c.esi + 0x30u);  // 0006A595 mov eax, [esi+0x30]
    W32(c.eax + 0x8u, 0x0u);  // 0006A598 mov dword ptr [eax+0x08], 0x00
    c.ecx = R32(c.esi + 0x30u);  // 0006A59F mov ecx, [esi+0x30]
    Push(c, c.ecx);  // 0006A5A2 push ecx
    CallAt(c, 0x003E7FD0, 0x0006A5A8);  // 0006A5A3 call 0x003E7FD0
    c.edx = R32(c.esi + 0x30u);  // 0006A5A8 mov edx, [esi+0x30]
    W32(c.edx, 0x40001u);  // 0006A5AB mov dword ptr [edx], 0x40001
    W32(c.esi + 0x24u, c.edi);  // 0006A5B1 mov [esi+0x24], edi
    c.edi = Pop(c);  // 0006A5B4 pop edi
    c.esi = Pop(c);  // 0006A5B5 pop esi
    return Ret(c, 0x4);  // 0006A5B6 ret 0x04
}

// nglUnbindTextures: the four texture stages unbound and the texture state cache reset
void nglUnbindTextures(X86Context& c) {
    Push(c, c.esi);  // 0006A6C0 push esi
    c.esi = 0u;  // 0006A6C1 xor esi, esi
    Push(c, c.esi);  // 0006A6C3 push esi
    Push(c, c.esi);  // 0006A6C4 push esi
    CallAt(c, 0x003E6160, 0x0006A6CA);  // 0006A6C5 call 0x003E6160
    Push(c, c.esi);  // 0006A6CA push esi
    Push(c, 0x1u);  // 0006A6CB push 0x01
    CallAt(c, 0x003E6160, 0x0006A6D2);  // 0006A6CD call 0x003E6160
    Push(c, c.esi);  // 0006A6D2 push esi
    Push(c, 0x2u);  // 0006A6D3 push 0x02
    CallAt(c, 0x003E6160, 0x0006A6DA);  // 0006A6D5 call 0x003E6160
    Push(c, c.esi);  // 0006A6DA push esi
    Push(c, 0x3u);  // 0006A6DB push 0x03
    CallAt(c, 0x003E6160, 0x0006A6E2);  // 0006A6DD call 0x003E6160
    Push(c, c.esi);  // 0006A6E2 push esi
    Push(c, c.esi);  // 0006A6E3 push esi
    W32(0x903D48u, c.esi);  // 0006A6E4 mov [0x00903D48], esi
    W32(0x903D4Cu, c.esi);  // 0006A6EA mov [0x00903D4C], esi
    W32(0x903D50u, c.esi);  // 0006A6F0 mov [0x00903D50], esi
    W32(0x903D54u, c.esi);  // 0006A6F6 mov [0x00903D54], esi
    CallAt(c, 0x003E5F70, 0x0006A701);  // 0006A6FC call 0x003E5F70
    Push(c, c.esi);  // 0006A701 push esi
    Push(c, 0x1u);  // 0006A702 push 0x01
    CallAt(c, 0x003E5F70, 0x0006A709);  // 0006A704 call 0x003E5F70
    Push(c, c.esi);  // 0006A709 push esi
    Push(c, 0x2u);  // 0006A70A push 0x02
    CallAt(c, 0x003E5F70, 0x0006A711);  // 0006A70C call 0x003E5F70
    Push(c, c.esi);  // 0006A711 push esi
    Push(c, 0x3u);  // 0006A712 push 0x03
    CallAt(c, 0x003E5F70, 0x0006A719);  // 0006A714 call 0x003E5F70
    c.eax = c.eax | 0xFFFFFFFFu;  // 0006A719 or eax, 0xFFFFFFFF
    W32(0x8A2E60u, c.esi);  // 0006A71C mov [0x008A2E60], esi
    W32(0x8A2E64u, c.esi);  // 0006A722 mov [0x008A2E64], esi
    W32(0x8A2E68u, c.esi);  // 0006A728 mov [0x008A2E68], esi
    W32(0x8A2E6Cu, c.esi);  // 0006A72E mov [0x008A2E6C], esi
    W32(0x8A2E70u, c.eax);  // 0006A734 mov [0x008A2E70], eax
    W32(0x8A2E80u, c.eax);  // 0006A739 mov [0x008A2E80], eax
    W32(0x8A2E74u, c.eax);  // 0006A73E mov [0x008A2E74], eax
    W32(0x8A2E84u, c.eax);  // 0006A743 mov [0x008A2E84], eax
    W32(0x8A2E78u, c.eax);  // 0006A748 mov [0x008A2E78], eax
    W32(0x8A2E88u, c.eax);  // 0006A74D mov [0x008A2E88], eax
    W32(0x8A2E7Cu, c.eax);  // 0006A752 mov [0x008A2E7C], eax
    W32(0x8A2E8Cu, c.eax);  // 0006A757 mov [0x008A2E8C], eax
    c.esi = Pop(c);  // 0006A75C pop esi
    return Ret(c);  // 0006A75D ret
}

// nglReleaseTextureMemory: a texture's memory freed (unbinding first when it is bound) and its header's data cleared
void nglReleaseTextureMemory(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 0006AB70 push esi
    c.esi = c.ecx;  // 0006AB71 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0006AB73 mov eax, [esi+0x04]
    flags_a = ((c.eax >> 8) & 0xFF); flags_b = 0x20u;  // 0006AB76 test ah, 0x20
    c.eax = R32(c.esi + 0x24u);  // 0006AB79 mov eax, [esi+0x24]
    if (int8_t((flags_a & flags_b)) != 0) {  // 0006AB7C jz 0x0006ABAE
        // test eax, eax
        if (c.eax == 0) {  // 0006AB80 jz 0x0006ABDC
            c.esi = Pop(c);  // 0006ABDC pop esi
            return Ret(c);  // 0006ABDD ret
        }
        CallAt(c, 0x0006A6C0, 0x0006AB87);  // 0006AB82 call 0x0006A6C0
        c.eax = R32(c.esi + 0x4u);  // 0006AB87 mov eax, [esi+0x04]
        // test ah, 0x04
        if (int8_t((((c.eax >> 8) & 0xFF) & 0x4u)) == 0) {  // 0006AB8D jnz 0x0006AB9B
            c.eax = R32(c.esi + 0x24u);  // 0006AB8F mov eax, [esi+0x24]
            Push(c, c.eax);  // 0006AB92 push eax
            CallAt(c, 0x000939B0, 0x0006AB98);  // 0006AB93 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0006AB98 add esp, 0x04
        }
        c.ecx = R32(c.esi + 0x34u);  // 0006AB9B mov ecx, [esi+0x34]
        W32(c.esi + 0x24u, 0x0u);  // 0006AB9E mov dword ptr [esi+0x24], 0x00
        W32(c.ecx + 0x4u, 0x0u);  // 0006ABA5 mov dword ptr [ecx+0x04], 0x00
        c.esi = Pop(c);  // 0006ABAC pop esi
        return Ret(c);  // 0006ABAD ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 0006ABB0 jz 0x0006ABDC
        CallAt(c, 0x0006A6C0, 0x0006ABB7);  // 0006ABB2 call 0x0006A6C0
        c.eax = R32(c.esi + 0x4u);  // 0006ABB7 mov eax, [esi+0x04]
        // test ah, 0x04
        if (int8_t((((c.eax >> 8) & 0xFF) & 0x4u)) == 0) {  // 0006ABBD jnz 0x0006ABCB
            c.edx = R32(c.esi + 0x24u);  // 0006ABBF mov edx, [esi+0x24]
            Push(c, c.edx);  // 0006ABC2 push edx
            CallAt(c, 0x000939B0, 0x0006ABC8);  // 0006ABC3 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0006ABC8 add esp, 0x04
        }
        c.eax = R32(c.esi + 0x30u);  // 0006ABCB mov eax, [esi+0x30]
        W32(c.esi + 0x24u, 0x0u);  // 0006ABCE mov dword ptr [esi+0x24], 0x00
        W32(c.eax + 0x4u, 0x0u);  // 0006ABD5 mov dword ptr [eax+0x04], 0x00
    }
    c.esi = Pop(c);  // 0006ABDC pop esi
    return Ret(c);  // 0006ABDD ret
}

// nglLoadDDSTexture: a DDS texture read (0x6b070) and set up (0x6a340), its index set to -1
void nglLoadDDSTexture(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0006B4F0 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0006B4F4 push esi
    c.esi = R32(c.esp + 0x8u);  // 0006B4F5 mov esi, [esp+0x08]
    Push(c, c.eax);  // 0006B4F9 push eax
    Push(c, c.esi);  // 0006B4FA push esi
    CallAt(c, 0x0006B070, 0x0006B500);  // 0006B4FB call 0x0006B070
    c.esp = c.esp + 0x8u;  // 0006B500 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) {  // 0006B505 jnz 0x0006B509
        c.esi = Pop(c);  // 0006B507 pop esi
        return Ret(c);  // 0006B508 ret
    }
    c.ecx = c.esi;  // 0006B509 mov ecx, esi
    CallAt(c, 0x0006A340, 0x0006B510);  // 0006B50B call 0x0006A340
    W32(c.esi + 0x2Cu, 0xFFFFFFFFu);  // 0006B510 mov dword ptr [esi+0x2C], 0xFFFFFFFF
    SetLow8(c.eax, 0x1u);  // 0006B517 mov al, 0x01
    c.esi = Pop(c);  // 0006B519 pop esi
    return Ret(c);  // 0006B51A ret
}

// nglInitDepthTextureView: the depth buffer's texture view set up
void nglInitDepthTextureView(X86Context& c) {
    c.eax = R32(0x902DD8u);  // 00072BA0 mov eax, [0x00902DD8]
    c.edx = R32(0x902DFCu);  // 00072BA5 mov edx, [0x00902DFC]
    c.ecx = c.eax * 4;  // 00072BAB lea ecx, [eax*4]
    Push(c, c.ecx);  // 00072BB2 push ecx
    c.ecx = R32(c.edx + 0x4u);  // 00072BB3 mov ecx, [edx+0x04]
    c.edx = R32(0x902DDCu);  // 00072BB6 mov edx, [0x00902DDC]
    Push(c, c.ecx);  // 00072BBC push ecx
    Push(c, 0x902E50u);  // 00072BBD push 0x902E50
    Push(c, 0x0u);  // 00072BC2 push 0x00
    Push(c, 0x12u);  // 00072BC4 push 0x12
    Push(c, 0x0u);  // 00072BC6 push 0x00
    Push(c, 0x1u);  // 00072BC8 push 0x01
    Push(c, c.edx);  // 00072BCA push edx
    Push(c, c.eax);  // 00072BCB push eax
    CallAt(c, 0x003F9994, 0x00072BD1);  // 00072BCC call 0x003F9994
    c.eax = R32(0x902D60u);  // 00072BD1 mov eax, [0x00902D60]
    c.ecx = R32(0x902D64u);  // 00072BD6 mov ecx, [0x00902D64]
    W32(0x902EA8u, 0x902E50u);  // 00072BDC mov dword ptr [0x00902EA8], 0x902E50
    W32(0x902E88u, c.eax);  // 00072BE6 mov [0x00902E88], eax
    W32(0x902E8Cu, c.ecx);  // 00072BEB mov [0x00902E8C], ecx
    return Ret(c);  // 00072BF1 ret
}

// nglCreateFogTextures: the fog textures made and the depth view set up
void nglCreateFogTextures(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x10u);  // 00072C00 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00072C04 mov ecx, [esp+0x0C]
    Push(c, c.ebx);  // 00072C08 push ebx
    Push(c, c.esi);  // 00072C09 push esi
    Push(c, c.edi);  // 00072C0A push edi
    Push(c, 0x0u);  // 00072C0B push 0x00
    Push(c, 0x0u);  // 00072C0D push 0x00
    Push(c, c.eax);  // 00072C0F push eax
    Push(c, c.ecx);  // 00072C10 push ecx
    Push(c, 0x109u);  // 00072C11 push 0x109
    W32(0x902E7Cu, 0x201u);  // 00072C16 mov dword ptr [0x00902E7C], 0x201
    CallAt(c, 0x0006EEA0, 0x00072C25);  // 00072C20 call 0x0006EEA0
    c.edi = R32(c.esp + 0x28u);  // 00072C25 mov edi, [esp+0x28]
    c.ebx = R32(c.esp + 0x24u);  // 00072C29 mov ebx, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 00072C2D add esp, 0x14
    W32(0x902E70u, c.eax);  // 00072C30 mov [0x00902E70], eax
    c.esi = 0x902E64u;  // 00072C35 mov esi, 0x902E64
    // lea ebx, [ebx]: no change
    do {
        Push(c, 0x0u);  // 00072C40 push 0x00
        Push(c, 0x0u);  // 00072C42 push 0x00
        Push(c, c.edi);  // 00072C44 push edi
        Push(c, c.ebx);  // 00072C45 push ebx
        Push(c, 0x1601u);  // 00072C46 push 0x1601
        CallAt(c, 0x0006EEA0, 0x00072C50);  // 00072C4B call 0x0006EEA0
        W32(c.esi, c.eax);  // 00072C50 mov [esi], eax
        c.edx = R32(c.eax + 0x28u);  // 00072C52 mov edx, [eax+0x28]
        c.edx = c.edx | 0x2u;  // 00072C55 or edx, 0x02
        c.esi = c.esi + 0x4u;  // 00072C58 add esi, 0x04
        c.esp = c.esp + 0x14u;  // 00072C5B add esp, 0x14
        flags_a = c.esi; flags_b = 0x902E6Cu;  // 00072C5E cmp esi, 0x902E6C
        W32(c.eax + 0x28u, c.edx);  // 00072C64 mov [eax+0x28], edx
    } while (int32_t(flags_a) < int32_t(flags_b));  // 00072C67 jl 0x00072C40
    c.eax = R32(0x902DD8u);  // 00072C69 mov eax, [0x00902DD8]
    c.ecx = R32(0x902DFCu);  // 00072C6E mov ecx, [0x00902DFC]
    c.edx = c.eax * 4;  // 00072C74 lea edx, [eax*4]
    Push(c, c.edx);  // 00072C7B push edx
    c.edx = R32(c.ecx + 0x4u);  // 00072C7C mov edx, [ecx+0x04]
    c.ecx = R32(0x902DDCu);  // 00072C7F mov ecx, [0x00902DDC]
    Push(c, c.edx);  // 00072C85 push edx
    Push(c, 0x902E50u);  // 00072C86 push 0x902E50
    Push(c, 0x0u);  // 00072C8B push 0x00
    Push(c, 0x12u);  // 00072C8D push 0x12
    Push(c, 0x0u);  // 00072C8F push 0x00
    Push(c, 0x1u);  // 00072C91 push 0x01
    Push(c, c.ecx);  // 00072C93 push ecx
    Push(c, c.eax);  // 00072C94 push eax
    CallAt(c, 0x003F9994, 0x00072C9A);  // 00072C95 call 0x003F9994
    c.edx = R32(0x902D60u);  // 00072C9A mov edx, [0x00902D60]
    c.eax = R32(0x902D64u);  // 00072CA0 mov eax, [0x00902D64]
    c.edi = Pop(c);  // 00072CA5 pop edi
    c.esi = Pop(c);  // 00072CA6 pop esi
    W32(0x902EA8u, 0x902E50u);  // 00072CA7 mov dword ptr [0x00902EA8], 0x902E50
    W32(0x902E88u, c.edx);  // 00072CB1 mov [0x00902E88], edx
    W32(0x902E8Cu, c.eax);  // 00072CB7 mov [0x00902E8C], eax
    c.ebx = Pop(c);  // 00072CBC pop ebx
    return Ret(c);  // 00072CBD ret
}

// nglFreeFogTextures: the two fog textures released when made
void nglFreeFogTextures(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x902E6Cu)));  // 00073340 mov al, [0x00902E6C]
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 00073347 jz 0x0007337A
        c.ecx = R32(0x902E64u);  // 00073349 mov ecx, [0x00902E64]
        Push(c, c.esi);  // 0007334F push esi
        c.esi = c.ecx;  // 00073350 mov esi, ecx
        CallAt(c, 0x0006ABE0, 0x00073357);  // 00073352 call 0x0006ABE0
        c.ecx = c.esi;  // 00073357 mov ecx, esi
        CallAt(c, 0x0006AB70, 0x0007335E);  // 00073359 call 0x0006AB70
        c.ecx = R32(0x902E68u);  // 0007335E mov ecx, [0x00902E68]
        c.esi = c.ecx;  // 00073364 mov esi, ecx
        CallAt(c, 0x0006ABE0, 0x0007336B);  // 00073366 call 0x0006ABE0
        c.ecx = c.esi;  // 0007336B mov ecx, esi
        CallAt(c, 0x0006AB70, 0x00073372);  // 0007336D call 0x0006AB70
        W8(0x902E6Cu, uint8_t(0x0u));  // 00073372 mov byte ptr [0x00902E6C], 0x00
        c.esi = Pop(c);  // 00073379 pop esi
    }
    return Ret(c);  // 0007337A ret
}

// nglRenderOpaqueList: the opaque list copied to a sorted array in frame memory, sorted (0x75280), relinked and drawn
void nglRenderOpaqueList(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(0x9025A8u);  // 00075460 mov eax, [0x009025A8]
    c.ecx = R32(c.esp + 0x4u);  // 00075465 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 00075469 push esi
    c.eax = c.eax + 0xFu;  // 0007546A add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0007546D and eax, 0xFFFFFFF0
    flags_a = c.ecx;  // 00075470 test ecx, ecx
    Push(c, c.edi);  // 00075472 push edi
    c.edi = R32(c.esp + 0x10u);  // 00075473 mov edi, [esp+0x10]
    c.esi = c.eax + c.edi * 8;  // 00075477 lea esi, [eax+edi*8]
    W32(0x9025A8u, c.esi);  // 0007547A mov [0x009025A8], esi
    c.edx = c.eax;  // 00075480 mov edx, eax
    if (flags_a != 0) {  // 00075482 jz 0x00075498
        Push(c, c.ebx);  // 00075484 push ebx
        do {
            W32(c.edx, c.ecx);  // 00075485 mov [edx], ecx
            c.ebx = R32(c.ecx + 0x8u);  // 00075487 mov ebx, [ecx+0x08]
            W32(c.edx + 0x4u, c.ebx);  // 0007548A mov [edx+0x04], ebx
            c.ecx = R32(c.ecx + 0x4u);  // 0007548D mov ecx, [ecx+0x04]
            c.edx = c.edx + 0x8u;  // 00075490 add edx, 0x08
            // test ecx, ecx
        } while (c.ecx != 0);  // 00075495 jnz 0x00075485
        c.ebx = Pop(c);  // 00075497 pop ebx
    }
    c.ecx = R32(c.esp + 0x14u);  // 00075498 mov ecx, [esp+0x14]
    c.edx = c.esi;  // 0007549C mov edx, esi
    Push(c, c.ecx);  // 0007549E push ecx
    flags_a = c.edx; c.edx = c.edx - c.eax;  // 0007549F sub edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 0x3u);  // 000754A1 sar edx, 0x03
    Push(c, c.edx);  // 000754A4 push edx
    Push(c, c.esi);  // 000754A5 push esi
    Push(c, c.eax);  // 000754A6 push eax
    CallAt(c, 0x00075280, 0x000754AC);  // 000754A7 call 0x00075280
    c.eax = c.esi - 0x8u;  // 000754AC lea eax, [esi-0x08]
    c.esp = c.esp + 0x10u;  // 000754AF add esp, 0x10
    c.esi = 0u;  // 000754B2 xor esi, esi
    // test edi, edi
    if (c.edi != 0) {  // 000754B6 jz 0x000754C5
        do {
            c.ecx = R32(c.eax);  // 000754B8 mov ecx, [eax]
            W32(c.ecx + 0x4u, c.esi);  // 000754BA mov [ecx+0x04], esi
            c.esi = R32(c.eax);  // 000754BD mov esi, [eax]
            flags_a = c.eax; c.eax = c.eax - 0x8u;  // 000754BF sub eax, 0x08
            c.edi = c.edi - 1u;  // 000754C2 dec edi
        } while (c.edi != 0);  // 000754C3 jnz 0x000754B8
    }
    // test esi, esi
    if (c.esi != 0) {  // 000754C7 jz 0x000754E3
        // lea esp, [esp]: no change
        do {
            c.edx = R32(c.esi);  // 000754D0 mov edx, [esi]
            c.ecx = c.esi;  // 000754D2 mov ecx, esi
            CallAt(c, R32(c.edx), 0x000754D6);  // 000754D4 call [edx]
            W32(0x9025B4u, c.esi);  // 000754D6 mov [0x009025B4], esi
            c.esi = R32(c.esi + 0x4u);  // 000754DC mov esi, [esi+0x04]
            // test esi, esi
        } while (c.esi != 0);  // 000754E1 jnz 0x000754D0
    }
    c.edi = Pop(c);  // 000754E3 pop edi
    c.esi = Pop(c);  // 000754E4 pop esi
    return Ret(c);  // 000754E5 ret
}

// nglRenderTranslucentList: the translucent list copied to a sorted array in frame memory, sorted (0x75370), relinked and drawn
void nglRenderTranslucentList(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(0x9025A8u);  // 000754F0 mov eax, [0x009025A8]
    c.ecx = R32(c.esp + 0x4u);  // 000754F5 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 000754F9 push esi
    c.eax = c.eax + 0xFu;  // 000754FA add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000754FD and eax, 0xFFFFFFF0
    flags_a = c.ecx;  // 00075500 test ecx, ecx
    Push(c, c.edi);  // 00075502 push edi
    c.edi = R32(c.esp + 0x10u);  // 00075503 mov edi, [esp+0x10]
    c.esi = c.eax + c.edi * 8;  // 00075507 lea esi, [eax+edi*8]
    W32(0x9025A8u, c.esi);  // 0007550A mov [0x009025A8], esi
    c.edx = c.eax;  // 00075510 mov edx, eax
    if (flags_a != 0) {  // 00075512 jz 0x00075528
        Push(c, c.ebx);  // 00075514 push ebx
        do {
            W32(c.edx, c.ecx);  // 00075515 mov [edx], ecx
            c.ebx = R32(c.ecx + 0x8u);  // 00075517 mov ebx, [ecx+0x08]
            W32(c.edx + 0x4u, c.ebx);  // 0007551A mov [edx+0x04], ebx
            c.ecx = R32(c.ecx + 0x4u);  // 0007551D mov ecx, [ecx+0x04]
            c.edx = c.edx + 0x8u;  // 00075520 add edx, 0x08
            // test ecx, ecx
        } while (c.ecx != 0);  // 00075525 jnz 0x00075515
        c.ebx = Pop(c);  // 00075527 pop ebx
    }
    c.ecx = R32(c.esp + 0x14u);  // 00075528 mov ecx, [esp+0x14]
    c.edx = c.esi;  // 0007552C mov edx, esi
    Push(c, c.ecx);  // 0007552E push ecx
    flags_a = c.edx; c.edx = c.edx - c.eax;  // 0007552F sub edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 0x3u);  // 00075531 sar edx, 0x03
    Push(c, c.edx);  // 00075534 push edx
    Push(c, c.esi);  // 00075535 push esi
    Push(c, c.eax);  // 00075536 push eax
    CallAt(c, 0x00075370, 0x0007553C);  // 00075537 call 0x00075370
    c.eax = c.esi - 0x8u;  // 0007553C lea eax, [esi-0x08]
    c.esp = c.esp + 0x10u;  // 0007553F add esp, 0x10
    c.esi = 0u;  // 00075542 xor esi, esi
    // test edi, edi
    if (c.edi != 0) {  // 00075546 jz 0x00075555
        do {
            c.ecx = R32(c.eax);  // 00075548 mov ecx, [eax]
            W32(c.ecx + 0x4u, c.esi);  // 0007554A mov [ecx+0x04], esi
            c.esi = R32(c.eax);  // 0007554D mov esi, [eax]
            flags_a = c.eax; c.eax = c.eax - 0x8u;  // 0007554F sub eax, 0x08
            c.edi = c.edi - 1u;  // 00075552 dec edi
        } while (c.edi != 0);  // 00075553 jnz 0x00075548
    }
    // test esi, esi
    if (c.esi != 0) {  // 00075557 jz 0x00075573
        // lea esp, [esp]: no change
        do {
            c.edx = R32(c.esi);  // 00075560 mov edx, [esi]
            c.ecx = c.esi;  // 00075562 mov ecx, esi
            CallAt(c, R32(c.edx), 0x00075566);  // 00075564 call [edx]
            W32(0x9025B4u, c.esi);  // 00075566 mov [0x009025B4], esi
            c.esi = R32(c.esi + 0x4u);  // 0007556C mov esi, [esi+0x04]
            // test esi, esi
        } while (c.esi != 0);  // 00075571 jnz 0x00075560
    }
    c.edi = Pop(c);  // 00075573 pop edi
    c.esi = Pop(c);  // 00075574 pop esi
    return Ret(c);  // 00075575 ret
}

// nglSetObjectLightConstants: an object's light constants computed (0x70200) and copied to the vertex shader constants
void nglSetObjectLightConstants(X86Context& c) {
    Push(c, c.ebp);  // 000765C0 push ebp
    c.ebp = c.esp;  // 000765C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000765C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x88u;  // 000765C6 sub esp, 0x88
    Push(c, c.esi);  // 000765CC push esi
    Push(c, c.edi);  // 000765CD push edi
    c.esi = c.esp + 0x10u;  // 000765CE lea esi, [esp+0x10]
    c.edi = 0x2u;  // 000765D2 mov edi, 0x02
    do {
        Push(c, 0x1B920u);  // 000765D7 push 0x1B920
        Push(c, 0x4u);  // 000765DC push 0x04
        Push(c, 0x10u);  // 000765DE push 0x10
        Push(c, c.esi);  // 000765E0 push esi
        CallAt(c, 0x00011240, 0x000765E6);  // 000765E1 call 0x00011240
        c.esi = c.esi + 0x40u;  // 000765E6 add esi, 0x40
        c.edi = c.edi - 1u;  // 000765E9 dec edi
    } while (c.edi != 0);  // 000765EA jnz 0x000765D7
    c.edx = R32(c.ebp + 0xCu);  // 000765EC mov edx, [ebp+0x0C]
    c.eax = c.esp + 0x50u;  // 000765EF lea eax, [esp+0x50]
    Push(c, c.eax);  // 000765F3 push eax
    c.ecx = c.esp + 0x14u;  // 000765F4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 000765F8 push ecx
    Push(c, c.edx);  // 000765F9 push edx
    CallAt(c, 0x00070200, 0x000765FF);  // 000765FA call 0x00070200
    c.ecx = R32(c.ebp + 0x8u);  // 000765FF mov ecx, [ebp+0x08]
    c.esp = c.esp + 0xCu;  // 00076602 add esp, 0x0C
    Push(c, 0x20u);  // 00076605 push 0x20
    c.ecx = c.ecx + 0x60u;  // 00076607 add ecx, 0x60
    c.edx = c.esp + 0x14u;  // 0007660A lea edx, [esp+0x14]
    CallAt(c, 0x003E7490, 0x00076613);  // 0007660E call 0x003E7490
    c.edi = Pop(c);  // 00076613 pop edi
    c.esi = Pop(c);  // 00076614 pop esi
    c.esp = c.ebp;  // 00076615 mov esp, ebp
    c.ebp = Pop(c);  // 00076617 pop ebp
    return Ret(c);  // 00076618 ret
}

// nglDrawMeshSection: a mesh section's vertex streams set and its triangles drawn (indexed, from an index buffer or as a strip)
void nglDrawMeshSection(X86Context& c) {
    Push(c, c.esi);  // 00078890 push esi
    c.esi = R32(c.esp + 0x8u);  // 00078891 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x50u);  // 00078895 mov eax, [esi+0x50]
    Push(c, 0x0u);  // 00078898 push 0x00
    Push(c, c.eax);  // 0007889A push eax
    c.ecx = c.esi + 0x44u;  // 0007889B lea ecx, [esi+0x44]
    Push(c, c.ecx);  // 0007889E push ecx
    CallAt(c, 0x00078790, 0x000788A4);  // 0007889F call 0x00078790
    c.eax = R32(c.esi + 0x2Cu);  // 000788A4 mov eax, [esi+0x2C]
    c.esp = c.esp + 0xCu;  // 000788A7 add esp, 0x0C
    // test eax, eax
    if (c.eax != 0) {  // 000788AC jz 0x000788D2
        c.ecx = R32(c.esi + 0x38u);  // 000788AE mov ecx, [esi+0x38]
        // test ecx, ecx
        if (c.ecx != 0) {  // 000788B3 jz 0x000788C2
            c.edx = R32(c.esi + 0x34u);  // 000788B5 mov edx, [esi+0x34]
            Push(c, 0x0u);  // 000788B8 push 0x00
            Push(c, c.edx);  // 000788BA push edx
            CallAt(c, 0x003EBF10, 0x000788C0);  // 000788BB call 0x003EBF10
            c.esi = Pop(c);  // 000788C0 pop esi
            return Ret(c);  // 000788C1 ret
        }
        c.ecx = R32(c.esi + 0x30u);  // 000788C2 mov ecx, [esi+0x30]
        Push(c, c.ecx);  // 000788C5 push ecx
        Push(c, c.eax);  // 000788C6 push eax
        c.eax = R32(c.esi + 0x28u);  // 000788C7 mov eax, [esi+0x28]
        Push(c, c.eax);  // 000788CA push eax
        CallAt(c, 0x003E9990, 0x000788D0);  // 000788CB call 0x003E9990
        c.esi = Pop(c);  // 000788D0 pop esi
        return Ret(c);  // 000788D1 ret
    }
    c.ecx = R32(c.esi + 0x40u);  // 000788D2 mov ecx, [esi+0x40]
    c.edx = R32(c.esi + 0x28u);  // 000788D5 mov edx, [esi+0x28]
    Push(c, c.ecx);  // 000788D8 push ecx
    Push(c, 0x0u);  // 000788D9 push 0x00
    Push(c, c.edx);  // 000788DB push edx
    CallAt(c, 0x003E98C0, 0x000788E1);  // 000788DC call 0x003E98C0
    c.esi = Pop(c);  // 000788E1 pop esi
    return Ret(c);  // 000788E2 ret
}

// nglDrawQuad_Forward: the object at +0xc passed on to 0x78b90
void nglDrawQuad_Forward(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 00079010 add ecx, 0x0C
    Push(c, c.ecx);  // 00079013 push ecx
    CallAt(c, 0x00078B90, 0x00079019);  // 00079014 call 0x00078B90
    c.ecx = Pop(c);  // 00079019 pop ecx
    return Ret(c);  // 0007901A ret
}

// nglIndexBuffer_Alloc: an index buffer's memory allocated; true when it was (ret 4)
void nglIndexBuffer_Alloc(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A3A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0007A3A4 push esi
    Push(c, 0x0u);  // 0007A3A5 push 0x00
    Push(c, 0x4u);  // 0007A3A7 push 0x04
    Push(c, c.eax);  // 0007A3A9 push eax
    c.esi = c.ecx;  // 0007A3AA mov esi, ecx
    CallAt(c, 0x00093950, 0x0007A3B1);  // 0007A3AC call 0x00093950
    c.esp = c.esp + 0xCu;  // 0007A3B1 add esp, 0x0C
    W32(c.esi, c.eax);  // 0007A3B4 mov [esi], eax
    // test eax, eax
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0007A3B8 setnz al
    c.esi = Pop(c);  // 0007A3BB pop esi
    return Ret(c, 0x4);  // 0007A3BC ret 0x04
}

// nglMeshSection_FreeBuffers: a mesh section's vertex buffer and index buffer freed
void nglMeshSection_FreeBuffers(X86Context& c) {
    Push(c, c.esi);  // 0007A4C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007A4C1 mov esi, [esp+0x08]
    Push(c, 0x4u);  // 0007A4C5 push 0x04
    c.ecx = c.esi + 0x44u;  // 0007A4C7 lea ecx, [esi+0x44]
    CallAt(c, 0x000669A0, 0x0007A4CF);  // 0007A4CA call 0x000669A0
    c.eax = R32(c.esi + 0x38u);  // 0007A4CF mov eax, [esi+0x38]
    // test eax, eax
    if (c.eax != 0) {  // 0007A4D4 jz 0x0007A509
        c.eax = R32(c.esi + 0x34u);  // 0007A4D6 mov eax, [esi+0x34]
        Push(c, c.eax);  // 0007A4D9 push eax
        CallAt(c, 0x003E8000, 0x0007A4DF);  // 0007A4DA call 0x003E8000
        c.ecx = R32(c.esi + 0x34u);  // 0007A4DF mov ecx, [esi+0x34]
        Push(c, c.ecx);  // 0007A4E2 push ecx
        CallAt(c, 0x000939B0, 0x0007A4E8);  // 0007A4E3 call 0x000939B0
        c.edx = R32(c.esi + 0x38u);  // 0007A4E8 mov edx, [esi+0x38]
        Push(c, c.edx);  // 0007A4EB push edx
        CallAt(c, 0x000939B0, 0x0007A4F1);  // 0007A4EC call 0x000939B0
        c.esp = c.esp + 0x8u;  // 0007A4F1 add esp, 0x08
        W32(c.esi + 0x34u, 0x0u);  // 0007A4F4 mov dword ptr [esi+0x34], 0x00
        W32(c.esi + 0x38u, 0x0u);  // 0007A4FB mov dword ptr [esi+0x38], 0x00
        W32(c.esi + 0x3Cu, 0x0u);  // 0007A502 mov dword ptr [esi+0x3C], 0x00
    }
    c.esi = Pop(c);  // 0007A509 pop esi
    return Ret(c);  // 0007A50A ret
}

// nglDump_PrintName: the name at +8 printed to the dump (0x903fe0)
void nglDump_PrintName(X86Context& c) {
    Push(c, c.ecx);  // 0007B970 push ecx
    c.ecx = c.ecx + 0x8u;  // 0007B971 add ecx, 0x08
    Push(c, c.ecx);  // 0007B974 push ecx
    c.ecx = 0x903FE0u;  // 0007B975 mov ecx, 0x903FE0
    CallAt(c, 0x00093C70, 0x0007B97F);  // 0007B97A call 0x00093C70
    return Ret(c);  // 0007B97F ret
}

// NAL_IsAnimType10302: true when the type at +4 is 0x10302
void NAL_IsAnimType10302(X86Context& c) {
    c.edx = R32(c.ecx + 0x4u);  // 0007BC30 mov edx, [ecx+0x04]
    c.eax = 0u;  // 0007BC33 xor eax, eax
    // cmp edx, 0x10302
    SetLow8(c.eax, (c.edx == 0x10302u) ? 1u : 0u);  // 0007BC3B setz al
    return Ret(c);  // 0007BC3E ret
}

// NAL_IsAnimType10301: true when the type at +0x2c is 0x10301
void NAL_IsAnimType10301(X86Context& c) {
    c.edx = R32(c.ecx + 0x2Cu);  // 0007BD70 mov edx, [ecx+0x2C]
    c.eax = 0u;  // 0007BD73 xor eax, eax
    // cmp edx, 0x10301
    SetLow8(c.eax, (c.edx == 0x10301u) ? 1u : 0u);  // 0007BD7B setz al
    return Ret(c);  // 0007BD7E ret
}

// NAL_Packed8_DequantizeThunk: its three arguments passed on to 0x7e140 (ret 0xc)
void NAL_Packed8_DequantizeThunk(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0007EA50 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0007EA54 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0007EA58 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0007EA5C push eax
    Push(c, c.ecx);  // 0007EA5D push ecx
    Push(c, c.edx);  // 0007EA5E push edx
    CallAt(c, 0x0007E140, 0x0007EA64);  // 0007EA5F call 0x0007E140
    c.esp = c.esp + 0xCu;  // 0007EA64 add esp, 0x0C
    return Ret(c, 0xC);  // 0007EA67 ret 0x0C
}

// NAL_Entropy_SkipStatic6: its six arguments passed on to 0x80010 (ret 0x18)
void NAL_Entropy_SkipStatic6(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00081EB0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00081EB4 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00081EB8 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00081EBC push eax
    c.eax = R32(c.esp + 0x10u);  // 00081EBD mov eax, [esp+0x10]
    Push(c, c.ecx);  // 00081EC1 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00081EC2 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 00081EC6 push edx
    c.edx = R32(c.esp + 0x10u);  // 00081EC7 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00081ECB push eax
    Push(c, c.ecx);  // 00081ECC push ecx
    Push(c, c.edx);  // 00081ECD push edx
    CallAt(c, 0x00080010, 0x00081ED3);  // 00081ECE call 0x00080010
    c.esp = c.esp + 0x18u;  // 00081ED3 add esp, 0x18
    return Ret(c, 0x18);  // 00081ED6 ret 0x18
}

// NAL_GenericAnim_Layout: an animation's data blocks laid out after its header (aligned offsets from the channel counts)
void NAL_GenericAnim_Layout(X86Context& c) {
    Push(c, c.ebx);  // 00087260 push ebx
    c.ebx = R32(c.ecx + 0x4Cu);  // 00087261 mov ebx, [ecx+0x4C]
    Push(c, c.esi);  // 00087264 push esi
    c.esi = c.ecx + 0x73u;  // 00087265 lea esi, [ecx+0x73]
    c.esi = c.esi & 0xFFFFFFFCu;  // 00087268 and esi, 0xFFFFFFFC
    Push(c, c.edi);  // 0008726B push edi
    c.edi = R32(c.ecx + 0x30u);  // 0008726C mov edi, [ecx+0x30]
    W32(c.ecx + 0x54u, c.esi);  // 0008726F mov [ecx+0x54], esi
    c.eax = R32(c.edi + 0x7Cu);  // 00087272 mov eax, [edi+0x7C]
    c.eax = c.eax + 0x1Fu;  // 00087275 add eax, 0x1F
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00087278 cdq
    c.edx = c.edx & 0x1Fu;  // 00087279 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008727C add eax, edx
    c.edx = R32(c.ecx + 0x48u);  // 0008727E mov edx, [ecx+0x48]
    c.eax = uint32_t(int32_t(c.eax) >> 0x5u);  // 00087281 sar eax, 0x05
    c.eax = c.esi + c.eax * 4;  // 00087284 lea eax, [esi+eax*4]
    c.eax = c.eax + c.ebx * 1 - 0x1u;  // 00087287 lea eax, [eax+ebx*1-0x01]
    c.ebx = c.ebx - 1u;  // 0008728B dec ebx
    c.ebx = ~c.ebx;  // 0008728C not ebx
    c.eax = c.eax & c.ebx;  // 0008728E and eax, ebx
    W32(c.ecx + 0x50u, c.eax);  // 00087290 mov [ecx+0x50], eax
    c.eax = c.edx + c.eax * 1 + 0x3u;  // 00087293 lea eax, [edx+eax*1+0x03]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00087297 and eax, 0xFFFFFFFC
    W32(c.ecx + 0x5Cu, c.eax);  // 0008729A mov [ecx+0x5C], eax
    c.edx = R32(c.edi + 0x60u);  // 0008729D mov edx, [edi+0x60]
    c.eax = c.eax + c.edx * 4 + 0x3u;  // 000872A0 lea eax, [eax+edx*4+0x03]
    c.edx = R32(c.ecx + 0x64u);  // 000872A4 mov edx, [ecx+0x64]
    c.eax = c.eax & 0xFFFFFFFCu;  // 000872A7 and eax, 0xFFFFFFFC
    W32(c.ecx + 0x60u, c.eax);  // 000872AA mov [ecx+0x60], eax
    c.eax = c.eax + c.edx * 4 + 0x3u;  // 000872AD lea eax, [eax+edx*4+0x03]
    c.eax = c.eax & 0xFFFFFFFCu;  // 000872B1 and eax, 0xFFFFFFFC
    W32(c.ecx + 0x6Cu, c.eax);  // 000872B4 mov [ecx+0x6C], eax
    c.esi = c.eax + c.edx * 4;  // 000872B7 lea esi, [eax+edx*4]
    c.eax = 0u;  // 000872BA xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000872BE jle 0x000872D5
        do {
            c.edx = R32(c.ecx + 0x6Cu);  // 000872C0 mov edx, [ecx+0x6C]
            c.ebx = R32(c.edx + c.eax * 4);  // 000872C3 mov ebx, [edx+eax*4]
            c.edx = c.edx + c.eax * 4;  // 000872C6 lea edx, [edx+eax*4]
            c.ebx = c.ebx + c.esi;  // 000872C9 add ebx, esi
            W32(c.edx, c.ebx);  // 000872CB mov [edx], ebx
            c.edx = R32(c.ecx + 0x64u);  // 000872CD mov edx, [ecx+0x64]
            c.eax = c.eax + 1u;  // 000872D0 inc eax
            // cmp eax, edx
        } while (int32_t(c.eax) < int32_t(c.edx));  // 000872D3 jl 0x000872C0
    }
    c.edi = Pop(c);  // 000872D5 pop edi
    c.esi = Pop(c);  // 000872D6 pop esi
    c.ebx = Pop(c);  // 000872D7 pop ebx
    return Ret(c);  // 000872D8 ret
}

// NAL_IsKind5: true when the kind at +0x1c is 5
void NAL_IsKind5(X86Context& c) {
    c.edx = R32(c.ecx + 0x1Cu);  // 0008E470 mov edx, [ecx+0x1C]
    c.eax = 0u;  // 0008E473 xor eax, eax
    // cmp edx, 0x05
    SetLow8(c.eax, (c.edx == 0x5u) ? 1u : 0u);  // 0008E478 setz al
    return Ret(c);  // 0008E47B ret
}

// Mem_FindStackTop: the stack's 64 KB pages walked up while they are mapped (0x1e76c0); the bounds kept at 0x9098f0
void Mem_FindStackTop(X86Context& c) {
    Push(c, c.ecx);  // 00093A10 push ecx
    c.eax = c.esp;  // 00093A11 lea eax, [esp]
    c.eax = c.eax & 0xFFFF0000u;  // 00093A14 and eax, 0xFFFF0000
    Push(c, c.eax);  // 00093A19 push eax
    W32(0x9098F0u, c.eax);  // 00093A1A mov [0x009098F0], eax
    W32(0x9098F4u, c.eax);  // 00093A1F mov [0x009098F4], eax
    CallAt(c, 0x001E76C0, 0x00093A29);  // 00093A24 call 0x001E76C0
    // test al, 0x04
    if (int8_t(((c.eax & 0xFF) & 0x4u)) != 0) {  // 00093A2B jz 0x00093A49
        // lea ecx, [ecx]: no change
        do {
            c.eax = R32(0x9098F4u);  // 00093A30 mov eax, [0x009098F4]
            c.eax = c.eax + 0x10000u;  // 00093A35 add eax, 0x10000
            Push(c, c.eax);  // 00093A3A push eax
            W32(0x9098F4u, c.eax);  // 00093A3B mov [0x009098F4], eax
            CallAt(c, 0x001E76C0, 0x00093A45);  // 00093A40 call 0x001E76C0
            // test al, 0x04
        } while (int8_t(((c.eax & 0xFF) & 0x4u)) != 0);  // 00093A47 jnz 0x00093A30
    }
    c.ecx = Pop(c);  // 00093A49 pop ecx
    return Ret(c);  // 00093A4A ret
}

// ShaderCache_Init: the shader cache's tables allocated and filled with -1 and its list made, when not made yet
void ShaderCache_Init(X86Context& c) {
    Push(c, c.esi);  // 00094070 push esi
    c.esi = c.ecx;  // 00094071 mov esi, ecx
    // cmp dword ptr [esi], 0x00
    if (R32(c.esi) == 0x0u) {  // 00094076 jnz 0x000940FB
        Push(c, 0x0u);  // 0009407C push 0x00
        Push(c, 0x4u);  // 0009407E push 0x04
        Push(c, 0x2Cu);  // 00094080 push 0x2C
        CallAt(c, 0x00093950, 0x00094087);  // 00094082 call 0x00093950
        W32(c.esi, c.eax);  // 00094087 mov [esi], eax
        c.ecx = c.ecx | 0xFFFFFFFFu;  // 00094089 or ecx, 0xFFFFFFFF
        W32(c.eax, c.ecx);  // 0009408C mov [eax], ecx
        W32(c.eax + 0x4u, c.ecx);  // 0009408E mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ecx);  // 00094091 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 00094094 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ecx);  // 00094097 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ecx);  // 0009409A mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.ecx);  // 0009409D mov [eax+0x18], ecx
        W32(c.eax + 0x1Cu, c.ecx);  // 000940A0 mov [eax+0x1C], ecx
        CallAt(c, 0x001EFCC0, 0x000940A8);  // 000940A3 call 0x001EFCC0
        Push(c, 0x0u);  // 000940A8 push 0x00
        Push(c, 0x4u);  // 000940AA push 0x04
        Push(c, 0x6Cu);  // 000940AC push 0x6C
        W32(c.esi + 0xCu, c.eax);  // 000940AE mov [esi+0x0C], eax
        W32(c.esi + 0x8u, 0x7u);  // 000940B1 mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0x10u, 0x0u);  // 000940B8 mov dword ptr [esi+0x10], 0x00
        CallAt(c, 0x00093950, 0x000940C4);  // 000940BF call 0x00093950
        W32(c.esi + 0x4u, c.eax);  // 000940C4 mov [esi+0x04], eax
        c.esp = c.esp + 0x18u;  // 000940C7 add esp, 0x18
        c.eax = 0x2Cu;  // 000940CA mov eax, 0x2C
        // nop
        do {
            c.edx = R32(c.esi + 0x4u);  // 000940D0 mov edx, [esi+0x04]
            c.ecx = R32(c.esi);  // 000940D3 mov ecx, [esi]
            W32(c.eax + c.edx * 1 - 0x4u, c.ecx);  // 000940D5 mov [eax+edx*1-0x04], ecx
            c.edx = R32(c.esi + 0x4u);  // 000940D9 mov edx, [esi+0x04]
            c.ecx = R32(c.esi);  // 000940DC mov ecx, [esi]
            W32(c.eax + c.edx * 1, c.ecx);  // 000940DE mov [eax+edx*1], ecx
            c.edx = R32(c.esi + 0x4u);  // 000940E1 mov edx, [esi+0x04]
            c.ecx = R32(c.esi);  // 000940E4 mov ecx, [esi]
            W32(c.eax + c.edx * 1 + 0x4u, c.ecx);  // 000940E6 mov [eax+edx*1+0x04], ecx
            c.edx = R32(c.esi + 0x4u);  // 000940EA mov edx, [esi+0x04]
            c.ecx = R32(c.esi);  // 000940ED mov ecx, [esi]
            W32(c.eax + c.edx * 1 + 0x8u, c.ecx);  // 000940EF mov [eax+edx*1+0x08], ecx
            c.eax = c.eax + 0x10u;  // 000940F3 add eax, 0x10
            // cmp eax, 0x6C
        } while (int32_t(c.eax) < int32_t(0x6Cu));  // 000940F9 jl 0x000940D0
    }
    c.esi = Pop(c);  // 000940FB pop esi
    return Ret(c);  // 000940FC ret
}

// Mem_AlignedFreeCall: the argument freed (0x939b0) (ret 4)
void Mem_AlignedFreeCall(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00094140 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00094144 push eax
    CallAt(c, 0x000939B0, 0x0009414A);  // 00094145 call 0x000939B0
    c.ecx = Pop(c);  // 0009414A pop ecx
    return Ret(c, 0x4);  // 0009414B ret 0x04
}

// FX_InitSystem: the effects system set up: its lists, the effect kinds registered, the settings read and the defaults set
void FX_InitSystem(X86Context& c) {
    c.ecx = 0x909950u;  // 00094610 mov ecx, 0x909950
    W32(0x909944u, 0x0u);  // 00094615 mov dword ptr [0x00909944], 0x00
    CallAt(c, 0x00094750, 0x00094624);  // 0009461F call 0x00094750
    c.ecx = R32(0x8BB760u);  // 00094624 mov ecx, [0x008BB760]
    Push(c, 0x4u);  // 0009462A push 0x04
    W32(0x909940u, 0x0u);  // 0009462C mov dword ptr [0x00909940], 0x00
    c.eax = R32(c.ecx);  // 00094636 mov eax, [ecx]
    Push(c, 0x8u);  // 00094638 push 0x08
    CallAt(c, R32(c.eax + 0x4u), 0x0009463D);  // 0009463A call [eax+0x04]
    // test eax, eax
    if (c.eax != 0) {  // 0009463F jz 0x00094648
        c.ecx = c.eax;  // 00094641 mov ecx, eax
        CallAt(c, 0x0009D040, 0x00094648);  // 00094643 call 0x0009D040
    }
    c.ecx = R32(c.esp + 0xCu);  // 00094648 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0009464C push ecx
    CallAt(c, 0x0009D110, 0x00094652);  // 0009464D call 0x0009D110
    CallAt(c, 0x0009EED0, 0x00094657);  // 00094652 call 0x0009EED0
    CallAt(c, 0x0009ECE0, 0x0009465C);  // 00094657 call 0x0009ECE0
    CallAt(c, 0x0009EB90, 0x00094661);  // 0009465C call 0x0009EB90
    CallAt(c, 0x0009EA50, 0x00094666);  // 00094661 call 0x0009EA50
    CallAt(c, 0x0009E910, 0x0009466B);  // 00094666 call 0x0009E910
    CallAt(c, 0x0009E7D0, 0x00094670);  // 0009466B call 0x0009E7D0
    CallAt(c, 0x0009E690, 0x00094675);  // 00094670 call 0x0009E690
    CallAt(c, 0x0009E500, 0x0009467A);  // 00094675 call 0x0009E500
    CallAt(c, 0x0009CCA0, 0x0009467F);  // 0009467A call 0x0009CCA0
    CallAt(c, 0x0009E190, 0x00094684);  // 0009467F call 0x0009E190
    c.edx = R32(c.esp + 0xCu);  // 00094684 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00094688 push edx
    CallAt(c, 0x0009D5A0, 0x0009468E);  // 00094689 call 0x0009D5A0
    LoadSS(c, 0, R32(0x83F0CCu));  // 0009468E movss xmm0, dword ptr [0x0083F0CC]
    c.ecx = R32(0x909944u);  // 00094696 mov ecx, [0x00909944]
    LoadSS(c, 1, R32(0x83EBECu));  // 0009469C movss xmm1, dword ptr [0x0083EBEC]
    W32(0x909910u, c.xmm[0].u[0]);  // 000946A4 movss [0x00909910], xmm0
    W32(0x90991Cu, c.xmm[0].u[0]);  // 000946AC movss [0x0090991C], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 000946B4 movss xmm0, dword ptr [0x0083EB9C]
    W32(0x909920u, c.xmm[0].u[0]);  // 000946BC movss [0x00909920], xmm0
    LoadSS(c, 0, R32(0x7C4DACu));  // 000946C4 movss xmm0, dword ptr [0x007C4DAC]
    W32(0x909924u, c.xmm[0].u[0]);  // 000946CC movss [0x00909924], xmm0
    LoadSS(c, 0, R32(0x83ECC8u));  // 000946D4 movss xmm0, dword ptr [0x0083ECC8]
    W32(0x909928u, c.xmm[0].u[0]);  // 000946DC movss [0x00909928], xmm0
    LoadSS(c, 0, R32(0x7C4DA8u));  // 000946E4 movss xmm0, dword ptr [0x007C4DA8]
    W32(0x90992Cu, c.xmm[0].u[0]);  // 000946EC movss [0x0090992C], xmm0
    LoadSS(c, 0, R32(0x7C4DA0u));  // 000946F4 movss xmm0, dword ptr [0x007C4DA0]
    W32(0x909930u, c.xmm[0].u[0]);  // 000946FC movss [0x00909930], xmm0
    LoadSS(c, 0, R32(0x7C4DA4u));  // 00094704 movss xmm0, dword ptr [0x007C4DA4]
    c.eax = 0x1u;  // 0009470C mov eax, 0x01
    W32(0x909934u, c.xmm[0].u[0]);  // 00094711 movss [0x00909934], xmm0
    LoadSS(c, 0, R32(0x83EBB8u));  // 00094719 movss xmm0, dword ptr [0x0083EBB8]
    c.ecx = c.ecx | c.eax;  // 00094721 or ecx, eax
    c.esp = c.esp + 0x8u;  // 00094723 add esp, 0x08
    W32(0x909918u, c.xmm[1].u[0]);  // 00094726 movss [0x00909918], xmm1
    W32(0x909914u, c.xmm[0].u[0]);  // 0009472E movss [0x00909914], xmm0
    W32(0x909938u, c.eax);  // 00094736 mov [0x00909938], eax
    W32(0x909944u, c.ecx);  // 0009473B mov [0x00909944], ecx
    return Ret(c);  // 00094741 ret
}

// FxConst_CopyWords: N words copied from ecx+4 to the first argument, four at a time and the rest one by one (ret 8)
void FxConst_CopyWords(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000995D0 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 000995D4 push ebx
    Push(c, c.edi);  // 000995D5 push edi
    c.edi = R32(c.esp + 0xCu);  // 000995D6 mov edi, [esp+0x0C]
    c.ebx = 0u;  // 000995DA xor ebx, ebx
    // cmp edi, 0x04
    if (int32_t(c.edi) >= int32_t(0x4u)) {  // 000995DF jl 0x00099615
        Push(c, c.ebp);  // 000995E1 push ebp
        Push(c, c.esi);  // 000995E2 push esi
        c.esi = c.edi - 0x4u;  // 000995E3 lea esi, [edi-0x04]
        c.esi = c.esi >> 0x2u;  // 000995E6 shr esi, 0x02
        c.esi = c.esi + 1u;  // 000995E9 inc esi
        c.edx = c.ecx + 0x8u;  // 000995EA lea edx, [ecx+0x08]
        c.ebx = c.esi * 4;  // 000995ED lea ebx, [esi*4]
        do {
            c.ebp = R32(c.edx - 0x4u);  // 000995F4 mov ebp, [edx-0x04]
            W32(c.eax, c.ebp);  // 000995F7 mov [eax], ebp
            c.ebp = R32(c.edx);  // 000995F9 mov ebp, [edx]
            W32(c.eax + 0x4u, c.ebp);  // 000995FB mov [eax+0x04], ebp
            c.ebp = R32(c.edx + 0x4u);  // 000995FE mov ebp, [edx+0x04]
            W32(c.eax + 0x8u, c.ebp);  // 00099601 mov [eax+0x08], ebp
            c.ebp = R32(c.edx + 0x8u);  // 00099604 mov ebp, [edx+0x08]
            W32(c.eax + 0xCu, c.ebp);  // 00099607 mov [eax+0x0C], ebp
            c.eax = c.eax + 0x10u;  // 0009960A add eax, 0x10
            c.edx = c.edx + 0x10u;  // 0009960D add edx, 0x10
            c.esi = c.esi - 1u;  // 00099610 dec esi
        } while (c.esi != 0);  // 00099611 jnz 0x000995F4
        c.esi = Pop(c);  // 00099613 pop esi
        c.ebp = Pop(c);  // 00099614 pop ebp
    }
    // cmp ebx, edi
    if (int32_t(c.ebx) < int32_t(c.edi)) {  // 00099617 jnl 0x0009962D
        c.ecx = c.ecx + c.ebx * 4 + 0x4u;  // 00099619 lea ecx, [ecx+ebx*4+0x04]
        c.edi = c.edi - c.ebx;  // 0009961D sub edi, ebx
        // nop
        do {
            c.edx = R32(c.ecx);  // 00099620 mov edx, [ecx]
            W32(c.eax, c.edx);  // 00099622 mov [eax], edx
            c.eax = c.eax + 0x4u;  // 00099624 add eax, 0x04
            c.ecx = c.ecx + 0x4u;  // 00099627 add ecx, 0x04
            c.edi = c.edi - 1u;  // 0009962A dec edi
        } while (c.edi != 0);  // 0009962B jnz 0x00099620
    }
    c.edi = Pop(c);  // 0009962D pop edi
    c.ebx = Pop(c);  // 0009962E pop ebx
    return Ret(c, 0x8);  // 0009962F ret 0x08
}

// nglQuadBatch_Draw: the quads batched so far drawn and the batch moved on
void nglQuadBatch_Draw(X86Context& c) {
    c.eax = R32(0x909F2Cu);  // 0009D240 mov eax, [0x00909F2C]
    c.ecx = R32(c.eax * 4 + 0x909F20u);  // 0009D245 mov ecx, [eax*4+0x909F20]
    Push(c, 0x0u);  // 0009D24C push 0x00
    Push(c, 0x18u);  // 0009D24E push 0x18
    Push(c, c.ecx);  // 0009D250 push ecx
    CallAt(c, 0x00078790, 0x0009D256);  // 0009D251 call 0x00078790
    c.edx = R32(0x909F28u);  // 0009D256 mov edx, [0x00909F28]
    c.eax = R32(c.edx);  // 0009D25C mov eax, [edx]
    c.ecx = R32(0x909F38u);  // 0009D25E mov ecx, [0x00909F38]
    c.edx = c.eax + c.ecx * 2;  // 0009D264 lea edx, [eax+ecx*2]
    c.eax = R32(0x909F30u);  // 0009D267 mov eax, [0x00909F30]
    c.esp = c.esp + 0xCu;  // 0009D26C add esp, 0x0C
    c.eax = c.eax + c.eax * 2;  // 0009D26F lea eax, [eax+eax*2]
    Push(c, c.edx);  // 0009D272 push edx
    c.eax = c.eax << 0x1u;  // 0009D273 shl eax, 0x01
    Push(c, c.eax);  // 0009D275 push eax
    Push(c, 0x5u);  // 0009D276 push 0x05
    CallAt(c, 0x003E9990, 0x0009D27D);  // 0009D278 call 0x003E9990
    c.eax = R32(0x909F30u);  // 0009D27D mov eax, [0x00909F30]
    c.edx = R32(0x909F38u);  // 0009D282 mov edx, [0x00909F38]
    c.ecx = c.eax + c.eax * 2;  // 0009D288 lea ecx, [eax+eax*2]
    c.ecx = c.edx + c.ecx * 2;  // 0009D28B lea ecx, [edx+ecx*2]
    c.edx = c.eax + c.eax * 2;  // 0009D28E lea edx, [eax+eax*2]
    W32(0x909F38u, c.ecx);  // 0009D291 mov [0x00909F38], ecx
    c.ecx = R32(0x909F48u);  // 0009D297 mov ecx, [0x00909F48]
    c.ecx = c.ecx + c.eax;  // 0009D29D add ecx, eax
    c.eax = R32(0x909F3Cu);  // 0009D29F mov eax, [0x00909F3C]
    c.edx = c.edx << 0x5u;  // 0009D2A4 shl edx, 0x05
    c.eax = c.eax + c.edx;  // 0009D2A7 add eax, edx
    W32(0x909F3Cu, c.eax);  // 0009D2A9 mov [0x00909F3C], eax
    W32(0x909F48u, c.ecx);  // 0009D2AE mov [0x00909F48], ecx
    c.ecx = R32(0x909F2Cu);  // 0009D2B4 mov ecx, [0x00909F2C]
    c.eax = c.eax - R32(c.ecx * 4 + 0x909F18u);  // 0009D2BA sub eax, [ecx*4+0x909F18]
    c.ecx = c.eax;  // 0009D2C1 mov ecx, eax
    c.eax = 0x2AAAAAABu;  // 0009D2C3 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0009D2C8 imul ecx
    c.ecx = R32(0x909F40u);  // 0009D2CA mov ecx, [0x00909F40]
    c.edx = uint32_t(int32_t(c.edx) >> 0x2u);  // 0009D2D0 sar edx, 0x02
    c.eax = c.edx;  // 0009D2D3 mov eax, edx
    c.eax = c.eax >> 0x1Fu;  // 0009D2D5 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0009D2D8 add eax, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0009D2DA cdq
    c.edx = c.edx & 0x3u;  // 0009D2DB and edx, 0x03
    c.eax = c.eax + c.edx;  // 0009D2DE add eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0009D2E0 sar eax, 0x02
    // cmp eax, ecx
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 0009D2E5 jle 0x0009D2EC
        W32(0x909F40u, c.eax);  // 0009D2E7 mov [0x00909F40], eax
    }
    return Ret(c);  // 0009D2EC ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00013750) { MovieScreen_DeletingDtor(ctx); }
DECOMP_FUNC(000151F0) { std_list_IncSize_36(ctx); }
DECOMP_FUNC(00016090) { Handle_GetNameString38(ctx); }
DECOMP_FUNC(000168D0) { Handle_GetNameString28(ctx); }
DECOMP_FUNC(000169C0) { StringTable_GetString(ctx); }
DECOMP_FUNC(0001B580) { ObjList_EraseRange(ctx); }
DECOMP_FUNC(0001B5C0) { NodeList_EraseRange(ctx); }
DECOMP_FUNC(0001B620) { List_InsertThunk(ctx); }
DECOMP_FUNC(0001EC10) { TreeNode_DeletingDtor(ctx); }
DECOMP_FUNC(00022DF0) { Scr_NotifyWithString(ctx); }
DECOMP_FUNC(00023260) { Forward_000233F0(ctx); }
DECOMP_FUNC(00024260) { RumbleQueue_Create(ctx); }
DECOMP_FUNC(000242F0) { PoolObject837624_DeletingDtor(ctx); }
DECOMP_FUNC(000248F0) { RumbleList_EraseRange(ctx); }
DECOMP_FUNC(00026670) { Scr_NotifyWithEntityParam(ctx); }
DECOMP_FUNC(00026AE0) { AnimSlotPair_Clear(ctx); }
DECOMP_FUNC(00026B60) { Actor_InitState(ctx); }
DECOMP_FUNC(00026FC0) { Actor_InitTables(ctx); }
DECOMP_FUNC(00027CF0) { NotetrackPair_Init(ctx); }
DECOMP_FUNC(00027D30) { NotetrackPair_Release(ctx); }
DECOMP_FUNC(00027DC0) { AnimEntry_Copy(ctx); }
DECOMP_FUNC(00027E60) { Notetrack_Copy(ctx); }
DECOMP_FUNC(000280A0) { PtrArray_Reserve(ctx); }
DECOMP_FUNC(00028B40) { std_list_IncSize_4(ctx); }
DECOMP_FUNC(0002AFB0) { VehicleSlots_Remove(ctx); }
DECOMP_FUNC(0002B570) { VehicleSlots_FreeAll(ctx); }
DECOMP_FUNC(0002B740) { PhysPool6_Init(ctx); }
DECOMP_FUNC(0002B7F0) { PhysPool12_Init(ctx); }
DECOMP_FUNC(0002B8C0) { PhysPool5_Init(ctx); }
DECOMP_FUNC(00043FB0) { Mem_AllocPhysicalPools(ctx); }
DECOMP_FUNC(00044040) { Mem_GetPhysicalPoolEnd(ctx); }
DECOMP_FUNC(00044060) { Mem_GetPhysicalPoolStart(ctx); }
DECOMP_FUNC(000440A0) { Mem_GetDebugPoolStart(ctx); }
DECOMP_FUNC(000440C0) { Mem_GetWCPoolEnd(ctx); }
DECOMP_FUNC(000440E0) { Mem_GetWCPoolStart(ctx); }
DECOMP_FUNC(000445D0) { PtrList_AllHave24(ctx); }
DECOMP_FUNC(00044620) { SmallHeap_InitPool(ctx); }
DECOMP_FUNC(000456C0) { nglMaterialFindTextureOrDefault(ctx); }
DECOMP_FUNC(00046320) { cdSimpleInstance_InitList(ctx); }
DECOMP_FUNC(00046360) { cdSimpleInstance_FreeList(ctx); }
DECOMP_FUNC(00046D80) { nglShader_RegisterName(ctx); }
DECOMP_FUNC(000472A0) { ShaderPCUV_Init(ctx); }
DECOMP_FUNC(000485E0) { nglMaterial_ReleaseTexture(ctx); }
DECOMP_FUNC(00048920) { cdGlass_Register(ctx); }
DECOMP_FUNC(000490F0) { cdGlass_LoadTextures(ctx); }
DECOMP_FUNC(00049130) { nglMaterial_ReleaseTwoTextures(ctx); }
DECOMP_FUNC(00049B90) { cdSimpleAlpha_Register(ctx); }
DECOMP_FUNC(0004BFC0) { nglMaterial_ReleaseTexture1C(ctx); }
DECOMP_FUNC(0004C380) { cdPrelit_Register(ctx); }
DECOMP_FUNC(0004C6E0) { nglMaterial_LoadBaseAndOptional(ctx); }
DECOMP_FUNC(0004C720) { nglMaterial_ReleaseBaseAndOptional(ctx); }
DECOMP_FUNC(0004E710) { nglMaterial_LoadTexture(ctx); }
DECOMP_FUNC(0004E8A0) { cdRiver_Register(ctx); }
DECOMP_FUNC(0004E940) { cdRiver_ConstantAddress(ctx); }
DECOMP_FUNC(0004E980) { cdRiver_Init(ctx); }
DECOMP_FUNC(0004EA30) { cdOcean_GetNameThunk(ctx); }
DECOMP_FUNC(0004EAA0) { nglMaterial_LoadThreeTexturesAndOptional(ctx); }
DECOMP_FUNC(0004EB10) { nglMaterial_ReleaseThreeTexturesAndOptional(ctx); }
DECOMP_FUNC(0004F2A0) { cdOcean_Register(ctx); }
DECOMP_FUNC(00051890) { cdWorldBlend_Register(ctx); }
DECOMP_FUNC(00052700) { cdWorldBlend_Relocate(ctx); }
DECOMP_FUNC(00052730) { cdWorldBlend_LoadTextures(ctx); }
DECOMP_FUNC(00052780) { cdWorldBlend_ReleaseTextures(ctx); }
DECOMP_FUNC(000531C0) { cdWorld_Register(ctx); }
DECOMP_FUNC(00055510) { MemStream_IsPastEnd(ctx); }
DECOMP_FUNC(00063080) { nglCallback_Invoke(ctx); }
DECOMP_FUNC(00063090) { nglScene_GetSize(ctx); }
DECOMP_FUNC(000633E0) { nglCreateWhiteTexture(ctx); }
DECOMP_FUNC(00063570) { nglFindTextureAddRef(ctx); }
DECOMP_FUNC(000635A0) { nglLoadTexture(ctx); }
DECOMP_FUNC(000658F0) { nglLoadFont(ctx); }
DECOMP_FUNC(000659F0) { nglReleaseFont(ctx); }
DECOMP_FUNC(00066500) { nglInitFontManager(ctx); }
DECOMP_FUNC(00066760) { nglSkipList_InitHead(ctx); }
DECOMP_FUNC(000668D0) { nglCreateVertexBufferPhysical(ctx); }
DECOMP_FUNC(000669A0) { nglVertexBuffer_Free(ctx); }
DECOMP_FUNC(00066ED0) { nglDynamicVB_BeginFrame(ctx); }
DECOMP_FUNC(00067720) { nglReleaseMeshFile(ctx); }
DECOMP_FUNC(00068190) { nglCreateMeshFromFile(ctx); }
DECOMP_FUNC(00068230) { nglLoadMeshFile(ctx); }
DECOMP_FUNC(0006A410) { nglInitTextureHeader(ctx); }
DECOMP_FUNC(0006A520) { nglTexture_FreeHeaders(ctx); }
DECOMP_FUNC(0006A560) { nglRegisterTexture(ctx); }
DECOMP_FUNC(0006A6C0) { nglUnbindTextures(ctx); }
DECOMP_FUNC(0006AB70) { nglReleaseTextureMemory(ctx); }
DECOMP_FUNC(0006B4F0) { nglLoadDDSTexture(ctx); }
DECOMP_FUNC(00072BA0) { nglInitDepthTextureView(ctx); }
DECOMP_FUNC(00072C00) { nglCreateFogTextures(ctx); }
DECOMP_FUNC(00073340) { nglFreeFogTextures(ctx); }
DECOMP_FUNC(00075460) { nglRenderOpaqueList(ctx); }
DECOMP_FUNC(000754F0) { nglRenderTranslucentList(ctx); }
DECOMP_FUNC(000765C0) { nglSetObjectLightConstants(ctx); }
DECOMP_FUNC(00078890) { nglDrawMeshSection(ctx); }
DECOMP_FUNC(00079010) { nglDrawQuad_Forward(ctx); }
DECOMP_FUNC(0007A3A0) { nglIndexBuffer_Alloc(ctx); }
DECOMP_FUNC(0007A4C0) { nglMeshSection_FreeBuffers(ctx); }
DECOMP_FUNC(0007B970) { nglDump_PrintName(ctx); }
DECOMP_FUNC(0007BC30) { NAL_IsAnimType10302(ctx); }
DECOMP_FUNC(0007BD70) { NAL_IsAnimType10301(ctx); }
DECOMP_FUNC(0007EA50) { NAL_Packed8_DequantizeThunk(ctx); }
DECOMP_FUNC(00081EB0) { NAL_Entropy_SkipStatic6(ctx); }
DECOMP_FUNC(00087260) { NAL_GenericAnim_Layout(ctx); }
DECOMP_FUNC(0008E470) { NAL_IsKind5(ctx); }
DECOMP_FUNC(00093A10) { Mem_FindStackTop(ctx); }
DECOMP_FUNC(00094070) { ShaderCache_Init(ctx); }
DECOMP_FUNC(00094140) { Mem_AlignedFreeCall(ctx); }
DECOMP_FUNC(00094610) { FX_InitSystem(ctx); }
DECOMP_FUNC(000995D0) { FxConst_CopyWords(ctx); }
DECOMP_FUNC(0009D240) { nglQuadBatch_Draw(ctx); }
