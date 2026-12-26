// effects/param_set: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ParamList_Init (00023690)
// a parameter list (eax) set up empty (its table 0x8376c0)
void ParamList_Init(X86Context& c) {
    c.ecx = 0u;  // 00023690 xor ecx, ecx
    W32(c.eax, 0x8376C0u);  // 00023692 mov dword ptr [eax], 0x8376C0
    W32(c.eax + 0x4u, c.ecx);  // 00023698 mov [eax+0x04], ecx
    W32(c.eax + 0x224u, c.ecx);  // 0002369B mov [eax+0x224], ecx
    W32(c.eax + 0x220u, c.ecx);  // 000236A1 mov [eax+0x220], ecx
    W32(c.eax + 0x21Cu, c.ecx);  // 000236A7 mov [eax+0x21C], ecx
    W32(c.eax + 0x218u, c.ecx);  // 000236AD mov [eax+0x218], ecx
    W32(c.eax + 0x214u, c.ecx);  // 000236B3 mov [eax+0x214], ecx
    W32(c.eax + 0x210u, c.ecx);  // 000236B9 mov [eax+0x210], ecx
    W32(c.eax + 0x20Cu, c.ecx);  // 000236BF mov [eax+0x20C], ecx
    W32(c.eax + 0x208u, c.ecx);  // 000236C5 mov [eax+0x208], ecx
    W32(c.eax + 0x22Cu, c.ecx);  // 000236CB mov [eax+0x22C], ecx
    W32(c.eax + 0x228u, c.ecx);  // 000236D1 mov [eax+0x228], ecx
    W32(c.eax + 0x24Cu, c.ecx);  // 000236D7 mov [eax+0x24C], ecx
    W32(c.eax + 0x248u, c.ecx);  // 000236DD mov [eax+0x248], ecx
    W32(c.eax + 0x244u, c.ecx);  // 000236E3 mov [eax+0x244], ecx
    W32(c.eax + 0x240u, c.ecx);  // 000236E9 mov [eax+0x240], ecx
    W32(c.eax + 0x23Cu, c.ecx);  // 000236EF mov [eax+0x23C], ecx
    W32(c.eax + 0x238u, c.ecx);  // 000236F5 mov [eax+0x238], ecx
    W32(c.eax + 0x234u, c.ecx);  // 000236FB mov [eax+0x234], ecx
    W32(c.eax + 0x230u, c.ecx);  // 00023701 mov [eax+0x230], ecx
    return Ret(c);  // 00023707 ret
}

// ParamList_Add (00023710)
// a node (esi) added to a parameter list (eax) with a flag (cl): the flag kept by the node's place (+0x228) and by its
// id (+2, at +0x230), the id marked present (+0x208), its place kept by id (+0x108) and the node stored
void ParamList_Add(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00023710 push ebx
    SetLow8(c.ebx, (c.ecx & 0xFF));  // 00023711 mov bl, cl
    c.ecx = R32(c.eax + 0x4u);  // 00023713 mov ecx, [eax+0x04]
    c.edx = c.ecx;  // 00023716 mov edx, ecx
    Push(c, c.edi);  // 00023718 push edi
    c.ecx = c.ecx & 0x1Fu;  // 00023719 and ecx, 0x1F
    c.edi = 0x1u;  // 0002371C mov edi, 0x01
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00023721 sar edx, 0x05
    c.edi = c.edi << (c.ecx & 31);  // 00023724 shl edi, cl
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.eax + c.edx * 4 + 0x228u);  // 00023728 mov ecx, [eax+edx*4+0x228]
    if (ua != 0) {  // 0002372F jz 0x00023735
        c.ecx = c.ecx | c.edi;  // 00023731 or ecx, edi
        goto loc_00023739;  // 00023733 jmp 0x00023739
    }
    c.edi = ~c.edi;  // 00023735 not edi
    c.ecx = c.ecx & c.edi;  // 00023737 and ecx, edi
loc_00023739:
    W32(c.eax + c.edx * 4 + 0x228u, c.ecx);  // 00023739 mov [eax+edx*4+0x228], ecx
    c.ecx = uint32_t(R16(c.esi + 0x2u));  // 00023740 movzx ecx, word ptr [esi+0x02]
    c.edx = c.ecx;  // 00023744 mov edx, ecx
    c.ecx = c.ecx & 0x1Fu;  // 00023746 and ecx, 0x1F
    c.edi = 0x1u;  // 00023749 mov edi, 0x01
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0002374E sar edx, 0x05
    c.edi = c.edi << (c.ecx & 31);  // 00023751 shl edi, cl
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.eax + c.edx * 4 + 0x230u);  // 00023755 mov ecx, [eax+edx*4+0x230]
    if (ua != 0) {  // 0002375C jz 0x00023762
        c.ecx = c.ecx | c.edi;  // 0002375E or ecx, edi
        goto loc_00023766;  // 00023760 jmp 0x00023766
    }
    c.edi = ~c.edi;  // 00023762 not edi
    c.ecx = c.ecx & c.edi;  // 00023764 and ecx, edi
