// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// UIScreenMgr_Update (00313CE0)
// a screen manager's frame: the active screen's update (vtable +0x30, the argument passed on), then the manager's
// own (+0x14); the in-game screens' update is the same code
void UIScreenMgr_Update(X86Context& c) {
    Push(c, c.esi);  // 00313CE0 push esi
    c.esi = c.ecx;  // 00313CE1 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00313CE3 mov eax, [esi+0x0C]
    if (int32_t(c.eax) < 0) goto loc_00313D04;  // 00313CE8 jl 0x00313D04
    c.ecx = R32(c.esi + 0x4u);  // 00313CEA mov ecx, [esi+0x04]
    if (R32(c.ecx + c.eax * 4) == 0x0u) goto loc_00313D04;  // 00313CF1 jz 0x00313D04
    c.edx = c.eax;  // 00313CF3 mov edx, eax
    c.eax = c.ecx;  // 00313CF5 mov eax, ecx
    c.ecx = R32(c.eax + c.edx * 4);  // 00313CF7 mov ecx, [eax+edx*4]
    c.eax = R32(c.esp + 0x8u);  // 00313CFA mov eax, [esp+0x08]
    c.edx = R32(c.ecx);  // 00313CFE mov edx, [ecx]
    Push(c, c.eax);  // 00313D00 push eax
    CallAt(c, R32(c.edx + 0x30u), 0x00313D04);  // 00313D01 call [edx+0x30]
loc_00313D04:
    c.edx = R32(c.esi);  // 00313D04 mov edx, [esi]
    c.ecx = c.esi;  // 00313D06 mov ecx, esi
    CallAt(c, R32(c.edx + 0x14u), 0x00313D0B);  // 00313D08 call [edx+0x14]
    c.esi = Pop(c);  // 00313D0B pop esi
    return Ret(c, 0x4);  // 00313D0C ret 0x04
}

// UIGridMenu_Move (003148B0)
// a grid menu's move: the neighbour (a short at off of the selected item: +8 up, +0xa down, +0xc left, +0xe right),
// then, unless flag 3 of +0x2a is set, past every item whose vtable +0x24 says so (hidden) along the same direction
// until back at the selection (+0x22, then nothing done); a neighbour found is selected with sound (vtable +0x88,
// (index, 1)). eax the select's, else the selection or the flag byte shifted as the game's code leaves them
void UIGridMenu_Move(X86Context& c) {
    Push(c, c.esi);  // 003148B0 push esi
    Push(c, c.edi);  // 003148B1 push edi
    c.edi = c.ecx;  // 003148B2 mov edi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003148B4 movsx eax, word ptr [edi+0x22]
    c.ecx = R32(c.edi + 0x4u);  // 003148B8 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 003148BB mov edx, [ecx+eax*4]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0xEu)))));  // 003148BE movsx esi, word ptr [edx+0x0E]
    c.eax = 0u;  // 003148C2 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Au)));  // 003148C4 mov al, byte ptr [edi+0x2A]
    c.eax = c.eax >> 3u;  // 003148C7 shr eax, 0x03
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_003148FF;  // 003148CC jnz 0x003148FF
    if (int32_t(c.esi) < 0) goto loc_003148F7;  // 003148D0 jl 0x003148F7
loc_003148D2:
    c.ecx = R32(c.edi + 0x4u);  // 003148D2 mov ecx, [edi+0x04]
    c.ecx = R32(c.ecx + c.esi * 4);  // 003148D5 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 003148D8 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x003148DD);  // 003148DA call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_003148F7;  // 003148DF jz 0x003148F7
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003148E1 movsx eax, word ptr [edi+0x22]
    if (c.esi == c.eax) goto loc_003148F7;  // 003148E7 jz 0x003148F7
    c.ecx = R32(c.edi + 0x4u);  // 003148E9 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + c.esi * 4);  // 003148EC mov edx, [ecx+esi*4]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0xEu)))));  // 003148EF movsx esi, word ptr [edx+0x0E]
    if (int32_t(c.esi) >= 0) goto loc_003148D2;  // 003148F5 jnl 0x003148D2
loc_003148F7:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003148F7 movsx eax, word ptr [edi+0x22]
    if (c.esi == c.eax) goto loc_00314910;  // 003148FD jz 0x00314910
loc_003148FF:
    if (int32_t(c.esi) < 0) goto loc_00314910;  // 00314901 jl 0x00314910
    c.edx = R32(c.edi);  // 00314903 mov edx, [edi]
    Push(c, 0x1u);  // 00314905 push 0x01
    Push(c, c.esi);  // 00314907 push esi
    c.ecx = c.edi;  // 00314908 mov ecx, edi
    CallAt(c, R32(c.edx + 0x88u), 0x00314910);  // 0031490A call [edx+0x88]
loc_00314910:
    c.edi = Pop(c);  // 00314910 pop edi
    c.esi = Pop(c);  // 00314911 pop esi
    return Ret(c);  // 00314912 ret
}

// UIGridMenu_Move_00314920 (00314920)
// a grid menu's move: the neighbour (a short at off of the selected item: +8 up, +0xa down, +0xc left, +0xe right),
// then, unless flag 3 of +0x2a is set, past every item whose vtable +0x24 says so (hidden) along the same direction
// until back at the selection (+0x22, then nothing done); a neighbour found is selected with sound (vtable +0x88,
// (index, 1)). eax the select's, else the selection or the flag byte shifted as the game's code leaves them
void UIGridMenu_Move_00314920(X86Context& c) {
    Push(c, c.esi);  // 00314920 push esi
    Push(c, c.edi);  // 00314921 push edi
    c.edi = c.ecx;  // 00314922 mov edi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 00314924 movsx eax, word ptr [edi+0x22]
    c.ecx = R32(c.edi + 0x4u);  // 00314928 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031492B mov edx, [ecx+eax*4]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0xCu)))));  // 0031492E movsx esi, word ptr [edx+0x0C]
    c.eax = 0u;  // 00314932 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Au)));  // 00314934 mov al, byte ptr [edi+0x2A]
    c.eax = c.eax >> 3u;  // 00314937 shr eax, 0x03
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0031496F;  // 0031493C jnz 0x0031496F
    if (int32_t(c.esi) < 0) goto loc_00314967;  // 00314940 jl 0x00314967
loc_00314942:
    c.ecx = R32(c.edi + 0x4u);  // 00314942 mov ecx, [edi+0x04]
    c.ecx = R32(c.ecx + c.esi * 4);  // 00314945 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 00314948 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031494D);  // 0031494A call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_00314967;  // 0031494F jz 0x00314967
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 00314951 movsx eax, word ptr [edi+0x22]
    if (c.esi == c.eax) goto loc_00314967;  // 00314957 jz 0x00314967
    c.ecx = R32(c.edi + 0x4u);  // 00314959 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + c.esi * 4);  // 0031495C mov edx, [ecx+esi*4]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0xCu)))));  // 0031495F movsx esi, word ptr [edx+0x0C]
    if (int32_t(c.esi) >= 0) goto loc_00314942;  // 00314965 jnl 0x00314942
loc_00314967:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 00314967 movsx eax, word ptr [edi+0x22]
    if (c.esi == c.eax) goto loc_00314980;  // 0031496D jz 0x00314980
loc_0031496F:
    if (int32_t(c.esi) < 0) goto loc_00314980;  // 00314971 jl 0x00314980
    c.edx = R32(c.edi);  // 00314973 mov edx, [edi]
    Push(c, 0x1u);  // 00314975 push 0x01
    Push(c, c.esi);  // 00314977 push esi
    c.ecx = c.edi;  // 00314978 mov ecx, edi
    CallAt(c, R32(c.edx + 0x88u), 0x00314980);  // 0031497A call [edx+0x88]
loc_00314980:
    c.edi = Pop(c);  // 00314980 pop edi
    c.esi = Pop(c);  // 00314981 pop esi
    return Ret(c);  // 00314982 ret
}

// UIGridMenu_Move_00314990 (00314990)
// a grid menu's move: the neighbour (a short at off of the selected item: +8 up, +0xa down, +0xc left, +0xe right),
// then, unless flag 3 of +0x2a is set, past every item whose vtable +0x24 says so (hidden) along the same direction
// until back at the selection (+0x22, then nothing done); a neighbour found is selected with sound (vtable +0x88,
// (index, 1)). eax the select's, else the selection or the flag byte shifted as the game's code leaves them
void UIGridMenu_Move_00314990(X86Context& c) {
    Push(c, c.esi);  // 00314990 push esi
    Push(c, c.edi);  // 00314991 push edi
    c.edi = c.ecx;  // 00314992 mov edi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 00314994 movsx eax, word ptr [edi+0x22]
    c.ecx = R32(c.edi + 0x4u);  // 00314998 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031499B mov edx, [ecx+eax*4]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0xAu)))));  // 0031499E movsx esi, word ptr [edx+0x0A]
    c.eax = 0u;  // 003149A2 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Au)));  // 003149A4 mov al, byte ptr [edi+0x2A]
    c.eax = c.eax >> 3u;  // 003149A7 shr eax, 0x03
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_003149DF;  // 003149AC jnz 0x003149DF
    if (int32_t(c.esi) < 0) goto loc_003149D7;  // 003149B0 jl 0x003149D7
loc_003149B2:
    c.ecx = R32(c.edi + 0x4u);  // 003149B2 mov ecx, [edi+0x04]
    c.ecx = R32(c.ecx + c.esi * 4);  // 003149B5 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 003149B8 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x003149BD);  // 003149BA call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_003149D7;  // 003149BF jz 0x003149D7
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003149C1 movsx eax, word ptr [edi+0x22]
    if (c.esi == c.eax) goto loc_003149D7;  // 003149C7 jz 0x003149D7
    c.ecx = R32(c.edi + 0x4u);  // 003149C9 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + c.esi * 4);  // 003149CC mov edx, [ecx+esi*4]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0xAu)))));  // 003149CF movsx esi, word ptr [edx+0x0A]
    if (int32_t(c.esi) >= 0) goto loc_003149B2;  // 003149D5 jnl 0x003149B2
loc_003149D7:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003149D7 movsx eax, word ptr [edi+0x22]
    if (c.esi == c.eax) goto loc_003149F0;  // 003149DD jz 0x003149F0
loc_003149DF:
    if (int32_t(c.esi) < 0) goto loc_003149F0;  // 003149E1 jl 0x003149F0
    c.edx = R32(c.edi);  // 003149E3 mov edx, [edi]
    Push(c, 0x1u);  // 003149E5 push 0x01
    Push(c, c.esi);  // 003149E7 push esi
    c.ecx = c.edi;  // 003149E8 mov ecx, edi
    CallAt(c, R32(c.edx + 0x88u), 0x003149F0);  // 003149EA call [edx+0x88]
loc_003149F0:
    c.edi = Pop(c);  // 003149F0 pop edi
    c.esi = Pop(c);  // 003149F1 pop esi
    return Ret(c);  // 003149F2 ret
}

