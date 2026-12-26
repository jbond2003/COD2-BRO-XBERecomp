// qcommon/common: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Cvar_InfoString_Big (002995F0)
// Cvar_InfoString_Big: the same into the big info string at 0x0093fd78 (Info_SetValueForKey_Big 0x002afdb0: the
// name in eax, the buffer and the value on the stack)
void Cvar_InfoString_Big(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002995F0 push esi
    c.esi = R32(0x93FCECu);  // 002995F1 mov esi, [0x0093FCEC]
    ua = c.esi;
    W8(0x93FD78u, uint8_t(0x0u));  // 002995F9 mov byte ptr [0x0093FD78], 0x00
    if (ua == 0) goto loc_00299621;  // 00299600 jz 0x00299621
loc_00299602:
    if ((R32(c.esi + 0x10u) & c.edi) != 0) {  // 00299605 jz 0x0029961A
        c.eax = R32(c.esi + 0x4u);  // 00299607 mov eax, [esi+0x04]
        Push(c, c.eax);  // 0029960A push eax
        c.eax = R32(c.esi);  // 0029960B mov eax, [esi]
        Push(c, 0x93FD78u);  // 0029960D push 0x93FD78
        CallAt(c, 0x002AFDB0, 0x00299617);  // 00299612 call 0x002AFDB0
        c.esp = c.esp + 0x8u;  // 00299617 add esp, 0x08
    }
    c.esi = R32(c.esi + 0x24u);  // 0029961A mov esi, [esi+0x24]
    if (c.esi != 0) goto loc_00299602;  // 0029961F jnz 0x00299602
loc_00299621:
    c.eax = 0x93FD78u;  // 00299621 mov eax, 0x93FD78
    c.esi = Pop(c);  // 00299626 pop esi
    return Ret(c);  // 00299627 ret
}

// Cvar_InfoString (00299630)
// Cvar_InfoString: the cvars (list at 0x0093fcec, linked through +0x24) with any of bit in their flags (+0x10) put
// into an info string (Info_SetValueForKey 0x002aff40: the buffer on the stack, the name +0 in ecx, the value +4 in
// eax), a static buffer at 0x0093f818 emptied first and returned
void Cvar_InfoString(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00299630 push esi
    c.esi = R32(0x93FCECu);  // 00299631 mov esi, [0x0093FCEC]
    ua = c.esi;
    W8(0x93F818u, uint8_t(0x0u));  // 00299639 mov byte ptr [0x0093F818], 0x00
    if (ua == 0) goto loc_00299660;  // 00299640 jz 0x00299660
loc_00299642:
    if ((R32(c.esi + 0x10u) & c.edi) != 0) {  // 00299645 jz 0x00299659
        c.eax = R32(c.esi + 0x4u);  // 00299647 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0029964A mov ecx, [esi]
        Push(c, 0x93F818u);  // 0029964C push 0x93F818
        CallAt(c, 0x002AFF40, 0x00299656);  // 00299651 call 0x002AFF40
        c.esp = c.esp + 0x4u;  // 00299656 add esp, 0x04
    }
    c.esi = R32(c.esi + 0x24u);  // 00299659 mov esi, [esi+0x24]
    if (c.esi != 0) goto loc_00299642;  // 0029965E jnz 0x00299642
loc_00299660:
    c.eax = 0x93F818u;  // 00299660 mov eax, 0x93F818
    c.esi = Pop(c);  // 00299665 pop esi
    return Ret(c);  // 00299666 ret
}

// Cvar_FindVar (00299710)
// Cvar_FindVar: the cvar of a name, by its hash's chain (0x009472f8, each cvar's next in the chain at +0x28), names
// compared by Q_stricmpn without case; 0 when there is none. ecx and edx as the last call leaves them
void Cvar_FindVar(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00299710 push esi
    Push(c, c.edi);  // 00299711 push edi
    c.edi = R32(c.esp + 0xCu);  // 00299712 mov edi, [esp+0x0C]
    c.eax = c.edi;  // 00299716 mov eax, edi
    CallAt(c, 0x00296F60, 0x0029971D);  // 00299718 call 0x00296F60
    c.esi = R32(c.eax * 4 + 0x9472F8u);  // 0029971D mov esi, [eax*4+0x9472F8]
    if (c.esi == 0) goto loc_0029974C;  // 00299726 jz 0x0029974C
loc_00299728:
    ua = c.edi;
    c.eax = R32(c.esi);  // 0029972A mov eax, [esi]
    if (ua == 0) goto loc_00299745;  // 0029972C jz 0x00299745
    if (c.eax == 0) goto loc_00299745;  // 00299730 jz 0x00299745
    Push(c, 0x1869Fu);  // 00299732 push 0x1869F
    Push(c, c.eax);  // 00299737 push eax
    Push(c, c.edi);  // 00299738 push edi
    CallAt(c, 0x000441C0, 0x0029973E);  // 00299739 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0029973E add esp, 0x0C
    if (c.eax == 0) goto loc_00299751;  // 00299743 jz 0x00299751
loc_00299745:
    c.esi = R32(c.esi + 0x28u);  // 00299745 mov esi, [esi+0x28]
    if (c.esi != 0) goto loc_00299728;  // 0029974A jnz 0x00299728
loc_0029974C:
    c.edi = Pop(c);  // 0029974C pop edi
    c.eax = 0u;  // 0029974D xor eax, eax
    c.esi = Pop(c);  // 0029974F pop esi
    return Ret(c);  // 00299750 ret
loc_00299751:
    c.edi = Pop(c);  // 00299751 pop edi
    c.eax = c.esi;  // 00299752 mov eax, esi
    c.esi = Pop(c);  // 00299754 pop esi
    return Ret(c);  // 00299755 ret
}