loc_00023766:
    W32(c.eax + c.edx * 4 + 0x230u, c.ecx);  // 00023766 mov [eax+edx*4+0x230], ecx
    c.ecx = uint32_t(R16(c.esi + 0x2u));  // 0002376D movzx ecx, word ptr [esi+0x02]
    c.edx = c.ecx;  // 00023771 mov edx, ecx
    c.ecx = c.ecx & 0x1Fu;  // 00023773 and ecx, 0x1F
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00023776 sar edx, 0x05
    c.ebx = R32(c.eax + c.edx * 4 + 0x208u);  // 00023779 mov ebx, [eax+edx*4+0x208]
    c.edi = 0x1u;  // 00023780 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00023785 shl edi, cl
    c.ebx = c.ebx | c.edi;  // 00023787 or ebx, edi
    W32(c.eax + c.edx * 4 + 0x208u, c.ebx);  // 00023789 mov [eax+edx*4+0x208], ebx
    c.ecx = uint32_t(R16(c.esi + 0x2u));  // 00023790 movzx ecx, word ptr [esi+0x02]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x4u)));  // 00023794 mov dl, byte ptr [eax+0x04]
    W8(c.ecx + c.eax * 1 + 0x108u, uint8_t((c.edx & 0xFF)));  // 00023797 mov byte ptr [ecx+eax*1+0x108], dl
    c.ecx = R32(c.eax + 0x4u);  // 0002379E mov ecx, [eax+0x04]
    W32(c.eax + c.ecx * 4 + 0x8u, c.esi);  // 000237A1 mov [eax+ecx*4+0x08], esi
    c.ecx = R32(c.eax + 0x4u);  // 000237A5 mov ecx, [eax+0x04]
    c.ecx = c.ecx + 1u;  // 000237A8 inc ecx
    c.edi = Pop(c);  // 000237A9 pop edi
    W32(c.eax + 0x4u, c.ecx);  // 000237AA mov [eax+0x04], ecx
    c.ebx = Pop(c);  // 000237AD pop ebx
    return Ret(c);  // 000237AE ret
}

// ParamList_Clear (000237B0)
// a parameter list (eax) emptied: its values (+8, count +4) and its 18 fields from +0x208 cleared
void ParamList_Clear(X86Context& c) {
    c.edx = R32(c.eax + 0x4u);  // 000237B0 mov edx, [eax+0x04]
    Push(c, c.esi);  // 000237B3 push esi
    c.esi = 0u;  // 000237B4 xor esi, esi
    c.ecx = 0u;  // 000237B6 xor ecx, ecx
    if (c.edx <= c.esi) goto loc_000237CE;  // 000237BA jbe 0x000237CE
    c.edx = c.eax + 0x8u;  // 000237BC lea edx, [eax+0x08]
    Push(c, c.edi);  // 000237BF push edi
loc_000237C0:
    W32(c.edx, c.esi);  // 000237C0 mov [edx], esi
    c.edi = R32(c.eax + 0x4u);  // 000237C2 mov edi, [eax+0x04]
    c.ecx = c.ecx + 1u;  // 000237C5 inc ecx
    c.edx = c.edx + 0x4u;  // 000237C6 add edx, 0x04
    if (c.ecx < c.edi) goto loc_000237C0;  // 000237CB jb 0x000237C0
    c.edi = Pop(c);  // 000237CD pop edi
loc_000237CE:
    W32(c.eax + 0x4u, c.esi);  // 000237CE mov [eax+0x04], esi
    W32(c.eax + 0x22Cu, c.esi);  // 000237D1 mov [eax+0x22C], esi
    W32(c.eax + 0x228u, c.esi);  // 000237D7 mov [eax+0x228], esi
    W32(c.eax + 0x24Cu, c.esi);  // 000237DD mov [eax+0x24C], esi
    W32(c.eax + 0x248u, c.esi);  // 000237E3 mov [eax+0x248], esi
    W32(c.eax + 0x244u, c.esi);  // 000237E9 mov [eax+0x244], esi
    W32(c.eax + 0x240u, c.esi);  // 000237EF mov [eax+0x240], esi
    W32(c.eax + 0x23Cu, c.esi);  // 000237F5 mov [eax+0x23C], esi
    W32(c.eax + 0x238u, c.esi);  // 000237FB mov [eax+0x238], esi
    W32(c.eax + 0x234u, c.esi);  // 00023801 mov [eax+0x234], esi
    W32(c.eax + 0x230u, c.esi);  // 00023807 mov [eax+0x230], esi
    W32(c.eax + 0x224u, c.esi);  // 0002380D mov [eax+0x224], esi
    W32(c.eax + 0x220u, c.esi);  // 00023813 mov [eax+0x220], esi
    W32(c.eax + 0x21Cu, c.esi);  // 00023819 mov [eax+0x21C], esi
    W32(c.eax + 0x218u, c.esi);  // 0002381F mov [eax+0x218], esi
    W32(c.eax + 0x214u, c.esi);  // 00023825 mov [eax+0x214], esi
    W32(c.eax + 0x210u, c.esi);  // 0002382B mov [eax+0x210], esi
    W32(c.eax + 0x20Cu, c.esi);  // 00023831 mov [eax+0x20C], esi
    W32(c.eax + 0x208u, c.esi);  // 00023837 mov [eax+0x208], esi
    c.esi = Pop(c);  // 0002383D pop esi
    return Ret(c);  // 0002383E ret
}