// UIGridMenu_Move_00314A00 (00314A00)
// a grid menu's move: the neighbour (a short at off of the selected item: +8 up, +0xa down, +0xc left, +0xe right),
// then, unless flag 3 of +0x2a is set, past every item whose vtable +0x24 says so (hidden) along the same direction
// until back at the selection (+0x22, then nothing done); a neighbour found is selected with sound (vtable +0x88,
// (index, 1)). eax the select's, else the selection or the flag byte shifted as the game's code leaves them
void UIGridMenu_Move_00314A00(X86Context& c) {
    Push(c, c.esi);  // 00314A00 push esi
    Push(c, c.edi);  // 00314A01 push edi
    c.edi = c.ecx;  // 00314A02 mov edi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 00314A04 movsx eax, word ptr [edi+0x22]
    c.ecx = R32(c.edi + 0x4u);  // 00314A08 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 00314A0B mov edx, [ecx+eax*4]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0x8u)))));  // 00314A0E movsx esi, word ptr [edx+0x08]
    c.eax = 0u;  // 00314A12 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Au)));  // 00314A14 mov al, byte ptr [edi+0x2A]
    c.eax = c.eax >> 3u;  // 00314A17 shr eax, 0x03
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_00314A4F;  // 00314A1C jnz 0x00314A4F
    if (int32_t(c.esi) < 0) goto loc_00314A47;  // 00314A20 jl 0x00314A47
loc_00314A22:
    c.ecx = R32(c.edi + 0x4u);  // 00314A22 mov ecx, [edi+0x04]
    c.ecx = R32(c.ecx + c.esi * 4);  // 00314A25 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 00314A28 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x00314A2D);  // 00314A2A call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_00314A47;  // 00314A2F jz 0x00314A47
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 00314A31 movsx eax, word ptr [edi+0x22]
    if (c.esi == c.eax) goto loc_00314A47;  // 00314A37 jz 0x00314A47
    c.ecx = R32(c.edi + 0x4u);  // 00314A39 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + c.esi * 4);  // 00314A3C mov edx, [ecx+esi*4]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0x8u)))));  // 00314A3F movsx esi, word ptr [edx+0x08]
    if (int32_t(c.esi) >= 0) goto loc_00314A22;  // 00314A45 jnl 0x00314A22
loc_00314A47:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 00314A47 movsx eax, word ptr [edi+0x22]
    if (c.esi == c.eax) goto loc_00314A60;  // 00314A4D jz 0x00314A60
loc_00314A4F:
    if (int32_t(c.esi) < 0) goto loc_00314A60;  // 00314A51 jl 0x00314A60
    c.edx = R32(c.edi);  // 00314A53 mov edx, [edi]
    Push(c, 0x1u);  // 00314A55 push 0x01
    Push(c, c.esi);  // 00314A57 push esi
    c.ecx = c.edi;  // 00314A58 mov ecx, edi
    CallAt(c, R32(c.edx + 0x88u), 0x00314A60);  // 00314A5A call [edx+0x88]
loc_00314A60:
    c.edi = Pop(c);  // 00314A60 pop edi
    c.esi = Pop(c);  // 00314A61 pop esi
    return Ret(c);  // 00314A62 ret
}

// UIMenu_ScrollTo (00314E70)
// UIMenu_ScrollTo: the menu's first shown item (+0x20) set and its rows (+0x28) placed from it: hidden items (vtable
// +0x24, when the menu skips them, flag 0x40 of +0x2a) skipped, wrapping to item 0 past the count (+0x26) when the
// menu wraps (flag 2); each row at x +0xc and y +0x10 + row * the spacing (+0x14), less the margin (+0x18, twice it
// with flag 0x800) unless flag 0x400 (vtable +0x2c: x, y). eax the row count, or as given
void UIMenu_ScrollTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00314E70 push ebx
    Push(c, c.esi);  // 00314E71 push esi
    c.esi = c.ecx;  // 00314E72 mov esi, ecx
    Push(c, c.edi);  // 00314E74 push edi
    c.edi = R32(c.esp + 0x10u);  // 00314E75 mov edi, [esp+0x10]
    c.ebx = 0u;  // 00314E79 xor ebx, ebx
    ua = uint32_t(R16(c.esi + 0x28u)); ub = (c.ebx & 0xFFFF);
    W16(c.esi + 0x20u, uint16_t((c.edi & 0xFFFF)));  // 00314E7F mov word ptr [esi+0x20], di
    if (int16_t(ua) <= int16_t(ub)) goto loc_00314F2F;  // 00314E83 jle 0x00314F2F
    // 00314E89 lea esp, [esp] (filler)
loc_00314E90:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314E90 movsx eax, word ptr [esi+0x26]
    if (int32_t(c.edi) < int32_t(c.eax)) {  // 00314E96 jnl 0x00314EB4
        c.ecx = 0u;  // 00314E98 xor ecx, ecx
        SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2Au)));  // 00314E9A mov cl, byte ptr [esi+0x2A]
        c.ecx = c.ecx >> 6u;  // 00314E9D shr ecx, 0x06
        if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_00314ECD;  // 00314EA3 jz 0x00314ECD
        c.edx = R32(c.esi + 0x4u);  // 00314EA5 mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.edi * 4);  // 00314EA8 mov ecx, [edx+edi*4]
        c.eax = R32(c.ecx);  // 00314EAB mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x24u), 0x00314EB0);  // 00314EAD call [eax+0x24]
        if ((c.eax & 0xFF) == 0) goto loc_00314ECD;  // 00314EB2 jz 0x00314ECD
    }
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314EB4 movsx ecx, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 00314EB8 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00314E90;  // 00314EBB jl 0x00314E90
    c.edx = 0u;  // 00314EBD xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x2Au)));  // 00314EBF mov dl, byte ptr [esi+0x2A]
    c.edx = c.edx >> 1u;  // 00314EC2 shr edx, 0x01
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_00314ECD;  // 00314EC7 jz 0x00314ECD
    c.edi = 0u;  // 00314EC9 xor edi, edi
    goto loc_00314E90;  // 00314ECB jmp 0x00314E90
loc_00314ECD:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x2Au)))));  // 00314ECD movsx eax, word ptr [esi+0x2A]
    c.ecx = c.eax;  // 00314ED1 mov ecx, eax
    c.ecx = c.ecx >> 10u;  // 00314ED3 shr ecx, 0x0A
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 00314ED9 jz 0x00314EE3
        c.eax = R32(c.esi + 0x14u);  // 00314EDB mov eax, [esi+0x14]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ebx));  // 00314EDE imul eax, ebx
        goto loc_00314EFC;  // 00314EE1 jmp 0x00314EFC
    }
    c.eax = c.eax >> 11u;  // 00314EE3 shr eax, 0x0B
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.eax = R32(c.esi + 0x14u);  // 00314EE8 mov eax, [esi+0x14]
    if ((ua & ub) != 0) {  // 00314EEB jz 0x00314EF4
        c.edx = R32(c.esi + 0x18u);  // 00314EED mov edx, [esi+0x18]
        c.edx = c.edx << 1u;  // 00314EF0 shl edx, 0x01
        goto loc_00314EF7;  // 00314EF2 jmp 0x00314EF7
    }
    c.edx = R32(c.esi + 0x18u);  // 00314EF4 mov edx, [esi+0x18]
loc_00314EF7:
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ebx));  // 00314EF7 imul eax, ebx
    c.eax = c.eax - c.edx;  // 00314EFA sub eax, edx
loc_00314EFC:
    c.eax = c.eax + R32(c.esi + 0x10u);  // 00314EFC add eax, [esi+0x10]
    c.ecx = R32(c.esi + 0x4u);  // 00314EFF mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.edi * 4);  // 00314F02 mov ecx, [ecx+edi*4]
    c.edx = R32(c.ecx);  // 00314F05 mov edx, [ecx]
    c.esp = c.esp - 0x8u;  // 00314F07 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00314F0A cvtsi2ss xmm0, eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00314F0E movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0xCu)));  // 00314F14 cvtsi2ss xmm0, [esi+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 00314F19 movss [esp], xmm0
    CallAt(c, R32(c.edx + 0x2Cu), 0x00314F21);  // 00314F1E call [edx+0x2C]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 00314F21 movsx eax, word ptr [esi+0x28]
    c.ebx = c.ebx + 1u;  // 00314F25 inc ebx
    c.edi = c.edi + 1u;  // 00314F26 inc edi
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00314E90;  // 00314F29 jl 0x00314E90
loc_00314F2F:
    c.edi = Pop(c);  // 00314F2F pop edi
    c.esi = Pop(c);  // 00314F30 pop esi
    c.ebx = Pop(c);  // 00314F31 pop ebx
    return Ret(c, 0x4);  // 00314F32 ret 0x04
}

// UI_SetFontByName (00315360)
// the same on the UI's own font table (ui_fonts 0x95f8d4, ui_fontLoaded 0x95f90c)
void UI_SetFontByName(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00315360 sub esp, 0x20
    Push(c, 0x1Fu);  // 00315363 push 0x1F
    Push(c, c.eax);  // 00315365 push eax
    c.ecx = c.esp + 0x8u;  // 00315366 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0031536A push ecx
    CallAt(c, 0x001EED80, 0x00315370);  // 0031536B call 0x001EED80
    c.esp = c.esp + 0xCu;  // 00315370 add esp, 0x0C
    Push(c, 0x1u);  // 00315373 push 0x01
    c.eax = c.esp + 0x4u;  // 00315375 lea eax, [esp+0x04]
    W8(c.esp + 0x23u, uint8_t(0x0u));  // 00315379 mov byte ptr [esp+0x23], 0x00
    CallAt(c, 0x0030F2B0, 0x00315383);  // 0031537E call 0x0030F2B0
    if (c.eax != 0x8u) {  // 00315386 jz 0x0031539A
        SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 0031538A setnz dl
        W32(c.eax * 4 + 0x95F8D4u, c.esi);  // 0031538D mov [eax*4+0x95F8D4], esi
        W8(c.eax + 0x95F90Cu, uint8_t((c.edx & 0xFF)));  // 00315394 mov byte ptr [eax+0x95F90C], dl
    }
    c.esp = c.esp + 0x20u;  // 0031539A add esp, 0x20
    return Ret(c);  // 0031539D ret
}

// UIOptionItem_Next (0032E540)
// UIOptionItem_Next: the option's index (+0x18) moved on, wrapping at the count (+0x1c), the select sound played,
// the text (+0x10, its +0x78) set to the value's name (+6 into the entry of the table +0x20) or none; ax -1
void UIOptionItem_Next(X86Context& c) {
    Push(c, c.ebx);  // 0032E540 push ebx
    c.ebx = c.ecx;  // 0032E541 mov ebx, ecx
    W16(c.ebx + 0x18u, uint16_t(uint32_t(R16(c.ebx + 0x18u)) + 1u));  // 0032E543 inc word ptr [ebx+0x18]
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x18u)));  // 0032E547 mov ax, word ptr [ebx+0x18]
    if (int16_t((c.eax & 0xFFFF)) >= int16_t(uint32_t(R16(c.ebx + 0x1Cu)))) {  // 0032E54F jl 0x0032E557
        W16(c.ebx + 0x18u, uint16_t(0x0u));  // 0032E551 mov word ptr [ebx+0x18], 0x00
    }
    CallAt(c, 0x0032E310, 0x0032E55C);  // 0032E557 call 0x0032E310
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x18u)))));  // 0032E55C movsx eax, word ptr [ebx+0x18]
    c.ecx = R32(c.ebx + 0x20u);  // 0032E560 mov ecx, [ebx+0x20]
    c.eax = c.ecx + c.eax * 4;  // 0032E563 lea eax, [ecx+eax*4]
    c.eax = R32(c.eax);  // 0032E566 mov eax, [eax]
    if (c.eax != 0) {  // 0032E56A jz 0x0032E57E
        c.ecx = R32(c.ebx + 0x10u);  // 0032E56C mov ecx, [ebx+0x10]
        c.edx = R32(c.ecx);  // 0032E56F mov edx, [ecx]
        c.eax = c.eax + 0x6u;  // 0032E571 add eax, 0x06
        Push(c, c.eax);  // 0032E574 push eax
        CallAt(c, R32(c.edx + 0x78u), 0x0032E578);  // 0032E575 call [edx+0x78]
        SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0032E578 or ax, 0xFFFF
        c.ebx = Pop(c);  // 0032E57C pop ebx
        return Ret(c);  // 0032E57D ret
    }
    c.ecx = R32(c.ebx + 0x10u);  // 0032E57E mov ecx, [ebx+0x10]
    c.edx = R32(c.ecx);  // 0032E581 mov edx, [ecx]
    c.eax = 0u;  // 0032E583 xor eax, eax
    Push(c, c.eax);  // 0032E585 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x0032E589);  // 0032E586 call [edx+0x78]
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0032E589 or ax, 0xFFFF
    c.ebx = Pop(c);  // 0032E58D pop ebx
    return Ret(c);  // 0032E58E ret
}

// UIOptionItem_Dtor (0032E5E0)
// an option item (stdcall): its choice strings released (an array at +0x20, its count in the word before it, from the
// last) and the array freed, its sound (+0x24) stopped while it plays, then a menu item's destruction. eax: the
// sub-element's delete, else the sound's result with its low byte the owns flag (+0x17). The delete is the game's tail
// jump, which first writes its flags 1 over the item's own argument slot (arg_slot, when the caller passed one there)
void UIOptionItem_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0032E5E0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0032E5E1 mov ebp, [esp+0x08]
    c.ecx = R32(c.ebp + 0x20u);  // 0032E5E5 mov ecx, [ebp+0x20]
    ua = c.ecx;
    Push(c, c.esi);  // 0032E5EA push esi
    Push(c, c.edi);  // 0032E5EB push edi
    W32(c.ebp, 0x829680u);  // 0032E5EC mov dword ptr [ebp], 0x829680
    if (ua == 0) goto loc_0032E61C;  // 0032E5F3 jz 0x0032E61C
    c.eax = R32(c.ecx - 0x4u);  // 0032E5F5 mov eax, [ecx-0x04]
    Push(c, c.ebx);  // 0032E5F8 push ebx
    c.ebx = c.ecx - 0x4u;  // 0032E5F9 lea ebx, [ecx-0x04]
    c.esi = c.ecx + c.eax * 4;  // 0032E5FC lea esi, [ecx+eax*4]
    c.eax = c.eax - 1u;  // 0032E5FF dec eax
    if (int32_t(c.eax) < 0) goto loc_0032E612;  // 0032E600 js 0x0032E612
    c.edi = c.eax + 0x1u;  // 0032E602 lea edi, [eax+0x01]