// Info_RemoveKey (002A9140)
// Info_RemoveKey and Info_RemoveKey_Big: the key and its value taken out of an info string ("\key\value..."; the rest
// moved down over them): an error (Com_Error, the format err) for a string of 1024 or more characters; nothing for a
// key holding a backslash, or a key not found. The keys are compared as the game's inline strcmp does
void Info_RemoveKey(X86Context& c) {
    bool below = false;
    uint32_t ua = 0, ub = 0;
    c.eax = 0x2400u;  // 002A9140 mov eax, 0x2400
    CallAt(c, 0x001F0FB0, 0x002A914A);  // 002A9145 call 0x001F0FB0
    Push(c, c.esi);  // 002A914A push esi
    c.esi = c.ecx;  // 002A914B mov esi, ecx
    c.eax = c.esi;  // 002A914D mov eax, esi
    c.edx = c.eax + 0x1u;  // 002A914F lea edx, [eax+0x01]
loc_002A9152:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A9152 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002A9154 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A9152;  // 002A9157 jnz 0x002A9152
    c.eax = c.eax - c.edx;  // 002A9159 sub eax, edx
    if (c.eax >= 0x400u) {  // 002A9160 jb 0x002A9171
        Push(c, 0x8337B4u);  // 002A9162 push 0x8337B4
        Push(c, 0x1u);  // 002A9167 push 0x01
        CallAt(c, 0x002938F0, 0x002A916E);  // 002A9169 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002A916E add esp, 0x08
    }
    Push(c, 0x5Cu);  // 002A9171 push 0x5C
    Push(c, c.ebx);  // 002A9173 push ebx
    CallAt(c, 0x001EF5E0, 0x002A9179);  // 002A9174 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002A9179 add esp, 0x08
    if (c.eax != 0) goto loc_002A9232;  // 002A917E jnz 0x002A9232
    Push(c, c.ebp);  // 002A9184 push ebp
    Push(c, c.edi);  // 002A9185 push edi
loc_002A9186:
    ua = uint32_t(R8(c.esi)); ub = 0x5Cu;
    c.ebp = c.esi;  // 002A9189 mov ebp, esi
    if (ua == ub) {  // 002A918B jnz 0x002A918E
        c.esi = c.esi + 1u;  // 002A918D inc esi
    }
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002A918E mov al, byte ptr [esi]
    ua = (c.eax & 0xFF); ub = 0x5Cu;
    c.ecx = c.esp + 0x40Cu;  // 002A9192 lea ecx, [esp+0x40C]
    if (ua == ub) goto loc_002A91B3;  // 002A9199 jz 0x002A91B3
    goto loc_002A91A0;  // 002A919B jmp 0x002A91A0
loc_002A91A0:
    if ((c.eax & 0xFF) == 0) goto loc_002A9230;  // 002A91A2 jz 0x002A9230
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 002A91A8 mov byte ptr [ecx], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002A91AA mov al, byte ptr [esi+0x01]
    c.ecx = c.ecx + 1u;  // 002A91AD inc ecx
    c.esi = c.esi + 1u;  // 002A91AE inc esi
    if ((c.eax & 0xFF) != 0x5Cu) goto loc_002A91A0;  // 002A91B1 jnz 0x002A91A0
loc_002A91B3:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002A91B3 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002A91B6 inc esi
    ua = (c.eax & 0xFF); ub = 0x5Cu;
    W8(c.ecx, uint8_t(0x0u));  // 002A91B9 mov byte ptr [ecx], 0x00
    c.ecx = c.esp + 0xCu;  // 002A91BC lea ecx, [esp+0x0C]
    if (ua == ub) goto loc_002A91D1;  // 002A91C0 jz 0x002A91D1
loc_002A91C2:
    if ((c.eax & 0xFF) == 0) goto loc_002A91D1;  // 002A91C4 jz 0x002A91D1
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 002A91C6 mov byte ptr [ecx], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002A91C8 mov al, byte ptr [esi+0x01]
    c.ecx = c.ecx + 1u;  // 002A91CB inc ecx
    c.esi = c.esi + 1u;  // 002A91CC inc esi
    if ((c.eax & 0xFF) != 0x5Cu) goto loc_002A91C2;  // 002A91CF jnz 0x002A91C2
loc_002A91D1:
    W8(c.ecx, uint8_t(0x0u));  // 002A91D1 mov byte ptr [ecx], 0x00
    c.edi = c.esp + 0x40Cu;  // 002A91D4 lea edi, [esp+0x40C]
    c.eax = c.ebx;  // 002A91DB mov eax, ebx
    // 002A91DD lea ecx, [ecx] (filler)
loc_002A91E0:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002A91E0 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 002A91E2 mov cl, dl
    below = (c.edx & 0xFF) < uint32_t(R8(c.edi));
    if ((c.edx & 0xFF) != uint32_t(R8(c.edi))) goto loc_002A9204;  // 002A91E6 jnz 0x002A9204
    if ((c.ecx & 0xFF) != 0) {  // 002A91EA jz 0x002A9200
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002A91EC mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 002A91EF mov cl, dl
        below = (c.edx & 0xFF) < uint32_t(R8(c.edi + 0x1u));
        if ((c.edx & 0xFF) != uint32_t(R8(c.edi + 0x1u))) goto loc_002A9204;  // 002A91F4 jnz 0x002A9204
        c.eax = c.eax + 0x2u;  // 002A91F6 add eax, 0x02
        c.edi = c.edi + 0x2u;  // 002A91F9 add edi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_002A91E0;  // 002A91FE jnz 0x002A91E0
    }
    c.eax = 0u;  // 002A9200 xor eax, eax
    goto loc_002A9209;  // 002A9202 jmp 0x002A9209
loc_002A9204:
    c.eax = below ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, -1
loc_002A9209:
    if (c.eax != 0) {  // 002A920B jz 0x002A9220
        if (uint32_t(R8(c.esi)) != 0x0u) goto loc_002A9186;  // 002A9210 jnz 0x002A9186
        c.edi = Pop(c);  // 002A9216 pop edi
        c.ebp = Pop(c);  // 002A9217 pop ebp
        c.esi = Pop(c);  // 002A9218 pop esi
        c.esp = c.esp + 0x2400u;  // 002A9219 add esp, 0x2400
        return Ret(c);  // 002A921F ret
    }
    c.edx = c.ebp;  // 002A9220 mov edx, ebp
    c.eax = c.esi;  // 002A9222 mov eax, esi
    c.edx = c.edx - c.esi;  // 002A9224 sub edx, esi
loc_002A9226:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A9226 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002A9228 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002A922B inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A9226;  // 002A922E jnz 0x002A9226
loc_002A9230:
    c.edi = Pop(c);  // 002A9230 pop edi
    c.ebp = Pop(c);  // 002A9231 pop ebp
loc_002A9232:
    c.esi = Pop(c);  // 002A9232 pop esi
    c.esp = c.esp + 0x2400u;  // 002A9233 add esp, 0x2400
    return Ret(c);  // 002A9239 ret
}