// ParamSet_AddFxOverrides (00023B20)
// an effect's parameter overrides (eax: a mask +0, the flags +0xc, the values from +0x18) added to a set (edi): each
// parameter whose mask bit is set, as a string (ParamSet_AddString) or a value (ParamSet_AddValue) with the same bit
// of the flags. eax as the code leaves it
void ParamSet_AddFxOverrides(X86Context& c) {
    Push(c, c.esi);  // 00023B20 push esi
    c.esi = c.eax;  // 00023B21 mov esi, eax
    c.eax = R32(c.esi);  // 00023B23 mov eax, [esi]
    c.eax = c.eax >> 7u;  // 00023B25 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023B2A jz 0x00023B46
        c.ecx = R32(c.esi + 0xCu);  // 00023B2C mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 7u;  // 00023B2F shr ecx, 0x07
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023B32 and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023B38 push ecx
        c.edx = c.esi + 0x18u;  // 00023B39 lea edx, [esi+0x18]
        Push(c, c.edx);  // 00023B3C push edx
        Push(c, 0x7u);  // 00023B3D push 0x07
        c.edx = c.edi;  // 00023B3F mov edx, edi
        CallAt(c, 0x00024630, 0x00023B46);  // 00023B41 call 0x00024630
    }
    c.eax = R32(c.esi);  // 00023B46 mov eax, [esi]
    c.eax = c.eax >> 4u;  // 00023B48 shr eax, 0x04
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023B4D jz 0x00023B6C
        c.ecx = R32(c.esi + 0xCu);  // 00023B4F mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 4u;  // 00023B52 shr ecx, 0x04
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023B55 and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023B5B push ecx
        c.edx = c.esi + 0x98u;  // 00023B5C lea edx, [esi+0x98]
        Push(c, c.edx);  // 00023B62 push edx
        Push(c, 0x4u);  // 00023B63 push 0x04
        c.edx = c.edi;  // 00023B65 mov edx, edi
        CallAt(c, 0x00024730, 0x00023B6C);  // 00023B67 call 0x00024730
    }
    c.eax = R32(c.esi);  // 00023B6C mov eax, [esi]
    c.eax = c.eax >> 5u;  // 00023B6E shr eax, 0x05
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023B73 jz 0x00023B92
        c.ecx = R32(c.esi + 0xCu);  // 00023B75 mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 5u;  // 00023B78 shr ecx, 0x05
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023B7B and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023B81 push ecx
        c.edx = c.esi + 0x9Cu;  // 00023B82 lea edx, [esi+0x9C]
        Push(c, c.edx);  // 00023B88 push edx
        Push(c, 0x5u);  // 00023B89 push 0x05
        c.edx = c.edi;  // 00023B8B mov edx, edi
        CallAt(c, 0x00024730, 0x00023B92);  // 00023B8D call 0x00024730
    }
    c.eax = R32(c.esi);  // 00023B92 mov eax, [esi]
    c.eax = c.eax >> 11u;  // 00023B94 shr eax, 0x0B
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023B99 jz 0x00023BB8
        c.ecx = R32(c.esi + 0xCu);  // 00023B9B mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 11u;  // 00023B9E shr ecx, 0x0B
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023BA1 and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023BA7 push ecx
        c.edx = c.esi + 0xA0u;  // 00023BA8 lea edx, [esi+0xA0]
        Push(c, c.edx);  // 00023BAE push edx
        Push(c, 0xBu);  // 00023BAF push 0x0B
        c.edx = c.edi;  // 00023BB1 mov edx, edi
        CallAt(c, 0x00024730, 0x00023BB8);  // 00023BB3 call 0x00024730
    }
    c.eax = R32(c.esi);  // 00023BB8 mov eax, [esi]
    c.eax = c.eax >> 2u;  // 00023BBA shr eax, 0x02
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023BBF jz 0x00023BDE
        c.ecx = R32(c.esi + 0xCu);  // 00023BC1 mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 2u;  // 00023BC4 shr ecx, 0x02
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023BC7 and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023BCD push ecx
        c.edx = c.esi + 0xA4u;  // 00023BCE lea edx, [esi+0xA4]
        Push(c, c.edx);  // 00023BD4 push edx
        Push(c, 0x2u);  // 00023BD5 push 0x02
        c.edx = c.edi;  // 00023BD7 mov edx, edi
        CallAt(c, 0x00024730, 0x00023BDE);  // 00023BD9 call 0x00024730
    }
    c.eax = R32(c.esi);  // 00023BDE mov eax, [esi]
    c.eax = c.eax >> 8u;  // 00023BE0 shr eax, 0x08
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023BE5 jz 0x00023C04
        c.ecx = R32(c.esi + 0xCu);  // 00023BE7 mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 8u;  // 00023BEA shr ecx, 0x08
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023BED and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023BF3 push ecx
        c.edx = c.esi + 0xA8u;  // 00023BF4 lea edx, [esi+0xA8]
        Push(c, c.edx);  // 00023BFA push edx
        Push(c, 0x8u);  // 00023BFB push 0x08
        c.edx = c.edi;  // 00023BFD mov edx, edi
        CallAt(c, 0x00024630, 0x00023C04);  // 00023BFF call 0x00024630
    }
    c.eax = R32(c.esi);  // 00023C04 mov eax, [esi]
    c.eax = c.eax >> 9u;  // 00023C06 shr eax, 0x09
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023C0B jz 0x00023C2A
        c.ecx = R32(c.esi + 0xCu);  // 00023C0D mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 9u;  // 00023C10 shr ecx, 0x09
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023C13 and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023C19 push ecx
        c.edx = c.esi + 0x128u;  // 00023C1A lea edx, [esi+0x128]
        Push(c, c.edx);  // 00023C20 push edx
        Push(c, 0x9u);  // 00023C21 push 0x09
        c.edx = c.edi;  // 00023C23 mov edx, edi
        CallAt(c, 0x00024730, 0x00023C2A);  // 00023C25 call 0x00024730
    }
    c.eax = R32(c.esi);  // 00023C2A mov eax, [esi]
    c.eax = c.eax >> 10u;  // 00023C2C shr eax, 0x0A
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023C31 jz 0x00023C50
        c.ecx = R32(c.esi + 0xCu);  // 00023C33 mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 10u;  // 00023C36 shr ecx, 0x0A
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023C39 and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023C3F push ecx
        c.edx = c.esi + 0x12Cu;  // 00023C40 lea edx, [esi+0x12C]
        Push(c, c.edx);  // 00023C46 push edx
        Push(c, 0xAu);  // 00023C47 push 0x0A
        c.edx = c.edi;  // 00023C49 mov edx, edi
        CallAt(c, 0x00024730, 0x00023C50);  // 00023C4B call 0x00024730
    }
    c.eax = R32(c.esi);  // 00023C50 mov eax, [esi]
    c.eax = c.eax >> 1u;  // 00023C52 shr eax, 0x01
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023C56 jz 0x00023C74
        c.ecx = R32(c.esi + 0xCu);  // 00023C58 mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 1u;  // 00023C5B shr ecx, 0x01
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023C5D and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023C63 push ecx
        c.edx = c.esi + 0x130u;  // 00023C64 lea edx, [esi+0x130]
        Push(c, c.edx);  // 00023C6A push edx
        Push(c, 0x1u);  // 00023C6B push 0x01
        c.edx = c.edi;  // 00023C6D mov edx, edi
        CallAt(c, 0x00024730, 0x00023C74);  // 00023C6F call 0x00024730
    }
    c.eax = R32(c.esi);  // 00023C74 mov eax, [esi]
    c.eax = c.eax >> 6u;  // 00023C76 shr eax, 0x06
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00023C7B jz 0x00023C9A
        c.ecx = R32(c.esi + 0xCu);  // 00023C7D mov ecx, [esi+0x0C]
        c.ecx = c.ecx >> 6u;  // 00023C80 shr ecx, 0x06
        c.ecx = c.ecx & 0xFFFFFF01u;  // 00023C83 and ecx, 0xFFFFFF01
        Push(c, c.ecx);  // 00023C89 push ecx
        c.edx = c.esi + 0x134u;  // 00023C8A lea edx, [esi+0x134]
        Push(c, c.edx);  // 00023C90 push edx
        Push(c, 0x6u);  // 00023C91 push 0x06
        c.edx = c.edi;  // 00023C93 mov edx, edi
        CallAt(c, 0x00024630, 0x00023C9A);  // 00023C95 call 0x00024630
    }
    if ((uint32_t(R8(c.esi)) & 0x1u) != 0) {  // 00023C9D jz 0x00023CBA
        c.eax = 0u;  // 00023C9F xor eax, eax
        SetLow8(c.eax, uint32_t(R8(c.esi + 0xCu)));  // 00023CA1 mov al, byte ptr [esi+0x0C]
        c.ecx = c.esi + 0x1B4u;  // 00023CA4 lea ecx, [esi+0x1B4]
        c.edx = c.edi;  // 00023CAA mov edx, edi
        c.eax = c.eax & 0xFFFFFF01u;  // 00023CAC and eax, 0xFFFFFF01
        Push(c, c.eax);  // 00023CB1 push eax
        Push(c, c.ecx);  // 00023CB2 push ecx
        Push(c, 0x0u);  // 00023CB3 push 0x00
        CallAt(c, 0x00024730, 0x00023CBA);  // 00023CB5 call 0x00024730
    }
    c.edx = R32(c.esi);  // 00023CBA mov edx, [esi]
    c.edx = c.edx >> 3u;  // 00023CBC shr edx, 0x03
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00023CC2 jz 0x00023CE0
        c.eax = R32(c.esi + 0xCu);  // 00023CC4 mov eax, [esi+0x0C]
        c.eax = c.eax >> 3u;  // 00023CC7 shr eax, 0x03
        c.eax = c.eax & 0xFFFFFF01u;  // 00023CCA and eax, 0xFFFFFF01
        Push(c, c.eax);  // 00023CCF push eax
        c.esi = c.esi + 0x1B8u;  // 00023CD0 add esi, 0x1B8
        Push(c, c.esi);  // 00023CD6 push esi
        Push(c, 0x3u);  // 00023CD7 push 0x03
        c.edx = c.edi;  // 00023CD9 mov edx, edi
        CallAt(c, 0x00024730, 0x00023CE0);  // 00023CDB call 0x00024730
    }
    c.esi = Pop(c);  // 00023CE0 pop esi
    return Ret(c);  // 00023CE1 ret
}