loc_0032E605:
    c.esi = c.esi - 0x4u;  // 0032E605 sub esi, 0x04
    c.ecx = c.esi;  // 0032E608 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0032E60F);  // 0032E60A call 0x0011D640
    c.edi = c.edi - 1u;  // 0032E60F dec edi
    if (c.edi != 0) goto loc_0032E605;  // 0032E610 jnz 0x0032E605
loc_0032E612:
    Push(c, c.ebx);  // 0032E612 push ebx
    CallAt(c, 0x000428D0, 0x0032E618);  // 0032E613 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0032E618 add esp, 0x04
    c.ebx = Pop(c);  // 0032E61B pop ebx
loc_0032E61C:
    c.ecx = R32(c.ebp + 0x24u);  // 0032E61C mov ecx, [ebp+0x24]
    c.eax = c.ecx;  // 0032E61F mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032E621 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0032E672;  // 0032E62B jnl 0x0032E672
    c.esi = R32(c.eax * 8 + 0x962864u);  // 0032E62D mov esi, [eax*8+0x962864]
    c.edx = c.ecx;  // 0032E634 mov edx, ecx
    c.edx = c.edx >> 12u;  // 0032E636 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0032E672;  // 0032E63B jnz 0x0032E672
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0032E63D mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_0032E672;  // 0032E646 jz 0x0032E672
    c.eax = c.ecx;  // 0032E648 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032E64A and eax, 0xFFF
    c.edi = 0u;  // 0032E64F xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0032E66D;  // 0032E656 jnl 0x0032E66D
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0032E658 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0032E65F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0032E66D;  // 0032E664 jnz 0x0032E66D
    c.edi = R32(c.eax * 8 + 0x962860u);  // 0032E666 mov edi, [eax*8+0x962860]
loc_0032E66D:
    CallAt(c, 0x002C3400, 0x0032E672);  // 0032E66D call 0x002C3400
loc_0032E672:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x17u)));  // 0032E672 mov al, byte ptr [ebp+0x17]
    ua = (c.eax & 0xFF);
    W32(c.ebp, 0x8290C8u);  // 0032E677 mov dword ptr [ebp], 0x8290C8
    if (ua == 0) goto loc_0032E696;  // 0032E67E jz 0x0032E696
    c.ecx = R32(c.ebp + 0x10u);  // 0032E680 mov ecx, [ebp+0x10]
    if (c.ecx == 0) goto loc_0032E696;  // 0032E685 jz 0x0032E696
    c.eax = R32(c.ecx);  // 0032E687 mov eax, [ecx]
    c.edi = Pop(c);  // 0032E689 pop edi
    c.esi = Pop(c);  // 0032E68A pop esi
    c.ebp = Pop(c);  // 0032E68B pop ebp
    W32(c.esp + 0x4u, 0x1u);  // 0032E68C mov dword ptr [esp+0x04], 0x01
    return Jump(c, R32(c.eax));  // 0032E694 jmp [eax]
loc_0032E696:
    c.edi = Pop(c);  // 0032E696 pop edi
    c.esi = Pop(c);  // 0032E697 pop esi
    c.ebp = Pop(c);  // 0032E698 pop ebp
    return Ret(c, 0x4);  // 0032E699 ret 0x04
}

// UIScreenMgr_SetActiveScreen (0032E6A0)
// UIScreenMgr_SetActiveScreen (thiscall: the screen manager; the screen's index, ret 4): the open screen (+0xc, -1 for
// none) told it is left (its +0x44 method with the new screen, none for a negative index); with a screen the new one
// told it is entered (its +0x3c method with the old index) and the screen change sound (0x82cbf0) played; the
// manager's +0x18 method then, and the index kept at +0xc
void UIScreenMgr_SetActiveScreen(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0032E6A0 push ebp
    c.ebp = c.esp;  // 0032E6A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032E6A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0032E6A6 sub esp, 0x24
    Push(c, c.ebx);  // 0032E6A9 push ebx
    Push(c, c.esi);  // 0032E6AA push esi
    c.esi = c.ecx;  // 0032E6AB mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0032E6AD mov eax, [esi+0x0C]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.edi);  // 0032E6B3 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0032E6B4 mov edi, [ebp+0x08]
    if (ua == ub) goto loc_0032E6D3;  // 0032E6B7 jz 0x0032E6D3
    if (int32_t(c.edi) >= 0) {  // 0032E6BB jl 0x0032E6C5
        c.ecx = R32(c.esi + 0x4u);  // 0032E6BD mov ecx, [esi+0x04]
        c.edx = R32(c.ecx + c.edi * 4);  // 0032E6C0 mov edx, [ecx+edi*4]
        goto loc_0032E6C7;  // 0032E6C3 jmp 0x0032E6C7
    }
    c.edx = 0u;  // 0032E6C5 xor edx, edx
loc_0032E6C7:
    c.ecx = R32(c.esi + 0x4u);  // 0032E6C7 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0032E6CA mov ecx, [ecx+eax*4]
    c.eax = R32(c.ecx);  // 0032E6CD mov eax, [ecx]
    Push(c, c.edx);  // 0032E6CF push edx
    CallAt(c, R32(c.eax + 0x44u), 0x0032E6D3);  // 0032E6D0 call [eax+0x44]
loc_0032E6D3:
    ua = c.edi;
    c.eax = R32(c.esi + 0xCu);  // 0032E6D5 mov eax, [esi+0x0C]
    W32(c.esi + 0xCu, c.edi);  // 0032E6D8 mov [esi+0x0C], edi
    if (int32_t(ua) < 0) goto loc_0032E788;  // 0032E6DB jl 0x0032E788
    c.ecx = R32(c.esi + 0x4u);  // 0032E6E1 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.edi * 4);  // 0032E6E4 mov ecx, [ecx+edi*4]
    c.edx = R32(c.ecx);  // 0032E6E7 mov edx, [ecx]
    Push(c, c.eax);  // 0032E6E9 push eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x0032E6ED);  // 0032E6EA call [edx+0x3C]
    c.eax = R32(0x82E110u);  // 0032E6ED mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 0032E6F2 mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 0032E6F8 mov edx, [0x0082E118]
    W32(c.esp + 0x10u, c.eax);  // 0032E6FE mov [esp+0x10], eax
    c.eax = R32(0x82E11Cu);  // 0032E702 mov eax, [0x0082E11C]
    W32(c.esp + 0x14u, c.ecx);  // 0032E707 mov [esp+0x14], ecx
    c.ecx = R32(0x82E290u);  // 0032E70B mov ecx, [0x0082E290]
    W32(c.esp + 0x18u, c.edx);  // 0032E711 mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 0032E715 mov edx, [0x0082E294]
    W32(c.esp + 0x1Cu, c.eax);  // 0032E71B mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 0032E71F mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 0032E724 mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 0032E728 mov ecx, [0x0082E29C]
    W32(c.esp + 0x24u, c.edx);  // 0032E72E mov [esp+0x24], edx
    c.edx = R32(0x95F4C4u);  // 0032E732 mov edx, [0x0095F4C4]
    Push(c, 0x82CBF0u);  // 0032E738 push 0x82CBF0
    W32(c.esp + 0x2Cu, c.eax);  // 0032E73D mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 0032E741 mov [esp+0x30], ecx
    c.ebx = 0u;  // 0032E745 xor ebx, ebx
    W32(c.esp + 0x10u, c.edx);  // 0032E747 mov [esp+0x10], edx
    CallAt(c, 0x000C5810, 0x0032E750);  // 0032E74B call 0x000C5810
    c.esp = c.esp + 0x4u;  // 0032E750 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) goto loc_0032E788;  // 0032E756 jz 0x0032E788
    Push(c, 0xBF800000u);  // 0032E758 push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E75D push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E762 push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E767 push 0xBF800000
    c.ecx = c.esp + 0x20u;  // 0032E76C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0032E770 push ecx
    c.edx = c.esp + 0x34u;  // 0032E771 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0032E775 push edx
    Push(c, c.ebx);  // 0032E776 push ebx
    Push(c, 0x1u);  // 0032E777 push 0x01
    Push(c, c.ebx);  // 0032E779 push ebx
    c.ecx = c.esp + 0x30u;  // 0032E77A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0032E77E push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0032E77F mov ecx, [esp+0x34]
    CallAt(c, 0x002C30A0, 0x0032E788);  // 0032E783 call 0x002C30A0
loc_0032E788:
    c.edx = R32(c.esi);  // 0032E788 mov edx, [esi]
    c.ecx = c.esi;  // 0032E78A mov ecx, esi
    CallAt(c, R32(c.edx + 0x18u), 0x0032E78F);  // 0032E78C call [edx+0x18]
    W32(c.esi + 0xCu, c.edi);  // 0032E78F mov [esi+0x0C], edi
    c.edi = Pop(c);  // 0032E792 pop edi
    c.esi = Pop(c);  // 0032E793 pop esi
    c.ebx = Pop(c);  // 0032E794 pop ebx
    c.esp = c.ebp;  // 0032E795 mov esp, ebp
    c.ebp = Pop(c);  // 0032E797 pop ebp
    return Ret(c, 0x4);  // 0032E798 ret 0x04
}

// UIMenu_PlaySelectSoundIfIdle (0032E7A0)
// UIMenu_PlaySelectSoundIfIdle (thiscall: the menu): the same unless the sound of the handle +0x2c is still going
void UIMenu_PlaySelectSoundIfIdle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0032E7A0 push ebp
    c.ebp = c.esp;  // 0032E7A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032E7A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0032E7A6 sub esp, 0x24
    Push(c, c.ebx);  // 0032E7A9 push ebx
    c.ebx = c.ecx;  // 0032E7AA mov ebx, ecx
    c.ecx = R32(c.ebx + 0x2Cu);  // 0032E7AC mov ecx, [ebx+0x2C]
    c.eax = c.ecx;  // 0032E7AF mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032E7B1 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    Push(c, c.esi);  // 0032E7BB push esi
    Push(c, c.edi);  // 0032E7BC push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0032E833;  // 0032E7BD jnl 0x0032E833
    c.esi = R32(c.eax * 8 + 0x962864u);  // 0032E7BF mov esi, [eax*8+0x962864]
    c.edx = c.ecx;  // 0032E7C6 mov edx, ecx
    c.edx = c.edx >> 12u;  // 0032E7C8 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0032E833;  // 0032E7CD jnz 0x0032E833
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0032E7CF mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_0032E833;  // 0032E7D8 jz 0x0032E833
    c.eax = c.ecx;  // 0032E7DA mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032E7DC and eax, 0xFFF
    c.edx = 0u;  // 0032E7E1 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0032E7FF;  // 0032E7E8 jnl 0x0032E7FF
    c.esi = R32(c.eax * 8 + 0x962864u);  // 0032E7EA mov esi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0032E7F1 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0032E7FF;  // 0032E7F6 jnz 0x0032E7FF
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0032E7F8 mov edx, [eax*8+0x962860]
loc_0032E7FF:
    c.edx = R32(c.edx);  // 0032E7FF mov edx, [edx]
    if (c.edx == 0xFFFFFFFFu) goto loc_0032E833;  // 0032E804 jz 0x0032E833
    Push(c, c.edx);  // 0032E806 push edx
    CallAt(c, 0x000C4400, 0x0032E80C);  // 0032E807 call 0x000C4400
    c.esp = c.esp + 0x4u;  // 0032E80C add esp, 0x04
    if (c.eax == 0x4u) goto loc_0032E8DC;  // 0032E812 jz 0x0032E8DC
    if (c.eax == 0x2u) goto loc_0032E8DC;  // 0032E81B jz 0x0032E8DC
    if (c.eax == 0x3u) goto loc_0032E8DC;  // 0032E824 jz 0x0032E8DC
    if (c.eax == 0x5u) goto loc_0032E8DC;  // 0032E82D jz 0x0032E8DC