// Info_RemoveKey_002A9240 (002A9240)
// Info_RemoveKey and Info_RemoveKey_Big: the key and its value taken out of an info string ("\key\value..."; the rest
// moved down over them): an error (Com_Error, the format err) for a string of 1024 or more characters; nothing for a
// key holding a backslash, or a key not found. The keys are compared as the game's inline strcmp does
void Info_RemoveKey_002A9240(X86Context& c) {
    bool below = false;
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x800u;  // 002A9240 sub esp, 0x800
    Push(c, c.esi);  // 002A9246 push esi
    c.esi = c.eax;  // 002A9247 mov esi, eax
    c.edx = c.eax + 0x1u;  // 002A9249 lea edx, [eax+0x01]
    // 002A924C lea esp, [esp] (filler)
loc_002A9250:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A9250 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002A9252 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A9250;  // 002A9255 jnz 0x002A9250
    c.eax = c.eax - c.edx;  // 002A9257 sub eax, edx
    if (c.eax >= 0x400u) {  // 002A925E jb 0x002A926F
        Push(c, 0x8337E0u);  // 002A9260 push 0x8337E0
        Push(c, 0x1u);  // 002A9265 push 0x01
        CallAt(c, 0x002938F0, 0x002A926C);  // 002A9267 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002A926C add esp, 0x08
    }
    Push(c, 0x5Cu);  // 002A926F push 0x5C
    Push(c, c.ebx);  // 002A9271 push ebx
    CallAt(c, 0x001EF5E0, 0x002A9277);  // 002A9272 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002A9277 add esp, 0x08
    if (c.eax != 0) goto loc_002A932C;  // 002A927C jnz 0x002A932C
    Push(c, c.ebp);  // 002A9282 push ebp
    Push(c, c.edi);  // 002A9283 push edi
loc_002A9284:
    ua = uint32_t(R8(c.esi)); ub = 0x5Cu;
    c.ebp = c.esi;  // 002A9287 mov ebp, esi
    if (ua == ub) {  // 002A9289 jnz 0x002A928C
        c.esi = c.esi + 1u;  // 002A928B inc esi
    }
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002A928C mov al, byte ptr [esi]
    ua = (c.eax & 0xFF); ub = 0x5Cu;
    c.ecx = c.esp + 0xCu;  // 002A9290 lea ecx, [esp+0x0C]
    if (ua == ub) goto loc_002A92A9;  // 002A9294 jz 0x002A92A9
loc_002A9296:
    if ((c.eax & 0xFF) == 0) goto loc_002A932A;  // 002A9298 jz 0x002A932A
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 002A929E mov byte ptr [ecx], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002A92A0 mov al, byte ptr [esi+0x01]
    c.ecx = c.ecx + 1u;  // 002A92A3 inc ecx
    c.esi = c.esi + 1u;  // 002A92A4 inc esi
    if ((c.eax & 0xFF) != 0x5Cu) goto loc_002A9296;  // 002A92A7 jnz 0x002A9296
loc_002A92A9:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002A92A9 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002A92AC inc esi
    ua = (c.eax & 0xFF); ub = 0x5Cu;
    W8(c.ecx, uint8_t(0x0u));  // 002A92AF mov byte ptr [ecx], 0x00
    c.ecx = c.esp + 0x40Cu;  // 002A92B2 lea ecx, [esp+0x40C]
    if (ua == ub) goto loc_002A92CF;  // 002A92B9 jz 0x002A92CF
    goto loc_002A92C0;  // 002A92BB jmp 0x002A92C0
loc_002A92C0:
    if ((c.eax & 0xFF) == 0) goto loc_002A92CF;  // 002A92C2 jz 0x002A92CF
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 002A92C4 mov byte ptr [ecx], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002A92C6 mov al, byte ptr [esi+0x01]
    c.ecx = c.ecx + 1u;  // 002A92C9 inc ecx
    c.esi = c.esi + 1u;  // 002A92CA inc esi
    if ((c.eax & 0xFF) != 0x5Cu) goto loc_002A92C0;  // 002A92CD jnz 0x002A92C0
loc_002A92CF:
    W8(c.ecx, uint8_t(0x0u));  // 002A92CF mov byte ptr [ecx], 0x00
    c.edi = c.esp + 0xCu;  // 002A92D2 lea edi, [esp+0x0C]
    c.eax = c.ebx;  // 002A92D6 mov eax, ebx
loc_002A92D8:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002A92D8 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 002A92DA mov cl, dl
    below = (c.edx & 0xFF) < uint32_t(R8(c.edi));
    if ((c.edx & 0xFF) != uint32_t(R8(c.edi))) goto loc_002A92FC;  // 002A92DE jnz 0x002A92FC
    if ((c.ecx & 0xFF) != 0) {  // 002A92E2 jz 0x002A92F8
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002A92E4 mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 002A92E7 mov cl, dl
        below = (c.edx & 0xFF) < uint32_t(R8(c.edi + 0x1u));
        if ((c.edx & 0xFF) != uint32_t(R8(c.edi + 0x1u))) goto loc_002A92FC;  // 002A92EC jnz 0x002A92FC
        c.eax = c.eax + 0x2u;  // 002A92EE add eax, 0x02
        c.edi = c.edi + 0x2u;  // 002A92F1 add edi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_002A92D8;  // 002A92F6 jnz 0x002A92D8
    }
    c.eax = 0u;  // 002A92F8 xor eax, eax
    goto loc_002A9301;  // 002A92FA jmp 0x002A9301
loc_002A92FC:
    c.eax = below ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, -1
loc_002A9301:
    if (c.eax != 0) {  // 002A9303 jz 0x002A9318
        if (uint32_t(R8(c.esi)) != 0x0u) goto loc_002A9284;  // 002A9308 jnz 0x002A9284
        c.edi = Pop(c);  // 002A930E pop edi
        c.ebp = Pop(c);  // 002A930F pop ebp
        c.esi = Pop(c);  // 002A9310 pop esi
        c.esp = c.esp + 0x800u;  // 002A9311 add esp, 0x800
        return Ret(c);  // 002A9317 ret
    }
    c.edx = c.ebp;  // 002A9318 mov edx, ebp
    c.eax = c.esi;  // 002A931A mov eax, esi
    c.edx = c.edx - c.esi;  // 002A931C sub edx, esi
    // 002A931E mov edi, edi (filler)
loc_002A9320:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A9320 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002A9322 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002A9325 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A9320;  // 002A9328 jnz 0x002A9320
loc_002A932A:
    c.edi = Pop(c);  // 002A932A pop edi
    c.ebp = Pop(c);  // 002A932B pop ebp
loc_002A932C:
    c.esi = Pop(c);  // 002A932C pop esi
    c.esp = c.esp + 0x800u;  // 002A932D add esp, 0x800
    return Ret(c);  // 002A9333 ret
}