// ParamSet_AddString (00024630)
// a string parameter (0x80 bytes) added to a set (edx)
void ParamSet_AddString(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x258u)));  // 00024630 mov al, byte ptr [edx+0x258]
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 00024638 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00024639 mov ebp, [esp+0x08]
    if (ua != 0) goto loc_0002471E;  // 0002463D jnz 0x0002471E
    c.eax = R32(c.edx + 0x4u);  // 00024643 mov eax, [edx+0x04]
    Push(c, c.ebx);  // 00024646 push ebx
    Push(c, c.esi);  // 00024647 push esi
    c.esi = uint32_t(R16(c.eax + 0x1Eu));  // 00024648 movzx esi, word ptr [eax+0x1E]
    c.ecx = 0u;  // 0002464C xor ecx, ecx
    ua = c.esi;
    Push(c, c.edi);  // 00024650 push edi
    c.edi = R32(c.eax + 0x30u);  // 00024651 mov edi, [eax+0x30]
    if (int32_t(ua) == 0) goto loc_00024677;  // 00024654 jbe 0x00024677
    c.eax = R32(c.eax + 0x20u);  // 00024656 mov eax, [eax+0x20]
    // 00024659 lea esp, [esp] (filler)
loc_00024660:
    c.ebx = R32(c.eax);  // 00024660 mov ebx, [eax]
    if (uint32_t(R16(c.ebx)) != (c.ebp & 0xFFFF)) {  // 00024665 jz 0x00024671
        c.ecx = c.ecx + 1u;  // 00024667 inc ecx
        c.eax = c.eax + 0x4u;  // 00024668 add eax, 0x04
        if (c.ecx < c.esi) goto loc_00024660;  // 0002466D jb 0x00024660
        goto loc_00024677;  // 0002466F jmp 0x00024677
    }
    if ((c.ecx & 0xFFFF) != 0xFFFFu) goto loc_00024691;  // 00024675 jnz 0x00024691