loc_0032E833:
    c.eax = R32(0x82E110u);  // 0032E833 mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 0032E838 mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 0032E83E mov edx, [0x0082E118]
    c.edi = R32(0x95F4C4u);  // 0032E844 mov edi, [0x0095F4C4]
    W32(c.esp + 0x10u, c.eax);  // 0032E84A mov [esp+0x10], eax
    c.eax = R32(0x82E11Cu);  // 0032E84E mov eax, [0x0082E11C]
    W32(c.esp + 0x14u, c.ecx);  // 0032E853 mov [esp+0x14], ecx
    c.ecx = R32(0x82E290u);  // 0032E857 mov ecx, [0x0082E290]
    W32(c.esp + 0x18u, c.edx);  // 0032E85D mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 0032E861 mov edx, [0x0082E294]
    W32(c.esp + 0x1Cu, c.eax);  // 0032E867 mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 0032E86B mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 0032E870 mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 0032E874 mov ecx, [0x0082E29C]
    Push(c, 0x82CC00u);  // 0032E87A push 0x82CC00
    W32(c.esp + 0x28u, c.edx);  // 0032E87F mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0032E883 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 0032E887 mov [esp+0x30], ecx
    c.esi = 0u;  // 0032E88B xor esi, esi
    CallAt(c, 0x000C5810, 0x0032E892);  // 0032E88D call 0x000C5810
    c.esp = c.esp + 0x4u;  // 0032E892 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 0032E898 jnz 0x0032E8A6
        c.eax = 0u;  // 0032E89A xor eax, eax
        W32(c.ebx + 0x2Cu, c.eax);  // 0032E89C mov [ebx+0x2C], eax
        c.edi = Pop(c);  // 0032E89F pop edi
        c.esi = Pop(c);  // 0032E8A0 pop esi
        c.ebx = Pop(c);  // 0032E8A1 pop ebx
        c.esp = c.ebp;  // 0032E8A2 mov esp, ebp
        c.ebp = Pop(c);  // 0032E8A4 pop ebp
        return Ret(c);  // 0032E8A5 ret
    }
    Push(c, 0xBF800000u);  // 0032E8A6 push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E8AB push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E8B0 push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E8B5 push 0xBF800000
    c.edx = c.esp + 0x20u;  // 0032E8BA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0032E8BE push edx
    c.ecx = c.esp + 0x34u;  // 0032E8BF lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0032E8C3 push ecx
    Push(c, 0x0u);  // 0032E8C4 push 0x00
    Push(c, 0x1u);  // 0032E8C6 push 0x01
    Push(c, c.esi);  // 0032E8C8 push esi
    c.edx = c.esp + 0x30u;  // 0032E8C9 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0032E8CD push edx
    c.ecx = c.edi;  // 0032E8CE mov ecx, edi
    CallAt(c, 0x002C30A0, 0x0032E8D5);  // 0032E8D0 call 0x002C30A0
    c.eax = R32(c.esp + 0xCu);  // 0032E8D5 mov eax, [esp+0x0C]
    W32(c.ebx + 0x2Cu, c.eax);  // 0032E8D9 mov [ebx+0x2C], eax
loc_0032E8DC:
    c.edi = Pop(c);  // 0032E8DC pop edi
    c.esi = Pop(c);  // 0032E8DD pop esi
    c.ebx = Pop(c);  // 0032E8DE pop ebx
    c.esp = c.ebp;  // 0032E8DF mov esp, ebp
    c.ebp = Pop(c);  // 0032E8E1 pop ebp
    return Ret(c);  // 0032E8E2 ret
}

// UIMenu_PlaySelectSound (0032E8F0)
// UIMenu_PlaySelectSound (thiscall: the menu): the selection sound (0x82cc00) played once, its handle kept at +0x2c
// (0 when there is no such sound)
void UIMenu_PlaySelectSound(X86Context& c) {
    Push(c, c.ebp);  // 0032E8F0 push ebp
    c.ebp = c.esp;  // 0032E8F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032E8F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0032E8F6 sub esp, 0x24
    c.eax = R32(0x82E110u);  // 0032E8F9 mov eax, [0x0082E110]
    c.edx = R32(0x82E118u);  // 0032E8FE mov edx, [0x0082E118]
    Push(c, c.ebx);  // 0032E904 push ebx
    c.ebx = R32(0x95F4C4u);  // 0032E905 mov ebx, [0x0095F4C4]
    Push(c, c.esi);  // 0032E90B push esi
    c.esi = c.ecx;  // 0032E90C mov esi, ecx
    c.ecx = R32(0x82E114u);  // 0032E90E mov ecx, [0x0082E114]
    W32(c.esp + 0xCu, c.eax);  // 0032E914 mov [esp+0x0C], eax
    c.eax = R32(0x82E11Cu);  // 0032E918 mov eax, [0x0082E11C]
    W32(c.esp + 0x10u, c.ecx);  // 0032E91D mov [esp+0x10], ecx
    c.ecx = R32(0x82E290u);  // 0032E921 mov ecx, [0x0082E290]
    Push(c, c.edi);  // 0032E927 push edi
    W32(c.esp + 0x18u, c.edx);  // 0032E928 mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 0032E92C mov edx, [0x0082E294]
    W32(c.esp + 0x1Cu, c.eax);  // 0032E932 mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 0032E936 mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 0032E93B mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 0032E93F mov ecx, [0x0082E29C]
    Push(c, 0x82CC00u);  // 0032E945 push 0x82CC00
    W32(c.esp + 0x28u, c.edx);  // 0032E94A mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0032E94E mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 0032E952 mov [esp+0x30], ecx
    c.edi = 0u;  // 0032E956 xor edi, edi
    CallAt(c, 0x000C5810, 0x0032E95D);  // 0032E958 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 0032E95D add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 0032E963 jnz 0x0032E971
        c.eax = 0u;  // 0032E965 xor eax, eax
        W32(c.esi + 0x2Cu, c.eax);  // 0032E967 mov [esi+0x2C], eax
        c.edi = Pop(c);  // 0032E96A pop edi
        c.esi = Pop(c);  // 0032E96B pop esi
        c.ebx = Pop(c);  // 0032E96C pop ebx
        c.esp = c.ebp;  // 0032E96D mov esp, ebp
        c.ebp = Pop(c);  // 0032E96F pop ebp
        return Ret(c);  // 0032E970 ret
    }
    Push(c, 0xBF800000u);  // 0032E971 push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E976 push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E97B push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E980 push 0xBF800000
    c.edx = c.esp + 0x20u;  // 0032E985 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0032E989 push edx
    c.ecx = c.esp + 0x34u;  // 0032E98A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0032E98E push ecx
    Push(c, 0x0u);  // 0032E98F push 0x00
    Push(c, 0x1u);  // 0032E991 push 0x01
    Push(c, c.edi);  // 0032E993 push edi
    c.edx = c.esp + 0x30u;  // 0032E994 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0032E998 push edx
    c.ecx = c.ebx;  // 0032E999 mov ecx, ebx
    CallAt(c, 0x002C30A0, 0x0032E9A0);  // 0032E99B call 0x002C30A0
    c.eax = R32(c.esp + 0xCu);  // 0032E9A0 mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 0032E9A4 pop edi
    W32(c.esi + 0x2Cu, c.eax);  // 0032E9A5 mov [esi+0x2C], eax
    c.esi = Pop(c);  // 0032E9A8 pop esi
    c.ebx = Pop(c);  // 0032E9A9 pop ebx
    c.esp = c.ebp;  // 0032E9AA mov esp, ebp
    c.ebp = Pop(c);  // 0032E9AC pop ebp
    return Ret(c);  // 0032E9AD ret
}

// UIMenu_Dtor (0032EAB0)
// UIMenu's destructor
void UIMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 0032EAB0 push esi
    c.esi = c.ecx;  // 0032EAB1 mov esi, ecx
    W32(c.ecx, 0x82A628u);  // 0032EAB3 mov dword ptr [ecx], 0x82A628
    CallAt(c, 0x0032EA00, 0x0032EABE);  // 0032EAB9 call 0x0032EA00
    c.esi = Pop(c);  // 0032EABE pop esi
    return Ret(c);  // 0032EABF ret
}