// va (002A93D0)
// va: the format with the arguments (args: their address on the stack) printed (_vsnprintf 0x001efce2) into a buffer,
// an error (Com_Error 0x002938f0) when it does not fit, then copied into the next place of a ring of 0x400 characters
// (from its start when it would not fit before 0x3ff) and returned; ecx 0, edx the copy
void va(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002A93D0 mov ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 002A93D4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002A93D8 push eax
    Push(c, c.ecx);  // 002A93D9 push ecx
    Push(c, 0x400u);  // 002A93DA push 0x400
    Push(c, 0x92F148u);  // 002A93DF push 0x92F148
    CallAt(c, 0x001EFCE2, 0x002A93E9);  // 002A93E4 call 0x001EFCE2
    c.esp = c.esp + 0x10u;  // 002A93E9 add esp, 0x10
    ua = c.eax;
    W8(0x92F547u, uint8_t(0x0u));  // 002A93EE mov byte ptr [0x0092F547], 0x00
    if (int32_t(ua) >= 0) {  // 002A93F5 jl 0x002A93FE
        if (int32_t(c.eax) < int32_t(0x400u)) goto loc_002A940D;  // 002A93FC jl 0x002A940D
    }
    Push(c, 0x833830u);  // 002A93FE push 0x833830
    Push(c, 0x1u);  // 002A9403 push 0x01
    CallAt(c, 0x002938F0, 0x002A940A);  // 002A9405 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002A940A add esp, 0x08
loc_002A940D:
    Push(c, c.ebx);  // 002A940D push ebx
    c.ebx = R32(0x98AD2Cu);  // 002A940E mov ebx, [0x0098AD2C]
    Push(c, c.ebp);  // 002A9414 push ebp
    c.edx = c.ebx + c.eax * 1;  // 002A9415 lea edx, [ebx+eax*1]
    ua = c.edx; ub = 0x3FFu;
    Push(c, c.esi);  // 002A941E push esi
    Push(c, c.edi);  // 002A941F push edi
    if (int32_t(ua) >= int32_t(ub)) {  // 002A9420 jl 0x002A9424
        c.ebx = 0u;  // 002A9422 xor ebx, ebx
    }
    c.ecx = c.eax + 0x1u;  // 002A9424 lea ecx, [eax+0x01]
    c.ebp = c.ecx;  // 002A9427 mov ebp, ecx
    c.edx = c.ebx + 0x927F60u;  // 002A9429 lea edx, [ebx+0x927F60]
    c.ecx = c.ecx >> 2u;  // 002A942F shr ecx, 0x02
    c.esi = 0x92F148u;  // 002A9432 mov esi, 0x92F148
    c.edi = c.edx;  // 002A9437 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002A9439 rep movsd
    c.ecx = c.ebp;  // 002A943B mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 002A943D and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002A9440 rep movsb
    c.edi = Pop(c);  // 002A9442 pop edi
    c.eax = c.ebx + c.eax * 1 + 0x1u;  // 002A9443 lea eax, [ebx+eax*1+0x01]
    c.esi = Pop(c);  // 002A9447 pop esi
    c.ebp = Pop(c);  // 002A9448 pop ebp
    W32(0x98AD2Cu, c.eax);  // 002A9449 mov [0x0098AD2C], eax
    c.eax = c.edx;  // 002A944E mov eax, edx
    c.ebx = Pop(c);  // 002A9450 pop ebx
    return Ret(c);  // 002A9451 ret
}