loc_00024677:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00024677 mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) != 0) goto loc_0002471B;  // 0002467D jnz 0x0002471B
    c.edi = Pop(c);  // 00024683 pop edi
    c.esi = Pop(c);  // 00024684 pop esi
    c.ebx = Pop(c);  // 00024685 pop ebx
    W8(c.edx + 0x258u, uint8_t(0x1u));  // 00024686 mov byte ptr [edx+0x258], 0x01
    c.ebp = Pop(c);  // 0002468D pop ebp
    return Ret(c, 0xC);  // 0002468E ret 0x0C
loc_00024691:
    c.eax = R32(c.edx + 0x45Cu);  // 00024691 mov eax, [edx+0x45C]
    c.ecx = c.eax + c.edx * 1 + 0x1u;  // 00024697 lea ecx, [eax+edx*1+0x01]
    if (((c.ecx & 0xFF) & 0x3u) == 0) goto loc_000246B4;  // 0002469E jz 0x000246B4
    c.esi = c.eax;  // 000246A0 mov esi, eax
loc_000246A2:
    c.esi = c.esi + 1u;  // 000246A2 inc esi
    c.eax = c.esi;  // 000246A3 mov eax, esi
    c.ecx = c.eax + c.edx * 1 + 0x1u;  // 000246A5 lea ecx, [eax+edx*1+0x01]
    if (((c.ecx & 0xFF) & 0x3u) != 0) goto loc_000246A2;  // 000246AC jnz 0x000246A2
    W32(c.edx + 0x45Cu, c.esi);  // 000246AE mov [edx+0x45C], esi
loc_000246B4:
    c.ecx = R32(c.edx + 0x45Cu);  // 000246B4 mov ecx, [edx+0x45C]
    c.eax = c.ecx + c.edx * 1 + 0x259u;  // 000246BA lea eax, [ecx+edx*1+0x259]
    c.ecx = c.ecx + 0x84u;  // 000246C1 add ecx, 0x84
    ua = c.eax;
    W32(c.edx + 0x45Cu, c.ecx);  // 000246C9 mov [edx+0x45C], ecx
    if (ua != 0) {  // 000246CF jz 0x0002470D
        c.ecx = R32(c.edi + 0x8u);  // 000246D1 mov ecx, [edi+0x08]
        c.edi = R32(c.edi + 0x4u);  // 000246D4 mov edi, [edi+0x04]
        c.esi = (c.ebp & 0xFFFF);  // 000246D7 movzx esi, bp
        c.ecx = uint32_t(R8(c.ecx + c.esi * 1));  // 000246DA movzx ecx, byte ptr [ecx+esi*1]
        SetLow8(c.ebx, uint32_t(R8(c.esi + c.edi * 1)));  // 000246DE mov bl, byte ptr [esi+edi*1]
        c.esi = R32(c.esp + 0x18u);  // 000246E1 mov esi, [esp+0x18]
        W8(c.eax + 0x1u, uint8_t((c.ecx & 0xFF)));  // 000246E5 mov byte ptr [eax+0x01], cl
        c.edi = c.eax + 0x4u;  // 000246E8 lea edi, [eax+0x04]
        W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 000246EB mov byte ptr [eax], bl
        W16(c.eax + 0x2u, uint16_t((c.ebp & 0xFFFF)));  // 000246ED mov word ptr [eax+0x02], bp
        c.ecx = 0x20u;  // 000246F1 mov ecx, 0x20
        x86_rep_movs(c, kernel::g_base, 4);  // 000246F6 rep movsd
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 000246F8 mov cl, byte ptr [esp+0x1C]
        c.esi = c.eax;  // 000246FC mov esi, eax
        c.eax = c.edx + 0x8u;  // 000246FE lea eax, [edx+0x08]
        CallAt(c, 0x00023710, 0x00024706);  // 00024701 call 0x00023710
        c.edi = Pop(c);  // 00024706 pop edi
        c.esi = Pop(c);  // 00024707 pop esi
        c.ebx = Pop(c);  // 00024708 pop ebx
        c.ebp = Pop(c);  // 00024709 pop ebp
        return Ret(c, 0xC);  // 0002470A ret 0x0C
    }
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 0002470D mov cl, byte ptr [esp+0x1C]
    c.esi = 0u;  // 00024711 xor esi, esi
    c.eax = c.edx + 0x8u;  // 00024713 lea eax, [edx+0x08]
    CallAt(c, 0x00023710, 0x0002471B);  // 00024716 call 0x00023710