// UIGridMenu_Init (00331DC0)
// UIGridMenu_Init: as UIMenu_Init for a grid menu (vtable 0x008294d8): no size, +0x28 1, every field cleared first;
// the owner's +0x24 method is asked without a check for none
void UIGridMenu_Init(X86Context& c) {
    Push(c, c.ebx);  // 00331DC0 push ebx
    c.ebx = 0u;  // 00331DC1 xor ebx, ebx
    W32(c.esi + 0x2Cu, c.ebx);  // 00331DC3 mov [esi+0x2C], ebx
    c.eax = 0x1u;  // 00331DC6 mov eax, 0x01
    W16(c.esi + 0x28u, uint16_t((c.eax & 0xFFFF)));  // 00331DCB mov word ptr [esi+0x28], ax
    W8(c.esi + 0x31u, uint8_t((c.eax & 0xFF)));  // 00331DCF mov byte ptr [esi+0x31], al
    Push(c, c.ebp);  // 00331DD2 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00331DD3 mov ebp, [esp+0x10]
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00331DD7 or ecx, 0xFFFFFFFF
    c.eax = c.edi * 4;  // 00331DDA lea eax, [edi*4]
    Push(c, c.eax);  // 00331DE1 push eax
    W32(c.esi + 0xCu, c.ebx);  // 00331DE2 mov [esi+0x0C], ebx
    W32(c.esi + 0x10u, c.ebx);  // 00331DE5 mov [esi+0x10], ebx
    W16(c.esi + 0x26u, uint16_t((c.ebx & 0xFFFF)));  // 00331DE8 mov word ptr [esi+0x26], bx
    W32(c.esi + 0x14u, c.ebx);  // 00331DEC mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 00331DEF mov [esi+0x18], ebx
    W16(c.esi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 00331DF2 mov word ptr [esi+0x2A], bx
    W32(c.esi + 0x4u, c.ebx);  // 00331DF6 mov [esi+0x04], ebx
    W16(c.esi + 0x20u, uint16_t((c.ebx & 0xFFFF)));  // 00331DF9 mov word ptr [esi+0x20], bx
    W16(c.esi + 0x22u, uint16_t((c.ecx & 0xFFFF)));  // 00331DFD mov word ptr [esi+0x22], cx
    W16(c.esi + 0x24u, uint16_t((c.ecx & 0xFFFF)));  // 00331E01 mov word ptr [esi+0x24], cx
    W32(c.esi + 0x8u, c.ebx);  // 00331E05 mov [esi+0x08], ebx
    W8(c.esi + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00331E08 mov byte ptr [esi+0x30], bl
    W32(c.esi, 0x8294D8u);  // 00331E0B mov dword ptr [esi], 0x8294D8
    CallAt(c, 0x00042C30, 0x00331E16);  // 00331E11 call 0x00042C30
    W32(c.esi + 0x4u, c.eax);  // 00331E16 mov [esi+0x04], eax
    c.esp = c.esp + 0x4u;  // 00331E19 add esp, 0x04
    c.eax = 0u;  // 00331E1C xor eax, eax
    if (int32_t(c.edi) <= int32_t(c.ebx)) goto loc_00331E2D;  // 00331E20 jle 0x00331E2D
loc_00331E22:
    c.ecx = R32(c.esi + 0x4u);  // 00331E22 mov ecx, [esi+0x04]
    W32(c.ecx + c.eax * 4, c.ebx);  // 00331E25 mov [ecx+eax*4], ebx
    c.eax = c.eax + 1u;  // 00331E28 inc eax
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00331E22;  // 00331E2B jl 0x00331E22
loc_00331E2D:
    c.ecx = R32(c.esp + 0xCu);  // 00331E2D mov ecx, [esp+0x0C]
    c.ebp = c.ebp & 0xFFFFFDFFu;  // 00331E31 and ebp, 0xFFFFFDFF
    W16(c.esi + 0x20u, uint16_t((c.ebx & 0xFFFF)));  // 00331E37 mov word ptr [esi+0x20], bx
    W16(c.esi + 0x22u, uint16_t(0xFFFFu));  // 00331E3B mov word ptr [esi+0x22], 0xFFFF
    W32(c.esi + 0x8u, c.ecx);  // 00331E41 mov [esi+0x08], ecx
    W16(c.esi + 0x2Au, uint16_t((c.ebp & 0xFFFF)));  // 00331E44 mov word ptr [esi+0x2A], bp
    W16(c.esi + 0x26u, uint16_t((c.edi & 0xFFFF)));  // 00331E48 mov word ptr [esi+0x26], di
    W32(c.esi + 0x14u, 0x1Cu);  // 00331E4C mov dword ptr [esi+0x14], 0x1C
    W32(c.esi + 0x18u, c.ebx);  // 00331E53 mov [esi+0x18], ebx
    c.edx = R32(c.ecx);  // 00331E56 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x00331E5B);  // 00331E58 call [edx+0x24]
    c.ebp = Pop(c);  // 00331E5B pop ebp
    W8(c.esi + 0x33u, uint8_t((c.eax & 0xFF)));  // 00331E5C mov byte ptr [esi+0x33], al
    c.eax = c.esi;  // 00331E5F mov eax, esi
    c.ebx = Pop(c);  // 00331E61 pop ebx
    return Ret(c, 0x8);  // 00331E62 ret 0x08
}

// MemDlg_CheckFreeSpace3 (00333E20)
// MemDlg_CheckFreeSpace3: true (al 1) when a save already exists (0x30c300) or the device has room (0x31ac60); else
// the "not enough blocks" dialog shown with its continue button (0x82b0f4: 0x3125d0) and false
void MemDlg_CheckFreeSpace3(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x200u;  // 00333E20 sub esp, 0x200
    CallAt(c, 0x0030C300, 0x00333E2B);  // 00333E26 call 0x0030C300
    if ((c.eax & 0xFF) == 0) {  // 00333E2D jnz 0x00333E38
        CallAt(c, 0x0031AC60, 0x00333E34);  // 00333E2F call 0x0031AC60
        if ((c.eax & 0xFF) == 0) goto loc_00333E41;  // 00333E36 jz 0x00333E41
    }
    SetLow8(c.eax, 0x1u);  // 00333E38 mov al, 0x01
    c.esp = c.esp + 0x200u;  // 00333E3A add esp, 0x200
    return Ret(c);  // 00333E40 ret
loc_00333E41:
    Push(c, c.esi);  // 00333E41 push esi
    Push(c, c.edi);  // 00333E42 push edi
    Push(c, 0x400u);  // 00333E43 push 0x400
    CallAt(c, 0x000D1E10, 0x00333E4D);  // 00333E48 call 0x000D1E10
    c.esi = c.eax;  // 00333E4D mov esi, eax
    c.esi = c.esi << 2u;  // 00333E4F shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x00333E57);  // 00333E52 call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 00333E57 lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x00333E5F);  // 00333E5A call 0x000D1EC0
    c.ecx = c.eax;  // 00333E5F mov ecx, eax
    c.eax = c.esi + c.ecx * 4;  // 00333E61 lea eax, [esi+ecx*4]
    c.eax = c.eax + c.ecx;  // 00333E64 add eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00333E66 cdq
    Push(c, c.edx);  // 00333E67 push edx
    Push(c, c.eax);  // 00333E68 push eax
    CallAt(c, 0x000D1610, 0x00333E6E);  // 00333E69 call 0x000D1610
    c.ecx = R32(0x95F480u);  // 00333E6E mov ecx, [0x0095F480]
    c.esp = c.esp + 0xCu;  // 00333E74 add esp, 0x0C
    c.eax = c.esp + 0x8u;  // 00333E77 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00333E7B push eax
    Push(c, c.ecx);  // 00333E7C push ecx
    CallAt(c, 0x0032D130, 0x00333E82);  // 00333E7D call 0x0032D130
    c.edx = R32(0x95F900u);  // 00333E82 mov edx, [0x0095F900]
    Push(c, 0x1u);  // 00333E88 push 0x01
    Push(c, 0x82DFEBu);  // 00333E8A push 0x82DFEB
    Push(c, 0x0u);  // 00333E8F push 0x00
    Push(c, 0x0u);  // 00333E91 push 0x00
    Push(c, c.edx);  // 00333E93 push edx
    c.eax = c.esp + 0x1Cu;  // 00333E94 lea eax, [esp+0x1C]
    CallAt(c, 0x003319E0, 0x00333E9D);  // 00333E98 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333E9D mov eax, [0x0095F900]
    Push(c, 0x3125D0u);  // 00333EA2 push 0x3125D0
    Push(c, 0x82B0F4u);  // 00333EA7 push 0x82B0F4
    CallAt(c, 0x00012320, 0x00333EB1);  // 00333EAC call 0x00012320
    c.eax = R32(0x95F900u);  // 00333EB1 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333EB6 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333EB9 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333EBD mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333EC0 setnz cl
    SetLow8(c.eax, 0x1u);  // 00333EC3 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333EC5 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333ECD);  // 00333EC8 call 0x0031F4B0
    c.edi = Pop(c);  // 00333ECD pop edi
    SetLow8(c.eax, 0u);  // 00333ECE xor al, al
    c.esi = Pop(c);  // 00333ED0 pop esi
    c.esp = c.esp + 0x200u;  // 00333ED1 add esp, 0x200
    return Ret(c);  // 00333ED7 ret
}

// MemDlg_CheckFreeSpace (003344E0)
// MemDlg_CheckFreeSpace (ecx the screen, al whether to check): true unless asked to check and there is no room; then
// the dialog with its continue (0x334410) and back (0x30d040) buttons, the blocks kept in the screen's +0x38 and its
// +0x41 set, and false
void MemDlg_CheckFreeSpace(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x200u;  // 003344E0 sub esp, 0x200
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 003344E8 push edi
    c.edi = c.ecx;  // 003344E9 mov edi, ecx
    if (ua == 0) goto loc_003345C0;  // 003344EB jz 0x003345C0
    CallAt(c, 0x0030C300, 0x003344F6);  // 003344F1 call 0x0030C300
    if ((c.eax & 0xFF) != 0) goto loc_003345C0;  // 003344F8 jnz 0x003345C0
    CallAt(c, 0x0031AC60, 0x00334503);  // 003344FE call 0x0031AC60
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00334503 neg al
    SetLow8(c.eax, (c.eax & 0xFF) != 0 ? 0xFFu : 0u);  // 00334505 sbb al, al (the carry of the neg)
    SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 00334507 inc al
    if ((c.eax & 0xFF) == 0) goto loc_003345C0;  // 00334509 jz 0x003345C0
    Push(c, c.esi);  // 0033450F push esi
    Push(c, 0x400u);  // 00334510 push 0x400
    CallAt(c, 0x000D1E10, 0x0033451A);  // 00334515 call 0x000D1E10
    c.esi = c.eax;  // 0033451A mov esi, eax
    c.esi = c.esi << 2u;  // 0033451C shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x00334524);  // 0033451F call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 00334524 lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x0033452C);  // 00334527 call 0x000D1EC0
    c.ecx = c.eax;  // 0033452C mov ecx, eax
    c.eax = c.esi + c.ecx * 4;  // 0033452E lea eax, [esi+ecx*4]
    c.eax = c.eax + c.ecx;  // 00334531 add eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00334533 cdq
    Push(c, c.edx);  // 00334534 push edx
    Push(c, c.eax);  // 00334535 push eax
    CallAt(c, 0x000D1610, 0x0033453B);  // 00334536 call 0x000D1610
    c.ecx = R32(0x95F480u);  // 0033453B mov ecx, [0x0095F480]
    c.esp = c.esp + 0xCu;  // 00334541 add esp, 0x0C
    W32(c.edi + 0x38u, c.eax);  // 00334544 mov [edi+0x38], eax
    c.eax = c.esp + 0x8u;  // 00334547 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0033454B push eax
    Push(c, c.ecx);  // 0033454C push ecx
    CallAt(c, 0x0032D130, 0x00334552);  // 0033454D call 0x0032D130
    Push(c, 0x1u);  // 00334552 push 0x01
    Push(c, 0x82DFEBu);  // 00334554 push 0x82DFEB
    Push(c, 0x0u);  // 00334559 push 0x00
    W8(c.edi + 0x41u, uint8_t(0x1u));  // 0033455B mov byte ptr [edi+0x41], 0x01
    c.edx = R32(0x95F900u);  // 0033455F mov edx, [0x0095F900]
    Push(c, 0x0u);  // 00334565 push 0x00
    Push(c, c.edx);  // 00334567 push edx
    c.eax = c.esp + 0x1Cu;  // 00334568 lea eax, [esp+0x1C]
    CallAt(c, 0x003319E0, 0x00334571);  // 0033456C call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334571 mov eax, [0x0095F900]
    Push(c, 0x334410u);  // 00334576 push 0x334410
    Push(c, 0x82B0F4u);  // 0033457B push 0x82B0F4
    CallAt(c, 0x00012320, 0x00334585);  // 00334580 call 0x00012320
    c.eax = R32(0x95F900u);  // 00334585 mov eax, [0x0095F900]
    Push(c, 0x30D040u);  // 0033458A push 0x30D040
    Push(c, 0x82B0D8u);  // 0033458F push 0x82B0D8
    CallAt(c, 0x00012320, 0x00334599);  // 00334594 call 0x00012320
    c.eax = R32(0x95F900u);  // 00334599 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033459E mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003345A1 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003345A5 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003345A8 setnz cl
    SetLow8(c.eax, 0x1u);  // 003345AB mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003345AD mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003345B5);  // 003345B0 call 0x0031F4B0
    c.esi = Pop(c);  // 003345B5 pop esi
    SetLow8(c.eax, 0u);  // 003345B6 xor al, al
    c.edi = Pop(c);  // 003345B8 pop edi
    c.esp = c.esp + 0x200u;  // 003345B9 add esp, 0x200
    return Ret(c);  // 003345BF ret
loc_003345C0:
    SetLow8(c.eax, 0x1u);  // 003345C0 mov al, 0x01
    c.edi = Pop(c);  // 003345C2 pop edi
    c.esp = c.esp + 0x200u;  // 003345C3 add esp, 0x200
    return Ret(c);  // 003345C9 ret
}

// MemDlg_CheckSaveDevice (003345D0)
// MemDlg_CheckSaveDevice (eax the device status; the "device found" flag, ret 4): true (al 1) unless the status is
// -2 or no device was found; then the "no storage" dialog (0x82ad74) shown with its continue (0x334410) and retry
// (0x82af70: 0x338470) buttons, the first selected, and false
void MemDlg_CheckSaveDevice(X86Context& c) {
    uint32_t ua = 0;
    if (c.eax == 0xFFFFFFFEu) goto loc_003345E2;  // 003345D3 jz 0x003345E2
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 003345D5 mov al, byte ptr [esp+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003345E2;  // 003345DB jz 0x003345E2
    SetLow8(c.eax, 0x1u);  // 003345DD mov al, 0x01
    return Ret(c, 0x4);  // 003345DF ret 0x04
loc_003345E2:
    c.eax = R32(0x95F900u);  // 003345E2 mov eax, [0x0095F900]
    Push(c, c.esi);  // 003345E7 push esi
    Push(c, c.edi);  // 003345E8 push edi
    Push(c, 0x1u);  // 003345E9 push 0x01
    Push(c, 0x82DFEBu);  // 003345EB push 0x82DFEB
    Push(c, 0x0u);  // 003345F0 push 0x00
    Push(c, 0x0u);  // 003345F2 push 0x00
    Push(c, c.eax);  // 003345F4 push eax
    c.eax = 0x82AD74u;  // 003345F5 mov eax, 0x82AD74
    CallAt(c, 0x003319E0, 0x003345FF);  // 003345FA call 0x003319E0
    c.eax = R32(0x95F900u);  // 003345FF mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334604 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334607 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033460B mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033460E setnz cl
    Push(c, 0x82B0F4u);  // 00334611 push 0x82B0F4
    c.esi = R32(c.edx + c.ecx * 4);  // 00334616 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00334619 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033461C mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0033461F mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00334622 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00334627);  // 00334624 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00334627 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x334410u);  // 0033462A mov dword ptr [esi+eax*4+0x38], 0x334410
    c.ecx = R32(c.esi + 0x34u);  // 00334632 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00334635 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00334638 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0033463B mov eax, [ecx]
    Push(c, 0x0u);  // 0033463D push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00334642);  // 0033463F call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00334642 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00334645 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033464A mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033464D xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334651 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334654 setnz cl
    Push(c, 0x82AF70u);  // 00334657 push 0x82AF70
    c.esi = R32(c.edx + c.ecx * 4);  // 0033465C mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 0033465F mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00334662 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00334665 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00334668 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0033466D);  // 0033466A call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0033466D mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x338470u);  // 00334670 mov dword ptr [esi+eax*4+0x38], 0x338470
    c.ecx = R32(c.esi + 0x34u);  // 00334678 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 0033467B mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0033467E mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00334681 mov eax, [ecx]
    Push(c, 0x0u);  // 00334683 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00334688);  // 00334685 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00334688 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 0033468B mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334690 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334693 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334697 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033469A setnz cl
    SetLow8(c.eax, 0x1u);  // 0033469D mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0033469F mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003346A7);  // 003346A2 call 0x0031F4B0
    c.edi = Pop(c);  // 003346A7 pop edi
    SetLow8(c.eax, 0u);  // 003346A8 xor al, al
    c.esi = Pop(c);  // 003346AA pop esi
    return Ret(c, 0x4);  // 003346AB ret 0x04
}

// MemDlg_CheckFreeSpace2 (00335460)
// MemDlg_CheckFreeSpace2: with room (as above) the save menu's warning (0x312870) shown unless 0x8dd1d0, and true;
// else the dialog with its continue (0x31b2e0) and back (0x82b0d8: 0x335410) buttons, and false
void MemDlg_CheckFreeSpace2(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x200u;  // 00335460 sub esp, 0x200
    CallAt(c, 0x0030C300, 0x0033546B);  // 00335466 call 0x0030C300
    if ((c.eax & 0xFF) != 0) goto loc_0033552B;  // 0033546D jnz 0x0033552B
    CallAt(c, 0x0031AC60, 0x00335478);  // 00335473 call 0x0031AC60
    if ((c.eax & 0xFF) != 0) goto loc_0033552B;  // 0033547A jnz 0x0033552B
    Push(c, c.esi);  // 00335480 push esi
    Push(c, c.edi);  // 00335481 push edi
    Push(c, 0x400u);  // 00335482 push 0x400
    CallAt(c, 0x000D1E10, 0x0033548C);  // 00335487 call 0x000D1E10
    c.esi = c.eax;  // 0033548C mov esi, eax
    c.esi = c.esi << 2u;  // 0033548E shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x00335496);  // 00335491 call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 00335496 lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x0033549E);  // 00335499 call 0x000D1EC0
    c.ecx = c.eax;  // 0033549E mov ecx, eax
    c.eax = c.esi + c.ecx * 4;  // 003354A0 lea eax, [esi+ecx*4]
    c.eax = c.eax + c.ecx;  // 003354A3 add eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 003354A5 cdq
    Push(c, c.edx);  // 003354A6 push edx
    Push(c, c.eax);  // 003354A7 push eax
    CallAt(c, 0x000D1610, 0x003354AD);  // 003354A8 call 0x000D1610
    c.ecx = R32(0x95F480u);  // 003354AD mov ecx, [0x0095F480]
    c.esp = c.esp + 0xCu;  // 003354B3 add esp, 0x0C
    c.eax = c.esp + 0x8u;  // 003354B6 lea eax, [esp+0x08]
    Push(c, c.eax);  // 003354BA push eax
    Push(c, c.ecx);  // 003354BB push ecx
    CallAt(c, 0x0032D130, 0x003354C1);  // 003354BC call 0x0032D130
    c.edx = R32(0x95F900u);  // 003354C1 mov edx, [0x0095F900]
    Push(c, 0x1u);  // 003354C7 push 0x01
    Push(c, 0x82DFEBu);  // 003354C9 push 0x82DFEB
    Push(c, 0x0u);  // 003354CE push 0x00
    Push(c, 0x0u);  // 003354D0 push 0x00
    Push(c, c.edx);  // 003354D2 push edx
    c.eax = c.esp + 0x1Cu;  // 003354D3 lea eax, [esp+0x1C]
    CallAt(c, 0x003319E0, 0x003354DC);  // 003354D7 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003354DC mov eax, [0x0095F900]
    Push(c, 0x31B2E0u);  // 003354E1 push 0x31B2E0
    Push(c, 0x82B0F4u);  // 003354E6 push 0x82B0F4
    CallAt(c, 0x00012320, 0x003354F0);  // 003354EB call 0x00012320
    c.eax = R32(0x95F900u);  // 003354F0 mov eax, [0x0095F900]
    Push(c, 0x335410u);  // 003354F5 push 0x335410
    Push(c, 0x82B0D8u);  // 003354FA push 0x82B0D8
    CallAt(c, 0x00012320, 0x00335504);  // 003354FF call 0x00012320
    c.eax = R32(0x95F900u);  // 00335504 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00335509 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033550C xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00335510 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00335513 setnz cl
    SetLow8(c.eax, 0x1u);  // 00335516 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00335518 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00335520);  // 0033551B call 0x0031F4B0
    c.edi = Pop(c);  // 00335520 pop edi
    SetLow8(c.eax, 0u);  // 00335521 xor al, al
    c.esi = Pop(c);  // 00335523 pop esi
    c.esp = c.esp + 0x200u;  // 00335524 add esp, 0x200
    return Ret(c);  // 0033552A ret
loc_0033552B:
    SetLow8(c.eax, uint32_t(R8(0x8DD1D0u)));  // 0033552B mov al, byte ptr [0x008DD1D0]
    if ((c.eax & 0xFF) == 0) {  // 00335532 jnz 0x00335539
        CallAt(c, 0x00312870, 0x00335539);  // 00335534 call 0x00312870
    }
    SetLow8(c.eax, 0x1u);  // 00335539 mov al, 0x01
    c.esp = c.esp + 0x200u;  // 0033553B add esp, 0x200
    return Ret(c);  // 00335541 ret
}

// UIScreenMgr_PadBitToButton (0030EB40)
// the UI button of a pad bit (eax): 1 -> 15, 4 -> 3, 8 -> 1, 0x10 -> 0, 0x20 -> 2, 0x40 -> 5, 0x80 -> 6, 0x100 -> 4,
// 0x200 -> 7, 0x400 -> 9, 0x800 -> 8, 0x1000 -> 11, 0x2000 -> 10, anything else 14
void UIScreenMgr_PadBitToButton(X86Context& c) {
    if (int32_t(c.eax) > int32_t(0x80u)) goto loc_0030EB84;  // 0030EB45 jnle 0x0030EB84
    if (c.eax == 0x80u) goto loc_0030EB7E;  // 0030EB47 jz 0x0030EB7E
    c.eax = c.eax - 1u;  // 0030EB49 dec eax
    if (c.eax > 0x3Fu) goto loc_0030EBC8;  // 0030EB4D jnbe 0x0030EBC8
    c.eax = uint32_t(R8(c.eax + 0x30EBFCu));  // 0030EB4F movzx eax, byte ptr [eax+0x30EBFC]
    switch (R32(c.eax * 4 + 0x30EBDCu)) {  // 0030EB56 jmp [eax*4+0x30EBDC]
    case 0x30EB5Du: goto loc_0030EB5D;
    case 0x30EBC8u: goto loc_0030EBC8;
    case 0x30EB69u: goto loc_0030EB69;
    case 0x30EB6Fu: goto loc_0030EB6F;
    case 0x30EB75u: goto loc_0030EB75;
    case 0x30EB78u: goto loc_0030EB78;
    case 0x30EB63u: goto loc_0030EB63;
    default: return Jump(c, R32(c.eax * 4 + 0x30EBDCu));
    }
loc_0030EB5D:
    c.eax = 0xFu;  // 0030EB5D mov eax, 0x0F
    return Ret(c);  // 0030EB62 ret
loc_0030EB63:
    c.eax = 0x5u;  // 0030EB63 mov eax, 0x05
    return Ret(c);  // 0030EB68 ret
loc_0030EB69:
    c.eax = 0x3u;  // 0030EB69 mov eax, 0x03
    return Ret(c);  // 0030EB6E ret
loc_0030EB6F:
    c.eax = 0x1u;  // 0030EB6F mov eax, 0x01
    return Ret(c);  // 0030EB74 ret
loc_0030EB75:
    c.eax = 0u;  // 0030EB75 xor eax, eax
    return Ret(c);  // 0030EB77 ret
loc_0030EB78:
    c.eax = 0x2u;  // 0030EB78 mov eax, 0x02
    return Ret(c);  // 0030EB7D ret
loc_0030EB7E:
    c.eax = 0x6u;  // 0030EB7E mov eax, 0x06
    return Ret(c);  // 0030EB83 ret
loc_0030EB84:
    if (int32_t(c.eax) <= int32_t(0x800u)) {  // 0030EB89 jnle 0x0030EBBA
        if (c.eax != 0x800u) {  // 0030EB8B jz 0x0030EBB4
            if (c.eax != 0x100u) {  // 0030EB92 jz 0x0030EBAE
                if (c.eax != 0x200u) {  // 0030EB99 jz 0x0030EBA8
                    if (c.eax != 0x400u) goto loc_0030EBC8;  // 0030EBA0 jnz 0x0030EBC8
                    c.eax = 0x9u;  // 0030EBA2 mov eax, 0x09
                    return Ret(c);  // 0030EBA7 ret
                }
                c.eax = 0x7u;  // 0030EBA8 mov eax, 0x07
                return Ret(c);  // 0030EBAD ret
            }
            c.eax = 0x4u;  // 0030EBAE mov eax, 0x04
            return Ret(c);  // 0030EBB3 ret
        }
        c.eax = 0x8u;  // 0030EBB4 mov eax, 0x08
        return Ret(c);  // 0030EBB9 ret
    }
    if (c.eax == 0x1000u) goto loc_0030EBD4;  // 0030EBBF jz 0x0030EBD4
    if (c.eax == 0x2000u) goto loc_0030EBCE;  // 0030EBC6 jz 0x0030EBCE
loc_0030EBC8:
    c.eax = 0xEu;  // 0030EBC8 mov eax, 0x0E
    return Ret(c);  // 0030EBCD ret
loc_0030EBCE:
    c.eax = 0xAu;  // 0030EBCE mov eax, 0x0A
    return Ret(c);  // 0030EBD3 ret
loc_0030EBD4:
    c.eax = 0xBu;  // 0030EBD4 mov eax, 0x0B
    return Ret(c);  // 0030EBD9 ret
}

// UIMenu_SelectFirst (0030EF50)
// the first item that does not refuse selection (vtable +0x24 returning 0 stops the walk) selected through the
// menu's +0x88 (index, 0); eax the last call's, the count, or the caller's
void UIMenu_SelectFirst(X86Context& c) {
    Push(c, c.esi);  // 0030EF50 push esi
    Push(c, c.edi);  // 0030EF51 push edi
    c.esi = c.ecx;  // 0030EF52 mov esi, ecx
    c.edi = 0u;  // 0030EF54 xor edi, edi
    if (int16_t(uint32_t(R16(c.esi + 0x26u))) <= int16_t((c.edi & 0xFFFF))) goto loc_0030EF78;  // 0030EF5A jle 0x0030EF78
    // 0030EF5C lea esp, [esp] (filler)
loc_0030EF60:
    c.eax = R32(c.esi + 0x4u);  // 0030EF60 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edi * 4);  // 0030EF63 mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx);  // 0030EF66 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0030EF6B);  // 0030EF68 call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0030EF78;  // 0030EF6D jz 0x0030EF78
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 0030EF6F movsx eax, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 0030EF73 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0030EF60;  // 0030EF76 jl 0x0030EF60
loc_0030EF78:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 0030EF78 movsx ecx, word ptr [esi+0x26]
    if (int32_t(c.edi) < int32_t(c.ecx)) {  // 0030EF7E jnl 0x0030EF8D
        c.edx = R32(c.esi);  // 0030EF80 mov edx, [esi]
        Push(c, 0x0u);  // 0030EF82 push 0x00
        Push(c, c.edi);  // 0030EF84 push edi
        c.ecx = c.esi;  // 0030EF85 mov ecx, esi
        CallAt(c, R32(c.edx + 0x88u), 0x0030EF8D);  // 0030EF87 call [edx+0x88]
    }
    c.edi = Pop(c);  // 0030EF8D pop edi
    c.esi = Pop(c);  // 0030EF8E pop esi
    return Ret(c);  // 0030EF8F ret
}

// UIMenu_SetSelection (0030F020)
// a menu's selection set (ecx the menu, the index on the stack; the second argument is not read): unless the menu is
// locked (+0x30), every item (+4, count +0x26 a short) told whether it is the selected one (vtable +0x1c,
// (selected, 1)) and recoloured (+0x94), then the index stored (+0x22). eax the last recolour's, else the caller's
// with its low byte the lock
void UIMenu_SetSelection(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0030F020 push edi
    c.edi = c.ecx;  // 0030F021 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x30u)));  // 0030F023 mov al, byte ptr [edi+0x30]
    if ((c.eax & 0xFF) != 0) goto loc_0030F07D;  // 0030F028 jnz 0x0030F07D
    Push(c, c.ebx);  // 0030F02A push ebx
    c.ebx = 0u;  // 0030F02B xor ebx, ebx
    ua = uint32_t(R16(c.edi + 0x26u)); ub = (c.ebx & 0xFFFF);
    Push(c, c.ebp);  // 0030F031 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0030F032 mov ebp, [esp+0x10]
    if (int16_t(ua) <= int16_t(ub)) goto loc_0030F077;  // 0030F036 jle 0x0030F077
    Push(c, c.esi);  // 0030F038 push esi
    // 0030F039 lea esp, [esp] (filler)
loc_0030F040:
    c.eax = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 0030F040 movsx eax, bx
    c.esi = c.eax * 4;  // 0030F043 lea esi, [eax*4]
    ua = c.eax; ub = c.ebp;
    c.eax = R32(c.edi + 0x4u);  // 0030F04C mov eax, [edi+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0030F04F mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0030F052 mov edx, [ecx]
    Push(c, 0x1u);  // 0030F054 push 0x01
    if (ua == ub) {  // 0030F056 jnz 0x0030F05C
        Push(c, 0x1u);  // 0030F058 push 0x01
        goto loc_0030F05E;  // 0030F05A jmp 0x0030F05E
    }
    Push(c, 0x0u);  // 0030F05C push 0x00
loc_0030F05E:
    CallAt(c, R32(c.edx + 0x1Cu), 0x0030F061);  // 0030F05E call [edx+0x1C]
    c.eax = R32(c.edi + 0x4u);  // 0030F061 mov eax, [edi+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0030F064 mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0030F067 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x94u), 0x0030F06F);  // 0030F069 call [edx+0x94]
    c.ebx = c.ebx + 1u;  // 0030F06F inc ebx
    if (int16_t((c.ebx & 0xFFFF)) < int16_t(uint32_t(R16(c.edi + 0x26u)))) goto loc_0030F040;  // 0030F074 jl 0x0030F040
    c.esi = Pop(c);  // 0030F076 pop esi
loc_0030F077:
    W16(c.edi + 0x22u, uint16_t((c.ebp & 0xFFFF)));  // 0030F077 mov word ptr [edi+0x22], bp
    c.ebp = Pop(c);  // 0030F07B pop ebp
    c.ebx = Pop(c);  // 0030F07C pop ebx
loc_0030F07D:
    c.edi = Pop(c);  // 0030F07D pop edi
    return Ret(c, 0x8);  // 0030F07E ret 0x08
}

// UI_MatchButtonToken (0030F9B0)
// UI_MatchButtonToken: whether text starts with token (eax), an upper case letter of the text matching its lower
// case in the token: then *value_out = value and *length_out = the token's length. al the answer over the length in
// eax; ecx and edx as the game's compare leaves them
void UI_MatchButtonToken(X86Context& c) {
    Push(c, c.ebx);  // 0030F9B0 push ebx
    Push(c, c.ebp);  // 0030F9B1 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0030F9B2 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0030F9B6 push esi
    Push(c, c.edi);  // 0030F9B7 push edi
    c.edi = c.eax;  // 0030F9B8 mov edi, eax
    c.esi = c.ecx;  // 0030F9BA mov esi, ecx
    c.edx = c.eax + 0x1u;  // 0030F9BC lea edx, [eax+0x01]
loc_0030F9C0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0030F9C0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0030F9C2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0030F9C0;  // 0030F9C5 jnz 0x0030F9C0
    c.eax = c.eax - c.edx;  // 0030F9C7 sub eax, edx
    c.ebx = 0u;  // 0030F9C9 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_0030FA06;  // 0030F9CD jle 0x0030FA06
    c.edi = c.edi - c.esi;  // 0030F9CF sub edi, esi
loc_0030F9D1:
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 0030F9D1 mov cl, byte ptr [esi]
    SetLow8(c.edx, uint32_t(R8(c.edi + c.esi * 1)));  // 0030F9D3 mov dl, byte ptr [edi+esi*1]
    if ((c.ecx & 0xFF) == (c.edx & 0xFF)) goto loc_0030F9F8;  // 0030F9D8 jz 0x0030F9F8
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_0030F9F1;  // 0030F9DD jl 0x0030F9F1
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_0030F9F1;  // 0030F9E2 jnle 0x0030F9F1
    c.ecx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 0030F9E4 movsx ecx, cl
    c.edx = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 0030F9E7 movsx edx, dl
    c.ecx = c.ecx + 0x20u;  // 0030F9EA add ecx, 0x20
    if (c.edx == c.ecx) goto loc_0030FA00;  // 0030F9EF jz 0x0030FA00
loc_0030F9F1:
    c.edi = Pop(c);  // 0030F9F1 pop edi
    c.esi = Pop(c);  // 0030F9F2 pop esi
    c.ebp = Pop(c);  // 0030F9F3 pop ebp
    SetLow8(c.eax, 0u);  // 0030F9F4 xor al, al
    c.ebx = Pop(c);  // 0030F9F6 pop ebx
    return Ret(c);  // 0030F9F7 ret
loc_0030F9F8:
    if ((c.ecx & 0xFF) != 0) goto loc_0030FA00;  // 0030F9FA jnz 0x0030FA00
    if ((c.edx & 0xFF) == 0) goto loc_0030FA06;  // 0030F9FE jz 0x0030FA06
loc_0030FA00:
    c.ebx = c.ebx + 1u;  // 0030FA00 inc ebx
    c.esi = c.esi + 1u;  // 0030FA01 inc esi
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_0030F9D1;  // 0030FA04 jl 0x0030F9D1
loc_0030FA06:
    c.ecx = R32(c.esp + 0x18u);  // 0030FA06 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0030FA0A mov edx, [esp+0x14]
    c.edi = Pop(c);  // 0030FA0E pop edi
    c.esi = Pop(c);  // 0030FA0F pop esi
    W32(c.edx, c.ecx);  // 0030FA10 mov [edx], ecx
    W32(c.ebp, c.eax);  // 0030FA12 mov [ebp], eax
    c.ebp = Pop(c);  // 0030FA15 pop ebp
    SetLow8(c.eax, 0x1u);  // 0030FA16 mov al, 0x01
    c.ebx = Pop(c);  // 0030FA18 pop ebx
    return Ret(c);  // 0030FA19 ret
}

// DialogMgr_Update (00331C50)
// DialogMgr_Update (thiscall; the time on the stack, ret 4): the current dialog updated (+0x30), the manager's own
// update (+0x14), the contents' pause overlay (CL_UpdatePauseOverlay, esi the contents), then the manager drawn
// (+0x20) with 1 while the front end (0x95f8f8) exists, else 4; eax that call's
void DialogMgr_Update(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00331C50 push esi
    c.esi = R32(c.esp + 0x8u);  // 00331C51 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00331C55 push edi
    c.edi = c.ecx;  // 00331C56 mov edi, ecx
    c.eax = R32(c.edi + 0xCu);  // 00331C58 mov eax, [edi+0x0C]
    if (int32_t(c.eax) < 0) goto loc_00331C75;  // 00331C5D jl 0x00331C75
    c.ecx = R32(c.edi + 0x4u);  // 00331C5F mov ecx, [edi+0x04]
    if (R32(c.ecx + c.eax * 4) == 0x0u) goto loc_00331C75;  // 00331C66 jz 0x00331C75
    c.edx = c.eax;  // 00331C68 mov edx, eax
    c.eax = c.ecx;  // 00331C6A mov eax, ecx
    c.ecx = R32(c.eax + c.edx * 4);  // 00331C6C mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx);  // 00331C6F mov edx, [ecx]
    Push(c, c.esi);  // 00331C71 push esi
    CallAt(c, R32(c.edx + 0x30u), 0x00331C75);  // 00331C72 call [edx+0x30]
loc_00331C75:
    c.eax = R32(c.edi);  // 00331C75 mov eax, [edi]
    c.ecx = c.edi;  // 00331C77 mov ecx, edi
    CallAt(c, R32(c.eax + 0x14u), 0x00331C7C);  // 00331C79 call [eax+0x14]
    Push(c, c.esi);  // 00331C7C push esi
    c.esi = R32(c.edi + 0x1Cu);  // 00331C7D mov esi, [edi+0x1C]
    CallAt(c, 0x0032DF90, 0x00331C85);  // 00331C80 call 0x0032DF90
    c.eax = R32(0x95F8F8u);  // 00331C85 mov eax, [0x0095F8F8]
    ua = c.eax;
    c.ecx = c.edi;  // 00331C8C mov ecx, edi
    if (ua != 0) {  // 00331C8E jz 0x00331C9C
        c.edx = R32(c.edi);  // 00331C90 mov edx, [edi]
        Push(c, 0x1u);  // 00331C92 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x00331C97);  // 00331C94 call [edx+0x20]
        c.edi = Pop(c);  // 00331C97 pop edi
        c.esi = Pop(c);  // 00331C98 pop esi
        return Ret(c, 0x4);  // 00331C99 ret 0x04
    }
    c.eax = R32(c.edi);  // 00331C9C mov eax, [edi]
    Push(c, 0x4u);  // 00331C9E push 0x04
    CallAt(c, R32(c.eax + 0x20u), 0x00331CA3);  // 00331CA0 call [eax+0x20]
    c.edi = Pop(c);  // 00331CA3 pop edi
    c.esi = Pop(c);  // 00331CA4 pop esi
    return Ret(c, 0x4);  // 00331CA5 ret 0x04
}

// DialogMgr_Construct (00331CB0)
// DialogMgr_Construct: a screen manager of 2 (vtable 0x0082881c, +0x1a on) with its cleared 0x48-byte state (+0x1c)
// and two dialogs added
void DialogMgr_Construct(X86Context& c) {
    Push(c, c.ebx);  // 00331CB0 push ebx
    Push(c, c.esi);  // 00331CB1 push esi
    c.esi = c.eax;  // 00331CB2 mov esi, eax
    c.ebx = 0u;  // 00331CB4 xor ebx, ebx
    Push(c, c.ebx);  // 00331CB6 push ebx
    c.eax = 0x2u;  // 00331CB7 mov eax, 0x02
    CallAt(c, 0x003147D0, 0x00331CC1);  // 00331CBC call 0x003147D0
    Push(c, 0x48u);  // 00331CC1 push 0x48
    W32(c.esi, 0x82881Cu);  // 00331CC3 mov dword ptr [esi], 0x82881C
    W8(c.esi + 0x1Au, uint8_t(0x1u));  // 00331CC9 mov byte ptr [esi+0x1A], 0x01
    CallAt(c, 0x00042C10, 0x00331CD2);  // 00331CCD call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00331CD2 add esp, 0x04
    if (c.eax != c.ebx) {  // 00331CD7 jz 0x00331D11
        c.xmm[0] = X86Xmm{};  // 00331CD9 xorps xmm0, xmm0
        W32(c.eax, c.ebx);  // 00331CDC mov [eax], ebx
        W32(c.eax + 0x4u, c.ebx);  // 00331CDE mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebx);  // 00331CE1 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 00331CE4 mov [eax+0x0C], ebx
        W32(c.eax + 0x3Cu, c.xmm[0].u[0]);  // 00331CE7 movss [eax+0x3C], xmm0
        W32(c.eax + 0x40u, c.xmm[0].u[0]);  // 00331CEC movss [eax+0x40], xmm0
        W8(c.eax + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00331CF1 mov byte ptr [eax+0x44], bl
        W32(c.eax + 0x30u, c.ebx);  // 00331CF4 mov [eax+0x30], ebx
        W32(c.eax + 0x10u, c.ebx);  // 00331CF7 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebx);  // 00331CFA mov [eax+0x14], ebx
        W32(c.eax + 0x24u, c.ebx);  // 00331CFD mov [eax+0x24], ebx
        W32(c.eax + 0x28u, c.ebx);  // 00331D00 mov [eax+0x28], ebx
        W32(c.eax + 0x2Cu, c.ebx);  // 00331D03 mov [eax+0x2C], ebx
        W8(c.eax + 0x45u, uint8_t((c.ebx & 0xFF)));  // 00331D06 mov byte ptr [eax+0x45], bl
        W32(c.eax + 0x1Cu, c.ebx);  // 00331D09 mov [eax+0x1C], ebx
        W32(c.eax + 0x20u, c.ebx);  // 00331D0C mov [eax+0x20], ebx
        goto loc_00331D13;  // 00331D0F jmp 0x00331D13
    }
    c.eax = 0u;  // 00331D11 xor eax, eax
loc_00331D13:
    Push(c, 0x5Cu);  // 00331D13 push 0x5C
    W32(c.esi + 0x1Cu, c.eax);  // 00331D15 mov [esi+0x1C], eax
    CallAt(c, 0x00042C10, 0x00331D1D);  // 00331D18 call 0x00042C10
    c.ecx = c.eax;  // 00331D1D mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00331D1F add esp, 0x04
    if (c.ecx != c.ebx) {  // 00331D24 jz 0x00331D2F
        c.eax = c.esi;  // 00331D26 mov eax, esi
        CallAt(c, 0x00331920, 0x00331D2D);  // 00331D28 call 0x00331920
        goto loc_00331D31;  // 00331D2D jmp 0x00331D31
    }
    c.eax = 0u;  // 00331D2F xor eax, eax
loc_00331D31:
    c.ecx = R32(c.esi + 0x14u);  // 00331D31 mov ecx, [esi+0x14]
    c.edx = R32(c.esi + 0x4u);  // 00331D34 mov edx, [esi+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00331D37 mov [edx+ecx*4], eax
    c.eax = R32(c.esi + 0x14u);  // 00331D3A mov eax, [esi+0x14]
    c.eax = c.eax + 1u;  // 00331D3D inc eax
    Push(c, 0x5Cu);  // 00331D3E push 0x5C
    W32(c.esi + 0x14u, c.eax);  // 00331D40 mov [esi+0x14], eax
    CallAt(c, 0x00042C10, 0x00331D48);  // 00331D43 call 0x00042C10
    c.ecx = c.eax;  // 00331D48 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00331D4A add esp, 0x04
    if (c.ecx != c.ebx) {  // 00331D4F jz 0x00331D5A
        c.eax = c.esi;  // 00331D51 mov eax, esi
        CallAt(c, 0x00331920, 0x00331D58);  // 00331D53 call 0x00331920
        goto loc_00331D5C;  // 00331D58 jmp 0x00331D5C
    }
    c.eax = 0u;  // 00331D5A xor eax, eax
loc_00331D5C:
    c.ecx = R32(c.esi + 0x14u);  // 00331D5C mov ecx, [esi+0x14]
    c.edx = R32(c.esi + 0x4u);  // 00331D5F mov edx, [esi+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00331D62 mov [edx+ecx*4], eax
    W32(c.esi + 0x14u, R32(c.esi + 0x14u) + 1u);  // 00331D65 inc [esi+0x14]
    W8(c.esi + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00331D68 mov byte ptr [esi+0x20], bl
    c.eax = c.esi;  // 00331D6B mov eax, esi
    c.esi = Pop(c);  // 00331D6D pop esi
    c.ebx = Pop(c);  // 00331D6E pop ebx
    return Ret(c);  // 00331D6F ret
}

// UIRoot_Construct (00331E90)
// UIRoot_Construct (vtable 0x0082a5f4): its table at +0x54 set up (0x00312f60), every field cleared, +0x47 on,
// +0x50 -1, and its 0x3c-byte empty menu (vtable 0x00829280) made at +0x24
void UIRoot_Construct(X86Context& c) {
    Push(c, c.ebx);  // 00331E90 push ebx
    c.eax = c.esi + 0x54u;  // 00331E91 lea eax, [esi+0x54]
    W32(c.esi, 0x82A5F4u);  // 00331E94 mov dword ptr [esi], 0x82A5F4
    CallAt(c, 0x00312F60, 0x00331E9F);  // 00331E9A call 0x00312F60
    c.xmm[0] = X86Xmm{};  // 00331E9F xorps xmm0, xmm0
    c.ebx = 0u;  // 00331EA2 xor ebx, ebx
    W32(c.esi + 0x28u, c.ebx);  // 00331EA4 mov [esi+0x28], ebx
    W32(c.esi + 0x2Cu, c.ebx);  // 00331EA7 mov [esi+0x2C], ebx
    W32(c.esi + 0x30u, c.ebx);  // 00331EAA mov [esi+0x30], ebx
    W8(c.esi + 0x43u, uint8_t((c.ebx & 0xFF)));  // 00331EAD mov byte ptr [esi+0x43], bl
    W32(c.esi + 0x34u, c.ebx);  // 00331EB0 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00331EB3 movss [esi+0x38], xmm0
    W8(c.esi + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00331EB8 mov byte ptr [esi+0x48], bl
    W8(c.esi + 0x49u, uint8_t((c.ebx & 0xFF)));  // 00331EBB mov byte ptr [esi+0x49], bl
    W32(c.esi + 0x444u, c.xmm[0].u[0]);  // 00331EBE movss [esi+0x444], xmm0
    W8(c.esi + 0x45u, uint8_t((c.ebx & 0xFF)));  // 00331EC6 mov byte ptr [esi+0x45], bl
    W8(c.esi + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00331EC9 mov byte ptr [esi+0x44], bl
    W8(c.esi + 0x4Au, uint8_t((c.ebx & 0xFF)));  // 00331ECC mov byte ptr [esi+0x4A], bl
    W8(c.esi + 0x4Bu, uint8_t((c.ebx & 0xFF)));  // 00331ECF mov byte ptr [esi+0x4B], bl
    W8(c.esi + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00331ED2 mov byte ptr [esi+0x4C], bl
    W8(c.esi + 0x4Du, uint8_t((c.ebx & 0xFF)));  // 00331ED5 mov byte ptr [esi+0x4D], bl
    W8(c.esi + 0x46u, uint8_t((c.ebx & 0xFF)));  // 00331ED8 mov byte ptr [esi+0x46], bl
    W8(c.esi + 0x4Fu, uint8_t((c.ebx & 0xFF)));  // 00331EDB mov byte ptr [esi+0x4F], bl
    W8(c.esi + 0x4Eu, uint8_t((c.ebx & 0xFF)));  // 00331EDE mov byte ptr [esi+0x4E], bl
    W8(c.esi + 0x47u, uint8_t(0x1u));  // 00331EE1 mov byte ptr [esi+0x47], 0x01
    W32(c.esi + 0x50u, 0xFFFFFFFFu);  // 00331EE5 mov dword ptr [esi+0x50], 0xFFFFFFFF
    c.eax = 0u;  // 00331EEC xor eax, eax
    c.ecx = c.esi + 0x4u;  // 00331EEE lea ecx, [esi+0x04]
loc_00331EF1:
    W32(c.ecx, c.ebx);  // 00331EF1 mov [ecx], ebx
    W8(c.esi + c.eax * 1 + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00331EF3 mov byte ptr [esi+eax*1+0x3C], bl
    c.eax = c.eax + 1u;  // 00331EF7 inc eax
    c.ecx = c.ecx + 0x4u;  // 00331EF8 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x7u)) goto loc_00331EF1;  // 00331EFE jl 0x00331EF1
    Push(c, 0x3Cu);  // 00331F00 push 0x3C
    CallAt(c, 0x00042C10, 0x00331F07);  // 00331F02 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00331F07 add esp, 0x04
    if (c.eax != c.ebx) {  // 00331F0C jz 0x00331F5E
        W32(c.eax + 0x2Cu, c.ebx);  // 00331F0E mov [eax+0x2C], ebx
        W32(c.eax + 0xCu, c.ebx);  // 00331F11 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 00331F14 mov [eax+0x10], ebx
        W16(c.eax + 0x26u, uint16_t((c.ebx & 0xFFFF)));  // 00331F17 mov word ptr [eax+0x26], bx
        W32(c.eax + 0x14u, c.ebx);  // 00331F1B mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.ebx);  // 00331F1E mov [eax+0x18], ebx
        W16(c.eax + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 00331F21 mov word ptr [eax+0x2A], bx
        W32(c.eax + 0x4u, c.ebx);  // 00331F25 mov [eax+0x04], ebx
        W16(c.eax + 0x20u, uint16_t((c.ebx & 0xFFFF)));  // 00331F28 mov word ptr [eax+0x20], bx
        W32(c.eax + 0x8u, c.ebx);  // 00331F2C mov [eax+0x08], ebx
        W8(c.eax + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00331F2F mov byte ptr [eax+0x30], bl
        W8(c.eax + 0x33u, uint8_t((c.ebx & 0xFF)));  // 00331F32 mov byte ptr [eax+0x33], bl
        W32(c.eax + 0x34u, c.ebx);  // 00331F35 mov [eax+0x34], ebx
        W32(c.eax + 0x38u, c.ebx);  // 00331F38 mov [eax+0x38], ebx
        W16(c.eax + 0x28u, uint16_t(0x1u));  // 00331F3B mov word ptr [eax+0x28], 0x01
        W16(c.eax + 0x22u, uint16_t(0xFFFFu));  // 00331F41 mov word ptr [eax+0x22], 0xFFFF
        W16(c.eax + 0x24u, uint16_t(0xFFFFu));  // 00331F47 mov word ptr [eax+0x24], 0xFFFF
        W8(c.eax + 0x31u, uint8_t(0x1u));  // 00331F4D mov byte ptr [eax+0x31], 0x01
        W32(c.eax, 0x829280u);  // 00331F51 mov dword ptr [eax], 0x829280
        W32(c.esi + 0x24u, c.eax);  // 00331F57 mov [esi+0x24], eax
        c.eax = c.esi;  // 00331F5A mov eax, esi
        c.ebx = Pop(c);  // 00331F5C pop ebx
        return Ret(c);  // 00331F5D ret
    }
    W32(c.esi + 0x24u, c.ebx);  // 00331F5E mov [esi+0x24], ebx
    c.eax = c.esi;  // 00331F61 mov eax, esi
    c.ebx = Pop(c);  // 00331F63 pop ebx
    return Ret(c);  // 00331F64 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00313CE0) { decomp::exact::UIScreenMgr_Update(ctx); }
DECOMP_FUNC(003148B0) { decomp::exact::UIGridMenu_Move(ctx); }
DECOMP_FUNC(00314920) { decomp::exact::UIGridMenu_Move_00314920(ctx); }
DECOMP_FUNC(00314990) { decomp::exact::UIGridMenu_Move_00314990(ctx); }
DECOMP_FUNC(00314A00) { decomp::exact::UIGridMenu_Move_00314A00(ctx); }
DECOMP_FUNC(00314E70) { decomp::exact::UIMenu_ScrollTo(ctx); }
DECOMP_FUNC(00315360) { decomp::exact::UI_SetFontByName(ctx); }
DECOMP_FUNC(0032E540) { decomp::exact::UIOptionItem_Next(ctx); }
DECOMP_FUNC(0032E5E0) { decomp::exact::UIOptionItem_Dtor(ctx); }
DECOMP_FUNC(0032E6A0) { decomp::exact::UIScreenMgr_SetActiveScreen(ctx); }
DECOMP_FUNC(0032E7A0) { decomp::exact::UIMenu_PlaySelectSoundIfIdle(ctx); }
DECOMP_FUNC(0032E8F0) { decomp::exact::UIMenu_PlaySelectSound(ctx); }
DECOMP_FUNC(0032EAB0) { decomp::exact::UIMenu_Dtor(ctx); }
DECOMP_FUNC(00331DC0) { decomp::exact::UIGridMenu_Init(ctx); }
DECOMP_FUNC(00333E20) { decomp::exact::MemDlg_CheckFreeSpace3(ctx); }
DECOMP_FUNC(003344E0) { decomp::exact::MemDlg_CheckFreeSpace(ctx); }
DECOMP_FUNC(003345D0) { decomp::exact::MemDlg_CheckSaveDevice(ctx); }
DECOMP_FUNC(00335460) { decomp::exact::MemDlg_CheckFreeSpace2(ctx); }
DECOMP_FUNC(0030EB40) { decomp::exact::UIScreenMgr_PadBitToButton(ctx); }
DECOMP_FUNC(0030EF50) { decomp::exact::UIMenu_SelectFirst(ctx); }
DECOMP_FUNC(0030F020) { decomp::exact::UIMenu_SetSelection(ctx); }
DECOMP_FUNC(0030F9B0) { decomp::exact::UI_MatchButtonToken(ctx); }
DECOMP_FUNC(00331C50) { decomp::exact::DialogMgr_Update(ctx); }
DECOMP_FUNC(00331CB0) { decomp::exact::DialogMgr_Construct(ctx); }
DECOMP_FUNC(00331E90) { decomp::exact::UIRoot_Construct(ctx); }