// Com_sprintf (002A9460)
// Com_sprintf: vsnprintf (0x001efce2) of the format on the stack and the arguments after it into the buffer in edi of
// the size in esi, then the buffer's last byte made 0; returns what vsnprintf returns, ecx and edx as it leaves them.
// The call goes at the game's own esp: vsnprintf gets the address of the arguments in this function's frame
void Com_sprintf(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002A9460 mov ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 002A9464 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002A9468 push eax
    Push(c, c.ecx);  // 002A9469 push ecx
    Push(c, c.esi);  // 002A946A push esi
    Push(c, c.edi);  // 002A946B push edi
    CallAt(c, 0x001EFCE2, 0x002A9471);  // 002A946C call 0x001EFCE2
    c.esp = c.esp + 0x10u;  // 002A9471 add esp, 0x10
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002A9474 mov byte ptr [edi+esi*1-0x01], 0x00
    return Ret(c);  // 002A9479 ret
}

// Q_strlwr (002A9540)
// Q_strlwr: a string made lower case in place (the C library's tolower); returns it
void Q_strlwr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.edi)); ub = 0x0u;
    Push(c, c.esi);  // 002A9543 push esi
    c.esi = c.edi;  // 002A9544 mov esi, edi
    if (ua == ub) goto loc_002A9566;  // 002A9546 jz 0x002A9566
    goto loc_002A9550;  // 002A9548 jmp 0x002A9550
loc_002A9550:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 002A9550 movsx eax, byte ptr [esi]
    Push(c, c.eax);  // 002A9553 push eax
    CallAt(c, 0x001EED48, 0x002A9559);  // 002A9554 call 0x001EED48
    c.esp = c.esp + 0x4u;  // 002A9559 add esp, 0x04
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 002A955C mov byte ptr [esi], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002A955E mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002A9561 inc esi
    if ((c.eax & 0xFF) != 0) goto loc_002A9550;  // 002A9564 jnz 0x002A9550
loc_002A9566:
    c.eax = c.edi;  // 002A9566 mov eax, edi
    c.esi = Pop(c);  // 002A9568 pop esi
    return Ret(c);  // 002A9569 ret
}

// COM_DefaultExtension (002A98B0)
// COM_DefaultExtension: extension added to path (a buffer of maxSize bytes) unless its last part has a dot: path
// copied (0x7f characters) into a buffer in the game's frame, then Com_sprintf "%s%s" back into path. ecx's low byte
// and edx as the game leaves them when it adds nothing, else eax, ecx and edx as Com_sprintf leaves them
void COM_DefaultExtension(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x80u;  // 002A98B0 sub esp, 0x80
    Push(c, c.edi);  // 002A98B6 push edi
    c.edi = c.eax;  // 002A98B7 mov edi, eax
    c.edx = c.eax + 0x1u;  // 002A98B9 lea edx, [eax+0x01]
    // 002A98BC lea esp, [esp] (filler)
loc_002A98C0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A98C0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002A98C2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A98C0;  // 002A98C5 jnz 0x002A98C0
    c.eax = c.eax - c.edx;  // 002A98C7 sub eax, edx
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1 - 0x1u)));  // 002A98C9 mov cl, byte ptr [eax+edi*1-0x01]
    ua = (c.ecx & 0xFF); ub = 0x2Fu;
    c.eax = c.eax + c.edi * 1 - 0x1u;  // 002A98D0 lea eax, [eax+edi*1-0x01]
    if (ua == ub) goto loc_002A98E8;  // 002A98D4 jz 0x002A98E8
loc_002A98D6:
    if (c.eax == c.edi) goto loc_002A98E8;  // 002A98D8 jz 0x002A98E8
    if ((c.ecx & 0xFF) == 0x2Eu) goto loc_002A9920;  // 002A98DD jz 0x002A9920
    SetLow8(c.ecx, uint32_t(R8(c.eax - 0x1u)));  // 002A98DF mov cl, byte ptr [eax-0x01]
    c.eax = c.eax - 1u;  // 002A98E2 dec eax
    if ((c.ecx & 0xFF) != 0x2Fu) goto loc_002A98D6;  // 002A98E6 jnz 0x002A98D6