loc_0002471B:
    c.edi = Pop(c);  // 0002471B pop edi
    c.esi = Pop(c);  // 0002471C pop esi
    c.ebx = Pop(c);  // 0002471D pop ebx
loc_0002471E:
    c.ebp = Pop(c);  // 0002471E pop ebp
    return Ret(c, 0xC);  // 0002471F ret 0x0C
}

// ParamSet_AddValue (00024730)
// a value parameter (a dword) added to a set (edx)
void ParamSet_AddValue(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x258u)));  // 00024730 mov al, byte ptr [edx+0x258]
    if ((c.eax & 0xFF) != 0) goto loc_0002481A;  // 00024738 jnz 0x0002481A
    c.eax = R32(c.edx + 0x4u);  // 0002473E mov eax, [edx+0x04]
    Push(c, c.ebx);  // 00024741 push ebx
    Push(c, c.ebp);  // 00024742 push ebp
    c.ebp = R32(c.eax + 0x30u);  // 00024743 mov ebp, [eax+0x30]
    Push(c, c.esi);  // 00024746 push esi
    Push(c, c.edi);  // 00024747 push edi
    c.edi = uint32_t(R16(c.eax + 0x1Eu));  // 00024748 movzx edi, word ptr [eax+0x1E]
    c.esi = 0u;  // 0002474C xor esi, esi
    if (int32_t(c.edi) == 0) goto loc_00024770;  // 00024750 jbe 0x00024770
    c.eax = R32(c.eax + 0x20u);  // 00024752 mov eax, [eax+0x20]
loc_00024755:
    c.ecx = R32(c.eax);  // 00024755 mov ecx, [eax]
    c.ebx = R32(c.esp + 0x14u);  // 00024757 mov ebx, [esp+0x14]
    if (uint32_t(R16(c.ecx)) != (c.ebx & 0xFFFF)) {  // 0002475E jz 0x0002476A
        c.esi = c.esi + 1u;  // 00024760 inc esi
        c.eax = c.eax + 0x4u;  // 00024761 add eax, 0x04
        if (c.esi < c.edi) goto loc_00024755;  // 00024766 jb 0x00024755
        goto loc_00024770;  // 00024768 jmp 0x00024770
    }
    if ((c.esi & 0xFFFF) != 0xFFFFu) goto loc_0002478A;  // 0002476E jnz 0x0002478A
loc_00024770:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00024770 mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) != 0) goto loc_00024816;  // 00024776 jnz 0x00024816
    c.edi = Pop(c);  // 0002477C pop edi
    c.esi = Pop(c);  // 0002477D pop esi
    c.ebp = Pop(c);  // 0002477E pop ebp
    W8(c.edx + 0x258u, uint8_t(0x1u));  // 0002477F mov byte ptr [edx+0x258], 0x01
    c.ebx = Pop(c);  // 00024786 pop ebx
    return Ret(c, 0xC);  // 00024787 ret 0x0C
loc_0002478A:
    c.eax = R32(c.edx + 0x45Cu);  // 0002478A mov eax, [edx+0x45C]
    c.ecx = c.eax + c.edx * 1 + 0x1u;  // 00024790 lea ecx, [eax+edx*1+0x01]
    if (((c.ecx & 0xFF) & 0x3u) == 0) goto loc_000247B2;  // 00024797 jz 0x000247B2
    c.esi = c.eax;  // 00024799 mov esi, eax
    goto loc_000247A0;  // 0002479B jmp 0x000247A0
loc_000247A0:
    c.esi = c.esi + 1u;  // 000247A0 inc esi
    c.eax = c.esi;  // 000247A1 mov eax, esi
    c.ecx = c.eax + c.edx * 1 + 0x1u;  // 000247A3 lea ecx, [eax+edx*1+0x01]
    if (((c.ecx & 0xFF) & 0x3u) != 0) goto loc_000247A0;  // 000247AA jnz 0x000247A0
    W32(c.edx + 0x45Cu, c.esi);  // 000247AC mov [edx+0x45C], esi