loc_002A98E8:
    Push(c, c.esi);  // 002A98E8 push esi
    Push(c, 0x7Fu);  // 002A98E9 push 0x7F
    c.eax = c.esp + 0xCu;  // 002A98EB lea eax, [esp+0x0C]
    Push(c, c.edi);  // 002A98EF push edi
    Push(c, c.eax);  // 002A98F0 push eax
    CallAt(c, 0x001EED80, 0x002A98F6);  // 002A98F1 call 0x001EED80
    c.ecx = R32(c.esp + 0x9Cu);  // 002A98F6 mov ecx, [esp+0x9C]
    c.esi = R32(c.esp + 0x98u);  // 002A98FD mov esi, [esp+0x98]
    Push(c, c.ecx);  // 002A9904 push ecx
    c.edx = c.esp + 0x18u;  // 002A9905 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002A9909 push edx
    Push(c, 0x82D800u);  // 002A990A push 0x82D800
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A990F mov byte ptr [esp+0x9F], 0x00
    CallAt(c, 0x002A9460, 0x002A991C);  // 002A9917 call 0x002A9460
    c.esp = c.esp + 0x18u;  // 002A991C add esp, 0x18
    c.esi = Pop(c);  // 002A991F pop esi
loc_002A9920:
    c.edi = Pop(c);  // 002A9920 pop edi
    c.esp = c.esp + 0x80u;  // 002A9921 add esp, 0x80
    return Ret(c);  // 002A9927 ret
}