loc_000247B2:
    c.ecx = R32(c.edx + 0x45Cu);  // 000247B2 mov ecx, [edx+0x45C]
    c.eax = c.ecx + c.edx * 1 + 0x259u;  // 000247B8 lea eax, [ecx+edx*1+0x259]
    c.ecx = c.ecx + 0x8u;  // 000247BF add ecx, 0x08
    ua = c.eax;
    W32(c.edx + 0x45Cu, c.ecx);  // 000247C4 mov [edx+0x45C], ecx
    if (ua != 0) {  // 000247CA jz 0x00024808
        c.ecx = R32(c.ebp + 0x8u);  // 000247CC mov ecx, [ebp+0x08]
        c.esi = (c.ebx & 0xFFFF);  // 000247CF movzx esi, bx
        c.ebx = uint32_t(R8(c.ecx + c.esi * 1));  // 000247D2 movzx ebx, byte ptr [ecx+esi*1]
        c.ecx = R32(c.ebp + 0x4u);  // 000247D6 mov ecx, [ebp+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.esi + c.ecx * 1)));  // 000247D9 mov cl, byte ptr [esi+ecx*1]
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 000247DC mov byte ptr [eax], cl
        SetLow16(c.ecx, uint32_t(R16(c.esp + 0x14u)));  // 000247DE mov cx, word ptr [esp+0x14]
        W16(c.eax + 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 000247E3 mov word ptr [eax+0x02], cx
        c.ecx = R32(c.esp + 0x18u);  // 000247E7 mov ecx, [esp+0x18]
        W8(c.eax + 0x1u, uint8_t((c.ebx & 0xFF)));  // 000247EB mov byte ptr [eax+0x01], bl
        c.ecx = R32(c.ecx);  // 000247EE mov ecx, [ecx]
        W32(c.eax + 0x4u, c.ecx);  // 000247F0 mov [eax+0x04], ecx
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 000247F3 mov cl, byte ptr [esp+0x1C]
        c.esi = c.eax;  // 000247F7 mov esi, eax
        c.eax = c.edx + 0x8u;  // 000247F9 lea eax, [edx+0x08]
        CallAt(c, 0x00023710, 0x00024801);  // 000247FC call 0x00023710
        c.edi = Pop(c);  // 00024801 pop edi
        c.esi = Pop(c);  // 00024802 pop esi
        c.ebp = Pop(c);  // 00024803 pop ebp
        c.ebx = Pop(c);  // 00024804 pop ebx
        return Ret(c, 0xC);  // 00024805 ret 0x0C
    }
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 00024808 mov cl, byte ptr [esp+0x1C]
    c.esi = 0u;  // 0002480C xor esi, esi
    c.eax = c.edx + 0x8u;  // 0002480E lea eax, [edx+0x08]
    CallAt(c, 0x00023710, 0x00024816);  // 00024811 call 0x00023710
loc_00024816:
    c.edi = Pop(c);  // 00024816 pop edi
    c.esi = Pop(c);  // 00024817 pop esi
    c.ebp = Pop(c);  // 00024818 pop ebp
    c.ebx = Pop(c);  // 00024819 pop ebx
loc_0002481A:
    return Ret(c, 0xC);  // 0002481A ret 0x0C
}

// ParamChoice_GetValue (00024940)
// a parameter choice (edi: its values +0, its parameter list +4) for the parameter named by the word in bx: the
// list's entry (+0x20, count word +0x1e) with that name, and the value the choice picks in it (+8 of the entry,
// the choice's word for it); 0 when the name or the choice is missing
void ParamChoice_GetValue(X86Context& c) {
    Push(c, c.ebp);  // 00024940 push ebp
    Push(c, c.esi);  // 00024941 push esi
    c.esi = R32(c.edi + 0x4u);  // 00024942 mov esi, [edi+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 00024945 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 00024949 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_00024962;  // 0002494D jbe 0x00024962
    c.edx = R32(c.esi + 0x20u);  // 0002494F mov edx, [esi+0x20]
loc_00024952:
    c.ebp = R32(c.edx);  // 00024952 mov ebp, [edx]
    if (uint32_t(R16(c.ebp)) == (c.ebx & 0xFFFF)) goto loc_00024965;  // 00024958 jz 0x00024965
    c.eax = c.eax + 1u;  // 0002495A inc eax
    c.edx = c.edx + 0x4u;  // 0002495B add edx, 0x04
    if (c.eax < c.ecx) goto loc_00024952;  // 00024960 jb 0x00024952
loc_00024962:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00024962 or eax, 0xFFFFFFFF
loc_00024965:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00024965 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0002498D;  // 0002496B jz 0x0002498D
    c.ecx = R32(c.edi);  // 0002496D mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0002496F movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0002498D;  // 00024976 jz 0x0002498D
    c.edx = (c.eax & 0xFFFF);  // 00024978 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 0002497B mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 0002497E mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 00024981 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 00024984 mov ecx, [edx+0x08]
    c.esi = Pop(c);  // 00024987 pop esi
    c.eax = c.ecx + c.eax * 4;  // 00024988 lea eax, [ecx+eax*4]
    c.ebp = Pop(c);  // 0002498B pop ebp
    return Ret(c);  // 0002498C ret
loc_0002498D:
    c.esi = Pop(c);  // 0002498D pop esi
    c.eax = 0u;  // 0002498E xor eax, eax
    c.ebp = Pop(c);  // 00024990 pop ebp
    return Ret(c);  // 00024991 ret
}