// Cmd_AddCommand (002BA5C0)
// Cmd_AddCommand: a console command added to cmd_functions
void Cmd_AddCommand(X86Context& c) {
    bool below = false;
    uint32_t ua = 0;
    c.eax = R32(0x929B04u);  // 002BA5C0 mov eax, [0x00929B04]
    ua = c.eax;
    Push(c, c.ebx);  // 002BA5C7 push ebx
    Push(c, c.ebp);  // 002BA5C8 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002BA5C9 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002BA5CD push esi
    Push(c, c.edi);  // 002BA5CE push edi
    c.edi = c.eax;  // 002BA5CF mov edi, eax
    if (ua == 0) goto loc_002BA60F;  // 002BA5D1 jz 0x002BA60F
loc_002BA5D3:
    c.esi = R32(c.edi + 0x4u);  // 002BA5D3 mov esi, [edi+0x04]
    c.eax = c.ebp;  // 002BA5D6 mov eax, ebp
loc_002BA5D8:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002BA5D8 mov dl, byte ptr [eax]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 002BA5DA mov bl, byte ptr [esi]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 002BA5DC mov cl, dl
    below = (c.edx & 0xFF) < (c.ebx & 0xFF);
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002BA600;  // 002BA5E0 jnz 0x002BA600
    if ((c.ecx & 0xFF) != 0) {  // 002BA5E4 jz 0x002BA5FC
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002BA5E6 mov dl, byte ptr [eax+0x01]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 002BA5E9 mov bl, byte ptr [esi+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 002BA5EC mov cl, dl
        below = (c.edx & 0xFF) < (c.ebx & 0xFF);
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002BA600;  // 002BA5F0 jnz 0x002BA600
        c.eax = c.eax + 0x2u;  // 002BA5F2 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 002BA5F5 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_002BA5D8;  // 002BA5FA jnz 0x002BA5D8
    }
    c.eax = 0u;  // 002BA5FC xor eax, eax
    goto loc_002BA605;  // 002BA5FE jmp 0x002BA605
loc_002BA600:
    c.eax = below ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, -1
loc_002BA605:
    if (c.eax == 0) goto loc_002BA678;  // 002BA607 jz 0x002BA678
    c.edi = R32(c.edi);  // 002BA609 mov edi, [edi]
    if (c.edi != 0) goto loc_002BA5D3;  // 002BA60D jnz 0x002BA5D3
loc_002BA60F:
    Push(c, 0xCu);  // 002BA60F push 0x0C
    CallAt(c, 0x00042C10, 0x002BA616);  // 002BA611 call 0x00042C10
    Push(c, 0xCu);  // 002BA616 push 0x0C
    c.ebx = c.eax;  // 002BA618 mov ebx, eax
    Push(c, 0x0u);  // 002BA61A push 0x00
    Push(c, c.ebx);  // 002BA61C push ebx
    CallAt(c, 0x002971A0, 0x002BA622);  // 002BA61D call 0x002971A0
    c.eax = c.ebp;  // 002BA622 mov eax, ebp
    c.esp = c.esp + 0x10u;  // 002BA624 add esp, 0x10
    c.edx = c.eax + 0x1u;  // 002BA627 lea edx, [eax+0x01]
    // 002BA62A lea ebx, [ebx] (filler)
loc_002BA630:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002BA630 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002BA632 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002BA630;  // 002BA635 jnz 0x002BA630
    c.eax = c.eax - c.edx;  // 002BA637 sub eax, edx
    c.esi = c.eax + 0x1u;  // 002BA639 lea esi, [eax+0x01]
    Push(c, c.esi);  // 002BA63C push esi
    CallAt(c, 0x00042C10, 0x002BA642);  // 002BA63D call 0x00042C10
    Push(c, c.esi);  // 002BA642 push esi
    c.edi = c.eax;  // 002BA643 mov edi, eax
    Push(c, 0x0u);  // 002BA645 push 0x00
    Push(c, c.edi);  // 002BA647 push edi
    CallAt(c, 0x002971A0, 0x002BA64D);  // 002BA648 call 0x002971A0
    c.ecx = c.edi;  // 002BA64D mov ecx, edi
    c.esp = c.esp + 0x10u;  // 002BA64F add esp, 0x10
    c.eax = c.ebp;  // 002BA652 mov eax, ebp
    c.ecx = c.ecx - c.ebp;  // 002BA654 sub ecx, ebp
loc_002BA656:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002BA656 mov dl, byte ptr [eax]
    W8(c.ecx + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 002BA658 mov byte ptr [ecx+eax*1], dl
    c.eax = c.eax + 1u;  // 002BA65B inc eax
    if ((c.edx & 0xFF) != 0) goto loc_002BA656;  // 002BA65E jnz 0x002BA656
    c.eax = R32(c.esp + 0x18u);  // 002BA660 mov eax, [esp+0x18]
    W32(c.ebx + 0x4u, c.edi);  // 002BA664 mov [ebx+0x04], edi
    W32(c.ebx + 0x8u, c.eax);  // 002BA667 mov [ebx+0x08], eax
    c.ecx = R32(0x929B04u);  // 002BA66A mov ecx, [0x00929B04]
    W32(c.ebx, c.ecx);  // 002BA670 mov [ebx], ecx
    W32(0x929B04u, c.ebx);  // 002BA672 mov [0x00929B04], ebx
loc_002BA678:
    c.edi = Pop(c);  // 002BA678 pop edi
    c.esi = Pop(c);  // 002BA679 pop esi
    c.ebp = Pop(c);  // 002BA67A pop ebp
    c.ebx = Pop(c);  // 002BA67B pop ebx
    return Ret(c);  // 002BA67C ret
}

// Cmd_AddServerCommand (002BA680)
// Cmd_AddServerCommand: a server command: a console command of that name (which forwards it) and the server's own
void Cmd_AddServerCommand(X86Context& c) {
    bool below = false;
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002BA680 push ebx
    Push(c, c.ebp);  // 002BA681 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002BA682 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002BA686 push esi
    Push(c, c.edi);  // 002BA687 push edi
    Push(c, 0x2AAAE0u);  // 002BA688 push 0x2AAAE0
    Push(c, c.ebp);  // 002BA68D push ebp
    CallAt(c, 0x002BA5C0, 0x002BA693);  // 002BA68E call 0x002BA5C0
    c.eax = R32(0x9284E4u);  // 002BA693 mov eax, [0x009284E4]
    c.esp = c.esp + 0x8u;  // 002BA698 add esp, 0x08
    ua = c.eax;
    c.edi = c.eax;  // 002BA69D mov edi, eax
    if (ua == 0) goto loc_002BA6DD;  // 002BA69F jz 0x002BA6DD
loc_002BA6A1:
    c.esi = R32(c.edi + 0x4u);  // 002BA6A1 mov esi, [edi+0x04]
    c.eax = c.ebp;  // 002BA6A4 mov eax, ebp
loc_002BA6A6:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002BA6A6 mov dl, byte ptr [eax]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 002BA6A8 mov bl, byte ptr [esi]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 002BA6AA mov cl, dl
    below = (c.edx & 0xFF) < (c.ebx & 0xFF);
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002BA6CE;  // 002BA6AE jnz 0x002BA6CE
    if ((c.ecx & 0xFF) != 0) {  // 002BA6B2 jz 0x002BA6CA
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002BA6B4 mov dl, byte ptr [eax+0x01]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 002BA6B7 mov bl, byte ptr [esi+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 002BA6BA mov cl, dl
        below = (c.edx & 0xFF) < (c.ebx & 0xFF);
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002BA6CE;  // 002BA6BE jnz 0x002BA6CE
        c.eax = c.eax + 0x2u;  // 002BA6C0 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 002BA6C3 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_002BA6A6;  // 002BA6C8 jnz 0x002BA6A6
    }
    c.eax = 0u;  // 002BA6CA xor eax, eax
    goto loc_002BA6D3;  // 002BA6CC jmp 0x002BA6D3
loc_002BA6CE:
    c.eax = below ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, -1
loc_002BA6D3:
    if (c.eax == 0) goto loc_002BA742;  // 002BA6D5 jz 0x002BA742
    c.edi = R32(c.edi);  // 002BA6D7 mov edi, [edi]
    if (c.edi != 0) goto loc_002BA6A1;  // 002BA6DB jnz 0x002BA6A1
loc_002BA6DD:
    Push(c, 0xCu);  // 002BA6DD push 0x0C
    CallAt(c, 0x00042C10, 0x002BA6E4);  // 002BA6DF call 0x00042C10
    Push(c, 0xCu);  // 002BA6E4 push 0x0C
    c.ebx = c.eax;  // 002BA6E6 mov ebx, eax
    Push(c, 0x0u);  // 002BA6E8 push 0x00
    Push(c, c.ebx);  // 002BA6EA push ebx
    CallAt(c, 0x002971A0, 0x002BA6F0);  // 002BA6EB call 0x002971A0
    c.eax = c.ebp;  // 002BA6F0 mov eax, ebp
    c.esp = c.esp + 0x10u;  // 002BA6F2 add esp, 0x10
    c.edx = c.eax + 0x1u;  // 002BA6F5 lea edx, [eax+0x01]
loc_002BA6F8:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002BA6F8 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002BA6FA inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002BA6F8;  // 002BA6FD jnz 0x002BA6F8
    c.eax = c.eax - c.edx;  // 002BA6FF sub eax, edx
    c.esi = c.eax + 0x1u;  // 002BA701 lea esi, [eax+0x01]
    Push(c, c.esi);  // 002BA704 push esi
    CallAt(c, 0x00042C10, 0x002BA70A);  // 002BA705 call 0x00042C10
    Push(c, c.esi);  // 002BA70A push esi
    c.edi = c.eax;  // 002BA70B mov edi, eax
    Push(c, 0x0u);  // 002BA70D push 0x00
    Push(c, c.edi);  // 002BA70F push edi
    CallAt(c, 0x002971A0, 0x002BA715);  // 002BA710 call 0x002971A0
    c.ecx = c.edi;  // 002BA715 mov ecx, edi
    c.esp = c.esp + 0x10u;  // 002BA717 add esp, 0x10
    c.eax = c.ebp;  // 002BA71A mov eax, ebp
    c.ecx = c.ecx - c.ebp;  // 002BA71C sub ecx, ebp
    // 002BA71E mov edi, edi (filler)
loc_002BA720:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002BA720 mov dl, byte ptr [eax]
    W8(c.ecx + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 002BA722 mov byte ptr [ecx+eax*1], dl
    c.eax = c.eax + 1u;  // 002BA725 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_002BA720;  // 002BA728 jnz 0x002BA720
    c.eax = R32(c.esp + 0x18u);  // 002BA72A mov eax, [esp+0x18]
    W32(c.ebx + 0x4u, c.edi);  // 002BA72E mov [ebx+0x04], edi
    W32(c.ebx + 0x8u, c.eax);  // 002BA731 mov [ebx+0x08], eax
    c.ecx = R32(0x9284E4u);  // 002BA734 mov ecx, [0x009284E4]
    W32(c.ebx, c.ecx);  // 002BA73A mov [ebx], ecx
    W32(0x9284E4u, c.ebx);  // 002BA73C mov [0x009284E4], ebx
loc_002BA742:
    c.edi = Pop(c);  // 002BA742 pop edi
    c.esi = Pop(c);  // 002BA743 pop esi
    c.ebp = Pop(c);  // 002BA744 pop ebp
    c.ebx = Pop(c);  // 002BA745 pop ebx
    return Ret(c);  // 002BA746 ret
}

// Cmd_Init (002D1460)
// Cmd_Init: the command system's own commands (cmdlist, exec, vstr, echo, wait)
void Cmd_Init(X86Context& c) {
    Push(c, 0x2AA870u);  // 002D1460 push 0x2AA870
    Push(c, 0x833CA8u);  // 002D1465 push 0x833CA8
    CallAt(c, 0x002BA5C0, 0x002D146F);  // 002D146A call 0x002BA5C0
    Push(c, 0x2CAE20u);  // 002D146F push 0x2CAE20
    Push(c, 0x833CA0u);  // 002D1474 push 0x833CA0
    CallAt(c, 0x002BA5C0, 0x002D147E);  // 002D1479 call 0x002BA5C0
    Push(c, 0x2C0D30u);  // 002D147E push 0x2C0D30
    Push(c, 0x833C98u);  // 002D1483 push 0x833C98
    CallAt(c, 0x002BA5C0, 0x002D148D);  // 002D1488 call 0x002BA5C0
    Push(c, 0x2AAAD0u);  // 002D148D push 0x2AAAD0
    Push(c, 0x833C90u);  // 002D1492 push 0x833C90
    CallAt(c, 0x002BA5C0, 0x002D149C);  // 002D1497 call 0x002BA5C0
    Push(c, 0x2AAC40u);  // 002D149C push 0x2AAC40
    Push(c, 0x833C88u);  // 002D14A1 push 0x833C88
    CallAt(c, 0x002BA5C0, 0x002D14AB);  // 002D14A6 call 0x002BA5C0
    c.esp = c.esp + 0x28u;  // 002D14AB add esp, 0x28
    return Ret(c);  // 002D14AE ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002995F0) { decomp::exact::Cvar_InfoString_Big(ctx); }
DECOMP_FUNC(00299630) { decomp::exact::Cvar_InfoString(ctx); }
DECOMP_FUNC(00299710) { decomp::exact::Cvar_FindVar(ctx); }
DECOMP_FUNC(002A9140) { decomp::exact::Info_RemoveKey(ctx); }
DECOMP_FUNC(002A9240) { decomp::exact::Info_RemoveKey_002A9240(ctx); }
DECOMP_FUNC(002A93D0) { decomp::exact::va(ctx); }
DECOMP_FUNC(002A9460) { decomp::exact::Com_sprintf(ctx); }
DECOMP_FUNC(002A9540) { decomp::exact::Q_strlwr(ctx); }
DECOMP_FUNC(002A98B0) { decomp::exact::COM_DefaultExtension(ctx); }
DECOMP_FUNC(002BA5C0) { decomp::exact::Cmd_AddCommand(ctx); }
DECOMP_FUNC(002BA680) { decomp::exact::Cmd_AddServerCommand(ctx); }
DECOMP_FUNC(002D1460) { decomp::exact::Cmd_Init(ctx); }