// Z_Free (000428D0)
// Z_Free: a block freed into the level heap that holds it (0x008ff4a8), else the heap whose region holds it (made
// current for the free), else the current heap when its region holds it; nothing for a null block
void Z_Free(X86Context& c) {
    Push(c, c.esi);  // 000428D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000428D1 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_0004294C;  // 000428D7 jz 0x0004294C
    c.eax = R32(0x8FF5A8u);  // 000428D9 mov eax, [0x008FF5A8]
    Push(c, c.edi);  // 000428DE push edi
    c.edi = 0u;  // 000428DF xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00042904;  // 000428E3 jle 0x00042904
loc_000428E5:
    c.eax = R32(c.edi * 4 + 0x8FF4A8u);  // 000428E5 mov eax, [edi*4+0x8FF4A8]
    Push(c, c.esi);  // 000428EC push esi
    Push(c, c.eax);  // 000428ED push eax
    CallAt(c, 0x00042870, 0x000428F3);  // 000428EE call 0x00042870
    c.esp = c.esp + 0x8u;  // 000428F3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0004294B;  // 000428F8 jnz 0x0004294B
    c.eax = R32(0x8FF5A8u);  // 000428FA mov eax, [0x008FF5A8]
    c.edi = c.edi + 1u;  // 000428FF inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_000428E5;  // 00042902 jl 0x000428E5
loc_00042904:
    c.ecx = 0u;  // 00042904 xor ecx, ecx
    c.eax = 0x8FFAACu;  // 00042906 mov eax, 0x8FFAAC
    goto loc_00042910;  // 0004290B jmp 0x00042910
loc_00042910:
    c.edx = R32(c.eax + 0x10u);  // 00042910 mov edx, [eax+0x10]
    if (c.edx == 0) goto loc_00042920;  // 00042915 jz 0x00042920
    if (c.esi < R32(c.eax)) goto loc_00042920;  // 00042919 jb 0x00042920
    if (c.esi < R32(c.eax + 0x4u)) goto loc_0004294E;  // 0004291E jb 0x0004294E
loc_00042920:
    c.eax = c.eax + 0x494u;  // 00042920 add eax, 0x494
    c.ecx = c.ecx + 1u;  // 00042925 inc ecx
    if (int32_t(c.eax) < int32_t(0x901F4Cu)) goto loc_00042910;  // 0004292B jl 0x00042910
    c.eax = R32(0x901AE8u);  // 0004292D mov eax, [0x00901AE8]
    if (c.esi < R32(c.eax + 0x474u)) goto loc_0004294B;  // 00042938 jb 0x0004294B
    if (c.esi >= R32(c.eax + 0x478u)) goto loc_0004294B;  // 00042940 jnb 0x0004294B
    Push(c, c.esi);  // 00042942 push esi
    CallAt(c, 0x00042680, 0x00042948);  // 00042943 call 0x00042680
    c.esp = c.esp + 0x4u;  // 00042948 add esp, 0x04
loc_0004294B:
    c.edi = Pop(c);  // 0004294B pop edi
loc_0004294C:
    c.esi = Pop(c);  // 0004294C pop esi
    return Ret(c);  // 0004294D ret
loc_0004294E:
    c.edi = R32(0x901AE8u);  // 0004294E mov edi, [0x00901AE8]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x494u));  // 00042954 imul ecx, ecx, 0x494
    c.ecx = c.ecx + 0x8FF638u;  // 0004295A add ecx, 0x8FF638
    Push(c, c.esi);  // 00042960 push esi
    W32(0x901AE8u, c.ecx);  // 00042961 mov [0x00901AE8], ecx
    CallAt(c, 0x00042680, 0x0004296C);  // 00042967 call 0x00042680
    c.esp = c.esp + 0x4u;  // 0004296C add esp, 0x04
    W32(0x901AE8u, c.edi);  // 0004296F mov [0x00901AE8], edi
    c.edi = Pop(c);  // 00042975 pop edi
    c.esi = Pop(c);  // 00042976 pop esi
    return Ret(c);  // 00042977 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00023690) { decomp::exact::ParamList_Init(ctx); }
DECOMP_FUNC(00023710) { decomp::exact::ParamList_Add(ctx); }
DECOMP_FUNC(000237B0) { decomp::exact::ParamList_Clear(ctx); }
DECOMP_FUNC(00023B20) { decomp::exact::ParamSet_AddFxOverrides(ctx); }
DECOMP_FUNC(00024630) { decomp::exact::ParamSet_AddString(ctx); }
DECOMP_FUNC(00024730) { decomp::exact::ParamSet_AddValue(ctx); }
DECOMP_FUNC(00024940) { decomp::exact::ParamChoice_GetValue(ctx); }
DECOMP_FUNC(000428D0) { decomp::exact::Z_Free(ctx); }
